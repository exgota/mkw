// Names and layout informed by Pulsar (MIT License): 3D/Scn/Light.hpp,
// core/egg/3D/PostEffects/LightMgr.hpp, LightObject.hpp, LightTexture.hpp

#include <rk_types.h>
#include <rvl/gx/gx.h>
#include <egg/core/eggHeap.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/ut/utList.hpp>
extern "C" {
struct ResMgrStub {
  void* getFile(s32 idx, const char* name, u32* size);
};
extern ResMgrStub* spInstance__Q26System15ResourceManager;
void* getFile__Q26System15ResourceManagerFlPCcPUl(ResMgrStub*, s32, const char*, u32*);
}
namespace System {
struct ResourceManager {
  static inline ResMgrStub* getInstance() { return spInstance__Q26System15ResourceManager; }
};
}
inline void* ResMgrStub::getFile(s32 idx, const char* name, u32* size) {
  return getFile__Q26System15ResourceManagerFlPCcPUl(this, idx, name, size);
}
#include <rk_common.h>


class ScnMgr;
class Light;

namespace nw4r {
namespace g3d {

class LightSetting;

struct LightSetData {
  s8 idxLight[8];
  s8 idxAmbLight;
  u8 _09[3];
};
static_assert(sizeof(LightSetData) == 0xC);

class LightSet {
public:
  LightSet(LightSetting* setting, LightSetData* data)
      : mpSetting(setting), mpLightSetData(data) {}
  ~LightSet() {}

  bool SelectLightObj(u32 lightIdx, int lightObjIdx);
  bool SelectAmbLightObj(int lightObjIdx);

private:
  LightSetting* mpSetting;
  LightSetData* mpLightSetData;
};

class LightSetting {
public:
  u16 mNumLight;
  u16 mNumLightSet;
  void* mpLightObjArray;
  void* mpAmbLightObjArray;
  LightSetData* mpLightSetDataArray;

  u32 GetNumLightObj() const { return mNumLight; }

  LightSet GetLightSet(int idx) {
    if (idx < mNumLightSet && idx >= 0) {
      return LightSet(this, &mpLightSetDataArray[idx]);
    }
    return LightSet(this, nullptr);
  }
};

struct ScnRootLightAccess {
  u8 _00[0x2878];
  LightSetting mLightSetting;
};

} // namespace g3d
} // namespace nw4r

namespace EGG {
class LightObject;
class LightManager;
class ScnRenderer;
} // namespace EGG

extern "C" {
extern s32 lbl_1_data_2020;

void fn_1_9E8F4(EGG::Vector3f& dst, const EGG::Vector3f& v1, const EGG::Vector3f& v2, f32 t);
void fn_1_9E960(GXColor& dst, const GXColor& c1, const GXColor& c2, f32 t);
void fn_1_9EA60(GXColor& dst, const GXColor& c, f32 s);
void* Kart_getParamBinFromRace(const char* name);

EGG::LightManager* __ct__Q23EGG12LightManagerFUlUlUc(EGG::LightManager* self, u16 lightObjCount, u16 ambLightCount,
                               u8 screenCount);
void setMaxCounts__Q23EGG12LightManagerFUsUs(EGG::LightManager* self, u16 maxLightObj, u16 maxAmbLight);
void Calc__Q23EGG11LightObjectFv(EGG::LightObject* obj);
void CalcDirDist__Q23EGG11LightObjectFv(EGG::LightObject* obj);
void CalcAt__Q23EGG11LightObjectFv(EGG::LightObject* obj);
void ScnRenderer_setLightMgr(EGG::ScnRenderer* renderer, EGG::LightManager* lightMgr);
void ScnRootEx_getLightObjects(EGG::ScnRenderer* renderer, s32 lightSetId, EGG::LightObject** outObj,
                 u32* outAmbIdx);
}


