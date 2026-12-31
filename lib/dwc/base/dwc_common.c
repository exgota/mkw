#include <rk_types.h>
#include <rvl/os/os.h>
#include <stdio.h>
#include <string.h>

extern void NETGetWirelessMacAddress(u8* macAddr);

typedef struct DWCi_RandContext {
  u64 x;
  u64 mul;
  u64 add;
} DWCi_RandContext;

static DWCi_RandContext s_randCtx;

int DWC_SetCommonKeyValueString(const char* key, const char* value,
                                char* string, char separator) {
  snprintf(string, 0x1000, "%c%s%c%s", separator, key, separator, value);
  return strlen(string);
}

int DWC_AddCommonKeyValueString(const char* key, const char* value, char* string,
                char separator) {
  char* p = strchr(string, '\0');
  DWC_SetCommonKeyValueString(key, value, p, separator);
  return strlen(string);
}

int DWC_GetCommonValueString(const char* key, char* value, const char* string,
                char separator) {
  const char* p;
  const char* q;
  int len;

  if (value == NULL) {
    return -1;
  }

  p = strchr(string, separator);
  if (p == NULL) {
    return -1;
  }

  while (1) {
    if (strncmp(p + 1, key, strlen(key)) == 0 &&
        p[strlen(key) + 1] == separator) {
      break;
    }
    p = strchr(p + 1, separator);
    if (p == NULL) {
      return -1;
    }
    p = strchr(p + 1, separator);
    if (p == NULL) {
      return -1;
    }
  }

  p = strchr(p + 1, separator);
  if (p == NULL) {
    return -1;
  }

  q = strchr(p + 1, separator);
  if (q != NULL) {
    len = q - (p + 1);
  } else {
    len = strlen(p + 1);
  }

  strncpy(value, p + 1, len);
  value[len] = '\0';
  return len;
}

u32 DWCi_GetMathRand32(u32 max) {
  u64 seed;

  if (s_randCtx.x == 0 && s_randCtx.mul == 0 && s_randCtx.add == 0) {
    OSTime tick;
    NETGetWirelessMacAddress((u8*)&seed);
    tick = OSGetTime();
    seed = ((seed >> 24) & 0x00FFFFFF) | (tick << 24);
    s_randCtx.x = seed;
    s_randCtx.mul = 0x5D588B656C078965ULL;
    s_randCtx.add = 0x0000000000269EC3ULL;
  }

  s_randCtx.x = s_randCtx.mul * s_randCtx.x + s_randCtx.add;
  if (max == 0) {
    return (u32)(s_randCtx.x >> 32);
  } else {
    return (u32)(((u64)(s_randCtx.x >> 32) * (u64)max) >> 32);
  }
}

u32 DWCi_WStrlen(const u16* str) {
  u32 len = 0;
  while (*str != 0) {
    str++;
    len++;
  }
  return len;
}
