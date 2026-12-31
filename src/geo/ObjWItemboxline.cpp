// A press turns each intact block on the rail into an item box.
#include "geo/obj/EffectUtil.hpp"
#include "geo/ObjectCollidable.hpp"

struct Block : ObjectCollidable {
  s32 state;
  u8 unkB4;
  bool broken;
  EGG::Effect* effect;
  bool canReact;
  void smash() {
    effect->create();
    effect->setPos(mPosition);
    effect->calc();
    state = 2;
    setVisible(false);
    disableCollision();
    broken = true;
  }
};

struct Press : ObjectCollidable {
  u8 _b0[0x42];
  bool requested;
  Block* block;
  EGG::Effect* flash;
};

struct Box : ObjectCollidable {
  s32 itemState;
  u8 _b4[0x14];
  s32 state;
  Press* press;
  Block* block;
  u32 unkD4;
  EGG::Effect* effect;
};

template <typename T>
struct ObjectArray {
  virtual ~ObjectArray();
  virtual void allocate(s32, int);
  virtual void allocateOnHeap(s32, void*);
  virtual void initialize(void*);
  virtual void outOfBounds();
  s32 count;
  T** objects;
  T*& at(s32 index) {
    bool valid = index >= 0 && index < count;
    if (!valid) outOfBounds();
    return objects[index];
  }
};

struct Line : ObjectCollidable {
  ObjectArray<Box> boxes;
  ObjectArray<Block> blocks;
  Press* press;
  s32 count;
  s32 timer;
  s32 boxIndex;
  s32 blockIndex;
};

extern "C" {
extern void* lbl_1_data_1C1A8[];
extern void* lbl_1_data_1C2B0[];
extern void* lbl_1_data_1C294[];
extern void* lbl_1_data_1C4AC[];
extern void* lbl_1_data_1C3C0[];
extern void* lbl_1_data_1C2D0[];
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
void __ct__8ObjPressFRCQ26System13MapdataGeoObj(Press*, const System::MapdataGeoObj&);
void __ct__10ObjItemboxFRCQ26System13MapdataGeoObj(Box*, const System::MapdataGeoObj&);
void* __nw__FUl(u32);
void __dl__FPv(void*);
void __dla__FPv(void*);
void ObjPress_onStart(Press*, int);
void fn_1_267CD8(Press*);
void ObjPress_updateEffect_80777EF8(Press*);
void update__10ObjItemboxFv(Box*);
void fn_1_800C4(void*, int);
int onCollision__10ObjItemboxFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f(
    Box*, void*, int, int, EGG::Vector3f&);

static inline Block* createBlock(const System::MapdataGeoObj& gobj) {
    Block* block = (Block*)__nw__FUl(sizeof(Block));
    if (block) {
      __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(block, gobj, "block");
      *(void***)block = lbl_1_data_1C3C0;
      block->effect = new EGG::Effect("rk_block", 0);
    }
    return block;
}

Line* __ct__15ObjWItemboxlineFRCQ26System13MapdataGeoObj(Line* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  1.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, "itemboxline");
  *(void***)self = lbl_1_data_1C1A8;
  *(void***)&self->boxes = lbl_1_data_1C2B0;
  self->boxes.count = 0;
  self->boxes.objects = nullptr;
  *(void***)&self->blocks = lbl_1_data_1C294;
  self->blocks.count = 0;
  self->blocks.objects = nullptr;
  self->onStart();
  int setting = self->mGobj->getSetting(6);
  self->count = setting ? setting : 5;
  Press* press = (Press*)__nw__FUl(sizeof(Press));
  if (press) {
    __ct__8ObjPressFRCQ26System13MapdataGeoObj(press, gobj);
    *(void***)press = lbl_1_data_1C4AC;
    press->requested = false;
    press->flash = new EGG::Effect("rk_pressSenko", 0);
  }
  self->press = press;
  press->init();
  self->blocks.allocate(self->count, 0);
  for (int i = 0; i < self->count; ++i) {
    Block* block = createBlock(gobj);
    self->blocks.at(i) = block;
    self->blocks.at(i)->init();
  }
  self->boxes.allocate(self->count, 0);
  for (int i = 0; i < self->count; ++i) {
    Box* box = (Box*)__nw__FUl(sizeof(Box));
    if (box) {
      __ct__10ObjItemboxFRCQ26System13MapdataGeoObj(box, gobj);
      *(void***)box = lbl_1_data_1C2D0;
      box->effect = new EGG::Effect("rk_pressItemB", 0);
    }
    self->boxes.at(i) = box;
    self->boxes.at(i)->init();
    self->boxes.at(i)->press = self->press;
    self->boxes.at(i)->block = self->blocks.at(i);
  }
  return self;
}

