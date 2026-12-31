#include <egg/gfx/eggTexture.hpp>

#include <egg/gfx/eggStateGXInternal.hpp>

extern "C" {
extern StateGXCache lbl_80384520;

void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, GXTexFmt format, u8 mipmap);
void GXSetCopyFilter(u8 antialias, const u8 samplePattern[12][2], u8 useFilter, const u8 filter[7]);
void GXSetCopyClear(GXColor color, u32 depth);
void GXSetCopyClamp(int clamp);
void GXCopyTex(void* buffer, u8 clear);
void GXPixModeSync();
void GXSetColorUpdate(u8 enable);
void GXSetAlphaUpdate(u8 enable);
void GXSetZMode(u8 test, int compare, u8 update);

#pragma explicit_zero_data on
extern const u8 lbl_80257440[12][2] = {{0}}; // sample pattern, not used without antialiasing
#pragma explicit_zero_data reset

extern const EGG::CopyFilter lbl_80388AB8 = {{21, 0, 0, 22, 0, 21, 0}};
extern const EGG::CopyFilter lbl_80388AC0 = {{0, 0, 1, 63, 0, 0, 0}}; // no blur
extern const GXColor lbl_80389168 = {0, 0, 0, 0};
}

// The byte-only structs below are copied as in the original only with this on. It must come after
// the tables, which would otherwise lose their 8-byte alignment.
#pragma legacy_struct_alignment on

namespace EGG {

struct ScopedColor {
  u8 mOld;
  ScopedColor(u8 enable) { mOld = set(enable); }
  ~ScopedColor() {
    GXSetColorUpdate(mOld);
    lbl_80384520.colorUpdate = mOld;
  }
  static u8 set(bool enable) {
    u8 old = lbl_80384520.colorUpdate;
    GXSetColorUpdate(enable);
    lbl_80384520.colorUpdate = enable;
    return old;
  }
};

struct ScopedAlpha {
  u8 mOld;
  ScopedAlpha(u8 enable) { mOld = set(enable); }
  ~ScopedAlpha() {
    GXSetAlphaUpdate(mOld);
    lbl_80384520.alphaUpdate = mOld;
  }
  static u8 set(bool enable) {
    u8 old = lbl_80384520.alphaUpdate;
    GXSetAlphaUpdate(enable);
    lbl_80384520.alphaUpdate = enable;
    return old;
  }
};

void CapTexture::configure() {
  mFlags = 1;
  mCapFlags = 0;
  mClearColor = lbl_80389168;
  mClearDepth = 0xffffff;
  mCopyFilter = lbl_80388AC0;
}

void CapTexture::copyFromScreen(u16 left, u16 top, bool isHalfSize, GXTexFmt format) {
  int copyFormat = format == -1 ? mFormat : format;
  u16 width = isHalfSize ? mWidth * 2 : mWidth;
  u16 height = isHalfSize ? mHeight * 2 : mHeight;
  GXSetTexCopySrc(left, top, width, height);
  GXSetTexCopyDst(mWidth, mHeight, (GXTexFmt)copyFormat, isHalfSize);
  GXSetCopyFilter(false, lbl_80257440, (mCapFlags & CAP_FLAG_COPY_FILTER) ? true : false,
                  (mCapFlags & CAP_FLAG_COPY_FILTER) ? mCopyFilter.mWeights : lbl_80388AC0.mWeights);

  ScopedColor color((mCapFlags & 1) != 0);
  ScopedAlpha alpha((mCapFlags & 2) != 0);
  GXSetZMode(true, 7, (mCapFlags & 4) != 0);
  GXSetCopyClear(mClearColor, mClearDepth);
  GXSetCopyClamp(3);
  GXCopyTex(mBuffer, true);
  GXSetCopyFilter(false, lbl_80257440, false, lbl_80388AC0.mWeights);
  if (mCapFlags & CAP_FLAG_10) {
    GXPixModeSync();
  }
}

} // namespace EGG
