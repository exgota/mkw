// Layout and method semantics informed by Kinoko (MIT, Copyright (c) 2021-2025 vabold)
// game/kart/KartBody.hh and game/kart/KartBody.cc, and Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartBody.hpp

#include "KartBody.hpp"

#include <nw4r/math/mathCast.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/ut/utList.hpp>

#include "KartDynamics.hpp"
#include "KartHitbox.hpp"
#include "KartObjectProxy.hpp"
#include "KartWheel.hpp"
#include "KartWheelPhysics.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelDirector.hpp"

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace Kart {

extern f32 sinkDepthFactor;

namespace {

static const f32 kDegToRad = 0.017453292f;

class KartArm : public KartPart {
public:
  const KartPartDisp* mDisp; // 0x90
  s32 mWheelIdx;             // 0x94
  bool mIsMirrored;          // 0x98
  u8 _99[3];
};
static_assert(sizeof(KartArm) == 0x9c);

class KartBodyKart : public KartBody {
public:
  KartArm** mArms; // 0x238
  u16 mArmCount;   // 0x23c
  u16 _23e;        // 0x23e
};
static_assert(sizeof(KartBodyKart) == 0x240);

class KartBodyQuacker : public KartBodyBike {};
static_assert(sizeof(KartBodyQuacker) == 0x360);

inline void setVtable(KartPart* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

inline f32 getKartMoveWheelRotSpeed(const KartMove* move) {
  return *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(move) + 0x220);
}

inline void copyVec3f(EGG::Vector3f& dst, const EGG::Vector3f& src) {
  dst.x = src.x;
  dst.y = src.y;
  dst.z = src.z;
}

inline void copyMtx34(EGG::Matrix34f& dst, const EGG::Matrix34f& src) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      dst.mtx[i][j] = src.mtx[i][j];
    }
  }
}

inline void getBase3(const EGG::Matrix34f& m, EGG::Vector3f& out) {
  f32 z, y, x;
  x = m.mtx[0][3];
  y = m.mtx[1][3];
  z = m.mtx[2][3];
  out.x = x;
  out.y = y;
  out.z = z;
}

inline void clampRef(f32 minVal, f32 maxVal, f32& val) {
  if (minVal > val) {
    val = minVal;
  } else if (maxVal < val) {
    val = maxVal;
  }
}

inline EGG::Vector3f degToRadVec(const EGG::Vector3f& v) {
  f32 z = kDegToRad * v.z;
  f32 y = kDegToRad * v.y;
  f32 x = kDegToRad * v.x;
  return EGG::Vector3f(x, y, z);
}

} // namespace

} // namespace Kart

