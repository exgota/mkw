#include <dwc/common/dwc_report.h>
#include <rk_types.h>
#include <rvl/nand/nand.h>
#include <rvl/os/os.h>
#include <rvl/os/osError.h>
#include <rvl/os/osThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

extern int DWC_Base64Encode(const char* src, const u32 srclen, char* dst,
                            const u32 dstlen);
extern int DWC_Base64Decode(const char* src, const u32 srclen, char* dst,
                            const u32 dstlen);
extern const char* OSGetAppGamename(void);
extern u64 DWCi_Np_GetConsoleid(void);
extern s32 NCDGetCurrentIfConfig(void* buf);
extern void NETGetWirelessMacAddress(u8* mac);
extern u8 SCGetLanguage(void);
extern const char* SCGetProductCode(void);
extern BOOL SCGetProductSN(u32* sn);
extern s8 SCGetProductArea(void);
extern int SOCleanup(void);

extern s32 NANDPrivateOpenAsync(const char* path, void* info, u8 accType,
                                void (*cb)(s32, void*), void* block);
extern s32 NANDPrivateCreateAsync(const char* path, u8 perm, u8 attr,
                                  void (*cb)(s32, void*), void* block);
extern s32 NANDPrivateDeleteAsync(const char* path, void (*cb)(s32, void*),
                                  void* block);

typedef void* (*DWCAuthAlloc)(s32 name, u32 size);
typedef void (*DWCAuthFree)(s32 name, void* ptr, u32 size);

extern s32 NHTTPStartup(void* (*alloc)(u32, s32), void (*free)(void*),
                        u32 priority);
extern void NHTTPCleanupAsync(void (*cb)(void));
extern void* __NHTTPCreateRequest(const char* url, s32 method, char* buf,
                                  u32 len, void (*cb)(s32, void*, void*),
                                  void* param);
extern s32 NHTTPSetRootCADefault(void* req);
extern s32 NHTTPSetClientCertDefault(void* req);
extern s32 NHTTPSetProxyDefault(void* req);
extern s32 NHTTPSetVerifyOption(void* req, u32 opt);
extern s32 NHTTPAddHeaderField(void* req, const char* label, const char* value);
extern s32 NHTTPAddPostDataAscii(void* req, const char* label,
                                 const char* value);
extern s32 NHTTPSendRequestAsync(void* req);
extern s32 NHTTPCancelRequestAsync(s32 id);
extern void NHTTPDestroyResponse(void* res);
extern s32 NHTTPGetError(void);
extern s32 NHTTPGetResultCode(void* res);
extern s32 NHTTPGetBodyAll(void* res, char** body);

extern char* strtok(char* str, const char* delim);

typedef struct DWCAuthResult {
  s32 retCode;             // 0x000
  char token[0x12D];       // 0x004
  char challenge[0x4A];    // 0x131
  char locator[0x35];      // 0x17B
  u64 userId;              // 0x1B0
  s32 ingamesnCheckResult; // 0x1B8
  u32 pad1;                // 0x1BC
  OSTime serverTimeDiff;   // 0x1C0
  void* nhttpRes;          // 0x1C8
  u32 pad2;                // 0x1CC
} DWCAuthResult;

typedef struct DWCSvlResult {
  BOOL status;           // 0x000
  char svchost[0x41];    // 0x004
  char svcToken[0x12D];  // 0x045
} DWCSvlResult;          // size 0x174

typedef struct DWCProfResult {
  char words[0x34]; // 0x000
  s32 error;        // 0x034
} DWCProfResult;    // size 0x038

typedef struct DWCAuthWork {
  u8 nandBuf[0x4020];        // 0x0000
  u8 ifConfig[0x15E];        // 0x4020
  wchar_t ingamesn[0x1A];    // 0x417E
  char gsbrcd[0xC];          // 0x41B2
  char svc[0x6];             // 0x41BE
  const void* profWords;     // 0x41C4
  u32 profWordsLen;          // 0x41C8
  BOOL profSendUserId;       // 0x41CC
  char profRegion[2];        // 0x41D0
  char recvBuf[0x1000];      // 0x41D2
  char postBuf[0x800];       // 0x51D2
  u8 pad_59D2[2];            // 0x59D2
  s32 retryCount;            // 0x59D4
  volatile BOOL nandDone;    // 0x59D8
  s32 nandResult;            // 0x59DC
  s32 nhttpReqId;            // 0x59E0
  s32 authMode;              // 0x59E4
  u8 nandCmdBlock[0xBC];     // 0x59E8
  u8 nandFileInfo[0x8C];     // 0x5AA4
  DWCAuthAlloc alloc;        // 0x5B30
  DWCAuthFree free;          // 0x5B34
  OSTime startTime;          // 0x5B38
} DWCAuthWork;               // size 0x5B40

