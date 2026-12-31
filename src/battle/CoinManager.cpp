// The coin manager of a coin battle: creation, placement, packet sync, and coin events.
// Note: the trailing 24 B of .data (0x808DCBC0..0x808DCBD8) and 8 B of .bss (0x809C4970..0x809C4978)
// before ObjCrab are left as unclaimed auto objects, matching neighbouring battle/geo splits.
#define EGG_VECTOR3F_DESTRUCTOR
#define OBJECT_GET_CLIP_INFO_OUTLINE
#include "battle/CoinManager.hpp"

#include "battle/ObjBattleCoin.hpp"
#include "field/VectorUtil.hpp"
#include "field/VectorDivide.hpp" // its constants come after those of VectorUtil.hpp
#include "geo/MapObjManager.hpp"
#include "geo/course/ObjPileCoin.hpp"
#include "geo/course/ObjPileCoin2D.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "system/PacketField.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include "system/RaceModeBattle.hpp"
#include <egg/math/eggMatrix.hpp>
#include <nw4r/math/mathTriangular.hpp>

inline EGG::Vector3f::~Vector3f() {}

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f lbl_802A4148; // ez
const EGG::Vector3f& PlayerPointers_getMalCol2(const Kart::KartObjectProxy* kart);
s32 fn_1_1CA14(u32 expBits, u32 mantBits, void* buffer, s32 bitPosition, f32 value);
s32 fn_1_1CAA4(f32* value, u32 expBits, u32 mantBits, const void* buffer, s32 bitPosition);
}

namespace Kart {
class KartSnd {
public:
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3c();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4c();
  virtual void vf50();
  virtual void vf54();
  virtual void vf58();
  virtual void vf5c();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual void vf9c();
  virtual void vfa0();
  virtual void vfa4();
  virtual void vfa8();
  virtual void vfac();
  virtual void vfb0();
  virtual void vfb4();
  virtual void vfb8();
  virtual void vfbc();
  virtual void vfc0();
  virtual void vfc4();
  virtual void vfc8();
  virtual void vfcc();
  virtual void vfd0();
  virtual void vfd4();
  virtual void vfd8();
  virtual void vfdc();
  virtual void vfe0();
  virtual void startSound(u32 soundId, f32 volume); // 0xe4
};
} // namespace Kart

#pragma explicit_zero_data on
#pragma force_active on
static u32 sUnusedZero = 0;          // lbl_1_data_29D58
#pragma force_active reset
static f32 sMoveMinDistance = 8000.0f; // lbl_1_data_29D5C
static u32 sStealFrameStep = 6;      // lbl_1_data_29D60
static u32 sOfflineStartDelay = 120; // lbl_1_data_29D64
#pragma explicit_zero_data reset

static u32 sOnlineStartDelay = 0;    // lbl_1_bss_7288

namespace System {

// Force PacketField<f32> template instantiation before Battle::*Field classes so its weak vtable
// is ordered with the other System::PacketField<T> base vtables at the end of .data.
typedef PacketField<f32> FloatPacketFieldBase;
static const u32 sForcePacketFieldF32 = sizeof(FloatPacketFieldBase);

} // namespace System

namespace Battle {

CoinManager* CoinManager::spInstance = nullptr;

typedef System::RaceConfig::Settings Settings;

namespace {
struct FieldDefaults {
  static u32 onlineFrame;
  static u32 frame;
  static u8 group;
  static u8 player;
  static bool flag;
  static u8 coinsPerWord;
  static u8 word;

