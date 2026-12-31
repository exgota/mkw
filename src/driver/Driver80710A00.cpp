#include <rk_types.h>
#include <egg/math/eggMatrix.hpp>
#include <kart/KartObjectManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_1_0_int {
    virtual u32 call() = 0;
};
struct _VC_0_C_1_0_void {
    virtual void _p0() = 0;
    virtual void call() = 0;
};
struct _VC_0_10_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call() = 0;
};
struct _VC_0_14_1_0_int {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual u32 call() = 0;
};
struct _VC_0_18_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void call() = 0;
};
struct _VC_0_20_3_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void call(u32, u32) = 0;
};
struct _VC_0_B0_3_0_void {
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
    virtual void _p39() = 0;
    virtual void _p40() = 0;
    virtual void _p41() = 0;
    virtual void call(u32, u32) = 0;
};
struct _VC_0_B4_3_1_void {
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
    virtual void _p39() = 0;
    virtual void _p40() = 0;
    virtual void _p41() = 0;
    virtual void _p42() = 0;
    virtual void call(u32, u32, f32) = 0;
};
struct _VC_0_B4_4_1_void {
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
    virtual void _p39() = 0;
    virtual void _p40() = 0;
    virtual void _p41() = 0;
    virtual void _p42() = 0;
    virtual void call(u32, u32, u32, f32) = 0;
};


class RaceCamera {
public:
    void getViewMatrixAt(EGG::Matrix34f& mtx, EGG::Vector3f* pos, f32 f);
};
struct CamMtx {
    virtual EGG::Matrix34f* getMtx();
};
struct AudioListenerStub {
    u8 pad[0x58];
};
struct AudioMgrStub {
    u8 pad00[0x5BC];
    u32 soundArchivePlayer;
    u8 pad5C0[0x6E4 - 0x5C0];
    AudioListenerStub listeners[4]; // 0x6E4
    u8 pad844[4];
    u32 playerCount;                // 0x848
    u8 pad84C[0x8A4 - 0x84C];
    u8 unk8A4;                      // 0x8A4
    u8 pad8A5[0x8BC - 0x8A5];
    f32 f8BC;
    f32 getF8BC() const { return f8BC; }
};
struct CameraMgrStub {
    u8 pad00[0x18];
    RaceCamera** cameras;
    RaceCamera* getCam(s32 i) { return cameras[i]; }
};
struct AwardDemoCamStub {
    u8 pad00[0x28];
    s32 state;
    s32 getState() const { return state; }
};
struct AudioRaceMgr {
    u8 pad00[0x48];
    s32 gameType;        // 0x48
    u8 playerCount;      // 0x4C
    u8 pad4D[0x84 - 0x4D];
    EGG::Matrix34f mtx[4]; // 0x84..0x144
    EGG::Vector3f pos[4];  // 0x144..0x174
    u8 pad174;
    u8 unk175;           // 0x175
};