struct EggColor : public GXColor {
  inline EggColor() {}
  inline EggColor(const GXColor& c) {
    *reinterpret_cast<u32*>(this) = *reinterpret_cast<const u32*>(&c);
  }
  inline EggColor(const EggColor& o) {
    r = o.r; g = o.g; b = o.b; a = o.a;
  }
  inline EggColor& operator=(const GXColor& c) {
    r = c.r; g = c.g; b = c.b; a = c.a;
    return *this;
  }
  inline EggColor& operator=(const EggColor& o) {
    r = o.r; g = o.g; b = o.b; a = o.a;
    return *this;
  }
};

namespace EGG {

struct AmbLightEntry {
  GXColor color;
  u32 _04;
};
static_assert(sizeof(AmbLightEntry) == 8);

class LightObject {
public:
  u32 _00;
  u16 mAmbLightIdx;
  u16 _06;
  EGG::Vector3f mDest;     // 0x08
  EGG::Vector3f mOrigin;   // 0x14
  EGG::Vector3f mPos;      // 0x20
  GXColor mColor;          // 0x2C
  f32 mWidth;              // 0x30
  u32 mCoordSystem;        // 0x34
  f32 mDistance;           // 0x38
  GXColor mAmbBLMAPColor;  // 0x3C
  u32 mLightType;          // 0x40
  f32 mSpotCutoff;         // 0x44
  f32 mRefDistance;        // 0x48
  f32 mRefBrightness;      // 0x4C
  u8 _50[0x18];            // 0x50
  u32 mSpotFn;             // 0x68
  u32 mDistAttnFn;         // 0x6C
  f32 mShininess;          // 0x70
  u16 _74;                 // 0x74
  u16 mFlags;              // 0x76

  inline void setPos(const EGG::Vector3f& pos) {
    mPos = pos;
    CalcAt__Q23EGG11LightObjectFv(this);
  }
  inline void setOrigin(const EGG::Vector3f& origin) {
    mOrigin = origin;
    CalcDirDist__Q23EGG11LightObjectFv(this);
  }
  inline void setDest(const EGG::Vector3f& dest) {
    mDest = dest;
    CalcDirDist__Q23EGG11LightObjectFv(this);
  }
  inline void setDistance(f32 dist) {
    mDistance = dist;
    CalcAt__Q23EGG11LightObjectFv(this);
  }
  inline void setColor(EggColor c) { mColor = c; }
  inline void reset() { Calc__Q23EGG11LightObjectFv(this); }
};

struct LightTexture {
  u8 _00[0x3C];
  u16 mGradientsEnabled;   // 0x3C
  u16 mGradientsEnabledHi; // 0x3E
  u8 _40[0x08];
  f32* mIntensityArr;      // 0x48
  u32* mGradientRefs;      // 0x4C
};

class LightTextureManager {
public:
  virtual void setBinary(const void* bin);

  u16 _04;
  u16 mTexCount;           // 0x06
  LightTexture** mTextures; // 0x08
};

class LightManager {
public:
  virtual void setBinary(const void* bin);

  u16 mLightObjCount;                    // 0x04
  u16 mAmbLightCount;                    // 0x06
  u16 mMaxLightObjCount;                 // 0x08
  u16 mMaxAmbLightCount;                 // 0x0A
  LightObject** mLightObjs;              // 0x0C
  AmbLightEntry* mAmbLights;             // 0x10
  u8 _14[0x0C];                          // 0x14
  LightTextureManager* mTextureManager;  // 0x20
  u8 _24[0x08];                          // 0x24

  inline LightObject* getLightObject(u16 idx) const { return mLightObjs[idx]; }
  inline AmbLightEntry& getAmbLight(u8 idx) const { return mAmbLights[idx]; }
};
static_assert(sizeof(LightManager) == 0x2C);

} // namespace EGG

class ScnMgr {
public:
  u8 _00[0x10];
  EGG::Heap* mHeap;                          // 0x10
  u8 _14[0x14];                              // 0x14
  nw4r::g3d::ScnRootLightAccess* mScnRoots[2]; // 0x28
  EGG::ScnRenderer* mRenderer;               // 0x30
};

struct LightNode {
  nw4r::ut::Node mLink; // 0x00
  bool mIsInUse;        // 0x08
#ifndef __MWERKS__
  u8 mPadding[3]; // other compilers would put derived members in tail padding
#endif