  static u8 localPlayerCount;
  static u32 eventCounter;
  static u32 eventType;
  static u8 score;
  static u8 coinIdx;
  static f32 posXZ;
  static f32 posY;
  static f32 angle;
  static u8 totalCount;
  static u8 point;
  static u8 syncPoint;
  static f32 syncPosX;
  static f32 syncPosY;
  static f32 syncPosZ;
};
} // namespace

class OnlineFrameField : public System::PacketField<u32> {
public:
  OnlineFrameField() : PacketField<u32>(FieldDefaults::onlineFrame) {}
  OnlineFrameField(const u32& value_) : PacketField<u32>(value_) {}
  ~OnlineFrameField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

} // namespace Battle

namespace System {
class FrameField : public PacketField<u32> {
public:
  FrameField(const u32& value_) : PacketField<u32>(value_) {}
  s32 pack(void* buffer, s32 bitPosition) override {
    u32 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 32; }
};
} // namespace System

namespace Battle {
using System::FrameField;

class GroupField : public System::PacketField<u8> {
public:
  GroupField() : PacketField<u8>(FieldDefaults::group) {}
  GroupField(const u8& value_) : PacketField<u8>(value_) {}
  ~GroupField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class PlayerField : public System::PacketField<u8> {
public:
  PlayerField() : PacketField<u8>(FieldDefaults::player) {}
  PlayerField(const u8& value_) : PacketField<u8>(value_) {}
  ~PlayerField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class FlagField : public System::PacketField<bool> {
public:
  FlagField();
  FlagField(const bool& value_);
  ~FlagField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class CoinsPerWordField : public System::PacketField<u8> {
public:
  CoinsPerWordField() : PacketField<u8>(FieldDefaults::coinsPerWord) {}
  CoinsPerWordField(const u8& value_) : PacketField<u8>(value_) {}
  ~CoinsPerWordField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class WordField : public System::PacketField<u8> {
public:
  WordField() : PacketField<u8>(FieldDefaults::word) {}
  WordField(const u8& value_) : PacketField<u8>(value_) {}
  ~WordField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class LocalPlayerCountField : public System::PacketField<u8> {
public:
  LocalPlayerCountField() : PacketField<u8>(FieldDefaults::localPlayerCount) {}
  LocalPlayerCountField(const u8& value_) : PacketField<u8>(value_) {}
  ~LocalPlayerCountField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class EventCounterField : public System::PacketField<u32> {
public:
  EventCounterField() : PacketField<u32>(FieldDefaults::eventCounter) {}
  EventCounterField(const u32& value_) : PacketField<u32>(value_) {}
  ~EventCounterField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class EventTypeField : public System::PacketField<u32> {
public:
  EventTypeField() : PacketField<u32>(FieldDefaults::eventType) {}
  EventTypeField(const u32& value_) : PacketField<u32>(value_) {}
  ~EventTypeField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class CoinIdxField : public System::PacketField<u8> {
public:
  CoinIdxField() : PacketField<u8>(FieldDefaults::coinIdx) {}
  CoinIdxField(const u8& value_) : PacketField<u8>(value_) {}
  ~CoinIdxField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class PosXZField : public System::PacketField<f32> {
public:
  PosXZField() : PacketField<f32>(FieldDefaults::posXZ) {}
  PosXZField(const f32& value_) : PacketField<f32>(value_) {}
  ~PosXZField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class PosYField : public System::PacketField<f32> {
public:
  PosYField() : PacketField<f32>(FieldDefaults::posY) {}
  PosYField(const f32& value_) : PacketField<f32>(value_) {}
  ~PosYField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class AngleField : public System::PacketField<f32> {
public:
  AngleField() : PacketField<f32>(FieldDefaults::angle) {}
  AngleField(const f32& value_) : PacketField<f32>(value_) {}
  ~AngleField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class TotalCountField : public System::PacketField<u8> {
public:
  TotalCountField() : PacketField<u8>(FieldDefaults::totalCount) {}
  TotalCountField(const u8& value_) : PacketField<u8>(value_) {}
  ~TotalCountField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class PointField : public System::PacketField<u8> {
public:
  PointField() : PacketField<u8>(FieldDefaults::point) {}
  PointField(const u8& value_) : PacketField<u8>(value_) {}
  ~PointField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

} // namespace Battle

namespace System {
class SyncPointField : public PacketField<u8> {
public:
  SyncPointField(const u8& value_) : PacketField<u8>(value_) {}
  s32 pack(void* buffer, s32 bitPosition) override {
    u8 packedValue = value;
    return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
  }
  s32 unpack(const void* buffer, s32 bitPosition) override {
    return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  }
  s32 getBitCount() override { return 8; }
};
} // namespace System

namespace Battle {
using System::SyncPointField;

class SyncPosField : public System::PacketField<f32> {
public:
  SyncPosField() : PacketField<f32>() {}
  SyncPosField(const f32& value_) : PacketField<f32>(value_) {}
  ~SyncPosField() override;
  s32 pack(void* buffer, s32 bitPosition) override;
  s32 unpack(const void* buffer, s32 bitPosition) override;
  s32 getBitCount() override;
};

class SyncVec3Field {
public:
  SyncVec3Field() : x(FieldDefaults::syncPosX), y(FieldDefaults::syncPosY), z(FieldDefaults::syncPosZ) {}
  SyncVec3Field(const EGG::Vector3f& v) : x(v.x), y(v.y), z(v.z) {}
  SyncVec3Field(const f32& vx, const f32& vy, const f32& vz) : x(vx), y(vy), z(vz) {}
  virtual ~SyncVec3Field();

  s32 pack(void* buffer, s32 bitPosition) {
    bitPosition = ((System::PacketField<f32>*)&x)->pack(buffer, bitPosition);
    bitPosition = ((System::PacketField<f32>*)&y)->pack(buffer, bitPosition);
    bitPosition = ((System::PacketField<f32>*)&z)->pack(buffer, bitPosition);
    return bitPosition;
  }
  s32 unpack(const void* buffer, s32 bitPosition) {
    bitPosition = ((System::PacketField<f32>*)&x)->unpack(buffer, bitPosition);
    bitPosition = ((System::PacketField<f32>*)&y)->unpack(buffer, bitPosition);
    bitPosition = ((System::PacketField<f32>*)&z)->unpack(buffer, bitPosition);
    return bitPosition;
  }
  EGG::Vector3f getValue() const __attribute__((never_inline));

  SyncPosField x;
  SyncPosField y;
  SyncPosField z;
};

static inline System::RaceConfig* getRaceConfig() { return System::RaceConfig::spInstance; }

static inline bool isCoinBattle(const System::RaceConfig* config) {
  return config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_BATTLE ||
         config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_PUBLIC_BATTLE ||
         config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_PRIVATE_BATTLE;
}

static inline bool isTitleDemo(const System::RaceConfig* config) {
  return (u32)(config->mRaceScenario.mSettings.mCameraMode - Settings::CAMERA_MODE_TITLE_ONE_PLAYER) <=
         Settings::CAMERA_MODE_TITLE_FOUR_PLAYER - Settings::CAMERA_MODE_TITLE_ONE_PLAYER;
}

template <typename T>
static inline void fill(T* flags, u8 count, const T& value) {
  for (u32 i = 0; i < count; i++) {
    flags[i] = value;
  }
}

static inline void swap(u8& a, u8& b) {
  u8 old = a;
  a = b;
  b = old;
}

static inline f32 getDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return EGG::Mathf::sqrt(x * x + y * y + z * z);
}

inline void CoinManager::releaseCoin(Coin& coin) {
  coin.owner = mPlayerCount;
  coin.claimant = mPlayerCount;
}

inline void CoinManager::freePoint(const Coin& coin) {
  if (coin.point < mPointCount) {
    mPoints[coin.point].isUsed = false;
  }
}

inline void CoinManager::setKnown(Coin& coin, const bool& isKnown) {
  u32 count = mPlayerCount;
  for (u32 i = 0; i < count; i++) {
    coin.isKnownToPlayer[i] = isKnown;
  }
}

inline void CoinManager::claimCoin(Coin& coin, u8 player) {
  if (coin.owner >= mPlayerCount ||
      (coin.owner < mPlayerCount && mHasFinished[player] && !mHasFinished[coin.owner]) ||
      (coin.owner < mPlayerCount && mHasFinished[player] == mHasFinished[coin.owner] &&
       mPriorities[player] < mPriorities[coin.owner])) {
    coin.owner = player;
  }
}

inline void CoinManager::setCoin(Coin& coin, const u8& owner, const u32& frame, u8 point, const bool& isKnown) {
  coin.owner = owner;
  coin.claimant = owner;
  coin.frame = frame;
  coin.isMovable = false;
  coin.point = point;
  setKnown(coin, isKnown);
}

inline bool CoinManager::isOut(u8 playerId) const {
  return mHasFinished[playerId] || System::RaceManager::spInstance->getPlayer(playerId)->hasFinished();
}

void CoinManager::createInstance() {
  if (!spInstance) {
    const Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
    Settings::GameMode mode = settings.mGameMode;
    s32 type = settings.mBattleType;
    if ((mode == Settings::GAMEMODE_BATTLE && type == 1) || (mode == Settings::GAMEMODE_PUBLIC_BATTLE && type == 1) ||
        (mode == Settings::GAMEMODE_PRIVATE_BATTLE && type == 1) || mode == Settings::GAMEMODE_MISSION_TOURNAMENT) {
      spInstance = new CoinManager();
    }
  }
}

void CoinManager::destroyInstance() {
  if (spInstance) {
    delete spInstance;
    spInstance = nullptr;
  }
}

CoinManager::CoinManager() {
  mPlayerCount = Kart::KartObjectManager::spInstance->getCount();
  mScreenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  mGameMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  System::CourseId course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  if (mGameMode == Settings::GAMEMODE_BATTLE || mGameMode == Settings::GAMEMODE_PUBLIC_BATTLE ||
      mGameMode == Settings::GAMEMODE_PRIVATE_BATTLE) {
    mMaxCoinCount = 75;
    mStartPointCount = 75;
    mMinAvailableCoins = 10;
    mGroupSize = 10;
    mHitLossPercent = 50;
    mMinHitLoss = 3;
    mAccidentLoss = 3;
    _0009 = 3;
    mStealCount = 3;
    System::KmgFile* const kmg = System::RaceManager::spInstance->kmgFile;
    if (kmg) {
      mMaxCoinCount = kmg->getMaxCoinCount(course, mPlayerCount);
      mStartPointCount = kmg->getStartCoinCount(course, mPlayerCount);
      mMinAvailableCoins = kmg->getMinAvailableCoinCount(course, mPlayerCount);
      mGroupSize = kmg->getCoinGroupSize(course, mPlayerCount);
      mHitLossPercent = kmg->data->coinLossPercent;
      mMinHitLoss = kmg->data->fallOffCoinLoss;
      mAccidentLoss = kmg->data->hitCoinLoss;
      _0009 = kmg->data->hitCoinLoss;
      mStealCount = kmg->data->hitCoinLoss;
    }
  } else {
    mMaxCoinCount = 100;
    mStartPointCount = 0;
    mMinAvailableCoins = 5;
    mGroupSize = 0;
    mHitLossPercent = 50;
    mMinHitLoss = 3;
    mAccidentLoss = 3;
    _0009 = 3;
    mStealCount = 3;
  }

  mIsOnline = System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline();
  mMaxCoinsPerEvent = mIsOnline ? 3 : 100;
  mMaxFrame = mIsOnline ? 0xffff : 0xffffffff;
  mLocalPlayerCount = 0;
  for (u8 i = 0; i < mPlayerCount; i++) {
    bool isLocalPlayer = System::RaceConfig::spInstance->mRaceScenario.getPlayerType(i) ==
                         System::RaceConfig::Player::TYPE_REAL_LOCAL;
    if (!mIsOnline || isLocalPlayer) {
      mLocalPlayers[mLocalPlayerCount++] = i;
    }
  }
  mIsSpectator = mLocalPlayerCount == 0;
  for (u8 i = 0; i < mPlayerCount; i++) {
    mLocalIdx[i] = mLocalPlayerCount;
  }
  for (u8 i = 0; i < mLocalPlayerCount; i++) {
    mLocalIdx[mLocalPlayers[i]] = i;
  }
  mIsTitleDemo = isTitleDemo(getRaceConfig());
  if (!mIsSpectator) {
    mCoinsPerWord = 0;
    for (u32 states = mLocalPlayerCount + 1; states <= 0x100; states *= mLocalPlayerCount + 1) {
      mCoinsPerWord++;
    }
  } else {
    mCoinsPerWord = 8;
  }
  mMaxPacketSize = mIsOnline ? 0x28 : sizeof(mPacket);

  mCoinCount = 0;
  mPointCount = 0;
  mHasObjects = false;
  for (u8 i = 0; i < MAX_COINS; i++) {
    mCoins[i].object = nullptr;
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mPiles[i] = nullptr;
  }
  for (u8 i = 0; i < mScreenCount; i++) {
    mScreenPiles[i] = nullptr;
  }
}

CoinManager::~CoinManager() {}

bool CoinManager::addCoin(const System::MapdataGeoObj& gobj) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    return false;
  }

  EGG::Vector3f position = lbl_802A4100;
  position.x = gobj.getData()->translation.x;
  position.y = gobj.getData()->translation.y;
  position.z = gobj.getData()->translation.z;
  s16 usage = gobj.getSetting(0);
  s16 number = gobj.getSetting(1);
  s16 type = gobj.getSetting(2);

  u8 group;
  if (usage == 0) {
    if (mGameMode != Settings::GAMEMODE_BATTLE && mGameMode != Settings::GAMEMODE_PUBLIC_BATTLE &&
        mGameMode != Settings::GAMEMODE_PRIVATE_BATTLE) {
      return false;
    }
    if (number >= 0 && number < mStartPointCount) {
      group = 0;
    } else if (number == -1) {
      group = NO_GROUP;
    } else {
      return false;
    }
  } else if (usage == 1) {
    if (mGameMode != Settings::GAMEMODE_MISSION_TOURNAMENT) {
      return false;
    }
    if (usage == 1 && number == 0) {
      group = 0;
    } else if (usage == 1 && number == 1) {
      group = 1;
    } else if (usage == 1 && number == 2) {
      group = 2;
    } else {
      return false;
    }
  } else {
    return false;
  }

  PointType pointType;
  if (type == 0) {
    pointType = POINT_TYPE_BIG;
  } else if (type == 1) {
    pointType = POINT_TYPE_SMALL;
  } else if (type == 2) {
    pointType = POINT_TYPE_FALL_BIG;
  } else if (type == 3) {
    pointType = POINT_TYPE_FALL_SMALL;
  } else {
    return false;
  }

  if (mPointCount >= MAX_POINTS) {
    return false;
  }
  u8 pointIdx = mPointCount;
  Point& point = mPoints[pointIdx];
  point.position.x = position.x;
  point.position.y = position.y;
  point.position.z = position.z;
  point.type = pointType;
  point.isUsed = true;
  point.isFree = group == NO_GROUP;
  mPointCount++;

  u8 coinIdx = mCoinCount;
  if (mMaxCoinCount <= coinIdx) {
    for (u8 i = 0; i < mMaxCoinCount; i++) {
      if (mCoins[i].group == NO_GROUP) {
        u8 last = mMaxCoinCount - 1;
        mPoints[mCoins[i].point].isUsed = false;
        mCoins[i].point = mCoins[last].point;
        mCoins[i].group = mCoins[last].group;
        mCoinCount = mMaxCoinCount - 1;
        break;
      }
    }
    coinIdx = mCoinCount;
    if (mMaxCoinCount <= coinIdx) {
      return false;
    }
  }

  mCoins[coinIdx].group = group;
  releaseCoin(mCoins[coinIdx]);
  mCoins[coinIdx].frame = 0xffffffff;
  mCoins[coinIdx].isMovable = false;
  mCoins[coinIdx].point = pointIdx;
  fill(mCoins[coinIdx].isKnownToPlayer, mPlayerCount, false);
  mCoinCount++;

  if (!mHasObjects) {
    for (u8 i = 0; i < mMaxCoinCount; i++) {
      mCoins[i].object = new ObjBattleCoin(i);
      mCoins[i].object->init();
    }
    if (isCoinBattle(getRaceConfig())) {
      for (u8 i = 0; i < mPlayerCount; i++) {
        mPiles[i] = new ObjPileCoin(i);
        mPiles[i]->init();
      }
    }
    if (!isTitleDemo(getRaceConfig()) && isCoinBattle(getRaceConfig())) {
      for (u8 i = 0; i < mScreenCount; i++) {
        mScreenPiles[i] = new ObjPileCoin2D((s8)i);
        mScreenPiles[i]->init();
      }
    }
    mHasObjects = true;
  }
  return true;
}

void CoinManager::init() {
  if (mIsOnline) {
    System::RaceManager::spInstance->random1->nextU32();
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    Coin& coin = mCoins[i];
    if (coin.group == NO_GROUP) {
      u8 oldPoint = coin.point;
      u8 newPoint = System::RaceManager::spInstance->random1->nextU32(mPointCount);
      u8 other;
      for (other = 0; other < mCoinCount; other++) {
        if (mCoins[other].point == newPoint) {
          break;
        }
      }
      if (other >= mCoinCount) {
        coin.point = newPoint;
        mPoints[newPoint].isUsed = true;
        mPoints[oldPoint].isUsed = false;
      } else if (other < mCoinCount && mCoins[other].group == NO_GROUP) {
        coin.point = newPoint;
        mPoints[newPoint].isUsed = true;
        mCoins[other].point = oldPoint;
        mPoints[oldPoint].isUsed = true;
      }
    }
  }

  for (u8 group = 1; group < NO_GROUP; group++) {
    u8 count = 0;
    for (u8 i = 0; i < mCoinCount; i++) {
      if (mCoins[i].group == group) {
        count++;
      }
    }
    u8 added = 0;
    for (u8 i = 0; i < mCoinCount; i++) {
      if (mGroupSize <= count + added) {
        break;
      }
      if (mCoins[i].group == NO_GROUP) {
        mCoins[i].group = group;
        added++;
      }
    }
    if (count + added > 0) {
      mGroupCount = group;
    }
  }

  mGroup = 0;
  mGroupFrame = 0;
  mFirstEvent = 0;
  mLastEvent = 0;
  mEvents[mLastEvent].type = Event::TYPE_NONE;
  mEventCounter = 0;
  mEventFrame = 0;
  for (u8 i = 0; i < mPlayerCount; i++) {
    mEventCounters[i] = mIsSpectator ? 4 : 0;
    mHasReadEvent[i] = true;
    mHasNoEvent[i] = false;
  }
  mHasEventChange = true;

  for (u8 i = 0; i < mPlayerCount; i++) {
    mPriorities[i] = i;
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    swap(mPriorities[i], mPriorities[System::RaceManager::spInstance->random1->nextU32(mPlayerCount)]);
  }

  u32 position = 0;
  mHeaderPosition = position;
  mWordCount = (mCoinsPerWord + mCoinCount - 1) / mCoinsPerWord;
  if (mIsOnline) {
    OnlineFrameField frame;
    position += frame.getBitCount();
  } else {
    FrameField frame(FieldDefaults::frame);
    position += frame.getBitCount();
  }
  if (mIsOnline) {
    OnlineFrameField groupFrame;
    GroupField group;
    position += groupFrame.getBitCount() + group.getBitCount();
  } else {
    FrameField groupFrame(FieldDefaults::frame);
    GroupField group;
    position += groupFrame.getBitCount() + group.getBitCount();
  }
  mCoinPosition = position;
  mHeaderBits = position - mHeaderPosition;
  {
    PlayerField field;
    position += field.getBitCount();
  }
  {
    PlayerField field;
    for (u8 i = 0; i < mLocalPlayerCount; i++) {
      position += field.getBitCount();
    }
  }
  {
    FlagField field;
    for (u8 i = 0; i < mLocalPlayerCount; i++) {
      position += field.getBitCount();
    }
  }
  {
    CoinsPerWordField field;
    position += field.getBitCount();
  }
  {
    WordField field;
    for (u8 i = 0; i < mWordCount; i++) {
      position += field.getBitCount();
    }
  }
  mEventPosition = position;
  mCoinBits = position - mCoinPosition;
  mEventBits = 0;
  for (u32 i = 0; i < mMaxPacketSize; i++) {
    mPacket[i] = 0;
  }
  mPacketSize = 0;

  for (u8 i = 0; i < mCoinCount; i++) {
    mCoins[i].object->onStart();
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPiles[i]) {
      mPiles[i]->onStart();
    }
  }
  for (u8 i = 0; i < mScreenCount; i++) {
    if (mScreenPiles[i]) {
      mScreenPiles[i]->onStart();
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mHasFinished[i] = false;
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mIsDisconnected[i] = false;
  }

  if (isTitleDemo(getRaceConfig())) {
    mFirstGroupFrame = 0;
  } else if (System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
    mFirstGroupFrame = sOnlineStartDelay;
  } else {
    mFirstGroupFrame = sOfflineStartDelay;
  }
  mFrame = 0;
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].group == 0) {
      if (mIsSpectator) {
        freePoint(mCoins[i]);
        mCoins[i].object->hide();
        releaseCoin(mCoins[i]);
        mCoins[i].frame = mFrame;
        mCoins[i].isMovable = false;
        mCoins[i].point = NO_POINT;
        fill(mCoins[i].isKnownToPlayer, mPlayerCount, false);
        mHasCoinChange = true;
      } else {
        u8 point = mCoins[i].point;
        mPoints[point].isUsed = true;
        if (mPoints[point].type == POINT_TYPE_BIG) {
          mCoins[i].object->appear(mFirstGroupFrame, mPoints[point].position, true, true, true);
        } else if (mPoints[point].type == POINT_TYPE_SMALL) {
          mCoins[i].object->appear(mFirstGroupFrame, mPoints[point].position, false, true, true);
        } else if (mPoints[point].type == POINT_TYPE_FALL_BIG) {
          mCoins[i].object->fall(mFirstGroupFrame, mPoints[point].position, true, true);
        } else {
          mCoins[i].object->fall(mFirstGroupFrame, mPoints[point].position, false, true);
        }
        releaseCoin(mCoins[i]);
        mCoins[i].frame = mFirstGroupFrame;
        mCoins[i].isMovable = false;
        mCoins[i].point = point;
        fill(mCoins[i].isKnownToPlayer, mPlayerCount, false);
        mHasCoinChange = true;
      }
    }
  }
  mHasCoinChange = true;
  mHasEventChange = true;
  writePacket();

  for (u8 i = 0; i < mLocalPlayerCount; i++) {
    mNextCollectFrames[i] = 0;
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mLastFrames[i] = 0;
  }
  mAvailableCoinCount = 0;
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner >= mPlayerCount && mCoins[i].claimant >= mPlayerCount && mCoins[i].object->isOnGround()) {
      mAvailableCoinCount++;
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mCoinCounts[i] = 0;
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner < mPlayerCount && mCoins[i].claimant == mCoins[i].owner &&
        mCoins[i].object->isLastState(ObjBattleCoin::STATE_HOLD)) {
      mCoinCounts[mCoins[i].owner]++;
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    _1f68[i] = false;
  }
  if (mIsOnline) {
    System::RaceManager::spInstance->random1->nextU32();
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mMaxDelays[i] = 180;
  }
}

OnlineFrameField::~OnlineFrameField() {}
s32 OnlineFrameField::getBitCount() { return 16; }
GroupField::~GroupField() {}
s32 GroupField::getBitCount() { return 3; }
PlayerField::~PlayerField() {}
s32 PlayerField::getBitCount() { return 4; }
inline FlagField::FlagField() : PacketField<bool>(FieldDefaults::flag) {}
inline FlagField::FlagField(const bool& value_) : PacketField<bool>(value_) {}
FlagField::~FlagField() {}
s32 FlagField::getBitCount() { return 1; }
CoinsPerWordField::~CoinsPerWordField() {}
s32 CoinsPerWordField::getBitCount() { return 3; }
WordField::~WordField() {}
s32 WordField::getBitCount() { return 8; }

#pragma explicit_zero_data on
u32 FieldDefaults::onlineFrame = 0;
u32 FieldDefaults::frame = 0;
u8 FieldDefaults::group = 0;
u8 FieldDefaults::player = 0;
bool FieldDefaults::flag = false;
u8 FieldDefaults::coinsPerWord = 0;
u8 FieldDefaults::word = 0;
#pragma explicit_zero_data reset

void CoinManager::writePacket() {
  if (mIsSpectator) {
    return;
  }

  s32 position = mHeaderPosition;
  if (mIsOnline) {
    OnlineFrameField field(mFrame);
    position = field.pack(mPacket, position);
  } else {
    FrameField field(mFrame);
    position = field.pack(mPacket, position);
  }
  {
    GroupField field(mGroup);
    position = field.pack(mPacket, position);
  }
  if (mIsOnline) {
    OnlineFrameField field(mGroupFrame);
    position = field.pack(mPacket, position);
  } else {
    FrameField field(mGroupFrame);
    position = field.pack(mPacket, position);
  }
  mHeaderBits = position;

  position = mCoinPosition;
  if (mHasCoinChange) {
    {
      LocalPlayerCountField field(mLocalPlayerCount);
      position = field.pack(mPacket, position);
    }
    {
      u8 i = 0;
      if (mLocalPlayerCount != 0) {
        for (; i < mLocalPlayerCount; i++) {
          PlayerField field(mLocalPlayers[i]);
          position = field.pack(mPacket, position);
        }
      }
    }
    {
      u8 i = 0;
      if (mLocalPlayerCount != 0) {
        for (; i < mLocalPlayerCount; i++) {
          u8 pid = mLocalPlayers[i];
          bool finished = isOut(pid);
          FlagField field(finished);
          position = field.pack(mPacket, position);
        }
      }
    }
    {
      CoinsPerWordField field(mCoinsPerWord);
      position = field.pack(mPacket, position);
    }
    u8 packedCoins[MAX_COINS];
    for (u8 i = 0; i < mWordCount; i++) {
      packedCoins[i] = 0;
      for (u8 j = 0; j < mCoinsPerWord; j++) {
        u8 coinIdx = (u8)(mCoinsPerWord * (i + 1) - j - 1);
        u8 val = mLocalPlayerCount;
        if (coinIdx < mCoinCount) {
          u8 claimant = mCoins[coinIdx].claimant;
          if (claimant < mPlayerCount) {
            val = mLocalIdx[claimant];
          }
        }
        packedCoins[i] = (u8)(val + (mLocalPlayerCount + 1) * packedCoins[i]);
      }
    }
    {
      u8 i = 0;
      if (mWordCount != 0) {
        for (; i < mWordCount; i++) {
          WordField field(packedCoins[i]);
          position = field.pack(mPacket, position);
        }
      }
    }
    u32 coinBits = position - mCoinPosition;
    mHasCoinChange = false;
    mCoinBits = coinBits;
  }

  position = mEventPosition;
  if (mHasEventChange) {
    {
      u8 i = 0;
      if (mPlayerCount != 0) {
        for (; i < mPlayerCount; i++) {
          EventCounterField field(mEventCounters[i]);
          position = field.pack(mPacket, position);
        }
      }
    }
    {
      bool hasNoEvent = (mFirstEvent == mLastEvent);
      FlagField field(hasNoEvent);
      position = field.pack(mPacket, position);
    }
    {
      EventCounterField field(mEventCounter);
      position = field.pack(mPacket, position);
    }
    {
      u32 evType = mEvents[mFirstEvent].type;
      EventTypeField field(evType);
      position = field.pack(mPacket, position);
    }
    if (mIsOnline) {
      OnlineFrameField field(mEvents[mFirstEvent].frame);
      position = field.pack(mPacket, position);
    } else {
      FrameField field(mEvents[mFirstEvent].frame);
      position = field.pack(mPacket, position);
    }
    Event::Type evType = mEvents[mFirstEvent].type;
    if (evType == Event::TYPE_DROP) {
      {
        System::ScoreField field(mEvents[mFirstEvent].drop.count);
        position = field.pack(mPacket, position);
      }
      u8 count = mEvents[mFirstEvent].drop.count;
      {
        u8 i = 0;
        if (count != 0) {
          for (; i < count; i++) {
            CoinIdxField field(mEvents[mFirstEvent].drop.coins[i]);
            position = field.pack(mPacket, position);
          }
        }
      }
      {
        PosXZField field(mEvents[mFirstEvent].drop.x);
        position = field.pack(mPacket, position);
      }
      {
        PosYField field(mEvents[mFirstEvent].drop.y);
        position = field.pack(mPacket, position);
      }
      {
        PosXZField field(mEvents[mFirstEvent].drop.z);
        position = field.pack(mPacket, position);
      }
      {
        AngleField field(mEvents[mFirstEvent].drop.angle);
        position = field.pack(mPacket, position);
      }
      {
        TotalCountField field(mEvents[mFirstEvent].drop.totalCount);
        position = field.pack(mPacket, position);
      }
    } else if (evType == Event::TYPE_STEAL) {
      {
        System::ScoreField field(mEvents[mFirstEvent].steal.count);
        position = field.pack(mPacket, position);
      }
      u8 count = mEvents[mFirstEvent].steal.count;
      {
        u8 i = 0;
        if (count != 0) {
          for (; i < count; i++) {
            CoinIdxField field(mEvents[mFirstEvent].steal.coins[i]);
            position = field.pack(mPacket, position);
          }
        }
      }
      {
        PlayerField field(mEvents[mFirstEvent].steal.playerId);
        position = field.pack(mPacket, position);
      }
    } else if (evType == Event::TYPE_MOVE) {
      {
        CoinIdxField field(mEvents[mFirstEvent].coin.coin);
        position = field.pack(mPacket, position);
      }
      {
        PointField field(mEvents[mFirstEvent].coin.point);
        position = field.pack(mPacket, position);
      }
      {
        FlagField field(mEvents[mFirstEvent].coin.isForced);
        position = field.pack(mPacket, position);
      }
    } else if (evType == Event::TYPE_VANISH) {
      CoinIdxField field(mEvents[mFirstEvent].coin.coin);
      position = field.pack(mPacket, position);
    } else if (evType == Event::TYPE_SYNC) {
      {
        CoinIdxField field(mEvents[mFirstEvent].coin.coin);
        position = field.pack(mPacket, position);
      }
      bool isHidden = mEvents[mFirstEvent].coin.isForced;
      {
        FlagField field(isHidden);
        position = field.pack(mPacket, position);
      }
      if (!isHidden) {
        u8 point = mEvents[mFirstEvent].coin.point;
        {
          SyncPointField field(point);
          position = field.pack(mPacket, position);
        }
        if (point < mPointCount) {
          OnlineFrameField field(mEvents[mFirstEvent].coin.frame);
          position = field.pack(mPacket, position);
        } else {
          EGG::Vector3f tmp;
          tmp.x = mEvents[mFirstEvent].coin.x;
          tmp.y = mEvents[mFirstEvent].coin.y;
          tmp.z = mEvents[mFirstEvent].coin.z;
          EGG::Vector3f pos;
          pos = tmp;
          SyncVec3Field field(pos);
          position = field.pack(mPacket, position);
        }
      }
    }
    u32 eventBits = position - mEventPosition;
    mHasEventChange = false;
    mEventBits = eventBits;
  }

  u32 totalBits = mHeaderBits + mCoinBits + mEventBits;
  mPacketSize = (((totalBits + 7) >> 3) + 3) & ~3u;
}

s32 OnlineFrameField::pack(void* buffer, s32 bitPosition) {
  u32 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 GroupField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
LocalPlayerCountField::~LocalPlayerCountField() {}
s32 LocalPlayerCountField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value - 1LL;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 LocalPlayerCountField::getBitCount() { return 4; }
s32 PlayerField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 FlagField::pack(void* buffer, s32 bitPosition) {
  bool packedValue = value - 0LL;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 CoinsPerWordField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value - 1LL;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 WordField::pack(void* buffer, s32 bitPosition) {
  return fn_1_1C7B8(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
EventCounterField::~EventCounterField() {}
s32 EventCounterField::pack(void* buffer, s32 bitPosition) {
  u32 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 EventCounterField::getBitCount() { return 2; }
EventTypeField::~EventTypeField() {}
s32 EventTypeField::pack(void* buffer, s32 bitPosition) {
  u32 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 EventTypeField::getBitCount() { return 3; }
CoinIdxField::~CoinIdxField() {}
s32 CoinIdxField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 CoinIdxField::getBitCount() { return 7; }
PosXZField::~PosXZField() {}
s32 PosXZField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - -35000.0f;
  return fn_1_1CA14(5, 8, buffer, bitPosition, 1.0f + v);
}
PosYField::~PosYField() {}
s32 PosYField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - -5000.0f;
  return fn_1_1CA14(4, 6, buffer, bitPosition, 1.0f + v);
}
AngleField::~AngleField() {}
s32 AngleField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - -4.0f;
  return fn_1_1CA14(3, 7, buffer, bitPosition, 1.0f + v);
}
TotalCountField::~TotalCountField() {}
s32 TotalCountField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value - 1LL;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 TotalCountField::getBitCount() { return 7; }
PointField::~PointField() {}
s32 PointField::pack(void* buffer, s32 bitPosition) {
  u8 packedValue = value;
  return fn_1_1C7B8(&packedValue, getBitCount(), buffer, bitPosition, sizeof(packedValue));
}
s32 PointField::getBitCount() { return 8; }
SyncPosField::~SyncPosField() {}
SyncVec3Field::~SyncVec3Field() {}
s32 SyncPosField::pack(void* buffer, s32 bitPosition) {
  f32 v = value - -50000.0f;
  return fn_1_1CA14(5, 9, buffer, bitPosition, 1.0f + v);
}

static inline const u32& refU32(const u32& v) { return v; }

void CoinManager::readPackets() {
  PacketReader readers[MAX_PLAYERS];
  for (u8 i = 0; i < mPlayerCount; i++) {
    readers[i].reset();
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    mCoins[i].previousOwner = mCoins[i].owner;
    mCoins[i].owner = mPlayerCount;
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (isLocal(i)) {
      readers[i].setPacket(mPacket, mPacketSize);
    } else {
      u16 size;
      const void* packet = System::RaceManager::spInstance->getCoinPacket(i, &size);
      readers[i].setPacket(packet, mMaxPacketSize);
    }
    if (readers[i].packet == nullptr || refU32(readers[i].size) == 0) {
      readers[i].isInvalid = true;
    } else if (mIsDisconnected[i]) {
      readers[i].isInvalid = true;
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid) {
      const void* packet = readers[i].packet;
      const u32* framePtr;
      if (mIsOnline) {
        OnlineFrameField field;
        readers[i].position = field.unpack(packet, readers[i].position);
        framePtr = &readers[i].frame;
        readers[i].frame = field.value;
      } else {
        FrameField field(FieldDefaults::frame);
        readers[i].position = field.unpack(packet, readers[i].position);
        framePtr = &readers[i].frame;
        readers[i].frame = field.value;
      }
      if (*framePtr <= mLastFrames[i]) {
        readers[i].isInvalid = true;
      }
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid) {
      const void* packet = readers[i].packet;
      GroupField groupField;
      readers[i].position = groupField.unpack(packet, readers[i].position);
      u8 group = groupField.value;
      u32 groupFrame;
      if (mIsOnline) {
        OnlineFrameField frameField;
        readers[i].position = frameField.unpack(packet, readers[i].position);
        groupFrame = frameField.value;
      } else {
        FrameField frameField(FieldDefaults::frame);
        readers[i].position = frameField.unpack(packet, readers[i].position);
        groupFrame = frameField.value;
      }

      if (mGroup < group) {
        for (mGroup++; mGroup < group; mGroup++) {
          for (u8 j = 0; j < mCoinCount; j++) {
            if (mGroup == mCoins[j].group) {
              freePoint(mCoins[j]);
              mCoins[j].object->hide();
              setCoin(mCoins[j], mPlayerCount, mFrame, NO_POINT, false);
              mHasCoinChange = true;
            }
          }
        }
        mGroupFrame = 0xffffffff;
      }

      if (group == mGroup && groupFrame < mGroupFrame) {
        for (u8 j = 0; j < mCoinCount; j++) {
          if (mGroup == mCoins[j].group && mCoins[j].owner >= mPlayerCount &&
              mCoins[j].claimant >= mPlayerCount &&
              mCoins[j].point < mPointCount && mCoins[j].frame <= mGroupFrame) {
            u8 point = mCoins[j].point;
            PointType type = mPoints[point].type;
            u32 frame = groupFrame;
            if (mFrame < groupFrame) {
              frame = mFrame;
            }
            const EGG::Vector3f& ptPos = mPoints[point].position;
            if (mCoins[j].frame >= 0xffffffff) {
              if (type == POINT_TYPE_BIG) {
                mCoins[j].object->appear(frame, ptPos, true, true, true);
              } else if (type == POINT_TYPE_SMALL) {
                mCoins[j].object->appear(frame, ptPos, false, true, true);
              } else if (type == POINT_TYPE_FALL_BIG) {
                mCoins[j].object->fall(frame, ptPos, true, true);
              } else {
                mCoins[j].object->fall(groupFrame, ptPos, false, true);
              }
            } else if (type == POINT_TYPE_FALL_SMALL) {
              mCoins[j].object->fall(groupFrame, ptPos, false, true);
            }
            setCoin(mCoins[j], mPlayerCount, groupFrame, point, false);
            mHasCoinChange = true;
          }
        }
        mGroupFrame = groupFrame;
      }
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid && !readers[i].isDuplicate) {
      PacketReader* reader = &readers[i];
      const void* packet = reader->packet;
      LocalPlayerCountField countField;
      reader->position = countField.unpack(packet, reader->position);
      reader->playerCount = countField.value;
      u8* players = reader->players;
      {
        u8 j = 0;
        if (reader->playerCount != 0) {
          for (; j < reader->playerCount; j++) {
            PlayerField playerField;
            reader->position = playerField.unpack(packet, reader->position);
            players[j] = playerField.value;
          }
        }
      }
      u8* localIdx = reader->localIdx;
      for (u8 j = 0; j < mPlayerCount; j++) {
        localIdx[j] = reader->playerCount;
      }
      for (u8 j = 0; j < reader->playerCount; j++) {
        localIdx[players[j]] = j;
      }
      for (u8 j = 1; j < reader->playerCount; j++) {
        u8 p = players[j];
        if (p != i) {
          readers[p].isDuplicate = true;
        }
      }
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid && !readers[i].isDuplicate) {
      PacketReader* reader = &readers[i];
      const void* packet = reader->packet;
      u8* players = reader->players;
      bool finished[MAX_PLAYERS];
      {
        u8 j = 0;
        if (reader->playerCount != 0) {
          for (; j < reader->playerCount; j++) {
            FlagField flagField;
            reader->position = flagField.unpack(packet, reader->position);
            finished[j] = flagField.value;
          }
        }
      }
      for (u8 j = 0; j < reader->playerCount; j++) {
        u8 player = players[j];
        if (!mHasFinished[player] && finished[j]) {
          mHasFinished[player] = true;
        }
      }
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!isSettled() && !mIsDisconnected[i] &&
        System::RaceManager::spInstance->getPlayer(i)->isDisconnected()) {
      mIsDisconnected[i] = true;
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid && !readers[i].isDuplicate) {
      PacketReader* reader = &readers[i];
      const void* packet = reader->packet;
      u8* players = reader->players;
      CoinsPerWordField cpwField;
      reader->position = cpwField.unpack(packet, reader->position);
      u8 coinsPerWord = cpwField.value;
      u8 wordCount = (mCoinCount + (coinsPerWord - 1)) / coinsPerWord;
      u8 coinOwners[MAX_COINS];
      {
        u8 w = 0;
        if (wordCount != 0) {
          for (; w < wordCount; w++) {
            WordField wordField;
            reader->position = wordField.unpack(packet, reader->position);
            s32 base = reader->playerCount + 1;
            u8 word = wordField.value;
            for (u8 k = 0; k < coinsPerWord; k++) {
              u8 idx = w * coinsPerWord + k;
              u8 rem = word % base;
              word = word / base;
              if (idx < mCoinCount) {
                coinOwners[idx] = rem;
              }
            }
          }
        }
      }
      for (u8 c = 0; c < mCoinCount; c++) {
        if (coinOwners[c] < reader->playerCount) {
          u8 player = players[coinOwners[c]];
          u8 owner = mCoins[c].owner;
          if (owner >= mPlayerCount ||
              (owner < mPlayerCount && mHasFinished[player] && !mHasFinished[owner]) ||
              (owner < mPlayerCount && mHasFinished[player] == mHasFinished[owner] &&
               mPriorities[player] < mPriorities[owner])) {
            mCoins[c].owner = player;
          }
        }
      }
    }
  }

  for (u8 c = 0; c < mCoinCount; c++) {
    if (mCoins[c].previousOwner < mPlayerCount && readers[mCoins[c].previousOwner].isInvalid &&
        !readers[mCoins[c].previousOwner].isDuplicate) {
      claimCoin(mCoins[c], mCoins[c].previousOwner);
    }
  }

  for (u8 c = 0; c < mCoinCount; c++) {
    u8 prev = mCoins[c].previousOwner;
    u8 owner = mCoins[c].owner;
    if (owner < mPlayerCount) {
      if (prev != owner) {
        bool isImmediate =
            mCoins[c].object->isGone() ||
            (!isLocal(owner) && mCoins[c].object->isOnGround() && !mCoins[c].object->isReady() &&
             (mCoins[c].frame > mFrame || mCoins[c].object->getClipInfo()->isClipped()));
        bool isApproaching = mCoins[c].object->isBeingCollectedBy(owner);
        bool playLoseSound = prev < mPlayerCount &&
                             mCoins[c].object->isLastState(ObjBattleCoin::STATE_HOLD) &&
                             !(mIsSpectator && mLastFrames[owner] == 0);
        u32 delay = 0;
        if (!isApproaching) {
          u8 localIdx = mLocalIdx[owner];
          if (localIdx < mLocalPlayerCount) {
            delay = getCollectDelay(localIdx, mFrame);
          }
        }
        freePoint(mCoins[c]);
        if (!isApproaching) {
          if (mIsOnline) {
            mCoins[c].object->hide();
          }
          if ((mIsSpectator && mLastFrames[owner] == 0) || isImmediate) {
            mCoins[c].object->collectNow(owner);
          } else {
            mCoins[c].object->collect(owner, delay);
          }
        }
        setCoin(mCoins[c], owner, mFrame, NO_POINT, false);
        if (playLoseSound) {
          Kart::KartObjectManager::spInstance->getObject(prev)->kartSnd()->startSound(0x1f4, 0.0f);
        }
        mHasCoinChange = true;
      }
    } else if (prev < mPlayerCount) {
      if (mIsOnline) {
        freePoint(mCoins[c]);
        mCoins[c].object->hide();
        setCoin(mCoins[c], mPlayerCount, mFrame, NO_POINT, false);
        mHasCoinChange = true;
      }
      Kart::KartObjectManager::spInstance->getObject(prev)->kartSnd()->startSound(0x1f4, 0.0f);
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid && !readers[i].isDuplicate) {
      for (u8 j = 0; j < readers[i].playerCount; j++) {
        u8 player = readers[i].players[j];
        if (j == 0) {
          u32 delay = readers[i].frame - mLastFrames[player];
          if (mMaxDelays[player] < delay) {
            mMaxDelays[player] = delay;
          }
        }
        mLastFrames[player] = readers[i].frame;
      }
    }
  }

  for (u8 i = 0; i < mPlayerCount; i++) {
    if (!readers[i].isInvalid && !readers[i].isDuplicate) {
      PacketReader* reader = &readers[i];
      const void* packet = reader->packet;
      u8* players = reader->players;
      u8* localIdx = reader->localIdx;
      u32 ackCounters[MAX_PLAYERS];
      {
        u8 j = 0;
        if (mPlayerCount != 0) {
          for (; j < mPlayerCount; j++) {
            EventCounterField ackField;
            reader->position = ackField.unpack(packet, reader->position);
            ackCounters[j] = ackField.value;
          }
        }
      }
      for (u8 j = 0; j < mLocalPlayerCount; j++) {
        if (mEventCounter == ackCounters[mLocalPlayers[j]]) {
          for (u8 k = 0; k < reader->playerCount; k++) {
            mHasReadEvent[players[k]] = true;
          }
        }
      }

      FlagField noEventField;
      reader->position = noEventField.unpack(packet, reader->position);
      bool hasNoEvent = noEventField.value;
      for (u8 k = 0; k < reader->playerCount; k++) {
        mHasNoEvent[players[k]] = hasNoEvent;
      }

      EventCounterField counterField;
      reader->position = counterField.unpack(packet, reader->position);
      u32 eventCounter = counterField.value;
      if (eventCounter == mEventCounters[i]) {
        continue;
      }

      EventTypeField typeField;
      reader->position = typeField.unpack(packet, reader->position);
      s32 eventType = typeField.value;

      u32 eventFrame;
      if (mIsOnline) {
        OnlineFrameField frameField;
        reader->position = frameField.unpack(packet, reader->position);
        eventFrame = frameField.value;
      } else {
        FrameField frameField(FieldDefaults::frame);
        reader->position = frameField.unpack(packet, reader->position);
        eventFrame = frameField.value;
      }

      if (eventType == Event::TYPE_DROP) {
        System::ScoreField countField(FieldDefaults::score);
        reader->position = countField.unpack(packet, reader->position);
        u8 count = countField.value;
        u8 coins[MAX_COINS];
        {
          u8 k = 0;
          if (count != 0) {
            for (; k < count; k++) {
              CoinIdxField coinField;
              reader->position = coinField.unpack(packet, reader->position);
              coins[k] = coinField.value;
            }
          }
        }
        EGG::Vector3f pos;
        PosXZField xField;
        reader->position = xField.unpack(packet, reader->position);
        pos.x = xField.value;
        PosYField yField;
        reader->position = yField.unpack(packet, reader->position);
        pos.y = yField.value;
        PosXZField zField;
        reader->position = zField.unpack(packet, reader->position);
        pos.z = zField.value;
        AngleField angleField;
        reader->position = angleField.unpack(packet, reader->position);
        f32 angle = angleField.value;
        TotalCountField totalField;
        reader->position = totalField.unpack(packet, reader->position);
        f32 angleStep = 6.2831855f / (f32)totalField.value;

        for (u8 k = 0; k < count; k++) {
          u8 coinIdx = coins[k];
          if (!mIsOnline || mCoins[coinIdx].owner >= mPlayerCount) {
            if (!mIsOnline || mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_UNKNOWN)) {
              EGG::Matrix34f rot;
              rot.makeR(EGG::Vector3f(0.0f, angle + angleStep * (f32)k, 0.0f));
              EGG::Vector3f dir = rot.multVector(lbl_802A4148);
              freePoint(mCoins[coinIdx]);
              mCoins[coinIdx].object->scatter(eventFrame, pos, dir);
              setCoin(mCoins[coinIdx], mPlayerCount, eventFrame, NO_POINT, false);
              mHasCoinChange = true;
            } else {
              freePoint(mCoins[coinIdx]);
              mCoins[coinIdx].object->hide();
              setCoin(mCoins[coinIdx], mPlayerCount, eventFrame, NO_POINT, false);
              mHasCoinChange = true;
            }
          }
        }
      } else if (eventType == Event::TYPE_STEAL) {
        System::ScoreField countField(FieldDefaults::score);
        reader->position = countField.unpack(packet, reader->position);
        u8 count = countField.value;
        u8 coins[MAX_COINS];
        {
          u8 k = 0;
          if (count != 0) {
            for (; k < count; k++) {
              CoinIdxField coinField;
              reader->position = coinField.unpack(packet, reader->position);
              coins[k] = coinField.value;
            }
          }
        }
        PlayerField playerField;
        reader->position = playerField.unpack(packet, reader->position);
        u8 playerId = playerField.value;
        u8 localIdx = mLocalIdx[playerId];
        u32 delay = 0;
        if (localIdx < mLocalPlayerCount) {
          delay = getCollectDelay(localIdx, mFrame + (count - 1) * sStealFrameStep);
        }
        for (u8 k = 0; k < count; k++) {
          u8 coinIdx = coins[k];
          freePoint(mCoins[coinIdx]);
          if (mIsOnline) {
            mCoins[coinIdx].object->hide();
            setCoin(mCoins[coinIdx], mPlayerCount, mFrame, NO_POINT, false);
          }
          mCoins[coinIdx].object->steal(mFrame + k * sStealFrameStep, playerId,
                                        delay + sStealFrameStep * (count - k - 1));
          if (localIdx < mLocalPlayerCount) {
            setCoin(mCoins[coinIdx], playerId, mFrame, NO_POINT, false);
          }
          mHasCoinChange = true;
        }
      } else if (eventType == Event::TYPE_MOVE) {
        CoinIdxField coinField;
        reader->position = coinField.unpack(packet, reader->position);
        u8 coinIdx = coinField.value;
        PointField pointField;
        reader->position = pointField.unpack(packet, reader->position);
        u8 point = pointField.value;
        FlagField forcedField;
        reader->position = forcedField.unpack(packet, reader->position);
        u8 isForced = forcedField.value;
        bool canVanish = isAvailable(mCoins[coinIdx]) && mCoins[coinIdx].object->isOnGround();
        if (isForced || canVanish) {
          freePoint(mCoins[coinIdx]);
          if (isForced) {
            mCoins[coinIdx].object->hide();
            mCoins[coinIdx].object->idle();
          } else {
            mCoins[coinIdx].object->vanish(mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_STAY));
          }
          setCoin(mCoins[coinIdx], mPlayerCount, mFrame, NO_POINT, true);
          mHasCoinChange = true;
        }
        if (!mIsOnline || mCoins[coinIdx].owner >= mPlayerCount) {
          if (!mIsOnline || mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_INVALID)) {
            mPoints[point].isUsed = true;
            PointType type = mPoints[point].type;
            u32 frame = eventFrame;
            if (mFrame < eventFrame) {
              frame = mFrame;
            }
            const EGG::Vector3f& ptPos = mPoints[point].position;
            if (type == POINT_TYPE_BIG) {
              mCoins[coinIdx].object->appear(frame, ptPos, true, true, true);
            } else if (type == POINT_TYPE_SMALL) {
              mCoins[coinIdx].object->appear(frame, ptPos, false, true, true);
            } else if (type == POINT_TYPE_FALL_BIG) {
              mCoins[coinIdx].object->fall(frame, ptPos, true, true);
            } else {
              mCoins[coinIdx].object->fall(eventFrame, ptPos, false, true);
            }
            setCoin(mCoins[coinIdx], mPlayerCount, eventFrame, point, false);
            mHasCoinChange = true;
          } else {
            freePoint(mCoins[coinIdx]);
            mCoins[coinIdx].object->hide();
            setCoin(mCoins[coinIdx], mPlayerCount, eventFrame, NO_POINT, false);
            mHasCoinChange = true;
          }
        }
      } else if (eventType == Event::TYPE_VANISH) {
        CoinIdxField coinField;
        reader->position = coinField.unpack(packet, reader->position);
        u8 coinIdx = coinField.value;
        freePoint(mCoins[coinIdx]);
        mCoins[coinIdx].object->vanish(true);
        setCoin(mCoins[coinIdx], mPlayerCount, eventFrame, NO_POINT, true);
        mHasCoinChange = true;
      } else if (eventType == Event::TYPE_SYNC) {
        CoinIdxField coinField;
        reader->position = coinField.unpack(packet, reader->position);
        u8 coinIdx = coinField.value;
        FlagField hiddenField;
        reader->position = hiddenField.unpack(packet, reader->position);
        bool isHidden = hiddenField.value;
        if (isHidden) {
          if (mCoins[coinIdx].owner >= mPlayerCount && mCoins[coinIdx].claimant >= mPlayerCount) {
            if (mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_UNKNOWN)) {
              mCoins[coinIdx].object->idle();
              releaseCoin(mCoins[coinIdx]);
              mCoins[coinIdx].frame = mFrame;
              mCoins[coinIdx].isMovable = false;
              mCoins[coinIdx].point = mPointCount;
              setKnown(mCoins[coinIdx], false);
              mHasCoinChange = true;
            }
            if (mCoins[coinIdx].frame < eventFrame && mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_INVALID)) {
              for (u8 k = 0; k < reader->playerCount; k++) {
                u8 p = players[k];
                if (!mCoins[coinIdx].isKnownToPlayer[p]) {
                  mCoins[coinIdx].isKnownToPlayer[p] = true;
                }
              }
            }
          }
        } else {
          SyncPointField pointField(FieldDefaults::syncPoint);
          reader->position = pointField.unpack(packet, reader->position);
          u8 point = pointField.value;
          if (point < mPointCount) {
            OnlineFrameField syncFrameField;
            reader->position = syncFrameField.unpack(packet, reader->position);
            u32 syncFrame = syncFrameField.value;
            u8 p = coinIdx % mPlayerCount;
            u8 end = p < 1 ? mPlayerCount - 1 : p - 1;
            while (p != end) {
              if (!mIsDisconnected[p]) {
                if (localIdx[p] < reader->playerCount) {
                  if (mCoins[coinIdx].owner >= mPlayerCount &&
                      mCoins[coinIdx].claimant >= mPlayerCount &&
                      (mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_INVALID) ||
                       mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_UNKNOWN)) &&
                      (syncFrame != mCoins[coinIdx].frame || point != mCoins[coinIdx].point)) {
                    freePoint(mCoins[coinIdx]);
                    if (point < mPointCount) {
                      mPoints[point].isUsed = true;
                    }
                    if (mPoints[point].type == POINT_TYPE_BIG) {
                      mCoins[coinIdx].object->appear(syncFrame, mPoints[point].position, true, false, false);
                    } else if (mPoints[point].type == POINT_TYPE_SMALL) {
                      mCoins[coinIdx].object->appear(syncFrame, mPoints[point].position, false, false, false);
                    } else if (mPoints[point].type == POINT_TYPE_FALL_BIG) {
                      mCoins[coinIdx].object->fall(syncFrame, mPoints[point].position, true, true);
                    } else {
                      mCoins[coinIdx].object->fall(syncFrame, mPoints[point].position, false, true);
                    }
                    setCoin(mCoins[coinIdx], mPlayerCount, syncFrame, point, false);
                    mHasCoinChange = true;
                  }
                }
                break;
              }
              p = p + 1 < mPlayerCount ? p + 1 : 0;
            }
          } else {
            SyncVec3Field posField;
            reader->position = posField.unpack(packet, reader->position);
            EGG::Vector3f pos;
            pos = posField.getValue();
            if (mCoins[coinIdx].owner >= mPlayerCount &&
                mCoins[coinIdx].claimant >= mPlayerCount &&
                mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_UNKNOWN)) {
              mCoins[coinIdx].object->appear(mFrame, pos, true, false, false);
              releaseCoin(mCoins[coinIdx]);
              mCoins[coinIdx].frame = mFrame;
              mCoins[coinIdx].isMovable = false;
              mCoins[coinIdx].point = mPointCount;
              setKnown(mCoins[coinIdx], false);
              mHasCoinChange = true;
            }
          }
        }
      }

      for (u8 k = 0; k < reader->playerCount; k++) {
        mEventCounters[players[k]] = eventCounter;
      }
      mHasEventChange = true;
    }
  }
}

#pragma explicit_zero_data on
u8 FieldDefaults::localPlayerCount = 0;
u32 FieldDefaults::eventCounter = 0;
u32 FieldDefaults::eventType = 0;
u8 FieldDefaults::score = 0;
u8 FieldDefaults::coinIdx = 0;
f32 FieldDefaults::posXZ = 0.0f;
f32 FieldDefaults::posY = 0.0f;
f32 FieldDefaults::angle = 0.0f;
u8 FieldDefaults::totalCount = 0;
u8 FieldDefaults::point = 0;
u8 FieldDefaults::syncPoint = 0;
f32 FieldDefaults::syncPosX = 0.0f;
f32 FieldDefaults::syncPosY = 0.0f;
f32 FieldDefaults::syncPosZ = 0.0f;
#pragma explicit_zero_data reset

s32 OnlineFrameField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 GroupField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 LocalPlayerCountField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  value = value + 1LL;
  return next;
}
s32 PlayerField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 FlagField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 CoinsPerWordField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  value = value + 1LL;
  return next;
}
s32 WordField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 EventCounterField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 EventTypeField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 CoinIdxField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 PosXZField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1CAA4(&value, 5, 8, buffer, bitPosition);
  value += -35001.0f;
  return next;
}
s32 PosYField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1CAA4(&value, 4, 6, buffer, bitPosition);
  value += -5001.0f;
  return next;
}
s32 AngleField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1CAA4(&value, 3, 7, buffer, bitPosition);
  value += -5.0f;
  return next;
}
s32 TotalCountField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
  value = value + 1LL;
  return next;
}
s32 PointField::unpack(const void* buffer, s32 bitPosition) {
  return fn_1_1C8F0(&value, getBitCount(), buffer, bitPosition, sizeof(value));
}
s32 SyncPosField::unpack(const void* buffer, s32 bitPosition) {
  s32 next = fn_1_1CAA4(&value, 5, 9, buffer, bitPosition);
  value += -50001.0f;
  return next;
}

