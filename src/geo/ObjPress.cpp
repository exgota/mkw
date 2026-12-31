#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>
// The press winds up, falls, plays its impact animation in both directions and rises again.
#pragma legacy_struct_alignment off
#include "geo/obj/ObjectEffect.hpp"
#include "model/AnmDirector.hpp"
#include "field/ObjectCollisionConvexHull.hpp"
#include "field/CourseModel.hpp"
#include "kart/KartObjectProxy.hpp"

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f&, int);
}

struct ObjPress : ObjectCollidable {
  virtual void tryFall();
  virtual void impactEffect();

  enum State { Waiting, Windup, Falling, Impact, Rising };
  State state;
  int reverse;
  int windup;
  int delay;
  int frames;
  u32 unkC4;
  f32 speed;
  u32 unkCC;
  f32 top;
  u32 unkD4;
  f32 ground;
  EGG::Effect* effect;
  int hitId;
  EGG::Vector3f forward;
  bool unkF0;
  bool justHit;
};

struct HitTable {
  u8 _00[0xc];
  s16** rows;
  s16* indices;
};

extern "C" {
extern void* lbl_1_data_1D7B0[];
extern char lbl_1_data_1D8AC[], lbl_1_data_1D8A4[];
extern void* spInstance__13DriverManager;
extern void* spInstance__13CameraManager;
extern u32* const lbl_1_rodata_16FAC;
extern EGG::Vector3f VEC_INFINITY;
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
void __dl__FPv(void*);
void fn_1_27D8B8(void*, const EGG::Vector3f&, const EGG::Vector3f&, f32, int, int, int, int);
void startShake__13CameraManagerFP8ClipInfolll(void*, ClipInfo*, int, int, int);
s16 getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(Kart::KartObjectProxy*);

static f32 lbl_1_data_1D790 = 3.0f;
static f32 lbl_1_data_1D794 = 2.0f;
static f32 lbl_1_data_1D798 = 10.0f;
static f32 range = 5000.0f;
static f32 farFrames = 90.0f;
static f32 midFrames = 60.0f;
static f32 nearFrames = 30.0f;
static f32 reach = 2500.0f;

ObjPress* __ct__8ObjPressFRCQ26System13MapdataGeoObj(ObjPress* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  1.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, "press");
  *(void***)self = lbl_1_data_1D7B0;
  self->effect = new EGG::Effect("rk_press", 0);
  self->hitId = (u16)MapObjManager::spInstance->mObjFlow->getObjectIdByName("Press") + 1;
  return self;
}

void* ObjPress_onStart(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void fn_1_2674B8(ObjPress*);
void fn_1_267288(ObjPress* self) {
  self->state = ObjPress::Waiting;
  self->reverse = 0;
  fn_1_2674B8(self);
  self->top = self->mPosition.y;
  for (;;) {
    self->setPositionY(self->mPosition.y - 100.0f);
    Field::ColInfo info;
    f32 radius = 20.0f;
    EGG::Vector3f offset(0.0f, radius, 0.0f);
    EGG::Vector3f center = Vec3_add(self->mPosition, offset);
    if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff,
                                                        &info, lbl_1_rodata_16FAC, radius, 0)) {
      self->setPosition(Vec3_add(self->mPosition, info.tangentOff));
      self->ground = self->mPosition.y;
      self->setPositionY(self->top);
      break;
    }
  }
  self->loadSound();
  self->linkSound(self->getId());
  EGG::Matrix34f rotation;
  rotation.makeR(self->getRotation());
  self->forward = Field::getColumn(rotation, 2);
  self->forward.normalise();
  self->justHit = false;
}

void fn_1_2674B8(ObjPress* self) {
  self->frames = 0;
  self->delay = self->mGobj->getSetting(1);
  self->windup = 0;
}

void fn_1_2677A0(ObjPress*);
void fn_1_2677DC(ObjPress*);
void fn_1_26780C(ObjPress*);
void fn_1_2678FC(ObjPress*);
void ObjPress_updateColliding(ObjPress*) NEVER_INLINE;
void fn_1_267C14(ObjPress*);
void fn_1_267CD8(ObjPress*);
void fn_1_267D98(ObjPress*);
void fn_1_267DB4(ObjPress*);
void fn_1_267E64(ObjPress*);

