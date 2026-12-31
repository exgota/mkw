// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#define EGG_VECTOR3F_DESTRUCTOR
#define NW4R_MATH_BROADWAY

#include "KartPhysicsEngine.hpp"

#include <battle/CoinManager.hpp>
#include <camera/CameraManager.hpp>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggQuat.hpp>
#include <enemy/AI.hpp>
#include <field/MatrixUtil.hpp>
#include <kart/KartJump.hpp>
// Emits the 1.0f constant at .rodata+0x4 before VectorUtil.hpp (like VectorDivide.hpp,
// whose Vec3_div lives later at 0x806A62A4). Dropped by mwldeppc against Matching KartJump::reset (0x80575AE8).
namespace Kart { __declspec(weak) void KartJump::reset() { mRot.set(1.0f, 0.0f, 0.0f, 0.0f); mTrickDelay = 0; } }
#include <field/CourseModel.hpp>
#include <field/VectorUtil.hpp>
#include <geo/BoxColManager.hpp>
#include <geo/ClipInfo.hpp>
#include <geo/course/EggEffect.hpp>
#include <item/ItemManager.hpp>
#include <kart/KartBody.hpp>
#include <kart/KartCollide.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartHitbox.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartPhysics.hpp>
#include <kart/KartSettings.hpp>
#include <kart/KartState.hpp>
#include <kart/KartSus.hpp>
#include <kart/KartWheel.hpp>
#include <kart/KartWheelPhysics.hpp>
#include <kart/RKGeom.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <system/Competition.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <system/RaceMode.hpp>

extern EGG::Vector3f lbl_802A4100;
extern EGG::Vector3f RKSystem_ex;
extern EGG::Vector3f RKSystem_ey;

extern "C" {
extern u8 __vt__Q24Kart17KartMoveRealLocal[];
extern u8 __vt__Q24Kart21KartMoveBikeRealLocal[];
extern u8 __vt__Q24Kart14KartMoveRemote[];
extern u8 __vt__Q24Kart18KartMoveBikeRemote[];
extern u8 lbl_1_data_2418[];
extern u8 lbl_1_data_23F8[];

// src/battle/BalloonManager.hpp leaves 0x000..0x3c4 opaque; local access view below.
struct BalloonEffectSlot {
  EGG::Effect* mEffect; // 0x00
  u32 _04;              // 0x04
  u32 mFramesLeft;      // 0x08
  u8 mIsUsed;           // 0x0c
};

struct BalloonAccess {
  u8 _00[0x1d8];
  BalloonEffectSlot* mEffectSlots; // 0x1d8
  u32 _1dc;                        // 0x1dc
  u8 mIsGameOver;                  // 0x1e0
};

struct BalloonManagerAccess {
  u8 _00[2];
  u8 mTotalCount; // 0x02
  u8 _03;
  struct Slot {
    BalloonAccess* balloon;
    u32 _04;
  } mSlots[1];
};

struct NetFlagsData {
  u8 _00[0x14];
  u32 mFlags14; // 0x14
};

extern void* lbl_1_bss_7068;
extern void* lbl_1_bss_51D8;

Kart::KartMove* PlayerSub10_construct(void*);
Kart::KartMove* PlayerSub10Bike_init(void*);
Kart::KartAction* PlayerSub14_construct(void*);
void PlayerSub10_update(Kart::KartMove*);
void PlayerSub10_doRespawn(Kart::KartMove*);
void PlayerSub14_updateCollisionEffect(Kart::KartAction*);
void PlayerSub18_initHitboxes(Kart::KartCollide*);
void PlayerSub18_checkPlayerCollision(Kart::KartCollide*, void*);
void PlayerSub18_checkItemCollision(Kart::KartCollide*);
void PlayerSub18_findCollision(Kart::KartCollide*);
void PlayerSub18_checkOob(Kart::KartCollide*);
void PlayerPointers_resetInertia(Kart::KartObjectProxy*, const EGG::Vector3f*);
NetFlagsData* PlayerPointers_getRacedataFactoryFlags(Kart::KartObjectProxy*);
s32 PlayerPointers_isBike(Kart::KartObjectProxy*);
const EGG::Vector3f& PlayerPointers_getMalCol2(Kart::KartObjectProxy*);
void RacedataFactory_sendRacedataRecord(Kart::KartNetSender*);
void JugemManager_setVisible(void*, u8, bool);
// Enemy::AI(bool) emits u32->bool normalization if passed KartSettings::isBike (u32).
Enemy::AI* __ct__Q25Enemy2AIFb(void*, u32);

void PlayerSub14_reset(Kart::KartAction*);
void fn_1_5C5B0(Kart::KartBody*);
void fn_1_5C610(Kart::KartBody*);
void fn_1_61048(Kart::KartCollide*);
void PlayerSub18_checkObjectCollision(Kart::KartCollide*);
void fn_1_62B98(Kart::KartCollide*);
void fn_1_795D8(Kart::KartNetReceiver*);
const EGG::Vector3f& KartObjectProxy_getBodyMatCol0(Kart::KartObjectProxy*);
void fn_1_80AA4(Kart::KartObjectProxy*);
void fn_1_813D0(Kart::KartObjectProxy*, s32);
void KartKiller_init(Kart::KartAccessor_60*);
void KartKiller_toggleVisible(Kart::KartAccessor_60*, s32);
void fn_1_A751C(Kart::KartCollide*, Kart::KartCollisionInfo*, const EGG::Vector3f*,
                const EGG::Vector3f*, const EGG::Vector3f*);
void fn_1_20E478(void*, u8);
}

