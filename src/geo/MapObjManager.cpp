// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/ObjectsMgr.hpp
#define VEC3_DTOR_INLINE
#include "field/VectorUtil.hpp"

#include "geo/MapObjManager.hpp"

#include <egg/core/eggHeap.hpp>

#include "battle/CoinManager.hpp"
#include "geo/BoxColManager.hpp"
#include "geo/MapObjectMarkers.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/course/ObjVeniceNami.hpp"
#include "geo2/ObjDrivableManager.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartState.hpp"
#include "system/MiiManager.hpp"
#include "system/RaceConfig.hpp"

class BalloonManager;

struct MiiRenderManager {
  u8 _00[0x10];
  EGG::Heap* mHeap;
};

struct RKSystemStub {
  u8 _00[0x54];
  struct SceneManager {
    u8 _00[0xc];
    void* mCurrentScene;
  }* mSceneManager;
};

extern "C" {
extern BalloonManager* lbl_1_bss_7068;
extern MiiRenderManager* lbl_1_bss_5710;

void somethingcoinsorballoons();  // creates the balloon manager
void fn_1_359490();

void fn_1_359624(BalloonManager* manager);
void fn_1_359778(BalloonManager* manager);
void fn_1_359894(BalloonManager* manager);

void destroyHeap__Q26System9GameSceneFPQ23EGG4Heap(void* scene, EGG::Heap* heap);
EGG::Vector3f fn_1_6316C(Field::ObjectCollisionBase* collision);
}

extern RKSystemStub* spInstance__Q26System8RKSystem;
extern const EGG::Vector3f lbl_802A4100; // zero

MapObjManager* MapObjManager::spInstance;

static f32 sKillPlaneDepth = 260.0f;

void MapObjManager::init() {
  for (u16 i = 0; i < mAll.mCount; i++) {
    if (mAll.mObjects[i]) {
      mAll.mObjects[i]->onStart();
      mAll.mObjects[i]->updateModel();
    }
  }

  GeoObj::ObjDrivableManager::spInstance->initObjs();
  if (lbl_1_bss_7068) {
    fn_1_359624(lbl_1_bss_7068);
  }
  if (Battle::CoinManager::spInstance) {
    Battle::CoinManager::spInstance->init();
  }
  if (MapObjectMarkers::spInstance) {
    MapObjectMarkers::spInstance->init();
  }
}

MapObjManager::MapObjManager() {
  mObjFlow = new Field::ObjectParameter("ObjFlow.bin");
  mHitTableItem = new GeoHitTableItem();
  mHitTableItemObj = new GeoHitTableItemObj();
  mHitTableKart = new GeoHitTableKart();
  mHitTableKartObj = new GeoHitTableKartObj();

  mIsOnline = System::RaceConfig::spInstance->mRaceScenario.mSettings.getGameMode() >= System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS;
  mIsTimeTrial = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == 2 ||
                 System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == 5;

  System::CourseId course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  if ((System::DAISY_CIRCUIT <= course && course <= System::MOONVIEW_HIGHWAY) || course == System::GALAXY_COLOSSEUM ||
      course == 0x33 || course == System::DS_DESERT_HILLS || course == System::GBA_SHY_GUY_BEACH) {
    mManagedObjects = new ManagedObjects();
  } else {
    mManagedObjects = nullptr;
  }

  mAll.mObjects = new Object*[MAX_OBJECTS];
  mUpdated.mObjects = new Object*[MAX_OBJECTS];
  mProperty8.mObjects = new Object*[MAX_OBJECTS];
  mSolid.mObjects = new Object*[MAX_OBJECTS];
  mDebugDrawn.mObjects = new Object*[MAX_OBJECTS];
  _40 = new Object*[MAX_OBJECTS];
  mCollisionSpeeds = new EGG::Vector3f[MAX_OBJECTS];
  mKartReactions = new u32[MAX_OBJECTS];

  for (s32 i = 0; i < 4; i++) {
    mAngles[i] = i * 45;
  }
}

MapObjManager::~MapObjManager() {
  for (u16 i = 0; i < mAll.mCount; i++) {
    if (mAll.mObjects[i]) {
      delete mAll.mObjects[i];
      mAll.mObjects[i] = nullptr;
    }
  }
  if (mManagedObjects) {
    delete mManagedObjects;
    mManagedObjects = nullptr;
  }
  if (mMiiRandomParam) {
    delete mMiiRandomParam;
    mMiiRandomParam = nullptr;
  }
}

