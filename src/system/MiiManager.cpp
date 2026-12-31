// Some names from Pulsar and mkw-sp (MIT, Copyright (c) 2021-2023 Pablo
// Stebler).

#include "MiiManager.hpp"

#include <system/GameScene.hpp>
#include <system/InitScene.hpp>
#include <system/Mii.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>
#include <system/SaveDataManager.hpp>

namespace nw4r {
namespace g3d {

class ScnRfl {
public:
  u8 _000[0x110];
  u8 mCharModel[1];                               // [this+0x110]
};

} // namespace g3d

namespace math {
u32 CntBit1(u32 x);
} // namespace math
} // namespace nw4r

extern "C" {
// nw4r::g3d::ScnRfl
nw4r::g3d::ScnRfl* ScnRfl_Construct(void* allocator, u32* size, u32 resolution,
                               u32 expressionFlags, u32 userDataSize,
                               BOOL hasModel);
BOOL ScnRfl_SetupCharModel(nw4r::g3d::ScnRfl* model, RFLDataSource source, u16 index,
                 RFLMiddleDB* db);
void ScnRfl_ReplaceCharModel(nw4r::g3d::ScnRfl* model, const void* charModel);

BOOL isMii(s32 characterId);
}

namespace System {
struct AlignedColor : GXColor {
  AlignedColor(const GXColor& color) : GXColor(color) {}
} __attribute__((aligned(4)));

static const RFLSex REPLACEMENT_SEXES[2] = {RFLSex_Male, RFLSex_Female};

// A macro because the original compares in place.
#define IS_SAME_ID(a, b)                                                       \
  (((const u32*)(a))[0] == ((const u32*)(b))[0] &&                             \
   ((const u32*)(a))[1] == ((const u32*)(b))[1])

static inline u8 getPlayerCount(const RaceConfig::Scenario& scenario) {
  return scenario.mPlayerCount;
}

static inline const RaceConfig::Player&
getPlayer(const RaceConfig::Scenario& scenario, u8 idx) {
  return scenario.mPlayers[idx];
}

static inline RaceConfig::Player& getPlayer(RaceConfig::Scenario& scenario,
                                            u8 idx) {
  return scenario.mPlayers[idx];
}

// The original reaches the players of one loop in two different ways.
static inline const RaceConfig::Player*
getPlayerPointer(const RaceConfig::Scenario& scenario, u8 idx) {
  return &scenario.mPlayers[idx];
}

//! @brief Count the used Miis in one mask.
static inline u16 countBits(const u8* mask) {
  int i;
  u16 count = 0;
  for (i = 0; i < MiiRandomParam::MASK_SIZE; i++) {
    count += nw4r::math::CntBit1(mask[i]);
  }
  return count;
}

void MiiManager::RandomDatabase::init(EGG::Heap* heap) {
  for (u16 i = 0; i < DATABASE_COUNT; i++) {
    mBuffers[i] = heap->alloc(RFLGetMiddleDBBufferSize(RFL_DATABASE_SIZE), 4);
    RFLInitMiddleDB(&mDatabases[i], RFLMiddleDBType_Random, mBuffers[i],
                    RFL_DATABASE_SIZE);
    RFLSetMiddleDBRandomMask(&mDatabases[i], REPLACEMENT_SEXES[i], RFLAge_All, RFLRace_All);
    RFLUpdateMiddleDBAsync(&mDatabases[i]);
    RFLWaitAsync();
    RFLUpdateMiddleDBAsync(&mDatabases[i]);
    RFLWaitAsync();
  }
  _20 = 99;
}

void MiiManager::RandomDatabase::update(s32 idx) {
  RFLUpdateMiddleDBAsync(&mDatabases[idx]);
  RFLWaitAsync();
}

void MiiManager::RandomDatabase::getMii(s32 index, u16* dbIndex,
                                        RFLMiddleDB** db) {
  *dbIndex = index % RFL_DATABASE_SIZE;
  *db = &mDatabases[(u16)(index / RFL_DATABASE_SIZE)];
}

void MiiManager::updateRandomReplacements() {
  for (int i = 0; i < 2; i++) {
    for (u16 j = 0; j < RandomDatabase::DATABASE_COUNT; j++) {
      mReplacements[i].update(j);
    }
    mReplacements[i]._20 = 0;
  }
}

static inline SaveDataManager* getSaveDataManager() {
  return SaveDataManager::spInstance;
}

bool MiiManager::isLicenseMii(const RFLCreateID* id) {
  const License* license;
  const License* licenses = SaveDataManager::spInstance->getLicense(0);
  bool isLicenseMii = false;
  for (int i = 0; i < LICENSE_COUNT; i++) {
    license = &licenses[(u32)i];
    if (license->mIsValid && IS_SAME_ID(id, &license->mMiiId)) {
      isLicenseMii = true;
      break;
    }
  }
  return isLicenseMii;
}

void Mii::init(s32 type) {
  mType = type;
  mIndex = 0;
  mOwner = -1;
  mIsLoaded = false;
  mFavoriteColor = AlignedColor((GXColor){0xB8, 0x40, 0x30, 0xFF});
  mFavoriteColorId = 0;
  mSource = RFLDataSource_Default;
  mIsGuest = false;
  mIsShown = false;
}

s32 Mii::calcWeight(s32 height, s32 build) const {
  s32 weight = WEIGHT_LIGHT;
  if (build > 150 - height) {
    weight = WEIGHT_HEAVY;
  } else if (build > 104 - height) {
    weight = WEIGHT_MIDDLE;
  }
  return weight;
}

static inline u32 sumCreateId(const RFLCreateID& id) {
  u32 sum = 0;
  for (int i = 0; i < RFL_CREATEID_LEN; i++) {
    sum += id.data[i];
  }
  return sum;
}

inline void MiiManager::getReplacement(u32 sex, u16 index, u16* dbIndex,
                                       RFLMiddleDB** db) {
  u16 group = index / RFL_DATABASE_SIZE;
  *db = &mReplacements[sex].mDatabases[group];
  *dbIndex = index % RFL_DATABASE_SIZE;
}

void Mii::load(u16 index, s32 owner) {
  if (mIsLoaded) {
    return;
  }

  u16 dbIndex;
  RFLDataSource source;
  RFLMiddleDB* db = nullptr;
  if (!getSource(index, owner, mType, &db, &source, &dbIndex)) {
    return;
  }
  if (RFLGetAdditionalInfo(&mInfo, source, db, dbIndex) != RFLErrcode_Success) {
    return;
  }

  f32 unused = 0.0f; // never read, but the original keeps its constant
  mFavoriteColorId = mInfo.color;
  GXColor color __attribute__((aligned(4))) =
      RFLGetFavoriteColor(mFavoriteColorId);
  mFavoriteColor = color;
  mIsLoaded = true;
  mIndex = dbIndex;
  mSource = source;
  s32 build = 0;
  build += mInfo.build;
  s32 height = 0;
  height += mInfo.height;
  mWeight = calcWeight(height, build);
  s32 type = mType;
  mDatabase = db;
  mOwner = owner;
  mIsGuest = false;
  if (type == TYPE_DEFAULT) {
    mIsGuest = true;
  } else if (type == TYPE_STORE_DATA || type == TYPE_PLAYER) {
    if (RFL_searchDefaultData(&mInfo.createID, nullptr)) {
      mIsGuest = true;
    }
  }

  mReplacementIndex = -1;
  mReplacementDatabase = nullptr;
  mReplacementSource = RFLDataSource_Default;
  BOOL isShown;
  if (!(isShown = getSaveDataManager()->getShowMiisFlag()) && !mIsGuest && mType != TYPE_RANDOM &&
      !MiiManager::isLicenseMii(&mInfo.createID)) {
    RFLMiddleDB* replacementDatabase;
    u16 replacementIndex;
    MiiManager::spInstance->getReplacement(
        mInfo.sex, (u16)sumCreateId(mInfo.createID) % RFL_DATABASE_SIZE,
        &replacementIndex, &replacementDatabase);
    mReplacementSource = RFLDataSource_Middle;
    mReplacementDatabase = replacementDatabase;
    mReplacementIndex = replacementIndex;
  }
}

void Mii::setStoreData(const RFLStoreData* data) {
  memcpy(&mStoreData, data, sizeof(mStoreData));
  load(0, -1);
}

bool Mii::getStoreData(RFLStoreData* data) const {
  bool result = false;
  if (mSource == RFLDataSource_Official || mSource == RFLDataSource_Default) {
    if (RFLGetStoreData(data, mSource, mIndex) == RFLErrcode_Success) {
      result = true;
    }
  }
  return result;
}

static const RFLDataSource CONTROLLER_SOURCES[4] = {
    RFLDataSource_Controller1, RFLDataSource_Controller2,
    RFLDataSource_Controller3, RFLDataSource_Controller4};

bool Mii::getSource(u16 index, s32 owner, s32 type, RFLMiddleDB** db,
                    RFLDataSource* source, u16* dbIndex) const {
  bool result = true;
  switch (type) {
  case TYPE_OFFICIAL:
    *source = RFLDataSource_Official;
    *dbIndex = index;
    *db = nullptr;
    break;
  case TYPE_DEFAULT:
    *source = RFLDataSource_Default;
    *dbIndex = index;
    *db = nullptr;
    break;
  case TYPE_CONTROLLER:
    *source = CONTROLLER_SOURCES[owner];
    *dbIndex = index;
    *db = nullptr;
    break;
  case TYPE_PLAYER:
    *source = RFLDataSource_Middle;
    *dbIndex = index;
    *db = &MiiManager::spInstance->mPlayerDatabases[(u16)owner];
    break;
  case TYPE_HIDDEN: {
    *source = RFLDataSource_Middle;
    u16 group = index / RFL_DATABASE_SIZE;
    *db = &MiiManager::spInstance->mHiddenDatabases[group];
    *dbIndex = index - group * RFL_DATABASE_SIZE;
    break;
  }
  case TYPE_RANDOM: {
    *source = RFLDataSource_Middle;
    u16 group = index / RFL_DATABASE_SIZE;
    *db = &MiiManager::spInstance->mRandomDatabases[group];
    *dbIndex = index - group * RFL_DATABASE_SIZE;
    break;
  }
  case TYPE_STORE_DATA:
    *source = RFLDataSource_Middle;
    *db = MiiManager::spInstance->getStoreDatabase();
    *dbIndex = MiiManager::spInstance->setStoreMii(&mStoreData);
    break;
  default:
    result = false;
    break;
  }
  return result;
}

nw4r::g3d::ScnRfl* Mii::createModel(void* allocator, u32 resolution,
                                    u32 expressionFlags,
                                    nw4r::g3d::ScnRfl* other,
                                    u32 userDataSize) {
  if (!mIsLoaded) {
    return nullptr;
  }

  u32 size;
  nw4r::g3d::ScnRfl* model;
  if (other != nullptr) {
    model = ScnRfl_Construct(allocator, &size, resolution, expressionFlags,
                        userDataSize, FALSE);
  } else {
    model = ScnRfl_Construct(allocator, &size, resolution, expressionFlags,
                        userDataSize, TRUE);
  }

  if (model != nullptr) {
    if (other != nullptr) {
      ScnRfl_ReplaceCharModel(model, other->mCharModel);
    } else {
      u16 error = 0;
      if (mType == TYPE_STORE_DATA) {
        error = MiiManager::spInstance->setStoreMii(&mStoreData);
      }
      if (MiiManager::spInstance->mForceShown || mReplacementIndex < 0 ||
          mIsShown) {
        if (error != 0 || !ScnRfl_SetupCharModel(model, mSource, mIndex, mDatabase)) {
          model = nullptr;
        }
      } else {
        if (error != 0 || !ScnRfl_SetupCharModel(model, mReplacementSource,
                                       mReplacementIndex,
                                       mReplacementDatabase)) {
          model = nullptr;
        }
      }
    }
  }
  return model;
}

nw4r::g3d::ScnRfl* Mii::setupModel(nw4r::g3d::ScnRfl* model,
                                   nw4r::g3d::ScnRfl* other) {
  if (!mIsLoaded) {
    return nullptr;
  }

  if (other != nullptr) {
    ScnRfl_ReplaceCharModel(model, other->mCharModel);
  } else {
    u16 error = 0;
    if (mType == TYPE_STORE_DATA) {
      error = MiiManager::spInstance->setStoreMii(&mStoreData);
    }
    if (MiiManager::spInstance->mForceShown || mReplacementIndex < 0 ||
        mIsShown) {
      if (error != 0 || !ScnRfl_SetupCharModel(model, mSource, mIndex, mDatabase)) {
        return nullptr;
      }
    } else {
      if (error != 0 || !ScnRfl_SetupCharModel(model, mReplacementSource,
                                     mReplacementIndex, mReplacementDatabase)) {
        return nullptr;
      }
    }
  }
  return model;
}

bool Mii::makeIcon(void* buffer, u32 expression,
                   const RFLIconSetting* setting) {
  if (!mIsLoaded) {
    return false;
  }

  bool result = false;
  u16 error = 0;
  if (mType == TYPE_STORE_DATA) {
    error = MiiManager::spInstance->setStoreMii(&mStoreData);
  }
  if (error == 0) {
    RFLErrcode iconError;
    if (MiiManager::spInstance->mForceShown || mReplacementIndex < 0) {
      iconError =
          RFLMakeIcon(buffer, mSource, mDatabase, mIndex, expression, setting);
    } else {
      iconError = RFLMakeIcon(buffer, mReplacementSource, mReplacementDatabase,
                              mReplacementIndex, expression, setting);
    }
    if (iconError == RFLErrcode_Success) {
      result = true;
    }
  }
  return result;
}

u32 Mii::getIconSize(const RFLIconSetting* setting) {
  return setting->width * setting->height * 2;
}

enum { COMPARE_ALL = 0x7ff };

bool Mii::isSame(const RFLStoreData* other) const {
  if (mType == TYPE_STORE_DATA) {
    return fn_800CB3E0(COMPARE_ALL, nullptr, &mStoreData, other) == 0;
  }
  return fn_800CB550(COMPARE_ALL, nullptr, other, mSource, mDatabase, mIndex) ==
         0;
}

bool Mii::isSame(const Mii& other) const {
  if (mType == TYPE_STORE_DATA) {
    if (other.mType == TYPE_STORE_DATA) {
      return fn_800CB3E0(COMPARE_ALL, nullptr, &mStoreData,
                         &other.mStoreData) == 0;
    }
    return fn_800CB550(COMPARE_ALL, nullptr, &mStoreData, other.mSource,
                       other.mDatabase, other.mIndex) == 0;
  }
  if (other.mType == TYPE_STORE_DATA) {
    return fn_800CB550(COMPARE_ALL, nullptr, &other.mStoreData, mSource,
                       mDatabase, mIndex) == 0;
  }
  return fn_800CB2B0(COMPARE_ALL, nullptr, mSource, mDatabase, mIndex,
                     other.mSource, other.mDatabase, other.mIndex) == 0;
}

} // namespace System

