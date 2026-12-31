#include <ctype.h>
#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void* GT2Socket;
typedef void* GT2Connection;
typedef void* GPConnection;

typedef struct DWCAccLoginId {
  u32 id_data;
  u32 userid_lo32;
  u32 playerid;
} DWCAccLoginId;

typedef struct DWCAccFriendData {
  u32 id_data;
  u32 userid_lo32;
  u32 playerid;
} DWCAccFriendData;

typedef struct DWCAccUserData {
  s32 size;
  DWCAccLoginId pseudo;
  DWCAccLoginId authentic;
  s32 gs_profile_id;
  s32 flag;
  u32 gamecode;
  u8 reserved[20];
  u32 crc32;
} DWCAccUserData;

typedef struct GPBuddyStatus {
  s32 profile;
  s32 status;
  char statusString[256];
  char locationString[256];
  u32 ip;
  s32 port;
  s32 quietModeFlags;
} GPBuddyStatus;

typedef struct GPErrorArg {
  s32 result;
  s32 errorCode;
  char* errorString;
  s32 fatal;
} GPErrorArg;

typedef struct GPRecvBuddyMessageArg {
  s32 profile;
  u32 date;
  char* message;
} GPRecvBuddyMessageArg;

typedef struct DWCConnectionInfo {
  u8 index;
  u8 aid;
  u16 pad;
  u32 profileID;
} DWCConnectionInfo;

typedef struct DWCNodeInfo {
  s32 profileId;        // 0x00
  u32 publicip;         // 0x04
  u32 localip;          // 0x08
  u16 publicport;       // 0x0C
  u16 localport;        // 0x0E
  u32 gt2Ip;            // 0x10
  u16 gt2Port;          // 0x14
  u8 aid;               // 0x16
  u8 hasPrivateAddress; // 0x17
  u32 nnTryTime;        // 0x18
  u32 pad_1C;           // 0x1C
  OSTime nextTryTime;   // 0x20
  u8 userData[4];       // 0x28
  u32 pad_2C;           // 0x2C
} DWCNodeInfo;          // size 0x30

typedef struct GT2ConnectionCallbacks {
  void (*connected)(GT2Connection conn, s32 result, const char* msg, s32 len);
  void (*received)(GT2Connection conn, u8* msg, s32 len, s32 reliable);
  void (*closed)(GT2Connection conn, s32 reason);
  void (*ping)(GT2Connection conn, s32 latency);
} GT2ConnectionCallbacks;

typedef void (*DWCLoginCallback)(int error, int profileID, void* param);
typedef void (*DWCUpdateServersCallback)(int error, BOOL isChanged,
                                         void* param);
typedef void (*DWCFriendStatusCallback)(int index, u8 status,
                                        const char* statusString, void* param);
typedef void (*DWCDeleteFriendListCallback)(int deletedIndex, int srcIndex,
                                            void* param);
typedef void (*DWCMatchedCallback)(int error, BOOL cancel, void* param);
typedef void (*DWCMatchedSCCallback)(int error, BOOL cancel, BOOL self,
                                     BOOL isServer, int index, void* param);
typedef void (*DWCNewClientCallback)(int index, void* param);
typedef void (*DWCEvalPlayerCallback)(int index, void* param);
typedef void (*DWCConnectionClosedCallback)(int error, BOOL isLocal,
                                            BOOL isServer, u8 aid, int index,
                                            void* param);
typedef void (*GPCallback)(GPConnection* connection, void* arg, void* param);

typedef struct DWCLoginControl {
  void** pGpObj;              // 0x000
  s32 state;                  // 0x004
  s32 productID;              // 0x008
  u32 gamecode;               // 0x00C
  const u16* playerName;      // 0x010
  DWCLoginCallback callback;  // 0x014
  void* param;                // 0x018
  DWCAccUserData* userdata;   // 0x01C
  void* bmwork;               // 0x020
  void* http;                 // 0x024
  OSTime startTick;           // 0x028
  u32 connectFlag;            // 0x030
  u32 pad_34;                 // 0x034
  OSTime connectTick;         // 0x038
  DWCAccLoginId tempLoginId;  // 0x040
  char authToken[256];        // 0x04C
  char partnerChallenge[256]; // 0x14C
  char username[28];          // 0x24C
} DWCLoginControl;            // size 0x268

typedef struct DWCFriendControl {
  u8 data[0x60];
} DWCFriendControl;

typedef struct DWCMatchControl {
  u8 pad_000[0x00D];            // 0x000 (0x360)
  u8 scBlockFlag;               // 0x00D (0x36D)
  u8 pad_00E[2];                // 0x00E (0x36E)
  void* qr2Obj;                 // 0x010 (0x370)
  volatile u8 qr2MatchType;     // 0x014 (0x374)
  volatile u8 matchType;        // 0x015 (0x375)
  u8 serverState;               // 0x016 (0x376)
  u8 pad_017[5];                // 0x017 (0x377)
  u32 qr2NNMatchBitmap;         // 0x01C (0x37C)
  u8 pad_020[0x0C];             // 0x020 (0x380)
  u8 serverAid;                 // 0x02C (0x38C)
  u8 pad_02D;                   // 0x02D (0x38D)
  u8 qr2ShutdownFlag;           // 0x02E (0x38E)
  u8 pad_02F;                   // 0x02F (0x38F)
  s32 nodeCount;                // 0x030 (0x390)
  u32 pad_034;                  // 0x034 (0x394)
  DWCNodeInfo nodeList[32];     // 0x038 (0x398..0x998)
  u32 tempProfileId;            // 0x638 (0x998)
  u8 pad_63C[0xA0];             // 0x63C (0x99C..0xA3C)
  void* sbObj;                  // 0x6DC (0xA3C)
  u8 pad_6E0[0x3C];             // 0x6E0 (0xA40..0xA7C)
  s32 state;                    // 0x71C (0xA7C)
  u8 pad_720[0x58];             // 0x720 (0xA80..0xAD8)
  s32 myProfileId;              // 0x778 (0xAD8)
  u8 pad_77C[0x110];            // 0x77C (0xADC..0xBEC)
  u32 serverDownBaseBitmap;     // 0x88C (0xBEC)
  u8 pad_890[5];                // 0x890 (0xBF0)
  u8 suspendFlag;               // 0x895 (0xBF5)
  u8 pad_896[2];                // 0x896 (0xBF6)
  OSTime svTick;                // 0x898 (0xBF8)
  u8 pad_8A0[0x20];             // 0x8A0 (0xC00..0xC20)
} DWCMatchControl;              // size 0x8C0

typedef struct DWCTransportInfo {
  u8 data[0x818];
} DWCTransportInfo;

typedef struct DWCFriendsMatchControl {
  GT2Socket gt2Socket;                         // 0x000
  GT2ConnectionCallbacks gt2Callbacks;         // 0x004
  s32 gt2SendBufSize;                          // 0x014
  s32 gt2RecvBufSize;                          // 0x018
  GPConnection gpObj;                          // 0x01C
  DWCAccUserData* userdata;                    // 0x020
  s32 state;                                   // 0x024
  s32 lastState;                               // 0x028
  u8 aid;                                      // 0x02C
  u8 ownCloseFlag;                             // 0x02D
  u16 pad_02E;                                 // 0x02E
  u16 playerName[26];                          // 0x030
  s32 profileID;                               // 0x064
  const char* gameName;                        // 0x068
  const char* secretKey;                       // 0x06C
  DWCLoginCallback loginCallback;              // 0x070
  void* loginParam;                            // 0x074
  DWCUpdateServersCallback updateServersCallback; // 0x078
  void* updateServersParam;                    // 0x07C
  DWCMatchedCallback matchedCallback;          // 0x080
  void* matchedParam;                          // 0x084
  DWCMatchedSCCallback matchedSCCallback;      // 0x088
  void* matchedSCParam;                        // 0x08C
  DWCConnectionClosedCallback closedCallback;  // 0x090
  void* closedParam;                           // 0x094
  DWCLoginControl logcnt;                      // 0x098
  DWCFriendControl friendcnt;                  // 0x300
  DWCMatchControl matchcnt;                    // 0x360
  DWCTransportInfo transinfo;                  // 0xC20
} DWCFriendsMatchControl;                      // size 0x1438

extern char lbl_802F3620[256];
extern char lbl_802F3720[256];

extern void DWC_ClearError(void);
extern s32 DWC_GetCommonValueString(const char* key, char* value, const char* string,
                       char sep);
