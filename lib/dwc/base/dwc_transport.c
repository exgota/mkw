#include <dwc/common/dwc_error.h>
#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <string.h>

typedef void* GT2Connection;

extern BOOL DWC_isValidAid(u8 aid);
extern BOOL DWC_IsValidAid(u8 aid);
extern u8 DWC_GetMyAid(void);
extern int DWC_GetAidList(u8** aidList);
extern BOOL DWC_IsServerMyself(void);
extern BOOL DWC_CloseConnectionHard(u8 aid);
extern GT2Connection DWCi_GetGT2Connection(u8 aid);
extern u8 DWCi_GetConnectionAid(GT2Connection conn);
extern int gt2GetOutgoingBufferFreeSpace(GT2Connection conn);
extern void gt2Send(GT2Connection conn, const u8* msg, int len, BOOL reliable);
extern int DWCi_NodeInfoList_GetCount(void);
extern BOOL DWCi_IsServerChanging(void);
extern BOOL DWCi_IsBackupMine_800E6A8C(void);
extern void DWCi_SendServerPolling_800E6D90(BOOL flag);
extern u8 DWCi_GetServerOrSubServerAID(void);
extern void* DWCi_NodeInfoList_GetNodeInfoForIndex(int idx);
extern void DWCi_ProcessMatchSynPacket(u8 aid, u16 type, const u8* buf);
extern void DWCi_HandleGT2UnreliableMatchCommandMessage(const u8* buf, int len);
extern void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size);

typedef void (*DWCUserSendCallback)(int size, u8 aid);
typedef void (*DWCUserRecvCallback)(u8 aid, u8* buffer, int size);
typedef void (*DWCUserRecvTimeoutCallback)(u8 aid);
typedef void (*DWCUserPingCallback)(int latency, u8 aid);

typedef struct DWCTransportConnection {
  const u8* sendBuffer;       // 0x00
  u8* recvBuffer;             // 0x04
  s32 recvBufferSize;         // 0x08
  s32 sendingSize;            // 0x0C
  s32 recvingSize;            // 0x10
  s32 requestSendSize;        // 0x14
  s32 requestRecvSize;        // 0x18
  u8 sendState;               // 0x1C
  u8 recvState;               // 0x1D
  u8 lastRecvState;           // 0x1E
  u8 pad1f[3];                // 0x1F
  u16 lastRecvType;           // 0x22
  u32 pad24;                  // 0x24
  OSTime previousRecvTick;    // 0x28
  u32 recvTimeoutTime;        // 0x30
  u32 pad34;                  // 0x34
  OSTime lastKeepAliveTick;   // 0x38
} DWCTransportConnection;     // size 0x40

typedef struct DWCTransportInfo {
  DWCTransportConnection connections[32];         // 0x000
  DWCUserSendCallback sendCallback;               // 0x800
  DWCUserRecvCallback recvCallback;               // 0x804
  DWCUserRecvTimeoutCallback recvTimeoutCallback; // 0x808
  DWCUserPingCallback pingCallback;               // 0x80C
  u16 sendSplitMax;                               // 0x810
  u16 pad812;                                     // 0x812
  u32 keepAliveTimeout;                           // 0x814
} DWCTransportInfo;                               // size 0x818

typedef struct DWCTransportHeader {
  s32 size;     // 0x00
  u16 type;     // 0x04
  char magic[2];// 0x06
} DWCTransportHeader;

typedef struct DWCRelayHeader {
  char magic[3]; // 0x00
  u8 srcAid;     // 0x03
  u32 dstBitmap; // 0x04
} DWCRelayHeader;

typedef struct DWCNodeInfo {
  u8 pad[0x16];
  u8 aid;
} DWCNodeInfo;

static DWCTransportInfo* s_transInfo;
static inline u32 DWC_GetKeepAliveTimeout(void) {
  if (s_transInfo != NULL) {
    return s_transInfo->keepAliveTimeout;
  }
  return 0;
}

static inline u32 DWCi_Swap32(u32 x) {
  x = ((x >> 8) & 0x00FF00FFU) | ((x << 8) & 0xFF00FF00U);
  return (x >> 16) | (x << 16);
}

static inline u16 DWCi_Swap16(u16 x) {
  return (u16)((x >> 8) | (x << 8));
}

static inline int DWCi_GetOutgoingFreeSpace(u8 aid) {
  int space = gt2GetOutgoingBufferFreeSpace(DWCi_GetGT2Connection(aid)) - 0x207;
  return space > 0 ? space : 0;
}