template <>
EGG::TDisposer<System::MiiManager>::~TDisposer() {
  System::MiiManager::destroyInstance();
}

namespace System {

MiiManager* MiiManager::spInstance = nullptr;

MiiManager* MiiManager::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new MiiManager;
  }
  return spInstance;
}

void MiiManager::destroyInstance() {
  if (spInstance != nullptr) {
    MiiManager* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

MiiManager::MiiManager()
    : mWorkBuffer(nullptr), mResource(nullptr), mResourceSize(0),
      mIsReady(false), mAreRandomMiisReady(false), mForceShown(false),
      mStatus(STATUS_BROKEN) {
  for (int i = 0; i < CONTROLLER_COUNT; i++) {
    _2e8[i] = 0;
    mControllerStates[i] = 0;
  }
}

static const RFLSex HIDDEN_SEXES[2] = {RFLSex_Male, RFLSex_Female};

void MiiManager::init(EGG::Heap* heap) {
  bool isLoaded = false;
  ResourceManager::getInstance()->loadSystemResource(
      0, InitScene::spInstance->mHeapCollection
             .mpHeaps[HeapCollection::HEAP_ID_MEM1]);
  mResource = ResourceManager::getInstance()->getFileCopy(
      0, (char*)RFLGetArcFilePath(),
      InitScene::spInstance->mHeapCollection
          .mpHeaps[HeapCollection::HEAP_ID_MEM1],
      &mResourceSize, 0x20);
  if (mResource != nullptr) {
    isLoaded = true;
  }
  ResourceManager::getInstance()->unmountArchive(0);

  if (isLoaded) {
    mWorkBuffer = heap->alloc(RFLGetWorkSize(TRUE), 4);
    RFLErrcode error = RFLInitRes(mWorkBuffer, mResource, mResourceSize, TRUE);
    if (error == RFLErrcode_NANDCommandfail || error == RFLErrcode_Fatal) {
      mStatus = STATUS_BROKEN;
      return;
    }
    if (error == RFLErrcode_Success) {
      mStatus = STATUS_OK;
    } else {
      mStatus = STATUS_ERROR;
    }

    for (int i = 0; i < 2; i++) {
      mHiddenBuffers[i] =
          heap->alloc(RFLGetMiddleDBBufferSize(RFL_DATABASE_SIZE), 4);
      RFLInitMiddleDB(&mHiddenDatabases[i], RFLMiddleDBType_HiddenNewer,
                      mHiddenBuffers[i], RFL_DATABASE_SIZE);
      RFLSetMiddleDBHiddenMask(&mHiddenDatabases[i], HIDDEN_SEXES[i]);
      RFLUpdateMiddleDBAsync(&mHiddenDatabases[i]);
      RFLWaitAsync();
      mHiddenCounts[i] = RFLGetMiddleDBStoredSize(&mHiddenDatabases[i]);
    }

    for (int i = 0; i < 3; i++) {
      mRandomBuffers[i] =
          heap->alloc(RFLGetMiddleDBBufferSize(RFL_DATABASE_SIZE), 4);
      RFLInitMiddleDB(&mRandomDatabases[i], RFLMiddleDBType_Random,
                      mRandomBuffers[i], RFL_DATABASE_SIZE);
      RFLSetMiddleDBRandomMask(&mRandomDatabases[i], RFLSex_All, RFLAge_All,
                               (RFLRace)i);
    }

    mStoreBuffer = heap->alloc(RFLGetMiddleDBBufferSize(1), 4);
    RFLInitMiddleDB(&mStoreDatabase, RFLMiddleDBType_UserSet, mStoreBuffer, 1);

    for (int i = 0; i < MAX_PLAYER_COUNT; i++) {
      mPlayerBuffers[i] = heap->alloc(RFLGetMiddleDBBufferSize(2), 4);
      RFLInitMiddleDB(&mPlayerDatabases[i], RFLMiddleDBType_Reserved1,
                      mPlayerBuffers[i], 2);
    }

    for (int i = 0; i < 2; i++) {
      mReplacements[i].init(heap);
    }

    mHeap = heap;
    mIsReady = true;
    findOfficialMiis();
    updateRandomMiis();
  } else {
    mStatus = STATUS_NO_RESOURCE;
  }
}

MiiManager::~MiiManager() {
  if (mIsReady) {
    mHeap->free(mWorkBuffer);
    mHeap->free(mHiddenBuffers);
    if (mRandomBuffers != nullptr) {
      mHeap->free(mRandomBuffers);
    }
    mHeap->free(mStoreBuffer);
  }
}

void MiiManager::findOfficialMiis() {
  mOfficialCount = 0;
  for (u16 i = 0; i < RFL_DATABASE_SIZE; i++) {
    mOfficialIndices[i] = -1;
  }

  for (u32 i = 0; i < RFL_DATABASE_SIZE; i++) {
    if (RFLIsAvailableOfficialData(i)) {
      RFLAdditionalInfo info;
      if (RFLGetAdditionalInfo(&info, RFLDataSource_Official, nullptr, i) ==
              RFLErrcode_Success &&
          info.favorite == TRUE) {
        mOfficialIndices[mOfficialCount] = i;
        mOfficialCount++;
      }
    }
  }

  for (u32 i = 0; i < RFL_DATABASE_SIZE; i++) {
    if (RFLIsAvailableOfficialData(i)) {
      RFLAdditionalInfo info;
      if (RFLGetAdditionalInfo(&info, RFLDataSource_Official, nullptr, i) ==
              RFLErrcode_Success &&
          info.favorite == FALSE) {
        mOfficialIndices[mOfficialCount] = i;
        mOfficialCount++;
      }
    }
  }
}

void MiiManager::updateRandomMiis() {
  if (mIsReady) {
    for (int i = 0; i < 3; i++) {
      if (mRandomBuffers[i] != nullptr) {
        RFLUpdateMiddleDBAsync(&mRandomDatabases[i]);
        if (RFLWaitAsync() == RFLErrcode_Success) {
          mAreRandomMiisReady = true;
        }
      }
    }
  }
}

RFLMiddleDB* MiiManager::getStoreDatabase() { return &mStoreDatabase; }

u16 MiiManager::setStoreMii(const RFLStoreData* data) {
  u16 result = 0;
  RFLInitMiddleDB(&mStoreDatabase, RFLMiddleDBType_UserSet, mStoreBuffer, 1);
  if (RFLAddMiddleDBStoreData(&mStoreDatabase, data) != RFLErrcode_Success) {
    result = 0xff;
  }
  return result;
}

bool MiiManager::getStoreData(RFLStoreData* data, const RFLCreateID* id) {
  RFLDataSource source;
  u16 index;
  return !search(id, &source, &index)
             ? false
             : RFLGetStoreData(data, source, index) == RFLErrcode_Success;
}

extern "C" BOOL isMii(s32 characterId) {
  BOOL result = FALSE;
  if (characterId >= MII_S_A_MALE && characterId <= MII_L) {
    result = TRUE;
  }
  return result;
}

bool MiiManager::search(const RFLCreateID* id, RFLDataSource* source,
                        u16* index) {
  bool isFound = false;
  if (!spInstance->mIsReady) {
    return false;
  }

  u16 dbIndex;
  if (RFLSearchOfficialData(id, &dbIndex)) {
    if (source != nullptr) {
      *source = RFLDataSource_Official;
    }
    if (index != nullptr) {
      *index = dbIndex;
    }
    isFound = true;
  } else if (RFL_searchDefaultData(id, &dbIndex)) {
    if (source != nullptr) {
      *source = RFLDataSource_Default;
    }
    if (index != nullptr) {
      *index = dbIndex;
    }
    isFound = true;
  }
  return isFound;
}

s32 MiiManager::getStatus() {
  if (spInstance == nullptr) {
    return STATUS_BROKEN;
  }
  return spInstance->mStatus;
}

s32 MiiManager::getKind(const RFLCreateID* id) {
  if (!spInstance->mIsReady) {
    return -1;
  }

  u16 index;
  if (RFLSearchOfficialData(id, &index)) {
    return 0;
  }
  return RFL_searchDefaultData(id, &index) ? 1 : -1;
}

Mii* MiiManager::createPlayer(s32 playerId, EGG::Heap* heap) {
  // Eight byte aligned in the original.
  union {
    RFLCreateID id;
    f64 align;
  };
  if (RaceConfig::spInstance->mMenuScenario.mPlayers[playerId].mMii.getCreateId(
          &id)) {
    return create(&id, heap);
  }
  return createDefault((u8)(playerId % 6), heap);
}

Mii* MiiManager::create(const RFLCreateID* id, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  switch (getKind(id)) {
  case 0:
    return createOfficial(id, heap);
  case 1:
    return createDefault(id, heap);
  default:
    return nullptr;
  }
}

Mii* MiiManager::createOfficial(s32 idx, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  s8 officialIndex = mOfficialIndices[idx];
  if (officialIndex == -1) {
    return nullptr;
  }
  u16 index = officialIndex;
  if (!RFLIsAvailableOfficialData(index)) {
    return nullptr;
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_OFFICIAL);
  mii->load(index, -1);
  return mii;
}

Mii* MiiManager::createOfficial(const RFLCreateID* id, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  u16 index;
  if (!RFLSearchOfficialData(id, &index)) {
    return nullptr;
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_OFFICIAL);
  mii->load(index, -1);
  return mii;
}

Mii* MiiManager::createDefault(u16 index, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_DEFAULT);
  mii->load(index, -1);
  return mii;
}

Mii* MiiManager::createDefault(const RFLCreateID* id, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  u16 index;
  if (!RFL_searchDefaultData(id, &index)) {
    return nullptr;
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_DEFAULT);
  mii->load(index, -1);
  return mii;
}

Mii* MiiManager::createOfficial(EGG::Heap* heap, MiiRandomParam* param,
                                Util::Random* random, const s16* indices,
                                u32 count) {
  u16 index;
  Mii* mii = nullptr;
  if (count != 0) {
    index = indices[(u16)random->nextU32(count)];
    mii = new (heap, 4) Mii(Mii::TYPE_OFFICIAL);
    mii->load(index, -1);
    param->use(param->mOfficialMask, index);
  }
  return mii;
}

bool MiiManager::areMiisShown() {
  return SaveDataManager::spInstance->areMiisShown();
}

Mii* MiiManager::createHidden(EGG::Heap* heap, MiiRandomParam* param,
                              Util::Random* random) {
  Mii* mii = nullptr;
  if (!areMiisShown()) {
    return nullptr;
  }

  u16 counts[2];
  for (u8 i = 0; i < 2; i++) {
    counts[i] = 0;
    if (param->mSex == RFLSex_Male && i == RFLSex_Female) {
      continue;
    }
    if (param->mSex == RFLSex_Female && i == RFLSex_Male) {
      continue;
    }
    if (param->mIsUnique) {
      u8 usedCount = countBits(param->mHiddenMasks[i]);
      counts[i] = mHiddenCounts[i] - usedCount;
    } else {
      counts[i] = mHiddenCounts[i];
    }
  }

  u16 total = counts[0] + counts[1];
  if (total == 0) {
    return nullptr;
  }

  u32 sex = random->nextU32(total) < counts[0] ? 0 : 1;
  u16 index = 0;
  u16 count;
  if (param->mIsUnique) {
    count = counts[sex];
    if (count != 0) {
      u32 choice = random->nextU32(count);
      u16 unusedCount = 0;
      index = 0;
      for (u8 i = 0; i < mHiddenCounts[sex]; i++) {
        if (!param->isUsed(param->mHiddenMasks[sex], i)) {
          index = i;
          unusedCount++;
        }
        if (unusedCount > choice) {
          break;
        }
      }
    }
  } else {
    count = counts[sex];
    if (count != 0) {
      index = random->nextU32(count);
    }
  }

  if (count != 0) {
    u16 dbIndex = index + sex * RFL_DATABASE_SIZE;
    mii = new (heap, 4) Mii(Mii::TYPE_HIDDEN);
    mii->load(dbIndex, -1);
    param->use(param->mHiddenMasks[sex], index);
  }
  return mii;
}

Mii* MiiManager::createGenerated(EGG::Heap* heap, MiiRandomParam* param,
                                 Util::Random* random) {
  u8 counts[3];
  u16 total = 0;
  for (int i = 0; i < 3; i++) {
    counts[i] = RFL_DATABASE_SIZE - countBits(param->mRandomMasks[i]);
    total += counts[i];
  }
  if (total == 0) {
    total = 3 * RFL_DATABASE_SIZE;
  }

  u16 choice = random->nextU32(total);
  u16 unusedCount = 0;
  u16 index = 0;
  for (u8 i = 0; i < total; i++) {
    s32 group = i / RFL_DATABASE_SIZE;
    if (!param->isUsed(param->mRandomMasks[group],
                       i - group * RFL_DATABASE_SIZE)) {
      index = i;
      unusedCount++;
    }
    if (unusedCount > choice) {
      break;
    }
  }

  u16 groupIndex;
  s32 group = index / RFL_DATABASE_SIZE;
  groupIndex = index - group * RFL_DATABASE_SIZE;
  Mii* mii = new (heap, 4) Mii(Mii::TYPE_RANDOM);
  mii->load(groupIndex + group * RFL_DATABASE_SIZE, -1);
  param->use(param->mRandomMasks[group], groupIndex);
  return mii;
}

static const RFLSex SEXES[3] = {RFLSex_Male, RFLSex_Female, RFLSex_All};
extern const u32 MAX_CANDIDATE_COUNT = 200;

Mii* MiiManager::createRandom(MiiRandomParam* param, Util::Random* random,
                              EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }
  if (random == nullptr) {
    random = &mRandom;
  }

  if (param->mIsGame) {
    bool hasMii = false;
    for (u8 i = 0; i < getPlayerCount(RaceConfig::spInstance->mRaceScenario);
         i++) {
      s32 playerType = getPlayer(RaceConfig::spInstance->mRaceScenario, i).mPlayerType;
      if ((playerType == RaceConfig::Player::TYPE_REAL_LOCAL ||
           playerType == RaceConfig::Player::TYPE_UNUSED) &&
          isMii(getPlayerPointer(RaceConfig::spInstance->mRaceScenario, i)
                    ->mCharacterId)) {
        hasMii = true;
        break;
      }
    }
    if (!hasMii) {
      return nullptr;
    }
  }

  s16 candidates[MAX_CANDIDATE_COUNT];
  u16 candidateCount = 0;
  for (u16 i = 0; i < mOfficialCount; i++) {
    bool isAllowed = true;
    if (param->mIsUnique &&
        param->isUsed(param->mOfficialMask, mOfficialIndices[i])) {
      isAllowed = false;
    }

    if (isAllowed && !areMiisShown()) {
      isAllowed = false;
      for (u8 j = 0; j < LICENSE_COUNT; j++) {
        const License* license = SaveDataManager::spInstance->getLicense(j);
        u16 index;
        if (license->mIsValid &&
            RFLSearchOfficialData(
                reinterpret_cast<const RFLCreateID*>(&license->mMiiId),
                &index) &&
            index == mOfficialIndices[i]) {
          isAllowed = true;
          break;
        }
      }
    }

    if (isAllowed && !param->mAllowPlayerMiis) {
      for (u8 j = 0; isAllowed && j < RaceConfig::spInstance->mRaceScenario
                                          .mPlayerCount;
           j++) {
        if (RaceConfig::spInstance->mRaceScenario.mPlayers[j].mPlayerType ==
            RaceConfig::Player::TYPE_REAL_LOCAL) {
          union {
            RFLCreateID id;
            f64 align;
          };
          u16 index;
          if (RaceConfig::spInstance->mMenuScenario.mPlayers[j]
                  .mMii.getCreateId(&id) &&
              RFLSearchOfficialData(&id, &index) &&
              index == mOfficialIndices[i]) {
            isAllowed = false;
          }
        }
      }
    }

    if (isAllowed && param->mSex != RFLSex_All) {
      RFLAdditionalInfo info;
      RFLGetAdditionalInfo(&info, RFLDataSource_Official, nullptr,
                           mOfficialIndices[i]);
      if (info.sex != SEXES[param->mSex]) {
        isAllowed = false;
      }
    }

    if (isAllowed) {
      candidates[candidateCount++] = mOfficialIndices[i];
      if (param->mPreferFavorites) {
        RFLAdditionalInfo info;
        if (RFLGetAdditionalInfo(&info, RFLDataSource_Official, nullptr,
                                 mOfficialIndices[i]) == RFLErrcode_Success &&
            info.favorite == TRUE) {
          candidates[candidateCount++] = mOfficialIndices[i];
        }
      }
    }
  }
  for (u16 i = candidateCount; i < MAX_CANDIDATE_COUNT; i++) {
    candidates[i] = -1;
  }

  u16 chance = random->nextU32(100);
  Mii* mii;
  if (!areMiisShown() || chance <= param->mOfficialChance) {
    mii = createOfficial(heap, param, random, candidates, candidateCount);
    if (mii == nullptr) {
      mii = param->mOfficialChance < 100 ? createHidden(heap, param, random)
                                         : nullptr;
      if (mii == nullptr) {
        if (param->mAllowNone) {
          return mii;
        }
        mii = createGenerated(heap, param, random);
      }
    }
  } else {
    mii = createHidden(heap, param, random);
    if (mii == nullptr) {
      mii = createOfficial(heap, param, random, candidates, candidateCount);
      if (mii == nullptr) {
        if (param->mAllowNone) {
          return mii;
        }
        mii = createGenerated(heap, param, random);
      }
    }
  }
  return mii;
}

