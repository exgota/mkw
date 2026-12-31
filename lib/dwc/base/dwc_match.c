#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void* GT2Socket;
typedef void* GT2Connection;
typedef void* GPConnection;
typedef void* ServerBrowser;
typedef void* SBServer;
typedef struct qr2_implementation_s {
  u8 pad_00[0xB4];
  s32 userstatechangerequested;
} * qr2_t;

typedef struct DWCSockAddrIn {
  u8 len;
  u8 family;
  u16 port;
  u32 addr;
} DWCSockAddrIn;

typedef struct DWCConnectionInfo {
  u8 index;
  u8 aid;
  u16 reserve;
  s32 profileId;
} DWCConnectionInfo;

typedef struct DWCAccFriendData {
  u32 id_data;
  u32 userid_lo32;
  u32 playerid;
} DWCAccFriendData;

typedef struct GT2ConnectionCallbacks {
  void (*connected)(GT2Connection conn, s32 result, const char* msg, s32 len);
  void (*received)(GT2Connection conn, u8* msg, s32 len, s32 reliable);
  void (*closed)(GT2Connection conn, s32 reason);
  void (*ping)(GT2Connection conn, s32 latency);
} GT2ConnectionCallbacks;

typedef void (*DWCMatchedSCCallback)(int error, BOOL cancel, BOOL self,
                                     BOOL isServer, int index, void* param);
typedef void (*DWCNewClientCallback)(int index, void* param);
typedef int (*DWCEvalPlayerCallback)(int index, void* param);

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

typedef struct DWCNodeInfoList {
  s32 nodeCount;           // 0x000
  u32 pad_004;             // 0x004
  DWCNodeInfo nodeInfo[32]; // 0x008
} DWCNodeInfoList;         // size 0x608

typedef struct DWCNNInfo {
  u8 isQR2;      // 0x00
  u8 retryCount; // 0x01
  u16 port;      // 0x02
  u32 ip;        // 0x04
  s32 cookie;    // 0x08
} DWCNNInfo;     // size 0x0C

typedef struct DWCMatchCommandControl {
  u8 command;       // 0x00
  u8 count;         // 0x01
  u16 port;         // 0x02
  u32 ip;           // 0x04
  u32 data[32];     // 0x08
  s32 profileId;    // 0x88
  s32 len;          // 0x8C
  OSTime sendTime;  // 0x90
} DWCMatchCommandControl; // size 0x98

typedef struct DWCMatchControl {
  GPConnection* pGpObj;                   // 0x000
  GT2Socket* pGt2Socket;                  // 0x004
  GT2ConnectionCallbacks* gt2Callbacks;   // 0x008
  u8 gt2ConnectCount;                     // 0x00C
  u8 scBlockFlag;                         // 0x00D
  u16 pad_00E;                            // 0x00E
  qr2_t qr2Obj;                           // 0x010
  volatile u8 qr2MatchType;               // 0x014
  volatile u8 matchType;                  // 0x015
  volatile u8 hostState;                  // 0x016
  volatile u8 qr2NumEntry;                // 0x017
  u8 qr2IsReserved;                       // 0x018
  u8 qr2Unk19;                            // 0x019
  u16 pad_01A;                            // 0x01A
  u32 suspendBitmap;                      // 0x01C
  OSTime suspendTick;                     // 0x020
  BOOL suspendMatch;                      // 0x028
  u8 serverAid;                           // 0x02C
  u8 unk_02D;                             // 0x02D
  u8 qr2ShutdownFlag;                     // 0x02E
  u8 pad_02F;                             // 0x02F
  DWCNodeInfoList nodeList;               // 0x030..0x638
  DWCNodeInfo tempNewNodeInfo;            // 0x638..0x668
  DWCNodeInfo synNewNodeInfo;             // 0x668..0x698
  BOOL meshMaking;                        // 0x698
  s32 meshMakingState;                    // 0x69C
  DWCNodeInfo stopMeshNodeInfo;           // 0x6A0..0x6D0
  u16 qr2Port;                            // 0x6D0
  u16 pad_6D2;                            // 0x6D2
  u32 qr2IP;                              // 0x6D4
  volatile s32 qr2Reservation;            // 0x6D8
  ServerBrowser sbObj;                    // 0x6DC
  s32 sbUpdateFlag;                       // 0x6E0
  u32 pad_6E4;                            // 0x6E4
  OSTime sbUpdateWaitTick;                // 0x6E8
  OSTime sbUpdateTick;                    // 0x6F0
  u8 nnRecvCount;                         // 0x6F8
  u8 nnUnk6F9;                            // 0x6F9
  u16 nnCookieRand;                       // 0x6FA
  s32 nnLastCookie;                       // 0x6FC
  OSTime nnFailedTime;                    // 0x700
  OSTime nnFinishTime;                    // 0x708
  DWCNNInfo nnInfo;                       // 0x710..0x71C
  s32 state;                              // 0x71C
  u8 clWaitTimeoutCount;                  // 0x720
  u8 ownCloseFlag;                        // 0x721
  u8 cancelState;                         // 0x722
  u8 scResvRetryCount;                    // 0x723
  u8 synResendCount;                      // 0x724
  u8 cancelSynResendCount;                // 0x725
  u8 groupIdRetryCount;                   // 0x726
  u8 pad_727;                             // 0x727
  u16 pad_728;                            // 0x728
  u16 sbUpdateRequestTick;                // 0x72A
  u16 unk_72C;                            // 0x72C
  u16 pad_72E;                            // 0x72E
  u32 resvCheckValue;                     // 0x730
  s32 unk_734;                            // 0x734
  OSTime unk_738;                         // 0x738
  u32 unk_740;                            // 0x740
  u32 unk_744;                            // 0x744
  OSTime unk_748;                         // 0x748
  u32 unk_750;                            // 0x750
  u32 unk_754;                            // 0x754
  OSTime unk_758;                         // 0x758
  OSTime unk_760;                         // 0x760
  OSTime unk_768;                         // 0x768
  OSTime groupIdTick;                     // 0x770
  volatile s32 myProfileId;               // 0x778
  s32 reqProfileId;                       // 0x77C
  s32 matchedProfileId;                   // 0x780
  const char* gameName;                   // 0x784
  const char* secretKey;                  // 0x788
  DWCAccFriendData* friendList;           // 0x78C
  s32 friendListLen;                      // 0x790
  u8 friendIdxList[64];                   // 0x794..0x7D4
  s32 friendIdxListLen;                   // 0x7D4
  DWCMatchCommandControl cmdCnt;          // 0x7D8..0x870
  DWCMatchedSCCallback matchedSCCallback; // 0x870
  void* matchedSCParam;                   // 0x874
  DWCNewClientCallback newClientCallback; // 0x878
  void* newClientParam;                   // 0x87C
  DWCEvalPlayerCallback evalCallback;     // 0x880
  void* evalParam;                        // 0x884
  u32 serverDownQueryBitmap;              // 0x888
  u32 serverDownBaseBitmap;               // 0x88C
  u32 groupId;                            // 0x890
  u8 unk_894;                             // 0x894
  u8 isGroupIdMatch;                      // 0x895
  u8 svDownRetryCount;                    // 0x896
  u8 unk_897;                             // 0x897
  OSTime svTick;                          // 0x898
  u8 searchHostStateFlag;                 // 0x8A0
  u8 unk_8A1;                             // 0x8A1
  u16 pad_8A2;                            // 0x8A2
  void* unk_8A4;                          // 0x8A4
  u8 myUserData[4];                       // 0x8A8
  void* unk_8AC;                          // 0x8AC
  u32 serverPollingUID;                   // 0x8B0
  u32 pad_8B4;                            // 0x8B4
  OSTime unk_8B8;                         // 0x8B8
} DWCMatchControl;                        // size 0x8C0

typedef struct DWCMatchKey {
  u8 keyID;
  u8 isStr;
  u16 pad;
  char* keyStr;
  const void* value;
} DWCMatchKey;

#define DWC_MATCH_KEY_MAX 154
#define NUM_RESERVED_KEYS 100

#define DWC_MS_TO_TICKS(ms) ((u64)(OS_TIMER_CLOCK / 1000) * (u32)(ms))
static u16 DWCi_HToLE16(u16 x) {
  return (u16)(((s32)x >> 8) | (x << 8));
}
static u32 DWCi_HToLE32(u32 x) {
  u32 y = ((x >> 8) & 0x00FF00FF) | ((x << 8) & 0xFF00FF00);
  return (y >> 16) | (y << 16);
}

typedef struct DWCMatchCommandPacket {
  char header[4]; // 0x00
  u32 version;    // 0x04
  u8 command;     // 0x08
  u8 len;         // 0x09
  u16 qr2Port;    // 0x0A
  u32 qr2IP;      // 0x0C
  u32 profileId;  // 0x10
  u32 data[32];   // 0x14
} DWCMatchCommandPacket;

static DWCMatchKey s_matchKeys[DWC_MATCH_KEY_MAX];
static s32 s_meshRetryMax = 5;

static OSTime s_lastStateTime;
static DWCMatchControl* s_stpMatchCnt;
static inline DWCMatchControl* DWCi_GetMatchCnt(void) { return s_stpMatchCnt; }
static inline OSTime DWCi_GetTick(void) { return OSGetTime(); }
static inline s32 DWCi_GetHostState(void) { return DWCi_GetMatchCnt()->hostState; }
// Reads the state as a plain word: the compiler then keeps later member reads separate.
static inline s32 DWCi_GetMatchState(void) { return *(s32*)&s_stpMatchCnt->state; }
static BOOL s_nnFreeFlag;
static BOOL s_inNNCallback;
static BOOL s_sbFreeFlag;
static BOOL s_inSBUpdate;
static char* s_matchFilter;

extern const char* s_stateStr[21];

// External GameSpy / RVL / DWC declarations
extern char NNMagicData[];
extern void NNThink(void);
extern void NNProcessData(void* data, int len, void* fromaddr);
extern void NNFreeNegotiateList(void);
extern void NNCancel(int cookie);
extern int NNBeginNegotiationWithSocket(int gamesocket, int cookie,
                                        int clientindex, void* progresscallback,
                                        void* completedcallback, void* userdata);
extern void qr2_think(qr2_t qrec);
extern void qr2_parse_queryA(qr2_t qrec, char* query, int len, void* sender);
extern void qr2_shutdown(qr2_t qrec);
extern void qr2_register_keyA(int keyid, const char* key);
extern int qr2_init_socketA(qr2_t* qrec, int s, int boundport,
                            const char* gamename, const char* secret_key,
                            int ispublic, int natnegotiate, void* server_key_cb,
                            void* player_key_cb, void* team_key_cb,
                            void* key_list_cb, void* playerteam_count_cb,
                            void* adderror_cb, void* userdata);
extern void qr2_register_publicaddress_callback(qr2_t qrec, void* callback);
extern void qr2_register_natneg_callback(qr2_t qrec, void* callback);
extern void qr2_register_clientmessage_callback(qr2_t qrec, void* callback);
extern void qr2_send_statechanged(qr2_t qrec);
extern void qr2_buffer_add_int(void* outbuf, int value);
extern void qr2_buffer_addA(void* outbuf, const char* value);
extern void qr2_keybuffer_add(void* keybuffer, int keyid);

extern ServerBrowser ServerBrowserNewA(const char* queryForGamename,
                                       const char* queryFromGamename,
                                       const char* queryFromKey,
                                       int queryFromVersion,
                                       int maxConcUpdates, int queryVersion,
                                       int lanBrowse, void* callback,
                                       void* instance);
extern void ServerBrowserFree(ServerBrowser sb);
extern void ServerBrowserClear(ServerBrowser sb);
extern int ServerBrowserThink(ServerBrowser sb);
extern int ServerBrowserState(ServerBrowser sb);
extern int ServerBrowserCount(ServerBrowser sb);
extern SBServer ServerBrowserGetServer(ServerBrowser sb, int index);
extern void ServerBrowserRemoveServer(ServerBrowser sb, SBServer server);
extern void ServerBrowserSortA(ServerBrowser sb, int ascending,
                               const char* sortkey, int comparemode);
extern int ServerBrowserLimitUpdateA(ServerBrowser sb, int async,
                                     int disconnectOnComplete,
                                     const u8* basicFields, int numBasicFields,
                                     const char* serverFilter, int maxServers);
extern u32 ServerBrowserGetMyPublicIPAddr(ServerBrowser sb);
extern int ServerBrowserSendNatNegotiateCookieToServerA(ServerBrowser sb,
                                                        const char* ip,
                                                        u16 port, int cookie);
extern int ServerBrowserSendMessageToServerA(ServerBrowser sb, const char* ip,
                                             u16 port, const char* data,
                                             int len);
extern int SBServerGetIntValueA(SBServer server, const char* key, int idefault);
extern const char* SBServerGetStringValueA(SBServer server, const char* key,
                                           const char* sdefault);
extern void SBServerAddIntKeyValue(SBServer server, const char* key, int value);
extern const char* SBServerGetPublicAddress(SBServer server);
extern u32 SBServerGetPublicInetAddress(SBServer server);
extern u16 SBServerGetPublicQueryPort(SBServer server);
extern const char* SBServerGetPrivateAddress(SBServer server);
extern u32 SBServerGetPrivateInetAddress(SBServer server);
extern u16 SBServerGetPrivateQueryPort(SBServer server);
extern BOOL SBServerHasPrivateAddress(SBServer server);

extern int gpIsBuddy(GPConnection* conn, s32 profileId);
extern int gpSendBuddyMessageA(GPConnection* conn, s32 profileId,
                               const char* message);

extern void gt2Think(GT2Socket socket);
extern int gt2Connect(GT2Socket socket, GT2Connection* connection,
                      const char* remoteAddress, const u8* message, int len,
                      int timeout, GT2ConnectionCallbacks* callbacks,
                      int blocking);
extern int gt2Accept(GT2Connection connection,
                     GT2ConnectionCallbacks* callbacks);
extern void gt2Reject(GT2Connection connection, const u8* message, int len);
extern void gt2SetConnectionData(GT2Connection connection, void* data);
extern u16 gt2GetRemotePort(GT2Connection connection);
extern void gt2CloseConnectionHard(GT2Connection connection);
extern void gt2CloseAllConnectionsHard(GT2Socket socket);
extern u16 gt2GetLocalPort(GT2Socket socket);
extern int gt2GetSocketSOCKET(GT2Socket socket);
extern const char* gt2AddressToString(u32 ip, u16 port, char* string);

extern u32 SOGetHostID(void);
extern u32 SONtoHl(u32 netlong);
extern u16 SOHtoNs(u16 hostshort);
extern u16 SONtoHs(u16 netshort);

extern s32 DWC_GetState(void);
extern BOOL DWC_IsServerMyself(void);
extern u8 DWC_GetMyAid(void);
extern u32 DWC_GetAidBitmap(void);
extern int DWC_GetNumConnectionHost(void);
extern int DWC_CloseConnectionHard(u8 aid);
extern void DWC_CloseAllConnectionsHard(void);
extern int DWC_Base64Encode(const char* src, u32 srclen, char* dst, u32 dstlen);
extern int DWC_Base64Decode(const char* src, u32 srclen, char* dst, u32 dstlen);
extern GT2Connection DWCi_GetGT2Connection(u8 aid);
extern void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size);
extern s32 DWC_SetCommonKeyValueString(const char* key, const char* value,
                                       char* string, char sep);
extern s32 DWC_AddCommonKeyValueString(const char* key, const char* value, char* string,
                       char sep);
extern u32 DWCi_GetMathRand32(u32 max);
extern s32 DWCi_GetFriendListIndex(s32 profileId);
extern s32 DWCi_SetGPStatus(s32 status, const char* statusString, BOOL flag);
extern void DWCi_StopFriendProcess(int error, int errorCode);
extern void DWCi_StopLogin(int error, int errorCode);
extern int DWCi_GT2GetConnectionListIdx(void);
extern GT2Connection* DWCi_GetGT2ConnectionByIdx(int idx);
extern GT2Connection* DWCi_GetGT2ConnectionByProfileID(s32 profileId, BOOL flag);
extern DWCConnectionInfo* DWCI_GetConnectionInfoByIdx(int idx);
extern void DWCi_SendReliable(s32 type, u8 aid, const void* data, s32 len);
extern void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid);
extern void DWCi_SendUnreliable(u8 myAid, u8 dstAid, const void* data, s32 len,
                       s32 flag);

// Forward declarations for dwc_match functions
int DWCi_QR2Startup_800D4E58(s32 profileId);
void DWCi_StopMatch(int error, int errorCode);
s32 DWCi_GPSetServerStatus(s32 status);
void DWCi_ResetMatchParam_800DAE54(s32 mode);
void DWCi_SetMatchCommonParam(u8 matchType, u8 numEntry, DWCMatchedSCCallback callback,
                 void* param);
void DWCi_CloseMatch(void);
int DWCi_SBUpdateAsync(s32 profileId);
int DWCi_SendMatchCommand_800DBD38(u8 cmd, s32 profileId, u32 ip, u16 port, const void* data,
                s32 len);
BOOL DWCi_ProcessRecvMatchCommand(u8 cmd, s32 profileId, u32 ip, u16 port, const u32* data,
                 s32 len);
u8 DWCi_CheckResvCommand_800DE6B8(s32 profileId, u32 ip, u16 port, u32 matchType, BOOL isGroupId,
               const u8* userData);
u8 DWCi_CheckResvCommand_Sub(s32 profileId, u32 ip, u16 port, u32 matchType, BOOL isGroupId,
               const u8* userData);
int DWCi_ProcessResvOK(s32 profileId, u32 ip, u16 port);
int DWCi_SendResvCommand_800DEDDC(s32 profileId, BOOL flag);
BOOL DWCi_RetryReserving(s32 param);
static BOOL DWCi_CancelPreConnectedServer(s32 profileId);
BOOL DWCi_CancelPreConnectedServerProcessWithResetLevel(s32 param1, s32 param2);
BOOL DWCi_RestartFromTimeout_800DF74C(s32 profileId, int error, int errorCode);
void DWCi_PostProcessConnection(s32 type);
void DWCi_DoCancelMatch(void);
void DWCi_RestartFromCancel_800E0F90(s32 param);
BOOL DWCi_CloseShutdownClientSC(u32 aidBitmap);
void DWCi_SendMatchSynPacket_800E1590(u8 aid, s32 type);
BOOL DWCi_ProcessMatchSynTimeout_800E1944(void);
BOOL DWCi_ProcessCancelMatchSynCommand(s32 profileId, u8 cmd, u32 data0);
BOOL DWCi_ProcessCancelMatchSynTimeout(void);
int DWCi_HandleGPError_800E27AC(int err);
int DWCi_HandleSBError_800E2990(int err);
int DWCi_HandleQR2Error_800E2B98(int err);
int DWCi_HandleNNError_800E2DF0(int err);
int DWCi_HandleGT2Error_800E2FC4(int err);
void DWCi_SBCallback(ServerBrowser sb, int reason, SBServer server,
                     void* instance);
void DWCi_SBPrintServerData(SBServer server);
BOOL DWCi_EvaluateServers_800E48C8(BOOL sortFlag);
void DWCi_RandomizeServers(void);
void DWCi_QR2ServerKeyCallback_800E4C88(int keyid, void* outbuf, void* userdata);
void DWCi_QR2PlayerKeyCallback(int keyid, int index, void* outbuf, void* userdata);
void DWCi_QR2TeamKeyCallback(int keyid, int index, void* outbuf, void* userdata);
void DWCi_QR2KeyListCallback_800E5524(int keytype, void* keybuffer, void* userdata);
int DWCi_QR2CountCallback(int keytype, void* userdata);
void DWCi_QR2AddErrorCallback_800E5634(int error, char* errmsg, void* userdata);
void DWCi_QR2PublicAddrCallback(u32 ip, u16 port, void* userdata);
void DWCi_QR2NatnegCallback(int cookie, void* userdata);
void DWCi_HandleGT2UnreliableMatchCommandMessage(const u8* data, s32 len);
void DWCi_QR2ClientMsgCallback(char* data, int len, void* userdata);
void DWCi_NNProgressCallback_800E5B58(int state, void* userdata);
void DWCi_NNCompletedCallback_800E5B70(int result, int gamesocket, DWCSockAddrIn* remoteaddr,
                 DWCNNInfo* nnInfo);
BOOL DWCi_SendServerDownQuery_800E6974(void);
BOOL DWCi_IsBackupMine_800E6A8C(void);
void DWCi_SetupGameServer_InterChange(BOOL createNewGroup);
s32 DWCi_SendServerPolling_800E6D90(BOOL force);
BOOL DWCi_ProcessRequestMatch(u8 aid, BOOL suspend, BOOL sendReply);
BOOL DWCi_StartMatch(void);
BOOL DWCi_RequestSuspendMatchAsync_800E7798(BOOL suspend);
void DWCi_SetMatchStatus(s32 state);
s32 DWCi_NodeInfoList_GetCount(void);
static void DWCi_SendTypeMatchAck(void);
BOOL DWCi_NodeInfoList_RemoveProfileID(s32 profileId);
DWCNodeInfo* DWCi_NodeInfoList_GetMyNodeInfo(void);
DWCNodeInfo* DWCi_NodeInfoList_GetServerNodeInfo(void);
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForIndex(s32 idx);
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileId(s32 profileId);
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForAid(u8 aid);
u8 DWCi_NodeInfoList_GetFreeAid(void);
OSTime DWCi_GetNextMeshMakeTryTick(void);
BOOL DWCi_StopMeshMaking(void);

static inline void DWCi_ResetAllLastSomeDataRecvTime(void) {
  int i;
  for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    DWCi_ResetLastSomeDataRecvTimeByAid(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid);
  }
}

static void DWCi_InsertNodeInfoHead(const DWCNodeInfo* node) {
  int i;
  if (DWCi_GetMatchCnt()->nodeList.nodeCount == 32) {
    return;
  }
  for (i = DWCi_GetMatchCnt()->nodeList.nodeCount; i > 0; i--) {
    DWCi_GetMatchCnt()->nodeList.nodeInfo[i] =
        DWCi_GetMatchCnt()->nodeList.nodeInfo[i - 1];
  }
  DWCi_GetMatchCnt()->nodeList.nodeInfo[0] = *node;
  DWCi_GetMatchCnt()->nodeList.nodeCount++;
}

static void DWCi_ClearMatchKeys(void) {
  int i;
  for (i = 0; i < DWC_MATCH_KEY_MAX; i++) {
    if (s_matchKeys[i].keyStr != NULL) {
      DWC_Free(4, s_matchKeys[i].keyStr, 0);
    }
  }
  memset(s_matchKeys, 0, sizeof(s_matchKeys));
}

static BOOL DWCi_IsPrivateIP(u32 ip) {
  u32 b0 = (ip >> 24) & 0xFF;
  u32 b1 = (ip >> 16) & 0xFF;
  if (b0 == 10) {
    return TRUE;
  }
  if (b0 == 172 && b1 >= 16 && b1 <= 31) {
    return TRUE;
  }
  if (b0 == 192 && b1 == 168) {
    return TRUE;
  }
  return FALSE;
}

static inline int DWCi_MakeSBFilter(char* filter, u32 pid, u8 numEntry, u8 matchType, u32 hostState) {
  return snprintf(
      filter, 256,
      "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s = %u and %s = %u",
      "dwc_mver", 90, "dwc_pid", pid, numEntry, numEntry, "dwc_mtype",
      matchType, "dwc_hoststate", hostState, "dwc_suspend", 0);
}

static void DWCi_CreateNewGroupId(void) {
  u32 gid = DWCi_GetMatchCnt()->myProfileId + DWCi_GetMathRand32(10000000) + 100000000;
  DWC_Printf(DWC_REPORTFLAG_INFO, "Create New Group ID:%u\n", gid);
  DWCi_GetMatchCnt()->groupId = gid;
}

// [0] DWCi_NNFreeNegotiateList
void DWCi_NNFreeNegotiateList(void) {
  if (!s_inNNCallback) {
    NNFreeNegotiateList();
  } else {
    s_nnFreeFlag = TRUE;
  }
}

// [1] DWC_RegisterMatchingStatus
BOOL DWC_RegisterMatchingStatus(void) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_RegisterMatchingStatus() was called!!\n");

  if (s_stpMatchCnt == NULL || DWCi_GetMatchCnt()->myProfileId == 0 ||
      DWCi_IsError()) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "But ignored.\n");
    return FALSE;
  }

  if (DWCi_GetMatchCnt()->qr2ShutdownFlag == 1) {
    if (DWCi_GetMatchCnt()->qr2Obj != NULL) {
      qr2_shutdown(DWCi_GetMatchCnt()->qr2Obj);
      DWCi_GetMatchCnt()->qr2Obj = NULL;
    }
    DWCi_GetMatchCnt()->qr2ShutdownFlag = 0;
  }

  if (DWCi_QR2Startup_800D4E58(DWCi_GetMatchCnt()->myProfileId) != 0) {
    return FALSE;
  }
  return TRUE;
}

// [3] DWC_IsValidMatchCancel (forward used by DWC_CancelMatch? Let's keep exact order!)
BOOL DWC_IsValidMatchCancel(void);

// [2] DWC_CancelMatch
BOOL DWC_CancelMatch(void) {
  if (DWC_IsValidMatchCancel()) {
    DWCi_DoCancelMatch();
    return TRUE;
  }
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "Now unable to cancel.\n");
  return FALSE;
}

// [3] DWC_IsValidMatchCancel
BOOL DWC_IsValidMatchCancel(void) {
  if (DWCi_IsError()) {
    return FALSE;
  }
  if (s_stpMatchCnt == NULL || DWC_GetState() != 5 ||
      DWCi_GetMatchCnt()->cancelState) {
    return FALSE;
  }
  return TRUE;
}

static u8 DWCi_GetFreeKeyID(void) {
  u8 i;
  for (i = 0; i < DWC_MATCH_KEY_MAX; i++) {
    if (s_matchKeys[i].keyID == 0) {
      return (u8)(i + NUM_RESERVED_KEYS);
    }
  }
  return 0;
}

// [4] DWC_AddMatchKeyInt
u8 DWC_AddMatchKeyInt(u8 keyID, const char* keyString, const s32* valueSrc) {
  int idx;

  if (keyString == NULL || valueSrc == NULL) {
    return 0;
  }

  if (keyID >= NUM_RESERVED_KEYS &&
      s_matchKeys[keyID - NUM_RESERVED_KEYS].keyID != 0) {
    if (s_matchKeys[keyID - NUM_RESERVED_KEYS].keyStr != NULL &&
        strcmp(s_matchKeys[keyID - NUM_RESERVED_KEYS].keyStr, keyString) != 0) {
      return 0;
    }
  } else {
    keyID = DWCi_GetFreeKeyID();
    if (keyID == 0) {
      return 0;
    }
  }

  idx = keyID - NUM_RESERVED_KEYS;
  s_matchKeys[idx].keyID = keyID;
  s_matchKeys[idx].isStr = 0;
  s_matchKeys[idx].pad = 0;
  if (s_matchKeys[idx].keyStr != NULL) {
    DWC_Free(4, s_matchKeys[idx].keyStr, 0);
  }
  s_matchKeys[idx].keyStr = (char*)DWC_Alloc(4, strlen(keyString) + 1);
  if (s_matchKeys[idx].keyStr == NULL) {
    DWCi_StopMatch(9, -80001);
    return 0;
  }
  strcpy(s_matchKeys[idx].keyStr, keyString);
  DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWC_AddMatchKeyInt: key='%s', value=%d\n",
             keyString, *valueSrc);
  s_matchKeys[idx].value = valueSrc;
  qr2_register_keyA(keyID, s_matchKeys[idx].keyStr);
  return keyID;
}

// [5] DWC_AddMatchKeyString
u8 DWC_AddMatchKeyString(u8 keyID, const char* keyString,
                         const char* valueSrc) {
  int idx;

  if (keyString == NULL || valueSrc == NULL) {
    return 0;
  }

  if (keyID >= NUM_RESERVED_KEYS &&
      s_matchKeys[keyID - NUM_RESERVED_KEYS].keyID != 0) {
    if (s_matchKeys[keyID - NUM_RESERVED_KEYS].keyStr != NULL &&
        strcmp(s_matchKeys[keyID - NUM_RESERVED_KEYS].keyStr, keyString) != 0) {
      return 0;
    }
  } else {
    keyID = DWCi_GetFreeKeyID();
    if (keyID == 0) {
      return 0;
    }
  }

  idx = keyID - NUM_RESERVED_KEYS;
  s_matchKeys[idx].keyID = keyID;
  s_matchKeys[idx].isStr = 1;
  s_matchKeys[idx].pad = 0;
  if (s_matchKeys[idx].keyStr != NULL) {
    DWC_Free(4, s_matchKeys[idx].keyStr, 0);
  }
  s_matchKeys[idx].keyStr = (char*)DWC_Alloc(4, strlen(keyString) + 1);
  if (s_matchKeys[idx].keyStr == NULL) {
    DWCi_StopMatch(9, -80001);
    return 0;
  }
  strcpy(s_matchKeys[idx].keyStr, keyString);
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "DWC_AddMatchKeyString: key='%s' value='%s'\n", keyString,
             valueSrc);
  s_matchKeys[idx].value = valueSrc;
  qr2_register_keyA(keyID, s_matchKeys[idx].keyStr);
  return keyID;
}