extern "C" {

// External data / rodata / bss references
extern u8 __vt__Q26System4Time[];
extern u8 jumptable_1_data_163E0[];
extern AwardDemoCamStub* spInstance__17RKAwardDemoCamera;
extern u8 lbl_1_bss_4C38[];
extern u8 lbl_1_bss_4C40[];
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern u8 lbl_1_bss_4C4C[];
extern u8 lbl_1_bss_4FC0[];
extern u8 lbl_1_bss_4FD0[];
extern u8 lbl_1_bss_4FD4[];
extern u8 sInstance__Q25Audio16PlayersVolumeMgr[];
extern u8 lbl_1_bss_5110[];
extern u8 lbl_1_bss_5118[];
extern u8 lbl_1_bss_5128[];
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern AudioMgrStub* sInstance__Q25Audio7Manager;
extern u8 lbl_1_bss_51C0[];
extern u8 lbl_1_bss_51C8[];
extern u8 sInstance__Q25Sound18DriverSoundManager[];
extern u8 lbl_1_data_163D0[];
extern u8 lbl_1_data_1640C[];
extern u8 lbl_1_data_16418[];
extern u8 lbl_1_data_1643C[];
extern u8 lbl_1_data_16610[];
extern u8 lbl_1_rodata_12660[];
extern u8 lbl_1_rodata_12760[]; // 1
extern u8 lbl_1_rodata_12764[]; // 0
extern u8 lbl_1_rodata_12768[]; // 0.01
extern u8 lbl_1_rodata_1276C[]; // 40.743664
extern const f32 lbl_1_rodata_12770;
extern u8 lbl_1_rodata_12778[];
extern u8 lbl_1_rodata_127DC[]; // 1
extern const f32 lbl_1_rodata_127E0; // 0.2
extern u8 lbl_1_rodata_127E4[];
extern u8 lbl_1_rodata_127E8[];
extern u8 ptr_Nwc24Manager__6System[];
extern u8 spInstance__12RaceAmbience[];
extern CameraMgrStub* spInstance__13CameraManager;

// External function declarations
extern void DetachSound__Q34nw4r3snd11SoundHandleFv(u32);
extern u32 Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode(u32, u32);
extern u32 Insert__Q44nw4r2ut6detail12LinkListImplFQ54nw4r2ut6detail12LinkListImpl8IteratorPQ34nw4r2ut12LinkListNode(u32, u32, u32);
extern u32 List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32, u32);
extern void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(u32, u32);
extern f32 SinFIdx__Q24nw4r4mathFf(f32);
extern u32 SoundArchivePlayer_GetSoundPlayer(u32, u32);
extern u32 Stop__Q44nw4r3snd6detail10BasicSoundFi(u32, u32);
extern void __construct_array(u32, u32, u32, u32);
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern void __ct__Q23EGG8Vector3fFv();
extern void __destroy_arr(u32, u32, u32, u32);
extern void __dl__FPv(u32);
extern u32 __dt__Q23EGG8DisposerFv(u32, u32);
extern u32 __dt__Q23EGG8Vector3fFv(u32, u32);
extern u32 __nw__FUl(u32);
extern u32 getSoundId__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 func_80632080__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 fn_1_1E6720(u32);
extern void fn_1_1E67A8(u32);
extern u32 AudioItemWarningMgr_createInstance();
extern u32 AudioItemWarningMgr_destroyInstance(u32, u32);
extern void AudioItemWarningMgr_init(u32, u32);
extern void AudioItemWarningMgr_Shutdown(u32);
extern u32 playSound__Q25Audio12SinglePlayerFUls(u32, u32, u32);
extern u32 prepareSound__Q25Audio12SinglePlayerFUlb(u32, u32, u32);
extern u32 fn_1_1E8B24(u32, u32, u32);
extern u32 SinglePlayer_playPreparedSound(u32, u32);
extern u32 stopSound__Q25Audio12SinglePlayerFl(u32, u32);
extern f32 fn_1_1E9AC4(u32, u32, u32, f32);
extern u32 AudioRaceAmbienceMgr_createInstance();
extern u32 AudioRaceAmbienceMgr_destroyInstance(u32, u32);
extern void AudioRaceAmbienceMgr_init(u32, u32);
extern u32 fn_1_1EB910(u32);
extern f32 AudioRaceAmbienceMgr_update(u32);
extern u32 fn_1_1EC9C0(u32, u32, u32);
extern void AudioLinkedRaceActor_toggle(u32, u32);
extern u32 fn_1_1F47C8(u32);
extern void fn_1_1FC4FC(u32);
extern u32 fn_1_1FE378(u32);
extern void fn_1_1FEF54(u32);
extern void fade__Q25Audio16PlayersVolumeMgrFb(u32, u32);
extern u32 AudioRSARPlayer_isDemo();
extern void AudioTrack_setValue(u32, f32, f32);
extern u32 AudioEchoMgr_createInstance();
extern u32 AudioEchoMgr_destroyInstance(u32, u32);
extern void AudioEchoMgr_init(u32, f32, f32);
extern void AudioEchoMgr_Shutdown(u32);
extern void AudioEchoMgr_update(u32);
extern u32 AudioSoundTriggerMgr_createInstance();
extern u32 AudioSoundTriggerMgr_destroyInstance(u32, u32);
extern void AudioSoundTriggerMgr_Shutdown(u32);
extern u32 AudioSoundTriggerMgr_update(u32);
extern u32 fn_1_27CBF0(u32);
extern u32 TeamVSLeaderboardBasePage_calcTeamScoreDiff();
extern u32 fn_1_35802C(u32);
extern void fn_1_3581A0(u32);
extern void fn_1_3581D8(u32);
extern u32 isEnding__17RKAwardDemoCameraCFv(u32);
extern void getViewMatrixAt__10RaceCameraFRQ23EGG9Matrix34fPQ23EGG8Vector3ff(u32, u32, u32, f32);
extern void Sound3DListener_SetMatrix(void* listener, const nw4r::math::MTX34& mtx);
extern void Sound3DListener_ResetMatrix(u32);
extern void SoundPlayer_SetVolume(u32, f32);
extern void __ct__Q23EGG10AudioTrackFv(u32);
extern f32 applyValueChange__Q23EGG10AudioTrackFUlf(u32, u32, f32);
extern u32 getCompetitionWrapper(u32, u32);
extern void qsort(u32, u32, u32, u32);