EGG::Vector3f SyncVec3Field::getValue() const {
  return EGG::Vector3f(x.value, y.value, z.value);
}

void CoinManager::update() {}

void CoinManager::calc() {
  if (mCoinCount == 0) {
    return;
  }
  if (mFrame != 0 && mFrame < mMaxFrame) {
    if (!mIsSpectator && mAvailableCoinCount <= mMinAvailableCoins && mGroup < mGroupCount) {
      mGroup++;
      mGroupFrame = mFrame;
      for (u8 i = 0; i < mCoinCount; i++) {
        if (mGroup == mCoins[i].group && mCoins[i].owner >= mPlayerCount && mCoins[i].claimant >= mPlayerCount) {
          u8 point = mCoins[i].point;
          mPoints[point].isUsed = true;
          if (mPoints[point].type == POINT_TYPE_BIG) {
            mCoins[i].object->appear(mGroupFrame, mPoints[point].position, true, true, true);
          } else if (mPoints[point].type == POINT_TYPE_SMALL) {
            mCoins[i].object->appear(mGroupFrame, mPoints[point].position, false, true, true);
          } else if (mPoints[point].type == POINT_TYPE_FALL_BIG) {
            mCoins[i].object->fall(mGroupFrame, mPoints[point].position, true, true);
          } else {
            mCoins[i].object->fall(mGroupFrame, mPoints[point].position, false, true);
          }
          releaseCoin(mCoins[i]);
          mCoins[i].frame = mGroupFrame;
          mCoins[i].isMovable = false;
          mCoins[i].point = point;
          fill(mCoins[i].isKnownToPlayer, mPlayerCount, false);
          mHasCoinChange = true;
        }
      }
    }

    for (u8 i = 0; i < mLocalPlayerCount; i++) {
      u8 playerId = mLocalPlayers[i];
      if (!mHasFinished[playerId] && System::RaceManager::spInstance->getPlayer(playerId)->hasFinished()) {
        mHasCoinChange = true;
        break;
      }
    }

    bool isRead = true;
    for (u8 i = 0; i < mPlayerCount; i++) {
      isRead = isRead && (mHasReadEvent[i] || mIsDisconnected[i]);
    }
    bool isTimeout;
    if (mEvents[mFirstEvent].type == Event::TYPE_STEAL) {
      isTimeout = mEventFrame + 420 < mFrame;
    } else {
      isTimeout = mEventFrame + 180 < mFrame;
    }
    bool isIdle = mFirstEvent == mLastEvent && mEvents[mFirstEvent].type == Event::TYPE_NONE;
    if ((isRead || isTimeout || isIdle) && !mIsSpectator) {
      u8 coinIdx = System::RaceManager::spInstance->random2->nextU32(mCoinCount);

      if (mFirstEvent == mLastEvent && !mIsOnline && mCoins[coinIdx].isMovable) {
        mCoins[coinIdx].isMovable = false;
        u8 point = mCoins[coinIdx].point;
        if (mCoins[coinIdx].group <= mGroup && mCoins[coinIdx].owner >= mPlayerCount && mCoins[coinIdx].claimant >= mPlayerCount &&
            !(point < mPointCount && mPoints[point].type == POINT_TYPE_SMALL) &&
            mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_STAY) &&
            mCoins[coinIdx].object->getClipInfo()->isClipped()) {
          u8 i;
          for (i = 0; i < mPlayerCount; i++) {
            if (System::RaceConfig::spInstance->mRaceScenario.getPlayerType(i) ==
                System::RaceConfig::Player::TYPE_REAL_LOCAL) {
              const EGG::Vector3f& position = Kart::KartObjectManager::spInstance->getObject(i)->getPos();
              if (getDistance(position, mCoins[coinIdx].object->getPositionVector()) < sMoveMinDistance) {
                break;
              }
            }
          }
          if (i >= mPlayerCount) {
            pushVanishEvent(coinIdx);
          }
        }
      }

      if (mFirstEvent == mLastEvent) {
        u8 playerId = coinIdx % mPlayerCount;
        if (mIsOnline) {
          u8 end = playerId < 1 ? mPlayerCount - 1 : playerId - 1;
          while (playerId != end) {
            if (!mIsDisconnected[playerId]) {
              break;
            }
            playerId = playerId + 1 < mPlayerCount ? playerId + 1 : 0;
          }
        }
        if (isLocal(playerId)) {
          bool canMove = mCoins[coinIdx].group <= mGroup && mCoins[coinIdx].owner >= mPlayerCount && mCoins[coinIdx].claimant >= mPlayerCount &&
                         mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_INVALID) &&
                         mCoins[coinIdx].object->isReady();
          if (mIsOnline) {
            for (u8 i = 0; i < mPlayerCount; i++) {
              if (!mCoins[coinIdx].isKnownToPlayer[i] && !mIsDisconnected[i]) {
                canMove = false;
                break;
              }
            }
          }
          bool isForced = mIsOnline && mCoins[coinIdx].group <= mGroup && mCoins[coinIdx].owner < mPlayerCount &&
                          mCoins[coinIdx].claimant == mCoins[coinIdx].owner &&
                          mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_HOLD) &&
                          mCoins[coinIdx].object->isReady() && mIsDisconnected[mCoins[coinIdx].owner];
          if (canMove || isForced) {
            u8 point = System::RaceManager::spInstance->random2->nextU32(mPointCount);
            if (!mPoints[point].isUsed && mPoints[point].isFree &&
                !(MapObjManager::spInstance->mWater &&
                  mPoints[point].position.y < MapObjManager::getWaterHeight())) {
              pushMoveEvent(coinIdx, point, isForced);
            }
          }
        }
      }

      if (mFirstEvent == mLastEvent && mIsOnline && mEvents[mFirstEvent].type == Event::TYPE_NONE &&
          mCoins[coinIdx].group <= mGroup && mCoins[coinIdx].owner >= mPlayerCount && mCoins[coinIdx].claimant >= mPlayerCount) {
        if (mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_INVALID) && mCoins[coinIdx].object->isReady()) {
          pushHiddenEvent(coinIdx);
        } else if (mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_STAY) && mCoins[coinIdx].object->isReady()) {
          pushSyncEvent(coinIdx, mCoins[coinIdx].object->getPositionVector());
        }
      }

      if (mFirstEvent == mLastEvent && mEvents[mFirstEvent].type != Event::TYPE_NONE) {
        pushEvent(Event::TYPE_NONE);
      }

      if (mFirstEvent != mLastEvent) {
        mEventFrame = mFrame;
        mFirstEvent = getNextEvent(mFirstEvent);
        mEventCounter = mEventCounter + 1 < 4 ? mEventCounter + 1 : 0;

        if (mEvents[mFirstEvent].type == Event::TYPE_LOSE) {
          for (u8 i = 0; i < mCoinCount; i++) {
            mCoins[i].order = mCoinCount;
          }
          u8 playerId = mEvents[mFirstEvent].lose.playerId;
          u8 count = mEvents[mFirstEvent].lose.count;
          u32 frame = mEvents[mFirstEvent].lose.frame;
          u8 order = 0;
          for (u8 i = 0; i < mCoinCount && order < count; i++) {
            if (mCoins[i].group <= mGroup && playerId == mCoins[i].owner && mCoins[i].claimant == mCoins[i].owner &&
                mCoins[i].frame <= frame && mCoins[i].object->isLastState(ObjBattleCoin::STATE_HOLD)) {
              mCoins[i].claimant = mPlayerCount;
              mCoins[i].order = order;
              order++;
              mHasCoinChange = true;
            }
          }
          mFirstEvent = getNextEvent(mFirstEvent);
        }

        if (mEvents[mFirstEvent].type == Event::TYPE_DROP) {
          mEvents[mFirstEvent].frame = mEvents[mFirstEvent].drop.frame;
          u8 first = mMaxCoinsPerEvent * mEvents[mFirstEvent].drop.part;
          u8 totalCount = 0;
          u8 count = 0;
          for (u8 i = 0; i < mCoinCount; i++) {
            if (mCoins[i].order < mCoinCount) {
              if (count < mMaxCoinsPerEvent && mCoins[i].order == first + count) {
                mEvents[mFirstEvent].drop.coins[count] = i;
                count++;
              }
              totalCount++;
            }
          }
          mEvents[mFirstEvent].drop.count = count;
          mEvents[mFirstEvent].drop.angle += 6.2831855f * first / totalCount;
          mEvents[mFirstEvent].drop.totalCount = totalCount;
        } else if (mEvents[mFirstEvent].type == Event::TYPE_STEAL) {
          mEvents[mFirstEvent].frame = mEvents[mFirstEvent].steal.frame;
          u8 first = mMaxCoinsPerEvent * mEvents[mFirstEvent].steal.part;
          u8 count = 0;
          for (u8 i = 0; i < mCoinCount && count < mMaxCoinsPerEvent; i++) {
            if (mCoins[i].order < mCoinCount && mCoins[i].order == first + count) {
              mEvents[mFirstEvent].steal.coins[count] = i;
              count++;
            }
          }
          mEvents[mFirstEvent].steal.count = count;
        } else {
          mEvents[mFirstEvent].frame = mFrame;
        }

        for (u8 i = 0; i < mPlayerCount; i++) {
          mHasReadEvent[i] = false;
        }
        mHasEventChange = true;
      }
    }
    writePacket();
  }
  readPackets();

  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner < mPlayerCount && mCoins[i].claimant == mCoins[i].owner &&
        mCoins[i].object->isBeingCollectedBy(mCoins[i].owner) && _1f68[mCoins[i].owner]) {
      mCoins[i].object->collectNow(mCoins[i].owner);
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    _1f68[i] = false;
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    mCoins[i].object->update();
    mCoins[i].object->updateModel();
  }

  mAvailableCoinCount = 0;
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner >= mPlayerCount && mCoins[i].claimant >= mPlayerCount && mCoins[i].object->isOnGround()) {
      mAvailableCoinCount++;
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mCoinCounts[i] = 0;
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner < mPlayerCount && mCoins[i].claimant == mCoins[i].owner &&
        mCoins[i].object->isLastState(ObjBattleCoin::STATE_HOLD) &&
        !(mIsOnline && mIsDisconnected[mCoins[i].owner])) {
      mCoinCounts[mCoins[i].owner]++;
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPiles[i]) {
      mPiles[i]->vf18();
      mPiles[i]->updateModel();
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    _1f68[i] = false;
  }
  mFrame++;
}

