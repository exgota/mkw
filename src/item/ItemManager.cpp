#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemManager.hpp"

#include "geo/BoxColManager.hpp"
#include "item/ItemBehavior.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemObjBomb.hpp"
#include "item/ItemObjFib.hpp"
#include "item/ItemObjGesso.hpp"
#include "item/ItemObjKouraTogezo.hpp"
#include "item/ItemObjKumo.hpp"
#include "item/ItemObjPow.hpp"
#include "item/ItemPath.hpp"
#include "item/ItemSlot.hpp"
#include "kart/KartState.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"

// TODO: copies of EGG::Vector3f::zero, ex and ey that belong to RKSystem
extern const EGG::Vector3f lbl_802A4100;
extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f RKSystem_ey;

namespace Item {

enum {
  // Course object that stands for an item
  GEO_OBJ_ITEM_DIRECT = 0x75,
  // Objects on the course may put this much load on the console before old ones have to go.
  MAX_OBJ_LOAD = 30,
};

ItemManager* ItemManager::spInstance;

ItemManager::StaticDisposer::~StaticDisposer() { ItemManager::destroyInstance(); }

ItemManager* ItemManager::createInstance() {
  if (!spInstance) {
    spInstance = new ItemManager;
  }
  return spInstance;
}

void ItemManager::destroyInstance() {
  if (spInstance) {
    ItemManager* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

ItemManager::ItemManager() {
  mPlayerCount = RaceGlobals::playerCount;
  ItemBehavior::initAll();
  ItemObjParam::initAll();
  ItemSlotTable::createInstance();
  ItemPoint::initCourse();
  ItemObj::initResources();
  if (RaceGlobals::isOnline) {
    ItemNet::createInstance();
  }
  s32 nextIdx = 0;
  for (int i = 0; i < OBJ_COUNT; i++) {
    mObjHolders[i].init((ItemObjId)i, &nextIdx);
  }
  mPlayers = new ItemPlayer[mPlayerCount];
  for (u8 i = 0; i < mPlayerCount; i++) {
    mPlayers[i].init(i);
  }
  for (int i = 0; i < mPlayerCount; i++) {
    mOtherPlayers[i] = nullptr;
  }
  if (RaceGlobals::isOnline) {
    int first = 12;
    for (int i = 0; i < mPlayerCount; i++) {
      if (!mPlayers[i].mIsRemote) {
        if (first == 12) {
          first = i;
        } else {
          mOtherPlayers[i] = &mPlayers[first];
          mOtherPlayers[first] = &mPlayers[i];
          break;
        }
      }
    }
  }
  GessoManager::createInstance();
  PowManager::createInstance();
  mDummyObj.initDummy();
  mSpareObjCount = 0;
}

ItemManager::~ItemManager() {
  ItemSlotTable::destroyInstance();
  if (RaceGlobals::isOnline) {
    ItemNet::destroyInstance();
  }
  GessoManager::destroyInstance();
  PowManager::destroyInstance();
}

void ItemManager::init() {
  for (int i = 0; i < OBJ_COUNT; i++) {
    mObjHolders[i].loadModels();
  }
  if (RaceGlobals::isTimeTrial) {
    for (int i = 0; i < RaceGlobals::playerCount; i++) {
      mPlayers[i].mInventory.setItem(ITEM_TRIPLE_MUSHROOM, false);
    }
  }
  spawnCourseObjs();
  GessoManager::init();
  PowManager::init();
}

void ItemManager::calc() {
  ItemSlotTable::spInstance->calcTimers();
  RaceGlobals::calcFrame();
  GessoManager::spInstance->calc();
  PowManager::spInstance->calc();
  if (RaceGlobals::isOnline) {
    ItemNet::spInstance->calcSendQueue();
    ItemNet::spInstance->calcReceiveQueue();
  }
  calcObjHolders();
  calcSpareObjCount();
  calcPlayers();
  calcModels();
}

void ItemManager::calcModels() {
  for (int i = 0; i < OBJ_COUNT; i++) {
    ItemObjHolder* holder = &mObjHolders[i];
    if (holder->mBodyCount) {
      holder->calcModels();
    }
  }
}

void ItemManager::calcObjHolders() {
  for (int i = 0; i < OBJ_COUNT; i++) {
    ItemObjHolder* holder = &mObjHolders[i];
    if (holder->mSpawnedCount) {
      holder->calc();
    }
  }
}

void ItemManager::calcSpareObjCount() {
  s32 load = 0;
  for (int i = 0; i < OBJ_COUNT; i++) {
    load += (u16)(ItemObjParamTable::sParams[i]._5c * spInstance->mObjHolders[i].getTotalCount());
  }
  mSpareObjCount = load - MAX_OBJ_LOAD;
}

void ItemManager::calcPlayers() {
  for (u8 i = 0; i < mPlayerCount; i++) {
    mPlayers[i].calc();
  }
}

bool ItemManager::makeRoom(ItemId itemId) {
  const ItemBehavior& behavior = ItemBehavior::sBehaviors[itemId];
  ItemObjId objId = behavior.mObjId;
  s32 count = behavior.mCount;
  ItemObjHolder* holder = spInstance->getObjHolder(objId);
  while (holder->getFreeCount() < count) {
    if (ItemObjParamTable::sParams[objId].mLimit == 1) {
      return false;
    }
    if (!holder->despawnOldest()) {
      return false;
    }
  }
  return true;
}

bool ItemManager::hasCapacity(ItemId itemId) {
  if (itemId != ITEM_NONE) {
    const ItemBehavior& behavior = ItemBehavior::sBehaviors[itemId];
    return spInstance->getObjHolder(behavior.mObjId)->hasRoom(behavior.mCount);
  }
  return false;
}

bool ItemManager::canCollide(const ItemObj* obj, const Kart::KartObjectProxy* kart) const {
  if (!(obj->mFlags78 & 8)) {
    return true;
  }
  kart->getPlayerIdx();
  return true;
}

static inline bool isExplodingTogezo(const ItemObj* obj) {
  bool ret = false;
  if (obj->mObjId == OBJ_KOURA_TOGEZO &&
      ((const ItemObjKouraTogezo*)obj)->mState == ItemObjKouraTogezo::STATE_EXPLODING) {
    ret = true;
  }
  return ret;
}

static inline bool isExplodingBomb(const ItemObj* obj) {
  bool ret = false;
  if (obj->mObjId == OBJ_BOMB && ((const ItemObjBomb*)obj)->mState == ItemObjBomb::STATE_EXPLODE) {
    ret = true;
  }
  return ret;
}

static inline bool isExplosion(const ItemObj* obj) {
  bool ret = true;
  if (!isExplodingTogezo(obj) && !isExplodingBomb(obj)) {
    ret = false;
  }
  return ret;
}

s32 ItemManager::checkKartCollision(Kart::KartObjectProxy* kart) {
  if (RaceGlobals::isTimeTrial) {
    return 0;
  }
  ItemObj* obj;
  s32 count = 0;
  while ((obj = (ItemObj*)BoxColManager::spInstance->nextItem()) != nullptr) {
    if (!obj->checkKartCollision(kart, 0) || !canCollide(obj, kart)) {
      continue;
    }
    // Other consoles decide what hits their own karts, but everyone sees explosions.
    bool isRemote = kart->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE);
    if (isRemote && !isExplosion(obj)) {
      continue;
    }
    if (obj->isLoose() && !isRemote) {
      obj->disappear(false);
      continue;
    }
    mCurrentObjs[count++] = obj;
    if ((obj->mFlags78 & 1) && !isRemote) {
      spInstance->getPlayer(obj->mPlayerIdx)->mObj.remove(obj);
    }
    obj->onKartCollision(kart, isRemote);
    if (count >= 16) {
      count = 15;
    }
  }
  return count;
}

inline s32 toInt(s32 x) { return x; }

void ItemManager::spawnCourseObjs() {
  s16 objId;
  u16 count = toInt(System::CourseMap::instance()->getGeoObjCount());
  for (u16 i = 0; i < count; i++) {
    const System::MapdataGeoObj* geoObj = System::CourseMap::instance()->getGeoObj(i);
    if (geoObj->getData()->id == GEO_OBJ_ITEM_DIRECT) {
      objId = geoObj->getData()->settings[0];
      if ((u32)objId > OBJ_STAR) {
        break;
      }
      EGG::Vector3f pos = geoObj->getTranslation();
      addScaled(pos, RKSystem_ey, 100.0f);
      EGG::Vector3f rot = geoObj->getRotation();
      VEC3Scale(&rot, &rot, 0.017453292f);
      EGG::Matrix34f mtx;
      mtx.makeRT(rot, pos);
      spawnDirect((ItemObjId)objId, mtx, lbl_802A4100, 0);
    }
  }
}

// True if v has no horizontal part worth mentioning.
static inline bool isUpright(const EGG::Vector3f& v) { return v.x * v.x + v.z * v.z < 0.0001f; }

void ItemManager::spawnThrown(ItemObjId objId, const EGG::Vector3f& pos,
                              const EGG::Vector3f& speed, s32 playerIdx) {
  if (playerIdx < 12 &&
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[(u8)playerIdx].mPlayerType !=
          System::RaceConfig::Player::TYPE_REAL_ONLINE) {
    EGG::Vector3f back;
    if (isUpright(speed)) {
      back = RKSystem_ex;
    } else {
      normalize(back, speed);
    }
    VEC3Scale(&back, &back, -1.0f);
    EGG::Matrix34f mtx;
    mtx(0, 2) = back.x;
    mtx(1, 2) = back.y;
    mtx(2, 2) = back.z;
    mtx(0, 1) = RKSystem_ey.x;
    mtx(1, 1) = RKSystem_ey.y;
    mtx(2, 1) = RKSystem_ey.z;
    orthonormalize(mtx);
    mtx(0, 3) = pos.x;
    mtx(1, 3) = pos.y;
    mtx(2, 3) = pos.z;
    spawnDirect(objId, mtx, speed, playerIdx);
  }
}

void ItemManager::spawnDirect(ItemObjId objId, const EGG::Matrix34f& mtx,
                              const EGG::Vector3f& speed, s32 playerIdx) {
  ItemObj* obj = nullptr;
  if (spInstance->getObjHolder(objId)->getFreeCount() >= 1) {
    EGG::Vector3f pos;
    pos.x = mtx.mtx[0][3];
    pos.y = mtx.mtx[1][3];
    pos.z = mtx.mtx[2][3];
    spInstance->getObjHolder(objId)->spawn(1, &obj, playerIdx, pos, false);
    obj->mFlags78 |= 0x10000;
    spInstance->getObjHolder(obj->mObjId)->release(obj);
    obj->setLastPos(pos);
    obj->setMtx(mtx);
    obj->setScale(0.7f);
    obj->drop(0, pos, lbl_802A4100, RKSystem_ey);
    obj->mSpeed += speed;
    obj->mFlags78 |= 0x80000;
  }
}

inline ItemObj* ItemManager::attachKumo(u8 playerIdx) {
  ItemPlayer* player = spInstance->getPlayer(playerIdx);
  ItemObj* obj = nullptr;
  const EGG::Vector3f& pos = player->getPos();
  spInstance->getObjHolder(OBJ_KUMO)->spawn(1, &obj, playerIdx, pos, false);
  spInstance->getObjHolder(obj->mObjId)->release(obj);
  player->onDrop(obj);
  obj->setUpdate(ItemObjParamTable::sParams[OBJ_KUMO].mUpdate);
  return obj;
}

void ItemManager::useKumo(u8 playerIdx) {
  attachKumo(playerIdx);
  spInstance->getPlayer(playerIdx)->mRoulette.forceItem(ITEM_THUNDER_CLOUD);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_KUMO, playerIdx);
  }
}