// Forward declarations for intra-TU calls
u32 fn_1_1FF4C8(u32 self);
u32 AudioItemAlterationMgr_disposer__dt(u32 self, u32 arg1);
u32 AudioItemAlterationMgr_createInstance();
void* fn_1_1FF6C8(u8* self, s32 flag);
u32 AudioItemAlterationMgr_destroyInstance(u32 self, u32 arg1);
u32 AudioItemAlterationMgr_destroy(u32 self, u32 arg1);
f32 AudioItemAlterationMgr_init(u32 self);
bool AudioItemAlterationMgr_isDemo();
f32 AudioItemAlterationMgr_update(u32 self);
u32 AudioItemAlterationMgr_resetItemState(u32 self, u32 arg1);
void AudioItemAlterationMgr_updateStatus(u32 self);
f32 AudioItemAlterationMgr_setAudioAlteration(u32 self);
u32 AudioItemAlterationMgr_getCourseSoundId();
f32 AudioItemAlterationMgr_calcStatus2Values(u32 self, u32 arg1);
void AudioItemAlterationMgr_playStarMusic(u32 self);
void fn_1_1FFF34(u8* self);
void AudioItemAlterationMgr_playMegaMusic(u32 self);
u32 AudioRaceMgr_disposer__dt(u32 self, u32 arg1);
u32 SndThing_createInstance();
u32 AudioRaceMgr_destroyInstance(u32 self, u32 arg1);
u32 AudioActorHolder_compare(u32 self, u32 arg1);
u32 AudioRaceMgr_construct(u32 self);
void* fn_1_2004F4(u8* self, s32 flag);
u32 AudioRaceMgr_destroy(u32 self, u32 arg1);
void AudioRaceMgr_init(struct RaceMgrInit* self);
void AudioRaceMgr_Shutdown(u32 self);
void AudioRaceMgr_calc(u32 self);
void fn_1_200CEC(AudioRaceMgr* self, CamMtx* cam);
void AudioRaceMgr_updatePlayerMatrix(struct AudioRaceMgr* self);
void fn_1_200F48(u32 self);
void fn_1_200FDC(u32 self);
void AudioRaceMgr_startRace(u32 self);
void AudioRaceMgr_updateActors(u32 self);
void AudioRaceMgr_updateLocalPlayerParams(u32 self);
bool AudioRaceMgr_isAPlayerSquishedOrSmall(u32 self);
bool AudioRaceMgr_isAPlayerInStar(u32 self);
bool AudioRaceMgr_isAPlayerInMega(u32 self);
void fn_1_201460(u32 self);
void fn_1_2014A8(u32 self);
void AudioRaceMgr_setNonTrackVolumes(f32 farg0);
f32 AudioRaceMgr_setEngineVolume(u32 self, u32 arg1, f32 farg0);
void AudioRaceMgr_setNonTrackAndEngineVolume(u32 self, f32 farg0);
u32 AudioRaceMgr_setRaceState(u32 self, u32 arg1);
u32 fn_1_201E0C(u32 self);
void fn_1_202098(u32 self);
u32 fn_1_2020F4(u32 self);
void fn_1_20218C(u32 self);
u32 AudioRaceMgr_checkRaceState(u32 self);
void fn_1_202728(u32 self);
void AudioRaceMgr_sortAndToggleActors(u32 self);
void AudioRaceMgr_setKartSound(u32 self, u32 arg1);
f32 fn_1_2033F4(u32 self);
s32 fn_1_203438();
void fn_1_203440(u32 self);

