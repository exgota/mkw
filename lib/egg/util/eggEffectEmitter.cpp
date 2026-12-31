// EGG's periodic emitter wrapper and its particle manager override.
#include <rk_types.h>

struct VEC2f {
  f32 x, y;

  void set(f32 ix, f32 iy) {
    x = ix;
    y = iy;
  }
};
struct VEC3f {
  f32 x, y, z;

  void set(f32 ix, f32 iy, f32 iz) {
    x = ix;
    y = iy;
    z = iz;
  }
  VEC3f& operator=(const VEC3f& rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct InheritSetting {
  s16 speed;
  u8 scale;
  u8 alpha;
  u8 color;
  u8 weight;
  u8 type;
  u8 flag;
  u8 alphaFuncPri;
  u8 alphaPri;
};

struct EffectHandle {
  u8 _00[0x8];
};

struct EffectObject {
  virtual void v08();
  virtual int v0C();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1C();
  virtual void v20();
  virtual void v24();
  virtual void v28();
  virtual void v2C();
  virtual void v30();
  virtual void v34();
  virtual void v38();
  virtual void v3C();
  virtual void v40();
  virtual void v44();
  virtual void v48();
  virtual void v4C();
  virtual void v50();
  virtual void v54();
  virtual void v58();
  virtual void v5C();
  virtual void v60();
  virtual void v64();
  virtual void v68();
  virtual void v6C();
  virtual void v70();
  virtual void v74(const VEC3f& pos);

  u8 _04[0x70];
  EffectHandle mHandle; // 0x74
};

struct Emitter {
  u8 _00[0x28];
  f32 mStep; // 0x28
  u8 _2C[0x8c];
  void* mResource; // 0xb8
};

struct EffectCreatorData {
  virtual void v08();
  virtual void v0C();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1C();
  virtual void v20();
  virtual void v24();

  EffectObject* mEffect;   // 0x04
  u32 mFlags;              // 0x08
  f32 mCounter;            // 0x0c
  VEC3f mPos;              // 0x10
  InheritSetting mInherit; // 0x1c

  void setVTable(const void* vtable) {
    *reinterpret_cast<const void**>(this) = vtable;
  }
};

struct ParameterData {
  u8 _00[0x10];
  VEC2f mScale; // 0x10
  u8 _18[0x8];
  VEC3f mRotate; // 0x20
};

struct ManagedEmitter {
  u8 _00[0xc];
  u32 mLifeStatus; // 0x0c
  u8 _10[0x10];
  ParameterData mParameter; // 0x20
  u8 _4C[0x90];
  u16 mKind; // 0xdc
  u8 _DE[0x2];
  u16 mCalcRemain; // 0xe0
};

struct List {
  u8 _00[0xc];
};

struct ParticleManagerData {
  u8 _00[0x1c];
  virtual void v08();
  virtual void v0C();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1C();
  virtual void v20();
  virtual void v24();
  virtual void v28();
  virtual void v2C();
  virtual void v30();

  u8 _20[0x18];
  List mEmitters; // 0x38
  u8 _44[0x7c];
  u32 mFlags;      // 0xc0
  u16 mCalcRemain; // 0xc4
  VEC2f mScale;    // 0xc8
  VEC3f mRotate;   // 0xd0

  void setVTable(const void* vtable) {
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(this) + 0x1c) =
        vtable;
  }
};

#pragma explicit_zero_data on
extern "C" {
void __ct__Q34nw4r2ef15ParticleManagerFv(void*);
void __dt__Q34nw4r2ef15ParticleManagerFv(void*, int);
void SendClosing__Q34nw4r2ef15ParticleManagerFv();
void DestroyFunc__Q34nw4r2ef15ParticleManagerFv();
void CreateParticle__Q34nw4r2ef15ParticleManagerFUsQ34nw4r4math4VEC3Q34nw4r4math4VEC3PCQ34nw4r4math5MTX34fPCQ34nw4r2ef21EmitterInheritSettingPQ34nw4r2ef8ParticleUs();
void Draw__Q34nw4r2ef15ParticleManagerFRCQ34nw4r2ef8DrawInfo();
void Initialize__Q34nw4r2ef15ParticleManagerFPQ34nw4r2ef7EmitterPQ34nw4r2ef15EmitterResource(
    void*, void*, void*);
void Calc__Q34nw4r2ef15ParticleManagerFv(void*);
ManagedEmitter* List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(const List*,
                                                              const void*);
int IsValid__Q34nw4r2ef10HandleBaseCFv(const EffectHandle*);
void* GetPtr__Q34nw4r2ef10HandleBaseCFv(const EffectHandle*);
Emitter* GetFirstEmitter__Q34nw4r2ef6EffectCFv(const void*);
void CreateEmitterTmp__Q34nw4r2ef7EmitterFPQ34nw4r2ef15EmitterResourcePQ34nw4r2ef21EmitterInheritSettingPQ34nw4r2ef8ParticleUsPCQ34nw4r4math4VEC3(
    Emitter*, void*, InheritSetting*, void*, u16, const VEC3f*);

EffectCreatorData* fn_80225F64(EffectCreatorData* self, int flag);
void fn_80225FA4(EffectCreatorData* self);
void fn_8022600C(EffectCreatorData* self);
void fn_80226060(EffectCreatorData* self, const VEC3f& pos);
void fn_8022609C(EffectCreatorData* self, const InheritSetting& setting);
void fn_802260F4(EffectCreatorData* self);
u32 fn_802261EC(const EffectCreatorData* self);
void fn_802261A8(EffectCreatorData* self);

void EGG_ExpParticleManager_initialize(ParticleManagerData* self, void* emitter, void* resource);
void EGG_ExpParticleManager_calc(ParticleManagerData* self);
ParticleManagerData* EGG_ExpParticleManager_destroy(ParticleManagerData* self, int flag);
void EGG_ExpParticleManager_setLife(ParticleManagerData* self, u16 calcRemain);
void EGG_ExpParticleManager_setSize();
void EGG_ExpParticleManager_setRotate();
void EGG_ExpParticleManager_reset();

void* lbl_802A2F88[10] = {
    0,
    0,
    (void*)fn_80225F64,
    (void*)fn_80225FA4,
    (void*)fn_8022600C,
    (void*)fn_80226060,
    (void*)fn_8022609C,
    (void*)fn_802260F4,
    (void*)fn_802261EC,
    (void*)fn_802261A8,
};

void* lbl_802A2FB0[14] = {
    0,
    0,
    (void*)SendClosing__Q34nw4r2ef15ParticleManagerFv,
    (void*)DestroyFunc__Q34nw4r2ef15ParticleManagerFv,
    (void*)EGG_ExpParticleManager_initialize,
    (void*)CreateParticle__Q34nw4r2ef15ParticleManagerFUsQ34nw4r4math4VEC3Q34nw4r4math4VEC3PCQ34nw4r4math5MTX34fPCQ34nw4r2ef21EmitterInheritSettingPQ34nw4r2ef8ParticleUs,
    (void*)EGG_ExpParticleManager_calc,
    (void*)Draw__Q34nw4r2ef15ParticleManagerFRCQ34nw4r2ef8DrawInfo,
    (void*)EGG_ExpParticleManager_destroy,
    (void*)EGG_ExpParticleManager_setLife,
    (void*)EGG_ExpParticleManager_setSize,
    (void*)EGG_ExpParticleManager_setRotate,
    (void*)EGG_ExpParticleManager_reset,
    0,
};
#pragma explicit_zero_data reset

EffectCreatorData* __ct__Q23EGG13EffectCreatorFPQ23EGG6Effect(
    EffectCreatorData* self, EffectObject* effect) {
  self->setVTable(lbl_802A2F88);
  self->mFlags = 0;
  self->mEffect = effect;
  self->v24();
  return self;
}

EffectCreatorData* fn_80225F64(EffectCreatorData* self, int flag) {
  if (self != NULL) {
    if (flag > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void fn_80225FA4(EffectCreatorData* self) {
  if (self->mEffect->v0C()) {
    self->mFlags = (self->mFlags & ~1) | 2;
  } else {
    self->mFlags = (self->mFlags | 1) & ~2;
  }
}

void fn_8022600C(EffectCreatorData* self) {
  if (self->mFlags & 2) {
    self->mEffect->v10();
  }
  self->mFlags &= ~3;
}

void fn_80226060(EffectCreatorData* self, const VEC3f& pos) {
  if (self->mFlags & 2) {
    self->mEffect->v74(pos);
  } else {
    self->mPos = pos;
  }
}

void fn_8022609C(EffectCreatorData* self, const InheritSetting& setting) {
  if (!(self->mFlags & 2)) {
    self->mInherit.speed = setting.speed;
    self->mInherit.scale = setting.scale;
    self->mInherit.alpha = setting.alpha;
    self->mInherit.color = setting.color;
    self->mInherit.weight = setting.weight;
    self->mInherit.type = setting.type;
    self->mInherit.flag = setting.flag;
    self->mInherit.alphaFuncPri = setting.alphaFuncPri;
    self->mInherit.alphaPri = setting.alphaPri;
  }
}

void fn_802260F4(EffectCreatorData* self) {
  if (self->mFlags & 1) {
    if (self->mEffect != NULL &&
        IsValid__Q34nw4r2ef10HandleBaseCFv(&self->mEffect->mHandle)) {
      Emitter* emitter = GetFirstEmitter__Q34nw4r2ef6EffectCFv(
          GetPtr__Q34nw4r2ef10HandleBaseCFv(&self->mEffect->mHandle));
      if (emitter != NULL && emitter->mResource != NULL) {
        self->mCounter += emitter->mStep;
        if (self->mCounter >= 1.0f) {
          self->mCounter -= 1.0f;
          CreateEmitterTmp__Q34nw4r2ef7EmitterFPQ34nw4r2ef15EmitterResourcePQ34nw4r2ef21EmitterInheritSettingPQ34nw4r2ef8ParticleUsPCQ34nw4r4math4VEC3(
              emitter, emitter->mResource, &self->mInherit, NULL, 0,
              &self->mPos);
        }
      }
    }
  }
}

void fn_802261A8(EffectCreatorData* self) {
  self->mFlags = 0;
  self->mCounter = 0.0f;
  self->mPos.x = 0.0f;
  self->mPos.y = 0.0f;
  self->mPos.z = 0.0f;
  self->mInherit.speed = 0;
  self->mInherit.scale = 0;
  self->mInherit.alpha = 0;
  self->mInherit.color = 0;
  self->mInherit.weight = 0x80;
  self->mInherit.flag = 0;
  self->mInherit.alphaFuncPri = 0;
  self->mInherit.alphaPri = 0;
}

u32 fn_802261EC(const EffectCreatorData* self) {
  return (self->mFlags >> 1) & 1;
}

ParticleManagerData* EGG_ExpParticleManager_construct(ParticleManagerData* self) {
  __ct__Q34nw4r2ef15ParticleManagerFv(self);
  self->setVTable(lbl_802A2FB0);
  self->mFlags = 0;
  self->v30();
  return self;
}

ParticleManagerData* EGG_ExpParticleManager_destroy(ParticleManagerData* self, int flag) {
  if (self != NULL) {
    __dt__Q34nw4r2ef15ParticleManagerFv(self, 0);
    if (flag > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

void EGG_ExpParticleManager_initialize(ParticleManagerData* self, void* emitter, void* resource) {
  self->v30();
  Initialize__Q34nw4r2ef15ParticleManagerFPQ34nw4r2ef7EmitterPQ34nw4r2ef15EmitterResource(
      self, emitter, resource);
}

void EGG_ExpParticleManager_calc(ParticleManagerData* self) {
  Calc__Q34nw4r2ef15ParticleManagerFv(self);
  if (self->mFlags != 0) {
    for (ManagedEmitter* it = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(
             &self->mEmitters, NULL);
         it != NULL; it = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(
                         &self->mEmitters, it)) {
      u16 kind = it->mKind;
      u32 status = it->mLifeStatus;
      if (kind == 1 && (status == 1 || status == 2)) {
        if (self->mFlags & 1) {
          it->mCalcRemain = self->mCalcRemain;
        }
        ParameterData* param = &it->mParameter;
        if (param != NULL) {
          if (self->mFlags & 2) {
            param->mScale.x = self->mScale.x;
            param->mScale.y = self->mScale.y;
          }
          if (self->mFlags & 4) {
            param->mRotate.x = self->mRotate.x;
            param->mRotate.y = self->mRotate.y;
            param->mRotate.z = self->mRotate.z;
          }
        }
      }
    }
  }
}

void EGG_ExpParticleManager_setLife(ParticleManagerData* self, u16 calcRemain) {
  self->mFlags |= 1;
  self->mCalcRemain = calcRemain;
}
}
