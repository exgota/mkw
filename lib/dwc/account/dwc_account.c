#include <dwc/common/dwc_init.h>
#include <rk_types.h>
#include <rvl/os/os.h>
#include <stdio.h>
#include <string.h>

typedef struct NETMD5Context {
  u32 state[4];
  u32 count[2];
  u8 buffer[64];
} NETMD5Context;

extern void NETMD5Init(NETMD5Context* ctx);
extern void NETMD5Update(NETMD5Context* ctx, const void* data, u32 len);
extern void NETMD5GetDigest(NETMD5Context* ctx, void* digest);

typedef struct DWCiCRC8Table {
  u8 table[256];
} DWCiCRC8Table;

typedef struct DWCiCRC32Table {
  u32 table[256];
} DWCiCRC32Table;

extern void MATHi_CRC8InitTable(DWCiCRC8Table* table, u8 poly);
extern void MATHi_CRC32InitTableRev(DWCiCRC32Table* table, u32 poly);
extern u8 MATH_CalcCRC8(const DWCiCRC8Table* table, const void* data, u32 len);
extern u32 MATH_CalcCRC32(const DWCiCRC32Table* table, const void* data, u32 len);
extern u64 DWCi_Auth_GetConsoleUserId(void);

typedef struct DWCAccLoginId {
  u32 id_data;
  u32 userid_lo32;
  u32 playerid;
} DWCAccLoginId;

typedef struct DWCAccFriendKey {
  u32 id_data;
  u32 friendkey_lo32;
  u32 friendkey_hi32;
} DWCAccFriendKey;

typedef struct DWCAccGsProfileId {
  u32 id_data;
  s32 id;
  u32 reserved;
} DWCAccGsProfileId;

typedef union DWCAccFriendData {
  DWCAccLoginId login_id;
  DWCAccFriendKey friend_key;
  DWCAccGsProfileId gs_profile_id;
  struct {
    u32 id_data;
    u32 data[2];
  } flags;
} DWCAccFriendData;

typedef struct DWCAccUserData {
  s32 size;
  DWCAccLoginId pseudo;
  DWCAccLoginId authentic;
  s32 gs_profile_id;
  s32 flag;
  u32 gamecode;
  s32 reserved[5];
  u32 crc32;
} DWCAccUserData;

#define DWC_ACC_FRIENDDATA_NODATA 0
#define DWC_ACC_FRIENDDATA_LOGIN_ID 1
#define DWC_ACC_FRIENDDATA_FRIEND_KEY 2
#define DWC_ACC_FRIENDDATA_GS_PROFILE_ID 3

#define DWC_ACC_USERID_HI32_MASK 0x000007FFU
#define DWC_ACC_FLAGS_MASK 0x001FFFFFU
#define DWC_ACC_FLAGS_SHIFT 11
#define DWC_ACC_TYPE_MASK 0x3U
#define DWC_ACC_IS_BUDDY_FLAG 0x4U
#define DWC_ACC_DIRTY_FLAG 0x1

static inline u32 DWCi_Acc_SwapEndian32(u32 x) {
  x = ((x >> 8) & 0x00FF00FFU) | ((x << 8) & 0xFF00FF00U);
  return (x >> 16) | (x << 16);
}

static inline u32 DWCi_Acc_GetFlags(const DWCAccLoginId* id) {
  return id->id_data >> DWC_ACC_FLAGS_SHIFT;
}

static inline void DWCi_Acc_SetFlags(DWCAccLoginId* id, u32 flags) {
  if ((flags & ~DWC_ACC_FLAGS_MASK) == 0) {
    id->id_data =
        (id->id_data & DWC_ACC_USERID_HI32_MASK) | (flags << DWC_ACC_FLAGS_SHIFT);
  }
}

static inline u32 DWCi_Acc_GetType(const DWCAccLoginId* id) {
  return (id->id_data >> DWC_ACC_FLAGS_SHIFT) & DWC_ACC_TYPE_MASK;
}

static inline void DWCi_Acc_SetType(DWCAccLoginId* id, u32 type) {
  DWCi_Acc_SetFlags(id, (DWCi_Acc_GetFlags(id) & ~DWC_ACC_TYPE_MASK) | type);
}

