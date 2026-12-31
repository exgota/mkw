#include "geo/MapObjSniper.hpp"

#include "field/RailManager.hpp"

extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f lbl_802A4148; // unit vector along z


namespace Objects {

MapObjSniper::MapObjSniper()
    : ObjectCollidable("MapObjSniper", lbl_802A4100, lbl_802A4148, EGG::Vector3f((0.0f, 1.0f), 1.0f, 1.0f), 0) {} // 0.0f is left over from a header function

MapObjSniper::~MapObjSniper() {}

void MapObjSniper::onStart() {
  for (int i = 0; i < mShooter->mRail->mPointCount; i++) {
    mPointToProjectile[i] = -1;
  }
  for (int i = 0; i < mProjectileCount; i++) {
    mPointToProjectile[mProjectiles[i]->mPointIdx] = i;
  }
  for (int i = 0; i < mProjectileCount; i++) {
    Field::Rail* rail = Field::RailManager::sInstance->getRail(mShooter->mRail->mRailIdx);
    mProjectiles[i]->setStart(rail->getPointPos(mProjectiles[i]->mPointIdx));
  }
}

void MapObjSniper::update() {
  s32 pointIdx = mShooter->getShotPoint();
  if (pointIdx != -1) {
    mProjectiles[mPointToProjectile[pointIdx]]->shoot();
  }
}

} // namespace Objects
