#define NW4R_MATH_BROADWAY
#include "item/ItemObjKumo.hpp"

#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartModel.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "model/ScnMgr.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"
#include "system/RaceModeBattle.hpp"
#include <nw4r/math/mathTriangular.hpp>

// TODO: rename these once the files they live in name them.
extern "C" {
void Items_createKaminariGumoPreEffect(Effects::Items* effects, s32 idx, const EGG::Vector3f& pos,
                 const EGG::Vector3f& scale);
void Items_killKaminariGumoPreEffect(Effects::Items* effects, s32 idx);
void Items_createKaminariGumoVanEffect(Effects::Items* effects, s32 idx, s32 playerIdx);
void Items_updateKaminariGumoVanEffect(Effects::Items* effects, s32 idx, const EGG::Vector3f& pos, s32 playerIdx);
void fn_1_196238(Effects::Player* effects, const EGG::Vector3f& pos);
// Makes other drivers look at something.
void fn_1_27D8B8(DriverManager* manager, const EGG::Vector3f& pos, const EGG::Vector3f& target,
                 s32 arg0, s32 arg1, s32 arg2, s32 playerIdx, f32 distance);
void fn_1_2C35B8(Kart::KartModel* model, const EGG::Vector3f& pos, s32 arg0, s32 arg1);
void fn_1_80068(Kart::KartObjectProxy* kart, s32 arg0, s32 arg1, f32 power);
// Radius of the kart
f32 KartObjectProxy_getTriggersCollisionRadius(const Kart::KartObjectProxy* kart);
// Index of the screen that shows a player, -1 if there is none
s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* kart);
bool KartObjectProxy_isRespawning(const Kart::KartObjectProxy* kart);
// Counts a hit that the player took.
void KartObjectProxy_incrementItemsCollisionCount(Kart::KartObjectProxy* kart);
}

using System::RaceConfig;

namespace Item {

typedef RaceConfig::Settings Settings;

enum Anm {
  ANM_COLOR,
};

ItemObj** ItemObjKumo::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKumo;
  }
  return objs;
}

static inline f32 capAbove(f32 x, f32 limit) { return x > limit ? limit : x; }
static inline f32 capBelow(f32 x, f32 limit) { return x < limit ? limit : x; }
static inline f32 add(f32 a, f32 b) { return a + b; }
static inline f32 subtract(f32 a, f32 b) { return a - b; }

extern const ItemBehavior kumoBehavior = {
    true, true, OBJ_KUMO, 1, 1, false, USE_TYPE_USE, ItemPlayer::useKumo,
};

const ItemObjParam ItemObjKumo::sParam = {
    ItemObjKumo::create,
    1, 1, -1, -1,
    false, true, false,
    &ItemObj::updateKumo,
    ItemObj::packThrow, 0, true,
    17000.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.04f, 0.04f, 0.01f,
    false, false, false, false,
    1, 0, 0, 0,
    1.3f, false,
};

void ItemPlayer::useKumo(ItemPlayer* player) {
  player->mInventory.useItem(1);
  ItemManager::spInstance->useKumo(player->mPlayerIdx);
}

void ItemObjKumo::onSpawn() {
  ItemObj::onSpawn();
  reset();
}

void ItemObjKumo::reset() {
  mOwner = ItemManager::spInstance->getPlayer(mPlayerIdx);
  mOwner->kartMove()->activateTc();
  mPassCount = 0;
  mLastOwnerIdx = 12;
  mNextOwner = nullptr;
  mNextOwnerTimer = 0;
  mPos = mOwner->getPos();
  mPos.y += 600.0f;
  mHeightAbove = 0.0f;
  mAxes.reset();
  calcAxes(1.0f);
  mPassDelay = 5;
  mAge = 0;
  mRemoteTimer = 0;
  mFollowPos = mPos;
  mFollowRate = 1.0f;
  mMinFollowRate = 0.0f;
  mBounce = 0.0f;
  mBounceSpeed = 0.0f;
  mFlash = 0.0f;
  mIsFlashing = false;
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  startLook(60);
  mFlags7c |= 0x10;
  startSound(0x120, 0.0f);
}

