#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemObjKouraTogezo.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "field/CourseModel.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemObjBomb.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemQuat.hpp"
#include "item/ItemRandom.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

namespace Item {

// The constants of this file start with 0 and 1, left over from a header function that the linker
// dropped. This copy does the same: it is weak, so the linker keeps the one in ItemObj.cpp.
__declspec(weak) void ItemObj::setLastPos(const EGG::Vector3f& pos) {
  mLastPos = pos;
  mUp.x = 0.0f;
  mUp.y = 1.0f;
  mUp.z = 0.0f;
  mFlags78 |= FLAG78_THROWN;
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
}

} // namespace Item

// Adds the constants that come next.
#include "field/VectorUtil.hpp"

namespace Audio {
class ItemWarningMgr;
}

// TODO: move this to its own header once the file it lives in is decompiled.
class BalloonManager {
public:
  u32 getCount(u8 playerIdx) const { return mPlayers[playerIdx].mCount; }

private:
  struct Player {
    u8 mCount;
    u8 _01[0x18 - 0x01];
  };

  u8 _000[0x3c4];
  Player mPlayers[12];
};

// TODO: rename these once the files they live in name them.
extern "C" {
extern BalloonManager* lbl_1_bss_7068;
extern Audio::ItemWarningMgr* lbl_1_bss_4C40;
void* AudioItemWarningMgr_getItemWarning(Audio::ItemWarningMgr* mgr, u8 localPlayerIdx);
void AudioItemWarningMgr_playTargetedWarning(void* warning, f32 dist);
void fn_1_27799C(ClipInfo* clipInfo);
// Turns the drivers near pos towards it
bool fn_1_27D634(DriverManager* self, const EGG::Vector3f& pos, s32 idx, s32 duration, s32 minIdle);
void fn_1_2852A8(Item::ItemPlayerObj* obj);
// Goes from 0 to 1 the further x is above 0. scale says how slowly.
f32 fn_1_2CF400(f32 scale, f32 x);
// Shows on the map of each local player that a shell is coming.
void RaceHUD_onItemObjTargeting(Item::ItemObj* obj);
// Shakes the cameras that see something.
void startShake__13CameraManagerFP8ClipInfolll(CameraManager* manager, const ClipInfo* clipInfo, s32 arg0, s32 arg1, s32 arg2);
}

namespace Item {

extern const ItemBehavior kouraTogezoBehavior = {
    true, true, OBJ_KOURA_TOGEZO, 1, 2, false, USE_TYPE_THROW, ItemPlayer::useKouraTogezo,
};

const ItemObjParam ItemObjKouraTogezo::sParam = {
    ItemObjKouraTogezo::create,
    1, 1, -1, -1,
    false, true, false,
    &ItemObj::updateKouraTogezo,
    ItemObjKouraTogezo::pack, 0, true,
    36000.0f, 2.0f, 25.0f, 50.0f, 29.0f, 1.0f, 1.0f, 0.014f, 0.014f, 0.002f,
    false, true, true, true,
    1, 0, 0, 0,
    0.9f, false,
};

static f32 sMaxScaleFactor;
static f32 sScaleFactorStep;
static f32 sBlastDistance; // squared

ItemObj** ItemObjKouraTogezo::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKouraTogezo;
  }
  return objs;
}

ItemObjKouraTogezo::ItemObjKouraTogezo() {
  initConstants();
  initStates(this, sStates, STATE_COUNT);
}

void ItemObjKouraTogezo::onFindTarget() { mNextState = STATE_CHASE; }

void ItemObjKouraTogezo::initConstants() {
  sMaxScaleFactor = 1.2f * 30.0f;
  sScaleFactorStep = 1.2f * 2.6f;
  f32 radius = sMaxScaleFactor * getBigRadius(OBJ_KOURA_TOGEZO);
  sBlastDistance = radius * radius;
}

void ItemObjKouraTogezo::hide() {
  ItemObj::hide();
  mExplosionModel->setVisible(false);
}

void ItemObjKouraTogezo::onSpawn() {
  ItemObjTarget::onSpawn();
  resetState();
  mLeader = findLeader();
  mHasPassedThrower = false;
  mPassedPlayers = 0;
  mIsHarmless = false;
  mIsEscaping = false;
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  Effects::Mgr::sInstance->mItems->killKouraTogezo(mEffectIdx);
}

