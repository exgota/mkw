#include <rk_types.h>

typedef struct DWCiCRC8Table {
  u8 table[256];
} DWCiCRC8Table;

typedef struct DWCiCRC32Table {
  u32 table[256];
} DWCiCRC32Table;

void MATHi_CRC8InitTable(DWCiCRC8Table* table, u8 poly) {
  u32 r;
  u32 i;
  s32 j;
  u8* t = table->table;

  for (i = 0; i < 256; i++) {
    r = i;
    for (j = 0; j < 8; j++) {
      if (r & 0x80) {
        r = (r << 1) ^ poly;
      } else {
        r <<= 1;
      }
    }
    t[i] = (u8)r;
  }
}

void MATHi_CRC32InitTableRev(DWCiCRC32Table* table, u32 poly) {
  u32 r;
  u32 i;
  s32 j;
  u32* t = table->table;

  for (i = 0; i < 256; i++) {
    r = i;
    for (j = 0; j < 8; j++) {
      if (r & 1) {
        r = (r >> 1) ^ poly;
      } else {
        r >>= 1;
      }
    }
    t[i] = r;
  }
}

static inline void DWCi_CRC8Init(u8* ctx) {
  *ctx = 0;
}

static inline void DWCi_CRC8Update(u8* ctx, const DWCiCRC8Table* table,
                                   const void* input, u32 len) {
  u32 r = *ctx;
  u32 i;
  const u8* p = (const u8*)input;

  for (i = 0; i < len; i++) {
    r = table->table[(r ^ *p++) & 0xFF];
  }
  *ctx = (u8)r;
}

u8 MATH_CalcCRC8(const DWCiCRC8Table* table, const void* data, u32 len) {
  u8 ctx;
  DWCi_CRC8Init(&ctx);
  DWCi_CRC8Update(&ctx, table, data, len);
  return ctx;
}

u32 MATH_CalcCRC32(const DWCiCRC32Table* table, const void* data, u32 len) {
  u32 i;
  u32 crc = 0xFFFFFFFFU;
  const u8* p = (const u8*)data;
  const u32* t = table->table;

  for (i = 0; i < len; i++) {
    crc = (crc >> 8) ^ t[(crc ^ *p++) & 0xFF];
  }
  return ~crc;
}
