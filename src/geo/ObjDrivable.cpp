#include "geo/ObjDrivable.hpp"

#include "geo/BoxColManager.hpp"
#include "geo2/ObjDrivableManager.hpp"

namespace GeoObj {

ObjDrivable::ObjDrivable(const System::MapdataGeoObj& gobj, const char* debugName)
    : Object(gobj, debugName) {
  // Never used, but its constant is in the original
  f32 zero = 0.0f;

  mType = 2;
}

ObjDrivable::ObjDrivable(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                         const EGG::Vector3f& scale)
    : Object(objId, position, rotation, scale) {
  mType = 2;
}

ObjDrivable::ObjDrivable(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                         const EGG::Vector3f& scale, u32 unused)
    : Object(name, position, rotation, scale, unused) {
  mType = 2;
}

void ObjDrivable::init() {
  loadClipInfo();
  loadModels();
  loadAnimations();
  loadCollision();
  initCollision();
  registerBoxColUnit(getCollisionDiameter());
  ObjDrivableManager::spInstance->push(this);
}

void ObjDrivable::registerBoxColUnit(f32 radius) {
  mEntity = BoxColManager::spInstance->insertDrivable(&getPosition(), false, this, radius, 0.0f);
}

void ObjDrivable::updateModel() {
  if (mDirtyFlags & (DIRTY_POSITION | DIRTY_ROTATION)) {
    updateMatrix();
  }
  if (mDirtyFlags & DIRTY_MATRIX) {
    mDirtyFlags &= ~DIRTY_MATRIX;
    updateModelMatrix();
    updateShadow();
  }
  if (mDirtyFlags & DIRTY_SCALE) {
    mDirtyFlags &= ~DIRTY_SCALE;
    updateModelScale();
    updateShadowScale();
  }
}

} // namespace GeoObj