ItemModelAnim sKouraTogezoAnims[] = {
    {"fly", ANM_TYPE_CHR},
    {"wait", ANM_TYPE_CHR},
    {nullptr, ANM_TYPE_CHR},
};

ItemState<ItemObjKouraTogezo> ItemObjKouraTogezo::sStates[STATE_COUNT] = {
    {STATE_HELD, nullptr, &ItemObjKouraTogezo::updateHeld},
    {STATE_ROUTE, nullptr, &ItemObjKouraTogezo::updateRouteState},
    {STATE_CHASE, &ItemObjKouraTogezo::enterChase, &ItemObjKouraTogezo::updateChase},
    {STATE_CIRCLE, &ItemObjKouraTogezo::enterCircle, &ItemObjKouraTogezo::updateCircle},
    {STATE_HOVER, &ItemObjKouraTogezo::enterHover, &ItemObjKouraTogezo::updateHover},
    {STATE_DIVE, &ItemObjKouraTogezo::enterDive, &ItemObjKouraTogezo::updateDive},
    {STATE_EXPLODING, &ItemObjKouraTogezo::enterExplode, &ItemObjKouraTogezo::updateExplode},
};

void ItemObjKouraTogezo::loadModel() {
  ItemObj::loadModel("togezo_koura", "koura_s", sKouraTogezoAnims, 0, 0);
  mExplosionModel = new ModelDirector(11, mClipInfo, 0);
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "bombCore.brres");
  mExplosionModel->load("bombCore", file, nullptr);
  mExplosionModel->linkAnimation(0, file, "bombCore", ANM_TYPE_CHR, false, nullptr, 9);
  mExplosionModel->linkAnimation(1, file, "bombCore", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mExplosionModel->linkAnimation(2, file, "bombCoreBlue", ANM_TYPE_CLR, false, nullptr, 9);
  mExplosionModel->linkAnimation(3, file, "bombCoreRed1", ANM_TYPE_CLR, false, nullptr, 9);
  mExplosionModel->linkAnimation(4, file, "bombCoreBlue1", ANM_TYPE_CLR, false, nullptr, 9);
}

static inline bool raise(u16& best, u16 value) {
  if (value > best) {
    best = value;
    return true;
  }
  return false;
}

static inline bool lower(u32& best, u32 value) {
  if (value < best) {
    best = value;
    return true;
  }
  return false;
}

static inline u8 getPlayerAt(u8 position) {
  return System::RaceManager::spInstance->player_id_in_each_position[position - 1];
}

u8 ItemObjKouraTogezo::findLeader() {
  u8 leader = getThrowerIdx();
  if (RaceGlobals::isBattle) {
    // The player with the most points, or the fewest balloons
    const System::RaceConfig* config = System::RaceConfig::spInstance;
    s32 team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[getThrowerIdx()].mTeam;
    u16 maxScore = 0;
    u32 minBalloons = 1000;
    System::RaceConfig::Settings::BattleType type =
        (System::RaceConfig::Settings::BattleType)(*(const System::RaceConfig* const*)&
                                                    System::RaceConfig::spInstance)
            ->mRaceScenario.mSettings.mBattleType;
    BalloonManager* balloons =
        type == System::RaceConfig::Settings::BATTLE_BALLOON ? lbl_1_bss_7068 : nullptr;
    for (u8 i = 0, playerCount = RaceGlobals::playerCount; i < playerCount; i++) {
      if (team != config->mRaceScenario.mPlayers[i].mTeam) {
        u16 score = System::RaceManager::spInstance->players[i]->battleScore;
        if (raise(maxScore, score)) {
          leader = i;
          minBalloons = 1000;
        } else if (score == maxScore) {
          u32 count = balloons ? balloons->getCount(i) : getRandom()->nextU32(1000);
          if (lower(minBalloons, count)) {
            leader = i;
          }
        }
      }
    }
  } else if (RaceGlobals::isTeamMode) {
    const System::RaceConfig* config = System::RaceConfig::spInstance;
    s32 team = config->mRaceScenario.mPlayers[getThrowerIdx()].mTeam;
    const System::RaceManager* race = System::RaceManager::spInstance;
    u8 bestPosition = race->players[leader]->position;
    for (u8 position = 1, playerCount = RaceGlobals::playerCount; position <= playerCount;
         position++) {
      u8 idx = getPlayerAt(position);
      if (!race->players[idx]->hasFinished() || mHasPassedThrower) {
        if (team != config->mRaceScenario.mPlayers[idx].mTeam) {
          return idx;
        }
        if (position < bestPosition) {
          leader = idx;
          bestPosition = position;
        }
      }
    }
  } else {
    u8 playerCount = RaceGlobals::playerCount;
    const System::RaceManager* race = System::RaceManager::spInstance;
    for (u8 position = 1; position <= playerCount; position++) {
      u8 idx = race->player_id_in_each_position[position - 1];
      if (!race->players[idx]->hasFinished() || mHasPassedThrower) {
        if (idx != getThrowerIdx() || position == 1) {
          return idx;
        }
      }
    }
  }
  return leader;
}