static inline u64 DWCi_Acc_CalcFriendKey(s32 profile_id, u32 gamecode, s32 alg) {
  u32 buf[2];
  u64 result;
  s32 crc;
  s32 i;

  buf[0] = (u32)profile_id;
  buf[1] = gamecode;
  // MWCC schedules the two words together when the byte and halfword
  // swaps are separate passes.
  for (i = 0; i < 2; i++) {
    u32 x = buf[i];
    buf[i] = ((x >> 8) & 0x00FF00FFU) | ((x << 8) & 0xFF00FF00U);
  }
  for (i = 0; i < 2; i++) {
    u32 x = buf[i];
    buf[i] = (x >> 16) | (x << 16);
  }

  switch (alg) {
  case 0: {
    DWCiCRC8Table table;
    MATHi_CRC8InitTable(&table, 7);
    crc = MATH_CalcCRC8(&table, buf, sizeof(buf)) & 0x7F;
    break;
  }
  case 1: {
    NETMD5Context ctx;
    u8 digest[16];
    NETMD5Init(&ctx);
    NETMD5Update(&ctx, buf, sizeof(buf));
    NETMD5GetDigest(&ctx, digest);
    crc = digest[0] >> 1;
    break;
  }
  }

  result = ((u64)crc << 32) | (u32)profile_id;
  return result;
}

static inline BOOL DWCi_Acc_CheckFriendKeyAlg(u64 friend_key, u32 gamecode, s32 alg) {
  s32 profile_id = (s32)(friend_key & 0xFFFFFFFFULL);
  if (profile_id <= 0) {
    return FALSE;
  }

  if (friend_key != DWCi_Acc_CalcFriendKey(profile_id, gamecode, alg)) {
    s32 i;
    for (i = 0; i < 2; i++) {
      if (alg != i) {
        DWCi_Acc_CalcFriendKey(profile_id, gamecode, i);
      }
    }
    return FALSE;
  }
  return TRUE;
}

static inline s32 DWCi_Acc_FriendKeyToGsProfileId(u64 friend_key, u32 gamecode) {
  s32 pid = (s32)(friend_key & 0xFFFFFFFFULL);
  s32 alg;
  for (alg = 0; alg < 2; alg++) {
    if (DWCi_Acc_CheckFriendKeyAlg(friend_key, gamecode, alg)) {
      return pid;
    }
  }
  return 0;
}

#define DWCi_ACC_CALC_USERDATA_CRC32(userdata, out_crc)                        \
  do {                                                                         \
    DWCiCRC32Table _table;                                                     \
    u32 _buf[sizeof(DWCAccUserData) / sizeof(u32)];                            \
    const u32* _src = (const u32*)(userdata);                                  \
    s32 _i;                                                                    \
    MATHi_CRC32InitTableRev(&_table, 0xEDB88320U);                                         \
    for (_i = 0; _i < (s32)(sizeof(DWCAccUserData) / sizeof(u32)); _i++) {     \
      _buf[_i] = DWCi_Acc_SwapEndian32(_src[_i]);                              \
    }                                                                          \
    (out_crc) =                                                                \
        MATH_CalcCRC32(&_table, _buf, sizeof(DWCAccUserData) - sizeof(u32));      \
  } while (0)

static inline void DWCi_Acc_U64ToBase32(u64 val, s32 digits, char* out) {
  const char* table = "0123456789abcdefghijklmnopqrstuv";
  s32 i;
  for (i = digits - 1; i >= 0; i--) {
    out[i] = table[val & 0x1F];
    val >>= 5;
  }
  out[digits] = '\0';
}

u64 DWCi_Acc_GetUserId(const DWCAccLoginId* loginid) {
  return ((u64)(loginid->id_data & DWC_ACC_USERID_HI32_MASK) << 32) |
         loginid->userid_lo32;
}

u32 DWCi_Acc_GetPlayerId(const DWCAccLoginId* loginid) {
  return loginid->playerid;
}

void DWCi_Acc_SetUserId(DWCAccLoginId* loginid, u64 userid) {
  u32 hi = (u32)(userid >> 32);
  if ((hi & ~DWC_ACC_USERID_HI32_MASK) == 0) {
    loginid->id_data = (loginid->id_data & ~DWC_ACC_USERID_HI32_MASK) | hi;
  }
  loginid->userid_lo32 = (u32)userid;
}

void DWCi_Acc_SetPlayerId(DWCAccLoginId* loginid, u32 playerid) {
  loginid->playerid = playerid;
}

BOOL DWC_isBuddyFriendData(const DWCAccFriendData* frienddata) {
  if (DWCi_Acc_GetType(&frienddata->login_id) == DWC_ACC_FRIENDDATA_GS_PROFILE_ID) {
    return (DWCi_Acc_GetFlags(&frienddata->login_id) & DWC_ACC_IS_BUDDY_FLAG) ? TRUE
                                                                             : FALSE;
  }
  return FALSE;
}

u32 DWC_GetFriendDataType(const DWCAccFriendData* frienddata) {
  return DWCi_Acc_GetType(&frienddata->login_id);
}