// 0x8070f87c (0x3CB)

// 0x80710a00 (0x1ACB) | Audio::RaceMgr::Init
static inline void SetCourseAndPlayers(u32 courseId, u8 playerCount) {
    *(u32*)lbl_1_bss_4FD0 = courseId;
    *(u8*)lbl_1_bss_4FD4 = playerCount;
}
struct RaceMgrInit {
    u8 pad00[0x10];
    u32 courseId;
    u8 pad14[0x1C];
    u8 time[0xC];
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
    u32 state;
    u32 gameMode;
    u32 gameType;
    u8 playerCount;
    u8 kartCount;
    u8 localCount;
    u8 unk4F;
    s16 unk50;
};
void AudioRaceMgr_init(RaceMgrInit* self) {
    self->courseId = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    fn_1_1E6720(*(u32*)lbl_1_bss_4C38);
    AudioItemAlterationMgr_init(*(u32*)lbl_1_bss_5110);
    AudioRaceAmbienceMgr_init(*(u32*)spInstance__12RaceAmbience, self->courseId);
    AudioEchoMgr_init(*(u32*)lbl_1_bss_51C0, *(f32*)lbl_1_rodata_127DC, lbl_1_rodata_12770);
    SetCourseAndPlayers(self->courseId, self->playerCount);
    if (AudioRSARPlayer_isDemo() != 0)
        return;
    self->unk3D = 0;
    self->unk3C = 0;
    self->unk3E = 0;
    self->unk3F = 0;
    fn_1_1FEF54(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
    sInstance__Q25Audio7Manager->playerCount = self->playerCount;
    u8 playerCount = self->playerCount;
    self->kartCount = Kart::KartObjectManager::spInstance->getCount();
    AudioItemWarningMgr_init(*(u32*)lbl_1_bss_4C40, playerCount);
    s32 localCount = 0;
    for (u8 i = 0; i < self->kartCount; i++) {
        Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(i);
        if (kart->isLocal()) {
            localCount++;
        }
    }
    self->localCount = localCount;
    self->unk4F = 0;
    self->unk50 = -1;
    self->gameMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    self->gameType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode;
    u32 state = func_80632080__Q22UI7SectionFQ22UI9SectionId(*(u32*)(*(u32*)sInstance__Q25Audio14RaceRSARPlayer + 0x10));
    AudioRaceMgr_setRaceState((u32)self, state);
    System::RaceManager::spInstance->getTime((System::Time*)self->time);
    fn_1_35802C(*(u32*)sInstance__Q25Sound18DriverSoundManager);
}

// 0x80710bac (0xF4B) | Audio::RaceMgr::Shutdown
struct RaceMgrSound {
    u32 unk00;
    u32 unk04;
    virtual void v08();
};
void AudioRaceMgr_Shutdown(u32 self) {
    fn_1_1EB910(*(u32*)spInstance__12RaceAmbience);
    AudioSoundTriggerMgr_Shutdown(*(u32*)lbl_1_bss_51C8);
    AudioEchoMgr_Shutdown(*(u32*)lbl_1_bss_51C0);
    AudioItemWarningMgr_Shutdown(*(u32*)lbl_1_bss_4C40);
    if (AudioRSARPlayer_isDemo() != 0)
        return;
    u32 cur = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, 0);
    u32 next = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, cur);
    while (cur != 0) {
        ((_VC_0_C_1_0_void*)cur)->call();
        cur = next;
        next = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, next);
    }
    *(u16*)lbl_1_bss_4FC0 = 0;
    ((RaceMgrSound*)(self + 0x54))->v08();
    fn_1_3581A0(*(u32*)sInstance__Q25Sound18DriverSoundManager);
}

