#pragma explicit_zero_data on
extern "C" {
void calc__Q23EGG14SimpleAudioMgrFv();
void __dt__Q23EGG11ExpAudioMgrFv();
void ExpAudioMgr_initialize();
void ExpAudioMgr_openArchive();
void ExpAudioMgr_setupMemoryArchive_8021167C();
void ExpAudioMgr_closeArchive();
void SoundHeapMgr_getCurrentLevel_8021174C();
void SoundHeapMgr_saveState_802117A0();
void ExpAudioMgr_loadState();
void ExpAudioMgr_setupMemoryArchive_8021198C();
void ExpAudioMgr_loadState_thunk();
void SimpleAudioMgr_calc();
void SimpleAudioMgr_loadGroup_thunk_802119BC();
void SimpleAudioMgr_loadGroup_thunk_802119C4();
void SimpleAudioMgr_loadGroup_thunk_802119CC();
void ExpAudioMgr_closeArchive_thunk();
void ExpAudioMgr_setupMemoryArchive_thunk_802119DC();
void ExpAudioMgr_setupMemoryArchive_thunk_802119E4();
void SimpleAudioMgr_openMemoryArchive_thunk();
void SimpleAudioMgr_openNANDArchive_thunk();
void SimpleAudioMgr_openDVDArchive_thunk();
void ExpAudioMgr_openArchive_thunk();
void ExpAudioMgr_destroy_thunk();
void SimpleAudioMgr_openDVDArchive();
void SimpleAudioMgr_openNANDArchive();
void SimpleAudioMgr_openMemoryArchive();
void SimpleAudioMgr_loadGroup_80213644();
void SimpleAudioMgr_loadGroup_8021364C();
void SimpleAudioMgr_loadGroup_80213654();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void* lbl_802A2790[44] __attribute__((aligned(8))) = {0, 0, (void*)ExpAudioMgr_initialize, (void*)calc__Q23EGG14SimpleAudioMgrFv, 0, 0, (void*)ExpAudioMgr_loadState_thunk, (void*)SoundHeapMgr_getCurrentLevel_8021174C, (void*)SoundHeapMgr_saveState_802117A0, 0, 0, (void*)ExpAudioMgr_destroy_thunk, (void*)ExpAudioMgr_openArchive_thunk, (void*)SimpleAudioMgr_openDVDArchive_thunk, (void*)SimpleAudioMgr_openNANDArchive_thunk, (void*)SimpleAudioMgr_openMemoryArchive_thunk, (void*)ExpAudioMgr_setupMemoryArchive_thunk_802119DC, (void*)ExpAudioMgr_setupMemoryArchive_thunk_802119E4, (void*)ExpAudioMgr_closeArchive_thunk, (void*)SimpleAudioMgr_loadGroup_thunk_802119BC, (void*)SimpleAudioMgr_loadGroup_thunk_802119C4, (void*)SimpleAudioMgr_loadGroup_thunk_802119CC, (void*)SimpleAudioMgr_calc, (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl, (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi, (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc, (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl, (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi, (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc, (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl, (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi, (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc, (void*)__dt__Q23EGG11ExpAudioMgrFv, (void*)SimpleAudioMgr_openDVDArchive, (void*)SimpleAudioMgr_openNANDArchive, (void*)SimpleAudioMgr_openMemoryArchive, (void*)ExpAudioMgr_setupMemoryArchive_8021167C, (void*)ExpAudioMgr_closeArchive, (void*)SimpleAudioMgr_loadGroup_80213644, (void*)SimpleAudioMgr_loadGroup_8021364C, (void*)SimpleAudioMgr_loadGroup_80213654, (void*)ExpAudioMgr_openArchive, (void*)ExpAudioMgr_setupMemoryArchive_8021198C, (void*)ExpAudioMgr_loadState};
}
#pragma explicit_zero_data reset

#include <egg/core/eggExpHeap.hpp>
#include <egg/core/eggHeap.hpp>
#include <rvl/os/os.h>

extern "C" void OSReport(const char*, ...);

namespace nw4r {
namespace snd {

class SoundHeap {
public:
  void* Alloc(u32 size, void (*callback)(void*, u32, void*), void* arg);
};

enum AuxBus {
  AUX_A = 0,
  AUX_B = 1,
  AUX_C = 2,
  AUX_BUS_NUM = 3,
};

class FxBase {
public:
  virtual ~FxBase();
  virtual bool StartUp();
  virtual void Shutdown();
  virtual void UpdateBuffer(int, void**, u32, int, f32, int);
  virtual void OnChangeOutputMode();
  virtual bool AssignWorkBuffer(void*, u32);
  virtual void ReleaseWorkBuffer();
  u8 _04[0x18];
};

namespace detail {

class AxManager {
public:
  static AxManager& GetInstance();
  bool AppendEffect(AuxBus bus, FxBase* pFx);
  void ClearEffect(AuxBus bus, int frame);
};

struct FxReverbHiParam {
  f32 preDelayTime;
  f32 fusedTime;
  f32 coloration;
  f32 damping;
  f32 crossTalk;
  f32 outGain;
  u32 earlyMode;
  f32 preDelayTimeMax;
  u32 fusedMode;
  f32 earlyGain;
  f32 fusedGain;

  FxReverbHiParam()
      : preDelayTime(0.02f),
        fusedTime(3.0f),
        coloration(0.6f),
        damping(0.4f),
        crossTalk(0.1f),
        outGain(1.0f),
        earlyMode(5),
        preDelayTimeMax(0.02f),
        fusedMode(0),
        earlyGain(0.0f),
        fusedGain(1.0f) {}
};

struct FxReverbStdParam {
  f32 preDelayTime;
  f32 fusedTime;
  f32 coloration;
  f32 damping;
  f32 outGain;
  u32 earlyMode;
  f32 preDelayTimeMax;
  u32 fusedMode;
  f32 earlyGain;
  f32 fusedGain;

  FxReverbStdParam()
      : preDelayTime(0.02f),
        fusedTime(3.0f),
        coloration(0.6f),
        damping(0.4f),
        outGain(1.0f),
        earlyMode(5),
        preDelayTimeMax(0.02f),
        fusedMode(0),
        earlyGain(0.0f),
        fusedGain(1.0f) {}
};

struct FxChorusParam {
  f32 delayTime;
  f32 depth;
  f32 rate;
  f32 delayTimeMax;
  f32 outGain;

  FxChorusParam()
      : delayTime(10.0f),
        depth(0.5f),
        rate(1.0f),
        delayTimeMax(0.0f),
        outGain(1.0f) {}
};

struct FxDelayParam {
  f32 delay;
  f32 feedback;
  f32 outGain;
  f32 delayMax;
  f32 outGain2;

  FxDelayParam()
      : delay(160.0f),
        feedback(0.4f),
        outGain(1.0f),
        delayMax(160.0f),
        outGain2(1.0f) {}
};

} // namespace detail

class FxReverbHi : public FxBase {
public:
  u8 _1c[0x18c - 0x1c];
  FxReverbHi();
  bool SetParam(const detail::FxReverbHiParam& rParam);
  u32 GetRequiredMemSize();
};

class FxReverbHiDpl2 : public FxBase {
public:
  u8 _1c[0x308 - 0x1c];
  FxReverbHiDpl2();
  bool SetParam(const detail::FxReverbHiParam& rParam);
  u32 GetRequiredMemSize();
};

class FxReverbStd : public FxBase {
public:
  u8 _1c[0x128 - 0x1c];
  FxReverbStd();
  bool SetParam(const detail::FxReverbStdParam& rParam);
  u32 GetRequiredMemSize();
};

class FxReverbStdDpl2 : public FxBase {
public:
  u8 _1c[0x230 - 0x1c];
  FxReverbStdDpl2();
  bool SetParam(const detail::FxReverbStdParam& rParam);
  u32 GetRequiredMemSize();
};

class FxChorus : public FxBase {
public:
  u8 _1c[0xcc - 0x1c];
  FxChorus();
  bool SetParam(const detail::FxChorusParam& rParam);
  u32 GetRequiredMemSize();
};

class FxChorusDpl2 : public FxBase {
public:
  u8 _1c[0x184 - 0x1c];
  FxChorusDpl2();
  bool SetParam(const detail::FxChorusParam& rParam);
  u32 GetRequiredMemSize();
};

class FxDelay : public FxBase {
public:
  u8 _1c[0x84 - 0x1c];
  FxDelay();
  bool SetParam(const detail::FxDelayParam& rParam);
  u32 GetRequiredMemSize();
};

class FxDelayDpl2 : public FxBase {
public:
  u8 _1c[0xe8 - 0x1c];
  FxDelayDpl2();
  bool SetParam(const detail::FxDelayParam& rParam);
  u32 GetRequiredMemSize();
};

} // namespace snd
} // namespace nw4r

namespace EGG {

class AudioFx {
public:
  enum FxType {
    TYPE_AXFX_NONE = 0,
    TYPE_AXFX_REVERBHI = 1,
    TYPE_AXFX_REVERBHI_DPL2 = 2,
    TYPE_AXFX_REVERBSTD = 3,
    TYPE_AXFX_REVERBSTD_DPL2 = 4,
    TYPE_AXFX_CHORUS = 5,
    TYPE_AXFX_CHORUS_DPL2 = 6,
    TYPE_AXFX_DELAY = 7,
    TYPE_AXFX_DELAY_DPL2 = 8,
  };

  nw4r::snd::FxBase* mFxBase; // 0x00
  nw4r::snd::AuxBus mAuxBus;  // 0x04
  const void* mParam;         // 0x08
  u32 mType;                  // 0x0c
  ExpHeap* mHeap;             // 0x10
  u8* mWorkBuffer;            // 0x14

  AudioFx();
  ~AudioFx();

  void init(nw4r::snd::AuxBus bus, void* pHeapBuffer, u32 heapSize) {
    if (heapSize > 0) {
      mHeap = ExpHeap::create(pHeapBuffer, heapSize, 0);
    }
    mAuxBus = bus;
  }

  bool create(u32 fxType, const void* pParam);
  bool destroy(int fade);

  template <class TFx, class TParam>
  bool createFx(TFx*, const void* pParam, u32 type);
};

AudioFx::AudioFx() : mFxBase(nullptr), mType(TYPE_AXFX_NONE), mHeap(nullptr) {}

AudioFx::~AudioFx() {
  destroy(0);
  mHeap->destroy();
}

bool AudioFx::create(u32 fxType, const void* pParam) {
  bool ret;
  switch (fxType) {
  case TYPE_AXFX_REVERBHI:
    ret = createFx<nw4r::snd::FxReverbHi, nw4r::snd::detail::FxReverbHiParam>(
        nullptr, pParam, fxType);
    break;
  case TYPE_AXFX_REVERBHI_DPL2:
    ret = createFx<nw4r::snd::FxReverbHiDpl2,
                   nw4r::snd::detail::FxReverbHiParam>(nullptr, pParam, fxType);
    break;
  case TYPE_AXFX_REVERBSTD:
    ret = createFx<nw4r::snd::FxReverbStd,
                   nw4r::snd::detail::FxReverbStdParam>(nullptr, pParam,
                                                        fxType);
    break;
  case TYPE_AXFX_REVERBSTD_DPL2:
    ret = createFx<nw4r::snd::FxReverbStdDpl2,
                   nw4r::snd::detail::FxReverbStdParam>(nullptr, pParam,
                                                        fxType);
    break;
  case TYPE_AXFX_CHORUS:
    ret = createFx<nw4r::snd::FxChorus, nw4r::snd::detail::FxChorusParam>(
        nullptr, pParam, fxType);
    break;
  case TYPE_AXFX_CHORUS_DPL2:
    ret = createFx<nw4r::snd::FxChorusDpl2, nw4r::snd::detail::FxChorusParam>(
        nullptr, pParam, fxType);
    break;
  case TYPE_AXFX_DELAY:
    ret = createFx<nw4r::snd::FxDelay, nw4r::snd::detail::FxDelayParam>(
        nullptr, pParam, fxType);
    break;
  case TYPE_AXFX_DELAY_DPL2:
    ret = createFx<nw4r::snd::FxDelayDpl2, nw4r::snd::detail::FxDelayParam>(
        nullptr, pParam, fxType);
    break;
  default:
    destroy(0);
    ret = false;
    break;
  }
  return ret;
}

bool AudioFx::destroy(int fade) {
  if (mFxBase != nullptr) {
    nw4r::snd::detail::AxManager::GetInstance().ClearEffect(mAuxBus, fade);

    if (mHeap != nullptr) {
      if (mWorkBuffer != nullptr) {
        mHeap->free(mWorkBuffer);
      }

      mWorkBuffer = nullptr;
      delete mFxBase;
    }

    mFxBase = nullptr;
    mType = TYPE_AXFX_NONE;
    return true;
  }
  return false;
}

class AudioFxMgr {
public:
  struct AudioFxMgrArg {
    u32 heapSize[nw4r::snd::AUX_BUS_NUM];
  };

  AudioFx mAudioFx[nw4r::snd::AUX_BUS_NUM];

  AudioFxMgr();
  ~AudioFxMgr();

  bool initializeFx(nw4r::snd::SoundHeap* pHeap, AudioFxMgrArg* pArg);

  static nw4r::snd::detail::FxReverbHiParam sDefaultFxReverbHi;
  static nw4r::snd::detail::FxReverbHiParam sDefaultFxReverbHiDpl2;
  static nw4r::snd::detail::FxReverbStdParam sDefaultFxReverbStd;
  static nw4r::snd::detail::FxReverbStdParam sDefaultFxReverbStdDpl2;
  static nw4r::snd::detail::FxChorusParam sDefaultFxChorus;
  static nw4r::snd::detail::FxChorusParam sDefaultFxChorusDpl2;
  static nw4r::snd::detail::FxDelayParam sDefaultFxDelay;
  static nw4r::snd::detail::FxDelayParam sDefaultFxDelayDpl2;
};

nw4r::snd::detail::FxReverbHiParam AudioFxMgr::sDefaultFxReverbHi;
nw4r::snd::detail::FxReverbHiParam AudioFxMgr::sDefaultFxReverbHiDpl2;
nw4r::snd::detail::FxReverbStdParam AudioFxMgr::sDefaultFxReverbStd;
nw4r::snd::detail::FxReverbStdParam AudioFxMgr::sDefaultFxReverbStdDpl2;
nw4r::snd::detail::FxChorusParam AudioFxMgr::sDefaultFxChorus;
nw4r::snd::detail::FxChorusParam AudioFxMgr::sDefaultFxChorusDpl2;
nw4r::snd::detail::FxDelayParam AudioFxMgr::sDefaultFxDelay;
nw4r::snd::detail::FxDelayParam AudioFxMgr::sDefaultFxDelayDpl2;

AudioFxMgr::AudioFxMgr() {
  OSReport("%d\n", 20071023);
}

AudioFxMgr::~AudioFxMgr() {}

bool AudioFxMgr::initializeFx(nw4r::snd::SoundHeap* pHeap,
                              AudioFxMgrArg* pArg) {
  for (int i = 0; i < nw4r::snd::AUX_BUS_NUM; i++) {
    if (pArg->heapSize[i] == 0) {
      continue;
    }

    void* pHeapBuffer = pHeap->Alloc(pArg->heapSize[i], nullptr, nullptr);
    if (pHeapBuffer == nullptr) {
      return false;
    }

    mAudioFx[i].init(static_cast<nw4r::snd::AuxBus>(i), pHeapBuffer,
                     pArg->heapSize[i]);
  }

  return true;
}

extern "C" bool AudioFxMgr_createFxReverb(AudioFxMgr* self, nw4r::snd::AuxBus bus,
                            const void* pParam) {
  return self->mAudioFx[bus].create(AudioFx::TYPE_AXFX_REVERBSTD_DPL2, pParam);
}

extern "C" void AudioFxMgr_clearFx(AudioFxMgr* self, nw4r::snd::AuxBus bus, int fade) {
  self->mAudioFx[bus].destroy(fade);
}

template <class TFx, class TParam>
bool AudioFx::createFx(TFx*, const void* pParam, u32 type) {
  destroy(0);

  if (mHeap == nullptr) {
    return false;
  }

  TFx* pFx = new (mHeap, 4) TFx();
  mFxBase = pFx;

  if (!pFx->SetParam(*static_cast<const TParam*>(pParam))) {
    return false;
  }

  mParam = pParam;

  u32 workBufferSize = pFx->GetRequiredMemSize();
  mWorkBuffer = new (mHeap, 4) u8[workBufferSize];

  if (mWorkBuffer != nullptr) {
    for (int i = 0; i < workBufferSize; i++) {
      mWorkBuffer[i] = 0;
    }

    pFx->AssignWorkBuffer(mWorkBuffer, workBufferSize);
    mType = type;

    return nw4r::snd::detail::AxManager::GetInstance().AppendEffect(mAuxBus,
                                                                    pFx);
  } else {
    delete mFxBase;
    mFxBase = nullptr;
    return false;
  }
}

} // namespace EGG
