#include <rk_types.h>

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_2_0_void {
    virtual void call(u32) = 0;
};
struct _VC_0_10_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call() = 0;
};
struct _VC_0_10_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call(u32) = 0;
};
struct _VC_0_90_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void _p30() = 0;
    virtual void _p31() = 0;
    virtual void _p32() = 0;
    virtual void _p33() = 0;
    virtual void call() = 0;
};
struct _VC_0_A4_5_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void _p30() = 0;
    virtual void _p31() = 0;
    virtual void _p32() = 0;
    virtual void _p33() = 0;
    virtual void _p34() = 0;
    virtual void _p35() = 0;
    virtual void _p36() = 0;
    virtual void _p37() = 0;
    virtual void _p38() = 0;
    virtual void call(u32, u32, u32, u32) = 0;
};
struct _VC_0_14_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call() = 0;
};
struct _VC_0_20_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void call() = 0;
};
struct _VC_0_80_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void call(u32) = 0;
};

extern "C" {

// External data / rodata / bss references
extern u8 sInstance__Q26System11HomeMenuMgr[];
extern u8 lbl_1_bss_4C38[];
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern u8 lbl_1_bss_4C78[];
extern u8 lbl_1_bss_4FB0[];
extern u8 lbl_1_bss_4FC4[];
extern u8 lbl_1_bss_4FC8[];
extern u8 sInstance__Q25Audio16PlayersVolumeMgr[];
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern u8 lbl_1_bss_5174[];
extern u8 sInstance__Q25Audio7Manager[];
extern u8 lbl_1_data_16548[];
extern u8 lbl_1_data_16600[];
extern u8 lbl_1_rodata_12848[];
extern u8 lbl_1_rodata_128B8[]; // "/sound/revo_kart.brsar"
extern u8 __vt__Q34nw4r3snd14FxReverbHiDpl2[];
extern u8 sInstance__Q23EGG14AsyncDvdStatus[];
extern u8 spInstance__Q26System15ResourceManager[];

// External function declarations
extern void AudioUtility_HBM_enter();
extern void AudioUtility_HBM_exit(u32);
extern void AudioUtility_HBM_init(u32, u32, u32);
extern u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(u32, u32);
extern u32 GetInstance__Q44nw4r3snd6detail9AxManagerFv();
extern u32 GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(u32);
extern void SetEngine__Q34nw4r3snd14Sound3DManagerFPQ34nw4r3snd13Sound3DEngine(u32, u32);
extern u32 SoundArchivePlayer_GetSoundPlayer(u32, u32);
extern u32 WriteGlobalVariable__Q44nw4r3snd6detail8SeqSoundFis(u32, u32);
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern void __dl__FPv(u32);
extern u32 __dt__Q23EGG8DisposerFv(u32, u32);
extern u32 __nw__FUl(u32);
extern void calc__Q23EGG14SimpleAudioMgrFv(u32);
extern u32 detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(u32, u32, u32, u32);
extern u32 detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(u32, u32, u32, u32);
extern void flush__Q26System15ResourceManagerFv(u32);
extern u32 AudioEngine3D_createInstance();
extern u32 SinglePlayer_createInstance();
extern void SinglePlayer_destroyInstance();
extern u32 AudioSinglePlayerValuesMgr_createInstance();
extern void AudioSinglePlayerValuesMgr_destroyInstance();
extern u32 AudioStreamsMgr_createInstance();
extern void AudioStreamsMgr_destroyInstance();
extern u32 AudioGameHeap_createInstance();
extern void AudioGameHeap_destroyInstance();
extern u32 AudioReverbMgr_createInstance();
extern void AudioReverbMgr_destroyInstance();
extern void AudioReverbMgr_disable(u32);
extern void AudioReverbMgr_clear(u32);
extern void AudioReverbMgr_play(u32);
extern u32 AudioGroupBankRequester_createInstance();
extern void AudioGroupBankRequester_requestLoad(u32, u32, u32);
extern void AudioGroupBankRequester_processRequests(u32);
extern u32 AudioPlayersVolumeMgr_createInstance();
extern void AudioPlayersVolumeMgr_destroyInstance();
extern void AudioPlayersVolumeMgr_calc(u32);
extern u32 fn_1_203648();
extern void fn_1_2036B0();
extern u32 AudioRandomMgr_createInstance();
extern void destroyInstance__Q25Audio9RandomMgrFv();
extern u32 fn_1_357904();
extern void fn_1_357A28();
extern u32 THPPlayerSetVolume(u32, u32);
extern f32 BasicSound_Pause(u32, u32, u32);
extern u32 __ct__Q34nw4r3snd14FxReverbHiDpl2Fv(u32);
extern u32 GetRequiredMemSize__Q34nw4r3snd14FxReverbHiDpl2Fv(u32);
extern u32 SetParam__Q34nw4r3snd14FxReverbHiDpl2FRCQ44nw4r3snd6detail15FxReverbHiParam(u32, u32);
extern u32 SoundPlayer_PauseAllSound(u32, u32, u32);
extern u32 SoundStartable_detail_HoldSound(u32, u32, u32, u32);
extern u32 ExpAudioMgr_construct(u32);
extern u32 ExpAudioMgr_destroy(u32, u32);
extern void ExpAudioMgrArg_construct(u32);
extern void fn_802137C8();
extern u32 tryRequestTask__Q26System15ResourceManagerFPFPv_vPv(u32, u32, u32);

// Forward declarations for intra-TU calls
void AudioManager_openBRSAR();
u32 AudioManager_disposer__dt(u32 self, u32 arg1);
u32 AudioManager_createInstance();
void fn_1_206B5C();
void fn_1_206B8C();
u32 AudioManager_construct(u32 self);
u32 AudioManager_destroy(u32 self, u32 arg1);
void AudioManager_destroyAudioInstances();
void AudioManager_init(u32 self, u32 arg1);
void AudioManager_initSelf(u32 self, u32 arg1);
u32 fn_1_207070(u32 self, u32 arg1);
void* fn_1_2070EC(u8* self, s32 flag);
void* fn_1_20712C(u8* self, s32 flag);
u32 AudioManager_createAudioInstances(u32 self);
void AudioManager_loadControlsGroup();
void AudioManager_calc(u32 self);
u32 AudioManager_startSound_80717744(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_holdSound_8071778C(u32 self, u32 arg1, u32 arg2);
void AudioManager_enterHBM();
void AudioManager_exitHBM(u32 self, u32 arg1);
void AudioManager_audioUtilityCallback(u32 self);
void lock__Q25Audio7ManagerFv(u8* self);
void AudioManager_unlock(u8* self);
void AudioManager_pauseOnDVDBusy(u32 self);
void AudioManager_setupMemoryArchive(u32 self);
u32 AudioManager_holdSound_807179C4(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_holdSound_807179F8(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_prepareSound_80717A68(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_prepareSound_80717A9C(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_startSound_80717B0C(u32 self, u32 arg1, u32 arg2);
u32 AudioManager_startSound_80717B40(u32 self, u32 arg1, u32 arg2);

// 0x807177d4 (0x78B) | Audio::Manager::EnterHBM
void AudioManager_enterHBM() {
    u32 v0, v1, v2, v3;
    AudioUtility_HBM_enter();
    v1 = *(u32*)(sInstance__Q25Audio14RaceRSARPlayer);
    v1 = *(u32*)((u8*)v1 + 0x10);
    v0 = v1 - 0x35;
    if ((u32)v0 <= (u32)5) goto L_0020745C;
    v0 = v1 - 0x19;
    if ((u32)v0 <= (u32)4) goto L_0020745C;
    if ((s32)v1 != 0xD) return;
L_0020745C:
    v1 = *(u32*)(sInstance__Q25Audio12SinglePlayer);
    v1 = *(u32*)((u8*)v1 + 0x1C);
    if ((s32)v1 == 0) return;
    v1 = *(u32*)(u8*)v1;
    if ((s32)v1 == 0) return;
    v2 = 1;
    v3 = 1;
    BasicSound_Pause(v1, v2, v3);
}

// 0x8071784c (0x88B) | Audio::Manager::ExitHBM
void AudioManager_exitHBM(u32 self, u32 arg1) {
    if (arg1 - 1 <= 1u) {
        AudioUtility_HBM_exit(0);
        *(u8*)((u8*)self + 0x8A5) = 1;
        THPPlayerSetVolume(0, 0);
        return;
    }
    u32 p = *(u32*)(sInstance__Q25Audio14RaceRSARPlayer);
    u8 val = 0;
    if (p != 0 && *(s32*)(lbl_1_bss_5174) == 2) {
        val = *(u8*)((u8*)p + 0x14);
    }
    AudioUtility_HBM_exit(val == 0);
}

// 0x807178d4 (0x14B) | Audio::Manager::AudioUtilityCallback
void AudioManager_audioUtilityCallback(u32 self) {
    if ((s32)self == 1) {
        AudioReverbMgr_play(*(u32*)(lbl_1_bss_4C78));
    }
}

// 0x807178ec (0xCB) | Audio::Manager::Lock
void lock__Q25Audio7ManagerFv(u8* self) {
    *(u8*)(self + 0x8A5) = 1;
}

// 0x807178f8 (0xCB) | Audio::Manager::Unlock
void AudioManager_unlock(u8* self) {
    *(u8*)(self + 0x8A5) = 0;
}

// 0x80717904 (0xB0B) | Audio::Manager::PauseOnDVDBusy
void AudioManager_pauseOnDVDBusy(u32 self) {
    u32 s0, s1, s2, s3;
    u32 v0, v1, v2;
    s3 = self;
    v1 = *(u32*)(sInstance__Q23EGG14AsyncDvdStatus);
    v0 = *(u8*)((u8*)self + 0x8A4);
    s1 = *(u8*)((u8*)v1 + 0x51);
    if ((u32)s1 == (u32)v0) goto L_002075DC;
    self = *(u32*)(sInstance__Q26System11HomeMenuMgr);
    if ((s32)self != 0) {
        v0 = *(u8*)((u8*)self + 0x4C);
    } else {
        v0 = 1;
    }
    if ((s32)v0 != 0) goto L_002075DC;
    s2 = 0;
    s0 = (u32)sInstance__Q25Audio7Manager;
L_002075B4:
    self = *(u32*)(sInstance__Q25Audio7Manager);
    v1 = s2;
    self = *(u32*)((u8*)self + 0x5BC);
    self = (u32)SoundArchivePlayer_GetSoundPlayer(self, v1);
    v1 = s1;
    v2 = 0;
    self = (u32)SoundPlayer_PauseAllSound(self, v1, v2);
    s2 = s2 + 1;
    if ((u32)s2 < 0xB) goto L_002075B4;
L_002075DC:
    *(u8*)((u8*)s3 + 0x8A4) = (u8)s1;
    return;
}

// 0x807179b4 (0x10B) | Audio::Manager::SetupMemoryArchive
// vtable: lbl_1_data_16548+0xA8
void AudioManager_setupMemoryArchive(u32 self) {
    ((_VC_0_90_1_0_void*)self)->call();
}

// 0x807179c4 (0x34B) | Audio::Manager::HoldSound
// vtable: lbl_1_data_16548+0x78
u32 AudioManager_holdSound_807179C4(u32 self, u32 arg1, u32 arg2) {
    return SoundStartable_detail_HoldSound(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, arg2, 0) == 0;
}

// 0x807179f8 (0x70B) | Audio::Manager::HoldSound(str)
// vtable: lbl_1_data_16548+0x7C
u32 AudioManager_holdSound_807179F8(u32 self, u32 arg1, u32 arg2) {
    u32 arc = *(u32*)((u8*)self + 8);
    u32 id = -1;
    if (arc != 0) {
        id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(arc, arg2);
    }
    return SoundStartable_detail_HoldSound(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, id, 0) == 0;
}

// 0x80717a68 (0x34B) | Audio::Manager::PrepareSound
// vtable: lbl_1_data_16548+0x6C
u32 AudioManager_prepareSound_80717A68(u32 self, u32 arg1, u32 arg2) {
    return detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, arg2, 0) == 0;
}

// 0x80717a9c (0x70B) | Audio::Manager::PrepareSound(str)
// vtable: lbl_1_data_16548+0x70
u32 AudioManager_prepareSound_80717A9C(u32 self, u32 arg1, u32 arg2) {
    u32 arc = *(u32*)((u8*)self + 8);
    u32 id = -1;
    if (arc != 0) {
        id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(arc, arg2);
    }
    return detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, id, 0) == 0;
}

// 0x80717b0c (0x34B) | Audio::Manager::StartSound
// vtable: lbl_1_data_16548+0x60
u32 AudioManager_startSound_80717B0C(u32 self, u32 arg1, u32 arg2) {
    return detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, arg2, 0) == 0;
}

// 0x80717b40 (0x70B) | Audio::Manager::StartSound(str)
// vtable: lbl_1_data_16548+0x64
u32 AudioManager_startSound_80717B40(u32 self, u32 arg1, u32 arg2) {
    u32 arc = *(u32*)((u8*)self + 8);
    u32 id = -1;
    if (arc != 0) {
        id = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(arc, arg2);
    }
    return detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(*(u32*)((u8*)self + 0x4C4) + 0xC, arg1, id, 0) == 0;
}

} // extern "C"