// 0x80710ca0 (0x400B) | Audio::RaceMgr::Calc
static inline void inline_202098(u32 self) {
    System::RaceManager* rman = System::RaceManager::spInstance;
    u32 isMode6 = 0;
    System::RaceConfig* rcfg = System::RaceConfig::spInstance;
    u32 flag = rman->spectatorMode;
    System::RaceConfig::Settings::CameraMode mode = rcfg->mRaceScenario.mSettings.mCameraMode;
    u32 isRace = ((u32)(-(s32)flag) | flag) >> 31;
    if (mode == System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
        isMode6 = 1;
    }
    if (isRace || isMode6) {
        *(u8*)(self + 0x70) = 1;
    } else {
        *(u8*)(self + 0x70) = 0;
    }
}
static inline void inline_20218C(u32 self) {
    if (*(u8*)(self + 0x71) == 1)
        return;
    u32 state = *(u32*)(self + 0x40);
    if ((s32)state < (s32)2)
        return;
    if ((s32)state > (s32)3)
        return;
    u32 handle = *(u32*)(*(u32*)sInstance__Q25Audio12SinglePlayer + 0x1C);
    if (handle == 0)
        return;
    u32 snd = *(u32*)handle;
    u8 playing = 0;
    if (snd != 0 && ((_VC_0_14_1_0_int*)snd)->call() != 0)
        playing = 1;
    *(u8*)(self + 0x71) = playing;
}
static inline void inline_200FDC(u32 self) {
    u32 handle = *(u32*)(*(u32*)sInstance__Q25Audio12SinglePlayer + 0x1C);
    if (handle != 0) {
        u32 snd = *(u32*)handle;
        u32 id = (snd != 0) ? *(u32*)(snd + 0x90) : (u32)-1;
        if (id == 0x54 || id == 0xCF) {
            return;
        }
    }
    u8 count = *(u8*)(self + 0x4E);
    u8 i;
    for (i = 0; i < count; i++) {
        System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(i);
        if (!player->hasFinished())
            return;
    }
    *(u8*)(self + 0x4F) = 1;
}
static inline void inline_2010F0(u32 self) {
    if (*(u8*)(self + 0x70) != 0)
        return;
    u32 node = 0;
    while ((node = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, node)) != 0)
        ((_VC_0_10_1_0_void*)node)->call();
}
struct RaceMgrFadeInl {
    u32 unk00;
    u32 unk04;
    virtual void v08();
    virtual void v0C(u32);
};
static inline void inline_2014A8(u32 self) {
    bool active = (*(s32*)(self + 0x60) != 0);
    ((RaceMgrFadeInl*)(self + 0x54))->v0C(*(u32*)(self + 0x60));
    AudioTrack_setValue(self + 0x54, lbl_1_rodata_12770, *(f32*)lbl_1_rodata_127DC);
    if (active) {
        f32 vol = *(f32*)(self + 0x68);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 2), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 6), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 3), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 4), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 5), vol);
    }
}
static inline void inline_2033F4(u32 self) {
    if (*(u32*)(self + 0x2C) != 0) {
        fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 4, 0, lbl_1_rodata_12770);
    } else {
        fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 4, 0, *(f32*)lbl_1_rodata_127DC);
    }
}
static inline void inline_203440(u32 self) {
    s32 sec = *(s32*)(*(u32*)sInstance__Q25Audio14RaceRSARPlayer + 0x10);
    if ((sec >= 0x35 && sec <= 0x38) || sec == 0xD) {
        if (*(s32*)(self + 0x48) != 0xC) {
            u32 ending = isEnding__17RKAwardDemoCameraCFv((u32)spInstance__17RKAwardDemoCamera);
            if (!ending && *(u8*)(self + 0x176) == 1) {
                fade__Q25Audio16PlayersVolumeMgrFb(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 0);
            }
            *(u8*)(self + 0x176) = ending;
        }
    }
}
void AudioRaceMgr_calc(u32 self) {
    if (*(u8*)((u32)sInstance__Q25Audio7Manager + 0x8A4) != 0)
        return;
    inline_202098(self);
    AudioRaceAmbienceMgr_update(*(u32*)spInstance__12RaceAmbience);
    AudioItemAlterationMgr_update(*(u32*)lbl_1_bss_5110);
    AudioSoundTriggerMgr_update(*(u32*)lbl_1_bss_51C8);
    AudioEchoMgr_update(*(u32*)lbl_1_bss_51C0);
    fn_1_1E67A8(*(u32*)lbl_1_bss_4C38);
    if (AudioRSARPlayer_isDemo() != 0)
        return;
    inline_20218C(self);
    AudioRaceMgr_updateLocalPlayerParams(self);
    AudioRaceMgr_updatePlayerMatrix((AudioRaceMgr*)self);
    inline_200FDC(self);
    inline_2010F0(self);
    AudioRaceMgr_sortAndToggleActors(self);
    fn_1_3581D8(*(u32*)sInstance__Q25Sound18DriverSoundManager);
    inline_2014A8(self);
    AudioRaceMgr_checkRaceState(self);
    inline_2033F4(self);
    inline_203440(self);
    if (*(s32*)(self + 0x40) == 7) {
        s16 timer = *(s16*)(self + 0x50);
        if (timer > 0) {
            *(s16*)(self + 0x50) = timer - 1;
        } else if (timer == 0) {
            u32 snd = fn_1_201E0C(self);
            playSound__Q25Audio12SinglePlayerFUls(*(u32*)sInstance__Q25Audio12SinglePlayer, snd, 0);
            *(s16*)(self + 0x50) = -1;
        }
    }
}