// Dead-stripped in MKW, kept so its .data strings match original pool layout
BOOL DWC_SetMatchingMode(u8 mode) {
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "!!DWC_SetMatchingMode() was called!! newMode 0x%02x\n", mode);
  if (s_stpMatchCnt == NULL) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "!!but mode cannot set. ignored.\n");
    return FALSE;
  }
  return TRUE;
}

// [6] DWC_GetGroupId
u32 DWC_GetGroupId(void) {
  if (s_stpMatchCnt == NULL) {
    return 0;
  }
  return DWCi_GetMatchCnt()->groupId;
}

// [7] DWC_RequestSuspendMatchAsync
BOOL DWC_RequestSuspendMatchAsync(BOOL suspend) {
  return DWCi_RequestSuspendMatchAsync_800E7798(suspend);
}

static BOOL DWCi_IsServerSuspendable(void) {
  if (DWC_IsServerMyself()) {
    if (DWCi_GetMatchCnt()->state == 12 || DWCi_GetMatchCnt()->state == 20) {
      return TRUE;
    }
    return FALSE;
  }
  return TRUE;
}

// [8] DWC_GetSuspendMatch
BOOL DWC_GetSuspendMatch(void) {
  int suspend = -1;
  u32 bitmap;

  if (s_stpMatchCnt == NULL) {
    return FALSE;
  }
  if (DWCi_GetMatchCnt()->state == 20) {
    return TRUE;
  }
  if (DWCi_GetMatchCnt()->hostState == 0) {
    return FALSE;
  }

  bitmap = DWCi_GetMatchCnt()->suspendBitmap;
  bitmap &= DWC_GetAidBitmap();
  if (!DWCi_IsServerSuspendable()) {
    bitmap &= ~(1 << DWC_GetMyAid());
  }

  if ((bitmap ^ DWC_GetAidBitmap()) == 0) {
    suspend = 1;
  } else if ((bitmap & DWC_GetAidBitmap()) == 0) {
    suspend = 0;
  }

  if (suspend != -1) {
    DWCi_GetMatchCnt()->suspendMatch = (suspend == 1) ? TRUE : FALSE;
  }
  return DWCi_GetMatchCnt()->suspendMatch;
}

// [9] DWC_GetConnectionUserData
BOOL DWC_GetConnectionUserData(u8 aid, void* userData) {
  DWCNodeInfo* node;

  if (userData == NULL) {
    return FALSE;
  }
  if (DWCi_GetMatchCnt()->nodeList.nodeCount == 0) {
    return FALSE;
  }
  if (aid == DWC_GetMyAid()) {
    memcpy(userData, DWCi_GetMatchCnt()->myUserData, 4);
    return TRUE;
  }
  node = DWCi_NodeInfoList_GetNodeInfoForAid(aid);
  if (node != NULL) {
    memcpy(userData, node->userData, 4);
    return TRUE;
  }
  return FALSE;
}

// [10] DWCi_MatchInit
void DWCi_MatchInit(DWCMatchControl* matchcnt, GPConnection* pGpObj,
                 GT2Socket* pGt2Socket, GT2ConnectionCallbacks* gt2Callbacks,
                 const char* gameName, const char* secretKey,
                 DWCAccFriendData* friendList, s32 friendListLen) {
  s_stpMatchCnt = matchcnt;
  s_lastStateTime = DWCi_GetTick();

  DWCi_GetMatchCnt()->pGpObj = pGpObj;
  DWCi_GetMatchCnt()->pGt2Socket = pGt2Socket;
  DWCi_GetMatchCnt()->gt2Callbacks = gt2Callbacks;
  DWCi_GetMatchCnt()->qr2Obj = NULL;
  DWCi_GetMatchCnt()->qr2IP = 0;
  DWCi_GetMatchCnt()->qr2Port = 0;
  DWCi_GetMatchCnt()->sbObj = NULL;

  DWCi_SetMatchStatus(0);

  DWCi_GetMatchCnt()->qr2Unk19 = 0;
  DWCi_GetMatchCnt()->myProfileId = 0;
  DWCi_GetMatchCnt()->gameName = gameName;
  DWCi_GetMatchCnt()->secretKey = secretKey;
  DWCi_GetMatchCnt()->friendList = friendList;
  DWCi_GetMatchCnt()->friendListLen = friendListLen;
  memset(DWCi_GetMatchCnt()->friendIdxList, 0, sizeof(DWCi_GetMatchCnt()->friendIdxList));
  DWCi_GetMatchCnt()->friendIdxListLen = 0;
  DWCi_GetMatchCnt()->matchedSCCallback = NULL;
  DWCi_GetMatchCnt()->matchedSCParam = NULL;
  DWCi_GetMatchCnt()->evalCallback = NULL;
  DWCi_GetMatchCnt()->evalParam = NULL;
  DWCi_GetMatchCnt()->serverDownQueryBitmap = 0;
  DWCi_GetMatchCnt()->serverDownBaseBitmap = 0;
  DWCi_GetMatchCnt()->groupId = 0;
  DWCi_GetMatchCnt()->unk_894 = 0;
  DWCi_GetMatchCnt()->isGroupIdMatch = 0;
  DWCi_GetMatchCnt()->matchType = 0;
  DWCi_GetMatchCnt()->hostState = 0;
  DWCi_GetMatchCnt()->sbUpdateTick = 0;
  DWCi_GetMatchCnt()->serverPollingUID = 0;
  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "ServerBrowserLimitUpdate timeout reset.(%s)\n", __func__);
  DWCi_GetMatchCnt()->unk_8A1 = 1;
  memset(&DWCi_GetMatchCnt()->nodeList, 0, sizeof(DWCNodeInfoList));
  memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  DWCi_ClearMatchKeys();
  DWCi_ResetMatchParam_800DAE54(0);
}

// [11] DWCi_QR2Startup_800D4E58 (DWCi_QR2Startup)
int DWCi_QR2Startup_800D4E58(s32 profileId) {
  int ret;
  int i;

  if (DWCi_GetMatchCnt()->qr2Obj != NULL) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "QR2 is already set up.\n");
    return 0;
  }

  DWCi_GetMatchCnt()->myProfileId = profileId;

  for (i = 0; i < 1; i++) {
    ret = qr2_init_socketA(&DWCi_GetMatchCnt()->qr2Obj,
                           gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->pGt2Socket),
                           gt2GetLocalPort(*DWCi_GetMatchCnt()->pGt2Socket),
                           DWCi_GetMatchCnt()->gameName,
                           DWCi_GetMatchCnt()->secretKey, 1, 1, DWCi_QR2ServerKeyCallback_800E4C88,
                           DWCi_QR2PlayerKeyCallback, DWCi_QR2TeamKeyCallback, DWCi_QR2KeyListCallback_800E5524, DWCi_QR2CountCallback,
                           DWCi_QR2AddErrorCallback_800E5634, NULL);

    if (ret != 0) {
      qr2_shutdown(DWCi_GetMatchCnt()->qr2Obj);
      DWCi_GetMatchCnt()->qr2Obj = NULL;
      if (ret != 3 || i == 0) {
        DWCi_HandleQR2Error_800E2B98(ret);
        return ret;
      }
    } else {
      break;
    }
  }

  DWCi_GetMatchCnt()->qr2IP = 0;
  DWCi_GetMatchCnt()->qr2Port = 0;
  qr2_register_publicaddress_callback(DWCi_GetMatchCnt()->qr2Obj, DWCi_QR2PublicAddrCallback);
  qr2_register_natneg_callback(DWCi_GetMatchCnt()->qr2Obj, DWCi_QR2NatnegCallback);
  qr2_register_clientmessage_callback(DWCi_GetMatchCnt()->qr2Obj, DWCi_QR2ClientMsgCallback);
  qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
  return ret;
}

// [12] DWCi_ConnectToAnybodyAsync_800D4FE4 (DWCi_ConnectToAnybodyAsync)
void DWCi_ConnectToAnybodyAsync_800D4FE4(u8 numEntry, const char* addFilter,
                 DWCMatchedSCCallback matchedCallback, void* matchedParam,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCEvalPlayerCallback evalCallback, void* evalParam,
                 void* unk8A4, const void* userData, void* unk8AC) {
  if (s_matchFilter != NULL) {
    DWC_Free(4, s_matchFilter, 0);
    s_matchFilter = NULL;
  }

  if (addFilter != NULL) {
    char tmpBuf[256];
    int baseLen;
    int maxFilterLen;

    baseLen = DWCi_MakeSBFilter(tmpBuf, -1, 32, 3, 2);
    maxFilterLen = (int)(sizeof(tmpBuf) - baseLen - strlen(" and ()"));
    s_matchFilter = (char*)DWC_Alloc(4, maxFilterLen);
    if (s_matchFilter == NULL) {
      DWCi_StopMatch(9, -80001);
      return;
    }
    DWCi_Np_CPUCopyFast(s_matchFilter, addFilter, maxFilterLen);
    *(s_matchFilter + maxFilterLen - 1) = '\0';
  }

  DWCi_SetMatchCommonParam(0, numEntry, matchedCallback, matchedParam);
  DWCi_GetMatchCnt()->newClientCallback = newClientCallback;
  DWCi_GetMatchCnt()->newClientParam = newClientParam;
  DWCi_GetMatchCnt()->evalCallback = evalCallback;
  DWCi_GetMatchCnt()->evalParam = evalParam;
  DWCi_GetMatchCnt()->unk_8A4 = unk8A4;
  if (userData != NULL) {
    memcpy(DWCi_GetMatchCnt()->myUserData, userData, 4);
  } else {
    memset(DWCi_GetMatchCnt()->myUserData, 0, 4);
  }
  DWCi_GetMatchCnt()->unk_8AC = unk8AC;

  DWCi_SetMatchStatus(20);

  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    DWCi_GetMatchCnt()->sbObj = ServerBrowserNewA(
        DWCi_GetMatchCnt()->gameName, DWCi_GetMatchCnt()->gameName,
        DWCi_GetMatchCnt()->secretKey, 0, 20, 1, 0, DWCi_SBCallback, NULL);
  }
  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    if (DWCi_HandleSBError_800E2990(5)) {
      return;
    }
  }

  DWCi_GPSetServerStatus(3);

  if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->myProfileId))) {
    return;
  }

  if (DWCi_GetMatchCnt()->qr2Obj == NULL) {
    DWCi_QR2Startup_800D4E58(DWCi_GetMatchCnt()->myProfileId);
  }
}

// [13] DWCi_SetupGameServer_800D54A0 (DWCi_SetupGameServer)
void DWCi_SetupGameServer_800D54A0(u8 maxEntry, DWCMatchedSCCallback matchedCallback,
                 void* matchedParam, DWCNewClientCallback newClientCallback,
                 void* newClientParam, void* unk8A4, const void* userData,
                 void* unk8AC) {
  DWCi_SetMatchCommonParam(2, maxEntry, matchedCallback, matchedParam);
  DWCi_GetMatchCnt()->newClientCallback = newClientCallback;
  DWCi_GetMatchCnt()->newClientParam = newClientParam;
  DWCi_GetMatchCnt()->unk_8A4 = unk8A4;
  if (userData != NULL) {
    memcpy(DWCi_GetMatchCnt()->myUserData, userData, 4);
  } else {
    memset(DWCi_GetMatchCnt()->myUserData, 0, 4);
  }
  DWCi_GetMatchCnt()->unk_8AC = unk8AC;

  DWCi_SetMatchStatus(20);

  if (DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(5))) {
    return;
  }

  DWCi_GetMatchCnt()->hostState = 2;

  if (DWCi_GetMatchCnt()->qr2Obj == NULL) {
    DWCi_QR2Startup_800D4E58(DWCi_GetMatchCnt()->myProfileId);
  }

  DWCi_CreateNewGroupId();

  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    DWCi_GetMatchCnt()->sbObj = ServerBrowserNewA(
        DWCi_GetMatchCnt()->gameName, DWCi_GetMatchCnt()->gameName,
        DWCi_GetMatchCnt()->secretKey, 0, 20, 1, 0, DWCi_SBCallback, NULL);
  }

  qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
  if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->myProfileId))) {
    return;
  }
}

// [14] DWCi_ConnectToGameServerAsync_800D577C (DWCi_ConnectToGameServerAsync)
void DWCi_ConnectToGameServerAsync_800D577C(s32 serverProfileId, DWCMatchedSCCallback matchedCallback,
                 void* matchedParam, DWCNewClientCallback newClientCallback,
                 void* newClientParam, void* unk8A4, const void* userData,
                 void* unk8AC) {
  DWCNodeInfo savedTempNode;
  DWCNodeInfo savedOwnNode;
  DWCNodeInfo dummyNode;

  if (DWCi_GetMatchCnt()->isGroupIdMatch) {
    savedTempNode = DWCi_GetMatchCnt()->tempNewNodeInfo;
    savedOwnNode = *DWCi_NodeInfoList_GetMyNodeInfo();
  }

  DWCi_SetMatchCommonParam(3, 0, matchedCallback, matchedParam);

  if (!DWCi_GetMatchCnt()->isGroupIdMatch) {
    memset(&dummyNode, 0, sizeof(DWCNodeInfo));
    memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
    DWCi_GetMatchCnt()->tempNewNodeInfo.aid = 0xFF;
    DWCi_GetMatchCnt()->tempNewNodeInfo.profileId = serverProfileId;
  } else {
    DWCi_GetMatchCnt()->tempNewNodeInfo = savedTempNode;
    if (DWCi_GetMatchCnt()->nodeList.nodeCount != 32) {
      int i;
      for (i = DWCi_GetMatchCnt()->nodeList.nodeCount; i > 0; i--) {
        DWCi_GetMatchCnt()->nodeList.nodeInfo[i] =
            DWCi_GetMatchCnt()->nodeList.nodeInfo[i - 1];
      }
      DWCi_GetMatchCnt()->nodeList.nodeInfo[0] = savedOwnNode;
      DWCi_GetMatchCnt()->nodeList.nodeCount++;
    }
    DWCi_Np_CPUCopyFast(DWCi_GetMatchCnt()->myUserData, savedOwnNode.userData, 4);
  }

  DWCi_GetMatchCnt()->newClientCallback = newClientCallback;
  DWCi_GetMatchCnt()->newClientParam = newClientParam;
  DWCi_GetMatchCnt()->unk_8A4 = unk8A4;
  if (userData != NULL) {
    memcpy(DWCi_GetMatchCnt()->myUserData, userData, 4);
  } else {
    memset(DWCi_GetMatchCnt()->myUserData, 0, 4);
  }
  DWCi_GetMatchCnt()->unk_8AC = unk8AC;

  DWCi_GetMatchCnt()->qr2IsReserved = 1;
  DWCi_GetMatchCnt()->qr2Reservation = DWCi_GetMatchCnt()->myProfileId;
  DWCi_GetMatchCnt()->hostState = 1;

  if (!DWCi_GetMatchCnt()->isGroupIdMatch) {
    DWCi_SetMatchStatus(20);
  }

  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    DWCi_GetMatchCnt()->sbObj = ServerBrowserNewA(
        DWCi_GetMatchCnt()->gameName, DWCi_GetMatchCnt()->gameName,
        DWCi_GetMatchCnt()->secretKey, 0, 20, 1, 0, DWCi_SBCallback, NULL);
  }
  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    if (DWCi_HandleSBError_800E2990(5)) {
      return;
    }
  }

  if (DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(4))) {
    return;
  }

  if (DWCi_GetMatchCnt()->qr2Obj == NULL) {
    if (DWCi_QR2Startup_800D4E58(DWCi_GetMatchCnt()->myProfileId) != 0) {
      return;
    }
  }

  if (!DWCi_GetMatchCnt()->isGroupIdMatch) {
    if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->myProfileId))) {
      return;
    }
  } else {
    int err;
    qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
    DWCi_SetMatchStatus(3);
    err = DWCi_SendResvCommand_800DEDDC(serverProfileId, FALSE);
    if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(err)
                                             : DWCi_HandleGPError_800E27AC(err)) {
      return;
    }
  }
}

// [15] DWCi_ConnectToGameServerFromGroupId (DWCi_ConnectToGameServerByGroupID)
BOOL DWCi_ConnectToGameServerFromGroupId(u32 groupId, DWCMatchedSCCallback matchedCallback,
                 void* matchedParam, DWCNewClientCallback newClientCallback,
                 void* newClientParam, u8 isGroupIdMatch, void* unk8A4,
                 const void* userData, void* unk8AC) {
  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    DWCi_GetMatchCnt()->sbObj = ServerBrowserNewA(
        DWCi_GetMatchCnt()->gameName, DWCi_GetMatchCnt()->gameName,
        DWCi_GetMatchCnt()->secretKey, 0, 20, 1, 0, DWCi_SBCallback, NULL);
  }
  if (DWCi_GetMatchCnt()->sbObj == NULL) {
    if (DWCi_HandleSBError_800E2990(5)) {
      return FALSE;
    }
  }

  DWCi_SetMatchCommonParam(3, 0, matchedCallback, matchedParam);
  DWCi_GetMatchCnt()->groupId = groupId;
  DWCi_GetMatchCnt()->unk_894 = 0;
  DWCi_GetMatchCnt()->isGroupIdMatch = isGroupIdMatch;
  DWCi_GetMatchCnt()->unk_8A4 = unk8A4;
  if (userData != NULL) {
    memcpy(DWCi_GetMatchCnt()->myUserData, userData, 4);
  } else {
    memset(DWCi_GetMatchCnt()->myUserData, 0, 4);
  }
  DWCi_GetMatchCnt()->unk_8AC = unk8AC;

  if (DWCi_GetMatchCnt()->qr2Obj == NULL) {
    if (DWCi_QR2Startup_800D4E58(DWCi_GetMatchCnt()->myProfileId) != 0) {
      return FALSE;
    }
  }

  DWCi_SetMatchStatus(20);
  DWCi_GetMatchCnt()->matchedSCCallback = matchedCallback;
  DWCi_GetMatchCnt()->matchedSCParam = matchedParam;
  DWCi_GetMatchCnt()->newClientCallback = newClientCallback;
  DWCi_GetMatchCnt()->newClientParam = newClientParam;
  DWCi_GetMatchCnt()->qr2MatchType = 3;
  DWCi_GetMatchCnt()->hostState = 1;
  qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
  DWCi_GetMatchCnt()->groupIdRetryCount = 0;
  DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
  if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->myProfileId))) {
    return FALSE;
  }
  return TRUE;
}

// [16] DWCi_MatchProcess_800D6424 (DWCi_MatchProcess)
void DWCi_MatchProcess_800D6424(BOOL doMatch) {
  int i;
  s32 state;

  if (s_stpMatchCnt == NULL || DWCi_IsError()) {
    return;
  }

  if (!doMatch) {
    if (DWCi_GetMatchCnt()->qr2Obj != NULL) {
      qr2_think(DWCi_GetMatchCnt()->qr2Obj);
    }
    if (DWCi_GetMatchCnt()->pGt2Socket != NULL) {
      gt2Think(*DWCi_GetMatchCnt()->pGt2Socket);
    }
    return;
  }

  state = DWCi_GetMatchState();
  if (state == 0) {
    return;
  }

  switch (state) {
  case 3:
    if (DWCi_GetMatchCnt()->unk_740 != 0 &&
        OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->unk_748) >
            (OSTime)DWCi_GetMatchCnt()->unk_740) {
      DWCi_GetMatchCnt()->unk_740 = 0;
      if (DWCi_GetMatchCnt()->isGroupIdMatch) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "GroupID Timeout: wait server response %d/%d.\n",
                   DWCi_GetMatchCnt()->scResvRetryCount, 5);
        DWCi_GetMatchCnt()->scResvRetryCount++;
        if (DWCi_GetMatchCnt()->scResvRetryCount > 5) {
          DWCi_StopMatch(6, -80430);
          return;
        }
        DWCi_RetryReserving(0);
        return;
      }
      if (DWCi_StopMeshMaking() == TRUE) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh NN resv timed out.\n");
        DWCi_SetMatchStatus(1);
        break;
      }
      if (DWCi_GetMatchCnt()->matchType == 3) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "Timeout: wait server response %d/%d.\n",
                   DWCi_GetMatchCnt()->scResvRetryCount, 5);
        DWCi_GetMatchCnt()->scResvRetryCount++;
        if (DWCi_GetMatchCnt()->scResvRetryCount > 5) {
          DWCi_StopMatch(6, -80430);
          return;
        } else {
          int err = DWCi_SendResvCommand_800DEDDC(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, FALSE);
          if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err)
                                            : DWCi_HandleGPError_800E27AC(err)) {
            return;
          }
        }
      } else {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "NN resv(with %u) timed out. Try next server.\n",
                   DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
        if (!DWCi_RetryReserving(0)) {
          return;
        }
      }
    }
    if (DWCi_GetMatchCnt()->unk_734 != 0 &&
        OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->unk_738) >= 3000) {
      int err = DWCi_SendResvCommand_800DEDDC(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, FALSE);
      if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
        return;
      }
    }
    break;

  case 2:
  case 20:
    if (DWCi_GetMatchCnt()->sbUpdateFlag > 0) {
      u32 waitTime;
      if (DWCi_GetMatchCnt()->state == 2) {
        waitTime = 3000;
      } else {
        waitTime = (DWCi_GetMatchCnt()->sbUpdateFlag == 1) ? 1000 : 3000;
      }
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->sbUpdateWaitTick) >
          waitTime) {
        if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->reqProfileId))) {
          return;
        }
        DWCi_GetMatchCnt()->sbUpdateFlag = 0;
      }
    }
    break;

  case 5:
    if (DWCi_GetMatchCnt()->nnFinishTime != 0) {
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->nnFinishTime) >
          25000) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Timeout: wait gt2Connect().\n");
        DWCi_GetMatchCnt()->nnFinishTime = 0;
        if (DWCi_StopMeshMaking() == TRUE) {
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh NN resv timed out.\n");
          DWCi_SetMatchStatus(1);
        } else {
          if (!DWCi_RestartFromTimeout_800DF74C(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, 6,
                           -80430)) {
            memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
            return;
          }
          memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
        }
      }
    } else if (DWCi_GetMatchCnt()->cmdCnt.command == 6) {
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->cmdCnt.sendTime) >
          6000) {
        DWC_Printf(DWC_REPORTFLAG_DEBUG,
                   "RTT Timeout with DWC_MATCH_STATE_CL_GT2.\n");
        if (DWCi_StopMeshMaking() == TRUE) {
          DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
          DWCi_GetMatchCnt()->cmdCnt.count = 0;
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Stop resending command %d.\n", 6);
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh NN resv timed out.\n");
          DWCi_SetMatchStatus(1);
        } else {
          DWCi_GetMatchCnt()->cmdCnt.count++;
          if (DWCi_GetMatchCnt()->cmdCnt.count > 5) {
            DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
            DWCi_GetMatchCnt()->cmdCnt.count = 0;
            DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Stop resending command %d.\n",
                       6);
            if (!DWCi_RestartFromTimeout_800DF74C(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, 6,
                             -80430)) {
              memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
              return;
            }
            memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
          } else {
            int err = DWCi_SendMatchCommand_800DBD38(
                6, DWCi_GetMatchCnt()->cmdCnt.profileId, DWCi_GetMatchCnt()->cmdCnt.ip,
                DWCi_GetMatchCnt()->cmdCnt.port, DWCi_GetMatchCnt()->cmdCnt.data,
                DWCi_GetMatchCnt()->cmdCnt.len);
            if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err)
                                              : DWCi_HandleGPError_800E27AC(err)) {
              return;
            }
          }
        }
      }
    }
    break;

  case 13:
    if (DWCi_GetMatchCnt()->cmdCnt.command == 2) {
      if ((DWCi_GetMatchCnt()->matchType == 0 &&
           OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->cmdCnt.sendTime) >
               6000) ||
          (DWCi_GetMatchCnt()->matchType != 0 &&
           OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->cmdCnt.sendTime) >
               19000)) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "Reservation timeout. Cancel reservation.\n");
        DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
        DWCi_GetMatchCnt()->cmdCnt.count = 0;
        if (DWCi_StopMeshMaking() == TRUE) {
          DWCi_SetMatchStatus(1);
        } else {
          if (!DWCi_CancelPreConnectedServer(
                  DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
            return;
          }
        }
      }
    }
    break;

  case 8: {
    DWCMatchControl* cnt;
    DWCNodeInfo* myNode;
    DWCi_StopMeshMaking();
    cnt = DWCi_GetMatchCnt();
    cnt->serverDownQueryBitmap = 0;
    cnt->svDownRetryCount = 0;
    cnt->unk_897 = 0;
    if (!DWCi_IsBackupMine_800E6A8C() && DWCi_GetGT2Connection(DWCi_NodeInfoList_GetNodeInfoForIndex(0)->aid) == NULL) {
      DWC_Printf(
          DWC_REPORTFLAG_INFO,
          "[shutdown myself] It doesn't have the GT2 connection with next server.\n");
      DWCi_StopMatch(6, -80430);
      return;
    }
    myNode = DWCi_NodeInfoList_GetNodeInfoForProfileId(cnt->myProfileId);
    cnt->serverDownQueryBitmap |= (1 << (myNode == NULL ? 0xFF : myNode->aid));
    if (DWCi_IsBackupMine_800E6A8C()) {
      if (DWCi_GetMatchCnt()->unk_8A1 == 2) {
        DWCi_StopMatch(6, -80430);
      } else {
        DWC_Printf(DWC_REPORTFLAG_INFO, "Reserve: I am Next Server!!\n");
        DWCi_SendServerDownQuery_800E6974();
        DWCi_SetMatchStatus(9);
        qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
        DWCi_GetMatchCnt()->groupIdRetryCount = 0;
        DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
      }
    } else {
      qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
      DWCi_SetMatchStatus(9);
      DWCi_GetMatchCnt()->groupIdRetryCount = 0;
      DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
    }
    break;
  }

  case 9:
    if (DWCi_IsBackupMine_800E6A8C()) {
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->groupIdTick) >
          5000) {
        DWCi_SendServerDownQuery_800E6974();
        if (++DWCi_GetMatchCnt()->svDownRetryCount > 5) {
          u32 noResp = ~(DWCi_GetMatchCnt()->serverDownQueryBitmap &
                         DWCi_GetMatchCnt()->serverDownBaseBitmap);
          int i;
          for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
            if (noResp & (1 << node->aid)) {
              DWC_Printf(
                  DWC_REPORTFLAG_INFO,
                  "**** [SV Changing] shutdown no response host(PID:%u aid:%d)\n",
                  node->profileId, node->aid);
              DWC_CloseConnectionHard(node->aid);
            }
          }
          DWCi_GetMatchCnt()->serverDownQueryBitmap =
              DWCi_GetMatchCnt()->serverDownBaseBitmap;
        }
      }
      if ((DWCi_GetMatchCnt()->serverDownQueryBitmap ^
           DWCi_GetMatchCnt()->serverDownBaseBitmap) == 0) {
        DWCi_SetMatchStatus(10);
      }
    } else {
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->groupIdTick) >
          60000) {
        DWC_Printf(DWC_REPORTFLAG_INFO, "Backup message timed out.\n");
        DWCi_StopMatch(6, -80430);
      }
    }
    break;

  case 10:
    if (DWCi_IsBackupMine_800E6A8C()) {
      if (DWCi_GetMatchCnt()->unk_8A1 == 2) {
        DWCi_StopMatch(6, -80430);
      } else {
        DWC_Printf(DWC_REPORTFLAG_INFO, "Server Down Detected!!\n");
        DWCi_SetupGameServer_InterChange(0);
        DWC_Printf(DWC_REPORTFLAG_INFO, "I am New Server!!\n");
        DWCi_GetMatchCnt()->svTick = 0;
        DWCi_ResetAllLastSomeDataRecvTime();
        if (DWCi_GetMatchCnt()->serverAid != 0xFF) {
          if (DWCi_GetMatchCnt()->serverAid == 1) {
            DWCi_GetMatchCnt()->suspendBitmap = DWC_GetAidBitmap();
          } else {
            DWCi_GetMatchCnt()->suspendBitmap = 0;
          }
          DWC_Printf(DWC_REPORTFLAG_INFO,
                     "DWCi_AutoSuspendComplete - suspend is %s.\n",
                     DWCi_GetMatchCnt()->serverAid ? "TRUE" : "FALSE");
          DWCi_GetMatchCnt()->serverAid = 0xFF;
        }
        qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
      }
    } else {
      if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->groupIdTick) >
          20000) {
        DWCi_SetMatchStatus(1);
      }
    }
    break;

  case 11:
    if (DWCi_GetMatchCnt()->sbUpdateFlag > 0 &&
        OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->sbUpdateWaitTick) >
            8000) {
      if (++DWCi_GetMatchCnt()->unk_894 > 15) {
        DWCi_StopMatch(6, -80430);
      } else {
        DWC_Printf(DWC_REPORTFLAG_SB_UPDATE,
                   "Retry search host from groupID[%d/%d].\n",
                   DWCi_GetMatchCnt()->unk_894, 15);
        if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(0))) {
          return;
        }
        DWCi_GetMatchCnt()->sbUpdateFlag = 0;
      }
    }
    break;

  default:
    break;
  }

  if ((DWCi_GetMatchCnt()->state == 13 || DWCi_GetMatchCnt()->state == 4) &&
      DWCi_GetMatchCnt()->nnFailedTime != 0 &&
      OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->nnFailedTime) >
          10000) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Timeout : wait NN retry.\n");
    DWCi_NNCompletedCallback_800E5B70(1, 0, NULL, &DWCi_GetMatchCnt()->nnInfo);
  }

  if ((u8)(s_stpMatchCnt != NULL ? DWCi_GetMatchCnt()->unk_8A1 : 0) == 1 &&
      !DWCi_GetMatchCnt()->meshMaking && DWCi_GetMatchCnt()->state == 1 &&
      DWCi_GetMatchCnt()->synNewNodeInfo.profileId == 0 &&
      DWCi_GetMatchCnt()->nodeList.nodeCount > 2) {
    for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (DWCi_NodeInfoList_GetMyNodeInfo() == node) {
        continue;
      }
      if (DWCi_GetGT2Connection(node->aid) != NULL) {
        continue;
      }
      if (node->nextTryTime == 0) {
        node->nextTryTime = DWCi_GetNextMeshMakeTryTick();
      }
      if (DWCi_GetTick() > node->nextTryTime &&
          (s32)node->nnTryTime <= s_meshRetryMax) {
        int err;
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** TRY mesh create: aid(%d)\n",
                   node->aid);
        node->nextTryTime = DWCi_GetNextMeshMakeTryTick();
        DWCi_GetMatchCnt()->tempNewNodeInfo = *node;
        err = DWCi_SendResvCommand_800DEDDC(node->profileId, FALSE);
        if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err)
                                          : DWCi_HandleGPError_800E27AC(err)) {
          memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
          break;
        }
        DWCi_GetMatchCnt()->meshMaking = TRUE;
        DWCi_GetMatchCnt()->meshMakingState = 0;
        memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
        DWCi_SetMatchStatus(3);
        break;
      }
    }
  }

  if (DWCi_GetMatchCnt()->sbObj != NULL) {
    s_inSBUpdate = FALSE;
    s_sbFreeFlag = FALSE;
    ServerBrowserThink(DWCi_GetMatchCnt()->sbObj);
    if (s_sbFreeFlag) {
      ServerBrowserFree(DWCi_GetMatchCnt()->sbObj);
      DWCi_GetMatchCnt()->sbObj = NULL;
    }
    if (DWCi_GetMatchCnt()->sbObj != NULL &&
        ServerBrowserState(DWCi_GetMatchCnt()->sbObj) != 0 &&
        DWCi_GetMatchCnt()->sbUpdateTick != 0 &&
        DWCi_GetTick() > DWCi_GetMatchCnt()->sbUpdateTick) {
      DWCi_StopMatch(6, -85010);
      DWC_Printf(DWC_REPORTFLAG_SB_UPDATE,
                 "ServerBrowserLimitUpdate timeout.\n");
    }
  }

  {
    qr2_t qr2 = DWCi_GetMatchCnt()->qr2Obj;
    if (qr2 != NULL) {
      qr2_think(qr2);
      if (qr2->userstatechangerequested == 0) {
        switch (DWCi_GetMatchCnt()->qr2MatchType) {
        case 0:
        case 2:
        case 3:
          switch (DWCi_GetMatchCnt()->state) {
          case 1:
          case 2:
          case 3:
          case 4:
          case 13:
          case 20:
            qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
            break;
          }
          break;
        }
      }
    }
  }

  s_nnFreeFlag = FALSE;
  s_inNNCallback = TRUE;
  NNThink();
  s_inNNCallback = FALSE;
  if (s_nnFreeFlag == TRUE) {
    s_nnFreeFlag = FALSE;
    NNFreeNegotiateList();
  }

  if (DWCi_GetMatchCnt()->pGt2Socket != NULL) {
    gt2Think(*DWCi_GetMatchCnt()->pGt2Socket);
  }

  if (DWCi_GetMatchCnt()->state == 19 &&
      OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->unk_768) > 3000) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "RTT Timeout with DWCi_MatchProcess.\n");
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Timeout : Wait prior profileID.\n");
    DWCi_GetMatchCnt()->qr2IsReserved = 0;
    DWCi_GetMatchCnt()->qr2Reservation = 0;
    DWCi_GetMatchCnt()->ownCloseFlag = 0;
    DWCi_RestartFromCancel_800E0F90(1);
  }

  DWCi_SendServerPolling_800E6D90(0);
  if (!DWCi_ProcessMatchSynTimeout_800E1944()) {
    return;
  }
  if (DWCi_ProcessCancelMatchSynTimeout()) {
    return;
  }
}