static DWCAuthResult s_authResult;
static DWCSvlResult s_svlResult;
static DWCProfResult s_profResult;
static char s_hostBuf[256];

static s32 s_state;
static DWCAuthWork* s_work;
static s32 s_serverType;

static const char* s_authFilePath = "/shared2/DWC_AUTHDATA";

static const char* s_authUrls[3] = {
    "https://naswii.test.nintendowifi.net/ac",
    "https://naswii.nintendowifi.net/ac",
    "https://naswii.dev.nintendowifi.net/ac",
};

static const char* s_profUrls[3] = {
    "https://naswii.test.nintendowifi.net/pr",
    "https://naswii.nintendowifi.net/pr",
    "https://naswii.dev.nintendowifi.net/pr",
};

void* nand_callback(u32 size, s32 align);
void fn_800ED6B4(void* ptr);
void fn_800ED6D0(s32 result, void* block);
void DWCi_Auth_SendRequest(s32 action, const wchar_t* ingamesn, const char* gsbrcd,
                 u64 userId);
void DWCi_Auth_HandleResponse(s32 err, void* res, void* param);
void DWCi_Auth_EndProcess_800EEB6C(void);
void DWCi_Auth_HandleNandResult(s32 nextOk, s32 nextBusy, s32 nextNoEntry, s32 nextErr);

void DWCi_Auth_InitInterface(s32 serverType) {
  memset(&s_authResult, 0, sizeof(s_authResult));
  memset(&s_svlResult, 0, sizeof(s_svlResult));
  s_work = NULL;
  s_state = 0;
  s_serverType = serverType;
  s_authResult.ingamesnCheckResult = 0;
}

BOOL DWCi_Auth_StartAuthentication(const wchar_t* ingamesn, const char* gsbrcd, u64 userId,
                 DWCAuthAlloc alloc, DWCAuthFree free) {
  if (s_state != 0 && s_state != 0x1A) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " auth is processing\n");
    return FALSE;
  }

  s_work = (DWCAuthWork*)alloc(0, sizeof(DWCAuthWork));
  if (s_work == NULL) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " memory shortage\n");
    return FALSE;
  }

  memset(s_work, 0, sizeof(DWCAuthWork));
  s_work->alloc = alloc;
  s_work->free = free;

  {
    s32 res = NCDGetCurrentIfConfig(s_work->ifConfig);
    if (res != 0) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " NCDGetCurrentIfConfig failed.[%d]\n",
                 res);
      return FALSE;
    }
  }

  if (NHTTPStartup(nand_callback, fn_800ED6B4, 17) < 0) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " failed to start NHTTP\n");
    return FALSE;
  }

  wcsncpy(s_work->ingamesn, ingamesn, 0x1A);
  strncpy(s_work->gsbrcd, gsbrcd, 0xC);
  s_work->authMode = 1;

  memset(&s_authResult, 0, sizeof(s_authResult));
  s_authResult.ingamesnCheckResult = 0;
  s_authResult.userId = userId;
  if (userId == 0) {
    s_state = 1;
  } else {
    s_state = 0x13;
  }

  return TRUE;
}

BOOL DWCi_Auth_Prof_StartAuthentication(const void* words, u32 wordsLen, char region,
                 DWCAuthAlloc alloc, DWCAuthFree free) {
  memset(&s_profResult, 0, sizeof(s_profResult));
  s_profResult.error = 0;

  DWCi_Auth_StartAuthentication(L"", "", 0, alloc, free);

  s_work->profWords = words;
  s_work->profWordsLen = wordsLen;
  s_work->profRegion[0] = region;
  s_work->profRegion[1] = '\0';
  s_work->authMode = 3;

  if (s_authResult.userId == 0) {
    s_work->profSendUserId = FALSE;
  } else {
    s_work->profSendUserId = TRUE;
  }

  return TRUE;
}