static inline void subtract(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  VEC3Sub(&out, &a, &b);
}

void ItemObjKouraTogezo::reset() {
  mReflects = false;
  mSpawnPos = mPos;
  if (hasEntity()) {
    removeBoxCol();
    mFlags7c |= 0x800000;
  }
  mFlags78 |= 0x100;
  resetTarget();
  mFlags78 &= ~FLAG78_USES_QUAT;
  mFlags78 |= 0x4000;
  mFlags78 |= FLAG78_4000000;
  mLeader = findLeader();
  mLean.set(0.0f, 0.0f, 0.0f);
  mFlightHeight = 200.0f;
  mSwing = 50.0f;
  mSwingAngle = 0;
  mFlightSpeed = 260.0f;
  subtract(mLastDir, mSpeed, mLean);
  mMove = mSpeed;
  useSpawnPos();
}

void ItemObjKouraTogezo::startChase(u8 playerIdx) {
  if (!mTarget) {
    lock(playerIdx);
    mNextState = STATE_CHASE;
  }
}

void ItemObjKouraTogezo::setTarget(u8 playerIdx) {
  if (!mTarget) {
    lock(playerIdx);
    mNextState = STATE_CHASE;
  }
}

// Returns true, the shell always goes forward.
bool ItemObjKouraTogezo::initThrow(ItemPlayerObj* holder) {
  _2a9 = holder->mPlayer->mPoint.mIdx != ItemPoint::NO_POINT;
  if (_2a9) {
    f32 speed = 60.0f;
    u8 leader = mLeader;
    startRoute(holder, 20, true, true, false, leader, true, speed);
    mState = STATE_ROUTE;
    mNextState = STATE_NONE;
    mStateFrames = 0;
  }
  reset();
  mAxes = holder->mKartAxes;
  if (isOnline()) {
    mNextState = STATE_HELD;
    return true;
  }
  if (!_2a9) {
    startSlide(holder, 0, true, true, 85.0f);
    mFlags78 &= ~FLAG78_USES_QUAT;
    mLeader = findLeader();
    lock(mLeader);
    mNextState = STATE_CHASE;
  }
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  return true;
}

static inline const AnmHolder* getChrAnm(const ModelDirector* model) {
  return model->getAnmDirector()->getActive(ANM_TYPE_CHR);
}

inline void ItemObjKouraTogezo::updateTrail(const EGG::Matrix34f& mtx, bool isNear, s32 targetIdx) const {
  const EGG::Vector3f& speed = mSpeed;
  s32 age = mTimer;
  bool isHidden = (mFlags74 & 0x100) != 0;
  Effects::Mgr::sInstance->mItems->updateKouraTogezo(mEffectIdx, getModelPos(), speed, age,
                                                     !isHidden, mtx, isNear, targetIdx,
                                                     mScaleFactor);
}

void ItemObjKouraTogezo::calcModel() {
  if (mState == STATE_EXPLODING) {
    if (getChrAnm(mExplosionModel)->isDone()) {
      mExplosionModel->setVisible(false);
      mClipInfo->hide();
    } else {
      EGG::Matrix34f mtx;
      mtx.makeT(mPos);
      mExplosionModel->setMtx(mtx);
    }
    return;
  }
  ItemObj::calcModel();
  if (isTrailVisible(true)) {
    EGG::Matrix34f mtx;
    mModel->getMtx(mtx);
    if (mState < STATE_CIRCLE) {
      updateTrail(mtx, false, -1);
    } else {
      updateTrail(mtx, true, mTarget->mPlayerIdx);
    }
  }
}

