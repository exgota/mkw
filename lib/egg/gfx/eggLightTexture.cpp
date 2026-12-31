// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggLightTexture.cpp

#pragma legacy_struct_alignment on
#include <egg/gfx/eggLightTexture.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>
#include <string.h>

extern "C" {
extern GXColor lbl_80386F5C;       // clear color
extern const GXColor lbl_80388B40; // black
extern const GXColor lbl_80388B44; // white

void DrawGX_setBlendMode(int blend);
void StateGX_setProjection(const Mtx44 mtx, int type);
void StateGX_setViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void StateGX_setScissor(u32 x, u32 y, u32 width, u32 height);
void StateGX_setScissorBoxOffset(int x, int y);

void GXLoadTexMtxImm(const Mtx mtx, u32 id, int type);
void GXSetIndTexOrder(int stage, int texCoord, int texMap);
void GXSetTevIndirect(int stage, int indStage, int format, int bias, int mtx, int wrapS,
                      int wrapT, u8 addPrev, u8 utcLod, int alpha);
}

namespace EGG {

class LightTextureManager {
public:
  virtual void unk_08();

  u8 mFlags;                  // 0x04
  u16 mNumTexture;            // 0x06
  LightTexture** mppTextures; // 0x08
  LightManager* mpManager;    // 0x0C
  u32 mDrawFlags;             // 0x10
  u16 mNumLight;              // 0x14
  LightObject** mppLights;    // 0x18

  LightObject* getLight(u16 index) const { return mppLights[index]; }
};

CpuTexture* LightTexture::sGradients[NUM_GRADIENT];

u16 LightTexture::sDrawWidth;
u16 LightTexture::sDrawHeight;
u16 LightTexture::sDrawPosX;
u16 LightTexture::sDrawPosY;
u16 LightTexture::sTexWidth;
u16 LightTexture::sTexHeight;
u16 LightTexture::sDrawNumX;
u16 LightTexture::sDrawNumY;
CpuTexture* LightTexture::spNormalEnvironment;

u16 LightTexture::sTextureSize = 0x20;

static const int TEV_MAIN_COLOR[3] = {2, 4, 6};
static const int TEV_SUB_COLOR[3] = {12, 13, 14};
static const int TEV_MTX_ID[4] = {1, 2, 3, 0};

static void SetUpKonstClrTevStage(const GXColor& rColor) {
  GXSetNumTexGens(0);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetNumIndStages(0);
  GXSetNumTevStages(1);
  GXSetTevDirect(0);
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  GXSetTevSwapMode(0, 0, 0);
  GXSetTevOrder(0, 0xff, 0xff, 0xff);
  GXSetTevKColor(GX_TEV_REG_ID_0, rColor);
  GXSetTevKColorSel(GX_TEV_STAGE_ID_0, 12);
  GXSetTevKAlphaSel(GX_TEV_STAGE_ID_0, 0);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 15, 15, 14);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 7, 7, 6);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  DrawGX_setBlendMode(12);
}

static void SetUpTripleColorStageWithIndirect() {
  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetNumIndStages(1);
  GXSetIndTexOrder(0, 0, 0);
  GXSetIndTexCoordScale(GX_IND_TEX_STAGE_0, GX_IND_TEX_SCALE_0, GX_IND_TEX_SCALE_0);
  GXSetNumTevStages(3);
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  for (int i = 0; i < 3; i++) {
    GXTevStageID stage = (GXTevStageID)i;
    GXTevColorArg previous = stage == 0 ? (GXTevColorArg)15 : (GXTevColorArg)0;
    GXSetTevSwapMode(stage, 0, 0);
    GXSetTevOrder(stage, 0xff, i + 1, 0xff);
    GXSetTevKColorSel(stage, TEV_SUB_COLOR[i]);
    GXSetTevKAlphaSel(stage, 0);
    GXSetTevColorIn(stage, 14, TEV_MAIN_COLOR[i], 8, previous);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(stage, 7, 7, 7, 6);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevIndirect(stage, 0, 0, 7, TEV_MTX_ID[i], 6, 6, false, false, 0);
  }
  DrawGX_setBlendMode(2);
}

