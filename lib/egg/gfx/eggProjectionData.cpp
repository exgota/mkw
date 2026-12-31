#define VEC3_DTOR_INLINE
#include <egg/gfx/eggCamera.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

/// Turns positions on the screen into positions in the world.
class ProjectionData {
public:
  virtual int vf_08();                               // 0x08
  virtual void vf_0c();                              // 0x0c
  virtual void vf_10();                              // 0x10
  virtual void vf_14();                              // 0x14, unProjectToXYPlane
  virtual void vf_18();                              // 0x18, unProjectToXZPlane
  virtual Vector3f vf_1c(const Vector2f& position);  // 0x1c, from the screen to view space
};

extern "C" {
Vector3f getUpVector__Q23EGG10BaseCameraFv(BaseCamera* camera);
Vector3f getRightVector__Q23EGG10BaseCameraFv(BaseCamera* camera);
Vector3f BaseCamera_getLookVector(BaseCamera* camera);

Vector3f ProjectionData_unProject(ProjectionData* self, BaseCamera* camera, const Vector2f& position) {
  Vector3f local = self->vf_1c(position);
  Vector3f up;
  Vector3f look;
  Vector3f right;
  up = getUpVector__Q23EGG10BaseCameraFv(camera);
  right = getRightVector__Q23EGG10BaseCameraFv(camera);
  look = BaseCamera_getLookVector(camera);

  Vector3f result = camera->getPosition();
  up *= local.y;
  look *= local.z;
  right *= local.x;
  result += up;
  result += right;
  result += look;
  return result;
}
}

} // namespace EGG