void ObjPress_update(ObjPress* self) {
  self->justHit = false;
  switch (self->state) {
  case ObjPress::Waiting: self->tryFall(); break;
  case ObjPress::Windup: fn_1_2677A0(self); break;
  case ObjPress::Falling: fn_1_2677DC(self); break;
  case ObjPress::Impact: fn_1_26780C(self); break;
  case ObjPress::Rising: fn_1_2678FC(self); break;
  }
}

void ObjPress_tryFall_80777A90(ObjPress* self) {
  if (--self->delay == 0) fn_1_267CD8(self);
}

void fn_1_2677A0(ObjPress* self) {
  f32 y = self->mPosition.y;
  self->setPositionY(y + 10.0f);
  if (--self->windup == 0) self->state = ObjPress::Falling;
}

void fn_1_2677DC(ObjPress* self) {
  f32 y = self->mPosition.y;
  self->speed -= lbl_1_data_1D790;
  self->setPositionY(self->speed + y);
  ObjPress_updateColliding(self);
}

void fn_1_26780C(ObjPress* self) {
  if (--self->frames == 0) {
    switch (self->reverse) {
    case 0: fn_1_267E64(self); break;
    case 1: self->state = ObjPress::Rising; break;
    }
  }
}

void fn_1_2678FC(ObjPress* self) {
  f32 y = self->mPosition.y;
  y = lbl_1_data_1D798 + y;
  if (y >= self->top) {
    self->setPositionY(self->top);
    fn_1_267D98(self);
  } else {
    self->setPositionY(y);
  }
}

void ObjPress_updateColliding(ObjPress* self) {
  Field::ColInfo info;
  f32 radius = 10.0f;
  EGG::Vector3f offset(0.0f, radius, 0.0f);
  EGG::Vector3f center = Vec3_add(self->mPosition, offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff,
                                                      &info, lbl_1_rodata_16FAC, radius, 0)) {
    self->speed = 0.0f;
    self->setPosition(Vec3_add(self->mPosition, info.tangentOff));
    fn_1_267C14(self);
    startShake__13CameraManagerFP8ClipInfolll(spInstance__13CameraManager, self->getClipInfo(), 0, 0, 0x22);
    self->impactEffect();
    self->startSoundLimited(0x29b, 0.0f);
    self->justHit = true;
  }
}

void ObjPress_updateEffect_80777EF8(ObjPress* self) {
  if (!isHiddenOnAllScreens(self)) {
    self->effect->create();
    self->effect->setPos(self->mPosition);
    self->effect->setScale(self->mScale);
    self->effect->calc();
  }
}

void fn_1_267C14(ObjPress* self) {
  fn_1_267DB4(self);
  self->state = ObjPress::Impact;
}

void fn_1_267CCC(ObjPress* self) { self->state = ObjPress::Rising; }

void fn_1_267CD8(ObjPress* self) {
  self->state = ObjPress::Windup;
  self->windup = 10;
  EGG::Vector3f distance = Vec3_scale(self->forward, reach);
  EGG::Vector3f end = Vec3_add(self->mPosition, distance);
  int nearTime = nearFrames;
  int midTime = midFrames;
  int farTime = farFrames;
  fn_1_27D8B8(spInstance__13DriverManager, self->mPosition, end, range, farTime, midTime, nearTime, 12);
}

void fn_1_267D8C(ObjPress* self) { self->state = ObjPress::Falling; }

void fn_1_267D98(ObjPress* self) {
  self->state = ObjPress::Waiting;
  self->delay = self->mGobj->getSetting(2);
}

static inline void playImpact(ObjPress* self, u32 index, f32 rate) {
  self->mModel->mAnmDirector->play(index, 0.0f, rate);
}

void fn_1_267DB4(ObjPress* self) {
  playImpact(self, 0, lbl_1_data_1D794);
  playImpact(self, 1, lbl_1_data_1D794);
  self->frames = self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->getFrameCount() / lbl_1_data_1D794;
  self->reverse = 0;
}

void fn_1_267E64(ObjPress* self) {
  f32 frames = self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->getFrameCount();
  self->mModel->mAnmDirector->play(0, frames, -lbl_1_data_1D794);
  self->mModel->mAnmDirector->play(1, frames, -lbl_1_data_1D794);
  self->frames = frames / lbl_1_data_1D794;
  self->reverse = 1;
}