// [17] DWCi_GT2UnrecognizedMessageCallback_800D86E4 (DWCi_GT2UnrecognizedMessageCallback)
BOOL DWCi_GT2UnrecognizedMessageCallback_800D86E4(GT2Socket socket, u32 ip, u16 port, u8* message, int len) {
  DWCSockAddrIn addr;

  if (len == 0 || message == NULL) {
    return FALSE;
  }

  memset(&addr, 0, sizeof(addr));
  addr.family = 2;
  addr.addr = ip;
  addr.port = SOHtoNs(port);

  if ((message[0] == 0xFE && message[1] == 0xFD) || message[0] == '\\') {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "GT2 Unrecognized : Received QR2 data.\n");
    if (DWCi_GetMatchCnt()->qr2Obj != NULL) {
      qr2_parse_queryA(DWCi_GetMatchCnt()->qr2Obj, (char*)message, len, &addr);
    } else {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "  ignore qr2 message.\n");
    }
  } else if (memcmp(message, NNMagicData, 6) == 0) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "GT2 Unrecognized : Received NN data.\n");
    NNProcessData(message, len, &addr);
  } else if (message[0] == 0xFE && message[1] == 0xFE) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
               "GT2 Unrecognized : Not Connected gt2 data.\n");
    return FALSE;
  } else {
    DWC_Printf(DWC_REPORTFLAG_WARNING,
               "GT2 Unrecognized : Received unrecognized data.\n");
    return FALSE;
  }

  return TRUE;
}

// [18] DWCi_GT2ConnectAttemptCallback_800D8858 (DWCi_GT2ConnectAttemptCallback)
void DWCi_GT2ConnectAttemptCallback_800D8858(GT2Socket socket, GT2Connection connection, u32 ip, u16 port,
                 int latency, const u8* message, int len) {
  DWCConnectionInfo* connInfo;
  s32 remotePid = 0;
  int idx;
  GT2Connection* connPtr;

  if (s_stpMatchCnt != NULL && DWCi_GetMatchCnt()->state == 4) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
               "DWCi_GT2ConnectAttemptCallback in DWC_MATCH_STATE_CL_NN\n");
    return;
  }

  if (s_stpMatchCnt == NULL || DWCi_GetMatchCnt()->state != 5 ||
      DWCi_GetMatchCnt()->cancelState) {
    gt2Reject(connection, (const u8*)"Init state", -1);
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
               "gt2Reject was called : Init state\n");
    return;
  }

  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
             "Got DWCi_GT2ConnectAttemptCallback latency(%d) msg(%s)\n",
             latency, message);

  if (message != NULL && len != 0) {
    remotePid = (s32)strtoul((const char*)message, NULL, 10);
  }
  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "remote PID = %d\n", remotePid);

  idx = DWCi_GT2GetConnectionListIdx();
  if (idx == -1) {
    gt2Reject(connection, (const u8*)"Server full", -1);
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
               "gt2Reject was called : Server full\n");
    if (DWCi_StopMeshMaking() == TRUE) {
      DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
      DWCi_GetMatchCnt()->cmdCnt.count = 0;
      DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "Mesh stop.\n");
      DWCi_SetMatchStatus(1);
      return;
    }
    DWCi_StopMatch(6, -87100);
    return;
  }

  if (ip != DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip ||
      SONtoHs(port) != DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port) {
    if (remotePid == DWCi_GetMatchCnt()->tempNewNodeInfo.profileId) {
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "gt2Connect() came before NN complete.\n");
      DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip = ip;
      DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port = SONtoHs(port);
    } else {
      gt2Reject(connection, (const u8*)"Unknown connect attempt", -1);
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "gt2Reject was called : Unknown connect attempt from %s\n",
                 gt2AddressToString(ip, port, NULL));
      return;
    }
  }

  DWCi_GetMatchCnt()->nnFinishTime = 0;
  if (!gt2Accept(connection, DWCi_GetMatchCnt()->gt2Callbacks)) {
    DWC_Printf(DWC_REPORTFLAG_WARNING, "Unexpected failure to gt2Accept.\n");
    DWCi_StopMatch(6, -80410);
    return;
  }

  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
             "Accepted connection from %s (latency %d)\n",
             gt2AddressToString(ip, port, NULL), latency);

  DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
  DWCi_GetMatchCnt()->cmdCnt.count = 0;

  if (!DWCi_GetMatchCnt()->meshMaking && DWCi_GetMatchCnt()->nodeList.nodeCount == 1) {
    DWCi_GetMatchCnt()->sbUpdateRequestTick =
        (u16)((latency >> 1) < 0xFFFF ? (latency >> 1) : 0xFFFF);
  }

  connPtr = DWCi_GetGT2ConnectionByIdx(idx);
  connInfo = DWCI_GetConnectionInfoByIdx(idx);
  *connPtr = connection;
  connInfo->index = (u8)idx;
  connInfo->aid = DWCi_GetMatchCnt()->tempNewNodeInfo.aid;
  connInfo->profileId = DWCi_GetMatchCnt()->tempNewNodeInfo.profileId;
  DWCi_ResetLastSomeDataRecvTimeByAid(connInfo->aid);
  gt2SetConnectionData(connection, connInfo);
  DWCi_PostProcessConnection(2);
}

static BOOL DWCi_CancelPreConnectedServer(s32 profileId) {
  s32 mode = 2;
  if (DWCi_GetMatchCnt()->matchType == 0 &&
      DWCi_GetMatchCnt()->scBlockFlag == 0) {
    mode = 1;
  }
  return DWCi_CancelPreConnectedServerProcessWithResetLevel(profileId, mode);
}

// [19] DWCi_GT2ConnectedCallback_800D8E78 (DWCi_GT2ConnectedCallback)
void DWCi_GT2ConnectedCallback_800D8E78(GT2Connection connection, int result, const char* message,
                 int len) {
  int idx;
  GT2Connection* connPtr;
  DWCConnectionInfo* connInfo;

  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
             "DWCi_GT2ConnectedCallback(port=%d,result=%d,msg=[%s])\n",
             gt2GetRemotePort(connection), result,
             message != NULL ? message : "");

  if (s_stpMatchCnt == NULL ||
      (DWCi_GetMatchCnt()->state != 5 && DWCi_GetMatchCnt()->state != 14)) {
    DWC_Printf(
        DWC_REPORTFLAG_MATCH_GT2,
        "gt2ConnectedCallback: Already cancel(port=%d,result=%d,msg=[%s]).\n",
        gt2GetRemotePort(connection), result, message != NULL ? message : "");
    if (DWCi_GetMatchCnt()->meshMakingState == 14) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
                 "gt2ConnectedCallback: mesh creating.. go next process.\n");
    } else {
      DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
                 "@@@@@ gt2ConnectedCallback: but ignored.\n");
      return;
    }
  }

  if (result != 0) {
    if (message == NULL) {
      message = "";
    }
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "GT2 connect failed %d: %s\n", result,
               message);
    if (DWCi_StopMeshMaking() == TRUE) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh NN resv timed out.\n");
      DWCi_SetMatchStatus(1);
      return;
    }
    if (DWCi_GetMatchCnt()->meshMakingState == 14) {
      DWCi_GetMatchCnt()->meshMakingState = 0;
      memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh gt2 failed.\n");
      return;
    }
    if (result == 5) {
      return;
    }
    if (result == 6) {
      DWCi_GetMatchCnt()->gt2ConnectCount++;
      if (DWCi_GetMatchCnt()->gt2ConnectCount > 5) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "gt2Connect() retry over.\n");
        DWCi_GetMatchCnt()->gt2ConnectCount = 0;
        DWCi_CancelPreConnectedServer(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        return;
      } else {
        char pidStr[24];
        int res;
        DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "Retry to gt2Connect.\n");
        snprintf(pidStr, sizeof(pidStr), "%u", DWCi_GetMatchCnt()->myProfileId);
        res = gt2Connect(
            *DWCi_GetMatchCnt()->pGt2Socket, NULL,
            gt2AddressToString(DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip,
                               DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port, NULL),
            (const u8*)pidStr, -1, 5000, DWCi_GetMatchCnt()->gt2Callbacks, 0);
        if (res == 1) {
          DWCi_HandleGT2Error_800E2FC4(res);
          return;
        }
        if (res != 0) {
          if (DWCi_CancelPreConnectedServer(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
            return;
          }
        }
        return;
      }
    } else {
      if (DWCi_CancelPreConnectedServer(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
        return;
      }
      return;
    }
  }

  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "GT2 connected.\n");
  idx = DWCi_GT2GetConnectionListIdx();
  if (idx == -1) {
    DWC_Printf(DWC_REPORTFLAG_WARNING,
               "Don't continue matching without closing connections!!\n");
    DWCi_StopMatch(6, -87100);
    return;
  }

  connPtr = DWCi_GetGT2ConnectionByIdx(idx);
  connInfo = DWCI_GetConnectionInfoByIdx(idx);
  *connPtr = connection;
  connInfo->index = (u8)idx;
  if (DWCi_GetMatchCnt()->meshMakingState != 14) {
    connInfo->aid = DWCi_GetMatchCnt()->tempNewNodeInfo.aid;
    connInfo->profileId = DWCi_GetMatchCnt()->tempNewNodeInfo.profileId;
  } else {
    connInfo->aid = DWCi_GetMatchCnt()->stopMeshNodeInfo.aid;
    connInfo->profileId = DWCi_GetMatchCnt()->stopMeshNodeInfo.profileId;
  }
  DWCi_ResetLastSomeDataRecvTimeByAid(connInfo->aid);
  gt2SetConnectionData(connection, connInfo);

  if (DWCi_GetMatchCnt()->state == 14 || DWCi_GetMatchCnt()->meshMakingState == 14) {
    DWCi_PostProcessConnection(0);
  } else {
    DWCi_PostProcessConnection(1);
  }
}

// [20] DWCi_MatchGPRecvBuddyMsgCallback (DWCi_GPRecvBuddyMessageCallback)
void DWCi_MatchGPRecvBuddyMsgCallback(GPConnection* conn, s32 profileId, u8* message) {
  u32 buf[128];
  int msgLen;
  int decLen;

  DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
             "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n",
             message[0], profileId);

  msgLen = (int)strlen((const char*)message) - 1;
  if (msgLen == 0) {
    decLen = 0;
  } else {
    decLen = DWC_Base64Decode((const char*)message + 1, (u32)msgLen, (char*)buf, 512);
    if (decLen == -1 || (decLen % 4) != 0 || decLen > 512) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "Ignore illegal data(%d,%d).\n", msgLen,
                 decLen);
      return;
    }
    decLen /= 4;
  }

  DWCi_ProcessRecvMatchCommand(message[0], profileId, 0, 0, buf, decLen);
}

// [21] DWCi_StopMatch (DWCi_SetMatchError)
void DWCi_StopMatch(int error, int errorCode) {
  DWCMatchControl* cnt;

  if (s_stpMatchCnt == NULL || error == 0) {
    return;
  }
  DWCi_GetMatchCnt()->ownCloseFlag = 1;
  gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
  DWCi_GetMatchCnt()->ownCloseFlag = 0;
  DWCi_SetError(error, errorCode);
  DWCi_GPSetServerStatus(1);
  cnt = s_stpMatchCnt;
  cnt->matchedSCCallback(
      error, FALSE,
      cnt->matchedProfileId == 0 ? TRUE : FALSE,
      cnt->qr2MatchType == 2 ? TRUE : FALSE,
      DWCi_GetFriendListIndex(cnt->matchedProfileId),
      cnt->matchedSCParam);
  DWCi_CloseMatch();
}

// [22] DWCi_ClearQR2Key_800D9688 (DWCi_ClearQR2Key)
void DWCi_ClearQR2Key_800D9688(void) {
  if (DWC_GetState() == 3) {
    DWCi_GetMatchCnt()->qr2NumEntry = 0;
    DWCi_GetMatchCnt()->groupId = 0;
    qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWCi_ClearQR2Key ignored.\n");
  }
}

static void DWCi_UnpackNodeInfo(DWCNodeInfo* node, u32* data) {
  memset(node, 0, sizeof(DWCNodeInfo));
  node->aid = (u8)(DWCi_HToLE32(data[0]) & 0xFF);
  node->hasPrivateAddress = (u8)((DWCi_HToLE32(data[0]) >> 16) & 0xFF);
  node->profileId = (s32)DWCi_HToLE32(data[1]);
  node->publicip = data[2];
  node->localip = data[3];
  node->publicport = (u16)(DWCi_HToLE32(data[4]) >> 16);
  node->localport = (u16)(DWCi_HToLE32(data[4]) & 0xFFFF);
  memcpy(node->userData, &data[5], 4);
}

static inline u32 DWCi_GetClientAidBitmap(void) {
  u32 bitmap = 0;
  int i;
  int count = DWCi_GetMatchCnt()->nodeList.nodeCount;
  for (i = 1; i < count; i++) {
    bitmap |= (1 << DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid);
  }
  return bitmap;
}

// Bits of every client that has to answer the SYN, the joining one included
static inline u32 DWCi_GetSynTargetAidBitmap(void) {
  u32 bitmap = 0;
  int i;
  int count = DWCi_GetMatchCnt()->nodeList.nodeCount;
  for (i = 1; i < count; i++) {
    bitmap |= (1 << DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid);
  }
  bitmap |= (1 << DWCi_GetMatchCnt()->tempNewNodeInfo.aid);
  return bitmap;
}

// [23] DWCi_ProcessMatchSynPacket (DWCi_ProcessRecvSynPacket)
void DWCi_ProcessMatchSynPacket(u8 aid, s32 type, u32* data) {
  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "Received SYN %d packet from aid %d.\n",
             type - 1, aid);

  switch (type) {
  case 1:
    if (DWCi_GetMatchCnt()->state != 1) {
      return;
    }
    if (DWCi_HToLE32(data[0]) == 1) {
      DWCi_GetMatchCnt()->matchedProfileId = 0;
      DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;
      DWCi_GetMatchCnt()->serverPollingUID = DWCi_HToLE32(data[1]);
    } else {
      DWCNodeInfo node;
      DWCi_UnpackNodeInfo(&node, &data[1]);
      DWCi_GetMatchCnt()->synNewNodeInfo = node;
      DWCi_GetMatchCnt()->serverPollingUID = DWCi_HToLE32(data[7]);
      DWCi_GetMatchCnt()->matchedProfileId = node.profileId;
    }
    DWCi_GetMatchCnt()->groupIdTick =
        (DWCi_GetMatchCnt()->nodeList.nodeCount == 1)
            ? 90000
            : DWCi_GetMatchCnt()->nodeList.nodeCount * 10000;
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "SYN wait time = %d\n",
               DWCi_GetMatchCnt()->groupIdTick);
    DWCi_GetMatchCnt()->groupIdRetryCount = 0;
    DWCi_SetMatchStatus(7);
    DWCi_SendMatchSynPacket_800E1590(aid, 2);
    break;

  case 2:
    if (DWCi_GetMatchCnt()->state == 17) {
      const u8* bytes = (const u8*)data;
      u16 lat = (u16)(bytes[0] | (bytes[1] << 8));
      u32 bitmap;

      DWCi_GetMatchCnt()->unk_750 |= (1 << aid);
      if (lat > DWCi_GetMatchCnt()->sbUpdateRequestTick) {
        DWCi_GetMatchCnt()->sbUpdateRequestTick = lat;
      }

      bitmap = DWCi_GetSynTargetAidBitmap();

      if (bitmap == DWCi_GetMatchCnt()->unk_750) {
        DWCi_GetMatchCnt()->serverPollingUID = DWCi_GetMathRand32((u32)-2) + 1;
        DWCi_SendTypeMatchAck();
      }
    } else {
      DWCi_SendMatchSynPacket_800E1590(aid, 3);
    }
    break;

  case 3: {
    int i;
    int count;
    if (DWCi_GetMatchCnt()->state != 7) {
      return;
    }
    count = DWCi_HToLE32(data[0]);
    if (count != 0) {
      for (i = 0; i < count; i++) {
        DWCNodeInfo node;
        u32* p = &data[1] + (count - 1 - i) * 6;
        DWCi_UnpackNodeInfo(&node, p);
        DWCi_InsertNodeInfoHead(&node);
      }
      DWCi_GetMatchCnt()->serverPollingUID = DWCi_HToLE32(*(&data[1] + count * 6));
      DWCi_InsertNodeInfoHead(&DWCi_GetMatchCnt()->tempNewNodeInfo);
      memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
    } else {
      DWCi_GetMatchCnt()->serverPollingUID = DWCi_HToLE32(data[1]);
    }
    DWCi_PostProcessConnection(3);
    break;
  }

  default:
    break;
  }
}

static inline void DWCi_CloseDisconnectedPeers(u32 aidBitmap) {
  u32 myBitmap, deadBitmap;
  myBitmap = DWC_GetAidBitmap();
  deadBitmap = myBitmap & (myBitmap ^ aidBitmap);
  if (deadBitmap != 0) {
    int i;
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
               "check dead aid: dead aidBitmap is %08x.\n", deadBitmap);
    for (i = 0; i < 32; i++) {
      if (deadBitmap & (1u << i)) {
        DWC_CloseConnectionHard((u8)i);
      }
    }
  }
}

// [24] DWCi_ProcessMatchPollingPacket (DWCi_ProcessRecvPollingPacket)
void DWCi_ProcessMatchPollingPacket(const u32* data) {
  u32 pid;
  u32 aidBitmap;
  u32 uid;
  DWCNodeInfo* svNode;

  pid = DWCi_HToLE32(data[0]);
  aidBitmap = DWCi_HToLE32(data[1]);
  uid = DWCi_HToLE32(data[2]);

  DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
             "Received Polling packet from pid %d(%08x).\n", pid, aidBitmap);

  if (DWC_IsServerMyself()) {
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "I'm a server. ignore.\n");
    return;
  }

  if (uid != DWCi_GetMatchCnt()->serverPollingUID) {
    DWC_Printf(DWC_REPORTFLAG_INFO, "ignore serverPollingUID(%d).\n", uid);
    return;
  }

  svNode = DWCi_NodeInfoList_GetServerNodeInfo();
  if (svNode == NULL || (u32)svNode->profileId != pid) {
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
               "command from wrong server. ignore.\n");
    return;
  }

  DWCi_CloseDisconnectedPeers(aidBitmap);
}

// [25] DWCi_ProcessMatchClosing_800DA83C (DWCi_ProcessMatchClosing)
BOOL DWCi_ProcessMatchClosing_800DA83C(int error, int errorCode) {
  if (DWC_GetState() != 5) {
    return FALSE;
  }

  if (DWCi_GetMatchCnt()->qr2MatchType == 2) {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWCi_ProcessMatchClosing: SC_SV.\n");
    return TRUE;
  }

  if (error != 0) {
    DWCi_StopMatch(error, errorCode - 80000);
    return TRUE;
  }

  if (DWCi_GetMatchCnt()->cancelState == 1 || DWCi_GetMatchCnt()->ownCloseFlag == 1) {
    return TRUE;
  }

  if (DWCi_GetMatchCnt()->nnInfo.cookie != 0) {
    NNCancel(DWCi_GetMatchCnt()->nnInfo.cookie);
    DWCi_GetMatchCnt()->nnInfo.cookie = 0;
  }

  if (DWCi_GetMatchCnt()->nodeList.nodeCount > 1) {
    if (DWCi_GetMatchCnt()->ownCloseFlag == 0) {
      DWCi_GetMatchCnt()->ownCloseFlag = 2;
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
    }
  } else if (DWCi_GetMatchCnt()->matchType == 3) {
    DWCi_StopMatch(6, -80430);
  } else if (DWCi_GetMatchCnt()->state == 1) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Wait prior profileID.\n");
    DWCi_SetMatchStatus(19);
    DWCi_GetMatchCnt()->unk_768 = DWCi_GetTick();
  } else {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Restart matching immediately.\n");
    DWCi_RestartFromCancel_800E0F90(1);
  }

  return TRUE;
}

// [26] DWCi_ProcessMatchSCClosing
void DWCi_ProcessMatchSCClosing(s32 param) {
  s32 mode;
  if (DWCi_GetMatchCnt()->ownCloseFlag == 1) {
    return;
  }
  mode = 2;
  if (DWCi_GetMatchCnt()->matchType == 0 && DWCi_GetMatchCnt()->scBlockFlag == 0) {
    mode = 1;
  }
  DWCi_CancelPreConnectedServerProcessWithResetLevel(param, mode);
}

// [27] DWCi_GPSetServerStatus (DWCi_SetGPStatusString)
s32 DWCi_GPSetServerStatus(s32 status) {
  char numBuf[12];
  char statusStr[39];

  snprintf(numBuf, sizeof(numBuf), "%u", DWCi_GetMatchCnt()->qr2NumEntry + 1);
  DWC_SetCommonKeyValueString("SCM", numBuf, statusStr, '/');
  snprintf(numBuf, sizeof(numBuf), "%u", DWCi_GetMatchCnt()->nodeList.nodeCount);
  DWC_AddCommonKeyValueString("SCN", numBuf, statusStr, '/');
  snprintf(numBuf, sizeof(numBuf), "%u", 90);
  DWC_AddCommonKeyValueString("VER", numBuf, statusStr, '/');
  return DWCi_SetGPStatus(status, statusStr, FALSE);
}

// [28] DWCi_ShutdownMatch_800DAD9C (DWCi_ShutdownMatch)
void DWCi_ShutdownMatch_800DAD9C(void) {
  s_stpMatchCnt = NULL;
  s_lastStateTime = DWCi_GetTick();
  if (s_matchFilter != NULL) {
    DWC_Free(4, s_matchFilter, 0);
    s_matchFilter = NULL;
  }
  DWCi_ClearMatchKeys();
}

// [29] DWCi_IsShutdownMatch
BOOL DWCi_IsShutdownMatch(void) {
  return s_stpMatchCnt == NULL;
}