void CoinManager::calcScreenPiles() {
  for (u8 i = 0; i < mScreenCount; i++) {
    if (mScreenPiles[i]) {
      mScreenPiles[i]->update();
      mScreenPiles[i]->updateModel();
    }
  }
}

void CoinManager::touchCoin(u8 playerId, u8 coinIdx) {
  if (mIsSpectator) {
    return;
  }
  if (!isLocal(playerId)) {
    return;
  }
  if (isOut(playerId)) {
    return;
  }
  Coin& coin = mCoins[coinIdx];
  if (coin.owner < mPlayerCount) {
    return;
  }
  u8 claimant = coin.claimant;
  if (claimant < mPlayerCount && mPriorities[playerId] >= mPriorities[claimant]) {
    return;
  }
  coin.claimant = playerId;
  mHasCoinChange = true;
  if (claimant >= mPlayerCount) {
    System::RaceManager::spInstance->addMissionScore(8);
  }
}

void CoinManager::setMovable(u8 coinIdx) {
  if (mIsSpectator) {
    return;
  }
  if (mLocalPlayerCount == 0) {
    return;
  }
  if (System::RaceManager::spInstance->finished_player_count != 0) {
    return;
  }
  if (!mCoins[coinIdx].object->isLastState(ObjBattleCoin::STATE_STAY) || !mCoins[coinIdx].object->isReady()) {
    return;
  }
  mCoins[coinIdx].isMovable = true;
}