void DWCi_Auth_AbortAuthentication(void) {
  if (s_state == 0x14) {
    NHTTPCancelRequestAsync(s_work->nhttpReqId);
    while (1) {
      if (s_authResult.retCode != 0) {
        break;
      }
      OSSleepTicks((OSTime)(OS_TIMER_CLOCK / 1000));
    }
  }

  if (s_authResult.nhttpRes != NULL) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, "NHTTPDestroyResponse()\n");
    NHTTPDestroyResponse(s_authResult.nhttpRes);
    s_authResult.nhttpRes = NULL;
  }

  if (s_state != 0 && s_state != 0x18 && s_state != 0x19 && s_state != 0x1A) {
    BOOL soCleaned = FALSE;
    OSTime start = OSGetTime();
    s_state = 0x18;
    NHTTPCleanupAsync(DWCi_Auth_EndProcess_800EEB6C);
    while (1) {
      if (s_state == 0x19) {
        break;
      }
      OSSleepTicks((OSTime)(OS_TIMER_CLOCK / 1000));
      if (!soCleaned) {
        if (OSTicksToMilliseconds(OSGetTime() - start) > 6000) {
          soCleaned = TRUE;
          SOCleanup();
        }
      }
    }
  }

  s_state = 0x1A;
  s_authResult.retCode = -20100;
}

