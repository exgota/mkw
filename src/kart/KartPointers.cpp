// KartTire / KartTireFront / KartTireFrontBike / KartTireRearBike
// Semantics informed by Kinoko (MIT, Copyright (c) 2024-2025 Kinoko)
// source/game/kart/KartTire.hh and Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartWheel.hpp

#include "KartBody.hpp"
#include "KartDispParams.hpp"
#include "KartObjectProxy.hpp"
#include "KartWheel.hpp"
#include "KartWheelPhysics.hpp"
#include "model/ModelDirector.hpp"

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

namespace Kart {

namespace {

class KartWheelFront : public KartWheel {
public:
  EGG::Matrix34f mRotMtx; // 0xa0
};
static_assert(sizeof(KartWheelFront) == 0xd0);

static inline void setVtable(KartPart* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

} // namespace

} // namespace Kart

extern "C" {

extern void* lbl_1_data_3AF0[18];
extern void* lbl_1_data_3B38[18];
extern void* lbl_1_data_3B80[18];
extern void* lbl_1_data_3BC8[18];
extern void* lbl_1_data_3C10[18];

void* __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(Kart::KartPart* self, const Kart::KartSettings* settings, u32 partType);
void setVisible__Q24Kart8KartPartFb();
void load__Q24Kart8KartPartFPv();
void createModelDirectors__Q24Kart8KartPartFPv();
void updateClipDistance__Q24Kart8KartPartFv();
void applyStarColors__Q24Kart8KartPartFv();
void updateVisibility__Q24Kart8KartPartFv();
void KartTire_destroy();
void KartTire_vf_0x24();
void KartWheelFront_destroy();
void KartWheelBikeFront_destroy();
void setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f();
void setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f();
void toggleModelVisible__Q24Kart8KartPartFb();
void setTEVSwapMode__Q24Kart8KartPartFv();
void updateModelDrawPriority__Q24Kart8KartPartFUl();

bool KartBRRESHandle_loadLeftBackWheelModel(void* handle, ModelDirector* model);
bool KartBRRESHandle_loadLeftFrontWheelModel(void* handle, ModelDirector* model);
bool KartBRRESHandle_loadRightBackWheelModel(void* handle, ModelDirector* model);
bool KartBRRESHandle_loadRightFrontWheelModel(void* handle, ModelDirector* model);
bool KartBRRESHandle_loadBikeFrontWheelModel(void* handle, ModelDirector* model);
bool KartBRRESHandle_loadBikeBackWheelModel(void* handle, ModelDirector* model);
const KartPartsDispParams* various_stuff_get_kart_parts_disp_params(const Kart::KartObjectProxy* self);

Kart::KartWheel* KartTire_ct(Kart::KartWheel* self, const Kart::KartSettings* settings,
                             u32 isLeft, u32 bspWheelIdx);
void KartTire_init(Kart::KartWheel* self, u32 wheelIdx, void* handle);
void KartTire_createPhysics(Kart::KartWheel* self, u32 wheelIdx);
void KartTire_initBsp(Kart::KartWheel* self);
bool KartTire_loadModel(Kart::KartWheel* self, void* handle);
bool KartWheelFront_loadModel(Kart::KartWheel* self, void* handle);
void KartWheelFront_createPhysics(Kart::KartWheel* self, u32 wheelIdx);
void KartTire_updateMatrix(Kart::KartWheel* self);
void fn_1_8AA88(Kart::KartWheel* self);
void KartWheelFront_updateMatrix(Kart::KartWheelFront* self);
void KartWheelBikeFront_createPhysics(Kart::KartWheel* self, u32 wheelIdx);
bool KartWheelBikeFront_loadModel(Kart::KartWheel* self, void* handle);
void KartWheelBikeFront_updateMatrix(Kart::KartWheel* self);
void KartWheelBikeRear_createPhysics(Kart::KartWheel* self, u32 wheelIdx);
bool KartWheelBikeRear_loadModel(Kart::KartWheel* self, void* handle);
void KartWheelBikeRear_updateMatrix(Kart::KartWheel* self);
void fn_1_8B004(Kart::KartWheelFront* self);
void* fn_1_8B170(Kart::KartWheel* self, s32 flag);
void* KartWheelBikeRear_destroy(Kart::KartWheel* self, s32 flag);

static inline void setBase3(EGG::Matrix34f& m, const EGG::Vector3f& v) {
  m.mtx[0][3] = v.x;
  m.mtx[1][3] = v.y;
  m.mtx[2][3] = v.z;
}

static inline void updateWheelRot(Kart::KartWheel* self) {
  const Kart::KartBody* body = self->kartBody();
  f32 delta = 0.0f;
  f32 effRadius = self->wheelPhysics->effectiveRadius;
  f32 speed = body->mWheelRotSpeed;
  if (effRadius > 0.0f) {
    delta = speed / effRadius;
  }
  self->mRotX += delta;
  if (self->mRotX > 6.2831855f) {
    self->mRotX -= 6.2831855f;
  } else if (self->mRotX < -6.2831855f) {
    self->mRotX += 6.2831855f;
  }
}

Kart::KartWheel* KartTire_ct(Kart::KartWheel* self, const Kart::KartSettings* settings,
                             u32 isLeft, u32 bspWheelIdx) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 2);
  Kart::setVtable(self, lbl_1_data_3C10);
  self->xMirrored = isLeft;
  self->bspWheelIdx = bspWheelIdx;
  self->mRotX = 0.0f;
  return self;
}

