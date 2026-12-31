/*
GameSpy GT2 SDK
Dan "Mr. Pants" Schoenblum
dan@gamespy.com

Copyright 2002 GameSpy Industries, Inc

devsupport@gamespy.com
*/

#include "gt2Message.h"
#include "gt2Buffer.h"
#include "gt2Callback.h"
#include "gt2Connection.h"
#include "gt2Socket.h"
#include "gt2Utility.h"

#define GTI2_PING_TIME_TAG "time"
#define GTI2_PING_TIME_TAG_LEN 4
#define GTI2_RELIABLE_HEADER_LEN (GTI2_MAGIC_STRING_LEN + 1 + 2 + 2)
#define GTI2_UNRELIABLE_HEADER_LEN (GTI2_MAGIC_STRING_LEN + 1)

static GT2Bool gti2IsReliableMessage(GTI2MessageType type) {
  return (type < GTI2NumReliableMessages) ? GT2True : GT2False;
}

static GT2Bool gti2CloseConnectionOnError(GT2Connection connection,
                                          GT2Result result,
                                          GT2CloseReason reason) {
  if (connection->state < GTI2Connected) {
    if (connection->initiated) {
      gti2ConnectionClosed(connection);
      if (!gti2ConnectedCallback(connection, result, NULL, 0))
        return GT2False;
    } else {
      if (connection->state == GTI2AwaitingAcceptReject)
        connection->freeAtAcceptReject = GT2True;
      gti2ConnectionClosed(connection);
    }
  } else if (connection->state != GTI2Closed) {
    gti2ConnectionClosed(connection);
    if (!gti2ClosedCallback(connection, reason))
      return GT2False;
  }

  return GT2True;
}

static GT2Bool gti2CommunicationError(GT2Connection connection) {
  return gti2CloseConnectionOnError(connection, GT2NegotiationError,
                                    GT2CommunicationError);
}

static GT2Bool gti2OutOfMemoryError(GT2Connection connection) {
  if (!gti2SendClosed(connection))
    return GT2False;

  return gti2CloseConnectionOnError(connection, GT2OutOfMemory,
                                    GT2NotEnoughMemory);
}

static GT2Bool gti2BeginReliableMessage(GT2Connection connection,
                                        GTI2MessageType type, int len,
                                        GT2Bool* overflow);

static GT2Bool gti2FinishReliableMessage(GT2Connection connection) {
  GTI2OutgoingBufferMessage* message;
  int len;

  len = ArrayLength(connection->outgoingBufferMessages);
  message = (GTI2OutgoingBufferMessage*)ArrayNth(
      connection->outgoingBufferMessages, len - 1);

  if (!gti2ConnectionSendData(
          connection, connection->outgoingBuffer.buffer + message->start,
          message->len))
    return GT2False;

  connection->pendingAck = GT2False;

  return GT2True;
}

static void gti2SetPendingAck(GT2Connection connection) {
  if (!connection->pendingAck) {
    connection->pendingAck = GT2True;
    connection->pendingAckTime = current_time();
  }
}

static GT2Bool gti2HandleAppReliable(GT2Connection connection, GT2Byte* message,
                                     int len) {
  if ((connection->state != GTI2Connected) &&
      (connection->state != GTI2Closing)) {
    if (!gti2CommunicationError(connection))
      return GT2False;
  } else {
    if (ArrayLength(connection->receiveFilters)) {
      if (!gti2ReceiveFilterCallback(connection, 0, message, len, GT2True))
        return GT2False;
      return GT2True;
    }

    if (!gti2ReceivedCallback(connection, message, len, GT2True))
      return GT2False;
  }

  return GT2True;
}

static GT2Bool gti2HandleClientChallenge(GT2Connection connection,
                                         GT2Byte* message, int len) {
  char response[GTI2_RESPONSE_LEN];
  char challenge[GTI2_CHALLENGE_LEN];

  if (connection->state != GTI2AwaitingClientChallenge) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (len < GTI2_CHALLENGE_LEN) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  gti2GetResponse((GT2Byte*)response, message);
  gti2GetChallenge((GT2Byte*)challenge);
  gti2GetResponse((GT2Byte*)connection->response, (GT2Byte*)challenge);

  if (!gti2SendServerChallenge(connection, response, challenge))
    return GT2False;

  connection->state = GTI2AwaitingClientResponse;

  return GT2True;
}