void DWCi_Auth_ProcessAuthentication(void) {
  switch (s_state) {
  case 1:
    if (s_work->authMode == 3) {
      s_state = 0x13;
    } else {
      NANDPrivateOpenAsync(s_authFilePath, s_work->nandFileInfo, 1, fn_800ED6D0,
                           s_work->nandCmdBlock);
      s_state = 2;
    }
    break;
  case 2:
    if (s_work->nandDone) {
      DWCi_Auth_HandleNandResult(3, 1, 9, 7);
    }
    break;
  case 3:
    NANDReadAsync((NANDFileInfo*)s_work->nandFileInfo, s_work->nandBuf, 0x20,
                  (NANDAsyncCallback)fn_800ED6D0, s_work->nandCmdBlock);
    s_state = 4;
    break;
  case 4:
    if (s_work->nandDone) {
      if (s_work->nandResult == 0x20U) {
        s_authResult.userId = *(u64*)s_work->nandBuf;
        DWC_Printf(DWC_REPORTFLAG_AUTH, " read userid = %llu\n",
                   s_authResult.userId);
        s_work->nandResult = 0;
      } else if (s_work->nandResult >= 0) {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " illigal size userid read = %d\n",
                   s_work->nandResult);
        s_work->nandResult = -1;
      }
      DWCi_Auth_HandleNandResult(0x11, 3, 0x1B, 5);
    }
    break;
  case 5:
    NANDCloseAsync((NANDFileInfo*)s_work->nandFileInfo,
                   (NANDCallback)fn_800ED6D0,
                   (NANDCommandBlock*)s_work->nandCmdBlock);
    s_state = 6;
    break;
  case 6:
    if (s_work->nandDone) {
      DWCi_Auth_HandleNandResult(7, 5, 0x1B, 0x1B);
    }
    break;
  case 7:
    NANDPrivateDeleteAsync(s_authFilePath, fn_800ED6D0, s_work->nandCmdBlock);
    s_state = 8;
    break;
  case 8:
    if (s_work->nandDone) {
      if (s_work->nandResult == 0) {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " delete illegal userid.\n");
      }
      DWCi_Auth_HandleNandResult(9, 7, 9, 0x1B);
    }
    break;
  case 9:
    DWCi_Auth_SendRequest(0, NULL, NULL, 0);
    s_work->startTime = OSGetTime();
    s_state = 0xA;
    break;
  case 0xA:
    if (s_authResult.retCode == 1) {
      s_state = 0xB;
    } else if (s_authResult.retCode >= -20999 && s_authResult.retCode <= -20102) {
      s_state = 0x17;
    } else if (s_authResult.retCode < 0) {
      s_work->retryCount++;
      if (s_work->retryCount < 3) {
        s_state = 9;
      } else {
        s_state = 0x17;
      }
    } else if (OSTicksToMilliseconds(OSGetTime() - s_work->startTime) > 30000) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " acctcreate timeout.\n");
      s_state = 0x15;
    }
    break;
  case 0xB:
    NANDPrivateCreateAsync(s_authFilePath, 0x3F, 0, fn_800ED6D0,
                           s_work->nandCmdBlock);
    s_state = 0xC;
    break;
  case 0xC:
    if (s_work->nandDone) {
      DWCi_Auth_HandleNandResult(0xD, 0xB, 0x1B, 0x1B);
    }
    break;
  case 0xD:
    NANDPrivateOpenAsync(s_authFilePath, s_work->nandFileInfo, 2, fn_800ED6D0,
                         s_work->nandCmdBlock);
    s_state = 0xE;
    break;
  case 0xE:
    if (s_work->nandDone) {
      DWCi_Auth_HandleNandResult(0xF, 0xD, 0x1B, 0x1B);
    }
    break;
  case 0xF:
    *(u64*)s_work->nandBuf = s_authResult.userId;
    NANDWriteAsync((NANDFileInfo*)s_work->nandFileInfo, s_work->nandBuf, 0x20,
                   (NANDAsyncCallback)fn_800ED6D0, s_work->nandCmdBlock);
    s_state = 0x10;
    break;
  case 0x10:
    if (s_work->nandDone) {
      if (s_work->nandResult == 0x20U) {
        s_work->nandResult = 0;
      } else {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " illigal size userid write = %d\n",
                   s_work->nandResult);
        s_work->nandResult = -1;
      }
      DWCi_Auth_HandleNandResult(0x11, 0xF, 0x1B, 0x1B);
    }
    break;
  case 0x11:
    NANDCloseAsync((NANDFileInfo*)s_work->nandFileInfo,
                   (NANDCallback)fn_800ED6D0,
                   (NANDCommandBlock*)s_work->nandCmdBlock);
    s_state = 0x12;
    break;
  case 0x12:
    if (s_work->nandDone) {
      DWCi_Auth_HandleNandResult(0x13, 0x11, 0x1B, 0x1B);
    }
    break;
  case 0x13:
    DWCi_Auth_SendRequest(s_work->authMode, s_work->ingamesn, s_work->gsbrcd,
                s_authResult.userId);
    s_work->startTime = OSGetTime();
    s_state = 0x14;
    break;
  case 0x14:
    if (s_authResult.retCode == 1) {
      s_state = 0x17;
    } else if (s_authResult.retCode >= -20999 && s_authResult.retCode <= -20102) {
      s_state = 0x17;
    } else if (s_authResult.retCode < 0) {
      s_work->retryCount++;
      if (s_work->retryCount < 3) {
        s_state = 0x13;
      } else {
        s_state = 0x17;
      }
    } else if (OSTicksToMilliseconds(OSGetTime() - s_work->startTime) > 30000) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " login timeout.\n");
      s_state = 0x15;
    }
    break;
  case 0x15:
    s_state = 0x16;
    NHTTPCancelRequestAsync(s_work->nhttpReqId);
    break;
  case 0x16:
    if (s_authResult.retCode != 0) {
      s_authResult.retCode = -20100;
      s_state = 0x17;
    }
    break;
  case 0x17:
    s_state = 0x18;
    if (s_authResult.nhttpRes != NULL) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, "NHTTPDestroyResponse()\n");
      NHTTPDestroyResponse(s_authResult.nhttpRes);
      s_authResult.nhttpRes = NULL;
    }
    NHTTPCleanupAsync(DWCi_Auth_EndProcess_800EEB6C);
    break;
  case 0:
  case 0x18:
  case 0x19:
  case 0x1A:
    break;
  }
}

BOOL DWCi_IsAuthFinished(void) {
  if (s_state == 0x19) {
    s_state = 0x1A;
    return TRUE;
  }
  if (s_state == 0 || s_state == 0x1A) {
    return TRUE;
  }
  return FALSE;
}

BOOL DWCi_IsAuthSucceeded(void) {
  return s_authResult.retCode == 1;
}

s32 DWCi_Auth_GetErrorCode(void) {
  return s_authResult.retCode;
}

void DWCi_Auth_GetGameSpyToken(char* token, char* challenge) {
  strcpy(token, s_authResult.token);
  strcpy(challenge, s_authResult.challenge);
}

u64 DWCi_Auth_GetConsoleUserId(void) {
  return s_authResult.userId;
}

#pragma push
#pragma dont_inline on
s32 DWCi_Auth_GetIngamesnCheckResult(void) {
  return s_authResult.ingamesnCheckResult;
}
#pragma pop

