// Pipe and Puchi Pakkun, knocked into the air by a strong hit.
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"
#include "field/CourseModel.hpp"

struct ObjPuchiPakkun : ObjectCollidable {
  bool mAirborne;
  EGG::Vector3f mVelocity;
  EGG::Vector3f mStart;
  bool mCanReact;
};

extern "C" {
extern EGG::Vector3f VEC_INFINITY;
extern const EGG::Vector3f RKSystem_ey;
extern f32 lbl_1_data_1D8F8, lbl_1_data_1D8FC, lbl_1_data_1D900;
extern void* lbl_1_data_1D908[];
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const void*, const char*);
void __dl__FPv(void*);
void fn_1_800C4(void*, int);

ObjPuchiPakkun* __ct__14ObjPuchiPakkunFRCQ26System13MapdataGeoObj(ObjPuchiPakkun* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, &gobj, nullptr);
  *(void***)self = lbl_1_data_1D908;
  return self;
}

static inline void loadAnimations(ObjPuchiPakkun* self) {
  static const char animation[16] = "puchi_pakkun";
  AnmType types[1];
  const char* names[] = {animation};
  types[0] = ANM_TYPE_CHR;
  u8 blends[] = {1};
  self->linkAnimations(names, types, 1, blends);
}

void ObjDokan_sfc_onStart(ObjPuchiPakkun* self) {
  self->mStart = self->mPosition;
  self->mAirborne = false;
  self->linkSound(0);
  self->mCanReact = true;
  if (self->getId() == 0x1aa) self->mModel->mAnmDirector->play(0, 0.0f, 1.0f);
}

void fn_1_268598(ObjPuchiPakkun*);
void fn_1_268608(ObjPuchiPakkun*);

void ObjDokan_sfc_update(ObjPuchiPakkun* self) {
  if (self->mAirborne) {
    fn_1_268598(self);
    fn_1_268608(self);
  }
}

void fn_1_268598(ObjPuchiPakkun* self) {
  self->mVelocity.y -= lbl_1_data_1D8FC;
  self->setPosition(Vec3_add(self->mPosition, self->mVelocity));
}

void fn_1_268608(ObjPuchiPakkun* self) {
  Field::ColInfo info;
  u32 flags = 0;
  f32 radius = 100.0f;
  EGG::Vector3f offset(0.0f, radius, 0.0f);
  EGG::Vector3f center = Vec3_add(self->mPosition, offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x64ebdfff, &info, &flags, radius, 0)) {
    if (flags & 0x20e80fff) {
      EGG::Vector3f& velocity = self->mVelocity;
      velocity.y *= -lbl_1_data_1D900;
      self->setPositionY(self->mPosition.y + info.tangentOff.y);
      f32 speed = EGG::Math<float>::sqrt(velocity.z * velocity.z +
          (velocity.x * velocity.x + velocity.y * velocity.y));
      if (speed < lbl_1_data_1D900 * 10.0f) {
        self->mAirborne = false;
        self->mCanReact = true;
      }
      if (self->getId() == 0x1aa) {
        self->startNewSoundLimited(0x278, 0.0f);
      } else if (self->getId() == 0x12e) {
        self->startNewSoundLimited(0x1d7, 0.0f);
      }
    } else {
      self->setPositionY(self->mPosition.y + info.tangentOff.y);
    }
  }
}

void fn_1_2687EC(ObjPuchiPakkun* self) {
  if (!self->mAirborne) {
    self->mAirborne = true;
    self->mVelocity = Vec3_scale(RKSystem_ey, lbl_1_data_1D8F8);
  }
}

int ObjDokan_sfc_onCollision(ObjPuchiPakkun* self, void* kart, int reaction, int hit) {
  if (hit == 3 || hit == 5) {
    fn_1_2687EC(self);
    if (self->mCanReact) {
      fn_1_800C4(kart, 0);
      self->mCanReact = false;
    }
  }
  return reaction;
}

int ObjDokan_sfc_onItemCollision(ObjPuchiPakkun* self, void*, int reaction, int hit) {
  if (hit == 3 || hit == 5) fn_1_2687EC(self);
  return reaction;
}

void ObjDokan_sfc_updateCollision(ObjPuchiPakkun* self) {
  if (self->getId() == 0x12e) {
    self->ObjectCollidable::updateCollision();
  } else {
    self->updateMatrix();
    EGG::Matrix34f mtx = self->mTransform;
    EGG::Vector3f pos(mtx(0, 3), mtx(1, 3), mtx(2, 3));
    pos += Vec3_scale(RKSystem_ey, 300.0f);
    mtx(0, 3) = pos.x;
    mtx(1, 3) = pos.y;
    mtx(2, 3) = pos.z;
    self->mCollision->transform(mtx, self->mScale, self->getCollisionTranslation());
  }
}

void ObjDokan_sfc_updateShadow(ObjPuchiPakkun* self) {
  ShadowModelDirector* shadow = self->mShadowModel;
  if (shadow) {
    EGG::Matrix34f mtx;
    shadow->getMtx(mtx);
    mtx(0, 3) = self->mStart.x;
    mtx(1, 3) = self->mStart.y;
    mtx(2, 3) = self->mStart.z;
    shadow->setMtx(mtx);
  }
}

void ObjDokan_sfc_loadAnimations(ObjPuchiPakkun* self) {
  if (self->getId() == 0x1aa) {
    loadAnimations(self);
  }
}

int ObjDokan_sfc_vf_0xec() { 4503601774854144.0; return 1; }
int ObjDokan_sfc_getPropertiesBitfield() { return 1; }

void* ObjDokan_sfc_destroy(void* self, int release) {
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
void loadShadow__6ObjectFv();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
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
#pragma force_active on
#pragma explicit_zero_data on
f32 lbl_1_data_1D8F8 = 100.0f;
f32 lbl_1_data_1D8FC = 2.0f;
f32 lbl_1_data_1D900 = 0.2f;
static f32 sPad1D904 = 0.0f;
void* lbl_1_data_1D908[60] = {0, 0, (void*)ObjDokan_sfc_destroy, (void*)ObjDokan_sfc_onStart, (void*)drawDebug__6ObjectFv, (void*)ObjDokan_sfc_update, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjDokan_sfc_getPropertiesBitfield, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)ObjDokan_sfc_loadAnimations, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)ObjDokan_sfc_updateShadow, (void*)ObjDokan_sfc_updateCollision, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)ObjDokan_sfc_onCollision, (void*)ObjDokan_sfc_onItemCollision, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)ObjDokan_sfc_vf_0xec};
#pragma explicit_zero_data reset
#pragma force_active reset
}
