// Logic informed in part by Kinoko (MIT license, https://github.com/vabold/Kinoko).
#include <rk_types.h>
#include <decomp.h>

#include "KartState.hpp"
#include "KartHalfPipe.hpp"
#include "KartJump.hpp"

#include "KartCollide.hpp"
#include "KartDynamics.hpp"
#include "KartInput.hpp"
#include "KartMove.hpp"
#include "KartPhysics.hpp"
#include "KartWheel.hpp"
#include "KartWheelPhysics.hpp"

extern EGG::Vector3f lbl_802A4100;
extern EGG::Vector3f RKSystem_ey;

static inline EGG::Vector3f zeroY(const EGG::Vector3f& v) {
  EGG::Vector3f r = v;
  r.y = 0.0f;
  return r;
}
extern "C" void* spInstance__Q24Kart17KartObjectManager;
static f32 sChargeRateBase = 0.02f;
static f32 sChargeRateMin = 0.002f;
static f32 sChargeFalloff = 0.96f;
static f32 sLandingImpactFactor = 0.02f;

struct StartBoostEntry {
  f32 threshold;
  s16 count;
  s16 _pad;
};
static StartBoostEntry sStartBoostEntries[6] = {
    {0.85f, 0, 0},  {0.88f, 10, 0}, {0.905f, 20, 0},
    {0.925f, 30, 0}, {0.94f, 45, 0}, {0.95f, 70, 0},
};
static s16 sWipeDurations[2] = {180, 0};
static s32 sHwgDuration = 10;
static f32 sSoftWallHeightDiff = 40.0f;
extern "C" void PlayerSub10_applyStartBoost(void*, s16);
extern "C" {
void fn_1_80068(Kart::KartObjectProxy*, s32, s32, f32);
void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
void KartObjectProxy_setDamageType(Kart::KartObjectProxy*, s32);
void fn_1_80C90(Kart::KartObjectProxy*, s32, s32, s32);
s32 KartObjectProxy_getBodyKCLIntensity(Kart::KartObjectProxy*);
s32 fn_1_80E0C(Kart::KartObjectProxy*);
void fn_1_8140C(Kart::KartObjectProxy*, s32);
void CharacterActor_playLandingVoice(void*);
void PlayerSub18_updateRespawn(Kart::KartCollide*);
void PlayerSub10_endTrick(void*);
EGG::Vector3f* playerPointers_getSpeed(Kart::KartObjectProxy*);
s32 PlayerPointers_isBike(Kart::KartObjectProxy*);
s32 isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(void*, s32);
s32 RaceInfo_getCountdown(void*);
}

static inline void onRocketStartFail(System::RaceManager* rm) {
  using namespace System;
  RaceConfig* rc = RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)rc->mRaceScenario.mCompetitionSettings.objective == OBJECTIVE_ROCKETSTART) {
    *(s32*)((u8*)rm->raceMode + 0xc) = 2;
  }
}

static inline void onRocketStartSuccess(System::RaceManager* rm, s32 idx) {
  using namespace System;
  RaceConfig* rc = RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)rc->mRaceScenario.mCompetitionSettings.objective == OBJECTIVE_ROCKETSTART) {
    ((RaceModeMission*)rm->raceMode)->decideRank(idx);
  }
}

struct RaceModeBattleVtbl {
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
  virtual void vf34(u8 playerIdx);
  virtual void vf38(u8 playerIdx);
};

