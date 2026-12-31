#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemPlayer.hpp"

#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "kart/KartInput.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "sound/RaceRSARPlayer.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

// Effects::Player is only forward-declared in effect/Items.hpp; offset 0x4c is unnamed in Pulsar.
namespace Effects {
class Player {
public:
  u8 _00[0x4c];
  unk32 unk_4c;
};
} // namespace Effects

static inline void resetPlayerEffect4c(Effects::Mgr* mgr, u8 playerIdx) {
  mgr->mPlayers[playerIdx]->unk_4c = 0;
}

// TODO: rename these once the classes they belong to are decompiled.
extern "C" {
void fn_1_205294(Audio::RaceRSARPlayer* sound, s8 hudSlot);

void setupSingle(Kart::KartObjectProxy*, s32);
s32 PlayerPointers_isBike(Kart::KartObjectProxy*);
EGG::Vector3f* PlayerPointers_getMalCol2(Kart::KartObjectProxy*);
void PlayerSub10_activateMushroom(Kart::KartMove*);
bool PlayerSub10_applyLightning(Kart::KartMove*);
void PlayerSub10_activateBullet(Kart::KartMove*, s32 pointIdx);
void KartObjectProxy_incrementItemsCollisionCount(Kart::KartMove*);
bool fn_1_2AD3D8(Kart::KartObjectProxy*);
}

// TODO: copies of EGG::Vector3f::zero, ex and ey that belong to RKSystem
extern const EGG::Vector3f lbl_802A4100;

