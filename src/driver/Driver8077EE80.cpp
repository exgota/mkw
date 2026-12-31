#include <rk_types.h>
#include <system/RaceConfig.hpp>

struct MiiRenderMgr {
    u8 bytes[0x1bc];
};

extern "C" {
extern u8 lbl_1_data_1EA60[];
extern u8 lbl_1_bss_5710[];
extern u8 lbl_1_bss_5800;
extern u8 lbl_1_bss_5801;

void __ct__Q23EGG8DisposerFv(void* self);
void __dt__Q23EGG8DisposerFv(void* self, int dtor);
void __ct__Q23EGG13OutlineEffectFv(void* self);
void __dt__Q23EGG13OutlineEffectFv(void* self, int arg);
void* getGameScene();

MiiRenderMgr* MiiRenderMgr_destroy(MiiRenderMgr* self, int dtor);
}

static inline MiiRenderMgr* getInstance() {
    return *(MiiRenderMgr**)lbl_1_bss_5710;
}

static inline void setInstance(MiiRenderMgr* p) {
    *(MiiRenderMgr**)lbl_1_bss_5710 = p;
}

static inline void constructManager(MiiRenderMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    *(void**)(self->bytes + 0) = lbl_1_data_1EA60;
    *(u32*)(self->bytes + 0x11c) = 0;
    *(u32*)(self->bytes + 0x120) = 0;
    *(u32*)(self->bytes + 0x130) = 0;
    __ct__Q23EGG13OutlineEffectFv(self->bytes + 0x164);
    *(void**)(self->bytes + 0x10) = *(void**)((u8*)getGameScene() + 0xc98);
}

static inline MiiRenderMgr* destroyManager(MiiRenderMgr* self, int dtor) {
    if (self != 0) {
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
            lbl_1_bss_5800 = lbl_1_bss_5801;
        }
        __dt__Q23EGG13OutlineEffectFv(self->bytes + 0x164, -1);
        if (self != 0) {
            *(void**)(self->bytes + 0) = lbl_1_data_1EA60;
            MiiRenderMgr* p = getInstance();
            if (p != 0) {
                setInstance(0);
                MiiRenderMgr_destroy(p, 1);
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (dtor > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

static inline void destroyInstance() {
    MiiRenderMgr* inst = getInstance();
    if (inst != 0) {
        setInstance(0);
        destroyManager(inst, 1);
    }
}

extern "C" void* MiiRenderMgr_disposer__dt(MiiRenderMgr* self, int dtor) {
    if (self != 0) {
        *(void**)(self->bytes + 0) = lbl_1_data_1EA60;
        destroyInstance();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (dtor > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

extern "C" MiiRenderMgr* MiiRenderMgr_createInstance() {
    if (getInstance() == 0) {
        MiiRenderMgr* p = (MiiRenderMgr*)::operator new(0x1bc);
        if (p != 0) {
            constructManager(p);
        }
        setInstance(p);
    }
    return getInstance();
}

extern "C" void MiiRenderMgr_destroyInstance() {
    destroyInstance();
}

extern "C" MiiRenderMgr* MiiRenderMgr_construct(MiiRenderMgr* self) {
    constructManager(self);
    return self;
}

extern "C" void* fn_1_26ED74(void* self, int dtor) {
    if (self != 0 && dtor > 0) {
        ::operator delete(self);
    }
    return self;
}

#pragma push
#pragma inline_max_auto_size(0)
extern "C" MiiRenderMgr* MiiRenderMgr_destroy(MiiRenderMgr* self, int dtor) {
    u8* bss = lbl_1_bss_5710;
    if (self != 0) {
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
            bss[0xf0] = bss[0xf1];
        }
        __dt__Q23EGG13OutlineEffectFv(self->bytes + 0x164, -1);
        if (self != 0) {
            *(void**)(self->bytes + 0) = lbl_1_data_1EA60;
            MiiRenderMgr* p = *(MiiRenderMgr**)bss;
            if (p != 0) {
                *(MiiRenderMgr**)bss = 0;
                MiiRenderMgr_destroy(p, 1);
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (dtor > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
#pragma pop