// [30] DWCi_ResetMatchParam_800DAE54 (DWCi_ResetMatchParam)
void DWCi_ResetMatchParam_800DAE54(s32 mode) {
  DWCi_GetMatchCnt()->gt2ConnectCount = 0;
  DWCi_GetMatchCnt()->nnRecvCount = 0;
  DWCi_GetMatchCnt()->nnCookieRand = (u16)DWCi_GetMathRand32(0x10000);
  DWCi_GetMatchCnt()->nnLastCookie = 0;
  DWCi_GetMatchCnt()->nnFailedTime = 0;
  DWCi_GetMatchCnt()->nnFinishTime = 0;
  DWCi_GetMatchCnt()->cancelState = 0;
  DWCi_GetMatchCnt()->scResvRetryCount = 0;
  DWCi_GetMatchCnt()->synResendCount = 0;
  DWCi_GetMatchCnt()->cancelSynResendCount = 0;
  DWCi_GetMatchCnt()->clWaitTimeoutCount = 0;
  DWCi_GetMatchCnt()->ownCloseFlag = 0;
  DWCi_GetMatchCnt()->unk_72C = 0;
  DWCi_GetMatchCnt()->unk_758 = 0;
  DWCi_GetMatchCnt()->unk_768 = 0;
  memset(&DWCi_GetMatchCnt()->cmdCnt, 0, sizeof(DWCMatchCommandControl));
  DWCi_GetMatchCnt()->meshMaking = FALSE;
  DWCi_GetMatchCnt()->meshMakingState = 0;
  memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));

  if (mode == 2) {
    if (DWCi_GetHostState() == 2) {
      DWCi_SetMatchStatus(12);
    } else if (DWCi_GetHostState() == 1) {
      DWCi_SetMatchStatus(1);
    } else {
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "DWCi_ResetMatchParam: Host is Free!\n");
    }
    return;
  }

  DWCi_GetMatchCnt()->qr2IsReserved = 0;
  DWCi_GetMatchCnt()->qr2Reservation = 0;
  DWCi_GetMatchCnt()->sbUpdateFlag = 0;
  DWCi_GetMatchCnt()->sbUpdateRequestTick = 0;
  DWCi_GetMatchCnt()->unk_734 = 0;
  DWCi_GetMatchCnt()->unk_738 = 0;
  DWCi_GetMatchCnt()->unk_740 = 0;
  DWCi_GetMatchCnt()->unk_748 = 0;
  DWCi_GetMatchCnt()->unk_750 = 0;
  DWCi_GetMatchCnt()->reqProfileId = 0;
  memset(&DWCi_GetMatchCnt()->nnInfo, 0, sizeof(DWCNNInfo));
  DWCi_GetMatchCnt()->serverDownQueryBitmap = 0;
  DWCi_GetMatchCnt()->serverDownBaseBitmap = 0;
  DWCi_GetMatchCnt()->unk_894 = 0;
  DWCi_GetMatchCnt()->searchHostStateFlag = 1;
  DWCi_GetMatchCnt()->hostState = 0;
  DWCi_GetMatchCnt()->scBlockFlag = 0;
  DWCi_GetMatchCnt()->unk_8A4 = NULL;
  DWCi_GetMatchCnt()->unk_8AC = NULL;
  memset(&DWCi_GetMatchCnt()->nodeList, 0, sizeof(DWCNodeInfoList));
  memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;

  if (mode == 1) {
    if (DWCi_GetMatchCnt()->matchType == 0) {
      DWCi_SetMatchStatus(20);
    }
  } else {
    DWCi_GetMatchCnt()->qr2MatchType = 0;
    DWCi_GetMatchCnt()->qr2NumEntry = 0;
    DWCi_GetMatchCnt()->qr2ShutdownFlag = 0;
    DWCi_GetMatchCnt()->matchedProfileId = 0;
    DWCi_GetMatchCnt()->groupIdRetryCount = 0;
    DWCi_GetMatchCnt()->groupIdTick = 0;
    DWCi_GetMatchCnt()->newClientCallback = NULL;
    DWCi_GetMatchCnt()->newClientParam = NULL;
    memset(DWCi_GetMatchCnt()->myUserData, 0, 4);
  }
}

// [31] DWCi_SetMatchCommonParam (DWCi_InitMatchParam)
void DWCi_SetMatchCommonParam(u8 matchType, u8 numEntry, DWCMatchedSCCallback callback,
                 void* param) {
  DWCi_ResetMatchParam_800DAE54(0);
  DWCi_GetMatchCnt()->qr2MatchType = matchType;
  DWCi_GetMatchCnt()->qr2NumEntry = numEntry;
  DWCi_GetMatchCnt()->matchedSCCallback = callback;
  DWCi_GetMatchCnt()->matchedSCParam = param;
  DWCi_GetMatchCnt()->nnUnk6F9 = 0;
  DWCi_GetMatchCnt()->serverAid = 0xFF;
  DWCi_GetMatchCnt()->unk_02D = 0;
  qr2_register_keyA(50, "dwc_pid");
  qr2_register_keyA(51, "dwc_mtype");
  qr2_register_keyA(52, "dwc_mver");
  qr2_register_keyA(53, "dwc_eval");
  qr2_register_keyA(54, "dwc_groupid");
  DWCi_GetMatchCnt()->hostState = 0;
  qr2_register_keyA(55, "dwc_hoststate");
  DWCi_GetMatchCnt()->searchHostStateFlag = 1;
  DWCi_GetMatchCnt()->qr2NumEntry = numEntry;
  qr2_register_keyA(56, "dwc_suspend");
  DWCi_GetMatchCnt()->suspendBitmap = 0;
  DWCi_GetMatchCnt()->suspendMatch = FALSE;
  DWCi_GetMatchCnt()->suspendTick = 0;
  DWCi_GetMatchCnt()->unk_8B8 = 0;
}

// [32] DWCi_CloseMatch (DWCi_StopMatching)
void DWCi_CloseMatch(void) {
  DWC_Printf(DWC_REPORTFLAG_MATCH_NN, " Close Matching....\n");
  if (s_stpMatchCnt == NULL) {
    return;
  }

  if (DWCi_GetMatchCnt()->sbObj != NULL) {
    if (!s_inSBUpdate) {
      ServerBrowserFree(DWCi_GetMatchCnt()->sbObj);
      DWCi_GetMatchCnt()->sbObj = NULL;
    } else {
      s_sbFreeFlag = TRUE;
    }
  }

  DWCi_NNFreeNegotiateList();
  DWCi_SetMatchStatus(0);

  if (s_matchFilter != NULL) {
    DWC_Free(4, s_matchFilter, 0);
    s_matchFilter = NULL;
  }

  DWCi_ClearMatchKeys();
  DWCi_GetMatchCnt()->qr2ShutdownFlag = 1;
  memset(&DWCi_GetMatchCnt()->nodeList, 0, sizeof(DWCNodeInfoList));
  memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
}

// [33] DWCi_SBUpdateAsync
int DWCi_SBUpdateAsync(s32 profileId) {
  char filter[256];
  u8 basicFields[208];
  int numFields;
  int async = 1;
  u32 hostState;
  int len;
  int i;
  int ret;

  numFields = 9;
  basicFields[0] = 8;
  basicFields[1] = 10;
  basicFields[2] = 50;
  basicFields[3] = 51;
  basicFields[4] = 52;
  basicFields[5] = 53;
  basicFields[6] = 54;
  basicFields[7] = 55;
  basicFields[8] = 56;

  if (DWCi_GetMatchCnt()->matchType == 0) {
    for (i = 0; i < DWC_MATCH_KEY_MAX; i++) {
      if (s_matchKeys[i].keyID != 0) {
        basicFields[numFields] = s_matchKeys[i].keyID;
        numFields++;
      }
    }
  }

  switch (DWCi_GetMatchCnt()->state) {
  case 2: {
    hostState = 0;
    if (DWCi_GetMatchCnt()->searchHostStateFlag) {
      hostState = 2;
    }
    len = DWCi_MakeSBFilter(filter, DWCi_GetMatchCnt()->myProfileId,
                            DWCi_GetMatchCnt()->qr2NumEntry,
                            DWCi_GetMatchCnt()->matchType, hostState);
    DWCi_GetMatchCnt()->searchHostStateFlag ^= 1;
    if (s_matchFilter != NULL) {
      snprintf(filter + len, sizeof(filter) - len, " and (%s)", s_matchFilter);
      filter[sizeof(filter) - 1] = '\0';
    }
    break;
  }
  case 3:
  case 20:
    snprintf(filter, sizeof(filter), "%s = %u", "dwc_pid", profileId);
    DWCi_GetMatchCnt()->reqProfileId = profileId;
    break;
  case 8:
  case 9:
  case 10:
    snprintf(filter, sizeof(filter), "%s = %u", "dwc_pid", profileId);
    async = 0;
    break;
  case 11:
    snprintf(filter, sizeof(filter), "(%s = %u) and (%s = %u) and (%s != %u)",
             "dwc_groupid", DWCi_GetMatchCnt()->groupId, "dwc_hoststate", 2,
             "dwc_pid", DWCi_GetMatchCnt()->myProfileId);
    break;
  default:
    DWC_Printf(DWC_REPORTFLAG_ERROR,
               "---DWCi_SBUpdateAsync() illegal state %d.\n",
               DWCi_GetMatchCnt()->state);
    break;
  }

  DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "ServerBrowserFilter : %s\n", filter);
  ServerBrowserClear(DWCi_GetMatchCnt()->sbObj);
  for (i = 0; i < 1; i++) {
    ret = ServerBrowserLimitUpdateA(DWCi_GetMatchCnt()->sbObj, async, 0,
                                    basicFields, numFields, filter, 6);
    if (ret == 0) {
      break;
    }
    if (ret == 2) {
      DWC_Printf(DWC_REPORTFLAG_SB_UPDATE, "Retry\n");
    } else {
      break;
    }
  }
  if (ret == 0) {
    DWCi_GetMatchCnt()->sbUpdateTick = DWCi_GetTick() + DWC_MS_TO_TICKS(30000);
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "ServerBrowserLimitUpdate timeout set.(%s)\n",
               __func__);
  }
  return ret;
}

// [34] DWCi_NNStartupAsync (DWCi_StartNatNeg)
int DWCi_NNStartupAsync(u8 isQR2, int cookie) {
  BOOL needNN;
  int ret = 0;

  if (isQR2 == 0) {
    u32 newCookie = (DWCi_GetMatchCnt()->myProfileId & 0xFFFF) |
                    ((u32)DWCi_GetMatchCnt()->nnCookieRand << 16);
    if (DWCi_GetMatchCnt()->tempNewNodeInfo.hasPrivateAddress) {
      if (DWCi_GetMatchCnt()->tempNewNodeInfo.publicip ==
          ServerBrowserGetMyPublicIPAddr(DWCi_GetMatchCnt()->sbObj)) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "Server[%u] is behind same NAT as me.\n",
                   DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        needNN = FALSE;
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip =
            DWCi_GetMatchCnt()->tempNewNodeInfo.localip;
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port =
            DWCi_GetMatchCnt()->tempNewNodeInfo.localport;
      } else {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Server[%u] is behind NAT.\n",
                   DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        needNN = TRUE;
      }
    } else {
      if (DWCi_IsPrivateIP(SONtoHl(SOGetHostID()))) {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "Server[%u] is not behind NAT. But I'm behind NAT.\n",
                   DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        needNN = TRUE;
      } else {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "Both I and Server[%u] are not behind NAT.\n",
                   DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        needNN = FALSE;
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip =
            DWCi_GetMatchCnt()->tempNewNodeInfo.publicip;
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port =
            DWCi_GetMatchCnt()->tempNewNodeInfo.publicport;
      }
    }

    if (needNN) {
      DWCi_GetMatchCnt()->nnCookieRand = (u16)DWCi_GetMathRand32(0x10000);
      DWCi_GetMatchCnt()->nnInfo.cookie = (s32)newCookie;
    } else {
      u32 data[2];
      u32 localPort;
      int sendErr;
      data[0] = SOGetHostID();
      localPort = gt2GetLocalPort(*DWCi_GetMatchCnt()->pGt2Socket);
      data[1] = DWCi_HToLE32(localPort);
      sendErr = DWCi_SendMatchCommand_800DBD38(6, DWCi_GetMatchCnt()->tempNewNodeInfo.profileId,
                            DWCi_GetMatchCnt()->tempNewNodeInfo.publicip,
                            DWCi_GetMatchCnt()->tempNewNodeInfo.publicport, data, 2);
      DWCi_GetMatchCnt()->cmdCnt.count = 0;
      if (sendErr != 0) {
        return 2;
      }
      DWCi_GetMatchCnt()->nnInfo.cookie = 0;
    }

    DWCi_GetMatchCnt()->nnInfo.isQR2 = 0;
    DWCi_GetMatchCnt()->nnInfo.retryCount = 0;
    DWCi_GetMatchCnt()->nnInfo.port = DWCi_GetMatchCnt()->tempNewNodeInfo.publicport;
    DWCi_GetMatchCnt()->nnInfo.ip = DWCi_GetMatchCnt()->tempNewNodeInfo.publicip;
  } else {
    DWCi_GetMatchCnt()->nnInfo.isQR2 = 1;
    DWCi_GetMatchCnt()->nnInfo.retryCount = 0;
    DWCi_GetMatchCnt()->nnInfo.port = 0;
    DWCi_GetMatchCnt()->nnInfo.ip = 0;
    DWCi_GetMatchCnt()->nnInfo.cookie = cookie;
    needNN = TRUE;
  }

  if (needNN) {
    DWCNNInfo* nn = &DWCi_GetMatchCnt()->nnInfo;
    int i;
    if (nn->isQR2 == 0) {
      int sbErr = ServerBrowserSendNatNegotiateCookieToServerA(
          DWCi_GetMatchCnt()->sbObj, gt2AddressToString(nn->ip, 0, NULL), nn->port,
          nn->cookie);
      if (DWCi_HandleSBError_800E2990(sbErr)) {
        ret = 2;
        goto end;
      }
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Send NN cookie = %x.\n", nn->cookie);
    }

    for (i = 0; i < 1; i++) {
      ret = NNBeginNegotiationWithSocket(
          gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->pGt2Socket), nn->cookie,
          nn->isQR2, DWCi_NNProgressCallback_800E5B58, DWCi_NNCompletedCallback_800E5B70, nn);
      if (ret == 0) {
        break;
      }
      if (ret == 3) {
        DWC_Printf(DWC_REPORTFLAG_DEBUG,
                   " dns error occurs when NatNegotiation begin... retry\n");
      } else {
        break;
      }
    }
  } else {
    DWCi_NNCompletedCallback_800E5B70(0, gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->pGt2Socket), NULL,
                &DWCi_GetMatchCnt()->nnInfo);
    DWCi_GetMatchCnt()->nnFinishTime = 0;
  }

end:
  return ret;
}

static BOOL DWCi_CanSendViaGT2(u8 cmd, s32 profileId) {
  if (DWCi_GetGT2ConnectionByProfileID(profileId, TRUE) == NULL) {
    return FALSE;
  }
  if (DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId) == NULL) {
    return FALSE;
  }
  switch (cmd) {
  case 0x07:
  case 0x0D:
  case 0x0E:
  case 0x0F:
  case 0x10:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x82:
  case 0x83:
    return TRUE;
  default:
    return FALSE;
  }
}

static inline void DWCi_MakeCommandPacket(DWCMatchCommandPacket* pkt, u8 cmd, const void* data, s32 len) {
  s32 wordLen;
  wordLen = len;
  if (data != NULL && len != 0) {
    DWCi_Np_CPUCopyFast(pkt->data, data, (u32)(len * 4));
  } else {
    wordLen = 0;
  }

  strcpy(pkt->header, "\xBB\x49\xCC\x4D\0\0\0");
  pkt->version = DWCi_HToLE32(90);
  pkt->command = cmd;
  pkt->len = (u8)(wordLen * 4);
  pkt->qr2Port = DWCi_HToLE16(DWCi_GetMatchCnt()->qr2Port);
  pkt->qr2IP = DWCi_GetMatchCnt()->qr2IP;
  pkt->profileId = DWCi_HToLE32((u32)DWCi_GetMatchCnt()->myProfileId);
}

static inline int DWCi_SendBuddyMatchMessage(GPConnection* gp, s32 profileId, u8 cmd, const char* text) {
  char msgBuf[512];
  int prefixLen;
  int copyLen;
  prefixLen = snprintf(msgBuf, sizeof(msgBuf), "%s%dv%s", "GPCM", 90, "MAT");
  msgBuf[prefixLen] = (char)cmd;
  *(msgBuf + 1 + prefixLen) = '\0';
  copyLen = (int)strlen(text);
  DWCi_Np_CPUCopyFast(msgBuf + 1 + prefixLen, text, (u32)copyLen);
  *(msgBuf + 1 + prefixLen + copyLen) = '\0';
  return gpSendBuddyMessageA(gp, profileId, msgBuf);
}

// [35] DWCi_SendMatchCommand_800DBD38 (DWCi_SendMatchCommand)
int DWCi_SendMatchCommand_800DBD38(u8 cmd, s32 profileId, u32 ip, u16 port, const void* data,
                s32 len) {
  int ret;

  if (DWCi_CanSendViaGT2(cmd, profileId)) {
    DWCNodeInfo* node;
    DWCMatchCommandPacket pkt;

    DWC_Printf(DWC_REPORTFLAG_DEBUG, "SEND GT2 MSG TO PID:%u\n", profileId);
    node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
    DWCi_MakeCommandPacket(&pkt, cmd, data, len);
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "<GT2> SEND-0x%02x -> [--------:-----] [pid=%u]\n", cmd,
               profileId);
    DWCi_SendUnreliable(DWC_GetMyAid(), node->aid, &pkt, pkt.len + 20, 0);
    ret = 0;
  } else if (gpIsBuddy(DWCi_GetMatchCnt()->pGpObj, profileId)) {
    char b64Buf[512];
    int b64Len = 0;

    DWC_Printf(DWC_REPORTFLAG_DEBUG, "SEND BUDDY MSG TO PID:%u\n", profileId);
    if (data != NULL && len != 0) {
      b64Len =
          DWC_Base64Encode((const char*)data, (u32)(len * 4), b64Buf, 512);
    }
    b64Buf[b64Len] = '\0';
    ret = DWCi_SendBuddyMatchMessage(DWCi_GetMatchCnt()->pGpObj, profileId, cmd, b64Buf);
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", cmd,
               profileId);
  } else {
    DWCMatchCommandPacket pkt;
    int sbErr;
    int i;

    if (ip == 0) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
      ip = node->publicip;
      port = node->publicport;
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "FROM BM but peer is not buddy.\n");
    }

    DWC_Printf(DWC_REPORTFLAG_DEBUG, "SEND SB MSG TO IP/PORT:(%08x:%d)\n", ip,
               port);
    DWCi_MakeCommandPacket(&pkt, cmd, data, len);
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", cmd, ip, port);
    for (i = 0; i < 1; i++) {
      sbErr = ServerBrowserSendMessageToServerA(
          DWCi_GetMatchCnt()->sbObj, gt2AddressToString(ip, 0, NULL), port,
          (const char*)&pkt, pkt.len + 20);
      if (sbErr == 0 || sbErr != 2) {
        break;
      }
    }
    ret = sbErr;
  }

  if (cmd == 2 || cmd == 6) {
    DWCi_GetMatchCnt()->cmdCnt.command = cmd;
    DWCi_GetMatchCnt()->cmdCnt.port = port;
    DWCi_GetMatchCnt()->cmdCnt.ip = ip;
    DWCi_GetMatchCnt()->cmdCnt.profileId = profileId;
    DWCi_GetMatchCnt()->cmdCnt.len = len;
    DWCi_GetMatchCnt()->cmdCnt.sendTime = DWCi_GetTick();
    if (data != NULL && len != 0) {
      DWCi_Np_CPUCopyFast(DWCi_GetMatchCnt()->cmdCnt.data, data, (u32)(len * 4));
    }
  }

  return ret;
}

static BOOL DWCi_SendCancelSynCmd(s32 profileId) {
  u32 sendData;
  DWCNodeInfo* node;
  int err;

  DWC_Printf(DWC_REPORTFLAG_MATCH_GT2, "Sent CANCEL SYN %d command to %u.\n", 0,
             profileId);
  sendData = DWCi_HToLE32((u32)DWCi_GetMatchCnt()->matchedProfileId);
  node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
  if (node == NULL) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_GT2,
               "DWCi_NodeInfoList_GetNodeInfoForProfileID is NULL\n");
    return FALSE;
  }
  err = DWCi_SendMatchCommand_800DBD38(0x0D, profileId, node->publicip, node->publicport,
                    &sendData, 1);
  if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
    return FALSE;
  }
  DWCi_GetMatchCnt()->unk_760 = DWCi_GetTick();
  return TRUE;
}

