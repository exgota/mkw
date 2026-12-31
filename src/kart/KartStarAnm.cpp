// Adapted with reference to Pulsar (https://github.com/MelgMKW/Pulsar, MIT License)
// GameSource/MarioKartWii/Kart/KartStarAnm.hpp

#include <rk_types.h>
#include <nw4r/g3d/g3d_resanm.hpp>

namespace nw4r {
namespace g3d {
struct ResDicData;

// Before the checks, because the texts are emitted in reverse order of definition
template <> struct FunctionName<ThisFile, ResDicData> {
  static const char* ref() { return "ref"; }
};
} // namespace g3d
} // namespace nw4r

#include <rvl/gx/gx.h>

#include <kart/KartBody.hpp>
#include <kart/KartModel.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartPart.hpp>
#include <kart/KartSus.hpp>
#include <kart/KartWheel.hpp>
#include <model/ModelDirector.hpp>
#include <nw4r/g3d/g3d_checks.hpp>
#include <nw4r/g3d/g3d_resdict.h>
#include <nw4r/g3d/g3d_resmat.hpp>
#include <nw4r/math/mathCast.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <system/ResourceManager.hpp>

namespace nw4r {
namespace g3d {

struct ResColorAnmFramesData;

namespace detail {
u32 GetResColorAnmResult(const ResColorAnmFramesData* pData, f32 frame);
} // namespace detail

struct ResColorAnmData {
  s32 offset;
};

struct ResAnmClrAnmData {
  u32 mask;
  ResColorAnmData color;
};

} // namespace g3d
} // namespace nw4r

struct StarColor : public GXColor {
  inline u32& ToU32ref() { return *reinterpret_cast<u32*>(this); }
  inline const u32& ToU32ref() const { return *reinterpret_cast<const u32*>(this); }

  inline StarColor& operator=(u32 value) {
    ToU32ref() = value;
    return *this;
  }

  inline StarColor() { *this = 0xFFFFFFFF; }
  inline StarColor(u32 rgba) { *this = rgba; }
  inline StarColor(const GXColor& c) { ToU32ref() = *reinterpret_cast<const u32*>(&c); }
  inline StarColor(const StarColor& o) {
    r = o.r;
    g = o.g;
    b = o.b;
    a = o.a;
  }
  inline StarColor& operator=(const StarColor& o) {
    ToU32ref() = o.ToU32ref();
    return *this;
  }
};

extern "C" {
s16 getStarDuration();
void fn_1_9EA60(f32 s, StarColor& dst, const StarColor& c);

}

struct StarZeroConst {
  f32 val;
};
static const StarZeroConst sZero = { 0.0f };

namespace Kart {

class KartStarAnm : public KartObjectProxy {
public:
  virtual void setModelColors(ModelDirector* dir);
  virtual ~KartStarAnm() {}

  static u32 sUnused;
  static nw4r::g3d::ResAnmClrAnmData* sMatAnmData;
  static f32 sFrameCount;
  static s16 sTotalDuration;

  f32 mFrame;        // 0x10
  StarColor mColor;  // 0x14
  f32 mColorBlend;   // 0x18
  u16 mBlinkPhase;   // 0x1C
  bool mIsEnding;    // 0x1E
  bool mHasEnded;    // 0x1F
  s16 mFrameCounter; // 0x20
  u16 _22;           // 0x22
};

u32 KartStarAnm::sUnused;
nw4r::g3d::ResAnmClrAnmData* KartStarAnm::sMatAnmData;
f32 KartStarAnm::sFrameCount;
s16 KartStarAnm::sTotalDuration;

static inline void setVtable(KartStarAnm* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

} // namespace Kart

static inline nw4r::g3d::ResDicData& refDic(nw4r::g3d::ResDicData* dic) {
  if (dic == nullptr) {
    nw4r::g3d::failResDic(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResDicData>::ref());
  }
  return *dic;
}

static inline const nw4r::g3d::ResAnmClrData& refAnmClr(const nw4r::g3d::ResAnmClr& anm) {
  if (anm.ptr() == nullptr) {
    nw4r::g3d::ResAnmClr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, const nw4r::g3d::ResAnmClrData>::ref());
  }
  return *anm.ptr();
}

static inline nw4r::g3d::ResDicData* getAnmClrDic(const nw4r::g3d::ResAnmClr& anm) {
  s32 ofs = refAnmClr(anm).toClrDataDic;
  if (ofs != 0) {
    nw4r::g3d::ResDicData* dic =
        reinterpret_cast<nw4r::g3d::ResDicData*>(reinterpret_cast<u8*>(anm.ptr()) + ofs);
    if ((reinterpret_cast<u32>(dic) & 3) != 0) {
      nw4r::g3d::failResDicPointer();
    }
    return dic;
  }
  return nullptr;
}

static inline void* getDicEntry0(nw4r::g3d::ResDicData* dic) {
  if (dic != nullptr) {
    s32 maxIdx = static_cast<s32>(refDic(dic).numData) - 1;
    if (0 > maxIdx) {
      nw4r::g3d::failResDicIndex(0, 0, static_cast<s32>(refDic(dic).numData) - 1);
    }
    s32 ofs = refDic(dic).data[1].ofsData;
    if (ofs != 0) {
      return reinterpret_cast<u8*>(dic) + ofs;
    }
    return nullptr;
  }
  return nullptr;
}