namespace {

static inline void setKartVtable(void* obj, void* vt) {
  *reinterpret_cast<void**>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

static inline void* getNextPlayer(BoxColManager* mgr) { return mgr->nextPlayer(); }
static inline void addVec3(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) { nw4r::math::VEC3Add(&out, &a, &b); }
static inline void copyMtx(EGG::Matrix34f& dst, const EGG::Matrix34f& src) {
  for (s32 i = 0; i < 3; i++) {
    for (s32 j = 0; j < 4; j++) {
      dst.mtx[i][j] = src.mtx[i][j];
    }
  }
}

} // namespace

namespace Kart {

extern bool isPlayerOnlineLocal;
extern bool isPlayerOnlineRemote;

// .data tuning constants (0x808B6540..0x808B659C)
f32 sPhysicsDt = 1.0f;
f32 sAngVel0YFactor = 0.9f;
f32 sMovingInterpRate = 0.2f;
f32 sFloorDecay = 0.7f;
f32 sLongAirDecay = 0.9f;
f32 sWaterAirDecay = 0.5f;
f32 sBoxColExtraRadius = 25.0f;
f32 sWaterKCAirDecay = 0.3f;
f32 sSoftWallPush = 5.0f;
f32 sSoftWallPushHwg = 10.0f;
f32 sSoftWallDown = 10.0f;
f32 sSoftWallDotThresh = 0.8f;
f32 sSoftWallSpeedThresh = 15.0f;
f32 sSideColFactor = 2.0f;
s16 sSideColTimerInit = 5;
f32 sUnkScale0 = 0.8f;
f32 sUnkScale1 = 0.55f;
f32 sUnkScale2 = 43.0f;
f32 sDefaultMaxSpeed = 120.0f;
extern "C" f32 lbl_1_data_39BC = -1.3f;
f32 sinkDepthFactor = 3.0f;
f32 sAirRate = 1.0f;
f32* sUnkScalePtr = &sUnkScale0;

void KartPhysicsEngine::initStaticParams() {
  sUnkScalePtr = &sUnkScale0;
  System::CourseId course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  if (course == 0x21 || course == 0x6) {
    sUnkScalePtr = &sUnkScale1;
  }
  sAirRate = 1.0f;
}

static inline u32 asIsBike(u32 v) { return v; }

void KartPhysicsEngine::createComponents(KartSettings* settings) {
  void* p1;
  void* p2;
  void* a1;
  void* p3;
  void* p4;
  void* a2;
  bool onlineLocal = isPlayerOnlineLocal;
  u32 isBike = settings->isBike;
  if (onlineLocal) {
    if (isBike == 0) {
      p1 = operator new(sizeof(KartMove));
      if (p1 != nullptr) {
        PlayerSub10_construct(p1);
        setKartVtable(p1, __vt__Q24Kart17KartMoveRealLocal);
      }
      mMove = static_cast<KartMove*>(p1);
    } else {
      p2 = operator new(sizeof(KartMoveBike));
      if (p2 != nullptr) {
        PlayerSub10Bike_init(p2);
        setKartVtable(p2, __vt__Q24Kart21KartMoveBikeRealLocal);
      }
      mMove = static_cast<KartMove*>(p2);
    }
    a1 = operator new(0x100);
    if (a1 != nullptr) {
      PlayerSub14_construct(a1);
      setKartVtable(a1, lbl_1_data_2418);
    }
    mAction = static_cast<KartAction*>(a1);
  } else if (isPlayerOnlineRemote) {
    if (isBike == 0) {
      p3 = operator new(sizeof(KartMove));
      if (p3 != nullptr) {
        PlayerSub10_construct(p3);
        setKartVtable(p3, __vt__Q24Kart14KartMoveRemote);
      }
      mMove = static_cast<KartMove*>(p3);
    } else {
      p4 = operator new(sizeof(KartMoveBike));
      if (p4 != nullptr) {
        PlayerSub10Bike_init(p4);
        setKartVtable(p4, __vt__Q24Kart18KartMoveBikeRemote);
      }
      mMove = static_cast<KartMove*>(p4);
    }
    a2 = operator new(0x100);
    if (a2 != nullptr) {
      PlayerSub14_construct(a2);
      setKartVtable(a2, lbl_1_data_23F8);
    }
    mAction = static_cast<KartAction*>(a2);
  } else {
    void* p;
    if (isBike == 0) {
      p = operator new(sizeof(KartMove));
      if (p != nullptr) {
        p = PlayerSub10_construct(p);
      }
    } else {
      p = operator new(sizeof(KartMoveBike));
      if (p != nullptr) {
        p = PlayerSub10Bike_init(p);
      }
    }
    mMove = static_cast<KartMove*>(p);
    void* a = operator new(0x100);
    if (a != nullptr) {
      a = PlayerSub14_construct(a);
    }
    mAction = static_cast<KartAction*>(a);
  }

  mMove->createComponents(settings);
  mState = new KartState(settings);
  mCollide = new KartCollide();
  void* ai = operator new(sizeof(Enemy::AI));
  if (ai != nullptr) {
    ai = __ct__Q25Enemy2AIFb(ai, isBike);
  }
  mEnemyAI = static_cast<Enemy::AI*>(ai);
}

void KartPhysicsEngine::init() {
  EGG::Vector3f unit(1.0f, 1.0f, 1.0f);
  PlayerPointers_resetInertia(this, &unit);
  resetPhysics();
  kartBody()->reset();
  mState->init();
  mMove->setTurnParams();
  PlayerSub14_reset(mAction);
  mCollide->init();
  mEnemyAI->init();
  KartKiller_toggleVisible(kartAccessor_60(), 0);
  updateTransforms();
  mRaceRank = 0;
}

void KartPhysicsEngine::resetRespawn() {
  EGG::Vector3f unit(1.0f, 1.0f, 1.0f);
  PlayerPointers_resetInertia(this, &unit);
  resetPhysics();
  mState->reset();
  mMove->setTurnParams();
  PlayerSub14_reset(mAction);
  KartKiller_toggleVisible(kartAccessor_60(), 0);
}

void KartPhysicsEngine::resetPhysics() {
  kartPhysics()->reset();
  initPhysicsValues();

  for (s32 i = 0; i < getSuspCount(); i++) {
    kartSusPhysics(i)->reset();
  }
  for (s32 i = 0; i < getWheelCount(); i++) {
    kartWheelPhysics(i)->reset();
  }
  kartMove()->setRegularHardSpeedLimit();

  resizeAABB(1.0f);

  mSideCollisionTimer = 0;
  mColPerpendicularity = 0.0f;
  _5c = 1.0f;
  yScale = 1.0f;
  mMaxSuspOvertravel.setZero();
  mMinSuspOvertravel.setZero();
  _64 = 1.0f;
  copyMtx(mBodyMtx, getPose());
  mWheelieAngle = 0.0f;
}

void KartPhysicsEngine::resetHitboxes() {
  kartPhysics()->mpHitboxGroup->reset();
  for (s32 i = 0; i < getWheelCount(); i++) {
    kartWheelPhysics(i)->getHitbox()->reset();
  }
}

void KartPhysicsEngine::copyPointers(KartAccessor& accessor) {
  accessor.mCollide = mCollide;
  accessor.mKartState = mState;
  accessor.mMove = mMove;
  accessor.mAction = mAction;
  accessor.mEnemy = reinterpret_cast<KartEnemy*>(mEnemyAI);
}

static inline void doCalcSoftWall(KartPhysicsEngine* self) {
  if (self->kartState()->on(KART_FLAG_SOFT_WALL_UNLOCK_ROT)) {
    if (fabsf(self->getVehicleSpeed()) > sSoftWallSpeedThresh ||
        self->kartState()->on(KART_FLAG_ALL_WHEELS_COLLISION) ||
        self->kartState()->on(KART_FLAG_AIRTIME_OVER_20) ||
        (self->kartState()->on(KART_FLAG_TOUCHING_GROUND) &&
         fabsf(KartObjectProxy_getBodyMatCol0(self).dot(RKSystem_ey)) > sSoftWallDotThresh)) {
      self->kartState()->reset(KART_FLAG_SOFT_WALL_UNLOCK_ROT);
    }
  }

  if (self->kartState()->on(KART_FLAG_HWG) && !self->kartState()->on(KART_FLAG_STH_WALL_COL)) {
    u32 flags0 = self->kartState()->field(0);
    if (!(flags0 & 0x60) || (flags0 & 0x1000)) {
      self->kartStateReload()->reset(KART_FLAG_HWG);
    }
  }

  if (!self->kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ)) {
    bool unlock = self->kartState()->on(KART_FLAG_SOFT_WALL_UNLOCK_ROT);
    KartDynamics* dyn = self->kartDynamics();
    dyn->_forceUpright = !unlock;
  }
}

static inline bool isWheelAtSuspLimit(const KartWheelPhysics* wp) {
  return wp->isAtSuspLimit;
}

static inline void addMissionScore(System::RaceManager* rm, s32 obj, f32 speedNorm) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)System::RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective == obj) {
    System::RaceModeMission* mode = static_cast<System::RaceModeMission*>(rm->raceMode);
    if ((s32)speedNorm > 0) {
      mode->mScore += (s32)speedNorm;
    }
  }
}