// 0x807110a0 (0xF8B)
static inline void getCamViewMatrix(s32 i, EGG::Matrix34f& m, EGG::Vector3f* p, f32 f) {
    (spInstance__13CameraManager)->getCam(i)->getViewMatrixAt(m, p, f);
}

void fn_1_200CEC(AudioRaceMgr* self, CamMtx* cam) {
    if (self->unk175 == 1) {
        self->unk175 = 0;
    } else {
        self->mtx[0].copyFrom(*cam->getMtx());
        const EGG::Matrix34f& mtx = self->mtx[0];
        EGG::Vector3f pos;
        mtx.getBase(3, pos);
        self->pos[0].set(pos.x, pos.y, -pos.z);
        Sound3DListener_SetMatrix(&sInstance__Q25Audio7Manager->listeners[0], mtx);
        self->unk175 = 1;
    }
}

// 0x80711198 (0x164B) | Audio::RaceMgr::UpdatePlayerMatrix
void AudioRaceMgr_updatePlayerMatrix(AudioRaceMgr* self) {
    if (AudioRSARPlayer_isDemo() != 0)
        return;

    for (s32 i = 0; i < self->playerCount; i++) {
        EGG::Vector3f pos = self->pos[i];
        if (spInstance__17RKAwardDemoCamera == 0 ||
            (spInstance__17RKAwardDemoCamera)->getState() < 0) {
            switch (self->gameType) {
            case 0:
                getCamViewMatrix(i, self->mtx[i], &pos, (sInstance__Q25Audio7Manager)->getF8BC());
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                getCamViewMatrix(i, self->mtx[i], &pos, lbl_1_rodata_12770);
                break;
            default:
                getCamViewMatrix(i, self->mtx[i], &pos, lbl_1_rodata_127E0);
                break;
            }
            Sound3DListener_SetMatrix(
                &(sInstance__Q25Audio7Manager)->listeners[i], self->mtx[i]);
        }
        self->pos[i] = pos;
    }
}