// [36] DWCi_ProcessRecvMatchCommand (DWCi_RecvMatchCommand)
BOOL DWCi_ProcessRecvMatchCommand(u8 cmd, s32 profileId, u32 ip, u16 port, const u32* data,
                 s32 len) {
  u16 parentPort;
  u32 parentIP;
  u8 newAid;
  s32 newPid;
  s32 srcPid;
  u8 isServer;
  int sendLen = 0;
  u8 suspend;

  if (s_stpMatchCnt == NULL || DWCi_GetMatchCnt()->state == 0) {
    return TRUE;
  }

  if (DWC_GetState() == 5 && DWCi_GetMatchCnt()->state == 1 &&
      DWCi_GetMatchCnt()->nodeList.nodeCount > 0 &&
      DWCi_NodeInfoList_GetNodeInfoForIndex(0)->profileId == profileId) {
    DWCi_GetMatchCnt()->groupIdRetryCount = 0;
    DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
  }

  switch (cmd) {
  case 0x01: {
    u32 sendData[64];
    u32 matchType = DWCi_HToLE32(data[0]);
    DWCNodeInfo node;
    u32 isGroupId;
    u32 resvCheck;
    u8 resCmd;

    memset(&node, 0, sizeof(node));
    node.aid = 0xFF;
    node.profileId = profileId;
    node.publicip = data[1];
    node.publicport = (u16)DWCi_HToLE32(data[2]);
    node.localip = data[3];
    node.localport = (u16)DWCi_HToLE32(data[4]);
    node.hasPrivateAddress = (u8)DWCi_HToLE32(data[5]);
    isGroupId = DWCi_HToLE32(data[6]);
    memcpy(node.userData, &data[7], 4);
    resvCheck = DWCi_HToLE32(data[8]);

    resCmd = DWCi_CheckResvCommand_800DE6B8(node.profileId, node.publicip, node.publicport,
                         matchType, isGroupId ? TRUE : FALSE, node.userData);
    if (resCmd == 0x02) {
      int err;
      DWCNodeInfo* myNode;

      memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
      DWCi_GetMatchCnt()->tempNewNodeInfo = node;
      err = DWCi_ProcessResvOK(profileId, ip, port);
      if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
        return FALSE;
      }

      if (DWCi_GetMatchCnt()->meshMaking) {
        DWCi_GetMatchCnt()->tempNewNodeInfo.aid =
            DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)->aid;
      }

      if (!DWCi_GetMatchCnt()->meshMaking && DWCi_GetMatchCnt()->qr2MatchType == 2 &&
          DWCi_GetMatchCnt()->state != 13 &&
          (DWCi_GetMatchCnt()->matchType != 0 || DWCi_GetMatchCnt()->scBlockFlag != 0) &&
          DWCi_GetMatchCnt()->newClientCallback != NULL) {
        DWCi_GetMatchCnt()->newClientCallback(DWCi_GetFriendListIndex(profileId),
                                         DWCi_GetMatchCnt()->newClientParam);
      }

      myNode = DWCi_NodeInfoList_GetMyNodeInfo();
      sendData[sendLen++] = DWCi_HToLE32(DWCi_GetMatchCnt()->qr2NumEntry);
      sendData[sendLen++] = DWCi_HToLE32(myNode->aid);
      sendData[sendLen++] = DWCi_HToLE32((u32)myNode->profileId);
      sendData[sendLen++] = myNode->publicip;
      sendData[sendLen++] = DWCi_HToLE32(myNode->publicport);
      sendData[sendLen++] = myNode->localip;
      sendData[sendLen++] = DWCi_HToLE32(myNode->localport);
      sendData[sendLen++] = DWCi_HToLE32(myNode->hasPrivateAddress);
      sendData[sendLen++] = *(u32*)myNode->userData;
      sendData[sendLen++] = DWCi_HToLE32(DWCi_GetMatchCnt()->groupId);
      sendData[sendLen++] = DWCi_HToLE32(DWCi_GetMatchCnt()->tempNewNodeInfo.aid);
      sendData[sendLen++] = DWCi_HToLE32((u32)DWCi_GetMatchCnt()->nodeList.nodeCount);
      sendData[sendLen++] = DWCi_HToLE32(resvCheck);

      DWC_Printf(DWC_REPORTFLAG_INFO,
                 "Send <DWC_MATCH_COMMAND_RESV_OK> to: [%u]\n",
                 node.profileId);
      DWC_Printf(DWC_REPORTFLAG_INFO, "Send Server AID(%d)\n", myNode->aid);
      DWC_Printf(DWC_REPORTFLAG_INFO, "Send Group ID(%d)\n",
                 DWCi_GetMatchCnt()->groupId);
      DWC_Printf(DWC_REPORTFLAG_INFO, "Send Max Entry(%d)\n",
                 DWCi_GetMatchCnt()->qr2NumEntry);
      DWC_Printf(DWC_REPORTFLAG_INFO, "new client aid: [%u]\n",
                 DWCi_GetMatchCnt()->tempNewNodeInfo.aid);
      DWCi_SetMatchStatus(13);
    } else if (resCmd == 0x03) {
      if ((DWCi_GetMatchCnt()->qr2NumEntry != 0 &&
           DWCi_GetMatchCnt()->nodeList.nodeCount == DWCi_GetMatchCnt()->qr2NumEntry + 1) ||
          DWC_GetSuspendMatch() == TRUE) {
        if (DWC_GetSuspendMatch()) {
          DWC_Printf(DWC_REPORTFLAG_INFO,
                     "send RESV_DENY. This Domain is already closed.\n");
          sendData[0] = DWCi_HToLE32(0x11);
        } else {
          DWC_Printf(DWC_REPORTFLAG_INFO,
                     "send RESV_DENY. Game server is fully occupied.\n");
          sendData[0] = DWCi_HToLE32(0x10);
        }
        sendLen = 1;
      } else {
        DWC_Printf(DWC_REPORTFLAG_INFO,
                   "send RESV_DENY. The condition was not satisfied.\n");
        sendData[0] = DWCi_HToLE32(0x12);
        sendLen = 1;
      }
    }

    if (resCmd != 0xFF) {
      int err = DWCi_SendMatchCommand_800DBD38(resCmd, node.profileId, node.publicip,
                            node.publicport, sendData, sendLen);
      if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
        return FALSE;
      }
    }
    break;
  }

  case 0x02: {
    DWCNodeInfo* myNode = NULL;
    u32 maxEntry = DWCi_HToLE32(data[0]);
    DWCNodeInfo svNode;
    u32 groupId;

    if (DWCi_GetMatchCnt()->state != 3) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "****** Ignore NN reservation ****** \n");
      break;
    }

    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Succeeded NN reservation.\n");
    if (profileId != DWCi_GetMatchCnt()->reqProfileId) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "****** Ignore RESV_OK. from wrong server. ****** \n");
      break;
    }

    if ((u32)profileId != DWCi_HToLE32(data[2])) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "****** Ignore RESV_OK. wrong server info. ****** \n");
      break;
    }

    if (DWCi_GetMatchCnt()->resvCheckValue != DWCi_HToLE32(data[12])) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "****** Ignore RESV_OK. wrong resvCheckValue. ****** \n");
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "****** myvalue:%u  wrong value:%u. ****** \n",
                 DWCi_GetMatchCnt()->resvCheckValue, DWCi_HToLE32(data[12]));
      break;
    }

    DWCi_GetMatchCnt()->clWaitTimeoutCount = 0;
    DWCi_GetMatchCnt()->unk_740 = 0;
    DWCi_GetMatchCnt()->unk_734 = 0;

    memset(&svNode, 0, sizeof(svNode));
    svNode.aid = (u8)DWCi_HToLE32(data[1]);
    svNode.profileId = (s32)DWCi_HToLE32(data[2]);
    svNode.publicip = data[3];
    svNode.publicport = (u16)DWCi_HToLE32(data[4]);
    svNode.localip = data[5];
    svNode.localport = (u16)DWCi_HToLE32(data[6]);
    svNode.hasPrivateAddress = (u8)DWCi_HToLE32(data[7]);
    memcpy(svNode.userData, &data[8], 4);
    groupId = DWCi_HToLE32(data[9]);

    if (!DWCi_GetMatchCnt()->meshMaking) {
      myNode = DWCi_NodeInfoList_GetMyNodeInfo();
      myNode->aid = (u8)DWCi_HToLE32(data[10]);
    }

    DWCi_GetMatchCnt()->tempNewNodeInfo = svNode;
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Server IP:%x, port:%d\n", svNode.publicip,
               svNode.localport);

    if (DWCi_GetMatchCnt()->qr2MatchType == 3) {
      DWCi_GetMatchCnt()->groupId = groupId;
      DWCi_GetMatchCnt()->qr2NumEntry = (u8)maxEntry;
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "Recv Server AID:%d\n", svNode.aid);
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Recv GroupID:%u.\n",
                 DWCi_GetMatchCnt()->groupId);
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Recv Max Entry:%d.\n",
                 DWCi_GetMatchCnt()->qr2NumEntry);
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                 "Recv User Data: 0[%d] 1[%d] 2[%d] 3[%d].\n",
                 DWCi_GetMatchCnt()->tempNewNodeInfo.userData[0],
                 DWCi_GetMatchCnt()->tempNewNodeInfo.userData[1],
                 DWCi_GetMatchCnt()->tempNewNodeInfo.userData[2],
                 DWCi_GetMatchCnt()->tempNewNodeInfo.userData[3]);
      if (myNode != NULL) {
        DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "My AID:%d.\n", myNode->aid);
      }
    }

    if (DWCi_GetMatchCnt()->matchType == 0) {
      DWCi_SetMatchStatus(4);
      if (DWCi_HandleNNError_800E2DF0(DWCi_NNStartupAsync(0, 0))) {
        return FALSE;
      }
    } else {
      DWCi_SetMatchStatus(4);
      if (DWCi_HandleNNError_800E2DF0(DWCi_NNStartupAsync(0, 0))) {
        return FALSE;
      }
    }
    break;
  }

  case 0x03:
    if (DWCi_GetMatchCnt()->state != 3 || profileId != DWCi_GetMatchCnt()->reqProfileId) {
      break;
    }
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Reservation was denied by %u.\n",
               profileId);
    if (len > 0) {
      u32 reason = DWCi_HToLE32(data[0]);
      if (reason != 0) {
        if (reason == 0x10) {
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                     "Game server is fully occupied.\n");
        } else if (reason == 0x11) {
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                     "This domain is already closed.\n");
        } else if (reason == 0x12) {
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                     "The condition was not satisfied.\n");
        }
        if (DWCi_GetMatchCnt()->isGroupIdMatch == 1 ||
            DWCi_GetMatchCnt()->matchType == 3) {
          DWCi_StopMatch(13, 0);
          return FALSE;
        }
      }
    }
    if (DWCi_GetMatchCnt()->isGroupIdMatch == 1) {
      DWCi_StopMatch(6, -80410);
      return FALSE;
    }
    return DWCi_RetryReserving(DWCi_GetMatchCnt()->reqProfileId);

  case 0x04:
    if (DWCi_GetMatchCnt()->state != 3) {
      break;
    }
    if (DWCi_StopMeshMaking() == TRUE) {
      DWCi_SetMatchStatus(1);
      break;
    }
    if (DWCi_GetMatchCnt()->isGroupIdMatch) {
      break;
    }
    if (profileId != DWCi_GetMatchCnt()->reqProfileId) {
      break;
    }
    DWCi_GetMatchCnt()->unk_748 = DWCi_GetTick();
    DWCi_GetMatchCnt()->clWaitTimeoutCount = 0;
    if (DWCi_GetMatchCnt()->matchType == 0) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "DWCi_TempNewNodeInfo_Clear()\n");
      memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
      DWCi_SetMatchStatus(2);
      DWCi_GetMatchCnt()->sbUpdateFlag = 1;
      DWCi_GetMatchCnt()->sbUpdateWaitTick = DWCi_GetTick();
    }
    break;

  case 0x05: {
    s32 mode;
    if (!DWCi_GetMatchCnt()->qr2IsReserved ||
        profileId != DWCi_GetMatchCnt()->qr2Reservation) {
      break;
    }
    if (DWCi_StopMeshMaking() == TRUE) {
      DWCi_SetMatchStatus(1);
      break;
    }
    if (DWCi_GetMatchCnt()->qr2MatchType == 2 &&
        DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0 &&
        DWCi_GetGT2ConnectionByProfileID(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, FALSE) != NULL &&
        profileId == DWCi_GetMatchCnt()->tempNewNodeInfo.profileId) {
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
    }
    mode = 2;
    if (DWCi_GetMatchCnt()->matchType == 0 && DWCi_GetMatchCnt()->scBlockFlag == 0) {
      mode = 1;
    }
    if (!DWCi_CancelPreConnectedServerProcessWithResetLevel(profileId, mode)) {
      return FALSE;
    }
    break;
  }

  case 0x06: {
    DWCSockAddrIn addr;

    parentIP = data[0];
    parentPort = (u16)DWCi_HToLE32(data[1]);

    DWC_Printf(
        DWC_REPORTFLAG_MATCH_NN,
        "NN parent is behind same NAT as me. Received IP %x & port %d\n",
        parentIP, parentPort);

    if (DWCi_GetMatchCnt()->qr2MatchType == 3 && !DWCi_GetMatchCnt()->meshMaking) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "I'm client. not in mesh making..ignore.\n");
      break;
    }

    if (DWCi_GetMatchCnt()->state == 1) {
      DWCi_SetMatchStatus(4);
    } else if ((DWCi_GetMatchCnt()->state != 4 && DWCi_GetMatchCnt()->state != 13) ||
               profileId != DWCi_GetMatchCnt()->qr2Reservation) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "But already canceled reservation.\n");
      break;
    }

    DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
    addr.addr = parentIP;
    addr.port = SOHtoNs(parentPort);
    DWCi_GetMatchCnt()->nnInfo.isQR2 = 1;
    DWCi_NNCompletedCallback_800E5B70(0, gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->pGt2Socket), &addr,
                &DWCi_GetMatchCnt()->nnInfo);
    DWCi_GetMatchCnt()->nnFinishTime = 0;
    break;
  }

  case 0x07: {
    if (DWCi_StopMeshMaking() == TRUE) {
      DWCi_SetMatchStatus(1);
    }
    if (DWCi_GetMatchCnt()->state != 1 || DWCi_NodeInfoList_GetNodeInfoForIndex(0)->profileId != profileId) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "Ignore delayed NEW_PID_AID command.\n");
      break;
    }

    newPid = (s32)DWCi_HToLE32(data[0]);
    newAid = (u8)DWCi_HToLE32(data[1]);
    if (DWCi_GetMatchCnt()->synNewNodeInfo.profileId != 0) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG,
                 "Ignore dup NEW_PID_AID command. I'm waiting pid(%u)..\n",
                 DWCi_GetMatchCnt()->synNewNodeInfo.profileId);
      break;
    }

    if (DWCi_NodeInfoList_GetNodeInfoForProfileId(newPid) != NULL && DWCi_NodeInfoList_GetNodeInfoForAid(newAid) != NULL &&
        DWCi_NodeInfoList_GetNodeInfoForAid(newAid)->profileId == newPid) {
      DWC_Printf(
          DWC_REPORTFLAG_DEBUG,
          "*** NEW_PID_AID. pid(%u) aid(%d) is already my list... ignore.\n",
          newPid, newAid);
      break;
    }

    if (DWCi_NodeInfoList_GetNodeInfoForProfileId(newPid) != NULL || DWCi_NodeInfoList_GetNodeInfoForAid(newAid) != NULL) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG,
                 "NEW_PID_AID. pid(%u) aid(%d) is in list..close\n", newPid,
                 newAid);
      DWC_CloseConnectionHard(newAid);
    }

    DWCi_GetMatchCnt()->serverDownQueryBitmap = 0;
    qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
    DWCi_GetMatchCnt()->synNewNodeInfo.profileId = newPid;
    if (DWCi_GetMatchCnt()->newClientCallback != NULL) {
      DWCi_GetMatchCnt()->newClientCallback(DWCi_GetFriendListIndex(newPid),
                                       DWCi_GetMatchCnt()->newClientParam);
    }
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "Received new client's profileID = %u & aid = %d.\n", newPid,
               newAid);
    break;
  }

  case 0x0C:
    if (profileId != DWCi_GetMatchCnt()->tempNewNodeInfo.profileId) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "Ignore delayed CANCEL command.\n");
      break;
    }
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "Received cancel command from %u data[0] = %d.\n", profileId,
               DWCi_HToLE32(data[0]));
    if (DWCi_GetMatchCnt()->matchType == 0) {
      if (!DWCi_RestartFromTimeout_800DF74C(profileId, 6, -80430)) {
        return FALSE;
      }
    } else if (DWCi_GetMatchCnt()->qr2MatchType == 3) {
      DWCi_GetMatchCnt()->matchedProfileId = profileId;
      DWCi_GetMatchCnt()->ownCloseFlag = 1;
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
      DWCi_GetMatchCnt()->ownCloseFlag = 0;
      DWCi_RestartFromCancel_800E0F90(0);
    }
    break;

  case 0x0D:
  case 0x0E:
  case 0x0F:
    if (!DWCi_ProcessCancelMatchSynCommand(profileId, cmd, DWCi_HToLE32(data[0]))) {
      return FALSE;
    }
    break;

  case 0x10: {
    int i;
    if (DWCi_NodeInfoList_GetServerNodeInfo()->profileId != profileId) {
      return TRUE;
    }
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Close shutdown client.\n");
    for (i = 0; i < len; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileId((s32)DWCi_HToLE32(data[i]));
      if (node != NULL) {
        DWC_CloseConnectionHard(node->aid);
      }
    }
    break;
  }

  case 0x52: {
    DWCNodeInfo* myNode;
    DWCNodeInfo* peerNode;
    u8 myAid;
    u8 peerAid;
    BOOL isDown;
    int err;

    if (DWCi_GetMatchCnt()->scBlockFlag == 0) {
      break;
    }
    if (DWCi_IsBackupMine_800E6A8C()) {
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                 "WARN!! SVDOWNQUERY to Next server!!\n");
      return FALSE;
    }
    myNode = DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_GetMatchCnt()->myProfileId);
    myAid = (myNode == NULL) ? 0xFF : myNode->aid;
    if (myAid == 0xFF) {
      return FALSE;
    }
    peerNode = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
    peerAid = (peerNode == NULL) ? 0xFF : peerNode->aid;
    if (peerAid == 0xFF) {
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                 "already next server downed[%u].\n", profileId);
      return FALSE;
    }
    if (DWCi_NodeInfoList_GetNodeInfoForIndex(0)->profileId != profileId) {
      isDown = FALSE;
    } else {
      isDown = ((1 << myAid) & DWCi_GetMatchCnt()->serverDownQueryBitmap) != 0;
    }
    err = DWCi_SendMatchCommand_800DBD38(isDown ? 0x53 : 0x54, profileId, ip, port, NULL, 0);
    if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
      return FALSE;
    }
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Send ServerDown is %s:%u.\n",
               isDown ? "down" : "alive", profileId);
    DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
    if (isDown && DWCi_GetMatchCnt()->state == 9) {
      DWCi_SetMatchStatus(1);
      DWCi_ResetAllLastSomeDataRecvTime();
    }
    break;
  }

  case 0x53:
    if (DWCi_GetMatchCnt()->scBlockFlag == 0) {
      break;
    }
    if (DWCi_IsBackupMine_800E6A8C()) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
      u8 aid = (node == NULL) ? 0xFF : node->aid;
      int err;
      if (aid == 0xFF) {
        DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "WARN!! idx of PID %u is 0xff.\n",
                   profileId);
        return FALSE;
      }
      DWCi_GetMatchCnt()->serverDownQueryBitmap |= (1 << aid);
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Recv ServerDown State: ACK:%u.\n",
                 profileId);
      err = DWCi_SendMatchCommand_800DBD38(0x53, profileId, ip, port, NULL, 0);
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                 "Send ACK to [%u]: IP:%d Port:%d\n", profileId, ip, port);
      if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
        DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Send Failed!\n");
        return FALSE;
      }
    } else {
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Recv ACK From Backup.\n");
    }
    break;

  case 0x54: {
    if (DWCi_GetMatchCnt()->scBlockFlag == 0) {
      break;
    }
    if (++DWCi_GetMatchCnt()->unk_897 > DWCi_NodeInfoList_GetCount() * 5) {
      DWC_CloseAllConnectionsHard();
      break;
    }
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Recv ServerDown State: NAK:%u.\n",
               profileId);
    DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
    break;
  }

  case 0x55:
    if (DWCi_GetMatchCnt()->scBlockFlag == 0) {
      break;
    }
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "recv SVDOWN_KEEP.\n");
    break;

  case 0x70:
    DWCi_SBUpdateAsync(0);
    DWCi_GetMatchCnt()->groupIdRetryCount = 0;
    DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
    DWCi_SetMatchStatus(11);
    DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Retry SB Search.\n");
    break;

  case 0x82: {
    srcPid = (s32)DWCi_HToLE32(data[0]);
    isServer = (u8)DWCi_HToLE32(data[1]);
    suspend = (u8)DWCi_HToLE32(data[2]);

    if (DWCi_NodeInfoList_GetNodeInfoForProfileId(srcPid) == NULL) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG,
                 "Ignore suspend cmd(from [%u] who isn't in list).\n", srcPid);
      break;
    }

    if (DWCi_GetHostState() == 2) {
      u8 srcAid = (u8)DWCi_HToLE32(data[3]);
      BOOL curSuspend;
      if (isServer == 1) {
        DWC_Printf(DWC_REPORTFLAG_DEBUG,
                   "Ignore suspend cmd(from SV[%u],I'm SV).\n", srcPid);
        break;
      }
      DWC_Printf(DWC_REPORTFLAG_RECV_INFO, "Server: AID(%u) suspend(%u).\n",
                 srcAid, suspend);
      DWCi_ProcessRequestMatch(srcAid, suspend, TRUE);
      curSuspend = DWC_GetSuspendMatch();
      if ((suspend && curSuspend) || (!suspend && !curSuspend)) {
        DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                   "Suspend Matching(%s) completed!\n",
                   suspend ? "TRUE" : "FALSE");
        qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
      }
    } else if (DWCi_GetHostState() == 1) {
      if (isServer == 0) {
        DWC_Printf(DWC_REPORTFLAG_DEBUG,
                   "Ignore suspend cmd(from CL[%u],I'm CL).\n", srcPid);
        break;
      }
      if (len == 2) {
        if (DWCi_GetMatchCnt()->unk_02D != 1) {
          DWCi_GetMatchCnt()->unk_02D = 1;
          DWCi_GetMatchCnt()->unk_8B8 = 8000;
          DWCi_GetMatchCnt()->suspendTick = DWCi_GetTick();
          DWC_Printf(DWC_REPORTFLAG_DEBUG,
                     "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: get server responce.\n");
        } else {
          DWC_Printf(
              DWC_REPORTFLAG_DEBUG,
              "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: It has not completed it yet.\n");
        }
      } else {
        u32 bitmap;
        BOOL curSuspend;
        DWCi_GetMatchCnt()->unk_02D = 1;
        DWCi_GetMatchCnt()->serverAid = 0xFF;
        bitmap = DWCi_HToLE32(data[3]);
        DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                   "Client: suspend(%u). Bitmap(%u)\n", suspend, bitmap);
        DWCi_GetMatchCnt()->suspendBitmap = bitmap;
        curSuspend = DWC_GetSuspendMatch();
        if ((suspend && curSuspend) || (!suspend && !curSuspend)) {
          DWC_Printf(DWC_REPORTFLAG_RECV_INFO,
                     "Suspend Matching(%s) completed!\n",
                     suspend ? "TRUE" : "FALSE");
          qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
        }
      }
    }
    break;
  }

  case 0x83:
    DWCi_ProcessMatchPollingPacket(data);
    break;

  default:
    DWC_Printf(DWC_REPORTFLAG_ERROR,
               "Received unexpected matching command 0x%02x.\n", cmd);
    break;
  }

  return TRUE;
}

static BOOL DWCi_IsMeshTarget(s32 profileId) {
  DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
  if (node == NULL) {
    return FALSE;
  }
  if (node == DWCi_NodeInfoList_GetMyNodeInfo()) {
    return FALSE;
  }
  return (void*)0 == DWCi_GetGT2Connection(node->aid);
}

// [37] DWCi_CheckResvCommand_800DE6B8 (DWCi_CheckResvCommand)
u8 DWCi_CheckResvCommand_800DE6B8(s32 profileId, u32 ip, u16 port, u32 matchType, BOOL isGroupId,
               const u8* userData) {
  u8 ret;

  switch (DWCi_GetMatchCnt()->hostState) {
  case 1:
    if (!DWCi_IsMeshTarget(profileId)) {
      ret = 0xFF;
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 0\n");
    } else if (!DWCi_GetMatchCnt()->meshMaking) {
      if (DWCi_GetMatchCnt()->state == 1) {
        if (DWCi_GetMatchCnt()->synNewNodeInfo.profileId == 0) {
          DWCi_GetMatchCnt()->meshMaking = TRUE;
          DWCi_GetMatchCnt()->meshMakingState = 0;
          memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
          ret = 0x02;
          DWCi_GetMatchCnt()->cmdCnt.sendTime = DWCi_GetTick();
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 1-A\n");
        } else {
          ret = 0x04;
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 1-B\n");
        }
      } else {
        ret = 0x04;
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 2\n");
      }
    } else if (DWCi_GetMatchCnt()->state == 3) {
      DWCNodeInfo* myNode = DWCi_NodeInfoList_GetMyNodeInfo();
      if (profileId == DWCi_GetMatchCnt()->tempNewNodeInfo.profileId) {
        if (myNode->profileId < profileId) {
          ret = 0x02;
          DWCi_GetMatchCnt()->cmdCnt.sendTime = DWCi_GetTick();
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 3\n");
        } else {
          ret = 0xFF;
          DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 4\n");
        }
      } else {
        ret = 0x04;
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 5\n");
      }
    } else {
      ret = 0x04;
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "*** 6\n");
    }
    break;

  case 0:
  case 2:
    ret = DWCi_CheckResvCommand_Sub(profileId, ip, port, matchType, isGroupId, userData);
    break;
  }

  return ret;
}

// [38] DWCi_CheckResvCommand_Sub (DWCi_CheckResvCommandServer)
u8 DWCi_CheckResvCommand_Sub(s32 profileId, u32 ip, u16 port, u32 matchType, BOOL isGroupId,
               const u8* userData) {
  u8 ret;

  if (!isGroupId) {
    if ((matchType == 0 && DWCi_GetMatchCnt()->matchType != 0) ||
        (matchType == 3 && DWCi_GetMatchCnt()->matchType != 2)) {
      return 0x03;
    }
    if (DWCi_GetMatchCnt()->matchType == 2 &&
        !gpIsBuddy(DWCi_GetMatchCnt()->pGpObj, profileId)) {
      return 0xFF;
    }
  }

  {
    int numHost = DWC_GetNumConnectionHost();
    int maxHost = DWCi_GetMatchCnt()->qr2NumEntry + 1;
    if (maxHost == numHost) {
      ret = 0x03;
    } else if (DWCi_GetMatchCnt()->state == 20) {
      ret = 0xFF;
    } else if (DWC_GetSuspendMatch()) {
      ret = 0x03;
    } else if (DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId) != NULL) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "*** pid(%u) has already been in list.\n", profileId);
      ret = 0xFF;
    } else if ((DWCi_GetMatchCnt()->state != 12 &&
                DWCi_GetMatchCnt()->state != 2 &&
                DWCi_GetMatchCnt()->state != 3) ||
               (DWCi_GetMatchCnt()->qr2IP == 0 &&
                DWCi_GetMatchCnt()->qr2Port == 0) ||
               (ip == 0 && port == 0)) {
      if (DWCi_GetMatchCnt()->state == 13 &&
          profileId == DWCi_GetMatchCnt()->qr2Reservation) {
        ret = 0xFF;
      } else {
        DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                   "please wait: qr2IP:%u qr2Port:%u qr2IPM:%u qr2PortM: %u\n",
                   ip, port, DWCi_GetMatchCnt()->qr2IP,
                   DWCi_GetMatchCnt()->qr2Port);
        ret = 0x04;
      }
    } else {
      if (DWCi_GetMatchCnt()->qr2MatchType != 2 &&
          DWCi_GetMatchCnt()->reqProfileId != 0) {
        if (profileId == DWCi_GetMatchCnt()->reqProfileId) {
          if (DWCi_GetMatchCnt()->myProfileId < profileId) {
            ret = 0x02;
          } else {
            ret = 0xFF;
          }
        } else {
          ret = 0x03;
        }
      } else {
        ret = 0x02;
      }
    }
  }

  if (ret == 0x02) {
    if (DWCi_GetMatchCnt()->unk_8A4 != NULL) {
      BOOL (*cb)(const u8*, void*) = (BOOL (*)(const u8*, void*))DWCi_GetMatchCnt()->unk_8A4;
      if (!cb(userData, DWCi_GetMatchCnt()->unk_8AC)) {
        return 0x03;
      }
    }
    if (DWCi_GetMatchCnt()->hostState == 0) {
      DWCi_SetupGameServer_InterChange(1);
    }
  }

  return ret;
}

// [39] DWCi_ProcessResvOK (DWCi_ReserveNewClient)
int DWCi_ProcessResvOK(s32 profileId, u32 ip, u16 port) {
  if (DWCi_GetMatchCnt()->qr2IsReserved &&
      profileId == DWCi_GetMatchCnt()->qr2Reservation) {
    return 0;
  }

  DWCi_GetMatchCnt()->qr2IsReserved = 1;
  DWCi_GetMatchCnt()->qr2Reservation = profileId;
  DWCi_GetMatchCnt()->unk_734 = 0;
  DWCi_GetMatchCnt()->unk_740 = 0;
  qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
  DWCi_GetMatchCnt()->reqProfileId = 0;
  {
    u8 aid = DWCi_NodeInfoList_GetFreeAid();
    DWCi_GetMatchCnt()->tempNewNodeInfo.aid = aid;
  }

  if (!DWCi_GetMatchCnt()->meshMaking) {
    u32 data[16];
    DWCNodeInfo* myNode;
    int i;

    data[0] = DWCi_HToLE32((u32)DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
    data[1] = DWCi_HToLE32(DWCi_GetMatchCnt()->tempNewNodeInfo.aid);
    myNode = DWCi_NodeInfoList_GetMyNodeInfo();
    for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (myNode->profileId != node->profileId) {
        int err = DWCi_SendMatchCommand_800DBD38(0x07, node->profileId, node->publicip,
                              node->publicport, data, 2);
        if (err != 0) {
          return err;
        }
      }
    }
  }

  return 0;
}

static inline void DWCi_MakeResvCommandData(u32* data) {
  u32* p;
  DWCNodeInfo* myNode;
  DWCMatchControl* cnt;

  myNode = DWCi_NodeInfoList_GetMyNodeInfo();
  cnt = DWCi_GetMatchCnt();
  p = data;
  *p++ = DWCi_HToLE32(cnt->matchType);
  *p++ = myNode->publicip;
  *p++ = DWCi_HToLE32(myNode->publicport);
  *p++ = myNode->localip;
  *p++ = DWCi_HToLE32(myNode->localport);
  *p++ = DWCi_HToLE32(myNode->hasPrivateAddress);
  *p++ = DWCi_HToLE32(cnt->isGroupIdMatch);
  *p++ = *(u32*)cnt->myUserData;
  cnt->resvCheckValue = DWCi_GetMathRand32((u32)-2) + 1;
  data[8] = DWCi_HToLE32(DWCi_GetMatchCnt()->resvCheckValue);
}

// [40] DWCi_SendResvCommand_800DEDDC (DWCi_SendResvCommand)
int DWCi_SendResvCommand_800DEDDC(s32 profileId, BOOL delayFlag) {
  u32 data[16];
  u32 ip = 0;
  u16 port = 0;

  if (delayFlag || (DWCi_GetMatchCnt()->qr2IP == 0 && DWCi_GetMatchCnt()->qr2Port == 0)) {
    DWCi_GetMatchCnt()->unk_734 = 1;
    DWCi_GetMatchCnt()->unk_738 = DWCi_GetTick();
    if (!delayFlag) {
      DWC_Printf(DWC_REPORTFLAG_DEBUG,
                 "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
    }
    return 0;
  }

  if (DWCi_GetMatchCnt()->matchType == 0) {
    ip = DWCi_GetMatchCnt()->tempNewNodeInfo.publicip;
    port = DWCi_GetMatchCnt()->tempNewNodeInfo.publicport;
    DWCi_GetMatchCnt()->reqProfileId = profileId;
  } else {
    DWCi_GetMatchCnt()->reqProfileId = profileId;
    if (!gpIsBuddy(DWCi_GetMatchCnt()->pGpObj, profileId)) {
      ip = DWCi_GetMatchCnt()->tempNewNodeInfo.publicip;
      port = DWCi_GetMatchCnt()->tempNewNodeInfo.publicport;
    }
  }

  DWCi_GetMatchCnt()->unk_740 = 6000;
  DWCi_GetMatchCnt()->unk_748 = DWCi_GetTick();
  DWCi_GetMatchCnt()->unk_734 = 0;

  DWCi_MakeResvCommandData(data);
  return DWCi_SendMatchCommand_800DBD38(0x01, profileId, ip, port, data, 9);
}

// [41] DWCi_RetryReserving (DWCi_RetrySearchServer)
BOOL DWCi_RetryReserving(s32 profileId) {
  DWCi_GetMatchCnt()->reqProfileId = 0;
  DWCi_GetMatchCnt()->clWaitTimeoutCount = 0;
  DWCi_GetMatchCnt()->unk_748 = DWCi_GetTick();
  memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));

  if (DWCi_GetMatchCnt()->isGroupIdMatch == 1) {
    DWCi_SetMatchStatus(11);
    if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(0))) {
      return FALSE;
    }
  } else if (DWCi_GetMatchCnt()->matchType == 0) {
    DWCi_SetMatchStatus(2);
    if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(0))) {
      return FALSE;
    }
  } else if (DWCi_GetMatchCnt()->matchType == 3) {
    DWCi_StopMatch(6, -80410);
    return FALSE;
  }

  return TRUE;
}

// [42] DWCi_CancelPreConnectedServerProcessWithResetLevel (DWCi_CancelPreConnectedServerProcess)
BOOL DWCi_CancelPreConnectedServerProcessWithResetLevel(s32 profileId, s32 mode) {
  if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
    memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  }
  DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;

  if (DWCi_GetMatchCnt()->nnInfo.cookie != 0) {
    NNCancel(DWCi_GetMatchCnt()->nnInfo.cookie);
    DWCi_GetMatchCnt()->nnInfo.cookie = 0;
  }
  DWCi_GetMatchCnt()->reqProfileId = 0;

  if (DWCi_GetHostState() == 2) {
    GT2Connection* conn;
    int i;

    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "DWCi_CancelPreConnectedServerProcess : server\n");
    DWCi_GetMatchCnt()->qr2IsReserved = 0;
    DWCi_GetMatchCnt()->qr2Reservation = 0;
    DWCi_SetMatchStatus(15);
    DWCi_GetMatchCnt()->unk_754 = 0;
    DWCi_GetMatchCnt()->unk_72C = 0;
    DWCi_GetMatchCnt()->matchedProfileId = profileId;

    conn = DWCi_GetGT2ConnectionByProfileID(profileId, FALSE);
    if (conn != NULL) {
      DWCi_GetMatchCnt()->ownCloseFlag = 1;
      gt2CloseConnectionHard(*conn);
      DWCi_GetMatchCnt()->ownCloseFlag = 0;
      DWCi_NodeInfoList_RemoveProfileID(profileId);
    } else {
      DWCi_NodeInfoList_RemoveProfileID(profileId);
    }

    for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      if (!DWCi_SendCancelSynCmd(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->profileId)) {
        return FALSE;
      }
    }

    if (DWCi_GetMatchCnt()->nodeList.nodeCount == 1) {
      DWCi_RestartFromCancel_800E0F90(mode);
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "DWCi_CancelPreConnectedServerProcess : client\n");
    DWCi_StopMeshMaking();
  }

  return TRUE;
}

// [43] DWCi_RestartFromTimeout_800DF74C (DWCi_RestartFromTimeout)
BOOL DWCi_RestartFromTimeout_800DF74C(s32 profileId, int error, int errorCode) {
  BOOL ret = TRUE;

  if (DWCi_GetMatchCnt()->isGroupIdMatch || DWCi_GetMatchCnt()->matchType == 3) {
    if (DWCi_GetMatchCnt()->nodeList.nodeCount > 1) {
      DWCi_GetMatchCnt()->ownCloseFlag = 1;
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
      DWCi_GetMatchCnt()->ownCloseFlag = 0;
    }
    DWCi_StopMatch(error, errorCode);
    return FALSE;
  }

  if (DWCi_StopMeshMaking() == TRUE) {
    return TRUE;
  }

  if (DWCi_GetMatchCnt()->synNewNodeInfo.profileId != 0) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Clear temp new client info.\n");
    DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;
  }

  if (DWCi_GetMatchCnt()->nnInfo.cookie != 0) {
    NNCancel(DWCi_GetMatchCnt()->nnInfo.cookie);
    DWCi_GetMatchCnt()->nnInfo.cookie = 0;
  }

  if ((DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0 &&
       DWCi_GetGT2ConnectionByProfileID(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, TRUE) != NULL) ||
      DWCi_GetMatchCnt()->nodeList.nodeCount > 1) {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "Close all connection and restart matching.\n");
    if (DWCi_GetMatchCnt()->matchType == 2 || DWCi_GetMatchCnt()->matchType == 3) {
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "DWCi_RestartFromTimeout() shouldn't be called.\n");
    } else {
      DWCi_GetMatchCnt()->ownCloseFlag = 1;
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
      DWCi_GetMatchCnt()->ownCloseFlag = 0;
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
                 "Closed all connections and restart matching.\n");
      DWCi_RestartFromCancel_800E0F90(1);
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Cancel and restart client process.\n");
    DWCi_SetMatchStatus(3);
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Cancel and retry to reserve.\n");
    ret = DWCi_RetryReserving(0);
  }

  return ret;
}

