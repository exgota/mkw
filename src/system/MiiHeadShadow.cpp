#include <egg/math/eggMatrix.hpp>
#include <host_system/RKSystem.hpp>
#include <kart/KartObjectManager.hpp>
#include <nw4r/g3d/g3d_scnobj.hpp>
#include <rk_types.h>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>
#include <system/ResourceManager.hpp>

struct RFLCharModel;

#pragma legacy_struct_alignment on
struct PodColor {
  u8 r, g, b, a;
};
#pragma legacy_struct_alignment off

struct ByteColor {
  u8 r, g, b, a;

  inline ByteColor() {}
  inline ByteColor(u8 r_, u8 g_, u8 b_, u8 a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
  }
  inline ByteColor(const ByteColor& o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
  }
  inline ByteColor& operator=(const ByteColor& o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
    return *this;
  }
};

struct ColorTemp {
  u8 r, g, b, a;

  inline ColorTemp() {}
  inline ColorTemp(const ByteColor& o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
  }
};

struct WordColor {
  union {
    u32 rgba;
    GXColor c;
  };
  inline WordColor(u32 v) : rgba(v) {}
};

struct RFLDrawSetting {
  u8 lightEnable;     // 0x00
  u32 lightMask;      // 0x04
  u32 diffuse;        // 0x08
  u32 attn;           // 0x0C
  ByteColor ambColor; // 0x10
  u8 compLoc;         // 0x14
};

struct RFLDrawCoreSetting {
  u8 txcGenNum;      // 0x00
  u32 txcID;         // 0x04
  u32 texMapID;      // 0x08
  u8 tevStageNum;    // 0x0C
  u32 tevSwapTable;  // 0x10
  u32 tevKColorID;   // 0x14
  u32 tevOutRegID;   // 0x18
  u32 posNrmMtxID;   // 0x1C
  u8 reverseCulling; // 0x20
};

struct BmsHeader {
  ByteColor matColor; // 0x00
};

struct BmmHeader {
  ByteColor matColor; // 0x00
  f32 orthoSize;      // 0x04
  f32 transX;         // 0x08
  f32 transY;         // 0x0C
  f32 transZ;         // 0x10
};

namespace nw4r {
namespace g3d {
class ScnRfl : public ScnLeaf {
public:
  u8 _e8[0x10c - 0xe8];
  void* mpUserData; // 0x10c
};
} // namespace g3d
} // namespace nw4r

struct LightTexBase {
  u8 _00[0x10];
};

struct LightTexObj : LightTexBase {
  virtual void vf08();
  virtual void vf0c();
  virtual void getTexObj(GXTexObj* out) const; // vtable +0x10
};

struct LightTextureMgrStub {
  u8 _00[0x08];
  LightTexObj** mTextures; // 0x08
};

struct LightMgrStub {
  u8 _00[0x10];
  ByteColor* mAmbColor;                 // 0x10
  u8 _14[0x0c];
  LightTextureMgrStub* mTextureManager; // 0x20
};

struct PostEffectStub {
  u32 _00;
  u32 mEnableDstAlpha; // 0x04
};

struct ScnRendererStub {
  u8 _00[0x04];
  LightMgrStub* mLightManager; // 0x04
  u8 _08[0xc4 - 0x08];
  PostEffectStub* mPostEffect; // 0xc4
};

class ScnMgr {
public:
  static ScnMgr* sInstance[2];
  u8 _00[0x30];
  ScnRendererStub* mRenderer; // 0x30
};

namespace System {
struct GameScene {
  static u32 sStateFlags;
};
} // namespace System

#define GXSetChanMatColorByte(chan, color) \
  ((void (*)(int, ByteColor))GXSetChanMatColor)((chan), (color))
#define GXSetChanMatColorPod(chan, color) \
  ((void (*)(int, PodColor))GXSetChanMatColor)((chan), (color))
#define GXSetChanAmbColorByte(chan, color) \
  ((void (*)(int, ByteColor))GXSetChanAmbColor)((chan), (color))
#define GXSetChanAmbColorPod(chan, color) \
  ((void (*)(int, PodColor))GXSetChanAmbColor)((chan), (color))