static inline bool addClampMaxF(f32& val, f32 delta, f32 maxVal) {
  val += delta;
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

static inline void addClampMaxS16(s16& val, s16 delta, s16 maxVal) {
  val += delta;
  if (maxVal < val) {
    val = maxVal;
  }
}

static inline const nw4r::g3d::ResColorAnmFramesData* getColorFrames(
    const nw4r::g3d::ResColorAnmData& c) {
  return reinterpret_cast<const nw4r::g3d::ResColorAnmFramesData*>(
      reinterpret_cast<const u8*>(&c) + c.offset);
}

extern "C" void loadStarAnimation() {
  nw4r::g3d::ResFile file(
      System::ResourceManager::getInstance()->getFile(0, "driver.brres", nullptr));

  nw4r::g3d::ResAnmClr anm = file.GetResAnmClr("star");
  nw4r::g3d::ResDicData* dic = getAnmClrDic(anm);
  void* entry = getDicEntry0(dic);

  Kart::KartStarAnm::sFrameCount =
      static_cast<f32>(static_cast<s32>(refAnmClr(anm).info.numFrame));
  Kart::KartStarAnm::sMatAnmData = reinterpret_cast<nw4r::g3d::ResAnmClrAnmData*>(
      reinterpret_cast<u8*>(entry) + 8);
  Kart::KartStarAnm::sTotalDuration = getStarDuration();
}

extern "C" void* __vt__Q24Kart11KartStarAnm[];
extern "C" void __ct__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy*);

extern "C" Kart::KartStarAnm* KartStarAnmMgr_construct(Kart::KartStarAnm* self) {
  __ct__Q24Kart15KartObjectProxyFv(self);
  Kart::setVtable(self, __vt__Q24Kart11KartStarAnm);
  self->mColor = 0xFFFFFFFF;
  return self;
}

extern "C" void fn_1_5B954(Kart::KartStarAnm* self, const GXColor& color);
extern "C" void fn_1_5BB6C(Kart::KartStarAnm* self);

extern "C" void KartStarAnmMgr_activate(Kart::KartStarAnm* self) {
  self->mFrameCounter = 0;
  self->mFrame = sZero.val;
  self->mColorBlend = sZero.val;
  self->mIsEnding = false;
  self->mHasEnded = false;
}

extern "C" void KartStarAnmMgr_update(Kart::KartStarAnm* self) {
  if (addClampMaxF(self->mFrame, 1.0f, Kart::KartStarAnm::sFrameCount)) {
    self->mFrame = 1.0f;
  }

  addClampMaxS16(self->mFrameCounter, 1, Kart::KartStarAnm::sTotalDuration);

  if (self->mFrameCounter == Kart::KartStarAnm::sTotalDuration - 100) {
    self->mIsEnding = true;
    self->mBlinkPhase = 0;
  } else if (self->mFrameCounter == Kart::KartStarAnm::sTotalDuration - 10) {
    self->mHasEnded = true;
  }

  f32 delta = self->mHasEnded ? -0.1f : 0.1f;
  self->mColorBlend += delta;
  if (sZero.val > self->mColorBlend) {
    self->mColorBlend = sZero.val;
  } else if (1.0f < self->mColorBlend) {
    self->mColorBlend = 1.0f;
  }

  f32 frame = self->mFrame;
  u32 resColorRaw = nw4r::g3d::detail::GetResColorAnmResult(
      getColorFrames(Kart::KartStarAnm::sMatAnmData->color), frame);

  f32 scale = self->mColorBlend;
  if (self->mIsEnding) {
    self->mBlinkPhase += 2000;
    f32 s = nw4r::math::SinFIdx((1.0f / 256.0f) * nw4r::math::u16_to_f32(self->mBlinkPhase));
    scale *= 0.2f + 0.8f * (0.5f * (1.0f + (-s)));
  }

  fn_1_9EA60(scale, self->mColor, *reinterpret_cast<const StarColor*>(&resColorRaw));
  fn_1_5BB6C(self);
}

extern "C" void KartStarAnmMgr_startEnding(Kart::KartStarAnm* self) {
  self->mIsEnding = true;
  self->mBlinkPhase = 0;
}

extern "C" void KartStarAnmMgr_end(Kart::KartStarAnm* self) {
  self->mHasEnded = true;
}

extern "C" void KartStarAnmMgr_reset(Kart::KartStarAnm* self) {
  GXColor black = { 0, 0, 0, 255 };
  fn_1_5B954(self, black);
}

extern "C" void fn_1_5B954(Kart::KartStarAnm* self, const GXColor& color) {
  self->mColor = color;
  fn_1_5BB6C(self);
}

extern "C" void KartStarAnmMgr_setModelColorsImpl(Kart::KartStarAnm* self, ModelDirector* dir) {
  if (dir->mCurScnMdl->getScnRfl() != nullptr) {
    return;
  }

  for (s32 j = 0; j < ModelDirector::SCN_MDL_COUNT; ++j) {
    for (u32 i = 0; i < dir->getResMdl().GetResMatNumEntries(); ++i) {
      nw4r::g3d::ScnMdl::CopiedMatAccess access(dir->mScnMdls[j]->getScnMdl(), i);
      nw4r::g3d::ResMatTevColor tev = access.GetResMatTevColorEx();
      tev.GXSetTevColor(GX_TEVREG1, self->mColor);
      tev.DCStore(false);
    }
  }
}

extern "C" void fn_1_5BB6C(Kart::KartStarAnm* self) {
  self->kartModel()->applyStarColors(self);
  self->kartBody()->applyStarColors();
  for (s32 i = 0; i < self->getSuspCount(); ++i) {
    self->kartSus(i)->applyStarColors();
  }
  for (s32 i = 0; i < self->getWheelCount(); ++i) {
    self->kartWheel(i)->applyStarColors();
  }
}

namespace Kart {

void KartStarAnm::setModelColors(ModelDirector* dir) {
  KartStarAnmMgr_setModelColorsImpl(this, dir);
}

} // namespace Kart

// The texts of the checks above are emitted at the end of the file, four byte aligned.
#pragma legacy_struct_alignment off