// 0x807112fc (0x94B)
void fn_1_200F48(u32 self) {
    int i = 0;
    u32 snd = (u32)sInstance__Q25Audio7Manager + 0x6E4;
    for (; i < 4; i++, snd += 0x58) {
        Sound3DListener_ResetMatrix(snd);
    }
    u32 node = 0;
    while ((node = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, node)) != 0)
        ((_VC_0_18_1_0_void*)node)->call();
}

// 0x80711390 (0x88B)
void fn_1_200FDC(u32 self) {
    u32 handle = *(u32*)(*(u32*)sInstance__Q25Audio12SinglePlayer + 0x1C);
    if (handle != 0) {
        u32 snd = *(u32*)handle;
        u32 id = (snd != 0) ? *(u32*)(snd + 0x90) : (u32)-1;
        if (id == 0x54 || id == 0xCF) {
            return;
        }
    }
    u8 i;
    u8 count = *(u8*)(self + 0x4E);
    for (i = 0; i < count; i++) {
        System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(i);
        if (!player->hasFinished())
            return;
    }
    *(u8*)(self + 0x4F) = 1;
}

// 0x80711418 (0x8CB) | Audio::RaceMgr::StartRace
void AudioRaceMgr_startRace(u32 self) {
    if (AudioRSARPlayer_isDemo() != 0)
        return;
    u32 sec = *(u32*)(*(u32*)sInstance__Q25Audio14RaceRSARPlayer + 0x10);
    if (sec - 0x32 <= 2u)
        return;
    AudioRaceMgr_setRaceState(self, 4);
    fn_1_1EC9C0(*(u32*)spInstance__12RaceAmbience, 0x368, 0x12C);
    fn_1_1EC9C0(*(u32*)spInstance__12RaceAmbience, 0x339, 0x12C);
    fn_1_1EC9C0(*(u32*)spInstance__12RaceAmbience, 0x30C, 0x12C);
}

// 0x807114a4 (0x70B) | Audio::RaceMgr::UpdateActors
void AudioRaceMgr_updateActors(u32 self) {
    if (*(u8*)(self + 0x70) != 0)
        return;
    u32 node = 0;
    while ((node = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x78, node)) != 0)
        ((_VC_0_10_1_0_void*)node)->call();
}

// 0x80711514 (0x154B) | Audio::RaceMgr::UpdateLocalPlayerParams
struct FourBytes {
    u8 b[4];
};
void AudioRaceMgr_updateLocalPlayerParams(u32 self) {
    FourBytes ids = *(FourBytes*)lbl_1_rodata_127E4;
    FourBytes places = *(FourBytes*)lbl_1_rodata_127E8;
    u8* pIds = ids.b;
    u8 bestPlace = 0xFF;
    u8 bestId = 0xFF;
    for (u8 i = 0; i < *(u8*)(self + 0x4C); i++) {
        s8 hud = System::RaceConfig::spInstance->getHudPlayerId(i);
        if (hud < 0) {
            pIds[i] = 0xFF;
            places.b[i] = 0xFF;
        } else {
            pIds[i] = (u8)hud;
            System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer((u8)hud);
            places.b[i] = (u8)player->position;
        }
    }
    for (u8 j = 0; j < *(u8*)(self + 0x4C); j++) {
        if (places.b[j] <= bestPlace) {
            bestPlace = places.b[j];
            bestId = ids.b[j];
        }
    }
    *(u8*)(self + 0x3D) = *(u8*)(self + 0x3C);
    System::RaceManagerPlayer* winner = System::RaceManager::spInstance->getPlayer(bestId);
    *(u8*)(self + 0x3C) = winner->maxLap;
    *(u8*)(self + 0x3E) = bestPlace;
    *(u8*)(self + 0x3F) = bestId;
}

