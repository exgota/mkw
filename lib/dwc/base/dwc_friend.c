#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

typedef struct GPIConnection {
  u8 pad_000[0x23C];
  s32 lastStatus;
  u8 pad_240[0x178];
  char lastStatusString[256];
  char lastLocationString[256];
} GPIConnection;

typedef struct GPRecvBuddyRequestArg {
  s32 profile;
  u32 date;
  char reason[1025];
} GPRecvBuddyRequestArg;

typedef struct GPRecvBuddyStatusArg {
  s32 profile;
  u32 date;
  s32 index;
} GPRecvBuddyStatusArg;

typedef struct GPRecvBuddyMessageArg {
  s32 profile;
  u32 date;
  char* message;
} GPRecvBuddyMessageArg;

typedef struct GPGetInfoResponseArg {
  s32 result;
  s32 profile;
  char nick[31];
  char uniquenick[21];
  char email[51];
  char firstname[31];
  char lastname[31];
} GPGetInfoResponseArg;

typedef struct GPProfileSearchMatch {
  s32 profile;
  u8 rest[0xA8];
} GPProfileSearchMatch;

typedef struct GPProfileSearchResponseArg {
  s32 result;
  s32 numMatches;
  s32 more;
  GPProfileSearchMatch* matches;
} GPProfileSearchResponseArg;

typedef void (*GPCallback)(void** connection, void* arg, void* param);

typedef void (*DWCUpdateServersCallback)(int error, BOOL isChanged,
                                         void* param);
typedef void (*DWCFriendStatusCallback)(int index, u8 status,
                                        const char* statusString, void* param);
typedef void (*DWCDeleteFriendListCallback)(int deletedIndex, int srcIndex,
                                            void* param);
typedef void (*DWCBuddyFriendCallback)(int index, void* param);
typedef void (*DWCStorageLoginCallback)(int error, void* param);
typedef void (*DWCSaveToServerCallback)(BOOL success, BOOL isPublic,
                                        void* param);
typedef void (*DWCLoadFromServerCallback)(BOOL success, int index, char* data,
                                          int len, void* param);

typedef struct DWCFriendControl {
  s32 state;                                  // 0x00
  void** pGpObj;                              // 0x04
  u32 gpProcessCount;                         // 0x08
  u32 pad_0C;                                 // 0x0C
  OSTime lastGpProcess;                       // 0x10
  s32 friendListLen;                          // 0x18
  DWCAccFriendData* friendList;               // 0x1C
  u8 buddyUpdateIdx;                          // 0x20
  u8 friendListChanged;                       // 0x21
  u8 buddyUpdateState;                        // 0x22
  u8 svUpdateComplete;                        // 0x23
  u32 persLoginSession;                       // 0x24
  void* pad_28;                               // 0x28
  const u16* playerName;                      // 0x2C
  DWCUpdateServersCallback updateCallback;    // 0x30
  void* updateParam;                          // 0x34
  DWCFriendStatusCallback statusCallback;     // 0x38
  void* statusParam;                          // 0x3C
  DWCDeleteFriendListCallback deleteCallback; // 0x40
  void* deleteParam;                          // 0x44
  DWCBuddyFriendCallback buddyCallback;       // 0x48
  void* buddyParam;                           // 0x4C
  DWCStorageLoginCallback persLoginCallback;  // 0x50
  void* persLoginParam;                       // 0x54
  DWCSaveToServerCallback saveCallback;       // 0x58
  DWCLoadFromServerCallback loadCallback;     // 0x5C
} DWCFriendControl;

extern int DWC_Base64Encode(const char* src, const u32 srclen, char* dst,
                            const u32 dstlen);
extern int DWC_Base64Decode(const char* src, const u32 srclen, char* dst,
                            const u32 dstlen);

extern s32 DWC_GetCommonValueString(const char* key, char* value, const char* string,
                       char sep);
extern DWCAccUserData* DWCi_GetUserData(void);
extern BOOL DWCi_CheckLogin(void);

extern BOOL DWC_isBuddyFriendData(const DWCAccFriendData* frienddata);
extern s32 DWC_GetFriendDataType(const DWCAccFriendData* frienddata);
extern void DWCi_SetBuddyFriendData(DWCAccFriendData* frienddata);
extern s32 DWC_getGsProfileId(const DWCAccUserData* userdata,
                       const DWCAccFriendData* frienddata);
extern void DWC_SetGsProfileId(DWCAccFriendData* frienddata, s32 gs_profile_id);
extern void DWC_LoginIdToUserName(const DWCAccUserData* userdata,
                        const DWCAccFriendData* frienddata, char* username);

extern s32 gpProcess(void** connection);
extern s32 gpSetStatusA(void** connection, s32 status, const char* statusString,
                        const char* locationString);
