// A rail that hands out moving item boxes one after another (W_Itembox).

#include "ObjItembox.hpp"
#include "SubObjectArray.hpp"

#pragma opt_common_subs off

class ObjWItemboxBox : public ObjItembox {
public:
  ObjWItemboxBox(const System::MapdataGeoObj& gobj);
  virtual ~ObjWItemboxBox();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "itembox"; }
  virtual const char* getBrresName() const { return "itembox"; }
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction, EGG::Vector3f& itemSpeed);

  void Launch();
  void CheckRouteEnd();

  s32 mRouteState; // _c8
};

class ObjWItembox : public ObjectCollidable {
public:
  ObjWItembox(const System::MapdataGeoObj& gobj);
  virtual ~ObjWItembox();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels() {}
  virtual void loadAnimations() {}
  virtual void loadCollision() {}
  virtual void loadClipInfo() {}
  virtual void updateModel() {}

  void ResetTimer();
  void LaunchNextBox();

  SubObjectArray<ObjWItemboxBox> mBoxes; // _b0
  s32 mBoxCount; // _bc
  s32 mTimer;    // _c0
  s32 mNextBox;  // _c4
};

ObjWItembox::ObjWItembox(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj) {
  s32 count = 5;
  if (mGobj->getSetting(6) != 0) {
    count = mGobj->getSetting(6);
  }
  mBoxCount = count;
  mBoxes.CreateArray(mBoxCount, (u32)0);
  for (int i = 0; i < mBoxCount; i++) {
    ObjWItemboxBox* box = new ObjWItemboxBox(gobj);
    mBoxes.Set(i, box);
    mBoxes.Get(i)->init();
  }
}

ObjWItembox::~ObjWItembox() {}

void ObjWItembox::onStart() {
  ResetTimer();
  mTimer = mGobj->getSetting(4) != 0 ? mGobj->getSetting(4)
                                        : mGobj->getSetting(5);
  mNextBox = 0;
}

void ObjWItembox::ResetTimer() { mTimer = 0; }

void ObjWItembox::update() {
  if (--mTimer <= 0) {
    mTimer = mGobj->getSetting(5);
    LaunchNextBox();
  }
}

void ObjWItembox::LaunchNextBox() {
  mBoxes.Get(mNextBox)->Launch();
  if (++mNextBox == mBoxCount) {
    mNextBox = 0;
  }
}

ObjWItemboxBox::ObjWItemboxBox(const System::MapdataGeoObj& gobj)
    : ObjItembox(gobj) {}

ObjWItemboxBox::~ObjWItemboxBox() {}

void ObjWItemboxBox::onStart() {
  mRouteState = 0;
  linkSound(0);
}

void ObjWItemboxBox::Launch() {
  mRouteState = 1;
  mBoxState = BOX_STATE_ACTIVE;
  mRail->init(0, 0.0f);
  mRail->enablePerPointVelocities();
}

void ObjWItemboxBox::update() {
  ObjItembox::update();
  switch (mRouteState) {
  case 0:
    setVisible(false);
    disableCollision();
    break;
  case 1: {
    setVisible(true);
    enableCollision();
    CheckRouteEnd();
    const EGG::Vector3f& position = mRail->getCurPos();
    setPosition(position.x, position.y, position.z);
    addPositionY(180.0f);
    break;
  }
  }
}

void ObjWItemboxBox::CheckRouteEnd() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    mRouteState = 0;
  }
}

KartReaction ObjWItemboxBox::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction, EGG::Vector3f& push) {
  ObjItembox::onCollision(kart, kartReaction, objectReaction, push);
  mRouteState = 0;
  return KART_REACTION_NONE;
}

ItemReaction ObjWItemboxBox::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  return ITEM_REACTION_NONE;
}