namespace Item {

enum {
  SOUND_ROULETTE = 0xe2,
  SOUND_GOT_ITEM = 0xe3,
  SOUND_GOT_KUMO = 0xe4,
};

static inline const System::KPadRaceInputState& getInputState(const Kart::KartObjectProxy& kart) {
  return kart.getInput().currentInputState;
}

static inline bool hasItemRoute() {
  const System::MapdataItemPathAccessor* paths = System::CourseMap::instance()->getItemPaths();
  return paths && paths->size() != 0;
}

static inline u8 getFirstPoint(bool hasRoute) {
  if (hasRoute) {
    return 0;
  }
  return ItemPoint::NO_POINT;
}

ItemPlayer::ItemPlayer() : mFlags(0) {}

void ItemPlayer::init(u8 playerIdx) {
  setupSingle(this, playerIdx);
  mFlags = 0;
  mPlayerIdx = playerIdx;
  mIsHuman = RaceGlobals::isHuman(playerIdx);
  mIsRemote = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerType ==
              System::RaceConfig::Player::TYPE_REAL_ONLINE;
  mKart = Kart::KartObjectManager::spInstance->getObject(playerIdx);
  mDriver = DriverManager::spInstance->getDriver(playerIdx);
  mIsBike = PlayerPointers_isBike(mDriver) == 1;
  const EGG::Vector3f& pos = getPos();
  mLastPos.x = pos.x;
  mLastPos.y = pos.y;
  mLastPos.z = pos.z;
  mPosDelta = lbl_802A4100;
  mSlope = 0.0f;
  mHudSlot = (s8)System::RaceConfig::spInstance->getLocalPlayerCount(mPlayerIdx);
  mRoulette.init(this);
  mInventory.init(this);
  mObj.init(this);
  mPoint.init(getFirstPoint(hasItemRoute()), true);
  mUsedKinoko = false;
  _239 = false;
  mStickX = 0.0f;
  mUseTimer = 0;
  mIsCleared = false;
}

void ItemPlayer::calcInput() {
  bool wasHeld = (mFlags & FLAG_HELD) != 0;
  const System::KPadRaceInputState& input = getInputState(*this);
  bool isHeld = (input.mButtons >> 2) & 1;
  mFlags &= ~(0x8000 | FLAG_RELEASED | FLAG_PRESSED | FLAG_HELD | FLAG_CAN_USE);
  if (isHeld) {
    if (wasHeld) {
      mFlags |= FLAG_HELD;
    } else {
      mFlags |= FLAG_HELD | FLAG_PRESSED;
    }
  } else if (wasHeld) {
    mFlags |= FLAG_RELEASED;
  }
}

// Moves value towards target by at most step.
static inline f32 approach(f32 value, f32 target, f32 step) {
  if (target > value) {
    return value + step > target ? target : value + step;
  }
  return value - step < target ? target : value - step;
}

static inline bool cannotUseItems(Kart::KartState* state) {
  bool isOutOfAction;
  bool isRespawning;
  bool ret = true;
  isOutOfAction = true;
  isRespawning = true;
  if (!state->on(Kart::KART_FLAG_BEFORE_RESPAWN) && (state->field(1) & 0x1b) == 0) {
    isRespawning = false;
  }
  if (!isRespawning && (state->field(2) & 0x20c0100) == 0) {
    isOutOfAction = false;
  }
  if (!isOutOfAction && (state->field(4) & 0x74e80) == 0) {
    ret = false;
  }
  return ret;
}

inline void ItemPlayer::onRouletteEnd(ItemId itemId, bool forcedByCapacity) {
  if (itemId == ITEM_THUNDER_CLOUD) {
    ItemManager::spInstance->useKumo(mPlayerIdx);
    playSound(SOUND_GOT_KUMO);
  } else {
    // Two players on one console share the supply of objects.
    ItemPlayer* other = ItemManager::spInstance->getOtherPlayer(mPlayerIdx);
    if (other && other->hasMultipleItem(false)) {
      forcedByCapacity = true;
    }
    mInventory.setItem(itemId, forcedByCapacity);
    playSound(SOUND_GOT_ITEM);
  }
}

void ItemPlayer::calc() {
  calcInput();
  if (kartState()->on(Kart::KART_FLAG_VANISH)) {
    mUsedKinoko = false;
    _239 = false;
    return;
  }
  mUsedKinoko = false;
  mStickX = approach(mStickX, getInputState(*this).mStick.x, 0.06666667f);
  mUseTimer--;

  const EGG::Vector3f& pos = getPos();
  VEC3Sub(&mPosDelta, &pos, &mLastPos);
  mLastPos.x = pos.x;
  mLastPos.y = pos.y;
  mLastPos.z = pos.z;
  EGG::Vector3f dir;
  normalize(dir, mPosDelta);
  if (kartState()->on(Kart::KART_FLAG_ALL_WHEELS_COLLISION)) {
    dir.y = clamp(dir.y, -0.85f, 0.85f);
  }
  f32 frontY = fn_1_2AD3D8(this) ? 0.0f : PlayerPointers_getMalCol2(this)->y;
  f32 slope = lerp(frontY, dir.y, getSpeedRatioCapped());
  slope = slope > 0.0f ? lerp(0.0f, 0.9f, slope) : lerp(0.0f, -0.9f, -slope);
  mSlope += 0.05f * (slope - mSlope);

  if (mFlags & FLAG_LOCKED) {
    Kart::KartState* state = kartState();
    bool isLocked = cannotUseItems(state);
    if (!isLocked && !(state->field(3) & 0x40)) {
      mFlags &= ~FLAG_LOCKED;
    }
  } else {
    bool isLocked = cannotUseItems(kartState());
    if (isLocked) {
      mFlags |= FLAG_LOCKED;
    } else {
      calcButtons();
      mFlags |= FLAG_CAN_USE;
    }
  }

  if (RaceGlobals::frame == 60) {
    mObj.startRace();
  }
  if (mObj.isHolding()) {
    mObj.calc();
  }
  if (mIsRemote && !mIsCleared) {
    mObj.calcRemote();
  }
  if (mInventory.hasItem()) {
    if (System::RaceManager::spInstance->getPlayer(mPlayerIdx)->hasFinished()) {
      mInventory.discard(false);
    }
    if (mInventory.canUse() && (mFlags & (u32)(FLAG_CAN_USE | FLAG_USE | FLAG_USE_INVENTORY)) ==
                                   (FLAG_CAN_USE | FLAG_USE | FLAG_USE_INVENTORY) &&
        !kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      mObj.use(0);
      mFlags &= ~(FLAG_STICK_UP | FLAG_STICK_DOWN);
      _10 = 0;
      _14 = 0;
    }
    mInventory.calc();
  }
  if (mRoulette.isActive()) {
    if ((u32)mHudSlot < 4) {
      fn_1_205294(Audio::RaceRSARPlayer::sInstance, mHudSlot);
    }
    if (mRoulette.calc()) {
      bool forcedByCapacity;
      ItemId itemId = mRoulette.end(&forcedByCapacity);
      onRouletteEnd(itemId, forcedByCapacity);
    }
  }
  calcPoint();
  _239 = false;
}

void ItemPlayer::playSound(u32 soundId) {
  if ((u32)mHudSlot < 4) {
    Audio::RaceRSARPlayer::sInstance->playSound(soundId, mHudSlot);
  }
}

void ItemPlayer::stopSound(u32 soundId) {
  if ((u32)mHudSlot < 4) {
    if (soundId == SOUND_ROULETTE) {
      fn_1_205294(Audio::RaceRSARPlayer::sInstance, mHudSlot);
    } else {
      Audio::RaceRSARPlayer::sInstance->holdSound(soundId, mHudSlot);
    }
  }
}

bool ItemPlayer::canTrail() const {
  if (!mInventory.hasItem() || mObj.isHolding()) {
    return false;
  }
  return ItemBehavior::sBehaviors[mInventory.mItem].mUseType == USE_TYPE_THROW;
}

void ItemPlayer::calcButtons() {
  mFlags &= ~(0x8 | FLAG_USE_ROULETTE | FLAG_USE_INVENTORY | FLAG_USE_OBJ | FLAG_USE | FLAG_RELEASE);
  calcStick();
  if (mFlags & FLAG_PRESSED) {
    if (checkUse()) {
      mFlags |= FLAG_USE;
    }
  }
  if (mFlags & FLAG_WAIT_RELEASE) {
    bool isHeld = (getFlags() & FLAG_HELD) != 0;
    mFlags = getFlags() & ~FLAG_WAIT_RELEASE;
    if (!isHeld && checkUse()) {
      mFlags |= FLAG_RELEASE;
    }
  }
}

void ItemPlayer::calcStick() {
  f32 y = getInputState(*this).mStick.y;
  if (y > 0.6f) {
    mFlags |= FLAG_STICK_UP;
  } else if (y < 0.1f) {
    mFlags &= ~FLAG_STICK_UP;
  }
  if (y < -0.6f) {
    mFlags |= FLAG_STICK_DOWN;
  } else if (y > -0.1f) {
    mFlags &= ~FLAG_STICK_DOWN;
  }
}

bool ItemPlayer::checkUse() {
  if (!System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    return false;
  }
  if (kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    return false;
  }
  if (kartState()->on(Kart::KART_FLAG_BURNOUT)) {
    return false;
  }
  if (mObj.isHolding()) {
    mFlags |= FLAG_USE_OBJ;
  } else if (mInventory.hasItem()) {
    mFlags |= FLAG_USE_INVENTORY;
  } else if (mRoulette.isActive()) {
    mFlags |= FLAG_USE_ROULETTE;
  }
  return true;
}

void ItemPlayer::activateKinoko() {
  PlayerSub10_activateMushroom(kartMove());
  mUsedKinoko = true;
}

void ItemPlayer::activateStar() { kartMove()->activateStar(); }

void ItemPlayer::activateKinokoBig() { kartMove()->activateMega(); }

void ItemPlayer::activateKiller() { PlayerSub10_activateBullet(kartMove(), 255); }

void ItemPlayer::vf_8079870c() {}

void ItemPlayer::onKillerEnd() { mRoulette.endItem(ITEM_BULLET_BILL); }

static inline bool isImmuneToThunder(Kart::KartState* state) {
  bool ret = true;
  if (!(state->field(1) & 0x102) && (state->field(2) & 0x20c6000) == 0) {
    ret = false;
  }
  return ret;
}

bool ItemPlayer::applyThunder() {
  Kart::KartState* state = kartState();
  if (isImmuneToThunder(state) || (state->field(1) & 0x10)) {
    return false;
  }
  bool isHit = PlayerSub10_applyLightning(kartMove());
  resetPlayerEffect4c(Effects::Mgr::sInstance, getPlayerIdx());
  if (isHit) {
    KartObjectProxy_incrementItemsCollisionCount(kartMove());
  }
  return isHit;
}

void ItemPlayer::applyShock() {
  if (!isImmuneToThunder(kartState())) {
    kartMove()->applyShock1();
  }
}

void ItemPlayer::clear(bool arg) {
  if (arg) {
    mIsCleared = true;
  }
  if (!mIsRemote || arg) {
    if (mInventory.hasItem()) {
      mInventory.discard(false);
    }
    if (mRoulette.isActive()) {
      mRoulette.cancel();
    }
    if (mRoulette.mActiveItem != ITEM_NONE) {
      mRoulette.endItem(mRoulette.mActiveItem);
    }
    if (mObj.isHolding()) {
      mObj.clear();
    }
  }
}

void ItemPlayer::onDrop(ItemObj* obj) { obj->setLastPos(getPos()); }

void ItemPlayer::onRemoteThrow(ItemObj* obj) {
  if (!(obj->mFlags7c & 1)) {
    obj->startThrown(0.0f);
  }
  mDriver->throwObj(obj);
  obj->initThrown();
}

void ItemPlayer::calcPoint() {
  if (mPoint.mIdx != 255) {
    const EGG::Vector3f& pos = getPos();
    mPoint.calc(pos);
    if (!isClose(mPoint.mPos, pos)) {
      mPoint.search(pos);
    }
  }
}

void ItemPlayer::cancelRoulette() {
  if (!mIsRemote && mRoulette.isActive()) {
    mRoulette.cancel();
  }
}

void ItemPlayer::loseItems(s32 arg) {
  bool isOnline = RaceGlobals::isOnline;
  if (!mIsRemote && (!isOnline || mRoulette.mActiveItem == ITEM_NONE)) {
    if (mInventory.canUse() && mInventory.mItem != ITEM_THUNDER_CLOUD) {
      mInventory.lose();
    }
    if (mRoulette.isActive()) {
      mRoulette.cancel();
    }
    if (!mIsRemote && mObj.canRelease()) {
      mObj.release(arg);
    }
  }
}

void ItemPlayer::releaseObjs(bool onlyTrail, s32 arg) {
  if (!mIsRemote && mObj.canRelease() &&
      (!onlyTrail || mObj.mHoldType == ItemPlayerObj::HOLD_TRAIL)) {
    mObj.release(arg);
  }
}

bool ItemPlayer::useRemoteItem(ItemId itemId) {
  if (itemId == ITEM_NONE) {
    return true;
  }
  s32 state = mRoulette.mState;
  if (state != ItemRoulette::STATE_IDLE) {
    if (state == ItemRoulette::STATE_SPINNING && mRoulette.mTimer < 60) {
      return true;
    }
    bool forcedByCapacity = mRoulette.mForcedByCapacity;
    mRoulette.stop();
    mInventory.setItem(itemId, forcedByCapacity);
  }
  mInventory.useItem(1);
  return mInventory.mItem == ITEM_NONE;
}

void ItemPlayer::startRoulette(s32 humanBoxType, s32 cpuBoxType, bool isShort) {
  if (!mInventory.hasItem() && !mIsRemote &&
      !System::RaceManager::spInstance->getPlayer(mPlayerIdx)->hasFinished()) {
    bool isHuman = mIsHuman;
    isShort = RaceGlobals::isOnline ? false : isShort;
    s32 boxType = isHuman ? humanBoxType : cpuBoxType;
    mRoulette.start(boxType, RaceGlobals::getItemPosition(mPlayerIdx), isHuman, isShort);
  }
}

void ItemPlayer::restartRoulette() { mRoulette.restart(); }

void ItemPlayer::resetPoint(const EGG::Vector3f& pos) {
  u8 idx;
  if (mPoint.findNearest(pos, &idx)) {
    mPoint.init(idx, true);
    calcPoint();
  }
}

bool ItemPlayer::findNearestPoint(const EGG::Vector3f& pos, u8* idx) const {
  return mPoint.findNearest(pos, idx);
}

bool ItemPlayer::hasTripleItem(bool inventoryOnly) {
  if (!inventoryOnly && mRoulette.isActive() && mRoulette.mDecidedItem >= ITEM_TRIPLE_GREEN_SHELL) {
    return true;
  }
  return mInventory.hasTriple() || mObj.hasTriple();
}

bool ItemPlayer::hasMultipleItem(bool inventoryOnly) {
  if (!inventoryOnly && mRoulette.isActive() && isMultiple(mRoulette.mDecidedItem)) {
    return true;
  }
  return mInventory.hasMultiple() || mObj.hasMultiple();
}

s32 ItemPlayer::getItemCount(ItemObjId objId) const {
  s32 count = 0;
  if (mInventory.hasItem() && objId == ItemBehavior::sBehaviors[mInventory.mItem].mObjId) {
    count = mInventory.mCount;
  }
  if (mRoulette.isActive() && !mRoulette.mForcedByCapacity &&
      objId == ItemBehavior::sBehaviors[mRoulette.mDecidedItem].mObjId) {
    count += ItemBehavior::sBehaviors[mRoulette.mDecidedItem].mCount;
  }
  return count;
}

void ItemPlayer::startUseTimer() { mUseTimer = 120; }

void ItemPlayer::stopUseTimer() { mUseTimer = 0; }

// Not used
extern const f32 sForward[3] = {0.0f, 0.0f, 1.0f};

} // namespace Item
