#define NW4R_MATH_BROADWAY
#include <nw4r/math/config.h>
#include <egg/util/eggEffect.hpp>
#include <rvl/mtx/mtx.h>

extern "C" {
double acos(double);
double atan2(double, double);

extern const f32 lbl_80388CE0; // 0.0f
extern const f32 lbl_80388CE4; // 1.0f
extern const f32 lbl_80388CE8; // 256.0f / (2 * PI)
}

namespace {

inline f32 ArcTan2(f32 y, f32 x) {
  return static_cast<f32>(atan2(y, x));
}

inline void MTX34RotXYZRad(nw4r::math::MTX34* out, f32 x, f32 y, f32 z) {
  nw4r::math::MTX34RotXYZFIdx(out, lbl_80388CE8 * x, lbl_80388CE8 * y, lbl_80388CE8 * z);
}

inline nw4r::ef::EmitterDesc* getDesc(nw4r::ef::ResEmitterData* res) {
  return &res->mDesc;
}

} // namespace

extern "C" void Effect_setSpecDirAddBase(EGG::Effect* self, const nw4r::math::VEC3* dir) {
  if (self->mHandle.IsValid()) {
    int num = self->getPtr()->GetNumEmitter();
    for (int i = 0; i < num; i++) {
      nw4r::ef::Emitter* emitter = self->getPtr()->GetEmitter(i);
      if (emitter != 0) {
        nw4r::ef::ResEmitterData* res = emitter->mRes;
        if (res != 0) {
          nw4r::ef::EmitterDesc* desc = getDesc(res);
          if (desc != 0) {
            nw4r::math::MTX34 rot;
            nw4r::math::MTX34 inverse;
            nw4r::math::MTX34 global;
            nw4r::math::VEC3 base(lbl_80388CE0, lbl_80388CE4, lbl_80388CE0);
            emitter->CalcGlobalMtx(&global);
            global.mtx[0][3] = lbl_80388CE0;
            global.mtx[1][3] = lbl_80388CE0;
            global.mtx[2][3] = lbl_80388CE0;
            MTX34RotXYZRad(&rot, desc->mRotate[0], desc->mRotate[1], desc->mRotate[2]);
            nw4r::math::VEC3Transform(&base, &rot, &base);
            nw4r::math::VEC3Transform(&base, &global, &base);
            base += *dir;
            nw4r::math::VEC3Normalize(&base, &base);
            if (PSMTXInverse(global, inverse)) {
              Vec local;
              PSMTXMultVec(inverse, base, &local);
              emitter->mRotate.x = static_cast<f32>(acos(local.y));
              emitter->mRotate.y = ArcTan2(local.x, local.z);
              emitter->mRotate.z = lbl_80388CE0;
            }
          }
        }
      }
    }
  }
}