static inline void onBattleWallHit(System::RaceManager* rm, u8 playerIdx) {
  using namespace System;
  RaceConfig::Settings& s = RaceConfig::spInstance->mRaceScenario.mSettings;
  if (s.mGameMode == RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = s.mBattleType;
    if (battleType == 0) {
      ((RaceModeBattleVtbl*)rm->raceMode)->vf38(playerIdx);
    } else if (battleType == 1) {
      ((RaceModeBattleVtbl*)rm->raceMode)->vf34(playerIdx);
    }
  } else if (!(s.mGameMode != RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               s.mGameMode != RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = s.mBattleType;
    if (battleType == 0) {
      ((RaceModeBattleVtbl*)rm->raceMode)->vf38(playerIdx);
    } else if (battleType == 1) {
      ((RaceModeBattleVtbl*)rm->raceMode)->vf34(playerIdx);
    }
  }
}

//https://decomp.me/scratch/7prZZ
namespace Kart {
extern bool isPlayerOnlineLocal;
extern bool isPlayerOnlineRemote;

KartState::KartState(KartSettings* settings)
    : mAirtime(0), _24(0.0f), mCannonPointId(0), mStartBoostIdx(0) {
  using namespace System;

  mTop.setZero();
  mProxy = new KartObjectProxy;

  RaceConfig::Player::Type playerType = RaceConfig::spInstance->mRaceScenario.mPlayers[settings->playerIdx].mPlayerType;
  switch (playerType) {
  case RaceConfig::Player::TYPE_REAL_LOCAL:
    set(KART_FLAG_LOCAL);
    break;
  case RaceConfig::Player::TYPE_CPU:
    set(KART_FLAG_CPU);
    break;
  case RaceConfig::Player::TYPE_GHOST:
    set(KART_FLAG_GHOST);
    break;
  }

  if (isPlayerOnlineLocal) {
    set(KART_FLAG_ONLINE_LOCAL);
  } else if (isPlayerOnlineRemote) {
    set(KART_FLAG_ONLINE_REMOTE);
  }

  KPadController* controller = RaceManager::spInstance->players[settings->playerIdx]->kpadPlayer->mController;
  bool isAuto;
  if (!controller) {
    isAuto = false;
  } else {
    isAuto = controller->mDriftIsAuto;
  }

  if (isAuto) {
    set(KART_FLAG_AUTOMATIC_DRIFT);
  }

  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == RaceConfig::Settings::GAMEMODE_AWARDS &&
      RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == RaceConfig::Settings::CAMERA_MODE_LOSS) {
    set(KART_FLAG_SET_SPEED_ZERO);
    set(KART_FLAG_DEMO_LOSS);
  }
}

void KartState::init() {
  reset();
  mWipeState = -1;
  mWipeFrame = -1;
}

void KartState::reset() {
  mFlags.field(3) = 0;
  mFlags.field(2) = 0;
  mFlags.field(1) = 0;
  mFlags.field(0) = 0;
  mAirtime = 0;
  _24 = 0.0f;
  mTop.setZero();
  _40.setZero();
  _58 = 0;
  _5c = 0;
  mHwgTimer = 0;
  _70 = 0;
  mBoostRampType = -1;
  mJumpPadType = -1;
  _84 = 0;
  mStartBoostCharge = 0.0f;
  mStick.y = 0.0f;
  mStick.x = 0.0f;
  _a4 = 0;
  _4c = _a8 = lbl_802A4100;
  _a6 = 0;
}

void KartState::resetOob() {
  mWipeState = -1;
  mWipeFrame = -1;
}

void KartState::updateWipe() {
  if (mWipeState == -1) {
    return;
  }
  mWipeFrame++;
  f32 ratio = (f32)mWipeFrame / (f32)sWipeDurations[mWipeState];
  _98 = ratio;
  if (1.0f < ratio) {
    _98 = 1.0f;
  }
  if (mWipeFrame > sWipeDurations[mWipeState]) {
    mWipeState = -1;
  }
}

void KartState::startWipe(int wipeState) {
  mWipeState = wipeState;
  mWipeFrame = 0;
}

void KartState::resetCollisionFlags() {
  field(0) &= 0xFE7F9C78;
  field(1) &= 0xFFFFEFFF;
  field(2) &= 0x3FBFEFFF;
  mStick.y = 0.0f;
  mStick.x = 0.0f;
}

void KartState::calc() {
  updateWipe();
  resetCollisionFlags();
  PlayerSub18_updateRespawn(mProxy->kartCollide());
  updateCollisions();
  mProxy->kartCollide()->updateBbox();
}

static inline bool hasInputBlockFlags(KartState* st) {
  s32 r8, r7, r6, r5;
  r6 = 1;
  r7 = 1;
  r8 = 1;
  r5 = 1;
  u32 t = st->field(0) & 0x10;
  if (t == 0) {
    t = st->field(1) & 0x1b;
    if (t == 0) {
      r5 = 0;
    }
  }
  if (r5 == 0) {
    t = st->field(2) & 0x020c0100;
    if (t == 0) {
      r8 = 0;
    }
  }
  if (r8 == 0) {
    t = st->field(4) & 0x00074e80;
    if (t == 0) {
      r7 = 0;
    }
  }
  if (r7 == 0) {
    t = st->field(1) & 0x400;
    if (t == 0) {
      r6 = 0;
    }
  }
  return r6 != 0;
}

void KartState::calcInput() {
  using namespace System;
  if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceManager::spInstance, 2) != 0) {
    if (!hasInputBlockFlags(mProxy->kartState())) {
      const KartObjectProxy* cproxy = mProxy;
      if (&cproxy->getInput() != NULL) {
        mStick.x = ((const KartObjectProxy*)mProxy)->getInput().currentInputState.mStick.x;
        mStick.y = ((const KartObjectProxy*)mProxy)->getInput().currentInputState.mStick.y;
      }
      if (!(field(1) & 0x10000000)) {
        if (mStick.x < 0.0f) {
          field(0) |= 0x2000;
        } else if (mStick.x > 0.0f) {
          field(0) |= 0x01000000;
        }
      }
      if (!(field(1) & 0x40000) && !(field(2) & 0x08000000)) {
        if (((const KartObjectProxy*)mProxy)->getInput().currentInputState.mButtons & 1) {
          field(0) |= 1;
        }
        KartInput& in1 = ((const KartObjectProxy*)mProxy)->getInput();
        u32 cur1 = in1.currentInputState.mButtons;
        u32 last1 = in1.lastInputState.mButtons;
        if ((u16)(cur1 & ~last1) & 1) {
          field(0) |= 0x100;
        }
        if (((const KartObjectProxy*)mProxy)->getInput().currentInputState.mButtons & 2) {
          field(0) |= 2;
        }
        if (!(mProxy->kartState()->field(4) & 0x10)) {
          if (((const KartObjectProxy*)mProxy)->getInput().currentInputState.mButtons & 8) {
            field(0) |= 4;
          }
          KartInput& in2 = ((const KartObjectProxy*)mProxy)->getInput();
          u32 cur2 = in2.currentInputState.mButtons;
          u32 last2 = in2.lastInputState.mButtons;
          if ((u16)(cur2 & ~last2) & 8) {
            field(0) |= 0x80;
          }
        }
      }
    }
    calcHandleStartBoost();
  } else if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceManager::spInstance, 1) != 0) {
    if (!(mProxy->kartState()->field(4) & 8)) {
      if (&((const KartObjectProxy*)mProxy)->getInput() != NULL) {
        mStick.x = ((const KartObjectProxy*)mProxy)->getInput().currentInputState.mStick.x;
      }
      if (((const KartObjectProxy*)mProxy)->getInput().currentInputState.mButtons & 1) {
        field(3) |= 0x100;
      } else {
        field(3) &= ~0x100;
      }
      if (on(104)) {
        f32 base = sChargeRateBase;
        f32 minRate = sChargeRateMin;
        f32 charge = mStartBoostCharge;
        f32 delta = base - minRate;
        mStartBoostCharge = charge + (base - delta * charge);
      } else {
        mStartBoostCharge *= sChargeFalloff;
      }
      if (0.0f > mStartBoostCharge) {
        mStartBoostCharge = 0.0f;
      } else if (1.0f < mStartBoostCharge) {
        mStartBoostCharge = 1.0f;
      }
      *(f32*)((u8*)mProxy->kartMove() + 0x224) = mStartBoostCharge * 10.0f;
    }
  }
}