DWCProfResult* DWCi_Auth_GetProfResult(void) {
  return &s_profResult;
}

void* nand_callback(u32 size, s32 align) {
  (void)align;
  return s_work->alloc(0xC, size);
}

void fn_800ED6B4(void* ptr) {
  s_work->free(0xC, ptr, 0);
}

void fn_800ED6D0(s32 result, void* block) {
  (void)block;
  s_work->nandDone = TRUE;
  s_work->nandResult = result;
}

#define DWCi_AuthAddPostBase64(req, pBuf, key, data, len)                      \
  do {                                                                         \
    char* cur = *(pBuf);                                                       \
    int encLen = DWC_Base64Encode((const char*)(data), (len), cur, 0x800);     \
    cur[encLen] = '\0';                                                        \
    *(pBuf) += encLen + 1;                                                     \
    NHTTPAddPostDataAscii((req), (key), cur);                                  \
  } while (0)

#define DWCi_AuthAddPostBase64Str(req, pBuf, key, str)                         \
  do {                                                                         \
    const char* s_ = (str);                                                    \
    DWCi_AuthAddPostBase64((req), (pBuf), (key), s_, strlen(s_));              \
  } while (0)

void DWCi_Auth_SendRequest(s32 action, const wchar_t* ingamesn, const char* gsbrcd,
                 u64 userId) {
  char tmp[256];
  char homeDir[64];
  OSCalendarTime ct;
  u8 mac[6];
  NANDStatus status;
  u32 sn;
  char* pBuf = s_work->postBuf;
  const char* url;
  void* req;
  char* slash;

  if (s_work->authMode != 3) {
    url = s_authUrls[s_serverType];
  } else {
    url = s_profUrls[s_serverType];
  }

  DWC_Printf(DWC_REPORTFLAG_AUTH, " url = %s\n", url);

  req = __NHTTPCreateRequest(url, 1, s_work->recvBuf, 0x1000, DWCi_Auth_HandleResponse, NULL);

  if (NHTTPSetRootCADefault(req) != 0) {
    OSPanic("dwc_auth_interface.c", 0x397, "\tDWC Auth: failed to set RootCA\n");
  }
  if (NHTTPSetClientCertDefault(req) != 0) {
    OSPanic("dwc_auth_interface.c", 0x39B,
            "\tDWC Auth: failed to set ClientCert\n");
  }

  NHTTPSetProxyDefault(req);
  NHTTPSetVerifyOption(req, 2);
  NHTTPAddHeaderField(req, "User-Agent", "RVL SDK/1.0");

  if (s_work->authMode != 3) {
    slash = strstr(s_authUrls[s_serverType], "//");
  } else {
    slash = strstr(s_profUrls[s_serverType], "//");
  }
  strcpy(s_hostBuf, slash + 2);
  slash = strstr(s_hostBuf, "/");
  *slash = '\0';
  NHTTPAddHeaderField(req, "Host", s_hostBuf);

  NHTTPAddHeaderField(req, "HTTP_X_GAMECD", OSGetAppGamename());
  DWC_Printf(DWC_REPORTFLAG_AUTH, " HTTP_X_GAMECD = %s\n", OSGetAppGamename());

  switch (action) {
  case 0:
    DWCi_AuthAddPostBase64Str(req, &pBuf, "action", "acctcreate");
    DWC_Printf(DWC_REPORTFLAG_AUTH, " action = acctcreate\n");
    break;
  case 1:
    DWCi_AuthAddPostBase64Str(req, &pBuf, "action", "login");
    DWCi_AuthAddPostBase64Str(req, &pBuf, "gsbrcd", gsbrcd);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " action = login\n");
    DWC_Printf(DWC_REPORTFLAG_AUTH, " gsbrcd = %s\n", gsbrcd);
    sprintf(tmp, "%013llu", userId);
    DWCi_AuthAddPostBase64Str(req, &pBuf, "userid", tmp);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " userid = 0x%016llx\n", userId);
    DWCi_AuthAddPostBase64(req, &pBuf, "ingamesn", ingamesn,
                           wcslen(ingamesn) * 2);
    break;
  case 2:
    DWCi_AuthAddPostBase64Str(req, &pBuf, "action", "svcloc");
    DWC_Printf(DWC_REPORTFLAG_AUTH, " action = svcloc\n");
    DWCi_AuthAddPostBase64Str(req, &pBuf, "svc", s_work->svc);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " svc = %s\n", s_work->svc);
    sprintf(tmp, "%013llu", userId);
    DWCi_AuthAddPostBase64Str(req, &pBuf, "userid", tmp);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " userid = 0x%016llx\n", userId);
    break;
  case 3:
    if (s_work->profSendUserId == TRUE) {
      sprintf(tmp, "%013llu", userId);
      DWCi_AuthAddPostBase64Str(req, &pBuf, "userid", tmp);
      DWC_Printf(DWC_REPORTFLAG_AUTH, " userid = 0x%016llx\n", userId);
    }
    DWCi_AuthAddPostBase64Str(req, &pBuf, "wregion", s_work->profRegion);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " wregion = %s\n", s_work->profRegion);
    NHTTPAddPostDataAscii(req, "wtype", "");
    DWC_Printf(DWC_REPORTFLAG_AUTH, " wtype = \n");
    DWCi_AuthAddPostBase64Str(req, &pBuf, "wenc", "UTF-16BE");
    DWC_Printf(DWC_REPORTFLAG_AUTH, " wenc = UTF-16BE\n");
    DWCi_AuthAddPostBase64(req, &pBuf, "words", s_work->profWords,
                           s_work->profWordsLen);
    break;
  }

  DWCi_AuthAddPostBase64Str(req, &pBuf, "sdkver", "001000");
  DWCi_AuthAddPostBase64Str(req, &pBuf, "gamecd", OSGetAppGamename());

  {
    s32 res = NANDGetHomeDir(homeDir);
    if (res == 0) {
      res = NANDGetStatus(homeDir, &status);
      if (res == 0) {
        if (status.gid == 2) {
          strncpy(tmp, "02", 3);
        } else {
          sprintf(tmp, "%c%c", (status.gid >> 8) & 0xFF, status.gid & 0xFF);
        }
      } else {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " NANDGetStatus failed.[%d]\n", res);
        strncpy(tmp, "00", 3);
      }
    } else {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " NANDGetHomeDir failed.[%d]\n", res);
      strncpy(tmp, "00", 3);
    }
  }
  DWCi_AuthAddPostBase64Str(req, &pBuf, "makercd", tmp);
  DWC_Printf(DWC_REPORTFLAG_AUTH, " makercd = %s\n", tmp);

  DWCi_AuthAddPostBase64Str(req, &pBuf, "unitcd", "1");

  NETGetWirelessMacAddress(mac);
  sprintf(tmp, "%02x%02x%02x%02x%02x%02x", mac[0], mac[1], mac[2], mac[3],
          mac[4], mac[5]);
  DWCi_AuthAddPostBase64Str(req, &pBuf, "macadr", tmp);
  DWC_Printf(DWC_REPORTFLAG_AUTH, " macadr = %s\n", tmp);

  sprintf(tmp, "%02d", SCGetLanguage());
  DWC_Printf(DWC_REPORTFLAG_AUTH, " lang = %s\n", tmp);
  DWCi_AuthAddPostBase64Str(req, &pBuf, "lang", tmp);

  if (s_work->authMode != 3) {
    OSTicksToCalendarTime(OSGetTime(), &ct);
    sprintf(tmp, "%02d%02d%02d%02d%02d%02d", ct.year % 100, ct.mon + 1, ct.mday,
            ct.hour, ct.min, ct.sec);
    DWCi_AuthAddPostBase64Str(req, &pBuf, "devtime", tmp);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " CalendarTime = %s\n", tmp);
  }

  if (s_work->ifConfig[0] == 1 && s_work->authMode != 3) {
    sprintf(tmp, "%02d", s_work->ifConfig[4]);
    DWC_Printf(DWC_REPORTFLAG_AUTH, " confmethod = %s\n", tmp);
    DWCi_AuthAddPostBase64Str(req, &pBuf, "confmethod", tmp);
  }

  {
    const char* code = SCGetProductCode();
    if (code != NULL && SCGetProductSN(&sn)) {
      sprintf(tmp, "%s%09d", code, sn);
      DWC_Printf(DWC_REPORTFLAG_AUTH, " csnum = %s\n", tmp);
      DWCi_AuthAddPostBase64Str(req, &pBuf, "csnum", tmp);
    }
  }

  sprintf(tmp, "%016lld", DWCi_Np_GetConsoleid());
  DWC_Printf(DWC_REPORTFLAG_AUTH, " cfc = %s\n", tmp);
  DWCi_AuthAddPostBase64Str(req, &pBuf, "cfc", tmp);

  if (s_work->authMode != 3) {
    sprintf(tmp, "%02d", SCGetProductArea());
    DWC_Printf(DWC_REPORTFLAG_AUTH, " region = %s\n", tmp);
    DWCi_AuthAddPostBase64Str(req, &pBuf, "region", tmp);
  }

  s_work->nhttpReqId = NHTTPSendRequestAsync(req);
  s_authResult.retCode = 0;
}