#define GXSetTevColorWord(reg, color) \
  ((void (*)(GXTevRegID, WordColor))GXSetTevColor)((reg), (color))

extern "C" {
extern s32 lbl_1_data_2024;
const char* GetPath(const char* format, ...);
PodColor KartObjectProxy_getStarColor(const Kart::KartObjectProxy* self);
s32 LightMap_findTextureByname(LightTextureMgrStub* mgr, const char* name);
void GXUtility_getTexObj(GXTexObj* out, const void* bti);

void GXLoadTexMtxImm(const Mtx mtx, u32 id, u32 type);
void RFLLoadDrawSetting(const RFLDrawSetting* setting);
void RFLLoadMaterialSetting(const RFLDrawCoreSetting* setting);
void RFLLoadVertexSetting(const RFLDrawCoreSetting* setting);
void RFLDrawOpaCore(const RFLCharModel* model, const RFLDrawCoreSetting* setting);
void RFLDrawXluCore(const RFLCharModel* model, const RFLDrawCoreSetting* setting);

void fn_1_9F8E4();
void fn_1_9F960();
void fn_1_9FA6C();
void fn_1_9FAD4(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                u32 specMask, ByteColor ambColor, bool opa);
void fn_1_9FD00(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                u32 specMask, ByteColor ambColor, bool opa);
void fn_1_9FEE8(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                u32 specMask, ByteColor ambColor, bool opa);
void fn_1_A00E0(bool opa);
void fn_1_A0178(nw4r::g3d::ScnRfl* scnRfl, bool opa, RFLDrawCoreSetting* setting, u32 diffMask,
                u32 specMask, ByteColor ambColor);
void fn_1_A0774(bool opa, RFLDrawCoreSetting* setting, const BmsHeader* bms, const void* btiEnv);
void fn_1_A0A8C(bool opa, RFLDrawCoreSetting* setting, const BmmHeader* bmm, const void* btiMat,
                const void* btiEnv);
}

static inline LightTexObj* getLightTex(LightTextureMgrStub* mgr, const char* name) {
  s32 idx = LightMap_findTextureByname(mgr, name);
  return idx != -1 ? mgr->mTextures[idx] : nullptr;
}

static inline void assignAmbColor(ByteColor& dst, const ColorTemp& src) {
  dst = *reinterpret_cast<const ByteColor*>(&src);
}

class MiiShaderBase {
public:
  MiiShaderBase();
  virtual ~MiiShaderBase();
  virtual void vf0c() = 0;
};

MiiShaderBase::MiiShaderBase() {
  0.0f;
}

MiiShaderBase::~MiiShaderBase() {}

extern "C" {
EGG::Matrix34f lbl_1_bss_4418;
void* lbl_1_bss_4448[2];
void* lbl_1_bss_4450[2][2];
}

static const char* sLightMap0 = "lm_0";
static const char* sLightMap1 = "lm_1";
static PodColor sMatColor = {255, 255, 255, 255};
static u16 sFlags = 0x0010;

struct Ext2 {
  const char* s[2];
};

struct Bti22 {
  const char* s[2][2];
};

static const Ext2 kExt = {{"bms", "bmm"}};
static const Bti22 kBti = {{{"NULL", "btiEnv"}, {"btiMat", "btiEnv"}}};

static inline GXColor makeKCol(u8 a) {
  union {
    u32 u;
    GXColor c;
  } k;
  k.u = 0;
  k.c.a = a;
  return k.c;
}

extern "C" void fn_1_9F8E4() {
  lbl_1_bss_4448[0] = nullptr;
  lbl_1_bss_4448[1] = nullptr;
  fn_1_9FA6C();
}

