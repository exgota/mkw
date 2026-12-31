// Names and layout informed by Pulsar (MIT License): 3D/Scn/Fog.hpp

#include <rk_types.h>
#include <rvl/gx/gx.h>
#include <kart/RKGeom.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <system/ResourceManager.hpp>

struct EGGFogStub {
  void* mVtable;      // 0x00
  GXColor mColor;     // 0x04
  f32 mStartZ;        // 0x08
  f32 mEndZ;          // 0x0C
  f32 mNearZ;         // 0x10
  f32 mFarZ;          // 0x14
  u32 mFogType;       // 0x18
  u8 mFlags;          // 0x1C
};

namespace nw4r {
namespace g3d {
namespace G3DState {
void LoadFog(int id);
}
} // namespace g3d
} // namespace nw4r

struct BFGEntry {
  u32 mType;            // 0x00
  f32 mStartZ;          // 0x04
  f32 mEndZ;            // 0x08
  GXColor mColor;       // 0x0C
  u16 mHasRange;        // 0x10
  f32 mTransitionSpeed; // 0x14
  u8 _18;               // 0x18
  u8 _19;               // 0x19
};
static_assert(sizeof(BFGEntry) == 0x1c);

struct FogMgrStub {
  u8 _00[0x0c];
  EGGFogStub** mFogs; // 0x0C
};

struct FogCameraStub {
  u8 _00[0x18];
  f32 mNearZ; // 0x18
  f32 mFarZ;  // 0x1C
};

struct FogCameraBuffer {
  virtual void _vf08();
  virtual void _vf0c();
  virtual void _vf10();
  virtual void _vf14();
  virtual void onOutOfBounds(); // vt+0x18

  s32 mSize;             // 0x04
  FogCameraStub** mData; // 0x08

  inline bool checkRange(s32 idx) const { return idx >= 0 && idx < mSize; }
  inline FogCameraStub* get(s32 idx) {
    if (!checkRange(idx)) {
      onOutOfBounds();
    }
    return mData[idx];
  }
};

extern "C" {
extern u32 lbl_1_data_2020;
extern FogCameraBuffer lbl_1_bss_4188;
void fn_1_9E960(f32 t, GXColor& dst, const GXColor& c1, const GXColor& c2);
}