static inline bool isSkipWheelCalc(KartPhysicsEngine* self) {
  bool skip = false;
  if (self->kartState()->on(KART_FLAG_SKIP_WHEEL_CALC) ||
      self->kartState()->on(KART_FLAG_HAS_STOPPED)) {
    skip = true;
  }
  return skip;
}

static inline bool isSkipWheelCalcAlt(KartPhysicsEngine* self) {
  bool skip = true;
  if (!self->kartState()->on(KART_FLAG_SKIP_WHEEL_CALC) &&
      !self->kartState()->on(KART_FLAG_HAS_STOPPED)) {
    skip = false;
  }
  return skip;
}

static inline bool isMovingDisabled(KartPhysicsEngine* self) {
  bool disable = true;
  if (!self->kartState()->on(KART_FLAG_RESPAWN_START) &&
      !self->kartState()->on(KART_FLAG_IN_A_BULLET)) {
    disable = false;
  }
  return disable;
}

void KartPhysicsEngine::calcPass0() {
  if (kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    fn_1_795D8(kartNetReceiver());
  }

  if (kartState()->on(KART_FLAG_CANNON_START)) {
    resetHitboxes();
    kartMove()->enterCannon();
  }

  mState->calc();

  if (kartState()->on(KART_FLAG_TRIGGER_RESPAWN)) {
    resetRespawn();
    PlayerSub10_doRespawn(kartMove());
    if (kartState()->on(KART_FLAG_ONLINE_LOCAL)) {
      PlayerPointers_getRacedataFactoryFlags(this)->mFlags14 ^= 0x100;
    }
  }

  if (kartState()->field(4) & 0x00180000) {
    u32 flags4 = kartState()->field(4);
    if ((flags4 & 0x00080000) && !(flags4 & 0x00004000)) {
      calcRespawnVanish();
      kartState()->reset(KART_FLAG_REQUEST_VANISH);
    } else if ((flags4 & 0x00100000) && !(flags4 & 0x00000400)) {
      calcRespawnReset();
      kartState()->reset(KART_FLAG_REQUEST_RESET);
    }
  }

  KartPhysics* phys0 = kartPhysics();
  phys0->pos = phys0->mpDynamics->pos;
  phys0->speed = phys0->mpDynamics->speed;

  if (!kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    mEnemyAI->update();
  }

  KartPhysics* phys = kartPhysics();
  phys->mpDynamics->gravity = lbl_1_data_39BC;
  phys->mpDynamics->angVel0YFactor = sAngVel0YFactor;

  mState->calcInput();
  updateRaceRank();
  PlayerSub10_update(mMove);
  PlayerSub14_updateCollisionEffect(mAction);
  mCollide->kartCollideArea->calc();

  bool skipWheel0 = true;
  if (!kartState()->on(KART_FLAG_SKIP_WHEEL_CALC) && !kartState()->on(KART_FLAG_HAS_STOPPED)) {
    skipWheel0 = false;
  }
  if (!skipWheel0) {
    f32 speedNorm = kartDynamics()->speedNorm;
    if (mAccessor->kartSettings->raceStats != nullptr &&
        System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
      mAccessor->kartSettings->raceStats->distanceTraveled += speedNorm;
      if ((u8)System::RaceManager::spInstance->players[getPlayerIdx()]->position == 1) {
        mAccessor->kartSettings->raceStats->distanceInFirst += speedNorm;
      }
    }

    if (getPlayerIdx() == 0 && kartState()->on(KART_FLAG_TOUCHING_GROUND)) {
      if (kartState()->on(KART_FLAG_HOPPING)) {
        addMissionScore(System::RaceManager::spInstance, System::OBJECTIVE_DRIFT, speedNorm);
      }
      if (kartState()->on(KART_FLAG_WHEELIE)) {
        addMissionScore(System::RaceManager::spInstance, System::OBJECTIVE_WHEELIE, speedNorm);
      }
    }
  }

  if (kartState()->on(KART_FLAG_VANISH)) {
    return;
  }

  if (!isSkipWheelCalc(this) || kartState()->on(KART_FLAG_VANISH_WAIT)) {
    doCalcSoftWall(this);

    phys->mpDynamics->up = kartMove()->up();

    if (!System::RaceManager::spInstance->isAtLeastStage(System::RACE) ||
        (kartState()->field(4) & 0x4400)) {
      kartDynamics()->internalVel = lbl_802A4100;
      EGG::Vector3f extVel = kartDynamics()->externalVel;
      if (!PlayerPointers_isBike(this)) {
        extVel.z = 0.0f;
        extVel.x = 0.0f;
      } else {
        EGG::Vector3f proj;
        EGG::Vector3f rej;
        RKGeom::projAndRej(proj, rej, extVel, kartMove()->smoothedUp());
        extVel = rej;
      }
      kartDynamics()->externalVel = extVel;
    }

    bool airborne = !kartState()->on(KART_FLAG_TOUCHING_GROUND);
    f32 maxSpeed = kartMove()->hardSpeedLimit();
    phys->calc(sPhysicsDt, maxSpeed, getScale(), airborne);
    kartMove()->calcRejectRoad();
  } else {
    for (s32 i = 0; i < getWheelCount(); i++) {
      kartWheelPhysics(i)->prevWheelPos = getPos();
    }
  }

  if (!kartState()->on(KART_FLAG_IN_CANNON)) {
    kartCollide()->updateHitboxes();
    f32 totalScale = kartMove()->totalScale();
    hitboxGroup()->setHitboxScale(totalScale);
  }
}

