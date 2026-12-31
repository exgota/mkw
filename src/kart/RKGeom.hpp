#pragma once

#include <rk_types.h>

#include <decomp.h>

#include "egg/math/eggVector.hpp"

extern "C" bool VEC3_perpInPlane(EGG::Vector3f&, const EGG::Vector3f&,
                                  const EGG::Vector3f&, bool);

class RKPlane {
public:
  RKPlane(const EGG::Vector3f& pos, const EGG::Vector3f& normal);
  RKPlane();
  virtual ~RKPlane() {}

  bool set(const EGG::Vector3f& pos, const EGG::Vector3f& normal);
  bool isBehind(const EGG::Vector3f& pos) const;
  f32 calcIntersectT(const EGG::Vector3f& a, const EGG::Vector3f& b) const;
  void calcLerp(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b, f32 t) const;
  bool intersectSegment(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b);

  EGG::Vector3f normal;
  f32 dist;
};

namespace RKGeom {
void projUnit(EGG::Vector3f&, const EGG::Vector3f &v0, const EGG::Vector3f &v1);
void rejUnit(EGG::Vector3f& dst, const EGG::Vector3f &v0, const EGG::Vector3f &v1);
void projAndRej(EGG::Vector3f& proj, EGG::Vector3f& rej, const EGG::Vector3f &v0, const EGG::Vector3f &v1);

// template maybe?
void f32_interpolate(f32 t, f32& dst, const f32& f1, const f32& f2);
void vec_interpolate(f32 t, EGG::Vector3f& dst, const EGG::Vector3f& f1, const EGG::Vector3f& f2);
}