static inline bool clampMaxF(f32& val, f32 maxVal) {
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

class BFGHolder {
public:
  explicit BFGHolder(const BFGEntry* raw);
  virtual ~BFGHolder() {}

  void update(bool isGradual, f32 ratio);
  void copyEntry0();
  void setEntry(u8 idx);

  BFGEntry mEntry;       // 0x04
  u8 mCurIdx;            // 0x20
  u8 mPrevIdx;           // 0x21
  u8 _22[2];             // 0x22
  const BFGEntry* mRaw;  // 0x24
  f32 mRatio;            // 0x28
  f32 mStartZFrom;       // 0x2C
  f32 mEndZFrom;         // 0x30
  GXColor mColorFrom;    // 0x34
};
static_assert(sizeof(BFGHolder) == 0x38);

class FogManager {
public:
  explicit FogManager(FogMgrStub* fogMgr);
  virtual ~FogManager() {}

  void update(s32 idx);
  void apply(s32 idx);
  void loadFog(u16 idx);

  FogMgrStub* mFogMgr;   // 0x04
  BFGHolder** mHolders;  // 0x08
  s32 mHolderCount;      // 0x0C
  f32 mRatio;            // 0x10
  bool mIsGradual;       // 0x14
};
static_assert(sizeof(FogManager) == 0x18);

#pragma opt_common_subs off
BFGHolder::BFGHolder(const BFGEntry* raw) {
  mRaw = nullptr;
  mCurIdx = 0;
  mPrevIdx = 0;
  mRatio = 0.0f;

  if (raw != nullptr) {
    mRaw = raw;
    mCurIdx = 0;
    setEntry(0);
  } else {
    mEntry.mType = 4;
    mEntry.mStartZ = 1000.0f;
    mEntry.mEndZ = 100000.0f;
    const GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
    mEntry.mColor = col;
    mEntry.mHasRange = 0;
  }
}
#pragma opt_common_subs on

void BFGHolder::update(bool isGradual, f32 ratio) {
  bool shouldUpdate = false;
  if (isGradual) {
    mRatio = ratio;
    f32 r = mRatio;
    if (r > 0.0f && r < 1.0f) {
      shouldUpdate = true;
    }
    mCurIdx = 1;
  } else {
    if (mCurIdx != mPrevIdx) {
      f32 zero = 0.0f;
      mStartZFrom = mEntry.mStartZ;
      mEndZFrom = mEntry.mEndZ;
      mColorFrom = mEntry.mColor;
      mRatio = zero;
      mPrevIdx = mCurIdx;
    }
    if (mRatio < 1.0f) {
      shouldUpdate = true;
    }
  }

  if (!shouldUpdate) {
    return;
  }

  if (mRaw == nullptr) {
    return;
  }

  const BFGEntry& prev = mRaw[mPrevIdx];
  const BFGEntry& cur = mRaw[mCurIdx];

  if (isGradual) {
    mStartZFrom = prev.mStartZ;
    mEndZFrom = prev.mEndZ;
    mColorFrom = prev.mColor;
  }

  f32 targetStartZ = cur.mStartZ;
  f32 targetEndZ = cur.mEndZ;
  GXColor targetColor = cur.mColor;
  f32 speed = cur.mTransitionSpeed;

  if (cur.mHasRange == 0) {
    targetStartZ = 500000.0f;
    targetEndZ = 1000000.0f;
    targetColor = mEntry.mColor;
    if (speed == 0.0f) {
      speed = 0.03f;
    }
  }

  if (!isGradual) {
    mRatio += speed;
  }

  bool finished = clampMaxF(mRatio, 1.0f);

  f32 r = mRatio;
  // The compiler only computes the arguments in the original order when this address is a sum.
  u32 startZ = 0;
  startZ += (u32)&mEntry.mStartZ;
  RKGeom::f32_interpolate(r, *(f32*)startZ, mStartZFrom, targetStartZ);
  RKGeom::f32_interpolate(mRatio, mEntry.mEndZ, mEndZFrom, targetEndZ);
  fn_1_9E960(mRatio, mEntry.mColor, mColorFrom, targetColor);

  if (finished) {
    const BFGEntry& e = mRaw[mCurIdx];
    if (!isGradual) {
      mEntry.mType = e.mType;
      mEntry.mHasRange = e.mHasRange;
    }
  }
}

void BFGHolder::copyEntry0() {
  mEntry = *mRaw;
}

void BFGHolder::setEntry(u8 idx) {
  if (mRaw == nullptr) {
    return;
  }
  mEntry = mRaw[idx];
  mCurIdx = idx;
  mPrevIdx = idx;
  mRatio = 1.0f;
}

FogManager::FogManager(FogMgrStub* fogMgr) {
  mFogMgr = fogMgr;
  mRatio = 0.0f;
  mIsGradual = false;

  const BFGEntry* bfg = static_cast<const BFGEntry*>(
      System::ResourceManager::getInstance()->getFile(
          1, "posteffect/posteffect.bfg", nullptr));

  mHolderCount = lbl_1_data_2020;
  mHolders = new BFGHolder*[mHolderCount];
  for (s32 i = 0; i < mHolderCount; i++) {
    mHolders[i] = new BFGHolder(bfg);
  }

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 6) {
    mIsGradual = true;
  }
}

void FogManager::update(s32 idx) {
  if (idx == 0 && mIsGradual) {
    u32 timer = System::RaceManager::spInstance->timer;
    if (timer < 3000) {
      mRatio = 0.0f;
    } else if (timer < 6000) {
      const f32 c = 1.0f / 3000.0f;
      f32 t = ((f32)timer - 3000.0f) * c;
      mRatio = t * t;
    } else {
      mRatio = 1.0f;
    }
  }
  mHolders[(u16)idx]->update(mIsGradual, mRatio);
}

void FogManager::apply(s32 idx) {
  BFGHolder* holder = mHolders[(u16)idx];
  EGGFogStub* fog = mFogMgr->mFogs[0];
  if (holder->mEntry.mHasRange != 0) {
    FogCameraStub* cam = lbl_1_bss_4188.get(idx);
    fog->mFogType = holder->mEntry.mType;
    fog->mStartZ = holder->mEntry.mStartZ;
    fog->mEndZ = holder->mEntry.mEndZ;
    fog->mColor = holder->mEntry.mColor;
    fog->mNearZ = cam->mNearZ;
    fog->mFarZ = cam->mFarZ;
    fog->mFlags |= 1;
  } else {
    fog->mFogType = 0;
    fog->mFlags &= ~1;
  }
}

void FogManager::loadFog(u16 idx) {
  if (mHolders[idx]->mEntry.mHasRange == 0) {
    return;
  }
  nw4r::g3d::G3DState::LoadFog(0);
}

