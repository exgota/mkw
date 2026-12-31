#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemObjKouraRed.hpp"

#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartObjectManager.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

namespace Audio {
class ItemWarningMgr;
}

// TODO: rename these once the files they live in name them.
extern "C" {
f32 KartObjectProxy_getTriggersCollisionRadius(const Kart::KartObjectProxy* kart);
bool KartObjectProxy_isRespawning(const Kart::KartObjectProxy* kart);
// Shows on the map of each local player that a shell is coming.
void RaceHUD_onItemObjTargeting(Item::ItemObj* obj);
extern Audio::ItemWarningMgr* lbl_1_bss_4C40;
void* AudioItemWarningMgr_getItemWarning(Audio::ItemWarningMgr* mgr, u8 localPlayerIdx);
void AudioItemWarningMgr_playTargetedWarning(void* warning, f32 dist);
}

namespace Item {

ItemObj** ItemObjKouraRed::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKouraRed;
  }
  return objs;
}

extern const ItemBehavior kouraRedBehavior = {
    true, true, OBJ_KOURA_RED, 1, 1, false, USE_TYPE_THROW, nullptr,
};

extern const ItemBehavior tripleKouraRedBehavior = {
    true, true, OBJ_KOURA_RED, 3, 2, false, USE_TYPE_CIRCLE, nullptr,
};

const ItemObjParam ItemObjKouraRed::sParam = {
    ItemObjKouraRed::create,
    8, 12, -1, -1,
    false, false, false,
    &ItemObj::updateKouraRed,
    ItemObjKouraRed::pack, 0, false,
    17000.0f, 2.0f, 31.0f, 70.0f, 34.0f, 1.0f, 2.1f, 0.03f, 0.03f, 0.002f,
    true, true, true, false,
    1, 250, 251, 252,
    1.0f, true,
};

ItemState<ItemObjKouraRed> ItemObjKouraRed::sStates[STATE_COUNT] = {
    {STATE_HELD, nullptr, &ItemObjKouraRed::updateSlideState},
    {STATE_SLIDE, nullptr, &ItemObjKouraRed::updateSlideState},
    {STATE_SEARCH, nullptr, &ItemObjKouraRed::updateSearch},
    {STATE_ROUTE, &ItemObjKouraRed::enterRoute, &ItemObjKouraRed::updateRouteState},
    {STATE_TRACK, &ItemObjKouraRed::enterTrack, &ItemObjKouraRed::updateTrack},
    {STATE_NEAR, nullptr, &ItemObjKouraRed::updateNear},
    {STATE_LOST, nullptr, &ItemObjKouraRed::updateLost},
};

ItemObjKouraRed::ItemObjKouraRed() { initStates(this, sStates, STATE_COUNT); }

void ItemObjKouraRed::onHitWallKouraRed(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  startSlide();
  onHitWallSlide(pos, dir);
  mNextState = STATE_SLIDE;
}

u8 ItemObjKouraRed::getPlayerAhead() const {
  u8 playerIdx = getThrowerIdx();
  if (playerIdx >= 12) {
    return 12;
  }
  const System::RaceManager* race = System::RaceManager::spInstance;
  u8 position = race->players[playerIdx]->position - 1;
  if (position < 1) {
    position = RaceGlobals::playerCount;
  }
  return RaceGlobals::playerCount > 1 ? race->player_id_in_each_position[position - 1] : 12;
}

bool ItemObjKouraRed::initThrow(ItemPlayerObj* holder) {
  bool isForward;
  resetState();
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_DOWN) {
    isForward = false;
    startSlide(holder, 0, false, false, 50.0f);
    mNextState = STATE_SLIDE;
    mPoint.clear();
  } else {
    isForward = true;
    if (!RaceGlobals::isBattle && holder->mPlayer->mPoint.mIdx != ItemPoint::NO_POINT) {
      startRoute(holder, 45, true, false, true, getPlayerAhead(), false, 75.0f);
      mNextState = STATE_ROUTE;
    } else {
      startSlide(holder, 0, true, false, 75.0f);
      mNextState = STATE_SEARCH;
      mPoint.clear();
    }
    mFlags78 |= 0x100;
  }
  resetTracking();
  if (isOnline()) {
    mNextState = STATE_HELD;
  }
  mDelta = mSpeed;
  return isForward;
}