  inline LightNode() {
    mLink.succ = nullptr;
    mLink.pred = nullptr;
    mIsInUse = false;
  }
};
static_assert(sizeof(LightNode) == 0x0C);

class Light : public LightNode {
public:
  Light(EGG::ScnRenderer* scnRenderer, EGG::LightManager* lightMgr, s8 lightSetId);
  virtual ~Light() {}

  void resetFromCurSrc();
  void copyFrom(Light& other);
  void applyColors(const GXColor& lightColor, const GXColor& ambColor);
  void setColors(const GXColor& lightColor, const GXColor& ambColor);
  void initLightObject(u8 srcIdx) NEVER_INLINE;
  void initAmbient(u8 srcIdx);
  void initLightAndAmbient(u8 srcIdx);
  void updateImpl();
  void update();

  inline GXColor getColor() const { return mColor; }
  inline GXColor getAmbColor() const { return mAmbColor; }

  inline void setAmbColor(EggColor c) {
    mLightMgr->getAmbLight((u8)mAmbLightIdx).color = c;
  }
  inline void setColorsMixed(EggColor lc, GXColor ac) {
    mLightObj->mColor = lc;
    mLightMgr->getAmbLight((u8)mAmbLightIdx).color = ac;
  }
  inline void applyColorsU32(u32 lc, GXColor ac) {
    mLightObj->setOrigin(mOrigin);
    mLightObj->setDest(mDest);
    EggColor c;
    *reinterpret_cast<u32*>(&c) = lc;
    mLightObj->mColor = c;
    setAmbColor(ac);
  }
  inline void applyColorsVal(GXColor lc, GXColor ac) {
    mLightObj->setOrigin(mOrigin);
    mLightObj->setDest(mDest);
    mLightObj->setColor(lc);
    setAmbColor(ac);
  }

  inline void loadFromSrc(u32 idx) {
    EGG::LightObject* src = mLightMgr->mLightObjs[idx];
    mOrigin = src->mOrigin;
    mDest = src->mDest;
    mColor = src->mColor;
    mAmbColor2 = mLightMgr->getAmbLight(idx).color;
    mAmbColor = mAmbColor2;
    mScale = 1.0f;
    mUseScale = false;
    mRatio = 1.0f;
    mTargetSrcIdx = idx;
  }

  s8 mLightSetId;              // 0x10
  EGG::LightManager* mLightMgr; // 0x14
  EGG::LightObject* mLightObj;  // 0x18
  u32 mAmbLightIdx;            // 0x1C
  u8 mCurSrcIdx;               // 0x20
  u8 mTargetSrcIdx;            // 0x21
  f32 mStep;                   // 0x24
  f32 mRatio;                  // 0x28
  EGG::Vector3f mOrigin;       // 0x2C
  EGG::Vector3f mDest;         // 0x38
  GXColor mColor;              // 0x44
  GXColor mAmbColor2;          // 0x48
  EggColor mAmbColor;          // 0x4C
  f32 mScale;                  // 0x50
  bool mUseScale;              // 0x54
};
static_assert(sizeof(Light) == 0x58);

struct LightListBase {
  nw4r::ut::List mAcquiredList; // 0x00
  nw4r::ut::List mFreeList;     // 0x0C

  inline LightListBase() {
    nw4r::ut::List_Init(&mAcquiredList, 0);
    nw4r::ut::List_Init(&mFreeList, 0);
  }
};
static_assert(sizeof(LightListBase) == 0x18);

class LightMgrHolder : public LightListBase {
public:
  explicit LightMgrHolder(ScnMgr* parent);
  virtual ~LightMgrHolder() {}
  virtual void loadBLIGHT();
  virtual void resetLights();
  virtual void update();
  virtual void loadBLMAP();

  void initLightSets(ScnMgr* parent);
  void initExtraLightSets(ScnMgr* parent);
  void createFreeLights();
  u16 getLightObjCount() const;
  Light* acquireLight();
  void releaseLight(Light* light);