extern "C" void fn_1_9F960() {
  for (u8 i = 0; i < 2; i++) {
    const char* ext[2];
    u32 extAddr = 0;
    extAddr += reinterpret_cast<u32>(&kExt);
    const char* const volatile* pe = reinterpret_cast<const char* const volatile*>(extAddr);
    ext[0] = pe[0];
    ext[1] = pe[1];
    lbl_1_bss_4448[i] =
        const_cast<System::ResourceManager*>(System::ResourceManager::spInstance.vol)
            ->getFile(1, GetPath("course.%s", ext[i]), nullptr);
    for (u8 j = 0; j < 2; j++) {
      const char* bti[2][2];
      u32 btiAddr = 0;
      btiAddr += reinterpret_cast<u32>(&kBti);
      const char* const volatile* pb = reinterpret_cast<const char* const volatile*>(btiAddr);
      bti[0][0] = pb[0];
      bti[0][1] = pb[1];
      bti[1][0] = pb[2];
      bti[1][1] = pb[3];
      lbl_1_bss_4450[i][j] =
          const_cast<System::ResourceManager*>(System::ResourceManager::spInstance.vol)
              ->getFile(1, GetPath("course.%s", bti[i][j]), nullptr);
    }
  }
}

extern "C" void fn_1_9FA6C() {
  Mtx transMtx;
  Mtx scaleMtx;
  PSMTXScale(scaleMtx, 0.5f, -0.5f, 0.0f);
  PSMTXTrans(transMtx, 0.5f, 0.5f, 1.0f);
  PSMTXConcat(transMtx, scaleMtx, lbl_1_bss_4418.mtx);
}

static inline void checkDstAlpha() {
  if (lbl_1_data_2024 != 1 && ScnMgr::sInstance[0]->mRenderer->mPostEffect->mEnableDstAlpha != 0) {
    GXSetDstAlpha(TRUE, 0);
  }
}

extern "C" void fn_1_9FAD4(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                           u32 specMask, ByteColor ambColor, bool opa) {
  RFLDrawCoreSetting setting;
  nw4r::math::MTX34 viewMtx;
  scnRfl->GetMtx(nw4r::g3d::ScnObj::MTX_VIEW, &viewMtx);
  checkDstAlpha();

  if (opa) {
    fn_1_A0178(scnRfl, true, &setting, diffMask, specMask, ambColor);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawOpaCore(charModel, &setting);
  } else {
    fn_1_A0178(scnRfl, false, &setting, diffMask, specMask, ambColor);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawXluCore(charModel, &setting);
  }
}

extern "C" void fn_1_9FD00(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                           u32 specMask, ByteColor ambColor, bool opa) {
  const BmsHeader* bms = static_cast<const BmsHeader*>(lbl_1_bss_4448[0]);
  const void* btiEnv = lbl_1_bss_4450[0][1];
  if (bms == nullptr) {
    return;
  }

  RFLDrawCoreSetting setting;
  nw4r::math::MTX34 viewMtx;
  scnRfl->GetMtx(nw4r::g3d::ScnObj::MTX_VIEW, &viewMtx);
  checkDstAlpha();

  if (opa) {
    fn_1_A0774(true, &setting, bms, btiEnv);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawOpaCore(charModel, &setting);
  } else {
    fn_1_A0774(false, &setting, bms, btiEnv);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawXluCore(charModel, &setting);
  }
}

extern "C" void fn_1_9FEE8(nw4r::g3d::ScnRfl* scnRfl, const RFLCharModel* charModel, u32 diffMask,
                           u32 specMask, ByteColor ambColor, bool opa) {
  const BmmHeader* bmm = static_cast<const BmmHeader*>(lbl_1_bss_4448[1]);
  const void* btiMat = lbl_1_bss_4450[1][0];
  const void* btiEnv = lbl_1_bss_4450[1][1];
  if (bmm == nullptr) {
    return;
  }

  RFLDrawCoreSetting setting;
  nw4r::math::MTX34 viewMtx;
  scnRfl->GetMtx(nw4r::g3d::ScnObj::MTX_VIEW, &viewMtx);
  checkDstAlpha();

  if (opa) {
    fn_1_A0A8C(true, &setting, bmm, btiMat, btiEnv);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawOpaCore(charModel, &setting);
  } else {
    fn_1_A0A8C(false, &setting, bmm, btiMat, btiEnv);
    nw4r::math::MTX34 texMtx = viewMtx;
    texMtx.mtx[2][3] = 0.0f;
    texMtx.mtx[1][3] = 0.0f;
    texMtx.mtx[0][3] = 0.0f;
    GXLoadTexMtxImm(texMtx.mtx, 0x1e, 0);
    RFLDrawXluCore(charModel, &setting);
  }
}

