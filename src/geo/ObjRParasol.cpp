// The parasol opens or closes on contact. A hard hit also launches it.
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"
#include "kart/KartObjectProxy.hpp"
#include "field/CourseModel.hpp"

struct Parasol : ObjectCollidable {
  int open;
  bool airborne;
  EGG::Vector3f velocity;
  u32 unkC4;
  int player;
  u32 unkCC;
  bool ready;
  bool canReact;
  int bounceSounds;
};

extern "C" {
extern void* lbl_1_data_1DA08[];
extern f32 lbl_1_data_1D9F8, lbl_1_data_1D9FC, lbl_1_data_1DA00, lbl_1_data_1DA04;
extern const EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
int fn_1_272860(const EGG::Vector3f&, f32);
void fn_1_800C4(Kart::KartObjectProxy*, int);

Parasol* __ct__11ObjRParasolFRCQ26System13MapdataGeoObj(Parasol* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1DA08;
  return self;
}

static inline void loadAnimations(Parasol* self) {
  static const char close[] __attribute__((aligned(4))) = "close";
  static const char open[12] __attribute__((aligned(4))) = "open";
  const char* names[] = {close, open};
  AnmType types[] __attribute__((aligned(8))) = {ANM_TYPE_SHP, ANM_TYPE_SHP};
  u8 blends[] = {1, 1};
  self->linkAnimations(names, types, 2, blends);
}

void fn_1_268CB8(Parasol* self) {
  self->ready = true;
  self->player = -1;
  if (!self->mGobj->getSetting(0)) {
    self->mModel->mAnmDirector->play(1, 0.0f, 1000.0f);
    self->mShadowModel->mAnmDirector->play(1, 0.0f, 1000.0f);
    self->open = 1;
  } else {
    self->mModel->mAnmDirector->play(0, 0.0f, 1000.0f);
    self->mShadowModel->mAnmDirector->play(0, 0.0f, 1000.0f);
    self->open = 0;
  }
  self->linkSound(0);
  self->airborne = false;
  self->canReact = true;
  self->bounceSounds = 0;
}

void fn_1_268DBC() {}
void fn_1_268FDC(Parasol*);
void fn_1_26904C(Parasol*) NEVER_INLINE;
void fn_1_2691F0(Parasol*);
void fn_1_269278(Parasol*);

void fn_1_268DC0(Parasol* self) {
  int player = fn_1_272860(self->mPosition, lbl_1_data_1D9F8);
  if (player != self->player) self->ready = true;
  if (self->airborne) {
    fn_1_268FDC(self);
    fn_1_26904C(self);
  }
}

static inline void toggle(Parasol* self, int player) {
  if (self->ready && player >= 0) {
    AnmHolder* shape = self->mModel->mAnmDirector->getActive(ANM_TYPE_SHP);
    bool finished = shape->getFrame() >= shape->getFrameCount();
    if (finished) {
      if (!self->open) fn_1_269278(self);
      else fn_1_2691F0(self);
      self->player = player;
      self->ready = false;
    }
  }
}

void fn_1_268E68(Parasol* self, int player) { toggle(self, player); }

void fn_1_268FDC(Parasol* self) {
  self->velocity.y -= lbl_1_data_1DA00;
  self->setPosition(Vec3_add(self->mPosition, self->velocity));
}

void fn_1_26904C(Parasol* self) {
  Field::ColInfo info;
  f32 radius = 100.0f;
  EGG::Vector3f offset(0.0f, radius, 0.0f);
  EGG::Vector3f center = Vec3_add(self->mPosition, offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff,
                                                      &info, lbl_1_rodata_16FAC, radius, 0)) {
    self->velocity.y *= -lbl_1_data_1DA04;
    self->setPosition(Vec3_add(self->mPosition, info.tangentOff));
    if (EGG::Math<float>::sqrt(self->velocity.squaredLength()) < lbl_1_data_1DA04) {
      self->airborne = false;
      self->canReact = true;
    }
    if (self->bounceSounds > 0) {
      if (self->bounceSounds > 1) self->startSoundLimited(0x32b, 0.0f);
      else self->startSoundLimited(0x32c, 0.0f);
      --self->bounceSounds;
    }
  }
}

void fn_1_2691F0(Parasol* self) {
  self->open = 0;
  self->mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  self->mShadowModel->mAnmDirector->play(0, 0.0f, 1.0f);
  self->startSoundLimited(0x329, 0.0f);
}