ObjectArray<Box>* ObjBox_destroy_8076D460(ObjectArray<Box>* self, int release) {
  if (self) {
    *(void***)self = lbl_1_data_1C2B0;
    if (self->objects) {
      __dla__FPv(self->objects);
      self->objects = nullptr;
    }
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

ObjectArray<Block>* ObjBlock_destroy_8076D4D8(ObjectArray<Block>* self, int release) {
  if (self) {
    *(void***)self = lbl_1_data_1C294;
    if (self->objects) {
      __dla__FPv(self->objects);
      self->objects = nullptr;
    }
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

void ObjBlock_vf_0x18() {}
void ObjBox_vf_0x18_8076D554() {}

Line* ObjW_Itemboxline_destroy(Line* self, int release) {
  if (self) {
    ObjBlock_destroy_8076D4D8(&self->blocks, 0);
    ObjBox_destroy_8076D460(&self->boxes, 0);
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

void ObjW_Itemboxline_onStart(Line* self) {
  self->timer = 0;
  self->timer = self->mGobj->getSetting(4) ? self->mGobj->getSetting(4) : self->mGobj->getSetting(5);
  self->boxIndex = 0;
  self->blockIndex = 0;
}

void fn_1_25D28C(Line* self) { self->timer = 0; }
void fn_1_25D474(Line*);
void fn_1_25D6E4(Box*);
void fn_1_25DE5C(Block*);

void ObjW_Itemboxline_update(Line* self) {
  if (--self->timer <= 0) {
    self->timer = self->mGobj->getSetting(5);
    fn_1_25D474(self);
  }
}

void fn_1_25D474(Line* self) {
  fn_1_25DE5C(self->blocks.at(self->blockIndex));
  fn_1_25D6E4(self->boxes.at(self->boxIndex));
  if (++self->boxIndex == self->count) self->boxIndex = 0;
  if (++self->blockIndex == self->count) self->blockIndex = 0;
}

Box* ObjBox_getID(Box* self, const System::MapdataGeoObj& gobj) {
  __ct__10ObjItemboxFRCQ26System13MapdataGeoObj(self, gobj);
  *(void***)self = lbl_1_data_1C2D0;
  self->effect = new EGG::Effect("rk_pressItemB", 0);
  return self;
}

void* ObjBox_destroy_8076DA48(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void ObjBox_onStart_8076DA88(Box* self) {
  self->state = 0;
  self->linkSound(0);
}

void fn_1_25D6E4(Box* self) {
  self->state = 2;
  self->mRail->init(0.0f, 0);
  self->mRail->enablePerPointVelocities();
}

static inline void moveBox(Box* self) {
  switch (self->mRail->calc()) {
  case Field::RailInterpolator::STATUS_SEGMENT_END: {
    u16 action = self->mRail->getCurPoint().settings[1];
    if (action == 1) {
      self->press->requested = true;
      self->press->block = self->block;
    } else if (action == 2 && !self->block->broken && !MapObjManager::spInstance->mIsTimeTrial &&
      (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != 3) {
      self->state = 1;
      self->itemState = 1;
      if (!isHiddenOnAllScreens(self)) {
        self->effect->create();
        self->effect->setPos(self->mPosition);
        self->effect->calc();
      }
    }
    break;
  }
  case Field::RailInterpolator::STATUS_RAIL_END: self->state = 0; break;
  }
}

static inline void followRail(Box* self) {
  self->setPosition(self->mRail->getCurPos());
  self->setPositionY(self->mPosition.y + 180.0f);
}

void ObjBox_update_8076DAF4(Box* self) {
  update__10ObjItemboxFv(self);
  switch (self->state) {
  case 0:
    self->setVisible(false);
    self->disableCollision();
    break;
  case 1:
    self->setVisible(true);
    self->enableCollision();
    moveBox(self);
    followRail(self);
    break;
  case 2:
    self->setVisible(false);
    self->disableCollision();
    moveBox(self);
    followRail(self);
    break;
  }
  if (!isHiddenOnAllScreens(self)) {
    self->effect->setPos(self->mPosition);
    self->effect->calc();
  }
}

void fn_1_25DB90(Box* self) { moveBox(self); }

int ObjBox_onCollision(Box* self, void* kart, int reaction, int hit, EGG::Vector3f& push) {
  onCollision__10ObjItemboxFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f(
      self, kart, reaction, hit, push);
  self->state = 2;
  return 0;
}

Block* fn_1_25DD40(Block* self, const System::MapdataGeoObj& gobj) {
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, "block");
  *(void***)self = lbl_1_data_1C3C0;
  self->effect = new EGG::Effect("rk_block", 0);
  return self;
}

void* ObjBlock_destroy_8076E164(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void ObjBlock_onStart(Block* self) {
  self->setVisible(false);
  self->state = 0;
  self->disableCollision();
  self->canReact = true;
  self->linkSound(0);
}

void fn_1_25DE5C(Block* self) {
  self->state = 1;
  if (!MapObjManager::spInstance->mIsTimeTrial &&
      (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != 3) {
    self->setVisible(true);
    self->enableCollision();
  }
  self->mRail->init(0.0f, 0);
  self->mRail->enablePerPointVelocities();
  self->canReact = true;
}

void fn_1_25E04C(Block*);
void ObjBlock_update(Block* self) {
  if (u32(self->state - 1) > 1) {
    if (!self->state) self->setVisible(false);
  } else {
    fn_1_25E04C(self);
    const EGG::Vector3f& pos = self->mRail->getCurPos();
    self->setPosition(pos.x, pos.y, pos.z);
  }
}

void fn_1_25E04C(Block* self) {
  switch (self->mRail->calc()) {
  case Field::RailInterpolator::STATUS_SEGMENT_END:
    if (self->mRail->getCurPoint().settings[1] == 2) {
      self->state = 2;
      self->setVisible(false);
      self->disableCollision();
    }
    break;
  case Field::RailInterpolator::STATUS_RAIL_END:
    self->state = 0;
    self->setVisible(false);
    self->disableCollision();
    self->broken = false;
    break;
  }
}

int ObjBlock_onCollision(Block* self, void* kart, int reaction, int hit) {
  if (hit == 3 || hit == 5) {
    self->smash();
    if (self->canReact) {
      fn_1_800C4(kart, 0);
      self->canReact = false;
    }
  }
  return reaction;
}

int ObjBlock_onItemCollision(Block* self, void*, int reaction, int hit) {
  if (hit == 3 || hit == 5) self->smash();
  return reaction;
}

#pragma push
#pragma legacy_struct_alignment off
void fn_1_25E2E8(Block* self) {
  if (self->mCollision) {
    self->updateMatrix();
    EGG::Matrix34f matrix = self->mTransform;
    EGG::Vector3f pos = Vec3_add(self->mPosition, EGG::Vector3f(0.0f, 105.0f, 0.0f));
    matrix(0,3) = pos.x;
    matrix(1,3) = pos.y;
    matrix(2,3) = pos.z;
    EGG::Vector3f velocity = Vec3_scale(self->mRail->getCurTangentDir(), self->mRail->getSpeedPerFrame());
    self->mCollision->transform(matrix, self->mScale, velocity);
  }
}

#pragma pop
Press* ObjPress_construct(Press* self, const System::MapdataGeoObj& gobj) {
  __ct__8ObjPressFRCQ26System13MapdataGeoObj(self, gobj);
  *(void***)self = lbl_1_data_1C4AC;
  self->requested = false;
  self->flash = new EGG::Effect("rk_pressSenko", 0);
  return self;
}

Press* ObjPress_destroy(Press* self, int release) {
  if (self) {
    ObjPress_onStart(self, 0);
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

void ObjPress_tryFall_8076E870(Press* self) {
  if (self->requested) {
    fn_1_267CD8(self);
    self->requested = false;
  }
}

void ObjPress_updateEffect_8076E8B0(Press* self) {
  ObjPress_updateEffect_80777EF8(self);
  if (!isHiddenOnAllScreens(self) && !self->block->broken && !MapObjManager::spInstance->mIsTimeTrial &&
      (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != 3) {
    self->flash->create();
    self->flash->setPos(self->mPosition);
    self->flash->calc();
  }
}
extern const char lbl_1_data_1C5C8[];
extern const char lbl_1_data_1C5C0[];
extern const char lbl_1_data_1C5B8[];
extern const char lbl_1_data_1C5B0[];

// Objects::W_Itemboxline::UpdateModel
void ObjW_Itemboxline_updateModel() {}

// Objects::W_Itemboxline::LoadClipInfo
void ObjW_Itemboxline_loadClipInfo() {}

// Objects::W_Itemboxline::LoadCollision
void ObjW_Itemboxline_loadCollision() {}

// Objects::W_Itemboxline::LoadAnimations
void ObjW_Itemboxline_loadAnimations() {}

// Objects::W_Itemboxline::LoadModels
void ObjW_Itemboxline_loadModels() {}

// Objects::W_Itemboxline::GetPropertiesBitfield
int ObjW_Itemboxline_getPropertiesBitfield() { return 1; }

int fn_1_25E610() { return 1; }

const char* fn_1_25E618() { return lbl_1_data_1C5C8; }

const char* fn_1_25E624() { return lbl_1_data_1C5C0; }

// Objects::W_Itemboxline::Box::GetPropertiesBitfield
int ObjBox_getPropertiesBitfield_8076E9E4() { return 101; }

// Objects::W_Itemboxline::Block::GetPropertiesBitfield
int ObjBlock_getPropertiesBitfield() { return 1; }

// Objects::W_Itemboxline::Block::GetBRRESName
const char* ObjBlock_getBrresName() { return lbl_1_data_1C5B8; }

// Objects::W_Itemboxline::Block::GetSubFileName
const char* ObjBlock_getSubFileName() { return lbl_1_data_1C5B0; }
extern const char lbl_1_data_1C5A8[];
extern const char lbl_1_data_1C5A0[];

// Objects::Press::GetCollisionDiameter
float ObjPress_getCollisionDiameter() { 4503601774854144.0; return 700.0f; }

// Objects::Press::GetShadowListIdx
int ObjPress_getShadowListIdx() { return 1; }

// Objects::W_Itemboxline::Press::GetPropertiesBitfield
int ObjPress_getPropertiesBitfield_8076EA20() { return 1; }

// Objects::W_Itemboxline::Press::GetID
int ObjPress_getID() { return 413; }

// Objects::W_Itemboxline::Press::GetBRRESName
const char* ObjPress_getBrresName() { return lbl_1_data_1C5A8; }

// Objects::W_Itemboxline::Press::GetSubFileName
const char* ObjPress_getSubFileName() { return lbl_1_data_1C5A0; }
struct SubObjectArray {
  virtual ~SubObjectArray();
  virtual void allocate(u32);
  virtual void allocate(u32, void*);
  virtual void initialize(void*);
  u32 count;
  void** objects;
};

void* __nwa__FUl(u32);
extern void* sCurrentHeap__Q23EGG4Heap;
void* __nwa__FUlPQ23EGG4Heapi(u32, void*, int);

// Objects::SubObjectArray<W_Itemboxline::Block>::CreateArray
void ObjBlock_create_8076EA48(SubObjectArray* self, u32 count) {
  self->count = count;
  self->objects = (void**)__nwa__FUl(count * sizeof(void*));
  self->initialize(nullptr);
}

// Objects::SubObjectArray<W_Itemboxline::Block>::CreateArray(heap)
void ObjBlock_create_8076EA98(SubObjectArray* self, u32 count, void* heap) {
  self->count = count;
  if (!heap) heap = sCurrentHeap__Q23EGG4Heap;
  self->objects = (void**)__nwa__FUlPQ23EGG4Heapi(self->count * sizeof(void*), heap, 4);
  self->initialize(heap);
}

// Objects::SubObjectArray<W_Itemboxline::Block>::vf_0x14
void ObjBlock_vf_0x14() {}

// Objects::SubObjectArray<W_Itemboxline::Box>::CreateArray
void ObjBox_create_8076EB14(SubObjectArray* self, u32 count) {
  self->count = count;
  self->objects = (void**)__nwa__FUl(count * sizeof(void*));
  self->initialize(nullptr);
}

// Objects::SubObjectArray<W_Itemboxline::Box>::CreateArray(heap)
void ObjBox_create_8076EB64(SubObjectArray* self, u32 count, void* heap) {
  self->count = count;
  if (!heap) heap = sCurrentHeap__Q23EGG4Heap;
  self->objects = (void**)__nwa__FUlPQ23EGG4Heapi(self->count * sizeof(void*), heap, 4);
  self->initialize(heap);
}

// Objects::SubObjectArray<W_Itemboxline::Box>::vf_0x14
void ObjBox_vf_0x14_8076EBDC() {}
}

extern "C" {
void IsActive__10ObjItemboxFv(...);
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction(...);
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction(...);
void checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f(...);
void disableCollision__6ObjectFv(...);
void drawDebug__6ObjectFv(...);
void enableCollision__6ObjectFv(...);
void fn_1_267288(...);
void ObjPress_update(...);
void ObjPress_onCollision(...);
void ObjPress_loadCollision(...);
void ObjPress_loadAnimations(...);
void getBrresName__6ObjectCFv(...);
void getClipInfo__6ObjectCFv(...);
void getCollisionDiameter__16ObjectCollidableCFv(...);
void getCollisionTranslation__16ObjectCollidableCFv(...);
void getCollision__16ObjectCollidableCFv(...);
void getDrawPriority__16ObjectCollidableCFv(...);
void getEntity__6ObjectCFv(...);
void getId__6ObjectCFv(...);
void getLowModelName__6ObjectCFv(...);
void getName__6ObjectCFv(...);
void getPosition__6ObjectFv(...);
void getShadowListIdx__6ObjectFv(...);
void getShadowModelName__6ObjectCFv(...);
void getSolidityCenter__16ObjectCollidableCFv(...);
void getSubFileName__6ObjectCFv(...);
void hasRandomAnimations__6ObjectFv(...);
void initEntity__16ObjectCollidableFf(...);
void init__16ObjectCollidableFv(...);
void isMat1Shp1__6ObjectFv(...);
void isSolid__10ObjItemboxCFv(...);
void isSolid__16ObjectCollidableCFv(...);
void loadAnimations__6ObjectFv(...);
void loadClipInfo__6ObjectFv(...);
void loadCollision__16ObjectCollidableFv(...);
void loadGraphics__6ObjectFP5Light(...);
void loadModels__6ObjectFP5Light(...);
void loadModels__6ObjectFv(...);
void loadRoute__6ObjectFv(...);
void loadShadow__10ObjItemboxFv(...);
void loadShadow__6ObjectFv(...);
void loadSound__6ObjectFv(...);
void onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f(...);
void onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f(...);
void onNormalCollision__10ObjItemboxFPQ24Kart15KartObjectProxy(...);
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy(...);
void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f(...);
void registerEntity__16ObjectCollidableFff(...);
void registerManagedObject__16ObjectCollidableFv(...);
void removeEntity__6ObjectFv(...);
void resizeEntity__6ObjectFff(...);
void setVisible__6ObjectFb(...);
void updateCollision__16ObjectCollidableFv(...);
void updateModelMatrix__10ObjItemboxFv(...);
void updateModelMatrix__6ObjectFv(...);
void updateModelScale__10ObjItemboxFv(...);
void updateModelScale__6ObjectFv(...);
void updateModel__6ObjectFv(...);
void updateShadowScale__6ObjectFv(...);
void updateShadow__10ObjItemboxFv(...);
void updateShadow__6ObjectFv(...);
void usesShadowMatrix__6ObjectFv(...);
void vf18__6ObjectFv(...);
void vf84__6ObjectFv(...);
void* lbl_1_data_1C1A8[59] = {
    0, 0, (void*)ObjW_Itemboxline_destroy,
    (void*)ObjW_Itemboxline_onStart, (void*)drawDebug__6ObjectFv, (void*)ObjW_Itemboxline_update,
    (void*)vf18__6ObjectFv, (void*)ObjW_Itemboxline_updateModel, (void*)init__16ObjectCollidableFv,
    (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjW_Itemboxline_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv,
    (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)ObjW_Itemboxline_loadModels,
    (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv,
    (void*)loadSound__6ObjectFv, (void*)ObjW_Itemboxline_loadClipInfo, (void*)ObjW_Itemboxline_loadAnimations,
    (void*)ObjW_Itemboxline_loadCollision, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv,
    (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv,
    (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv,
    (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv,
};
void* lbl_1_data_1C294[7] = {
    0, 0, (void*)ObjBlock_destroy_8076D4D8,
    (void*)ObjBlock_create_8076EA48, (void*)ObjBlock_create_8076EA98, (void*)ObjBlock_vf_0x14,
    (void*)ObjBlock_vf_0x18,
};
void* lbl_1_data_1C2B0[8] = {
    0, 0, (void*)ObjBox_destroy_8076D460,
    (void*)ObjBox_create_8076EB14, (void*)ObjBox_create_8076EB64, (void*)ObjBox_vf_0x14_8076EBDC,
    (void*)ObjBox_vf_0x18_8076D554, 0,
};
void* lbl_1_data_1C2D0[60] = {
    0, 0, (void*)ObjBox_destroy_8076DA48,
    (void*)ObjBox_onStart_8076DA88, (void*)drawDebug__6ObjectFv, (void*)ObjBox_update_8076DAF4,
    (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv,
    (void*)ObjBox_getPropertiesBitfield_8076E9E4, (void*)getName__6ObjectCFv, (void*)fn_1_25E610,
    (void*)getClipInfo__6ObjectCFv, (void*)fn_1_25E618, (void*)fn_1_25E624,
    (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv,
    (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__10ObjItemboxFv,
    (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)loadAnimations__6ObjectFv,
    (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__10ObjItemboxFv, (void*)updateShadow__10ObjItemboxFv, (void*)updateCollision__16ObjectCollidableFv,
    (void*)updateModelScale__10ObjItemboxFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv,
    (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)ObjBox_onCollision, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__10ObjItemboxFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv,
    (void*)isSolid__10ObjItemboxCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)IsActive__10ObjItemboxFv,
};
void* lbl_1_data_1C3C0[59] = {
    0, 0, (void*)ObjBlock_destroy_8076E164,
    (void*)ObjBlock_onStart, (void*)drawDebug__6ObjectFv, (void*)ObjBlock_update,
    (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv,
    (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjBlock_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv, (void*)ObjBlock_getBrresName, (void*)ObjBlock_getSubFileName,
    (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv,
    (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv,
    (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)loadAnimations__6ObjectFv,
    (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)fn_1_25E2E8,
    (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv,
    (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)ObjBlock_onCollision, (void*)ObjBlock_onItemCollision, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv,
    (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv,
};
void* lbl_1_data_1C4AC[61] = {
    0, 0, (void*)ObjPress_destroy,
    (void*)fn_1_267288, (void*)drawDebug__6ObjectFv, (void*)ObjPress_update,
    (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv,
    (void*)ObjPress_getID, (void*)getName__6ObjectCFv, (void*)ObjPress_getPropertiesBitfield_8076EA20,
    (void*)getClipInfo__6ObjectCFv, (void*)ObjPress_getBrresName, (void*)ObjPress_getSubFileName,
    (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv,
    (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv,
    (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)ObjPress_loadAnimations,
    (void*)ObjPress_loadCollision, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv,
    (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)ObjPress_getShadowListIdx,
    (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv, (void*)ObjPress_getCollisionDiameter, (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)ObjPress_onCollision, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv,
    (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)ObjPress_tryFall_8076E870,
    (void*)ObjPress_updateEffect_8076E8B0,
};
__declspec(section ".data") const char lbl_1_data_1C5A0[6] __attribute__((aligned(8))) = "Press";
__declspec(section ".data") const char lbl_1_data_1C5A8[6] __attribute__((aligned(8))) = "Press";
__declspec(section ".data") const char lbl_1_data_1C5B0[6] __attribute__((aligned(8))) = "Block";
__declspec(section ".data") const char lbl_1_data_1C5B8[6] __attribute__((aligned(8))) = "Block";
__declspec(section ".data") const char lbl_1_data_1C5C0[8] __attribute__((aligned(8))) = "itembox";
__declspec(section ".data") const char lbl_1_data_1C5C8[8] __attribute__((aligned(8))) = "itembox";
}
