#include <rk_types.h>

extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void* self);
extern "C" void* __dt__Q23EGG8DisposerFv(void* self, s32 flag);
extern "C" void* __ct__Q23EGG8DisposerFv(void* self);
extern "C" void __dl__FPv(void* p);
extern "C" u32 __nw__FUl(u32 size);
extern "C" void* lbl_1_data_163D0[];
extern "C" u8 lbl_1_data_16610[];
extern "C" void* lbl_1_bss_5110;
extern "C" void __ct__Q23EGG10AudioTrackFv(u32 self);

extern "C" void* AudioItemAlterationMgr_disposer__dt(void* self, s32 flag);
extern "C" void AudioItemAlterationMgr_destroyInstance();
extern "C" void* AudioItemAlterationMgr_destroy(void* self, s32 flag);

struct SoundHandle {
    u32 _0;
    ~SoundHandle() {
        DetachSound__Q34nw4r3snd11SoundHandleFv(this);
    }
};

struct ItemAlterationMgr {
    u8 pad[0x18];
    SoundHandle handle18;
    SoundHandle handle1c;
};

static inline void destroyHandles(ItemAlterationMgr* mgr) {
    mgr->handle1c.~SoundHandle();
    mgr->handle18.~SoundHandle();
}

// 0x8070f87c
extern "C" u32 fn_1_1FF4C8(u32 self) {
    u32 sv0;
    u32 v1;
    sv0 = self;
    __ct__Q23EGG10AudioTrackFv(self);
    self = sv0;
    v1 = (u32)lbl_1_data_16610;
    *(u32*)((u8*)sv0 + 8) = (u32)v1;
    return (u32)self;
}

// 0x8070f8b8 (0x150) | Audio::ItemAlterationMgr::Disposer__dt
extern "C" void* AudioItemAlterationMgr_disposer__dt(void* self, s32 flag) {
    void* obj = self;
    s32 f = flag;
    if (obj != 0) {
        *(void**)obj = lbl_1_data_163D0;
        ItemAlterationMgr* inst = (ItemAlterationMgr*)lbl_1_bss_5110;
        if (inst != 0) {
            lbl_1_bss_5110 = 0;
            if (inst != 0) {
                destroyHandles(inst);
                if (inst != 0) {
                    *(void**)inst = lbl_1_data_163D0;
                    ItemAlterationMgr* inst2 = (ItemAlterationMgr*)lbl_1_bss_5110;
                    if (inst2 != 0) {
                        lbl_1_bss_5110 = 0;
                        if (inst2 != 0) {
                            destroyHandles(inst2);
                            if (inst2 != 0) {
                                *(void**)inst2 = lbl_1_data_163D0;
                                ItemAlterationMgr* inst3 = (ItemAlterationMgr*)lbl_1_bss_5110;
                                if (inst3 != 0) {
                                    lbl_1_bss_5110 = 0;
                                    AudioItemAlterationMgr_destroy(inst3, 1);
                                }
                                __dt__Q23EGG8DisposerFv(inst2, 0);
                            }
                            __dl__FPv(inst2);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(inst, 0);
                }
                __dl__FPv(inst);
            }
        }
        __dt__Q23EGG8DisposerFv(obj, 0);
        if (f > 0)
            __dl__FPv(obj);
    }
    return obj;
}

// 0x8070fa08 | Audio::ItemAlterationMgr::CreateInstance
extern "C" u32 AudioItemAlterationMgr_createInstance() {
    u32 sv0;
    u32 v0, v1;
    v0 = (u32)lbl_1_bss_5110;
    if ((s32)v0 == 0) {
        v1 = 0x2C;
        v1 = (u32)__nw__FUl(v1);
        sv0 = v1;
        if ((s32)v1 != 0) {
            v1 = (u32)__ct__Q23EGG8DisposerFv((void*)v1);
            v0 = 0;
            v1 = (u32)lbl_1_data_163D0;
            *(u32*)(u8*)sv0 = (u32)v1;
            *(u32*)((u8*)sv0 + 0x18) = (u32)v0;
            *(u32*)((u8*)sv0 + 0x1C) = (u32)v0;
        }
        lbl_1_bss_5110 = (void*)sv0;
    }
    v1 = (u32)lbl_1_bss_5110;
    return (u32)v1;
}

// 0x8070fa7c
extern "C" void* fn_1_1FF6C8(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}

// 0x8070fabc (0x104) | Audio::ItemAlterationMgr::DestroyInstance
extern "C" void AudioItemAlterationMgr_destroyInstance() {
    ItemAlterationMgr* inst = (ItemAlterationMgr*)lbl_1_bss_5110;
    if (inst != 0) {
        lbl_1_bss_5110 = 0;
        if (inst != 0) {
            destroyHandles(inst);
            if (inst != 0) {
                *(void**)inst = lbl_1_data_163D0;
                ItemAlterationMgr* inst2 = (ItemAlterationMgr*)lbl_1_bss_5110;
                if (inst2 != 0) {
                    lbl_1_bss_5110 = 0;
                    if (inst2 != 0) {
                        destroyHandles(inst2);
                        if (inst2 != 0) {
                            *(void**)inst2 = lbl_1_data_163D0;
                            ItemAlterationMgr* inst3 = (ItemAlterationMgr*)lbl_1_bss_5110;
                            if (inst3 != 0) {
                                lbl_1_bss_5110 = 0;
                                AudioItemAlterationMgr_destroy(inst3, 1);
                            }
                            __dt__Q23EGG8DisposerFv(inst2, 0);
                        }
                        __dl__FPv(inst2);
                    }
                }
                __dt__Q23EGG8DisposerFv(inst, 0);
            }
            __dl__FPv(inst);
        }
    }
}

// 0x8070fbc0 (0xD8) | Audio::ItemAlterationMgr::__dt
extern "C" void* AudioItemAlterationMgr_destroy(void* self, s32 flag) {
    void* obj = self;
    s32 f = flag;
    if (obj != 0) {
        destroyHandles((ItemAlterationMgr*)obj);
        if (obj != 0) {
            *(void**)obj = lbl_1_data_163D0;
            ItemAlterationMgr* inst = (ItemAlterationMgr*)lbl_1_bss_5110;
            if (inst != 0) {
                lbl_1_bss_5110 = 0;
                if (inst != 0) {
                    destroyHandles(inst);
                    AudioItemAlterationMgr_disposer__dt(inst, -1);
                    __dl__FPv(inst);
                }
            }
            __dt__Q23EGG8DisposerFv(obj, 0);
        }
        if (f > 0)
            __dl__FPv(obj);
    }
    return obj;
}

extern "C" {
void* lbl_1_data_163D0[] = {
    0,
    0,
    (void*)AudioItemAlterationMgr_disposer__dt,
};
}