void fn_1_269278(Parasol* self) {
  self->open = 1;
  self->mModel->mAnmDirector->play(1, 0.0f, 1.0f);
  self->mShadowModel->mAnmDirector->play(1, 0.0f, 1.0f);
  self->startSoundLimited(0x328, 0.0f);
}

void fn_1_269300(Parasol* self) {
  self->airborne = true;
  self->velocity = Vec3_scale(RKSystem_ey, lbl_1_data_1D9FC);
  self->bounceSounds = 2;
}

int fn_1_269368(Parasol* self, Kart::KartObjectProxy* kart, int reaction, int hit) {
  switch (hit) {
  case 3:
  case 5:
    if (!kart->isGhost() || System::RaceConfig::spInstance->isTimeAttackReplay())
      toggle(self, kart->getPlayerIdx());
    break;
  case 4:
  case 6:
    fn_1_269300(self);
    toggle(self, kart->getPlayerIdx());
    if (self->canReact) {
      fn_1_800C4(kart, 0);
      self->canReact = false;
    }
    break;
  }
  return reaction;
}

int fn_1_2696B4(Parasol* self, void*, int reaction, int hit) {
  switch (hit) {
  case 3:
  case 5: toggle(self, 12); break;
  case 4:
  case 6:
    fn_1_269300(self);
    toggle(self, 12);
    break;
  }
  return reaction;
}

void fn_1_2699A8(Parasol* self) {
  self->mShadowModel = new ShadowModelDirector(self->getClipInfo(), 0, 0);
  ShadowModelManager::spInstance->insertModel(self->mShadowModel);
  self->mShadowModel->load("r_parasol-shadow", self->mResFile, nullptr);
  self->mShadowModel->linkAnimation(0, self->mResFile, "close", ANM_TYPE_CHR, false, nullptr, 9);
  self->mShadowModel->linkAnimation(1, self->mResFile, "open", ANM_TYPE_CHR, false, nullptr, 9);
}

static inline void linkAll(Parasol* self) { loadAnimations(self); }
void fn_1_269AB4(Parasol* self) { linkAll(self); }
int fn_1_269B38() { 4503601774854144.0; return 2; }
void __dl__FPv(void*);

int fn_1_269B40() { return 1; }

void* fn_1_269B48(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void drawDebug__6ObjectFv();
void vf18__6ObjectFv();
void updateModel__6ObjectFv();
void init__16ObjectCollidableFv();
void getId__6ObjectCFv();
void getName__6ObjectCFv();
void getClipInfo__6ObjectCFv();
void getBrresName__6ObjectCFv();
void getSubFileName__6ObjectCFv();
void getLowModelName__6ObjectCFv();
void getShadowModelName__6ObjectCFv();
void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light();
void loadGraphics__6ObjectFP5Light();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateShadow__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
void getShadowListIdx__6ObjectFv();
void vf84__6ObjectFv();
void resizeEntity__6ObjectFff();
void removeEntity__6ObjectFv();
void disableCollision__6ObjectFv();
void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv();
void getPosition__6ObjectFv();
void getCollisionDiameter__16ObjectCollidableCFv();
void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv();
void usesShadowMatrix__6ObjectFv();
void getDrawPriority__16ObjectCollidableCFv();
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction();
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction();
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy();
void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f();
void checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f();
void getCollisionTranslation__16ObjectCollidableCFv();
void isSolid__16ObjectCollidableCFv();
void registerManagedObject__16ObjectCollidableFv();
void initEntity__16ObjectCollidableFf();
void registerEntity__16ObjectCollidableFff();
void getSolidityCenter__16ObjectCollidableCFv();
#pragma explicit_zero_data on
f32 lbl_1_data_1D9F8 = 600.0f;
f32 lbl_1_data_1D9FC = 100.0f;
f32 lbl_1_data_1DA00 = 2.0f;
f32 lbl_1_data_1DA04 = 0.2f;
void* lbl_1_data_1DA08[62] = {0, 0, (void*)fn_1_269B48, (void*)fn_1_268CB8, (void*)drawDebug__6ObjectFv, (void*)fn_1_268DC0, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_269B40, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)fn_1_2699A8, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_269AB4, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)fn_1_269368, (void*)fn_1_2696B4, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)fn_1_269B38, (void*)fn_1_268DBC, 0};
#pragma explicit_zero_data reset
}