static void SetUpDoubleColorStage() {
  GXSetNumTexGens(2);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetTexCoordGen2(1, 1, 4, 0x1e, 0, 0x7d);
  GXSetNumIndStages(0);
  GXSetNumTevStages(2);
  GXSetTevSwapModeTable(GX_TEV_SWAP_SEL_0, 0, 1, 2, 3);
  for (int i = 0; i < 2; i++) {
    GXTevStageID stage = (GXTevStageID)i;
    GXTevColorArg previous = stage == 0 ? (GXTevColorArg)15 : (GXTevColorArg)0;
    GXSetTevOrder(stage, i, i, 0xff);
    GXSetTevKColorSel(stage, TEV_SUB_COLOR[i]);
    GXSetTevKAlphaSel(stage, 0);
    GXSetTevColorIn(stage, 14, TEV_MAIN_COLOR[i], 8, previous);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(stage, 7, 7, 7, 6);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevDirect(stage);
  }
  DrawGX_setBlendMode(2);
}

void LightTexture::initialize(u16 textureSize, Heap* pHeap) {
  static const int sGradientOp[NUM_GRADIENT] = {0, 0, 0, 1, 2, 3, 4, 0, 5, 5};

  if (pHeap == nullptr) {
    pHeap = Heap::getCurrentHeap();
  }
  sTextureSize = textureSize;
  for (int i = 0; i < NUM_GRADIENT; i++) {
    sGradients[i] = new (pHeap, 4) CpuTexture(64, 4, (GXTexFmt)1);
    CpuTexture* pTexture = sGradients[i];
    pTexture->configure();
    pTexture->setWrapS(1);
    pTexture->setWrapT(1);
    u16 start = 32;
    u16 end = 64;
    switch (i) {
    case 1:
      start = 0;
      break;
    case 2:
      start = 16;
      break;
    case 7:
      start = 4;
      end = 36;
      break;
    case 8:
      start = 10;
      end = 42;
      break;
    case 9:
      start = 13;
      end = 45;
      break;
    }
    pTexture->allocate(pHeap);
    pTexture->fillGradient(sGradientOp[i], 's', start + 1, end - 1, lbl_80388B40,
                           lbl_80388B44, true, true);
  }

  spNormalEnvironment = new (pHeap, 4) CpuTexture(sTextureSize, sTextureSize, (GXTexFmt)6);
  spNormalEnvironment->configure();
  spNormalEnvironment->allocate(pHeap);
  spNormalEnvironment->fillNormalMapSphere();
  spNormalEnvironment->setWrapS(1);
  spNormalEnvironment->setWrapT(1);
}

LightTexture::LightTexture(u16 index, const char* pName, const LightTextureManager* pManager)
    : CapTexture(sTextureSize, sTextureSize, (GXTexFmt)6), mNumData(pManager->mNumLight),
      unk_30(0.0f, 0.0f, 0.0f), mLightFlagsLow(0), mLightFlagsHigh(0), mType(LIGHT_TYPE_0),
      mpIntensity(nullptr), mpGradient(nullptr), mpManager(pManager) {
  u32 length = strlen(pName);
  if (length >= sizeof(mName) - 1) {
    length = sizeof(mName) - 2;
  }
  for (int i = 0; i < length; i++) {
    mName[i] = pName[i];
  }
  mName[length] = '\0';
  mIndex = index;

  if (getWidth() == 0x100) {
    mScaleExp = 1;
  } else if (getWidth() == 0x80) {
    mScaleExp = 0;
  } else if (getWidth() == 0x40) {
    mScaleExp = -1;
  } else if (getWidth() == 0x20) {
    mScaleExp = -2;
  } else if (getWidth() == 0x10) {
    mScaleExp = -3;
  } else if (getWidth() == 0x8) {
    mScaleExp = -4;
  } else if (getWidth() == 0x4) {
    mScaleExp = -5;
  }

  mDrawState = 0;
  mpIntensity = new f32[mNumData];
  mpGradient = new int[mNumData];
  for (int i = 0; i < mNumData; i++) {
    mpGradient[i] = 0;
    mpIntensity[i] = 1.0f;
  }
}

LightTexture::~LightTexture() {
  if (mpIntensity != nullptr) {
    delete[] mpIntensity;
  }
  if (mpGradient != nullptr) {
    delete[] mpGradient;
  }
}

void LightTexture::configure() {
  CapTexture::configure();
  allocWithHeaderDebug(nullptr);
  setWrapS(0);
  setWrapT(0);
  clearCapFlag(CAP_FLAG_10);
}