void KartPhysicsEngine::calcPass1() {
  if (!kartState()->on(KART_FLAG_VANISH)) {
    mState->resetGroundFlags();
  mMovingWaterCollisionCount = 0;
  mMovingObjCollisionCount = 0;
  mBodyFloorCollisionCount = 0;
  mFloorCollisionCount = 0;
  mObjVel.setZero();

  KartPhysics* phys = kartPhysics();
  mMaxSuspOvertravel.setZero();
  mMinSuspOvertravel.setZero();

  reinterpret_cast< ::BoxColUnit*>(kartEntity())->search(0x1f);

  void* other;
  while ((other = getNextPlayer(BoxColManager::spInstance)) != nullptr) {
    PlayerSub18_checkPlayerCollision(kartCollide(), other);
  }

  if (!(kartState()->field(2) & 0x000c0000)) {
    PlayerSub18_checkObjectCollision(kartCollide());
    PlayerSub18_checkItemCollision(kartCollide());

    KartCollide* col = kartCollide();
    KartDynamics* dyn = kartDynamics();
    dyn->pos.x += col->tangentOff.x;
    dyn->pos.y += col->tangentOff.y;
    dyn->pos.z += col->tangentOff.z;

    if (kartState()->on(KART_FLAG_STH_WALL_COL)) {
      f32 speedFactor = sSoftWallPush;
      EGG::Vector3f effectiveDir;
      if (kartState()->on(KART_FLAG_HWG)) {
        speedFactor = sSoftWallPushHwg;
        effectiveDir = kartStateReload()->softWallNrm();
      } else {
        VEC3_perpInPlane(effectiveDir, kartState()->softWallNrm(), kartMove()->smoothedUp(), true);
        f32 dot = kartState()->softWallNrm().dot(kartMove()->smoothedUp());
        if (dot < 0.0f) {
          speedFactor += -dot * sSoftWallDown;
        }
      }

      f32 scaleFactor = speedFactor * getScale().y;
      EGG::Vector3f effectiveSpeed;
      effectiveSpeed.x = scaleFactor * effectiveDir.x;
      effectiveSpeed.y = scaleFactor * effectiveDir.y;
      effectiveSpeed.z = scaleFactor * effectiveDir.z;

      KartDynamics* dyn2 = kartDynamics();
      dyn2->pos.x += effectiveSpeed.x;
      dyn2->pos.y += effectiveSpeed.y;
      dyn2->pos.z += effectiveSpeed.z;

      KartCollide* col2 = kartCollide();
      col2->movement.x += effectiveSpeed.x;
      col2->movement.y += effectiveSpeed.y;
      col2->movement.z += effectiveSpeed.z;
    }

    if ((bodyColInfo()->flags & (COL_FLAG_WALL_AT_RIGHT_CLOSER | COL_FLAG_WALL_AT_LEFT_CLOSER)) ||
        mSideCollisionTimer > 0) {
      EGG::Vector3f right;
      kartDynamics()->mainRot.rotateVector(RKSystem_ex, right);

      if (bodyColInfo()->flags & (COL_FLAG_WALL_AT_RIGHT_CLOSER | COL_FLAG_WALL_AT_LEFT_CLOSER)) {
        f32 sign = -1.0f;
        if (bodyColInfo()->flags & COL_FLAG_WALL_AT_LEFT_CLOSER) {
          sign = 1.0f;
        }
        mColPerpendicularity = sign * bodyColInfo()->colPerpendicularity;
        mSideCollisionTimer = sSideColTimerInit;
      }

      f32 factor = (sSideColFactor * mColPerpendicularity) * getScale().x;
      EGG::Vector3f vel;
      vel.x = factor * right.x;
      vel.z = factor * right.z;
      vel.y = 0.0f;

      KartDynamics* dyn2 = kartDynamics();
      dyn2->pos.x += vel.x;
      dyn2->pos.y += vel.y;
      dyn2->pos.z += vel.z;

      KartCollide* col2 = kartCollide();
      col2->movement.x += vel.x;
      col2->movement.y += vel.y;
      col2->movement.z += vel.z;
    }

    mSideCollisionTimer--;
    if (mSideCollisionTimer < 0) {
      mSideCollisionTimer = 0;
    }
  }

  fn_1_5C610(kartBody());

  f32 maxScale = (getScale().y < kartMove()->totalScale()) ? kartMove()->totalScale() : getScale().y;
  f32 scopeRadius = 250.0f * maxScale;
  const EGG::Vector3f& curPos = getPos();
  u32 expandScope = (scopeRadius > 250.0f);
  Field::CourseModel::spInstance->narrowScopeLocal(curPos, scopeRadius, 0xefffbdffU, expandScope);

  if (!kartState()->on(KART_FLAG_IN_CANNON)) {
    if (!kartState()->on(KART_FLAG_ZIPPER_STICK) && !kartState()->on(KART_FLAG_COL_INVISIBILITY) &&
        !kartState()->on(KART_FLAG_STH_KILLER)) {
      PlayerSub18_findCollision(kartCollide());
      fn_1_5C5B0(kartBody());

      const KartCollisionInfo& wallCol = phys->mpHitboxGroup->getKartCollisionInfo();
      if (wallCol.flags & (COL_FLAG_WALL | COL_FLAG_WALL_3)) {
        KartCollide* col = kartCollide();
        col->movement.x += wallCol.movement.x;
        col->movement.y += wallCol.movement.y;
        col->movement.z += wallCol.movement.z;
      }
    } else {
      kartPhysics()->mpHitboxGroup->getKartCollisionInfo().reset();
    }

    PlayerSub18_checkOob(kartCollide());
    kartCollide()->decrementPlayerBumpTimer();
    fn_1_61048(kartCollide());

    if (bodyColInfo()->flags & COL_FLAG_FLOOR) {
      addFloor(*bodyColInfo(), false);
    }
  }

  EGG::Vector3f forward = EGG::Vector3f::ez;
  EGG::Vector3f up = EGG::Vector3f::ey;
  EGG::Vector3f right = EGG::Vector3f::ex;
  phys->mpDynamics->fullRot.rotateVector(forward, forward);

  EGG::Vector3f zero = lbl_802A4100;
  f32 speedFactor = 1.0f;
  f32 handlingFactor = 0.0f;

  yScale = getScale().y;
  if (yScale < kartStats()->wheelbase && !(kartState()->field(2) & 0x000c0000)) {
    yScale = kartStats()->wheelbase;
  }

  for (s32 i = 0; i < getSuspCount(); i++) {
    EGG::Matrix34f wheelMtx;
    kartBody()->getWheelMatrix(&wheelMtx, i);
    kartSusPhysics(i)->calcCollision(EGG::Vector3f(0.0f, lbl_1_data_39BC, 0.0f), wheelMtx,
                                     sPhysicsDt);

    const KartCollisionInfo& tireCol = kartWheelPhysics(i)->getHitbox()->getKartCollisionInfo();
    if (tireCol.speedFactor < speedFactor) {
      speedFactor = tireCol.speedFactor;
    }

    const KartCollisionInfo& tireCol2 = kartWheelPhysics(i)->getHitbox()->getKartCollisionInfo();
    if (tireCol2.flags & COL_FLAG_FLOOR) {
      handlingFactor += tireCol2.handlingFactor;
      addFloor(tireCol2, true);
    }
  }

  if (!isSkipWheelCalcAlt(this) || kartState()->on(KART_FLAG_VANISH_WAIT)) {
    EGG::Vector3f vehicleCompensation;
    addVec3(vehicleCompensation, mMaxSuspOvertravel, mMinSuspOvertravel);

    KartDynamics* dyn = kartDynamics();
    dyn->pos.x += vehicleCompensation.x;
    dyn->pos.y += vehicleCompensation.y;
    dyn->pos.z += vehicleCompensation.z;

    KartCollisionInfo* bodyCol = &phys->mpHitboxGroup->getKartCollisionInfo();
    if (!(bodyCol->flags & COL_FLAG_FLOOR)) {
      EGG::Vector3f relPos = lbl_802A4100;
      EGG::Vector3f vel = lbl_802A4100;
      EGG::Vector3f floorNrm = lbl_802A4100;
      s32 count = 0;

      for (s32 i = 0; i < getWheelCount(); i++) {
        if (isWheelAtSuspLimit(kartWheelPhysics(i))) {
          relPos += wheelColInfo(i)->relPos;
          vel += wheelColInfo(i)->vel;
          floorNrm += wheelColInfo(i)->floorNrm;
          count++;
        }
      }

      if (count > 0) {
        f32 invCount = 1.0f / (f32)count;
        relPos.x *= invCount;
        relPos.y *= invCount;
        relPos.z *= invCount;
        vel.x *= invCount;
        vel.y *= invCount;
        vel.z *= invCount;
        floorNrm.normalise();
        fn_1_A751C(kartCollide(), bodyCol, &relPos, &vel, &floorNrm);
        fn_1_62B98(kartCollide());
      }
    }

    for (s32 i = 0; i < getSuspCount(); i++) {
      kartSusPhysics(i)->calc(forward, vehicleCompensation);
    }

    kartMove()->calcHop();
  }

  if (kartState()->on(KART_FLAG_COLLIDING_OFFROAD)) {
    speedFactor = kartStats()->speedFactors[3];
    handlingFactor = kartStats()->handlingFactors[3];
  }

  kartMove()->setKclWheelSpeedFactor(speedFactor);
  kartMove()->setKclWheelRotFactor(handlingFactor);
  kartMove()->setFloorCollisionCount(mFloorCollisionCount);

  calcMovingObj();
  calcMovingWater();

  initPhysicsValues();
  calcRotation();
  }

  if (kartState()->on(KART_FLAG_ONLINE_LOCAL)) {
    RacedataFactory_sendRacedataRecord(kartNetSender());
  }
}