extern s32 gpGetNumBuddies(void** connection, s32* num);
extern s32 gpGetBuddyStatus(void** connection, s32 index,
                            GPBuddyStatus* status);
extern s32 gpGetBuddyIndex(void** connection, s32 profile, s32* index);
extern s32 gpIsBuddy(void** connection, s32 profile);
extern s32 gpSendBuddyRequestA(void** connection, s32 profile,
                               const char* reason);
extern s32 gpAuthBuddyRequest(void** connection, s32 profile);
extern s32 gpDenyBuddyRequest(void** connection, s32 profile);
extern s32 gpDeleteBuddy(void** connection, s32 profile);
extern s32 gpGetInfo(void** connection, s32 profile, s32 checkCache,
                     s32 blocking, GPCallback callback, void* param);
extern s32 gpProfileSearchA(void** connection, const char* nick,
                            const char* uniquenick, const char* email,
                            const char* firstname, const char* lastname,
                            s32 icquin, s32 blocking, GPCallback callback,
                            void* param);

extern s32 IsStatsConnected(void);
extern s32 PersistThink(void);
extern void CloseStatsConnection(void);

static BOOL stClosingStats;
static BOOL stNeedCloseStats;
static BOOL stInPersistThink;
static BOOL stPersLoginFlag;
static DWCFriendControl* stpFriendCnt;

s32 DWCi_GetProfileIDFromList(s32 index);
s32 DWCi_GetFriendListIndex(s32 profileID);
s32 DWCi_SetGPStatus(s32 status, const char* statusString,
                const char* locationString);
void DWCi_UpdateFriendReq(DWCAccFriendData* friendList, s32 friendListLen);
BOOL DWCi_RefreshFriendListForth(DWCAccFriendData* friendList, s32 index, s32 profileID);
s32 DWCi_RefreshFriendListAll(DWCAccFriendData* friendList, s32 friendListLen, s32 profileID);
BOOL DWCi_GetBuddyFriendStatus(const DWCAccFriendData* friendData, GPBuddyStatus* status);
s32 DWCi_HandleGPError_800CF4E0(s32 result);
void DWCi_StopFriendProcess(int error, int errorCode);
void DWCi_GPProfileSearchCallback(void** connection, GPProfileSearchResponseArg* arg,
                 void* param);
void DWCi_GPGetInfoCallback_RecvBuddyRequest(void** connection, GPGetInfoResponseArg* arg, void* param);
void DWCi_GPGetInfoCallback_RecvAuthMessage(void** connection, GPGetInfoResponseArg* arg, void* param);

static void DWCi_DeleteFriendFromList(DWCAccFriendData* friendList,
                                      s32 deleteIndex, s32 otherIndex) {
  if (stpFriendCnt != NULL) {
    memset(&friendList[deleteIndex], 0, sizeof(DWCAccFriendData));
    if (stpFriendCnt->deleteCallback != NULL) {
      stpFriendCnt->deleteCallback(deleteIndex, otherIndex,
                                   stpFriendCnt->deleteParam);
    }
  }
}

static void DWCi_SendBuddyRequest(s32 profileID) {
  DWCi_HandleGPError_800CF4E0(gpSendBuddyRequestA(stpFriendCnt->pGpObj, profileID, ""));
  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Send buddy request to %u\n", profileID);
}

u8 DWC_GetFriendStatusSC(const DWCAccFriendData* friendData, u8* maxEntry, u8* numEntry,
               char* statusString) {
  GPBuddyStatus status;
  char valueStr[4];

  if (DWCi_GetBuddyFriendStatus(friendData, &status)) {
    if (status.status == 5) {
      if (maxEntry != NULL) {
        if (DWC_GetCommonValueString("SCM", valueStr, status.statusString, '/') > 0) {
          *maxEntry = (u8)strtoul(valueStr, NULL, 10);
        } else {
          *maxEntry = 0;
        }
      }
      if (numEntry != NULL) {
        if (DWC_GetCommonValueString("SCN", valueStr, status.statusString, '/') > 0) {
          *numEntry = (u8)strtoul(valueStr, NULL, 10);
        } else {
          *numEntry = 0;
        }
      }
    } else {
      if (maxEntry != NULL) {
        *maxEntry = 0;
      }
      if (numEntry != NULL) {
        *numEntry = 0;
      }
    }

    if (statusString != NULL) {
      strcpy(statusString, status.locationString);
    }

    return (u8)status.status;
  } else {
    if (maxEntry != NULL) {
      *maxEntry = 0;
    }
    if (numEntry != NULL) {
      *numEntry = 0;
    }
    return 0;
  }
}

