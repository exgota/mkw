// Behaviour shared by the objects that drop an item when broken.

#include "CourseRace.hpp"
#include "ObjItemDropper.hpp"

#include <string.h>

#include "item/ItemBehavior.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemSlot.hpp"
#include "system/RaceConfig.hpp"
#include "util/Random.hpp"

#pragma opt_common_subs off
#pragma legacy_struct_alignment off

extern "C" void fn_1_800C4(Kart::KartObjectProxy* kart, int sound);
extern "C" Util::Random* Object_getRaceinfoRandom(); // the random numbers of the course objects

static f32 sMaxItemSpeedY = 3.0f;
static f32 sMinItemSpeedY = 2.0f;
static f32 sItemSpeedScale = 2.0f;
static f32 sItemHeight = 300.0f;

ObjItemDropper::ObjItemDropper(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj) {
  #pragma warn_no_side_effect off
  0.0f; // the original file has these two numbers first
  1.0f;
  #pragma warn_no_side_effect on
  mState = 0;
}

ObjItemDropper::~ObjItemDropper() {}

void ObjItemDropper::onStart() {
  loadEffects();
  respawnImpl();
  if (strcmp(getSubFileName(), "ironbox") == 0) {
    linkSound(getId() + 10000);
  } else {
    linkSound(0);
  }
  mCanStartHitSound = true;
}

void ObjItemDropper::loadEffects() {}

void ObjItemDropper::update() {
  switch (mState) {
  case STATE_BROKEN:
    if (mRespawnTimer > 0 && --mRespawnTimer == 0) {
      respawn();
    }
    break;
  case STATE_RESPAWNING:
    updateRespawn();
    break;
  }
}

void ObjItemDropper::respawnImpl() {
  mState = STATE_ALIVE;
  enableCollision();
  setVisible(true);
  mCanStartHitSound = true;
}

void ObjItemDropper::respawn() { respawnImpl(); }

//! Breaks. In some cases an item flies out in the direction of the object that hit this one.
void ObjItemDropper::dropItem(u8 playerIdx, const EGG::Vector3f& speed) {
  setVisible(false);

  s16 chance = mGobj->getSetting(2);
  if (Object_getRaceinfoRandom()->nextF32(100.0f) < chance &&
      (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != 3) {
    EGG::Vector3f itemSpeed = Vec3_scale(speed, sItemSpeedScale);
    itemSpeed.y = sMinItemSpeedY + Object_getRaceinfoRandom()->nextF32(sMaxItemSpeedY - sMinItemSpeedY);

    EGG::Vector3f rotation(getRotation().x, 0.0f, 0.0f);
    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx.makeR(rotation);
    EGG::Vector3f rotatedSpeed;
    PSMTXMultVec(mtx.mtx, (Vec*)&itemSpeed, (Vec*)&rotatedSpeed);

    Item::ItemId itemId = Item::ItemSlotTable::spInstance->decideItem(mGobj->getSetting(1), 1, true, true, nullptr);
    EGG::Vector3f position = mPosition;
    position.y += sItemHeight;
    Item::ItemManager::spInstance->spawnThrown(Item::ItemBehavior::sBehaviors[itemId].mObjId, position, rotatedSpeed, playerIdx);
  }

  mState = STATE_BROKEN;
  disableCollision();
}

void ObjItemDropper::createBreakEffect() {
  bool hidden = false;
  if (((const ClipInfoView*)getClipInfo())->isClippedOnAll(0x01010101) &&
      EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) {
    hidden = true;
  }
  if (!hidden) {
    mEffect->create();
    mEffect->setPos(mPosition);
    mEffect->setScale(mScale);
    mEffect->calc();
  }
}

KartReaction ObjItemDropper::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    onNormalHit(kart);
    ((RaceManagerView*)System::RaceManager::spInstance)
        ->addMissionObjectHit(getId());
    break;
  case OBJECT_REACTION_5:
    onImperviousHit(kart);
    break;
  }
  if ((kartReaction == KART_REACTION_NONE || kartReaction == KART_REACTION_7) && mCanStartHitSound) {
    fn_1_800C4(kart, 0);
    mCanStartHitSound = false;
  }
  return kartReaction;
}

void ObjItemDropper::onNormalHit(Kart::KartObjectProxy* kart) {}
void ObjItemDropper::onImperviousHit(Kart::KartObjectProxy* kart) {}

ItemReaction ObjItemDropper::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  if (item == 0) {
    return itemReaction;
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    onNormalItemHit(item, itemSpeed);
    ((RaceManagerView*)System::RaceManager::spInstance)
        ->addMissionObjectHit(getId());
    break;
  case OBJECT_REACTION_5:
    onImperviousItemHit(item, itemSpeed);
    break;
  }
  return itemReaction;
}

void ObjItemDropper::onNormalItemHit(Item::ItemObj* item, const EGG::Vector3f& speed) {}
void ObjItemDropper::onImperviousItemHit(Item::ItemObj* item,
                                         const EGG::Vector3f& speed) {}
