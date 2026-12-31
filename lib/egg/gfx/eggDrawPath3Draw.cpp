typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

struct PostEffectBase {
    u32 unk0;
    u32 capTexture;
    u8 pad08[0x24 - 0x08];
    virtual void vfn0();
    virtual void draw(f32 width, f32 height);
};

extern "C" {
extern char lbl_80384418[];
extern u32 lbl_80385FB0;
extern u8 lbl_80384520[];
extern char lbl_80384480[];

void GetDataEfb__Q23EGG6ScreenCFv(void*);
void EGG_EGG__GlobalScreenCapture_Take(int, int, void*);
void EGG_EGG__GlobalScreenCapture_Release(int, void*);
void GXSetAlphaUpdate(u8);
void setProjection__Q23EGG14PostEffectBaseFRCQ23EGG6Screen(const void*, void*);

void fn_80220B90(void* self, u16 step) {
    GetDataEfb__Q23EGG6ScreenCFv(lbl_80384418);
    switch (step) {
    case 0:
        EGG_EGG__GlobalScreenCapture_Take(2, 0, self);
        lbl_80385FB0 |= 2;
        break;
    case 1: {
        u8 prev = lbl_80384520[0xd];
        GXSetAlphaUpdate(0);
        lbl_80384520[0xd] = 0;

        {
            PostEffectBase* post = *(PostEffectBase**)((char*)self + 0x14);
            post->capTexture = *(u32*)(lbl_80384480 + 0x18);
            setProjection__Q23EGG14PostEffectBaseFRCQ23EGG6Screen(lbl_80384418, post);
        }

        {
            u16 h = (u16)*(f32*)(lbl_80384418 + 0xc);
            u16 w = (u16)*(f32*)(lbl_80384418 + 0x8);
            (*(PostEffectBase**)((char*)self + 0x14))->draw(w, h);
        }

        EGG_EGG__GlobalScreenCapture_Release(2, self);
        lbl_80385FB0 &= ~2;
        lbl_80385FB0 &= ~1;

        GXSetAlphaUpdate(prev);
        lbl_80384520[0xd] = prev;
        break;
    }
    }
}
}
