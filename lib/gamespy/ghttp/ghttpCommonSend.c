#include "ghttpCommon.h"
#include "ghttpBuffer.h"

GHITrySendResult ghiTrySendThenBuffer(GHIConnection* connection,
                                      const char* buffer, int len) {
  int rcode = 0;

  if (connection->encryptor.mEngine != GHTTPEncryptionEngine_None &&
      connection->encryptor.mSessionEstablished == GHTTPTrue &&
      connection->encryptor.mEncryptOnBuffer == GHTTPTrue) {
    if (!ghiEncryptDataToBuffer(&connection->sendBuffer, buffer, len))
      return GHITrySendError;
    if (!ghiSendBufferedData(connection))
      return GHITrySendError;
    if (connection->sendBuffer.pos >= connection->sendBuffer.len) {
      ghiResetBuffer(&connection->sendBuffer);
      return GHITrySendSent;
    }
    return GHITrySendBuffered;
  }

  if (connection->sendBuffer.pos >= connection->sendBuffer.len) {
    rcode = ghiDoSend(connection, buffer, len);
    switch (rcode) {
    case -1:
      return GHITrySendError;
    case -2:
      rcode = 0;
      break;
    }
    if (rcode == len)
      return GHITrySendSent;
  }

  if (!ghiAppendDataToBuffer(&connection->sendBuffer, buffer + rcode, len - rcode))
    return GHITrySendError;

  return GHITrySendBuffered;
}