extern u32 DWCi_GetMathRand32(u32 max);
extern u32 DWCi_WStrlen(const u16* str);

extern void DWCi_FriendInit(DWCFriendControl* friendcnt, void** pGpObj,
                            const u16* playerName, DWCAccFriendData* friendList,
                            s32 friendListLen);
extern void DWCi_FriendProcess(void);
extern void DWCi_UpdateServersAsync(const char* authToken, const char* partnerChallenge,
                        DWCUpdateServersCallback updateCallback,
                        void* updateParam,
                        DWCFriendStatusCallback statusCallback,
                        void* statusParam,
                        DWCDeleteFriendListCallback deleteCallback,
                        void* deleteParam);
extern void DWCi_StopFriendProcess(int error, int errorCode);
extern void DWCi_GPRecvBuddyRequestCallback(void** connection, void* arg);
extern BOOL DWCi_GPRecvBuddyAuthCallback(void** connection, void* arg);
extern void DWCi_GPRecvBuddyStatusCallback(void** connection, void* arg);
extern s32 DWCi_GetProfileIDFromList(s32 index);
extern s32 DWCi_GetFriendListIndex(s32 profileID);
extern void DWCi_InitGPProcessCount(void);
extern void DWCi_ShutdownFriend(void);
extern void DWCi_BeginCloseStatsConnection(void);
extern void DWCi_EndCloseStatsConnection(void);

extern void DWCi_LoginInit(DWCLoginControl* logcnt, DWCAccUserData* userdata,
                        void** pGpObj, s32 productID, u32 gamecode,
                        const u16* playerName, DWCLoginCallback callback,
                        void* param);
extern BOOL DWCi_LoginAsync(void);
extern void DWCi_LoginProcess(void);
extern void DWCi_StopLogin(int error, int errorCode);
extern void DWCi_ShutdownLogin(void);

extern void DWCi_NNFreeNegotiateList(void);
extern void DWCi_MatchInit(DWCMatchControl* matchcnt, void** pGpObj,
                        GT2Socket* pGt2Socket,
                        GT2ConnectionCallbacks* gt2Callbacks,
                        const char* gameName, const char* secretKey,
                        DWCAccFriendData* friendList, s32 friendListLen);
extern void DWCi_ConnectToAnybodyAsync_800D4FE4(u8 numEntry, const char* addFilter,
                        DWCMatchedSCCallback callback, void* param,
                        DWCEvalPlayerCallback evalCallback, void* evalParam,
                        DWCNewClientCallback newClientCallback,
                        void* newClientParam, void* suspendCallback,
                        void* suspendParam, u8* userData);
extern void DWCi_SetupGameServer_800D54A0(u8 maxEntry, DWCMatchedSCCallback callback, void* param,
                        DWCNewClientCallback newClientCallback,
                        void* newClientParam, void* a6, void* a7, void* a8);
extern void DWCi_ConnectToGameServerAsync_800D577C(s32 profileID, DWCMatchedSCCallback callback,
                        void* param, DWCNewClientCallback newClientCallback,
                        void* newClientParam, void* a6, void* a7, void* a8);
extern BOOL DWCi_ConnectToGameServerFromGroupId(u32 groupID, DWCMatchedSCCallback callback, void* param,
                        DWCNewClientCallback newClientCallback,
                        void* newClientParam, BOOL a6, void* a7, void* a8,
                        void* a9);
extern void DWCi_MatchProcess_800D6424(BOOL isMatching);
extern void DWCi_GT2UnrecognizedMessageCallback_800D86E4(GT2Socket socket, u32 ip, u16 port, u8* msg, s32 len);
extern void DWCi_GT2ConnectAttemptCallback_800D8858(GT2Socket socket, GT2Connection conn, u32 ip, u16 port,
                        s32 latency, u8* msg, s32 len);
extern void DWCi_GT2ConnectedCallback_800D8E78(GT2Connection conn, s32 result, const char* msg,
                        s32 len);
extern void DWCi_MatchGPRecvBuddyMsgCallback(GPConnection* conn, s32 profile, u8* msg);
extern void DWCi_StopMatch(int error, int errorCode);
extern void DWCi_ClearQR2Key_800D9688(void);
extern BOOL DWCi_ProcessMatchClosing_800DA83C(int error, int errorCode, u32 profileID);
extern void DWCi_ProcessMatchSCClosing(u32 profileID);
extern s32 DWCi_GPSetServerStatus(BOOL force);
extern void DWCi_ShutdownMatch_800DAD9C(void);
extern BOOL DWCi_IsShutdownMatch(void);
extern void DWCi_CloseMatch(void);
extern BOOL DWCi_IsBackupMine_800E6A8C(void);
extern void DWCi_SetMatchStatus(s32 state);
extern BOOL DWCi_IsServerChangeEnabled(void);
extern void DWCi_NodeInfoList_Clear(void);
extern s32 DWCi_NodeInfoList_GetCount(void);
extern void DWCi_NodeInfoList_RemoveAid(u8 aid);
extern DWCNodeInfo* DWCi_NodeInfoList_GetMyNodeInfo(void);
extern DWCNodeInfo* DWCi_NodeInfoList_GetServerNodeInfo(void);
extern DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForIndex(s32 idx);
extern DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileId(u32 profileID);
extern DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForAid(u8 aid);
extern s32 DWCi_StopMeshMaking(void);

extern void DWCi_InitTransport(DWCTransportInfo* info);
extern void DWCi_RecvCallback(GT2Connection conn, u8* msg, s32 len, s32 reliable);
extern void DWCi_PingCallback(GT2Connection conn, s32 latency);
extern void DWCi_TransportProcess_800E8950(void);
extern void DWCi_ClearTransConnection(u8 aid);
extern void DWCi_ShutdownTransport(void);
extern void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size);

extern void GSIStartAvailableCheckA(const char* gamename);
extern s32 GSIAvailableCheckThink(void);
extern void* gethostbyname(const char* name);
extern s32 GOAGetLastError(s32 sock);

extern s32 gpInitialize(GPConnection* connection, s32 productID,
                        s32 namespaceID, s32 partnerID);
extern void gpDestroy(GPConnection* connection);
extern s32 gpProcess(GPConnection* connection);
extern s32 gpSetCallback(GPConnection* connection, s32 func,
                         GPCallback callback, void* param);
extern s32 gpIsBuddy(GPConnection* connection, s32 profile);
extern s32 gpGetBuddyIndex(GPConnection* connection, s32 profile, s32* index);
extern s32 gpGetBuddyStatus(GPConnection* connection, s32 index,
                            GPBuddyStatus* status);

extern void qr2_shutdown(void* qrec);
extern void ServerBrowserFree(void* sb);
extern void CloseStatsConnection(void);

extern s32 gt2CreateSocket(GT2Socket* socket, const char* localAddress,
                           s32 outgoingBufferSize, s32 incomingBufferSize,
                           void (*socketErrorCallback)(GT2Socket));
extern void gt2CloseSocket(GT2Socket socket);
extern void gt2Listen(GT2Socket socket, void* callback);
extern void gt2CloseConnectionHard(GT2Connection conn);
extern void gt2CloseAllConnectionsHard(GT2Socket socket);
extern void* gt2GetConnectionData(GT2Connection conn);
extern void gt2SetUnrecognizedMessageCallback(GT2Socket socket, void* callback);
extern s32 gt2GetSocketSOCKET(GT2Socket socket);
extern const char* gt2AddressToString(u32 ip, u16 port, char string[22]);

static GT2Connection stGt2ConnectionList[32];
static DWCConnectionInfo stConnectionInfoList[32];
static u8 stAidList[32];

static s32 stLastSocketError;
static DWCFriendsMatchControl* stpDwcCnt;

s32 DWC_GetAidList(u8** aidList);
u32 DWC_GetAidBitmap(void);
u8 DWC_GetMyAid(void);
s32 DWC_GetState(void);
u8 DWC_GetServerAid(void);
BOOL DWC_IsServerMyself(void);
GT2Connection DWCi_GetGT2Connection(u8 aid);
s32 DWCi_HandleGPError_800D2CD4(s32 result);
s32 DWCi_HandleGT2Error_800D2E4C(s32 result);
void DWCi_LoginCallback(int error, int profileID, void* param);
void DWCi_UpdateServersCallback(int error, BOOL isChanged, void* param);
void DWCi_MatchedCallback(int error, BOOL cancel, BOOL self, BOOL isServer, int index,
                 void* param);
