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

u32 AXFXDelayExpGetMemSize(const AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpInit(AXFX_DELAY_EXP *fx);
void AXFXDelayExpShutdown(AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpSettings(AXFX_DELAY_EXP *fx);
BOOL AXFXDelayExpSettingsUpdate(AXFX_DELAY_EXP *fx);
void AXFXDelayExpCallback(struct AXFX_BUFFERUPDATE *update, AXFX_DELAY_EXP *fx);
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

class FxDelay : public FxBase {
public:
    FxDelay();

    virtual ~FxDelay() {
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

private:
    u8 mIsActive;
    detail::AxfxImpl mImpl;
    detail::FxDelayParam mParam;
    AXFX_DELAY_EXP mAxfxParam;
};

FxDelay::FxDelay() : mIsActive(0) {
    detail::FxDelayParam p;
    SetParam(p);
}

u32 FxDelay::GetRequiredMemSize() {
    return ut::RoundUp(AXFXDelayExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxDelay::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxDelay::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxDelay::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mImpl.HookAlloc(&allocHook, &freeHook);
    BOOL success = AXFXDelayExpInit(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);

    (void)AXFXDelayExpGetMemSize(&mAxfxParam);

    mIsActive = 1;
    return success;
}

void FxDelay::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);
    AXFXDelayExpShutdown(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxDelay::SetParam(const detail::FxDelayParam &rParam) {
    mParam = rParam;

    f32 f1 = ut::Max(rParam.maxDelay, 0.04f);
    bool b = f1 != mAxfxParam.maxDelay;

    mAxfxParam.maxDelay = f1;
    mAxfxParam.delay = ut::Clamp(rParam.delay, 0.04f, rParam.maxDelay);
    mAxfxParam.feedback = ut::Clamp(rParam.feedback, 0.0f, 0.99f);
    mAxfxParam.lpf = ut::Clamp(rParam.lpf, 0.0f, 1.0f);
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
        success = AXFXDelayExpSettings(&mAxfxParam);
        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        success = AXFXDelayExpSettingsUpdate(&mAxfxParam);
    }

    return success;
}

void FxDelay::UpdateBuffer(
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
    AXFXDelayExpCallback(&update, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