void ItemObjKouraTogezo::calcModelClipped() {
  ItemObj::calcModelClipped();
  if (isTrailVisible(false)) {
    ItemObj::calcModel();
    EGG::Matrix34f mtx;
    mModel->getMtx(mtx);
    if (mState < STATE_CIRCLE) {
      updateTrail(mtx, false, -1);
    } else {
      updateTrail(mtx, true, mTarget->mPlayerIdx);
    }
  }
}

static inline f32 limitMax(f32 limit, f32 x) { return x > limit ? limit : x; }
static inline f32 limitMin(f32 x, f32 limit) { return x < limit ? limit : x; }

static inline f32 getFlatDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  EGG::Vector3f delta(a.x - b.x, 0.0f, a.z - b.z);
  return PSVECMag((const Vec*)&delta);
}

static inline f32 increased(f32 x, f32 limit, f32 step) { return limitMax(limit, x + step); }
static inline void increase(f32& x, f32 limit, f32 step) { x = increased(x, limit, step); }

void ItemObjKouraTogezo::calcHeight(bool isFollowing) {
  if (isFollowing) {
    if (_2a9) {
      increase(mFlightHeight, 450.0f, 15.0f);
    } else {
      f32 scale = 500.0f;
      // First the distances, then the heights that follow from them
      f32 thrower = getFlatDistance(
          mPos, Kart::KartObjectManager::spInstance->getObject(mPlayerIdx)->getPos());
      f32 target = limitMin(getFlatDistance(mPos, mTarget->getPos()) - 800.0f, 0.0f);
      f32 range = 2000.0f;
      target = 450.0f + range * fn_1_2CF400(scale, target);
      thrower = range * fn_1_2CF400(scale, thrower);
      mFlightHeight = thrower < target ? thrower : target;
    }
    increase(mSwing, 150.0f, 1.0f);
  }
  mSwingAngle += 1500;
  mSpawnPos.y += 0.5f * mSpeed.y;
  f32 rise = mFlightHeight;
  rise += mSwing * nw4r::math::SinIdx(mSwingAngle);
  rise += mPos.y;
  rise -= mSpawnPos.y;
  f32 maxRate = clamp(remap(mTimer, 10.0f, 20.0f, 0.1f, 0.7f), 0.1f, 0.7f);
  f32 rate = clamp(remap(rise, 150.0f, 250.0f, 0.1f, maxRate), 0.1f, maxRate);
  mSpawnPos.y += rise * rate;
  mSpawnPos.x = mPos.x;
  mSpawnPos.z = mPos.z;
}

static const f32 sMinFlatLength = nw4r::math::CosDeg(75.0f);

static inline bool isShorter(const EGG::Vector3f& v, f32 length) {
  return VEC3LenSq(&v) < length * length;
}

static inline bool isNearFlat(const EGG::Vector3f& a, const EGG::Vector3f& b, f32 distance) {
  EGG::Vector3f delta(a.x - b.x, 0.0f, a.z - b.z);
  return isShorter(delta, distance);
}

static inline bool isShorterFlat(const EGG::Vector3f& v, f32 length) {
  return v.x * v.x + v.z * v.z < length * length;
}

static inline bool isSteep(const EGG::Vector3f& dir, const f32& minFlatLength) {
  return dir.x * dir.x + dir.z * dir.z < minFlatLength * minFlatLength;
}