void ItemObjKumo::calcModel() {
  EGG::Matrix34f mtx;
  mAxes.toMtx(mtx, getModelPos());
  mModel->setScale(mScale);
  mModel->setMtx(mtx);
  EGG::Vector3f pos = getModelPos();
  pos.y += 280.0f - mHeightAbove;
  mtx.makeT(pos);
  setModelMtx(mtx);
  f32 flash = mFlash;
  mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setFrameAndUpdateRate(flash);
}

static ItemModelAnim sAnims[] = {
    {"kumo", ANM_TYPE_CHR},
    {"kumo", ANM_TYPE_CLR},
    {nullptr, 0},
};

void ItemObjKumo::loadModel() {
  ItemObj::loadModel("kumo", "kumo_s", 1, sAnims, 0, 0);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

static inline bool isBattleMode() {
  RaceConfig* config = RaceConfig::spInstance;
  return config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_BATTLE ||
         config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_PUBLIC_BATTLE ||
         config->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_PRIVATE_BATTLE;
}

static inline void notifyBattleHit(System::RaceManager* manager, u8 attackerIdx, u8 victimIdx) {
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == Settings::GAMEMODE_BATTLE) {
    if ((s32)RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      ((System::RaceModeBattle*)manager->raceMode)->onHit(attackerIdx, victimIdx);
    } else if ((s32)RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
      ((System::RaceModeBattle*)manager->raceMode)->onHit(attackerIdx, victimIdx);
    }
  } else if (!(RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode !=
                   Settings::GAMEMODE_PUBLIC_BATTLE &&
               RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode !=
                   Settings::GAMEMODE_PRIVATE_BATTLE)) {
    if ((s32)RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      ((System::RaceModeBattle*)manager->raceMode)->onHit(attackerIdx, victimIdx);
    } else if ((s32)RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
      ((System::RaceModeBattle*)manager->raceMode)->onHit(attackerIdx, victimIdx);
    }
  }
}

// Counts the hit for both players. In coin runners a hit nobody caused counts for the victim.
static inline void countHit(u8 victimIdx, u8 attackerIdx) {
  if (isBattleMode() && (s32)RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
    s32 idx = victimIdx;
    if (attackerIdx < Kart::KartObjectManager::spInstance->getCount()) {
      idx = attackerIdx;
    }
    notifyBattleHit(System::RaceManager::spInstance, idx, victimIdx);
  }
  if (attackerIdx != 12) {
    DriverManager::spInstance->getDriver(attackerIdx)->incItemHitCount();
    KartObjectProxy_incrementItemsCollisionCount(DriverManager::spInstance->getDriver(victimIdx));
  }
}

void ItemObjKumo::strike(bool isHarmless, bool isSilent) {
  mOwner->kartMove()->deactivateTc();
  if (!isHarmless) {
    mOwner->applyShock();
    countHit(getOwnerIdx(), getLastOwnerIdx());
  }
  if (!isSilent) {
    startSound(0x124, 0.0f);
  }
}

// The player is out of the race for a moment or cannot be hit.
static inline bool isOut(ItemPlayer* player) {
  return KartObjectProxy_isRespawning(player) || player->mUseTimer > 0 ||
      (player->kartState()->field(1) & 0x80000010) || (player->kartState()->field(2) & 0x8008000);
}

static inline bool hasLostBattle(ItemPlayer* player) {
  return RaceGlobals::isBattle &&
      System::RaceManager::spInstance->players[player->getPlayerIdx()]->hasFinished();
}

static inline bool cannotHaveKumo(ItemPlayer* player) {
  return isOut(player) || hasLostBattle(player);
}