extern "C" void fn_1_A00E0(bool opa) {
  RFLDrawSetting setting;
  setting.lightEnable = 1;
  setting.lightMask = 1;
  setting.diffuse = 2;
  setting.attn = 2;
  setting.ambColor = *ScnMgr::sInstance[lbl_1_data_2024]->mRenderer->mLightManager->mAmbColor;
  if (opa) {
    setting.compLoc = 1;
  } else {
    setting.compLoc = 0;
  }
  RFLLoadDrawSetting(&setting);
}

#pragma legacy_struct_alignment on
extern "C" void fn_1_A0178(nw4r::g3d::ScnRfl* scnRfl, bool opa, RFLDrawCoreSetting* setting,
                           u32 diffMask, u32 specMask, ByteColor ambColor) {
  setting->txcGenNum = 2;
  setting->txcID = 0;
  setting->texMapID = 0;
  setting->tevStageNum = 4;
  setting->tevSwapTable = 0;
  setting->tevKColorID = 0;
  setting->tevOutRegID = 3;
  setting->posNrmMtxID = 0;
  setting->reverseCulling =
      ((System::GameScene::sStateFlags & 4) != 0 && lbl_1_data_2024 == 0) ? 1 : 0;

  RFLLoadMaterialSetting(setting);
  RFLLoadVertexSetting(setting);
  GXSetNumIndStages(0);
  GXSetNumChans(1);
  GXSetChanMatColorPod(4, sMatColor);
  GXSetChanCtrl(0, 1, 0, 0, diffMask, 2, 1);
  GXSetChanCtrl(2, 0, 0, 0, 0, 2, 1);
  GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);

  s32* userData = static_cast<s32*>(scnRfl->mpUserData);
  LightMgrStub* lightMgr = ScnMgr::sInstance[lbl_1_data_2024]->mRenderer->mLightManager;
  WordColor tevColor(0);
  s32 alphaScale = 0;
  s32 alphaInD = 0;

  if (userData != nullptr) {
    Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(*userData);
    assignAmbColor(ambColor, ColorTemp(*reinterpret_cast<const ByteColor*>(
        reinterpret_cast<const u8*>(kart->kartAccessor_44()) + 0x4c)));
    GXSetChanAmbColorPod(4, *reinterpret_cast<const PodColor*>(&ambColor));
    *reinterpret_cast<PodColor*>(&tevColor.c) = KartObjectProxy_getStarColor(kart);
    if (kart->isGhost()) {
      if (!opa) {
        alphaScale = 3;
      }
    } else if (opa) {
      alphaInD = 7;
    }
  } else {
    GXSetChanAmbColorByte(4, *lightMgr->mAmbColor);
    if (lbl_1_data_2024 != 1) {
      if (System::RKSystem::spInstance->mSceneMgr->getCurrentSceneID() == 2 && opa) {
        alphaInD = 7;
      }
    }
  }

  GXSetTevColorWord((GXTevRegID)2, tevColor);
  GXSetTexCoordGen2(1, 0, 1, 0x1e, 1, 0x40);
  GXSetTevSwapModeTable((GXTevSwapSel)2, 0, 1, 2, 3);

  GXSetTevDirect(1);
  GXSetTevSwapMode(1, 2, 2);
  GXSetTevOrder(1, 1, 1, 4);
  GXSetTevColorIn((GXTevStageID)1, 0xf, 8, 0xb, 0xa);
  GXSetTevColorOp((GXTevStageID)1, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)1, 7, 7, 7, 3);
  GXSetTevAlphaOp((GXTevStageID)1, 0, 0, 0, 1, 0);

  GXSetTevDirect(2);
  GXSetTevSwapMode(2, 2, 2);
  GXSetTevOrder(2, 0xff, 0xff, 0xff);
  GXSetTevColorIn((GXTevStageID)2, 0xf, 6, 0, 4);
  GXSetTevColorOp((GXTevStageID)2, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)2, 7, 7, 7, 0);
  GXSetTevAlphaOp((GXTevStageID)2, 0, 0, 0, 1, 0);

  GXSetTevDirect(3);
  GXSetTevSwapMode(3, 2, 2);
  GXSetTevOrder(3, 1, 2, 4);
  GXSetTevColorIn((GXTevStageID)3, 0xf, 8, 0xb, 0);
  GXSetTevColorOp((GXTevStageID)3, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)3, 7, 7, 7, alphaInD);
  GXSetTevAlphaOp((GXTevStageID)3, 0, 0, alphaScale, 1, 0);

  union {
    u64 _align;
    GXTexObj o;
  } obj0;
  union {
    u64 _align;
    GXTexObj o;
  } obj1;
  LightTexObj* tex0 = getLightTex(lightMgr->mTextureManager, sLightMap0);
  tex0->getTexObj(&obj0.o);
  GXLoadTexObj(&obj0.o, 1);

  LightTexObj* tex1 = getLightTex(lightMgr->mTextureManager, sLightMap1);
  tex1->getTexObj(&obj1.o);
  GXLoadTexObj(&obj1.o, 2);

  GXLoadTexMtxImm(lbl_1_bss_4418.mtx, 0x40, 0);

  if (opa) {
    GXSetZCompLoc(1);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
    GXSetZMode(1, 3, 1);
  } else {
    GXSetZCompLoc((sFlags >> 3) & 1);
    GXSetBlendMode(1, 4, 5, 3);
    GXSetAlphaCompare(4, 0, 1, 0, 0);
    GXSetZMode(1, 3, 0);
  }
}
#pragma legacy_struct_alignment off