void ItemObjKouraTogezo::calcAxes(const EGG::Vector3f& dir, bool leans) {
  EGG::Vector3f& side = mAxes.mSide;
  EGG::Vector3f& up = mAxes.mUp;
  EGG::Vector3f& front = mAxes.mFront;
  if (isShorter(dir, 1.0f) && mTimer < 10) {
    return;
  }
  EGG::Vector3f v;
  normalize(v, dir);
  if (isSteep(v, sMinFlatLength)) {
    return;
  }
  front = v;
  if (leans) {
    mLean.x += 0.08f * (dir.x - mLastDir.x - mLean.x);
    mLean.z += 0.08f * (dir.z - mLastDir.z - mLean.z);
  } else {
    mLean.x = 0.75f * mLean.x;
    mLean.z = 0.75f * mLean.z;
  }
  v.set(0.3f * mLean.x, 1.0f, 0.3f * mLean.z);
  PSVECCrossProduct((const Vec*)&v, (const Vec*)&front, (Vec*)&side);
  EGG::Vector3f oldSide = side;
  f32 length = normalizeLen(side, oldSide);
  if (length <= 0.0f) {
    side.set(front.z, 0.0f, -front.x);
  }
  PSVECCrossProduct((const Vec*)&front, (const Vec*)&side, (Vec*)&up);
  if (up.y < 0.0f) {
    // Turns side and up around front until side is level.
    f32 tan = side.y / up.y;
    f32 sin = 2.0f * tan / (1.0f + tan * tan);
    v = up;
    f32 cos = tan * sin - 1.0f;
    VEC3Scale(&up, &up, cos);
    addScaled(up, side, -sin);
    VEC3Scale(&side, &side, cos);
    addScaled(side, v, sin);
  }
  mLastDir = dir;
}

static inline void warnPlayer(u8 localPlayerIdx, f32 dist) {
  AudioItemWarningMgr_playTargetedWarning(AudioItemWarningMgr_getItemWarning(lbl_1_bss_4C40, localPlayerIdx), dist);
}

static inline f32 getDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return checkedSqrt(PSVECSquareDistance((const Vec*)&a, (const Vec*)&b));
}

void ItemObjKouraTogezo::update() {
  EGG::Vector3f lastPos = *mCurPos;
  updateState();
  VEC3Sub(&mMove, mCurPos, &lastPos);
  if (isShorterFlat(mMove, 0.1f)) {
    const EGG::Vector3f& dir = isShorterFlat(mAxes.mFront, 0.1f) ? mAxes.mUp : mAxes.mFront;
    VEC3Add(&mMove, &mMove, &dir);
  }
  u8 state = mState;
  u32 stateIdx = state;
  if (mTarget && mFollowsTarget && mState != STATE_EXPLODING) {
    s32 localPlayerIdx =
        System::RaceConfig::spInstance->getLocalPlayerCount(mTarget->getPlayerIdx());
    if ((s8)localPlayerIdx >= 0) {
      warnPlayer(localPlayerIdx, getDistance(mTargetPos, mPos));
    }
    if ((stateIdx >= STATE_CIRCLE && state < STATE_EXPLODING) ||
        (state == STATE_CHASE && mStateFrames > 40)) {
      EGG::Vector3f pos = *mCurPos;
      pos.y += 50.0f;
      if (state >= STATE_HOVER) {
        addScaled(pos, mSpeed, 1.0f);
      }
      fn_1_27D634(DriverManager::spInstance, pos, mLeader, 1, 0);
    }
  } else if (mState != STATE_EXPLODING) {
    u8 playerIdx = getCloseLeader();
    if (playerIdx != 12) {
      s32 localPlayerIdx = System::RaceConfig::spInstance->getLocalPlayerCount(playerIdx);
      if ((s8)localPlayerIdx >= 0) {
        warnPlayer(localPlayerIdx,
                   getDistance(Kart::KartObjectManager::spInstance->getObject(mLeader)->getPos(),
                               mPos));
      }
    }
  }
  RaceHUD_onItemObjTargeting(this);
}

void ItemObjKouraTogezo::updateHeld() {
  updateSlide(130.0f);
  holdSound(259, 0.0f);
}

void ItemObjKouraTogezo::updateRouteState() {
  u32 frames = mStateFrames;
  updateRoute(mFlightSpeed, 0.008f, mLeader, true);
  calcHeight(true);
  calcAxes(mMove, true);
  if (!mHasPassedThrower) {
    mLeader = findLeader();
    if (mLeader == getThrowerIdx()) {
      mHasPassedThrower = true;
    } else {
      mPassedPlayers |= 1 << mLeader;
    }
  }
  if (mHasPassedThrower) {
    mLeader = findLeader();
    mPassedPlayers |= 1 << mLeader;
  }
  if (tryLock(mLeader, false)) {
    onFindTarget();
  } else {
    for (u32 i = 0; i < 12; i++) {
      if (RaceGlobals::isUpdateFrame(i) && (mPassedPlayers & (1 << (u8)i)) && mLeader != (u8)i &&
          System::RaceManager::spInstance->players[(u8)i]->hasFinished()) {
        if (tryLock(i, false)) {
          onFindTarget();
        }
      }
    }
    if (frames > 1200) {
      startChase(mLeader);
    }
  }
  holdSound(259, 0.0f);
}

