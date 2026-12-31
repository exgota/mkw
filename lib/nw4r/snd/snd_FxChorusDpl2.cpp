#include "nw4r/snd/snd_AxManager.h"
#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

extern "C" {
typedef struct AXFX_CHORUS_EXP_DPL2 {
    u8 _0x00[0x94];
    f32 delayTime;
    f32 depth;
    f32 rate;
    f32 feedback;
    struct AXFX_BUS *busIn;
    struct AXFX_BUS *busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_CHORUS_EXP_DPL2;

u32 AXFXChorusExpGetMemSizeDpl2(const AXFX_CHORUS_EXP_DPL2 *fx);
BOOL AXFXChorusExpInitDpl2(AXFX_CHORUS_EXP_DPL2 *fx);
void AXFXChorusExpShutdownDpl2(AXFX_CHORUS_EXP_DPL2 *fx);
BOOL AXFXChorusExpSettingsDpl2(AXFX_CHORUS_EXP_DPL2 *fx);
void AXFXChorusExpCallbackDpl2(struct AXFX_BUFFERUPDATE_DPL2 *update, AXFX_CHORUS_EXP_DPL2 *fx);
}

namespace nw4r {
namespace snd {

namespace detail {
struct FxChorusParam {
    f32 delayTime;
    f32 depth;
    f32 rate;
    f32 feedback;
    f32 outGain;

    FxChorusParam()
        : delayTime(10.0f),
          depth(0.5f),
          rate(1.0f),
          feedback(0.0f),
          outGain(1.0f) {}
};
} // namespace detail

class FxChorusDpl2 : public FxBase {
public:
    FxChorusDpl2();

    virtual ~FxChorusDpl2() {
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
    bool SetParam(const detail::FxChorusParam &rParam);

    void OnChangeOutputMode() override;

private:
    u8 mIsActive;
    int mOutputMode;
    detail::AxfxImpl mImpl;
    detail::FxChorusParam mParam;
    AXFX_CHORUS_EXP mAxfxParam;
    AXFX_CHORUS_EXP_DPL2 mAxfxParamDpl;
};

FxChorusDpl2::FxChorusDpl2() : mIsActive(0) {
    detail::FxChorusParam p;
    SetParam(p);
}

u32 FxChorusDpl2::GetRequiredMemSize() {
    return ut::Max(
        ut::RoundUp(AXFXChorusExpGetMemSizeDpl2(&mAxfxParamDpl) + detail::AxfxImpl::HEAP_SIZE_MIN, 32),
        ut::RoundUp(AXFXChorusExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32)
    );
}

bool FxChorusDpl2::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxChorusDpl2::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxChorusDpl2::StartUp() {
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
            success = AXFXChorusExpInitDpl2(&mAxfxParamDpl);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXChorusExpGetMemSizeDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            mOutputMode = 0;

            mImpl.HookAlloc(&allocHook, &freeHook);
            success = AXFXChorusExpInit(&mAxfxParam);
            mImpl.RestoreAlloc(allocHook, freeHook);

            (void)AXFXChorusExpGetMemSize(&mAxfxParam);
            break;
        }
    }

    mIsActive = 1;
    return success;
}

void FxChorusDpl2::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);

    switch (mOutputMode) {
        case 1: {
            AXFXChorusExpShutdownDpl2(&mAxfxParamDpl);
            break;
        }
        default: {
            AXFXChorusExpShutdown(&mAxfxParam);
            break;
        }
    }
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxChorusDpl2::SetParam(const detail::FxChorusParam &rParam) {
    mParam = rParam;

    mAxfxParam.delayTime = mAxfxParamDpl.delayTime = ut::Clamp(rParam.delayTime, 0.1f, 50.0f);
    mAxfxParam.depth = mAxfxParamDpl.depth = ut::Clamp(rParam.depth, 0.0f, 1.0f);
    mAxfxParam.rate = mAxfxParamDpl.rate = ut::Clamp(rParam.rate, 0.1f, 2.0f);
    mAxfxParam.feedback = mAxfxParamDpl.feedback = ut::Clamp(rParam.feedback, 0.0f, 0.99f);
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

    BOOL success;
    switch (mOutputMode) {
        case 1:  success = AXFXChorusExpSettingsDpl2(&mAxfxParamDpl); break;
        default: success = AXFXChorusExpSettings(&mAxfxParam); break;
    }

    return success;
}

void FxChorusDpl2::UpdateBuffer(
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
            AXFXChorusExpCallbackDpl2(&update, &mAxfxParamDpl);
            break;
        }
        default: {
            AXFX_BUFFERUPDATE update;
            update.left = static_cast<s32 *>(ppBuffer[0]);
            update.right = static_cast<s32 *>(ppBuffer[1]);
            update.surround = static_cast<s32 *>(ppBuffer[2]);
            AXFXChorusExpCallback(&update, &mAxfxParam);
            break;
        }
    }
}

void FxChorusDpl2::OnChangeOutputMode() {
    if (mOutputMode != (detail::AxManager::GetInstance().GetOutputMode() == OUTPUT_MODE_DPL2)) {
        Shutdown();
        StartUp();
    }
}

} // namespace snd
} // namespace nw4r