void KartPhysicsEngine::updateTransforms() {
  kartBody()->updateMatrix();
  for (s32 i = 0; i < getSuspCount(); i++) {
    kartSus(i)->updateMatrix();
  }
  for (s32 i = 0; i < getWheelCount(); i++) {
    KartWheel* wheel = kartWheel(i);
    kartBody()->updateWheelMatrix(wheel, i);
    wheel->updateMatrix();
  }
  KartKiller_init(kartAccessor_60());
}

void KartPhysicsEngine::initPhysicsValues() {
  kartPhysics()->updatePose();
  PlayerSub18_initHitboxes(kartCollide());
  kartBody()->mTransfoMtx.e = kartPhysics()->pose.e;
}

void KartPhysicsEngine::registerSuspLimits(const EGG::Vector3f& travelVector) {
  nw4r::math::VEC3Minimize(&mMaxSuspOvertravel, &mMaxSuspOvertravel, &travelVector);
  nw4r::math::VEC3Maximize(&mMinSuspOvertravel, &mMinSuspOvertravel, &travelVector);
}

void KartPhysicsEngine::updateRaceRank() {
  u8 idx = getPlayerIdx();
  mRaceRank = System::RaceManager::spInstance->players[idx]->position;
}

static inline KartAccessor* accessorOf(KartAccessor* acc) {
  return acc;
}