static int DWCi_GetSendHeaderSize(int type) {
  switch (type) {
  case 1:
    return 0x24;
  case 2:
    return 0x0C;
  case 3: {
    int n = DWCi_NodeInfoList_GetCount() - 1;
    if (n == 0) {
      return 0x10;
    }
    return n * 0x18 + 0x10;
  }
  default:
    return 0x08;
  }
}

static inline BOOL DWCi_IsSendableReliable(u8 aid, int type) {
  int freeSpace;
  if (DWCi_IsError() || !DWC_isValidAid(aid)) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "aid %d is unavailable.\n", aid);
    return FALSE;
  }

  if ((s32)s_transInfo->connections[aid].sendState == 1) {
    DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
               "+++ Cannot send to %d from %d (busy)\n", aid, DWC_GetMyAid());
    return FALSE;
  }

  freeSpace = DWCi_GetOutgoingFreeSpace(aid);
  if (freeSpace < DWCi_GetSendHeaderSize(type)) {
    DWC_Printf(
        DWC_REPORTFLAG_SEND_INFO,
        "+++ Cannot send to %d from %d (outgoing buffer is not enough) %d < %d\n",
        aid, DWC_GetMyAid(), freeSpace, DWCi_GetSendHeaderSize(type));
    return FALSE;
  }

  return TRUE;
}

static inline void DWCi_MakeHeader(DWCTransportHeader* header, s32 size, u16 type) {
  strncpy(header->magic, "DT", 2);
  header->type = DWCi_Swap16(type);
  header->size = (s32)DWCi_Swap32((u32)size);
}

static inline u16 DWCi_GetHeaderType(const u8* buf) {
  DWCTransportHeader header;
  DWCi_Np_CPUCopyFast(&header, buf, sizeof(DWCTransportHeader));
  if (memcmp(header.magic, "DT", 2) == 0) {
    return (u16)((header.type >> 8) | (header.type << 8));
  }
  return 0;
}

void DWCi_SendUnreliable(u8 srcAid, u8 dstAid, const u8* buf, s32 size, BOOL addHeader);
void DWCs_HandleReliableMessage(GT2Connection conn, const u8* buf, s32 size);
void DWCs_HandleUnreliableMessage(GT2Connection conn, const u8* buf, s32 size);

BOOL DWCi_SendReliable(int type, u8 aid, const u8* buffer, s32 size) {
  DWCTransportConnection* conn = &s_transInfo->connections[aid];
  DWCTransportHeader header;
  s32 sendSize;

  if (!DWCi_IsSendableReliable(aid, type)) {
    return FALSE;
  }

  conn->sendState = 1;
  conn->sendBuffer = buffer;
  conn->sendingSize = 0;
  conn->requestSendSize = size;

  DWCi_MakeHeader(&header, size, (u16)type);
  gt2Send(DWCi_GetGT2Connection(aid), (const u8*)&header, sizeof(header), TRUE);

  sendSize = size;
  if (sendSize > s_transInfo->sendSplitMax) {
    sendSize = s_transInfo->sendSplitMax;
  }

  if (sendSize > DWCi_GetOutgoingFreeSpace(aid)) {
    return TRUE;
  }

  gt2Send(DWCi_GetGT2Connection(aid), buffer, sendSize, TRUE);
  conn->sendingSize += sendSize;
  if (conn->sendingSize == conn->requestSendSize) {
    conn->sendState = 0;
    conn->sendBuffer = NULL;
    conn->sendingSize = 0;
    conn->requestSendSize = 0;
  }
  return TRUE;
}

BOOL DWC_SendUnreliable(u8 aid, const u8* buffer, s32 size) {
  if (DWCi_IsError()) {
    return FALSE;
  }

  if (!DWC_IsValidAid(aid)) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "aid %d is now unavailable.\n", aid);
    return FALSE;
  }

  if (size > (s32)s_transInfo->sendSplitMax - 8) {
    DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
               "+++ SendUnreliable size is too large ( %d > %d )\n", size,
               (s32)s_transInfo->sendSplitMax - 8);
    return FALSE;
  }

  DWCi_SendUnreliable(DWC_GetMyAid(), aid, buffer, size, TRUE);
  if (s_transInfo->sendCallback != NULL) {
    s_transInfo->sendCallback(size, aid);
  }
  return TRUE;
}

BOOL DWC_Ping(u8 aid) {
  GT2Connection conn = DWCi_GetGT2Connection(aid);
  if (conn == NULL) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "DWC_Ping:not connected yet:%d\n", aid);
    return FALSE;
  }
  return TRUE;
}