GT2Bool gti2HandleESN(GT2Connection connection, unsigned short ESN) {
  int i;
  int len;
  GTI2OutgoingBufferMessage* message;
  int shortenBy;

  len = ArrayLength(connection->outgoingBufferMessages);
  if (!len)
    return GT2True;

  for (i = 0; i < len; i++) {
    message = (GTI2OutgoingBufferMessage*)ArrayNth(
        connection->outgoingBufferMessages, i);
    if ((short)(message->serialNumber - ESN) >= 0)
      break;
  }

  if (!i)
    return GT2True;

  while (i--)
    ArrayDeleteAt(connection->outgoingBufferMessages, i);

  len = ArrayLength(connection->outgoingBufferMessages);
  if (!len) {
    connection->outgoingBuffer.len = 0;
    return GT2True;
  }

  message = (GTI2OutgoingBufferMessage*)ArrayNth(
      connection->outgoingBufferMessages, 0);
  shortenBy = message->start;

  for (i = 0; i < len; i++) {
    message = (GTI2OutgoingBufferMessage*)ArrayNth(
        connection->outgoingBufferMessages, i);
    message->start -= shortenBy;
  }

  gti2BufferShorten(&connection->outgoingBuffer, 0, shortenBy);

  return GT2True;
}

GT2Bool gti2HandleServerChallenge(GT2Connection connection, GT2Byte* message,
                                  int len) {
  char response[GTI2_RESPONSE_LEN];

  if (connection->state != GTI2AwaitingServerChallenge) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (len < (GTI2_RESPONSE_LEN + GTI2_CHALLENGE_LEN)) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (!gti2CheckResponse(message, (GT2Byte*)connection->response)) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  gti2GetResponse((GT2Byte*)response, message + GTI2_RESPONSE_LEN);

  if (!gti2SendClientResponse(connection, response, connection->initialMessage,
                              connection->initialMessageLen))
    return GT2False;

  if (connection->initialMessage) {
    gsifree(connection->initialMessage);
    connection->initialMessage = NULL;
  }

  connection->state = GTI2AwaitingAcceptance;

  return GT2True;
}

GT2Bool gti2HandleClientResponse(GT2Connection connection, GT2Byte* message,
                                 int len) {
  if (connection->state != GTI2AwaitingClientResponse) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (len < GTI2_RESPONSE_LEN) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (!gti2CheckResponse(message, (GT2Byte*)connection->response)) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  if (!connection->socket->connectAttemptCallback) {
    if (!gti2SendClosed(connection))
      return GT2False;

    gti2ConnectionClosed(connection);

    return GT2True;
  }

  connection->state = GTI2AwaitingAcceptReject;

  if (!gti2ConnectAttemptCallback(
          connection->socket, connection, connection->ip, connection->port,
          (int)(current_time() - connection->challengeTime),
          message + GTI2_RESPONSE_LEN, len - GTI2_RESPONSE_LEN))
    return GT2False;

  return GT2True;
}

static GT2Bool gti2HandleAccept(GT2Connection connection) {
  if (connection->state != GTI2AwaitingAcceptance) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  connection->state = GTI2Connected;

  if (!gti2ConnectedCallback(connection, GT2Success, NULL, 0))
    return GT2False;

  return GT2True;
}

static GT2Bool gti2HandleReject(GT2Connection connection, GT2Byte* message,
                                int len) {
  if (connection->state != GTI2AwaitingAcceptance) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  gti2ConnectionClosed(connection);

  if (!gti2SendClosed(connection))
    return GT2False;

  if (!gti2ConnectedCallback(connection, GT2Rejected, message, len))
    return GT2False;

  return GT2True;
}

static GT2Bool gti2HandleClose(GT2Connection connection) {
  GT2Bool local;

  if (!gti2SendClosed(connection))
    return GT2False;

  local = (connection->state == GTI2Closing) ? GT2True : GT2False;

  if (!gti2CloseConnectionOnError(connection, GT2Rejected,
                                  local ? GT2LocalClose : GT2RemoteClose))
    return GT2False;

  return GT2True;
}

