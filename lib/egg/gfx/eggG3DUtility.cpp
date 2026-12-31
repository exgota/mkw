#define NW4R_MATH_BROADWAY
#include <egg/core/eggHeap.hpp>
#include <nw4r/g3d/g3d_camera.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <rvl/gx/gx.h>
#include <rvl/mtx/mtx.h>
#include <string.h>

extern "C" {
void GXGetTexObjAll(const GXTexObj* obj, void** image_ptr, u16* width,
                    u16* height, int* format, int* wrap_s, int* wrap_t,
                    u8* mipmap);
void GXGetTexObjLODAll(const GXTexObj* obj, int* min_filt, int* mag_filt,
                       f32* min_lod, f32* max_lod, f32* lod_bias,
                       u8* bias_clamp, u8* do_edge_lod, int* max_aniso);
void GXInitTexObjFilter(GXTexObj* obj, int min_filt, int mag_filt);
void GXInitTexObjWrapMode(GXTexObj* obj, int s, int t);
}

enum _GXTevStageID {};
enum _GXTexCoordID {};
enum _GXTexMapID {};
enum _GXChannelID {};

namespace nw4r {
namespace g3d {

namespace detail {
namespace ScnDependentMtxFunc {
void DefaultMapping(math::MTX34* pMtx, s8 camRef, s8 lightRef);
}
} // namespace detail

namespace G3DState {
typedef void (*ScnDependentTexMtxFuncPtr)(math::MTX34*, s8, s8);
enum ScnDependentTexMtxFuncType {
  SCNDEPENDENT_TEXMTX_FUNCTYPE_TEXMTX_NOTEXIST = 0,
  SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_TEXCOORD = 1,
  SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_NRM = 2,
  SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_POS = 2,
};
void SetScnDependentTexMtxFunc(u32 id, ScnDependentTexMtxFuncPtr func,
                               ScnDependentTexMtxFuncType type);
bool GetScnDependentTexMtxFunc(u32 id, ScnDependentTexMtxFuncPtr* pFunc,
                               ScnDependentTexMtxFuncType* pType);
const math::MTX34* GetInvCameraMtxPtr();
} // namespace G3DState

struct ResLightSetData {
  u32 size;
  s32 toResAnmScnData;
  s32 name;
  u32 id;
  u32 refNumber;
  s32 ambLightName;
  u16 ambLightId;
  u8 numLight;
  u8 _1b;
  s32 lightNames[8];
  u16 lightId[8];
};

class ResLightSet {
public:
  ResLightSetData* mpData;
  ResLightSet(void* p = nullptr) : mpData(static_cast<ResLightSetData*>(p)) {}
  bool IsValid() const { return mpData != nullptr; }
  u8 GetNumLight() const { return mpData->numLight; }
  u16 GetLightID(u32 idx) const { return mpData->lightId[idx]; }
  bool HasAmbLight() const { return mpData->ambLightName != 0; }
  u16 GetAmbLightID() const { return mpData->ambLightId; }
};

struct ResAnmLightData {
  u32 size;
  s32 toResAnmScnData;
  s32 name;
  u32 id;
  u32 refNumber;
  u32 specLightObjIdx;
  u32 _18;
  u32 flags;
};

class ResAnmLight {
public:
  ResAnmLightData* mpData;
  ResAnmLight(void* p = nullptr) : mpData(static_cast<ResAnmLightData*>(p)) {}
  u32 GetRefNumber() const { return mpData->refNumber; }
  bool HasSpecularLight() const { return (mpData->flags & 8) != 0; }
  u32 GetSpecularLightIdx() const { return mpData->specLightObjIdx; }
};

struct ResAnmAmbLightData {
  u32 size;
  s32 toResAnmScnData;
  s32 name;
  u32 id;
  u32 refNumber;
};

class ResAnmAmbLight {
public:
  ResAnmAmbLightData* mpData;
  ResAnmAmbLight(void* p = nullptr)
      : mpData(static_cast<ResAnmAmbLightData*>(p)) {}
  u32 GetRefNumber() const { return mpData->refNumber; }
};

struct CameraAnmResult {
  u32 flags;
  int projType;
  math::VEC3 pos;
  f32 aspect;
  f32 near;
  f32 far;
  union {
    struct {
      math::_VEC3 rot;
    } rotate;
    struct {
      math::_VEC3 aim;
      f32 twist;
    } aim;
  };
  f32 perspFovy;
};

class ResAnmCamera {
public:
  void* mpData;
  ResAnmCamera(void* p = nullptr) : mpData(p) {}
  void GetAnmResult(CameraAnmResult* pResult, f32 frame) const;
};

struct ResAnmScnData {
  u8 _00[0x3c];
  u16 numResLightSetData;
};

class ResAnmScn {
public:
  ResAnmScnData* mpData;
  ResAnmScn(void* p = nullptr) : mpData(static_cast<ResAnmScnData*>(p)) {}
  bool IsValid() const { return mpData != nullptr; }
  u32 GetResLightSetMaxRefNumber() const { return mpData->numResLightSetData; }
  ResLightSet GetResLightSetByRefNumber(int refNumber) const;
  ResAnmLight GetResAnmLight(u32 idx) const;
  ResAnmAmbLight GetResAnmAmbLight(u32 idx) const;
  ResAnmCamera GetResAnmCameraByRefNumber(int refNumber) const;
};

class LightSetting;
struct LightSetData {
  s8 idxLight[8];
  s8 idxAmbLight;
  u8 _09[3];
};

class LightSet {
public:
  LightSetting* mpSetting;
  LightSetData* mpLightSetData;
  LightSet(LightSetting* s, LightSetData* d)
      : mpSetting(s), mpLightSetData(d) {}
  ~LightSet() {}
  bool IsValid() const {
    return mpSetting != nullptr && mpLightSetData != nullptr;
  }
  bool SelectLightObj(u32 lightIdx, int lightObjIdx);
  bool SelectAmbLightObj(int lightObjIdx);
};

class LightSetting {
public:
  u16 mNumLight;
  u16 mNumLightSet;
  void* mpLightObjArray;
  void* mpAmbLightObjArray;
  LightSetData* mpLightSetDataArray;

