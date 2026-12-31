// Steam that comes out of the ground, all the time or in turns with a pause.

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"


class ObjSteam : public ObjectCollidable {
public:
  enum State { STATE_PAUSE, STATE_STEAM };

  explicit ObjSteam(const System::MapdataGeoObj& gobj);
  ~ObjSteam() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadAnimations() override {}
  void loadCollision() override {}

  void initPause();
  void calcPause();
  void calcSteam();
  void showSteam();
  void hideSteam();

  s32 mState;           // 0xb0
  s32 mPauseFrames;     // 0xb4
  s32 mSteamFrames;     // 0xb8
  EGG::Effect* mEffect; // 0xbc
};
static_assert(sizeof(ObjSteam) == 0xc0);

ObjSteam::ObjSteam(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  1.0f;
  mEffect = new EGG::Effect("rk_steam", 0);
}

ObjSteam::~ObjSteam() {}

void ObjSteam::onStart() {
  initPause();
  mState = STATE_PAUSE;
  showSteam();
  loadSound();
  linkSound(0);
}

void ObjSteam::initPause() {
  if (mGobj->getSetting(1) == 0) {
    mPauseFrames = mGobj->getSetting(2);
  } else {
    mPauseFrames = mGobj->getSetting(1);
  }
}

void ObjSteam::update() {
  switch (mState) {
  case STATE_PAUSE:
    calcPause();
    break;
  case STATE_STEAM:
    calcSteam();
    break;
  }
}

void ObjSteam::calcPause() {
  hideSteam();
  mPauseFrames--;
  if (mPauseFrames < 0) {
    mState = STATE_STEAM;
    mSteamFrames = mGobj->getSetting(3);
  }
}

void ObjSteam::calcSteam() {
  if (!isHiddenOnAllScreens(this)) {
    showSteam();
  }
  if (mGobj->getSetting(2) != 0) {
    mSteamFrames--;
    if (mSteamFrames < 0) {
      mState = STATE_PAUSE;
      mPauseFrames = mGobj->getSetting(2);
    }
    holdSoundLimited(0x2a5, 0.0f);
  }
}

void ObjSteam::showSteam() {
  mEffect->create();
  mEffect->setMtx(&getTransform());
  mEffect->calc();
}

void ObjSteam::hideSteam() { mEffect->fade(); }
