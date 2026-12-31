#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <stdio.h>
#include <string.h>

typedef struct DWCAccLoginId {
  u32 id_data;
  u32 userid_lo32;
  u32 playerid;
} DWCAccLoginId;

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

typedef void (*DWCLoginCallback)(int error, int profileID, void* param);

typedef struct DWCLoginControl {
  void** pGpObj;               // 0x000
  s32 state;                   // 0x004
  s32 productID;               // 0x008
  u32 gamecode;                // 0x00C
  const u16* playerName;       // 0x010
  DWCLoginCallback callback;   // 0x014
  void* param;                 // 0x018
  DWCAccUserData* userdata;    // 0x01C
  void* bmwork;                // 0x020
  void* http;                  // 0x024
  OSTime startTick;            // 0x028
  u32 connectFlag;             // 0x030
  u32 pad_34;                  // 0x034
  OSTime connectTick;          // 0x038
  DWCAccLoginId tempLoginId;   // 0x040
  char authToken[256];         // 0x04C
  char partnerChallenge[256];  // 0x14C
  char username[28];           // 0x24C
} DWCLoginControl;             // size 0x268

typedef struct GPConnectResponseArg {
  s32 result;
  s32 profile;
  char uniquenick[21];
} GPConnectResponseArg;

typedef struct GPGetInfoResponseArg {
  s32 result;
  s32 profile;
  char nick[31];
  char uniquenick[21];
  char email[51];
  char firstname[31];
  char lastname[31];
} GPGetInfoResponseArg;

typedef void (*GPCallback)(void** connection, void* arg, void* param);

extern s32 gpProcess(void** connection);
extern s32 gpConnectPreAuthenticatedA(void** connection, const char* authtoken,
                                      const char* partnerchallenge,
                                      s32 firewall, s32 blocking,
                                      GPCallback callback, void* param);
extern void gpDisconnect(void** connection);
extern s32 gpSetInfosA(void** connection, s32 info, const char* value);
extern s32 gpGetInfo(void** connection, s32 profile, s32 checkCache,
                     s32 blocking, GPCallback callback, void* param);
extern s32 gpGetLoginTicket(void** connection, char* loginTicket);

extern u64 DWCi_Acc_GetUserId(const DWCAccLoginId* loginid);
extern u32 DWCi_Acc_GetPlayerId(const DWCAccLoginId* loginid);
extern void DWCi_Acc_SetUserId(DWCAccLoginId* loginid, u64 userid);
extern void DWCi_Acc_SetPlayerId(DWCAccLoginId* loginid, u32 playerid);
extern void DWCi_Acc_LoginIdToUserName(const DWCAccLoginId* loginid, u32 gamecode,
                        char* username);
extern void DWCi_Acc_CreateTempLoginId(DWCAccLoginId* loginid);
extern BOOL DWCi_Acc_CheckConsoleUserId(const DWCAccLoginId* loginid);
extern BOOL DWCi_Acc_IsValidLoginId(const DWCAccLoginId* loginid);
extern BOOL DWCi_Acc_IsAuthentic(const DWCAccUserData* userdata);
extern void DWCi_Acc_SetLoginIdToUserData(DWCAccUserData* userdata, const DWCAccLoginId* loginid,
                        s32 gs_profile_id);

extern BOOL DWCi_Auth_StartAuthentication(const u16* ingamesn, const char* gsbrcd, u64 userId,
                        void* (*alloc)(DWCAllocType, u32),
                        void (*free)(DWCAllocType, void*, u32));
extern void DWCi_Auth_AbortAuthentication(void);
extern void DWCi_Auth_ProcessAuthentication(void);
extern BOOL DWCi_IsAuthFinished(void);
extern BOOL DWCi_IsAuthSucceeded(void);
extern s32 DWCi_Auth_GetErrorCode(void);
extern void DWCi_Auth_GetGameSpyToken(char* token, char* challenge);
extern u64 DWCi_Auth_GetConsoleUserId(void);

extern u64 DWCi_Np_GetConsoleid(void);
extern const char* DWCi_Np_GetConsoleName(void);
extern const char* DWCi_Np_GetAppGameName(void);

extern s32 DWCi_GPSetServerStatus(BOOL force);
extern BOOL DWCi_GT2Startup(void);
extern BOOL DWCi_QR2Startup_800D4E58(s32 profileID);

static DWCLoginControl* stpLoginCnt;