static inline bool isRemotePlayer(u8 playerIdx) {
  return RaceConfig::spInstance->mRaceScenario.playerAt(playerIdx).mPlayerType ==
         RaceConfig::Player::TYPE_REAL_ONLINE;
}

static inline bool isSplitScreen() {
  bool ret = false;
  if (lbl_1_data_2020 > 1 &&
      RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == 0) {
    ret = true;
  }
  return ret;
}

// out = a + b * scale
static inline void setSum(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b,
                          f32 scale) {
  out.x = a.x + b.x * scale;
  out.y = a.y + b.y * scale;
  out.z = a.z + b.z * scale;
}
// Moves from a towards b, with a rate of its own for the height.
static inline void follow(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b,
                          f32 rate, f32 rateY) {
  out.x = lerp(a.x, b.x, rate);
  out.y = lerp(a.y, b.y, rateY);
  out.z = lerp(a.z, b.z, rate);
}
void ItemObjKumo::update() {
  u8 playerIdx;
  ItemPlayer* player;
  if (mNextOwner) {
    player = mNextOwner;
  } else {
    player = mOwner;
  }
  playerIdx = player->mPlayerIdx;
  mFollowRate += 0.005f;
  if (player->kartState()->field(1) & 0x10) {
    mMinFollowRate = 0.5f;
  } else if ((f32)mAge > 520.0f) {
    f32 rate = mMinFollowRate + 0.005f;
    mMinFollowRate = capAbove(rate, 0.4f);
  } else {
    f32 rate = mMinFollowRate - 0.005f;
    mMinFollowRate = capBelow(rate, 0.0f);
  }
  mBounceSpeed *= 0.93f;
  mBounceSpeed -= 0.02f * mBounce;
  mBounce += mBounceSpeed;
  mHeightAbove = isSplitScreen() ? 295.0f : 365.0f;

  EGG::Vector3f pos = player->getPos();
  pos.y += mHeightAbove - player->kartMove()->hopPosY();
  VEC3Add(&pos, &pos, &player->mPosDelta);
  f32 rateY = capBelow(capAbove(0.3f, mFollowRate), mMinFollowRate);
  f32 rate = capBelow(capAbove(0.4f, mFollowRate), mMinFollowRate);
  follow(mFollowPos, mFollowPos, pos, rate, rateY);
  mPos.y = mFollowPos.y + mBounce;
  mPos.x = mFollowPos.x;
  mPos.z = mFollowPos.z;

  if (mFlags78 & 0x40) {
    Items_updateKaminariGumoVanEffect(Effects::Mgr::sInstance->mItems, mEffectIdx, getModelPos(), playerIdx);
    updateBreak();
    return;
  }
  calcAxes(0.3f);
  if (mTimer == 60) {
    endRoulette();
  }
  if (mTimer > 30 && !mNextOwner && cannotHaveKumo(player)) {
    if (!isRemotePlayer(playerIdx)) {
      startSound(0x122, 0.0f);
      breakSelf(true);
      mOwner->kartMove()->deactivateTc();
      return;
    }
    if (++mRemoteTimer > 300) {
      mOwner->kartMove()->deactivateTc();
    }
  }
  if (!mNextOwner) {
    mAge++;
    if (mAge == TIME_STRIKE) {
      if (isOnline()) {
        if (isRemotePlayer(playerIdx)) {
          if (++mRemoteTimer > 600) {
            mOwner->kartMove()->deactivateTc();
          } else {
            mAge--;
          }
        } else {
          strike(false, false);
          ItemNet::sendKumo(OBJ_KUMO, 12, playerIdx, getEventIdx(), mPassCount, NET_STATE_STRIKE);
        }
      } else {
        strike(false, false);
      }
    }
  }
  mPassDelay--;

  if (mAge < TIME_STRIKE) {
    // The cloud flashes a few times per second, more often every minute.
    s32 levels[10] = {0, 1, 1, 1, 2, 2, 2, 3, 3, 4};
    s32 counts[5] = {6, 6, 5, 5, 5};
    s32 periods[5] = {15, 15, 14, 13, 13};
    f32 steps[5] = {2.5f, 2.5f, 3.0f, 3.5f, 3.5f};
    s32 fades[5] = {2, 2, 3, 3, 2};
    s32 age = mAge;
    s32 second = age / 60;
    s32 level = levels[second > 9 ? 9 : second];
    level = level > 4 ? 4 : level;
    s32 period = periods[level];
    s32 count = counts[level];
    bool isLast = level == 4;
    s32 frame = age % 60;
    bool isFlashing = false;
    for (int i = 0; i < level; i++) {
      for (int j = 0; j < count; j++) {
        if (frame == j + i * period || (isLast && j == frame % period)) {
          addFlash(steps[level]);
          isFlashing = true;
          break;
        }
      }
    }
    if (!isFlashing) {
      subFlash(fades[level]);
    }
    if (!mIsFlashing && isFlashing) {
      startSound(0x123, mAge);
    }
    mIsFlashing = isFlashing;
    if (mFlash > 0.0f) {
      Items_createKaminariGumoPreEffect(Effects::Mgr::sInstance->mItems, mEffectIdx, mPos, mScale);
    } else {
      Items_killKaminariGumoPreEffect(Effects::Mgr::sInstance->mItems, mEffectIdx);
    }
  } else {
    subFlash(0.4f);
    Items_killKaminariGumoPreEffect(Effects::Mgr::sInstance->mItems, mEffectIdx);
  }

  // The driver looks for the cloud, which swings around the head.
  Kart::KartModel* model = player->kartModel();
  EGG::Vector3f side;
  player->getBodyForward(side);
  side.y = 0.0f;
  normalize(side);
  EGG::Vector3f front;
  player->getBodyFront(front);
  front.y = 0.0f;
  normalize(front);
  const EGG::Vector3f* headPos = model->mHeadPos;
  u16 angle = mAge * remap(mAge, 0.0f, 600.0f, 700.0f, 950.0f);
  f32 cos, sin;
  nw4r::math::SinCosIdx(&sin, &cos, angle);
  f32 radius = remap(mAge, 0.0f, 600.0f, 50.0f, 75.0f);
  f32 limit = 0.0f;
  if (cos > limit) {
    mLookSide = 1.0f;
  }
  if (cos < -limit) {
    mLookSide = -1.0f;
  }
  f32 frontDist = radius * sin;
  f32 sideDist = radius * mLookSide;
  setSum(mLookPos, headPos ? *headPos : mPos, side, sideDist);
  addScaled(mLookPos, front, 100.0f + nw4r::math::FAbs(frontDist));
  mLookPos += player->mPosDelta;
  mLookPos.y += 300.0f;
  if (mAge < TIME_STRIKE) {
    fn_1_27D8B8(DriverManager::spInstance, mLookPos, mLookPos, 90, 90, 30, playerIdx, 900.0f);
    if (!mHasLooked) {
      s32 frames = TIME_STRIKE - mAge;
      DriverManager::spInstance->lookAt(mLookPos, playerIdx,
                                        mLookFrames < frames ? mLookFrames : frames, 15);
      if (model->isLookingAt()) {
        mHasLooked = true;
      }
    }
  }
  if (mAge == 480) {
    startLook(120);
  } else if (mAge == 240) {
    startLook(80);
  }
  if (mAge > TIME_REMOVE) {
    startSound(0x122, 0.0f);
    breakSelf(false);
  }
  if (mNextOwner && --mNextOwnerTimer < 0) {
    const EGG::Vector3f* ownerPos;
    ItemPlayer* owner = mOwner;
    ownerPos = &owner->getPos();
    bump(mNextOwner->getPos(), *ownerPos, owner);
    takeBack();
  }
}