void DWCi_GPErrorCallback(GPConnection* connection, GPErrorArg* arg, void* param);
void DWCi_GPRecvBuddyMessageCallback_800D3648(GPConnection* connection, GPRecvBuddyMessageArg* arg,
                 void* param);
void DWCi_GT2ReceivedCallback(GT2Connection conn, u8* msg, s32 len, s32 reliable);
void DWCi_GT2ClosedProcess(GT2Connection conn, s32 reason, BOOL isPseudo, s32 aid);
void DWCi_GT2ClosedCallback(GT2Connection conn, s32 reason);
void DWCi_GT2PingCallback(GT2Connection conn, s32 latency);
void DWCi_GT2SocketErrorCallback(GT2Socket socket);

static void DWCi_DeleteNode(u8 aid) {
  if (DWCi_NodeInfoList_GetNodeInfoForAid(aid) != NULL) {
    DWCi_NodeInfoList_RemoveAid(aid);
  }
}

static void DWCi_SetState(s32 state) {
  stpDwcCnt->lastState = stpDwcCnt->state;
  stpDwcCnt->state = state;
}

void DWC_InitFriendsMatch(void* dwccnt, DWCAccUserData* userdata, s32 productID,
                          const char* gameName, const char* secretKey,
                          s32 sendBufSize, s32 recvBufSize,
                          DWCAccFriendData* friendList, s32 friendListLen) {
  u32 keyLen;
  (void)dwccnt;
  (void)gameName;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "!!DWC_InitFriendsMatch() was called!!\n");

  stpDwcCnt = (DWCFriendsMatchControl*)DWC_Alloc(
      DWC_ALLOCTYPE_BASE, sizeof(DWCFriendsMatchControl));
  memset(stpDwcCnt, 0, sizeof(DWCFriendsMatchControl));
  DWC_ClearError();

  stpDwcCnt->gt2Socket = NULL;
  stpDwcCnt->gt2Callbacks.connected = DWCi_GT2ConnectedCallback_800D8E78;
  stpDwcCnt->gt2Callbacks.received = DWCi_GT2ReceivedCallback;
  stpDwcCnt->gt2Callbacks.closed = DWCi_GT2ClosedCallback;
  stpDwcCnt->gt2Callbacks.ping = DWCi_GT2PingCallback;

  stpDwcCnt->gt2SendBufSize = sendBufSize ? sendBufSize : 0x2000;
  stpDwcCnt->gt2RecvBufSize = recvBufSize ? recvBufSize : 0x2000;

  stpDwcCnt->gpObj = NULL;
  stpDwcCnt->userdata = userdata;
  stpDwcCnt->state = 0;
  stpDwcCnt->lastState = 0;
  stpDwcCnt->aid = 0xFF;
  stpDwcCnt->ownCloseFlag = 0;
  stpDwcCnt->profileID = 0;
  stpDwcCnt->gameName = lbl_802F3620;
  stpDwcCnt->secretKey = lbl_802F3720;

  stpDwcCnt->loginCallback = NULL;
  stpDwcCnt->loginParam = NULL;
  stpDwcCnt->updateServersCallback = NULL;
  stpDwcCnt->updateServersParam = NULL;
  stpDwcCnt->matchedCallback = NULL;
  stpDwcCnt->matchedParam = NULL;
  stpDwcCnt->matchedSCCallback = NULL;
  stpDwcCnt->matchedSCParam = NULL;
  stpDwcCnt->closedCallback = NULL;
  stpDwcCnt->closedParam = NULL;

  memset(stGt2ConnectionList, 0, sizeof(stGt2ConnectionList));
  memset(stConnectionInfoList, 0, sizeof(stConnectionInfoList));

  DWCi_LoginInit(&stpDwcCnt->logcnt, userdata, &stpDwcCnt->gpObj, productID,
              userdata->gamecode, stpDwcCnt->playerName, DWCi_LoginCallback, NULL);
  DWCi_FriendInit(&stpDwcCnt->friendcnt, &stpDwcCnt->gpObj,
                  stpDwcCnt->playerName, friendList, friendListLen);
  DWCi_MatchInit(&stpDwcCnt->matchcnt, &stpDwcCnt->gpObj, &stpDwcCnt->gt2Socket,
              &stpDwcCnt->gt2Callbacks, lbl_802F3620, lbl_802F3720, friendList,
              friendListLen);
  DWCi_InitTransport(&stpDwcCnt->transinfo);

  keyLen = (strlen(secretKey) < 256) ? strlen(secretKey) : 255;
  DWCi_Np_CPUCopyFast(lbl_802F3720, secretKey, keyLen);
  lbl_802F3720[keyLen] = '\0';
}

void DWC_ShutdownFriendsMatch(void) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_ShutdownFriendsMatch() was called!! stpDwcCnt = 0x%x\n",
             stpDwcCnt);

  if (stpDwcCnt == NULL) {
    return;
  }

  if (stpDwcCnt->matchcnt.qr2Obj != NULL) {
    qr2_shutdown(stpDwcCnt->matchcnt.qr2Obj);
    stpDwcCnt->matchcnt.qr2Obj = NULL;
  }
  stpDwcCnt->matchcnt.qr2ShutdownFlag = 0;

  if (stpDwcCnt->matchcnt.sbObj != NULL) {
    ServerBrowserFree(stpDwcCnt->matchcnt.sbObj);
    stpDwcCnt->matchcnt.sbObj = NULL;
  }

  DWCi_NNFreeNegotiateList();
  DWCi_BeginCloseStatsConnection();
  CloseStatsConnection();
  DWCi_EndCloseStatsConnection();

  if (stpDwcCnt->gpObj != NULL) {
    gpSetCallback(&stpDwcCnt->gpObj, 0, NULL, NULL);
    gpSetCallback(&stpDwcCnt->gpObj, 3, NULL, NULL);
    gpSetCallback(&stpDwcCnt->gpObj, 1, NULL, NULL);
    gpSetCallback(&stpDwcCnt->gpObj, 2, NULL, NULL);
    gpProcess(&stpDwcCnt->gpObj);
    gpDestroy(&stpDwcCnt->gpObj);
    stpDwcCnt->gpObj = NULL;
  }

  DWCi_ShutdownLogin();
  DWCi_ShutdownFriend();
  DWCi_ShutdownMatch_800DAD9C();
  DWCi_ShutdownTransport();

  if (stpDwcCnt->gt2Socket != NULL) {
    gt2CloseSocket(stpDwcCnt->gt2Socket);
    stpDwcCnt->gt2Socket = NULL;
  }

  DWC_Free(DWC_ALLOCTYPE_BASE, stpDwcCnt, 0);
  stpDwcCnt = NULL;
}

