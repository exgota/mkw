#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rk_types.h>

namespace nw4r {
namespace math {
void MTX34RotXYZFIdx(MTX34* out, f32 x, f32 y, f32 z);
} // namespace math

namespace ef {

class EffectProject;
struct Emitter;

struct LinkedObject {};

struct HandleBase {
  HandleBase();
  bool IsValid() const;
  LinkedObject* GetPtr() const;

  u32 mObjectID;
  LinkedObject* mObject;
};

class Effect : public LinkedObject {
public:
  u16 GetNumEmitter() const;
  Emitter* GetEmitter(u16 idx);
  void RetireEmitterAll();
  void RetireParticleAll();
  void ForeachParticleManager(void (*func)(void*, u32), u32 arg, bool clear);
  void SetRootMtx(const math::MTX34& mtx);

  void SetStopCreate(int stop) {
    if (stop) {
      mFlags |= 1;
    } else {
      mFlags &= ~1;
    }
  }
  void SetStopCalc(int stop) {
    if (stop) {
      mFlags |= 2;
    } else {
      mFlags &= ~2;
    }
  }

  u8 _00[0xc];
  u32 mLifeStatus; // 0x0c
  u8 _10[0x40];
  u32 mFlags; // 0x50
  u8 _54[0x30];
  math::_VEC3 mRootRotate; // 0x84
};

struct ParticleManager {
  u8 _00[0x1c];
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1C();
  virtual void vf20();
  virtual void vf24(u32 arg);
  virtual void vf28(u32 arg);
  virtual void vf2C(u32 arg);

  u8 _20[0x38];
  math::_VEC2 mScale;     // 0x58
  math::_VEC3 mRotate;    // 0x60
  u8 mLightType;          // 0x6c
  u8 mLightColor[4];      // 0x6d
};

struct ResAnimCurve {
  ResAnimCurve(u8* data) : mData(data) {}
  ResAnimCurve(const ResAnimCurve& other) : mData(other.mData) {}
  void SetStop(bool stop);

  u8* mData;
};

struct PtclTrackTable {
  u16 mNum;
  u16 _02;
  u8* mTracks[1];
};

struct EmitterDesc {
  u8 _00[0x0a];
  u16 mEmitLife; // 0x0a
  u8 _0C[0x4];
  f32 mEmitSpeed; // 0x10
  u8 _14[0x38];
  f32 mEmitRate; // 0x4c
  u8 _50[0x4];
  f32 mRotate[3]; // 0x54
  u8 _60[0x2e];
  u8 mFlags[2]; // 0x8e
};

struct ResEmitterData {
  u32 _00;
  u32 mHeaderSize; // 0x04
  EmitterDesc mDesc; // 0x08
};

struct ResEmitter {
  ResEmitter(ResEmitterData* data) : mData(data) {}
  ResEmitter(const ResEmitter& other) : mData(other.mData) {}
  ResAnimCurve GetPtclTrack(u16 idx);

  ResEmitterData* mData;
};

// Same layout as ResEmitter, with the accessors that the game inlines.
// Accessor shapes adapted from the CC0 ogws nw4r/ef/ef_res_emitter.h.
struct ResEmitterInline {
  ResEmitterInline(ResEmitterData* data) : mData(data) {}

  u8* SkipEmitterDesc() {
    u8* ptr = reinterpret_cast<u8*>(mData);
    ptr += mData->mHeaderSize + 8;
    return ptr;
  }
  u8* SkipParticleParameterDesc() {
    u8* ptr = SkipEmitterDesc();
    ptr += *reinterpret_cast<u32*>(ptr) + sizeof(u32);
    return ptr;
  }
  u8** GetPtclTrackTbl() {
    u8* ptr = SkipParticleParameterDesc();
    u8** table = reinterpret_cast<u8**>(ptr + 4);
    return table;
  }
  u16 GetNumPtclTrack() {
    const u8* ptr = SkipParticleParameterDesc();
    return *reinterpret_cast<const u16*>(ptr);
  }
  ResAnimCurve GetPtclTrack(u16 idx) {
    u8** table = GetPtclTrackTbl();
    return ResAnimCurve(table[idx]);
  }

  ResEmitterData* mData;
};

struct Emitter {
  u16 GetNumParticleManager() const;
  ParticleManager* GetParticleManager(u16 idx);
  void CalcGlobalMtx(math::MTX34* mtx);
  void SetMtxDirty();

  EmitterDesc* GetDesc() const { return mRes != 0 ? &mRes->mDesc : 0; }

  u8 _00[0x28];
  f32 mEmitRatio; // 0x28
  u8 _2C[0x4];
  u16 mEmitIntervalRandom; // 0x30
  u16 mEmitInterval;       // 0x32
  u8 _34[0x34];
  f32 mSpeed; // 0x68
  u8 _6C[0x10];
  f32 mRate; // 0x7c
  u8 _80[0x4];
  math::_VEC3 mRotate; // 0x84
  u8 _90[0xc];
  math::_VEC3 mTranslate; // 0x9c
  u8 _A8[0x10];
  ResEmitterData* mRes; // 0xb8
};

class Resource {
public:
  static Resource* GetInstance();
  ResEmitter FindEmitter(const char* name, EffectProject* project) const;
};

} // namespace ef
} // namespace nw4r

namespace EGG {

class Effect {
public:
  Effect(const char* name, int group);
  ~Effect();

  bool create();
  void setScale(f32 scale);
  void setScale(const Vector3f& scale);
  void setPos(const Vector3f& pos);
  void setMtx(const Matrix34f& mtx);
  void calc();

  nw4r::ef::Effect* getPtr() const { return static_cast<nw4r::ef::Effect*>(mHandle.GetPtr()); }
  bool isAlive() const {
    nw4r::ef::Effect* effect = getPtr();
    int status = effect == 0 ? 0 : effect->mLifeStatus;
    return status == 1 || status == 2;
  }

  const void* mVtable; // 0x00 (table lbl_802A2DC8; its slots are free functions)
  char mName[0x20];    // 0x04
  int mGroup;          // 0x24
  u32 mFlags;          // 0x28
  nw4r::math::_VEC3 mScale; // 0x2c
  nw4r::math::_VEC3 mPos;   // 0x38
  Matrix34f mMtx;           // 0x44
  nw4r::ef::HandleBase mHandle; // 0x74
};

static_assert(sizeof(Effect) == 0x7c);

} // namespace EGG
