#include "geo/ObjExternKcl.hpp"

#include <stdio.h>

#include <egg/math/eggMath.hpp>

#include "field/CollisionEntries.hpp"
#include "system/RaceManager.hpp"
#include "system/ResourceManager.hpp"

namespace GeoObj {

ObjExternKcl::ObjExternKcl(const System::MapdataGeoObj& gobj, const char* debugName)
    : ObjDrivable(gobj, debugName), mMatrixFrame(-2000), mScaleFrame(-2000) {
  // Never used, but its constant is in the original
  f32 zero = 0.0f;
}

ObjExternKcl::ObjExternKcl(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                           const EGG::Vector3f& scale)
    : ObjDrivable(objId, position, rotation, scale), mMatrixFrame(-2000), mScaleFrame(-2000) {}

ObjExternKcl::ObjExternKcl(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                           const EGG::Vector3f& scale, u32 unused)
    : ObjDrivable(name, position, rotation, scale, unused), mMatrixFrame(-2000), mScaleFrame(-2000) {}

void ObjExternKcl::loadCollision() {
  char path[0x80];
  snprintf(path, sizeof(path), "%s.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (!file) {
    snprintf(path, sizeof(path), "%s.kcl", getBrresName());
    file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  }
  mColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
}

void ObjExternKcl::initCollision() {
  EGG::Matrix34f mtx;
  mtx.copyFrom(getTransformAt(0));
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  mColMgr->setScale(getScaleYAt(0));

  EGG::Vector3f high;
  EGG::Vector3f low;
  Field::ObjColManager::kclHighWorld(high, *mColMgr);
  Field::ObjColManager::kclLowWorld(low, *mColMgr);
  EGG::Vector3f sum = Vec3_add(high, low);
  mCenter = Vec3_div(sum, 2.0f);
  f32 sizeX = __fabsf(high.x - low.x);
  f32 sizeZ = __fabsf(high.z - low.z);
  mRadius = (sizeX > sizeZ ? sizeX : sizeZ) / 2.0f;
}

void ObjExternKcl::updateCollisionMatrix(u32 timeOffset) {
  // Never used, but its constant is in the original
  f32 scale = 1.0f;

  if (mMatrixFrame != System::RaceManager::spInstance->timer - timeOffset) {
    EGG::Matrix34f mtx;
    mtx.copyFrom(timeOffset == 0 ? getTransform() : getTransformAt(timeOffset));
    EGG::Matrix34f mtxInv;
    mtx.inverseTo(mtxInv);
    mColMgr->setMtx(mtx, mtxInv);
  }
  mMatrixFrame = System::RaceManager::spInstance->timer - timeOffset;
}

void ObjExternKcl::updateCollisionScale(u32 timeOffset) {
  if (mScaleFrame != System::RaceManager::spInstance->timer - timeOffset) {
    mColMgr->setScale(timeOffset == 0 ? mScale.y : getScaleYAt(timeOffset));
  }
  mScaleFrame = System::RaceManager::spInstance->timer - timeOffset;
}

bool ObjExternKcl::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                           Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  if (!isEnabledPush(typeMask, typeMaskOut)) {
    return false;
  }

  Field::DrivableColInfo* objInfo = colInfo->drivableColInfo;
  updateCollisionMatrix(start);
  updateCollisionScale(start);

  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      if (mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }

  return mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
         onHitPush(typeMask, typeMaskOut);
}

bool ObjExternKcl::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                           Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  if (!isEnabledPush(typeMask, typeMaskOut)) {
    return false;
  }

  Field::DrivableColInfo* objInfo = colInfo->drivableColInfo;
  updateCollisionMatrix(start);
  updateCollisionScale(start);

  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      if (mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }

  return mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) &&
         onHitPush(typeMask, typeMaskOut);
}

} // namespace GeoObj
