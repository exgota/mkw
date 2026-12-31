// Draw flag handling adapted from ogws (CC0), src/egg/gfxe/eggModelEx.cpp.
#include <egg/gfx/eggScnMdlEx.hpp>
#include <string.h>
// g3d_resmat.hpp forward-declares this enum and needs it complete.
enum _GXTevKColorID { GX_KCOLOR0 };
#include <nw4r/g3d/g3d_resmat.hpp>

namespace nw4r {
namespace math {
struct MTX33;
}
namespace g3d {

struct DrawResMdlReplacement;
struct Draw1Mat1ShpSwap;

namespace G3DState {
struct IndMtxOp;

void Invalidate(u32 flag);
void SetViewPosNrmMtxArray(const math::MTX34* viewPos, const math::MTX33* viewNrm,
                           const math::MTX34* viewTex);
} // namespace G3DState

void CalcView(math::MTX34* viewPos, math::MTX33* viewNrm, const math::MTX34* model,
              const u32* modelAttrib, u32 numMtx, const math::MTX34* view, ResMdl mdl,
              math::MTX34* viewTex);
void DrawResMdlDirectly(ResMdl mdl, const math::MTX34* viewPos, const math::MTX33* viewNrm,
                        const math::MTX34* viewTex, const u8* byteCodeOpa, const u8* byteCodeXlu,
                        DrawResMdlReplacement* replacement, u32 drawMode);
void Draw1Mat1ShpDirectly(ResMat mat, ResShp shp, const math::MTX34* viewPos,
                          const math::MTX34* viewNrm, u32 ctrl, Draw1Mat1ShpSwap* swap,
                          G3DState::IndMtxOp* indMtxOp);

} // namespace g3d
} // namespace nw4r

namespace EGG {

/// Draws a model that the game builds itself.
class IScnProcModel {
public:
  u32 _00;
  virtual void scnProcDraw(bool opaque, u32 drawFlag) = 0;
};

namespace G3DUtility {
struct SearchResult {
  u16 id;           // 0x00
  const char* name; // 0x04
};
struct TextureReplaceResult {
  u16 materialID; // 0x00
  s8 texMapID;    // 0x02
  s8 texCoordID;  // 0x03
};
typedef u16 (*SearchFunc)(nw4r::g3d::ResMdl mdl, const char* name, bool exactMatch,
                          SearchResult* results, u16 maxNumResults);
} // namespace G3DUtility

} // namespace EGG

extern "C" {
extern u32 lbl_80385F98;                                        // sDrawFlag
extern const EGG::G3DUtility::SearchFunc lbl_802578F8[3];       // one per kind of name

void GXSetNumTexGens(u8 num);
void DrawGX_setupTranslucent(int frontFace);
void DrawGX_setCull(int frontFace);
void DrawGX_SetupZWeirdThenCB(int frontFace);
void DrawGX_SetCUllReverseandBlend(int frontFace);
const u8* GetByteCode__Q34nw4r3g3d12ScnMdlSimpleCFQ44nw4r3g3d12ScnMdlSimple12ByteCodeType(
    const nw4r::g3d::ScnMdlSimple* model, int type);
void* GetResMatMiscEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(
    nw4r::g3d::ScnMdl::CopiedMatAccess* access);
u16 G3DUtility_setMaterialTexObj(nw4r::g3d::ResMat mat,
                                 nw4r::g3d::ScnMdl::CopiedMatAccess* access, const char* name,
                                 const GXTexObj& texture, bool setFilterAndWrap,
                                 EGG::G3DUtility::TextureReplaceResult* results, u16 maxCount);

void eggScnMdlEx_BigThing(EGG::ScnMdlEx* self, u32 drawFlag, bool opaque, bool translucent,
                          nw4r::math::MTX34* viewMtx);
nw4r::g3d::ResMat ScnMdlEx_getResMat(const EGG::ScnMdlEx* self, u16 matIdx);
}