Mii* MiiManager::createGenerated(u32 weight0, u32 weight1, u32 weight2,
                                 Util::Random* random, EGG::Heap* heap) {
  Util::Random localRandom;
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }
  if (random == nullptr) {
    random = &localRandom;
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_RANDOM);
  u32 weight01 = weight0 + weight1;
  if (weight2 + weight01 == 0) {
    delete mii;
    return nullptr;
  }

  u32 choice = random->nextU32(weight2 + weight01);
  s32 group;
  if (choice < weight0) {
    group = 0;
  } else {
    group = 2;
    if (choice < weight01) {
      group = 1;
    }
  }
  u32 index = random->nextU32(RFL_DATABASE_SIZE);
  mii->load(index + group * RFL_DATABASE_SIZE, -1);
  return mii;
}

Mii* MiiManager::createGenerated(MiiGroupParam* param, Util::Random* random,
                                 EGG::Heap* heap) {
  Util::Random localRandom;
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }
  if (random == nullptr) {
    random = &localRandom;
  }

  // The compiler only picks the original register when this weight is a sum.
  u32 weight0 = 0;
  weight0 += param->mWeights[0];
  u32 weight01 = weight0 + param->mWeights[1];
  u32 total = param->mWeights[2] + weight01;
  if (total == 0) {
    return nullptr;
  }

  u32 choice = random->nextU32(total);
  s32 group;
  if (choice < weight0) {
    group = 0;
  } else {
    group = 2;
    if (choice < weight01) {
      group = 1;
    }
  }
  u32 groupChoice =
      random->nextU32(RFL_DATABASE_SIZE - countBits(param->mMasks[group]));
  u16 unusedCount = 0;
  u16 index = 0;
  for (u8 i = 0; i < RFL_DATABASE_SIZE; i++) {
    if (!param->isUsed(param->mMasks[group], i)) {
      index = i;
      unusedCount++;
    }
    if (unusedCount > groupChoice) {
      break;
    }
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_RANDOM);
  mii->load(index + group * RFL_DATABASE_SIZE, -1);
  param->use(param->mMasks[group], index);
  return mii;
}