// 0x80711668 (0xC4B) | Audio::RaceMgr::IsAPlayerSquishedOrSmall
struct RaceMgrKarts {
    u8 pad00[0x18];
    u32 karts[4];
    u8 kartCount;
    u8 pad29[0x17];
    s32 state;
};
static inline bool anyKartHasFlag8(RaceMgrKarts* mgr, u32 mask) {
    for (s32 i = 0; i < mgr->kartCount; i++) {
        u32 p = *(u32*)(*(u32*)(*(u32*)(mgr->karts[i] + 0xDC)) + 4);
        if (*(u32*)(p + 8) & mask) {
            return true;
        }
    }
    return false;
}

static inline bool anyKartHasFlagC(RaceMgrKarts* mgr, u32 mask) {
    for (s32 i = 0; i < mgr->kartCount; i++) {
        u32 p = *(u32*)(*(u32*)(*(u32*)(mgr->karts[i] + 0xDC)) + 4);
        if (*(u32*)(p + 0xC) & mask) {
            return true;
        }
    }
    return false;
}

bool AudioRaceMgr_isAPlayerSquishedOrSmall(u32 self) {
    RaceMgrKarts* mgr = (RaceMgrKarts*)self;
    if (mgr->state == 4 || mgr->state == 6) {
        if (anyKartHasFlagC(mgr, 0x80u))
            return true;
        if (anyKartHasFlagC(mgr, 0x10000u))
            return true;
        return false;
    }
    return false;
}

// 0x8071172c (0x74B) | Audio::RaceMgr::IsAPlayerInStar
bool AudioRaceMgr_isAPlayerInStar(u32 self) {
    RaceMgrKarts* mgr = (RaceMgrKarts*)self;
    if (mgr->state == 4 || mgr->state == 6) {
        if (anyKartHasFlag8(mgr, 0x80000000u))
            return true;
        return false;
    }
    return false;
}

// 0x807117a0 (0x74B) | Audio::RaceMgr::IsAPlayerInMega
bool AudioRaceMgr_isAPlayerInMega(u32 self) {
    RaceMgrKarts* mgr = (RaceMgrKarts*)self;
    if (mgr->state == 4 || mgr->state == 6) {
        if (anyKartHasFlagC(mgr, 0x8000u))
            return true;
        return false;
    }
    return false;
}

// 0x80711814 (0x48B)
void fn_1_201460(u32 self) {
    for (u8 i = 0; i < *(u8*)(self + 0x4E); i++) {
        System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(i);
        if (!player->hasFinished())
            return;
    }
    *(u8*)(self + 0x4F) = 1;
}

// 0x8071185c (0x104B)
struct RaceMgrFade {
    u32 unk00;
    u32 unk04;
    virtual void v08();
    virtual void v0C(u32);
};
void fn_1_2014A8(u32 self) {
    bool active = (*(s32*)(self + 0x60) != 0);
    ((RaceMgrFade*)(self + 0x54))->v0C(*(u32*)(self + 0x60));
    AudioTrack_setValue(self + 0x54, lbl_1_rodata_12770, *(f32*)lbl_1_rodata_127DC);
    if (active) {
        f32 vol = *(f32*)(self + 0x68);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 2), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 6), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 3), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 4), vol);
        SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(*(u32*)((u32)sInstance__Q25Audio7Manager + 0x5BC), 5), vol);
    }
}

// 0x80711960 (0xACB) | Audio::RaceMgr::SetNonTrackVolumes
void AudioRaceMgr_setNonTrackVolumes(f32 vol) {
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 2), vol);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 6), vol);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 3), vol);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 4), vol);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 5), vol);
}


} // extern "C"
