// ASH/ASR decompression adapted from:
// https://github.com/doldecomp/ogws/blob/master/src/egg/core/eggDecomp.cpp
#include "eggDecomp.hpp"

#include <decomp.h>

#define getSZSExpandSize(src)                                                  \
  ((src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7])

#define getASExpandSize(src) ((src[5] << 16) | (src[6] << 8) | src[7])

namespace EGG {
namespace Decomp {

enum {
  cTreeLiteral = 0,
  cTreeBackRef = 1,
  cTreeMax = 2,

  cNode9Min = 1 << 9,
  cNode12Min = 1 << 11,

  cNodeLeft = 1 << 14,
  cNodeRight = 1 << 15,
  cNodeIndexMask = (1 << 14) - 1,
};

u8* sWorkArea = 0;
int sStreamBit[cTreeMax] = {};
int sNextNodeID[cTreeMax] = {};
int sStreamByte[cTreeMax] = {};
u32 sStreamData[cTreeMax] = {};

s32 decode(const u8* src, u8* dst) {
  switch (checkCompressed(src)) {
  case TYPE_SZS:
    return decodeSZS(src, dst);
  case TYPE_ASH:
    return decodeASH(src, dst);
  case TYPE_ASR:
    return decodeASR(src, dst);
  default:
    return -1;
  }
}

s32 decodeSZS(const u8* src, u8* dst) {

  long expandSize = getSZSExpandSize(src);
  long srcIdx = 0x10;
  u8 code = 0;

  u8 byte;

  for (long destIdx = 0; destIdx < expandSize; code >>= 1) {
    if (!code) {
      code = 0x80;
      byte = src[srcIdx++];
    }

    // Direct copy (code bit = 1)
    if (byte & code) {
      dst[destIdx++] = src[srcIdx++];
    }
    // RLE compressed data (code bit = 0)
    else {
      // Lower nibble of byte1 + byte2
      long distToDest = (src[srcIdx] << 8) | src[srcIdx + 1];
      srcIdx += sizeof(u8) * 2;
      long runSrcIdx = destIdx - (distToDest & 0xfff);

      // Upper nibble of byte 1
      long runLen = ((distToDest >> 12) == 0) ? src[srcIdx++] + 0x12
                                              : (distToDest >> 12) + 2;

      for (; runLen > 0; runLen--, destIdx++, runSrcIdx++) {
        dst[destIdx] = dst[runSrcIdx - 1];
      }
    }

    // Prepare next code bit
  }

  return expandSize;
}

s32 decodeASH(const u8* pSrc, u8* pDst) {
  int node9;
  int dstIdx;
  int root9, root12;
  int node12;

  u16 *pLeft9, *pRight9;
  u16 *pLeft12, *pRight12;
  u16* pStack;

  u32 expandSize = pSrc[5] << 16 | pSrc[6] << 8 | pSrc[7];
  u32 backRefOfs = pSrc[8] << 24 | pSrc[9] << 16 | pSrc[10] << 8 | pSrc[11];

  pLeft9 = reinterpret_cast<u16*>(sWorkArea);
  pRight9 = pLeft9 + 0xFFC / sizeof(u16);
  pLeft12 = pRight9 + 0xFFC / sizeof(u16);
  pRight12 = pLeft12 + 0x3FFC / sizeof(u16);
  pStack = pRight12 + 0x3FFC / sizeof(u16);

  sStreamByte[cTreeLiteral] = 0xC;
  sStreamByte[cTreeBackRef] = backRefOfs;

  sStreamBit[cTreeLiteral] = sStreamBit[cTreeBackRef] = 0;

  sNextNodeID[cTreeLiteral] = cNode9Min;
  sNextNodeID[cTreeBackRef] = cNode12Min;

  getBitsCode(pSrc, 32, cTreeLiteral);
  getBitsCode(pSrc, 32, cTreeBackRef);

  root9 = readTree9(pSrc, pLeft9, pRight9, pStack);
  root12 = readTree12(pSrc, pLeft12, pRight12, pStack);

  dstIdx = 0;
  while (dstIdx < expandSize) {
    for (node9 = root9; node9 >= cNode9Min;) {
      if (getBit1c(pSrc, cTreeLiteral) != 0) {
        node9 = pRight9[node9];
      } else {
        node9 = pLeft9[node9];
      }
    }

    if (node9 < 0x100) {
      pDst[dstIdx++] = static_cast<u8>(node9);
      continue;
    }

    for (node12 = root12; node12 >= cNode12Min;) {
      if (getBit1c(pSrc, cTreeBackRef) != 0) {
        node12 = pRight12[node12];
      } else {
        node12 = pLeft12[node12];
      }
    }

    int runIdx = dstIdx - node12 - 1;
    node9 -= 253;

    for (; node9 > 0; node9--, dstIdx++, runIdx++) {
      pDst[dstIdx] = pDst[runIdx];
    }
  }

  return dstIdx;
}

s32 decodeASR(const u8* in, u8* out) {
  int model_index;
  int symbol;
  int out_pos;
  u32 literal_code;
  u32 dist_code;
  u32 step;
  int target_size;
  int dist_in_pos;
  int copy_src;
  int literal_in_pos;
  u32 literal_range;
  u32 range_adjust;
  int low_bound;
  int high_bound;
  u32* count9;
  u32* countsum9;
  u32* count11;
  u32* countsum11;
  u32 dist_range;
  u32 literal_low;
  u32 dist_low;
  int i;
  int j;
  int dist_model_size;
  u32 scaled_value;

  target_size = (in[5] << 16) | (in[6] << 8) | in[7];
  dist_in_pos = (in[8] << 24) | (in[9] << 16) | (in[10] << 8) | in[11];
  dist_model_size = (in[4] & 0x80) ? 0x1000 : 0x200;
  literal_range = 0xFFFFFFFF;
  dist_range = 0xFFFFFFFF;
  literal_low = 0;
  dist_low = 0;

  count9 = reinterpret_cast<u32*>(sWorkArea);
  countsum9 = count9 + 0x200;
  count11 = countsum9 + 0x201;
  countsum11 = count11 + 0x1000;

  countsum9[0] = countsum11[0] = 0;

  for (i = 0; i < 0x200; i++) {
    count9[i] = 1;
    countsum9[i + 1] = countsum9[i] + 1;
  }

  for (i = 0; i < dist_model_size; i++) {
    count11[i] = 1;
    countsum11[i + 1] = countsum11[i] + 1;
  }

  out_pos = 0;
  literal_in_pos = 0x10;
  literal_code = (in[12] << 24) | (in[13] << 16) | (in[14] << 8) | in[15];
  dist_code = (in[dist_in_pos] << 24) | (in[dist_in_pos + 1] << 16) |
              (in[dist_in_pos + 2] << 8) | in[dist_in_pos + 3];
  dist_in_pos += 4;

  while (out_pos < target_size) {
    step = literal_range / countsum9[0x200];
    scaled_value = (literal_code - literal_low) / step;
    low_bound = 0;
    high_bound = 0x200;

    while (low_bound < high_bound) {
      model_index = (low_bound + high_bound) >> 1;
      if (scaled_value < countsum9[model_index]) {
        high_bound = model_index;
      } else {
        low_bound = model_index + 1;
      }
    }

    while (model_index >= 0) {
      if ((countsum9[model_index] <= scaled_value) &&
          (scaled_value < countsum9[model_index + 1]))
        break;
      model_index--;
    }
    symbol = model_index;

    literal_low += step * countsum9[symbol];
    literal_range = step * count9[symbol];
    count9[symbol]++;

    while (++model_index <= 0x200) {
      countsum9[model_index]++;
    }

    if (countsum9[0x200] >= 0x10000) {
      countsum9[0] = 0;
      for (j = 0; j < 0x200; j++) {
        count9[j] = (count9[j] >> 1) | 1;
        countsum9[j + 1] = countsum9[j] + count9[j];
      }
    }

    while ((literal_low & 0xFF000000) ==
           ((literal_low + literal_range) & 0xFF000000)) {
      literal_low <<= 8;
      literal_range <<= 8;
      literal_code = in[literal_in_pos++] + (literal_code << 8);
    }
    while (literal_range < 0x10000) {
      range_adjust = 0x10000 - (literal_low & 0xFFFF);
      literal_range = range_adjust << 8;
      literal_low <<= 8;
      literal_code = in[literal_in_pos++] + (literal_code << 8);
    }

    if (symbol < 0x100) {
      out[out_pos++] = (u8)symbol;
      continue;
    }

    step = dist_range / countsum11[dist_model_size];
    scaled_value = (dist_code - dist_low) / step;
    low_bound = 0;
    high_bound = dist_model_size;

    while (low_bound < high_bound) {
      model_index = (low_bound + high_bound) >> 1;
      if (scaled_value < countsum11[model_index]) {
        high_bound = model_index;
      } else {
        low_bound = model_index + 1;
      }
    }

    while (model_index >= 0) {
      if ((countsum11[model_index] <= scaled_value) &&
          (scaled_value < countsum11[model_index + 1]))
        break;
      model_index--;
    }

    copy_src = out_pos - model_index - 1;
    symbol -= 0xFD;
    while (symbol > 0) {
      out[out_pos] = out[copy_src++];
      symbol--;
      out_pos++;
    }

    dist_low += step * countsum11[model_index];
    dist_range = step * count11[model_index];
    count11[model_index]++;

    while (++model_index <= dist_model_size) {
      countsum11[model_index]++;
    }

    if (countsum11[dist_model_size] >= 0x10000) {
      countsum11[0] = 0;
      for (j = 0; j < dist_model_size; j++) {
        count11[j] = (count11[j] >> 1) | 1;
        countsum11[j + 1] = countsum11[j] + count11[j];
      }
    }

    while ((dist_low & 0xFF000000) ==
           ((dist_low + dist_range) & 0xFF000000)) {
      dist_low <<= 8;
      dist_range <<= 8;
      dist_code = in[dist_in_pos++] + (dist_code << 8);
    }

    while (dist_range < 0x10000) {
      range_adjust = 0x10000 - (dist_low & 0xFFFF);
      dist_range = range_adjust << 8;
      dist_low <<= 8;
      dist_code = in[dist_in_pos++] + (dist_code << 8);
    }
  }

  return out_pos;
}

CompressionType checkCompressed(const u8* src) {
  if ((src[0] == 'Y') && (src[1] == 'a') && (src[2] == 'z'))
    return TYPE_SZS;
  if ((src[0] == 'A') && (src[1] == 'S') && (src[2] == 'H'))
    return TYPE_ASH;
  if ((src[0] == 'A') && (src[1] == 'S') && (src[2] == 'R'))
    return TYPE_ASR;

  return TYPE_UNKNOWN;
}

s32 getExpandSize(const u8* src) {
  switch (checkCompressed(src)) {
  case TYPE_SZS:
    return getSZSExpandSize(src);
  case TYPE_ASH:
    return getASExpandSize(src);
  case TYPE_ASR:
    return getASExpandSize(src);
  default:
    return -1;
  }
}

int getBitsCode(const u8* pData, int size, int tree) {
  int byteIdx = sStreamByte[tree];
  int bitIdx = sStreamBit[tree];
  u32 bits = sStreamData[tree];

  int code = 0;

  if (bitIdx + size > 32) {
    u32 newBits = pData[byteIdx + 0] << 24 | pData[byteIdx + 1] << 16 |
                  pData[byteIdx + 2] << 8 | pData[byteIdx + 3];

    int oldPos = 32 - size;
    int newPos = 64 - size - bitIdx;
    code = bits >> oldPos | newBits >> newPos;

    bitIdx += size - 32;

    sStreamData[tree] = newBits << bitIdx;
    sStreamBit[tree] = bitIdx;
    sStreamByte[tree] = byteIdx + sizeof(u32);
  } else if (bitIdx + size == 32) {
    code = bits >> (32 - size);

    sStreamData[tree] = pData[byteIdx + 0] << 24 | pData[byteIdx + 1] << 16 |
                        pData[byteIdx + 2] << 8 | pData[byteIdx + 3];

    sStreamByte[tree] = byteIdx + sizeof(u32);
    sStreamBit[tree] = 0;
  } else {
    code = bits >> (32 - size);
    sStreamData[tree] = bits << size;
    sStreamBit[tree] = bitIdx + size;
  }

  return code;
}

int getBit1c(const u8* pData, int tree) {
  int byteIdx = sStreamByte[tree];
  int bitIdx = sStreamBit[tree];
  u32 bits = sStreamData[tree];

  int code = bits >> 31;

  if (bitIdx == 31) {
    sStreamData[tree] = pData[byteIdx + 0] << 24 | pData[byteIdx + 1] << 16 |
                        pData[byteIdx + 2] << 8 | pData[byteIdx + 3];

    sStreamByte[tree] = byteIdx + sizeof(u32);
    sStreamBit[tree] = 0;
  } else {
    sStreamData[tree] = bits << 1;
    sStreamBit[tree] = bitIdx + 1;
  }

  return code;
}

int readTree9(const u8* pData, u16* pLeft, u16* pRight, u16* pStack) {
  u32 index, index2;
  index2 = sNextNodeID[cTreeLiteral];
  index = index2;

  int sp = 0;

  while (true) {
    if (getBit1c(pData, cTreeLiteral) != 0) {
      pStack[sp] = cNodeRight | index;
      pStack[sp + 1] = cNodeLeft | index;
      index++;
      index2++;

      sp += 2;
      continue;
    }

    int code = getBitsCode(pData, 9, cTreeLiteral);

    while (true) {
      u16 node = pStack[--sp];

      if (node & cNodeRight) {
        pRight[node & cNodeIndexMask] = code;
        code = node & cNodeIndexMask;

        if (sp == 0) {
          return code;
        }
      } else {
        pLeft[node & cNodeIndexMask] = code;
        index = index2;
        break;
      }
    }
  }
}

int readTree12(const u8* pData, u16* pLeft, u16* pRight, u16* pStack) {
  u32 index, index2;
  index2 = sNextNodeID[cTreeBackRef];
  index = index2;

  int sp = 0;

  while (true) {
    if (getBit1c(pData, cTreeBackRef) != 0) {
      pStack[sp] = cNodeRight | index;
      pStack[sp + 1] = cNodeLeft | index;
      index++;
      index2++;

      sp += 2;
      continue;
    }

    int code = getBitsCode(pData, 11, cTreeBackRef);

    while (true) {
      u16 node = pStack[--sp];

      if (node & cNodeRight) {
        pRight[node & cNodeIndexMask] = code;
        code = node & cNodeIndexMask;

        if (sp == 0) {
          return code;
        }
      } else {
        pLeft[node & cNodeIndexMask] = code;
        index = index2;
        break;
      }
    }
  }
}

} // namespace Decomp
} // namespace EGG