BOOL DWC_SetRecvBuffer(u8 aid, u8* buffer, s32 size) {
  DWCTransportConnection* conn = &s_transInfo->connections[aid];
  conn->recvBuffer = buffer;
  conn->recvBufferSize = size;
  conn->recvState = 1;
  conn->recvingSize = 0;
  conn->requestRecvSize = 0;
  return TRUE;
}

BOOL DWC_SetUserRecvCallback(DWCUserRecvCallback callback) {
  if (s_transInfo == NULL) {
    return FALSE;
  }
  s_transInfo->recvCallback = callback;
  return TRUE;
}

BOOL DWC_SetSendSplitMax(u32 timeout) {
  if (s_transInfo == NULL || timeout == 0) {
    return FALSE;
  }
  s_transInfo->keepAliveTimeout = timeout;
  return TRUE;
}

void DWCi_InitTransport(DWCTransportInfo* info) {
  s_transInfo = info;
  memset(info, 0, sizeof(DWCTransportInfo));
  s_transInfo->sendSplitMax = 1465;
  DWC_SetSendSplitMax(20000);
}

void DWCi_RecvCallback(GT2Connection conn, const u8* message, s32 len, BOOL reliable) {
  u8 aid;
  if (s_transInfo == NULL) {
    return;
  }

  if (message == NULL || len == 0) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "Recv NULL message %x, size = %d\n",
               message, len);
    return;
  }

  aid = DWCi_GetConnectionAid(conn);
  if (aid < 32 && aid != DWC_GetMyAid()) {
    s_transInfo->connections[aid].lastKeepAliveTick = OSGetTime();
  }

  if (reliable) {
    DWCs_HandleReliableMessage(conn, message, len);
  } else {
    DWCs_HandleUnreliableMessage(conn, message, len);
  }
}

void DWCi_PingCallback(GT2Connection conn, int latency) {
  if (s_transInfo->pingCallback != NULL) {
    u8 aid = DWCi_GetConnectionAid(conn);
    s_transInfo->pingCallback(latency, aid);
  }
}

static inline void DWCi_CheckRecvTimeout(u8 aid) {
  OSTime cur = OSGetTime();
  DWCTransportConnection* conn = &s_transInfo->connections[aid];
  if (s_transInfo->recvTimeoutCallback != NULL && conn->recvTimeoutTime != 0) {
    u32 elapsed = (u32)((cur - conn->previousRecvTick) / (OS_TIMER_CLOCK / 1000));
    if (elapsed > conn->recvTimeoutTime) {
      DWC_Printf(
          DWC_REPORTFLAG_RECV_INFO,
          "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
          aid, elapsed, conn->recvTimeoutTime);
      s_transInfo->recvTimeoutCallback(aid);
      conn->previousRecvTick = cur;
    }
  }
}

