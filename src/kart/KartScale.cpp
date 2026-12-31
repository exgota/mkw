// Adapted with reference to Kinoko (https://github.com/vabold/Kinoko, MIT License)
// game/kart/KartScale.{hh,cc}

// Inline and with a name of its own, because every file has its own copy of this text.
inline const char* kartScaleFunctionName() { return "ref"; }

// Texts of a header check that this unit keeps its own copy of. MWCC emits the strings of an inline
// function after the vtables, last one first.
inline void retainKartScaleDiagnostics() {
  const char* const animationFile = "g3d_resanmchr_ac.h";
  const char* const alignmentError = "NW4R:Failed assertion !((u32)p & 0x3)";
}

#include "KartScale.hpp"

#include <nw4r/g3d/g3d_resfile.h>
#include <system/ResourceManager.hpp>

extern "C" {
void Panic(const char* file, int line, const char* msg, ...);
}

namespace nw4r {
namespace g3d {

struct ResAnmChrData {
  u8 _00[0x20];
  u16 numFrame;
};

struct ChrAnmResult {
  u32 flags;
  math::VEC3 s;
  math::VEC3 rawR;
  math::MTX34 rt;

  void GetScale(math::VEC3* pScale) const;
};
static_assert(sizeof(ChrAnmResult) == 0x4c);

class ResAnmChr {
public:
  ResAnmChr() : mPtr(nullptr) {}
  explicit ResAnmChr(void* p) : mPtr(static_cast<ResAnmChrData*>(p)) {}

  ResAnmChrData* ptr() const { return mPtr; }
  bool IsValid() const { return mPtr != nullptr; }

  // The same check as in g3d_resanm.hpp. It is written the same way so that the linker merges the
  // texts of both, except for the function name, which every file has its own copy of.
  static void fail(const char* function) {
    Panic("g3d_resanmchr_ac.h", 0x27, "%s::%s: Object not valid.", "ResAnmChr", function);
  }
  ResAnmChrData& ref() const {
    if (ptr() == nullptr) {
      fail(kartScaleFunctionName());
    }
    return *ptr();
  }

  void GetAnmResult(ChrAnmResult* pResult, u32 idx, f32 frame) const;

private:
  ResAnmChrData* mPtr;
};
static_assert(sizeof(ResAnmChr) == 0x4);

} // namespace g3d
} // namespace nw4r

extern "C" {
extern const EGG::Vector3f lbl_802A4100;

}

struct ZeroConst {
  f32 val;
};
static const ZeroConst sZero = { 0.0f };

static const char sName0[] __attribute__((aligned(4))) = "thunder_scale_up";
static const char sName1[] __attribute__((aligned(8))) = "thunder_scale_down";
static const char sName2[] __attribute__((aligned(8))) = "kinoko_scale_up";
static const char sName3[] __attribute__((aligned(8))) = "kinoko_scale_down";
static const char sName4[] __attribute__((aligned(4))) = "press_scale_up";

extern "C" {
const char* lbl_1_data_24C8[4] = {
    sName0,
    sName1,
    sName2,
    sName3,
};

const char* lbl_1_data_24D8 = sName4;
f32 lbl_1_data_24DC = 0.3f;

f32 lbl_1_data_24E0[4] = {
    0.5f,
    1.0f,
    1.0f,
    2.0f,
};

f32 lbl_1_data_24F0[4] = {
    1.0f,
    0.5f,
    2.0f,
    1.0f,
};
}

static nw4r::g3d::ResAnmChr sThunderScaleAnms[4];
static nw4r::g3d::ResAnmChr sPressScaleAnm;
static f32 sThunderScaleFrames[4] __attribute__((aligned(8)));

static inline bool clampMinF(f32& val, f32 minVal) {
  if (minVal > val) {
    val = minVal;
    return true;
  }
  return false;
}

extern "C" void loadScaleAnimations() {
  retainKartScaleDiagnostics();
  nw4r::g3d::ResFile file(System::ResourceManager::getInstance()->getFile(0, "driver.brres", nullptr));

  u32 off;
  for (u8 i = 0; i < 4; ++i) {
    off = i * 4;
    *reinterpret_cast<nw4r::g3d::ResAnmChr*>(reinterpret_cast<u8*>(sThunderScaleAnms) + off) =
        file.GetResAnmChr(*reinterpret_cast<const char**>(reinterpret_cast<u8*>(lbl_1_data_24C8) + off));
    *reinterpret_cast<f32*>(reinterpret_cast<u8*>(sThunderScaleFrames) + off) =
        static_cast<f32>(static_cast<s32>(
            reinterpret_cast<nw4r::g3d::ResAnmChr*>(reinterpret_cast<u8*>(sThunderScaleAnms) + off)
                ->ref()
                .numFrame));
  }
  sPressScaleAnm = file.GetResAnmChr(lbl_1_data_24D8);
}