BOOL DWCi_RemoteLogin(void);
void DWCi_RemoteLoginProcess(void);
void DWCi_StopLogin(int error, int errorCode);
s32 DWCi_HandleGPError_800D0348(s32 result);
void DWCi_GPConnectCallback(void** connection, GPConnectResponseArg* arg, void* param);
void DWCi_GPGetInfoCallback(void** connection, GPGetInfoResponseArg* arg, void* param);
BOOL DWCi_CheckLogin(void);

static s32 DWCi_GPConnectPreAuthenticated(void) {
  OSTime tick;
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "Succeeded to remote authentication.\n");
  tick = OSGetTime();
  stpLoginCnt->connectTick = tick;
  stpLoginCnt->connectFlag = 1;
  return DWCi_HandleGPError_800D0348(gpConnectPreAuthenticatedA(
      stpLoginCnt->pGpObj, stpLoginCnt->authToken,
      stpLoginCnt->partnerChallenge, 1, 0, (GPCallback)DWCi_GPConnectCallback, NULL));
}

void DWCi_LoginInit(DWCLoginControl* logcnt, DWCAccUserData* userdata,
                 void** pGpObj, s32 productID, u32 gamecode,
                 const u16* playerName, DWCLoginCallback callback,
                 void* param) {
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "Login Init\n");

  stpLoginCnt = logcnt;
  memset(logcnt, 0, sizeof(DWCLoginControl));

  stpLoginCnt->pGpObj = pGpObj;
  stpLoginCnt->state = 0;
  stpLoginCnt->productID = productID;
  stpLoginCnt->gamecode = gamecode;
  stpLoginCnt->playerName = playerName;
  stpLoginCnt->callback = callback;
  stpLoginCnt->param = param;
  stpLoginCnt->userdata = userdata;

  DWC_Printf(DWC_REPORTFLAG_LOGIN,
             "******************************************\n");
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "  pseudo    UserID   : %016llx\n",
             DWCi_Acc_GetUserId(&userdata->pseudo));
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "  pseudo    PlayerID : %08x\n",
             DWCi_Acc_GetPlayerId(&userdata->pseudo));
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "  authentic UserID   : %016llx\n",
             DWCi_Acc_GetUserId(&userdata->authentic));
  DWC_Printf(DWC_REPORTFLAG_LOGIN, "  authentic PlayerID : %08x\n",
             DWCi_Acc_GetPlayerId(&userdata->authentic));
  DWC_Printf(DWC_REPORTFLAG_LOGIN,
             "******************************************\n");
}

BOOL DWCi_LoginAsync(void) {
  if (DWCi_RemoteLogin()) {
    stpLoginCnt->state = 1;
    stpLoginCnt->connectFlag = 0;
    return TRUE;
  }
  return FALSE;
}

void DWCi_LoginProcess(void) {
  if (!stpLoginCnt || DWCi_IsError()) {
    return;
  }

  switch (stpLoginCnt->state) {
  case 1:
    DWCi_RemoteLoginProcess();
    break;
  case 2:
  case 3:
  case 4:
    if (stpLoginCnt->pGpObj && *stpLoginCnt->pGpObj) {
      gpProcess(stpLoginCnt->pGpObj);
    }
    if (stpLoginCnt->connectFlag) {
      OSTime now = OSGetTime();
      if (OSTicksToMilliseconds(now - stpLoginCnt->connectTick) > 60000) {
        DWCi_StopLogin(DWC_ERROR_TYPE_6, -61070);
        stpLoginCnt->connectFlag = 0;
      }
    }
    break;
  case 0:
  case 5:
  default:
    DWC_Printf(DWC_REPORTFLAG_DEBUG, "Ignore invalid login state.\n");
    break;
  }
}

DWCAccUserData* DWCi_GetUserData(void) {
  if (stpLoginCnt != NULL) {
    return stpLoginCnt->userdata;
  }
  return NULL;
}

void DWCi_StopLogin(int error, int errorCode) {
  if (!stpLoginCnt || error == DWC_ERROR_NONE) {
    return;
  }
  DWCi_SetError(error, errorCode);
  if (stpLoginCnt->callback != NULL) {
    stpLoginCnt->callback(error, 0, stpLoginCnt->param);
  }
  if (stpLoginCnt != NULL) {
    stpLoginCnt->state = 0;
    stpLoginCnt->connectFlag = 0;
  }
}

void DWCi_ShutdownLogin(void) {
  if (!DWCi_IsAuthFinished()) {
    DWCi_Auth_AbortAuthentication();
  }
  stpLoginCnt = NULL;
}

