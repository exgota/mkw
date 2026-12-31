#pragma legacy_struct_alignment on
#define VEC3_DTOR_INLINE
#include <egg/gfx/eggShadowTexture.hpp>
#include <rvl/gx/gxTexture.h>

/// A color that is set and copied as one word.
union ColorWord {
  GXColor channels;
  u32 word;
};

namespace nw4r {
namespace g3d {
class ResTexSrt {
public:
  bool SetEffectMtx(u32 id, const math::MTX34* pMtx);
};
namespace G3DState {
void Invalidate(u32 flag);
}
} // namespace g3d
} // namespace nw4r

namespace EGG {

class G3DUtility {
public:
  static u8 sId;
  static void* sTempMem;
  static u32 sTempMemIndex;
  static u32 sTempMemSize;

  /// Take size bytes from the temporary memory, aligned to 32 bytes.
  static inline void* allocTemp(u32 size) {
    u32 rest = sTempMemIndex & 0x1f;
    if (rest != 0) {
      sTempMemIndex += 0x20 - rest;
    }
    void* ptr = (u8*)sTempMem + sTempMemIndex;
    sTempMemIndex += size;
    return ptr;
  }
};

class PostEffectBlurSimple : public PostEffectBase {
public:
  f32 mRadius;    // 0x28
  GXColor mColor; // 0x2C
  u8 mAlpha;      // 0x30
  u32 mTevScale;  // 0x34
  bool mSkipStage2; // 0x38

  void setBlend(BOOL blend) { mBlendMode = blend ? 1 : 0; }
};

class Screen {
public:
  Screen() {}
  Screen(const Screen& other);

  void SetProjectionGX() const;

  u32 mProjType;                 // 0x00
  s32 mCanvasMode;               // 0x04
  f32 mWidth;                    // 0x08
  f32 mHeight;                   // 0x0c
  u8 _10[0x18 - 0x10];           // 0x10
  f32 mNearZ;                    // 0x18
  f32 mFarZ;                     // 0x1c
  u8 _20[0x34 - 0x20];           // 0x20
  u16 mFlags;                    // 0x34
  u8 _38[0x3c - 0x38];           // 0x38
  const Screen* mParent;         // 0x3c
  u8 _40[0x68 - 0x40];           // 0x40
};

} // namespace EGG

extern "C" {
struct StateGXCache {
  u8 _00[0xc];
  u8 colorUpdate; // 0x0c
  u8 alphaUpdate; // 0x0d
};
struct ScreenEfb {
  f32 x;
  f32 y;
  f32 width;
  f32 height;
};

extern StateGXCache lbl_80384520;
extern u16 lbl_80386F38[4];
extern GXColor lbl_80386F5C;
extern const EGG::CopyFilter lbl_80388AB8;
extern const GXColor lbl_80388B44;

void DCStoreRange(const void*, u32);
void GXSetColorUpdate(u8);
void GXSetAlphaUpdate(u8);
void GXSetChanMatColor(int, GXColor);
void GXSetNumTevStages(u8);
void GXSetTevOrder(int, int, int, int);
void GXSetTevKColorSel(int, int);
void GXSetTevKAlphaSel(int, int);
void GXSetTevKColor(int, ColorWord);
void GXSetTevColorIn(int, int, int, int, int);
void GXSetTevAlphaIn(int, int, int, int, int);

void fn_802311EC(EGG::ShadowTexture* self, f32 scale);
u16 ScnMdlEx_getViewMtxCount(EGG::ScnMdlEx* self);
void fn_8023074C(EGG::ScnMdlEx* self, const nw4r::math::MTX34* view, void* buffer);
void eggScnMdlEx_BigThing(EGG::ScnMdlEx* self, u32 drawMode, bool, bool, void* buffer);

void __ct__Q23EGG6ScreenFffffPCQ23EGG6ScreenQ33EGG7Frustum10CanvasMode(EGG::Screen* self, const EGG::Screen* parent, u32 canvas, f32 x, f32 y, f32 width, f32 height);
const ScreenEfb* GetDataEfb__Q23EGG6ScreenCFv(const EGG::Screen*);
void CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(const EGG::Screen*, nw4r::math::MTX34*, f32 x, f32 y, f32 width, f32 height);

void DrawGX_setMatChannels(int);
void DrawGX_setMatTexGen(int);
void DrawGX_setMatIndirect();
void DrawGX_setMatPE(int, int);
void DrawGX_clearEfb(const nw4r::math::MTX34*, bool, bool, bool, GXColor, bool);
}