static u8 DWC_GetFriendStatusDataSC(const DWCAccFriendData* friendData,
                                    u8* maxEntry, u8* numEntry,
                                    char* statusData, int* size) {
  char statusString[256];
  u8 ret;

  ret = DWC_GetFriendStatusSC(friendData, maxEntry, numEntry, statusString);
  if (ret == 0) {
    *size = -1;
    return ret;
  }

  *size = DWC_Base64Decode(statusString, strlen(statusString), NULL, 0);
  if (statusData != NULL) {
    if (*size == -1) {
      return ret;
    }
    DWC_Base64Decode(statusString, strlen(statusString), statusData,
                     (u32)*size);
  }

  return ret;
}

u8 DWC_getFriendStatusData(const DWCAccFriendData* friendData, char* statusData,
               int* size) {
  return DWC_GetFriendStatusDataSC(friendData, NULL, NULL, statusData, size);
}

BOOL DWC_setOwnStatusData(const char* statusData, u32 size) {
  char statusString[256];
  int len;

  if (!stpFriendCnt || !DWCi_CheckLogin()) {
    return FALSE;
  }

  len = DWC_Base64Encode(statusData, size, statusString, 0xFF);
  if (len == -1) {
    return FALSE;
  }

  statusString[len] = '\0';
  return DWCi_SetGPStatus(-1, NULL, statusString) == 0;
}

BOOL DWC_canChangeFriendList(void) {
  if (stpFriendCnt != NULL && (stpFriendCnt->buddyUpdateState == 1 ||
                               stpFriendCnt->buddyUpdateState == 2)) {
    return FALSE;
  }
  return TRUE;
}

void DWC_deleteBuddyFriendData(DWCAccFriendData* friendData) {
  s32 profileID;

  if (stpFriendCnt != NULL && DWCi_CheckLogin() && DWCi_GetUserData() != NULL &&
      (profileID = DWC_getGsProfileId(DWCi_GetUserData(), friendData)) != 0 &&
      profileID != -1 && gpIsBuddy(stpFriendCnt->pGpObj, profileID)) {
    gpDeleteBuddy(stpFriendCnt->pGpObj, profileID);
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "DWC_DeleteBuddyFriendData : Deleted buddy.\n");
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG,
               "DWC_DeleteBuddyFriendData : Only clear data.\n");
  }

  memset(friendData, 0, sizeof(DWCAccFriendData));
}

BOOL DWC_SetBuddyFriendCallback(DWCBuddyFriendCallback callback, void* param) {
  if (stpFriendCnt == NULL) {
    return FALSE;
  }
  stpFriendCnt->buddyCallback = callback;
  stpFriendCnt->buddyParam = param;
  return TRUE;
}

void DWCi_FriendInit(DWCFriendControl* friendcnt, void** pGpObj,
                     const u16* playerName, DWCAccFriendData* friendList,
                     s32 friendListLen) {
  stpFriendCnt = friendcnt;

  stpFriendCnt->state = 0;
  stpFriendCnt->pGpObj = pGpObj;
  stpFriendCnt->gpProcessCount = 0;
  stpFriendCnt->lastGpProcess = 0;
  stpFriendCnt->friendListLen = friendListLen;
  stpFriendCnt->friendList = friendList;
  stpFriendCnt->buddyUpdateIdx = 0;
  stpFriendCnt->friendListChanged = 0;
  stpFriendCnt->buddyUpdateState = 0;
  stpFriendCnt->svUpdateComplete = 0;
  stpFriendCnt->persLoginSession = 0;
  stpFriendCnt->pad_28 = NULL;
  stpFriendCnt->playerName = playerName;

  stpFriendCnt->updateCallback = NULL;
  stpFriendCnt->updateParam = NULL;
  stpFriendCnt->statusCallback = NULL;
  stpFriendCnt->statusParam = NULL;
  stpFriendCnt->deleteCallback = NULL;
  stpFriendCnt->deleteParam = NULL;
  stpFriendCnt->buddyCallback = NULL;
  stpFriendCnt->buddyParam = NULL;
  stpFriendCnt->persLoginCallback = NULL;
  stpFriendCnt->persLoginParam = NULL;
  stpFriendCnt->saveCallback = NULL;
  stpFriendCnt->loadCallback = NULL;
}

static s32 DWCi_GPProcess(void) {
  s32 result = 0;
  OSTime now = OSGetTime();
  if (OSTicksToMilliseconds(now - stpFriendCnt->lastGpProcess) >= 300) {
    OSTime after;
    stpFriendCnt->gpProcessCount++;
    result = gpProcess(stpFriendCnt->pGpObj);
    after = OSGetTime();
    stpFriendCnt->lastGpProcess = after;
  }
  return result;
}