void DWC_ProcessFriendsMatch(void) {
  if (!stpDwcCnt || stpDwcCnt->state == 0 || DWCi_IsError()) {
    return;
  }

  switch (stpDwcCnt->state) {
  case 1:
    switch (GSIAvailableCheckThink()) {
    case 1:
      DWC_Printf(DWC_REPORTFLAG_ACHECK,
                 "Confirmed the backend of GameSpy server.\n");
      if (DWCi_HandleGPError_800D2CD4(gpInitialize(&stpDwcCnt->gpObj,
                                   stpDwcCnt->logcnt.productID, 0x10, 0xB))) {
        return;
      }
      if (DWCi_HandleGPError_800D2CD4(gpSetCallback(&stpDwcCnt->gpObj, 0,
                                    (GPCallback)DWCi_GPErrorCallback, NULL))) {
        return;
      }
      if (DWCi_HandleGPError_800D2CD4(gpSetCallback(&stpDwcCnt->gpObj, 3,
                                    (GPCallback)DWCi_GPRecvBuddyMessageCallback_800D3648, NULL))) {
        return;
      }
      if (DWCi_HandleGPError_800D2CD4(gpSetCallback(&stpDwcCnt->gpObj, 7,
                                    (GPCallback)DWCi_GPRecvBuddyAuthCallback, NULL))) {
        return;
      }
      if (DWCi_HandleGPError_800D2CD4(gpSetCallback(&stpDwcCnt->gpObj, 1,
                                    (GPCallback)DWCi_GPRecvBuddyRequestCallback, NULL))) {
        return;
      }
      if (DWCi_HandleGPError_800D2CD4(gpSetCallback(&stpDwcCnt->gpObj, 2,
                                    (GPCallback)DWCi_GPRecvBuddyStatusCallback, NULL))) {
        return;
      }
      DWCi_SetState(2);
      if (!DWCi_LoginAsync()) {
        DWCi_StopLogin(DWC_ERROR_TYPE_2, -20100);
      }
      break;
    case 2:
      DWCi_StopLogin(DWC_ERROR_TYPE_3, -20110);
      return;
    case 3:
      DWCi_StopLogin(DWC_ERROR_TYPE_4, -20101);
      return;
    default:
      break;
    }
    break;
  case 2:
    DWCi_LoginProcess();
    break;
  case 3:
  case 4:
    DWCi_FriendProcess();
    DWCi_MatchProcess_800D6424(FALSE);
    break;
  case 5:
    DWCi_MatchProcess_800D6424(TRUE);
    DWCi_FriendProcess();
    break;
  case 6:
    DWCi_TransportProcess_800E8950();
    DWCi_FriendProcess();
    if (stpDwcCnt->matchcnt.qr2MatchType == 2 ||
        stpDwcCnt->matchcnt.qr2MatchType == 3) {
      DWCi_MatchProcess_800D6424(TRUE);
    } else if (stpDwcCnt->gt2Socket != NULL) {
      DWCi_MatchProcess_800D6424(FALSE);
    }
    break;
  default:
    break;
  }

  if (stpDwcCnt->matchcnt.qr2ShutdownFlag == 1) {
    if (stpDwcCnt->matchcnt.qr2Obj != NULL) {
      qr2_shutdown(stpDwcCnt->matchcnt.qr2Obj);
      stpDwcCnt->matchcnt.qr2Obj = NULL;
    }
    stpDwcCnt->matchcnt.qr2ShutdownFlag = 0;
  }
}

static inline void DWCi_CacheDnsQuery(const char* gameName) {
  char hostname[256];
  u32 hash;
  const char* p;

  if (gethostbyname("gpcm.gs.nintendowifi.net") == NULL) {
    goto fail;
  }
  if (gethostbyname("gpsp.gs.nintendowifi.net") == NULL) {
    goto fail;
  }
  if (gethostbyname("gamestats.gs.nintendowifi.net") == NULL) {
    goto fail;
  }
  if (gethostbyname("gamestats2.gs.nintendowifi.net") == NULL) {
    goto fail;
  }

  if (gameName != NULL) {
    sprintf(hostname, "%s.available.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.natneg1.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.natneg2.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.natneg3.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.master.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.gamestats.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
    sprintf(hostname, "%s.gamestats2.gs.nintendowifi.net", gameName);
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }

    hash = 0;
    p = gameName;
    while (*p != '\0') {
      hash = (u32)((int)hash * -1664117991 + tolower(*p));
      p++;
    }
    sprintf(hostname, "%s.ms%d.gs.nintendowifi.net", gameName,
            (int)(hash % 20));
    if (gethostbyname(hostname) == NULL) {
      goto fail;
    }
  }

  return;
fail:
  DWC_Printf(DWC_REPORTFLAG_WARNING, "Failed to cache DNS query.\n");
}

BOOL DWC_LoginAsync(const u16* ingamesn, const char* reserved,
                    DWCLoginCallback callback, void* param) {
  u32 len;
  (void)reserved;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "!!DWC_LoginAsync() was called!!\n");

  if (ingamesn == NULL) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "ingamesn is NULL!!\n");
    return FALSE;
  }

  if (DWCi_IsError() || stpDwcCnt->state != 0) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  stpDwcCnt->loginCallback = callback;
  stpDwcCnt->loginParam = param;

  if (ingamesn == NULL || ingamesn[0] == 0) {
    len = 0;
  } else {
    memset(stpDwcCnt->playerName, 0, sizeof(stpDwcCnt->playerName));
    len = (DWCi_WStrlen(ingamesn) <= 25) ? DWCi_WStrlen(ingamesn) : 25;
    DWCi_Np_CPUCopyFast(stpDwcCnt->playerName, ingamesn, len * 2);
  }
  stpDwcCnt->playerName[len] = 0;

  DWCi_CacheDnsQuery(lbl_802F3620);

  DWCi_SetState(1);
  GSIStartAvailableCheckA(stpDwcCnt->gameName);
  return TRUE;
}

BOOL DWC_UpdateServersAsync(const char* playerName,
                            DWCUpdateServersCallback updateCallback,
                            void* updateParam,
                            DWCFriendStatusCallback statusCallback,
                            void* statusParam,
                            DWCDeleteFriendListCallback deleteCallback,
                            void* deleteParam) {
  (void)playerName;
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "!!DWC_UpdateServersAsync() was called!!\n");

  if (DWCi_IsError() || stpDwcCnt->state < 3 || stpDwcCnt->state == 4) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  stpDwcCnt->updateServersCallback = updateCallback;
  stpDwcCnt->updateServersParam = updateParam;
  DWCi_SetState(4);

  DWCi_UpdateServersAsync(stpDwcCnt->logcnt.authToken, stpDwcCnt->logcnt.partnerChallenge,
              DWCi_UpdateServersCallback, NULL, statusCallback, statusParam, deleteCallback,
              deleteParam);
  return TRUE;
}

BOOL DWC_ConnectToAnybodyAsync(u8 numEntry, const char* addFilter,
                               DWCMatchedSCCallback matchedCallback,
                               void* matchedParam,
                               DWCEvalPlayerCallback evalCallback,
                               void* evalParam,
                               DWCNewClientCallback newClientCallback,
                               void* newClientParam, void* suspendCallback,
                               void* suspendParam, u8* userData) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_ConnectToAnybodyAsync() was called!!\n");

  if (DWCi_IsError() || stpDwcCnt->state != 3) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  memset(stGt2ConnectionList, 0, sizeof(stGt2ConnectionList));
  memset(stConnectionInfoList, 0, sizeof(stConnectionInfoList));

  stpDwcCnt->matchedSCCallback = matchedCallback;
  stpDwcCnt->matchedSCParam = matchedParam;
  DWCi_SetState(5);
  stpDwcCnt->matchcnt.matchType = 0;
  stpDwcCnt->matchcnt.suspendFlag = 0;

  DWCi_ConnectToAnybodyAsync_800D4FE4((u8)(numEntry - 1), addFilter, DWCi_MatchedCallback, NULL, evalCallback,
              evalParam, newClientCallback, newClientParam, suspendCallback,
              suspendParam, userData);
  return TRUE;
}

BOOL DWC_SetupGameServer(u8 maxEntry, DWCMatchedSCCallback matchedCallback,
                         void* matchedParam,
                         DWCNewClientCallback newClientCallback,
                         void* newClientParam, void* a6, void* a7, void* a8) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "!!DWC_SetupGameServer() was called!!\n");

  if (DWCi_IsError() || stpDwcCnt->state != 3) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  memset(stGt2ConnectionList, 0, sizeof(stGt2ConnectionList));
  memset(stConnectionInfoList, 0, sizeof(stConnectionInfoList));

  stpDwcCnt->matchedSCCallback = matchedCallback;
  stpDwcCnt->matchedSCParam = matchedParam;
  DWCi_SetState(5);
  stpDwcCnt->matchcnt.matchType = 2;
  stpDwcCnt->matchcnt.suspendFlag = 0;

  DWCi_SetupGameServer_800D54A0((u8)(maxEntry - 1), DWCi_MatchedCallback, NULL, newClientCallback,
              newClientParam, a6, a7, a8);
  return TRUE;
}