Mii* MiiManager::create(const RFLStoreData* data, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_STORE_DATA);
  mii->setStoreData(data);
  return mii;
}

Mii* MiiManager::createController(s32 chan, u16 index, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  if (RFLIsAvailableControllerData(chan, index)) {
    Mii* mii = new (heap, 4) Mii(Mii::TYPE_CONTROLLER);
    mii->load(index, chan);
    return mii;
  }
  return nullptr;
}

void MiiManager::loadController(s32 chan) {
  if (RFLLoadControllerAsync(chan) == RFLErrcode_Busy) {
    _2e8[chan] = 0;
    mControllerStates[(u8)chan] = 1;
  }
}

s32 MiiManager::calcController() {
  for (int i = 0; i < CONTROLLER_COUNT; i++) {
    if (mControllerStates[i] == 1) {
      switch (RFLGetAsyncStatus()) {
      case RFLErrcode_Success:
      case RFLErrcode_NANDCommandfail:
        mControllerStates[i] = 2;
        return 1;
      case RFLErrcode_Busy:
        return 0;
      default:
        mControllerStates[i] = 0;
        return 2;
      }
    }
  }
  return 3;
}

Mii* MiiManager::createPlayer(s32 playerId, u16 index, EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1];
  }

  Mii* mii = new (heap, 4) Mii(Mii::TYPE_PLAYER);
  mii->load(index, playerId);
  return mii;
}

