// Wooden crates and the object that sends a sequence of them down a rail.
#include <egg/core/eggBuffer.hpp>
#include "geo/course/ObjItemDropper.hpp"
#include "kart/KartObjectProxy.hpp"
#include "field/CourseModel.hpp"

struct ItemView {
  u8 _00[0x6c];
  u8 owner;
  u8 _6d[0xb];
  u32 flags;
};

extern "C" {
extern EGG::Vector3f VEC_INFINITY;
extern u32* lbl_1_rodata_16FAC;
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);
}

static int sBoxRespawnFrames = 300;
static f32 sBoxHiddenHeight = 5000.0f;

class ObjWoodbox : public ObjItemDropper {
public:
  ObjWoodbox(const System::MapdataGeoObj& gobj);
  virtual ~ObjWoodbox();

  virtual void onStart();
  virtual u32 getPropertiesBitfield() { return 1; }
  virtual const char* getSubFileName() const {
    return MapObjManager::spInstance->mIsTimeTrial ? "ironbox" : "woodbox";
  }
  virtual const char* getBrresName() const { return "woodbox"; }
  virtual void updateCollision();
  virtual void initEntity(f32) {
    f32 thickness = mGobj->getSetting(0);
    registerEntity(getCollisionDiameter(), thickness);
  }
  virtual void loadEffects();
  virtual void respawn();
  virtual void dropItem(u8 owner, const EGG::Vector3f& speed);
  virtual void updateRespawn();
  virtual void onNormalHit(Kart::KartObjectProxy* kart);
  virtual void onImperviousHit(Kart::KartObjectProxy* kart);
  virtual void onNormalItemHit(Item::ItemObj* item, const EGG::Vector3f& speed);
  virtual void onImperviousItemHit(Item::ItemObj* item, const EGG::Vector3f& speed);

  void updateRespawnImpl() NEVER_INLINE;

  f32 mStartY;
  f32 mSpeedY;
};

class ObjBox : public ObjWoodbox {
public:
  ObjBox(const System::MapdataGeoObj& gobj);
  virtual ~ObjBox();

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return 1; }
  virtual void respawnImpl();

  void updateRail();
};

namespace EGG {
template <> inline void TBuffer<ObjBox*>::errRangeOver() {}
}

class ObjWWoodbox : public ObjectCollidable {
public:
  ObjWWoodbox(const System::MapdataGeoObj& gobj);
  virtual ~ObjWWoodbox();

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return 1; }
  virtual void loadModels() {}
  virtual void loadAnimations() {}
  virtual void loadCollision() {}
  virtual void loadClipInfo() {}
  virtual void updateModel() {}

  void resetTimer();
  void spawnNext();

  EGG::TBuffer<ObjBox*> mBoxes;
  s32 mCount;
  s32 mTimer;
  s32 mIndex;
};

ObjWWoodbox::ObjWWoodbox(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, nullptr) {
  onStart();
  int count = 5;
  if (mGobj->getSetting(6)) count = mGobj->getSetting(6);
  mCount = count;
  mBoxes.allocate(count, 0);
  for (int i = 0; i < mCount; i++) {
    mBoxes(i) = new ObjBox(gobj);
    mBoxes(i)->init();
  }
}

ObjWWoodbox::~ObjWWoodbox() {}

void ObjWWoodbox::onStart() {
  mTimer = 0;
  mTimer = mGobj->getSetting(4) ? mGobj->getSetting(4) : mGobj->getSetting(5);
  mIndex = 0;
}

void ObjWWoodbox::resetTimer() { mTimer = 0; }

void ObjWWoodbox::update() {
  if (--mTimer <= 0) {
    mTimer = mGobj->getSetting(5);
    spawnNext();
  }
}

void ObjWWoodbox::spawnNext() {
  mBoxes(mIndex)->respawnImpl();
  if (++mIndex == mCount) mIndex = 0;
}

ObjBox::ObjBox(const System::MapdataGeoObj& gobj) : ObjWoodbox(gobj) {}

ObjBox::~ObjBox() {}

void ObjBox::onStart() {
  ObjItemDropper::onStart();
  mState = 0;
  disableCollision();
  setVisible(false);
}