extern "C" void fn_1_A0774(bool opa, RFLDrawCoreSetting* setting, const BmsHeader* bms,
                           const void* btiEnv) {
  setting->txcGenNum = 2;
  setting->txcID = 0;
  setting->texMapID = 0;
  setting->tevStageNum = 3;
  setting->tevSwapTable = 0;
  setting->tevKColorID = 0;
  setting->tevOutRegID = 3;
  setting->posNrmMtxID = 0;
  setting->reverseCulling = (System::GameScene::sStateFlags >> 2) & 1;

  RFLLoadMaterialSetting(setting);
  RFLLoadVertexSetting(setting);
  GXSetNumChans(1);
  GXSetChanCtrl(4, 0, 0, 0, 0, 2, 1);
  GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
  GXSetChanMatColorByte(4, bms->matColor);

  GXSetTexCoordGen2(1, 0, 1, 0x1e, 1, 0x40);
  GXSetTevSwapModeTable((GXTevSwapSel)2, 0, 1, 2, 3);

  GXSetTevDirect(1);
  GXSetTevSwapMode(1, 2, 2);
  GXSetTevOrder(1, 0xff, 0xff, 4);
  GXSetTevColorIn((GXTevStageID)1, 0xf, 6, 0xa, 0xf);
  GXSetTevColorOp((GXTevStageID)1, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)1, 7, 3, 5, 3);
  GXSetTevAlphaOp((GXTevStageID)1, 0, 0, 0, 1, 0);

  GXSetTevDirect(2);
  GXSetTevSwapMode(2, 2, 2);
  GXSetTevOrder(2, 1, 4, 4);
  GXSetTevColorIn((GXTevStageID)2, 0xf, 8, 0xc, 0);
  GXSetTevColorOp((GXTevStageID)2, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)2, 7, 7, 7, 0);
  GXSetTevAlphaOp((GXTevStageID)2, 0, 0, 0, 1, 0);

  GXSetZMode(1, 3, 1);

  GXTexObj texObj;
  GXUtility_getTexObj(&texObj, btiEnv);
  GXLoadTexObj(&texObj, 4);
  GXLoadTexMtxImm(lbl_1_bss_4418.mtx, 0x40, 0);

  if (opa) {
    GXSetZCompLoc(1);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
  } else {
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 3);
    GXSetAlphaCompare(4, 0, 1, 0, 0);
  }
}