extern "C" {

void __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(Kart::KartPart* self, const Kart::KartSettings* settings, u32 partType);
void setVisible__Q24Kart8KartPartFb();
void load__Q24Kart8KartPartFPv();
void createModelDirectors__Q24Kart8KartPartFPv(Kart::KartPart* self, void* brresHandle);
void updateMatrix__Q24Kart8KartPartFv();
void updateClipDistance__Q24Kart8KartPartFv();
void applyStarColors__Q24Kart8KartPartFv(Kart::KartPart* self);
void updateVisibility__Q24Kart8KartPartFv(Kart::KartPart* self);
void KartPart_create2ndModelDirector(Kart::KartPart* self, void* brresHandle, s32 flag);
void fn_1_82844(Kart::KartPart* self, EGG::Matrix34f* outRight, EGG::Matrix34f* outLeft, const void* src);
void setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f();
void setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f();
void toggleModelVisible__Q24Kart8KartPartFb();
f32 fn_1_82A30(u32 partType);
void setTEVSwapMode__Q24Kart8KartPartFv(Kart::KartPart* self);
void updateModelDrawPriority__Q24Kart8KartPartFUl(Kart::KartPart* self, u32 prio);

bool KartBRRESHandle_loadBodyModel(void* brresHandle, ModelDirector* model, bool* outIsLowDetail);
bool KartBRRESHandle_loadArmModel(void* brresHandle, s32 wheelIdx, ModelDirector* model, bool* outIsMirrored);
bool KartBRRESHandle_loadBikeHandleModel(void* brresHandle, ModelDirector* model);
bool KartBRRESHandle_loadBikeSwingArmModel(void* brresHandle, ModelDirector* model);

void KartObjectProxy_getBodyMatCol1_80590C6C(Kart::KartObjectProxy* self, EGG::Vector3f* outUp);
void fn_1_9E400(EGG::Matrix34f* mtx, const EGG::Vector3f* dir, const EGG::Vector3f* up);
void fn_1_9E51C(EGG::Matrix34f* mtx, const EGG::Vector3f* dir, const EGG::Vector3f* up);
void fn_1_2C2FD8(const EGG::Matrix34f* baseMtx, const EGG::Matrix34f* localMtx,
                 const EGG::Vector3f* scale, EGG::Matrix34f* outMtx);

const u8* PlayerPointers_getKartDriverDispParams(const Kart::KartObjectProxy* self);
bool PlayerPointers_isBike(const Kart::KartObjectProxy* self);
const KartPartsDispParams* various_stuff_get_kart_parts_disp_params(const Kart::KartObjectProxy* self);
const BikePartsDispParams* various_stuff_get_bike_parts_disp_params(const Kart::KartObjectProxy* self);

// Forward declarations of functions defined in this TU
Kart::KartArm* fn_1_5BCC0(Kart::KartArm* self, const Kart::KartSettings* settings, s32 wheelIdx);
void* __dt__Q24Kart8KartPartFv(void* self, s32 dtor);
bool KartArm_loadModel(Kart::KartArm* self, void* brresHandle);
void KartArm_updateMatrix(Kart::KartArm* self);

Kart::KartBody* KartBody_ct(Kart::KartBody* self, const Kart::KartSettings* settings,
                            Kart::KartPhysics* physics);
bool KartBody_vf_18(Kart::KartBody* self, void* brresHandle);
void KartBody_vf_14(Kart::KartBody* self, void* brresHandle);
void KartBody_init(Kart::KartBody* self, const KartPartsDispParams* kartDisp,
                   const BikePartsDispParams* bikeDisp, void* brresHandle);
void KartBody_reset(Kart::KartBody* self);
void KartBody_vf_0x58(Kart::KartBody* self);
void fn_1_5C190(Kart::KartBody* self);
void fn_1_5C1D4(Kart::KartBody* self);
void PlayerGraphics_getWheelMatrix(Kart::KartBody* self, EGG::Matrix34f* outMtx, u32 wheelIdx);
void KartBody_updateMatrix(Kart::KartBody* self, Kart::KartWheel* wheel, u32 wheelIdx);
void fn_1_5C34C(Kart::KartBody* self);
void fn_1_5C404(Kart::KartBody* self);
void KartBody_vf_0x60(Kart::KartBody* self);
void fn_1_5C53C(Kart::KartBody* self);
void fn_1_5C5B0(Kart::KartBody* self);
void fn_1_5C610(Kart::KartBody* self);
void KartBody_vf_20(Kart::KartBody* self);
void fn_1_5C694(Kart::KartBody* self, s32 anmIdx, bool force, bool blend);
void fn_1_5C7A8(Kart::KartBody* self, s32 anmIdx, s32 expectedIdx, bool force, bool blend);
void fn_1_5C8C0(Kart::KartBody* self, s32 anmIdx, bool blend);

Kart::KartBodyKart* KartBodyKart_ct(Kart::KartBodyKart* self,
                                    const Kart::KartSettings* settings,
                                    Kart::KartPhysics* physics);
void* KartBody_dt(void* self, s32 dtor);
void KartBodyKart_vf_5c(Kart::KartBodyKart* self, const KartPartsDispParams* kartDisp,
                        const BikePartsDispParams* bikeDisp);
void KartBodyKart_vf_10(Kart::KartBodyKart* self, void* brresHandle);
void KartBodyKart_updateMatrix(Kart::KartBodyKart* self);
void KartBodyKart_vf_0c(Kart::KartBodyKart* self, bool visible);
void KartBodyKart_vf_0x64(Kart::KartBodyKart* self);
void KartBodyKart_vf_0x24(Kart::KartBodyKart* self);
void KartBodyKart_applyStarColors(Kart::KartBodyKart* self);
void KartBodyKart_vf_0x2c(Kart::KartBodyKart* self);
void KartBodyKart_vf_0x30(Kart::KartBodyKart* self);
void KartBodyKart_updateModelDrawPriority(Kart::KartBodyKart* self, u32 prio);

Kart::KartBikeSubPart* fn_1_5D0BC(Kart::KartBikeSubPart* self, const Kart::KartSettings* settings);
bool KartBikeHandle_loadModel(Kart::KartBikeSubPart* self, void* brresHandle);
void KartBikeHandle_updateMatrix(Kart::KartBikeSubPart* self);

Kart::KartBikeSubPart* fn_1_5D28C(Kart::KartBikeSubPart* self, const Kart::KartSettings* settings);
bool KartBikeSwingArm_loadModel(Kart::KartBikeSubPart* self, void* brresHandle);
void KartBikeSwingArm_updateMatrix(Kart::KartBikeSubPart* self);

Kart::KartBodyBike* KartBodyBike_ct(Kart::KartBodyBike* self,
                                    const Kart::KartSettings* settings,
                                    Kart::KartPhysics* physics);
void* KartBikeHandle_destroy(void* self, s32 dtor);
void* KartBikeSwingArm_destroy(void* self, s32 dtor);
void KartBodyBike_setDispParams(Kart::KartBodyBike* self, const KartPartsDispParams* kartDisp,
                                const BikePartsDispParams* bikeDisp);
bool KartBodyBike_loadModel(Kart::KartBodyBike* self, void* brresHandle);
void KartBodyBike_vf_10(Kart::KartBodyBike* self, void* brresHandle);
void KartBodyBike_vf_0x60(Kart::KartBodyBike* self);
void KartBodyBike_updateMatrix(Kart::KartBodyBike* self);
void PlayerGraphicsBike_getWheelMatrix(Kart::KartBodyBike* self, EGG::Matrix34f* outMtx,
                                       u32 wheelIdx);
void KartBodyBike_updateWheelMatrix(Kart::KartBodyBike* self, Kart::KartWheel* wheel, u32 wheelIdx);
void KartBodyBike_vf_0c(Kart::KartBodyBike* self, bool visible);
void KartBodyBike_vf_0x64(Kart::KartBodyBike* self);
void KartBodyBike_vf_0x24(Kart::KartBodyBike* self);
void KartBodyBike_applyStarColors(Kart::KartBodyBike* self);
void KartBodyBike_vf_0x2c(Kart::KartBodyBike* self);
void KartBodyBike_vf_0x30(Kart::KartBodyBike* self);
void KartBodyBike_updateModelDrawPriority(Kart::KartBodyBike* self, u32 prio);

Kart::KartBodyQuacker* KartBodyQuacker_ct(Kart::KartBodyQuacker* self,
                                          const Kart::KartSettings* settings,
                                          Kart::KartPhysics* physics);
void* KartBodyBike_dt(void* self, s32 dtor);
void KartBodyQuacker_getMatrix(Kart::KartBodyQuacker* self, EGG::Matrix34f* outMtx, u32 wheelIdx);
void KartBodyQuacker_updateMatrix(Kart::KartBodyQuacker* self, Kart::KartWheel* wheel, u32 wheelIdx);
void KartBody_setHandleDistance(Kart::KartBody* self, f32 angle);
void KartBody_setFloat_0x98(Kart::KartBody* self, f32 angle);
void* KartBodyQuacker_dt(void* self, s32 dtor);
void vf_24__Q24Kart8KartPartFv(Kart::KartPart* self);
void* KartBodyKart_dt(void* self, s32 dtor);
void* KartArm_destroy(void* self, s32 dtor);

extern void* lbl_1_data_2630[26];
extern void* lbl_1_data_2698[26];
extern void* lbl_1_data_2700[17];
extern void* lbl_1_data_2744[17];
extern void* lbl_1_data_2788[26];
extern void* lbl_1_data_27F0[25];
extern void* lbl_1_data_2854[17];

// ============================================================
// Arm
// ============================================================

Kart::KartArm* fn_1_5BCC0(Kart::KartArm* self, const Kart::KartSettings* settings, s32 wheelIdx) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 0);
  Kart::setVtable(self, lbl_1_data_2854);
  self->mWheelIdx = wheelIdx;
  self->mIsMirrored = false;
  return self;
}

