#include <nw4r/math/config.h>
#include <egg/util/eggEffect.hpp>
#include <rvl/mtx/mtx.h>

extern "C" {
extern const f32 lbl_80388CE0; // 0.0f
extern const f32 lbl_80388CE4; // 1.0f
extern const f32 lbl_80388CEC; // FLT_EPSILON


// nw4r::ef::HandleBase constructors, called on an existing handle.
void __ct__Q34nw4r2ef10HandleBaseFRCQ34nw4r2ef10HandleBase(nw4r::ef::HandleBase*, const nw4r::ef::HandleBase*);

void ParticleManager_Modifier_SetSimpleLightAmbient(void* manager, u32 color);
void ParticleManager_Modifier_SetSimpleLightType(void* manager, u32 type);
void ParticleManager_Modifier_SetScale(void* manager, u32 scale);
void ParticleManager_Modifier_SetRotate(void* manager, u32 rotate);
}

nw4r::ef::HandleBase lbl_80386E28; // the invalid handle

namespace {

// Virtual call view of the table installed by EGG::Effect.
struct EffectSlots {
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1C();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2C();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3C();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4C();
  virtual void vf50();
  virtual void vf54();
  virtual void setParticleScale(const EGG::Vector2f* scale);
  virtual void vf5C();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6C();
  virtual void setScale(const EGG::Vector3f* scale);
  virtual void vf74();
  virtual void vf78();
  virtual void vf7C();
  virtual void vf80();
  virtual void reset();
};

inline EffectSlots* slots(EGG::Effect* effect) {
  return reinterpret_cast<EffectSlots*>(effect);
}

inline void invalidate(EGG::Effect* effect) {
  __ct__Q34nw4r2ef10HandleBaseFRCQ34nw4r2ef10HandleBase(&effect->mHandle, &lbl_80386E28);
}

} // namespace

#define FOREACH_EMITTER(self, emitter)                                                             \
  u16 num = self->getPtr()->GetNumEmitter();                                                       \
  for (int i = 0; i < num; i++)                                                                    \
    if (nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(i))

#define CALL_MANAGERS(self, call)                                                                  \
  int num = self->getPtr()->GetNumEmitter();                                                       \
  for (int i = 0; i < num; i++) {                                                                  \
    nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(i);                                    \
    if (emitter != 0) {                                                                            \
      int numManagers = emitter->GetNumParticleManager();                                          \
      for (int j = 0; j < numManagers; j++) {                                                      \
        nw4r::ef::ParticleManager* manager = emitter->GetParticleManager(j);                       \
        if (manager != 0) {                                                                        \
          manager->call;                                                                           \
        }                                                                                          \
      }                                                                                            \
    }                                                                                              \
  }

extern "C" void Effect_setVelocity(EGG::Effect* self, const nw4r::math::_VEC3* rotate) {
  if (self->mHandle.IsValid()) {
    nw4r::ef::Effect* effect = self->getPtr();
    effect->mRootRotate.x = rotate->x;
    effect->mRootRotate.y = rotate->y;
    effect->mRootRotate.z = rotate->z;
  }
}

struct EffectColor {
  EffectColor(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
  u8 r, g, b, a;
};

extern "C" void Effect_setColor(EGG::Effect* self, u8 r, u8 g, u8 b, u8 a) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->GetNumEmitter();
    EffectColor color(r, g, b, a);
    self->getPtr()->ForeachParticleManager(ParticleManager_Modifier_SetSimpleLightType, 1, false);
    self->getPtr()->ForeachParticleManager(ParticleManager_Modifier_SetSimpleLightAmbient, reinterpret_cast<u32>(&color), false);
  }
}

extern "C" void ParticleManager_Modifier_SetSimpleLightAmbient(void* manager, u32 color) {
  nw4r::ef::ParticleManager* self = static_cast<nw4r::ef::ParticleManager*>(manager);
  const u8* src = reinterpret_cast<const u8*>(color);
  self->mLightColor[0] = src[0];
  self->mLightColor[1] = src[1];
  self->mLightColor[2] = src[2];
  self->mLightColor[3] = src[3];
}

extern "C" void ParticleManager_Modifier_SetSimpleLightType(void* manager, u32 type) {
  static_cast<nw4r::ef::ParticleManager*>(manager)->mLightType = type;
}

