#include "ghttpBuffer.h"
#include "ghttpCommon.h"
#include "ghttpConnection.h"

GHTTPBool ghiSendBufferedData(struct GHIConnection* connection) {
  int rcode;
  int writeFlag;
  int exceptFlag;

  do {
    if (connection->encryptor.mEngine == GHTTPEncryptionEngine_None ||
        connection->encryptor.mEncryptOnBuffer == GHTTPTrue) {
      rcode = GSISocketSelect(connection->socket, NULL, &writeFlag, &exceptFlag);
      if (gsiSocketIsError(rcode) || ((rcode == 1) && exceptFlag)) {
        connection->completed = GHTTPTrue;
        connection->result = GHTTPSocketFailed;
        if (gsiSocketIsError(rcode))
          connection->socketError = GOAGetLastError(connection->socket);
        else
          connection->socketError = 0;
        return GHTTPFalse;
      }
      if ((rcode < 1) || !writeFlag)
        return GHTTPTrue;
    }

    rcode = ghiDoSend(connection,
                      connection->sendBuffer.data + connection->sendBuffer.pos,
                      connection->sendBuffer.len - connection->sendBuffer.pos);
    switch (rcode) {
    case -1:
      return GHTTPFalse;
    case -2:
      return GHTTPTrue;
    }

    connection->sendBuffer.pos += rcode;
  } while (connection->sendBuffer.pos < connection->sendBuffer.len);

  return GHTTPTrue;
}