// Shortens v to the given length.
static inline void limitLength(EGG::Vector3f& v, f32 length) {
  f32 squared = VEC3LenSq(&v);
  if (!(squared <= length * length)) {
    VEC3Scale(&v, &v, length * FrSqrt(squared));
  }
}

void ItemObjKumo::bump(const EGG::Vector3f& pos, const EGG::Vector3f& playerPos,
                       ItemPlayer* player) {
  EGG::Vector3f delta;
  VEC3Sub(&delta, &pos, &playerPos);
  limitLength(delta, KartObjectProxy_getTriggersCollisionRadius(player));
  VEC3Add(&delta, &delta, &playerPos);
  fn_1_196238(Effects::Mgr::sInstance->mPlayers[player->mPlayerIdx], delta);
  fn_1_80068(player, 0, 1, 1.0f);
  fn_1_2C35B8(player->kartModel(), delta, 1, 0);
}

void ItemObjKumo::takeBack() {
  mPassDelay = 45;
  mNextOwner->kartMove()->deactivateTc();
  mNextOwner = nullptr;
  mOwner->kartMove()->activateTc();
  resetFollow();
}

void ItemObjKumo::onRemove() {
  endRoulette();
  ItemObj::onRemove();
}

void ItemObjKumo::endRoulette() {
  ItemPlayer* player = ItemManager::spInstance->getPlayer(mPlayerIdx);
  if (!player->mIsRemote && player->mRoulette.mActiveItem != ITEM_NONE &&
      (s32)player->mRoulette.mActiveItem == ITEM_THUNDER_CLOUD) {
    player->mRoulette.endItem(ITEM_THUNDER_CLOUD);
  }
}