extern "C" void Effect_setParticleSize(EGG::Effect* self, u32 arg) {
  if (self->mHandle.IsValid()) {
    CALL_MANAGERS(self, vf28(arg))
  }
}

extern "C" void Effect_setParticleScale(EGG::Effect* self, const nw4r::math::_VEC2* scale) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->ForeachParticleManager(ParticleManager_Modifier_SetScale, reinterpret_cast<u32>(scale), false);
  }
}

extern "C" void ParticleManager_Modifier_SetScale(void* manager, u32 scale) {
  nw4r::ef::ParticleManager* self = static_cast<nw4r::ef::ParticleManager*>(manager);
  const nw4r::math::_VEC2* src = reinterpret_cast<const nw4r::math::_VEC2*>(scale);
  self->mScale.x = src->x;
  self->mScale.y = src->y;
}

extern "C" void Effect_setExpParticleManagerRotate(EGG::Effect* self, u32 arg) {
  if (self->mHandle.IsValid()) {
    CALL_MANAGERS(self, vf2C(arg))
  }
}

extern "C" void Effect_setParticleRotate(EGG::Effect* self, const nw4r::math::_VEC3* rotate) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->ForeachParticleManager(ParticleManager_Modifier_SetRotate, reinterpret_cast<u32>(rotate), false);
  }
}

extern "C" void ParticleManager_Modifier_SetRotate(void* manager, u32 rotate) {
  nw4r::ef::ParticleManager* self = static_cast<nw4r::ef::ParticleManager*>(manager);
  const nw4r::math::_VEC3* src = reinterpret_cast<const nw4r::math::_VEC3*>(rotate);
  self->mRotate.x = src->x;
  self->mRotate.y = src->y;
  self->mRotate.z = src->z;
}

extern "C" void Effect_setLocalScle(EGG::Effect* self, const nw4r::math::_VEC3* translate) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) {
      emitter->mTranslate.x = translate->x;
      emitter->mTranslate.y = translate->y;
      emitter->mTranslate.z = translate->z;
      emitter->SetMtxDirty();
    }
  }
}

extern "C" void Effect_setDynamicsScale(EGG::Effect* self, const EGG::Vector3f* scale,
                            const EGG::Vector2f* particleScale) {
  EGG::Vector2f ratio(lbl_80388CE4, lbl_80388CE4);
  if (particleScale != 0) {
    ratio = *particleScale;
  } else {
    if ((scale->x > lbl_80388CE0 ? scale->x : -scale->x) < lbl_80388CEC) {
      ratio.x = lbl_80388CE0;
    } else {
      ratio.x /= scale->x;
    }
    if ((scale->y > lbl_80388CE0 ? scale->y : -scale->y) < lbl_80388CEC) {
      ratio.y = lbl_80388CE0;
    } else {
      ratio.y /= scale->y;
    }
  }
  slots(self)->setScale(scale);
  slots(self)->setParticleScale(&ratio);
}

namespace EGG {

void Effect::setScale(f32 scale) {
  mFlags |= 4;
  mScale.x = scale;
  mScale.y = scale;
  mScale.z = scale;
}

void Effect::setScale(const Vector3f& scale) {
  mFlags |= 4;
  mScale.x = scale.x;
  mScale.y = scale.y;
  mScale.z = scale.z;
}

void Effect::setPos(const Vector3f& pos) {
  mFlags |= 1;
  mPos.x = pos.x;
  mPos.y = pos.y;
  mPos.z = pos.z;
}

void Effect::setMtx(const Matrix34f& mtx) {
  mFlags |= 2;
  PSMTXCopy(mtx.mtx, mMtx.mtx);
}

} // namespace EGG