  ScnMgr* mScnMgr;             // 0x1C
  EGG::LightManager* mLightMgr; // 0x20
  u32 mFreeLightCount;         // 0x24
};
static_assert(sizeof(LightMgrHolder) == 0x28);

class LightMgrHolderRace : public LightMgrHolder {
public:
  explicit LightMgrHolderRace(ScnMgr* parent);
  virtual ~LightMgrHolderRace() {}
  virtual void loadBLIGHT();
  virtual void loadBLMAP();
};

class LightMgrHolderMenu : public LightMgrHolder {
public:
  explicit LightMgrHolderMenu(ScnMgr* parent);
  virtual ~LightMgrHolderMenu() {}
  virtual void loadBLIGHT();
  virtual void loadBLMAP();
};

class LightMgrHolderMii : public LightMgrHolder {
public:
  explicit LightMgrHolderMii(ScnMgr* parent);
  virtual ~LightMgrHolderMii() {}
  virtual void loadBLIGHT();
  virtual void loadBLMAP();
};

extern "C" void Light_init(Light* self, u8 srcIdx, bool applyNow);

// 0x805603a8 | Light::Light
Light::Light(EGG::ScnRenderer* scnRenderer, EGG::LightManager* lightMgr, s8 lightSetId)
    : mLightSetId(lightSetId),
      mLightMgr(lightMgr),
      mCurSrcIdx(0),
      mTargetSrcIdx(0),
      mStep(0.1f),
      mScale(1.0f),
      mUseScale(false) {
  ScnRootEx_getLightObjects(scnRenderer, mLightSetId, &mLightObj, &mAmbLightIdx);
  initLightObject(0);
  initAmbient(0);
  mLightObj->mFlags |= 0x1;
  mLightObj->mFlags &= ~0x20;
  mLightObj->mFlags |= 0x40;
  mLightObj->reset();
  resetFromCurSrc();
}

// 0x8056058c | Light::resetFromCurSrc
void Light::resetFromCurSrc() {
  Light_init(this, mCurSrcIdx, false);
}

// 0x80560648 | Light::init (kept as extern "C" Light_init for KartObject callers)
extern "C" void Light_init(Light* self, u8 srcIdx, bool applyNow) {
  self->loadFromSrc(srcIdx);
  if (applyNow) {
    self->applyColorsVal(self->mColor, self->mAmbColor);
  }
}

// 0x805607fc | Light::copyFrom
void Light::copyFrom(Light& other) {
  mCurSrcIdx = other.mCurSrcIdx;
  mTargetSrcIdx = other.mTargetSrcIdx;
  mStep = other.mStep;
  mRatio = other.mRatio;
  mOrigin = other.mOrigin;
  mDest = other.mDest;
  mColor = other.mColor;
  mAmbColor2 = other.mAmbColor2;
  mAmbColor = mAmbColor2;
  mScale = other.mScale;
  mUseScale = other.mUseScale;
  applyColorsVal(mColor, mAmbColor);
}

// 0x805609a4 | Light::applyColors
void Light::applyColors(const GXColor& lightColor, const GXColor& ambColor) {
  mLightObj->setOrigin(mOrigin);
  mLightObj->setDest(mDest);
  setColors(GXColor(lightColor), GXColor(ambColor));
}

// 0x80560aa0 | Light::setColors
void Light::setColors(const GXColor& lightColor, const GXColor& ambColor) {
  mLightObj->mColor = lightColor;
  mLightMgr->getAmbLight((u8)mAmbLightIdx).color = ambColor;
}

// 0x80560afc | Light::initLightObject
void Light::initLightObject(u8 srcIdx) {
  EGG::LightObject* src = mLightMgr->mLightObjs[srcIdx];
  mLightObj->setPos(src->mPos);
  mLightObj->setOrigin(src->mOrigin);
  mLightObj->setDest(src->mDest);
  mLightObj->setDistance(src->mDistance);
  mLightObj->mCoordSystem = src->mCoordSystem;
  mLightObj->mWidth = src->mWidth;
  mLightObj->mColor = src->mColor;
  mLightObj->mLightType = src->mLightType;
  mLightObj->mSpotCutoff = src->mSpotCutoff;
  mLightObj->mDistAttnFn = src->mDistAttnFn;
  mLightObj->mSpotFn = src->mSpotFn;
  mLightObj->mRefDistance = src->mRefDistance;
  mLightObj->mRefBrightness = src->mRefBrightness;
}