void ItemObjKouraTogezo::enterChase() {
  mFlightSpeed = PSVECMag((const Vec*)&mSpeed);
  mCircleRadius = 300.0f;
}

// Moves x by step towards target.
static inline f32 approach(f32 x, f32 target, f32 step) {
  if (target > x) {
    return limitMax(target, x + step);
  }
  return limitMin(x - step, target);
}

static inline void moveTo(f32& x, f32 target, f32 step) { x = approach(x, target, step); }

void ItemObjKouraTogezo::updateChase() {
  f32 rate = 0.5f;
  moveTo(mFlightSpeed, 130.0f, 8.0f);
  chase(rate, mFlightSpeed, mCircleRadius);
  if (isShorterFlat(mDelta, 800.0f)) {
    mNextState = STATE_CIRCLE;
  }
  calcHeight(true);
  calcAxes(mMove, true);
  holdSound(259, 0.0f);
}

void ItemObjKouraTogezo::enterCircle() {
  mFlightHeight = 450.0f;
  mSwing = 50.0f;
  mCircleSpeed = 1000;
  subtract(mLastDir, mDelta, mLean);
}

static inline bool isInCannon(const ItemPlayer* player) {
  return player->kartState()->on(Kart::KART_FLAG_IN_CANNON);
}

// The cannon of DK's Jungle Parkway is too slow to count.
static inline bool hasFastCannon() {
  return System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId !=
         System::N64_DKS_JUNGLE_PARKWAY;
}

void ItemObjKouraTogezo::updateCircle() {
  mFlightSpeed = approach(mFlightSpeed, 130.0f, 8.0f);
  mFlightHeight -= 7.5f;
  mCircleSpeed += 35;
  if ((u32)mCircleAngle < 0x8000) {
    mCircleRadius -= 4.0f;
  } else {
    mCircleRadius -= 8.0f;
  }
  if (isInCannon(mTarget) && hasFastCannon()) {
    circle(0.5f, 600.0f, mCircleRadius, mCircleSpeed);
  } else {
    circle(0.3f, mFlightSpeed, mCircleRadius, mCircleSpeed);
  }
  calcHeight(false);
  if ((u32)mCircleAngle < 0x10000 + 8000) {
    EGG::Vector3f dir(2.0f * mOffset.z, 128.0f * ((f32)(mCircleAngle - 0x10000) / 65536.0f),
                      -2.0f * mOffset.x);
    if (mStateFrames == 0) {
      VEC3Sub(&mLastDir, &dir, &mLean);
    }
    calcAxes(dir, true);
  } else {
    mNextState = STATE_HOVER;
  }
  holdSound(260, 0.0f);
}

void ItemObjKouraTogezo::enterHover() {
  leaveSpawnPos();
  mFlightHeight = 300.0f;
  mSwing = 0.2f;
  mSquashSpeed = getMaxScale(OBJ_KOURA_TOGEZO);
  mFlags78 |= FLAG78_FIXED_SCALE;
  mHoverDir = mLastDir;
  mFlightSpeed = -1.5f;
  mCircleRadius = 0.35f;
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.6f);
}

f32 ItemObjKouraTogezo::getMinHoverRate() {
  if (RaceGlobals::isBattle) {
    return 0.15f;
  }
  switch ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass) {
  default:
    return 0.2f;
  case 1:
    return 0.22f;
  case 2:
    return 0.25f;
  }
}

static inline f32 decreased(f32 x, f32 step, f32 limit) { return limitMin(x - step, limit); }

inline void ItemObjKouraTogezo::subHoverDir(EGG::Vector3f& v, f32 scale) {
  v.x -= mHoverDir.x * scale;
  v.y -= mHoverDir.y * scale;
  v.z -= mHoverDir.z * scale;
}