BOOL DWC_ConnectToGameServerAsync(s32 serverIndex,
                                  DWCMatchedSCCallback matchedCallback,
                                  void* matchedParam,
                                  DWCNewClientCallback newClientCallback,
                                  void* newClientParam, void* a6, void* a7,
                                  void* a8) {
  s32 buddyIdx = -1;
  char valueStr[4];
  GPBuddyStatus status;
  s32 profileID;
  s32 error;
  u8 maxEntry;
  u8 numEntry;

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_ConnectToGameServerAsync() was called!!\n");

  if (DWCi_IsError() || stpDwcCnt->state != 3) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  memset(stGt2ConnectionList, 0, sizeof(stGt2ConnectionList));
  memset(stConnectionInfoList, 0, sizeof(stConnectionInfoList));

  stpDwcCnt->matchedSCCallback = matchedCallback;
  stpDwcCnt->matchedSCParam = matchedParam;
  DWCi_SetState(5);

  profileID = DWCi_GetProfileIDFromList(serverIndex);
  if (profileID == 0 || !gpIsBuddy(&stpDwcCnt->gpObj, profileID)) {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "pid %d is not buddy.\n", profileID);
    error = 11;
    goto fail;
  }

  gpGetBuddyIndex(&stpDwcCnt->gpObj, profileID, &buddyIdx);
  gpGetBuddyStatus(&stpDwcCnt->gpObj, buddyIdx, &status);
  if (status.status != 5) {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "pid %d is not game server.\n", profileID);
    error = 11;
    goto fail;
  }

  valueStr[0] = '0';
  DWC_GetCommonValueString("SCM", valueStr, status.statusString, '/');
  maxEntry = (u8)strtoul(valueStr, NULL, 10);
  DWC_GetCommonValueString("SCN", valueStr, status.statusString, '/');
  numEntry = (u8)strtoul(valueStr, NULL, 10);
  if (numEntry == maxEntry) {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "pid %d is fully occupied.\n", profileID);
    error = 13;
    goto fail;
  }

  stpDwcCnt->matchcnt.matchType = 3;
  stpDwcCnt->matchcnt.suspendFlag = 0;
  DWCi_ConnectToGameServerAsync_800D577C(profileID, DWCi_MatchedCallback, NULL, newClientCallback, newClientParam,
              a6, a7, a8);
  return TRUE;

fail:
  DWCi_SetError(error, 0);
  stpDwcCnt->matchedSCCallback(error, FALSE, TRUE, FALSE, 0,
                               stpDwcCnt->matchedSCParam);
  if (stpDwcCnt != NULL && stpDwcCnt->state == 5) {
    DWCi_SetState(3);
    DWCi_GPSetServerStatus(TRUE);
  }
  return TRUE;
}

BOOL DWC_SetConnectionClosedCallback(DWCConnectionClosedCallback callback,
                                     void* param) {
  if (stpDwcCnt == NULL) {
    return FALSE;
  }
  stpDwcCnt->closedCallback = callback;
  stpDwcCnt->closedParam = param;
  return TRUE;
}

s32 DWC_CloseAllConnectionsHard(void) {
  BOOL hasConn = FALSE;
  s32 i;

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_CloseAllConnectionsHard() was called!!\n");

  if (!stpDwcCnt || DWCi_IsError() ||
      (stpDwcCnt->state != 5 && stpDwcCnt->state != 6)) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return -1;
  }

  for (i = 0; i < 32; i++) {
    if (stGt2ConnectionList[i] != NULL) {
      hasConn = TRUE;
      break;
    }
  }

  if (!hasConn) {
    DWCi_NodeInfoList_GetCount();
    DWC_Printf(DWC_REPORTFLAG_TRANSPORT, "Closed 0 connection.\n");
    DWCi_GPSetServerStatus(TRUE);
    DWCi_NNFreeNegotiateList();
    DWCi_SetState(3);
    DWCi_ClearQR2Key_800D9688();
    DWCi_NodeInfoList_Clear();
    DWCi_SetMatchStatus(0);
    DWCi_CloseMatch();
    return 1;
  }

  stpDwcCnt->ownCloseFlag = 1;
  gt2CloseAllConnectionsHard(stpDwcCnt->gt2Socket);

  while (DWCi_NodeInfoList_GetCount() > 1) {
    s32 j;
    for (j = 0; j < DWCi_NodeInfoList_GetCount(); j++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(j);
      if (node->profileId != stpDwcCnt->profileID) {
        DWCi_GT2ClosedProcess(NULL, 0, TRUE, node->aid);
      }
    }
  }

  stpDwcCnt->ownCloseFlag = 0;
  DWCi_NodeInfoList_Clear();
  DWCi_SetMatchStatus(0);
  DWCi_CloseMatch();

  if (DWC_GetState() != 3) {
    DWCi_NNFreeNegotiateList();
    DWCi_SetState(3);
    DWCi_ClearQR2Key_800D9688();
  }

  return 0;
}

s32 DWC_CloseConnectionHard(u8 aid) {
  GT2Connection conn;

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_CloseConnectionHard() was called!! aid = %d.\n", aid);

  if (!stpDwcCnt || DWCi_IsError() ||
      (stpDwcCnt->state != 5 && stpDwcCnt->state != 6)) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return -1;
  }

  conn = DWCi_GetGT2Connection(aid);
  if (conn == NULL) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForAid(aid);
    if (node == NULL) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "No connection!\n");
      return -2;
    }
    DWCi_GT2ClosedProcess(NULL, 0, TRUE, node->aid);
    return 0;
  }

  gt2CloseConnectionHard(conn);
  return 0;
}

s32 DWC_CloseConnectionHardBitmap(u32* bitmap) {
  DWC_Printf(
      DWC_REPORTFLAG_DEBUG,
      "!!DWC_CloseConnectionHardBitmap() was called!! AID bitmap = 0x%x\n",
      *bitmap);
  return 0;
}

s32 DWC_GetNumConnectionHost(void) {
  if (stpDwcCnt != NULL) {
    return DWCi_NodeInfoList_GetCount();
  }
  return 0;
}

u8 DWC_GetMyAid(void) {
  DWCNodeInfo* node;
  if (stpDwcCnt == NULL) {
    return 0;
  }
  node = DWCi_NodeInfoList_GetNodeInfoForProfileId((u32)stpDwcCnt->profileID);
  if (node == NULL) {
    return 0;
  }
  return node->aid;
}

s32 DWC_GetAidList(u8** aidList) {
  s32 i;
  if (stpDwcCnt == NULL) {
    return 0;
  }
  memset(stAidList, 0, sizeof(stAidList));
  for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
    stAidList[i] = DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid;
  }
  *aidList = stAidList;
  return DWCi_NodeInfoList_GetCount();
}

u32 DWC_GetDirectConnectedAIDBitmap(void) {
  u32 bitmap;
  u32 i;
  DWCNodeInfo* node;

  if (stpDwcCnt == NULL) {
    return 0;
  }

  bitmap = 0;
  for (i = 0; i < 32; i++) {
    if (DWCi_GetGT2Connection((u8)i) != NULL) {
      bitmap |= (1U << (u8)i);
    }
  }

  node = DWCi_NodeInfoList_GetMyNodeInfo();
  if (node != NULL && node->aid != 0xFF) {
    bitmap |= (1U << node->aid);
  }

  return bitmap & DWC_GetAidBitmap();
}

static u32 DWCi_MakeAidBitmap(u8* aidList, s32 num) {
  u32 bitmap = 0;
  s32 i;
  for (i = 0; i < num; i++) {
    bitmap |= (1U << aidList[i]);
  }
  return bitmap;
}

u32 DWC_GetAidBitmap(void) {
  u8* aidList;
  s32 num;

  if (stpDwcCnt == NULL) {
    return 0;
  }

  num = DWC_GetAidList(&aidList);
  return DWCi_MakeAidBitmap(aidList, num);
}

BOOL DWC_IsValidAid(u8 aid) {
  if (stpDwcCnt == NULL) {
    return FALSE;
  }
  if (aid == DWC_GetMyAid()) {
    return FALSE;
  }
  return DWCi_NodeInfoList_GetNodeInfoForAid(aid) != NULL;
}

s32 DWC_GetState(void) {
  if (stpDwcCnt != NULL) {
    return stpDwcCnt->state;
  }
  return 0;
}

u8 DWC_GetServerAid(void) {
  if (stpDwcCnt == NULL || stpDwcCnt->matchcnt.state == 0 ||
      stpDwcCnt->matchcnt.state == 8 || stpDwcCnt->matchcnt.state == 9 ||
      stpDwcCnt->matchcnt.state == 10 || stpDwcCnt->matchcnt.scBlockFlag == 0 ||
      stpDwcCnt->matchcnt.serverState == 0) {
    return 0xFF;
  }
  return DWCi_NodeInfoList_GetNodeInfoForIndex(0)->aid;
}

BOOL DWC_IsServerMyself(void) {
  if (stpDwcCnt == NULL) {
    return FALSE;
  }
  if (DWC_GetServerAid() == 0xFF) {
    return FALSE;
  }
  return stpDwcCnt->matchcnt.serverState == 2;
}

