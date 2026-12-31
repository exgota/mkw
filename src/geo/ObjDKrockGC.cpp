#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>
// Rolling boulders follow a rail horizontally and bounce against the course.
#pragma legacy_struct_alignment off
#include "geo/obj/ObjectEffect.hpp"
#include "field/CourseModel.hpp"
#include "kart/KartObjectProxy.hpp"

struct Rock : ObjectCollidable {
  enum State { Rolling, Broken };
  State state;
  f32 initialHeight;
  EGG::Vector3f velocity;
  f32 rollSpeed;
  u32 unkC8;
  s32 timer;
  EGG::Effect* debris;
  u32 unkD4;
  EGG::Matrix34f initialTransform;
  f32 angle;
  bool canReact;

  static f32 pi() { return 3.1415927f; }
  static f32 radiansPerDegree() { return 0.017453292f; }

};

// Tuning values. The names are guesses from how this file uses them.
f32 rockRollSpeed = 3.0f;
f32 rockBounceFactor = 0.3f;
f32 rockUnused = 3.0f;
f32 rockMinSoundVelocity = 8.0f;

extern "C" {
extern void* lbl_1_data_1C708[];
extern const EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
void __dl__FPv(void*);
void fn_1_800C4(Kart::KartObjectProxy*, int);
void makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f&, EGG::Matrix34f&);
void makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f&, const EGG::Vector3f&, EGG::Matrix34f&);
void setScale__Q23EGG6EffectFf(EGG::Effect*, f32);
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect*, const EGG::Matrix34f*);

Rock* __ct__11ObjDKrockGCFRCQ26System13MapdataGeoObj(Rock* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  1.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1C708;
  self->debris = new EGG::Effect("rk_DKrockGC", 0);
  return self;
}

void* ObjDKRockGC_destroy(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void ObjDKRockGC_onStart(Rock* self) {
  self->mRail->init(0.0f, 0);
  self->mRail->setSpeed(self->mGobj->getSetting(2));
  self->mRail->calc();
  Field::RailInterpolator* rail = self->mRail;
  self->initialHeight = rail->getCurPos().y;
  self->setPositionY(self->initialHeight);
  EGG::Vector3f tangent = rail->getCurTangentDir();
  tangent.normalise();
  self->setUpAndForward(RKSystem_ey, tangent);
  self->updateMatrix();
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) self->initialTransform(i,j) = self->mTransform(i,j);
  }
  self->angle = 0.0f;
  self->rollSpeed = rockRollSpeed;
  self->timer = self->mGobj->getSetting(0);
  self->velocity.y = self->mGobj->getSetting(3);
  self->linkSound(0);
  self->canReact = true;
  self->mShadowModel->setMtx(self->getTransform());
}

void fn_1_25F1D8() {}

void fn_1_25F3B4(Rock*);
void fn_1_25F4B4(Rock*);
void fn_1_25F568(Rock*) NEVER_INLINE;
void fn_1_25F6AC(Rock*) NEVER_INLINE;
void fn_1_25F9DC(Rock*, EGG::Vector3f) NEVER_INLINE;
void fn_1_25FC0C(Rock*);

void ObjDKRockGC_update(Rock* self) {
  switch (self->state) {
  case Rock::Rolling: fn_1_25F3B4(self); break;
  case Rock::Broken: fn_1_25F4B4(self); break;
  }
  --self->timer;
  EGG::Vector3f velocity = Vec3_scale(self->mRail->getCurTangentDir(), self->mRail->getSpeedPerFrame());
  self->velocity.set(velocity.x, self->velocity.y, velocity.z);
}

static inline void followRail(Rock* self) {
  EGG::Vector3f pos = self->mRail->getCurPos();
  self->mDirtyFlags |= Object::DIRTY_POSITION;
  f32 x = pos.x;
  f32 z = pos.z;
  self->mPosition.x = x;
  // The original marks the transform dirty separately for each axis.
  (volatile u16&)self->mDirtyFlags = self->mDirtyFlags | Object::DIRTY_POSITION;
  self->mPosition.z = z;
}

void fn_1_25F3B4(Rock* self) {
  if (self->mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END)
    fn_1_25F9DC(self, RKSystem_ey);
  followRail(self);
  self->velocity.y -= 2.0f;
  self->addPosition(self->velocity);
  fn_1_25F6AC(self);
  fn_1_25F568(self);
}

void fn_1_25F4B4(Rock* self) {
  if (self->timer < 0) fn_1_25FC0C(self);
}