static inline f32 clamp(f32 x, f32 low, f32 high) { return x > high ? high : (x < low ? low : x); }
static inline f32 atan2Rad(f32 y, f32 x) { return 0.024543693f * nw4r::math::Atan2FIdx(y, x); }

void CoinManager::dropCoins(u8 playerId, u8 count) {
  if (count < 1) {
    return;
  }
  if (mIsSpectator) {
    return;
  }
  if (!isLocal(playerId)) {
    return;
  }
  if (isOut(playerId)) {
    return;
  }
  if (mCoinCounts[playerId] == 0) {
    return;
  }
  u32 needed = (count - 1) / mMaxCoinsPerEvent + 2;
  if (needed >= MAX_EVENTS) {
    return;
  }
  u32 end = (mLastEvent + needed) % MAX_EVENTS;
  u32 idx = getNextEvent(mLastEvent);
  for (; idx != end; idx = (idx + 1 < MAX_EVENTS) ? (idx + 1) : 0) {
    if (mFirstEvent == idx) {
      return;
    }
  }

  const EGG::Vector3f& kartPos = Kart::KartObjectManager::spInstance->getObject(playerId)->getPos();
  EGG::Vector3f pos;
  pos.x = kartPos.x;
  pos.y = kartPos.y;
  pos.z = kartPos.z;
  EGG::Vector3f dir = VEC3_fromNeg(*playerPointers_getSpeed(Kart::KartObjectManager::spInstance->getObject(playerId)));
  dir.y = 0.0f;
  if (dir.isSmall()) {
    EGG::Vector3f back = VEC3_fromNeg(PlayerPointers_getMalCol2(Kart::KartObjectManager::spInstance->getObject(playerId)));
    dir.x = back.x;
    dir.z = back.z;
    dir.y = 0.0f;
    if (dir.isSmall()) {
      dir = lbl_802A4148;
    }
  }
  dir.normalise2();
  dir.x = clamp(dir.x, -1.0f, 1.0f);
  dir.z = clamp(dir.z, -1.0f, 1.0f);
  f32 angle = atan2Rad(dir.x, dir.z);

  mLastEvent = getNextEvent(mLastEvent);
  Event& loseEvent = mEvents[mLastEvent];
  loseEvent.type = Event::TYPE_LOSE;
  loseEvent.lose.frame = mFrame;
  loseEvent.lose.count = count;
  loseEvent.lose.playerId = playerId;

  u8 remaining = count;
  u8 part = 0;
  while (remaining != 0) {
    u32 idx = getNextEvent(mLastEvent);
    mLastEvent = idx;
    mEvents[idx].type = Event::TYPE_DROP;
    mEvents[idx].drop.frame = mFrame;
    mEvents[idx].drop.count = 0;
    mEvents[idx].drop.part = part;
    mEvents[idx].drop.x = pos.x;
    mEvents[idx].drop.y = pos.y;
    mEvents[idx].drop.z = pos.z;
    mEvents[idx].drop.angle = angle;
    mEvents[idx].drop.totalCount = count;
    u8 step = mMaxCoinsPerEvent;
    if (remaining < step) {
      step = remaining;
    }
    remaining -= step;
    part++;
  }
}

