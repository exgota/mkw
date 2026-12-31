// Rock that floats in space and turns around its own axis.

#include "geo/ObjectCollidable.hpp"

extern const EGG::Vector3f lbl_802A4148; // unit vector along z


class ObjInseki : public ObjectCollidable {
public:
  explicit ObjInseki(const System::MapdataGeoObj& gobj);
  ~ObjInseki() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }

  f32 mTurnSpeed;                 // 0xb0, radians per frame
  f32 mAngle;                     // 0xb4, radians
  EGG::Matrix34f mStartRotation;  // 0xb8
};
static_assert(sizeof(ObjInseki) == 0xe8);

ObjInseki::ObjInseki(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  mTurnSpeed = 6.2831855f / gobj.getSetting(2);
  mStartRotation.makeR(getRotation());
}

ObjInseki::~ObjInseki() {}

void ObjInseki::onStart() { mAngle = mGobj->getSetting(3); mAngle *= 0.017453292f; }

void ObjInseki::update() {
  if (mGobj->getSetting(1) == 0) {
    mAngle -= mTurnSpeed;
  } else {
    mAngle += mTurnSpeed;
  }
  EGG::Matrix34f turn;
  turn.setAxisRotation(lbl_802A4148, mAngle);
  EGG::Matrix34f mtx;
  mStartRotation.multiplyTo(turn, mtx);
  setTransform(mtx);
}