void MiiManager::writePacket(void* packet, const Mii* mii, u16 slot) {
  fn_800CC050(packet, slot, mii->mSource, mii->mIndex, nullptr);
}

bool MiiManager::readPacket(const void* info, u16 aid, u32 slot) {
  bool result = false;
  s32 error = RFL_wiFiInfo2MiddleDB(&mPlayerDatabases[aid], info, aid, slot);
  if (error == RFLErrcode_Success || error == RFLErrcode_DBNodata) {
    result = true;
  }
  return result;
}

bool MiiManager::readPacket(RFLStoreData* data, const void* info, u16 aid,
                            u32 slot) {
  bool result = false;
  if (RFL_wiFiInfo2Raw(data, info, aid, slot) == RFLErrcode_Success) {
    result = true;
  }
  return result;
}

void MiiRandomParam::init(u16 officialChance, bool isUnique,
                          bool allowPlayerMiis, bool allowNone,
                          bool preferFavorites, s32 sex, bool isGame) {
  set(officialChance, isUnique, allowPlayerMiis, allowNone, preferFavorites,
      sex, isGame);
  reset();
}

void MiiRandomParam::set(u16 officialChance, bool isUnique,
                         bool allowPlayerMiis, bool allowNone,
                         bool preferFavorites, s32 sex, bool isGame) {
  mOfficialChance = officialChance;
  mIsUnique = isUnique;
  mAllowPlayerMiis = allowPlayerMiis;
  mAllowNone = allowNone;
  mPreferFavorites = preferFavorites;
  mSex = sex;
  mIsGame = isGame;
}

