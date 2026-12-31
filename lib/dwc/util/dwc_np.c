#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwc_report.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <string.h>

extern BOOL VFIsAvailable(void);
extern void VFInitEx(void* buf, u32 size);
extern void VFFinalize(void);
extern s32 NWC24GetMyUserId(u64* userId);
extern const char* OSGetAppGamename(void);

static u64 s_consoleUserId;
static BOOL s_consoleUserIdInit;
static u32 s_randSeed;

void DWCi_Np_SetInitFlag(u32 seed) {
  s_randSeed = seed;
}

void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size) {
  u8* d = (u8*)dst;
  const u8* s = (const u8*)src;
  u32 diff;
  s32 align;
  const u8* q = s;
  u8* p = d;

  if (size > 32) {
    diff = ((u32)d ^ (u32)s) & 0xF;
    if (diff & 1) {
      goto copy_byte;
    }
    if (diff & 2) {
      align = 2 - ((u32)d & 1);
      if (align != 0) {
        *d = *s;
        s++;
        d++;
        size--;
      }
      goto copy_16;
    }
    if (diff & 4) {
      align = 4 - ((u32)d & 3);
      switch (align) {
      case 3:
        *p++ = *q++;
      case 2:
        *p++ = *q++;
      case 1:
        *p = *q;
        s = q + 1;
        d = p + 1;
        size -= align;
      case 4:
      default:
        break;
      }
      goto copy_32;
    }
    {
      align = 8 - ((u32)d & 7);
      switch (align) {
      case 7:
        *p++ = *q++;
      case 6:
        *p++ = *q++;
      case 5:
        *p++ = *q++;
      case 4:
        *p++ = *q++;
      case 3:
        *p++ = *q++;
      case 2:
        *p++ = *q++;
      case 1:
        *p = *q;
        s = q + 1;
        d = p + 1;
        size -= align;
      case 8:
      case 0:
      default:
        break;
      }
      goto copy_64;
    }
  } else {
    if (((u32)d & 7) == 0 && ((u32)s & 7) == 0) {
      goto copy_64;
    }
    if (((u32)d & 3) == 0 && ((u32)s & 3) == 0) {
      goto copy_32;
    }
    if (((u32)d & 1) == 0 && ((u32)s & 1) == 0) {
      goto copy_16;
    }
  }

copy_byte:
  memcpy(d, s, size);
  return;

copy_16: {
  u32 n = size >> 1;
  if (n != 0) {
    s32 blocks = (s32)n >> 4;
    while (blocks-- > 0) {
      ((u16*)d)[0] = ((const u16*)s)[0];
      ((u16*)d)[1] = ((const u16*)s)[1];
      ((u16*)d)[2] = ((const u16*)s)[2];
      ((u16*)d)[3] = ((const u16*)s)[3];
      ((u16*)d)[4] = ((const u16*)s)[4];
      ((u16*)d)[5] = ((const u16*)s)[5];
      ((u16*)d)[6] = ((const u16*)s)[6];
      ((u16*)d)[7] = ((const u16*)s)[7];
      ((u16*)d)[8] = ((const u16*)s)[8];
      ((u16*)d)[9] = ((const u16*)s)[9];
      ((u16*)d)[10] = ((const u16*)s)[10];
      ((u16*)d)[11] = ((const u16*)s)[11];
      ((u16*)d)[12] = ((const u16*)s)[12];
      ((u16*)d)[13] = ((const u16*)s)[13];
      ((u16*)d)[14] = ((const u16*)s)[14];
      ((u16*)d)[15] = ((const u16*)s)[15];
      d += 32;
      s += 32;
    }
    switch (n & 15) {
    case 15:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 14:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 13:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 12:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 11:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 10:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 9:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 8:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 7:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 6:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 5:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 4:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 3:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 2:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    case 1:
      *(u16*)d = *(const u16*)s;
      d += 2;
      s += 2;
    default:
      break;
    }
  }
  switch ((s32)(size & 1)) {
  case 1:
    *d = *s;
  default:
    break;
  }
  return;
}

copy_32: {
  u32 n = size >> 2;
  if (n != 0) {
    s32 blocks = (s32)n >> 3;
    while (blocks-- > 0) {
      ((u32*)d)[0] = ((const u32*)s)[0];
      ((u32*)d)[1] = ((const u32*)s)[1];
      ((u32*)d)[2] = ((const u32*)s)[2];
      ((u32*)d)[3] = ((const u32*)s)[3];
      ((u32*)d)[4] = ((const u32*)s)[4];
      ((u32*)d)[5] = ((const u32*)s)[5];
      ((u32*)d)[6] = ((const u32*)s)[6];
      ((u32*)d)[7] = ((const u32*)s)[7];
      d += 32;
      s += 32;
    }
    switch (n & 7) {
    case 7:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 6:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 5:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 4:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 3:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 2:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    case 1:
      *(u32*)d = *(const u32*)s;
      d += 4;
      s += 4;
    default:
      break;
    }
  }
  {
    u8* dp = d;
    switch ((s32)(size & 3)) {
    case 3:
      *dp++ = *s++;
    case 2:
      *dp++ = *s++;
    case 1:
      *dp = *s;
    default:
      break;
    }
  }
  return;
}

copy_64: {
  u32 n = size >> 3;
  if (n != 0) {
    s32 blocks = (s32)n >> 3;
    while (blocks-- > 0) {
      ((u64*)d)[0] = ((const u64*)s)[0];
      ((u64*)d)[1] = ((const u64*)s)[1];
      ((u64*)d)[2] = ((const u64*)s)[2];
      ((u64*)d)[3] = ((const u64*)s)[3];
      ((u64*)d)[4] = ((const u64*)s)[4];
      ((u64*)d)[5] = ((const u64*)s)[5];
      ((u64*)d)[6] = ((const u64*)s)[6];
      ((u64*)d)[7] = ((const u64*)s)[7];
      d += 64;
      s += 64;
    }
    switch (n & 7) {
    case 7:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 6:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 5:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 4:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 3:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 2:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    case 1:
      *(u64*)d = *(const u64*)s;
      d += 8;
      s += 8;
    default:
      break;
    }
  }
  {
    u8* dp = d;
    switch (size & 7) {
    case 7:
      *dp++ = *s++;
    case 6:
      *dp++ = *s++;
    case 5:
      *dp++ = *s++;
    case 4:
      *dp++ = *s++;
    case 3:
      *dp++ = *s++;
    case 2:
      *dp++ = *s++;
    case 1:
      *dp = *s;
    default:
      break;
    }
  }
  return;
}
}