void* __dt__Q24Kart8KartPartFv(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

bool KartArm_loadModel(Kart::KartArm* self, void* brresHandle) {
  return KartBRRESHandle_loadArmModel(brresHandle, self->mWheelIdx, self->mModel, &self->mIsMirrored);
}

void KartArm_updateMatrix(Kart::KartArm* self) {
  0.0f;
  if (!self->mIsModelLoaded) {
    return;
  }

  const EGG::Vector3f& scale = self->getScale();
  EGG::Vector3f pos;
  pos.x = self->mDisp->pos.x * scale.x;
  pos.y = self->mDisp->pos.y * scale.y;
  pos.z = self->mDisp->pos.z * scale.z;

  bool isEven = (self->mWheelIdx % 2) == 0;
  pos.x *= isEven ? 1.0f : -1.0f;

  EGG::Vector3f rot = self->mDisp->rot;
  if (self->mIsMirrored) {
    rot.y += 180.0f;
  }

  self->mTranslationMtx.makeT(pos);
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);

  EGG::Vector3f basePos;
  Kart::getBase3(self->mTransfoMtx, basePos);
  const Kart::KartWheelPhysics* wp = self->kartWheelPhysics(self->mWheelIdx);

  EGG::Vector3f diff;
  diff.x = wp->wheelPos.x - basePos.x;
  diff.y = wp->wheelPos.y - basePos.y;
  diff.z = wp->wheelPos.z - basePos.z;

  if (!isEven && !self->mIsMirrored) {
    diff.x = -diff.x;
    diff.y = -diff.y;
    diff.z = -diff.z;
  }

  if (diff.normalise() > 0.0f) {
    EGG::Vector3f up;
    KartObjectProxy_getBodyMatCol1_80590C6C(self, &up);
    fn_1_9E51C(&self->mTransfoMtx, &diff, &up);
    self->mTransfoMtx.mtx[0][3] = basePos.x;
    self->mTransfoMtx.mtx[1][3] = basePos.y;
    self->mTransfoMtx.mtx[2][3] = basePos.z;
    EGG::Matrix34f rotMtx;
    rotMtx.makeR(Kart::degToRadVec(rot));
    self->mTransfoMtx.multiplyTo(rotMtx, self->mTransfoMtx);
  }

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(self->mTransfoMtx);
}

// ============================================================
// KartBody
// ============================================================

#pragma dont_inline on
Kart::KartBody* KartBody_ct(Kart::KartBody* self, const Kart::KartSettings* settings,
                            Kart::KartPhysics* physics) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 3);
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(self) + 0x0c) = lbl_1_data_27F0;
  self->mpPhysics = physics;
  self->mAngle = 0.0f;
  self->mHandleAngle = 0.0f;
  self->sinkDepth = 0.0f;
  self->mTargetSinkDepth = 0.0f;
  return self;
}
#pragma dont_inline reset

bool KartBody_vf_18(Kart::KartBody* self, void* brresHandle) {
  return KartBRRESHandle_loadBodyModel(brresHandle, self->mModel, &self->mIsLowDetail);
}

void KartBody_vf_14(Kart::KartBody* self, void* brresHandle) {
  createModelDirectors__Q24Kart8KartPartFPv(self, brresHandle);
  KartPart_create2ndModelDirector(self, brresHandle, 0);
}

void KartBody_init(Kart::KartBody* self, const KartPartsDispParams* kartDisp,
                   const BikePartsDispParams* bikeDisp, void* brresHandle) {
  self->setDispParams(kartDisp, bikeDisp);
  self->load(brresHandle);
}

void KartBody_reset(Kart::KartBody* self) {
  self->mpPhysics->reset();
  self->mAngle = 0.0f;
  self->mHandleAngle = 0.0f;
  self->mTargetSinkDepth = 0.0f;
  self->sinkDepth = 0.0f;
  self->mWheelRotSpeed = 0.0f;
}

