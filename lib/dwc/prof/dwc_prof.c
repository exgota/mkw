#include <dwc/common/dwc_error.h>
#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <dwc/common/dwci_error.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <string.h>
#include <wchar.h>

extern const char* OSGetAppGamename(void);
extern int DWCi_Auth_Prof_StartAuthentication(const u16* buf, u32 byteLen, char region,
                       DWCAllocEx alloc, DWCFreeEx free);
extern BOOL DWCi_IsAuthFinished(void);
extern BOOL DWCi_IsAuthSucceeded(void);
extern int DWCi_Auth_GetErrorCode(void);
extern const char* DWCi_Auth_GetProfResult(void);
extern void DWCi_Auth_AbortAuthentication(void);
extern void DWCi_Auth_ProcessAuthentication(void);

typedef struct DWCiProfCtrl {
  s32 wordsnum;       // 0x00
  u16* buf;           // 0x04
  char* result;       // 0x08
  s32* badwordsnum;   // 0x0c
  OSTime timeout;     // 0x10
  BOOL timedOut;      // 0x18
  u32 pad1c;          // 0x1c
  u64 nonEmptyMask;   // 0x20
  s32 emptyCount;     // 0x28
  u32 pad2c;          // 0x2c
} DWCiProfCtrl;

static DWCiProfCtrl s_profCtrl;

BOOL DWCi_CheckProfanityAsync(const u16** words, s32 wordsnum,
                              const char* reserved, s32 timeout, char* result,
                              s32* badwordsnum, char region) {
  s32 totalChars;
  BOOL ret;

  (void)reserved;
  memset(&s_profCtrl, 0, sizeof(s_profCtrl));
  s_profCtrl.timedOut = FALSE;
  s_profCtrl.wordsnum = wordsnum;
  s_profCtrl.result = result;
  s_profCtrl.badwordsnum = badwordsnum;

  if (wordsnum <= 0 || wordsnum > 50) {
    return FALSE;
  }

  totalChars = 0;
  for (s32 i = 0; i < wordsnum; i++) {
    if (wcslen((const wchar_t*)words[i]) != 0) {
      totalChars += wcslen((const wchar_t*)words[i]) + 1;
      s_profCtrl.nonEmptyMask |= (1ULL << i);
    } else {
      s_profCtrl.emptyCount++;
    }
  }

  if (totalChars > 0) {
    totalChars--;
  }

  if (totalChars > 500) {
    DWC_Printf(DWC_REPORTFLAG_AUTH, "too many characters %d(> 500)\n",
               totalChars);
    return FALSE;
  }

  if (s_profCtrl.nonEmptyMask == 0) {
    return TRUE;
  }

  s_profCtrl.buf = (u16*)DWC_Alloc(DWC_ALLOCTYPE_AUTH, (totalChars + 1) * 2);
  if (s_profCtrl.buf == NULL) {
    return FALSE;
  }

  {
    u16* buf = s_profCtrl.buf;
    s32 pos = 0;
    for (s32 i = 0; i < wordsnum; i++) {
      if (s_profCtrl.nonEmptyMask & (1ULL << i)) {
        wcscpy((wchar_t*)(buf + pos), (const wchar_t*)words[i]);
        pos += wcslen((const wchar_t*)words[i]);
        if (pos < totalChars) {
          buf[pos++] = '\t';
        } else {
          break;
        }
      }
    }
  }

  ret = DWCi_Auth_Prof_StartAuthentication(s_profCtrl.buf, totalChars * 2, region,
                    (DWCAllocEx)DWC_Alloc, (DWCFreeEx)DWC_Free);
  if (ret == TRUE) {
    if (timeout <= 0) {
      s_profCtrl.timeout = OSGetTime() + OSMillisecondsToTicks(10000);
    } else {
      s_profCtrl.timeout = OSGetTime() + OSMillisecondsToTicks(timeout);
    }
  } else {
    DWC_Free(DWC_ALLOCTYPE_AUTH, s_profCtrl.buf, 0);
    s_profCtrl.buf = NULL;
  }

  return ret;
}

s32 DWC_CheckProfanityProcess(void) {
  s32 status;

  if (s_profCtrl.nonEmptyMask == 0) {
    s32 i;
    DWC_Printf(DWC_REPORTFLAG_AUTH,
               " all words are empty. profcheck successed unconditionally\n");
    memset(s_profCtrl.result, 0, s_profCtrl.wordsnum);
    *s_profCtrl.badwordsnum = 0;
    for (i = 0; i < s_profCtrl.wordsnum; i++) {
      s_profCtrl.result[i] = 0;
    }
    status = 2;
  } else if (DWCi_IsAuthFinished()) {
    const char* res;
    DWC_Printf(DWC_REPORTFLAG_AUTH, " Auth completed\n");
    res = DWCi_Auth_GetProfResult();
    if (DWCi_IsAuthSucceeded()) {
      s32 emptySkipped;
      s32 i;
      DWC_Printf(DWC_REPORTFLAG_AUTH, " profcheck successed\n");
      memset(s_profCtrl.result, 0, s_profCtrl.wordsnum);
      *s_profCtrl.badwordsnum = 0;
      if ((u32)(s_profCtrl.wordsnum - s_profCtrl.emptyCount) != strlen(res)) {
        DWCi_SetError(18, -33020);
        status = 3;
      } else {
        emptySkipped = 0;
        for (i = 0; i < s_profCtrl.wordsnum; i++) {
          if (!(s_profCtrl.nonEmptyMask & (1ULL << i))) {
            s_profCtrl.result[i] = 0;
            emptySkipped++;
          } else if (res[i - emptySkipped] == '0') {
            s_profCtrl.result[i] = 0;
          } else {
            s_profCtrl.result[i] = 1;
            (*s_profCtrl.badwordsnum)++;
          }
        }
        status = 2;
      }
    } else {
      int err = DWCi_Auth_GetErrorCode();
      DWC_Printf(DWC_REPORTFLAG_AUTH, " profcheck failed (%d)\n", err);
      if (*(const s32*)(res + 0x34) == 1) {
        DWCi_SetError(19, -33010);
      } else if ((err <= -23000 && err >= -23999) || err == -20101) {
        DWCi_SetError(19, -33020);
      } else if ((err <= -29000 && err >= -29999) || err == -20100) {
        DWCi_SetError(19, -33030);
      } else {
        DWCi_SetError(18, (err % 1000) - 33000);
      }
      status = 3;
    }
  } else {
    if (s_profCtrl.timeout > 0 && OSGetTime() > s_profCtrl.timeout &&
        !s_profCtrl.timedOut) {
      DWC_Printf(DWC_REPORTFLAG_AUTH, "timeout hit\n");
      s_profCtrl.timedOut = TRUE;
      DWCi_Auth_AbortAuthentication();
      status = 3;
    } else {
      DWCi_Auth_ProcessAuthentication();
      return 1;
    }
  }

  if (s_profCtrl.buf != NULL) {
    DWC_Free(DWC_ALLOCTYPE_AUTH, s_profCtrl.buf, 0);
  }
  s_profCtrl.buf = NULL;
  return status;
}

BOOL DWC_CheckProfanityAsync(const u16** words, s32 wordsnum,
                             const char* reserved, s32 timeout, char* result,
                             s32* badwordsnum) {
  return DWCi_CheckProfanityAsync(words, wordsnum, reserved, timeout, result,
                                  badwordsnum, OSGetAppGamename()[3]);
}
