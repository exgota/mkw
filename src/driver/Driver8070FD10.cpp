#include <rk_types.h>

struct AudioManagerVTable {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual u32 call(void* handle, u32 id, f32 vol);
};

struct Status2Params {
    f32 base;
    f32 amp4;
    f32 ampOther;
    f32 step;
    f32 vol;
};

struct AudioRaceMgr {
    u8 unk_00[0x10];
    u32 unk_10;
    u8 unk_14[0x2C];
    s32 unk_40;
};

struct AudioSinglePlayer {
    u8 unk_00[0x1C];
    s32 unk_1C;
};

struct ItemAlterationMgr {
    u8 unk_00[0x10];
    s32 status;
    u8 flags[3];
    u8 unk_17;
    u8 handle[8];
    f32 f20;
    f32 f24;
    f32 f28;
};

extern "C" AudioRaceMgr* lbl_1_bss_5118;
extern "C" AudioManagerVTable* sInstance__Q25Audio7Manager;
extern "C" AudioSinglePlayer* sInstance__Q25Audio12SinglePlayer;
extern "C" s32 AudioRSARPlayer_isDemo();
extern "C" u32 AudioRaceMgr_isAPlayerInMega(AudioRaceMgr* mgr);
extern "C" u32 AudioRaceMgr_isAPlayerInStar(AudioRaceMgr* mgr);
extern "C" u32 AudioRaceMgr_isAPlayerSquishedOrSmall(AudioRaceMgr* mgr);
extern "C" const u32 lbl_1_rodata_12660[59] = {
    0x7D, 0x77, 0x79, 0x8B, 0x7B, 0x7F, 0x81, 0x83,
    0x75, 0x87, 0x8D, 0x8F, 0x91, 0x93, 0x89, 0x85,
    0xA5, 0xA7, 0xA9, 0xAB, 0xAD, 0xB1, 0xB3, 0xAF,
    0x99, 0x97, 0x9F, 0x9D, 0xA3, 0xA1, 0x9B, 0x95,
    0xB5, 0xB7, 0xBB, 0xB9, 0xBD, 0xBF, 0xC1, 0xC3,
    0xC5, 0xC7, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
    0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xC9, 0xFFFFFFFFu,
    0xFFFFFFFFu, 0xFFFFFFFFu, 0x75,
};
extern "C" const Status2Params lbl_1_rodata_1274C = {
    1.0f, 0.1f, 0.07f, 0.41887903f, 1.0f,
};
extern "C" const f32 lbl_1_rodata_12760[1] = { 1.0f };
extern "C" const f32 lbl_1_rodata_12764[1] = { 0.0f };
extern "C" const f32 lbl_1_rodata_12768[1] = { 0.01f };
extern "C" const f32 lbl_1_rodata_1276C[1] = { 40.743664f };
extern "C" f32 SinFIdx__Q24nw4r4mathFf(f32 x);
extern "C" void* lbl_1_bss_4C4C;
extern "C" f32 fn_1_1E9AC4(void* mgr, u32 id, u32 z, f32 v);

extern "C" void AudioItemAlterationMgr_updateStatus(ItemAlterationMgr* self);
extern "C" void AudioItemAlterationMgr_setAudioAlteration(ItemAlterationMgr* self);

static inline f32 SinRadInline(f32 rad, f32 radToFIdx) {
    return SinFIdx__Q24nw4r4mathFf(radToFIdx * rad);
}

static inline void CalcStatus2Inline(ItemAlterationMgr* self, const Status2Params* params, f32 radToFIdx) {
    f32 step = params->step;
    self->f28 = self->f28 + step;
    f32 s = SinRadInline(self->f28, radToFIdx);
    if (lbl_1_bss_5118->unk_40 == 4) {
        self->f24 = params->base + s * params->amp4;
    } else {
        self->f24 = params->base + s * params->ampOther;
    }
    self->f20 = params->vol;
}

static inline void SetAudioAlterationInline(ItemAlterationMgr* self) {
    switch (self->status) {
    case 0:
        self->f20 = lbl_1_rodata_12768[0];
        self->f24 = lbl_1_rodata_12760[0];
        sInstance__Q25Audio7Manager->call(self->handle, 0x112, lbl_1_rodata_12768[0]);
        break;
    case 1:
        self->f20 = lbl_1_rodata_12768[0];
        self->f24 = lbl_1_rodata_12760[0];
        sInstance__Q25Audio7Manager->call(self->handle, 0x10E, lbl_1_rodata_12768[0]);
        break;
    case 2:
        CalcStatus2Inline(self, &lbl_1_rodata_1274C, lbl_1_rodata_1276C[0]);
        break;
    default:
        self->f24 = lbl_1_rodata_12760[0];
        self->f28 = lbl_1_rodata_12764[0];
        self->f20 = lbl_1_rodata_12760[0];
        break;
    }
    fn_1_1E9AC4(lbl_1_bss_4C4C, 1, 0, self->f20);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 2, 0, self->f24);
}