namespace Kart {

void KartScale::getThunderAnmScale(EGG::Vector3f* out, u8 type, f32 frame) {
  nw4r::g3d::ChrAnmResult result;
  nw4r::g3d::ResAnmChr anm = sThunderScaleAnms[type];
  anm.GetAnmResult(&result, 0, frame);
  result.GetScale(out);
}

void KartScale::getPressAnmScale(EGG::Vector3f* out, f32 frame) {
  nw4r::g3d::ChrAnmResult result;
  nw4r::g3d::ResAnmChr anm = sPressScaleAnm;
  anm.GetAnmResult(&result, 0, frame);
  result.GetScale(out);
}

KartScale::KartScale(const KartSettings* settings) {
  reset();
  ShrinkScale* shrink = &mShrink;
  const KartStats* stats = settings->kartParam->stats;
  for (u8 i = 0; i < 4; ++i) {
    shrink->mStartScale[i] = lbl_1_data_24E0[i];
    shrink->mTargetScale[i] = lbl_1_data_24F0[i];
    if (i == 0) {
      shrink->mStartScale[i] = stats->wheelbase;
    } else if (i == 1) {
      shrink->mTargetScale[i] = stats->wheelbase;
    } else if (i == 2) {
      shrink->mTargetScale[i] = stats->megaScale;
    } else if (i == 3) {
      shrink->mStartScale[i] = stats->megaScale;
    }
  }
}

KartScale::ShrinkScale::~ShrinkScale() {}

KartScale::CrushScale::~CrushScale() {}

void KartScale::reset() {
  mShrink.mType = -1;
  mShrink.mScale = EGG::Vector3f(1.0f, 1.0f, 1.0f);
  mShrink.mOffset = lbl_802A4100;
  mShrink.mRate = lbl_802A4100;
  mShrink.mActive = false;
  mShrink.mFrame = sZero.val;

  mCrush.mState = -1;
  mCrush.mActive = false;
  mCrush.mFrame = sZero.val;
  mCrush.mScale = EGG::Vector3f(1.0f, 1.0f, 1.0f);
}

inline void KartScale::ShrinkScale::apply(s32 type) {
  ShrinkScale* s = this;
  s->mType = type;
  f32 start = lbl_1_data_24E0[type];
  f32 end = lbl_1_data_24F0[type];
  f32 target = s->mTargetScale[type];
  s->mRate.x = (target - s->mScale.x) / (end - start);
  s->mRate.y = (target - s->mScale.y) / (end - start);
  s->mRate.z = (target - s->mScale.z) / (end - start);
  s->mOffset.x = s->mScale.x - s->mRate.x * start;
  s->mOffset.y = s->mScale.y - s->mRate.y * start;
  s->mOffset.z = s->mScale.z - s->mRate.z * start;
  s->mFrame = sZero.val;
  s->mActive = true;
}

void KartScale::startShrink(bool inMega) {
  s32 type = (inMega == false) ? 1 : 2;
  mShrink.apply(type);
}

void KartScale::startCrush() {
  mCrush.mState = 0;
  mCrush.mScale.x = 1.0f;
  mCrush.mScale.y = 1.0f;
  mCrush.mScale.z = 1.0f;
  mCrush.mFrame = sZero.val;
  mCrush.mActive = true;
}

void KartScale::endCrush() {
  mCrush.mState = 1;
  f32 crushY = lbl_1_data_24DC;
  mCrush.mScale.x = 1.0f;
  mCrush.mScale.y = crushY;
  mCrush.mScale.z = 1.0f;
  mCrush.mFrame = sZero.val;
  mCrush.mActive = true;
}

void KartScale::applyShrink(s32 type) {
  ShrinkScale* shrink = &mShrink;
  shrink->apply(type);
}

static inline s32 pickEndShrinkType(bool inMega) {
  return (inMega == false) ? 0 : 3;
}

void KartScale::endShrink(bool inMega) {
  mShrink.apply(pickEndShrinkType(inMega));
}

inline void KartScale::ShrinkScale::calc() {
  ShrinkScale* s = this;
  EGG::Vector3f anmScale;
  f32 frame = s->mFrame;
  nw4r::g3d::ChrAnmResult result;
  nw4r::g3d::ResAnmChr anm = sThunderScaleAnms[(u8)s->mType];
  anm.GetAnmResult(&result, 0, frame);
  result.GetScale(&anmScale);

  s->mScale.x = s->mOffset.x + s->mRate.x * anmScale.x;
  s->mScale.y = s->mOffset.y + s->mRate.y * anmScale.y;
  s->mScale.z = s->mOffset.z + s->mRate.z * anmScale.z;

  s->mFrame += 1.0f;
  if (s->mFrame > sThunderScaleFrames[s->mType]) {
    s->mActive = false;
    s->mScale.set(s->mTargetScale[s->mType]);
    s->mOffset.x = s->mOffset.y = s->mOffset.z = sZero.val;
    s->mRate.x = s->mRate.y = s->mRate.z = sZero.val;
  }
}

void KartScale::calc() {
  ShrinkScale* shrink = &mShrink;
  if (mShrink.mActive) {
    shrink->calc();
  }
  if (mCrush.mActive && mCrush.mState != -1) {
    if (mCrush.mState == 0) {
      mCrush.mScale.y -= 0.2f;
      if (clampMinF(mCrush.mScale.y, lbl_1_data_24DC)) {
        mCrush.mActive = false;
      }
    } else {
      getPressAnmScale(&mCrush.mScale, mCrush.mFrame);

      u16 numFrame = sPressScaleAnm.ref().numFrame;
      if (++mCrush.mFrame > static_cast<f32>(static_cast<s32>(numFrame))) {
        mCrush.mActive = false;
      }
    }
  }
}

void KartScale::calcCrush() {
  if (mCrush.mActive && mCrush.mState != -1) {
    if (mCrush.mState == 0) {
      mCrush.mScale.y -= 0.2f;
      if (clampMinF(mCrush.mScale.y, lbl_1_data_24DC)) {
        mCrush.mActive = false;
      }
    } else {
      getPressAnmScale(&mCrush.mScale, mCrush.mFrame);

      u16 numFrame = sPressScaleAnm.ref().numFrame;
      if (++mCrush.mFrame > static_cast<f32>(static_cast<s32>(numFrame))) {
        mCrush.mActive = false;
      }
    }
  }
}

KartScale::~KartScale() {}

} // namespace Kart