namespace EGG {

/// A matrix aligned to 8 bytes on the stack.
struct AlignedMtx34 : public nw4r::math::MTX34 {
} __attribute__((aligned(8)));

// By whether the alpha is drawn, and by whether the texture is not GX_TF_I8.
static const u32 sCaptureFormats[2][2] = {{0x28, 0x20}, {0x28, 0x20}};
static const GXColor sClearColor = {0, 0, 0, 0};

static inline void setColorUpdate(bool enable) {
  GXSetColorUpdate(enable);
  lbl_80384520.colorUpdate = enable;
}

static inline void setAlphaUpdate(bool enable) {
  GXSetAlphaUpdate(enable);
  lbl_80384520.alphaUpdate = enable;
}

/// Not in the game, which only keeps the constants of a function that was here.
/// The values and what they are for are a guess from the order of the constants.
void ShadowTexture::init() {
  mRadiusScale = 1.0f;
  mDirection = Vector3f(0.0f, -1.0f, 0.0f);
  unk_118 = 0.5f;
}

static inline void setBlurData(PostEffectBlur* blur, int idx, const f32& radius, const u8& alpha) {
  blur->mBlurData[idx].mRadius = radius;
  GXColor color = {alpha, alpha, alpha, alpha};
  blur->mBlurData[idx].mColor = color;
}

void ShadowTexture::calc() {
  if (mShadowFlags & FLAG_ENABLED) {
    if (mParent == nullptr) {
      setBlurData(mBlur, 0, unk_118, unk_11C);
      setBlurData(mBlur, 1, unk_120, unk_124);
      fn_802311EC(this, mRadiusScale);
      calcViewMtx();
      mClearColor = sClearColor;
      setCapFlag(7);
      mShadowFlags &= ~FLAG_CAPTURED;
    }
    calcTexMtx();
  }
}

void ShadowTexture::calcViewMtx() {
  nw4r::math::MTX34& mtx = mViewMtx;
  if (mRadius > 0.0f) {
    f32 scale = (mShadowFlags & FLAG_HALF_SIZE) == 0 ? 1.0f : 2.0f;
    Vector3f dir = mDirection * (-1.0f / PSVECMag(mDirection));
    Vector3f pos(mCenter.x + dir.x * (2.0f * mRadius), mCenter.y + dir.y * (2.0f * mRadius), mCenter.z + dir.z * (2.0f * mRadius));
    Vector3f up(0.0f, 1.0f, 0.0f);
    f32 absY = __fabsf(dir.y);
    if (absY > 0.9999f) {
      up.y = 0.0f;
      up.z = dir.y > 0.0f ? -1.0f : 1.0f;
    }
    Vector3f right;
    PSVECCrossProduct(up, dir, right);
    PSVECNormalize(right, right);
    PSVECCrossProduct(dir, right, up);
    f32 zoom = 1.0f;
    f32 s = scale * mWidth / (2.0f * mRadius * zoom);
    mtx.e._00 = right.x * s;
    mtx.e._01 = right.y * s;
    mtx.e._02 = right.z * s;
    mtx.e._03 = s * -(pos.x * right.x + pos.y * right.y + pos.z * right.z);
    mtx.e._10 = up.x * s;
    mtx.e._11 = up.y * s;
    mtx.e._12 = up.z * s;
    mtx.e._13 = s * -(pos.x * up.x + pos.y * up.y + pos.z * up.z);
    mtx.e._20 = dir.x;
    mtx.e._21 = dir.y;
    mtx.e._22 = dir.z;
    mtx.e._23 = -(pos.x * dir.x + pos.y * dir.y + pos.z * dir.z);
  } else {
    PSMTXIdentity(mtx);
  }
}

static inline void calcProjMtx(const ShadowTexture* texture, Mtx mtx) {
  f32 scale = (texture->mShadowFlags & ShadowTexture::FLAG_HALF_SIZE) == 0 ? 0.5f : 1.0f;
  f32 width = scale * texture->mWidth;
  f32 height = scale * texture->mHeight;
  C_MTXLightOrtho(mtx, height, -height, -width, width, 0.5f, -0.5f, 0.5f, 0.5f);
}

void ShadowTexture::calcTexMtx() {
  Mtx proj;
  if (mParent != nullptr) {
    calcProjMtx(getParent(), proj);
    Mtx inv;
    Mtx mtx;
    PSMTXInverse(unk_DC, inv);
    PSMTXInverse(mParent->mViewMtx, mtx);
    PSMTXConcat(inv, mtx, mtx);
    mtx[2][0] *= -1.0f;
    mtx[2][1] *= -1.0f;
    mtx[2][2] *= -1.0f;
    mtx[2][3] *= -1.0f;
    PSMTXConcat(unk_DC, mtx, mtx);
    PSMTXInverse(mtx, mViewMtx);
  } else {
    calcProjMtx(this, proj);
  }
  PSMTXConcat(proj, mViewMtx, mTexMtx);
  for (int i = 0; i < mReceiverCount; i++) {
    ((nw4r::g3d::ResTexSrt*)&mReceivers[i].mTexSrt)->SetEffectMtx(mReceivers[i].mId, &mTexMtx);
  }
}

static inline ColorWord makeAlphaColor(u8 alpha) {
  ColorWord color;
  color.word = 0;
  color.channels.r = alpha;
  color.channels.a = alpha;
  return color;
}

void ShadowTexture::drawModels() {
  AlignedMtx34 view;
  (nw4r::math::MTX34&)view = mViewMtx;
  DrawGX_setMatChannels(1);
  DrawGX_setMatTexGen(0);
  DrawGX_setMatIndirect();
  DrawGX_setMatPE(1, 12);
  GXSetNumTevStages(1);
  GXSetTevOrder(0, 0xff, 0xff, 0xff);
  GXSetTevKColorSel(0, 12);
  GXSetTevKAlphaSel(0, 28);
  GXSetTevColorIn(0, 15, 15, 15, 14);
  GXSetTevAlphaIn(0, 7, 7, 7, 6);
  GXSetChanMatColor(4, lbl_80388B44);

  int mtxCount = 0;
  void* buffers[128];
  u8* start = (u8*)G3DUtility::sTempMem + G3DUtility::sTempMemIndex;
  for (int i = 0; i < mModelCount; i++) {
    ScnMdlEx* model = mModels[i].mModel;
    int count = ScnMdlEx_getViewMtxCount(model);
    if (count > 0) {
      buffers[i] = G3DUtility::allocTemp(count * sizeof(nw4r::math::MTX34));
      fn_8023074C(model, &view, buffers[i]);
    } else {
      buffers[i] = nullptr;
      if (model->mScnObj != nullptr) {
        model->mScnObj->G3dProc(4, 0, &view);
      }
    }
  }
  u32 size = (u8*)G3DUtility::sTempMem + G3DUtility::sTempMemIndex - start;
  if (size != 0) {
    DCStoreRange(start, size);
  }
  nw4r::g3d::G3DState::Invalidate(0x10);

  for (int i = 0; i < mModelCount; i++) {
    if (mModels[i].unk_08 == 0) {
      u8 alpha = 0.5f + (1.0f / 255.0f) * (mAlpha * mModels[i].mAlpha);
      GXSetTevKColor(0, makeAlphaColor(alpha));
      ScnMdlEx* model = mModels[i].mModel;
      eggScnMdlEx_BigThing(model, 6, true, true, buffers[i]);
      mtxCount += ScnMdlEx_getViewMtxCount(model);
    }
  }
  for (int i = 0; i < mModelCount; i++) {
    if (mModels[i].unk_08 != 0) {
      ScnMdlEx* model = mModels[i].mModel;
      eggScnMdlEx_BigThing(model, 4, true, true, buffers[i]);
      mtxCount += ScnMdlEx_getViewMtxCount(model);
    }
  }
}

void ShadowTexture::draw(const Screen& parent, u16 drawFlag, BOOL clear, BOOL setClearColor) {
  BOOL enabled = false;
  if ((mShadowFlags & FLAG_ENABLED) && !(mShadowFlags & FLAG_CAPTURED)) {
    enabled = true;
  }
  if (enabled) {
    u16 width = mWidth;
    u16 height = mHeight;
    u16 flag = drawFlag & lbl_80386F38[0];
    bool isAlpha = (flag & 2) != 0;
    if (mShadowFlags & FLAG_HALF_SIZE) {
      width *= 2;
      height *= 2;
    }
    f32 farZ = 4.0f * mRadius;
    Screen screen;
    __ct__Q23EGG6ScreenFffffPCQ23EGG6ScreenQ33EGG7Frustum10CanvasMode(&screen, parent.mParent, 0, 0.0f, 0.0f, width, height);
    if (!(screen.mFlags & 8)) {
      screen.mFlags |= 1;
    }
    screen.mFlags |= 0x48;
    screen.mNearZ = 0.0f;
    screen.mFarZ = 0.02f + farZ;
    screen.mProjType = 0;
    screen.SetProjectionGX();

    if (clear) {
      AlignedMtx34 mtx;
      CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(&screen, &mtx, -width / 2.0f, height / 2.0f, width, height);
      DrawGX_clearEfb(&mtx, true, true, false, sClearColor, false);
    }
    if (isAlpha) {
      setColorUpdate(false);
      setAlphaUpdate(true);
    } else {
      setColorUpdate(true);
      setAlphaUpdate(false);
    }
    drawModels();

    const ScreenEfb* efb = GetDataEfb__Q23EGG6ScreenCFv(&screen);
    CapTexture* texture;
    u16 x = efb->x;
    u16 y = efb->y;
    if ((mShadowFlags & FLAG_2) || (mShadowFlags & FLAG_HALF_SIZE)) {
      setColorUpdate(true);
      setAlphaUpdate(false);
      texture = mBlur->mTex1.mpTex;
      texture->setCapFlag(CapTexture::CAP_FLAG_COPY_FILTER);
      texture->mCopyFilter = lbl_80388AB8;
      bool isSimple = (mShadowFlags & FLAG_SIMPLE_BLUR) != 0;
      if (!isSimple) {
        texture->setCapFlag(3);
      } else {
        texture->setCapFlag(4);
      }
      if (isSimple) {
        texture->clearCapFlag(3);
      } else {
        texture->mClearColor = sClearColor;
      }
      int format = 0x28;
      if (isAlpha) {
        format = 0x27;
      }
      texture->copyFromScreen(x, y, (mShadowFlags & FLAG_HALF_SIZE) != 0, (GXTexFmt)format);

      Screen blurScreen(screen);
      blurScreen.mNearZ = 0.0f;
      blurScreen.mFarZ = 1.0f;
      if (blurScreen.mCanvasMode != 1) {
        blurScreen.mFlags |= 1;
        blurScreen.mCanvasMode = 1;
      }
      blurScreen.SetProjectionGX();
      if (isSimple) {
        mBlurSimple->mAlpha = unk_11C;
        mBlurSimple->mRadius = unk_118;
        mBlurSimple->mSkipStage2 = !isAlpha;
        mBlurSimple->setBlend(!isAlpha);
        mBlurSimple->mTex1.mTexMapID = GX_TEXMAP0;
        mBlurSimple->drawTexture();
        if (unk_124 != 0) {
          texture->copyFromScreen(x, y, false, (GXTexFmt)0x28);
          mBlurSimple->mAlpha = unk_124;
          mBlurSimple->mRadius = unk_120;
          mBlurSimple->mSkipStage2 = 1;
          mBlurSimple->mBlendMode = 1;
          mBlurSimple->mTex1.mTexMapID = GX_TEXMAP1;
          mBlurSimple->drawTexture();
        }
      } else {
        mBlur->mTex1.mTexMapID = GX_TEXMAP0;
        mBlur->drawTexture();
      }
    }
    if (setClearColor) {
      mClearColor = lbl_80386F5C;
    }
    clearCapFlag(CAP_FLAG_10);
    copyFromScreen(x, y, false, (GXTexFmt)sCaptureFormats[isAlpha ? 0 : 1][mFormat == 1 ? 0 : 1]);
    mShadowFlags |= FLAG_CAPTURED;
  }
}

} // namespace EGG