s32 DWCi_GT2Startup(void) {
  u16 port;
  s32 result;

  if (stpDwcCnt->gt2Socket != NULL) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "gt2Socket is already made.\n");
    return 0;
  }

  port = (u16)(DWCi_GetMathRand32(0x4000) + 0xC000);
  DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "--- Private port = %d ---\n", port);

  result = gt2CreateSocket(&stpDwcCnt->gt2Socket,
                           gt2AddressToString(0, port, NULL),
                           stpDwcCnt->gt2SendBufSize, stpDwcCnt->gt2RecvBufSize,
                           DWCi_GT2SocketErrorCallback);
  if (DWCi_HandleGT2Error_800D2E4C(result)) {
    return result;
  }

  gt2Listen(stpDwcCnt->gt2Socket, (void*)DWCi_GT2ConnectAttemptCallback_800D8858);
  gt2SetUnrecognizedMessageCallback(stpDwcCnt->gt2Socket, (void*)DWCi_GT2UnrecognizedMessageCallback_800D86E4);
  return result;
}

GT2Connection DWCi_GetGT2Connection(u8 aid) {
  s32 i;
  if (stpDwcCnt == NULL) {
    return NULL;
  }
  for (i = 0; i < 32; i++) {
    if (stGt2ConnectionList[i] != NULL) {
      DWCConnectionInfo* info =
          (DWCConnectionInfo*)gt2GetConnectionData(stGt2ConnectionList[i]);
      if (aid == info->aid) {
        return stGt2ConnectionList[i];
      }
    }
  }
  return NULL;
}

u8 DWCi_GetConnectionAid(GT2Connection conn) {
  DWCConnectionInfo* info = (DWCConnectionInfo*)gt2GetConnectionData(conn);
  if (info != NULL) {
    return info->aid;
  }
  return 0xFF;
}

s32 DWCi_GT2GetConnectionListIdx(void) {
  s32 i;
  for (i = 0; i < 32; i++) {
    if (stGt2ConnectionList[i] == NULL) {
      return i;
    }
  }
  return -1;
}

GT2Connection* DWCi_GetGT2ConnectionByIdx(s32 index) {
  return &stGt2ConnectionList[index];
}

GT2Connection* DWCi_GetGT2ConnectionByProfileID(u32 profileID) {
  s32 i;
  for (i = 0; i < 32; i++) {
    if (stGt2ConnectionList[i] != NULL) {
      DWCConnectionInfo* info =
          (DWCConnectionInfo*)gt2GetConnectionData(stGt2ConnectionList[i]);
      if (profileID == info->profileID) {
        return &stGt2ConnectionList[i];
      }
    }
  }
  return NULL;
}

DWCConnectionInfo* DWCI_GetConnectionInfoByIdx(s32 index) {
  return &stConnectionInfoList[index];
}

BOOL DWC_isValidAid(u8 aid) {
  s32 i;
  for (i = 0; i < 32; i++) {
    if (stGt2ConnectionList[i] != NULL) {
      DWCConnectionInfo* info =
          (DWCConnectionInfo*)gt2GetConnectionData(stGt2ConnectionList[i]);
      if (aid == info->aid) {
        return TRUE;
      }
    }
  }
  return FALSE;
}

BOOL DWC_ConnectToGameServerFromGroupID(u32 groupID,
                                        DWCMatchedSCCallback matchedCallback,
                                        void* matchedParam,
                                        DWCNewClientCallback newClientCallback,
                                        void* newClientParam, void* a6,
                                        void* a7, void* a8) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_ConnectToGameServerFromGroupID() was called!!\n");

  if (DWCi_IsError() || stpDwcCnt->state != 3) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  memset(stGt2ConnectionList, 0, sizeof(stGt2ConnectionList));
  memset(stConnectionInfoList, 0, sizeof(stConnectionInfoList));

  stpDwcCnt->matchedSCCallback = matchedCallback;
  stpDwcCnt->matchedSCParam = matchedParam;
  stpDwcCnt->matchcnt.scBlockFlag = 0;
  stpDwcCnt->matchcnt.matchType = 3;
  stpDwcCnt->matchcnt.suspendFlag = 0;
  DWCi_SetState(5);

  return DWCi_ConnectToGameServerFromGroupId(groupID, DWCi_MatchedCallback, NULL, newClientCallback,
                     newClientParam, TRUE, a6, a7, a8);
}

s32 DWCi_HandleGPError_800D2CD4(s32 result) {
  int errorCode;
  int dwcError;

  if (result == 0) {
    return 0;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Main, GP error %d\n", result);

  switch (result) {
  case 1:
    dwcError = DWC_ERROR_FATAL;
    errorCode = -1;
    break;
  case 2:
    dwcError = DWC_ERROR_FATAL;
    errorCode = -2;
    break;
  case 3:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -10;
    break;
  case 4:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -20;
    break;
  default:
    break;
  }

  switch (stpDwcCnt->state) {
  case 1:
    errorCode += -61000;
    DWCi_StopLogin(dwcError, errorCode);
    break;
  case 2:
    errorCode += -61000;
    if (stpDwcCnt->logcnt.state < 1) {
      DWCi_StopLogin(dwcError, errorCode);
    } else {
      DWC_Printf(DWC_REPORTFLAG_ERROR, "Not handle an error here.\n");
    }
    break;
  case 5:
    errorCode += -81000;
    DWCi_StopMatch(dwcError, errorCode);
    break;
  case 4:
    errorCode += -71000;
    break;
  case 3:
  default:
    errorCode += -91000;
    break;
  }

  DWCi_StopFriendProcess(dwcError, errorCode);
  return result;
}

s32 DWCi_HandleGT2Error_800D2E4C(s32 result) {
  int dwcError;
  int errorCode;

  if (result == 0) {
    return 0;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Main, GT2 error %d\n", result);

  switch (result) {
  case 1:
    dwcError = DWC_ERROR_FATAL;
    errorCode = -1;
    break;
  case 2:
  case 5:
    dwcError = DWC_ERROR_NONE;
    errorCode = 0;
    result = 0;
    break;
  case 3:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -10;
    break;
  case 4:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -30;
    break;
  case 6:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -70;
    break;
  case 7:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -80;
    break;
  default:
    break;
  }

  if (dwcError != DWC_ERROR_NONE) {
    DWCi_StopLogin(dwcError, -67000 + errorCode);
  }
  return result;
}

void DWCi_LoginCallback(int error, int profileID, void* param) {
  (void)param;
  if (error == DWC_ERROR_NONE) {
    stpDwcCnt->profileID = profileID;
    DWCi_SetState(3);
    DWCi_InitGPProcessCount();
  } else {
    DWCi_SetState(0);
  }

  if (stpDwcCnt->loginCallback != NULL) {
    stpDwcCnt->loginCallback(error, profileID, stpDwcCnt->loginParam);
  }
}

void DWCi_UpdateServersCallback(int error, BOOL isChanged, void* param) {
  (void)param;
  if (stpDwcCnt->lastState != 4) {
    DWCi_SetState(stpDwcCnt->lastState);
  }
  stpDwcCnt->updateServersCallback(error, isChanged,
                                   stpDwcCnt->updateServersParam);
}

void DWCi_MatchedCallback(int error, BOOL cancel, BOOL self, BOOL isServer, int index,
                 void* param) {
  (void)param;

  if (error == DWC_ERROR_NONE && cancel) {
    if (stpDwcCnt->matchcnt.state == 0) {
      DWCi_SetState(3);
      DWCi_ClearQR2Key_800D9688();
    }
  } else if (error == DWC_ERROR_NONE) {
    DWCi_SetState(6);
    stpDwcCnt->aid = DWCi_NodeInfoList_GetMyNodeInfo()->aid;
  }

  if (error == DWC_ERROR_NONE) {
    s32 i;
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "[**node info]\n");
    for (i = 0; i < stpDwcCnt->matchcnt.nodeCount; i++) {
      DWC_Printf(
          DWC_REPORTFLAG_DEBUG, "[%02d] aid = %d, pid = %u, qr2 pub adr=%s\n",
          i, stpDwcCnt->matchcnt.nodeList[i].aid,
          stpDwcCnt->matchcnt.nodeList[i].profileId,
          gt2AddressToString(stpDwcCnt->matchcnt.nodeList[i].publicip,
                             stpDwcCnt->matchcnt.nodeList[i].publicport, NULL));
    }
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "[**user data]\n");
    for (i = 0; i < stpDwcCnt->matchcnt.nodeCount; i++) {
      u8* ud = stpDwcCnt->matchcnt.nodeList[i].userData;
      DWC_Printf(DWC_REPORTFLAG_DEBUG,
                 "[%02d] aid = %d  buf[ 0=%d 1=%d 2=%d 3=%d ]\n", i,
                 stpDwcCnt->matchcnt.nodeList[i].aid, ud[0], ud[1], ud[2],
                 ud[3]);
    }
  }

  stpDwcCnt->matchedSCCallback(error, cancel, self, isServer, index,
                               stpDwcCnt->matchedSCParam);

  if (error != DWC_ERROR_NONE && stpDwcCnt != NULL &&
      (stpDwcCnt->state == 5 || stpDwcCnt->state == 6)) {
    DWCi_SetState(3);
  }
}