void ItemManager::spawnKumo(u8 playerIdx) { attachKumo(playerIdx); }

void ItemManager::spawnKumoSilent(u8 playerIdx) { attachKumo(playerIdx); }

void ItemManager::passKumo(u8 fromIdx, u8 toIdx) {
  ItemObjHolder* holder = spInstance->getObjHolder(OBJ_KUMO);
  int i;
  s32 count = holder->mSpawnedCount;
  for (i = 0; i < count; i++) {
    ItemObjKumo* kumo = (ItemObjKumo*)holder->mObjs[i];
    if (fromIdx == kumo->getOwnerIdx()) {
      kumo->attach(toIdx);
    }
  }
}

void ItemManager::calcFibColors(s32 screenIdx) {
  ItemObjHolder* holder = spInstance->getObjHolder(OBJ_FIB);
  int i;
  s32 count = holder->mBodyCount;
  for (i = 0; i < count; i++) {
    ((ItemObjFib*)holder->mObjs[i])->calcColor(screenIdx);
  }
}

void ItemManager::hitObjs(const EGG::Vector3f& pos, ItemObjId objId, f32 radius) {
  mDummyObj.hitObjs(pos, objId, radius);
}

s32 ItemPlayer::getHeldCount(ItemObjId objId) {
  s32 count = 0;
  u8 i;
  u8 playerCount = RaceGlobals::playerCount;
  for (i = 0; i < playerCount; i++) {
    count += ItemManager::spInstance->getPlayer(i)->getItemCount(objId);
  }
  return count;
}

void ItemManager::clear() {
  ItemManager* manager = spInstance;
  for (int i = 0; i < OBJ_COUNT; i++) {
    spInstance->getObjHolder((ItemObjId)i)->despawnAll();
  }
  for (u8 i = 0; i < manager->mPlayerCount; i++) {
    spInstance->getPlayer(i)->clear(true);
  }
}

} // namespace Item