#define DECODE_TOKEN(tok, key, buf)                                            \
  DWC_Base64Decode((tok) + strlen(key), strlen(tok) - strlen(key), (buf),      \
                   sizeof(buf))

static OSTime DWCi_AuthParseDatetime(const char* str) {
  OSCalendarTime ct;
  if (sscanf(str, "%04d%02d%02d%02d%02d%02d", &ct.year, &ct.mon, &ct.mday,
             &ct.hour, &ct.min, &ct.sec) != 6) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " cannot parse datetime: %s\n", str);
    return 0;
  }
  ct.mon -= 1;
  ct.wday = 0;
  ct.yday = 0;
  ct.msec = 0;
  ct.usec = 0;
  return OSCalendarTimeToTicks(&ct);
}

void DWCi_Auth_HandleResponse(s32 err, void* res, void* param) {
  char* errBody;
  char* body;
  char retcdStr[4];
  char decBuf[256];
  char* tok;
  const char* delim;
  BOOL hasRetcd;
  int n;
  s32 status;
  s32 retcd;
  (void)param;

  if (s_authResult.nhttpRes != NULL) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, "NHTTPDestroyResponse()\n");
    NHTTPDestroyResponse(s_authResult.nhttpRes);
  }
  s_authResult.nhttpRes = res;

  DWC_Printf(DWC_REPORTFLAG_AUTH, " request_callback = %d\n", err);

  if (err == 8) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " nhttp canceled(%d)\n", err);
    s_authResult.retCode = 2;
    return;
  }

  if (err != 0) {
    if (err == 0xE) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " ssl error(%d)\n", NHTTPGetError());
    }
    DWC_Printf(DWC_REPORTFLAG_AUTH, " nhttp error(%d)\n", err);
    s_authResult.retCode = -20100;
    s_profResult.error = 1;
    return;
  }

  status = NHTTPGetResultCode(res);
  if (status != 200) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " status code is not 200, but %d\n",
               status);
    s_authResult.retCode = -23000 - status;
    if (NHTTPGetBodyAll(res, &errBody) > 0) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, "%s\n", errBody);
    } else {
      DWC_Printf(DWC_REPORTFLAG_AUTH, "no body\n", errBody);
    }
    return;
  }

  delim = "&\r\n";
  hasRetcd = FALSE;
  if (NHTTPGetBodyAll(res, &body) > 0) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " %s\n", body);
    tok = strtok(body, delim);
    while (tok != NULL) {
      if (strncmp(tok, "retry=", strlen("retry=")) == 0) {
        n = DECODE_TOKEN(tok, "retry=", decBuf);
        decBuf[n] = '\0';
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) retry=%s\n", n, decBuf);
      } else if (strncmp(tok, "returncd=", strlen("returncd=")) == 0) {
        n = DECODE_TOKEN(tok, "returncd=", decBuf);
        decBuf[n] = '\0';
        strcpy(retcdStr, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) returncd=%s\n", n, decBuf);
        hasRetcd = TRUE;
      } else if (strncmp(tok, "datetime=", strlen("datetime=")) == 0) {
        n = DECODE_TOKEN(tok, "datetime=", decBuf);
        decBuf[n] = '\0';
        s_authResult.serverTimeDiff = DWCi_AuthParseDatetime(decBuf) - OSGetTime();
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) datetime=%s\n", n, decBuf);
      } else if (strncmp(tok, "locator=", strlen("locator=")) == 0) {
        n = DECODE_TOKEN(tok, "locator=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_authResult.locator, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) locator=%s\n", n, decBuf);
      } else if (strncmp(tok, "token=", strlen("token=")) == 0) {
        n = DECODE_TOKEN(tok, "token=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_authResult.token, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) token=%s\n", n, decBuf);
      } else if (strncmp(tok, "challenge=", strlen("challenge=")) == 0) {
        n = DECODE_TOKEN(tok, "challenge=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_authResult.challenge, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) challenge=%s\n", n, decBuf);
      } else if (strncmp(tok, "userid=", strlen("userid=")) == 0) {
        n = DECODE_TOKEN(tok, "userid=", decBuf);
        decBuf[n] = '\0';
        sscanf(decBuf, "%llu", &s_authResult.userId);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) userid=%llu\n", n,
                   s_authResult.userId);
      } else if (strncmp(tok, "svchost=", strlen("svchost=")) == 0) {
        n = DECODE_TOKEN(tok, "svchost=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_svlResult.svchost, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) svlhost=%s\n", n, decBuf);
      } else if (strncmp(tok, "servicetoken=", strlen("servicetoken=")) == 0) {
        n = DECODE_TOKEN(tok, "servicetoken=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_svlResult.svcToken, decBuf);
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) servicetoken=%s\n", n, decBuf);
      } else if (strncmp(tok, "statusdata=", strlen("statusdata=")) == 0) {
        n = DECODE_TOKEN(tok, "statusdata=", decBuf);
        decBuf[n] = '\0';
        s_svlResult.status = (decBuf[0] == 'Y') ? TRUE : FALSE;
        DWC_Printf(DWC_REPORTFLAG_AUTH, " (%d) statusdata=%s\n", n, decBuf);
      } else if (strncmp(tok, "prwords=", strlen("prwords=")) == 0) {
        n = DECODE_TOKEN(tok, "prwords=", decBuf);
        decBuf[n] = '\0';
        strcpy(s_profResult.words, decBuf);
      } else {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " unknown token : %s\n", tok);
      }

      tok = strtok(NULL, delim);
    }
  }

  if (hasRetcd) {
    retcd = strtol(retcdStr, NULL, 10);
    if (retcd == 0 && s_work->authMode != 3) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " cannot parse returncd(%s)\n", retcdStr);
      s_authResult.retCode = -20101;
      return;
    }
    if (retcd == 1 && s_work->authMode == 3) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, " prof server maintenance(%s)\n",
                 retcdStr);
      s_authResult.retCode = -33001;
      return;
    }
    if (retcd >= 100) {
      if (s_work->authMode == 3 && retcd == 100) {
        DWC_Printf(DWC_REPORTFLAG_AUTH,
                   " prof server retruns error (%d) but ignored by DWC library\n",
                   retcd);
      } else {
        DWC_Printf(DWC_REPORTFLAG_AUTH, " server retruns error (%d)\n", retcd);
        s_authResult.retCode = -20000 - retcd;
        return;
      }
    }
    if (retcd == 40) {
      s_authResult.ingamesnCheckResult = 2;
    } else {
      s_authResult.ingamesnCheckResult = 1;
    }
  } else {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " no return code.\n");
    s_authResult.retCode = -20101;
    return;
  }
  s_authResult.retCode = 1;
}