s32 DWCi_HandleGPError_800D0348(s32 result) {
  int dwcError;
  int errorCode;

  if (result == 0) {
    return 0;
  }

  DWC_Printf(DWC_REPORTFLAG_ERROR, "Login, GP error %d\n", result);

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

  DWCi_StopLogin(dwcError, -61000 + errorCode);
  return result;
}

void DWCi_GPConnectCallback(void** connection, GPConnectResponseArg* arg, void* param) {
  char buf[31];
  (void)param;

  DWC_Printf(DWC_REPORTFLAG_LOGIN,
             "Finished connecting to GP server, result = %d\n", arg->result);

  stpLoginCnt->connectFlag = 0;

  snprintf(buf, sizeof(buf), "%s:%016llu@%s", DWCi_Np_GetConsoleName(), DWCi_Np_GetConsoleid(),
           DWCi_Np_GetAppGameName());
  if (DWCi_HandleGPError_800D0348(gpSetInfosA(connection, 0x704, buf))) {
    return;
  }

  if (arg->result == 0) {
    if (stpLoginCnt->state == 2) {
      if (stpLoginCnt->userdata->gs_profile_id == arg->profile) {
        DWC_Printf(DWC_REPORTFLAG_LOGIN, "  gs profile id is valid.\n");
        stpLoginCnt->state = 5;
        if (DWCi_HandleGPError_800D0348(DWCi_GPSetServerStatus(TRUE))) {
          return;
        }
        stpLoginCnt->callback(DWC_ERROR_NONE, arg->profile, stpLoginCnt->param);
        if (!DWCi_GT2Startup()) {
          if (DWCi_QR2Startup_800D4E58(arg->profile)) {
            return;
          }
        } else {
          return;
        }
      } else {
        DWC_Printf(DWC_REPORTFLAG_LOGIN, "  gs profile id is invalid.\n");
        DWCi_StopLogin(DWC_ERROR_TYPE_6, -60000);
      }
    } else if (stpLoginCnt->state == 3) {
      if (DWCi_HandleGPError_800D0348(gpGetInfo(connection, arg->profile, 0, 0,
                                (GPCallback)DWCi_GPGetInfoCallback, NULL))) {
        return;
      }
    }
  } else {
    DWCi_HandleGPError_800D0348(arg->result);
  }
}

BOOL DWCi_RemoteLogin(void) {
  u64 userid;

  DWC_Printf(DWC_REPORTFLAG_LOGIN, "Start Remote Auth\n");

  if (DWCi_Acc_IsAuthentic(stpLoginCnt->userdata)) {
    DWC_Printf(DWC_REPORTFLAG_LOGIN,
               "  Hmm.. you already have authentic login id.\n");
    DWCi_Acc_LoginIdToUserName(&stpLoginCnt->userdata->authentic,
                stpLoginCnt->userdata->gamecode, stpLoginCnt->username);
    userid = DWCi_Acc_GetUserId(&stpLoginCnt->userdata->authentic);
  } else {
    DWC_Printf(DWC_REPORTFLAG_LOGIN,
               "  Hmm.. you need to create authentic login id.\n");
    if (!DWCi_Acc_IsValidLoginId(&stpLoginCnt->tempLoginId)) {
      DWC_Printf(DWC_REPORTFLAG_LOGIN,
                 "    Hmm.. you are the first time to get authentic login id.");
      if (DWCi_Acc_CheckConsoleUserId(&stpLoginCnt->userdata->pseudo)) {
        DWC_Printf(DWC_REPORTFLAG_LOGIN,
                   "- copy temp loginid from pseudo login id\n");
        stpLoginCnt->tempLoginId = stpLoginCnt->userdata->pseudo;
      } else {
        DWC_Printf(DWC_REPORTFLAG_LOGIN,
                   "- create temp loginid from console user id\n");
        DWCi_Acc_CreateTempLoginId(&stpLoginCnt->tempLoginId);
      }
    } else {
      DWC_Printf(
          DWC_REPORTFLAG_LOGIN,
          "    Hmm.. you are NOT the first times to get authentic login id.\n");
      {
        u64 val = OSGetTime();
        DWCi_Acc_SetPlayerId(&stpLoginCnt->tempLoginId,
                    (u32)((0x5D588B656C078965ULL * val + 0x269EC3ULL) >> 32));
      }
    }
    DWCi_Acc_LoginIdToUserName(&stpLoginCnt->tempLoginId, stpLoginCnt->gamecode,
                stpLoginCnt->username);
    userid = 0;
  }

  return DWCi_Auth_StartAuthentication(stpLoginCnt->playerName, &stpLoginCnt->username[9], userid,
                     DWC_Alloc, DWC_Free);
}