MapObjManager* MapObjManager::createInstance() {
  if (!spInstance) {
    spInstance = new MapObjManager();
    GeoObj::ObjDrivableManager::createInstance();
    somethingcoinsorballoons();
    Battle::CoinManager::createInstance();
    spInstance->createObjects(true);
    destroyHeap__Q26System9GameSceneFPQ23EGG4Heap(spInstance__Q26System8RKSystem->mSceneManager->mCurrentScene, lbl_1_bss_5710->mHeap);
    spInstance->createObjects(false);
    MapObjectMarkers::createInstance();
  }
  return spInstance;
}

void MapObjManager::destroyInstance() {
  if (spInstance) {
    delete spInstance;
    spInstance = nullptr;
  }
  GeoObj::ObjDrivableManager::destroyInstance();
  fn_1_359490();
  Battle::CoinManager::destroyInstance();
  MapObjectMarkers::destroyInstance();
}

void MapObjManager::drawDebug() {
  for (u16 i = 0; i < mDebugDrawn.mCount; i++) {
    if (mDebugDrawn.mObjects[i]) {
      mDebugDrawn.mObjects[i]->drawDebug();
    }
  }
}

void MapObjManager::update() {
  for (s32 i = 0; i < 4; i++) {
    mAngles[i] = 1.0f + mAngles[i];
    if (mAngles[i] > 180.0f) {
      mAngles[i] = 0.0f;
    }
    f32 angle = 2.0f * mAngles[i];
    angle *= 3.1415927f;
    angle /= 180.0f;
    EGG::Vector3f rotation;
    rotation.set(angle, 0.0f, angle);
    mMatrices[i].makeRT(rotation, lbl_802A4100);
  }

  for (s32 i = 0; i < mUpdated.mCount; i++) {
    if (mUpdated.mObjects[i]) {
      mUpdated.mObjects[i]->update();
    }
  }
  for (s32 i = 0; i < mUpdated.mCount; i++) {
    if (mUpdated.mObjects[i]) {
      mUpdated.mObjects[i]->updateModel();
    }
  }

  GeoObj::ObjDrivableManager::spInstance->update();
  if (lbl_1_bss_7068) {
    fn_1_359778(lbl_1_bss_7068);
  }
  if (Battle::CoinManager::spInstance) {
    Battle::CoinManager::spInstance->update();
  }
  if (MapObjectMarkers::spInstance) {
    MapObjectMarkers::spInstance->update();
  }
}

void MapObjManager::updateBattle() {
  if (lbl_1_bss_7068) {
    fn_1_359894(lbl_1_bss_7068);
  }
  if (Battle::CoinManager::spInstance) {
    Battle::CoinManager::spInstance->calc();
  }
}

/// The next object that the last BoxColManager search found
static inline ObjectCollidable* nextObject() {
  return static_cast<ObjectCollidable*>(BoxColManager::spInstance->nextObject());
}

s32 MapObjManager::checkKartCollision(Kart::KartObjectProxy* kart, Field::ObjectCollisionBase* kartCollision) {
  s32 count = 0;
  ObjectCollidable* object;
  while ((object = nextObject()) != nullptr) {
    if (kart->kartState()->on(88) && !object->isSolid()) {
      continue;
    }
    if (!object->getCollision()) {
      continue;
    }

    object->updateCollision();
    if (!object->checkCollision(kartCollision, mCollisionSpeeds[count])) {
      continue;
    }

    s32 column = getHitTableColumn(kart);
    KartReaction kartReaction = static_cast<KartReaction>(mHitTableKart->getReaction(object->getId(), column));
    ObjectReaction objectReaction =
        static_cast<ObjectReaction>(mHitTableKartObj->getReaction(object->getId(), column));
    object->beforeKartCollision(kart, kartReaction, objectReaction);
    mKartReactions[count] = object->onCollision(kart, kartReaction, objectReaction, mCollisionSpeeds[count]);

    if (!kart->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      bool isWall = true;
      s32 reaction = mKartReactions[count];
      if (reaction != 8 && reaction != 0x1a) {
        isWall = false;
      }
      if (isWall) {
        object->onWallCollision(kart, mCollisionSpeeds[count]);
      } else {
        object->onNormalCollision(kart);
      }
    }

    object->_a8 = true;
    _40[count] = object;
    if (mCollisionSpeeds[count].y < 0.0f) {
      mCollisionSpeeds[count].y = 0.0f;
    }
    count++;
  }
  mHitCount = count;
  return count;
}