void ItemObjKouraRed::update() {
  EGG::Vector3f lastPos = *mCurPos;
  if (mTimer > 2400) {
    breakByObject(true);
    return;
  }
  updateState();
  u8 state = mState;
  calcSlideAngle();
  holdSound(247, 0.0f);
  if (mTarget) {
    s32 localPlayerIdx =
        System::RaceConfig::spInstance->getLocalPlayerCount(mTarget->getPlayerIdx());
    if ((s8)localPlayerIdx >= 0) {
      AudioItemWarningMgr_playTargetedWarning(AudioItemWarningMgr_getItemWarning(lbl_1_bss_4C40, localPlayerIdx), mTargetDist);
    }
    if (state >= STATE_NEAR || (state == STATE_TRACK && mStateFrames > 20)) {
      DriverManager::spInstance->lookAt(*mCurPos, mTarget->getPlayerIdx(), 1, 0);
    }
  }
  RaceHUD_onItemObjTargeting(this);
  VEC3Sub(&mDelta, mCurPos, &lastPos);
}

void ItemObjKouraRed::calcModel() {
  ItemObj::calcModel();
  if (isTrailVisible(false)) {
    s32 age = mTimer;
    bool isHidden = (mFlags74 & 0x100) != 0;
    Effects::Mgr::sInstance->mItems->updateKouraRed(mEffectIdx, getModelPos(), mScaleFactor,
                                                     mDelta, age, !isHidden);
  } else {
    Effects::Mgr::sInstance->mItems->fadeKouraRed(mEffectIdx);
  }
}

void ItemObjKouraRed::calcModelClipped() {
  ItemObj::calcModelClipped();
  if (isTrailVisible(false)) {
    Effects::Mgr::sInstance->mItems->updateKouraRed(mEffectIdx, mPos, mScaleFactor, mDelta, mTimer,
                                                     !(mFlags74 & 0x100));
  } else {
    Effects::Mgr::sInstance->mItems->fadeKouraRed(mEffectIdx);
  }
}

void ItemObjKouraRed::updateSlideState() { updateSlide(105.0f); }

void ItemObjKouraRed::onFindTarget() {
  mNextState = STATE_TRACK;
  if (isOnline()) {
    ItemNet::sendTarget(OBJ_KOURA_RED, mTarget->mPlayerIdx, getEventIdx());
  }
}

void ItemObjKouraRed::search(bool needsPosition) {
  if (mStateFrames > 16) {
    if (findTarget(needsPosition, true)) {
      onFindTarget();
    }
  } else if (mStateFrames > 4) {
    if (findTarget(needsPosition, false)) {
      onFindTarget();
    }
  }
}

void ItemObjKouraRed::setTarget(u8 playerIdx) {
  if (hasEntity() && mState != STATE_LOST) {
    startTracking(playerIdx);
    mNextState = STATE_TRACK;
  }
}

inline bool isShorter(const EGG::Vector3f& v, f32 len) { return VEC3LenSq(&v) < len * len; }

void ItemObjKouraRed::loseTarget() {
  if (hasEntity() && mTarget) {
    if (isShorter(mSpeed, 30.0f)) {
      breakByObject(false);
    } else {
      stopTracking();
      mNextState = STATE_LOST;
      mPoint.clear();
    }
  }
}

void ItemObjKouraRed::updateSearch() {
  updateSlide(105.0f);
  if (mFlags74 & FLAG74_1) {
    return;
  }
  search(false);
}

void ItemObjKouraRed::enterRoute() { mOnHitWall = &ItemObj::onHitWallKouraRed; }

void ItemObjKouraRed::updateRouteState() {
  updateRoute(130.0f, 0.01f, getPlayerAhead(), false);
  if (mFlags74 & FLAG74_1) {
    return;
  }
  if (mStateFrames > 1800) {
    startSlide();
    mNextState = STATE_SLIDE;
    return;
  }
  search(true);
}

void ItemObjKouraRed::enterTrack() { mOnHitWall = &ItemObj::onHitWallKouraRed; }

// The player is out of the race for a moment or cannot be hit.
inline bool isOut(ItemPlayer* player) {
  return KartObjectProxy_isRespawning(player) || player->mUseTimer > 0;
}