  u32 GetNumLightSet() const { return mNumLightSet; }
  LightSet GetLightSet(int idx) {
    if (idx < mNumLightSet && idx >= 0) {
      return LightSet(this, &mpLightSetDataArray[idx]);
    }
    return LightSet(this, nullptr);
  }
};

struct ResNodeData {
  u32 size;
  s32 toResMdlData;
  s32 name;
};

struct ResStr {
  const char* p;
  ResStr(const void* q) : p(static_cast<const char*>(q)) {}
};

class ResNode : public ResCommon<ResNodeData> {
public:
  ResNode(void* p = nullptr) : ResCommon<ResNodeData>(p) {}
  const char* GetName() const { return ofs_to_obj<ResStr>(ref().name).p; }
};

struct ResTexPlttInfoData {
  s32 texName;
  s32 plttName;
  void* pTexData;
  void* pPlttData;
  _GXTexMapID mapID;
  u8 _14[0x20];
};

class ResTexPlttInfo : public ResCommon<ResTexPlttInfoData> {
public:
  ResTexPlttInfo(void* p = nullptr) : ResCommon<ResTexPlttInfoData>(p) {}
  static inline const char* ofsStr(const void* base, s32 ofs) {
    if (ofs != 0) {
      return reinterpret_cast<const char*>(base) + ofs;
    }
    return nullptr;
  }
  const char* GetTexName() const { return ofsStr(ptr(), ref().texName); }
  _GXTexMapID GetTexMapID() const { return ref().mapID; }
};

struct ResTexPlttInfoOffsetData {
  u32 numData;
  struct Entry {
    s32 toResMatData;
    s32 toResTexPlttInfo;
  } data[1];
};

class ResTexPlttInfoOffset : public ResCommon<ResTexPlttInfoOffsetData> {
public:
  ResTexPlttInfoOffset(void* p = nullptr)
      : ResCommon<ResTexPlttInfoOffsetData>(p) {}
  u32 GetNumOffset() const { return ref().numData; }
  ResTexPlttInfo GetResTexPlttInfo(u16 idx) const {
    return ofs_to_obj<ResTexPlttInfo>(ref().data[idx].toResTexPlttInfo);
  }
};

struct ResTexObjData {};
class ResTexObj : public ResCommon<ResTexObjData> {
public:
  ResTexObj(void* p = nullptr) : ResCommon<ResTexObjData>(p) {}
  GXTexObj* GetTexObj(_GXTexMapID id);
};

struct ResTevData {
  u8 _00[0x0c];
  u8 numTevStages;
};

class ResTev : public ResCommon<ResTevData> {
public:
  ResTev(void* p = nullptr) : ResCommon<ResTevData>(p) {}
  u8 GetNumTevStages() const { return ref().numTevStages; }
  bool GXGetTevOrder(_GXTevStageID stage, _GXTexCoordID* pCoord,
                     _GXTexMapID* pMap, _GXChannelID* pChan) const;
};

struct ResMatData {
  u32 size;
  s32 toResMdlData;
  s32 name;
  u8 _0c[0x20];
  u32 numResTexPlttInfo; // 0x2c
  s32 toResTexPlttInfo;  // 0x30
  u8 _34[0x0c];
  u8 resTexObj[1];       // 0x40
};

class ResMat : public ResCommon<ResMatData> {
public:
  ResMat(void* p = nullptr) : ResCommon<ResMatData>(p) {}
  const char* GetName() const { return ofs_to_obj<ResStr>(ref().name).p; }
  u32 GetNumResTexPlttInfo() const { return ref().numResTexPlttInfo; }
  ResTexPlttInfo GetResTexPlttInfo(u16 idx) {
    s32 ofs = ref().toResTexPlttInfo;
    ResTexPlttInfoData* arr =
        ofs != 0 ? reinterpret_cast<ResTexPlttInfoData*>(
                       reinterpret_cast<u8*>(ptr()) + ofs)
                 : nullptr;
    return ResTexPlttInfo(&arr[idx]);
  }
  ResTexObj GetResTexObj() { return ResTexObj(&ref().resTexObj); }
  ResTev GetResTev();
};

class ResMdl {
public:
  void* mpData;
  ResMdl(void* p = nullptr) : mpData(p) {}
  ResNode GetResNode(int idx) const;
  u32 GetResNodeNumEntries() const;
  ResMat GetResMat(int idx) const;
  u32 GetResMatNumEntries() const;
  ResTexPlttInfoOffset GetResTexPlttInfoOffsetFromTexName(int idx) const;
  u32 GetResTexPlttInfoOffsetFromTexNameNumEntries() const;
};

class ScnMdl {
public:
  class CopiedMatAccess {
  public:
    ResTexObj GetResTexObj(bool isWriteOnly);
  };
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

class G3DUtility {
public:
  struct SearchResult {
    u16 id;
    const char* name;
  };

