#include <rk_types.h>

struct _Pad8 { u8 _p[8]; };
struct _VC_8_C_1_0_void : _Pad8 {
    virtual void _p0() = 0;
    virtual void call() = 0;
};

struct _CompWrap {
    u8 _0;
    u8 _pad[3];
    u8* ptr;
    u8 _8[0x14];
    _CompWrap() : _0(0), ptr(0) {}
};

extern "C" {

// External data / rodata / bss references
extern u8 jumptable_1_data_16630[];
extern u8 jumptable_1_data_1671C[];
extern u8 jumptable_1_data_1673C[];
extern u8 jumptable_1_data_1675C[];
extern u8 sInstance__Q22UI10SectionMgr[];
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern u8 lbl_1_bss_4C4C[];
extern u8 lbl_1_bss_4C50[];
extern u8 lbl_1_bss_5118[];
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern u8 lbl_1_bss_51C0[];
extern u8 lbl_1_bss_51C8[];
extern u8 lbl_1_bss_51D0[];
extern u8 lbl_1_data_16610[];
extern u8 lbl_1_data_16620[];
extern u8 lbl_1_data_16848[];
extern u8 lbl_1_rodata_128D0[];
extern u8 lbl_1_rodata_128D8[]; // 0
extern u8 lbl_1_rodata_128DC[]; // 1
extern u8 lbl_1_rodata_128E0[];
extern u8 ptr_Nwc24Manager__6System[];
extern u8 spInstance__12RaceAmbience[];
extern u8 spInstance__Q26System10RaceConfig[];
extern u8 spInstance__Q26System11RaceManager[];

// External function declarations
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern void __dl__FPv(u32);
extern u32 __dt__Q23EGG8DisposerFv(u32, u32);
extern u32 __nw__FUl(u32);
extern u32 func_80632080__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 prepareSound__Q25Audio12SinglePlayerFUlb(u32, u32, u32);
extern u32 SinglePlayer_playPreparedSound(u32, u32);
extern u32 stopSound__Q25Audio12SinglePlayerFl(u32, u32);
extern f32 fn_1_1E9AC4(u32, u32, u32, f32);
extern void AudioStreamsMgr_changeStream(u32, u32, u32);
extern void AudioRaceAmbienceMgr_playAmbience(u32, u32, u32);
extern u32 AudioRaceAmbienceMgr_setAmbienceVolume(u32, u32, u32, u32, f32);
extern u32 fn_1_1ED62C(u32, u32, u32);
extern u32 AudioManager_loadState(u32, u32);
extern u32 __dt__Q25Audio7ManagerFv(u32, u32);
extern void AudioManager_calc(u32);
extern u32 AudioManager_startSound_80717744(u32, u32, u32);
extern u32 AudioManager_holdSound_8071778C(u32, u32, u32);
extern void AudioManager_setupMemoryArchive(u32);
extern u32 SeqSound_WriteVariable(u32, u32, u32);
extern u32 SeqSoundHandle_construct(u32, u32);
extern void SeqSoundHandle_DetachSound(u32);
extern u32 ExpAudioMgr_openArchive(u32, u32, u32, u32);
extern u32 ExpAudioMgr_setupMemoryArchive_8021167C(u32, u32, u32);
extern void ExpAudioMgr_closeArchive(u32);
extern u32 SimpleAudioMgr_openDVDArchive(u32, u32, u32);
extern u32 SimpleAudioMgr_openNANDArchive(u32, u32, u32);
extern u32 SimpleAudioMgr_openMemoryArchive(u32, u32, u32, u32);
extern u32 SimpleAudioMgr_loadGroup_80213644(u32, u32, u32, u32);
extern u32 SimpleAudioMgr_loadGroup_8021364C(u32, u32, u32, u32);
extern u32 SimpleAudioMgr_loadGroup_80213654(u32, u32, u32, u32);
extern void __ct__Q23EGG10AudioTrackFv(u32);
extern f32 applyValueChange__Q23EGG10AudioTrackFUlf(u32, u32, f32);
extern u32 clampValue__Q23EGG10AudioTrackFff(u32, f32, f32);
extern u32 getCompetitionWrapper(u32, u32);
extern u32 getHudPlayerId__Q26System10RaceConfigFUc(u32, u32);
extern u32 getPlayerIdx__Q24Kart15KartObjectProxyCFv(u32);
extern u32 playSound__12RaceAmbienceFUl(u32, u32);

// Forward declarations for intra-TU calls
u32 AudioManager_loadState_thunk(u32 self, u32 arg1);
u32 AudioManager_holdSound_thunk(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_startSound_thunk(u32 self, u32 arg1, u32 arg2);
void AudioManager_calc_thunk(u32 self);
u32 AudioManager_loadGroup_thunk_80717BF0(u32 self, u32 arg1, u32 arg2, u32 arg3);
u32 AudioManager_loadGroup_thunk_80717BF8(u32 self, u32 arg1, u32 arg2, u32 arg3);
u32 AudioManager_loadGroup_thunk_80717C00(u32 self, u32 arg1, u32 arg2, u32 arg3);
void AudioManager_closeArchive_thunk(u32 self);
u32 AudioManager_setupMemoryArchive_thunk_80717C10(u32 self, u32 v1, u32 v2);
void AudioManager_setupMemoryArchive_thunk_80717C18(u32 self);
u32 AudioManager_openMemoryArchive_thunk(u32 self, u32 arg1, u32 arg2, u32 arg3);
u32 AudioManager_openNANDArchive_thunk(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_openDVDArchive_thunk(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_openArchive_thunk(u32 self, u32 arg1, u32 arg2, u32 arg3);
u32 AudioManager_destroy_thunk(u32 self, u32 arg1);
u32 AudioManager_writeSeqVariable(u32 self, u32 arg1, u32 arg2);
void* fn_1_207914(u8* self, s32 flag);
void AudioTrack_setValue(u32 self, f32 farg0, f32 farg1);
u32 AudioTrack_calc_80717D2C(u32 self);
void AudioPitchModuler__ct(u8* self, f32 farg0, f32 farg1, f32 farg2);
f32 AudioPitchModuler_update(u32 self);
f32 AudioPitchModuler_getNextLimit(u32 self, f32 farg0);
u32 AudioEchoMgr_disposer__dt(u32 self, u32 arg1);
u32 AudioEchoMgr_createInstance();
void AudioEchoMgr_destroyInstance();
u32 AudioEchoMgr_construct(u32 self);
u32 AudioEchoMgr_destroy(u32 self, u32 arg1);
void AudioEchoMgr_init(u8* self, f32 farg0, f32 farg1);
void AudioEchoMgr_Shutdown();
void AudioEchoMgr_update(u32 self);
f32 AudioEchoMgr_setVolume(u32 self, u32 arg1, u32 arg2, f32 farg0);
f32 AudioEchoMgr_setEcho(u32 self, u32 arg1, u32 arg2, f32 farg0);
u32 AudioSoundTriggerMgr_disposer__dt(u32 self, u32 arg1);
u32 AudioSoundTriggerMgr_createInstance();
void AudioSoundTriggerMgr_destroyInstance();
u32 AudioSoundTriggerMgr_construct(u32 self);
u32 AudioSoundTriggerMgr_destroy(u32 self, u32 arg1);
void AudioSoundTriggerMgr_init(u32 self);
u32 AudioSoundTriggerMgr_isAPlayerOnVariant(u32 self, u32 arg1);
void AudioSoundTriggerMgr_Shutdown(u8* self);
void AudioSoundTriggerMgr_update(u32 self);
u32 AudioSoundTriggerMgr_isPlayerAheadOfOtherLocal(u32 self, u32 arg1);
u32 AudioSoundTriggerMgr_applyTrigger(u32 self, u32 arg1, u32 arg2, u32 arg3);
void fn_1_20B454(u8* self);
u32 fn_1_20B460(u32 self, u32 arg1);
void fn_1_20B4AC();
void fn_1_20B4B0();
void fn_1_20B4B4();

// 0x80717bd0 (0x8B) | Audio::Manager::LoadState(thunk)
// vtable: lbl_1_data_16548+0x18

// 0x80717bd8 (0x8B) | Audio::Manager::HoldSound(thunk)
// vtable: lbl_1_data_16548+0x74

// 0x80717be0 (0x8B) | Audio::Manager::StartSound(thunk)
// vtable: lbl_1_data_16548+0x5C

// 0x80717be8 (0x8B) | Audio::Manager::Calc(thunk)
// vtable: lbl_1_data_16548+0x58

// 0x80717bf0 (0x8B) | Audio::Manager::LoadGroup(thunk)
// vtable: lbl_1_data_16548+0x4C

// 0x80717bf8 (0x8B) | Audio::Manager::LoadGroup(thunk)
// vtable: lbl_1_data_16548+0x50

// 0x80717c00 (0x8B) | Audio::Manager::LoadGroup(thunk)
// vtable: lbl_1_data_16548+0x54

// 0x80717c08 (0x8B) | Audio::Manager::CloseArchive(thunk)
// vtable: lbl_1_data_16548+0x48

// 0x80717c10 (0x8B) | Audio::Manager::SetupMemoryArchive(thunk)
// vtable: lbl_1_data_16548+0x40

// 0x80717c18 (0x8B) | Audio::Manager::SetupMemoryArchive(thunk)
// vtable: lbl_1_data_16548+0x44

// 0x80717c20 (0x8B) | Audio::Manager::OpenMemoryArchive(thunk)
// vtable: lbl_1_data_16548+0x3C

// 0x80717c28 (0x8B) | Audio::Manager::OpenNANDArchive(thunk)
// vtable: lbl_1_data_16548+0x38

// 0x80717c30 (0x8B) | Audio::Manager::OpenDVDArchive(thunk)
// vtable: lbl_1_data_16548+0x34

// 0x80717c38 (0x8B) | Audio::Manager::OpenArchive(thunk)
// vtable: lbl_1_data_16548+0x30

// 0x80717c40 (0x8B) | Audio::Manager::__dt(thunk)
// vtable: lbl_1_data_16548+0x2C
u32 AudioManager_destroy_thunk(u32 self, u32 arg1) {
    self = self - 0xF8;
    return (u32)__dt__Q25Audio7ManagerFv(self, arg1);
}

// 0x80717c48 (0x80B) | Audio::Manager::WriteSeqVariable
#pragma dont_inline on
u32 AudioManager_writeSeqVariable(u32 self, u32 arg1, u32 arg2) {
    u32 handle;
    u32 sv0, sv1, sv2;
    sv1 = arg2;
    sv2 = arg1;
    SeqSoundHandle_construct((u32)&handle, self);
    u32 p = handle;
    sv0 = 0;
    if (p != 0 && SeqSound_WriteVariable(p, sv1, sv2) != 0) {
        sv0 = 1;
    }
    SeqSoundHandle_DetachSound((u32)&handle);
    return sv0;
}
#pragma dont_inline reset

// 0x80717cc8 (0x40B)
void* fn_1_207914(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x80717d08 (0x24B) | Audio::Track::SetValue

// 0x80717d2c (0x44B) | Audio::Track::Calc

// 0x80717d70 (0x14B) | Audio::PitchModuler::_ct

// 0x80717d84 (0x7CB) | Audio::PitchModuler::Update

// 0x80717e00 (0x34B) | Audio::PitchModuler::GetNextLimit

// 0x80717e34 (0x12CB) | Audio::EchoMgr::Disposer__dt

// 0x80717f60 (0xB4B) | Audio::EchoMgr::CreateInstance

// 0x80718014 (0xB4B) | Audio::EchoMgr::DestroyInstance

// 0x807180c8 (0x88B) | Audio::EchoMgr::__ct

// 0x80718150 (0xA4B) | Audio::EchoMgr::__dt

// 0x807181f4 (0x24B) | Audio::EchoMgr::Init

// 0x80718218 (0x4B) | Audio::EchoMgr::Shutdown

// 0x8071821c (0x9CB) | Audio::EchoMgr::Update

// 0x807182b8 (0x18B) | Audio::EchoMgr::SetVolume

// 0x807182d0 (0x18B) | Audio::EchoMgr::SetEcho
#pragma dont_inline on
#pragma dont_inline reset

// 0x807182e8 (0x12CB) | Audio::SoundTriggerMgr::Disposer__dt

// 0x80718414 (0x84B) | Audio::SoundTriggerMgr::CreateInstance

// 0x80718498 (0xB4B) | Audio::SoundTriggerMgr::DestroyInstance

struct _STMObj {
    u32 vt;
    u32 _4, _8, _c;
    bool active;
    u8 count;
    s8 variant[4];
};

// 0x8071854c (0x58B) | Audio::SoundTriggerMgr::__ct

// 0x807185a4 (0xA4B) | Audio::SoundTriggerMgr::__dt

static inline void initVariant(u32 self, s8 variant) {
    if ((*(u32*)(*(u32*)(spInstance__Q26System10RaceConfig) + 0xB90) & 4) != 0) {
        _CompWrap w;
        getCompetitionWrapper(*(u32*)(ptr_Nwc24Manager__6System), (u32)&w);
        u16 val = *(u16*)(w.ptr + 0x24);
        if (val != 0) {
            variant = (s8)(val - 1);
        }
    }
    for (s32 i = 0; i < *(u8*)((u8*)self + 0x11); i++) {
        AudioSoundTriggerMgr_applyTrigger(self, (s32)variant, (s8)i, 0);
    }
}

// 0x80718648 (0x8B0B) | Audio::SoundTriggerMgr::Init

// 0x80718ef8 (0x44B) | Audio::SoundTriggerMgr::IsAPlayerOnVariant

// 0x80718f3c (0xCB) | Audio::SoundTriggerMgr::Shutdown

// 0x80718f48 (0x3CB) | Audio::SoundTriggerMgr::Update

// 0x80718f84 (0xC0B) | Audio::SoundTriggerMgr::IsPlayerAheadOfOtherLocal

// 0x80719044 (0x27C4B) | Audio::SoundTriggerMgr::ApplyTrigger
#pragma dont_inline on
#pragma dont_inline reset

// 0x8071b808 (0xCB) | SetTRKConnected

// 0x8071b814 (0x4CB)

// 0x8071b860 (0x4B)

// 0x8071b864 (0x4B)

// 0x8071b868 (0x4B)

} // extern "C"