void ObjBox::respawnImpl() {
  ObjItemDropper::respawnImpl();
  mRail->init(0.0f, 0);
  mRail->enablePerPointVelocities();
}

void ObjBox::update() {
  if (u32(mState - 1) > 1) {
    if (!mState) setVisible(false);
  } else {
    updateRail();
    const EGG::Vector3f& pos = mRail->getCurPos();
    setPosition(pos.x, pos.y, pos.z);
  }
}

void ObjBox::updateRail() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    mState = 0;
    disableCollision();
    setVisible(false);
  }
}

ObjWoodbox::ObjWoodbox(const System::MapdataGeoObj& gobj) : ObjItemDropper(gobj) {}

ObjWoodbox::~ObjWoodbox() {}

void ObjWoodbox::onStart() {
  ObjItemDropper::onStart();
  mStartY = mPosition.y;
  mSpeedY = 0.0f;
}

void ObjWoodbox::loadEffects() {
  mEffect = new EGG::Effect("rk_woodbox", 0);
}

void ObjWoodbox::dropItem(u8 owner, const EGG::Vector3f& speed) {
  ObjItemDropper::dropItem(owner, speed);
  if (!mGobj->getSetting(3)) mRespawnTimer = sBoxRespawnFrames;
}

void ObjWoodbox::respawn() {
  ObjItemDropper::respawnImpl();
  mState = STATE_RESPAWNING;
  setPositionY(mStartY + sBoxHiddenHeight);
  mSpeedY = 0.0f;
}

void ObjWoodbox::updateRespawn() {
  1.0f;
  f32 y = mPosition.y;
  mSpeedY -= 2.0f;
  setPositionY(mSpeedY + y);
  updateRespawnImpl();
}

void ObjWoodbox::updateRespawnImpl() {
  Field::ColInfo info;
  f32 radius = 100.0f;
  EGG::Vector3f offset(0.0f, radius, 0.0f);
  EGG::Vector3f center = Vec3_add(mPosition, offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff,
                                                      &info, lbl_1_rodata_16FAC, radius, 0)) {
    mSpeedY *= -0.1f;
    setPosition(Vec3_add(mPosition, info.tangentOff));
    if ((mSpeedY > 0.0f ? mSpeedY : -mSpeedY) < 1.0f) mState = STATE_ALIVE;
    startNewSoundLimited(0x1e1, 0.0f);
  }
}

void ObjWoodbox::onNormalHit(Kart::KartObjectProxy* kart) {
  dropItem(kart->getPlayerIdx(), *playerPointers_getSpeed(kart));
  createBreakEffect();
  startSoundLimited(0x1e0, 0.0f);
}

void ObjWoodbox::onImperviousHit(Kart::KartObjectProxy* kart) {
  if (!MapObjManager::spInstance->mIsTimeTrial) ObjWoodbox::onNormalHit(kart);
}

void ObjWoodbox::onNormalItemHit(Item::ItemObj* itemObj, const EGG::Vector3f& speed) {
  ItemView* item = (ItemView*)itemObj;
  EGG::Vector3f velocity = VEC3_fromNeg(speed);
  u8 owner = !(item->flags & 0x8000) ? (u8)item->owner : (u8)12;
  dropItem(owner, velocity);
  createBreakEffect();
  startSoundLimited(0x1e0, 0.0f);
}

void ObjWoodbox::onImperviousItemHit(Item::ItemObj* itemObj, const EGG::Vector3f& speed) {
  if (!MapObjManager::spInstance->mIsTimeTrial) ObjWoodbox::onNormalItemHit(itemObj, speed);
}

void ObjWoodbox::updateCollision() {
  if (mCollision) {
    updateMatrix();
    EGG::Matrix34f matrix = mTransform;
    EGG::Vector3f pos = Vec3_add(mPosition, EGG::Vector3f(0.0f, 100.0f, 0.0f));
    matrix(0, 3) = pos.x;
    matrix(1, 3) = pos.y;
    matrix(2, 3) = pos.z;
    mCollision->transform(matrix, mScale, getCollisionTranslation());
  }
}