int ObjPress_onCollision(ObjPress* self, Kart::KartObjectProxy* kart, int reaction) {
  bool inside = false;
  float x = kart->getPos().x - self->mPosition.x;
  float z = kart->getPos().z - self->mPosition.z;
  if ((x > 0.0f ? x : -x) < 430.0f && (z > 0.0f ? z : -z) < 430.0f) inside = true;
  if ((self->state == ObjPress::Falling || self->justHit) && inside) {
    s16 index = getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(kart);
    HitTable* table = (HitTable*)MapObjManager::spInstance->mHitTableKart;
    reaction = table->rows[table->indices[self->hitId]][index];
  }
  return reaction;
}

void ObjPress_loadCollision(ObjPress* self) {
  EGG::Vector3f vertices[] = {
    Vec3_scale(EGG::Vector3f(37.5f, 0.0f, 43.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(43.0f, 0.0f, 38.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(37.5f, 0.0f, -43.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(43.0f, 0.0f, 38.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(-37.5f, 0.0f, -43.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(-43.0f, 0.0f, -38.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(-37.5f, 0.0f, 43.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(-43.0f, 0.0f, 38.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(40.0f, 143.8f, 46.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(45.5f, 143.8f, 40.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(40.0f, 143.8f, -46.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(45.5f, 143.8f, -40.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(-40.0f, 143.8f, -46.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(-45.5f, 143.8f, -40.5f), 10.0f),
    Vec3_scale(EGG::Vector3f(-40.0f, 143.8f, 46.0f), 10.0f),
    Vec3_scale(EGG::Vector3f(-45.5f, 143.8f, 40.5f), 10.0f),
  };
  self->mCollision = new Field::ObjectCollisionConvexHull(16, vertices);
}

void ObjPress_loadAnimations(ObjPress* self) {
  if (self->mModel) {
    const char* name = System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1 ?
        self->getSubFileName() : self->getLowModelName();
    nw4r::g3d::ResFile file;
    ModelDirector::bindResFile(file, 1, lbl_1_data_1D8AC);
    self->mModel->linkAnimation(0, file, lbl_1_data_1D8A4, ANM_TYPE_CHR, false, nullptr, 9);
    self->mModel->linkAnimation(1, file, name, ANM_TYPE_CLR, false, nullptr, 9);
  }
}

int ObjPress_getPropertiesBitfield_807787E8() { 4503601774854144.0; 700.0f; return 1; }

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
void loadShadow__6ObjectFv();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateShadow__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
void ObjPress_getShadowListIdx();
void vf84__6ObjectFv();
void resizeEntity__6ObjectFff();
void removeEntity__6ObjectFv();
void disableCollision__6ObjectFv();
void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv();
void getPosition__6ObjectFv();
void ObjPress_getCollisionDiameter();
void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv();
void usesShadowMatrix__6ObjectFv();
void getDrawPriority__16ObjectCollidableCFv();
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction();
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction();
void onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f();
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
void* lbl_1_data_1D7B0[61] = {0, 0, (void*)ObjPress_onStart, (void*)fn_1_267288, (void*)drawDebug__6ObjectFv, (void*)ObjPress_update, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjPress_getPropertiesBitfield_807787E8, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)ObjPress_loadAnimations, (void*)ObjPress_loadCollision, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)ObjPress_getShadowListIdx, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)ObjPress_getCollisionDiameter, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)ObjPress_onCollision, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)ObjPress_tryFall_80777A90, (void*)ObjPress_updateEffect_80777EF8};
char lbl_1_data_1D8A4[6] = {0x50, 0x72, 0x65, 0x73, 0x73, 0x00};
char lbl_1_data_1D8AC[76] __attribute__((aligned(4))) = {
  0x50, 0x72, 0x65, 0x73, 0x73, 0x2E, 0x62, 0x72, 0x72, 0x65, 0x73, 0x00,
  0x4E, 0x57, 0x34, 0x52, 0x3A, 0x46, 0x61, 0x69, 0x6C, 0x65, 0x64, 0x20,
  0x61, 0x73, 0x73, 0x65, 0x72, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x21, 0x28,
  0x28, 0x75, 0x33, 0x32, 0x29, 0x70, 0x20, 0x26, 0x20, 0x30, 0x78, 0x31,
  0x66, 0x29, 0x00, 0x00,
  0x67, 0x33, 0x64, 0x5F, 0x72, 0x65, 0x73, 0x66, 0x69, 0x6C, 0x65, 0x5F,
  0x61, 0x63, 0x2E, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#pragma explicit_zero_data reset
}
inline EGG::Vector3f::~Vector3f() {}
