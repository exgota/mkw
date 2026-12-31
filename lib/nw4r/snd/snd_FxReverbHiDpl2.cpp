#include "nw4r/snd/snd_AxManager.h"
#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

extern "C" {
BOOL AXFXReverbHiExpSettingsUpdate(AXFX_REVERBHI_EXP *fx);
BOOL AXFXReverbHiExpSettingsUpdateDpl2(AXFX_REVERBHI_EXP_DPL2 *fx);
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

class FxReverbHiDpl2 : public FxBase {
public:
    FxReverbHiDpl2();

    virtual ~FxReverbHiDpl2() {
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

    void OnChangeOutputMode() override;

private:
    u8 mIsActive;
    int mOutputMode;
    detail::AxfxImpl mImpl;
    detail::FxReverbHiParam mParam;
    AXFX_REVERBHI_EXP mAxfxParam;
    AXFX_REVERBHI_EXP_DPL2 mAxfxParamDpl;
};

FxReverbHiDpl2::FxReverbHiDpl2() : mIsActive(0) {
    detail::FxReverbHiParam p;
    SetParam(p);
}

u32 FxReverbHiDpl2::GetRequiredMemSize() {
    return ut::Max(
        ut::RoundUp(AXFXReverbHiExpGetMemSizeDpl2(&mAxfxParamDpl) + detail::AxfxImpl::HEAP_SIZE_MIN, 32),
        ut::RoundUp(AXFXReverbHiExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32)
    );
}

bool FxReverbHiDpl2::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxReverbHiDpl2::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxReverbHiDpl2::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    BOOL success;
    switch (detail::AxManager::GetInstance().GetOutputMode()) {
        case OUTPUT_MODE_DPL2: {
            mOutputMode = 1;

            mImpl.HookAlloc(&allocHook, &freeHook);
            success = AXFXReverbHiExpInitDpl2(&mAxfxParamDpl);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXReverbHiExpGetMemSizeDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            mOutputMode = 0;

            mImpl.HookAlloc(&allocHook, &freeHook);
            success = AXFXReverbHiExpInit(&mAxfxParam);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXReverbHiExpGetMemSize(&mAxfxParam);
            break;
        }
    }

    mIsActive = 1;
    return success;
}

void FxReverbHiDpl2::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);

    switch (mOutputMode) {
        case 1: {
            AXFXReverbHiExpShutdownDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            AXFXReverbHiExpShutdown(&mAxfxParam);
            break;
        }
    }
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxReverbHiDpl2::SetParam(const detail::FxReverbHiParam &rParam) {
    mParam = rParam;

    f32 f1 = ut::Max(rParam.preDelayTimeMax, 0.0f);
    bool b = f1 != mAxfxParam.preDelayTimeMax;

    mAxfxParam.earlyMode = mAxfxParamDpl.earlyMode = rParam.earlyMode;
    mAxfxParam.preDelayTimeMax = mAxfxParamDpl.preDelayTimeMax = f1;

    mAxfxParam.preDelayTime = mAxfxParamDpl.preDelayTime = ut::Clamp(rParam.preDelayTime, 0.0f, rParam.preDelayTimeMax);
    mAxfxParam.fusedMode = mAxfxParamDpl.fusedMode = rParam.fusedMode;
    mAxfxParam.fusedTime = mAxfxParamDpl.fusedTime = ut::Max(rParam.fusedTime, 0.0f);
    mAxfxParam.coloration = mAxfxParamDpl.coloration = ut::Clamp(rParam.coloration, 0.0f, 1.0f);
    mAxfxParam.damping = mAxfxParamDpl.damping = ut::Clamp(rParam.damping, 0.0f, 1.0f);
    mAxfxParam.crosstalk = mAxfxParamDpl.crosstalk = ut::Clamp(rParam.crossTalk, 0.0f, 1.0f);
    mAxfxParam.earlyGain = mAxfxParamDpl.earlyGain = ut::Clamp(rParam.earlyGain, 0.0f, 1.0f);
    mAxfxParam.fusedGain = mAxfxParamDpl.fusedGain = ut::Clamp(rParam.fusedGain, 0.0f, 1.0f);
    mAxfxParam.outGain = mAxfxParamDpl.outGain = ut::Clamp(rParam.outGain, 0.0f, 1.0f);

    mAxfxParam.busIn = NULL;
    mAxfxParam.busOut = NULL;
    mAxfxParam.sendGain = 0.0f;

    mAxfxParamDpl.busIn = NULL;
    mAxfxParamDpl.busOut = NULL;
    mAxfxParamDpl.sendGain = 0.0f;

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
        switch (mOutputMode) {
            case 1:  success = AXFXReverbHiExpSettingsDpl2(&mAxfxParamDpl); break;
            default: success = AXFXReverbHiExpSettings(&mAxfxParam); break;
        }

        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        switch (mOutputMode) {
            case 1:  success = AXFXReverbHiExpSettingsUpdateDpl2(&mAxfxParamDpl); break;
            default: success = AXFXReverbHiExpSettingsUpdate(&mAxfxParam); break;
        }
    }

    return success;
}

void FxReverbHiDpl2::UpdateBuffer(
    int channels, void **ppBuffer, u32 size, SampleFormat sampleFormat, f32 sampleRate, OutputMode outputMode
) {
    if (!mIsActive) {
        return;
    }

    if ((outputMode == OUTPUT_MODE_DPL2) != mOutputMode) {
        return;
    }

    switch (mOutputMode) {
        case 1: {
            AXFX_BUFFERUPDATE_DPL2 update;
            update.left = static_cast<s32 *>(ppBuffer[AX_DPL2_L]);
            update.right = static_cast<s32 *>(ppBuffer[AX_DPL2_R]);
            update.left_surround = static_cast<s32 *>(ppBuffer[AX_DPL2_LS]);
            update.right_surround = static_cast<s32 *>(ppBuffer[AX_DPL2_RS]);
            AXFXReverbHiExpCallbackDpl2(&update, &mAxfxParamDpl);
            break;
        }
        default: {
            AXFX_BUFFERUPDATE update;
            update.left = static_cast<s32 *>(ppBuffer[0]);
            update.right = static_cast<s32 *>(ppBuffer[1]);
            update.surround = static_cast<s32 *>(ppBuffer[2]);
            AXFXReverbHiExpCallback(&update, &mAxfxParam);
            break;
        }
    }
}

void FxReverbHiDpl2::OnChangeOutputMode() {
    if (mOutputMode != (detail::AxManager::GetInstance().GetOutputMode() == OUTPUT_MODE_DPL2)) {
        Shutdown();
        StartUp();
    }
}

} // namespace snd
} // namespace nw4r