void ItemObjKouraTogezo::updateHover() {
  mFlightHeight += 3.0f;
  if (isInCannon(mTarget) && hasFastCannon()) {
    hover(0.5f, mFlightHeight);
  } else {
    hover(mSwing, mFlightHeight);
  }
  if (mIsEscaping) {
    mSwing = limitMin(mSwing - 0.05f, getMinHoverRate());
  } else if (mSwing < 0.7f) {
    mSwing += 0.005f;
  }
  u32 frames = mStateFrames;
  if (frames > 8) {
    if (mTarget->mUsedKinoko || (isInCannon(mTarget) && !hasFastCannon())) {
      mIsEscaping = true;
    }
  }
  if (frames > 24) {
    mNextState = STATE_DIVE;
  }
  mFlightSpeed -= -0.05f;
  mCircleRadius = decreased(mCircleRadius, 0.063f, 0.3f);
  EGG::Vector3f v(mTargetDir.x, mFlightSpeed, mTargetDir.z);
  subHoverDir(v, 0.1f);
  addScaled(mHoverDir, v, 10.0f * mCircleRadius);
  calcAxes(mHoverDir, false);
  holdSound(260, 0.0f);
}

void ItemObjKouraTogezo::grow() {
  bool isGrowing =
      expandScaleFactor(getMaxScale(OBJ_KOURA_TOGEZO), getThrownGrowth(OBJ_KOURA_TOGEZO));
  if (!calcStretch() && isGrowing) {
    fixScale();
  }
}

void ItemObjKouraTogezo::enterDive() {
  mFlightHeight = 400.0f;
  mSquashSpeed = getMaxScale(OBJ_KOURA_TOGEZO);
  mSquashSpeed += 0.5f;
  initBoxCol(false);
  mFlags7c |= 0x2000;
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
}

static inline bool checkGround(const EGG::Vector3f& pos, const EGG::Vector3f& lastPos, u32 mask,
                               ItemObjCol& col, f32 radius, s16 delay) {
  return Field::CourseModel::spInstance->checkSphereFullPush(pos, lastPos, mask, &col.mInfo,
                                                             &col.mKclFlags, radius, delay);
}

void ItemObjKouraTogezo::updateDive() {
  mFlightHeight -= 70.0f;
  if (isInCannon(mTarget) && hasFastCannon()) {
    hover(0.5f, mFlightHeight);
  } else {
    hover(mIsEscaping ? getMinHoverRate() : 0.7f, mFlightHeight);
  }
  f32 minHeight = isInCannon(mTarget) ? -900.0f : -100.0f;
  if (mFlightHeight < minHeight) {
    breakSelf(false);
  } else if (checkGround(mPos, mLastPos, COL_ITEM & ~0x400, mCol, mHeight, mDelay)) {
    VEC3Add(&mPos, &mPos, &mCol.mInfo.tangentOff);
    breakSelf(false);
  }
  grow();
  holdSound(260, 0.0f);
}

void ItemObjKouraTogezo::enterExplode() {
  mFlags78 |= FLAG78_FIXED_SCALE;
  mSquashSpeed = 0.0f;
  mScale.set(1.0f, 1.0f, 1.0f);
  Effects::Mgr::sInstance->mItems->fadeKouraTogezo(mEffectIdx);
  u16 colorAnm = 2;
  u8 playerIdx = getThrowerIdx();
  if (playerIdx < 12 && RaceGlobals::isTeamMode) {
    System::BattleTeam team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mTeam;
    if (team == System::BATTLE_TEAM_RED) {
      colorAnm = 3;
    }
    if (team == System::BATTLE_TEAM_BLUE) {
      colorAnm = 4;
    }
  }
  mExplosionModel->setVisible(true);
  fn_1_27799C(mClipInfo);
  ModelDirector* model = mExplosionModel;
  model->setScale(EGG::Vector3f(1.2f, 1.2f, 1.2f));
  mExplosionModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(colorAnm, 0.0f, 1.0f);
  startSound(261, 0.0f);
  playCourseSound(262);
  if (!hasEntity()) {
    initBoxCol(false);
    mFlags7c |= 0x4000;
  }
  mEntity->resizeSphere(sMaxScaleFactor * getBigRadius(OBJ_KOURA_TOGEZO), 0.0f);
}

void ItemObjKouraTogezo::updateExplode() {
  u32 frames = mStateFrames;
  if (frames == 10) {
    ItemObjBomb::alertDrivers(mPos);
  }
  if (expandScaleFactor(sMaxScaleFactor, sScaleFactorStep)) {
    fixScale();
  }
  if (frames >= 30) {
    if (frames == 30) {
      mIsHarmless = true;
    } else if (frames == 42) {
      removeBoxCol();
      mFlags7c |= 0x1000000;
    }
    if (frames > 85) {
      ItemManager::spInstance->mObjHolders[mObjId].despawn(this);
    }
  }
}

