// Layout and method names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartSuspensions.hpp and KartPart.hpp

#include "KartSus.hpp"

#include "KartBody.hpp"
#include "KartDispParams.hpp"
#include "KartWheelPhysics.hpp"
#include "model/ModelDirector.hpp"

namespace Kart {

static inline void setVtable(KartPart* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

static inline void scaleVec(EGG::Vector3f& dst, const EGG::Vector3f& b, const EGG::Vector3f& a) {
  dst.x = a.x * b.x;
  dst.y = a.y * b.y;
  dst.z = a.z * b.z;
}

static inline void copyMtx(EGG::Matrix34f& dst, const EGG::Matrix34f& src) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      dst.mtx[i][j] = src.mtx[i][j];
    }
  }
}

} // namespace Kart

extern "C" {
void __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(Kart::KartPart* self, const Kart::KartSettings* settings, u32 thing);
bool fn_1_6721C(void* handle, ModelDirector* model, Kart::KartSus* self);
bool KartBRRESHandle_loadBikeSuspensionsModel(void* handle, ModelDirector* model, Kart::KartSus* self);
bool fn_1_67910(void* handle, ModelDirector* model, Kart::KartSus* self);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
const KartPartsDispParams* various_stuff_get_kart_parts_disp_params(const Kart::KartObjectProxy* self);
const BikePartsDispParams* various_stuff_get_bike_parts_disp_params(const Kart::KartObjectProxy* self);

void KartSus_destroy();
void setVisible__Q24Kart8KartPartFb();
void load__Q24Kart8KartPartFPv();
void createModelDirectors__Q24Kart8KartPartFPv();
void updateClipDistance__Q24Kart8KartPartFv();
void vf_24__Q24Kart8KartPartFv();
void applyStarColors__Q24Kart8KartPartFv();
void updateVisibility__Q24Kart8KartPartFv();
void setTEVSwapMode__Q24Kart8KartPartFv();
void updateModelDrawPriority__Q24Kart8KartPartFUl();
void setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f();
void setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f();
void toggleModelVisible__Q24Kart8KartPartFb();

bool KartSus_loadModel(Kart::KartSus* self, void* handle);
void KartSus_reset(Kart::KartSus* self);
void KartSus_updateMatrix(Kart::KartSus* self);
bool KartSuspensionsBike_loadModel(Kart::KartSus* self, void* handle);
void KartSuspensionsBike_updateMatrix(Kart::KartSus* self);
bool fn_1_88D70(Kart::KartSus* self, void* handle);
void fn_1_88D80(Kart::KartSus* self);
void* fn_1_88FD8(Kart::KartSus* self, s32 dtor);
void* KartSuspensionsBike_destroy(Kart::KartSus* self, s32 dtor);

void* lbl_1_data_39E0[18] = {
  nullptr, nullptr,
  (void*)&fn_1_88FD8,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&fn_1_88D70,
  (void*)&fn_1_88D80,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartSus_reset,
};

void* lbl_1_data_3A28[18] = {
  nullptr, nullptr,
  (void*)&KartSuspensionsBike_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartSuspensionsBike_loadModel,
  (void*)&KartSuspensionsBike_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartSus_reset,
};

void* lbl_1_data_3A70[18] = {
  nullptr, nullptr,
  (void*)&KartSus_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartSus_loadModel,
  (void*)&KartSus_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartSus_reset,
};

Kart::KartSus* KartSus_ct(Kart::KartSus* self, const Kart::KartSettings* settings) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 0);
  Kart::setVtable(self, lbl_1_data_3A70);
  self->susPhysics = nullptr;
  return self;
}

bool KartSus_loadModel(Kart::KartSus* self, void* handle) {
  return fn_1_6721C(handle, self->mModel, self);
}

void KartSus_init(Kart::KartSus* self, void* handle, u32 wheelIdx,
                  Kart::KartWheelType wheelType, s32 bspWheelIdx) {
  self->susPhysics = new Kart::KartSusPhysics(wheelIdx, wheelType, bspWheelIdx);
  self->createModelDirectors(handle);
}