// nonmatching (87.0%): https://decomp.me/scratch/hbr0m
void KartState::updateCollisions() {
  using namespace System;
  HitboxGroup** hgp;

  u32 flags0 = mProxy->kartStateReload()->field(0);
  s32 var_r28 = (flags0 >> 18) & 1;
  bool var_r27 = (flags0 & 0x60) != 0;
  KartObjectProxy* proxy = mProxy;
  proxy->kartState()->field(0) &= 0xFFFBE39F;

  if (mHwgTimer != 0) {
    mHwgTimer -= 1;
    _70 += 1;
    if (mHwgTimer == 0) {
      _70 = 0;
      field(3) &= ~0xA;
    }
  }

  s32 var_r25 = 0;
  mTop.z = 0.0f;
  mTop.y = 0.0f;
  mTop.x = 0.0f;
  s32 var_r24 = 0;

  KartCollide* collide = proxy->kartCollide();
  KartCollide** pcollide = &collide;
  if ((*pcollide)->someSoftWallTimer > 0) {
    if ((*pcollide)->someNonSoftWallTimer > 0) {
      f32 softTimer = (f32)(*pcollide)->someSoftWallTimer;
      f32 softRatio = (*pcollide)->suspBottomHeightSoftWall;
      f32 nonSoftRatio = (*pcollide)->suspBottomHeightNonSoftWall;
      f32 nonSoftTimer = (f32)(*pcollide)->someNonSoftWallTimer;
      if ((softRatio / softTimer) - (nonSoftRatio / nonSoftTimer) < sSoftWallHeightDiff) {
        var_r24 = 1;
      } else {
        field(3) &= 0xFFFFFFEF;
      }
    } else {
      var_r24 = 1;
    }
  }

  s32 var_r23 = 0;
  EGG::Vector3f accum;
  accum.z = 0.0f;
  s32 var_r22 = 0;
  s32 var_r19 = 0;
  accum.y = 0.0f;
  accum.x = 0.0f;
  while (var_r19 < (s32)proxy->getWheelCount()) {
    KartWheelPhysics* wheel = proxy->kartWheel(var_r19)->getPhysics();
    const KartCollisionInfo* colInfo = &wheel->getKartCollisionInfo();
    if (wheel->hasFloorCollision()) {
      mTop.x += colInfo->floorNrm.x;
      mTop.y += colInfo->floorNrm.y;
      mTop.z += colInfo->floorNrm.z;
      if (var_r25 == 0) {
        var_r25 = (colInfo->flags >> 3) & 1;
      }
      var_r23++;
    }
    if (var_r24 != 0 && (colInfo->flags & 0x200)) {
      var_r22++;
      accum.x += colInfo->softWallNrm.x;
      accum.y += colInfo->softWallNrm.y;
      accum.z += colInfo->softWallNrm.z;
    }
    var_r19++;
  }

  if (var_r23 > 0) {
    proxy->kartState()->field(0) |= 0x800;
    if (var_r23 == (s32)proxy->getWheelCount()) {
      proxy->kartState()->field(0) |= 0x1000;
    }
  }

  hgp = &proxy->kartPhysics()->mpHitboxGroup;
  KartCollisionInfo& ci = (*hgp)->getKartCollisionInfo();
  if (ci.flags & 1) {
    proxy->kartState()->field(0) |= 0x400;
    mTop.x += ci.floorNrm.x;
    mTop.y += ci.floorNrm.y;
    mTop.z += ci.floorNrm.z;
    if (var_r25 == 0) {
      var_r25 = (ci.flags >> 3) & 1;
    }
    if (proxy->kartState()->field(1) & 0x400) {
      const_cast<KartHalfPipe*>(proxy->kartHalfPipe())->end(true);
    }
  }

  s32 var_r24_2 = 0;
  if (var_r24 != 0 && (ci.flags & 0x200)) {
    var_r24_2 = 1;
    var_r22++;
    accum.x += ci.wallNrm.x;
    accum.y += ci.wallNrm.y;
    accum.z += ci.wallNrm.z;
  }

  s32 var_r4 = 0;
  if ((ci.flags & 0x80) && (mHalfpipeInvisibilityTimer > 0)) {
    var_r4 = 1;
  }
  mHalfpipeInvisibilityTimer -= 1;
  if (mHalfpipeInvisibilityTimer < 0) {
    mHalfpipeInvisibilityTimer = 0;
  }
  _a4 -= 1;
  if (_a4 < 0) {
    _a4 = 0;
  }

  u32 f = ci.flags;
  s32 var_r21 = 0;
  if ((f & 0x42) && var_r4 == 0) {
    if (f & 2) {
      proxy->kartState()->field(0) |= 0x40;
    }
    if (ci.flags & 0x40) {
      proxy->kartState()->field(0) |= 0x20;
    }
    if (!var_r27) {
      proxy->kartState()->field(0) |= 0x4000;
      if ((KartObjectProxy_getBodyKCLIntensity(proxy) == 0x1E) && (fn_1_80E0C(proxy) == 0)) {
        s32 var_r0 = 1;
        s32 var_r7 = 1;
        s32 var_r8 = 1;
        s32 var_r9 = 1;
        s32 var_r10 = 1;
        s32 var_r5;
        u32 f8 = proxy->kartState()->field(1);
        var_r5 = f8 & 0x102;
        if (var_r5 == 0) {
          var_r5 = proxy->kartState()->field(2) & 0x020C6000;
          if (var_r5 == 0) {
            var_r10 = 0;
          }
        }
        if (var_r10 == 0) {
          var_r5 = proxy->kartState()->field(0) & 0x10;
          if (var_r5 == 0) {
            var_r9 = 0;
          }
        }
        if (var_r9 == 0) {
          var_r5 = proxy->kartState()->field(4) & 0x80;
          if (var_r5 == 0) {
            var_r8 = 0;
          }
        }
        if (var_r8 == 0) {
          var_r5 = 0x80000019;
          if (!(f8 & 0x80000019)) {
            var_r7 = 0;
          }
        }
        if (var_r7 == 0) {
          var_r5 = proxy->kartState()->field(2);
          if (!(var_r5 & 0x0A008000)) {
            var_r0 = 0;
          }
        }
        if ((var_r0 == 0) && !(proxy->kartState()->field(4) & 8)) {
          KartObjectProxy_setDamageType(proxy, 1);
          onBattleWallHit(RaceManager::spInstance, proxy->getPlayerIdx());
          void* r4_6 = proxy->accessor()->kartSettings->gpStats;
          if (r4_6 != NULL) {
            *(s32*)((u8*)r4_6 + 0x10) += 1;
          }
        }
      }
    }
    _a4 = 2;
    _a8.x = ci.wallNrm.x;
    _a8.y = ci.wallNrm.y;
    _a8.z = ci.wallNrm.z;
    if (field(3) & 0x20) {
      _a8.x = _34.x;
      _a8.y = _34.y;
      _a8.z = _34.z;
    }
    if (!(*(u32*)((u8*)spInstance__Q24Kart17KartObjectManager + 0x28) & 0x20) && (mHwgTimer == 0) &&
        !(proxy->kartCollide()->surfaceFlags & 0x2000) &&
        (ci.movement.y > 1.0f)) {
      EGG::Vector3f sp20 = ci.movement;
      sp20.normalise();
      if ((((sp20.z * RKSystem_ey.z) + ((sp20.x * RKSystem_ey.x) + (sp20.y * RKSystem_ey.y))) > 0.8f) &&
          (((RKSystem_ey.z * ci.wallNrm.z) +
            ((RKSystem_ey.x * ci.wallNrm.x) + (RKSystem_ey.y * ci.wallNrm.y))) >
           0.85f)) {
        EGG::Vector3f v1 = sp20;
        EGG::Vector3f v2 = ci.wallNrm;
        v1.y = 0.0f;
        v2.y = 0.0f;
        if ((EGG::Vector3f::dot(v1, v2) < 0.0f) ||
            (proxy->kartCollide()->_68 >= 1.0f)) {
          ci.wallNrm.y = 0.0f;
          ci.wallNrm.normalise();
          _a8 = ci.wallNrm;
          accum = ci.wallNrm;
          accum.y = 0.0f;
          if (EGG::Mathf::sqrt(accum.squaredLength()) < 0.05f) {
            accum.x = sp20.x;
            accum.z = sp20.z;
            accum.y = 0.0f;
          }
          var_r21 = 1;
        }
      }
    }
  }

  if ((ci.flags & 4) && (field(1) & 0x200) &&
      !(proxy->kartCollide()->surfaceFlags & 0x10000)) {
    proxy->kartState()->field(1) |= 0x1000;
  }

  if ((var_r22 > 0) || (var_r21 != 0)) {
    field(3) |= 2;
    _34.x = accum.x;
    _34.y = accum.y;
    _34.z = accum.z;
    _34.normalise();
    s32 var_r27_2 = 0;
    if ((var_r22 > 0) && (PlayerPointers_isBike(proxy) == 1)) {
      var_r27_2 = 1;
    }
    if ((var_r22 > 0) && !(field(0) & 0x80000)) {
      field(3) |= 0x10;
    }
    if (var_r21 != 0) {
      field(3) |= 0x20;
    }
    if ((var_r24_2 != 0) || (var_r21 != 0) || (var_r27_2 != 0)) {
      field(3) |= 8;
      s32 hwg = sHwgDuration;
      mHwgTimer = hwg;
      if (var_r21 != 0) {
        mHwgTimer = hwg * 2;
      }
    }
  }

  field(0) &= 0xFFFF7FFF;
  field(1) &= 0xFFFFFFFB;
  _a6 -= 1;
  if (_a6 < 0) {
    _a6 = 0;
  }

  if ((var_r23 > 0) || (ci.flags & 1)) {
    mTop.normalise();
    u32 f0 = field(0) | 0x40000;
    u32 f3 = field(3) & 0xFFFFFFBF;
    _4c.x = mTop.x;
    _4c.y = mTop.y;
    _4c.z = mTop.z;
    field(0) = f0;
    field(3) = f3;
    if (!(proxy->kartState()->field(1) & 1)) {
      field(3) = f3 & ~0x880;
    }
    if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceManager::spInstance, 2) != 0) {
      if (!(proxy->kartCollide()->surfaceFlags & 0x20) &&
          (proxy->kartCollide()->surfaceFlags & 0x40)) {
        fn_1_80068(proxy, 8, 1, 1.0f);
      }
      if (!(proxy->kartCollide()->surfaceFlags & 0x80) &&
          (proxy->kartCollide()->surfaceFlags & 0x100)) {
        fn_1_80068(proxy, 4, 1, 1.0f);
      }
    }
    if ((proxy->kartState()->field(1) & 0x400) && !(proxy->kartState()->field(2) & 0x800000)) {
      const_cast<KartHalfPipe*>(proxy->kartHalfPipe())->end(true);
      if (!(proxy->kartState()->field(0) & 0x10)) {
        proxy->kartStateReload()->field(2) |= 0x80000000;
      }
    }
    if (var_r25 != 0) {
      _a6 = 3;
    }
    if ((s16)_a6 > 0) {
      field(1) |= 0x40000000;
    } else {
      field(1) &= 0xBFFFFFFF;
    }
    if (!(proxy->kartState()->field(0) & 0x40000000)) {
      field(1) &= 0xFFFFF7FF;
    }
    if (var_r28 == 0) {
      proxy->kartState()->field(0) |= 0x200;
      EGG::Vector3f* speed = playerPointers_getSpeed(proxy);
      f32 temp_f31 = (mTop.z * speed->z) + ((mTop.x * speed->x) + (mTop.y * speed->y));
      if (temp_f31 < -22.0f) {
        proxy->kartState()->field(2) |= 0x40000000;
        f32 var_f1 = fabsf(temp_f31 * sLandingImpactFactor);
        if (1.0f < var_f1) {
          var_f1 = 1.0f;
        }
        fn_1_80068(proxy, 2, 1, var_f1);
      }
      if (!(proxy->kartState()->field(0) & 0x10)) {
        if (temp_f31 < -7.0f) {
          proxy->kartStateReload()->field(2) |= 0x80000000;
        }
        CharacterActor_playLandingVoice(KartObjectProxy_getCharacterActor(proxy));
        if (mAirtime > 0x3C) {
          fn_1_80068(proxy, 2, 1, 1.0f);
        }
      }
    }
    if ((field(1) & 0x40) && (*(s16*)((u8*)proxy->kartJump() + 0x38) <= 0)) {
      PlayerSub10_endTrick(proxy->kartMove());
      KartDynamics* kdyn = proxy->kartDynamics();
      kdyn->_forceUpright = 1;
      proxy->kartMove()->jumpMut()->end();
    }
    mAirtime = 0;
  } else {
    if (var_r28 != 0) {
      proxy->kartState()->field(0) |= 0x800000;
    }
    u32 temp_r0_7 = mAirtime + 1;
    mAirtime = temp_r0_7;
    if (temp_r0_7 > 0x14) {
      proxy->kartState()->field(0) |= 0x8000;
      if (mAirtime == 0x14) {
        fn_1_80C90(proxy, 5, 0, 1);
      }
      f32 temp_f2 = playerPointers_getSpeed(proxy)->y;
      if ((temp_f2 - _7c) < 0.0f) {
        field(1) |= 4;
      }
      _7c = temp_f2;
    }
  }

  proxy->kartWheelPhysics(0);
  proxy->getPos();
}