void LightTexture::initDrawSetting(u16 x, u16 y, u16 width, u16 height) {
  static const s16 sQuad[4][3] __attribute__((aligned(32))) = {{0, 0, 0}, {0, 1, 0}, {1, 1, 0}, {1, 0, 0}};

  Mtx44 mtx;
  C_MTXOrtho(mtx, height, 0.0f, 0.0f, width, 0.0f, 1.0f);
  StateGX_setProjection(mtx, 1);
  StateGX_setViewport(x, y, width, height, 0.0f, 1.0f);
  StateGX_setScissor(x, y, width, height);
  StateGX_setScissorBoxOffset(0, 0);
  GXClearVtxDesc();
  GXSetVtxDesc((GXAttr)9, 2);
  GXSetVtxDesc((GXAttr)13, 1);
  GXSetArray((GXAttr)9, sQuad, sizeof(sQuad[0]));
  GXSetVtxAttrFmt(0, (GXAttr)9, 1, 3, 0);
  GXSetVtxAttrFmt(0, (GXAttr)13, 1, 4, 0);

  sTexWidth = sTextureSize;
  sTexHeight = sTextureSize;
  sDrawWidth = width;
  sDrawHeight = height;
  sDrawPosX = x;
  sDrawPosY = y;
  sDrawNumX = width / sTextureSize;
  sDrawNumY = height / sTextureSize;

  GXSetNumChans(1);
  GXSetCullMode(2);
  GXSetChanCtrl(4, 0, 1, 1, 0, 1, 2);
  GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
  GXSetAlphaCompare(7, 0, 1, 7, 0);
  GXSetZMode(0, 3, 0);
  DrawGX_setBlendMode(12);
}

void LightTexture::getRequiredPosAndSize(u16* pX, u16* pY, u16* pWidth, u16* pHeight,
                                         u16 count) {
  *pX = sDrawPosX;
  *pY = sDrawPosY;
  u16 numY = count / (sDrawNumX + 1);
  u16 numX = count - numY * sDrawNumX;
  *pWidth = numX * sTexWidth;
  *pHeight = (numY + 1) * sTexHeight;
}

void LightTexture::draw() {
  setupTevInfo(mpManager->mpManager->GetColor());
  for (int i = 0; i < mpManager->mNumLight; i++) {
    const LightObject* pLight = mpManager->getLight(i);
    if (pLight == nullptr) {
      break;
    }
    setupNextTevStage(*pLight);
  }
  setupTevFinish();
}

static inline void drawQuad(f32 x, f32 y) {
  GXBegin(0x80, 0, 4);
  f32 size = 0.99f;
  WGPIPE.c = 0;
  WGPIPE.f = x;
  WGPIPE.f = y;
  WGPIPE.c = 1;
  WGPIPE.f = x;
  WGPIPE.f = y - size;
  WGPIPE.c = 2;
  WGPIPE.f = size + x;
  WGPIPE.f = y - size;
  WGPIPE.c = 3;
  WGPIPE.f = size + x;
  WGPIPE.f = y;
}

static inline void loadTexture(const CpuTexture* pTexture, int texMap) {
  GXTexObj texObj;
  pTexture->getTexObj(&texObj);
  GXLoadTexObj(&texObj, texMap);
}

static inline void setTevColor(int reg, GXColor color, int konst, GXColor konstColor) {
  GXSetTevColor((GXTevRegID)reg, color);
  GXSetTevKColor((GXTevRegID)konst, konstColor);
}

#pragma legacy_struct_alignment off
void LightTexture::setupTevInfo(const GXColor& rAmbient) {
  mNumDrawn = 0;
  mDrawState = 1;
  mDrawY = mIndex / sDrawNumX;
  mDrawX = sTexWidth * (mIndex - mDrawY * sDrawNumX);
  mDrawY = mDrawY * sTexHeight;

  nw4r::math::MTX34 mtx;
  PSMTXIdentity(mtx.mtx);
  GXLoadTexMtxImm(mtx.mtx, 0x1e, 1);
  PSMTXScale(mtx.mtx, sTexWidth, sTexHeight, 1.0f);
  mtx.mtx[0][3] = mDrawX;
  mtx.mtx[1][3] = sDrawHeight - (mDrawY + sTexHeight);
  GXSetCurrentMtx(0);
  GXLoadPosMtxImm(mtx.mtx, 0);
  SetUpKonstClrTevStage(rAmbient);
  f32 origin = 0.0f;
  drawQuad(origin, origin);

  switch (mType) {
  case LIGHT_TYPE_0:
  case LIGHT_TYPE_2:
    loadTexture(spNormalEnvironment, 0);
    SetUpTripleColorStageWithIndirect();
    break;
  case LIGHT_TYPE_1:
    SetUpDoubleColorStage();
    break;
  }

  switch (mType) {
  case LIGHT_TYPE_2:
  case LIGHT_TYPE_0:
    mNumStage = 3;
    mFirstTexMap = 1;
    break;
  case LIGHT_TYPE_1:
    mNumStage = 2;
    mFirstTexMap = 0;
    break;
  }
}

