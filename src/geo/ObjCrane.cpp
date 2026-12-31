// Swinging crane. Class layout and most names from Pulsar (Objects/KCL/ExternalKCL/Crane.hpp).
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>

#include "geo/ObjExternKcl.hpp"

extern "C" const EGG::Vector3f RKSystem_ex;
extern "C" const EGG::Vector3f RKSystem_ey;

class ObjCrane : public GeoObj::ObjExternKcl {
public:
  explicit ObjCrane(const System::MapdataGeoObj& gobj);
  virtual ~ObjCrane() {}

  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual f32 getMoveRange() { return mAmplitudeX; }

private:
  EGG::Vector3f mStartPosition; // 0x104
  EGG::Vector3f mStartRotation; // 0x110
  EGG::Vector3f mStartScale;    // 0x11c
  s16 mTimeX;                   // 0x128
  s16 mTimeY;                   // 0x12a
  s16 mPeriodX;                 // 0x12c
  s16 mPeriodY;                 // 0x12e
  s16 mAmplitudeX;              // 0x130
  s16 mAmplitudeY;              // 0x132
  f32 mFrequencyX;              // 0x134
  f32 mFrequencyY;              // 0x138
};

ObjCrane::ObjCrane(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mStartPosition(mPosition), mStartRotation(getRotation()), mStartScale(mScale),
      mTimeX(gobj.getSetting(3)), mTimeY(0), mPeriodX(gobj.getSetting(1)), mPeriodY(gobj.getSetting(4)),
      mAmplitudeX(gobj.getSetting(2)), mAmplitudeY(gobj.getSetting(5)) {
  0.0f;
  if (mPeriodX < 2) {
    mPeriodX = 2;
  }
  if (mPeriodY < 2) {
    mPeriodY = 2;
  }
  mFrequencyX = 6.2831855f / mPeriodX;
  mFrequencyY = 6.2831855f / mPeriodY;
}

void ObjCrane::update() {
  EGG::Vector3f previous = mPosition;

  EGG::Vector3f directionX = Vec3_scale(RKSystem_ex, EGG::Mathf::cos(mFrequencyX * mTimeX));
  EGG::Vector3f offsetX = Vec3_scale(directionX, mAmplitudeX);
  EGG::Vector3f directionY = Vec3_scale(RKSystem_ey, EGG::Mathf::cos(mFrequencyY * mTimeY));
  EGG::Vector3f offsetY = Vec3_scale(directionY, mAmplitudeY);
  EGG::Vector3f offset = Vec3_add(offsetX, offsetY);
  EGG::Vector3f rotated = getTransform().multVector33(offset);
  setPosition(Vec3_add(mStartPosition, rotated));

  if (mTimeY++ > mPeriodY) {
    mTimeY = 0;
  }
  if (mTimeX++ > mPeriodX) {
    mTimeX = 0;
  }

  if ((mTimeX > 0 && mTimeX < mPeriodX / 2 - 10) || (mTimeX > mPeriodX / 2 && mTimeX < mPeriodX - 10)) {
    holdSoundLimited(0x2a0, 0.0f);
  }
  if (mTimeX == mPeriodX / 2 - 10 || mTimeX == mPeriodX - 10) {
    startSoundLimited(0x2a1, 0.0f);
  }

  setVelocity(VEC3_sub(mPosition, previous));
}
