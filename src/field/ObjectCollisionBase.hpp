// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionBase.hh
#pragma once

#define VEC3_DTOR_INLINE
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

// Existing unmangled symbols in StaticR/system/CourseMap (0x805147D4..0x805148A0)
extern "C" {
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
}

namespace Field {

struct GJKState {
  ~GJKState();

  s32 mFlags;
  s32 mIdx;
  s32 mMask;
  s32 mCandidateMask;
  EGG::Vector3f mMinDiffPts[4];
  EGG::Vector3f mSupport1[4];
  EGG::Vector3f mSupport2[4];
  f32 mScales[16][4];
};

class ObjectCollisionBase {
public:
  virtual ~ObjectCollisionBase() {}
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) = 0;
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed) = 0;
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const = 0;
  virtual f32 getBoundingRadius() const = 0;

  bool check(ObjectCollisionBase& rhs, EGG::Vector3f& distance);

  const EGG::Vector3f& getClosestPoint() const { return mClosestPoint; }

protected:
  bool enclosesOrigin(const GJKState& state, s32 idx);
  void findNearestEnclosingSimplex(GJKState& state, EGG::Vector3f& v);
  bool getNearestSimplex(GJKState& state, EGG::Vector3f& v);
  void getNearestPoint(const GJKState& state, s32 idx, EGG::Vector3f& v0, EGG::Vector3f& v1);
  bool isValidSimplex(const GJKState& state, s32 idx);
  bool inSimplex(const GJKState& state, const EGG::Vector3f& v);
  bool isValidSimplex2(const GJKState& state, s32 idx);
  void calcSimplex(GJKState& state);
  void getNearestPoint(const GJKState& state, s32 idx, EGG::Vector3f& v);

  EGG::Vector3f mClosestPoint; // 0x04
  EGG::Vector3f mVelocity;     // 0x10
};

} // namespace Field