void DWCi_TransportProcess_800E8950(void) {
  u8* aidList;
  int aidNum;
  OSTime now;
  u64 timeout; // Keep the wide local for MWCC, compare milliseconds as u32.
  int i;

  if (s_transInfo == NULL) {
    return;
  }

  aidNum = DWC_GetAidList(&aidList);
  now = OSGetTime();
  timeout = DWC_GetKeepAliveTimeout();

  if (DWC_IsServerMyself() || (DWCi_IsServerChanging() && DWCi_IsBackupMine_800E6A8C())) {
    for (i = 0; i < aidNum; i++) {
      u8 aid = aidList[i];
      if (aid != DWC_GetMyAid()) {
        OSTime last = s_transInfo->connections[aid].lastKeepAliveTick;
        u32 elapsed = (u32)((now - last) / (OS_TIMER_CLOCK / 1000));
        if (elapsed > (u32)timeout) {
          DWC_Printf(
              DWC_REPORTFLAG_RECV_INFO,
              "shutdown client: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
              aid, elapsed, last);
          DWC_CloseConnectionHard(aid);
          DWCi_SendServerPolling_800E6D90(TRUE);
        }
      }
    }
  } else {
    u8 svAid = DWCi_GetServerOrSubServerAID();
    if (svAid != 0xFF && svAid != DWC_GetMyAid()) {
      OSTime last = s_transInfo->connections[svAid].lastKeepAliveTick;
      u32 elapsed = (u32)((now - last) / (OS_TIMER_CLOCK / 1000));
      if (elapsed > (u32)timeout) {
        DWC_Printf(
            DWC_REPORTFLAG_RECV_INFO,
            "shutdown server: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
            svAid, elapsed, last);
        DWC_CloseConnectionHard(svAid);
      }
    }
  }

  for (i = 0; i < aidNum; i++) {
    u8 aid = aidList[i];
    if (DWC_IsValidAid(aid)) {
      DWCi_CheckRecvTimeout(aid);
    }
    if (aid != DWC_GetMyAid()) {
      DWCTransportConnection* conn = &s_transInfo->connections[aid];
      if ((s32)conn->sendState == 1) {
        s32 sendSize = conn->requestSendSize - conn->sendingSize;
        s32 freeSpace;
        if (sendSize > s_transInfo->sendSplitMax) {
          sendSize = s_transInfo->sendSplitMax;
        }
        freeSpace = DWCi_GetOutgoingFreeSpace(aid);
        if (freeSpace < sendSize) {
          DWC_Printf(
              DWC_REPORTFLAG_SEND_INFO,
              "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n",
              aid, freeSpace, sendSize);
        } else {
          const u8* buf = conn->sendBuffer + conn->sendingSize;
          GT2Connection gt2 = DWCi_GetGT2Connection(aid);
          gt2Send(gt2, buf, sendSize, TRUE);
          conn->sendingSize += sendSize;
          if (conn->sendingSize == conn->requestSendSize) {
            s32 reqSize = conn->requestSendSize;
            conn->sendState = 0;
            conn->sendBuffer = NULL;
            conn->sendingSize = 0;
            conn->requestSendSize = 0;
            if (s_transInfo->sendCallback != NULL) {
              s_transInfo->sendCallback(reqSize, aid);
            }
          }
        }
      }
    }
  }
}

void DWCi_ClearTransConnection(u8 aid) {
  if (s_transInfo == NULL) {
    return;
  }
  s_transInfo->connections[aid].sendingSize = 0;
  s_transInfo->connections[aid].recvingSize = 0;
  s_transInfo->connections[aid].requestSendSize = 0;
  s_transInfo->connections[aid].requestRecvSize = 0;
  s_transInfo->connections[aid].sendState = 0;
  if (s_transInfo->connections[aid].recvState != 0) {
    s_transInfo->connections[aid].recvState = 1;
  }
  s_transInfo->connections[aid].lastRecvType = 0;
}

void DWCi_ShutdownTransport(void) {
  s_transInfo = NULL;
}

void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid) {
  s_transInfo->connections[aid].lastKeepAliveTick = OSGetTime();
}

void DWCi_SendUnreliable(u8 srcAid, u8 dstAid, const u8* buf, s32 size, BOOL addHeader) {
  BOOL relay = FALSE;
  GT2Connection conn = DWCi_GetGT2Connection(dstAid);

  if (conn == NULL) {
    if (!DWC_IsServerMyself()) {
      DWCNodeInfo* svNode = (DWCNodeInfo*)DWCi_NodeInfoList_GetNodeInfoForIndex(0);
      conn = DWCi_GetGT2Connection(svNode->aid);
      if (conn == NULL) {
        DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
                   "+++ drop relay unreliable data. (aid %d->%d)\n", srcAid,
                   dstAid);
        DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
                   "+++ sv gt2Connection is NULL.(sv aid:%d myaid:%d)\n",
                   svNode->aid, DWC_GetMyAid());
        return;
      }
      DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
                 "+++ forward unreliable. sent(aid %d->%d)\n", srcAid, dstAid);
      relay = TRUE;
    } else {
      DWC_Printf(DWC_REPORTFLAG_SEND_INFO,
                 "+++ drop relay unreliable data. (aid %d->%d)\n", srcAid,
                 dstAid);
      return;
    }
  }

  if (addHeader == TRUE && relay == TRUE) {
    DWCRelayHeader* relayBuf =
        (DWCRelayHeader*)DWC_Alloc(DWC_ALLOCTYPE_BASE, (u32)(size + 8));
    if (relayBuf == NULL) {
      return;
    }
    strncpy(relayBuf->magic, "\x46\xFC\x57", 3);
    relayBuf->srcAid = srcAid;
    relayBuf->dstBitmap = DWCi_Swap32(1U << dstAid);
    DWCi_Np_CPUCopyFast((u8*)relayBuf + sizeof(DWCRelayHeader), buf, size);
    gt2Send(conn, (const u8*)relayBuf, size + sizeof(DWCRelayHeader), FALSE);
    if (relayBuf != NULL) {
      DWC_Free(DWC_ALLOCTYPE_BASE, relayBuf, 0);
    }
  } else {
    gt2Send(conn, buf, size, FALSE);
  }
}