void KartSus_initPhysics(Kart::KartSus* self) {
  self->susPhysics->init();
}

void KartSus_reset(Kart::KartSus* self) {
  self->susPhysics->reset();
}

void tire0_set_initial_physics_values(Kart::KartSus* self) {
  self->susPhysics->setInitialState();
}

static inline const KartSusArmDisp* getArmDisp(Kart::KartSus* self, s32 idx) {
  return &various_stuff_get_kart_parts_disp_params(self)->susArms[idx];
}

void KartSus_updateMatrix(Kart::KartSus* self) {
  if (!self->mIsModelLoaded) {
    return;
  }

  Kart::KartSusPhysics* sp = self->susPhysics;
  EGG::Vector3f wheelPos = sp->wheelPhysics->wheelPos;
  const KartSusArmDisp* disp = getArmDisp(self, sp->getBspWheelIdx());

  EGG::Vector3f worldTop;
  EGG::Vector3f fwd;
  self->getBodyForward(fwd);

  f32 offset = disp->offset * self->getScale().y;
  Kart::KartSusPhysics* sp2 = self->susPhysics;
  EGG::Vector3f scaledRel;
  Kart::scaleVec(
      scaledRel, self->getScale(),
      EGG::Vector3f(sp2->getWheelType() == Kart::KART_WHEEL_KART_LEFT ? -disp->pos.x : disp->pos.x,
                    disp->pos.y, disp->pos.z));

  if (self->susPhysics->getWheelType() == Kart::KART_WHEEL_KART_LEFT) {
    worldTop = self->getBodyRot().multVector(scaledRel);
    f32 negOff = -offset;
    wheelPos.x += negOff * fwd.x;
    wheelPos.y += negOff * fwd.y;
    wheelPos.z += negOff * fwd.z;
  } else {
    worldTop = self->getBodyRot().multVector(scaledRel);
    wheelPos.x += offset * fwd.x;
    wheelPos.y += offset * fwd.y;
    wheelPos.z += offset * fwd.z;
  }

  self->mTransfoMtx.mtx[0][3] = worldTop.x;
  self->mTransfoMtx.mtx[1][3] = worldTop.y;
  self->mTransfoMtx.mtx[2][3] = worldTop.z;

  EGG::Vector3f yAxis;
  yAxis.x = worldTop.x - wheelPos.x;
  yAxis.y = worldTop.y - wheelPos.y;
  yAxis.z = worldTop.z - wheelPos.z;
  f32 len = yAxis.normalise();

  EGG::Vector3f xAxis;
  EGG::Vector3f zAxis;
  PlayerPointers_getBodyFront(self, &zAxis);

  xAxis.set(yAxis.y * zAxis.z - yAxis.z * zAxis.y,
            yAxis.z * zAxis.x - yAxis.x * zAxis.z,
            yAxis.x * zAxis.y - yAxis.y * zAxis.x);
  xAxis.normalise();

  zAxis.set(xAxis.y * yAxis.z - xAxis.z * yAxis.y,
            xAxis.z * yAxis.x - xAxis.x * yAxis.z,
            xAxis.x * yAxis.y - xAxis.y * yAxis.x);
  zAxis.normalise();

  self->mTransfoMtx.mtx[0][0] = xAxis.x;
  self->mTransfoMtx.mtx[1][0] = xAxis.y;
  self->mTransfoMtx.mtx[2][0] = xAxis.z;
  self->mTransfoMtx.mtx[0][1] = yAxis.x;
  self->mTransfoMtx.mtx[1][1] = yAxis.y;
  self->mTransfoMtx.mtx[2][1] = yAxis.z;
  self->mTransfoMtx.mtx[0][2] = zAxis.x;
  self->mTransfoMtx.mtx[1][2] = zAxis.y;
  self->mTransfoMtx.mtx[2][2] = zAxis.z;

  if (self->susPhysics->getWheelType() == Kart::KART_WHEEL_KART_LEFT) {
    self->mTranslationMtx.makeR(EGG::Vector3f(0.0f, 3.1415927f, 0.0f));
    self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);
  }

  EGG::Vector3f modelScale = self->getScale();
  modelScale.y = len * disp->scaleY;
  self->mModel->setScale(modelScale);
  self->mModel->setMtx(self->mTransfoMtx);
}

