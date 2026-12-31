// Torch. The first one owns the flame effect, the others show copies of it.

#include "geo/obj/ObjectEffect.hpp"


class ObjTaimatsu : public ObjectEffect {
public:
  ObjTaimatsu(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjTaimatsu() override;

  void onStart() override;
  void update() override;

  EGG::EffectCreator* mCopy; // 0xb0
  u8 mIdx;                   // 0xb4

  static EGG::Effect* sEffect;
  static u8 sCount;
};
static_assert(sizeof(ObjTaimatsu) == 0xb8);

EGG::Effect* ObjTaimatsu::sEffect;
u8 ObjTaimatsu::sCount;

ObjTaimatsu::ObjTaimatsu(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x8f\xbc\x96\xbe") {
  0.0f; // left over from a header function
  1.0f;
  mIdx = sCount;
  sCount++;
  if (!sEffect) {
    s32 screenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
    if (screenCount == 1) {
      sEffect = new EGG::Effect("rk_taimatsu", 0);
    } else {
      sEffect = new EGG::Effect("rk_taimatsuS", 0);
    }
  } else {
    mCopy = new EGG::EffectCreator(sEffect);
  }
  loadSound();
}

ObjTaimatsu::~ObjTaimatsu() {
  if (sEffect) {
    delete sEffect;
    sEffect = nullptr;
  }
  sCount = 0;
}

void ObjTaimatsu::onStart() {
  linkSound(0);
  if (mIdx == 0) {
    sEffect->create();
  } else {
    mCopy->create();
  }
}

void ObjTaimatsu::update() {
  bool hidden = isHiddenOnAllScreens(this);
  if (mIdx == 0) {
    sEffect->setPos(mPosition);
    sEffect->calc();
  } else {
    if (!hidden) {
      mCopy->create();
    } else {
      mCopy->fade();
    }
    mCopy->setPos(mPosition);
    mCopy->calc();
  }
  holdSoundLimited(0x1d8, 0.0f);
}