void KartState::empty() {}

void KartState::resetGroundFlags() {
  field(1) &= 0xF7F7FDFF;
  field(2) &= 0xFFFFFBF7;
}

void KartState::calcStartBoost() {
  if (on(104)) {
    f32 base = sChargeRateBase;
    f32 delta = base - sChargeRateMin;
    delta *= mStartBoostCharge;
    mStartBoostCharge += base - delta;
  } else {
    mStartBoostCharge *= sChargeFalloff;
  }

  if (0.0f > mStartBoostCharge) {
    mStartBoostCharge = 0.0f;
  } else if (1.0f < mStartBoostCharge) {
    mStartBoostCharge = 1.0f;
  }

  *(f32*)((u8*)mProxy->kartMove() + 0x224) = mStartBoostCharge * 10.0f;
}

void KartState::calcHandleStartBoost() {
  using namespace System;
  if (RaceInfo_getCountdown(RaceManager::spInstance) != 0) {
    return;
  }
  if (!((const KartObjectProxy*)mProxy)->isCpu()) {
    CourseId courseId = RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    if (courseId != 0x22 && courseId != 0x23 && on(KART_FLAG_ACCELERATE)) {
      if (mStartBoostCharge > sStartBoostEntries[5].threshold) {
        mStartBoostIdx = -1;
      } else if (mStartBoostCharge > sStartBoostEntries[0].threshold) {
        for (u8 i = 1; i < 6; i++) {
          StartBoostEntry* e = &sStartBoostEntries[i];
          if (mStartBoostCharge > e[-1].threshold &&
              mStartBoostCharge <= e->threshold) {
            mStartBoostIdx = i;
            GpStats* gpStats = mProxy->accessor()->kartSettings->gpStats;
            if (gpStats != NULL) {
              *(u8*)gpStats = 1;
            }
            break;
          }
        }
      }
    }
  }
  handleStartBoost(mStartBoostIdx);
  field(3) &= ~0x100;
}

