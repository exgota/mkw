// Size and rotation override and reset of EGG's particle manager.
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

extern "C" {
void EGG_ExpParticleManager_setSize(ParticleManagerData* self, VEC2f& scale) {
  self->mFlags |= 2;
  self->mScale.set(scale.x, scale.y);
}

void EGG_ExpParticleManager_setRotate(ParticleManagerData* self, const VEC3f& rotate) {
  self->mFlags |= 4;
  self->mRotate.set(rotate.x, rotate.y, rotate.z);
}

void EGG_ExpParticleManager_reset(ParticleManagerData* self) {
  self->mFlags = 0;
  self->mCalcRemain = 0;
  self->mScale.x = 1.0f;
  self->mScale.y = 1.0f;
  self->mRotate.x = 0.0f;
  self->mRotate.y = 0.0f;
  self->mRotate.z = 0.0f;
}
}
