#include "geo/ObjectCollidable.hpp"

#include "field/ObjectCollisionBox.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "field/ObjectCollisionSphere.hpp"
#include "geo/BoxColManager.hpp"
#include "kart/KartObjectProxy.hpp"

namespace Effects {
class Player;
class Manager {
public:
  u8 _00[0x68];
  Player** mPlayers; // 0x68
};
} // namespace Effects

extern "C" {
extern Effects::Manager* sInstance__Q27Effects3Mgr;
void fn_1_195F24(Effects::Player* effects, const EGG::Vector3f* pos);
void fn_1_195F80(Effects::Player* effects, const EGG::Vector3f* pos, const EGG::Vector3f* normal);
void AudioKartActor_onObjectNormalCollision(Kart::KartSnd* sound, ObjectCollidable* object);
void AudioKartActor_onObjectWallCollision(Kart::KartSnd* sound, ObjectCollidable* object);
}

// The original has this constant between the ones of init and loadCollision, but does not use it.
static inline void useSecondConstant() { f32 one = 1.0f; }

ObjectCollidable::ObjectCollidable(const System::MapdataGeoObj& gobj, const char* debugName)
    : Object(gobj, debugName) {}

ObjectCollidable::ObjectCollidable(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                                   const EGG::Vector3f& scale)
    : Object(objId, position, rotation, scale) {}

ObjectCollidable::ObjectCollidable(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation,
                                   const EGG::Vector3f& scale, u32 unused)
    : Object(name, position, rotation, scale, unused) {}

void ObjectCollidable::init() {
  loadClipInfo();
  loadModels();
  loadAnimations();
  loadCollision();
  if (getCollision()) {
    initEntity(0.0f);
  }
  useSecondConstant();
  loadRoute();
  MapObjManager::spInstance->push(this);
}

void ObjectCollidable::registerManagedObject() { MapObjManager::spInstance->registerManagedObject(this); }

void ObjectCollidable::registerEntity(f32 radius, f32 thickness) {
  bool alwaysRecalc = (static_cast<u16>(getPropertiesBitfield()) & (PROPERTY_UPDATE | PROPERTY_4)) != 0;
  mEntity = BoxColManager::spInstance->insertObject(&getPosition(), alwaysRecalc, this, radius, thickness);
}

void ObjectCollidable::loadCollision() {
  switch (getParameter()->data.P4) {
  case 1:
    mCollision = new Field::ObjectCollisionSphere(getCollisionSizeX(), getSolidityCenter());
    break;
  case 2:
    mCollision =
        new Field::ObjectCollisionCylinder(getCollisionSizeX(), getCollisionSizeY(), getSolidityCenter());
    break;
  case 3:
    mCollision = new Field::ObjectCollisionBox(getCollisionSizeX(), getCollisionSizeY(),
                                               getCollisionSizeZ(), getSolidityCenter());
    break;
  }
}

void ObjectCollidable::onNormalCollision(Kart::KartObjectProxy* kart) {
  if (_a8) {
    Field::ObjectCollisionBase* collision = getCollision();
    fn_1_195F24(sInstance__Q27Effects3Mgr->mPlayers[kart->getPlayerIdx()], &collision->getClosestPoint());
    AudioKartActor_onObjectNormalCollision(kart->kartSnd(), this);
  }
}

void ObjectCollidable::onWallCollision(Kart::KartObjectProxy* kart, const EGG::Vector3f& pos) {
  Field::ObjectCollisionBase* collision = getCollision();
  fn_1_195F80(sInstance__Q27Effects3Mgr->mPlayers[kart->getPlayerIdx()], &collision->getClosestPoint(), &pos);
  AudioKartActor_onObjectWallCollision(kart->kartSnd(), this);
}

void ObjectCollidable::beforeKartCollision(Kart::KartObjectProxy* kart, KartReaction& kartReaction,
                                           ObjectReaction& objectReaction) {
  if (kart->getSpeedRatioCapped() < 0.5f) {
    switch (kartReaction) {
    case KART_REACTION_SPIN_SOME_SPEED:
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
      break;
    case KART_REACTION_SPIN_HIT_SOME_SPEED:
      kartReaction = KART_REACTION_NONE;
      break;
    }
  } else if (kartReaction == KART_REACTION_SPIN_HIT_SOME_SPEED) {
    kartReaction = KART_REACTION_SPIN_SOME_SPEED;
  }

  if (!MapObjManager::spInstance->mIsOnline && !MapObjManager::spInstance->mIsTimeTrial) {
    switch (objectReaction) {
    case OBJECT_REACTION_5:
      objectReaction = OBJECT_REACTION_3;
      break;
    case OBJECT_REACTION_6:
      objectReaction = OBJECT_REACTION_4;
      break;
    }
  } else {
    switch (objectReaction) {
    case OBJECT_REACTION_3:
      objectReaction = OBJECT_REACTION_NONE;
      break;
    case OBJECT_REACTION_4:
      objectReaction = OBJECT_REACTION_NONE;
      break;
    }
  }
}

void ObjectCollidable::beforeItemCollision(Item::ItemObj*, ItemReaction&, ObjectReaction& objectReaction) {
  if (!MapObjManager::spInstance->mIsOnline && !MapObjManager::spInstance->mIsTimeTrial) {
    switch (objectReaction) {
    case OBJECT_REACTION_5:
      objectReaction = OBJECT_REACTION_3;
      break;
    case OBJECT_REACTION_6:
      objectReaction = OBJECT_REACTION_4;
      break;
    }
  }
}

void ObjectCollidable::updateCollision() {
  updateMatrix();
  mCollision->transform(mTransform, mScale, getCollisionTranslation());
}
