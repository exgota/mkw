#define EGG_VECTOR3F_DESTRUCTOR
#include "geo/course/ObjItembox.hpp"

#include "geo/course/CourseRace.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "field/VectorDivide.hpp"
#include "item/ItemManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "sound/ObjectActor.hpp"

extern EGG::Vector3f VEC_INFINITY;

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f RKSystem_ey;

/// Starts a rumble pattern of the player's controller.
void fn_1_80068(Kart::KartObjectProxy* kart, int id, bool replace, f32 strength);
/// Starts an effect that nothing has to keep track of.
void createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f(const char* name, const EGG::Matrix34f& mtx);
/// Makes a sound actor play for the player who hit the object.
void fn_1_1FC9F4(Audio::RaceActor* actor, Kart::KartObjectProxy* kart);
}

static f32 sMaxScale = 1.2f;
static f32 sMaxHeight = 45.0f;
static s16 sGrowTime = 12;
static s16 sSettleTime = 6;
static s16 sCollisionTime = 10;
static s16 sLongRespawnTime = 900;
static s16 sMediumRespawnTime = 600;

static EGG::Vector3f sBoxOffset(0.0f, 180.0f, 0.0f);

inline EGG::Vector3f::~Vector3f() {}

static inline bool isBattle() {
  System::RaceConfig::Settings::GameMode mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  return mode == System::RaceConfig::Settings::GAMEMODE_BATTLE || mode == System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE || mode == System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

ObjItembox::ObjItembox(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj), mBoxState(BOX_STATE_ACTIVE), mHasNoShadow(gobj.getSetting(3)) {
  setScale(0.9f, 0.9f, 0.9f);
  EGG::Vector3f position = Vec3_add(mPosition, sBoxOffset);
  EGG::Vector3f offset = Vec3_scale(RKSystem_ey, gobj.getSetting(6));
  setPosition(Vec3_add(position, offset));
  mType = 1;
  mRandomTime = System::RaceManager::spInstance->random2->nextU32(180);

  if (isBattle() && System::RaceConfig::spInstance->mRaceScenario.mHudCount != 1) {
    mHasNoShadow = 1;
  }

  mTimer = 0;
  s16 respawnType = gobj.getSetting(5);
  if (respawnType == 4 || respawnType == 5) {
    mRespawnTime = sMediumRespawnTime;
  } else if (respawnType == 6) {
    mRespawnTime = sLongRespawnTime;
  } else {
    mRespawnTime = 150;
  }
}

ObjItembox::ObjItembox(const EGG::Vector3f& position)
    : ObjectCollidable("itembox", position, RKSystem_ex, EGG::Vector3f(1.0f, 1.0f, 1.0f), 0) {
  setScale(0.9f, 0.9f, 0.9f);
  setPosition(Vec3_add(mPosition, sBoxOffset));
  mType = 1;
  mRandomTime = System::RaceManager::spInstance->random2->nextU32(180);
  mTimer = 0;
  mRespawnTime = 150;
}

static inline void setTranslation(EGG::Matrix34f& mtx, const EGG::Vector3f& translation) {
  mtx(0, 3) = translation.x;
  mtx(1, 3) = translation.y;
  mtx(2, 3) = translation.z;
}

void ObjItembox::update() {
  switch (mBoxState) {
  case BOX_STATE_TAKEN:
    if (mRespawnTime <= mTimer++) {
      mTimer = 0;
      mBoxState = BOX_STATE_ACTIVE;
    } else {
      setVisible(false);
      disableCollision();
    }
    break;
  case BOX_STATE_ACTIVE:
    mTimer++;

    // Pops up, a bit too large at first
    f32 height = 0.0f;
    f32 scale = 1.0f;
    if (mTimer <= sGrowTime + sSettleTime) {
      if (mTimer <= sGrowTime) {
        scale = 0.01f + (sMaxScale + -sMaxScale * (mTimer - sGrowTime) * (mTimer - sGrowTime) /
                                         ((sGrowTime - 1.0f) * (sGrowTime - 1.0f)));
        height = sMaxHeight + -sMaxHeight * (mTimer - sGrowTime) * (mTimer - sGrowTime) /
                                  ((sGrowTime - 5.0f) * (sGrowTime - 5.0f));
      } else {
        scale = 0.01f + (sMaxScale + -(sMaxScale - 1.0f) * (mTimer - sGrowTime) * (mTimer - sGrowTime) /
                                         (sSettleTime * sSettleTime));
        height = sMaxHeight +
                 -sMaxHeight * (mTimer - sGrowTime) * (mTimer - sGrowTime) / (sSettleTime * sSettleTime);
      }
      if (height < 0.0f) {
        height = 0.0f;
      }
    }

    EGG::Matrix34f& mtx = MapObjManager::spInstance->mMatrices[managerIdx % 4];
    setTranslation(mtx, Vec3_add(mPosition, Vec3_fromScale(RKSystem_ey, height)));
    scale = 0.9f * scale;
    if (mModel) {
      mModel->setMtx(mtx);
      mModel->setScale(EGG::Vector3f(scale, scale, scale));
    }
    if (mShadowModel) {
      setTranslation(mtx, mPosition);
      mtx(1, 0) *= 4.0f;
      mtx(1, 1) *= 4.0f;
      mtx(1, 2) *= 4.0f;
      mShadowModel->setMtx(mtx);
      mtx(1, 0) *= 0.25f;
      mtx(1, 1) *= 0.25f;
      mtx(1, 2) *= 0.25f;
      mShadowModel->setScale(EGG::Vector3f(scale, scale, scale));
    }
    setVisible(true);

    if (sCollisionTime <= mTimer) {
      enableCollision();
    } else {
      disableCollision();
    }
    break;
  }
}

/// Some boxes stop the roulette early.
static inline bool isShortRoulette(u16 respawnType) {
  return respawnType == 2 || respawnType == 3 || respawnType == 4;
}

static inline void startRoulette(Kart::KartObjectProxy* kart, s16 humanBoxType, s16 cpuBoxType, s16 respawnType) {
  Item::ItemManager::spInstance->getPlayer(kart->getPlayerIdx())
      ->startRoulette((u16)humanBoxType, (u16)cpuBoxType, isShortRoulette(respawnType));
}

KartReaction ObjItembox::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (mBoxState != BOX_STATE_TAKEN) {
    const System::MapdataGeoObj* gobj = getGobj();
    if (kart) {
      fn_1_80068(kart, 0x13, true, 1.0f);
      if (gobj) {
        startRoulette(kart, gobj->getSetting(1), gobj->getSetting(2), gobj->getSetting(5));
      } else {
        Item::ItemManager::spInstance->getPlayer(kart->getPlayerIdx())->startRoulette(0, 0, false);
      }
      fn_1_1FC9F4((Audio::RaceActor*)mSound, kart);
      startSoundLimited(0xf4, 0.0f);

      PlayerEffectsView* effects = getPlayerEffects(kart->getPlayerIdx());
      effects->mHasHitItembox = true;
      effects->mItemboxPosition = mPosition;
    } else {
      startSoundLimited(0xf4, 0.0f);
      if (!isHiddenOnAllScreens(this)) {
        EGG::Matrix34f mtx;
        mtx.makeIdentity();
        setTranslation(mtx, mPosition);
        if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
          createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f("rk_itemBox", mtx);
        } else {
          createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f("rk_itemBoxS", mtx);
        }
      }
    }

    mTimer = 0;
    mBoxState = BOX_STATE_TAKEN;
    disableCollision();
    ((RaceManagerView*)System::RaceManager::spInstance)->addMissionItemboxHit();
  }
  return kartReaction;
}

