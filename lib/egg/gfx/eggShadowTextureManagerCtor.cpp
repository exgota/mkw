#include <rk_types.h>

extern "C" {

extern void* lbl_802A3F40[4];

struct ShadowTextureManagerLayout {
    u8 mFlag;
    u8 mPad;
    u16 mShadowIdx;
    void* mpTextures[16];
    void* vtbl;
};

ShadowTextureManagerLayout* __ct__Q23EGG20ShadowTextureManagerFv(ShadowTextureManagerLayout* self) {
    self->vtbl = lbl_802A3F40;
    self->mFlag = 1;
    self->mShadowIdx = 16;
    for (int i = 0; i < 16; i++) {
        self->mpTextures[i] = 0;
    }
    return self;
}

} // extern "C"