static inline void negate(EGG::Vector3f& out, const EGG::Vector3f& v) {
  VEC3Scale(&out, &v, -1.0f);
}
void ItemObjKumo::calcAxes(f32 t) {
  ItemPlayer* player = getPlayer();
  EGG::Vector3f front;
  negate(front, player->kartMove()->dir());
  if (player->hasCamera()) {
    s32 screenIdx = KartObjectProxy_getScreenIdx(player);
    screenIdx = screenIdx < 0 ? 0 : screenIdx;
    const EGG::Matrix34f& mtx =
        CameraManager::spInstance->mSortedCameras[screenIdx]->getViewMatrix();
    EGG::Vector3f back(mtx.mtx[2][0], mtx.mtx[2][1], mtx.mtx[2][2]);
    if (CameraManager::spInstance->mSortedCameras[screenIdx]->isLookingBack()) {
      negate(front, back);
    } else {
      front = back;
    }
  }
  VEC3Lerp(&mAxes.mFront, &mAxes.mFront, &front, t);
  mAxes.fixUpFront();
}

static inline bool areTeammates(u8 playerIdx, u8 otherIdx) {
  const System::RaceConfig* config = RaceConfig::spInstance;
  System::BattleTeam team = config->mRaceScenario.mPlayers[playerIdx].mTeam;
  if (team == System::BATTLE_TEAM_NONE) {
    return false;
  }
  System::BattleTeam other = config->mRaceScenario.mPlayers[otherIdx].mTeam;
  if (other == System::BATTLE_TEAM_NONE) {
    return false;
  }
  return team == other;
}

