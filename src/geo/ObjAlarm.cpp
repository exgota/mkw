#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"

#pragma opt_common_subs off

class ObjAlarm : public ObjectCollidable {
public:
  explicit ObjAlarm(const System::MapdataGeoObj& gobj);
  ~ObjAlarm() override;

  void onStart() override;
  void unusedEmpty();
  void update() override;
  void updateEffect();
  u32 getPropertiesBitfield() override { return 1; }

  void updateAlarm() {
    if (!isHiddenOnAllScreens(this)) {
      mAlarm->create();
      updateMatrix();
      mAlarm->setMtx(&mTransform);
      mAlarm->calc();
    } else {
      mAlarm->fade();
    }
  }

  u32 unkB0;
  EGG::Effect* mAlarm;
};

static_assert(sizeof(ObjAlarm) == 0xb8);

ObjAlarm::ObjAlarm(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, nullptr) {
  mAlarm = new EGG::Effect("rk_alarm", 0);
}

ObjAlarm::~ObjAlarm() {}
void ObjAlarm::onStart() {}
void ObjAlarm::unusedEmpty() {}
void ObjAlarm::update() { updateAlarm(); }
void ObjAlarm::updateEffect() { updateAlarm(); }