// [44] DWCi_PostProcessConnection (DWCi_ProcessMatched)
void DWCi_PostProcessConnection(s32 type) {
  int i;

  switch (type) {
  case 0:
    if (DWCi_GetMatchCnt()->meshMaking || DWCi_GetMatchCnt()->meshMakingState == 14) {
      DWCi_GetMatchCnt()->qr2IsReserved = 0;
      DWCi_GetMatchCnt()->qr2Reservation = 0;
      if (DWCi_GetMatchCnt()->meshMakingState != 14) {
        DWCi_SetMatchStatus(1);
        DWCi_StopMeshMaking();
      }
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh create completed.\n");
      DWCi_GetMatchCnt()->meshMakingState = 0;
      memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
      break;
    }

    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "Tell new client completion of matching.\n");
    DWCi_GetMatchCnt()->qr2IsReserved = 0;
    DWCi_GetMatchCnt()->qr2Reservation = 0;
    if (DWCi_GetMatchCnt()->scBlockFlag == 0 &&
        DWCi_GetMatchCnt()->nodeList.nodeCount == 1) {
      DWCi_GetMatchCnt()->svTick = DWCi_GetTick();
    }
    qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
    if (DWCi_GetMatchCnt()->qr2MatchType == 2) {
      DWCi_GetMatchCnt()->matchedProfileId =
          DWCi_GetMatchCnt()->tempNewNodeInfo.profileId;
    }
    DWCi_SetMatchStatus(17);
    DWCi_GetMatchCnt()->unk_750 = 0;
    for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCi_SendMatchSynPacket_800E1590(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid, 1);
    }
    DWCi_SendMatchSynPacket_800E1590(DWCi_GetMatchCnt()->tempNewNodeInfo.aid, 1);
    (void)DWCi_GetMatchCnt()->qr2MatchType;
    break;

  case 1:
    DWCi_SetMatchStatus(1);
    if (DWCi_GetMatchCnt()->qr2MatchType == 3) {
      DWCi_GetMatchCnt()->matchedProfileId =
          DWCi_GetMatchCnt()->tempNewNodeInfo.profileId;
    }
    break;

  case 2:
    DWCi_SetMatchStatus(1);
    if (DWCi_StopMeshMaking() == TRUE) {
      DWC_Printf(DWC_REPORTFLAG_MATCH_NN, "Mesh create completed.\n");
      DWCi_GetMatchCnt()->meshMakingState = 0;
      memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
      break;
    }
    DWCi_GetMatchCnt()->hostState = 1;
    DWCi_GetMatchCnt()->qr2MatchType = 3;
    if (DWCi_GetMatchCnt()->matchType == 0) {
      DWCi_GetMatchCnt()->qr2IsReserved = 1;
      DWCi_GetMatchCnt()->qr2Reservation = DWCi_GetMatchCnt()->myProfileId;
    }
    DWCi_GetMatchCnt()->groupIdRetryCount = 0;
    DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
    break;

  case 3:
    DWC_Printf(DWC_REPORTFLAG_MATCH_NN,
               "Accepted connectionCompleted matching!\n");
    DWCi_GetMatchCnt()->scBlockFlag = 1;
    DWCi_GetMatchCnt()->nnUnk6F9 = 0;

    if (DWCi_GetMatchCnt()->qr2MatchType == 2) {
      if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
        if (DWCi_GetMatchCnt()->nodeList.nodeCount != 32) {
          DWCi_GetMatchCnt()->nodeList.nodeInfo[DWCi_GetMatchCnt()->nodeList.nodeCount] =
              DWCi_GetMatchCnt()->tempNewNodeInfo;
          DWCi_GetMatchCnt()->nodeList.nodeCount++;
        }
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
      }
    } else if (DWCi_GetMatchCnt()->nodeList.nodeCount == 1) {
      DWCi_InsertNodeInfoHead(&DWCi_GetMatchCnt()->tempNewNodeInfo);
      memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
    } else if (DWCi_GetMatchCnt()->synNewNodeInfo.profileId != 0) {
      if (DWCi_GetMatchCnt()->nodeList.nodeCount != 32) {
        DWCi_GetMatchCnt()->nodeList.nodeInfo[DWCi_GetMatchCnt()->nodeList.nodeCount] =
            DWCi_GetMatchCnt()->synNewNodeInfo;
        DWCi_GetMatchCnt()->nodeList.nodeCount++;
      }
      DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;
    }

    DWCi_GetMatchCnt()->isGroupIdMatch = 0;
    DWCi_GetMatchCnt()->matchedSCCallback(
        0, FALSE, DWCi_GetMatchCnt()->matchedProfileId == 0 ? TRUE : FALSE,
        FALSE, DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->matchedProfileId),
        DWCi_GetMatchCnt()->matchedSCParam);
    DWCi_NNFreeNegotiateList();

    if (DWCi_GetMatchCnt()->qr2MatchType == 2) {
      if (DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(-1))) {
        return;
      }
      DWCi_SetMatchStatus(12);
    } else {
      DWCi_GPSetServerStatus(2);
      DWCi_SetMatchStatus(1);
    }

    DWCi_GetMatchCnt()->matchedProfileId = 0;
    DWCi_GetMatchCnt()->cancelState = 0;
    DWCi_ResetAllLastSomeDataRecvTime();
    break;
  }

  if (DWCi_GetMatchCnt()->sbObj != NULL) {
    ServerBrowserClear(DWCi_GetMatchCnt()->sbObj);
    DWCi_GetMatchCnt()->sbUpdateTick = 0;
  }
}

static BOOL DWCi_SendCancelSynCommand(u8 cmd, s32 profileId) {
  u32 data;
  DWCNodeInfo* node;
  s32 res;

  DWC_Printf(0x80, "Sent CANCEL SYN %d command to %u.\n", cmd - 0x0D, profileId);
  if (cmd == 0x0D) {
    data = DWCi_HToLE32(DWCi_GetMatchCnt()->matchedProfileId);
  }

  node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
  if (node == NULL) {
    DWC_Printf(0x80, "DWCi_NodeInfoList_GetNodeInfoForProfileID is NULL\n");
    return FALSE;
  }

  res = DWCi_SendMatchCommand_800DBD38(cmd, profileId, node->publicip, node->publicport, &data,
                    (cmd == 0x0D) ? 1 : 0);
  if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res) : DWCi_HandleGPError_800E27AC(res)) {
    return FALSE;
  }

  DWCi_GetMatchCnt()->unk_760 = DWCi_GetTick();
  return TRUE;
}

static void DWCi_SendTypeMatchAck(void) {
  int i;

  if (DWCi_GetHostState() != 2) {
    DWC_Printf(0x80, "[WARN] DWCi_SendTypeMatchAck: I'm not server!!\n");
    return;
  }

  for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    DWCi_SendMatchSynPacket_800E1590(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->aid, 3);
  }
  if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
    DWCi_SendMatchSynPacket_800E1590(DWCi_GetMatchCnt()->tempNewNodeInfo.aid, 3);
  }

  DWCi_SetMatchStatus(18);
  DWC_Printf(0x80, "Wait max latency %d msec.\n",
             DWCi_GetMatchCnt()->sbUpdateRequestTick);
}

static const char* DWCi_GetQR2KeyName(int keyid) {
  switch (keyid) {
  case 8:
    return "NUMPLAYERS";
  case 10:
    return "MAXPLAYERS";
  case 50:
    return "PID";
  case 51:
    return "TYPE";
  case 52:
    return "VER";
  case 53:
    return "EVAL";
  case 54:
    return "GROUPID";
  case 55:
    return "HOST";
  case 56:
    return "SUSPEND";
  default:
    return "Unknown";
  }
}

static BOOL DWCi_CheckSBServerKeys(SBServer server) {
  if (SBServerGetIntValueA(server, "numplayers", -1) == -1) {
    return FALSE;
  }
  if (SBServerGetIntValueA(server, "maxplayers", -1) == -1) {
    return FALSE;
  }
  if (SBServerGetIntValueA(server, "dwc_mtype", -1) == -1) {
    return FALSE;
  }
  if (SBServerGetIntValueA(server, "dwc_mver", -1) == -1) {
    return FALSE;
  }
  return SBServerGetIntValueA(server, "dwc_pid", 0);
}

static BOOL DWCi_CountNNFailure(void) {
  if (DWCi_GetMatchCnt()->matchType != 3) {
    DWCi_GetMatchCnt()->nnUnk6F9++;
    DWC_Printf(0x40, "NN failure %d/%d.\n", DWCi_GetMatchCnt()->nnUnk6F9, 5);
  }
  if (DWCi_GetMatchCnt()->matchType == 3 || DWCi_GetMatchCnt()->isGroupIdMatch ||
      DWCi_GetMatchCnt()->nnUnk6F9 >= 5) {
    DWCi_StopMatch(6, -86420);
    return FALSE;
  }
  return TRUE;
}

static void DWCi_CancelMatchComplete(void) {
  if (DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(1))) {
    return;
  }
  DWCi_CloseMatch();
  DWCi_GetMatchCnt()->matchedSCCallback(
      0, TRUE, DWCi_GetMatchCnt()->matchedProfileId == 0 ? TRUE : FALSE,
      (DWCi_GetMatchCnt()->matchedProfileId != 0)
          ? TRUE
          : (DWCi_GetMatchCnt()->qr2MatchType == 2 ? TRUE : FALSE),
      DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->matchedProfileId),
      DWCi_GetMatchCnt()->matchedSCParam);
  DWCi_GetMatchCnt()->cancelState = 0;
}

static inline s32 DWCi_SendCancelToServer(void) {
  s32 res;
  if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId == 0) {
    res = 0;
  } else {
    res = DWCi_SendMatchCommand_800DBD38(5, DWCi_GetMatchCnt()->tempNewNodeInfo.profileId,
                      DWCi_GetMatchCnt()->tempNewNodeInfo.publicip,
                      DWCi_GetMatchCnt()->tempNewNodeInfo.publicport, NULL, 0);
    DWCi_GetMatchCnt()->reqProfileId = 0;
  }
  return res;
}

static inline s32 DWCi_SendCancelToReservedPeer(void) {
  u32 data = 0;
  s32 res = 0;
  if (DWCi_GetMatchCnt()->qr2IsReserved && DWCi_GetMatchCnt()->qr2Reservation != 0 &&
      DWCi_GetMatchCnt()->qr2Reservation != DWCi_GetMatchCnt()->myProfileId) {
    res = DWCi_SendMatchCommand_800DBD38(0x0C, DWCi_GetMatchCnt()->qr2Reservation,
                      DWCi_GetMatchCnt()->tempNewNodeInfo.publicip,
                      DWCi_GetMatchCnt()->tempNewNodeInfo.publicport, &data, 1);
    DWCi_GetMatchCnt()->qr2IsReserved = 0;
    DWCi_GetMatchCnt()->qr2Reservation = 0;
    memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  }
  return res;
}

// [45] DWCi_DoCancelMatch (DWCi_CancelMatchSub)
void DWCi_DoCancelMatch(void) {
  BOOL isConnected;
  s32 res;

  DWC_Printf(4, "CANCEL! state %d, numHost=%d.\n", DWCi_GetMatchCnt()->state,
             DWCi_GetMatchCnt()->nodeList.nodeCount);
  DWCi_GetMatchCnt()->matchedProfileId = 0;

  if (DWCi_GetMatchCnt()->state == 20) {
    DWCi_CancelMatchComplete();
    return;
  }

  isConnected = (DWCi_GT2GetConnectionListIdx() != 0);
  DWCi_GetMatchCnt()->cancelState = 1;

  if (DWCi_GetMatchCnt()->qr2MatchType == 3) {
    DWCi_GetMatchCnt()->cancelState = 1;
    if (isConnected) {
      gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
    } else {
      res = DWCi_SendCancelToServer();
      if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                          : DWCi_HandleGPError_800E27AC(res)) {
        return;
      }
    }

    DWCi_CancelMatchComplete();
    return;
  }

  if (DWCi_GetMatchCnt()->state == 3 || DWCi_GetMatchCnt()->state == 4 ||
      DWCi_GetMatchCnt()->state == 5 || DWCi_GetMatchCnt()->state == 13 ||
      DWCi_GetMatchCnt()->state == 14) {
    if (DWCi_GetMatchCnt()->reqProfileId != 0) {
      res = DWCi_SendCancelToServer();
      if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                          : DWCi_HandleGPError_800E27AC(res)) {
        return;
      }
    }

    res = DWCi_SendCancelToReservedPeer();
    if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res) : DWCi_HandleGPError_800E27AC(res)) {
      return;
    }
  }

  if (DWCi_GetMatchCnt()->nnInfo.cookie != 0) {
    NNCancel(DWCi_GetMatchCnt()->nnInfo.cookie);
    DWCi_GetMatchCnt()->nnInfo.cookie = 0;
  }

  if (isConnected) {
    DWCi_GetMatchCnt()->cancelState = 1;
    gt2CloseAllConnectionsHard(*DWCi_GetMatchCnt()->pGt2Socket);
  }

  DWCi_CancelMatchComplete();
}

// [46] DWCi_RestartFromCancel_800E0F90 (DWCi_RestartFromCancel)
void DWCi_RestartFromCancel_800E0F90(s32 level) {
  if (level == 0) {
    if (DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(1))) {
      return;
    }
    DWCi_CloseMatch();
    DWCi_GetMatchCnt()->matchedSCCallback(
        0, TRUE, DWCi_GetMatchCnt()->matchedProfileId == 0 ? TRUE : FALSE,
        (DWCi_GetMatchCnt()->matchedProfileId != 0)
            ? TRUE
            : (DWCi_GetMatchCnt()->qr2MatchType == 2 ? TRUE : FALSE),
        DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->matchedProfileId),
        DWCi_GetMatchCnt()->matchedSCParam);
    DWCi_GetMatchCnt()->cancelState = 0;
    return;
  }

  DWCi_ResetMatchParam_800DAE54(level);

  if (DWCi_GetMatchCnt()->matchType == 2 || DWCi_GetMatchCnt()->matchType == 3) {
    DWCi_GetMatchCnt()->matchedSCCallback(
        0, TRUE, DWCi_GetMatchCnt()->matchedProfileId == 0 ? TRUE : FALSE, FALSE,
        DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->matchedProfileId),
        DWCi_GetMatchCnt()->matchedSCParam);
  } else if (DWCi_GetMatchCnt()->matchType == 0) {
    if (DWCi_GetMatchCnt()->scBlockFlag != 0) {
      DWCi_GetMatchCnt()->matchedSCCallback(
          0, TRUE, DWCi_GetMatchCnt()->matchedProfileId == 0 ? TRUE : FALSE, FALSE,
          DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->matchedProfileId),
          DWCi_GetMatchCnt()->matchedSCParam);
    }
    if (level == 1) {
      DWCi_GetMatchCnt()->hostState = 0;
      DWCi_SetMatchStatus(20);
      if (DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->myProfileId))) {
        return;
      }
    }
  } else {
    DWC_Printf(2, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n",
               DWCi_GetMatchCnt()->qr2MatchType, level);
  }
}

// [47] DWCi_CloseShutdownClientSC
BOOL DWCi_CloseShutdownClientSC(u32 aidBitmap) {
  u32 ngPids[32];
  s32 okPids[32];
  int ngCount = 0;
  int okCount = 0;
  BOOL closeTemp = FALSE;
  int i;
  DWCNodeInfo* node;

  for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
    if (node != NULL) {
      if (aidBitmap & (1 << node->aid)) {
        okPids[okCount] = node->profileId;
        okCount++;
      } else {
        ngPids[ngCount] = DWCi_HToLE32(node->profileId);
        ngCount++;
      }
    }
  }

  if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
    if (aidBitmap & (1 << DWCi_GetMatchCnt()->tempNewNodeInfo.aid)) {
      okPids[okCount++] = DWCi_GetMatchCnt()->tempNewNodeInfo.profileId;
    } else {
      ngPids[ngCount++] =
          DWCi_HToLE32(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
      closeTemp = TRUE;
    }
  }

  for (i = 0; i < okCount; i++) {
    node = DWCi_NodeInfoList_GetNodeInfoForProfileId(okPids[i]);
    if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0 && node == NULL &&
        okPids[i] == DWCi_GetMatchCnt()->tempNewNodeInfo.profileId) {
      node = &DWCi_GetMatchCnt()->tempNewNodeInfo;
    }
    if (node != NULL) {
      s32 res = DWCi_SendMatchCommand_800DBD38(0x10, okPids[i], node->publicip, node->publicport,
                            ngPids, ngCount);
      if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                          : DWCi_HandleGPError_800E27AC(res)) {
        return FALSE;
      }
    }
  }

  DWCi_GetMatchCnt()->ownCloseFlag = 1;
  if (closeTemp) {
    DWC_CloseConnectionHard(DWCi_GetMatchCnt()->tempNewNodeInfo.aid);
    memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  }

  for (i = 0; i < ngCount; i++) {
    u8 aid;
    node = DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_HToLE32(ngPids[i]));
    aid = (node == NULL) ? 0xFF : node->aid;
    if (aid != 0xFF) {
      DWC_CloseConnectionHard(aid);
    }
  }

  DWCi_GetMatchCnt()->ownCloseFlag = 0;
  return TRUE;
}

// [48] DWCi_SendMatchSynPacket_800E1590 (DWCi_SendMatchSynPacket)
void DWCi_SendMatchSynPacket_800E1590(u8 aid, s32 type) {
  u8 buf[8];
  s32 sendLen = 4;
  u8* sendBuf = buf;

  DWC_Printf(0x80, "Sent SYN %d packet to aid %d.\n", type - 1, aid);

  switch (type) {
  case 1:
    if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0 &&
        aid == DWCi_GetMatchCnt()->tempNewNodeInfo.aid) {
      *(u32*)buf = DWCi_HToLE32(1);
    } else {
      u32* p;
      DWCNodeInfo* node;
      sendLen = 0x1C;
      p = (u32*)DWC_Alloc(4, 0x1C);
      if (p == NULL) {
        return;
      }
      sendBuf = (u8*)p;
      p[0] = 0;
      node = &DWCi_GetMatchCnt()->tempNewNodeInfo;
      p[1] = DWCi_HToLE32(((u32)node->hasPrivateAddress << 16) | node->aid);
      p[2] = DWCi_HToLE32(node->profileId);
      p[3] = node->publicip;
      p[4] = node->localip;
      p[5] = DWCi_HToLE32(((u32)node->publicport << 16) | node->localport);
      p[6] = *(u32*)node->userData;
    }
    break;

  case 2:
    buf[0] = (u8)DWCi_GetMatchCnt()->sbUpdateRequestTick;
    buf[1] = (u8)((u32)DWCi_GetMatchCnt()->sbUpdateRequestTick >> 8);
    break;

  case 3:
    if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0 &&
        aid == DWCi_GetMatchCnt()->tempNewNodeInfo.aid) {
      s32 count = DWCi_GetMatchCnt()->nodeList.nodeCount - 1;
      if (count == 0) {
        sendLen = 8;
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        ((u32*)buf)[1] = DWCi_HToLE32(DWCi_GetMatchCnt()->serverPollingUID);
      } else {
        u32* p;
        u8 i;
        int idx;
        sendLen = count * 0x18 + 8;
        p = (u32*)DWC_Alloc(4, sendLen);
        if (p == NULL) {
          return;
        }
        p[0] = DWCi_HToLE32(count);
        idx = 1;
        for (i = 0; i < count; i++) {
          DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i + 1);
          p[idx++] = DWCi_HToLE32(((u32)node->hasPrivateAddress << 16) |
                                  node->aid);
          p[idx++] = DWCi_HToLE32(node->profileId);
          p[idx++] = node->publicip;
          p[idx++] = node->localip;
          p[idx++] =
              DWCi_HToLE32(((u32)node->publicport << 16) | node->localport);
          p[idx++] = *(u32*)node->userData;
        }
        sendBuf = (u8*)p;
        p[idx] = DWCi_HToLE32(DWCi_GetMatchCnt()->serverPollingUID);
      }
    } else {
      sendBuf[0] = 0;
      sendLen = 8;
      sendBuf[1] = 0;
      sendBuf[2] = 0;
      sendBuf[3] = 0;
      ((u32*)sendBuf)[1] = DWCi_HToLE32(DWCi_GetMatchCnt()->serverPollingUID);
    }
    break;
  }

  DWCi_SendReliable(type, aid, sendBuf, sendLen);
  if (sendBuf != buf) {
    DWC_Free(4, sendBuf, 0);
  }
  DWCi_GetMatchCnt()->unk_758 = DWCi_GetTick();
}

static void DWCi_ServerSynTimeoutExec(void) {
  if (DWCi_CloseShutdownClientSC(DWCi_GetMatchCnt()->unk_750)) {
    if (DWCi_GetMatchCnt()->nodeList.nodeCount > 1 ||
        DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
      DWC_Printf(4, "DWCi_ServerSynTimeoutExec: Continue Syn exec.\n");
      DWCi_SendTypeMatchAck();
    } else {
      DWC_Printf(4, "DWCi_ServerSynTimeoutExec: Restart match.\n");
      DWCi_CancelPreConnectedServer(DWCi_GetMatchCnt()->matchedProfileId);
    }
  }
}

// [49] DWCi_ProcessMatchSynTimeout_800E1944 (DWCi_ProcessMatchSynTimeout)
BOOL DWCi_ProcessMatchSynTimeout_800E1944(void) {
  u64 elapsed;

  if (DWCi_GetMatchCnt()->state == 7 || DWCi_GetMatchCnt()->state == 17 ||
      DWCi_GetMatchCnt()->state == 18) {
    elapsed = OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->unk_758);
  } else {
    return TRUE;
  }

  switch (DWCi_GetMatchCnt()->state) {
  case 7:
    if (elapsed > (u64)DWCi_GetMatchCnt()->groupIdTick) {
      DWC_Printf(0x80, "Timeout: [SYN] Connection to server was shut down.\n");
      DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;
      DWCi_RestartFromTimeout_800DF74C(DWCi_NodeInfoList_GetServerNodeInfo()->profileId, 6, -80430);
      return FALSE;
    }
    break;

  case 17:
    if (elapsed > (u64)(s64)(DWCi_GetMatchCnt()->nodeList.nodeCount * 5000)) {
      DWCi_GetMatchCnt()->synResendCount++;
      DWC_Printf(0x40,
                 "Timeout: wait SYN-ACK (aidbitmap 0x%x). Restart matching.\n",
                 DWCi_GetMatchCnt()->unk_750);
      DWCi_ServerSynTimeoutExec();
    }
    break;

  case 18:
    if (elapsed > (s32)DWCi_GetMatchCnt()->sbUpdateRequestTick) {
      DWCi_PostProcessConnection(3);
    }
    break;
  }

  return TRUE;
}

// [50] DWCi_ProcessCancelMatchSynCommand (DWCi_ProcessCancelSynCommand)
BOOL DWCi_ProcessCancelMatchSynCommand(s32 profileId, u8 cmd, u32 data0) {
  int i;

  DWC_Printf(0x80, "Received CANCEL SYN %d command from %u.\n", cmd - 0x0D,
             profileId);

  if (DWC_GetState() != 6) {
    DWC_Printf(0x80, "Ignore delayed CANCEL SYN.\n");
    return TRUE;
  }

  switch (cmd) {
  case 0x0D:
    if (DWCi_GetMatchCnt()->state != 6) {
      DWCi_SetMatchStatus(6);
      DWCi_GetMatchCnt()->matchedProfileId = data0;
      if (DWCi_GetMatchCnt()->synNewNodeInfo.profileId != 0) {
        DWC_Printf(0x40, "Clear temp new client info.\n");
        DWCi_GetMatchCnt()->synNewNodeInfo.profileId = 0;
      }
    }
    if (!DWCi_SendCancelSynCommand(0x0E, profileId)) {
      return FALSE;
    }
    break;

  case 0x0E:
    if (DWCi_GetMatchCnt()->state == 15) {
      OSTime now = DWCi_GetTick();
      DWCMatchControl* cnt = DWCi_GetMatchCnt();
      u64 halfRtt =
          (u64)OSTicksToMilliseconds((u64)(now - cnt->unk_760)) /
          2;
      DWCNodeInfo* node;
      u8 aid;
      u32 bitmap;

      if (halfRtt > 300) {
        u64 latency = halfRtt - 300;
        if (latency > (s32)cnt->unk_72C) {
          cnt->unk_72C = (u16)latency;
        }
      }

      node = DWCi_NodeInfoList_GetNodeInfoForProfileId(profileId);
      aid = (node == NULL) ? 0xFF : node->aid;
      if (aid != 0xFF) {
        DWCi_GetMatchCnt()->unk_754 |= (1 << aid);
      }

      bitmap = DWCi_GetClientAidBitmap();

      if (bitmap == DWCi_GetMatchCnt()->unk_754) {
        for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
          if (!DWCi_SendCancelSynCommand(0x0F, DWCi_NodeInfoList_GetNodeInfoForIndex(i)->profileId)) {
            return FALSE;
          }
        }
        DWCi_SetMatchStatus(16);
        DWC_Printf(0x80, "Wait max latency %d msec.\n", DWCi_GetMatchCnt()->unk_72C);
      }
    } else {
      if (!DWCi_SendCancelSynCommand(0x0F, profileId)) {
        return FALSE;
      }
    }
    break;

  case 0x0F:
    if (DWCi_GetMatchCnt()->state == 6) {
      DWCi_RestartFromCancel_800E0F90(2);
    }
    break;
  }

  return TRUE;
}

// [51] DWCi_ProcessCancelMatchSynTimeout (DWCi_ProcessCancelSynTimeout)
BOOL DWCi_ProcessCancelMatchSynTimeout(void) {
  u64 elapsed;
  int i;

  if (DWCi_GetMatchCnt()->state == 6 || DWCi_GetMatchCnt()->state == 15 ||
      DWCi_GetMatchCnt()->state == 16) {
    elapsed = OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->unk_760);
  } else {
    return TRUE;
  }

  switch (DWCi_GetMatchCnt()->state) {
  case 6:
    if (elapsed > 6000) {
      if (!DWCi_SendCancelSynCommand(0x0E, DWCi_NodeInfoList_GetNodeInfoForIndex(0)->profileId)) {
        return FALSE;
      }
    }
    break;

  case 15:
    if (elapsed > 6000) {
      DWCi_GetMatchCnt()->cancelSynResendCount++;
      if (DWCi_GetMatchCnt()->cancelSynResendCount > 5) {
        DWC_Printf(0x40, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n",
                   DWCi_GetMatchCnt()->unk_754);
        if (!DWCi_CloseShutdownClientSC(DWCi_GetMatchCnt()->unk_754)) {
          return FALSE;
        }
        if (DWCi_GetMatchCnt()->nodeList.nodeCount > 1) {
          DWCi_GetMatchCnt()->cancelSynResendCount = 0;
          DWCi_GetMatchCnt()->unk_760 = DWCi_GetTick();
        } else {
          DWCi_RestartFromCancel_800E0F90(2);
        }
      } else {
        for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
          DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
          if (!((1 << node->aid) & DWCi_GetMatchCnt()->unk_754)) {
            if (!DWCi_SendCancelSynCommand(0x0D, node->profileId)) {
              return FALSE;
            }
          }
        }
      }
    }
    break;

  case 16:
    if (elapsed > (s32)DWCi_GetMatchCnt()->unk_72C) {
      DWCi_RestartFromCancel_800E0F90(2);
    }
    break;
  }

  return TRUE;
}