void ItemObjKouraRed::updateTrack() {
  bool isLost;
  if (isOut(mTarget)) {
    isLost = true;
  } else if (mFlags7c & FLAG7C_HELD) {
    if (mTarget->mIsRemote) {
      isLost = track(false, 50.0f, 0.2f);
    } else {
      isLost = track(true, 50.0f, 0.2f);
    }
  } else {
    isLost = track(!(mFlags7c & FLAG7C_ONLINE), 50.0f, 0.2f);
  }
  if (_1cf) {
    isLost = true;
  }
  if (isLost) {
    if (isOnline() && !mTarget->mIsRemote) {
      ItemNet::sendLoseTarget(OBJ_KOURA_RED, getEventIdx());
    }
    stopTracking();
    mNextState = STATE_LOST;
    mPoint.clear();
  }
}

bool ItemObjKouraRed::isNear(Kart::KartObjectProxy* kart) const {
  f32 dist = 1.5f * mRadius + KartObjectProxy_getTriggersCollisionRadius(kart);
  const EGG::Vector3f& pos = kart->getPos();
  EGG::Vector3f delta(mPos.x - pos.x, 0.0f, mPos.z - pos.z);
  return isShorter(delta, dist);
}

void ItemObjKouraRed::updateNear() {
  if (isOut(mTarget)) {
    breakByPlayer(false, 12);
  } else {
    track(false, 160.0f, 0.2f);
  }
  if (mStateFrames > 60 || isNear(mTarget->mKart)) {
    breakByPlayer(false, 12);
  }
}

void ItemObjKouraRed::updateLost() { updateSlide(140.0f); }

void ItemObjKouraRed::updateHeld(s32 reaction, ItemObj* other) {}

void ItemObjKouraRed::loadModel() {
  if (RaceGlobals::isTeamMode) {
    ItemObj::loadModel("koura_red", "koura_s", nullptr, 0, 0);
    loadTeamModel();
  } else {
    ItemObj::loadModel("koura_red", "koura_s", nullptr, 0, 0);
  }
}

u32 ItemObjKouraRed::pack(void* packet, ItemObj* obj, bool send) {
  ItemObjKouraRed* shell = (ItemObjKouraRed*)obj;
  if (shell && send) {
    shell->mIsReversed = VEC3Dot(&shell->mSpeed, &shell->mDir) < 0.0f;
    ItemNet::packFlag(shell->mIsReversed, &shell->mSpeed.y);
  }
  u8* end = ItemNet::packObj((u8*)packet, shell, send);
  end = ItemNet::packPoint(end, shell ? &shell->mPoint : nullptr, send);
  if (shell && !send) {
    shell->mIsReversed = ItemNet::readFlag(shell->mSpeed.y);
  }
  if (shell && send) {
    return (u32)ItemNet::sendThrow(OBJ_KOURA_RED);
  }
  return (u32)end;
}

void ItemObjKouraRed::vf_30() {
  ItemObj::vf_30();
  resetState();
  if (isThrown()) {
    if (mPoint.mIdx != ItemPoint::NO_POINT) {
      mNextState = STATE_ROUTE;
      initRoute(45, false, true, mIsReversed, getPlayerAhead(), false);
    } else {
      mNextState = STATE_SEARCH;
      initSlide(0, mIsReversed, false);
    }
    mFlags78 |= 0x100;
  } else {
    mNextState = STATE_SLIDE;
    initSlide(0, mIsReversed, false);
  }
  resetTracking();
}

bool ItemObjKouraRed::canHit(u8 playerIdx) {
  if ((mFlags78 & FLAG78_ON_GROUND) || (mFlags78 & FLAG78_4)) {
    return true;
  }
  if (isNear(Kart::KartObjectManager::spInstance->getObject(playerIdx))) {
    return true;
  }
  if (!hasEntity()) {
    return true;
  }
  removeBoxCol();
  mFlags7c |= 0x400000;
  mNextState = STATE_NEAR;
  changeTarget(playerIdx);
  return false;
}

s32 ItemObjKouraRed::onBreak() {
  if (!mClipInfo->isClipped()) {
    Effects::Mgr::sInstance->mItems->createKouraRedBreak(getModelPos(), mScaleFactor);
    Effects::Mgr::sInstance->mItems->fadeKouraRed(mEffectIdx);
  }
  return ItemObj::onBreak();
}

void ItemObjKouraRed::onRemove() {
  Effects::Mgr::sInstance->mItems->fadeKouraRed(mEffectIdx);
  ItemObj::onRemove();
}

void ItemObjKouraRed::onSpawn() {
  ItemObjTracking::onSpawn();
  Effects::Mgr::sInstance->mItems->killKouraRed(mEffectIdx);
}

u8 ItemObjKouraRed::getTargetPlayerIdx() const { return mTarget ? mTarget->mPlayerIdx : 12; }

} // namespace Item