void KartBody_vf_0x58(Kart::KartBody* self) {
  const u8* params = PlayerPointers_getKartDriverDispParams(self);
  fn_1_82844(self, &self->mMtxA8[0], &self->mMtxA8[1], params + 0x08);
}

void fn_1_5C190(Kart::KartBody* self) {
  const u8* params = PlayerPointers_getKartDriverDispParams(self);
  fn_1_82844(self, &self->mMtx168[0], &self->mMtx168[1], params + 0x20);
}

} // extern "C"

template <typename T>
static inline void updateMtx168(T* self) {
  for (u32 j = 0; j < 2; j++) {
    fn_1_2C2FD8(&self->mTransfoMtx, &self->mMtx168[j], &self->getScale(), &self->mMtx1c8[j]);
  }
}

extern "C" {

void fn_1_5C1D4(Kart::KartBody* self) {
  for (u32 i = 0; i < 2; i++) {
    fn_1_2C2FD8(&self->mTransfoMtx, &self->mMtx168[i], &self->getScale(), &self->mMtx1c8[i]);
  }
}

void PlayerGraphics_getWheelMatrix(Kart::KartBody* self, EGG::Matrix34f* outMtx, u32) {
  outMtx->makeQT(self->kartDynamics()->fullRot, self->kartDynamics()->pos);
}

void KartBody_updateMatrix(Kart::KartBody* self, Kart::KartWheel* wheel, u32 wheelIdx) {
  EGG::Matrix34f mtx;
  self->getWheelMatrix(&mtx, wheelIdx);
  Kart::copyMtx34(wheel->mTransfoMtx, mtx);
}

void fn_1_5C34C(Kart::KartBody* self) {
  self->vf_58();
  fn_1_5C190(self);
  self->mWheelForwardSpeed = !PlayerPointers_isBike(self)
      ? &various_stuff_get_kart_parts_disp_params(self)->tiresFwRotSpeed
      : &various_stuff_get_bike_parts_disp_params(self)->tiresFwRotSpeed;
  self->mWheelBackSpeed = !PlayerPointers_isBike(self)
      ? &various_stuff_get_kart_parts_disp_params(self)->tiresBwRotSpeed
      : &various_stuff_get_bike_parts_disp_params(self)->tiresBwRotSpeed;
}

void fn_1_5C404(Kart::KartBody* self) {
  u16 freq = *reinterpret_cast<const u16*>(&self->bsp()->_258);
  self->mEngineVibPhase += freq;
  f32 s = nw4r::math::SinFIdx((1.0f / 256.0f) * nw4r::math::u16_to_f32(self->mEngineVibPhase));
  f32 y = (s * (*reinterpret_cast<const f32*>(&self->bsp()->_254))) * self->getScale().y;
  self->mTranslationMtx.makeT(EGG::Vector3f(0.0f, y, 0.0f));
}

void KartBody_vf_0x60(Kart::KartBody* self) {
  for (u32 i = 0; i < 2; i++) {
    fn_1_2C2FD8(&self->mTransfoMtx, &self->mMtxA8[i], &self->getScale(), &self->mMtx108[i]);
  }
}

void fn_1_5C53C(Kart::KartBody* self) {
  f32 speed = Kart::getKartMoveWheelRotSpeed(self->kartMove());
  self->mWheelRotSpeed = speed;
  Kart::clampRef(*self->mWheelBackSpeed, *self->mWheelForwardSpeed, self->mWheelRotSpeed);
}

} // extern "C"

namespace Kart {

void KartBody::requireSinkDepth(f32 val) {
  if (mTargetSinkDepth < val) {
    mTargetSinkDepth = val;
  }
}

} // namespace Kart

