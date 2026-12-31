#include "field/KCollision.hpp"
#include "field/CollisionInfo.hpp"
#include "field/DrivableColInfo.hpp"

#include <rvl/mtx/mtx.h>

namespace Field {

void ColInfo::createDrivableColInfo() {
  DrivableColInfo* info = new DrivableColInfo;
  if (info != nullptr) {
    info->init();
  }
  this->drivableColInfo = info;
}

void ColInfo::transformInfo(const ColInfo& rhs, const EGG::Matrix34f& mtx, const EGG::Vector3f& vel) {
  ColInfo& mutRhs = const_cast<ColInfo&>(rhs);
  EGG::Vector3f& rhsLow = mutRhs.bboxLow;
  PSMTXMultVecSR(mtx.mtx, reinterpret_cast<const Vec*>(&rhsLow), reinterpret_cast<Vec*>(&rhsLow));
  EGG::Vector3f& rhsHigh = mutRhs.bboxHigh;
  PSMTXMultVecSR(mtx.mtx, reinterpret_cast<const Vec*>(&rhsHigh), reinterpret_cast<Vec*>(&rhsHigh));

  EGG::Vector3f low = rhsLow;
  nw4r::math::VEC3Minimize(&rhsLow, &low, &rhsHigh);
  nw4r::math::VEC3Maximize(&rhsHigh, &low, &rhsHigh);

  nw4r::math::VEC3Minimize(&this->bboxLow, &this->bboxLow, &rhsLow);
  nw4r::math::VEC3Maximize(&this->bboxHigh, &this->bboxHigh, &rhsHigh);

  bool updateFloorNrm;
  if (mutRhs.floorDist > this->floorDist) {
    this->floorDist = mutRhs.floorDist;
    updateFloorNrm = true;
  } else {
    updateFloorNrm = false;
  }
  if (updateFloorNrm) {
    PSMTXMultVecSR(mtx.mtx, reinterpret_cast<const Vec*>(&mutRhs.floorNrm), reinterpret_cast<Vec*>(&this->floorNrm));
  }

  bool updateWallNrm;
  if (mutRhs.wallDist > this->wallDist) {
    this->wallDist = mutRhs.wallDist;
    updateWallNrm = true;
  } else {
    updateWallNrm = false;
  }
  if (updateWallNrm) {
    PSMTXMultVecSR(mtx.mtx, reinterpret_cast<const Vec*>(&mutRhs.wallNrm), reinterpret_cast<Vec*>(&this->wallNrm));
  }

  this->updateFloorVelocity(mutRhs.floorDist, vel);

  if (mutRhs.colPerpendicularity > this->colPerpendicularity) {
    this->colPerpendicularity = mutRhs.colPerpendicularity;
  }
}

} // namespace Field
