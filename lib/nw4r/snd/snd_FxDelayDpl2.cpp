#include "nw4r/snd/snd_AxManager.h"
#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

extern "C" {
typedef struct AXFX_DELAY_EXP {
    u8 _0x00[0x38];
    f32 maxDelay;
    f32 delay;
    f32 feedback;
    f32 lpf;
    struct AXFX_BUS *busIn;
    struct AXFX_BUS *busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_DELAY_EXP;

typedef struct AXFX_DELAY_EXP_DPL2 {
    u8 _0x00[0x40];
    f32 maxDelay;
    f32 delay;
    f32 feedback;
    f32 lpf;
    struct AXFX_BUS *busIn;
    struct AXFX_BUS *busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_DELAY_EXP_DPL2;

u32 AXFXDelayExpGetMemSize(const AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpInit(AXFX_DELAY_EXP *fx);
void AXFXDelayExpShutdown(AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpSettings(AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpSettingsUpdate(AXFX_DELAY_EXP *fx);
void AXFXDelayExpCallback(struct AXFX_BUFFERUPDATE *update, AXFX_DELAY_EXP *fx);

u32 AXFXDelayExpGetMemSizeDpl2(const AXFX_DELAY_EXP_DPL2 *fx);
BOOL AXFXDelayExpInitDpl2(AXFX_DELAY_EXP_DPL2 *fx);
void AXFXDelayExpShutdownDpl2(AXFX_DELAY_EXP_DPL2 *fx);
BOOL AXFXDelayExpSettingsDpl2(AXFX_DELAY_EXP_DPL2 *fx);
BOOL AXFXDelayExpSettingsUpdateDpl2(AXFX_DELAY_EXP_DPL2 *fx);
void AXFXDelayExpCallbackDpl2(struct AXFX_BUFFERUPDATE_DPL2 *update, AXFX_DELAY_EXP_DPL2 *fx);
}

namespace nw4r {
namespace snd {

namespace detail {
struct FxDelayParam {
    f32 delay;
    f32 feedback;
    f32 outGain;
    f32 maxDelay;
    f32 lpf;

    FxDelayParam()
        : delay(160.0f),
          feedback(0.4f),
          outGain(1.0f),
          maxDelay(160.0f),
          lpf(1.0f) {}
};
} // namespace detail

class FxDelayDpl2 : public FxBase {
public:
    FxDelayDpl2();

    virtual ~FxDelayDpl2() {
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
    bool SetParam(const detail::FxDelayParam &rParam);

    void OnChangeOutputMode() override;

private:
    u8 mIsActive;
    int mOutputMode;
    detail::AxfxImpl mImpl;
    detail::FxDelayParam mParam;
    AXFX_DELAY_EXP mAxfxParam;
    AXFX_DELAY_EXP_DPL2 mAxfxParamDpl;
};

FxDelayDpl2::FxDelayDpl2() : mIsActive(0) {
    detail::FxDelayParam p;
    SetParam(p);
}

u32 FxDelayDpl2::GetRequiredMemSize() {
    return ut::Max(
        ut::RoundUp(AXFXDelayExpGetMemSizeDpl2(&mAxfxParamDpl) + detail::AxfxImpl::HEAP_SIZE_MIN, 32),
        ut::RoundUp(AXFXDelayExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32)
    );
}

bool FxDelayDpl2::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxDelayDpl2::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxDelayDpl2::StartUp() {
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
            success = AXFXDelayExpInitDpl2(&mAxfxParamDpl);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXDelayExpGetMemSizeDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            mOutputMode = 0;

            mImpl.HookAlloc(&allocHook, &freeHook);
            success = AXFXDelayExpInit(&mAxfxParam);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXDelayExpGetMemSize(&mAxfxParam);
            break;
        }
    }

    mIsActive = 1;
    return success;
}

void FxDelayDpl2::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);

    switch (mOutputMode) {
        case 1: {
            AXFXDelayExpShutdownDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            AXFXDelayExpShutdown(&mAxfxParam);
            break;
        }
    }
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxDelayDpl2::SetParam(const detail::FxDelayParam &rParam) {
    mParam = rParam;

    f32 f1 = ut::Max(rParam.maxDelay, 0.04f);
    bool b = f1 != mAxfxParam.maxDelay;

    mAxfxParam.maxDelay = mAxfxParamDpl.maxDelay = f1;
    mAxfxParam.delay = mAxfxParamDpl.delay = ut::Clamp(rParam.delay, 0.04f, rParam.maxDelay);
    mAxfxParam.feedback = mAxfxParamDpl.feedback = ut::Clamp(rParam.feedback, 0.0f, 0.99f);
    mAxfxParam.lpf = mAxfxParamDpl.lpf = ut::Clamp(rParam.lpf, 0.0f, 1.0f);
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
            case 1:  success = AXFXDelayExpSettingsDpl2(&mAxfxParamDpl); break;
            default: success = AXFXDelayExpSettings(&mAxfxParam); break;
        }

        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        switch (mOutputMode) {
            case 1:  success = AXFXDelayExpSettingsUpdateDpl2(&mAxfxParamDpl); break;
            default: success = AXFXDelayExpSettingsUpdate(&mAxfxParam); break;
        }
    }

    return success;
}

void FxDelayDpl2::UpdateBuffer(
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
            AXFXDelayExpCallbackDpl2(&update, &mAxfxParamDpl);
            break;
        }
        default: {
            AXFX_BUFFERUPDATE update;
            update.left = static_cast<s32 *>(ppBuffer[0]);
            update.right = static_cast<s32 *>(ppBuffer[1]);
            update.surround = static_cast<s32 *>(ppBuffer[2]);
            AXFXDelayExpCallback(&update, &mAxfxParam);
            break;
        }
    }
}

void FxDelayDpl2::OnChangeOutputMode() {
    if (mOutputMode != (detail::AxManager::GetInstance().GetOutputMode() == OUTPUT_MODE_DPL2)) {
        Shutdown();
        StartUp();
    }
}

} // namespace snd
} // namespace nw4r
