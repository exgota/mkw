// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggLightManager.cpp

#pragma legacy_struct_alignment on
#define NW4R_MATH_BROADWAY
#include <egg/core/eggHeap.hpp>
#include <egg/gfx/eggLightManager.hpp>
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <nw4r/ut/utColor.hpp>

extern "C" {
extern const GXColor lbl_80388B40; // black
void DCFlushRange(void* pStart, u32 size);
}

namespace nw4r {
namespace g3d {

class ScnRoot {
public:
  LightSetting& GetLightSetting() { return mLightSetting; }

private:
  u8 unk_00[0x2878];
  LightSetting mLightSetting; // 0x2878
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

class G3DUtility {
public:
  static bool setUpLightSet(nw4r::g3d::LightSetting& rSetting,
                            nw4r::g3d::ResAnmScn scn, int lightSetRef);
};

class LightTextureManager {
public:
  LightTextureManager(const LightManager* pLightManager);
  void frameReset();

  u8 unk_00[0x1C];
};

static inline nw4r::ut::Color blendColor(const GXColor& a, const GXColor& b,
                                         f32 t) {
  GXColor mix;
  GXColor result;
  if (t < 0.0f) {
    result = a;
  } else if (t > 1.0f) {
    result = b;
  } else {
    f32 s = 1.0f - t;
    mix.r = a.r * s + b.r * t;
    mix.g = a.g * s + b.g * t;
    mix.b = a.b * s + b.b * t;
    mix.a = a.a * s + b.a * t;
    reinterpret_cast<nw4r::ut::Color&>(result) = nw4r::ut::Color(mix).ToU32ref();
  }
  return result;
}

LightManager::LightManager(u32 numLight, u32 numAmbient, u8 numView)
    : mNumLight(numLight), mNumAmbient(numAmbient), mSavedNumLight(numLight),
      mSavedNumAmbient(numAmbient), mpLights(NULL), mpAmbients(NULL),
      mNumView(numView), mFlags(0), mpTextureManager(NULL), mResAnmScn(NULL),
      mLightSetRef(-1) {
  mpTextureManager = new LightTextureManager(this);
  mpGXLights = new GXLightObj[mNumView * NUM_GX_LIGHT];
  mpLights = new LightObject*[mNumLight];
  mpAmbients = new AmbientObject[mNumAmbient];
  for (u16 i = 0; i < mNumLight; i++) {
    mpLights[i] = new LightObject();
    mpLights[i]->SetIndex(i);
  }
  Reset();
}

void LightManager::setMaxCounts(u16 numLight, u16 numAmbient) {
  mSavedNumLight = numLight;
  mSavedNumAmbient = numAmbient;
}

void LightManager::Reset() {
  for (u16 i = 0; i < mNumLight; i++) {
    LightObject* pLight = GetLightObject(i);
    pLight->Reset();
    if (i != 0) {
      pLight->Disable();
    }
  }
  for (u16 i = 0; i < mNumAmbient; i++) {
    GXColor color = {100, 100, 100, 255};
    mpAmbients[i].mColor = color;
    mpAmbients[i].mName = NULL;
  }
  mColor = lbl_80388B40;
  mCurrentView = 0;
  mFlags = 0;
}

void LightManager::Calc(nw4r::g3d::ScnRoot* pScnRoot) {
  if ((mFlags & FLAG_CALC) == 0) {
    for (u16 i = 0; i < mNumLight; i++) {
      LightObject* pLight = GetLightObject(i);
      if (pLight->IsCopySource()) {
        pLight->CopyPosAt(*mpLights[pLight->GetSourceIndex()]);
      }
      pLight->Calc();
    }
    mFlags |= FLAG_CALC;
    mpTextureManager->frameReset();
  }
  if (pScnRoot != NULL) {
    CopyToG3D_World(pScnRoot);
  }
}

void LightManager::CalcView(const nw4r::math::MTX34& rViewMtx, u8 view,
                            nw4r::g3d::ScnRoot* pScnRoot) {
  mCurrentView = view;
  mFlags |= FLAG_CALC_VIEW;
  GXLightObj* pGXLights = GetGXLightObj(view);
  for (u16 i = 0; i < mNumLight; i++) {
    GetLightObject(i)->CalcView(rViewMtx);
    if (i < NUM_GX_LIGHT) {
      GetLightObject(i)->InitGX(&pGXLights[i]);
    }
  }
  DCFlushRange(pGXLights, NUM_GX_LIGHT * sizeof(GXLightObj));
  if (pScnRoot != NULL) {
    nw4r::math::MTX34 invViewMtx;
    PSMTXInverse(rViewMtx, invViewMtx);
    CopyToG3D_View(pScnRoot, invViewMtx);
  }
}

void LightManager::DoneDraw() {
  if ((mFlags & FLAG_CALC_VIEW) != 0 && (mFlags & FLAG_CALC) != 0) {
    mFlags &= ~FLAG_ANM_SCN;
  }
  mFlags &= ~(FLAG_CALC | FLAG_CALC_VIEW);
}

void LightManager::CopyToG3D_World(nw4r::g3d::ScnRoot* pScnRoot) const {
  nw4r::g3d::LightSetting& rSetting = pScnRoot->GetLightSetting();
  if ((mFlags & FLAG_ANM_SCN) != 0) {
    G3DUtility::setUpLightSet(rSetting, mResAnmScn, mLightSetRef);
  }
  for (int i = 0; i < mNumAmbient; i++) {
    reinterpret_cast<nw4r::ut::Color*>(rSetting.GetAmbLightObjArray())[i] =
        reinterpret_cast<const u32&>(mpAmbients[i].mColor);
  }
  for (int i = 0; i < mNumLight; i++) {
    mpLights[i]->CopyToG3D_World(rSetting.GetLightObjArray()[i]);
  }
}

void LightManager::CopyToG3D_View(nw4r::g3d::ScnRoot* pScnRoot,
                                  const nw4r::math::MTX34& rViewMtx) const {
  nw4r::g3d::LightSetting& rSetting = pScnRoot->GetLightSetting();
  for (int i = 0; i < mNumLight; i++) {
    mpLights[i]->CopyToG3D_View(rSetting.GetLightObjArray()[i], rViewMtx);
  }
}

const char* LightManager::GetBinaryExtension() const { return "blight"; }

const char* LightManager::GetBinaryType() const { return "LGHT"; }

void LightManager::SetBinaryInner(const Bin& rBinary) {
  u16 numLight;
  u16 numAmbient;
  const BinData* pBinData = &rBinary.mData;
  switch (rBinary.mHeader.version) {
  case 0: {
    const BinData0* pData = reinterpret_cast<const BinData0*>(pBinData);
    numLight =
        (u32)pData->mNumLight >= (u32)mNumLight ? (u32)mNumLight : (u32)pData->mNumLight;
    const LightObject::Bin* pLights = pData->mLights;
    for (u16 i = 0; i < numLight; i++) {
      GetLightObject(i)->SetBinary(&pLights[i]);
    }
    mpAmbients[0].mColor = pData->mAmbient[0];
    mpAmbients[1].mColor = pData->mAmbient[1];
    mColor = lbl_80388B40;
    break;
  }
  case 1: {
    const BinData1* pData = reinterpret_cast<const BinData1*>(pBinData);
    numLight =
        (u32)pData->mNumLight >= (u32)mNumLight ? (u32)mNumLight : (u32)pData->mNumLight;
    numAmbient = mNumAmbient > 8 ? 8 : mNumAmbient;
    for (int i = 0; i < numAmbient; i++) {
      mpAmbients[i].mColor = pData->mAmbient[i];
    }
    mColor = pData->mColor;
    const LightObject::Bin* pLights = pData->mLights;
    for (u16 i = 0; i < numLight; i++) {
      GetLightObject(i)->SetBinary(&pLights[i]);
    }
    break;
  }
  case 2: {
    const BinData* pData = pBinData;
    numLight = (u32)pData->mNumLight >= (u32)mSavedNumLight ? (u32)mSavedNumLight : (u32)pData->mNumLight;
    numAmbient = (u32)pData->mNumAmbient >= (u32)mSavedNumAmbient ? (u32)mSavedNumAmbient : (u32)pData->mNumAmbient;
    const LightObject::Bin* pLights = pData->mLights;
    for (u16 i = 0; i < numLight; i++) {
      GetLightObject(i)->SetBinary(&pLights[i]);
    }
    mColor = pData->mColor;
    const BinAmbient* pAmbients =
        reinterpret_cast<const BinAmbient*>(&pLights[pData->mNumLight]);
    for (u16 i = 0; i < numAmbient; i++) {
      mpAmbients[i].mColor = pAmbients[i].mColor;
    }
    break;
  }
  }
}

void LightManager::GetBinaryInner(Bin* pBinary) const {
  u16 numLight = mSavedNumLight;
  u16 numAmbient = mSavedNumAmbient;
  pBinary->mData.mNumLight = numLight;
  pBinary->mData.mNumAmbient = numAmbient;
  LightObject::Bin* pLights = pBinary->mData.mLights;
  for (u16 i = 0; i < numLight; i++) {
    GetLightObject(i)->GetBinary(&pLights[i]);
  }
  BinAmbient* pAmbients = reinterpret_cast<BinAmbient*>(&pLights[numLight]);
  for (u16 i = 0; i < numAmbient; i++) {
    pAmbients[i].mColor = mpAmbients[i].mColor;
    pAmbients[i].unk_04[0] = pAmbients[i].unk_04[1] = pAmbients[i].unk_04[2] =
        pAmbients[i].unk_04[3] = 0;
  }
  pBinary->mData.mColor = mColor;
}

void LightManager::SetBinaryInner(const Bin& rBinary1, const Bin& rBinary2,
                                  f32 blend) {
  switch (rBinary1.mHeader.version) {
  case 2: {
    u16 numLight = (u32)rBinary1.mData.mNumLight >= (u32)mSavedNumLight ? (u32)mSavedNumLight : (u32)rBinary1.mData.mNumLight;
    u16 numAmbient = (u32)rBinary1.mData.mNumAmbient >= (u32)mSavedNumAmbient ? (u32)mSavedNumAmbient : (u32)rBinary1.mData.mNumAmbient;
    const LightObject::Bin* pLights1 = rBinary1.mData.mLights;
    const LightObject::Bin* pLights2 = rBinary2.mData.mLights;
    for (u16 i = 0; i < numLight; i++) {
      GetLightObject(i)->SetBinaryBlend(&pLights1[i], &pLights2[i], blend);
    }
    mColor =
        blendColor(rBinary1.mData.mColor, rBinary2.mData.mColor, blend).mChannels;
    const BinAmbient* pAmbients1 =
        reinterpret_cast<const BinAmbient*>(&pLights1[rBinary1.mData.mNumLight]);
    const BinAmbient* pAmbients2 =
        reinterpret_cast<const BinAmbient*>(&pLights2[rBinary2.mData.mNumLight]);
    for (u16 i = 0; i < numAmbient; i++) {
      mpAmbients[i].mColor =
          blendColor(pAmbients1[i].mColor, pAmbients2[i].mColor, blend)
              .mChannels;
    }
    break;
  }
  }
}

} // namespace EGG