void KartPhysicsEngine::calcMovingObj() {
  u16 floorCnt;
  bool hasFloor = ((floorCnt = mFloorCollisionCount) != 0);
  bool disableMoving = (accessorOf(mAccessor)->mKartState->on(KART_FLAG_RESPAWN_START) ||
                        accessorOf(mAccessor)->mKartState->on(KART_FLAG_IN_A_BULLET));
  if (!disableMoving && mMovingObjCollisionCount != 0) {
    f32 invFloor = 1.0f / (f32)floorCnt;
    mObjVel.x *= invFloor;
    mObjVel.y *= invFloor;
    mObjVel.z *= invFloor;

    if (kartCollide()->surfaceFlags & SURF_FLAG_MOVING_ROAD) {
      if (kartState()->on(KART_FLAG_THUNDER_CLOUD) ||
          (kartState()->field(2) & 0x28008000)) {
        RKGeom::projUnit(mObjVel, mObjVel, kartMove()->lastDir());
        if (mObjVel.dot(kartMove()->lastDir()) < 0.0f) {
          mObjVel = lbl_802A4100;
        }
      } else if (static_cast<const KartObjectProxy*>(this)->isCpu()) {
        EGG::Vector3f proj;
        EGG::Vector3f rej;
        RKGeom::projAndRej(proj, rej, mObjVel, kartMove()->lastDir());
        if (proj.dot(kartMove()->lastDir()) < 0.0f) {
          f32 scale = _5c;
          proj.x *= scale;
          proj.y *= scale;
          proj.z *= scale;
        }
        mObjVel.x = proj.x + rej.x;
        mObjVel.y = proj.y + rej.y;
        mObjVel.z = proj.z + rej.z;
      }
    }

    kartPhysics()->setMovingRoadVel(mObjVel, sMovingInterpRate);
  } else {
    f32 airRate = (kartStateReload()->airtime() < 20) ? 1.0f : sLongAirDecay;
    kartPhysics()->decayMovingRoadVel(sFloorDecay, airRate, hasFloor);
  }
}