void KartState::handleStartBoost(s32 idx) {
  using namespace System;
  if (idx == -1) {
    ((KartBurnoutBase*)((u8*)mProxy->kartMove() + 0x264))->start();
    onRocketStartFail(RaceManager::spInstance);
    if (mProxy->kartState()->field(4) & 4) {
      fn_1_8140C(mProxy, 0x1c);
    }
  } else if (idx > 0) {
    PlayerSub10_applyStartBoost(mProxy->kartMove(), sStartBoostEntries[idx].count);
    onRocketStartSuccess(RaceManager::spInstance, idx);
    if (mProxy->kartState()->field(4) & 4) {
      fn_1_8140C(mProxy, 0x1b);
      KartNetSender* sender = mProxy->kartNetSender();
      *(u8*)((u8*)sender + 0x57) = idx;
    }
  } else {
    onRocketStartFail(RaceManager::spInstance);
  }
}

void KartState::applyStartBoost(s32 idx) {
  PlayerSub10_applyStartBoost(mProxy->kartMove(), sStartBoostEntries[idx].count);
}

void KartState::setCollisionFlag() {
  field(4) |= 0x20;
}

extern "C" void fn_1_85900(KartState* state) {
  state->field(4) &= ~0x20;
}

KartState::~KartState() {}
}