void DWCi_GPErrorCallback(GPConnection* connection, GPErrorArg* arg, void* param) {
  const char* errorCodeStr;
  const char* resultStr;
  (void)connection;
  (void)param;

  if (arg->errorCode == 0x603 || arg->errorCode == 0x901 ||
      arg->errorCode == 0xB01) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "Ignore GP ALLREADY_BUDDY or NOT_BUDDY %d.\n", arg->errorCode);
    return;
  }

  switch (arg->result) {
  case 0:
    resultStr = "GP_NO_ERROR";
    break;
  case 1:
    resultStr = "GP_MEMORY_ERROR";
    break;
  case 2:
    resultStr = "GP_PARAMETER_ERROR";
    break;
  case 3:
    resultStr = "GP_NETWORK_ERROR";
    break;
  case 4:
    resultStr = "GP_SERVER_ERROR";
    break;
  default:
    resultStr = "Unknown result!\n";
    break;
  }

  switch (arg->errorCode) {
  case 0x0000:
    errorCodeStr = "GP_GENERAL";
    break;
  case 0x0001:
    errorCodeStr = "GP_PARSE";
    break;
  case 0x0002:
    errorCodeStr = "GP_NOT_LOGGED_IN";
    break;
  case 0x0003:
    errorCodeStr = "GP_BAD_SESSKEY";
    break;
  case 0x0004:
    errorCodeStr = "GP_DATABASE";
    break;
  case 0x0005:
    errorCodeStr = "GP_NETWORK";
    break;
  case 0x0006:
    errorCodeStr = "GP_FORCED_DISCONNECT";
    break;
  case 0x0007:
    errorCodeStr = "GP_CONNECTION_CLOSED";
    break;
  case 0x0100:
    errorCodeStr = "GP_LOGIN";
    break;
  case 0x0101:
    errorCodeStr = "GP_LOGIN_TIMEOUT";
    break;
  case 0x0102:
    errorCodeStr = "GP_LOGIN_BAD_NICK";
    break;
  case 0x0103:
    errorCodeStr = "GP_LOGIN_BAD_EMAIL";
    break;
  case 0x0104:
    errorCodeStr = "GP_LOGIN_BAD_PASSWORD";
    break;
  case 0x0105:
    errorCodeStr = "GP_LOGIN_BAD_PROFILE";
    break;
  case 0x0106:
    errorCodeStr = "GP_LOGIN_PROFILE_DELETED";
    break;
  case 0x0107:
    errorCodeStr = "GP_LOGIN_CONNECTION_FAILED";
    break;
  case 0x0108:
    errorCodeStr = "GP_LOGIN_SERVER_AUTH_FAILED";
    break;
  case 0x0200:
    errorCodeStr = "GP_NEWUSER";
    break;
  case 0x0201:
    errorCodeStr = "GP_NEWUSER_BAD_NICK";
    break;
  case 0x0202:
    errorCodeStr = "GP_NEWUSER_BAD_PASSWORD";
    break;
  case 0x0300:
    errorCodeStr = "GP_UPDATEUI";
    break;
  case 0x0301:
    errorCodeStr = "GP_UPDATEUI_BAD_EMAIL";
    break;
  case 0x0400:
    errorCodeStr = "GP_NEWPROFILE";
    break;
  case 0x0401:
    errorCodeStr = "GP_NEWPROFILE_BAD_NICK";
    break;
  case 0x0402:
    errorCodeStr = "GP_NEWPROFILE_BAD_OLD_NICK";
    break;
  case 0x0500:
    errorCodeStr = "GP_UPDATEPRO";
    break;
  case 0x0501:
    errorCodeStr = "GP_UPDATEPRO_BAD_NICK";
    break;
  case 0x0600:
    errorCodeStr = "GP_ADDBUDDY";
    break;
  case 0x0601:
    errorCodeStr = "GP_ADDBUDDY_BAD_FROM";
    break;
  case 0x0602:
    errorCodeStr = "GP_ADDBUDDY_BAD_NEW";
    break;
  case 0x0603:
    errorCodeStr = "GP_ADDBUDDY_ALREADY_BUDDY";
    break;
  case 0x0700:
    errorCodeStr = "GP_AUTHADD";
    break;
  case 0x0701:
    errorCodeStr = "GP_AUTHADD_BAD_FROM";
    break;
  case 0x0702:
    errorCodeStr = "GP_AUTHADD_BAD_SIG";
    break;
  case 0x0800:
    errorCodeStr = "GP_STATUS";
    break;
  case 0x0900:
    errorCodeStr = "GP_BM";
    break;
  case 0x0901:
    errorCodeStr = "GP_BM_NOT_BUDDY";
    break;
  case 0x0A00:
    errorCodeStr = "GP_GETPROFILE";
    break;
  case 0x0A01:
    errorCodeStr = "GP_GETPROFILE_BAD_PROFILE";
    break;
  case 0x0B00:
    errorCodeStr = "GP_DELBUDDY";
    break;
  case 0x0B01:
    errorCodeStr = "GP_DELBUDDY_NOT_BUDDY";
    break;
  case 0x0C00:
    errorCodeStr = "GP_DELPROFILE";
    break;
  case 0x0C01:
    errorCodeStr = "GP_DELPROFILE_LAST_PROFILE";
    break;
  case 0x0D00:
    errorCodeStr = "GP_SEARCH";
    break;
  case 0x0D01:
    errorCodeStr = "GP_SEARCH_CONNECTION_FAILED";
    break;
  default:
    errorCodeStr = "Unknown error code!\n";
    break;
  }

  if (arg->fatal) {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "FATAL ERROR\n");
  } else {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "ERROR\n");
  }
  DWC_Printf(DWC_REPORTFLAG_ERROR, "RESULT: %s (%d)\n", resultStr, arg->result);
  DWC_Printf(DWC_REPORTFLAG_ERROR, "ERROR CODE: %s (0x%X)\n", errorCodeStr,
             arg->errorCode);
  DWC_Printf(DWC_REPORTFLAG_ERROR, "ERROR STRING: %s\n", arg->errorString);

  DWCi_HandleGPError_800D2CD4(3);
}

void DWCi_GPRecvBuddyMessageCallback_800D3648(GPConnection* connection, GPRecvBuddyMessageArg* arg,
                 void* param) {
  char verBuf[12] = {0};
  char* msg = arg->message;
  u32 verLen;
  (void)param;

  if (memcmp(msg, "GPCM", strlen("GPCM")) != 0) {
    DWC_Printf(DWC_REPORTFLAG_WARNING,
               "Received undefined buddy message. '%s'\n", msg);
    return;
  }

  msg += strlen("GPCM");
  verLen = (u32)(strchr(msg, 'v') - msg);
  strncpy(verBuf, msg, verLen);
  if (verLen > 10 || strtoul(verBuf, NULL, 10) != 0x5A) {
    DWC_Printf(DWC_REPORTFLAG_WARNING,
               "Received different version buddy message command. '%s'\n", msg);
    return;
  }

  msg += verLen + 1;
  if (memcmp(msg, "MAT", strlen("MAT")) == 0) {
    if (stpDwcCnt->state == 5 ||
        (stpDwcCnt->state == 6 &&
         (stpDwcCnt->matchcnt.qr2MatchType == 2 ||
          stpDwcCnt->matchcnt.qr2MatchType == 3))) {
      msg += strlen("MAT");
      DWCi_MatchGPRecvBuddyMsgCallback(connection, arg->profile, (u8*)msg);
    } else {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "Ignore delayed GP matching command.\n");
    }
  }
}

void DWCi_GT2ReceivedCallback(GT2Connection conn, u8* msg, s32 len, s32 reliable) {
  DWCi_RecvCallback(conn, msg, len, reliable);
}