void KartTire_init(Kart::KartWheel* self, u32 wheelIdx, void* handle) {
  self->createPhysics(wheelIdx);
  self->wheelPhysics->init();
  self->createModelDirectors(handle);
}

void KartTire_createPhysics(Kart::KartWheel* self, u32 wheelIdx) {
  self->wheelPhysics = new Kart::KartWheelPhysics(wheelIdx, 1);
}

void KartTire_initBsp(Kart::KartWheel* self) {
  self->wheelPhysics->setBsp();
}

bool KartTire_loadModel(Kart::KartWheel* self, void* handle) {
  bool loaded;
  if (self->xMirrored == 0) {
    loaded = KartBRRESHandle_loadRightBackWheelModel(handle, self->mModel);
    if (!loaded) {
      loaded = KartBRRESHandle_loadLeftBackWheelModel(handle, self->mModel);
    }
  } else {
    loaded = KartBRRESHandle_loadRightFrontWheelModel(handle, self->mModel);
    if (!loaded) {
      loaded = KartBRRESHandle_loadLeftFrontWheelModel(handle, self->mModel);
    }
  }
  return loaded;
}

bool KartWheelFront_loadModel(Kart::KartWheel* self, void* handle) {
  if (self->xMirrored == 0) {
    return KartBRRESHandle_loadLeftBackWheelModel(handle, self->mModel);
  }
  return KartBRRESHandle_loadLeftFrontWheelModel(handle, self->mModel);
}

void KartWheelFront_createPhysics(Kart::KartWheel* self, u32 wheelIdx) {
  self->wheelPhysics = new Kart::KartWheelPhysics(wheelIdx, 0);
}

void KartTire_updateMatrix(Kart::KartWheel* self) {
  if (!self->mModel->isLoaded()) {
    return;
  }
  updateWheelRot(self);

  EGG::Vector3f pos = self->wheelPhysics->wheelPos;
  f32 x, y, z;
  x = self->mTransfoMtx.mtx[0][1];
  y = self->mTransfoMtx.mtx[1][1];
  z = self->mTransfoMtx.mtx[2][1];
  EGG::Vector3f up;
  up.x = x;
  up.y = y;
  up.z = z;
  pos += up;
  setBase3(self->mTransfoMtx, pos);

  self->mTranslationMtx.makeR(EGG::Vector3f(self->mRotX, 0.0f, 0.0f));
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);

  const EGG::Vector3f& scale = self->getScale();
  const KartPartsDispParams* disp = various_stuff_get_kart_parts_disp_params(self);
  EGG::Vector3f scaled;
  scaled.x = disp->rearTiresScale.x * scale.x;
  scaled.y = disp->rearTiresScale.y * scale.y;
  scaled.z = disp->rearTiresScale.z * scale.z;
  self->mModel->setScale(scaled);
  self->mModel->setMtx(self->mTransfoMtx);
}

void fn_1_8AA88(Kart::KartWheel* self) {
  updateWheelRot(self);
}

void KartWheelFront_updateMatrix(Kart::KartWheelFront* self) {
  if (!self->mModel->isLoaded()) {
    return;
  }
  updateWheelRot(self);

  const Kart::KartBody* body = self->kartBody();
  f32 steerAngle = body->mHandleAngle;
  f32 steerRad = 0.017453292f * steerAngle;
  EGG::Vector3f rot;
  rot.x = self->mRotX;
  rot.y = steerRad;
  rot.z = 0.0f;
  self->mRotMtx.makeR(rot);

  EGG::Matrix34f mtx;
  self->mTransfoMtx.multiplyTo(self->mRotMtx, mtx);
  EGG::Vector3f pos = self->wheelPhysics->wheelPos;
  setBase3(mtx, pos);

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(mtx);
}