void fn_1_25F568(Rock* self) {
  EGG::Matrix34f orientation, roll, transform;
  EGG::Vector3f tangent = self->mRail->getCurTangentDir();
  tangent.y = 0.0f;
  tangent.normalise();
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(tangent, orientation);
  f32 rollSpeed = self->rollSpeed;
  self->angle += rollSpeed * Rock::radiansPerDegree();
  roll.makeIdentity();
  roll.makeR(EGG::Vector3f(self->angle, 0.0f, 0.0f));
  orientation.multiplyTo(roll, transform);
  self->setTransform(transform);
}

static inline void placeSmoke(EGG::Matrix34f& matrix, const EGG::Vector3f& position) {
  matrix(0,3) = position.x;
  matrix(1,3) = position.y;
  matrix(2,3) = position.z;
}
void fn_1_25F6AC(Rock* self) {
  Field::ColInfo info;
  f32 height = self->mScale.x * 240.0f;
  f32 radius = 50.0f;
  if (Field::CourseModel::spInstance->checkSphereFull(
          Vec3_add(self->mPosition, EGG::Vector3f(0.0f, -(height - radius), 0.0f)),
          VEC_INFINITY, 0x20e80fff, &info, lbl_1_rodata_16FAC, radius, 0)) {
    self->velocity.y *= -rockBounceFactor;
    self->rollSpeed += 1.0f;
    f32 maxSpeed = self->mGobj->getSetting(2) * 360.0f / ((self->mScale.x * 480.0f) * Rock::pi());
    if (self->rollSpeed > maxSpeed) self->rollSpeed = maxSpeed;
    self->setPosition(Vec3_add(self->mPosition, info.tangentOff));
    if (self->velocity.y > 0.5f) self->startSoundLimited(0x372, self->mScale.x);
    else self->holdSoundLimited(0x376, self->mScale.x);
    bool hidden = isHiddenOnAllScreens(self);
    if (self->velocity.y > rockMinSoundVelocity &&
        System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1 && !hidden) {
      EGG::Effect smoke("rk_DKrockGCSmk", 0);
      EGG::Matrix34f matrix;
      EGG::Vector3f normal = info.floorNrm;
      normal.normalise();
      EGG::Vector3f tangent = self->mRail->getCurTangentDir();
      tangent.y = 0.0f;
      tangent.normalise();
      makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, tangent, matrix);
      placeSmoke(matrix, VEC3_sub(self->mPosition,
          Vec3_scale(Vec3_scale(RKSystem_ey, 240.0f), self->mScale.x)));
      smoke.create();
      setScale__Q23EGG6EffectFf(&smoke, self->mScale.x);
      setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&smoke, &matrix);
      smoke.calc();
    }
  }
}

void fn_1_25F9DC(Rock* self, EGG::Vector3f normal) {
  EGG::Matrix34f matrix;
  EGG::Vector3f tangent;
  if (normal.x == 0.0f && normal.z == 0.0f) tangent.set(1.0f, 0.0f, 0.0f);
  else tangent.set(-normal.z, 0.0f, normal.x);
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, tangent, matrix);
  matrix(0,3) = self->mPosition.x;
  matrix(1,3) = self->mPosition.y;
  matrix(2,3) = self->mPosition.z;
  if (!isHiddenOnAllScreens(self)) {
    self->debris->create();
    self->debris->setScale(self->mScale.x);
    self->debris->setMtx(&matrix);
    self->debris->calc();
  }
  self->state = Rock::Broken;
  self->mRail->init(0.0f, 0);
  self->mRail->setSpeed(self->mGobj->getSetting(2));
  self->setPositionY(self->initialHeight);
  self->setVisible(false);
  self->disableCollision();
  self->startSoundLimited(0x375, self->mScale.x);
  if (self->mGobj->getSetting(4) == 1) self->startSoundLimited(0x374, self->mScale.x);
}

void fn_1_25FC0C(Rock* self) {
  self->state = Rock::Rolling;
  self->rollSpeed = rockRollSpeed;
  self->velocity.y = self->mGobj->getSetting(3);
  self->timer = self->mGobj->getSetting(1);
  self->setVisible(true);
  self->enableCollision();
  self->canReact = true;
}