extern "C" void Effect_setAnimStop(EGG::Effect* self, int idx, int enable) {
  bool stop = !enable;
  if (self->mHandle.IsValid() && self->getPtr()->GetNumEmitter() != 0) {
    nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(0);
    if (emitter != 0 && emitter->mRes != 0) {
      if (idx < 0) {
        for (int i = 0; i < nw4r::ef::ResEmitterInline(emitter->mRes).GetNumPtclTrack(); i++) {
          nw4r::ef::ResAnimCurve curve = nw4r::ef::ResEmitterInline(emitter->mRes).GetPtclTrack(i);
          curve.SetStop(stop);
        }
      } else {
        nw4r::ef::ResAnimCurve curve = nw4r::ef::ResEmitterInline(emitter->mRes).GetPtclTrack(idx);
        curve.SetStop(stop);
      }
      return;
    }
  }
  nw4r::ef::ResEmitter res = nw4r::ef::Resource::GetInstance()->FindEmitter(self->mName, 0);
  if (idx < 0) {
    for (int i = 0; i < nw4r::ef::ResEmitterInline(res.mData).GetNumPtclTrack(); i++) {
      res.GetPtclTrack(i).SetStop(stop);
    }
  } else {
    res.GetPtclTrack(idx).SetStop(stop);
  }
}

namespace EGG {

void Effect::calc() {
  if (mHandle.IsValid()) {
    if (isAlive()) {
      nw4r::math::MTX34 mtx;
      if (mFlags & 2) {
        PSMTXCopy(mMtx.mtx, mtx);
      } else {
        PSMTXIdentity(mtx);
      }
      if (mFlags & 4) {
        mtx.mtx[0][0] *= mScale.x;
        mtx.mtx[1][0] *= mScale.x;
        mtx.mtx[2][0] *= mScale.x;
        mtx.mtx[0][1] *= mScale.y;
        mtx.mtx[1][1] *= mScale.y;
        mtx.mtx[2][1] *= mScale.y;
        mtx.mtx[0][2] *= mScale.z;
        mtx.mtx[1][2] *= mScale.z;
        mtx.mtx[2][2] *= mScale.z;
      }
      if (mFlags & 1) {
        mtx.mtx[0][3] = mPos.x;
        mtx.mtx[1][3] = mPos.y;
        mtx.mtx[2][3] = mPos.z;
      }
      getPtr()->SetRootMtx(mtx);
    } else {
      invalidate(this);
    }
  }
}

} // namespace EGG

extern "C" u16 Effect_getEmitterPtclLife(EGG::Effect* self) {
  if (self->mHandle.IsValid() && self->getPtr()->GetNumEmitter() != 0) {
    nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(0);
    if (emitter != 0 && emitter->mRes != 0) {
      nw4r::ef::EmitterDesc* desc = &emitter->mRes->mDesc;
      if (desc != 0) {
        return desc->mEmitLife;
      }
    }
  }
  return nw4r::ef::Resource::GetInstance()->FindEmitter(self->mName, 0).mData->mDesc.mEmitLife;
}

extern "C" f32 Effect_getEmissionRatio(EGG::Effect* self) {
  if (self->mHandle.IsValid() && self->getPtr()->GetNumEmitter() != 0) {
    nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(0);
    if (emitter != 0 && emitter->mRes != 0) {
      nw4r::ef::EmitterDesc* desc = &emitter->mRes->mDesc;
      if (desc != 0) {
        return desc->mEmitSpeed;
      }
    }
  }
  return nw4r::ef::Resource::GetInstance()->FindEmitter(self->mName, 0).mData->mDesc.mEmitSpeed;
}

extern "C" bool Effect_loadEmitter(EGG::Effect* self, int bit) {
  if (self->mHandle.IsValid() && self->getPtr()->GetNumEmitter() != 0) {
    nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(0);
    if (emitter != 0 && emitter->mRes != 0) {
      const nw4r::ef::EmitterDesc* desc = &emitter->mRes->mDesc;
      return ((1 << bit) & ((desc->mFlags[0] << 8) | desc->mFlags[1])) != 0;
    }
  }
  nw4r::ef::ResEmitter res = nw4r::ef::Resource::GetInstance()->FindEmitter(self->mName, 0);
  const nw4r::ef::EmitterDesc* desc = &res.mData->mDesc;
  return ((1 << bit) & ((desc->mFlags[0] << 8) | desc->mFlags[1])) != 0;
}

extern "C" void Effect_reset(EGG::Effect* self) {
  self->mFlags = 0;
  self->mScale.x = lbl_80388CE4;
  self->mScale.y = lbl_80388CE4;
  self->mScale.z = lbl_80388CE4;
  self->mPos.x = lbl_80388CE0;
  self->mPos.y = lbl_80388CE0;
  self->mPos.z = lbl_80388CE0;
  PSMTXIdentity(self->mMtx.mtx);
  invalidate(self);
}
