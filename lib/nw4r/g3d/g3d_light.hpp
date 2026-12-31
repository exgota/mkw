// Source:
// https://github.com/doldecomp/ogws/blob/master/include/nw4r/g3d/g3d_light.h

#pragma once

#include <rk_types.h>
#include <rvl/gx/gxLight.h>

namespace nw4r {
namespace g3d {

class LightObj {
public:
  void Clear();
  void InitLightColor(GXColor color);
  void InitLightPos(f32 x, f32 y, f32 z);
  void InitLightDir(f32 nx, f32 ny, f32 nz);
  void InitLightSpot(f32 cutoff, GXSpotFn spotFn);
  void InitLightAttnA(f32 aa, f32 ab, f32 ac);
  void InitLightDistAttn(f32 distance, f32 brightness, GXDistAttnFn distAttnFn);
  void InitLightAttnK(f32 ka, f32 kb, f32 kc);
  void InitLightShininess(f32 shininess);

  void Enable() { mFlag |= FLAG_ENABLE_LIGHT; }
  void Disable() { mFlag &= ~FLAG_ENABLE_LIGHT; }
  bool IsEnable() const { return (mFlag & FLAG_ENABLE_LIGHT) ? true : false; }
  void DisableColor() { mFlag |= FLAG_DISABLE_COLOR; }
  void DisableAlpha() { mFlag |= FLAG_DISABLE_ALPHA; }

private:
  enum LightObjFlag {
    FLAG_SPOT = 0x1,
    FLAG_SPECULAR = 0x2,
    FLAG_ENABLE_LIGHT = 0x4,
    FLAG_SPECULAR_DIR = 0x8,
    FLAG_DISABLE_COLOR = 0x10,
    FLAG_DISABLE_ALPHA = 0x20,
  };

  u32 mFlag;       // 0x00
  GXLightObj mObj; // 0x04
};

struct AmbLightObj {
  u8 r, g, b, a;
};

struct LightSetData;

class LightSetting {
public:
  LightObj* GetLightObjArray() { return mpLightObjArray; }
  AmbLightObj* GetAmbLightObjArray() { return mpAmbLightObjArray; }

private:
  u16 mNumLight;                     // 0x00
  u16 mNumLightSet;                  // 0x02
  LightObj* mpLightObjArray;         // 0x04
  AmbLightObj* mpAmbLightObjArray;   // 0x08
  LightSetData* mpLightSetDataArray; // 0x0C
};

} // namespace g3d
} // namespace nw4r