void MiiRandomParam::reset() {
  for (int i = 0; i < MASK_SIZE; i++) {
    mOfficialMask[i] = 0;
    for (int j = 0; j < 2; j++) {
      mHiddenMasks[j][i] = 0;
    }
    for (int j = 0; j < 3; j++) {
      mRandomMasks[j][i] = 0;
    }
  }
}

void MiiRandomParam::split(u16 index, u8* byte, u8* bit) const {
  *byte = index >> 3;
  *bit = index & 7;
}

bool MiiRandomParam::isUsed(const u8* mask, u16 index) const {
  u8 byte = index >> 3;
  return mask[byte] & (1 << (index & 7));
}

u16 MiiRandomParam::count(const u8* mask) const {
  return countBits(mask);
}

void MiiRandomParam::use(u8* mask, u16 index) {
  u8 byte = index >> 3;
  mask[byte] = mask[byte] | 1 << (index & 7);
}

void MiiRandomParam::release(u8* mask, u16 index) {
  u8 byte = index >> 3;
  mask[byte] &= ~(1 << (index & 7));
}

void MiiGroupParam::init(u16 weight0, u16 weight1, u16 weight2, u8 _32) {
  mWeights[0] = weight0;
  mWeights[1] = weight1;
  mWeights[2] = weight2;
  this->_32 = _32;
  reset();
}

void MiiGroupParam::reset() {
  for (int i = 0; i < MASK_SIZE; i++) {
    for (int j = 0; j < 3; j++) {
      mMasks[j][i] = 0;
    }
  }
}

void MiiGroupParam::split(u16 index, u8* byte, u8* bit) const {
  *byte = index >> 3;
  *bit = index & 7;
}

bool MiiGroupParam::isUsed(const u8* mask, u16 index) const {
  u8 byte = index >> 3;
  return mask[byte] & (1 << (index & 7));
}

u16 MiiGroupParam::count(const u8* mask) const {
  return countBits(mask);
}

void MiiGroupParam::use(u8* mask, u16 index) {
  u8 byte = index >> 3;
  mask[byte] = mask[byte] | 1 << (index & 7);
}

void MiiGroupParam::release(u8* mask, u16 index) {
  u8 byte = index >> 3;
  mask[byte] &= ~(1 << (index & 7));
}

} // namespace System