  struct TextureReplaceResult {
    u8 _00[2];
    s8 texMapID;
    s8 texCoordID;
  };

  static void initialize(u32 tmpSize, Heap* pHeap);
  static void defaultTexMtxFunc(nw4r::math::MTX34* pMtx, s8 camRef,
                                s8 lightRef);
  static bool setUpLightSet(nw4r::g3d::LightSetting& rSetting,
                            nw4r::g3d::ResAnmScn scn, int lightSetRef);
  static u16 searchStringResNode(nw4r::g3d::ResMdl mdl, const char* name,
                                 bool exactMatch, SearchResult* pResults,
                                 int maxNumResults);
  static u16 searchStringResMat(nw4r::g3d::ResMdl mdl, const char* name,
                                bool exactMatch, SearchResult* pResults,
                                int maxNumResults);
  static u16 searchStringResTexPlttInfo(nw4r::g3d::ResMdl mdl, const char* name,
                                        bool exactMatch, SearchResult* pResults,
                                        int maxNumResults);

  static u8 sId;
  static void* sTempMem;
  static u32 sTempMemIndex;
  static u32 sTempMemSize;
};

u8 G3DUtility::sId;
extern "C" {
void* lbl_80386E64; // G3DUtility::sAllocator (referenced by src/ and eggIScnProc)
}
void* G3DUtility::sTempMem;
u32 G3DUtility::sTempMemIndex;
u32 G3DUtility::sTempMemSize;

void G3DUtility::initialize(u32 tmpSize, Heap* pHeap) {
  if (pHeap == nullptr) {
    pHeap = Heap::getCurrentHeap();
  }

  if (tmpSize != 0) {
    sTempMem = new (pHeap, 32) u8[tmpSize];
    sTempMemSize = tmpSize;
  } else {
    sTempMem = nullptr;
    sTempMemSize = 0;
  }

  sTempMemIndex = 0;

  for (u32 i = 5; i < 256; i++) {
    nw4r::g3d::G3DState::ScnDependentTexMtxFuncPtr pFunc;
    if (nw4r::g3d::G3DState::GetScnDependentTexMtxFunc(i, &pFunc, nullptr) &&
        pFunc == defaultTexMtxFunc) {
      return;
    }
  }

  for (u32 i = 5; i < 256; i++) {
    nw4r::g3d::G3DState::ScnDependentTexMtxFuncPtr pFunc;
    if (nw4r::g3d::G3DState::GetScnDependentTexMtxFunc(i, &pFunc, nullptr) &&
        pFunc == nw4r::g3d::detail::ScnDependentMtxFunc::DefaultMapping) {
      sId = i;
      nw4r::g3d::G3DState::SetScnDependentTexMtxFunc(
          i, defaultTexMtxFunc,
          nw4r::g3d::G3DState::SCNDEPENDENT_TEXMTX_FUNCTYPE_SRC_POS);
      return;
    }
  }
}

void G3DUtility::defaultTexMtxFunc(nw4r::math::MTX34* pMtx, s8, s8) {
  PSMTXCopy(nw4r::g3d::G3DState::GetInvCameraMtxPtr()->mtx, pMtx->mtx);
}

bool G3DUtility::setUpLightSet(nw4r::g3d::LightSetting& rSetting,
                               nw4r::g3d::ResAnmScn scn, int lightSetRef) {
  if (!scn.IsValid()) {
    return false;
  }

  int endLightSetRef =
      scn.GetResLightSetMaxRefNumber() < rSetting.GetNumLightSet()
          ? scn.GetResLightSetMaxRefNumber()
          : rSetting.GetNumLightSet();

  int i_set = 0;
  if (lightSetRef >= 0) {
    i_set = lightSetRef;
    endLightSetRef = lightSetRef + 1;
  }

  for (; i_set < endLightSetRef; i_set++) {
    nw4r::g3d::LightSet lightSet = rSetting.GetLightSet(i_set);
    const nw4r::g3d::ResLightSet resLightSet =
        scn.GetResLightSetByRefNumber(i_set);

    if (!lightSet.IsValid()) {
      return false;
    }

    u32 specLightIdx = 7;
    u32 i_light = 0;
    u32 endLightIdx = resLightSet.GetNumLight();

    if (endLightIdx != 0) {
      for (; i_light < endLightIdx; i_light++) {
        u32 lightID = resLightSet.GetLightID(i_light);
        if (lightID != 0xFFFF) {
          const nw4r::g3d::ResAnmLight anmLight = scn.GetResAnmLight(lightID);
          lightSet.SelectLightObj(i_light, anmLight.GetRefNumber());
          if (anmLight.HasSpecularLight()) {
            lightSet.SelectLightObj(specLightIdx--,
                                    anmLight.GetSpecularLightIdx());
          }
        } else {
          lightSet.SelectLightObj(i_light, -1);
        }
      }
    }

    for (; endLightIdx <= specLightIdx; endLightIdx++) {
      lightSet.SelectLightObj(endLightIdx, -1);
    }

    if (resLightSet.HasAmbLight()) {
      const nw4r::g3d::ResAnmAmbLight anmAmb =
          scn.GetResAnmAmbLight(resLightSet.GetAmbLightID());
      lightSet.SelectAmbLightObj(anmAmb.GetRefNumber());
    } else {
      lightSet.SelectAmbLightObj(-1);
    }
  }

  return true;
}

extern "C" void g3dutil_SolveCameraFrame(nw4r::math::MTX34* pMtx, f32* pDist,
                            nw4r::g3d::ResAnmScn scn, int refNumber,
                            f32 frame) {
  if (!scn.IsValid()) {
    return;
  }

  const nw4r::g3d::ResAnmCamera cam = scn.GetResAnmCameraByRefNumber(refNumber);
  nw4r::g3d::CameraAnmResult result;
  cam.GetAnmResult(&result, frame);

  static nw4r::g3d::CameraData sCamData;
  nw4r::g3d::Camera g3dCam(&sCamData);
  g3dCam.Init();

  nw4r::g3d::Camera::PostureInfo posture;
  switch (result.flags & 1) {
  case 0: {
    posture.INT_0x0 = 1;
    posture.VEC3_0x1C = nw4r::math::VEC3(result.rotate.rot);
    break;
  }
  case 1: {
    posture.INT_0x0 = 2;
    posture.VEC3_0x10 = nw4r::math::VEC3(result.aim.aim);
    posture.FLOAT_0x28 = result.aim.twist;
    if (pDist != nullptr) {
      nw4r::math::VEC3 diff = posture.VEC3_0x10 - result.pos;
      *pDist = PSVECMag(diff);
    }
    break;
  }
  default:
    break;
  }

  g3dCam.SetPosition(result.pos);
  g3dCam.SetPosture(posture);
  g3dCam.GetCameraMtx(pMtx);
}

static inline bool searchInner(const char* name, const char* candidate,
                               bool exactMatch,
                               G3DUtility::SearchResult* pResults, int i,
                               u16 resultIdx, int maxNumResults) {
  if (name != nullptr) {
    bool found;
    if (exactMatch) {
      found = strcmp(candidate, name) == 0;
    } else {
      found = strstr(candidate, name) != nullptr;
    }
    if (!found) {
      goto err;
    }
  }

  if (resultIdx < maxNumResults) {
    pResults[resultIdx].id = i;
    pResults[resultIdx].name = candidate;
  }
  return true;

err:
  return false;
}

u16 G3DUtility::searchStringResNode(nw4r::g3d::ResMdl mdl, const char* name,
                                    bool exactMatch, SearchResult* pResults,
                                    int maxNumResults) {
  u16 resultIdx = 0;
  for (u32 i = 0; i < mdl.GetResNodeNumEntries(); i++) {
    const nw4r::g3d::ResNode nd = mdl.GetResNode(i);
    const char* nodeName = nd.GetName();
    if (searchInner(name, nodeName, exactMatch, pResults, i, resultIdx,
                    maxNumResults)) {
      resultIdx++;
    }
  }
  return resultIdx;
}

u16 G3DUtility::searchStringResMat(nw4r::g3d::ResMdl mdl, const char* name,
                                   bool exactMatch, SearchResult* pResults,
                                   int maxNumResults) {
  u16 resultIdx = 0;
  for (u32 i = 0; i < mdl.GetResMatNumEntries(); i++) {
    const nw4r::g3d::ResMat mat = mdl.GetResMat(i);
    const char* matName = mat.GetName();
    if (searchInner(name, matName, exactMatch, pResults, i, resultIdx,
                    maxNumResults)) {
      resultIdx++;
    }
  }
  return resultIdx;
}

u16 G3DUtility::searchStringResTexPlttInfo(nw4r::g3d::ResMdl mdl,
                                           const char* name, bool exactMatch,
                                           SearchResult* pResults,
                                           int maxNumResults) {
  u16 resultIdx = 0;
  for (u32 i = 0; i < mdl.GetResTexPlttInfoOffsetFromTexNameNumEntries(); i++) {
    const nw4r::g3d::ResTexPlttInfoOffset offset =
        mdl.GetResTexPlttInfoOffsetFromTexName(i);
    for (u16 j = 0; j < offset.GetNumOffset(); j++) {
      const nw4r::g3d::ResTexPlttInfo info = offset.GetResTexPlttInfo(j);
      const char* texName = info.GetTexName();
      if (searchInner(name, texName, exactMatch, pResults, i,
                      resultIdx, maxNumResults)) {
        resultIdx++;
      }
    }
  }
  return resultIdx;
}

extern "C" u16 G3DUtility_setMaterialTexObj(nw4r::g3d::ResMat mat,
                           nw4r::g3d::ScnMdl::CopiedMatAccess* pMatAccess,
                           const char* pName, const GXTexObj& rTexObj,
                           bool saveFilterWrap,
                           G3DUtility::TextureReplaceResult* pResultSet,
                           u16 resultNum) {
  if (!mat.IsValid()) {
    return 0;
  }

  u16 found = 0;
  for (u16 id = 0; id < mat.GetNumResTexPlttInfo(); id++) {
    const nw4r::g3d::ResTexPlttInfo info = mat.GetResTexPlttInfo(id);
    if (strcmp(pName, info.GetTexName()) != 0) {
      continue;
    }

    bool fromAccess =
        pMatAccess != nullptr && pMatAccess->GetResTexObj(false).IsValid();
    nw4r::g3d::ResTexObj texObj =
        fromAccess ? pMatAccess->GetResTexObj(false) : mat.GetResTexObj();

    GXTexObj* p_resObj = texObj.GetTexObj(info.GetTexMapID());

    if (saveFilterWrap) {
      void* pImagePtr;
      u16 width, height;
      int format;
      int wrapS, wrapT;
      u8 mipmap;
      GXGetTexObjAll(p_resObj, &pImagePtr, &width, &height, &format, &wrapS,
                     &wrapT, &mipmap);

      int minFilt, magFilt;
      f32 minLod, maxLod, lodBias;
      u8 biasClamp, edgeLod;
      int maxAniso;
      GXGetTexObjLODAll(p_resObj, &minFilt, &magFilt, &minLod, &maxLod,
                        &lodBias, &biasClamp, &edgeLod, &maxAniso);

      *p_resObj = rTexObj;
      GXInitTexObjFilter(p_resObj, minFilt, magFilt);
      GXInitTexObjWrapMode(p_resObj, wrapS, wrapT);
    } else {
      *p_resObj = rTexObj;
    }

    if (pResultSet != nullptr && found < resultNum) {
      const nw4r::g3d::ResTev tev = mat.GetResTev();
      for (u8 i = 0; i < tev.GetNumTevStages(); i++) {
        _GXTexCoordID coord;
        _GXTexMapID map;
        if (tev.GXGetTevOrder(static_cast<_GXTevStageID>(i), &coord, &map,
                              nullptr) &&
            map == info.GetTexMapID()) {
          pResultSet[found].texMapID = map;
          pResultSet[found].texCoordID = coord;
        }
      }
    }

    found++;
  }

  return found;
}

} // namespace EGG