inline void ItemObjKumo::attachFrom(u8 ownerIdx, u8 playerIdx) {
  if (mPassDelay <= 0 && !areTeammates(ownerIdx, playerIdx)) {
    if (mNextOwner) {
      if (playerIdx == mNextOwner->mPlayerIdx) {
        takeBack();
      }
    } else if (canPass() && !cannotHaveKumo(ItemManager::spInstance->getPlayer(playerIdx))) {
      if (isOnline()) {
        if (isRemotePlayer(playerIdx)) {
          if (!isRemotePlayer(ownerIdx)) {
            mPassDelay = 45;
            mOwner->kartMove()->deactivateTc();
            mNextOwner = ItemManager::spInstance->getPlayer(playerIdx);
            mNextOwner->kartMove()->activateTc();
            mNextOwnerTimer = 30;
            resetFollow();
            ItemNet::sendKumo(OBJ_KUMO, ownerIdx, playerIdx, getEventIdx(), mPassCount,
                              NET_STATE_ATTACH);
          }
          return;
        }
        if (isRemotePlayer(ownerIdx)) {
          if (!isRemotePlayer(playerIdx)) {
            mPassDelay = 60;
            ItemNet::sendKumo(OBJ_KUMO, ownerIdx, playerIdx, getEventIdx(), mPassCount,
                              NET_STATE_PASS);
          }
          return;
        }
      }
      // The same as pass()
      ItemPlayer* owner;
      const EGG::Vector3f* ownerPos;
      u8 oldOwnerIdx;
      owner = mOwner;
      oldOwnerIdx = owner->mPlayerIdx;
      if (!mNextOwner) {
        ownerPos = &owner->getPos();
        bump(Kart::KartObjectManager::spInstance->getObject(playerIdx)->getPos(), *ownerPos, owner);
      }
      if (mPassCount != 255) {
        if (isOnline()) {
          ItemNet::sendKumo(OBJ_KUMO, oldOwnerIdx, playerIdx, getEventIdx(), mPassCount,
                            NET_STATE_LOSE);
        }
        setOwner(playerIdx);
      }
    }
  }
}

void ItemObjKumo::attach(u8 playerIdx) {
  attachFrom(mOwner->mPlayerIdx, playerIdx);
}

void ItemObjKumo::pass(u8 playerIdx) {
  u8 ownerIdx;
  const EGG::Vector3f* ownerPos;
  ItemPlayer* owner = mOwner;
  ownerIdx = owner->mPlayerIdx;
  if (!mNextOwner) {
    ownerPos = &owner->getPos();
    bump(Kart::KartObjectManager::spInstance->getObject(playerIdx)->getPos(), *ownerPos, owner);
  }
  if (mPassCount != 255) {
    if (isOnline()) {
      ItemNet::sendKumo(OBJ_KUMO, ownerIdx, playerIdx, getEventIdx(), mPassCount, NET_STATE_LOSE);
    }
    setOwner(playerIdx);
  }
}

void ItemObjKumo::setOwner(u8 playerIdx) {
  ItemPlayer* player = getPlayer();
  mPassCount++;
  player->kartMove()->deactivateTc();
  mLastOwnerIdx = mOwner->mPlayerIdx;
  mOwner = ItemManager::spInstance->getPlayer(playerIdx);
  mOwner->kartMove()->activateTc();
  if (mNextOwner) {
    mNextOwner = nullptr;
  }
  startSound(0x121, 0.0f);
  mPassDelay = 45;
  mAge = mAge > 480 ? 480 : mAge;
  resetFollow();
  startLook(80);
}

u8 ItemObjKumo::getOwnerIdx() const { return mOwner->mPlayerIdx; }

u8 ItemObjKumo::getLastOwnerIdx() const { return mLastOwnerIdx; }

void ItemObjKumo::startLook(s32 frames) {
  mHasLooked = false;
  mLookFrames = frames;
  mLookSide = 0.0f;
}

s32 ItemObjKumo::onBreak() {
  u8 playerIdx = getPlayer()->mPlayerIdx;
  if (!mClipInfo->isClipped()) {
    Items_createKaminariGumoVanEffect(Effects::Mgr::sInstance->mItems, mEffectIdx, playerIdx);
    Items_updateKaminariGumoVanEffect(Effects::Mgr::sInstance->mItems, mEffectIdx, getModelPos(), playerIdx);
  }
  Items_killKaminariGumoPreEffect(Effects::Mgr::sInstance->mItems, mEffectIdx);
  return ItemObj::onBreak();
}

