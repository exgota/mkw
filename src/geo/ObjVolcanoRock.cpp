// Rocks that sway on the lava of Grumble Volcano. Class layout and most names from Pulsar (Objects/KCL/ExternalKCL/VolcanoRock1.hpp).
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>

#include "geo/ObjExternKcl.hpp"

extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" const EGG::Vector3f lbl_802A4148; // unit vector along z

class ObjVolcanoRock1 : public GeoObj::ObjExternKcl {
public:
  explicit ObjVolcanoRock1(const System::MapdataGeoObj& gobj);
  virtual ~ObjVolcanoRock1() {}

  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return mUsesSecondModel ? "VolcanoRock2" : "VolcanoRock1"; }
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset) {
    mTransformAt.makeRT(mStartRotation, calcPosition(System::RaceManager::spInstance->timer - timeOffset));
    return mTransformAt;
  }
  virtual f32 getMoveRange() { return 2000.0f + mAmplitudeZ; }

private:
  EGG::Vector3f calcPosition(u32 time);

  EGG::Vector3f mStartPosition; // 0x104
  EGG::Vector3f mStartRotation; // 0x110
  EGG::Vector3f mStartScale;    // 0x11c
  s16 mTimeShiftZ;              // 0x128
  s16 mPeriodZ;                 // 0x12a
  s16 mPeriodY;                 // 0x12c
  s16 mAmplitudeZ;              // 0x12e
  s16 mAmplitudeY;              // 0x130
  f32 mFrequencyZ;              // 0x134
  f32 mFrequencyY;              // 0x138
  bool mUsesSecondModel;           // 0x13c
  EGG::Matrix34f mTransformAt;  // 0x140
};

ObjVolcanoRock1::ObjVolcanoRock1(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mStartPosition(mPosition), mStartRotation(getRotation()), mStartScale(mScale),
      mTimeShiftZ(gobj.getSetting(3)), mPeriodZ(gobj.getSetting(1)), mPeriodY(gobj.getSetting(4)),
      mAmplitudeZ(gobj.getSetting(2)), mAmplitudeY(gobj.getSetting(5)), mUsesSecondModel(gobj.getSetting(0) == 1) {
  0.0f;
  if (mPeriodZ < 2) {
    mPeriodZ = 2;
  }
  if (mPeriodY < 2) {
    mPeriodY = 2;
  }
  mFrequencyZ = 6.2831855f / mPeriodZ;
  mFrequencyY = 6.2831855f / mPeriodY;
  setPosition(calcPosition(0));
}

void ObjVolcanoRock1::update() {
  EGG::Vector3f previous = mPosition;
  setPosition(calcPosition(System::RaceManager::spInstance->timer));
  setVelocity(VEC3_sub(mPosition, previous));
}

__declspec(noinline) EGG::Vector3f ObjVolcanoRock1::calcPosition(u32 time) {
  f32 timeZ = (s32)(time + mTimeShiftZ) % mPeriodZ;
  f32 timeY = (s32)time % mPeriodY;
  if (0.0f == timeZ || timeZ == mPeriodZ / 2) {
    startSoundLimited(0x2d4, 0.0f);
  }
  EGG::Vector3f directionZ = Vec3_scale(lbl_802A4148, EGG::Mathf::cos(mFrequencyZ * timeZ));
  EGG::Vector3f offsetZ = Vec3_scale(directionZ, mAmplitudeZ);
  EGG::Vector3f directionY = Vec3_scale(RKSystem_ey, EGG::Mathf::cos(mFrequencyY * timeY));
  EGG::Vector3f offsetY = Vec3_scale(directionY, mAmplitudeY);
  EGG::Vector3f offset = Vec3_add(offsetZ, offsetY);
  EGG::Vector3f rotated = getTransform().multVector33(offset);
  return Vec3_add(mStartPosition, rotated);
}
