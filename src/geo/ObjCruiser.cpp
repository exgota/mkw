// The cruise ship in the background of a course, with its wake.

#include "geo/obj/ObjectEffect.hpp"

#include "model/AnmDirector.hpp"

#pragma opt_common_subs off


class ObjCruiser : public ObjectEffect {
public:
  ObjCruiser(const System::MapdataGeoObj& gobj, u32 unused);

  void onStart() override;
  void update() override;
  void loadAnimations() override;

  virtual void startAnimation();         // 0xec
  virtual u32 vff0() { return 1; }       // 0xf0

  ~ObjCruiser() override {}

  EGG::Effect* mEffect; // 0xb0
  u32 _b4;
};
static_assert(sizeof(ObjCruiser) == 0xb8);

ObjCruiser::ObjCruiser(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x83\x4e\x83\x8b\x81\x5b\x83\x55\x81\x5b") {
  0.0f; // left over from a header function
  mEffect = new EGG::Effect("rk_cruiser", 0);
}

inline void ObjCruiser::loadAnimations() {
  const char* names[1] = {"cruiser"};
  AnmType types[1] = {ANM_TYPE_CHR};
  linkAnimations(names, types, 1, nullptr);
}

void ObjCruiser::onStart() {
  startAnimation();
  mEffect->create();
  mEffect->setMtx(&getTransform());
}

void ObjCruiser::startAnimation() { mModel->getAnmDirector()->play(0, 0.0f, 1.0f); }

void ObjCruiser::update() {
  bool hidden = isHiddenOnAllScreens(this);
  if (!hidden && !mEffect->isAlive()) {
    mEffect->create();
    mEffect->setMtx(&getTransform());
  } else if (hidden) {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->calc();
  }
}