// [52] DWCi_HandleGPError_800E27AC (DWCi_HandleGPError)
int DWCi_HandleGPError_800E27AC(int err) {
  int dwcError;
  int errCode;

  if (err == 0) {
    return 0;
  }

  DWC_Printf(2, "Match, GP error %d\n", err);

  switch (err) {
  case 1:
    dwcError = 9;
    errCode = -1;
    break;
  case 2:
    dwcError = 9;
    errCode = -2;
    break;
  case 3:
    dwcError = 6;
    errCode = -10;
    break;
  case 4:
    dwcError = 6;
    errCode = -20;
    break;
  }

  DWCi_StopMatch(dwcError, errCode - 81000);
  return err;
}

// [53] DWCi_HandleSBError_800E2990 (DWCi_HandleSBError)
int DWCi_HandleSBError_800E2990(int err) {
  int dwcError;
  int errCode;

  if (err == 0) {
    return 0;
  }

  DWC_Printf(2, "Match, SB error %d\n", err);

  switch (err) {
  case 1:
    dwcError = 6;
    errCode = -50;
    break;
  case 2:
    dwcError = 6;
    errCode = -30;
    break;
  case 3:
    dwcError = 6;
    errCode = -20;
    break;
  case 4:
    dwcError = 6;
    errCode = -40;
    break;
  case 5:
    dwcError = 9;
    errCode = -1;
    break;
  case 6:
    dwcError = 9;
    errCode = -2;
    break;
  }

  DWCi_StopMatch(dwcError, errCode - 85000);
  return err;
}

// [54] DWCi_HandleQR2Error_800E2B98 (DWCi_HandleQR2Error)
int DWCi_HandleQR2Error_800E2B98(int err) {
  int dwcError;
  int errCode;

  if (err == 0) {
    return 0;
  }

  DWC_Printf(2, "Match, QR2 error %d\n", err);

  switch (err) {
  case 1:
    dwcError = 6;
    errCode = -50;
    break;
  case 2:
    dwcError = 6;
    errCode = -60;
    break;
  case 3:
    dwcError = 6;
    errCode = -30;
    break;
  case 4:
    dwcError = 6;
    errCode = -80;
    break;
  case 5:
    dwcError = 6;
    errCode = -20;
    break;
  }

  switch (DWC_GetState()) {
  case 2:
    DWCi_StopLogin(dwcError, errCode - 64000);
    break;
  case 4:
    DWCi_StopFriendProcess(dwcError, errCode - 74000);
    break;
  case 5:
    DWCi_StopMatch(dwcError, errCode - 84000);
    break;
  default:
    DWCi_SetError(dwcError, errCode - 94000);
    break;
  }

  return err;
}

// [55] DWCi_HandleNNError_800E2DF0 (DWCi_HandleNNError)
#pragma auto_inline off
int DWCi_HandleNNError_800E2DF0(int err) {
  int dwcError;
  int errCode;

  if (err == 0) {
    return 0;
  }

  DWC_Printf(2, "Match, NN error %d\n", err);

  switch (err) {
  case 1:
    dwcError = 9;
    errCode = -1;
    break;
  case 2:
    dwcError = 6;
    errCode = -50;
    break;
  case 3:
    dwcError = 6;
    errCode = -30;
    break;
  }

  DWCi_StopMatch(dwcError, errCode - 86000);
  return err;
}

// [56] DWCi_HandleGT2Error_800E2FC4 (DWCi_HandleGT2Error)
int DWCi_HandleGT2Error_800E2FC4(int err) {
  int dwcError;
  int errCode;

  if (err == 0) {
    return 0;
  }

  DWC_Printf(2, "Match, GT2 error %d\n", err);

  switch (err) {
  case 1:
    dwcError = 9;
    errCode = -1;
    break;
  case 2:
  case 5:
    dwcError = 0;
    errCode = 0;
    err = 0;
    break;
  case 3:
    dwcError = 6;
    errCode = -10;
    break;
  case 4:
    dwcError = 6;
    errCode = -30;
    break;
  case 6:
    dwcError = 6;
    errCode = -70;
    break;
  case 7:
    dwcError = 6;
    errCode = -80;
    break;
  }

  if (dwcError != 0) {
    DWCi_StopMatch(dwcError, errCode - 87000);
  }
  return err;
}
#pragma auto_inline reset

// [57] DWCi_SBCallback
void DWCi_SBCallback(ServerBrowser sb, int reason, SBServer server,
                     void* instance) {
  int i;
  SBServer srv;

  DWC_Printf(0x40, "SBCallback : reason %d (state = %d)\n", reason,
             DWCi_GetMatchCnt()->state);
  s_inSBUpdate++;

  if (DWCi_GetMatchCnt()->sbUpdateTick != 0) {
    if (reason == 4 || reason == 5) {
      DWCi_GetMatchCnt()->sbUpdateTick = 0;
      DWC_Printf(4, "ServerBrowserLimitUpdate timeout reset.(%s)\n",
                 __func__);
    } else {
      DWCi_GetMatchCnt()->sbUpdateTick = DWCi_GetTick() + DWC_MS_TO_TICKS(30000);
      DWC_Printf(4, "ServerBrowserLimitUpdate timeout update.(%s)\n",
                 __func__);
    }
  }

  switch (reason) {
  case 0:
    DWCi_SBPrintServerData(server);
    break;

  case 1:
  case 2:
  case 3:
  case 5:
    break;

  case 4:
    DWCi_GetMatchCnt()->sbUpdateTick = 0;
    for (i = 0; i < ServerBrowserCount(sb); i++) {
      srv = ServerBrowserGetServer(sb, i);
      if (!DWCi_CheckSBServerKeys(srv)) {
        ServerBrowserRemoveServer(sb, srv);
        DWC_Printf(0x400, "Deleted server [%d].\n", i);
        i--;
      }
    }

    switch (DWCi_GetMatchCnt()->state) {
    case 20:
      for (i = 0; i < ServerBrowserCount(sb); i++) {
        srv = ServerBrowserGetServer(sb, i);
        if (DWCi_GetMatchCnt()->qr2IP != 0 &&
            DWCi_GetMatchCnt()->qr2IP == SBServerGetPublicInetAddress(srv) &&
            DWCi_GetMatchCnt()->qr2Port != 0 &&
            DWCi_GetMatchCnt()->qr2Port == SBServerGetPublicQueryPort(srv)) {
          break;
        }
      }

      if (i < ServerBrowserCount(sb)) {
        DWCNodeInfo node;
        memset(&node, 0, sizeof(DWCNodeInfo));
        node.profileId = DWCi_GetMatchCnt()->myProfileId;
        node.aid = 0xFF;
        node.publicip = DWCi_GetMatchCnt()->qr2IP;
        node.publicport = DWCi_GetMatchCnt()->qr2Port;
        node.localip = SBServerGetPrivateInetAddress(srv);
        node.localport = SBServerGetPrivateQueryPort(srv);
        node.hasPrivateAddress = SBServerHasPrivateAddress(srv);
        DWCi_Np_CPUCopyFast(node.userData, DWCi_GetMatchCnt()->myUserData, 4);

        if (DWCi_GetMatchCnt()->matchType == 0) {
          DWCi_InsertNodeInfoHead(&node);
          DWCi_StartMatch();
        } else if (DWCi_GetMatchCnt()->matchType == 2) {
          node.aid = DWCi_NodeInfoList_GetFreeAid();
          DWCi_InsertNodeInfoHead(&node);
          DWCi_StartMatch();
        } else if (DWCi_GetMatchCnt()->matchType == 3) {
          DWCi_InsertNodeInfoHead(&node);
          DWCi_StartMatch();
        }
      } else {
        DWCi_GetMatchCnt()->sbUpdateFlag = 2;
        DWCi_GetMatchCnt()->sbUpdateWaitTick = DWCi_GetTick();
      }
      break;

    case 2:
      DWCi_EvaluateServers_800E48C8(TRUE);
      DWCi_RandomizeServers();
      if (ServerBrowserCount(sb) != 0) {
        SBServer srv2 = ServerBrowserGetServer(sb, 0);
        s32 res;
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
        DWCi_GetMatchCnt()->tempNewNodeInfo.profileId =
            SBServerGetIntValueA(srv2, "dwc_pid", 0);
        DWCi_GetMatchCnt()->tempNewNodeInfo.aid = 0xFF;
        DWCi_GetMatchCnt()->tempNewNodeInfo.publicip =
            SBServerGetPublicInetAddress(srv2);
        DWCi_GetMatchCnt()->tempNewNodeInfo.publicport =
            SBServerGetPublicQueryPort(srv2);
        DWCi_GetMatchCnt()->tempNewNodeInfo.localip =
            SBServerGetPrivateInetAddress(srv2);
        DWCi_GetMatchCnt()->tempNewNodeInfo.localport =
            SBServerGetPrivateQueryPort(srv2);
        DWCi_GetMatchCnt()->tempNewNodeInfo.hasPrivateAddress =
            SBServerHasPrivateAddress(srv2);
        DWCi_GetMatchCnt()->qr2MatchType = 3;

        if (DWCi_GetMatchCnt()->sbObj == NULL) {
          DWCi_GetMatchCnt()->sbObj = ServerBrowserNewA(
              DWCi_GetMatchCnt()->gameName, DWCi_GetMatchCnt()->gameName,
              DWCi_GetMatchCnt()->secretKey, 0, 20, 1, 0, DWCi_SBCallback, NULL);
        }
        if (DWCi_GetMatchCnt()->sbObj == NULL) {
          if (DWCi_HandleSBError_800E2990(5)) {
            break;
          }
        }
        DWCi_SetMatchStatus(3);
        res = DWCi_SendResvCommand_800DEDDC(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, FALSE);
        if (DWCi_GetMatchCnt()->matchType == 0) {
          DWCi_HandleSBError_800E2990(res);
        } else {
          DWCi_HandleGPError_800E27AC(res);
        }
      } else {
        DWCi_GetMatchCnt()->sbUpdateFlag = 2;
        DWCi_GetMatchCnt()->sbUpdateWaitTick = DWCi_GetTick();
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
      }
      break;

    case 11: {
      int count = ServerBrowserCount(sb);
      if (count != 0) {
        SBServer srv11 = ServerBrowserGetServer(sb, 0);
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
        DWCi_GetMatchCnt()->tempNewNodeInfo.profileId =
            SBServerGetIntValueA(srv11, "dwc_pid", 0);
        DWCi_GetMatchCnt()->tempNewNodeInfo.aid = 0xFF;
        DWCi_GetMatchCnt()->tempNewNodeInfo.publicip =
            SBServerGetPublicInetAddress(srv11);
        DWCi_GetMatchCnt()->tempNewNodeInfo.publicport =
            SBServerGetPublicQueryPort(srv11);
        DWCi_GetMatchCnt()->tempNewNodeInfo.localip =
            SBServerGetPrivateInetAddress(srv11);
        DWCi_GetMatchCnt()->tempNewNodeInfo.localport =
            SBServerGetPrivateQueryPort(srv11);
        DWCi_GetMatchCnt()->tempNewNodeInfo.hasPrivateAddress =
            SBServerHasPrivateAddress(srv11);
        DWCi_GetMatchCnt()->matchType = SBServerGetIntValueA(srv11, "dwc_mtype", -1);
        DWC_Printf(0x400, "Find server num from groupID: %d.\n", count);
        DWCi_ConnectToGameServerAsync_800D577C(
            SBServerGetIntValueA(ServerBrowserGetServer(sb, 0), "dwc_pid", 0),
            DWCi_GetMatchCnt()->matchedSCCallback, DWCi_GetMatchCnt()->matchedSCParam,
            DWCi_GetMatchCnt()->newClientCallback, DWCi_GetMatchCnt()->newClientParam,
            DWCi_GetMatchCnt()->unk_8A4, DWCi_GetMatchCnt()->myUserData,
            DWCi_GetMatchCnt()->unk_8AC);
      } else {
        DWCi_GetMatchCnt()->sbUpdateFlag = 2;
        DWCi_GetMatchCnt()->sbUpdateWaitTick = DWCi_GetTick();
        DWC_Printf(0x400, "Find server: host not found.\n");
      }
      break;
    }
    }
    break;
  }

  s_inSBUpdate--;
}

// [58] DWCi_SBPrintServerData (DWCi_DumpSBServer)
void DWCi_SBPrintServerData(SBServer server) {
  int i;

  DWC_Printf(0x400, "SBServerGetPrivateAddress     = %s\n",
             SBServerGetPrivateAddress(server));
  DWC_Printf(0x400, "SBServerGetPrivateInetAddress = %x\n",
             SBServerGetPrivateInetAddress(server));
  DWC_Printf(0x400, "SBServerGetPrivateQueryPort   = %d\n",
             SBServerGetPrivateQueryPort(server));
  DWC_Printf(0x400, "SBServerGetPublicAddress      = %s\n",
             SBServerGetPublicAddress(server));
  DWC_Printf(0x400, "SBServerGetPublicInetAddres   = %x\n",
             SBServerGetPublicInetAddress(server));
  DWC_Printf(0x400, "SBServerGetPublicQueryPort    = %d\n",
             SBServerGetPublicQueryPort(server));
  DWC_Printf(0x400, "SBServerHasPrivateAddress     = %d\n",
             SBServerHasPrivateAddress(server));
  DWC_Printf(0x400, "numplayers  = %d\n",
             SBServerGetIntValueA(server, "numplayers", -1));
  DWC_Printf(0x400, "maxplayers  = %d\n",
             SBServerGetIntValueA(server, "maxplayers", -1));
  DWC_Printf(0x400, "%s     = %u\n", "dwc_pid",
             SBServerGetIntValueA(server, "dwc_pid", 0));
  DWC_Printf(0x400, "%s   = %d\n", "dwc_mtype",
             SBServerGetIntValueA(server, "dwc_mtype", -1));
  DWC_Printf(0x400, "%s   = %d\n", "dwc_mver",
             SBServerGetIntValueA(server, "dwc_mver", -1));
  DWC_Printf(0x400, "%s   = %d\n", "dwc_groupid",
             SBServerGetIntValueA(server, "dwc_groupid", -1));
  DWC_Printf(0x400, "%s   = %d\n", "dwc_hoststate",
             SBServerGetIntValueA(server, "dwc_hoststate", -1));
  DWC_Printf(0x400, "%s   = %d\n", "dwc_suspend",
             SBServerGetIntValueA(server, "dwc_suspend", -1));

  for (i = 0; i < DWC_MATCH_KEY_MAX; i++) {
    if (s_matchKeys[i].keyID != 0) {
      if (s_matchKeys[i].isStr) {
        DWC_Printf(0x400, "%s  = %s\n", s_matchKeys[i].keyStr,
                   SBServerGetStringValueA(server, s_matchKeys[i].keyStr,
                                           "NONE"));
      } else {
        DWC_Printf(0x400, "%s  = %d\n", s_matchKeys[i].keyStr,
                   SBServerGetIntValueA(server, s_matchKeys[i].keyStr, -1));
      }
    }
  }
}

// [59] DWCi_EvaluateServers_800E48C8 (DWCi_EvaluateServers)
BOOL DWCi_EvaluateServers_800E48C8(BOOL sortFlag) {
  BOOL deleted = FALSE;
  int i;

  for (i = 0; i < ServerBrowserCount(DWCi_GetMatchCnt()->sbObj); i++) {
    SBServer srv = ServerBrowserGetServer(DWCi_GetMatchCnt()->sbObj, i);
    if (DWCi_GetMatchCnt()->matchType == 0) {
      s32 pid = SBServerGetIntValueA(srv, "dwc_pid", 0);
      BOOL dup = FALSE;
      if (DWCi_NodeInfoList_GetNodeInfoForProfileId(pid) != NULL) {
        ServerBrowserRemoveServer(DWCi_GetMatchCnt()->sbObj, srv);
        dup = TRUE;
        i--;
      }
      if (dup) {
        continue;
      }
    }

    if (DWCi_GetMatchCnt()->evalCallback != NULL) {
      s32 eval = DWCi_GetMatchCnt()->evalCallback(i, DWCi_GetMatchCnt()->evalParam);
      if (eval > 0) {
        if (eval > 0x7FFFFF) {
          eval = 0x7FFFFF;
        }
        SBServerAddIntKeyValue(srv, "dwc_eval", (eval << 8) | DWCi_GetMathRand32(256));
      } else {
        ServerBrowserRemoveServer(DWCi_GetMatchCnt()->sbObj, srv);
        DWC_Printf(0x400, "Deleted server [%d] (eval point is %d).\n", i, eval);
        deleted = TRUE;
        i--;
      }
    } else {
      SBServerAddIntKeyValue(srv, "dwc_eval", DWCi_GetMathRand32(128));
    }
  }

  if (sortFlag && ServerBrowserCount(DWCi_GetMatchCnt()->sbObj) != 0) {
    ServerBrowserSortA(DWCi_GetMatchCnt()->sbObj, 0, "dwc_eval", 0);
  }

  if (deleted && ServerBrowserCount(DWCi_GetMatchCnt()->sbObj) == 0) {
    return FALSE;
  }
  return TRUE;
}

// [60] DWCi_RandomizeServers (DWCi_SelectServer)
void DWCi_RandomizeServers(void) {
  static const s32 weights[6] = {3, 3, 2, 2, 1, 1};
  s32 prob[6];
  u32 rnd;
  s32 maxEval = 0;
  s32 totalWeight = 0;
  int i;

  if (ServerBrowserCount(DWCi_GetMatchCnt()->sbObj) <= 1) {
    return;
  }

  for (i = 0; i < ServerBrowserCount(DWCi_GetMatchCnt()->sbObj); i++) {
    s32 eval = SBServerGetIntValueA(
        ServerBrowserGetServer(DWCi_GetMatchCnt()->sbObj, i), "dwc_eval", -1);
    if (eval > maxEval) {
      maxEval = eval;
    }
    totalWeight += weights[i];
  }

  rnd = DWCi_GetMathRand32(100);
  for (i = 0; i < ServerBrowserCount(DWCi_GetMatchCnt()->sbObj); i++) {
    if (i == ServerBrowserCount(DWCi_GetMatchCnt()->sbObj) - 1) {
      prob[i] = 100;
      break;
    }
    prob[i] = (weights[i] * 100) / totalWeight + (i > 0 ? prob[i - 1] : 0);
    if (rnd < (u32)prob[i]) {
      break;
    }
  }

  DWC_Printf(0x40, "Server[%d] is selected (%d/100: rand %d)\n", i, prob[i],
             rnd);
  if (maxEval < 0x7FFFFFFF) {
    maxEval++;
  }
  SBServerAddIntKeyValue(ServerBrowserGetServer(DWCi_GetMatchCnt()->sbObj, i),
                         "dwc_eval", maxEval);
  ServerBrowserSortA(DWCi_GetMatchCnt()->sbObj, 0, "dwc_eval", 0);
}

// [61] DWCi_QR2ServerKeyCallback_800E4C88 (DWCi_QR2ServerKeyCallback)
void DWCi_QR2ServerKeyCallback_800E4C88(int keyid, void* outbuf, void* userdata) {
  int val;

  switch (keyid) {
  case 8:
    val = DWCi_GetMatchCnt()->nodeList.nodeCount;
    if (--val < 0) {
      val = 0;
    }
    qr2_buffer_add_int(outbuf, val);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), val);
    break;
  case 10:
    qr2_buffer_add_int(outbuf, DWCi_GetMatchCnt()->qr2NumEntry);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), DWCi_GetMatchCnt()->qr2NumEntry);
    break;
  case 50:
    qr2_buffer_add_int(outbuf, DWCi_GetMatchCnt()->myProfileId);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), DWCi_GetMatchCnt()->myProfileId);
    break;
  case 51:
    qr2_buffer_add_int(outbuf, DWCi_GetMatchCnt()->matchType);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), DWCi_GetMatchCnt()->matchType);
    break;
  case 52:
    qr2_buffer_add_int(outbuf, 90);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), 90);
    break;
  case 53:
    qr2_buffer_add_int(outbuf, 1);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), 1);
    break;
  case 54:
    qr2_buffer_add_int(outbuf,
                       (DWCi_GetHostState() == 2) ? DWCi_GetMatchCnt()->groupId
                                                       : 0);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid),
               (DWCi_GetHostState() == 2) ? DWCi_GetMatchCnt()->groupId : 0);
    break;
  case 55:
    qr2_buffer_add_int(outbuf, DWCi_GetMatchCnt()->hostState);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), DWCi_GetMatchCnt()->hostState);
    break;
  case 56:
    val = DWC_GetSuspendMatch();
    qr2_buffer_add_int(outbuf, val);
    DWC_Printf(0x200, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", keyid,
               DWCi_GetQR2KeyName(keyid), val);
    break;
  default: {
    int idx = keyid - NUM_RESERVED_KEYS;
    if (idx >= 0 && idx < DWC_MATCH_KEY_MAX) {
      if (s_matchKeys[idx].keyID != 0) {
        if (s_matchKeys[idx].isStr) {
          qr2_buffer_addA(outbuf, (const char*)s_matchKeys[idx].value);
        } else {
          qr2_buffer_add_int(outbuf, *(const int*)s_matchKeys[idx].value);
        }
      }
    }
    break;
  }
  }
}

// [62] DWCi_QR2PlayerKeyCallback
void DWCi_QR2PlayerKeyCallback(int keyid, int index, void* outbuf, void* userdata) {}

// [63] DWCi_QR2TeamKeyCallback
void DWCi_QR2TeamKeyCallback(int keyid, int index, void* outbuf, void* userdata) {}

// [64] DWCi_QR2KeyListCallback_800E5524 (DWCi_QR2KeyListCallback)
void DWCi_QR2KeyListCallback_800E5524(int keytype, void* keybuffer, void* userdata) {
  int i;

  switch (keytype) {
  case 0:
    qr2_keybuffer_add(keybuffer, 8);
    qr2_keybuffer_add(keybuffer, 10);
    qr2_keybuffer_add(keybuffer, 50);
    qr2_keybuffer_add(keybuffer, 51);
    qr2_keybuffer_add(keybuffer, 52);
    qr2_keybuffer_add(keybuffer, 53);
    qr2_keybuffer_add(keybuffer, 54);
    qr2_keybuffer_add(keybuffer, 55);
    qr2_keybuffer_add(keybuffer, 56);
    for (i = 0; i < DWC_MATCH_KEY_MAX; i++) {
      if (s_matchKeys[i].keyID != 0) {
        qr2_keybuffer_add(keybuffer, s_matchKeys[i].keyID);
      }
    }
    break;
  case 1:
  case 2:
    break;
  }

  DWC_Printf(0x200, "QR2, Received KeyListReq : keytype %d\n", keytype);
}

// [65] DWCi_QR2CountCallback
int DWCi_QR2CountCallback(int keytype, void* userdata) {
  return 0;
}

// [66] DWCi_QR2AddErrorCallback_800E5634 (DWCi_QR2AddErrorCallback)
void DWCi_QR2AddErrorCallback_800E5634(int error, char* errmsg, void* userdata) {
  DWC_Printf(2, "QR2 Failed query addition to master server %d\n", error);
  DWC_Printf(2, "%s\n", errmsg);
  DWCi_HandleQR2Error_800E2B98(error);
}