s32 MapObjManager::checkItemCollision(Item::ItemObj* item, const EGG::Vector3f& position, f32 radius) {
  mSphere.set(position, radius);

  s32 count = 0;
  ObjectCollidable* object;
  while ((object = nextObject()) != nullptr) {
    if (!object->getCollision()) {
      continue;
    }

    ItemReaction itemReaction = static_cast<ItemReaction>(mHitTableItem->getReaction(object->getId(), item->mObjId));
    ObjectReaction objectReaction =
        static_cast<ObjectReaction>(mHitTableItemObj->getReaction(object->getId(), item->mObjId));
    if (objectReaction == OBJECT_REACTION_NONE || itemReaction == ITEM_REACTION_7) {
      if (itemReaction == ITEM_REACTION_NONE || itemReaction == ITEM_REACTION_7 || (item->mFlags78 & 1)) {
        continue;
      }
    } else if (itemReaction == ITEM_REACTION_BOUNCE && (item->mFlags78 & 1)) {
      continue;
    }

    object->updateCollision();
    if (!mSphere.check(*object->getCollision(), mCollisionSpeeds[count])) {
      continue;
    }

    object->beforeItemCollision(item, itemReaction, objectReaction);
    if (!item || !item->isLoose()) {
      mKartReactions[count] = object->onItemCollision(item, itemReaction, objectReaction, mCollisionSpeeds[count]);
    }
    _40[count] = object;
    count++;
  }
  mHitCount = count;
  return count;
}

s32 MapObjManager::checkSphereCollision(const EGG::Vector3f& position, f32 radius) {
  mSphere.set(position, radius);

  s32 count = 0;
  ObjectCollidable* object;
  while ((object = nextObject()) != nullptr) {
    if (!object->getCollision()) {
      continue;
    }

    object->updateCollision();
    if (mSphere.check(*object->getCollision(), mCollisionSpeeds[count])) {
      mKartReactions[count] = 0;
      _40[count] = object;
      count++;
    }
  }
  mHitCount = count;
  return count;
}

s32 MapObjManager::push(ObjectCollidable* object) {
  for (u16 i = 0; i < mAll.mCount; i++) {
    if (mAll.mObjects[i] == object) {
      return -1;
    }
  }

  if (object->getPropertiesBitfield() & Object::PROPERTY_UPDATE) {
    mUpdated.push(object);
  }
  if (object->getPropertiesBitfield() & Object::PROPERTY_8) {
    mProperty8.push(object);
  }
  if (object->getPropertiesBitfield() & Object::PROPERTY_DEBUG_DRAW) {
    mDebugDrawn.push(object);
  }
  if (object->getParameter()->data.P4 != 0 && object->getCollision()) {
    mSolid.push(object);
  }

  mAll.mObjects[mAll.mCount] = object;
  object->managerIdx = mAll.mCount;
  mAll.mCount++;
  return mAll.mCount - 1;
}

void MapObjManager::onItemUse(s32 itemId) {
  for (s32 i = 0; i < mAll.mCount; i++) {
    ObjectCollidable* object = static_cast<ObjectCollidable*>(mAll.mObjects[i]);
    ItemReaction itemReaction = static_cast<ItemReaction>(mHitTableItem->getReaction(object->getId(), itemId));
    ObjectReaction objectReaction =
        static_cast<ObjectReaction>(mHitTableItemObj->getReaction(object->getId(), itemId));
    object->beforeItemCollision(nullptr, itemReaction, objectReaction);
    object->onItemCollision(nullptr, itemReaction, objectReaction, *static_cast<EGG::Vector3f*>(nullptr));
  }
}

void MapObjManager::registerManagedObject(Object* object) { mManagedObjects->push(object); }

Object* MapObjManager::getManagedObject(u32 idx) { return mManagedObjects->mObjects[idx]; }

s32 MapObjManager::getManagedObjectCount() { return mManagedObjects ? mManagedObjects->mCount : 0; }

f32 MapObjManager::getHeightAboveWater(f32 height) { return height - spInstance->mWater->mPosition.y; }

f32 MapObjManager::getWaterHeight() { return spInstance->mWater->mPosition.y; }

f32 MapObjManager::getWaterKillPlaneHeight() { f32 depth = sKillPlaneDepth;
  return getWaterHeight() - depth; }

f32 MapObjManager::getWaterValue() { return ObjVeniceNami::sWaveHeight; }

EGG::Vector3f MapObjManager::getHitSpeed(s32 idx) {
  return static_cast<ObjectCollidable*>(spInstance->_40[idx])->getCollision()
             ? fn_1_6316C(static_cast<ObjectCollidable*>(spInstance->_40[idx])->getCollision())
             : lbl_802A4100;
}

s32 MapObjManager::getHitTableColumn(const Kart::KartObjectProxy* kart) {
  s32 column = 0;
  if (kart->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD)) {
    column = 1;
  } else if (kart->kartState()->on(Kart::KART_FLAG_MEGA)) {
    column = 2;
  } else if (kart->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    column = 3;
  }
  return column;
}