void DWCi_FriendProcess(void) {
  if (!stpFriendCnt || DWCi_IsError()) {
    return;
  }

  if (stpFriendCnt->friendList == NULL) {
    if (stpFriendCnt->pGpObj && *stpFriendCnt->pGpObj) {
      DWCi_GPProcess();
    }
    return;
  }

  if (stpFriendCnt->persLoginSession || IsStatsConnected()) {
    stInPersistThink = TRUE;
    stNeedCloseStats = FALSE;
    if (!PersistThink()) {
      stInPersistThink = FALSE;
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "Connection to the stats server was lost\n");
    }
    stInPersistThink = FALSE;
    if (stNeedCloseStats == TRUE) {
      stNeedCloseStats = FALSE;
      CloseStatsConnection();
    }
  }

  if (stpFriendCnt->pGpObj && *stpFriendCnt->pGpObj) {
    s32 result = DWCi_GPProcess();

    if (result != 0) {
      return;
    }
    if (stpFriendCnt->state == 0) {
      return;
    }

    if (stpFriendCnt->friendList != NULL &&
        stpFriendCnt->buddyUpdateState != 3 &&
        stpFriendCnt->gpProcessCount > 7) {
      if (stpFriendCnt->buddyUpdateState <= 1) {
        DWCi_UpdateFriendReq(stpFriendCnt->friendList, stpFriendCnt->friendListLen);
      }

      if (stpFriendCnt->buddyUpdateIdx >= stpFriendCnt->friendListLen) {
        stpFriendCnt->buddyUpdateState = 3;
        stpFriendCnt->svUpdateComplete++;
      }
    }
  }

  if (stpFriendCnt->svUpdateComplete >= 2) {
    stpFriendCnt->svUpdateComplete = 0;
    stpFriendCnt->updateCallback(0, stpFriendCnt->friendListChanged,
                                 stpFriendCnt->updateParam);
    stpFriendCnt->state = 2;
  }
}

void DWCi_UpdateServersAsync(const char* authToken, const char* partnerChallenge,
                 DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam,
                 DWCDeleteFriendListCallback deleteCallback,
                 void* deleteParam) {
  (void)authToken;
  (void)partnerChallenge;

  stpFriendCnt->updateCallback = updateCallback;
  stpFriendCnt->updateParam = updateParam;
  stpFriendCnt->statusCallback = statusCallback;
  stpFriendCnt->statusParam = statusParam;
  stpFriendCnt->deleteCallback = deleteCallback;
  stpFriendCnt->deleteParam = deleteParam;

  stpFriendCnt->friendListChanged = 0;
  stpFriendCnt->buddyUpdateState = 0;
  stpFriendCnt->svUpdateComplete = 0;
  stpFriendCnt->buddyUpdateIdx = 0;
  stpFriendCnt->state = 1;

  if (stpFriendCnt->friendList == NULL) {
    stpFriendCnt->svUpdateComplete++;
  }
  stpFriendCnt->svUpdateComplete++;
}

void DWCi_StopFriendProcess(int error, int errorCode) {
  if (!stpFriendCnt || error == 0) {
    return;
  }

  DWCi_SetError(error, errorCode);

  if (stpFriendCnt->state != 0 && stpFriendCnt->state != 2) {
    stpFriendCnt->updateCallback(error, stpFriendCnt->friendListChanged,
                                 stpFriendCnt->updateParam);
  }

  if (stpFriendCnt != NULL) {
    stpFriendCnt->state = 0;
    stpFriendCnt->buddyUpdateState = 0;
    stpFriendCnt->svUpdateComplete = 0;
  }
}

void DWCi_GPRecvBuddyRequestCallback(void** connection, GPRecvBuddyRequestArg* arg) {
  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Received buddy request from %u\n",
             arg->profile);

  if (stpFriendCnt->friendList == NULL) {
    return;
  }

  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Begin to search gpInfo.\n");
  gpGetInfo(connection, arg->profile, 0, 0, (GPCallback)DWCi_GPGetInfoCallback_RecvBuddyRequest, NULL);
}

BOOL DWCi_GPRecvBuddyAuthCallback(void** connection, GPRecvBuddyMessageArg* arg) {
  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
             "Received buddy authenticated message from %u.\n", arg->profile);
  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Begin to search gpInfo.\n");
  gpGetInfo(connection, arg->profile, 0, 0, (GPCallback)DWCi_GPGetInfoCallback_RecvAuthMessage, NULL);
  return TRUE;
}

void DWCi_GPRecvBuddyStatusCallback(void** connection, GPRecvBuddyStatusArg* arg) {
  GPBuddyStatus status;
  s32 index;

  DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "RECV update friend status. p:%d\n",
             arg->profile);

  if (stpFriendCnt->statusCallback != NULL) {
    index = DWCi_GetFriendListIndex(arg->profile);
    if (index != -1) {
      gpGetBuddyStatus(connection, arg->index, &status);
      stpFriendCnt->statusCallback(index, (u8)status.status,
                                   status.locationString,
                                   stpFriendCnt->statusParam);
    }
  }
}