extern "C" void fn_1_A0A8C(bool opa, RFLDrawCoreSetting* setting, const BmmHeader* bmm,
                           const void* btiMat, const void* btiEnv) {
  setting->txcGenNum = 3;
  setting->txcID = 0;
  setting->texMapID = 0;
  setting->tevStageNum = 4;
  setting->tevSwapTable = 0;
  setting->tevKColorID = 0;
  setting->tevOutRegID = 3;
  setting->posNrmMtxID = 0;
  setting->reverseCulling =
      ((System::GameScene::sStateFlags & 4) != 0 && lbl_1_data_2024 == 0) ? 1 : 0;

  RFLLoadMaterialSetting(setting);
  RFLLoadVertexSetting(setting);
  GXSetNumChans(1);
  GXSetChanCtrl(4, 0, 0, 0, 0, 2, 1);
  GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
  GXSetChanMatColorByte(4, bmm->matColor);

  GXSetTexCoordGen2(1, 0, 1, 0x1e, 1, 0x40);
  GXSetTexCoordGen2(2, 0, 0, 0x21, 1, 0x43);
  GXSetTevSwapModeTable((GXTevSwapSel)2, 0, 1, 2, 3);

  GXSetTevKColorSel((GXTevStageID)1, 0x1d);
  GXSetTevKColor((GXTevRegID)1, makeKCol(bmm->matColor.a));

  GXSetTevDirect(1);
  GXSetTevSwapMode(1, 2, 2);
  GXSetTevOrder(1, 2, 3, 4);
  if (!opa) {
    GXSetTevColorIn((GXTevStageID)1, 0xf, 8, 6, 0xf);
  } else {
    GXSetTevColorIn((GXTevStageID)1, 6, 8, 0xe, 0xf);
  }
  GXSetTevColorOp((GXTevStageID)1, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)1, 7, 7, 7, 3);
  GXSetTevAlphaOp((GXTevStageID)1, 0, 0, 0, 1, 0);

  GXSetTevDirect(2);
  GXSetTevSwapMode(2, 2, 2);
  GXSetTevOrder(2, 0xff, 0xff, 4);
  GXSetTevColorIn((GXTevStageID)2, 0xf, 0, 0xa, 0xf);
  GXSetTevColorOp((GXTevStageID)2, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)2, 7, 7, 7, 0);
  GXSetTevAlphaOp((GXTevStageID)2, 0, 0, 0, 1, 0);

  GXSetTevDirect(3);
  GXSetTevSwapMode(3, 2, 2);
  GXSetTevOrder(3, 1, 4, 4);
  GXSetTevColorIn((GXTevStageID)3, 0xf, 8, 0xc, 0);
  GXSetTevColorOp((GXTevStageID)3, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn((GXTevStageID)3, 7, 7, 7, 0);
  GXSetTevAlphaOp((GXTevStageID)3, 0, 0, 0, 1, 0);

  GXSetZMode(1, 3, 1);

  GXTexObj texMat;
  GXTexObj texEnv;
  GXUtility_getTexObj(&texMat, btiMat);
  GXUtility_getTexObj(&texEnv, btiEnv);
  GXLoadTexObj(&texMat, 3);
  GXLoadTexObj(&texEnv, 4);

  Mtx orthoMtx;
  f32 orthoSize = bmm->orthoSize;
  C_MTXLightOrtho(orthoMtx, orthoSize, -orthoSize, -orthoSize, orthoSize, 0.5f, -0.5f, 0.5f, 0.5f);

  Mtx idMtx;
  Mtx transMtx;
  PSMTXTrans(transMtx, bmm->transX, bmm->transY, bmm->transZ);
  PSMTXIdentity(idMtx);
  PSMTXConcat(idMtx, transMtx, idMtx);

  GXLoadTexMtxImm(idMtx, 0x21, 0);
  GXLoadTexMtxImm(lbl_1_bss_4418.mtx, 0x40, 0);
  GXLoadTexMtxImm(orthoMtx, 0x43, 0);

  if (opa) {
    GXSetZCompLoc(1);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
  } else {
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 3);
    GXSetAlphaCompare(4, 0, 1, 0, 0);
  }
}