ObjFItembox::ObjFItembox(const System::MapdataGeoObj& gobj) : ObjItembox(gobj), mFirstPoint(gobj.getSetting(4)) {}

inline void ObjFItembox::setSpeedOfPoint() {
  u16 speed = mRail->getCurPoint().settings[0];
  if (speed != 0) {
    mRail->setSpeed(speed);
  }
}

void ObjFItembox::onStart() {
  mRail->init(mFirstPoint, 0.0f);
  setSpeedOfPoint();
  setPosition(Vec3_add(mRail->getCurPos(), sBoxOffset));
  linkSound(0);
}

void ObjFItembox::update() {
  ObjItembox::update();

  if (mRail->getCurPoint().settings[1] == 1) {
    // The end of the way: breaks and starts again
    EGG::Vector3f push = lbl_802A4100;
    onCollision(nullptr, KART_REACTION_NONE, OBJECT_REACTION_NONE, push);
    mRail->init(0, 0.0f);
    setSpeedOfPoint();
  } else {
    mRail->calc();
    setSpeedOfPoint();
  }
  setPosition(Vec3_add(mRail->getCurPos(), sBoxOffset));
}

ObjSItembox::ObjSItembox(const System::MapdataGeoObj& gobj) : ObjItembox(gobj), mGroundTypes(0) {
  mGround.createDrivableColInfo();
  mRide = mGround.drivableColInfo;
}

void ObjSItembox::onStart() {
  mStartPosition = mPosition;
  mRide->init();

  while (0.0f < mPosition.y) {
    f32 radius = getCollisionSizeX();
    if (Field::CourseModel::spInstance->checkSphereFullPush(mPosition, VEC_INFINITY, 0x6cebdfff, &mGround,
                                                            &mGroundTypes, radius, 0)) {
      setPosition(VEC3_sub(mPosition, mGround.tangentOff));
      switch ((s32)mRide->areItemsAllowed()) {
      case false:
        mRide->setDistanceCalcBit();
        break;
      case true:
        mRide->calcDistance(mPosition);
        break;
      }
      break;
    }
    setPosition(VEC3_sub(mPosition, Vec3_scale(RKSystem_ey, 50.0f)));
  }
  linkSound(0);
}

void ObjSItembox::update() {
  ObjItembox::update();

  u32 flags = mRide->flags;
  if (flags & Field::DrivableColInfo::FLAG_HAS_DRIVABLE) {
    if (flags & Field::DrivableColInfo::FLAG_CARRY) {
      mRide->updatePosition(mRidePosition);
    }
    if (mRide->flags & Field::DrivableColInfo::FLAG_CARRY_AND_TURN) {
      mRide->updatePositionAndDirection(mRidePosition, mRideDirection);
    }
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::THWOMP_DESERT) {
      mRidePosition.x = mStartPosition.x;
      mRidePosition.z = mStartPosition.z;
      mRide->distance = mRidePosition;
    }
    EGG::Vector3f position = Vec3_add(mRidePosition, sBoxOffset);
    EGG::Vector3f offset = Vec3_scale(RKSystem_ey, mGobj->getSetting(6));
    setPosition(Vec3_add(position, offset));
  }
}
