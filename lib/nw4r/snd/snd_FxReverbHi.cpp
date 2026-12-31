#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

extern "C" {
BOOL AXFXReverbHiExpSettingsUpdate(AXFX_REVERBHI_EXP *fx);
}

namespace nw4r {
namespace snd {

namespace detail {
struct FxReverbHiParam {
    f32 preDelayTime;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 crossTalk;
    f32 outGain;
    int earlyMode;
    f32 preDelayTimeMax;
    int fusedMode;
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
} // namespace detail

class FxReverbHi : public FxBase {
public:
    FxReverbHi();

    virtual ~FxReverbHi() {
        Shutdown();
        ReleaseWorkBuffer();
    }

    virtual bool StartUp() override;
    virtual void Shutdown() override;
    virtual void UpdateBuffer(
        int channels, void **ppBuffer, u32 size, SampleFormat format, f32 sampleRate,
        OutputMode mode
    ) override;
    virtual bool AssignWorkBuffer(void *pBuffer, u32 size);
    virtual void ReleaseWorkBuffer();

    u32 GetRequiredMemSize();
    bool SetParam(const detail::FxReverbHiParam &rParam);

private:
    u8 mIsActive;
    detail::AxfxImpl mImpl;
    detail::FxReverbHiParam mParam;
    AXFX_REVERBHI_EXP mAxfxParam;
};

FxReverbHi::FxReverbHi() : mIsActive(0) {
    detail::FxReverbHiParam p;
    SetParam(p);
}

u32 FxReverbHi::GetRequiredMemSize() {
    return ut::RoundUp(AXFXReverbHiExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxReverbHi::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxReverbHi::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxReverbHi::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mImpl.HookAlloc(&allocHook, &freeHook);
    BOOL success = AXFXReverbHiExpInit(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);

    (void)AXFXReverbHiExpGetMemSize(&mAxfxParam);

    mIsActive = 1;
    return success;
}

void FxReverbHi::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);
    AXFXReverbHiExpShutdown(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxReverbHi::SetParam(const detail::FxReverbHiParam &rParam) {
    mParam = rParam;

    f32 f1 = ut::Max(rParam.preDelayTimeMax, 0.0f);
    bool b = f1 != mAxfxParam.preDelayTimeMax;

    mAxfxParam.earlyMode = rParam.earlyMode;
    mAxfxParam.preDelayTimeMax = f1;
    mAxfxParam.preDelayTime = ut::Clamp(rParam.preDelayTime, 0.0f, rParam.preDelayTimeMax);
    mAxfxParam.fusedMode = rParam.fusedMode;
    mAxfxParam.fusedTime = ut::Max(rParam.fusedTime, 0.0f);
    mAxfxParam.coloration = ut::Clamp(rParam.coloration, 0.0f, 1.0f);
    mAxfxParam.damping = ut::Clamp(rParam.damping, 0.0f, 1.0f);
    mAxfxParam.crosstalk = ut::Clamp(rParam.crossTalk, 0.0f, 1.0f);
    mAxfxParam.earlyGain = ut::Clamp(rParam.earlyGain, 0.0f, 1.0f);
    mAxfxParam.fusedGain = ut::Clamp(rParam.fusedGain, 0.0f, 1.0f);
    mAxfxParam.outGain = ut::Clamp(rParam.outGain, 0.0f, 1.0f);

    mAxfxParam.busIn = NULL;
    mAxfxParam.busOut = NULL;
    mAxfxParam.sendGain = 0.0f;

    if (!mIsActive) {
        return true;
    }

    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    BOOL success;
    if (b) {
        mImpl.HookAlloc(&allocHook, &freeHook);
        success = AXFXReverbHiExpSettings(&mAxfxParam);
        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        success = AXFXReverbHiExpSettingsUpdate(&mAxfxParam);
    }

    return success;
}

void FxReverbHi::UpdateBuffer(
    int channels, void **ppBuffer, u32 size, SampleFormat sampleFormat, f32 sampleRate, OutputMode outputMode
) {
    if (!mIsActive) {
        return;
    }

    if (outputMode == OUTPUT_MODE_DPL2) {
        return;
    }

    AXFX_BUFFERUPDATE update;
    update.left = static_cast<s32 *>(ppBuffer[0]);
    update.right = static_cast<s32 *>(ppBuffer[1]);
    update.surround = static_cast<s32 *>(ppBuffer[2]);
    AXFXReverbHiExpCallback(&update, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