void DWCi_RemoteLoginProcess(void) {
  DWCi_Auth_ProcessAuthentication();
  if (!DWCi_IsAuthFinished()) {
    return;
  }

  if (DWCi_IsAuthSucceeded()) {
    DWC_Printf(DWC_REPORTFLAG_LOGIN, " *** Auth Done\n");
    DWCi_Auth_GetGameSpyToken(stpLoginCnt->authToken, stpLoginCnt->partnerChallenge);

    if (DWCi_Acc_IsAuthentic(stpLoginCnt->userdata)) {
      if (DWCi_GPConnectPreAuthenticated()) {
        return;
      }
      stpLoginCnt->state = 2;
    } else {
      DWCi_Acc_SetUserId(&stpLoginCnt->tempLoginId, DWCi_Auth_GetConsoleUserId());
      if (DWCi_GPConnectPreAuthenticated()) {
        return;
      }
      stpLoginCnt->state = 3;
    }
  } else {
    s32 err = DWCi_Auth_GetErrorCode();
    DWC_Printf(DWC_REPORTFLAG_LOGIN, " *** Auth Error [%d]\n", err);
    if (err <= -29000) {
      DWCi_StopLogin(DWC_ERROR_FATAL, err);
    } else {
      DWCi_StopLogin(DWC_ERROR_TYPE_2, err);
    }
  }
}

void DWCi_GPGetInfoCallback(void** connection, GPGetInfoResponseArg* arg, void* param) {
  char lastname[21];
  char pseudoName[21];
  char authName[21];
  (void)param;

  if (arg->result == 0) {
    if (stpLoginCnt->state == 3) {
      if (arg->lastname[0] == '\0') {
        DWC_Printf(DWC_REPORTFLAG_LOGIN,
                   "    login id is authenticated. set lastname field.\n");
        DWCi_Acc_LoginIdToUserName(&stpLoginCnt->userdata->pseudo, stpLoginCnt->gamecode,
                    lastname);
        if (DWCi_HandleGPError_800D0348(gpSetInfosA(connection, 0x705, lastname))) {
          return;
        }
        stpLoginCnt->state = 4;
        if (DWCi_HandleGPError_800D0348(gpGetInfo(connection, arg->profile, 0, 0,
                                  (GPCallback)DWCi_GPGetInfoCallback, NULL))) {
          return;
        }
        DWC_Printf(DWC_REPORTFLAG_LOGIN, "    call gpSetInfos\n");
      } else {
        DWC_Printf(DWC_REPORTFLAG_LOGIN,
                   "    this login id is used by anybody.... retry.\n");
        gpDisconnect(connection);
        DWCi_RemoteLogin();
        stpLoginCnt->state = 1;
      }
    } else if (stpLoginCnt->state == 4) {
      DWCi_Acc_LoginIdToUserName(&stpLoginCnt->userdata->pseudo, stpLoginCnt->gamecode,
                  pseudoName);
      if (strcmp(arg->lastname, pseudoName) == 0) {
        DWCi_Acc_LoginIdToUserName(&stpLoginCnt->tempLoginId, stpLoginCnt->gamecode, authName);
        DWC_Printf(DWC_REPORTFLAG_LOGIN,
                   "    Account is created : %s(%s) - %d.\n", authName,
                   pseudoName, arg->profile);
        DWCi_Acc_SetLoginIdToUserData(stpLoginCnt->userdata, &stpLoginCnt->tempLoginId,
                    arg->profile);
        gpDisconnect(connection);
        if (DWCi_GPConnectPreAuthenticated()) {
          return;
        }
        stpLoginCnt->state = 2;
      } else {
        DWC_Printf(
            DWC_REPORTFLAG_LOGIN,
            "    Login but gpSetInfo failed... %s : %d retry gpGetInfo.\n",
            arg->lastname, arg->profile);
        if (DWCi_HandleGPError_800D0348(gpGetInfo(connection, arg->profile, 0, 0,
                                  (GPCallback)DWCi_GPGetInfoCallback, NULL))) {
          return;
        }
      }
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_LOGIN, " ERROR: gpGetInfo. why??? : %d\n",
               arg->result);
  }
}

BOOL DWCi_CheckLogin(void) {
  if (stpLoginCnt != NULL && stpLoginCnt->state == 5) {
    return TRUE;
  }
  return FALSE;
}

BOOL DWCi_GetLoginTicket_800D0D04(char* buf) {
  if (!DWCi_CheckLogin()) {
    return FALSE;
  }
  return gpGetLoginTicket(stpLoginCnt->pGpObj, buf) == 0;
}
