// Names and layout informed by Pulsar (MIT License), 3D/Scn/ScnMgr.hpp.
#include <model/ScnMgr.hpp>
#include <rk_types.h>

class CameraPostEffectMgr;

struct PostEffectSub {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void apply(void* a, void* b, f32 rate); // 0x1c
};

struct PostEffectHolder {
  u8 _00[0x14];
  PostEffectSub mSub; // 0x14
};

static inline bool stepClamp(f32& val, f32 step, f32 maxVal) {
  val += step;
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

class CameraPostEffectEntry {
public:
  CameraPostEffectEntry(CameraPostEffectMgr* mgr);
  virtual ~CameraPostEffectEntry();

  void setImmediate(u8 idx);
  void calc();
  void draw();

  u8 mCurIdx;                // 0x04
  u8 mTargetIdx;             // 0x05
  f32 mRate;                 // 0x08
  CameraPostEffectMgr* mMgr; // 0x0C
  bool mActive;              // 0x10
  bool mDone;                // 0x11
};

class CameraPostEffectMgr {
public:
  CameraPostEffectMgr(ScnMgr* scnMgr);
  virtual ~CameraPostEffectMgr();

  void calcEntry(s32 idx);
  void drawSub(const CameraPostEffectEntry* e);

  ScnMgr* mScnMgr;                  // 0x04
  void* mParams[4];                 // 0x08
  CameraPostEffectEntry** mEntries; // 0x18
  PostEffectHolder* mPostEffect;    // 0x1C
  f32 mStep;                        // 0x20
  s32 mCount;                       // 0x24
};

inline void CameraPostEffectMgr::drawSub(const CameraPostEffectEntry* e) {
  void* target = mParams[e->mTargetIdx];
  if (target == nullptr) return;
  void* cur = mParams[e->mCurIdx];
  if (cur != nullptr) {
    mPostEffect->mSub.apply(cur, target, e->mRate);
  }
}

CameraPostEffectEntry::CameraPostEffectEntry(CameraPostEffectMgr* mgr)
    : mCurIdx(0), mTargetIdx(0), mRate(0.0f), mMgr(mgr), mActive(false), mDone(false) {}

void CameraPostEffectEntry::setImmediate(u8 idx) {
  mTargetIdx = idx;
  mCurIdx = idx;
  mRate = 1.0f;
  mActive = true;
  mDone = true;
}

void CameraPostEffectEntry::calc() {
  if (mTargetIdx == mCurIdx) return;
  if (mDone) {
    mActive = false;
    mDone = false;
    mCurIdx = mTargetIdx;
    mRate = 0.0f;
    return;
  }
  mActive = true;
  mDone = stepClamp(mRate, mMgr->mStep, 1.0f);
}

void CameraPostEffectEntry::draw() {
  if (lbl_1_data_2020 < 2 && !mActive) return;
  mMgr->drawSub(this);
}

CameraPostEffectMgr::CameraPostEffectMgr(ScnMgr* scnMgr) : mScnMgr(scnMgr), mStep(0.05f) {
  mParams[0] = nullptr;
  mParams[1] = nullptr;
  mParams[2] = nullptr;
  mParams[3] = nullptr;
  mPostEffect = static_cast<PostEffectHolder*>(scnMgr->mRenderer->mDrawPaths[4]);
  mCount = lbl_1_data_2020;
  mEntries = new CameraPostEffectEntry*[mCount];
  for (s32 i = 0; i < mCount; i++) {
    mEntries[i] = new CameraPostEffectEntry(this);
  }
}

void CameraPostEffectMgr::calcEntry(s32 idx) {
  CameraPostEffectEntry* e = mEntries[idx];
  if (e->mTargetIdx == e->mCurIdx) return;
  if (e->mDone) {
    e->mActive = false;
    e->mDone = false;
    e->mCurIdx = e->mTargetIdx;
    e->mRate = 0.0f;
    return;
  }
  e->mActive = true;
  e->mDone = stepClamp(e->mRate, e->mMgr->mStep, 1.0f);
}

CameraPostEffectMgr::~CameraPostEffectMgr() {}

CameraPostEffectEntry::~CameraPostEffectEntry() {}

extern "C" void fn_1_914AC() {}