void DWCi_SetBuddyFriendData(DWCAccFriendData* frienddata) {
  if (DWCi_Acc_GetType(&frienddata->login_id) == DWC_ACC_FRIENDDATA_GS_PROFILE_ID) {
    u32 flags = DWCi_Acc_GetFlags(&frienddata->login_id);
    flags = (flags & ~DWC_ACC_IS_BUDDY_FLAG) | DWC_ACC_IS_BUDDY_FLAG;
    DWCi_Acc_SetFlags(&frienddata->login_id, flags);
  }
}

#pragma push
#pragma opt_propagation off
BOOL DWC_checkFriendKey(const DWCAccUserData* userdata, u64 friend_key) {
  u32 gamecode = userdata->gamecode;
  return DWCi_Acc_CheckFriendKeyAlg(friend_key, gamecode, 1);
}
#pragma pop

void DWCi_Acc_LoginIdToUserName(const DWCAccLoginId* loginid, u32 gamecode, char* username) {
  char userid_str[21];
  char playerid_str[21];

  DWCi_Acc_U64ToBase32(DWCi_Acc_GetUserId(loginid), 9, userid_str);
  DWCi_Acc_U64ToBase32(DWCi_Acc_GetPlayerId(loginid), 7, playerid_str);
  snprintf(username, 21, "%s%c%c%c%c%s", userid_str, (gamecode >> 24) & 0xFF,
           (gamecode >> 16) & 0xFF, (gamecode >> 8) & 0xFF, gamecode & 0xFF,
           playerid_str);
}

void DWCi_Acc_CreateUserData(DWCAccUserData* userdata, u32 gamecode) {
  u64 seed;
  u64 uid;

  memset(userdata, 0, sizeof(DWCAccUserData));
  userdata->size = sizeof(DWCAccUserData);
  userdata->gs_profile_id = 0;
  userdata->gamecode = gamecode;

  seed = (u32)OSGetTime();
  uid = DWCi_Auth_GetConsoleUserId();
  DWCi_Acc_SetUserId(&userdata->pseudo, uid);
  seed = seed * 0x5D588B656C078965ULL + 0x0000000000269EC3ULL;
  DWCi_Acc_SetPlayerId(&userdata->pseudo, (u32)(seed >> 32));
  DWCi_Acc_SetType(&userdata->pseudo, DWC_ACC_FRIENDDATA_LOGIN_ID);

  DWCi_Acc_SetType(&userdata->authentic, DWC_ACC_FRIENDDATA_NODATA);

  DWCi_ACC_CALC_USERDATA_CRC32(userdata, userdata->crc32);
  userdata->flag |= DWC_ACC_DIRTY_FLAG;
}

void DWCi_Acc_CreateTempLoginId(DWCAccLoginId* loginid) {
  u64 seed;
  u64 uid;

  seed = (u32)OSGetTime();
  uid = DWCi_Auth_GetConsoleUserId();
  DWCi_Acc_SetUserId(loginid, uid);
  seed = seed * 0x5D588B656C078965ULL + 0x0000000000269EC3ULL;
  DWCi_Acc_SetPlayerId(loginid, (u32)(seed >> 32));
  DWCi_Acc_SetType(loginid, DWC_ACC_FRIENDDATA_LOGIN_ID);
}

BOOL DWCi_Acc_CheckConsoleUserId(const DWCAccLoginId* loginid) {
  return DWCi_Acc_GetUserId(loginid) == DWCi_Auth_GetConsoleUserId();
}

BOOL DWCi_Acc_IsValidLoginId(const DWCAccLoginId* loginid) {
  return DWCi_Acc_GetType(loginid) == DWC_ACC_FRIENDDATA_LOGIN_ID;
}

BOOL DWCi_Acc_IsAuthentic(const DWCAccUserData* userdata) {
  return DWCi_Acc_GetType(&userdata->authentic) == DWC_ACC_FRIENDDATA_LOGIN_ID;
}

BOOL DWC_isValidFriendData(const DWCAccFriendData* frienddata) {
  return DWCi_Acc_GetType(&frienddata->login_id) != DWC_ACC_FRIENDDATA_NODATA;
}

void DWC_CreateUserData(DWCAccUserData* userdata) {
  DWCi_Acc_CreateUserData(userdata, DWCi_GetGamecode());
}

BOOL DWC_checkUserData(const DWCAccUserData* userdata) {
  u32 crc;
  DWCi_ACC_CALC_USERDATA_CRC32(userdata, crc);
  return crc == userdata->crc32;
}

BOOL DWC_CheckHasProfile(const DWCAccUserData* userdata) {
  BOOL hasAuth =
      (DWCi_Acc_GetType(&userdata->authentic) == DWC_ACC_FRIENDDATA_LOGIN_ID &&
       userdata->gs_profile_id > 0);
  return hasAuth ? TRUE : FALSE;
}