extern "C" {

void fn_1_5C5B0(Kart::KartBody* self) {
  const Kart::KartCollisionInfo* col = self->bodyColInfo();
  f32 factor = Kart::sinkDepthFactor;
  self->mTargetSinkDepth = static_cast<f32>(static_cast<s32>(col->sinkDepth)) * factor;
}

void fn_1_5C610(Kart::KartBody* self) {
  self->sinkDepth += 0.1f * (self->mTargetSinkDepth - self->sinkDepth);
}

void KartBody_vf_20(Kart::KartBody* self) {
  if (!self->mIsModelLoaded) {
    return;
  }
  f32 dist = fn_1_82A30(self->mPartType);
  if (self->mLodModel != nullptr) {
    self->mLodModel->setDistance(dist);
  } else {
    self->mModel->mClipDistance->mDistanceSquared = dist * dist;
  }
}

void fn_1_5C694(Kart::KartBody* self, s32 anmIdx, bool force, bool blend) {
  AnmDirector* anmDir = self->mModel->mAnmDirector;
  u16 count = (anmDir != nullptr) ? anmDir->getAnmCount() : 0;
  if (count == 0) {
    return;
  }
  if (self->mModel->mAnmDirector->getAnm(static_cast<u16>(anmIdx))->mType == ANM_TYPE_NONE) {
    return;
  }
  if (!force && self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->mIdx <= anmIdx) {
    return;
  }
  fn_1_5C8C0(self, static_cast<u16>(anmIdx), blend);
}

void fn_1_5C7A8(Kart::KartBody* self, s32 anmIdx, s32 expectedIdx, bool force, bool blend) {
  AnmDirector* anmDir = self->mModel->mAnmDirector;
  u16 count = (anmDir != nullptr) ? anmDir->getAnmCount() : 0;
  if (count == 0) {
    return;
  }
  if (self->mModel->mAnmDirector->getAnm(static_cast<u16>(anmIdx))->mType == ANM_TYPE_NONE) {
    return;
  }
  if (!force && expectedIdx != self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->mIdx) {
    return;
  }
  fn_1_5C8C0(self, static_cast<u16>(anmIdx), blend);
}

void fn_1_5C8C0(Kart::KartBody* self, s32 anmIdx, bool blend) {
  if (blend) {
    self->mModel->mAnmDirector->playBlend(static_cast<u16>(anmIdx), true, 0.0f, 1.0f);
  } else {
    self->mModel->mAnmDirector->play(static_cast<u16>(anmIdx), 0.0f, 1.0f);
  }
}

// ============================================================
// KartBodyKart
// ============================================================

struct ArmCtor {
  u8 raw[sizeof(Kart::KartArm)];
  inline ArmCtor(const Kart::KartSettings* settings, s32 wheelIdx) {
    fn_1_5BCC0(reinterpret_cast<Kart::KartArm*>(this), settings, wheelIdx);
  }
};

Kart::KartBodyKart* KartBodyKart_ct(Kart::KartBodyKart* self,
                                    const Kart::KartSettings* settings,
                                    Kart::KartPhysics* physics) {
  KartBody_ct(self, settings, physics);
  Kart::setVtable(self, lbl_1_data_2788);
  self->mArmCount = settings->wheelCount;
  self->mArms = new Kart::KartArm*[self->mArmCount];
  for (u8 i = 0; i < self->mArmCount; i++) {
    s32 armIdx = (i >= 4) ? (i - 4) : i;
    self->mArms[i] =
        reinterpret_cast<Kart::KartArm*>(new ArmCtor(settings, armIdx));
  }
  return self;
}

void* KartBody_dt(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void KartBodyKart_vf_5c(Kart::KartBodyKart* self, const KartPartsDispParams* kartDisp,
                        const BikePartsDispParams*) {
  for (u8 i = 0; i < self->mArmCount; i++) {
    self->mArms[i]->mDisp = &kartDisp->armDisps[i >> 1];
  }
}

void KartBodyKart_vf_10(Kart::KartBodyKart* self, void* brresHandle) {
  self->createModelDirectors(brresHandle);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->createModelDirectors(brresHandle);
    }
  }
}

void KartBodyKart_updateMatrix(Kart::KartBodyKart* self) {
  fn_1_5C404(self);
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);
  self->setModelScale(self->getScale());
  self->setModelMtx(self->mTransfoMtx);
  if (!self->mIsLowDetail) {
    fn_1_5C53C(self);
    self->vf_60();
    u8 i = 0;
    if (static_cast<s32>(self->mArmCount) > 0) {
      for (; i < self->mArmCount; i++) {
        Kart::copyVec3f(self->mArms[i]->mScale, self->mScale);
        Kart::copyMtx34(self->mArms[i]->mTransfoMtx, self->mTransfoMtx);
        self->mArms[i]->updateMatrix();
      }
    }
    updateMtx168(self);
  }
}

void KartBodyKart_vf_0c(Kart::KartBodyKart* self, bool visible) {
  self->toggleModelVisible(visible);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->setVisible(visible);
    }
  }
}

void KartBodyKart_vf_0x64(Kart::KartBodyKart* self) {
  self->updateClipDistance();
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->updateClipDistance();
    }
  }
}

void KartBodyKart_vf_0x24(Kart::KartBodyKart* self) {
  self->mPartType = 5;
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->mPartType = 5;
    }
  }
  self->vf_64();
}

void KartBodyKart_applyStarColors(Kart::KartBodyKart* self) {
  applyStarColors__Q24Kart8KartPartFv(self);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->applyStarColors();
    }
  }
}

void KartBodyKart_vf_0x2c(Kart::KartBodyKart* self) {
  updateVisibility__Q24Kart8KartPartFv(self);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->updateVisibility();
    }
  }
}

void KartBodyKart_vf_0x30(Kart::KartBodyKart* self) {
  setTEVSwapMode__Q24Kart8KartPartFv(self);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->setTEVSwapMode();
    }
  }
}

void KartBodyKart_updateModelDrawPriority(Kart::KartBodyKart* self, u32 prio) {
  updateModelDrawPriority__Q24Kart8KartPartFUl(self, prio);
  if (!self->mIsLowDetail) {
    for (u8 i = 0; i < self->mArmCount; i++) {
      self->mArms[i]->updateModelDrawPriority(prio);
    }
  }
}

// ============================================================
// BikeHandle
// ============================================================

Kart::KartBikeSubPart* fn_1_5D0BC(Kart::KartBikeSubPart* self, const Kart::KartSettings* settings) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 0);
  Kart::setVtable(self, lbl_1_data_2744);
  return self;
}

bool KartBikeHandle_loadModel(Kart::KartBikeSubPart* self, void* brresHandle) {
  return KartBRRESHandle_loadBikeHandleModel(brresHandle, self->mModel);
}

void KartBikeHandle_updateMatrix(Kart::KartBikeSubPart* self) {
  EGG::Vector3f rot = self->mDisp->rot;
  const EGG::Vector3f& scale = self->getScale();
  EGG::Vector3f pos;
  pos.x = self->mDisp->pos.x * scale.x;
  pos.y = self->mDisp->pos.y * scale.y;
  pos.z = self->mDisp->pos.z * scale.z;

  self->mTranslationMtx.makeRT(Kart::degToRadVec(rot), pos);
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);

  EGG::Matrix34f steerMtx;
  steerMtx.makeR(EGG::Vector3f(
      0.0f, Kart::kDegToRad * self->kartBody()->mHandleAngle, 0.0f));
  self->mTransfoMtx.multiplyTo(steerMtx, self->mTransfoMtx);

  if (self->mModel->isLoaded()) {
    self->mModel->setScale(self->getScale());
    self->mModel->setMtx(self->mTransfoMtx);
  }
}