inline void ItemObjKumo::bumpOwner(const EGG::Vector3f& pos, const EGG::Vector3f& ownerPos,
                                   ItemPlayer* owner) {
  bump(pos, ownerPos, owner);
}

// Both branches do the same as pass().
void ItemObjKumo::onPassEvent(u8 count, u8 from, u8 to) {
  if (!isRemotePlayer(from) && mPassCount <= count && canPass()) {
    if (mNextOwner) {
      if (to == mNextOwner->mPlayerIdx) {
        u8 ownerIdx;
        const EGG::Vector3f* ownerPos;
        ItemPlayer* owner;
        owner = mOwner;
        ownerIdx = owner->mPlayerIdx;
        if (!mNextOwner) {
          ownerPos = &owner->getPos();
          bumpOwner(Kart::KartObjectManager::spInstance->getObject(to)->getPos(), *ownerPos,
                    owner);
        }
        if (mPassCount != 255) {
          if (isOnline()) {
            ItemNet::sendKumo(OBJ_KUMO, ownerIdx, to, getEventIdx(), mPassCount, NET_STATE_LOSE);
          }
          setOwner(to);
        }
      }
    } else {
      ItemPlayer* owner;
      u8 ownerIdx;
      const EGG::Vector3f* ownerPos;
      owner = mOwner;
      ownerIdx = owner->mPlayerIdx;
      if (!mNextOwner) {
        ownerPos = &owner->getPos();
        bumpOwner(Kart::KartObjectManager::spInstance->getObject(to)->getPos(), *ownerPos, owner);
      }
      if (mPassCount != 255) {
        if (isOnline()) {
          ItemNet::sendKumo(OBJ_KUMO, ownerIdx, to, getEventIdx(), mPassCount, NET_STATE_LOSE);
        }
        setOwner(to);
      }
    }
  }
}

void ItemObjKumo::onAttachEvent(u8 count, u8 from, u8 to) {
  if (mPassCount > count) {
    return;
  }
  if (mPassCount < count) {
    onLoseEvent(count, from, to, true);
  } else if (from != mOwner->mPlayerIdx) {
    return;
  }
  mRemoteTimer = 0;
  if (isRemotePlayer(to)) {
    return;
  }
  const EGG::Vector3f& toPos = Kart::KartObjectManager::spInstance->getObject(to)->getPos();
  const EGG::Vector3f& ownerPos = mOwner->getPos();
  bool isNear = PSVECSquareDistance((const Vec*)&ownerPos, (const Vec*)&toPos) < 2250000.0f;
  if (isNear) {
    ItemPlayer* player = &ItemManager::spInstance->mPlayers[to];
    bump(ownerPos, toPos, player);
    mPassDelay = 60;
    ItemNet::sendKumo(OBJ_KUMO, from, to, getEventIdx(), mPassCount, NET_STATE_PASS);
  }
}

void ItemObjKumo::onLoseEvent(u8 count, u8 from, u8 to, bool arg) {
  if (mPassCount > count) {
    return;
  }
  if (mPassCount < count) {
    mPassCount = count;
    if (arg) {
      mPassCount = count - 1;
    }
    if (mNextOwner) {
      takeBack();
    }
  }
  setOwner(to);
}

void ItemObjKumo::onStrikeEvent(u8 count, u8 to) {
  if (mPassCount < count) {
    onLoseEvent(count, 12, to, true);
  }
  strike(true, false);
  mAge = TIME_STRIKE;
}

void ItemObjKumo::resetFollow() {
  mFollowRate = 0.0f;
  mMinFollowRate = 0.0f;
  mBounceSpeed = 10.0f;
}

void ItemObjKumo::addFlash(f32 frames) {
  mFlash = capAbove(add(mFlash, frames), 15.0f);
}

void ItemObjKumo::subFlash(f32 frames) {
  mFlash = capBelow(subtract(mFlash, frames), 0.0f);
}

bool ItemObjKumo::canPass() const { return mAge < TIME_LAST_PASS; }

} // namespace Item