void DWCi_Auth_EndProcess_800EEB6C(void) {
  DWC_Printf(DWC_REPORTFLAG_AUTH, "DWCi_Auth_EndProcess()\n");
  s_work->free(0, s_work, 0);
  s_work = NULL;
  s_state = 0x19;
}

void DWCi_Auth_HandleNandResult(s32 nextOk, s32 nextBusy, s32 nextNoEntry, s32 nextErr) {
  s_work->nandDone = FALSE;

  if (nextBusy != 0x1B && s_work->nandResult == -3 && s_work->retryCount < 5) {
    s_work->retryCount++;
    s_state = nextBusy;
    return;
  }

  s_work->retryCount = 0;

  if (s_work->nandResult == 0) {
    s_state = nextOk;
  } else if (nextNoEntry != 0x1B && s_work->nandResult == -12) {
    s_state = nextNoEntry;
  } else if (nextErr != 0x1B && s_work->nandResult == -1) {
    s_state = nextErr;
  } else {
    DWC_Printf(DWC_REPORTFLAG_AUTH, " NAND access failed.[%d]\n",
               s_work->nandResult);
    s_authResult.retCode = (s_work->nandResult == -4) ? -29001 : -29000;
    DWCi_Auth_EndProcess_800EEB6C();
  }
}

s32 thunk_unk_800ed680(void) {
  return DWCi_Auth_GetIngamesnCheckResult();
}