int ObjDKRockGC_onCollision(Rock* self, Kart::KartObjectProxy* kart, int reaction, int hit, EGG::Vector3f& push) {
  switch (hit) {
  case 0:
    if (self->mScale.x < 1.0f) {
      if (MapObjManager::spInstance->mIsTimeTrial || MapObjManager::spInstance->mIsOnline) {
        if (!kart->isGhost() || System::RaceConfig::spInstance->isTimeAttackReplay()) fn_1_25F9DC(self, push);
        reaction = 0;
      } else {
        fn_1_25F9DC(self, push);
        if (self->canReact) {
          fn_1_800C4(kart, 0);
          self->canReact = false;
        }
        reaction = 0x12;
      }
    }
    break;
  case 3:
  case 5:
    fn_1_25F9DC(self, push);
    if (self->canReact && self->mScale.x > 1.0f) {
      fn_1_800C4(kart, 1);
      self->canReact = false;
    }
    break;
  }
  return reaction;
}

int ObjDKRockGC_onItemCollision(Rock* self, void* item, int reaction, int hit, EGG::Vector3f& push) {
  if (!item) {
    if (self->state != Rock::Broken) fn_1_25F9DC(self, RKSystem_ey);
    return reaction;
  }
  if (hit == 3) fn_1_25F9DC(self, push);
  return reaction;
}

void ObjDKRockGC_updateShadow(Rock* self) {
  ShadowModelDirector* shadow = self->mShadowModel;
  if (shadow) {
    EGG::Matrix34f matrix;
    shadow->getMtx(matrix);
    matrix(0,3) = self->mPosition.x;
    matrix(1,3) = self->mPosition.y;
    matrix(2,3) = self->mPosition.z;
    shadow->setMtx(matrix);
    self->mShadowModel->setScale(Vec3_scale(self->mScale, 0.8f));
  }
}

const EGG::Vector3f& ObjDKRockGC_getCollisionTranslation(Rock* self) { return self->velocity; }
int ObjDKRockGC_getShadowListIdx() { return 1; }
int ObjDKRockGC_getPropertiesBitfield() { return 1; }
}

inline EGG::Vector3f::~Vector3f() {}

extern "C" {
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
void loadAnimations__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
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
void isSolid__16ObjectCollidableCFv();
void registerManagedObject__16ObjectCollidableFv();
void initEntity__16ObjectCollidableFf();
void registerEntity__16ObjectCollidableFff();
void getSolidityCenter__16ObjectCollidableCFv();

void* lbl_1_data_1C708[60] = {
    0,
    0,
    (void*)ObjDKRockGC_destroy,
    (void*)ObjDKRockGC_onStart,
    (void*)drawDebug__6ObjectFv,
    (void*)ObjDKRockGC_update,
    (void*)vf18__6ObjectFv,
    (void*)updateModel__6ObjectFv,
    (void*)init__16ObjectCollidableFv,
    (void*)getId__6ObjectCFv,
    (void*)getName__6ObjectCFv,
    (void*)ObjDKRockGC_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv,
    (void*)getBrresName__6ObjectCFv,
    (void*)getSubFileName__6ObjectCFv,
    (void*)getLowModelName__6ObjectCFv,
    (void*)getShadowModelName__6ObjectCFv,
    (void*)loadModels__6ObjectFv,
    (void*)loadModels__6ObjectFP5Light,
    (void*)loadGraphics__6ObjectFP5Light,
    (void*)loadShadow__6ObjectFv,
    (void*)loadSound__6ObjectFv,
    (void*)loadClipInfo__6ObjectFv,
    (void*)loadAnimations__6ObjectFv,
    (void*)loadCollision__16ObjectCollidableFv,
    (void*)loadRoute__6ObjectFv,
    (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__6ObjectFv,
    (void*)ObjDKRockGC_updateShadow,
    (void*)updateCollision__16ObjectCollidableFv,
    (void*)updateModelScale__6ObjectFv,
    (void*)updateShadowScale__6ObjectFv,
    (void*)ObjDKRockGC_getShadowListIdx,
    (void*)vf84__6ObjectFv,
    (void*)resizeEntity__6ObjectFff,
    (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv,
    (void*)enableCollision__6ObjectFv,
    (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv,
    (void*)getCollisionDiameter__16ObjectCollidableCFv,
    (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv,
    (void*)usesShadowMatrix__6ObjectFv,
    (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv,
    (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction,
    (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)ObjDKRockGC_onCollision,
    (void*)ObjDKRockGC_onItemCollision,
    (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f,
    (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f,
    (void*)ObjDKRockGC_getCollisionTranslation,
    (void*)isSolid__16ObjectCollidableCFv,
    (void*)registerManagedObject__16ObjectCollidableFv,
    (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff,
    (void*)getSolidityCenter__16ObjectCollidableCFv,
    0,
};
}
