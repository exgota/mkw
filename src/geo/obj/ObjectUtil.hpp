/// Helpers shared by the course objects at 0x806AE000..0x806EBFFF.
#pragma once

#include "field/ObjectCollisionBase.hpp"
#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceManager.hpp"

#include <nw4r/math/mathArithmetic.hpp>
#include <nw4r/math/mathTriangular.hpp>


// Strings of the inline functions in nw4r/math, one copy for the whole module.
extern const char lbl_1_data_2B00[]; // "FSqrt: Input is out of the domain."
extern const char lbl_1_data_2B24[]; // "arithmetic.h"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
void VWarning(const char* file, int line, const char* format, ...);
f32 FrSqrt(f32 x);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
/// One column of a 3x4 matrix: 0 right, 1 up, 2 forward, 3 position.
EGG::Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const EGG::Matrix34f& mtx, s32 column);
/// Shakes the controller of the player that hit an object.
void fn_1_800C4(Kart::KartObjectProxy* kart, bool strong);
/// Position on a parabola after `frame` frames: v * t - a * t^2 / 2.
f32 calcParabola__7ObjectsFUlff(f32 speed, u32 frame, f32 accel);
/// Rotation matrix with the given up axis and a forward axis close to `forward`.
void makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& forward, const EGG::Vector3f& up, EGG::Matrix34f& mtx);
/// Rotation matrix that looks along `forward`.
void makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& forward, EGG::Matrix34f& mtx);
/// Turns `v` around `axis`, angle in radians.
void rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& axis, EGG::Vector3f& v, f32 angle);
/// Row of the hit tables (item state) for a player.
s16 getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(Kart::KartObjectProxy* kart);
}

/// How each object reacts to each player or item state (GeoHitTable*.bin).
struct HitTable {
  u8 _00[0xc];
  s16** mRows;  // 0x0c
  s16* mRemap;  // 0x10, object id to row

  s16 get(u16 objId, s16 state) const { return mRows[mRemap[objId]][state]; }
};

/// Only the start of the race mode, for missions that count object hits.
struct MissionModeView {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual BOOL countsHit(u16 objId);

  u32 _04;
  s32 mHits; // 0x08
};

struct MissionRaceView {
  u8 _00[0x10];
  MissionModeView* mMode; // 0x10

  /// In the "hit the objects" mission, counts a hit on an object.
  void onObjectHit(u16 objId) {
    System::RaceConfig* config = System::RaceConfig::spInstance;
    if (config->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        *(const u16*)((const u8*)config + 0xb9e) == 5) {
      MissionModeView* mode = mMode;
      if (objId < 1 || mode->countsHit(objId)) {
        mode->mHits++;
      }
    }
  }
};

inline void countMissionHit(Object* object) {
  u16 objId = object->getId();
  ((MissionRaceView*)System::RaceManager::spInstance)->onObjectHit(objId);
}

inline f32 sinDeg(f32 degrees) { return nw4r::math::SinFIdx(0.7111111f * degrees); }
inline f32 cosDeg(f32 degrees) { return nw4r::math::CosFIdx(0.7111111f * degrees); }

/// Square root with the range check of the debug library.
inline f32 checkedSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

inline void setColumn(EGG::Matrix34f& mtx, s32 column, const EGG::Vector3f& v) {
  mtx.mtx[0][column] = v.x;
  mtx.mtx[1][column] = v.y;
  mtx.mtx[2][column] = v.z;
}

// Unused constants that the original functions still reserved a table pointer for.
inline void useFirstConstants() {
  f32 zero = 0.0f;
  f32 one = 1.0f;
}

inline void assign(EGG::Vector3f& to, const nw4r::math::VEC3& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

/// One axis of the current matrix: 0 right, 1 up, 2 forward, 3 position.
inline EGG::Vector3f getAxis(Object* object, s32 column) {
  object->updateMatrix();
  return getColumn__5FieldFRCQ23EGG9Matrix34fi(object->mTransform, column);
}

inline AnmHolder* getAnm(Object* object, AnmType type) {
  return object->mModel->getAnmDirector()->getActive(type);
}