s32 ItemObjKouraTogezo::onBreak() {
  if (mState != STATE_EXPLODING) {
    resetState();
    mNextState = STATE_EXPLODING;
    setUpdate(&ItemObj::updateKouraTogezo);
    setVisible(false, false);
    f32 height = mHeight;
    mPos.x -= mAxes.mUp.x * height;
    mPos.y -= mAxes.mUp.y * height;
    mPos.z -= mAxes.mUp.z * height;
    mFlags78 &= ~FLAG78_ON_GROUND;
    mFlags78 |= 0x40;
    if ((mFlags78 & FLAG78_BREAK_DRAGGED) && (mFlags7c & FLAG7C_SENT)) {
      initBoxCol(false);
      mFlags7c |= 0x8000;
    }
    mFlags78 &= ~FLAG78_20000;
    if (!mClipInfo->isClipped()) {
      Effects::Mgr::sInstance->mItems->createKouraTogezoExplosion(mPos);
    }
    startShake__13CameraManagerFP8ClipInfolll(CameraManager::spInstance, mClipInfo, 1, 0, 23);
  }
  return BREAK_LATER;
}

void ItemObjKouraTogezo::onRemove() {
  mExplosionModel->setVisible(false);
  Effects::Mgr::sInstance->mItems->fadeKouraTogezo(mEffectIdx);
  ItemObj::onRemove();
}

u32 ItemObjKouraTogezo::pack(void* packet, ItemObj* obj, bool send) {
  ItemObjKouraTogezo* shell = (ItemObjKouraTogezo*)obj;
  if (shell && send) {
    shell->mIsReversed = VEC3Dot(&shell->mSpeed, &shell->mDir) < 0.0f;
    ItemNet::packFlag(shell->mIsReversed, &shell->mSpeed.y);
  }
  u8* end = ItemNet::packObj((u8*)packet, shell, send);
  bool hasPoint = !RaceGlobals::isBattle && shell;
  end = ItemNet::packPoint(end, hasPoint ? &shell->mPoint : nullptr, send);
  if (shell && !send) {
    shell->mIsReversed = ItemNet::readFlag(shell->mSpeed.y);
  }
  if (shell && send) {
    return (u32)ItemNet::sendThrow(OBJ_KOURA_TOGEZO);
  }
  return (u32)end;
}

void ItemObjKouraTogezo::vf_30() {
  _2a9 = !RaceGlobals::isBattle;
  ItemObj::vf_30();
  if (_2a9) {
    initRoute(20, true, false, mIsReversed, mLeader, true);
    mState = STATE_ROUTE;
    mNextState = STATE_NONE;
    mStateFrames = 0;
  } else {
    initSlide(-1, mIsReversed, true);
  }
  reset();
  if (mFlags7c & FLAG7C_HELD) {
    const EGG::Matrix34f& pose = ItemManager::spInstance->mPlayers[mPlayerIdx].getPose();
    mAxes.mSide.set(pose(0, 0), pose(1, 0), pose(2, 0));
    mAxes.mUp.set(pose(0, 1), pose(1, 1), pose(2, 1));
    mAxes.mFront.set(pose(0, 2), pose(1, 2), pose(2, 2));
    setQuat(mQuat, mAxes);
    mMove = mSpeed;
  }
  if (!_2a9) {
    mLeader = findLeader();
    startChase(mLeader);
  }
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
}

void ItemPlayer::useKouraTogezo(ItemPlayer* player) { fn_1_2852A8(&player->mObj); }

u8 ItemObjKouraTogezo::getTargetPlayerIdx() const {
  bool hasTarget = mTarget && mFollowsTarget;
  return hasTarget ? mTarget->mPlayerIdx : 12;
}

u8 ItemObjKouraTogezo::getCloseLeader() const {
  const EGG::Vector3f& pos = Kart::KartObjectManager::spInstance->getObject(mLeader)->getPos();
  bool isClose = isNearFlat(mPos, pos, 8000.0f) &&
                 nw4r::math::FAbs(mPos.y - pos.y) < 1000.0f;
  return isClose ? mLeader : 12;
}

} // namespace Item
