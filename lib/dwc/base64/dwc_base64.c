#include <rk_types.h>
#include <string.h>

extern void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size);

static const char* s_base64Table =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-";

int DWC_Base64Encode(const char* src, const u32 srclen, char* dst,
                     const u32 dstlen) {
  u32 needed;
  u32 chars;
  const char* p;
  const char* end;
  char* out;

  needed = (srclen / 3) * 4 + (srclen % 3 ? 4 : 0);
  if (dst == NULL) {
    return (int)needed;
  }
  if (dstlen < needed) {
    return -1;
  }

  p = src;
  end = src + srclen;
  out = dst;
  while (p != end) {
    int rem = end - p;
    u32 bits = (u32)(rem * 8);
    int n;
    u8 buf[3];

    chars = bits / 6 + (bits % 6 ? 1 : 0);
    n = rem >= 3 ? 3 : rem;

    memset(buf, 0, sizeof(buf));
    DWCi_Np_CPUCopyFast(buf, p, (u32)n);

    out[0] = s_base64Table[buf[0] >> 2];
    if (chars >= 2) {
      out[1] = s_base64Table[((buf[0] & 3) << 4) | (buf[1] >> 4)];
    } else {
      out[1] = '*';
    }
    if (chars >= 3) {
      out[2] = s_base64Table[((buf[1] & 0xF) << 2) | (buf[2] >> 6)];
    } else {
      out[2] = '*';
    }
    if (chars >= 4) {
      out[3] = s_base64Table[buf[2] & 0x3F];
    } else {
      out[3] = '*';
    }

    p += n;
    out += 4;
  }

  return out - dst;
}

int DWC_Base64Decode(const char* src, const u32 srclen, char* dst,
                     const u32 dstlen) {
  s32 len;
  s32 written;
  s32 i;
  s32 j;
  const char* in;
  char* out;
  s8 buf[4];

  if (srclen % 4 != 0) {
    return -1;
  }

  len = 0;
  for (i = 0; i < (s32)srclen; i++) {
    if (src[i] != '*') {
      len += 6;
    }
  }
  len = len / 8;

  if (dst == NULL) {
    return len;
  }
  if (dstlen < (u32)len) {
    return -1;
  }
  if (srclen == 0) {
    dst[0] = '\0';
    return 0;
  }

  in = src;
  out = dst;
  do {
    for (j = 0; j < 4; j++) {
      if (in[j] >= 'A' && in[j] <= 'Z') {
        buf[j] = in[j] - 'A';
      } else if (in[j] >= 'a' && in[j] <= 'z') {
        buf[j] = in[j] - 'a' + 26;
      } else if (in[j] >= '0' && in[j] <= '9') {
        buf[j] = in[j] - '0' + 52;
      } else if (in[j] == '.') {
        buf[j] = 62;
      } else if (in[j] == '-') {
        buf[j] = 63;
      } else {
        buf[j] = 0;
      }
    }
    in += 4;

    out[0] = (buf[0] << 2) | (buf[1] >> 4);
    written = (out + 1) - dst;
    if (written >= len) {
      break;
    }

    out[1] = (buf[1] << 4) | (buf[2] >> 2);
    written = (out + 2) - dst;
    if (written >= len) {
      break;
    }

    out[2] = (buf[2] << 6) | buf[3];
    out += 3;
    written = out - dst;
  } while (written < len);

  return written;
}