namespace EGG {

/// The members of a ScnMdlSimple or ScnMdl that are read here.
struct ScnMdlView {
  u8 _000[0xe8];
  nw4r::g3d::ResMdl mResMdl;                 // 0x0E8
  nw4r::math::MTX34* mWorldMtxArray;         // 0x0EC
  u32* mWorldMtxAttribArray;                 // 0x0F0
  u8 _0f4[0x102 - 0x0f4];
  u16 mNumViewMtx;                           // 0x102
  u8 _104[0x144 - 0x104];
  u8 mReplacement[1];                        // 0x144, ScnMdl only
};

/// The members of a ScnMdl1Mat1Shp.
struct ScnMdl1Mat1ShpView {
  u8 _000[0xe8];
  nw4r::g3d::ResMat mResMat; // 0x0E8
  nw4r::g3d::ResShp mResShp; // 0x0EC
};

struct ScnProcView {
  u8 _000[0xf0];
  void* mUserData; // 0x0F0
};

/// A name stored as an offset from the start of its resource.
static inline const char* getResName(const void* data, u32 offset) {
  s32 name = *reinterpret_cast<const s32*>(static_cast<const u8*>(data) + offset);
  return name != 0 ? static_cast<const char*>(data) + name : nullptr;
}

static inline ScnMdlView* view(nw4r::g3d::ScnMdlSimple* model) {
  return reinterpret_cast<ScnMdlView*>(model);
}

static inline nw4r::g3d::ResMdl getSimpleResMdl(const ScnMdlEx* self) {
  return reinterpret_cast<ScnMdlView*>(self->mScnObj)->mResMdl;
}

static inline ScnMdl1Mat1ShpView* getScnMdl1Mat1Shp(const ScnMdlEx* self) {
  return self->mType == ScnMdlEx::TYPE_MDL_1MAT_1SHP
             ? reinterpret_cast<ScnMdl1Mat1ShpView*>(self->mScnObj)
             : nullptr;
}

static inline IScnProcModel* getScnProcModel(const ScnMdlEx* self) {
  return static_cast<IScnProcModel*>(reinterpret_cast<ScnProcView*>(self->mScnObj)->mUserData);
}

} // namespace EGG

extern "C" void fn_8023074C(const EGG::ScnMdlEx* self, const nw4r::math::MTX34* viewMtx,
                            nw4r::math::MTX34* viewMtxArray) {
  using namespace EGG;

  switch (self->mType) {
  case ScnMdlEx::TYPE_MDL_SIMPLE:
  case ScnMdlEx::TYPE_MDL: {
    ScnMdlView* model = reinterpret_cast<ScnMdlView*>(self->mScnObj);
    nw4r::g3d::CalcView(viewMtxArray, nullptr, model->mWorldMtxArray, model->mWorldMtxAttribArray,
                        model->mNumViewMtx, viewMtx, model->mResMdl, nullptr);
    break;
  }
  case ScnMdlEx::TYPE_MDL_1MAT_1SHP:
  case ScnMdlEx::TYPE_3:
  case ScnMdlEx::TYPE_RFL:
    self->mScnObj->G3dProc(4, 0, const_cast<nw4r::math::MTX34*>(viewMtx));
    PSMTXCopy(self->mScnObj->mMtxArray[nw4r::g3d::ScnObj::MTX_VIEW].mtx, viewMtxArray->mtx);
    break;
  default:
    break;
  }
}