// 0x8070fd10 (0x1A0) | Audio::ItemAlterationMgr::Calc
extern "C" void AudioItemAlterationMgr_update(ItemAlterationMgr* self) {
    if (AudioRSARPlayer_isDemo() != 0) return;
    if (sInstance__Q25Audio12SinglePlayer->unk_1C == 0) return;
    AudioItemAlterationMgr_updateStatus(self);
    SetAudioAlterationInline(self);
}

// 0x8070feb0 (0x18) | Audio::ItemAlterationMgr::ResetItemState
extern "C" void AudioItemAlterationMgr_resetItemState(ItemAlterationMgr* self, s32 index) {
    if (index > 1) return;
    self->flags[index] = 0;
}

// 0x8070fec8 (0x1B4) | Audio::ItemAlterationMgr::UpdateStatus
extern "C" void AudioItemAlterationMgr_updateStatus(ItemAlterationMgr* self) {
    u32 inMega = AudioRaceMgr_isAPlayerInMega(lbl_1_bss_5118);
    u32 inStar = AudioRaceMgr_isAPlayerInStar(lbl_1_bss_5118);
    u32 isSmall = AudioRaceMgr_isAPlayerSquishedOrSmall(lbl_1_bss_5118);

    switch (self->status) {
    case 0:
        if (inStar) {
            if (inMega) {
                if (self->flags[1]) {
                    self->status = 0;
                } else {
                    self->status = 1;
                }
            } else {
                self->status = 1;
            }
        } else if (inMega) {
            self->status = 0;
        } else if (isSmall) {
            self->status = 2;
        } else {
            self->status = 3;
        }
        break;
    case 1:
        if (inMega) {
            if (inStar) {
                if (self->flags[0]) {
                    self->status = 1;
                } else {
                    self->status = 0;
                }
            } else {
                self->status = 1;
            }
        } else if (inStar) {
            self->status = 1;
        } else if (isSmall) {
            self->status = 2;
        } else {
            self->status = 3;
        }
        break;
    default:
        if (inMega) {
            self->status = 0;
        } else if (inStar) {
            self->status = 1;
        } else if (isSmall) {
            self->status = 2;
        } else {
            self->status = 3;
        }
        break;
    }

    self->flags[0] = (u8)inMega;
    self->flags[1] = (u8)inStar;
    self->flags[2] = (u8)isSmall;
}

// 0x8071007c (0x178) | Audio::ItemAlterationMgr::SetAudioAlteration
extern "C" void AudioItemAlterationMgr_setAudioAlteration(ItemAlterationMgr* self) {
    SetAudioAlterationInline(self);
}

// 0x807101f4 (0x20) | Audio::ItemAlterationMgr::GetCourseSoundId
extern "C" u32 AudioItemAlterationMgr_getCourseSoundId() {
    u32 idx = lbl_1_bss_5118->unk_10;
    return lbl_1_rodata_12660[idx];
}

// 0x80710214 (0x9C) | Audio::ItemAlterationMgr::CalcStatus2Values
extern "C" void AudioItemAlterationMgr_calcStatus2Values(ItemAlterationMgr* self, const Status2Params* params) {
    CalcStatus2Inline(self, params, lbl_1_rodata_1276C[0]);
}

// 0x807102b0 (0x38) | Audio::ItemAlterationMgr::PlayStarMusic
extern "C" u32 AudioItemAlterationMgr_playStarMusic(ItemAlterationMgr* self) {
    self->f20 = lbl_1_rodata_12768[0];
    self->f24 = lbl_1_rodata_12760[0];
    return sInstance__Q25Audio7Manager->call(self->handle, 0x10E, lbl_1_rodata_12768[0]);
}

// 0x807102e8 (0x20)
extern "C" void fn_1_1FFF34(ItemAlterationMgr* self) {
    self->f24 = lbl_1_rodata_12760[0];
    self->f28 = lbl_1_rodata_12764[0];
    self->f20 = lbl_1_rodata_12760[0];
}

// 0x80710308 (0x38) | Audio::ItemAlterationMgr::PlayMegaMusic
extern "C" u32 AudioItemAlterationMgr_playMegaMusic(ItemAlterationMgr* self) {
    self->f20 = lbl_1_rodata_12768[0];
    self->f24 = lbl_1_rodata_12760[0];
    return sInstance__Q25Audio7Manager->call(self->handle, 0x112, lbl_1_rodata_12768[0]);
}