s32 DWCi_GetProfileIDFromList(s32 index) {
  s32 profileID;

  if (stpFriendCnt->friendList == NULL) {
    return 0;
  }

  if ((profileID = DWC_getGsProfileId(DWCi_GetUserData(),
                               &stpFriendCnt->friendList[index])) == 0 ||
      profileID == -1) {
    return 0;
  }

  return profileID;
}

s32 DWCi_GetFriendListIndex(s32 profileID) {
  s32 i;

  if (!stpFriendCnt || profileID == 0) {
    return -1;
  }

  for (i = 0; i < stpFriendCnt->friendListLen; i++) {
    if (DWCi_GetProfileIDFromList(i) == profileID) {
      return i;
    }
  }

  return -1;
}

void DWCi_InitGPProcessCount(void) {
  if (stpFriendCnt != NULL) {
    stpFriendCnt->gpProcessCount = 0;
    stpFriendCnt->lastGpProcess = OSGetTime();
  }
}

s32 DWCi_SetGPStatus(s32 status, const char* statusString,
                const char* locationString) {
  if (!stpFriendCnt || !DWCi_CheckLogin()) {
    return 0;
  }

  if (status == -1) {
    status = (*(GPIConnection**)stpFriendCnt->pGpObj)->lastStatus;
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Change GP status->status %d\n", status);
  }

  if (statusString == NULL) {
    statusString = (*(GPIConnection**)stpFriendCnt->pGpObj)->lastStatusString;
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Change GP status->statusString %s\n",
               statusString);
  }

  if (locationString == NULL) {
    locationString =
        (*(GPIConnection**)stpFriendCnt->pGpObj)->lastLocationString;
  } else {
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Change GP status->locationString %s\n",
               locationString);
  }

  return gpSetStatusA(stpFriendCnt->pGpObj, status, statusString,
                      locationString);
}

void DWCi_ShutdownFriend(void) {
  stpFriendCnt = NULL;
}

void DWCi_UpdateFriendReq(DWCAccFriendData* friendList, s32 friendListLen) {
  s32 numBuddies;
  s32 buddyIdx;
  char username[21];
  GPBuddyStatus status;
  s32 profileID;
  s32 i;

  if (stpFriendCnt->buddyUpdateState == 0) {
    DWCi_HandleGPError_800CF4E0(gpGetNumBuddies(stpFriendCnt->pGpObj, &numBuddies));
    DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "gpGetNumBuddies -> %d\n", numBuddies);

    for (buddyIdx = 0; buddyIdx < numBuddies; buddyIdx++) {
      DWCi_HandleGPError_800CF4E0(gpGetBuddyStatus(stpFriendCnt->pGpObj, buddyIdx, &status));
      for (i = 0; i < friendListLen; i++) {
        if (DWCi_GetProfileIDFromList(i) == status.profile) {
          if (!DWC_isBuddyFriendData(&friendList[i])) {
            DWC_SetGsProfileId(&friendList[i], status.profile);
            DWCi_SetBuddyFriendData(&friendList[i]);
            stpFriendCnt->friendListChanged = 1;
          }
          break;
        }
      }

      if (i == friendListLen) {
        DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Deleted buddy %u\n",
                   status.profile);
        DWCi_HandleGPError_800CF4E0(gpDeleteBuddy(stpFriendCnt->pGpObj, status.profile));
        numBuddies--;
        buddyIdx--;
      }
    }

    stpFriendCnt->buddyUpdateState = 1;
  }

  for (; stpFriendCnt->buddyUpdateIdx < friendListLen;
       stpFriendCnt->buddyUpdateIdx++) {
    profileID = DWCi_GetProfileIDFromList(stpFriendCnt->buddyUpdateIdx);
    if (profileID != 0) {
      if (DWCi_RefreshFriendListForth(friendList, stpFriendCnt->buddyUpdateIdx, profileID)) {
        continue;
      }

      DWCi_HandleGPError_800CF4E0(gpGetBuddyIndex(stpFriendCnt->pGpObj, profileID, &buddyIdx));
      if (buddyIdx == -1) {
        DWCi_SendBuddyRequest(profileID);
      }
    } else if (DWC_getGsProfileId(DWCi_GetUserData(),
                           &friendList[stpFriendCnt->buddyUpdateIdx]) == -1) {
      DWC_LoginIdToUserName(DWCi_GetUserData(), &friendList[stpFriendCnt->buddyUpdateIdx],
                  username);
      gpProfileSearchA(stpFriendCnt->pGpObj, NULL, NULL, NULL, NULL, username,
                       0, 0, (GPCallback)DWCi_GPProfileSearchCallback,
                       (void*)(u32)stpFriendCnt->buddyUpdateIdx);
      DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Called gpProfileSearch().\n");
      stpFriendCnt->buddyUpdateState = 2;
      break;
    }
  }
}