extern "C" void eggScnMdlEx_BigThing(EGG::ScnMdlEx* self, u32 drawFlag, bool opaque,
                                     bool translucent, nw4r::math::MTX34* viewMtx) {
  using namespace EGG;

  if (!opaque && !translucent) {
    return;
  }

  lbl_80385F98 = drawFlag;

  switch (self->mType) {
  case ScnMdlEx::TYPE_MDL_SIMPLE:
  case ScnMdlEx::TYPE_MDL: {
    nw4r::g3d::G3DState::Invalidate(0);
    u32 drawMode = ScnMdlEx::getDrawMode(drawFlag);
    nw4r::g3d::ScnMdlSimple* model = static_cast<nw4r::g3d::ScnMdlSimple*>(self->mScnObj);

    if (viewMtx == nullptr) {
      if (opaque) {
        model->G3dProc(6, 0, &drawMode);
      }
      if (translucent) {
        model->G3dProc(7, 0, &drawMode);
      }
    } else {
      nw4r::g3d::ScnMdl* mdl =
          self->mType == ScnMdlEx::TYPE_MDL ? static_cast<nw4r::g3d::ScnMdl*>(model) : nullptr;
      nw4r::g3d::DrawResMdlReplacement* replacement =
          mdl == nullptr ? nullptr
                         : reinterpret_cast<nw4r::g3d::DrawResMdlReplacement*>(view(model)->mReplacement);
      const u8* byteCodeXlu =
          translucent
              ? GetByteCode__Q34nw4r3g3d12ScnMdlSimpleCFQ44nw4r3g3d12ScnMdlSimple12ByteCodeType(model, 3)
              : nullptr;
      const u8* byteCodeOpa =
          opaque
              ? GetByteCode__Q34nw4r3g3d12ScnMdlSimpleCFQ44nw4r3g3d12ScnMdlSimple12ByteCodeType(model, 2)
              : nullptr;
      nw4r::g3d::DrawResMdlDirectly(view(model)->mResMdl, viewMtx, nullptr, nullptr, byteCodeOpa,
                                    byteCodeXlu, replacement, drawMode);
    }
    break;
  }
  case ScnMdlEx::TYPE_MDL_1MAT_1SHP: {
    nw4r::g3d::G3DState::Invalidate(0);
    ScnMdl1Mat1ShpView* model = getScnMdl1Mat1Shp(self);
    u8 useMat = true;
    u32 ctrl = ScnMdlEx::getDrawCtrl(drawFlag, &useMat);
    if (viewMtx == nullptr) {
      viewMtx = &self->mScnObj->mMtxArray[nw4r::g3d::ScnObj::MTX_VIEW];
    }
    nw4r::g3d::G3DState::SetViewPosNrmMtxArray(viewMtx, nullptr, nullptr);
    nw4r::g3d::Draw1Mat1ShpDirectly(model->mResMat, model->mResShp, viewMtx, nullptr, ctrl, nullptr,
                                    nullptr);
    nw4r::g3d::G3DState::SetViewPosNrmMtxArray(nullptr, nullptr, nullptr);
    break;
  }
  case ScnMdlEx::TYPE_3: {
    u32 procFlag = 0;
    if (drawFlag & 2) {
      procFlag |= 1;
    }
    if (drawFlag & 4) {
      procFlag |= 2;
    }
    if (opaque) {
      getScnProcModel(self)->scnProcDraw(true, procFlag);
    }
    if (translucent) {
      getScnProcModel(self)->scnProcDraw(false, procFlag);
    }
    break;
  }
  case ScnMdlEx::TYPE_RFL:
    if (opaque) {
      self->mScnObj->G3dProc(6, 0, nullptr);
    }
    if (translucent) {
      self->mScnObj->G3dProc(7, 0, nullptr);
    }
    break;
  default:
    break;
  }

  lbl_80385F98 = 1;
}

namespace EGG {

void ScnMdlEx::func_80230ae0(int mode) {
  GXSetNumTexGens(0);
  switch (mode) {
  case 0:
    DrawGX_setupTranslucent(0);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    DrawGX_setCull(0);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    break;
  case 1:
    DrawGX_SetupZWeirdThenCB(0);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    DrawGX_SetCUllReverseandBlend(0);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    break;
  case 2:
    DrawGX_SetupZWeirdThenCB(1);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    DrawGX_SetCUllReverseandBlend(1);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    break;
  case 3:
    DrawGX_SetupZWeirdThenCB(1);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    DrawGX_SetCUllReverseandBlend(1);
    eggScnMdlEx_BigThing(this, 6, true, true, nullptr);
    break;
  }
}

} // namespace EGG

extern "C" u16 ScnMdlEx_searchNodeMatSample(const EGG::ScnMdlEx* self, int type, const char* name,
                                            EGG::G3DUtility::SearchResult* results,
                                            u16 maxNumResults) {
  using namespace EGG;

  switch (self->mType) {
  case ScnMdlEx::TYPE_MDL_SIMPLE:
  case ScnMdlEx::TYPE_MDL:
    return lbl_802578F8[type](getSimpleResMdl(self), name, false,
                              results, maxNumResults);
  case ScnMdlEx::TYPE_MDL_1MAT_1SHP: {
    ScnMdl1Mat1ShpView* model = reinterpret_cast<ScnMdl1Mat1ShpView*>(self->mScnObj);
    bool found;
    if ((found = (type == 1))) {
      found = model->mResMat.IsValid();
    }
    if (found) {
      found = strstr(name, getResName(model->mResMat.ptr(), 0x08)) != nullptr;
    }
    if (!found) {
      if ((found = (type == 0))) {
        found = strstr(name, getResName(model->mResShp.ptr(), 0x38)) != nullptr;
      }
    }
    if (found) {
      results->id = 0;
      results->name = name;
      return 1;
    }
    break;
  }
  }
  return 0;
}