void KartPhysicsEngine::calcMovingWater() {
  bool hasFloor = (mFloorCollisionCount != 0);
  bool doDecay = false;
  bool disableMoving = (kartState()->on(KART_FLAG_RESPAWN_START) ||
                        kartState()->on(KART_FLAG_IN_A_BULLET));
  if (!disableMoving && mMovingWaterCollisionCount != 0) {
    f32 ratio = (f32)mMovingWaterCollisionCount / (f32)mFloorCollisionCount;
    EGG::Vector3f dir;
    VEC3_perpInPlane(dir, mCollide->kartCollideArea->getPullDir(), kartMove()->smoothedUp(), true);

    u32 flags2 = kartState()->field(2);
    if (flags2 & 0x00200000) {
      if (kartState()->on(KART_FLAG_THUNDER_CLOUD) || (flags2 & 0x28008000)) {
        doDecay = true;
      } else {
        f32 pullSpd = mCollide->kartCollideArea->getPullSpeed();
        EGG::Vector3f vel;
        vel.x = pullSpd * dir.x;
        vel.y = pullSpd * dir.y;
        vel.z = pullSpd * dir.z;
        f32 maxSpd = mCollide->kartCollideArea->getMaxPullSpeed();
        kartPhysics()->shiftDecayMovingWaterVel(vel, maxSpd);
      }
    } else {
      f32 pullSpd = mCollide->kartCollideArea->getPullSpeed();
      EGG::Vector3f vel;
      vel.x = pullSpd * dir.x;
      vel.y = pullSpd * dir.y;
      vel.z = pullSpd * dir.z;
      vel.x *= ratio;
      vel.y *= ratio;
      vel.z *= ratio;

      if ((kartState()->on(KART_FLAG_THUNDER_CLOUD) ||
           (kartState()->field(2) & 0x28008000)) &&
          (kartCollide()->surfaceFlags & SURF_FLAG_MOVING_ROAD)) {
        RKGeom::projUnit(vel, vel, kartMove()->lastDir());
        if (mObjVel.dot(kartMove()->lastDir()) < 0.0f) {
          mObjVel = lbl_802A4100;
        }
      }

      kartPhysics()->setMovingWaterVel(vel, sMovingInterpRate);
    }
  } else {
    doDecay = true;
  }

  if (doDecay) {
    f32 airRate = kartState()->on(KART_FLAG_MOVING_WATER_STICKY_ROAD) ? sWaterAirDecay : sAirRate;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0xf &&
        kartState()->on(KART_FLAG_MOVING_WATER_DECAY_SPEED)) {
      airRate = sWaterKCAirDecay;
    }
    kartPhysics()->decayMovingWaterVel(sFloorDecay, airRate, hasFloor);
  }

  if (kartState()->on(KART_FLAG_MOVING_WATER_STICKY_ROAD)) {
    EGG::Vector3f waterVel = kartDynamics()->movingWaterVel;
    EGG::Vector3f dir;
    VEC3_perpInPlane(dir, mCollide->kartCollideArea->getPullDir(), kartMove()->smoothedUp(), true);
    f32 scale = 50.0f;
    dir.y = dir.y * scale;
    waterVel.y = dir.y;
    kartDynamics()->movingWaterVel = waterVel;
  }
}

void KartPhysicsEngine::addFloor(const KartCollisionInfo& colInfo, bool isWheel) {
  mFloorCollisionCount++;
  if (isWheel) {
    mBodyFloorCollisionCount++;
  }

  if (colInfo.flags & COL_FLAG_UNK10) {
    mMovingObjCollisionCount++;
    mObjVel.x += colInfo._58.x;
    mObjVel.y += colInfo._58.y;
    mObjVel.z += colInfo._58.z;
  }

  if (colInfo.flags & (COL_FLAG_MOVING_WATER_V0 | COL_FLAG_MOVING_WATER_V2)) {
    mMovingWaterCollisionCount++;
    if (colInfo.flags & COL_FLAG_MOVING_WATER_V2) {
      kartState()->set(KART_FLAG_MOVING_WATER_DECAY_SPEED);
    } else {
      kartState()->set(KART_FLAG_MOVING_WATER_MOMENTUM);
      kartState()->reset(KART_FLAG_MOVING_WATER_DECAY_SPEED);
    }

    if (colInfo.flags & COL_FLAG_MOVING_WATER_DISABLE_ACC) {
      kartState()->set(KART_FLAG_DISABLE_ACCEL);
    } else {
      kartState()->reset(KART_FLAG_DISABLE_ACCEL);
    }

    if (colInfo.flags & COL_FLAG_MOVING_WATER_V3) {
      kartState()->set(KART_FLAG_MOVING_WATER_VERTICAL);
    } else {
      kartState()->reset(KART_FLAG_MOVING_WATER_VERTICAL);
    }
  } else {
    kartState()->reset(KART_FLAG_MOVING_WATER_DECAY_SPEED);
    kartState()->reset(KART_FLAG_DISABLE_ACCEL);
    kartState()->reset(KART_FLAG_MOVING_WATER_VERTICAL);
  }

  if (colInfo.flags & COL_FLAG_MOVING_WATER_STRONG_CURRENT) {
    kartState()->set(KART_FLAG_MOVING_WATER_STICKY_ROAD);
  } else {
    kartState()->reset(KART_FLAG_MOVING_WATER_STICKY_ROAD);
  }
}

void KartPhysicsEngine::initAABB(KartAccessor& accessor, KartObject* object) {
  f32 radius;
  f32 hardSpeedLimit = kartMove()->hardSpeedLimit();
  radius = sBoxColExtraRadius + kartCollide()->boundingRadius;
  accessor.mEntity = reinterpret_cast<Kart::BoxColUnit*>(
      BoxColManager::spInstance->insertPlayer(&getPos(), true, object, radius, hardSpeedLimit));
}