// 0x80560c34 | Light::initAmbient
void Light::initAmbient(u8 srcIdx) {
  mAmbColor = mLightMgr->mAmbLights[srcIdx].color;
  mLightMgr->mAmbLights[(u8)mAmbLightIdx].color = mAmbColor;
}

// 0x80560c90 | Light::initLightAndAmbient
void Light::initLightAndAmbient(u8 srcIdx) {
  initLightObject(srcIdx);
  initAmbient(srcIdx);
}

// 0x80560d20 | Light::updateImpl
void Light::updateImpl() {
  if (mRatio < 1.0f) {
    mRatio += mStep;
    if (1.0f < mRatio) {
      mRatio = 1.0f;
    }
    EGG::LightObject* target = mLightMgr->mLightObjs[mTargetSrcIdx];
    fn_1_9E8F4(mOrigin, mOrigin, target->mOrigin, mRatio);
    fn_1_9E8F4(mDest, mDest, target->mDest, mRatio);
    fn_1_9E960(mColor, mColor, target->mColor, mRatio);
    fn_1_9E960(mAmbColor2, mAmbColor2, mLightMgr->mAmbLights[mTargetSrcIdx].color, mRatio);

    GXColor lightColor = mColor;
    mAmbColor = mAmbColor2;
    if (mUseScale) {
      fn_1_9EA60(lightColor, mColor, mScale);
      fn_1_9EA60(mAmbColor, mAmbColor2, mScale);
    }
    applyColorsU32(*reinterpret_cast<u32*>(&lightColor), mAmbColor);
  } else if (mUseScale) {
    GXColor lightColor = mColor;
    mAmbColor = mAmbColor2;
    fn_1_9EA60(lightColor, mColor, mScale);
    fn_1_9EA60(mAmbColor, mAmbColor2, mScale);
    setColorsMixed(lightColor, mAmbColor);
  }
}

// 0x80561000 | Light::update
void Light::update() {
  if (mTargetSrcIdx != mCurSrcIdx) {
    mCurSrcIdx = mTargetSrcIdx;
    mRatio = 0.0f;
  }
  updateImpl();
}

// 0x80561024 | LightMgrHolder::LightMgrHolder
LightMgrHolder::LightMgrHolder(ScnMgr* parent) : mScnMgr(parent) {
  nw4r::g3d::ScnRootLightAccess* root = parent->mScnRoots[0];
  EGG::LightManager* mgr =
      static_cast<EGG::LightManager*>(operator new(sizeof(EGG::LightManager), parent->mHeap, 4));
  if (mgr != nullptr) {
    u16 numLight = root->mLightSetting.mNumLight;
    mgr = __ct__Q23EGG12LightManagerFUlUlUc(mgr, numLight, numLight, (u8)lbl_1_data_2020);
  }
  mLightMgr = mgr;
  ScnRenderer_setLightMgr(parent->mRenderer, mLightMgr);
  setMaxCounts__Q23EGG12LightManagerFUsUs(mLightMgr, 16, 16);
  initLightSets(parent);
}

// 0x805610e8 | LightMgrHolder::initLightSets
void LightMgrHolder::initLightSets(ScnMgr* parent) {
  for (s32 s = 0; s < 2; s++) {
    nw4r::g3d::LightSetting& setting = parent->mScnRoots[s]->mLightSetting;
    for (s32 i = 0; i < 8; i++) {
      nw4r::g3d::LightSet ls = setting.GetLightSet(i);
      if (i < 8) {
        ls.SelectAmbLightObj(0);
        ls.SelectLightObj(0, i);
        for (s8 j = 1; j < 7; j++) {
          ls.SelectLightObj(j, -1);
        }
      }
    }
  }
  for (u32 i = 0; i < 16; i++) {
    EGG::LightObject* obj = mLightMgr->mLightObjs[(u16)i];
    if ((u16)i < 8) {
      obj->mFlags |= 0x40;
    } else {
      obj->mFlags |= 0x20;
    }
    obj->reset();
  }
}

