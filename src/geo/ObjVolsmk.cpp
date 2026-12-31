// Volcano smoke. It starts and ends at times that depend on the engine class.

#include "geo/obj/ObjectEffect.hpp"

extern "C" void fn_1_27799C(ClipInfo* clipInfo);


enum EngineClass { ENGINE_CLASS_50CC, ENGINE_CLASS_100CC, ENGINE_CLASS_150CC };

class ObjVolsmk : public ObjectEffect {
public:
  ObjVolsmk(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjVolsmk() override {}

  void onStart() override;
  void update() override;

  void hideOnAllScreens() { ((ClipInfoView*)getClipInfo())->mClippedScreens |= 0x21212121; }

  EGG::Effect* mEffect; // 0xb0
  u32 mStartFrame;      // 0xb4
  u32 mEndFrame;        // 0xb8
};
static_assert(sizeof(ObjVolsmk) == 0xbc);

ObjVolsmk::ObjVolsmk(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x95\xf6\x89\xf3\x8a\xe2\x82\xcc\x89\x8c") {
  0.0f; // left over from a header function
  1.0f;
  mEffect = new EGG::Effect("rk_volsmkPre", 0);

  u8 startSetting = 1;
  u8 endSetting = 2;
  const System::RaceConfig::Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
  switch ((EngineClass)settings.mEngineClass) {
  case ENGINE_CLASS_100CC:
    startSetting = 3;
    endSetting = 4;
    break;
  case ENGINE_CLASS_50CC:
    startSetting = 5;
    endSetting = 6;
    break;
  }
  if (settings.mCourseId == System::BLOCK_PLAZA) {
    startSetting = 1;
    endSetting = 2;
  }
  mStartFrame = gobj.getSetting(startSetting) * 60;
  mEndFrame = mStartFrame + gobj.getSetting(endSetting) * 60;
}

void ObjVolsmk::onStart() { hideOnAllScreens(); }

void ObjVolsmk::update() {
  if (mStartFrame - 1 == System::RaceManager::spInstance->timer) {
    fn_1_27799C(getClipInfo());
  }
  if (mEndFrame + 1 == System::RaceManager::spInstance->timer) {
    hideOnAllScreens();
  }

  bool hidden = isHiddenOnAllScreens(this);
  bool active = System::RaceManager::spInstance->timer >= mStartFrame &&
                System::RaceManager::spInstance->timer < mEndFrame;
  if (active && !hidden) {
    mEffect->create();
    mEffect->setPos(mPosition);
  } else {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->calc();
  }

  if (mEndFrame == System::RaceManager::spInstance->timer && !hidden) {
    EGG::Effect effect("rk_volsmk1T", 0);
    effect.create();
    effect.setPos(mPosition);
    effect.calc();
  }
}