static inline void resizeEntitySphere(::BoxColUnit* entity, f32 radius, f32 maxSpeed) {
  entity->radius = radius;
  entity->range = radius + maxSpeed;
  entity->flags |= BOXCOL_FLAG_CHANGE_SIZE;
}

static inline f32 scaledHitboxRadius(f32 radius) { return radius; }

void KartPhysicsEngine::resizeAABB(f32 radiusScale) {
  f32 scaledRadius = scaledHitboxRadius(radiusScale * hitboxGroup()->getBoundingRadius());
  (void)kartMove();
  reinterpret_cast<ClipInfo*>(kartAccessor_50())->mRadius = scaledRadius;
  f32 hardSpeedLimit = kartMove()->hardSpeedLimit();
  scaledRadius += sBoxColExtraRadius;
  resizeEntitySphere(reinterpret_cast< ::BoxColUnit*>(kartEntity()), scaledRadius, hardSpeedLimit);
}

void KartPhysicsEngine::setFlag147() {
  kartState()->set(KART_FLAG_REQUEST_VANISH);
}

void KartPhysicsEngine::setFlag148() {
  kartState()->set(KART_FLAG_REQUEST_RESET);
}

void KartPhysicsEngine::calcRespawnVanish() {
  u8 camIdx;
  u8 i;
  void* jugem;
  void* jugem2;
  BalloonAccess* balloon;
  BalloonManagerAccess* mgr;
  bool shouldReset = false;
  CameraManager* cam = CameraManager::spInstance;
  if (cam->mIsLiveView != false) {
    camIdx = cam->mFocusedIdx;
    if (camIdx == getPlayerIdx()) {
      shouldReset = true;
    }
  } else if (isLocal() && !kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    shouldReset = true;
  }

  if (shouldReset) {
    kartState()->set(KART_FLAG_VANISH_TRIGGERED);
    resetRespawn();
    kartMove()->tail74388B();
    fn_1_813D0(this, -1);
  } else {
    shouldVanishPlayer(true);
    kartState()->set(KART_FLAG_HAS_STOPPED);
    fn_1_80AA4(this);
  }

  mgr = static_cast<BalloonManagerAccess*>(lbl_1_bss_7068);
  if (mgr != nullptr) {
    for (i = 0; i < mgr->mTotalCount; i++) {
      balloon = mgr->mSlots[i].balloon;
      if (balloon != nullptr) {
        balloon->mIsGameOver = 1;
        balloon->mEffectSlots->mIsUsed = 0;
        if (balloon->mEffectSlots->mEffect != nullptr && balloon->mEffectSlots->mFramesLeft != 0) {
          balloon->mEffectSlots->mEffect->fade();
          balloon->mEffectSlots->mFramesLeft = 0;
        }
      }
    }
  }

  if (Battle::CoinManager::spInstance != nullptr) {
    Battle::CoinManager::spInstance->stopEffects();
  }
  Item::ItemManager::clear();
  jugem = lbl_1_bss_51D8;
  JugemManager_setVisible(jugem, getPlayerIdx(), false);
  jugem2 = lbl_1_bss_51D8;
  fn_1_20E478(jugem2, getPlayerIdx());
}

void KartPhysicsEngine::calcRespawnReset() {
  kartStateReload()->set(KART_FLAG_VANISH_RESET);
  resetRespawn();
  kartMove()->tail74388A();
  fn_1_813D0(this, -1);

  if (Battle::CoinManager::spInstance != nullptr) {
    Battle::CoinManager::spInstance->stopEffects();
  }
  Item::ItemManager::clear();
  void* jugem = lbl_1_bss_51D8;
  JugemManager_setVisible(jugem, getPlayerIdx(), false);
  void* jugem2 = lbl_1_bss_51D8;
  fn_1_20E478(jugem2, getPlayerIdx());
}

void KartPhysicsEngine::calcSoftWall() {
  doCalcSoftWall(this);
}

static inline void lerpAngle(f32& cur, const f32& target, f32 rate) {
  cur += rate * (target - cur);
}

void KartPhysicsEngine::calcRotation() {
  f32 target = 1.0f;
  if (kartState()->on(KART_FLAG_TOUCHING_GROUND) || kartState()->on(KART_FLAG_AUTO_DRIFT) ||
      kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ)) {
    target = *sUnkScalePtr;
  }
  _64 += 0.1f * (target - _64);

  if (PlayerPointers_isBike(this) == 1) {
    f32 zero;
    if (kartState()->on(KART_FLAG_WHEELIE)) {
      const EGG::Vector3f& dir = kartMove()->dir();
      const EGG::Vector3f& col2 = PlayerPointers_getMalCol2(this);
      f32 dot = col2.dot(dir);
      EGG::Vector3f cross = VEC3_fromCross(col2, dir);
      f32 angle = EGG::Mathf::abs(EGG::Mathf::atan2(
          EGG::Mathf::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z), dot));
      mWheelieAngle += 0.1f * (angle - mWheelieAngle);
    } else {
      f32 rate = kartState()->on(KART_FLAG_AUTO_DRIFT) ? 0.2f : 0.05f;
      zero = 0.0f;
      lerpAngle(mWheelieAngle, zero, rate);
    }

    EGG::Matrix34f_aligned8 rotMtx;
    rotMtx.setAxisRotation(KartObjectProxy_getBodyMatCol0(this), mWheelieAngle);
    rotMtx.multiplyTo(getPose(), mBodyMtx);
  } else {
    copyMtx(mBodyMtx, getPose());
  }
}

KartPhysicsEngine::~KartPhysicsEngine() {}

} // namespace Kart

inline EGG::Vector3f::~Vector3f() {}