BOOL DWCi_RefreshFriendListForth(DWCAccFriendData* friendList, s32 index, s32 profileID) {
  s32 i;
  s32 otherProfileID;

  for (i = 0; i < index; i++) {
    otherProfileID = DWCi_GetProfileIDFromList(i);
    if (otherProfileID != 0 && otherProfileID == profileID) {
      DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                 "Found same friend in the list [%d] & [%d], %d\n", i, index,
                 DWC_GetFriendDataType(&friendList[i]));
      if (DWC_isBuddyFriendData(&friendList[index]) && !DWC_isBuddyFriendData(&friendList[i])) {
        DWCi_DeleteFriendFromList(friendList, i, index);
      } else {
        DWCi_DeleteFriendFromList(friendList, index, i);
      }
      stpFriendCnt->friendListChanged = 1;
      return TRUE;
    }
  }

  return FALSE;
}

s32 DWCi_RefreshFriendListAll(DWCAccFriendData* friendList, s32 friendListLen,
                s32 profileID) {
  s32 retIdx = -1;
  s32 i, j;
  s32 pidI;

  for (i = 0; i < friendListLen; i++) {
    pidI = DWCi_GetProfileIDFromList(i);
    if (pidI == 0) {
      continue;
    }

    if (pidI == profileID) {
      retIdx = i;
    }

    for (j = i + 1; j < friendListLen; j++) {
      if (pidI == DWCi_GetProfileIDFromList(j)) {
        if (DWC_GetFriendDataType(&friendList[i]) == 2 &&
            DWC_GetFriendDataType(&friendList[j]) == 3) {
          DWC_SetGsProfileId(&friendList[i], pidI);
        }
        if (DWC_isBuddyFriendData(&friendList[j])) {
          DWCi_SetBuddyFriendData(&friendList[i]);
        }
        DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                   "Found same friend in the list [%d] & [%d], %d\n", i, j,
                   DWC_GetFriendDataType(&friendList[i]));
        DWCi_DeleteFriendFromList(friendList, j, i);
        stpFriendCnt->friendListChanged = 1;
      }
    }
  }

  return retIdx;
}

#pragma dont_inline on
BOOL DWCi_GetBuddyFriendStatus(const DWCAccFriendData* friendData, GPBuddyStatus* status) {
  s32 buddyIndex = 0;
  s32 profileID;

  if (!stpFriendCnt || !DWCi_CheckLogin()) {
    return FALSE;
  }

  profileID = DWC_getGsProfileId(DWCi_GetUserData(), friendData);
  if (profileID > 0) {
    if (gpGetBuddyIndex(stpFriendCnt->pGpObj, profileID, &buddyIndex)) {
      return FALSE;
    }
  }

  if (profileID <= 0 || buddyIndex == -1) {
    return FALSE;
  }

  return (u8)(gpGetBuddyStatus(stpFriendCnt->pGpObj, buddyIndex, status) == 0);
}
#pragma dont_inline reset