void LightTexture::setupNextTevStage(const LightObject& rLight) {
  if (!rLight.IsEnabled() || !rLight.IsFlag20() ||
      !isLightUsed(rLight.GetIndex()) ||
      (mNumDrawn >= 2 && (u8)mType == LIGHT_TYPE_1)) {
    return;
  }

  nw4r::math::VEC3 dir;
  GXColor color;
  rLight.CalcFinalDirColor(*this, &dir, &color);
  int stage = mNumDrawn % mNumStage;
  if (mNumDrawn == mNumStage) {
    GXSetBlendMode(1, 1, 1, 0);
  }

  int index = rLight.GetIndex();
  index = mpGradient[index];
  loadTexture(sGradients[index], mFirstTexMap + stage);

  GXColor black;
  black.r = rLight.GetBlack().r * rLight.GetIntensity();
  black.g = rLight.GetBlack().g * rLight.GetIntensity();
  black.b = rLight.GetBlack().b * rLight.GetIntensity();
  black.a = rLight.GetBlack().a;
  setTevColor(stage + 1, color, stage, black);

  if (mType == LIGHT_TYPE_0 || mType == LIGHT_TYPE_2) {
    f32 mtx[2][3];
    mtx[0][0] = 0.484375f * -dir.x;
    mtx[0][1] = 0.484375f * -dir.y;
    mtx[0][2] = 0.484375f * -dir.z;
    mtx[1][0] = 0.0f;
    mtx[1][1] = 0.0f;
    mtx[1][2] = 0.0f;
    GXSetIndTexMtx((GXIndTexMtxID)TEV_MTX_ID[stage], mtx[0], -1);
  }

  if (stage == mNumStage - 1) {
    f32 x = getOrigin();
    f32 y = getOrigin();
    drawQuad(x, y);
  }
  mNumDrawn++;
}

void LightTexture::setupTevFinish() {
  int stage = mNumDrawn % mNumStage;
  if (stage > 0) {
    GXColor black;
    black.r = black.g = black.b = 0;
    black.a = 0xff;
    for (; stage < mNumStage; stage++) {
      setTevColor(stage + 1, black, stage, black);
    }
    f32 x = getOrigin();
    f32 y = getOrigin();
    drawQuad(x, y);
  }
  mDrawState = 2;
}

#pragma legacy_struct_alignment on
void LightTexture::copyFromEFB(bool isClear) {
  if (mDrawState == 2) {
    if (isClear) {
      setCapFlag(3);
      mClearColor = lbl_80386F5C;
    } else {
      clearCapFlag(3);
    }
    u16 x = sDrawPosX + mDrawX;
    u16 y = sDrawPosY + mDrawY;
    copyFromScreen(x, y, false, (GXTexFmt)-1);
    mDrawState = 0;
  }
}

const char* LightTexture::GetBinaryExtension() const { return "bltex"; }

const char* LightTexture::GetBinaryType() const { return "LTEX"; }

void LightTexture::SetBinaryInner(const Bin& rBinary) {
  switch (rBinary.mHeader.version) {
  case 0: {
    const BinData& rData = rBinary.mData;
    mType = rData.mType;
    u32 flags = rData.mLightFlags;
    mLightFlagsHigh = flags & 0xffff0000;
    mLightFlagsLow = flags & 0xffff;
    u16 max = mNumData;
    u16 num = rData.mNumData;
    int count = num > max ? max : num;
    const SubData* pSub = rData.mSubData;
    for (int i = 0; i < count; i++) {
      mpIntensity[(u16)i] = pSub[i].mIntensity;
      mpGradient[(u16)i] = pSub[i].mGradientUsed;
    }
    break;
  }
  }
}

void LightTexture::GetBinaryInner(Bin* pBinary) const {
  pBinary->mData.mType = mType;
  pBinary->mData.mNumData = mNumData;
  strncpy(pBinary->mData.mName, mName, sizeof(mName));
  pBinary->mData.mLightFlags = mLightFlagsLow | (mLightFlagsHigh << 16);
  SubData* pSub = pBinary->mData.mSubData;
  for (int i = 0; i < mNumData; i++) {
    pSub[i].mIntensity = mpIntensity[(u16)i];
    pSub[i].mGradientUsed = mpGradient[(u16)i];
  }
}

} // namespace EGG
