// Adapted from the CC0 EGG sources in doldecomp/ogws.

#define VEC3_DTOR_INLINE
#include "eggController.hpp"

extern "C" const f32 lbl_80388AD0; // -0.25f
extern "C" const f32 lbl_80388AD4; // 0.25f
extern "C" const f32 lbl_80388AD8; // -0.5f
extern "C" const f32 lbl_80388ADC; // 0.5f
extern "C" const f32 lbl_80388AE0; // 0.0f
extern "C" const f32 lbl_80388AE4;
extern "C" const f32 lbl_80388AE8; // 1.0f
extern "C" const f32 lbl_80388AEC; // -1.0f
extern "C" EGG::Vector3f Vector3f_cross(const EGG::Vector3f& lhs,
                                        const EGG::Vector3f& rhs);

namespace EGG {

Vector3f negate(const Vector3f& v);

u32 CoreStatus::getFSStickButton() const {
  u32 buttons = 0;

  f32 sx = ex_status.fs.stick.x;
  if (!(lbl_80388AD0 < sx && sx < lbl_80388AD4)) {
    if (sx <= lbl_80388AD8) {
      buttons = 0;
      buttons |= 0x40000;
    } else if (sx >= lbl_80388ADC) {
      buttons = 0;
      buttons |= 0x80000;
    }
  }

  f32 sy = ex_status.fs.stick.y;
  if (!(lbl_80388AD0 < sy && sy < lbl_80388AD4)) {
    if (sy <= lbl_80388AD8) {
      buttons &= ~0x10000;
      buttons |= 0x20000;
    } else if (sy >= lbl_80388ADC) {
      buttons &= ~0x20000;
      buttons |= 0x10000;
    }
  }

  return buttons;
}

#pragma auto_inline off
CoreController::CoreController() : mDeviceFlags(0), mRumbleMgr(nullptr) {
  mFSStickHold = 0;
  mFSStickTrig = 0;
  mFSStickRelease = 0;

  sceneReset();
  mDeviceFlags = 0;
}

#pragma auto_inline reset
#pragma auto_inline off
void CoreController::sceneReset() {
  mAccelPrev.x = lbl_80388AE0;
  mAccelPrev.y = lbl_80388AE0;
  mAccelPrev.z = lbl_80388AE0;
  mDpdPosPrev.x = lbl_80388AE0;
  mDpdPosPrev.y = lbl_80388AE0;
  mIdleFrames = 0;

  mPostureMtxPrev.makeIdentity();
  mPostureMtx.makeIdentity();

  mStableFrame = 10;
  mStableMag = lbl_80388AE4;

  mStableAccel.x = lbl_80388AE0;
  mStableAccel.y = lbl_80388AE0;
  mStableAccel.z = lbl_80388AE0;
  mStableFlags = 0;
  mStableTimer[0] = mStableTimer[1] = mStableTimer[2] = 0;

  mSimpleRumblePattern = 0;
  mSimpleRumbleFrame = 0;
  mEnableSimpleRumble = 0;
  mSimpleRumbleSize = 32;
  mSimpleRumbleIndex = mSimpleRumbleSize - 1;

  stopRumbleMgr();
}
#pragma auto_inline reset

#pragma auto_inline off
Vector2f CoreController::getDpdPos() const {
  return Vector2f(mCoreStatus[0].pos.x, mCoreStatus[0].pos.y);
}
#pragma auto_inline reset

#pragma auto_inline off
void CoreController::stopRumbleMgr() {
  if (mRumbleMgr != nullptr) {
    mRumbleMgr->stop();
  }
}
#pragma auto_inline reset

#pragma always_inline on
void CoreController::calc_posture_matrix(Matrix34f& postureMtx,
                                         bool checkStable) {
  if (checkStable && (mStableFlags & 7) != 7) {
    return;
  }

  Vector3f acc = negate(getAccel());

  Vector3f vy = acc;
  vy.normalise();

  Vector3f vz(lbl_80388AE0, lbl_80388AE0, lbl_80388AE8);
  Vector3f vx(lbl_80388AE8, lbl_80388AE0, lbl_80388AE0);

  Vector3f bx, by, bz;
  mPostureMtxPrev.getBase(0, bx);
  mPostureMtxPrev.getBase(1, by);
  mPostureMtxPrev.getBase(2, bz);

  Vector3f vz_n(lbl_80388AE0, lbl_80388AE0, lbl_80388AEC);
  Vector3f vx_n(lbl_80388AEC, lbl_80388AE0, lbl_80388AE0);

  if (vz.dot(bz) < vz_n.dot(bz)) {
    vz = vz_n;
  }

  if (vx.dot(bx) < vx_n.dot(bx)) {
    vx = vx_n;
  }

  f32 dotX = vy.dot(vx);
  f32 absX = dotX > lbl_80388AE0 ? dotX : -dotX;
  f32 dotZ = vy.dot(vz);
  f32 absZ = dotZ > lbl_80388AE0 ? dotZ : -dotZ;
  if (absZ < absX) {
    vx = Vector3f_cross(vy, vz);
    vx.normalise();
    vz = Vector3f_cross(vx, vy);
    vz.normalise();
  } else {
    vz = Vector3f_cross(vx, vy);
    vz.normalise();
    vx = Vector3f_cross(vy, vz);
    vx.normalise();
  }

  postureMtx.setBase(0, vx);
  postureMtx.setBase(1, vy);
  postureMtx.setBase(2, vz);
}

#pragma always_inline reset

#pragma auto_inline off
Vector3f negate(const Vector3f& v) { return Vector3f(-v.x, -v.y, -v.z); }
#pragma auto_inline reset

#pragma auto_inline off
Vector3f CoreController::getAccel() const { return mCoreStatus[0].getAccel(); }

Vector3f CoreStatus::getAccel() const { return Vector3f(acc.x, acc.y, acc.z); }
#pragma auto_inline reset

} // namespace EGG

extern "C" {
#pragma explicit_zero_data on
__declspec(section ".sdata2") extern const float lbl_80388AD0 = -0.25f;
__declspec(section ".sdata2") extern const float lbl_80388AD4 = 0.25f;
__declspec(section ".sdata2") extern const float lbl_80388AD8 = -0.5f;
__declspec(section ".sdata2") extern const float lbl_80388ADC = 0.5f;
__declspec(section ".sdata2") extern const float lbl_80388AE0 = 0.0f;
__declspec(section ".sdata2") extern const float lbl_80388AE4 = 0.12999999523162842f;
__declspec(section ".sdata2") extern const float lbl_80388AE8 = 1.0f;
__declspec(section ".sdata2") extern const float lbl_80388AEC = -1.0f;
__declspec(section ".sdata2") extern const unsigned int lbl_80388AF0[1] = {0x3C23D70A};
__declspec(section ".sdata2") extern const unsigned int lbl_80388AF4[1] = {0x3D4CCCCD};
#pragma explicit_zero_data reset
}