s32 DWCi_HandleGPError_800CF4E0(s32 result) {
  int dwcError;
  int errorCode;

  if (result == 0) {
    return 0;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Friend, GP error %d\n", result);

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

  DWCi_StopFriendProcess(dwcError, -71000 + errorCode);
  return result;
}

s32 DWCi_HandlePersError(s32 error) {
  int dwcError;
  int errorCode;

  if (error == 0) {
    return 0;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Friend, persistent error %d\n", error);

  switch (error) {
  case 1:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -50;
    break;
  case 2:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -30;
    break;
  case 3:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -20;
    break;
  case 5:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -40;
    break;
  case 7:
    dwcError = DWC_ERROR_TYPE_6;
    errorCode = -70;
    break;
  default:
    break;
  }

  if (stPersLoginFlag == TRUE && stpFriendCnt != NULL && dwcError != 0) {
    DWCi_SetError(dwcError, -92000 + errorCode);

    if (stInPersistThink == TRUE) {
      stNeedCloseStats = TRUE;
    } else if (!stClosingStats) {
      stClosingStats = TRUE;
      CloseStatsConnection();
      stClosingStats = FALSE;
    }

    stPersLoginFlag = FALSE;
    if (stpFriendCnt != NULL) {
      stpFriendCnt->persLoginSession = 0;
    }

    if (stpFriendCnt->persLoginCallback != NULL) {
      stpFriendCnt->persLoginCallback(dwcError, stpFriendCnt->persLoginParam);
    }
  }

  return error;
}

void DWCi_GPProfileSearchCallback(void** connection, GPProfileSearchResponseArg* arg,
                 void* param) {
  s32 idx = (s32)param;
  s32 buddyIdx;
  GPBuddyStatus status;
  s32 i;

  DWC_Printf(DWC_REPORTFLAG_DEBUG, "ProfileSearch: num:%d m:%x\n",
             arg->numMatches, arg->more);

  if (arg->result == 0 && arg->numMatches != 0 &&
      DWC_GetFriendDataType(&stpFriendCnt->friendList[idx]) != 0) {
    if (arg->numMatches > 1) {
      DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Happned to find %d profiles.\n",
                 arg->numMatches);
    }

    if (stpFriendCnt->state != 1) {
      return;
    }

    for (i = 0; i < arg->numMatches; i++) {
      if (DWCi_RefreshFriendListForth(stpFriendCnt->friendList, idx,
                      arg->matches[i].profile)) {
        stpFriendCnt->buddyUpdateIdx++;
        stpFriendCnt->buddyUpdateState = 1;
        arg->more = 0x601;
        return;
      }
    }

    for (i = 0; i < arg->numMatches; i++) {
      DWCi_HandleGPError_800CF4E0(
          gpGetBuddyIndex(connection, arg->matches[i].profile, &buddyIdx));
      if (buddyIdx == -1) {
        DWCi_SendBuddyRequest(arg->matches[i].profile);
      } else {
        DWC_SetGsProfileId(&stpFriendCnt->friendList[idx], arg->matches[0].profile);
        DWCi_SetBuddyFriendData(&stpFriendCnt->friendList[idx]);

        if (stpFriendCnt->buddyCallback != NULL && stpFriendCnt->state != 1) {
          stpFriendCnt->buddyCallback(idx, stpFriendCnt->buddyParam);
        }

        if (stpFriendCnt->statusCallback != NULL) {
          u8 st = DWC_GetFriendStatusSC(&stpFriendCnt->friendList[idx], NULL, NULL,
                              status.locationString);
          stpFriendCnt->statusCallback(idx, st, status.locationString,
                                       stpFriendCnt->statusParam);
        }

        stpFriendCnt->buddyUpdateIdx++;
        stpFriendCnt->buddyUpdateState = 1;
        arg->more = 0x601;
        stpFriendCnt->friendListChanged = 1;
        return;
      }
    }

    if (arg->more != 0x600) {
      stpFriendCnt->buddyUpdateIdx++;
      stpFriendCnt->buddyUpdateState = 1;
    } else {
      DWC_Printf(DWC_REPORTFLAG_DEBUG, "more profiles will come...\n");
    }
  } else if (arg->result != 0) {
    if (DWCi_HandleGPError_800CF4E0(arg->result)) {
      return;
    }
  } else if (stpFriendCnt->state == 1 ||
             DWC_GetFriendDataType(&stpFriendCnt->friendList[idx]) == 0) {
    stpFriendCnt->buddyUpdateIdx++;
    stpFriendCnt->buddyUpdateState = 1;
  }
}

void DWCi_GPGetInfoCallback_RecvBuddyRequest(void** connection, GPGetInfoResponseArg* arg, void* param) {
  char gamecodeStr[5];
  char username[21];
  s32 i;
  BOOL isAuthed = FALSE;
  (void)param;

  if (arg->result != 0) {
    DWC_Printf(DWC_REPORTFLAG_LOGIN, " ERROR: GetInfo Req. why??? : %d\n",
               arg->result);
    return;
  }

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "GetInfo Req: profileID %u, lastname '%s'.\n", arg->profile,
             arg->lastname);

  for (i = 0; i < stpFriendCnt->friendListLen; i++) {
    if (DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 1) {
      DWC_LoginIdToUserName(DWCi_GetUserData(), &stpFriendCnt->friendList[i], username);
      if (strcmp(username, arg->lastname) == 0) {
        gpAuthBuddyRequest(connection, arg->profile);
        DWC_SetGsProfileId(&stpFriendCnt->friendList[i], arg->profile);
        isAuthed = TRUE;
        DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                   "Auth buddy request from %u, friend[%d]mp.\n", arg->profile,
                   i);
      }
    } else if (DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 3 ||
               DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 2) {
      u32 gc = DWCi_GetUserData()->gamecode;
      snprintf(gamecodeStr, sizeof(gamecodeStr), "%c%c%c%c", (gc >> 24) & 0xFF,
               (gc >> 16) & 0xFF, (gc >> 8) & 0xFF, gc & 0xFF);
      if (arg->profile ==
              DWC_getGsProfileId(DWCi_GetUserData(), &stpFriendCnt->friendList[i]) &&
          memcmp(gamecodeStr, &arg->lastname[9], 4) == 0) {
        gpAuthBuddyRequest(connection, arg->profile);
        isAuthed = TRUE;
        DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                   "Auth buddy request from %u, friend[%d]gs.\n", arg->profile,
                   i);
      }
    }
  }

  if (isAuthed) {
    DWCi_SendBuddyRequest(arg->profile);
  } else {
    gpDenyBuddyRequest(connection, arg->profile);
    DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Denied buddy request from %u.\n",
               arg->profile);
  }
}