void DWCi_SendUnreliableRelayUnused(void) {
  DWC_Printf(DWC_REPORTFLAG_WARNING, "server is now unavailable.\n");
}

static inline void DWCi_RecvHeader(u8 aid, const u8* buf) {
  DWCTransportConnection* c = &s_transInfo->connections[aid];
  s32 htype;
  c->lastRecvState = c->recvState;
  htype = DWCi_GetHeaderType(buf);
  switch (htype) {
  case 1:
  case 2:
  case 3:
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Received system header(%d).\n", htype);
    c->recvState = 2;
    break;
  default:
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "+++ Invalid header from aid %d\n", aid);
    break;
  }
  c->lastRecvType = (u16)htype;
}

void DWCs_HandleReliableMessage(GT2Connection conn, const u8* buf, s32 size) {
  u8 aid = DWCi_GetConnectionAid(conn);
  (void)size;

  switch (s_transInfo->connections[aid].recvState) {
  case 0: {
    u16 type = DWCi_GetHeaderType(buf);
    if (type >= 1 && type < 4) {
      DWCi_RecvHeader(aid, buf);
    } else {
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "+++ Recv buffer is not set\n");
    }
    break;
  }
  case 1:
    DWCi_RecvHeader(aid, buf);
    break;
  case 2: {
    DWCTransportConnection* c = &s_transInfo->connections[aid];
    c->recvState = c->lastRecvState;
    switch (c->lastRecvType) {
    case 1:
    case 2:
    case 3:
      DWCi_ProcessMatchSynPacket(aid, c->lastRecvType, buf);
      break;
    default:
      break;
    }
    break;
  }
  default:
    DWC_Printf(DWC_REPORTFLAG_ERROR, "Recv error (state is %d).\n",
               s_transInfo->connections[aid].recvState);
    DWCi_SetError(6, -97610);
    break;
  }
}

void DWCs_HandleUnreliableMessage(GT2Connection conn, const u8* buf, s32 size) {
  DWCTransportConnection* tconn;
  u8 tmp = DWCi_GetConnectionAid(conn);
  u8 aid;
  BOOL isRelay = FALSE;
  BOOL forMe = FALSE;

  if (tmp == 0xFF) {
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
               "+++ Invalid connection. has no DWCConnectionInfo\n");
    DWCi_SetError(6, -97640);
    return;
  }
  aid = tmp;

  if ((u32)size >= 20 && strncmp((const char*)buf, "\xBB\x49\xCC\x4D", 4) == 0) {
    DWCi_HandleGT2UnreliableMatchCommandMessage(buf, size);
    return;
  }

  if (size >= 8 && memcmp(buf, "\x46\xFC\x57", 3) == 0) {
    isRelay = TRUE;
  }

  if (isRelay == TRUE) {
    const DWCRelayHeader* hdr = (const DWCRelayHeader*)buf;
    u32 bitmap;
    aid = hdr->srcAid;
    bitmap = DWCi_Swap32(hdr->dstBitmap);
    if (!DWC_IsServerMyself()) {
      if (bitmap & (1U << DWC_GetMyAid())) {
        forMe = TRUE;
      } else {
        return;
      }
    } else {
      u32 i;
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                 "+++ fwd received unreliable. sent(aid %d->%08x)\n", aid,
                 bitmap);
      for (i = 0; i < 32; i++) {
        if (bitmap & (1U << (u8)i)) {
          if ((u8)i == DWC_GetMyAid()) {
            forMe = TRUE;
          } else {
            DWCi_SendUnreliable(aid, (u8)i, buf, size, FALSE);
          }
        }
      }
    }
    if (!forMe) {
      return;
    }
  }

  tconn = &s_transInfo->connections[aid];
  if (isRelay == TRUE) {
    buf += 8;
    size -= 8;
  }

  if (tconn->recvBuffer != NULL && tconn->recvBufferSize >= size) {
    DWCi_Np_CPUCopyFast(tconn->recvBuffer, buf, size);
  } else {
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
               "Recv data size is too large (%d > %d)\n", size,
               tconn->recvBufferSize);
    return;
  }

  if (s_transInfo->recvCallback != NULL) {
    s_transInfo->recvCallback(aid, tconn->recvBuffer, size);
  }

  if (s_transInfo->recvTimeoutCallback != NULL && tconn->recvTimeoutTime != 0) {
    tconn->previousRecvTick = OSGetTime();
  }
}