// ============================================================
// BikeSwingArm
// ============================================================

Kart::KartBikeSubPart* fn_1_5D28C(Kart::KartBikeSubPart* self, const Kart::KartSettings* settings) {
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(self, settings, 0);
  Kart::setVtable(self, lbl_1_data_2700);
  return self;
}

bool KartBikeSwingArm_loadModel(Kart::KartBikeSubPart* self, void* brresHandle) {
  return KartBRRESHandle_loadBikeSwingArmModel(brresHandle, self->mModel);
}

void KartBikeSwingArm_updateMatrix(Kart::KartBikeSubPart* self) {
  if (!self->mIsModelLoaded) {
    return;
  }

  EGG::Vector3f rot = self->mDisp->rot;
  const EGG::Vector3f& scale = self->getScale();
  EGG::Vector3f pos;
  pos.x = self->mDisp->pos.x * scale.x;
  pos.y = self->mDisp->pos.y * scale.y;
  pos.z = self->mDisp->pos.z * scale.z;

  self->mTranslationMtx.makeRT(Kart::degToRadVec(rot), pos);
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);

  EGG::Vector3f basePos;
  Kart::getBase3(self->mTransfoMtx, basePos);
  const Kart::KartWheelPhysics* wp = self->kartWheelPhysics(1);

  EGG::Vector3f diff;
  diff.x = basePos.x - wp->wheelPos.x;
  diff.y = basePos.y - wp->wheelPos.y;
  diff.z = basePos.z - wp->wheelPos.z;
  diff.normalise();

  EGG::Vector3f up;
  KartObjectProxy_getBodyMatCol1_80590C6C(self, &up);
  fn_1_9E400(&self->mTransfoMtx, &diff, &up);

  self->mTransfoMtx.mtx[0][3] = basePos.x;
  self->mTransfoMtx.mtx[1][3] = basePos.y;
  self->mTransfoMtx.mtx[2][3] = basePos.z;

  self->mModel->setScale(self->getScale());
  self->mModel->setMtx(self->mTransfoMtx);
}

// ============================================================
// KartBodyBike
// ============================================================

static inline void initBikeHandle(Kart::KartBikeSubPart* part, const Kart::KartSettings* settings) {
  Kart::KartBikeSubPart* p = part;
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(p, settings, 0);
  Kart::setVtable(p, lbl_1_data_2744);
}

static inline void initBikeSwingArm(Kart::KartBikeSubPart* part,
                                    const Kart::KartSettings* settings) {
  Kart::KartBikeSubPart* p = part;
  __ct__Q24Kart8KartPartFRCQ24Kart12KartSettingsUl(p, settings, 0);
  Kart::setVtable(p, lbl_1_data_2700);
}

Kart::KartBodyBike* KartBodyBike_ct(Kart::KartBodyBike* self,
                                    const Kart::KartSettings* settings,
                                    Kart::KartPhysics* physics) {
  KartBody_ct(self, settings, physics);
  Kart::setVtable(self, lbl_1_data_2698);
  initBikeHandle(&self->mHandle, settings);
  initBikeSwingArm(&self->mSwingArm, settings);
  return self;
}

