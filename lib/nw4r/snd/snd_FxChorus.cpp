#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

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

#ifdef __MWERKS__
void FxBase::OnChangeOutputMode() {}
#endif

class FxChorus : public FxBase {
public:
    FxChorus();

    virtual ~FxChorus() {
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

private:
    u8 mIsActive;
    detail::AxfxImpl mImpl;
    detail::FxChorusParam mParam;
    AXFX_CHORUS_EXP mAxfxParam;
};

FxChorus::FxChorus() : mIsActive(0) {
    detail::FxChorusParam p;
    SetParam(p);
}

u32 FxChorus::GetRequiredMemSize() {
    return ut::RoundUp(AXFXChorusExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxChorus::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxChorus::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxChorus::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mImpl.HookAlloc(&allocHook, &freeHook);
    BOOL success = AXFXChorusExpInit(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);

    (void)AXFXChorusExpGetMemSize(&mAxfxParam);

    mIsActive = 1;
    return success;
}

void FxChorus::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);
    AXFXChorusExpShutdown(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxChorus::SetParam(const detail::FxChorusParam &rParam) {
    mParam = rParam;

    mAxfxParam.delayTime = ut::Clamp(rParam.delayTime, 0.1f, 50.0f);
    mAxfxParam.depth = ut::Clamp(rParam.depth, 0.0f, 1.0f);
    mAxfxParam.rate = ut::Clamp(rParam.rate, 0.1f, 2.0f);
    mAxfxParam.feedback = ut::Clamp(rParam.feedback, 0.0f, 0.99f);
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

    return AXFXChorusExpSettings(&mAxfxParam);
}

void FxChorus::UpdateBuffer(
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
    AXFXChorusExpCallback(&update, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
