#include "nw4r/snd/snd_AxfxImpl.h"
#include "nw4r/snd/snd_FxBase.h"
#include "nw4r/snd/snd_FxReverbStdDpl2.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/ut/ut_algorithm.h"
#include "rvl/AXFX.h"

namespace nw4r {
namespace snd {

class FxReverbStd : public FxBase {
public:
    FxReverbStd();

    virtual ~FxReverbStd() {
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
    bool SetParam(const detail::FxReverbStdParam &rParam);

private:
    u8 mIsActive;
    detail::AxfxImpl mImpl;
    detail::FxReverbStdParam mParam;
    AXFX_REVERBSTD_EXP mAxfxParam;
};

FxReverbStd::FxReverbStd() : mIsActive(0) {
    detail::FxReverbStdParam p;
    SetParam(p);
}

u32 FxReverbStd::GetRequiredMemSize() {
    return ut::RoundUp(AXFXReverbStdExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN, 32);
}

bool FxReverbStd::AssignWorkBuffer(void *pBuffer, u32 size) {
    return mImpl.CreateHeap(pBuffer, size);
}

void FxReverbStd::ReleaseWorkBuffer() {
    mImpl.DestroyHeap();
}

bool FxReverbStd::StartUp() {
    u32 memSize = GetRequiredMemSize();
    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mImpl.HookAlloc(&allocHook, &freeHook);
    BOOL success = AXFXReverbStdExpInit(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);

    (void)AXFXReverbStdExpGetMemSize(&mAxfxParam);

    mIsActive = 1;
    return success;
}

void FxReverbStd::Shutdown() {
    if (!mIsActive) {
        return;
    }
    AXFXAllocHook allocHook;
    AXFXFreeHook freeHook;
    mIsActive = 0;
    mImpl.HookAlloc(&allocHook, &freeHook);
    AXFXReverbStdExpShutdown(&mAxfxParam);
    mImpl.RestoreAlloc(allocHook, freeHook);
}

bool FxReverbStd::SetParam(const detail::FxReverbStdParam &rParam) {
    mParam = rParam;

    f32 f1 = ut::Max(rParam.field_0x18, 0.0f);
    bool b = f1 != mAxfxParam.field_0xB8;

    mAxfxParam.field_0xB4 = rParam.field_0x14;
    mAxfxParam.field_0xB8 = f1;

    mAxfxParam.field_0xBC = ut::Clamp(rParam.field_0x00, 0.0f, rParam.field_0x18);
    mAxfxParam.field_0xC0 = rParam.field_0x1C;
    mAxfxParam.field_0xC4 = ut::Max(rParam.field_0x04, 0.0f);
    mAxfxParam.field_0xC8 = ut::Clamp(rParam.field_0x08, 0.0f, 1.0f);
    mAxfxParam.field_0xCC = ut::Clamp(rParam.field_0x0C, 0.0f, 1.0f);
    mAxfxParam.field_0xD0 = ut::Clamp(rParam.field_0x20, 0.0f, 1.0f);
    mAxfxParam.field_0xD4 = ut::Clamp(rParam.field_0x24, 0.0f, 1.0f);
    mAxfxParam.field_0xE0 = ut::Clamp(rParam.field_0x10, 0.0f, 1.0f);

    mAxfxParam.field_0xD8 = 0;
    mAxfxParam.field_0xDC = 0;
    mAxfxParam.field_0xE4 = 0.0f;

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
        success = AXFXReverbStdExpSettings(&mAxfxParam);
        mImpl.RestoreAlloc(allocHook, freeHook);
    } else {
        success = AXFXReverbStdExpSettingsUpdate(&mAxfxParam);
    }

    return success;
}

void FxReverbStd::UpdateBuffer(
    int channels, void **ppBuffer, u32 size, SampleFormat sampleFormat, f32 sampleRate, OutputMode outputMode
) {
    if (!mIsActive) {
        return;
    }

    if (outputMode == OUTPUT_MODE_DPL2) {
        return;
    }

    void *chans[3];
    chans[0] = ppBuffer[0];
    chans[1] = ppBuffer[1];
    chans[2] = ppBuffer[2];
    AXFXReverbStdExpCallback(chans, &mAxfxParam);
}

} // namespace snd
} // namespace nw4r