s64 DWCi_Np_GetTimeInSeconds(void) {
  return OSGetTime() / OS_TIMER_CLOCK + 0x386D4380LL;
}

u64 DWCi_Np_GetConsoleid(void) {
  if (!s_consoleUserIdInit) {
    BOOL vfAvail = VFIsAvailable();
    void* buf1 = DWC_AllocEx(DWC_ALLOCTYPE_UTIL, 0x4000, 32);
    void* buf2 = DWC_AllocEx(DWC_ALLOCTYPE_UTIL, 0x8000, 32);

    s_consoleUserIdInit = TRUE;
    if (vfAvail != TRUE) {
      VFInitEx(buf2, 0x8000);
    }

    if (NWC24GetMyUserId(&s_consoleUserId) == 0) {
      DWC_Printf(DWC_REPORTFLAG_UTIL, " get console friend code = %016lld\n",
                 s_consoleUserId);
    } else {
      DWC_Printf(DWC_REPORTFLAG_UTIL, " failed to get console friend code.\n");
      s_consoleUserId = 0;
    }

    if (vfAvail != TRUE) {
      VFFinalize();
    }
    DWC_Free(DWC_ALLOCTYPE_UTIL, buf1, 0);
    DWC_Free(DWC_ALLOCTYPE_UTIL, buf2, 0);
  }
  return s_consoleUserId;
}

const char* DWCi_Np_GetConsoleName(void) {
  return "Wii";
}

const char* DWCi_Np_GetAppGameName(void) {
  return OSGetAppGamename();
}
