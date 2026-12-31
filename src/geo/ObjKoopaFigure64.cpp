// Bowser statue of N64 Bowser's Castle. It breathes fire, either all the time or when a kart comes near.

#include "geo/ObjEffectSpawner.hpp"


extern const EGG::Vector3f lbl_802A4100; // zero

class ObjKoopaFigure64 : public ObjEffectSpawner {
public:
  ObjKoopaFigure64(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjKoopaFigure64() override;

  void onStart() override;
  void update() override;
  void loadCollision() override;
  void updateCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;

  void updateForTitle();
  void startFire() {
    mEffect->create();
    mEffect->setMtx(&getTransform());
    mEffect->setScale(mScale.y);
  }

  EGG::Effect* mEffect; // 0xb8
  f32 mNearDistanceSq;  // 0xbc
  bool mIsLarge;        // 0xc0
  bool mIsPeriodic;     // 0xc1, does not wait for karts
  s32 mStartFrame;      // 0xc4
  s32 mFrame;           // 0xc8, since the fire started
  s32 mFireDuration;    // 0xcc
  s32 mPauseDuration;   // 0xd0

  // Centre of the collision shape in front of the mouth
  static f32 sCollisionX;
  static f32 sCollisionY;
  static f32 sCollisionZ;
  static s32 sUnused;
};
static_assert(sizeof(ObjKoopaFigure64) == 0xd4);

f32 ObjKoopaFigure64::sCollisionX = 0.0f;
f32 ObjKoopaFigure64::sCollisionY = -280.0f;
f32 ObjKoopaFigure64::sCollisionZ = 4000.0f;
s32 ObjKoopaFigure64::sUnused = 60;

ObjKoopaFigure64::ObjKoopaFigure64(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjEffectSpawner(gobj, "\x83\x4e\x83\x62\x83\x70" "64") {
  0.0f; // left over from a header function
  1.0f;
  mNearDistanceSq = gobj.getSetting(0) * gobj.getSetting(0);
  mIsLarge = gobj.getSetting(1) == 1;
  mIsPeriodic = MapObjManager::spInstance->mIsOnline || MapObjManager::spInstance->mIsTimeTrial;
  mStartFrame = gobj.getSetting(2);
  if (mIsLarge) {
    mEffect = new EGG::Effect("rk_koopaFireL", 0);
  } else {
    mEffect = new EGG::Effect("rk_koopaFire", 0);
  }
}

void ObjKoopaFigure64::onStart() {
  if (mIsLarge) {
    resizeEntity(20.0f * getCollisionSizeX(), 0.0f);
  }
  mFireDuration = 300;
  mPauseDuration = 180;
  mFrame = mFireDuration + mPauseDuration;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    mFrame = 0;
  }
  if (mIsLarge) {
    disableCollision();
  }
  linkSound(0);
}

void ObjKoopaFigure64::update() {
  System::RaceConfig* config = System::RaceConfig::spInstance;
  if (config->mRaceScenario.mSettings.mCameraMode == System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    updateForTitle();
    return;
  }

  u32 timer = System::RaceManager::spInstance->timer;
  if (timer < mStartFrame) {
    return;
  }

  // Checks one kart per frame
  u8 playerIdx = timer % config->mRaceScenario.mPlayerCount;
  bool hidden = isHiddenOnAllScreens(this);
  bool restart;
  bool firing;
  bool pause;
  if (mIsPeriodic) {
    restart = mFrame == mFireDuration + mPauseDuration;
    firing = mFrame < mFireDuration;
    pause = mFrame >= mFireDuration && !restart;
  } else {
    const EGG::Vector3f& kartPos = Kart::KartObjectManager::spInstance->getObject(playerIdx)->getPos();
    f32 distanceX = mPosition.x - kartPos.x;
    f32 distanceZ = mPosition.z - kartPos.z;
    bool isNear = distanceX * distanceX + distanceZ * distanceZ <= mNearDistanceSq;
    bool isDone = mFrame == mFireDuration + mPauseDuration;
    restart = isNear && isDone;
    firing = mFrame < mFireDuration;
    pause = mFrame >= mFireDuration && !restart;
  }

  if (restart) {
    mFrame = 0;
    if (mIsLarge) {
      enableCollision();
    }
  }
  if (firing) {
    if (!hidden) {
      startFire();
    }
  } else if (pause) {
    if (mIsLarge) {
      disableCollision();
    }
    mEffect->fade();
  }
  if (hidden) {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->calc();
    holdSoundLimited(0x35d, 0.0f);
  }
  if (mFrame < mFireDuration + mPauseDuration) {
    mFrame++;
  }
}

void ObjKoopaFigure64::updateForTitle() {
  startFire();
  mEffect->calc();
  mFrame++;
  holdSoundLimited(0x35d, 0.0f);
}

void ObjKoopaFigure64::updateCollision() {
  EGG::Matrix34f rotation = getTransform();
  rotation(0, 3) = lbl_802A4100.x;
  rotation(1, 3) = lbl_802A4100.y;
  rotation(2, 3) = lbl_802A4100.z;

  EGG::Vector3f offset(sCollisionX, sCollisionY, sCollisionZ);
  EGG::Matrix34f offsetMtx;
  offsetMtx.makeIdentity();
  offsetMtx(0, 3) = offset.x;
  offsetMtx(1, 3) = offset.y;
  offsetMtx(2, 3) = offset.z;

  EGG::Matrix34f positionMtx;
  positionMtx.makeIdentity();
  positionMtx(0, 3) = mPosition.x;
  positionMtx(1, 3) = mPosition.y;
  positionMtx(2, 3) = mPosition.z;

  EGG::Matrix34f localMtx;
  rotation.multiplyTo(offsetMtx, localMtx);
  EGG::Matrix34f mtx;
  positionMtx.multiplyTo(localMtx, mtx);
  getCollision()->transform(mtx, mScale);
}

ObjKoopaFigure64::~ObjKoopaFigure64() {}

void ObjKoopaFigure64::loadCollision() {
  if (mIsLarge) {
    ObjectCollidable::loadCollision();
  }
}

KartReaction ObjKoopaFigure64::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                           ObjectReaction objectReaction, EGG::Vector3f& push) {
  push.setZero();
  return kartReaction;
}