GT2Bool gti2DeliverReliableMessage(GT2Connection connection,
                                   GTI2MessageType type, GT2Byte* message,
                                   int len) {
  connection->expectedSerialNumber++;

  if (type == GTI2MsgAppReliable) {
    if (!gti2HandleAppReliable(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgClientChallenge) {
    if (!gti2HandleClientChallenge(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgServerChallenge) {
    if (!gti2HandleServerChallenge(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgClientResponse) {
    if (!gti2HandleClientResponse(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgAccept) {
    if (!gti2HandleAccept(connection))
      return GT2False;
  } else if (type == GTI2MsgReject) {
    if (!gti2HandleReject(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgClose) {
    if (!gti2HandleClose(connection))
      return GT2False;
  }

  return GT2True;
}

static int GS_STATIC_CALLBACK
gti2IncomingBufferMessageCompare(const void* elem1, const void* elem2) {
  GTI2IncomingBufferMessage* message1 = (GTI2IncomingBufferMessage*)elem1;
  GTI2IncomingBufferMessage* message2 = (GTI2IncomingBufferMessage*)elem2;

  return (int)(short)(message1->serialNumber - message2->serialNumber);
}

GT2Bool gti2BufferIncomingMessage(GT2Connection connection,
                                  GTI2MessageType type, unsigned short SN,
                                  GT2Byte* message, int len,
                                  GT2Bool* overflow) {
  GTI2IncomingBufferMessage incomingMessage;
  GTI2IncomingBufferMessage* existingMessage;
  int numMessages;
  int i;

  numMessages = ArrayLength(connection->incomingBufferMessages);
  for (i = 0; i < numMessages; i++) {
    existingMessage = (GTI2IncomingBufferMessage*)ArrayNth(
        connection->incomingBufferMessages, i);
    if (existingMessage->serialNumber == SN) {
      *overflow = GT2False;
      return GT2True;
    }
    if ((short)(existingMessage->serialNumber - SN) > 0)
      break;
  }

  if (gti2GetBufferFreeSpace(&connection->incomingBuffer) < len) {
    *overflow = GT2True;
    return GT2True;
  }

  incomingMessage.start = connection->incomingBuffer.len;
  incomingMessage.len = len;
  incomingMessage.type = type;
  incomingMessage.serialNumber = SN;

  ArrayInsertSorted(connection->incomingBufferMessages, &incomingMessage,
                    gti2IncomingBufferMessageCompare);
  if (ArrayLength(connection->incomingBufferMessages) != (numMessages + 1)) {
    *overflow = GT2True;
    return GT2True;
  }

  gti2BufferWriteData(&connection->incomingBuffer, message, len);

  if (!numMessages) {
    if (!gti2SendNack(connection, connection->expectedSerialNumber,
                      (unsigned short)(SN - 1)))
      return GT2False;
  } else {
    existingMessage = (GTI2IncomingBufferMessage*)ArrayNth(
        connection->incomingBufferMessages, numMessages);
    if (existingMessage->serialNumber == SN) {
      existingMessage = (GTI2IncomingBufferMessage*)ArrayNth(
          connection->incomingBufferMessages, numMessages - 1);
      if ((unsigned short)(SN - existingMessage->serialNumber) > 1) {
        if (!gti2SendNack(connection,
                          (unsigned short)(existingMessage->serialNumber + 1),
                          (unsigned short)(SN - 1)))
          return GT2False;
      }
    }
  }

  *overflow = GT2False;
  return GT2True;
}

static inline GT2Bool gti2CheckIncomingBuffer(GT2Connection connection) {
  int i;
  int len;
  GTI2IncomingBufferMessage* message;
  int maxEnd;
  int msgLen;
  int start;

restart:
  len = ArrayLength(connection->incomingBufferMessages);
  for (i = (len - 1); i >= 0; i--) {
    message = (GTI2IncomingBufferMessage*)ArrayNth(
        connection->incomingBufferMessages, i);
    if (message->serialNumber == connection->expectedSerialNumber) {
      if (!gti2DeliverReliableMessage(
              connection, message->type,
              connection->incomingBuffer.buffer + message->start, message->len))
        return GT2False;

      start = message->start;
      msgLen = message->len;
      maxEnd = 0;

      ArrayDeleteAt(connection->incomingBufferMessages, i);

      len = ArrayLength(connection->incomingBufferMessages);
      for (i = 0; i < len; i++) {
        message = (GTI2IncomingBufferMessage*)ArrayNth(
            connection->incomingBufferMessages, i);
        if (message->start > start) {
          message->start -= msgLen;
          maxEnd = (maxEnd > (message->start + message->len))
                       ? maxEnd
                       : (message->start + message->len);
        }
      }

      gti2BufferShorten(&connection->incomingBuffer, start, msgLen);
      goto restart;
    }
  }

  return GT2True;
}

GT2Bool gti2HandleReliableMessage(GT2Connection connection,
                                  GTI2MessageType type, GT2Byte* message,
                                  int len) {
  unsigned short SN;
  unsigned short ESN;
  GT2Byte* msgPtr;
  int headerLen;
  GT2Bool overflow;

  headerLen = connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN;

  if (len < headerLen) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  msgPtr = message + connection->socket->protocolOffset;
  SN = (unsigned short)((msgPtr[3] << 8) | msgPtr[4]);
  ESN = (unsigned short)((msgPtr[5] << 8) | msgPtr[6]);

  if ((connection->socket->protocolType == GTI2VdpProtocol) &&
      (type == GTI2MsgAppReliable)) {
    msgPtr[5] = message[0];
    message[connection->socket->protocolOffset + 6] = message[1];
    message += (headerLen - connection->socket->protocolOffset);
    len -= (headerLen - connection->socket->protocolOffset);
  } else {
    message += headerLen;
    len -= headerLen;
  }

  if (!gti2HandleESN(connection, ESN))
    return GT2False;

  if (SN == connection->expectedSerialNumber) {
    gti2SetPendingAck(connection);

    if (!gti2DeliverReliableMessage(connection, type, message, len))
      return GT2False;

    if (!gti2CheckIncomingBuffer(connection))
      return GT2False;

    return GT2True;
  }

  if ((short)(SN - connection->expectedSerialNumber) < 0) {
    gti2SetPendingAck(connection);
    return GT2True;
  }

  if (!gti2BufferIncomingMessage(connection, type, SN, message, len, &overflow))
    return GT2False;

  if (overflow) {
    if (!gti2OutOfMemoryError(connection))
      return GT2False;
  }

  return GT2True;
}

static GT2Bool gti2HandleAck(GT2Connection connection, GT2Byte* message,
                             int len) {
  unsigned short ESN;

  if (len != 2) {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  ESN = (unsigned short)((message[0] << 8) | message[1]);

  if (!gti2HandleESN(connection, ESN))
    return GT2False;

  return GT2True;
}

GT2Bool gti2HandleNack(GT2Connection connection, GT2Byte* message, int len) {
  unsigned short SNMin;
  unsigned short SNMax;
  int i;
  int numMessages;
  GTI2OutgoingBufferMessage* outMessage;

  SNMin = (unsigned short)((message[0] << 8) | message[1]);

  if (len == 2) {
    SNMax = SNMin;
  } else if (len == 4) {
    SNMax = (unsigned short)((message[2] << 8) | message[3]);
  } else {
    if (!gti2CommunicationError(connection))
      return GT2False;
    return GT2True;
  }

  numMessages = ArrayLength(connection->outgoingBufferMessages);
  for (i = 0; i < numMessages; i++) {
    outMessage = (GTI2OutgoingBufferMessage*)ArrayNth(
        connection->outgoingBufferMessages, i);
    if (((short)(outMessage->serialNumber - SNMin) >= 0) &&
        ((short)(outMessage->serialNumber - SNMax) <= 0)) {
      if (!gti2ResendMessage(connection, outMessage))
        return GT2False;
    }
  }

  return GT2True;
}

static GT2Bool gti2HandlePong(GT2Connection connection, GT2Byte* message,
                              int len) {
  gsi_time startTime;

  if (!connection->callbacks.ping)
    return GT2True;

  if ((unsigned int)len != (GTI2_PING_TIME_TAG_LEN + sizeof(gsi_time)))
    return GT2True;

  if (memcmp(message, GTI2_PING_TIME_TAG, GTI2_PING_TIME_TAG_LEN) != 0)
    return GT2True;

  memcpy(&startTime, message + GTI2_PING_TIME_TAG_LEN, sizeof(gsi_time));

  if (!gti2PingCallback(connection, (int)(current_time() - startTime)))
    return GT2False;

  return GT2True;
}

static GT2Bool gti2HandleClosed(GT2Connection connection) {
  GT2Bool local;

  if (connection->state == GTI2Closed)
    return GT2True;

  local = (connection->state == GTI2Closing) ? GT2True : GT2False;

  if (!gti2CloseConnectionOnError(connection, GT2Rejected,
                                  local ? GT2LocalClose : GT2RemoteClose))
    return GT2False;

  return GT2True;
}

GT2Bool gti2HandleUnreliableMessage(GT2Connection connection,
                                    GTI2MessageType type, GT2Byte* message,
                                    int len) {
  GT2Byte* data;
  int dataLen;
  int headerLen;

  headerLen = connection->socket->protocolOffset + GTI2_UNRELIABLE_HEADER_LEN;
  data = message + headerLen;
  dataLen = len - headerLen;

  if (type == GTI2MsgAck) {
    if (!gti2HandleAck(connection, data, dataLen))
      return GT2False;
  } else if (type == GTI2MsgNack) {
    if (!gti2HandleNack(connection, data, dataLen))
      return GT2False;
  } else if (type == GTI2MsgPing) {
    if (!gti2SendPong(connection, message, len))
      return GT2False;
  } else if (type == GTI2MsgPong) {
    if (!gti2HandlePong(connection, data, dataLen))
      return GT2False;
  } else if (type == GTI2MsgClosed) {
    if (!gti2HandleClosed(connection))
      return GT2False;
  }

  return GT2True;
}

static GT2Bool gti2HandleAppUnreliable(GT2Connection connection,
                                       GT2Byte* message, int len) {
  if ((connection->state != GTI2Connected) &&
      (connection->state != GTI2Closing))
    return GT2True;

  if (ArrayLength(connection->receiveFilters)) {
    if (!gti2ReceiveFilterCallback(connection, 0, message, len, GT2False))
      return GT2False;
    return GT2True;
  }

  if (!gti2ReceivedCallback(connection, message, len, GT2False))
    return GT2False;

  return GT2True;
}

GT2Bool gti2HandleMessage(GT2Socket socket, GT2Byte* message, int len,
                          unsigned int ip, unsigned short port) {
  GT2Bool magic;
  GT2Byte* msgPtr;
  int msgLen;
  GT2Connection connection;
  GT2Bool handled;
  GT2Result result;
  GTI2MessageType type;

  msgPtr = message + socket->protocolOffset;
  msgLen = len - socket->protocolOffset;

  connection = gti2SocketFindConnection(socket, ip, port);

  if (socket->receiveDumpCallback) {
    if (!gti2DumpCallback(socket, connection, ip, port, GT2False, message, len,
                          GT2False))
      return GT2False;
  }

  magic = GT2False;
  if (msgLen > GTI2_MAGIC_STRING_LEN) {
    if (memcmp(msgPtr, GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN) == 0)
      magic = GT2True;
  }

  if (!connection) {
    if (!gti2UnrecognizedMessageCallback(socket, ip, port, message, len,
                                         &handled))
      return GT2False;
    if (handled)
      return GT2True;

    if (!magic || (msgPtr[GTI2_MAGIC_STRING_LEN] != GTI2MsgClientChallenge)) {
      if (!magic || (msgPtr[GTI2_MAGIC_STRING_LEN] != GTI2MsgClosed)) {
        if (!gti2SendClosedOnSocket(socket, ip, port))
          return GT2False;
      }
      return GT2True;
    }

    if (!socket->connectAttemptCallback)
      return GT2True;

    result = gti2NewIncomingConnection(socket, &connection, ip, port);
    if (result != GT2Success) {
      if (result != GT2DuplicateAddress) {
        if (!gti2SendClosedOnSocket(socket, ip, port))
          return GT2False;
      }
      return GT2True;
    }
  }

  if (connection->state == GTI2Closed) {
    if (!magic || (msgPtr[GTI2_MAGIC_STRING_LEN] != GTI2MsgClosed)) {
      if (!gti2SendClosed(connection))
        return GT2False;
    }
    return GT2True;
  }

  if (magic && (msgLen >= (GTI2_MAGIC_STRING_LEN * 2)) &&
      (memcmp(msgPtr + GTI2_MAGIC_STRING_LEN, GTI2_MAGIC_STRING,
              GTI2_MAGIC_STRING_LEN) == 0)) {
    magic = GT2False;
    len -= GTI2_MAGIC_STRING_LEN;
    message[3] = message[1];
    message[2] = message[0];
    message = msgPtr;
    msgPtr = message + socket->protocolOffset;
  }

  if (!magic) {
    if (connection->state < GTI2Connected) {
      if (!gti2UnrecognizedMessageCallback(socket, ip, port, message, len,
                                           &handled))
        return GT2False;
    } else {
      if (!gti2HandleAppUnreliable(connection, message, len))
        return GT2False;
    }
    return GT2True;
  }

  type = (GTI2MessageType)msgPtr[GTI2_MAGIC_STRING_LEN];
  if (gti2IsReliableMessage(type)) {
    if (!gti2HandleReliableMessage(connection, type, message, len))
      return GT2False;
    return GT2True;
  }

  if (!gti2HandleUnreliableMessage(connection, type, message, len))
    return GT2False;
  return GT2True;
}

GT2Bool gti2HandleConnectionReset(GT2Socket socket, unsigned int ip,
                                  unsigned short port) {
  GT2Connection connection;

  connection = gti2SocketFindConnection(socket, ip, port);

  if (socket->receiveDumpCallback) {
    if (!gti2DumpCallback(socket, connection, ip, port, GT2True, NULL, 0,
                          GT2False))
      return GT2False;
  }

  if (!connection)
    return GT2True;

  if (connection->state == GTI2AwaitingServerChallenge) {
    if (!connection->timeout ||
        ((current_time() - connection->startTime) < connection->timeout))
      return GT2True;

    if (!gti2CloseConnectionOnError(connection, GT2TimedOut, GT2RemoteClose))
      return GT2False;
  } else {
    if (!gti2CloseConnectionOnError(connection, GT2Rejected, GT2RemoteClose))
      return GT2False;
  }

  return GT2True;
}

GT2Bool gti2HandleHostUnreachable(GT2Socket socket, unsigned int ip,
                                  unsigned short port, GT2Bool send) {
  GT2Connection connection;

  connection = gti2SocketFindConnection(socket, ip, port);

  if (socket->receiveDumpCallback) {
    if (!gti2DumpCallback(socket, connection, ip, port, GT2True, NULL, 0, send))
      return GT2False;
  }

  if (!connection)
    return GT2True;

  if (!gti2CloseConnectionOnError(connection, GT2TimedOut, GT2RemoteClose))
    return GT2False;

  return GT2True;
}

#pragma push
// Keep the inlined host-unreachable result as branches in this loop.
#pragma opt_generateconditionalassignments off
GT2Bool gti2ReceiveMessages(GT2Socket socket) {
  static GT2Byte buffer[4096];
  SOCKADDR_IN address;
  int addressLen;
  int rcode;
  gsi_time startTime;

  startTime = current_time();

  while (CanReceiveOnSocket(socket->socket)) {
    addressLen = sizeof(SOCKADDR_IN);
    rcode = recvfrom(socket->socket, (char*)buffer, sizeof(buffer), 0,
                     (SOCKADDR*)&address, &addressLen);
    if (gsiSocketIsError(rcode)) {
      rcode = GOAGetLastError(socket->socket);
      if (rcode == WSAECONNRESET) {
        if (!gti2HandleConnectionReset(socket, address.sin_addr.s_addr,
                                       ntohs(address.sin_port)))
          return GT2False;
      } else if (rcode == WSAEHOSTUNREACH) {
        if (!gti2HandleHostUnreachable(socket, address.sin_addr.s_addr,
                                       ntohs(address.sin_port), GT2False))
          return GT2False;
      } else if (rcode != WSAEMSGSIZE) {
        gti2SocketError(socket);
        return GT2False;
      }
    } else {
      if (!gti2HandleMessage(socket, buffer, rcode, address.sin_addr.s_addr,
                             ntohs(address.sin_port)))
        return GT2False;
    }

    if ((int)(current_time() - startTime) >= 1000)
      break;
  }

  return GT2True;
}

#pragma pop

static GT2Bool gti2AddOutgoingBufferMessage(GT2Connection connection, int len,
                                            unsigned short serialNumber) {
  GTI2OutgoingBufferMessage message;
  int oldLen;

  memset(&message, 0, sizeof(GTI2OutgoingBufferMessage));
  message.start = connection->outgoingBuffer.len;
  message.len = len;
  message.serialNumber = serialNumber;
  message.lastSend = current_time();

  oldLen = ArrayLength(connection->outgoingBufferMessages);
  ArrayAppend(connection->outgoingBufferMessages, &message);

  return (ArrayLength(connection->outgoingBufferMessages) == (oldLen + 1));
}

static GT2Bool gti2BeginReliableMessage(GT2Connection connection,
                                        GTI2MessageType type, int len,
                                        GT2Bool* overflow) {
  unsigned short payloadLen;

  payloadLen = (unsigned short)(len - connection->socket->protocolOffset);

  if (gti2GetBufferFreeSpace(&connection->outgoingBuffer) < len) {
    if (!gti2OutOfMemoryError(connection))
      return GT2False;
    *overflow = GT2True;
    return GT2True;
  }

  if (!gti2AddOutgoingBufferMessage(connection, len,
                                    connection->serialNumber)) {
    if (!gti2OutOfMemoryError(connection))
      return GT2False;
    *overflow = GT2True;
    return GT2True;
  }

  if (connection->socket->protocolType == GTI2VdpProtocol) {
    gti2BufferWriteData(&connection->outgoingBuffer,
                        (const GT2Byte*)&payloadLen,
                        connection->socket->protocolOffset);
  }

  gti2BufferWriteData(&connection->outgoingBuffer,
                      (const GT2Byte*)GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN);
  gti2BufferWriteByte(&connection->outgoingBuffer, (GT2Byte)type);
  gti2BufferWriteUShort(&connection->outgoingBuffer,
                        connection->serialNumber++);
  gti2BufferWriteUShort(&connection->outgoingBuffer,
                        connection->expectedSerialNumber);

  *overflow = GT2False;
  return GT2True;
}

GT2Bool gti2SendAppReliable(GT2Connection connection, const GT2Byte* message,
                            int len) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(connection, GTI2MsgAppReliable,
                                len + GTI2_RELIABLE_HEADER_LEN, &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  gti2BufferWriteData(&connection->outgoingBuffer, message, len);

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendClientChallenge(GT2Connection connection,
                                const char challenge[GTI2_CHALLENGE_LEN]) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgClientChallenge,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN +
              GTI2_CHALLENGE_LEN,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  gti2BufferWriteData(&connection->outgoingBuffer, (const GT2Byte*)challenge,
                      GTI2_CHALLENGE_LEN);

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendServerChallenge(GT2Connection connection,
                                const char response[GTI2_RESPONSE_LEN],
                                const char challenge[GTI2_CHALLENGE_LEN]) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgServerChallenge,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN +
              GTI2_RESPONSE_LEN + GTI2_CHALLENGE_LEN,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  gti2BufferWriteData(&connection->outgoingBuffer, (const GT2Byte*)response,
                      GTI2_RESPONSE_LEN);
  gti2BufferWriteData(&connection->outgoingBuffer, (const GT2Byte*)challenge,
                      GTI2_CHALLENGE_LEN);

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  connection->challengeTime = connection->lastSend;

  return GT2True;
}

GT2Bool gti2SendClientResponse(GT2Connection connection,
                               const char response[GTI2_RESPONSE_LEN],
                               const char* message, int len) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgClientResponse,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN +
              GTI2_RESPONSE_LEN + len,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  gti2BufferWriteData(&connection->outgoingBuffer, (const GT2Byte*)response,
                      GTI2_RESPONSE_LEN);
  gti2BufferWriteData(&connection->outgoingBuffer, (const GT2Byte*)message,
                      len);

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendAccept(GT2Connection connection) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgAccept,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendReject(GT2Connection connection, const GT2Byte* message,
                       int len) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgReject,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN + len,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  gti2BufferWriteData(&connection->outgoingBuffer, message, len);

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendClose(GT2Connection connection) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgClose,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendKeepAlive(GT2Connection connection) {
  GT2Bool overflow;

  if (!gti2BeginReliableMessage(
          connection, GTI2MsgKeepAlive,
          connection->socket->protocolOffset + GTI2_RELIABLE_HEADER_LEN,
          &overflow))
    return GT2False;
  if (overflow)
    return GT2True;

  if (!gti2FinishReliableMessage(connection))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendAppUnreliable(GT2Connection connection, const GT2Byte* message,
                              int len) {
  int totalLen;
  GT2Byte* start;

  if ((len < GTI2_MAGIC_STRING_LEN) ||
      (memcmp(message + connection->socket->protocolOffset, GTI2_MAGIC_STRING,
              GTI2_MAGIC_STRING_LEN) != 0)) {
    if (!gti2ConnectionSendData(connection, message, len))
      return GT2False;
    return GT2True;
  }

  totalLen = len + GTI2_MAGIC_STRING_LEN;
  if (gti2GetBufferFreeSpace(&connection->outgoingBuffer) < totalLen)
    return GT2True;

  start = connection->outgoingBuffer.buffer + connection->outgoingBuffer.len;

  if (connection->socket->protocolType == GTI2VdpProtocol) {
    gti2BufferWriteData(&connection->outgoingBuffer, message, 2);
  }

  gti2BufferWriteData(&connection->outgoingBuffer,
                      (const GT2Byte*)GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN);
  gti2BufferWriteData(&connection->outgoingBuffer,
                      message + connection->socket->protocolOffset,
                      len - connection->socket->protocolOffset);

  if (!gti2ConnectionSendData(connection, start, totalLen))
    return GT2False;

  gti2BufferShorten(&connection->outgoingBuffer, -1, totalLen);

  return GT2True;
}

static void gti2UShortToBuffer(GT2Byte* buffer, int pos, unsigned short s) {
  buffer[pos++] = (GT2Byte)((s >> 8) & 0xFF);
  buffer[pos] = (GT2Byte)(s & 0xFF);
}

GT2Bool gti2SendAck(GT2Connection connection) {
  GT2Byte message[GTI2_UNRELIABLE_HEADER_LEN + 2 + MAX_PROTOCOL_OFFSET];
  int len = 0;

  if (connection->socket->protocolType == GTI2VdpProtocol) {
    unsigned short payloadLen = 5;
    memcpy(message, &payloadLen, sizeof(short));
    len = 2;
  }

  memcpy(message + len, GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN);
  len += GTI2_MAGIC_STRING_LEN;
  message[len++] = GTI2MsgAck;
  gti2UShortToBuffer(message, len, connection->expectedSerialNumber);
  len += 2;

  if (!gti2ConnectionSendData(connection, message, len))
    return GT2False;

  connection->pendingAck = GT2False;

  return GT2True;
}

GT2Bool gti2SendNack(GT2Connection connection, unsigned short SNMin,
                     unsigned short SNMax) {
  GT2Byte message[GTI2_UNRELIABLE_HEADER_LEN + 4 + MAX_PROTOCOL_OFFSET];
  int len = 0;
  int next;

  if (connection->socket->protocolType == GTI2VdpProtocol) {
    unsigned short payloadLen = 7;
    memcpy(message, &payloadLen, sizeof(short));
    len = 2;
  }

  memcpy(message + len, GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN);
  len += GTI2_MAGIC_STRING_LEN;
  message[len++] = GTI2MsgNack;
  message[len] = (GT2Byte)((SNMin >> 8) & 0xFF);
  next = len + 1;
  len += 2;
  message[next] = (GT2Byte)(SNMin & 0xFF);
  if (SNMin != SNMax) {
    message[len] = (GT2Byte)((SNMax >> 8) & 0xFF);
    next = len + 1;
    len += 2;
    message[next] = (GT2Byte)(SNMax & 0xFF);
  }

  if (!gti2ConnectionSendData(connection, message, len))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendPong(GT2Connection connection, GT2Byte* message, int len) {
  message[GTI2_MAGIC_STRING_LEN] = GTI2MsgPong;

  return gti2ConnectionSendData(connection, message, len);
}

GT2Bool gti2SendClosedOnSocket(GT2Socket socket, unsigned int ip,
                               unsigned short port) {
  GT2Byte message[GTI2_UNRELIABLE_HEADER_LEN + MAX_PROTOCOL_OFFSET];
  int len = 0;

  if (socket->protocolType == GTI2VdpProtocol) {
    unsigned short payloadLen = 3;
    memcpy(message, &payloadLen, sizeof(short));
    len = 2;
  }

  memcpy(message + len, GTI2_MAGIC_STRING, GTI2_MAGIC_STRING_LEN);
  len += GTI2_MAGIC_STRING_LEN;
  message[len++] = GTI2MsgClosed;

  if (!gti2SocketSend(socket, ip, port, message, len))
    return GT2False;

  return GT2True;
}

GT2Bool gti2SendClosed(GT2Connection connection) {
  return gti2SendClosedOnSocket(connection->socket, connection->ip,
                                connection->port);
}

GT2Bool gti2ResendMessage(GT2Connection connection,
                          GTI2OutgoingBufferMessage* message) {
  GT2Byte* buffer;
  int pos;
  unsigned short esn;

  buffer = connection->outgoingBuffer.buffer;
  pos = message->start + connection->socket->protocolOffset +
        GTI2_MAGIC_STRING_LEN + 1 + 2;
  esn = connection->expectedSerialNumber;
  buffer[pos++] = (GT2Byte)((esn >> 8) & 0xFF);
  buffer[pos] = (GT2Byte)(esn & 0xFF);

  if (!gti2ConnectionSendData(
          connection, connection->outgoingBuffer.buffer + message->start,
          message->len))
    return GT2False;

  message->lastSend = connection->lastSend;

  if ((GTI2MessageType)connection->outgoingBuffer
          .buffer[message->start + connection->socket->protocolOffset +
                  GTI2_MAGIC_STRING_LEN] == GTI2MsgServerChallenge) {
    connection->challengeTime = connection->lastSend;
  }

  return GT2True;
}

GT2Bool gti2Send(GT2Connection connection, const GT2Byte* message, int len,
                 GT2Bool reliable) {
  if (reliable)
    return gti2SendAppReliable(connection, message, len);
  return gti2SendAppUnreliable(connection, message, len);
}