void CoinManager::stealCoins(u8 playerId, u8 victimId, u8 count) {
  if (count < 1) {
    return;
  }
  if (mIsSpectator) {
    return;
  }
  if (!isLocal(victimId)) {
    return;
  }
  bool isPlayerOut = mHasFinished[playerId] || System::RaceManager::spInstance->getPlayer(playerId)->hasFinished() ||
                     mHasFinished[victimId] || System::RaceManager::spInstance->getPlayer(victimId)->hasFinished();
  if (isPlayerOut) {
    return;
  }
  if (mCoinCounts[victimId] == 0) {
    return;
  }
  u32 needed = (count - 1) / mMaxCoinsPerEvent + 2;
  if (needed >= MAX_EVENTS) {
    return;
  }
  u32 end = (mLastEvent + needed) % MAX_EVENTS;
  u32 idx = getNextEvent(mLastEvent);
  for (; idx != end; idx = (idx + 1 < MAX_EVENTS) ? (idx + 1) : 0) {
    if (mFirstEvent == idx) {
      return;
    }
  }

  mLastEvent = getNextEvent(mLastEvent);
  Event& loseEvent = mEvents[mLastEvent];
  loseEvent.type = Event::TYPE_LOSE;
  loseEvent.lose.frame = mFrame;
  loseEvent.lose.count = count;
  loseEvent.lose.playerId = victimId;

  u8 part = 0;
  while (count != 0) {
    mLastEvent = getNextEvent(mLastEvent);
    Event& ev = mEvents[mLastEvent];
    ev.type = Event::TYPE_STEAL;
    ev.steal.frame = mFrame;
    ev.steal.count = 0;
    ev.steal.part = part;
    ev.steal.playerId = playerId;
    u8 step = mMaxCoinsPerEvent;
    if (count < step) {
      step = count;
    }
    count -= step;
    part++;
  }
}

bool CoinManager::isSettled() const {
  for (u8 i = 0; i < mPlayerCount; i++) {
    if ((!mHasFinished[i] || !mHasNoEvent[i]) && !mIsDisconnected[i]) {
      return false;
    }
  }
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].owner < mPlayerCount) {
      if (!(mCoins[i].object->isLastState(ObjBattleCoin::STATE_HOLD) && mCoins[i].object->isReady())) {
        return false;
      }
    }
  }
  return true;
}

void CoinManager::stopEffects() {
  for (u8 i = 0; i < mCoinCount; i++) {
    if (mCoins[i].object) {
      mCoins[i].object->endGame();
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPiles[i]) {
      mPiles[i]->hide();
    }
  }
}

void CoinManager::vf() {}

s32 SyncPosField::getBitCount() { return 14; }
s32 AngleField::getBitCount() { return 10; }
s32 PosYField::getBitCount() { return 10; }
s32 PosXZField::getBitCount() { return 13; }

} // namespace Battle