// 0x8056120c | LightMgrHolder::initExtraLightSets
void LightMgrHolder::initExtraLightSets(ScnMgr* parent) {
  for (s32 s = 0; s < 2; s++) {
    nw4r::g3d::LightSetting& setting = parent->mScnRoots[s]->mLightSetting;
    s32 i = 8;
    for (u32 idx = 16; idx < setting.GetNumLightObj(); i++, idx++) {
      nw4r::g3d::LightSet ls = setting.GetLightSet(i);
      ls.SelectAmbLightObj(idx);
      ls.SelectLightObj(0, idx);
      for (u32 j = 1; j < 8; j++) {
        ls.SelectLightObj(j, -1);
      }
    }
  }
}

// 0x805612e8 | LightMgrHolder::loadBLIGHT
void LightMgrHolder::loadBLIGHT() {}

// 0x805612ec | LightMgrHolder::createFreeLights
void LightMgrHolder::createFreeLights() {
  for (s8 i = 0; i < mLightMgr->mLightObjCount - 16; i++) {
    Light* light = new (mScnMgr->mHeap, 4) Light(mScnMgr->mRenderer, mLightMgr, (s8)(mFreeLightCount++ + 8));
    nw4r::ut::List_Append(&mFreeList, light);
  }
}

// 0x8056138c | LightMgrHolder::getLightObjCount
u16 LightMgrHolder::getLightObjCount() const {
  return mLightMgr->mLightObjCount;
}

// 0x80561398 | LightMgrHolder::acquireLight
Light* LightMgrHolder::acquireLight() {
  Light* light = static_cast<Light*>(nw4r::ut::List_GetNext(&mFreeList, nullptr));
  if (light != nullptr) {
    nw4r::ut::List_Remove(&mFreeList, light);
    nw4r::ut::List_Append(&mAcquiredList, light);
    light->mIsInUse = true;
  }
  return light;
}

// 0x80561404 | LightMgrHolder::releaseLight
void LightMgrHolder::releaseLight(Light* light) {
  nw4r::ut::List_Remove(&mAcquiredList, light);
  nw4r::ut::List_Append(&mFreeList, light);
  light->mIsInUse = false;
}

// 0x80561450 | LightMgrHolder::resetLights
void LightMgrHolder::resetLights() {
  Light* light = nullptr;
  while ((light = static_cast<Light*>(nw4r::ut::List_GetNext(&mAcquiredList, light))) != nullptr) {
    light->resetFromCurSrc();
  }
}

// 0x8056156c | LightMgrHolder::update
static inline Light* getNextLight(const nw4r::ut::List* list, const Light* cur) {
  return static_cast<Light*>(nw4r::ut::List_GetNext(list, cur));
}

void LightMgrHolder::update() {
  Light* light = nullptr;
  while ((light = getNextLight(&mAcquiredList, light)) != nullptr) {
    light->update();
  }
}

// 0x805615f0 | LightMgrHolder::loadBLMAP
void LightMgrHolder::loadBLMAP() {
  EGG::LightTexture* tex;
  EGG::LightTextureManager* texMgr = mLightMgr->mTextureManager;
  for (u16 i = 0; i < texMgr->mTexCount; i++) {
    tex = texMgr->mTextures[i];
    if (tex != nullptr) {
      tex->mGradientsEnabledHi = 0;
      tex->mGradientsEnabled = 0x100;
      if (i == 0) {
        tex->mIntensityArr[0] = 1.0f;
        tex->mGradientRefs[8] = 6;
      } else if (i == 1) {
        tex->mIntensityArr[0] = 0.7f;
        tex->mGradientRefs[8] = 4;
      }
    }
  }
}