void KartWheelBikeFront_createPhysics(Kart::KartWheel* self, u32 wheelIdx) {
  self->wheelPhysics = new Kart::KartWheelPhysics(wheelIdx, 0);
}

bool KartWheelBikeFront_loadModel(Kart::KartWheel* self, void* handle) {
  return KartBRRESHandle_loadBikeFrontWheelModel(handle, self->mModel);
}

void KartWheelBikeFront_updateMatrix(Kart::KartWheel* self) {
  if (!self->mModel->isLoaded()) {
    return;
  }
  updateWheelRot(self);

  EGG::Matrix34f rotMtx;
  rotMtx.makeR(EGG::Vector3f(self->mRotX, 0.0f, 0.0f));
  self->mTransfoMtx.multiplyTo(rotMtx, self->mTransfoMtx);
  EGG::Vector3f pos = self->wheelPhysics->wheelPos;
  setBase3(self->mTransfoMtx, pos);

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(self->mTransfoMtx);
}

void KartWheelBikeRear_createPhysics(Kart::KartWheel* self, u32 wheelIdx) {
  self->wheelPhysics = new Kart::KartWheelPhysics(wheelIdx, 1);
}

bool KartWheelBikeRear_loadModel(Kart::KartWheel* self, void* handle) {
  return KartBRRESHandle_loadBikeBackWheelModel(handle, self->mModel);
}

void KartWheelBikeRear_updateMatrix(Kart::KartWheel* self) {
  if (!self->mModel->isLoaded()) {
    return;
  }
  updateWheelRot(self);

  EGG::Vector3f rot(self->mRotX, 0.0f, 0.0f);
  self->mTranslationMtx.makeR(rot);
  EGG::Matrix34f mtx;
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, mtx);
  EGG::Vector3f pos = self->wheelPhysics->wheelPos;
  setBase3(mtx, pos);

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(mtx);
}

void fn_1_8B004(Kart::KartWheelFront* self) {
  if (!self->mModel->isLoaded()) {
    return;
  }
  updateWheelRot(self);

  const Kart::KartBody* body = self->kartBody();
  f32 steerAngle = body->mHandleAngle;
  f32 steerRad = 0.017453292f * steerAngle;
  EGG::Vector3f rot;
  rot.x = self->mRotX;
  rot.y = steerRad;
  rot.z = 0.0f;
  self->mRotMtx.makeR(rot);

  EGG::Matrix34f mtx;
  self->mTransfoMtx.multiplyTo(self->mRotMtx, mtx);
  EGG::Vector3f pos = self->wheelPhysics->wheelPos;
  setBase3(mtx, pos);

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(mtx);
}

void* fn_1_8B170(Kart::KartWheel* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    ::operator delete(self);
  }
  return self;
}

void* KartWheelBikeRear_destroy(Kart::KartWheel* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    ::operator delete(self);
  }
  return self;
}

void* lbl_1_data_3AF0[18] = {
  nullptr,
  nullptr,
  (void*)&fn_1_8B170,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartWheelBikeFront_loadModel,
  (void*)&fn_1_8B004,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&KartTire_vf_0x24,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartWheelBikeFront_createPhysics,
};

void* lbl_1_data_3B38[18] = {
  nullptr,
  nullptr,
  (void*)&KartWheelBikeRear_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartWheelBikeRear_loadModel,
  (void*)&KartWheelBikeRear_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&KartTire_vf_0x24,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartWheelBikeRear_createPhysics,
};

void* lbl_1_data_3B80[18] = {
  nullptr,
  nullptr,
  (void*)&KartWheelBikeFront_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartWheelBikeFront_loadModel,
  (void*)&KartWheelBikeFront_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&KartTire_vf_0x24,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartWheelBikeFront_createPhysics,
};

void* lbl_1_data_3BC8[18] = {
  nullptr,
  nullptr,
  (void*)&KartWheelFront_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartWheelFront_loadModel,
  (void*)&KartWheelFront_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&KartTire_vf_0x24,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartWheelFront_createPhysics,
};

void* lbl_1_data_3C10[18] = {
  nullptr,
  nullptr,
  (void*)&KartTire_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartTire_loadModel,
  (void*)&KartTire_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&KartTire_vf_0x24,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartTire_createPhysics,
};

} // extern "C"
