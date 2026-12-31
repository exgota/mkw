// Waterfalls and lava falls, which are only an effect.

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"


class ObjFall : public ObjectCollidable {
public:
  enum {
    OBJECT_ID_BASIN_A = 0x2cb,
    OBJECT_ID_BASIN_B = 0x2cc,
    OBJECT_ID_BASIN_C = 0x2cd,
    OBJECT_ID_RIDGE = 0x2d9,
    OBJECT_ID_YOSHI = 0x2da,
    OBJECT_ID_VOLCANO = 0x2de,
    OBJECT_ID_DK = 0x2f3,
  };

  explicit ObjFall(const System::MapdataGeoObj& gobj);
  ~ObjFall() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }

  void updateEffect();

  u32 _b0;
  EGG::Effect* mEffect; // 0xb4
  bool mIsEnabled;      // 0xb8, some falls are left out in multiplayer
};

ObjFall::ObjFall(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  1.0f;
  mIsEnabled = true;
  if (getId() == OBJECT_ID_VOLCANO || getId() == OBJECT_ID_DK) {
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
      mIsEnabled = false;
    }
  }
  if (mIsEnabled) {
    switch (getId()) {
    case OBJECT_ID_BASIN_A:
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
        mEffect = new EGG::Effect("rk_fallbasinAS", 0);
      } else {
        mEffect = new EGG::Effect("rk_fallbasinA", 0);
      }
      break;
    case OBJECT_ID_BASIN_B:
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
        mEffect = new EGG::Effect("rk_fallbasinBS", 0);
      } else {
        mEffect = new EGG::Effect("rk_fallbasinB", 0);
      }
      break;
    case OBJECT_ID_BASIN_C:
      mEffect = new EGG::Effect("rk_fallbasinC", 0);
      break;
    case OBJECT_ID_RIDGE:
      mEffect = new EGG::Effect("rk_ridgeFall", 0);
      break;
    case OBJECT_ID_YOSHI:
      switch (gobj.getSetting(0)) {
      case 0:
        mEffect = new EGG::Effect("rk_yoshiFallsA", 0);
        break;
      case 1:
        mEffect = new EGG::Effect("rk_yoshiFallsB", 0);
        break;
      case 2:
        mEffect = new EGG::Effect("rk_yoshiFallsC", 0);
        break;
      }
      break;
    case OBJECT_ID_VOLCANO:
      mEffect = new EGG::Effect("rk_volfall", 0);
      break;
    case OBJECT_ID_DK:
      mEffect = new EGG::Effect("rk_64DKfalls", 0);
      break;
    }
  }
}

ObjFall::~ObjFall() {}

void ObjFall::onStart() {}

void ObjFall::update() { updateEffect(); }

void ObjFall::updateEffect() {
  if (mIsEnabled) {
    if (!isHiddenOnAllScreens(this)) {
      mEffect->create();
      mEffect->setMtx(&getTransform());
      mEffect->calc();
    } else {
      mEffect->fade();
    }
  }
}
