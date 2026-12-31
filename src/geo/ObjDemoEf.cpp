// Fireworks behind the award ceremony, from 22 seconds on.

#include "geo/obj/ObjectEffect.hpp"

#pragma opt_common_subs off


class ObjDemoEf : public ObjectEffect {
public:
  ObjDemoEf(const System::MapdataGeoObj& gobj, u32 unused);
  ~ObjDemoEf() override {}

  void onStart() override;
  void update() override;

  EGG::Effect* mEffect; // 0xb0
};
static_assert(sizeof(ObjDemoEf) == 0xb4);

ObjDemoEf::ObjDemoEf(const System::MapdataGeoObj& gobj, u32 unused)
    : ObjectEffect(gobj, "\x83\x66\x83\x82\x89\xd4\x89\xce") {
  0.0f; // left over from a header function
  mEffect = new EGG::Effect("rk_demoHanabi", 14);
  loadSound();
}

void ObjDemoEf::onStart() { linkSound(0); }

void ObjDemoEf::update() {
  if (System::RaceManager::spInstance->timer >= 1320) {
    mEffect->create();
    mEffect->setPos(mPosition);
    mEffect->calc();
    holdSoundLimited(0x215, 0.0f);
  }
}