// 0x80561688 | LightMgrHolderRace::LightMgrHolderRace
LightMgrHolderRace::LightMgrHolderRace(ScnMgr* parent) : LightMgrHolder(parent) {
  for (u8 i = 0; i < mLightMgr->mLightObjCount; i++) {
    mLightMgr->mLightObjs[i]->mFlags |= 0x1;
    mLightMgr->mLightObjs[i]->mFlags &= ~0x20;
    mLightMgr->mLightObjs[i]->mFlags &= ~0x40;
  }

  GXColor ambColor = {150, 150, 150, 0};
  mLightMgr->mAmbLights[0].color = ambColor;

  {
    EGG::LightObject* obj = mLightMgr->mLightObjs[0];
    GXColor col = {180, 180, 180, 180};
    obj->mColor = col;
    EGG::Vector3f origin(0.0f, 100000.0f, 50146.5f);
    obj->setOrigin(origin);
    EGG::Vector3f dest(0.0f, 0.0f, 0.0f);
    obj->setDest(dest);
    obj->mLightType = 1;
    obj->mCoordSystem = 1;
    obj->reset();
  }

  {
    EGG::LightObject* obj = mLightMgr->mLightObjs[8];
    GXColor col = {180, 180, 180, 180};
    obj->mColor = col;
    EGG::Vector3f origin(0.0f, 100000.0f, 50146.5f);
    obj->setOrigin(origin);
    EGG::Vector3f dest(0.0f, 0.0f, 0.0f);
    obj->setDest(dest);
    obj->mLightType = 1;
    obj->mCoordSystem = 1;
    obj->reset();
  }

  initExtraLightSets(parent);
}

// 0x80561988 | LightMgrHolderRace::loadBLIGHT
void LightMgrHolderRace::loadBLIGHT() {
  void* file = System::ResourceManager::getInstance()->getFile(
      1, "posteffect/posteffect.blight", nullptr);
  if (file == nullptr) {
    file = System::ResourceManager::getInstance()->getFile(
        0, "lightset/default.blight", nullptr);
  }
  mLightMgr->setBinary(file);
  createFreeLights();
}

// 0x80561a88 | LightMgrHolderRace::loadBLMAP
void LightMgrHolderRace::loadBLMAP() {
  void* file = System::ResourceManager::getInstance()->getFile(
      1, "posteffect/posteffect.blmap", nullptr);
  if (file == nullptr) {
    file = System::ResourceManager::getInstance()->getFile(
        0, "lightset/default.blmap", nullptr);
  }
  mLightMgr->mTextureManager->setBinary(file);
}

// 0x80561b18 | LightMgrHolderMenu::LightMgrHolderMenu
LightMgrHolderMenu::LightMgrHolderMenu(ScnMgr* parent) : LightMgrHolder(parent) {}

// 0x80561be8 | LightMgrHolderMenu::loadBLIGHT
void LightMgrHolderMenu::loadBLIGHT() {
  void* file = Kart_getParamBinFromRace("default.blight");
  if (file != nullptr) {
    mLightMgr->setBinary(file);
  }
}

// 0x80561c40 | LightMgrHolderMenu::loadBLMAP
void LightMgrHolderMenu::loadBLMAP() {
  void* file = Kart_getParamBinFromRace("default.blmap");
  if (file != nullptr) {
    mLightMgr->mTextureManager->setBinary(file);
  }
}

// 0x80561c9c | LightMgrHolderMii::LightMgrHolderMii
LightMgrHolderMii::LightMgrHolderMii(ScnMgr* parent) : LightMgrHolder(parent) {}

// 0x80561d6c | LightMgrHolderMii::loadBLIGHT
void LightMgrHolderMii::loadBLIGHT() {
  void* file = System::ResourceManager::getInstance()->getFile(
      5, "mii_capture.blight", nullptr);
  if (file != nullptr) {
    mLightMgr->setBinary(file);
  }
}

// 0x80561dd4 | LightMgrHolderMii::loadBLMAP
void LightMgrHolderMii::loadBLMAP() {
  void* file = System::ResourceManager::getInstance()->getFile(
      5, "mii_capture.blmap", nullptr);
  if (file != nullptr) {
    mLightMgr->mTextureManager->setBinary(file);
  }
}
