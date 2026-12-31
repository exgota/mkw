#include <nw4r/math/config.h>
#include <egg/util/eggEffect.hpp>
#include <rvl/mtx/mtx.h>

extern "C" {
void* strcpy(char*, const char*);
double acos(double);
double atan2(double, double);

extern void* lbl_80386E30;
extern const void* lbl_802A2DC8[];

// nw4r::ef::HandleBase constructors, called on an existing handle.
void __ct__Q34nw4r2ef10HandleBaseFRCQ34nw4r2ef10HandleBase(nw4r::ef::HandleBase*, const nw4r::ef::HandleBase*);
void __ct__Q34nw4r2ef10HandleBaseFPQ34nw4r2ef12LinkedObject(nw4r::ef::HandleBase*, nw4r::ef::LinkedObject*);
nw4r::ef::LinkedObject* EffectManager_createEffect(void* manager, const char* name, int group);

extern nw4r::ef::HandleBase lbl_80386E28; // the invalid handle
}

// Shared with the rest of this library's effect code.
extern "C" {
extern const f32 lbl_80388CE0; // 0.0f
}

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

inline f32 ArcTan2(f32 y, f32 x) {
  return static_cast<f32>(atan2(y, x));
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

namespace EGG {

Effect::Effect(const char* name, int group) : mVtable(lbl_802A2DC8), mFlags(0) {
  strcpy(mName, name);
  mGroup = group;
  slots(this)->reset();
}

Effect::~Effect() {}

bool Effect::create() {
  if (mHandle.IsValid()) {
    if (!isAlive()) {
      invalidate(this);
    }
  }
  if (!mHandle.IsValid()) {
    slots(this)->reset();
    __ct__Q34nw4r2ef10HandleBaseFPQ34nw4r2ef12LinkedObject(
        &mHandle, EffectManager_createEffect(lbl_80386E30, mName, mGroup));
    return mHandle.IsValid();
  }
  return false;
}

} // namespace EGG

extern "C" void Effect_fade(EGG::Effect* self) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->RetireEmitterAll();
    invalidate(self);
  }
}

extern "C" void Effect_followFade(EGG::Effect* self) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->RetireEmitterAll();
  }
}

extern "C" void Effect_kill(EGG::Effect* self) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->RetireEmitterAll();
    self->getPtr()->RetireParticleAll();
    invalidate(self);
  }
}

extern "C" void Effect_setDisableCalc(EGG::Effect* self, int stop) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->SetStopCreate(stop);
  }
}

extern "C" void Effect_setDisableDraw(EGG::Effect* self, int stop) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->SetStopCalc(stop);
  }
}

extern "C" void Effect_setDisableCalcDraw(EGG::Effect* self, int stop) {
  if (self->mHandle.IsValid()) {
    self->getPtr()->SetStopCreate(stop);
    self->getPtr()->SetStopCalc(stop);
  }
}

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

extern "C" void Effect_setLife(EGG::Effect* self, u32 arg) {
  if (self->mHandle.IsValid()) {
    CALL_MANAGERS(self, vf24(arg))
  }
}

extern "C" void Effect_setEmitRatio(EGG::Effect* self, f32 ratio) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) { emitter->mEmitRatio = ratio; }
  }
}

extern "C" void Effect_setEmitInterval(EGG::Effect* self, u16 value) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) { emitter->mEmitIntervalRandom = value; }
  }
}

extern "C" void Effect_setEmitEmitDiv(EGG::Effect* self, u16 value) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) { emitter->mEmitInterval = value; }
  }
}

extern "C" void Effect_setPowerRadiationDir(EGG::Effect* self, f32 speed) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) { emitter->mSpeed = speed; }
  }
}

extern "C" void Effect_setPowerSpecDir(EGG::Effect* self, f32 rate) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) { emitter->mRate = rate; }
  }
}

extern "C" void Effect_setPowerSpecDirAddBase(EGG::Effect* self, f32 add) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) {
      if (emitter->mRes != 0) {
        nw4r::ef::EmitterDesc* desc = &emitter->mRes->mDesc;
        if (desc != 0) {
          emitter->mRate = desc->mEmitRate + add;
        }
      }
    }
  }
}

extern "C" void Effect_setSpecDir(EGG::Effect* self, const Vec* dir) {
  if (self->mHandle.IsValid()) {
    FOREACH_EMITTER(self, emitter) {
      nw4r::math::MTX34 inverse;
      nw4r::math::MTX34 global;
      emitter->CalcGlobalMtx(&global);
      global.mtx[0][3] = lbl_80388CE0;
      global.mtx[1][3] = lbl_80388CE0;
      global.mtx[2][3] = lbl_80388CE0;
      if (PSMTXInverse(global, inverse)) {
        Vec local;
        PSMTXMultVec(inverse, dir, &local);
        emitter->mRotate.x = static_cast<f32>(acos(local.y));
        emitter->mRotate.y = ArcTan2(local.x, local.z);
        emitter->mRotate.z = lbl_80388CE0;
      }
    }
  }
}

