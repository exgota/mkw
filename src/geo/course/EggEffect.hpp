#pragma once

// The parts of EGG::Effect the course objects call.

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

namespace nw4r {
namespace ef {

/// Only the state of an emitter or effect.
struct ReferencedObject {
  enum LifeStatus { NW4R_EF_LS_CLOSED, NW4R_EF_LS_ACTIVE, NW4R_EF_LS_WAIT, NW4R_EF_LS_CLOSING };

  u8 _00[0xc];
  LifeStatus mLifeStatus; // 0x0c
};

/// Weak reference to an effect. GetPtr() is null once the effect is gone.
class HandleBase {
public:
  ReferencedObject* GetPtr() const;

  ReferencedObject::LifeStatus getLifeStatus() const {
    ReferencedObject* object = GetPtr();
    if (object == 0) {
      return ReferencedObject::NW4R_EF_LS_CLOSED;
    }
    return object->mLifeStatus;
  }

  u32 mObjectId; // 0x00
  void* mObject; // 0x04
};

} // namespace ef
} // namespace nw4r

namespace EGG {
class Effect {
public:
  Effect(const char* name, int creatorIdx);
  virtual ~Effect();                                  // 0x08
  virtual void create();                              // 0x0c
  virtual void fade();                                // 0x10
  virtual void followFade();                          // 0x14
  virtual void kill();                                // 0x18
  virtual void setDisableCalc(bool disable);          // 0x1c
  virtual void setDisableDraw(bool disable);          // 0x20
  virtual void setDisableCalcDraw(bool disable);      // 0x24
  virtual void setLife(u16 life);                     // 0x28
  virtual void setEmitRatio(f32 ratio);               // 0x2c
  virtual void setEmitInterval(u16 interval);         // 0x30
  virtual void setEmitEmitDiv(u16 emitDiv);           // 0x34
  virtual void setPowerRadiationDir(f32 dir);         // 0x38
  virtual void setPowerSpecDir(f32 dir);              // 0x3c
  virtual void setPowerSpecDirAddBase(f32 dir);       // 0x40
  virtual void setSpecDir(const Vector3f& dir);       // 0x44
  virtual void setSpecDirAddBase(const Vector3f& dir); // 0x48
  virtual void setVelocity(const Vector3f& velocity);  // 0x4c
  virtual void setColor(u8 r, u8 g, u8 b, u8 a);       // 0x50
  virtual void setParticleSize(const void* size);      // 0x54
  virtual void setParticleScale(const void* scale);    // 0x58
  virtual void setManagerRotate(const Vector3f& rot);  // 0x5c
  virtual void setParticleRotate(const Vector3f& rot); // 0x60
  virtual void setLocalScale(const Vector3f& scale);   // 0x64
  virtual void setDynamicsScale(const Vector3f& scale, const void*); // 0x68
  virtual void setScale(f32 scale);                                  // 0x6c
  virtual void setScale(const Vector3f& scale);                      // 0x70
  virtual void setPos(const Vector3f& pos);                          // 0x74
  virtual void setMtx(const void* mtx);                              // 0x78
  virtual void setAnimStop(u32 index, bool enable);                  // 0x7c
  virtual void calc();                                               // 0x80
  virtual void reset();                                              // 0x84

  bool isAlive() const {
    nw4r::ef::ReferencedObject::LifeStatus status = mHandle.getLifeStatus();
    return status == nw4r::ef::ReferencedObject::NW4R_EF_LS_ACTIVE ||
           status == nw4r::ef::ReferencedObject::NW4R_EF_LS_WAIT;
  }

  u8 _04[0x74 - 0x04];
  nw4r::ef::HandleBase mHandle; // _74
};

/// A copy of another effect, with its own position.
class EffectCreator {
public:
  explicit EffectCreator(Effect* effect);
  virtual ~EffectCreator();                 // 0x08
  virtual void create();                    // 0x0c
  virtual void fade();                      // 0x10
  virtual void setPos(const Vector3f& pos); // 0x14
  virtual void setMtx(const void* mtx);     // 0x18
  virtual void calc();                      // 0x1c

  u8 _04[0x28 - 0x04];
};
} // namespace EGG