bool KartSuspensionsBike_loadModel(Kart::KartSus* self, void* handle) {
  return KartBRRESHandle_loadBikeSuspensionsModel(handle, self->mModel, self);
}

void KartSuspensionsBike_updateMatrix(Kart::KartSus* self) {
  if (!self->mIsModelLoaded) {
    return;
  }

  EGG::Vector3f wheelPos = self->susPhysics->wheelPhysics->wheelPos;
  const EGG::Matrix34f& forkMtx =
      static_cast<const Kart::KartBodyBike*>(self->kartBody())->mHandle.mTransfoMtx;
  Kart::copyMtx(self->mTransfoMtx, forkMtx);
  self->mTransfoMtx.mtx[0][3] = wheelPos.x;
  self->mTransfoMtx.mtx[1][3] = wheelPos.y;
  self->mTransfoMtx.mtx[2][3] = wheelPos.z;

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(self->mTransfoMtx);
}

bool fn_1_88D70(Kart::KartSus* self, void* handle) {
  return fn_1_67910(handle, self->mModel, self);
}

void fn_1_88D80(Kart::KartSus* self) {
  if (!self->mIsModelLoaded) {
    return;
  }

  const EGG::Vector3f& rearPos = various_stuff_get_bike_parts_disp_params(self)->rearArmPos;
  self->mTranslationMtx.makeT(Vec3_scale(rearPos, self->getScale().y));
  self->getBodyRot().multiplyTo(self->mTranslationMtx, self->mTransfoMtx);

  f32 tx = self->mTransfoMtx.mtx[0][3];
  f32 ty = self->mTransfoMtx.mtx[1][3];
  f32 tz = self->mTransfoMtx.mtx[2][3];
  EGG::Vector3f top(tx, ty, tz);
  const EGG::Vector3f& wheelPos = self->susPhysics->wheelPhysics->wheelPos;
  EGG::Vector3f yAxis;
  yAxis.x = top.x - wheelPos.x;
  yAxis.y = top.y - wheelPos.y;
  yAxis.z = top.z - wheelPos.z;
  f32 len = yAxis.normalise();

  EGG::Vector3f xAxis;
  EGG::Vector3f zAxis;
  PlayerPointers_getBodyFront(self, &zAxis);

  xAxis.set(yAxis.y * zAxis.z - yAxis.z * zAxis.y,
            yAxis.z * zAxis.x - yAxis.x * zAxis.z,
            yAxis.x * zAxis.y - yAxis.y * zAxis.x);
  xAxis.normalise();

  zAxis.set(xAxis.y * yAxis.z - xAxis.z * yAxis.y,
            xAxis.z * yAxis.x - xAxis.x * yAxis.z,
            xAxis.x * yAxis.y - xAxis.y * yAxis.x);
  zAxis.normalise();

  self->mTransfoMtx.mtx[0][0] = xAxis.x;
  self->mTransfoMtx.mtx[1][0] = xAxis.y;
  self->mTransfoMtx.mtx[2][0] = xAxis.z;
  self->mTransfoMtx.mtx[0][1] = yAxis.x;
  self->mTransfoMtx.mtx[1][1] = yAxis.y;
  self->mTransfoMtx.mtx[2][1] = yAxis.z;
  self->mTransfoMtx.mtx[0][2] = zAxis.x;
  self->mTransfoMtx.mtx[1][2] = zAxis.y;
  self->mTransfoMtx.mtx[2][2] = zAxis.z;

  EGG::Vector3f modelScale = self->getScale();
  modelScale.y = len * various_stuff_get_bike_parts_disp_params(self)->rearArmScaleY;
  self->mModel->setScale(modelScale);
  self->mModel->setMtx(self->mTransfoMtx);
}

void* fn_1_88FD8(Kart::KartSus* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void* KartSuspensionsBike_destroy(Kart::KartSus* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

} // extern "C"
