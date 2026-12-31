#include "ObjSunDSManager.hpp"

extern "C" int strcmp(const char* a, const char* b);

using namespace Objects;

ObjSunDSManager::ObjSunDSManager() {
  0.0f; // left over from a header function
  s32 count = MapObjManager::spInstance->getManagedObjectCount();
  for (int i = 0; i < count; i++) {
    if (strcmp(MapObjManager::spInstance->getManagedObject(i)->getName(), "FireSnake") == 0) {
      mProjectileCount++;
    }
  }

  int snakeIdx = 0;
  for (int i = 0; i < count; i++) {
    Object* object = MapObjManager::spInstance->getManagedObject(i);
    const char* name = object->getName();
    if (strcmp(name, "FireSnake") == 0) {
      if (snakeIdx == 0) {
        mProjectiles = new MapObjProjectile*[mProjectileCount];
        mProjectiles[snakeIdx] = (MapObjProjectile*)object;
      } else {
        mProjectiles[snakeIdx] = (MapObjProjectile*)object;
      }
      snakeIdx++;
    } else if (strcmp(name, "sunDS") == 0) {
      mShooter = (MapObjShooter*)object;
    }
  }
  mPointToProjectile = new s16[mShooter->mRail->mPointCount];
}

ObjSunDSManager::~ObjSunDSManager() {
  delete[] mProjectiles;
  mProjectiles = nullptr;
  mShooter = nullptr;
}