void* KartBikeHandle_destroy(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void* KartBikeSwingArm_destroy(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void KartBodyBike_setDispParams(Kart::KartBodyBike* self, const KartPartsDispParams*,
                                const BikePartsDispParams* bikeDisp) {
  self->mHandle.mDisp = &bikeDisp->handleDisp;
  self->mSwingArm.mDisp = &bikeDisp->swingArmDisp;
}

bool KartBodyBike_loadModel(Kart::KartBodyBike* self, void* brresHandle) {
  return KartBRRESHandle_loadBodyModel(brresHandle, self->mModel, &self->mIsLowDetail);
}

void KartBodyBike_vf_10(Kart::KartBodyBike* self, void* brresHandle) {
  self->createModelDirectors(brresHandle);
  self->mHandle.createModelDirectors(brresHandle);
  self->mSwingArm.createModelDirectors(brresHandle);
}

void KartBodyBike_vf_0x60(Kart::KartBodyBike* self) {
  for (u32 i = 0; i < 2; i++) {
    fn_1_2C2FD8(&self->mHandle.mTransfoMtx, &self->mMtxA8[i], &self->getScale(),
                &self->mMtx108[i]);
  }
}

void KartBodyBike_updateMatrix(Kart::KartBodyBike* self) {
  fn_1_5C404(self);
  self->mTransfoMtx.multiplyTo(self->mTranslationMtx, self->mTransfoMtx);
  self->setModelScale(self->getScale());
  self->setModelMtx(self->mTransfoMtx);
  if (!self->mIsLowDetail) {
    fn_1_5C53C(self);
    Kart::copyVec3f(self->mHandle.mScale, self->mScale);
    Kart::copyMtx34(self->mHandle.mTransfoMtx, self->mTransfoMtx);
    self->mHandle.updateMatrix();
    self->vf_60();
    Kart::copyVec3f(self->mSwingArm.mScale, self->mScale);
    Kart::copyMtx34(self->mSwingArm.mTransfoMtx, self->mTransfoMtx);
    self->mSwingArm.updateMatrix();
    updateMtx168(self);
  }
}

void PlayerGraphicsBike_getWheelMatrix(Kart::KartBodyBike* self, EGG::Matrix34f* outMtx,
                                       u32 wheelIdx) {
  outMtx->makeQT(self->kartDynamics()->fullRot, self->kartDynamics()->pos);
  if (wheelIdx == 0) {
    const KartPartDisp* disp = self->mHandle.mDisp;
    const EGG::Vector3f& scale = self->getScale();
    EGG::Vector3f pos;
    pos.x = disp->pos.x * scale.x;
    pos.y = disp->pos.y * scale.y;
    pos.z = disp->pos.z * scale.z;

    EGG::Matrix34f handleMtx;
    handleMtx.makeRT(Kart::kDegToRad * disp->rot, pos);

    EGG::Matrix34f tmpMtx;
    outMtx->multiplyTo(handleMtx, tmpMtx);

    EGG::Matrix34f leanMtx;
    leanMtx.makeR(EGG::Vector3f(
        0.0f, Kart::kDegToRad * self->kartBody()->mAngle, 0.0f));
    tmpMtx.multiplyTo(leanMtx, *outMtx);
  }
}

void KartBodyBike_updateWheelMatrix(Kart::KartBodyBike* self, Kart::KartWheel* wheel, u32 wheelIdx) {
  EGG::Matrix34f mtx;
  if (wheelIdx == 0) {
    Kart::copyMtx34(mtx, self->mHandle.mTransfoMtx);
  } else {
    mtx.makeQT(self->kartDynamics()->fullRot, self->kartDynamics()->pos);
  }
  Kart::copyMtx34(wheel->mTransfoMtx, mtx);
}

void KartBodyBike_vf_0c(Kart::KartBodyBike* self, bool visible) {
  self->toggleModelVisible(visible);
  self->mHandle.setVisible(visible);
  self->mSwingArm.setVisible(visible);
}

void KartBodyBike_vf_0x64(Kart::KartBodyBike* self) {
  self->updateClipDistance();
  self->mHandle.updateClipDistance();
  self->mSwingArm.updateClipDistance();
}

void KartBodyBike_vf_0x24(Kart::KartBodyBike* self) {
  self->mPartType = 5;
  self->mHandle.mPartType = 5;
  self->mSwingArm.mPartType = 5;
  self->vf_64();
}

void KartBodyBike_applyStarColors(Kart::KartBodyBike* self) {
  applyStarColors__Q24Kart8KartPartFv(self);
  self->mHandle.applyStarColors();
  self->mSwingArm.applyStarColors();
}

void KartBodyBike_vf_0x2c(Kart::KartBodyBike* self) {
  updateVisibility__Q24Kart8KartPartFv(self);
  self->mHandle.updateVisibility();
  self->mSwingArm.updateVisibility();
}

void KartBodyBike_vf_0x30(Kart::KartBodyBike* self) {
  setTEVSwapMode__Q24Kart8KartPartFv(self);
  self->mHandle.setTEVSwapMode();
  self->mSwingArm.setTEVSwapMode();
}

void KartBodyBike_updateModelDrawPriority(Kart::KartBodyBike* self, u32 prio) {
  updateModelDrawPriority__Q24Kart8KartPartFUl(self, prio);
  self->mHandle.updateModelDrawPriority(prio);
  self->mSwingArm.updateModelDrawPriority(prio);
}

// ============================================================
// KartBodyQuacker & Weak Virtuals
// ============================================================

Kart::KartBodyQuacker* KartBodyQuacker_ct(Kart::KartBodyQuacker* self,
                                          const Kart::KartSettings* settings,
                                          Kart::KartPhysics* physics) {
  KartBodyBike_ct(self, settings, physics);
  Kart::setVtable(self, lbl_1_data_2630);
  return self;
}

void* KartBodyBike_dt(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void KartBodyQuacker_getMatrix(Kart::KartBodyQuacker* self, EGG::Matrix34f* outMtx, u32) {
  outMtx->makeQT(self->kartDynamics()->fullRot, self->kartDynamics()->pos);
}

void KartBodyQuacker_updateMatrix(Kart::KartBodyQuacker* self, Kart::KartWheel* wheel, u32) {
  EGG::Matrix34f mtx;
  mtx.makeQT(self->kartDynamics()->fullRot, self->kartDynamics()->pos);
  Kart::copyMtx34(wheel->mTransfoMtx, mtx);
}

void KartBody_setHandleDistance(Kart::KartBody* self, f32 angle) {
  self->mHandleAngle = angle;
}

void KartBody_setFloat_0x98(Kart::KartBody* self, f32 angle) {
  self->mAngle = angle;
}

void* KartBodyQuacker_dt(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void vf_24__Q24Kart8KartPartFv(Kart::KartPart* self) {
  if (self->mIsModelLoaded) {
    self->mPartType = 5;
    self->updateClipDistance();
  }
}

void* KartBodyKart_dt(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

void* KartArm_destroy(void* self, s32 dtor) {
  if (self != nullptr && dtor > 0) {
    operator delete(self);
  }
  return self;
}

// Vtables in exact .data order
void* lbl_1_data_2630[26] = {
  nullptr,
  nullptr,
  (void*)&KartBodyQuacker_dt,
  (void*)&KartBodyBike_vf_0c,
  (void*)&KartBodyBike_vf_10,
  (void*)&KartBody_vf_14,
  (void*)&KartBodyBike_loadModel,
  (void*)&KartBodyBike_updateMatrix,
  (void*)&KartBody_vf_20,
  (void*)&KartBodyBike_vf_0x24,
  (void*)&KartBodyBike_applyStarColors,
  (void*)&KartBodyBike_vf_0x2c,
  (void*)&KartBodyBike_vf_0x30,
  (void*)&KartBodyBike_updateModelDrawPriority,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&KartBodyQuacker_getMatrix,
  (void*)&KartBodyQuacker_updateMatrix,
  (void*)&KartBody_reset,
  (void*)&KartBody_setFloat_0x98,
  (void*)&KartBody_setHandleDistance,
  (void*)&KartBody_vf_0x58,
  (void*)&KartBodyBike_setDispParams,
  (void*)&KartBodyBike_vf_0x60,
  (void*)&KartBodyBike_vf_0x64,
};

void* lbl_1_data_2698[26] = {
  nullptr,
  nullptr,
  (void*)&KartBodyBike_dt,
  (void*)&KartBodyBike_vf_0c,
  (void*)&KartBodyBike_vf_10,
  (void*)&KartBody_vf_14,
  (void*)&KartBodyBike_loadModel,
  (void*)&KartBodyBike_updateMatrix,
  (void*)&KartBody_vf_20,
  (void*)&KartBodyBike_vf_0x24,
  (void*)&KartBodyBike_applyStarColors,
  (void*)&KartBodyBike_vf_0x2c,
  (void*)&KartBodyBike_vf_0x30,
  (void*)&KartBodyBike_updateModelDrawPriority,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&PlayerGraphicsBike_getWheelMatrix,
  (void*)&KartBodyBike_updateWheelMatrix,
  (void*)&KartBody_reset,
  (void*)&KartBody_setFloat_0x98,
  (void*)&KartBody_setHandleDistance,
  (void*)&KartBody_vf_0x58,
  (void*)&KartBodyBike_setDispParams,
  (void*)&KartBodyBike_vf_0x60,
  (void*)&KartBodyBike_vf_0x64,
};

void* lbl_1_data_2700[17] = {
  nullptr,
  nullptr,
  (void*)&KartBikeSwingArm_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartBikeSwingArm_loadModel,
  (void*)&KartBikeSwingArm_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
};

void* lbl_1_data_2744[17] = {
  nullptr,
  nullptr,
  (void*)&KartBikeHandle_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartBikeHandle_loadModel,
  (void*)&KartBikeHandle_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
};

void* lbl_1_data_2788[26] = {
  nullptr,
  nullptr,
  (void*)&KartBodyKart_dt,
  (void*)&KartBodyKart_vf_0c,
  (void*)&KartBodyKart_vf_10,
  (void*)&KartBody_vf_14,
  (void*)&KartBody_vf_18,
  (void*)&KartBodyKart_updateMatrix,
  (void*)&KartBody_vf_20,
  (void*)&KartBodyKart_vf_0x24,
  (void*)&KartBodyKart_applyStarColors,
  (void*)&KartBodyKart_vf_0x2c,
  (void*)&KartBodyKart_vf_0x30,
  (void*)&KartBodyKart_updateModelDrawPriority,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&PlayerGraphics_getWheelMatrix,
  (void*)&KartBody_updateMatrix,
  (void*)&KartBody_reset,
  (void*)&KartBody_setFloat_0x98,
  (void*)&KartBody_setHandleDistance,
  (void*)&KartBody_vf_0x58,
  (void*)&KartBodyKart_vf_5c,
  (void*)&KartBody_vf_0x60,
  (void*)&KartBodyKart_vf_0x64,
};

void* lbl_1_data_27F0[25] = {
  nullptr,
  nullptr,
  (void*)&KartBody_dt,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&KartBody_vf_14,
  (void*)&KartBody_vf_18,
  (void*)&updateMatrix__Q24Kart8KartPartFv,
  (void*)&KartBody_vf_20,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
  (void*)&PlayerGraphics_getWheelMatrix,
  (void*)&KartBody_updateMatrix,
  (void*)&KartBody_reset,
  (void*)&KartBody_setFloat_0x98,
  (void*)&KartBody_setHandleDistance,
  (void*)&KartBody_vf_0x58,
  nullptr,
  (void*)&KartBody_vf_0x60,
};

void* lbl_1_data_2854[17] = {
  nullptr,
  nullptr,
  (void*)&KartArm_destroy,
  (void*)&setVisible__Q24Kart8KartPartFb,
  (void*)&load__Q24Kart8KartPartFPv,
  (void*)&createModelDirectors__Q24Kart8KartPartFPv,
  (void*)&KartArm_loadModel,
  (void*)&KartArm_updateMatrix,
  (void*)&updateClipDistance__Q24Kart8KartPartFv,
  (void*)&vf_24__Q24Kart8KartPartFv,
  (void*)&applyStarColors__Q24Kart8KartPartFv,
  (void*)&updateVisibility__Q24Kart8KartPartFv,
  (void*)&setTEVSwapMode__Q24Kart8KartPartFv,
  (void*)&updateModelDrawPriority__Q24Kart8KartPartFUl,
  (void*)&setModelScale__Q24Kart8KartPartFRCQ23EGG8Vector3f,
  (void*)&setModelMtx__Q24Kart8KartPartFRCQ23EGG9Matrix34f,
  (void*)&toggleModelVisible__Q24Kart8KartPartFb,
};

} // extern "C"