namespace EGG {

/// How many materials the model has.
static inline u16 getNumMaterial(const ScnMdlEx* self) {
  switch (self->mType) {
  case ScnMdlEx::TYPE_MDL_SIMPLE:
  case ScnMdlEx::TYPE_MDL: {
    return getSimpleResMdl(self).GetResMatNumEntries();
  }
  case ScnMdlEx::TYPE_MDL_1MAT_1SHP:
    return reinterpret_cast<ScnMdl1Mat1ShpView*>(self->mScnObj)->mResMat.IsValid();
  case ScnMdlEx::TYPE_3:
  case ScnMdlEx::TYPE_RFL:
    return 0;
  default:
    return 0;
  }
}

u16 ScnMdlEx::replaceTexture(const char* name, const GXTexObj* texture, bool setFilterAndWrap,
                             u32* results, u16 maxCount, bool useCopiedMat) {
  u16 total = 0;

  switch (mType) {
  case TYPE_MDL_SIMPLE:
  case TYPE_MDL:
  case TYPE_MDL_1MAT_1SHP:
    for (u16 matIdx = 0; matIdx < getNumMaterial(this); matIdx++) {
      G3DUtility::TextureReplaceResult* result =
          results != nullptr ? reinterpret_cast<G3DUtility::TextureReplaceResult*>(results) + total
                             : nullptr;
      u16 count;
      if (mType == TYPE_MDL && useCopiedMat) {
        nw4r::g3d::ScnMdl::CopiedMatAccess access(static_cast<nw4r::g3d::ScnMdl*>(mScnObj), matIdx);
        count = G3DUtility_setMaterialTexObj(getSimpleResMdl(this).GetResMat(static_cast<int>(matIdx)),
                                             &access, name, *texture, setFilterAndWrap, result,
                                             maxCount - total);
      } else {
        count = G3DUtility_setMaterialTexObj(ScnMdlEx_getResMat(this, matIdx), nullptr, name,
                                             *texture, setFilterAndWrap, result, maxCount - total);
      }
      if (result != nullptr) {
        for (u16 i = 0; i < count; i++) {
          result[i].materialID = matIdx;
        }
      }
      total += count;
      if (total >= maxCount) {
        total = maxCount - 1;
      }
    }
    break;
  default:
    break;
  }
  return total;
}

nw4r::g3d::ResMdl ScnMdlEx::getResMdl() {
  nw4r::g3d::ScnMdlSimple* model = getScnMdlSimple();
  if (model != nullptr) {
    return view(model)->mResMdl;
  }
  return nw4r::g3d::ResMdl(nullptr);
}

} // namespace EGG

extern "C" nw4r::g3d::ResMat ScnMdlEx_getResMat(const EGG::ScnMdlEx* self, u16 matIdx) {
  nw4r::g3d::ScnMdlSimple* model = self->getScnMdlSimple();
  if (model != nullptr) {
    nw4r::g3d::ResMdl mdl = EGG::view(model)->mResMdl;
    return mdl.GetResMat(static_cast<int>(matIdx));
  }
  EGG::ScnMdl1Mat1ShpView* shape = EGG::getScnMdl1Mat1Shp(self);
  if (shape != nullptr) {
    return shape->mResMat;
  }
  return nw4r::g3d::ResMat(nullptr);
}

