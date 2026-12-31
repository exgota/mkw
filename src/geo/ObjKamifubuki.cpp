// Confetti at the award ceremony. A second effect takes over for the last scene.

#include "geo/obj/ObjectEffect.hpp"

#pragma opt_common_subs off

/// Progress of the award ceremony.
struct AwardSceneView {
  u8 _00[0x25];
  bool mIsStarted; // 0x25
  u8 _26[2];
  s32 mSceneIdx;   // 0x28
};

extern AwardSceneView* spInstance__17RKAwardDemoCamera;


class ObjKamifubuki : public ObjectEffect {
public:
  ObjKamifubuki(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjKamifubuki() override {}

  void onStart() override;
  void update() override;

  EGG::Effect* mEffect; // 0xb0
  EGG::Effect* mLastEffect; // 0xb4
};
static_assert(sizeof(ObjKamifubuki) == 0xb8);

ObjKamifubuki::ObjKamifubuki(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x83\x66\x83\x82\x8e\x86\x82\xd3\x82\xd4\x82\xab") {
  0.0f; // left over from a header function
  mEffect = new EGG::Effect("rk_kamifubuki", 0);
  mLastEffect = new EGG::Effect("rk_kamifubukiLast", 0);
}

void ObjKamifubuki::onStart() {}

void ObjKamifubuki::update() {
  if (spInstance__17RKAwardDemoCamera->mSceneIdx < 1) {
    if (spInstance__17RKAwardDemoCamera->mIsStarted) {
      mEffect->create();
    }
    mEffect->setPos(mPosition);
    mEffect->calc();
  } else {
    mEffect->fade();
    mLastEffect->create();
    mLastEffect->setPos(mPosition);
    mLastEffect->calc();
  }
}