// [67] DWCi_QR2PublicAddrCallback (DWCi_QR2PublicAddressCallback)
void DWCi_QR2PublicAddrCallback(u32 ip, u16 port, void* userdata) {
  DWC_Printf(0x40, "Got my query IP %d.%d.%d.%d & port %d.\n", (ip >> 24) & 0xFF,
             (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF, port);
  DWCi_GetMatchCnt()->qr2IP = ip;
  DWCi_GetMatchCnt()->qr2Port = port;
}

// [68] DWCi_QR2NatnegCallback (DWCi_QR2NatNegCallback)
void DWCi_QR2NatnegCallback(int cookie, void* userdata) {
  DWC_Printf(0x40, "Got NN request, cookie = %x.\n", cookie);

  if (!DWC_IsServerMyself() && DWCi_GetMatchCnt()->synNewNodeInfo.profileId != 0) {
    DWC_Printf(0x40, "But I'm waiting new client...\n", cookie);
    return;
  }

  if (DWCi_GetMatchCnt()->state == 1) {
    DWC_Printf(0x40, "I'm in CL_WAITING stat..ignore.\n");
    return;
  }

  if (DWCi_GetMatchCnt()->state != 4 && DWCi_GetMatchCnt()->state != 13) {
    DWC_Printf(0x40, "But already canceled reservation.\n");
    return;
  }

  if (cookie == DWCi_GetMatchCnt()->nnLastCookie) {
    DWCi_GetMatchCnt()->nnRecvCount++;
  } else {
    DWCi_GetMatchCnt()->nnRecvCount = 0;
    DWCi_GetMatchCnt()->nnLastCookie = cookie;
  }

  DWCi_GetMatchCnt()->nnFailedTime = 0;
  if (!DWCi_HandleNNError_800E2DF0(DWCi_NNStartupAsync(1, cookie))) {
    DWCi_GetMatchCnt()->cmdCnt.command = 0xFF;
  }
}

// [69] DWCi_HandleGT2UnreliableMatchCommandMessage
void DWCi_HandleGT2UnreliableMatchCommandMessage(const u8* data, s32 len) {
  DWCMatchCommandPacket pkt;

  if (DWC_GetState() != 5 &&
      !(DWC_GetState() == 6 &&
        (DWCi_GetMatchCnt()->qr2MatchType == 2 ||
         DWCi_GetMatchCnt()->qr2MatchType == 3))) {
    DWC_Printf(4, "Ignore delayed GT2 matching command.\n");
    return;
  }

  DWCi_Np_CPUCopyFast(&pkt, data, 0x14);
  pkt.version = DWCi_HToLE32(pkt.version);
  pkt.qr2Port = DWCi_HToLE16(pkt.qr2Port);
  pkt.profileId = DWCi_HToLE32(pkt.profileId);

  if (pkt.version != 90) {
    DWC_Printf(8, "Got different version GT2 command.\n");
    return;
  }

  if ((u32)len != (u32)(pkt.len + 0x14)) {
    DWC_Printf(8, "Got wrong data size GT2 command.\n");
    return;
  }

  DWCi_Np_CPUCopyFast(pkt.data, data + 0x14, pkt.len);
  DWC_Printf(0x40, "<GT2> RECV-0x%02x <- [--------:-----] [pid=%u]\n",
             pkt.command, pkt.profileId);
  DWCi_ProcessRecvMatchCommand(pkt.command, pkt.profileId, pkt.qr2IP, pkt.qr2Port, pkt.data,
              (s32)pkt.len >> 2);
}

// [70] DWCi_QR2ClientMsgCallback (DWCi_QR2ClientMessageCallback)
void DWCi_QR2ClientMsgCallback(char* data, int len, void* userdata) {
  DWCMatchCommandPacket pkt;
  int offset = 0;

  if (DWC_GetState() != 5 &&
      !(DWC_GetState() == 6 &&
        (DWCi_GetMatchCnt()->qr2MatchType == 2 ||
         DWCi_GetMatchCnt()->qr2MatchType == 3))) {
    DWC_Printf(4, "Ignore delayed SB matching command.\n");
    return;
  }

  while (offset + 0x14 <= len) {
    DWCi_Np_CPUCopyFast(&pkt, data, 0x14);
    pkt.version = DWCi_HToLE32(pkt.version);
    pkt.qr2Port = DWCi_HToLE16(pkt.qr2Port);
    pkt.profileId = DWCi_HToLE32(pkt.profileId);

    if (strncmp(pkt.header, "\xBB\x49\xCC\x4D\0\0\0", 4) != 0) {
      DWC_Printf(8, "Got undefined SBcommand.\n");
      return;
    }

    if (pkt.version != 90) {
      DWC_Printf(8, "Got different version SBcommand.\n");
      return;
    }

    DWCi_Np_CPUCopyFast(pkt.data, data + 0x14, pkt.len);
    DWC_Printf(0x40, "<SB> RECV-0x%02x <- [%08x:%d] [pid=%u]\n", pkt.command,
               pkt.qr2IP, pkt.qr2Port, pkt.profileId);
    if (!DWCi_ProcessRecvMatchCommand(pkt.command, pkt.profileId, pkt.qr2IP, pkt.qr2Port,
                     pkt.data, (s32)pkt.len >> 2)) {
      break;
    }
    offset += pkt.len + 0x14;
  }
}

// [71] DWCi_NNProgressCallback_800E5B58 (DWCi_NNProgressCallback)
void DWCi_NNProgressCallback_800E5B58(int state, void* userdata) {
  DWC_Printf(0x40, "NN, Got state update: %d\n", state);
}

static inline int DWCi_HandleNNResult(int result) {
  DWCErrorType dwcError;
  int errCode;

  if (result == 0) {
    return 0;
  }

  DWC_Printf(8, "Match, NN result %d\n", result);

  switch (result) {
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 3;
  default:
    dwcError = DWC_ERROR_TYPE_6;
    errCode = -9;
    break;
  }

  if (dwcError != DWC_ERROR_NONE) {
    DWCi_StopMatch(dwcError, errCode - 86000);
  }
  return result;
}

static inline int DWCi_NNRetryNegotiation(DWCNNInfo* nnInfo) {
  int err;
  int i;
  if (!nnInfo->isQR2) {
    if (DWCi_HandleSBError_800E2990(ServerBrowserSendNatNegotiateCookieToServerA(
            DWCi_GetMatchCnt()->sbObj,
            gt2AddressToString(nnInfo->ip, 0, NULL), nnInfo->port,
            nnInfo->cookie))) {
      return 2;
    }
    DWC_Printf(0x40, "Send NN cookie = %x.\n", nnInfo->cookie);
  }
  for (i = 0; i < 1; i++) {
    err = NNBeginNegotiationWithSocket(
        gt2GetSocketSOCKET(*DWCi_GetMatchCnt()->pGt2Socket),
        nnInfo->cookie, nnInfo->isQR2, DWCi_NNProgressCallback_800E5B58, DWCi_NNCompletedCallback_800E5B70, nnInfo);
    if (err == 0) {
      break;
    }
    if (err == 3) {
      DWC_Printf(4,
                 " dns error occurs when NatNegotiation begin... retry\n");
    } else {
      break;
    }
  }
  return err;
}

// [72] DWCi_NNCompletedCallback_800E5B70 (DWCi_NNCompletedCallback)
void DWCi_NNCompletedCallback_800E5B70(int result, int gamesocket, DWCSockAddrIn* remoteaddr,
                 DWCNNInfo* nnInfo) {
  int nnRes;

  DWC_Printf(0x40, "NN, Complete NAT Negotiation. result : %d\n", result);
  if (nnInfo != NULL) {
    DWC_Printf(0x40, "NN cookie = %x.\n", nnInfo->cookie);
  }

  if ((DWCi_GetMatchCnt()->state != 4 && DWCi_GetMatchCnt()->state != 13) ||
      nnInfo == NULL) {
    DWC_Printf(4, "Ignore delayed NN after cancel.\n");
    return;
  }

  if (result == 0) {
    if (remoteaddr != NULL) {
      DWC_Printf(
          0x40, "NN, remote address : %s\n",
          gt2AddressToString(remoteaddr->addr, SONtoHs(remoteaddr->port), NULL));
    }

    nnInfo->cookie = 0;
    if (nnInfo->isQR2 != 0) {
      char msg[24];
      int res;

      DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip = remoteaddr->addr;
      DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port = SONtoHs(remoteaddr->port);
      DWC_Printf(0x40, "NN child finished Nat Negotiation.\n");
      DWCi_GetMatchCnt()->nnRecvCount = 0;
      DWCi_GetMatchCnt()->nnLastCookie = 0;
      DWCi_GetMatchCnt()->nnFailedTime = 0;

      if (DWCi_GetMatchCnt()->state == 13) {
        DWCi_SetMatchStatus(14);
      } else {
        DWCi_SetMatchStatus(5);
      }

      DWCi_GetMatchCnt()->gt2ConnectCount = 0;
      DWC_Printf(0x80, "gt2Connect() to (%s)\n",
                 gt2AddressToString(DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip,
                                    DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port,
                                    NULL));
      snprintf(msg, sizeof(msg), "%u", DWCi_GetMatchCnt()->myProfileId);
      res = gt2Connect(
          *DWCi_GetMatchCnt()->pGt2Socket, NULL,
          gt2AddressToString(DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip,
                             DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port, NULL),
          (const u8*)msg, -1, 5000, DWCi_GetMatchCnt()->gt2Callbacks, 0);

      if (DWCi_GetMatchCnt()->meshMaking && res != 0) {
        DWCNodeInfo* node =
            DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
        node->nnTryTime++;
        DWC_Printf(0x40, "Mesh NN Count++.\n");
        DWCi_StopMeshMaking();
        DWCi_SetMatchStatus(1);
      } else if (res == 1) {
        DWCi_HandleGT2Error_800E2FC4(res);
      } else if (res != 0) {
        if (!DWCi_CancelPreConnectedServer(
                DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
          return;
        }
      }
    } else {
      DWC_Printf(0x40, "NN parent finished Nat Negotiation.\n");
      if (remoteaddr != NULL) {
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Ip = remoteaddr->addr;
        DWCi_GetMatchCnt()->tempNewNodeInfo.gt2Port = SONtoHs(remoteaddr->port);
      }
      DWCi_GetMatchCnt()->nnFinishTime = DWCi_GetTick();
      DWCi_SetMatchStatus(5);
    }
    return;
  }

  if (nnInfo->cookie == 0) {
    DWC_Printf(4, "Ignore delayed NN error after cancel.\n");
    return;
  }

  if (DWCi_GetMatchCnt()->meshMaking) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
    node->nnTryTime++;
    DWC_Printf(0x40, "Mesh NN Count++.\n");
    DWCi_StopMeshMaking();
    DWCi_SetMatchStatus(1);
    return;
  }

  nnRes = DWCi_HandleNNResult(result);

  if (nnRes != 2 && nnRes != 1 && nnRes != 3) {
    return;
  }

  if (!nnInfo->isQR2) {
    DWC_Printf(0x40, "Failed %d/%d NN send.\n", nnInfo->retryCount, 1);
    if (nnRes == 1 || nnRes == 3 || (nnRes == 2 && nnInfo->retryCount >= 1)) {
      DWC_Printf(0x40, "Abort NN.\n");
      nnInfo->cookie = 0;
      if (DWCi_CountNNFailure()) {
        if (!DWCi_RestartFromTimeout_800DF74C(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, 6,
                        -80430)) {
          return;
        }
      }
    } else {
      nnInfo->retryCount++;
      if (DWCi_HandleNNError_800E2DF0(DWCi_NNRetryNegotiation(nnInfo))) {
        return;
      }
    }
  } else {
    DWC_Printf(0x40, "Failed %d/%d NN recv.\n", DWCi_GetMatchCnt()->nnRecvCount, 1);
    DWCi_GetMatchCnt()->nnFailedTime = DWCi_GetTick();
    if (nnRes == 1 || nnRes == 3 ||
        (nnRes == 2 && DWCi_GetMatchCnt()->nnRecvCount >= 1)) {
      DWC_Printf(0x40, "Abort NN.\n");
      nnInfo->cookie = 0;
      if (DWCi_GetMatchCnt()->matchType != 3 && DWCi_GetMatchCnt()->matchType != 2) {
        if (!DWCi_CountNNFailure()) {
          return;
        }
      }
      DWCi_GetMatchCnt()->nnRecvCount = 0;
      DWCi_GetMatchCnt()->nnLastCookie = 0;
      DWCi_GetMatchCnt()->nnFailedTime = 0;
      if (DWCi_CancelPreConnectedServer(
              DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
        return;
      }
    }
  }
}

// [73] DWCi_SendServerDownQuery_800E6974 (DWCi_SendServerDownQuery)
BOOL DWCi_SendServerDownQuery_800E6974(void) {
  int i;
  s32 count = DWCi_GetMatchCnt()->nodeList.nodeCount;

  for (i = 1; i < count; i++) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
    u32 data = DWCi_HToLE32(DWC_GetAidBitmap());
    u8 cmd = 0x52;
    s32 res;

    if ((1 << node->aid) & DWCi_GetMatchCnt()->serverDownQueryBitmap) {
      cmd = 0x55;
    }
    res = DWCi_SendMatchCommand_800DBD38(cmd, node->profileId, node->publicip, node->publicport,
                      &data, 1);
    if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res) : DWCi_HandleGPError_800E27AC(res)) {
      return FALSE;
    }
  }

  DWCi_GetMatchCnt()->groupIdRetryCount = 0;
  DWCi_GetMatchCnt()->groupIdTick = DWCi_GetTick();
  return TRUE;
}

// [74] DWCi_IsBackupMine_800E6A8C (DWCi_IsBackupMine)
BOOL DWCi_IsBackupMine_800E6A8C(void) {
  DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(0);
  if (node == NULL) {
    DWC_Printf(1, "*** DWCi_IsBackupMine. ignored(state=%d)\n",
               (s_stpMatchCnt != NULL) ? s_stpMatchCnt->state : 0);
    return FALSE;
  }
  return node->profileId == DWCi_GetMatchCnt()->myProfileId;
}

// [75] DWCi_SetupGameServer_InterChange (DWCi_BecomeServer)
#pragma auto_inline off
void DWCi_SetupGameServer_InterChange(BOOL createNewGroup) {
  if (createNewGroup) {
    DWCi_CreateNewGroupId();
    DWCi_NodeInfoList_GetMyNodeInfo()->aid = 0;
  }

  DWCi_GetMatchCnt()->qr2MatchType = 2;
  DWCi_SetMatchStatus(12);
  DWCi_GetMatchCnt()->hostState = 2;
  DWCi_GetMatchCnt()->qr2Reservation = 0;
  DWCi_GetMatchCnt()->qr2IsReserved = 0;
  if (DWCi_GetMatchCnt()->matchType == 3) {
    DWCi_GetMatchCnt()->matchType = 2;
  }
  DWCi_HandleGPError_800E27AC(DWCi_GPSetServerStatus(5));
  DWCi_GetMatchCnt()->reqProfileId = 0;
}
#pragma auto_inline reset

// [76] DWCi_SendServerPolling_800E6D90 (DWCi_SendServerPolling)
s32 DWCi_SendServerPolling_800E6D90(BOOL force) {
  u32 data[3];
  int i;

  if (!DWC_IsServerMyself()) {
    return 1;
  }
  if (DWCi_GetMatchCnt()->state == 17 || DWCi_GetMatchCnt()->state == 18) {
    return 1;
  }

  if (force ||
      OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->svTick) > 15000) {
    data[0] = DWCi_HToLE32(DWCi_GetMatchCnt()->myProfileId);
    data[1] = DWCi_HToLE32(DWC_GetAidBitmap());
    data[2] = DWCi_HToLE32(DWCi_GetMatchCnt()->serverPollingUID);

    for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (node != DWCi_NodeInfoList_GetMyNodeInfo()) {
        s32 res = DWCi_SendMatchCommand_800DBD38(0x83, node->profileId, node->publicip,
                              node->publicport, data, 3);
        if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                                 : DWCi_HandleGPError_800E27AC(res)) {
          return -1;
        }
      }
    }

    DWCi_GetMatchCnt()->svTick = DWCi_GetTick();
  }
  return 1;
}

// [77] DWCi_ProcessRequestMatch (DWCi_UpdateSuspendMatch)
BOOL DWCi_ProcessRequestMatch(u8 aid, BOOL suspend, BOOL sendReply) {
  BOOL match;
  DWCNodeInfo* serverNode;
  u8 serverAid;
  u32 oldBitmap;
  u32 bitmap;
  BOOL canUseMyBit;
  BOOL curSuspend;
  u32 data[4];
  int i;

  if (DWCi_GetMatchCnt()->nodeList.nodeCount > 0) {
    serverNode = &DWCi_GetMatchCnt()->nodeList.nodeInfo[0];
  } else {
    serverNode = NULL;
  }
  serverAid = serverNode->aid;
  oldBitmap = DWCi_GetMatchCnt()->suspendBitmap;

  if (suspend) {
    DWCi_GetMatchCnt()->suspendBitmap |= (1 << aid);
  } else {
    DWCi_GetMatchCnt()->suspendBitmap &= ~(1 << aid);
  }

  if (oldBitmap != DWCi_GetMatchCnt()->suspendBitmap) {
    if (aid == serverAid) {
      DWC_Printf(0x10000, "**Server** AID(%u) suspend(%u) bitmap(%u->%u).\n",
                 aid, suspend, oldBitmap, DWCi_GetMatchCnt()->suspendBitmap);
    }
    DWCi_GPSetServerStatus(-1);
  }

  bitmap = DWCi_GetMatchCnt()->suspendBitmap;
  if (!DWCi_IsServerSuspendable()) {
    bitmap &= ~(1 << DWC_GetMyAid());
  }

  curSuspend = DWC_GetSuspendMatch();
  match = FALSE;
  if ((suspend && curSuspend) || (!suspend && !curSuspend)) {
    match = TRUE;
  }

  if (sendReply == 1) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForAid(aid);
    s32 len = 2;
    s32 res;

    data[0] = DWCi_HToLE32(DWCi_GetMatchCnt()->myProfileId);
    data[1] = DWCi_HToLE32(1);
    if (match && DWCi_GetMatchCnt()->unk_02D != 0) {
      data[2] = DWCi_HToLE32(suspend);
      data[3] = DWCi_HToLE32(bitmap);
      len = 4;
    }

    res = DWCi_SendMatchCommand_800DBD38(0x82, node->profileId, node->publicip, node->publicport,
                      data, len);
    if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res) : DWCi_HandleGPError_800E27AC(res)) {
      return FALSE;
    }
  }

  if (match && DWCi_GetMatchCnt()->unk_02D != 1) {
    DWCi_GetMatchCnt()->unk_02D = 1;
    data[0] = DWCi_HToLE32(DWCi_GetMatchCnt()->myProfileId);
    data[1] = DWCi_HToLE32(1);
    data[2] = DWCi_HToLE32(suspend);
    data[3] = DWCi_HToLE32(bitmap);

    for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (node != serverNode) {
        s32 res = DWCi_SendMatchCommand_800DBD38(0x82, node->profileId, node->publicip,
                              node->publicport, data, 4);
        if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                            : DWCi_HandleGPError_800E27AC(res)) {
          return FALSE;
        }
      }
    }
  }

  return TRUE;
}

// [78] DWCi_StartMatch (DWCi_StartSearchHost)
BOOL DWCi_StartMatch(void) {
  if (DWCi_GetMatchCnt()->sbObj != NULL) {
    ServerBrowserClear(DWCi_GetMatchCnt()->sbObj);
  }

  if (DWCi_GetMatchCnt()->isGroupIdMatch) {
    DWCi_SetMatchStatus(11);
  } else if (DWCi_GetMatchCnt()->matchType == 0) {
    DWCi_SetMatchStatus(2);
  } else if (DWCi_GetMatchCnt()->matchType == 2) {
    DWCi_SetMatchStatus(12);
    qr2_send_statechanged(DWCi_GetMatchCnt()->qr2Obj);
    return TRUE;
  } else if (DWCi_GetMatchCnt()->matchType == 3) {
    if (gpIsBuddy(DWCi_GetMatchCnt()->pGpObj,
                  DWCi_GetMatchCnt()->tempNewNodeInfo.profileId)) {
      s32 res;
      DWCi_SetMatchStatus(3);
      res = DWCi_SendResvCommand_800DEDDC(DWCi_GetMatchCnt()->tempNewNodeInfo.profileId, FALSE);
      if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res)
                                          : DWCi_HandleGPError_800E27AC(res)) {
        return FALSE;
      }
    }
    return TRUE;
  }

  DWCi_GetMatchCnt()->reqProfileId = 0;
  return DWCi_HandleSBError_800E2990(DWCi_SBUpdateAsync(DWCi_GetMatchCnt()->reqProfileId)) == 0;
}

// [79] DWCi_RequestSuspendMatchAsync_800E7798 (DWCi_RequestSuspendMatchAsync)
BOOL DWCi_RequestSuspendMatchAsync_800E7798(BOOL suspend) {
  if (DWCi_IsError() || s_stpMatchCnt == NULL ||
      DWCi_GetMatchCnt()->hostState == 0 ||
      (DWC_GetState() != 5 && DWC_GetState() != 6) ||
      DWCi_GetMatchCnt()->hostState == 0 ||
      (DWCi_GetMatchCnt()->state != 12 && DWCi_GetMatchCnt()->state != 1)) {
    return FALSE;
  }

  if (suspend != DWCi_GetMatchCnt()->serverAid) {
    DWCi_GetMatchCnt()->unk_02D = 0;
    DWCi_GetMatchCnt()->serverAid = suspend;
    DWCi_GetMatchCnt()->suspendTick = 0;
  }

  if (DWCi_GetHostState() == 2) {
    return DWCi_ProcessRequestMatch(DWCi_NodeInfoList_GetMyNodeInfo()->aid, suspend, FALSE);
  }

  if (DWCi_GetMatchCnt()->unk_02D != 0) {
    if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->suspendTick) <
        DWCi_GetMatchCnt()->unk_8B8) {
      return TRUE;
    }
  }

  if (OSTicksToMilliseconds(DWCi_GetTick() - DWCi_GetMatchCnt()->suspendTick) > 3000) {
    DWCNodeInfo* myNode = DWCi_NodeInfoList_GetMyNodeInfo();
    DWCNodeInfo* svNode = DWCi_NodeInfoList_GetNodeInfoForIndex(0);
    u32 data[4];
    s32 res;

    data[0] = DWCi_HToLE32(DWCi_GetMatchCnt()->myProfileId);
    data[1] = 0;
    data[2] = DWCi_HToLE32(suspend);
    data[3] = DWCi_HToLE32(myNode->aid);

    res = DWCi_SendMatchCommand_800DBD38(0x82, svNode->profileId, svNode->publicip,
                      svNode->publicport, data, 4);
    if ((DWCi_GetMatchCnt()->matchType == 0) ? DWCi_HandleSBError_800E2990(res) : DWCi_HandleGPError_800E27AC(res)) {
      return FALSE;
    }

    DWCi_GetMatchCnt()->suspendTick = DWCi_GetTick();
    DWCi_GetMatchCnt()->unk_8B8 = 3000;
  }

  return TRUE;
}

BOOL DWCi_IsServerChanging(void) {
  return (u32)(DWCi_GetMatchCnt()->state - 8) <= 2;
}

// [81] DWCi_GetMatchCntExt
DWCMatchControl* DWCi_GetMatchCntExt(void) {
  return s_stpMatchCnt;
}

// [82] DWCi_SetMatchStatus
void DWCi_SetMatchStatus(s32 state) {
  if (s_stpMatchCnt->state != state) {
    s32 oldState = DWCi_GetMatchState();
    OSTime prev = s_lastStateTime;
    s32 ms;
    s32 sec;

    s_lastStateTime = DWCi_GetTick();
    ms = (s32)OSTicksToMilliseconds(s_lastStateTime - prev);
    sec = ms / 1000;
    ms = (ms - sec + 50) / 100;
    DWC_Printf(DWC_REPORTFLAG_INFO,
               "status changed %s(%d.%d sec) -> %s\n",
               s_stateStr[oldState], sec,
               ms, s_stateStr[state]);
  }
  DWCi_GetMatchCnt()->state = state;
}

// [83] DWCi_IsServerChangeEnabled
BOOL DWCi_IsServerChangeEnabled(void) {
  return DWCi_GetMatchCnt()->unk_8A1 != 2;
}

// [84] DWCi_NodeInfoList_Clear
void DWCi_NodeInfoList_Clear(void) {
  memset(&DWCi_GetMatchCnt()->nodeList, 0, sizeof(DWCNodeInfoList));
}

// [85] DWCi_NodeInfoList_GetCount
s32 DWCi_NodeInfoList_GetCount(void) {
  return DWCi_GetMatchCnt()->nodeList.nodeCount;
}

// [86] DWCi_NodeInfoList_RemoveAid
BOOL DWCi_NodeInfoList_RemoveAid(u8 aid) {
  int i;

  if (DWCi_GetMatchCnt()->nodeList.nodeCount == 0) {
    return FALSE;
  }

  for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    if (DWCi_GetMatchCnt()->nodeList.nodeInfo[i].aid == aid) {
      break;
    }
  }
  if (i == DWCi_GetMatchCnt()->nodeList.nodeCount) {
    return FALSE;
  }

  for (; i < DWCi_GetMatchCnt()->nodeList.nodeCount - 1; i++) {
    DWCi_GetMatchCnt()->nodeList.nodeInfo[i] =
        DWCi_GetMatchCnt()->nodeList.nodeInfo[i + 1];
  }
  DWCi_GetMatchCnt()->nodeList.nodeCount--;
  return TRUE;
}

// [87] DWCi_NodeInfoList_RemoveProfileID
BOOL DWCi_NodeInfoList_RemoveProfileID(s32 profileId) {
  int i;

  if (DWCi_GetMatchCnt()->nodeList.nodeCount == 0) {
    return FALSE;
  }

  for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    if (DWCi_GetMatchCnt()->nodeList.nodeInfo[i].profileId == profileId) {
      break;
    }
  }
  if (i == DWCi_GetMatchCnt()->nodeList.nodeCount) {
    return FALSE;
  }

  for (; i < DWCi_GetMatchCnt()->nodeList.nodeCount - 1; i++) {
    DWCi_GetMatchCnt()->nodeList.nodeInfo[i] =
        DWCi_GetMatchCnt()->nodeList.nodeInfo[i + 1];
  }
  DWCi_GetMatchCnt()->nodeList.nodeCount--;
  return TRUE;
}

DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileId(s32 profileId);

// [88] DWCi_NodeInfoList_GetMyNodeInfo
DWCNodeInfo* DWCi_NodeInfoList_GetMyNodeInfo(void) {
  return DWCi_NodeInfoList_GetNodeInfoForProfileId(DWCi_GetMatchCnt()->myProfileId);
}

// [89] DWCi_NodeInfoList_GetServerNodeInfo
DWCNodeInfo* DWCi_NodeInfoList_GetServerNodeInfo(void) {
  if (DWCi_GetMatchCnt()->nodeList.nodeCount >= 1) {
    return &DWCi_GetMatchCnt()->nodeList.nodeInfo[0];
  }
  return NULL;
}

// [90] DWCi_NodeInfoList_GetNodeInfoForIndex
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForIndex(s32 idx) {
  if (idx < DWCi_GetMatchCnt()->nodeList.nodeCount) {
    return &DWCi_GetMatchCnt()->nodeList.nodeInfo[idx];
  }
  return NULL;
}

// [91] DWCi_NodeInfoList_GetNodeInfoForProfileId
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileId(s32 profileId) {
  int i;
  for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    if (DWCi_GetMatchCnt()->nodeList.nodeInfo[i].profileId == profileId) {
      return &DWCi_GetMatchCnt()->nodeList.nodeInfo[i];
    }
  }
  return NULL;
}

// [92] DWCi_NodeInfoList_GetNodeInfoForAid
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForAid(u8 aid) {
  int i;
  for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
    if (DWCi_GetMatchCnt()->nodeList.nodeInfo[i].aid == aid) {
      return &DWCi_GetMatchCnt()->nodeList.nodeInfo[i];
    }
  }
  return NULL;
}

// [93] DWCi_NodeInfoList_GetFreeAid
#pragma auto_inline off
u8 DWCi_NodeInfoList_GetFreeAid(void) {
  u8 aid;
  int i;

  if (DWCi_GetMatchCnt()->nodeList.nodeCount == 32) {
    return 0xFF;
  }

  for (aid = 0; aid < 32; aid++) {
    for (i = 0; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      if (DWCi_GetMatchCnt()->nodeList.nodeInfo[i].aid == aid) {
        break;
      }
    }
    if (i == DWCi_GetMatchCnt()->nodeList.nodeCount) {
      return aid;
    }
  }
  return 0xFF;
}
#pragma auto_inline reset

// [94] DWCi_GetNextMeshMakeTryTick
OSTime DWCi_GetNextMeshMakeTryTick(void) {
  DWCNodeInfo* myNode = DWCi_NodeInfoList_GetMyNodeInfo();
  OSTime baseTime = DWCi_GetTick();
  baseTime += DWC_MS_TO_TICKS(3000U);
  int connectedCount = 0;
  int myIndex = 0;
  int i;

  if (DWCi_GetMatchCnt()->nodeList.nodeCount > 2) {
    for (i = 1; i < DWCi_GetMatchCnt()->nodeList.nodeCount; i++) {
      DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
      if (myNode == node) {
        myIndex = i;
      } else {
        DWCi_GetGT2Connection(node->aid);
        if (DWCi_GetGT2Connection(node->aid) != NULL) {
          connectedCount++;
        }
      }
    }
  }

  baseTime += (u64)(OS_TIMER_CLOCK / 1000) * (s64)connectedCount * 3000;
  baseTime +=
      (u64)(OS_TIMER_CLOCK / 1000) *
      (s64)((DWCi_GetMatchCnt()->nodeList.nodeCount - 1 - myIndex) * 6000);
  return baseTime;
}

// [95] DWCi_StopMeshMaking
BOOL DWCi_StopMeshMaking(void) {
  DWC_Printf(DWC_REPORTFLAG_INFO, "mesh making stat(%d)\n",
             DWCi_GetMatchCnt()->meshMaking);
  if (!DWCi_GetMatchCnt()->meshMaking) {
    return FALSE;
  }

  DWCi_GetMatchCnt()->meshMaking = FALSE;
  DWCi_GetMatchCnt()->meshMakingState = DWCi_GetMatchCnt()->state;
  DWC_Printf(DWC_REPORTFLAG_INFO, "temp new node info validity(%d)\n",
             DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0);

  if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId != 0) {
    DWC_Printf(DWC_REPORTFLAG_INFO,
               "stop mesh create.(aid:%2d pid:%u)\n",
               DWCi_GetMatchCnt()->tempNewNodeInfo.aid,
               DWCi_GetMatchCnt()->tempNewNodeInfo.profileId);
    DWCi_GetMatchCnt()->stopMeshNodeInfo = DWCi_GetMatchCnt()->tempNewNodeInfo;
  } else {
    memset(&DWCi_GetMatchCnt()->stopMeshNodeInfo, 0, sizeof(DWCNodeInfo));
  }

  if (DWCi_GetMatchCnt()->nnInfo.cookie != 0) {
    NNCancel(DWCi_GetMatchCnt()->nnInfo.cookie);
    DWCi_GetMatchCnt()->nnInfo.cookie = 0;
    DWCi_GetMatchCnt()->nnRecvCount = 0;
    DWCi_GetMatchCnt()->nnLastCookie = 0;
    DWCi_GetMatchCnt()->nnFailedTime = 0;
  }

  if (DWCi_GetMatchCnt()->state == 3 || DWCi_GetMatchCnt()->state == 4 ||
      DWCi_GetMatchCnt()->state == 5 || DWCi_GetMatchCnt()->state == 13 ||
      DWCi_GetMatchCnt()->state == 14) {
    if (DWCi_GetMatchCnt()->reqProfileId != 0) {
      int err;
      if (DWCi_GetMatchCnt()->tempNewNodeInfo.profileId == 0) {
        err = 0;
      } else {
        err = DWCi_SendMatchCommand_800DBD38(5, DWCi_GetMatchCnt()->tempNewNodeInfo.profileId,
                          DWCi_GetMatchCnt()->tempNewNodeInfo.publicip,
                          DWCi_GetMatchCnt()->tempNewNodeInfo.publicport, NULL, 0);
        DWCi_GetMatchCnt()->reqProfileId = 0;
      }
      if (DWCi_GetMatchCnt()->matchType == 0 ? DWCi_HandleSBError_800E2990(err) : DWCi_HandleGPError_800E27AC(err)) {
        memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
        return TRUE;
      }
    }
    DWCi_GetMatchCnt()->qr2IsReserved = 0;
    DWCi_GetMatchCnt()->qr2Reservation = 0;
  }

  memset(&DWCi_GetMatchCnt()->tempNewNodeInfo, 0, sizeof(DWCNodeInfo));
  return TRUE;
}

const char* s_stateStr[21] = {
    "DWC_MATCH_STATE_INIT",
    "DWC_MATCH_STATE_CL_WAITING",
    "DWC_MATCH_STATE_CL_SEARCH_HOST",
    "DWC_MATCH_STATE_CL_WAIT_RESV",
    "DWC_MATCH_STATE_CL_NN",
    "DWC_MATCH_STATE_CL_GT2",
    "DWC_MATCH_STATE_CL_CANCEL_SYN",
    "DWC_MATCH_STATE_CL_SYN",
    "DWC_MATCH_STATE_CL_SVDOWN_1",
    "DWC_MATCH_STATE_CL_SVDOWN_2",
    "DWC_MATCH_STATE_CL_SVDOWN_3",
    "DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST",
    "DWC_MATCH_STATE_SV_WAITING",
    "DWC_MATCH_STATE_SV_OWN_NN",
    "DWC_MATCH_STATE_SV_OWN_GT2",
    "DWC_MATCH_STATE_SV_CANCEL_SYN",
    "DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT",
    "DWC_MATCH_STATE_SV_SYN",
    "DWC_MATCH_STATE_SV_SYN_WAIT",
    "DWC_MATCH_STATE_WAIT_CLOSE",
    "DWC_MATCH_STATE_SEARCH_OWN",
};