namespace EGG {

/// A material of the model, as ScnMdlEx_getResMat gives it. Inlined into getResMatMisc.
static inline nw4r::g3d::ResMat getMaterial(const ScnMdlEx* self, u16 matIdx) {
  nw4r::g3d::ScnMdlSimple* model = self->getScnMdlSimple();
  if (model != nullptr) {
    nw4r::g3d::ResMdl mdl =
        *reinterpret_cast<nw4r::g3d::ResMdl*>(reinterpret_cast<u8*>(model) + 0xe8);
    return mdl.GetResMat(static_cast<int>(matIdx));
  }
  u8* shape =
      self->mType == ScnMdlEx::TYPE_MDL_1MAT_1SHP ? reinterpret_cast<u8*>(self->mScnObj) : nullptr;
  void* material = nullptr;
  if (shape != nullptr) {
    return *reinterpret_cast<nw4r::g3d::ResMat*>(shape + 0xe8);
  }
  return *reinterpret_cast<nw4r::g3d::ResMat*>(&material);
}

u32 ScnMdlEx::getDrawMode(u32 drawFlag) {
  u32 drawMode = 2;
  if (drawFlag & 8) {
    drawMode |= 0xc;
  } else {
    if (drawFlag & 2) {
      drawMode |= 4;
    }
    if (drawFlag & 4) {
      drawMode |= 8;
    }
  }
  return drawMode;
}

u32 ScnMdlEx::getDrawCtrl(u32 drawFlag, u8* useMat) {
  u32 ctrl = 1;
  bool hasMat = true;
  if (drawFlag & 8) {
    ctrl |= 0x18;
    hasMat = false;
  } else {
    if (drawFlag & 2) {
      ctrl |= 0x10;
      hasMat = false;
    }
    if (drawFlag & 4) {
      ctrl |= 8;
    }
  }
  if (useMat != nullptr) {
    *useMat = hasMat;
  }
  return ctrl;
}

nw4r::g3d::ResMatMisc ScnMdlEx::getResMatMisc(u16 matIdx) {
  if (mType == TYPE_MDL) {
    nw4r::g3d::ScnMdl::CopiedMatAccess access(static_cast<nw4r::g3d::ScnMdl*>(mScnObj), matIdx);
    return nw4r::g3d::ResMatMisc(GetResMatMiscEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access));
  }
  nw4r::g3d::ResMat mat = getMaterial(this, matIdx);
  return nw4r::g3d::ResMatMisc(reinterpret_cast<u8*>(mat.ptr()) + 0x1c);
}

} // namespace EGG

namespace {

struct Vec3 : Vec {
  Vec3() {}
  Vec3(f32 x_, f32 y_, f32 z_) {
    x = x_;
    y = y_;
    z = z_;
  }
  Vec3 operator-(const Vec3& rhs) const {
    return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
};

struct BoundSphere {
  Vec3 pos;
  f32 radius;
};

struct SphereData {
  f32 radius;
  Vec3 pos;
};

struct SphereHolder {
  u8 _00[0x10];
  SphereData* mSphere;
};

struct SphereSubObj {
  u8 _00[0x0c];
  SphereHolder* mHolder;
};

struct SphereEntry {
  SphereSubObj* mSubObj;
  u8 _04[0x08];
};

struct BoundSphereCalcObj {
  u8 _00[0x2e];
  u16 mCount;           // 0x2e
  u8 mFlags;            // 0x30
  u8 _31[0x13];
  BoundSphere mInit;    // 0x44
  SphereEntry* mItems;  // 0x54
  BoundSphere mSphere;  // 0x58
};

} // namespace

extern "C" void fn_802311EC(BoundSphereCalcObj* self, f32 scale) {
  if (self->mCount != 0) {
    if (self->mFlags & 2) {
      self->mSphere.pos.x = self->mInit.pos.x;
      self->mSphere.pos.y = self->mInit.pos.y;
      self->mSphere.pos.z = self->mInit.pos.z;
      self->mSphere.radius = self->mInit.radius;
    }

    SphereData* sphere;
    s32 offset;
    s32 i;
    for (i = 0, offset = 0; i < self->mCount; offset += sizeof(SphereEntry), i++) {
      sphere = reinterpret_cast<SphereEntry*>(reinterpret_cast<u8*>(self->mItems) + offset)
                   ->mSubObj->mHolder->mSphere;
      if (i > 0) {
        Vec3 diff = sphere->pos - self->mSphere.pos;
        f32 dist = PSVECMag(&diff);
        f32 delta = (dist + sphere->radius) - self->mSphere.radius;
        if (delta > 0.0f) {
          delta *= 0.5f;
          if (dist > 0.0f) {
            f32 ratio = delta / dist;
            self->mSphere.pos.x += diff.x * ratio;
            self->mSphere.pos.y += diff.y * ratio;
            self->mSphere.pos.z += diff.z * ratio;
          }
          self->mSphere.radius += delta;
        }
      } else {
        if (!(self->mFlags & 2)) {
          self->mSphere.pos.x = sphere->pos.x;
          self->mSphere.pos.y = sphere->pos.y;
          self->mSphere.pos.z = sphere->pos.z;
          self->mSphere.radius = sphere->radius;
        }
      }
    }

    self->mSphere.radius *= scale;
  } else {
    self->mSphere.pos.x = self->mSphere.pos.y = self->mSphere.pos.z = self->mSphere.radius = 0.0f;
  }
}