void DWCi_GT2ClosedProcess(GT2Connection conn, s32 reason, BOOL isPseudo, s32 aid) {
  u32 profileID = 0;
  int errorCode;
  s32 i;
  DWCConnectionInfo* connInfo;
  BOOL isServer = FALSE;
  BOOL isValid;
  int dwcError;

  if (DWCi_IsShutdownMatch()) {
    DWC_Printf(DWC_REPORTFLAG_WARNING,
               "Called DWC_ShutdownFriendsMatch() with unexpected status.\n");
    return;
  }

  switch (reason) {
  case 0:
  case 1:
    dwcError = DWC_ERROR_NONE;
    errorCode = 0;
    break;
  case 2:
  case 3:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -7600;
    break;
  case 4:
    dwcError = DWC_ERROR_FATAL;
    errorCode = -7601;
    break;
  default:
    break;
  }

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "Connection was closed (reason %d) pseud(%d).\n", reason,
             isPseudo);

  if (dwcError == DWC_ERROR_NONE) {
    if (!isPseudo) {
      connInfo = (DWCConnectionInfo*)gt2GetConnectionData(conn);
      if (connInfo == NULL) {
        return;
      }
      aid = connInfo->aid;
    }

    isValid = DWCi_NodeInfoList_GetNodeInfoForAid((u8)aid) != NULL;
    if (!isPseudo) {
      DWCi_ClearTransConnection((u8)aid);
    }

    DWC_Printf(DWC_REPORTFLAG_DEBUG, "aid = %d (validity %d).\n", (u8)aid,
               isValid);

    if (DWCi_NodeInfoList_GetServerNodeInfo() != NULL && (u8)aid == DWCi_NodeInfoList_GetServerNodeInfo()->aid) {
      isServer = TRUE;
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "**** SC server was dead....****\n");
    }

    {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForAid((u8)aid);
      if (node == NULL) {
        profileID = 0;
      } else {
        profileID = (u32)node->profileId;
        DWCi_NodeInfoList_RemoveAid((u8)aid);
      }
    }

    stpDwcCnt->matchcnt.qr2NNMatchBitmap &= ~(1U << (u8)aid);

    if (isServer && !DWCi_IsBackupMine_800E6A8C()) {
      stpDwcCnt->matchcnt.serverAid = 0xFF;
    }

    if (profileID == 0) {
      if (reason == 0) {
        profileID = ((DWCConnectionInfo*)gt2GetConnectionData(
                         DWCi_GetGT2Connection((u8)aid)))
                        ->profileID;
      } else {
        profileID = stpDwcCnt->matchcnt.tempProfileId;
      }
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "**** pid(%u) is not in node info.****\n",
                 profileID);
    }

    if (!isPseudo) {
      stGt2ConnectionList[connInfo->index] = NULL;
    }
  }

  if (DWCi_IsBackupMine_800E6A8C()) {
    stpDwcCnt->matchcnt.serverDownBaseBitmap = 0;
    for (i = 0; i < DWCi_NodeInfoList_GetCount();) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (node->profileId != stpDwcCnt->matchcnt.myProfileId &&
          DWCi_GetGT2Connection(node->aid) == NULL) {
        if (stpDwcCnt->closedCallback != NULL) {
          stpDwcCnt->closedCallback(dwcError, (reason == 0) ? TRUE : FALSE,
                                    isServer, node->aid,
                                    DWCi_GetFriendListIndex(node->profileId),
                                    stpDwcCnt->closedParam);
        }
        DWCi_DeleteNode(node->aid);
      } else {
        stpDwcCnt->matchcnt.serverDownBaseBitmap |= (1U << DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid);
        i++;
      }
    }
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "[next server] serverDownBase bitmap = 0x%x\n",
               stpDwcCnt->matchcnt.serverDownBaseBitmap);
  }

  if (reason != 0 && DWC_IsServerMyself() == TRUE) {
    stpDwcCnt->matchcnt.svTick = 0;
  }

  if (!stpDwcCnt->ownCloseFlag && stpDwcCnt->state == 6 && !isValid) {
    if (stpDwcCnt->matchcnt.qr2MatchType == 2 && dwcError == DWC_ERROR_NONE) {
      DWCi_GPSetServerStatus(-1);
      DWCi_ProcessMatchSCClosing(profileID);
    }
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Closing process by matching SC.\n");
    return;
  }

  if (DWCi_ProcessMatchClosing_800DA83C(dwcError, errorCode, profileID)) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Closing process by matching.\n");
    return;
  }

  if (dwcError != DWC_ERROR_NONE) {
    DWCi_SetError(dwcError, -80000 + errorCode);
    return;
  }

  if (stpDwcCnt->matchcnt.qr2MatchType == 2) {
    if (!stpDwcCnt->ownCloseFlag) {
      DWCi_GPSetServerStatus(-1);
    } else if (DWCi_NodeInfoList_GetCount() == 1) {
      DWCi_GPSetServerStatus(TRUE);
    }
  } else if (DWCi_NodeInfoList_GetCount() == 1) {
    DWCi_GPSetServerStatus(TRUE);
  }

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "[**node info]\n");
  for (i = 0; i < stpDwcCnt->matchcnt.nodeCount; i++) {
    DWC_Printf(
        DWC_REPORTFLAG_DEBUG, "[%02d] aid = %d, pid = %u, qr2 pub adr=%s\n", i,
        stpDwcCnt->matchcnt.nodeList[i].aid,
        stpDwcCnt->matchcnt.nodeList[i].profileId,
        gt2AddressToString(stpDwcCnt->matchcnt.nodeList[i].publicip,
                           stpDwcCnt->matchcnt.nodeList[i].publicport, NULL));
  }
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "[**user data]\n");
  for (i = 0; i < stpDwcCnt->matchcnt.nodeCount; i++) {
    u8* ud = stpDwcCnt->matchcnt.nodeList[i].userData;
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "[%02d] aid = %d  buf[ 0=%d 1=%d 2=%d 3=%d ]\n", i,
               stpDwcCnt->matchcnt.nodeList[i].aid, ud[0], ud[1], ud[2], ud[3]);
  }

  if (stpDwcCnt->closedCallback != NULL && isValid) {
    stpDwcCnt->closedCallback(dwcError, (reason == 0) ? TRUE : FALSE, isServer,
                              (u8)aid, DWCi_GetFriendListIndex((s32)profileID),
                              stpDwcCnt->closedParam);
  }

  if (!stpDwcCnt->ownCloseFlag && stpDwcCnt->matchcnt.qr2MatchType == 2) {
    return;
  }

  if (DWCi_StopMeshMaking() == 1) {
    DWCi_SetMatchStatus(1);
  }

  if (DWCi_NodeInfoList_GetCount() == 1) {
    if (stpDwcCnt->ownCloseFlag) {
      DWCi_NNFreeNegotiateList();
      DWCi_SetState(3);
      DWCi_ClearQR2Key_800D9688();
      stpDwcCnt->matchcnt.serverState = 0;
    } else {
      DWCi_SetMatchStatus(10);
    }
  } else if (stpDwcCnt->matchcnt.qr2MatchType == 3 && isServer) {
    if (DWCi_NodeInfoList_GetCount() == 1 && DWCi_IsServerChangeEnabled()) {
      DWCi_SetMatchStatus(10);
    } else {
      DWCi_SetMatchStatus(8);
    }
  }
}

void DWCi_GT2ClosedCallback(GT2Connection conn, s32 reason) {
  DWCi_GT2ClosedProcess(conn, reason, FALSE, 0xFF);
}

void DWCi_GT2PingCallback(GT2Connection conn, s32 latency) {
  DWC_Printf(DWC_REPORTFLAG_TRANSPORT, "Ping: %dms\n", latency);
  DWCi_PingCallback(conn, latency);
}

void DWCi_GT2SocketErrorCallback(GT2Socket socket) {
  stLastSocketError = GOAGetLastError(gt2GetSocketSOCKET(socket));
  DWC_Printf(DWC_REPORTFLAG_ERROR, "Socket fatal error! (%d)\n",
             stLastSocketError);
  DWCi_SetError(DWC_ERROR_FATAL, -97003);
  stpDwcCnt->gt2Socket = NULL;
}

u8 DWCi_GetServerOrSubServerAID(void) {
  u8 aid = DWC_GetServerAid();
  if (aid == 0xFF) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(0);
    if (node != NULL) {
      aid = node->aid;
    }
  }
  return aid;
}