void DWCi_GPGetInfoCallback_RecvAuthMessage(void** connection, GPGetInfoResponseArg* arg, void* param) {
  char username[21];
  GPBuddyStatus status;
  s32 i;
  BOOL isEstablished = FALSE;
  BOOL isAlready = FALSE;
  (void)connection;
  (void)param;

  if (arg->result != 0) {
    DWC_Printf(DWC_REPORTFLAG_LOGIN, " ERROR: GetInfo Auth. why??? : %d\n",
               arg->result);
    return;
  }

  DWC_Printf(DWC_REPORTFLAG_DEBUG,
             "GetInfo Auth: profileID %u, lastname '%s'.\n", arg->profile,
             arg->lastname);

  for (i = 0; i < stpFriendCnt->friendListLen; i++) {
    if (DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 1) {
      DWC_LoginIdToUserName(DWCi_GetUserData(), &stpFriendCnt->friendList[i], username);
      if (strcmp(username, arg->lastname) == 0) {
        DWC_SetGsProfileId(&stpFriendCnt->friendList[i], arg->profile);
        DWCi_SetBuddyFriendData(&stpFriendCnt->friendList[i]);
        isEstablished = TRUE;
        DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                   "Established buddy with %u, friend[%d]mp.\n", arg->profile,
                   i);
      }
    } else if (DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 3 ||
               DWC_GetFriendDataType(&stpFriendCnt->friendList[i]) == 2) {
      if (arg->profile ==
          DWC_getGsProfileId(DWCi_GetUserData(), &stpFriendCnt->friendList[i])) {
        if (DWC_isBuddyFriendData(&stpFriendCnt->friendList[i]) == TRUE) {
          DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                     "This profile is already my friend[%d].\n", i);
          isAlready = TRUE;
        } else {
          DWC_SetGsProfileId(&stpFriendCnt->friendList[i], arg->profile);
          DWCi_SetBuddyFriendData(&stpFriendCnt->friendList[i]);
          isEstablished = TRUE;
          DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                     "Established buddy with %u, friend[%d]gs.\n",
                     arg->profile, i);
        }
      }
    }
  }

  if (isEstablished) {
    s32 idx = DWCi_RefreshFriendListAll(stpFriendCnt->friendList, stpFriendCnt->friendListLen,
                          arg->profile);
    if (!isAlready) {
      if (stpFriendCnt->buddyCallback != NULL && stpFriendCnt->state != 1) {
        stpFriendCnt->buddyCallback(idx, stpFriendCnt->buddyParam);
      }
      if (stpFriendCnt->statusCallback != NULL) {
        u8 st = DWC_GetFriendStatusSC(&stpFriendCnt->friendList[idx], NULL, NULL,
                            status.locationString);
        stpFriendCnt->statusCallback(idx, st, status.locationString,
                                     stpFriendCnt->statusParam);
      }
    }
    stpFriendCnt->friendListChanged = 1;
  } else if (!isAlready) {
    DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Not Established buddy with %u.\n",
               arg->profile);
  }
}

void DWCi_BeginCloseStatsConnection(void) {
  stClosingStats = TRUE;
}

void DWCi_EndCloseStatsConnection(void) {
  stClosingStats = FALSE;
}

void DWCi_PersAuthCallback(s32 localid, s32 profileid, s32 authenticated,
                           char* errmsg, void* instance) {
  (void)localid;
  (void)profileid;
  (void)errmsg;
  (void)instance;
  if (!authenticated) {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "Stats server authentication failed.\n");
  } else {
    DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
               "Stats server authentication succeeded.\n");
  }
}

void DWCi_PersDataCallback(s32 localid, s32 profileid, s32 type, s32 index,
                           s32 success, s32 modified, char* data, s32 len,
                           void* instance) {
  (void)localid;
  (void)profileid;
  (void)type;
  (void)index;
  (void)modified;
  (void)len;
  (void)instance;
  if (success) {
    if (len == 0) {
      DWC_Printf(DWC_REPORTFLAG_WARNING,
                 "Persitent, Specified key is not exist.\n");
    } else {
      DWC_Printf(DWC_REPORTFLAG_UPDATE_SV,
                 "Loaded data from persistent server. -> %s\n", data);
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "Failed to load persistent data.\n");
  }
}

void DWCi_PersDataSaveCallback(s32 localid, s32 profileid, s32 type, s32 index,
                               s32 success, s32 modified, void* instance) {
  (void)localid;
  (void)profileid;
  (void)type;
  (void)index;
  (void)modified;
  (void)instance;
  if (success) {
    DWC_Printf(DWC_REPORTFLAG_UPDATE_SV, "Saved data to persistent server.\n");
  } else {
    DWC_Printf(DWC_REPORTFLAG_ERROR, "Failed to save persistent data.\n");
  }
}
