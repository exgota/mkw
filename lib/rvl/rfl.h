#pragma once

// Parts of RVLFaceLib, the Mii library in the main executable, that StaticR
// uses. lib/rfl holds its source.

#include <rk_types.h>

#include <rvl/gx/gx.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RFL_NAME_LEN 10
#define RFL_CREATOR_LEN 10
#define RFL_CREATEID_LEN 8
#define RFL_DATABASE_SIZE 100

typedef enum { RFLAge_Child, RFLAge_Adult, RFLAge_Elder, RFLAge_All } RFLAge;

typedef enum {
  RFLDataSource_Official,
  RFLDataSource_Hidden,
  RFLDataSource_Controller1,
  RFLDataSource_Controller2,
  RFLDataSource_Controller3,
  RFLDataSource_Controller4,
  RFLDataSource_Default,
  RFLDataSource_Middle,
} RFLDataSource;

typedef enum {
  RFLErrcode_Success,
  RFLErrcode_NotAvailable,
  RFLErrcode_NANDCommandfail,
  RFLErrcode_Loadfail,
  RFLErrcode_Savefail,
  RFLErrcode_Fatal,
  RFLErrcode_Busy,
  RFLErrcode_Broken,
  RFLErrcode_Exist,
  RFLErrcode_DBFull,
  RFLErrcode_DBNodata,
} RFLErrcode;

typedef enum {
  RFLMiddleDBType_HiddenRandom,
  RFLMiddleDBType_HiddenNewer,
  RFLMiddleDBType_HiddenOlder,
  RFLMiddleDBType_Random,
  RFLMiddleDBType_UserSet,
  RFLMiddleDBType_Reserved1,
} RFLMiddleDBType;

typedef enum {
  RFLRace_Black,
  RFLRace_White,
  RFLRace_Asian,
  RFLRace_All
} RFLRace;

typedef enum { RFLSex_Male, RFLSex_Female, RFLSex_All } RFLSex;

typedef struct RFLCreateID {
  u8 data[RFL_CREATEID_LEN];
} RFLCreateID;

typedef struct RFLStoreData {
  u8 dummy[0x4c];
} RFLStoreData;

typedef struct RFLMiddleDB {
  u8 dummy[0x18];
} RFLMiddleDB;

typedef struct RFLAdditionalInfo {
  wchar_t name[RFL_NAME_LEN + 1];                 // [+0x00]
  wchar_t creator[RFL_CREATOR_LEN + 1];           // [+0x16]
  RFLCreateID createID;                           // [+0x2c]
  u32 sex : 1;                                    // [+0x34]
  u32 bmonth : 4;
  u32 bday : 5;
  u32 color : 4;
  u32 favorite : 1;
  u32 height : 7;
  u32 build : 7;
  u32 reserved : 3;
  GXColor skinColor;                              // [+0x38]
} RFLAdditionalInfo;

typedef struct RFLIconSetting {
  u16 width;
  u16 height;
  u32 bgType;
  GXColor bgColor;
  BOOL drawXluOnly;
} RFLIconSetting;

u32 RFLGetWorkSize(BOOL deluxeTex);
RFLErrcode RFLInitRes(void* workBuffer, void* resBuffer, u32 resSize,
                      BOOL deluxeTex);
RFLErrcode RFLGetAsyncStatus(void);
RFLErrcode RFLWaitAsync(void);
const char* RFLGetArcFilePath(void);

BOOL RFLIsAvailableOfficialData(u16 index);
BOOL RFLSearchOfficialData(const RFLCreateID* id, u16* index);
//! @brief Find a built-in guest Mii by its ID.
BOOL RFL_searchDefaultData(const RFLCreateID* id, u16* index);
RFLErrcode RFLGetStoreData(void* dst, RFLDataSource source, u16 index);
RFLErrcode RFLGetAdditionalInfo(RFLAdditionalInfo* info, RFLDataSource source,
                                RFLMiddleDB* db, u16 index);
GXColor RFLGetFavoriteColor(u32 color);

RFLErrcode RFLLoadControllerAsync(s32 chan);
BOOL RFLIsAvailableControllerData(s32 chan, u16 index);

u32 RFLGetMiddleDBBufferSize(u16 size);
void RFLInitMiddleDB(RFLMiddleDB* db, RFLMiddleDBType type, void* buffer,
                     u16 size);
RFLErrcode RFLUpdateMiddleDBAsync(RFLMiddleDB* db);
u16 RFLGetMiddleDBStoredSize(const RFLMiddleDB* db);
void RFLSetMiddleDBRandomMask(RFLMiddleDB* db, RFLSex sex, RFLAge age,
                              RFLRace race);
void RFLSetMiddleDBHiddenMask(RFLMiddleDB* db, RFLSex sex);
RFLErrcode RFLAddMiddleDBStoreData(RFLMiddleDB* db, const void* data);

RFLErrcode RFLMakeIcon(void* buf, RFLDataSource source, RFLMiddleDB* db,
                       u16 index, u32 expression,
                       const RFLIconSetting* setting);

// Compare two Miis. `flags` selects the features. Returns 0 if they agree.
s32 fn_800CB2B0(u32 flags, u32* outDiff, RFLDataSource source0,
                RFLMiddleDB* db0, u16 index0, RFLDataSource source1,
                RFLMiddleDB* db1, u16 index1);
s32 fn_800CB3E0(u32 flags, u32* outDiff, const void* data0, const void* data1);
s32 fn_800CB550(u32 flags, u32* outDiff, const void* data0,
                RFLDataSource source1, RFLMiddleDB* db1, u16 index1);

// Pack a Mii for another console, and unpack one that was received.
void fn_800CC050(void* packet, u16 slot, RFLDataSource source, u16 index,
                 RFLMiddleDB* db);
s32 RFL_wiFiInfo2MiddleDB(RFLMiddleDB* db, const void* info, u16 aid, u32 slot);
s32 RFL_wiFiInfo2Raw(void* storeData, const void* info, u16 aid, u32 slot);

#ifdef __cplusplus
}
#endif