void DWCi_Acc_SetLoginIdToUserData(DWCAccUserData* userdata, const DWCAccLoginId* loginid,
                 s32 gs_profile_id) {
  userdata->authentic = *loginid;
  userdata->gs_profile_id = gs_profile_id;
  DWCi_ACC_CALC_USERDATA_CRC32(userdata, userdata->crc32);
  userdata->flag |= DWC_ACC_DIRTY_FLAG;
}

BOOL DWC_checkDirtyFlag(const DWCAccUserData* userdata) {
  return userdata->flag & DWC_ACC_DIRTY_FLAG;
}

void fn_800EC324(DWCAccUserData* userdata);

void DWC_ClearDirtyFlag(DWCAccUserData* userdata) {
  fn_800EC324(userdata);
}

void fn_800EC324(DWCAccUserData* userdata) {
  userdata->flag &= ~DWC_ACC_DIRTY_FLAG;
  DWCi_ACC_CALC_USERDATA_CRC32(userdata, userdata->crc32);
}

s32 DWC_getGsProfileId(const DWCAccUserData* userdata,
                const DWCAccFriendData* frienddata) {
  u32 type = DWCi_Acc_GetType(&frienddata->login_id);
  switch (type) {
  case DWC_ACC_FRIENDDATA_FRIEND_KEY: {
    u64 fkey = ((u64)frienddata->friend_key.friendkey_hi32 << 32) |
               frienddata->friend_key.friendkey_lo32;
    return DWCi_Acc_FriendKeyToGsProfileId(fkey, userdata->gamecode);
  }
  case DWC_ACC_FRIENDDATA_GS_PROFILE_ID:
    return frienddata->gs_profile_id.id;
  case DWC_ACC_FRIENDDATA_LOGIN_ID:
    return -1;
  default:
    return 0;
  }
}

#pragma push
#pragma opt_propagation off
u64 DWC_CreateFriendKey(const DWCAccUserData* userdata) {
  u64 result = 0;
  s32 pid = userdata->gs_profile_id;
  if (pid != 0) {
    result = DWCi_Acc_CalcFriendKey(pid, userdata->gamecode, 1);
  }
  return result;
}
#pragma pop

void DWC_createFriendKeyToken(DWCAccFriendData* frienddata, u64 friend_key) {
  memset(frienddata, 0, sizeof(DWCAccFriendData));
  frienddata->friend_key.friendkey_lo32 = (u32)friend_key;
  frienddata->friend_key.friendkey_hi32 = (u32)(friend_key >> 32);
  DWCi_Acc_SetType(&frienddata->login_id, DWC_ACC_FRIENDDATA_FRIEND_KEY);
}

void DWC_SetGsProfileId(DWCAccFriendData* frienddata, s32 gs_profile_id) {
  memset(frienddata, 0, sizeof(DWCAccFriendData));
  frienddata->gs_profile_id.id = gs_profile_id;
  DWCi_Acc_SetType(&frienddata->login_id, DWC_ACC_FRIENDDATA_GS_PROFILE_ID);
}

void DWC_LoginIdToUserName(const DWCAccUserData* userdata,
                 const DWCAccFriendData* frienddata, char* username) {
  DWCi_Acc_LoginIdToUserName(&frienddata->login_id, userdata->gamecode, username);
}

BOOL DWC_isEqualFriendData(const DWCAccFriendData* a, const DWCAccFriendData* b) {
  u32 typeA = DWCi_Acc_GetType(&a->login_id);
  u32 typeB = DWCi_Acc_GetType(&b->login_id);

  if (typeA != typeB) {
    return FALSE;
  }

  if (typeA == DWC_ACC_FRIENDDATA_GS_PROFILE_ID) {
    return a->gs_profile_id.id == b->gs_profile_id.id;
  }
  if (typeA == DWC_ACC_FRIENDDATA_LOGIN_ID) {
    return DWCi_Acc_GetUserId(&a->login_id) == DWCi_Acc_GetUserId(&b->login_id) &&
           DWCi_Acc_GetPlayerId(&a->login_id) == DWCi_Acc_GetPlayerId(&b->login_id);
  }
  if (typeA == DWC_ACC_FRIENDDATA_FRIEND_KEY) {
    u64 ka = ((u64)a->friend_key.friendkey_hi32 << 32) |
             a->friend_key.friendkey_lo32;
    u64 kb = ((u64)b->friend_key.friendkey_hi32 << 32) |
             b->friend_key.friendkey_lo32;
    return ka == kb;
  }
  return FALSE;
}
