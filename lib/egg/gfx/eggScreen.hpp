// Adapted from the CC0 ss egg/gfx/eggScreen.h.
#pragma once

#include <egg/gfx/eggFrustum.hpp>
#include <nw4r/ut/utColor.hpp>
#include <rvl/gx/gx.h>

namespace EGG {

class Screen : public Frustum {
public:
  enum TVMode { TV_MODE_4_3, TV_MODE_16_9, TV_MODE_UNK_3, TV_MODE_MAX };

  typedef void (*ChangeTVModeFunc)(void* arg);

  struct DataEfb {
    struct Viewport {
      f32 x1; // 0x00
      f32 y1; // 0x04
      f32 x2; // 0x08
      f32 y2; // 0x0c
      f32 z1; // 0x10
      f32 z2; // 0x14
    } vp;
    s32 sc_ox; // 0x18
    s32 sc_oy; // 0x1c
  };

  struct TVModeInfo {
    u16 width;               // 0x00
    u16 height;              // 0x02
    nw4r::math::_VEC2 ratios; // 0x04
  };

  static void Initialize(const u16* maxX, const u16* maxY, Screen* userRoot);
  static void SetTVMode(TVMode tvMode);
  static void SetTVModeDefault();

  Screen();
  Screen(f32 x, f32 y, f32 width, f32 height, const Screen* parent, CanvasMode mode);
  Screen(const Screen& other);

  virtual ~Screen() {}                                  // 0x08
  virtual void SetProjectionGX() const;                 // 0x0c
  virtual void CopyToG3D(nw4r::g3d::Camera camera) const; // 0x10

  void CopyFromAnother(const Screen& other);
  void GetPosSizeInEfb() const;
  const DataEfb& GetDataEfb() const;
  bool IsChangeEfb() const;
  void CalcMatrixForDrawQuad(nw4r::math::MTX34* mtx, f32 x, f32 y, f32 sx, f32 sy) const;
  void FillBufferGX(u32 flags, nw4r::ut::Color color, u32 z) const;
  void GetGlobalPos(f32* outX, f32* outY) const;
  void ConvertToEfb(f32 x, f32 y, f32* outX, f32* outY) const;

  const Screen* GetParent() const { return mParent; }
  void SetParent(const Screen* parent) {
    const Screen* newParent = parent != NULL ? parent : spRoot;
    if (mParent != newParent) {
      SetDirty(true);
      mParent = newParent;
    }
  }
  void SetUnkFlag8() {
    if ((mFlags & FLAG_0x08) == 0) {
      SetDirty(true);
    }
    mFlags |= FLAG_0x08;
  }

  TVMode GetComputedTVMode() const {
    if ((mFlags & FLAG_0x20) == 0) {
      return (mFlags & FLAG_0x08) == 0 ? sTVMode : TV_MODE_UNK_3;
    }
    return TV_MODE_4_3;
  }

  static TVMode GetTVMode() { return sTVMode; }
  static const TVModeInfo& GetTVModeInfo(TVMode mode) { return sTVModeInfo[mode]; }
  static u16 GetSizeXMax() { return sTVModeInfo[sTVMode].width; }
  static u16 GetSizeYMax() { return sTVModeInfo[sTVMode].height; }

private:
  const Screen* mParent;      // 0x3c
  nw4r::math::VEC2 mPosition; // 0x40
  mutable DataEfb mDataEfb;   // 0x48

  static TVMode sTVMode;
  static Screen* spRoot;
  static ChangeTVModeFunc sChangeTVModeFunc;
  static void* spChangeTVModeFuncInfo;
  static nw4r::math::VEC2 sCanvasScale;
  static nw4r::math::VEC2 sCanvasOffset;
  static TVModeInfo sTVModeInfo[TV_MODE_MAX];
};

} // namespace EGG
