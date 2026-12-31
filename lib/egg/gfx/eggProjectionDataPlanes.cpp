#define VEC3_DTOR_INLINE
#include <egg/gfx/eggCamera.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

class ProjectionData;
Vector3f subtract(const Vector3f& a, const Vector3f& b);

struct Vector3fAxisCopy : public Vector3f {
  inline void copyX(Vector3f& out) const { out.x = x; }
  inline void copyY(Vector3f& out) const { out.y = y; }
  inline void copyZ(Vector3f& out) const { out.z = z; }
};

extern "C" {
Vector3f ProjectionData_unProject(ProjectionData* self, BaseCamera* camera,
                                  const Vector2f& position);

Vector3f ProjectionData_unProjectToXYPlane(ProjectionData* self, BaseCamera* camera,
                                           const Vector2f& position, f32 z) {
  Vector3f p = ProjectionData_unProject(self, camera, position);
  Vector3f camPos = camera->getPosition();
  Vector3f diff = subtract(p, camPos);
  Vector3f vx, vz, vy;
  f32 t = z - p.z / diff.z;
  static_cast<Vector3fAxisCopy&>(p).copyX(vx);
  static_cast<Vector3fAxisCopy&>(p).copyY(vy);
  static_cast<Vector3fAxisCopy&>(p).copyZ(vz);
  p.z = z;
  p.x += t * diff.x;
  p.y += t * diff.y;
  Vector3f ret = p;
  return ret;
}

Vector3f ProjectionData_unProjectToXZPlane(ProjectionData* self, BaseCamera* camera,
                                           const Vector2f& position, f32 y) {
  Vector3f p = ProjectionData_unProject(self, camera, position);
  Vector3f camPos = camera->getPosition();
  Vector3f diff = subtract(p, camPos);
  Vector3f vx, vz, vy;
  f32 t = y - p.y / diff.y;
  static_cast<Vector3fAxisCopy&>(p).copyX(vx);
  static_cast<Vector3fAxisCopy&>(p).copyY(vy);
  static_cast<Vector3fAxisCopy&>(p).copyZ(vz);
  p.y = y;
  p.x += t * diff.x;
  p.z += t * diff.z;
  return p;
}
}

} // namespace EGG
