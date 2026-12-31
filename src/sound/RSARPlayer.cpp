#include <rk_types.h>
#include <kart/KartObjectManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
extern "C" {
extern const f32 lbl_1_rodata_12800[1];
const f32 lbl_1_rodata_12800[1] = { 0.0f };
}
#define sZero (lbl_1_rodata_12800[0])

struct RSARPlayerView {
    void* vtable;
    u32 pageId;
    s32 state;
    u8 unk_0C;
    u8 unk_0D[3];
    s32 sectionId;
    u8 paused;
    u8 flags15[4];
    u8 unk_19[3];
};

struct SectionView {
    s32 sectionId;
};

struct SectionMgrView {
    SectionView* curSection;
};

struct SinglePlayerView {
    u8 unk_00[0x10];
    u8 unk_10;
    u8 unk_11[0xB];
    void** handle;
    u8 unk_20[6];
    s16 delayTimer;
};

struct _VC_0_10_1_0_int {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual u32 call() = 0;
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
struct _VC_0_24_3_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void call(u32, u32) = 0;
};
struct _VC_0_28_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void call() = 0;
};
struct _VC_0_2C_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void call() = 0;
};
struct _VC_0_34_1_0_int {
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
    virtual u32 call() = 0;
};
struct _VC_0_B0_3_0_int {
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
    virtual bool call(u32, u32) = 0;
};
struct VC_B4 {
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
    virtual u32 call(u32 a, u32 b);
};
struct MenuSoundHandleView {
    u8* sound;
    u32 GetId() const { return sound != 0 ? *(u32*)(sound + 0x90) : (u32)-1; }
};

struct ReverbParams {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    s32 i14;
    f32 f18;
    s32 i1C;
    f32 f20;
    f32 f24;
};

struct BasicSound {
    u8 pad[0x88];
    u32 mPlayTime;
    u32 pad8C;
    u32 id;
    u32 GetId() const { return id; }
    u32 GetPlayTime() const { return mPlayTime; }
};

extern "C" {
extern u32 Stop__Q44nw4r3snd6detail10BasicSoundFi(u32, s32);
}

struct SoundHandle {
    BasicSound* mSound;
    bool IsAttachedSound() const { return mSound != 0; }
    u32 GetId() const {
        if (IsAttachedSound()) {
            return mSound->GetId();
        }
        return -1;
    }
    void Stop(s32 fade) {
        if (IsAttachedSound()) {
            Stop__Q44nw4r3snd6detail10BasicSoundFi((u32)mSound, fade);
        }
    }
};

extern "C" {
extern f32 BasicSound_Pause(u32, u32, u32);
extern f32 fn_1_1E9AC4(u32, u32, u32, f32);
extern u32 AudioGroupBankRequester_processRequests(u32);
extern u32 AudioGroupBankRequester_requestLoad(u32, u32, u32);
extern u32 AudioManager_writeSeqVariable(u32, u32, u32);
extern u32 AudioRSARPlayer_outputSoundToWiimotes(u32,u32);
extern u32 AudioRaceMgr_startRace(u32);
extern u32 AudioReverbMgr_clear(u32);
extern u32 AudioReverbMgr_prepare(u32, u32);
extern u32 BasicSound_SetRemoteOutVolume(u32, u32, f32);
extern u32 CharacterActor_getCharacterCannonGroupId(u32);
extern u32 CharacterActor_getCharacterGroupId(u32);
extern u32 CharacterActor_getResultGroupId(u32, u32);
extern u32 ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(u32, u32, u32);
extern u32 GetInstance__Q44nw4r3snd6detail9AxManagerFv();
extern u32 SndThing_createInstance();
extern u32 SoundArchivePlayer_GetSoundPlayer(u32, u32);
extern u32 WPADGetSpeakerVolume();
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern u32 __dt__Q23EGG8DisposerFv(u32, u32);
extern u32 __nw__FUl(u32);
extern u32 detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(u32, u32);
extern u32 fn_1_1EBA60(u32);
extern u32 getAudioStreamIdx__Q22UI7SectionFQ22UI6PageId(u32);
extern u32 getGroupId__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 getNewID__Q22UI10SectionPadCFUl(u32,u32);
extern u32 getSoundId__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 stopSound__Q25Audio12SinglePlayerFl(u32, u32);
extern u8 lbl_1_bss_4C4C[];
extern u8 lbl_1_bss_4C50[];
extern u8 lbl_1_bss_4C70[];
extern u8 lbl_1_bss_4C78[];
extern u8 lbl_1_bss_4FB0[];
extern u8 lbl_1_bss_4FCC[];
extern u8 lbl_1_bss_5118[];
extern u8 lbl_1_bss_5138[];
u32 lbl_1_bss_5140[3];
SoundHandle lbl_1_bss_514C;
static u32 s_dtor2[3];
SoundHandle lbl_1_bss_515C;
u32 lbl_1_bss_5160[4];
u8 sInstance__Q25Audio14RaceRSARPlayer[4];
extern u8 fn_1_1E73CC[];
extern void __register_global_object(void*, void*, void*);
s32 lbl_1_bss_5174;
extern u8 lbl_1_data_14E64[];
extern u8 lbl_1_data_14E88[];
extern u8 lbl_1_data_14E94[];
extern u8 lbl_1_data_14EB8[];
extern u8 lbl_1_data_14F20[];
extern void* lbl_1_data_16448[];
extern void* lbl_1_data_16458[];
extern void* lbl_1_data_16488[];
extern void* lbl_1_data_164B8[];
extern void* lbl_1_data_164E8[];
extern void* lbl_1_data_16518[];
extern u8 sInstance__Q22UI10SectionMgr[];
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern u8 sInstance__Q25Audio16PlayersVolumeMgr[];
extern u8 sInstance__Q25Audio7Manager[];
extern u8 sInstance__Q25Sound18DriverSoundManager[];
extern u8 spInstance__12RaceAmbience[];
extern void AudioGameHeap_destroySoundHeap(u32);
extern void AudioManager_unlock(u32);
extern void AudioPlayersVolumeMgr_muteAllButTrackUI(u32);
extern void AudioPlayersVolumeMgr_pauseAllButTrackUI(u32, u32);
extern void AudioPlayersVolumeMgr_setVolume(u32, u32);
extern void AudioRaceMgr_Shutdown(u32);
extern void AudioRaceMgr_calc(u32);
extern void AudioRaceMgr_init(u32);
extern void AudioReverbMgr_disable2(u32);
extern void AudioReverbMgr_play(u32);
extern void AudioSinglePlayerValuesMgr_updateTracks(u32);
extern void AudioStreamsMgr_changeStream(u32, u32, u32);
extern void AudioStreamsMgr_resetVolume(u32);
extern void BasicSound_SetOutputLine(u32, u32);
extern void BasicSound_SetPan(u32, f32);
extern void DetachSound__Q34nw4r3snd11SoundHandleFv(u32);
extern void SinglePlayer_calc(u32);
extern void SinglePlayer_stopInactiveSounds(u32);
extern void __dl__FPv(u32);
extern void fn_1_1EFDD0(u32);
extern void fn_1_359344(u32);
extern void AudioPlayersVolumeMgr_reset(u32);
extern void AudioPlayersVolumeMgr_resetAllButUI(u32);
extern void AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(void*);
extern u32 AudioRaceMgr_destroyInstance();
extern void fn_1_1E9370(u32, u32);
extern s32 func_80632080__Q22UI7SectionFQ22UI9SectionId(u32);
extern void fn_1_2039B0(void*);

u32 AudioRSARPlayer_hasFinishedLoadingGroups();
bool AudioRSARPlayer_playSound(u8* self, u32 soundId, s32 arg2);
void fn_1_205340(u8* self);
void AudioRaceRSARPlayer_loadCharacterGroups(u8* self);

// 0x807141ec (0xCB) | Audio::RSARPlayer::HasFinishedLoadingGroups
#pragma dont_inline on
u32 AudioRSARPlayer_hasFinishedLoadingGroups() {
    return *lbl_1_data_14F20;
}
#pragma dont_inline reset

// 0x807141f8 (0x178B) | Audio::RSARPlayer::Calc
// vtable: lbl_1_data_16488+0x14, lbl_1_data_164E8+0x14, lbl_1_data_16518+0x14
struct TemporarySoundHandle {
    void* mSound;
    TemporarySoundHandle() : mSound(0) {}
    void Detach() { DetachSound__Q34nw4r3snd11SoundHandleFv((u32)this); }
    void Attach(void* p) { detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound((u32)this, (u32)p); }
};

struct PlayerSoundNode {
    PlayerSoundNode* mNext;
    PlayerSoundNode* mPrev;
};

struct PlayerSoundIterator {
    PlayerSoundNode* mNode;
    explicit PlayerSoundIterator(PlayerSoundNode* n) : mNode(n) {}
    PlayerSoundIterator operator++(int) {
        PlayerSoundIterator ret = *this;
        mNode = mNode->mNext;
        return ret;
    }
    friend bool operator==(PlayerSoundIterator a, PlayerSoundIterator b) { return a.mNode == b.mNode; }
    friend bool operator!=(PlayerSoundIterator a, PlayerSoundIterator b) { return !(a == b); }
    void* GetSound() const {
        if (mNode == 0) {
            Panic((const char*)lbl_1_data_14E88, 0x23D, (const char*)lbl_1_data_14E64);
        }
        void* p = (u8*)mNode - 0xE8;
        if (p == 0) {
            Panic((const char*)lbl_1_data_14EB8, 0x193, (const char*)lbl_1_data_14E94);
        }
        return p;
    }
};

struct PlayerSoundList {
    u32 mSize;
    PlayerSoundNode mNode;
    PlayerSoundIterator GetBeginIter() { return PlayerSoundIterator(mNode.mNext); }
    PlayerSoundIterator GetEndIter() { return PlayerSoundIterator(&mNode); }
};

static inline void ForEachSound(u8* player) {
    PlayerSoundList& list = *(PlayerSoundList*)player;
    for (PlayerSoundIterator it = list.GetBeginIter(); it != list.GetEndIter();) {
        PlayerSoundIterator curr = it++;
        TemporarySoundHandle handle;
        handle.Attach(curr.GetSound());
        fn_1_2039B0(&handle);
        handle.Detach();
    }
}

static inline void UpdateSoundIds() {
    ((u32*)lbl_1_bss_5160)[0] = 0;
    ((u32*)lbl_1_bss_5160)[1] = 0;
    ((u32*)lbl_1_bss_5160)[2] = 0;
    ((u32*)lbl_1_bss_5160)[3] = 0;
    ForEachSound((u8*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 1));
    ForEachSound((u8*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 7));
}

void AudioRSARPlayer_calc() {
    SinglePlayer_calc(*(u32*)sInstance__Q25Audio12SinglePlayer);
    UpdateSoundIds();
}

// 0x80714370 (0x4B) | Audio::RSARPlayer::OnNewPageLayer
// vtable: lbl_1_data_16488+0x18, lbl_1_data_164B8+0x18, lbl_1_data_16518+0x18
void AudioRSARPlayer_onNewPageLayer() {}

// 0x80714374 (0x224B) | Audio::MenuRSARPlayer::OnNewPageLayer
// vtable: lbl_1_data_164E8+0x18
void AudioMenuRSARPlayer_onNewPageLayer(u32 self, u32 pageId, u32 layer) {
    s32 idx = (s32)getAudioStreamIdx__Q22UI7SectionFQ22UI6PageId(pageId);
    MenuSoundHandleView* h = *(MenuSoundHandleView**)(*(u8**)sInstance__Q25Audio12SinglePlayer + 0x1C);
    if (h != 0 && h->sound != 0) {
        if (h->GetId() == 1) {
            if ((u32)(pageId - 0x6E) <= 1 || (u32)(pageId - 0x78) <= 1) {
                idx = 3;
            }
        }
    }
    switch (idx) {
    case 0:
        if ((s32)layer == 3) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 1.0f);
            AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x1E);
            *(u32*)((u8*)self + 4) = pageId;
        }
        break;
    case 1:
        if ((s32)layer == 3 || (s32)layer == 4) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 1.0f);
            AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x1E);
            *(u32*)((u8*)self + 4) = pageId;
        }
        break;
    case 2:
        switch ((s32)layer) {
        case 3:
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 1.0f);
            AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x1E);
            *(u32*)((u8*)self + 4) = pageId;
        case 4:
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 1.0f);
            break;
        }
        break;
    case 3:
        if ((s32)layer == 3) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 1.0f);
            AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x1E);
        }
        break;
    case 5:
        if ((s32)layer == 3) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0x1E, 0.55f);
        }
        break;
    }
}

// 0x80714598 (0xF8B)
// vtable: lbl_1_data_16458+0x18
void fn_1_2041E4(u32 self, u32 pageId, u32 layer) {
    s32 idx = (s32)getAudioStreamIdx__Q22UI7SectionFQ22UI6PageId(pageId);
    switch (idx) {
    case 0:
        if ((s32)layer != 3) {
            return;
        }
        AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x3C);
        *(u32*)((u8*)self + 4) = pageId;
        break;
    case 1:
        if ((s32)layer != 3) {
            return;
        }
        AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x3C);
        *(u32*)((u8*)self + 4) = pageId;
        break;
    case 2:
        if ((s32)layer != 4) {
            return;
        }
        AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x28);
        *(u32*)((u8*)self + 4) = pageId;
        break;
    case 3:
        if ((s32)layer != 4) {
            return;
        }
        AudioStreamsMgr_changeStream(*(u32*)lbl_1_bss_4C50, (u32)idx, 0x3C);
        *(u32*)((u8*)self + 4) = pageId;
        break;
    }
}

// 0x80714690 (0xCB)
void* fn_1_2042DC() {
    return ((u8*)&lbl_1_bss_514C);
}

// 0x8071469c (0xCB)
void* fn_1_2042E8() {
    return ((u8*)&lbl_1_bss_515C);
}

// 0x807146a8 (0xC0B) | Audio::RSARPlayer::PlaySoundById
void playSoundById__Q25Audio10RSARPlayerFUllPQ22UI4Page(u32 soundId, u32 arg1, void* page) {
    u8* inst = *(u8**)sInstance__Q25Audio14RaceRSARPlayer;
    if (inst == 0) {
        return;
    }
    if (*(s32*)(inst + 8) == 4) {
        return;
    }
    switch (soundId) {
    case 0xE5:
    case 0xE6: {
        u8* mgr = *(u8**)lbl_1_bss_5118;
        if (((mgr != 0) ? mgr[0x70] : (u8)0) == 1) {
            return;
        }
        if ((*(const u8* const*)lbl_1_bss_5118)[0x4C] > 1) {
            return;
        }
        break;
    }
    case 0xDE:
    case 0xDF:
    case 0xE0:
    case 0xE1:
    case 0xE7:
    case 0xE8:
    case 0xE9:
    case 0xEA:
    case 0xEB:
    case 0xEC:
    case 0xED: {
        u8* mgr = *(u8**)lbl_1_bss_5118;
        if (((mgr != 0) ? mgr[0x70] : (u8)0) == 1) {
            return;
        }
        break;
    }
    }
    ((_VC_0_20_3_0_void*)inst)->call(soundId, (u32)arg1);
}

// 0x80714768 (0x4B)

// 0x8071476c (0x60B) | Audio::RSARPlayer::HoldSoundById
void holdSoundById__Q25Audio10RSARPlayerFUllPQ22UI4Page(u32 soundId, u32 arg1, void* page) {
    u8* inst = *(u8**)sInstance__Q25Audio14RaceRSARPlayer;
    if (inst == 0) {
        return;
    }
    s32 state = *(s32*)(inst + 8);
    if (3 <= state && state <= 4) {
        return;
    }
    if (page == 0) {
        return;
    }
    s32 pageState = *(s32*)((u8*)page + 8);
    if (pageState < 4) {
        return;
    }
    if (pageState > 5) {
        return;
    }
    ((_VC_0_24_3_0_void*)inst)->call(soundId, (u32)arg1);
}

// 0x807147cc (0x4B)

// 0x807147d0 (0x16CB)
void fn_1_20441C() {
    ((u32*)lbl_1_bss_5160)[0] = 0;
    ((u32*)lbl_1_bss_5160)[1] = 0;
    ((u32*)lbl_1_bss_5160)[2] = 0;
    ((u32*)lbl_1_bss_5160)[3] = 0;
    ForEachSound((u8*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 1));
    ForEachSound((u8*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 7));
}

// 0x8071493c (0x40B)
void* fn_1_204588(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}


static inline bool isPlaying(SoundHandle& h, u32 id) {
    if (h.IsAttachedSound()) {
        if (h.GetId() == id) {
            return true;
        }
        return false;
    }
    return false;
}

static inline bool isPlayingRev(SoundHandle& h, u32 id) {
    if (h.IsAttachedSound()) {
        if (id == h.GetId()) {
            return true;
        }
        return false;
    }
    return false;
}

static inline u32 getWiimoteFlags(s32 arg2) {
    u32 flags = 1;
    s32 section = (s32)getNewID__Q22UI10SectionPadCFUl(*(u32*)sInstance__Q22UI10SectionMgr + 0x34, (u32)arg2);
    switch (section) {
    case 0x111: case 0x112: case 0x113: flags |= 2; break;
    case 0x211: case 0x212: case 0x213: flags |= 4; break;
    case 0x311: case 0x312: case 0x313: flags |= 8; break;
    case 0x411: case 0x412: case 0x413: flags |= 0x10; break;
    }
    return flags;
}

static inline void outputWiimote(s32 arg2) {
    if (arg2 != -1) {
        AudioRSARPlayer_outputSoundToWiimotes((u32)&lbl_1_bss_514C, getWiimoteFlags(arg2));
    }
}

// 0x8071497c (0xC68B) | Audio::RSARPlayer::PlaySound
bool AudioRSARPlayer_playSound(u8* self, u32 soundId, s32 arg2) {
    for (s32 i = 0; i < 4; i++) {
        if (soundId == lbl_1_bss_5160[i]) {
            return 0;
        }
    }
    switch (soundId) {
    case 0:
        return 0;
    case 0xD5:
        if (isPlaying(lbl_1_bss_515C, 8)) {
            lbl_1_bss_514C.Stop(0);
        }
        break;
    case 0xD3:
    case 0xDF:
    case 0xE1:
        if (*(s32*)(self + 8) >= 3) {
            return 0;
        }
        if (isPlaying(lbl_1_bss_514C, 0x1E)) {
            return 0;
        }
        break;
    case 6:
    case 0xD4:
        if (isPlaying(lbl_1_bss_514C, 0x1F)) {
            if (lbl_1_bss_514C.mSound->GetPlayTime() < 3) {
                return 0;
            }
        }
        break;
    case 0xF3:
        if (isPlayingRev(lbl_1_bss_514C, soundId)) {
            return 0;
        }
        break;
    case 0xE3:
    case 0xE4: {
        if (*(s32*)(self + 0x10) == 0x44) {
            return 0;
        }
        System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
        if (raceConfig->mRaceScenario.mSettings.mCameraMode ==
            System::RaceConfig::Settings::CAMERA_MODE_REPLAY) {
            return 0;
        }
        u8 hudId = (u8)raceConfig->getHudPlayerId((u8)arg2);
        System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(hudId);
        if (player->hasFinished()) {
            return 0;
        }
        break;
    }
    case 8:
        if (isPlaying(lbl_1_bss_514C, 0xD0) || isPlaying(lbl_1_bss_514C, 0x17) ||
            isPlaying(lbl_1_bss_514C, 0x18) || isPlaying(lbl_1_bss_514C, 0x1A) ||
            isPlaying(lbl_1_bss_514C, 0xD5)) {
            return 0;
        }
        if (isPlaying(lbl_1_bss_514C, 6) || isPlaying(lbl_1_bss_514C, 0x48)) {
            lbl_1_bss_514C.Stop(0);
        }
        break;
    case 0x48:
        if (isPlaying(lbl_1_bss_514C, 8)) {
            return 0;
        }
        break;
    case 0x3A:
        if (isPlaying(lbl_1_bss_514C, 0x3B) || isPlaying(lbl_1_bss_514C, 0x3A)) {
            return 0;
        }
        break;
    case 0x3B:
        if (isPlaying(lbl_1_bss_514C, 0x3B) || isPlaying(lbl_1_bss_514C, 0x3A)) {
            lbl_1_bss_514C.Stop(0);
        }
        break;
    case 9:
        if (isPlaying(lbl_1_bss_514C, 0xB)) {
            return 0;
        }
        break;
    case 0xF:
        if (isPlaying(lbl_1_bss_514C, 0xB)) {
            return 0;
        }
        break;
    case 7:
        if (isPlaying(lbl_1_bss_514C, 0x13)) {
            return 0;
        }
        break;
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
        if (isPlayingRev(lbl_1_bss_514C, soundId)) {
            lbl_1_bss_514C.Stop(0xA);
        }
        break;
    case 0x17:
        if (isPlaying(lbl_1_bss_514C, 0x17) || isPlaying(lbl_1_bss_514C, 0x1A)) {
            return 0;
        }
        break;
    case 0x18:
        if (isPlaying(lbl_1_bss_514C, 0x18)) {
            return 0;
        }
        break;
    case 0x1A:
        if (isPlaying(lbl_1_bss_514C, 0x1A) || isPlaying(lbl_1_bss_514C, 0x17) ||
            isPlaying(lbl_1_bss_514C, 0x18)) {
            return 0;
        }
        break;
    case 0x1E:
        if (isPlaying(lbl_1_bss_514C, 8)) {
            lbl_1_bss_514C.Stop(0);
        }
        break;
    case 0xF1:
    case 0xF2:
        if (*(s32*)(*(u8**)lbl_1_bss_5118 + 0x40) != 7) {
            return 0;
        }
        break;
    }

    bool ok = ((_VC_0_B0_3_0_int*)*(u32*)sInstance__Q25Audio7Manager)->call((u32)&lbl_1_bss_514C, soundId);
    switch (soundId) {
    case 0x20:
        if (ok == 1 && (u32)arg2 <= 3) {
            AudioManager_writeSeqVariable((u32)&lbl_1_bss_514C, (s16)arg2, 0);
        }
        break;
    case 8:
        if (ok == 1) {
            s32 val = 0;
            switch (arg2) {
            case 0: val = 0; break;
            case 1: val = 1; break;
            case 2: val = 2; break;
            case 3: val = 3; break;
            }
            AudioManager_writeSeqVariable((u32)&lbl_1_bss_514C, val, 0);
        }
        break;
    }

    switch (soundId) {
    case 0x20:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x3D:
    case 0x3E:
        outputWiimote(arg2);
        break;
    }

    switch (soundId) {
    case 0xDA:
    case 0x74:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE6: {
        u8 count = (*(u8**)lbl_1_bss_5118)[0x4C];
        if ((u32)(count - 2) <= 2) {
            switch (arg2) {
            case 0:
            case 2:
                if (lbl_1_bss_514C.IsAttachedSound()) {
                    BasicSound_SetPan((u32)lbl_1_bss_514C.mSound, -1.0f);
                }
                break;
            case 1:
            case 3:
                if (lbl_1_bss_514C.IsAttachedSound()) {
                    BasicSound_SetPan((u32)lbl_1_bss_514C.mSound, 1.0f);
                }
                break;
            }
        }
        break;
    }
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D: {
        f32 pan = (f32)arg2 / 240.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        } else if (pan < -1.0f) {
            pan = -1.0f;
        }
        if (lbl_1_bss_514C.IsAttachedSound()) {
            BasicSound_SetPan((u32)lbl_1_bss_514C.mSound, pan);
        }
        break;
    }
    }
    return ok;
}

void stopSoundById__Q25Audio10RSARPlayerFUll(u32 soundId, s32 fade) {
    if (lbl_1_bss_514C.IsAttachedSound() && soundId == lbl_1_bss_514C.GetId()) {
        lbl_1_bss_514C.Stop(fade);
    }
}

void AudioRSARPlayer_holdSound(u32 self, u32 arg1) {
    u8* mgr = *(u8**)sInstance__Q25Audio7Manager;
    ((VC_B4*)mgr)->call((u32)&lbl_1_bss_515C, arg1);
}

void fn_1_205294(u8* self, s8 playerId) {
    if (!(playerId >= 0 && playerId < (s32)*(u8*)(*(u32*)lbl_1_bss_5118 + 0x4C))) {
        return;
    }
    if (*(s32*)(self + 0x10) == 0x44) {
        return;
    }
    System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
    if (raceConfig->mRaceScenario.mSettings.mCameraMode ==
        System::RaceConfig::Settings::CAMERA_MODE_REPLAY) {
        return;
    }
    u8 hudId = (u8)raceConfig->getHudPlayerId((u8)playerId);
    System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(hudId);
    if (player->hasFinished()) {
        return;
    }
    (self + playerId)[0x15] = 1;
}



// 0x807156f4 (0x1ECB)
void fn_1_205340(u8* self) {
    u8 evenCount = 0;
    u8 oddCount = 0;
    s8 playerCount = (*(u8**)lbl_1_bss_5118)[0x4C];
    for (s32 i = 0; i < playerCount; i++) {
        if (self[0x15 + i] != 0) {
            if ((i % 2) == 0) {
                evenCount++;
            } else if ((i % 2) != 0) {
                oddCount++;
            }
        }
    }
    if (evenCount == 0 && oddCount == 0) {
        return;
    }
    f32 pan;
    if (evenCount == 0) {
        pan = 1.0f;
    } else if (oddCount == 0) {
        pan = -1.0f;
    } else {
        pan = (f32)(oddCount - evenCount) / 2.0f;
    }
    ((_VC_0_24_3_0_void*)self)->call(0xE2, 0);
    if (lbl_1_bss_515C.IsAttachedSound()) {
        BasicSound_SetPan((u32)lbl_1_bss_515C.mSound, pan);
    }
    for (s32 i = 0; i < playerCount; i++) {
        self[0x15 + i] = 0;
    }
}

u32 fn_1_20552C(u32 self, u32 playerId) {
    u32 flags = 1;
    s32 section = (s32)getNewID__Q22UI10SectionPadCFUl(*(u32*)sInstance__Q22UI10SectionMgr + 0x34, playerId);
    switch (section) {
    case 0x111:
    case 0x112:
    case 0x113:
        flags |= 2;
        break;
    case 0x211:
    case 0x212:
    case 0x213:
        flags |= 4;
        break;
    case 0x311:
    case 0x312:
    case 0x313:
        flags |= 8;
        break;
    case 0x411:
    case 0x412:
    case 0x413:
        flags |= 0x10;
        break;
    }
    return flags;
}

void fn_1_2055D4(u32 self, s32 playerId, u32 sound) {
    if (playerId == -1) {
        return;
    }
    u32 flags = 1;
    s32 section = (s32)getNewID__Q22UI10SectionPadCFUl(*(u32*)sInstance__Q22UI10SectionMgr + 0x34, playerId);
    switch (section) {
    case 0x111:
    case 0x112:
    case 0x113:
        flags |= 2;
        break;
    case 0x211:
    case 0x212:
    case 0x213:
        flags |= 4;
        break;
    case 0x311:
    case 0x312:
    case 0x313:
        flags |= 8;
        break;
    case 0x411:
    case 0x412:
    case 0x413:
        flags |= 0x10;
        break;
    }
    AudioRSARPlayer_outputSoundToWiimotes(sound, flags);
}

void fn_1_205698(RSARPlayerView* self) {
    s32 sec = 0;
    SectionView* cur = (*(SectionMgrView**)sInstance__Q22UI10SectionMgr)->curSection;
    if (cur != 0) {
        sec = cur->sectionId;
    }
    self->sectionId = sec;
}

void AudioRSARPlayer_prepareReverb() {}

void fn_1_2056C0() {
    if ((*(SinglePlayerView**)sInstance__Q25Audio12SinglePlayer)->unk_10 != 0)
        return;
    AudioReverbMgr_clear(*(u32*)lbl_1_bss_4C78);
}

static inline void initRSARPlayerBase(RSARPlayerView* self, void* vtbl) {
    *(void* volatile*)&self->vtable = lbl_1_data_16518;
    self->state = 0;
    self->unk_0C = 0;
    self->paused = 0;
    *(void**)sInstance__Q25Audio14RaceRSARPlayer = self;
    self->vtable = vtbl;
}

void AudioMenuRSARPlayer_construct(RSARPlayerView* self) {
    initRSARPlayerBase(self, lbl_1_data_164E8);
}
// 0x80715acc (0xB0B) | Audio::MenuRSARPlayer::Prepare
// vtable: lbl_1_data_164E8+0x1C
u32 AudioMenuRSARPlayer_prepare(RSARPlayerView* self) {
    self->state = 1;
    s32 sec = 0;
    SectionView* cur = (*(SectionMgrView**)sInstance__Q22UI10SectionMgr)->curSection;
    if (cur != 0) {
        sec = cur->sectionId;
    }
    self->sectionId = sec;
    u32 group = getGroupId__Q22UI7SectionFQ22UI9SectionId(sec);
    AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, group, 0);
    AudioGroupBankRequester_processRequests(*(u32*)lbl_1_bss_4FB0);
    if (self->sectionId == 0x79) {
        stopSound__Q25Audio12SinglePlayerFl(*(u32*)sInstance__Q25Audio12SinglePlayer, 0);
    }
    ((_VC_0_28_1_0_void*)self)->call();
    return 1;
}

// 0x80715b7c (0x58B) | Audio::MenuRSARPlayer::Close
// vtable: lbl_1_data_164E8+0x8
void AudioMenuRSARPlayer_close(RSARPlayerView* self) {
    self->state = 4;
    ((_VC_0_2C_1_0_void*)self)->call();
    if (self->unk_0C != 1) {
        fn_1_1EFDD0(*(u32*)lbl_1_bss_4FB0);
    }
}



// 0x80715bd4 (0x68B) | Audio::MenuRSARPlayer::OnLoad
void AudioMenuRSARPlayer_onLoad(u8* self) {
    *(s32*)(self + 8) = 2;
    AudioPlayersVolumeMgr_resetAllButUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
    fn_1_1E9370(*(u32*)sInstance__Q25Audio12SinglePlayer, *(u32*)(self + 0x10));
    fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 3, 0xA, 1.0f);
}

// 0x80715c3c (0x5CB) | Audio::MenuRSARPlayer::Stop
void AudioMenuRSARPlayer_stop(u8* self) {
    *(s32*)(self + 8) = 3;
    if (self[0xC] != 1)
        stopSound__Q25Audio12SinglePlayerFl(*(u32*)sInstance__Q25Audio12SinglePlayer, 0x14);
    if (AudioRSARPlayer_hasFinishedLoadingGroups() == 0)
        DVDCancelAll();
    AudioPlayersVolumeMgr_muteAllButTrackUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
}

// 0x80715c98 (0x10CB) | Audio::MenuRSARPlayer::PrepareReverb
void AudioMenuRSARPlayer_prepareReverb(u8* self) {
    ReverbParams p;
    u32 group;

    if ((*(u8**)sInstance__Q25Audio12SinglePlayer)[0x10] != 0)
        return;
    p.f00 = 0.02f;
    p.f04 = 3.0f;
    p.f08 = 0.6f;
    p.f0C = 0.4f;
    p.f10 = 1.0f;
    p.i14 = 5;
    p.f18 = 0.02f;
    p.i1C = 0;
    p.f20 = sZero;
    p.f24 = 1.0f;
    group = getGroupId__Q22UI7SectionFQ22UI9SectionId(*(u32*)(self + 0x10));
    if ((u32)(group - 2) > 1) {
        if (group == 4) {
            p.i14 = 5;
            p.f18 = 0.025f;
            p.f00 = 0.025f;
            p.i1C = 0;
            p.f04 = 1.5f;
            p.f08 = 0.5f;
            p.f0C = 0.5f;
            p.f20 = sZero;
            p.f24 = 0.5f;
            p.f10 = 1.0f;
        }
    } else {
        p.f10 = 0.73f;
    }
    AudioReverbMgr_prepare(*(u32*)lbl_1_bss_4C78, (u32)&p);
}

// 0x80715da4 (0x80B) | Audio::RaceRSARPlayer::__ct
RSARPlayerView* AudioRaceRSARPlayer_construct(RSARPlayerView* self) {
    initRSARPlayerBase(self, lbl_1_data_164B8);
    if (self->sectionId == 0x44) { return self; }
    self->flags15[0] = 0; self->flags15[1] = 0; self->flags15[2] = 0; self->flags15[3] = 0;
    SndThing_createInstance();
    return self;
}

void AudioRaceRSARPlayer_onLoad(RSARPlayerView* self) {
    self->state = 2;
    AudioRaceRSARPlayer_loadCharacterGroups((u8*)self);
    AudioGroupBankRequester_processRequests(*(u32*)lbl_1_bss_4FB0);
    AudioPlayersVolumeMgr_reset(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
}

void AudioRaceRSARPlayer_stop(RSARPlayerView* self) {
    self->state = 3;
    if (self->unk_0C != 1)
        stopSound__Q25Audio12SinglePlayerFl(*(u32*)sInstance__Q25Audio12SinglePlayer, 0x14);
    if (AudioRSARPlayer_hasFinishedLoadingGroups() == 0)
        DVDCancelAll();
    AudioPlayersVolumeMgr_muteAllButTrackUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
    fn_1_1EBA60(*(u32*)spInstance__12RaceAmbience);
}

void pause__Q25Audio14RaceRSARPlayerFv(RSARPlayerView* self) {
    self->paused = 1;
    ((_VC_0_20_3_0_void*)self)->call(0xD3, 0);
    SinglePlayerView* sp = *(SinglePlayerView**)sInstance__Q25Audio12SinglePlayer;
    if (sp->delayTimer <= 0 && sp->handle != 0 && *sp->handle != 0) {
        BasicSound_Pause((u32)*sp->handle, 1, 0);
    }
    AudioPlayersVolumeMgr_pauseAllButTrackUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 1);
    ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(
        GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 0, 0xFA);
}

void resume__Q25Audio14RaceRSARPlayerFv(RSARPlayerView* self) {
    self->paused = 0;
    ((_VC_0_20_3_0_void*)self)->call(0xD4, 0);
    SinglePlayerView* sp = *(SinglePlayerView**)sInstance__Q25Audio12SinglePlayer;
    if (sp->delayTimer <= 0 && sp->handle != 0 && *sp->handle != 0) {
        BasicSound_Pause((u32)*sp->handle, 0, 0);
    }
    AudioPlayersVolumeMgr_pauseAllButTrackUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 0);
    AudioReverbMgr_play(*(u32*)lbl_1_bss_4C78);
}

void AudioRaceRSARPlayer_playEndRaceMenuButtonClickSound(RSARPlayerView* self) {
    ((_VC_0_20_3_0_void*)self)->call(0xD5, 0);
}

void AudioRaceRSARPlayer_setFullVolume() {
    AudioPlayersVolumeMgr_setVolume(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 1);
}

void AudioRaceRSARPlayer_halveVolume() {
    AudioPlayersVolumeMgr_setVolume(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 0);
}

struct RacePlayerVT {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void OnLoad();
};

u32 AudioRaceRSARPlayer_prepare(u8* self) {
    s32 sectionId;
    s32 course;
    s32 group;

    *(s32*)(self + 8) = 1;
    sectionId = 0;
    {
        u8* mgr = *(u8**)sInstance__Q22UI10SectionMgr;
        u8* section = *(u8**)mgr;
        if (section != 0)
            sectionId = *(s32*)section;
    }
    *(s32*)(self + 0x10) = sectionId;
    *(s32*)lbl_1_bss_4FCC = sectionId;
    switch (sectionId) {
    case 0x44:
        return 0;
    case 0xD:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
        AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, getGroupId__Q22UI7SectionFQ22UI9SectionId(sectionId), 0);
        break;
    }
    course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    AudioRaceMgr_init(*(u32*)lbl_1_bss_5118);
    switch (course) {
    case 0x36:
        group = 0x39;
        break;
    case 0x3A:
        if ((u32)(*(s32*)(self + 0x10) - 0x39) <= 1)
            group = -1;
        else
            group = 0x17;
        break;
    default:
        group = course + 0xF;
        break;
    }
    AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, 0xE, 0);
    AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, group, 0);
    AudioGroupBankRequester_processRequests(*(u32*)lbl_1_bss_4FB0);
    ((RacePlayerVT*)self)->OnLoad();
    return 1;
}

void AudioRaceRSARPlayer_loadCharacterGroups(u8* self) {
    u8* kart;
    s32 j;
    u32 character;
    u8 extra;
    s32 course;
    s32 i;

    if (func_80632080__Q22UI7SectionFQ22UI9SectionId(*(s32*)(self + 0x10)) != 3)
        return;
    extra = 0;
    course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    if (course == 6 || course == 0xD || course == 0xB || course == 0x1D || course == 0x13)
        extra = 1;
    fn_1_359344(*(u32*)sInstance__Q25Sound18DriverSoundManager);
    const u8 count = Kart::KartObjectManager::spInstance->getCount();
    for (i = 0; i < count; i++) {
        Kart::KartObject* kartObj = Kart::KartObjectManager::spInstance->getObject(i);
        if (kartObj == 0)
            continue;
        if (kartObj->isGhost())
            continue;
        u8* model = (u8*)kartObj->kartModel();
        character = *(u32*)(model + 0xC);
        AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, CharacterActor_getCharacterGroupId(character), 0);
        if (kartObj->isLocal()) {
            for (j = 0; j < 3; j++)
                AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, CharacterActor_getResultGroupId(character, j), 0);
        }
        if (extra != 0)
            AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, CharacterActor_getCharacterCannonGroupId(character), 0);
    }
}



void AudioRaceRSARPlayer_prepareReverb(u8* self) {
    ReverbParams p;
    s32 apply = 0;
    u8 players = (*(u8**)lbl_1_bss_5118)[0x4C];
    switch (*(s32*)(self + 0x10)) {
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        apply = 1;
        break;
    default:
        if (players < 2)
            apply = 1;
        break;
    }
    if (apply == 0)
        return;

    p.f00 = 0.02f;
    p.f04 = 3.0f;
    p.f08 = 0.6f;
    p.f0C = 0.4f;
    p.f10 = 1.0f;
    p.i14 = 5;
    p.f18 = 0.02f;
    p.i1C = 0;
    p.f20 = sZero;
    p.f24 = 1.0f;

    s32 course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    switch (course) {
    case 2:
        p.f00 = 0.015f;
        p.i1C = 5;
        p.f04 = 3.0f;
        p.f08 = 0.6f;
        p.f0C = 0.35f;
        break;
    case 0x1A:
        p.f00 = 0.015f;
        p.i1C = 5;
        p.f04 = 3.0f;
        p.f08 = 0.6f;
        p.f0C = 0.35f;
        break;
    case 0x1B:
    case 0x1D:
        p.f00 = 0.015f;
        p.i1C = 5;
        p.f04 = 3.0f;
        p.f08 = 0.6f;
        p.f0C = 0.35f;
        break;
    }
    AudioReverbMgr_prepare(*(u32*)lbl_1_bss_4C78, (u32)&p);
}

u32 AudioRaceRSARPlayer_close(RSARPlayerView* self) {
    self->state = 4;
    ((_VC_0_2C_1_0_void*)self)->call();
    if (self->unk_0C != 1)
        fn_1_1EFDD0(*(u32*)(lbl_1_bss_4FB0));
    AudioRaceMgr_Shutdown(*(u32*)(lbl_1_bss_5118));
    return AudioRaceMgr_destroyInstance();
}

} // extern "C"
namespace rsar_e24 {
struct SoundLink {
    SoundLink* next;
    SoundLink* prev;
};

struct SoundLinkImplIter {
    SoundLink* mNode;
    explicit SoundLinkImplIter(SoundLink* p) : mNode(p) {}
    SoundLinkImplIter& operator++() {
        mNode = mNode->next;
        return *this;
    }
    SoundLink* operator->() const { return mNode; }
    friend bool operator==(SoundLinkImplIter lhs, SoundLinkImplIter rhs) {
        return lhs.mNode == rhs.mNode;
    }
};

struct SoundLinkIter {
    SoundLinkImplIter mIterator;
    explicit SoundLinkIter(SoundLinkImplIter it) : mIterator(it) {}
    SoundLinkIter& operator++() {
        ++mIterator;
        return *this;
    }
    SoundLinkIter operator++(int) {
        SoundLinkIter ret = *this;
        ++*this;
        return ret;
    }
    u8* operator->() const {
        SoundLink* p = mIterator.operator->();
        if (p == 0)
            Panic((const char*)lbl_1_data_14E88, 0x23D, (const char*)lbl_1_data_14E64);
        return (u8*)p - 0xE8;
    }
    u8& operator*() const {
        u8* p = this->operator->();
        if (p == 0)
            Panic((const char*)lbl_1_data_14EB8, 0x193, (const char*)lbl_1_data_14E94);
        return *p;
    }
    friend bool operator==(SoundLinkIter lhs, SoundLinkIter rhs) {
        return lhs.mIterator == rhs.mIterator;
    }
    friend bool operator!=(SoundLinkIter lhs, SoundLinkIter rhs) {
        return !(lhs == rhs);
    }
};

struct SoundPlayerList {
    u32 mSize;
    SoundLink mNode;
    SoundLinkIter GetBeginIter() { return SoundLinkIter(SoundLinkImplIter(mNode.next)); }
    SoundLinkIter GetEndIter() { return SoundLinkIter(SoundLinkImplIter(&mNode)); }
};

struct SoundHandleTmp {
    u32 mSound;
    SoundHandleTmp() : mSound(0) {}
    void Detach() { DetachSound__Q34nw4r3snd11SoundHandleFv((u32)this); }
};

static inline void ForEachSoundDetach(SoundPlayerList* player) {
    for (SoundLinkIter it = player->GetBeginIter(); it != player->GetEndIter();) {
        SoundLinkIter cur = it++;
        SoundHandleTmp handle;
        detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound((u32)&handle, (u32)&*cur);
        fn_1_2039B0(&handle);
        handle.Detach();
    }
}

} // namespace rsar_e24
using namespace rsar_e24;
extern "C" {

void AudioRaceRSARPlayer_calc(u8* self) {
    SinglePlayer_calc(*(u32*)sInstance__Q25Audio12SinglePlayer);
    ((u32*)((u8*)lbl_1_bss_5160))[0] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[1] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[2] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[3] = 0;
    ForEachSoundDetach((SoundPlayerList*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 1));
    ForEachSoundDetach((SoundPlayerList*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 7));

    if (self[0x14] == 0) {
        AudioRaceMgr_calc(*(u32*)lbl_1_bss_5118);
        fn_1_205340(self);
    }
}

static inline u32 SoundIdOf(u8* sound) {
    if (sound != 0)
        return *(u32*)(sound + 0x90);
    return (u32)-1;
}

u32 AudioRaceRSARPlayer_playSound(u8* self, u32 soundId, u32 arg2) {
    u32 result;
    s32 course;
    u8 hud;
    u8* player;

    switch (soundId) {
    case 0xD6: {
        u8* sp = *(u8**)sInstance__Q25Audio12SinglePlayer;
        u8* handle = *(u8**)(sp + 0x1C);
        if (handle != 0) {
            u8* sound = *(u8**)handle;
            if (sound != 0) {
                if (SoundIdOf(sound) == 0x5B)
                    stopSound__Q25Audio12SinglePlayerFl((u32)sp, 0x1E);
            }
        }
        break;
    }
    case 0xD7:
        AudioRaceMgr_startRace(*(u32*)lbl_1_bss_5118);
        break;
    case 0xE5:
    case 0xE6:
        if (*(s32*)(*(u8**)lbl_1_bss_5118 + 0x40) < 4)
            return 0;
        break;
    }

    course = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
    if (course >= 0x20 && (s32)(u32)course <= 0x29) {
        if (soundId == 0xD7) {
            soundId = 0xD9;
        } else if (soundId == 0xD6) {
            soundId = 0xD8;
        }
    }
    result = AudioRSARPlayer_playSound(self, soundId, arg2);
    if ((u32)(soundId - 0xE5) <= 1) {
        hud = (u8)System::RaceConfig::spInstance->getHudPlayerId((u8)arg2);
        System::RaceManagerPlayer* p = System::RaceManager::spInstance->getPlayer(hud);
        AudioManager_writeSeqVariable((u32)((u8*)&lbl_1_bss_514C), (s16)(0xC - p->position), 0);
    }
    return result;
}

u32 fn_1_2063C8(u32 self, u32 arg1) {
    if (*(s32*)(self + 8) >= 3)
        return 0;
    u8* mgr = *(u8**)sInstance__Q25Audio7Manager;
    return ((VC_B4*)mgr)->call((u32)((u8*)&lbl_1_bss_515C), arg1);
}

void AudioTestRSARPlayer_construct(RSARPlayerView* self) {
    initRSARPlayerBase(self, lbl_1_data_16488);
}
// 0x807167ec (0x30B) | Audio::TestRSARPlayer::Prepare
// vtable: lbl_1_data_16488+0x1C
u32 AudioTestRSARPlayer_prepare(RSARPlayerView* self) {
    self->state = 1;
    s32 sec = 0;
    SectionView* cur = (*(SectionMgrView**)sInstance__Q22UI10SectionMgr)->curSection;
    if (cur != 0) {
        sec = cur->sectionId;
    }
    self->sectionId = sec;
    return 0;
}

// 0x8071681c (0x58B) | Audio::TestRSARPlayer::Close
// vtable: lbl_1_data_16488+0x8
void AudioTestRSARPlayer_close(RSARPlayerView* self) {
    self->state = 4;
    ((_VC_0_2C_1_0_void*)self)->call();
    if (self->unk_0C != 1) {
        fn_1_1EFDD0(*(u32*)lbl_1_bss_4FB0);
    }
}

// 0x80716874 (0xCB) | Audio::TestRSARPlayer::OnDeactivate
// vtable: lbl_1_data_16488+0xC
void AudioTestRSARPlayer_onDeactivate(RSARPlayerView* self) {
    self->state = 2;
}

// 0x80716880 (0x3CB) | Audio::GlobeRSARPlayer::__ct
void AudioGlobeRSARPlayer_construct(RSARPlayerView* self) {
    initRSARPlayerBase(self, lbl_1_data_16458);
    self->flags15[0] = 1;
}

// 0x807168bc (0x84B) | Audio::RSARPlayer::__dt
RSARPlayerView* AudioRSARPlayer_destroy(RSARPlayerView* self, s32 flag) {
    if (self != 0) {
        if (self != 0) {
            self->vtable = lbl_1_data_16518;
            *(RSARPlayerView**)sInstance__Q25Audio14RaceRSARPlayer = 0;
            AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(*(void**)sInstance__Q25Audio16PlayersVolumeMgr);
            AudioGameHeap_destroySoundHeap(*(u32*)lbl_1_bss_4C70);
        }
        if (flag > 0)
            __dl__FPv((u32)self);
    }
    return self;
}

// 0x80716940 (0x4CB) | Audio::GlobeRSARPlayer::OnDeactivate
// vtable: lbl_1_data_16458+0xC
void AudioGlobeRSARPlayer_onDeactivate(RSARPlayerView* self) {
    self->state = 2;
    AudioPlayersVolumeMgr_resetAllButUI(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr);
    fn_1_1E9370(*(u32*)sInstance__Q25Audio12SinglePlayer, self->sectionId);
}

// 0x8071698c (0x94B) | Audio::GlobeRSARPlayer::Prepare
// vtable: lbl_1_data_16458+0x1C
u32 AudioGlobeRSARPlayer_prepare(RSARPlayerView* self) {
    self->state = 1;
    s32 sec = 0;
    SectionView* cur = (*(SectionMgrView**)sInstance__Q22UI10SectionMgr)->curSection;
    if (cur != 0) {
        sec = cur->sectionId;
    }
    self->sectionId = sec;
    u32 group = getGroupId__Q22UI7SectionFQ22UI9SectionId(sec);
    AudioGroupBankRequester_requestLoad(*(u32*)lbl_1_bss_4FB0, group, 0);
    AudioGroupBankRequester_processRequests(*(u32*)lbl_1_bss_4FB0);
    ((_VC_0_28_1_0_void*)self)->call();
    return 1;
}

struct GlobeSoundLink {
    GlobeSoundLink* next;
    GlobeSoundLink* prev;
};

struct GlobeSoundPlayerList {
    u8 pad[4];
    GlobeSoundLink* head;
};

} // extern "C"

struct GlobeSoundLinkIterBase {
    GlobeSoundLink* mNode;
    GlobeSoundLinkIterBase() : mNode(0) {}
    GlobeSoundLinkIterBase(GlobeSoundLink* node) : mNode(node) {}
    GlobeSoundLinkIterBase& operator++() {
        mNode = mNode->next;
        return *this;
    }
    GlobeSoundLink* operator->() const { return mNode; }
    friend bool operator==(GlobeSoundLinkIterBase lhs, GlobeSoundLinkIterBase rhs) {
        return lhs.mNode == rhs.mNode;
    }
};

struct GlobeSoundLinkIter {
    GlobeSoundLinkIterBase mIterator;
    GlobeSoundLinkIter() : mIterator(0) {}
    GlobeSoundLinkIter(GlobeSoundLinkIterBase it) : mIterator(it) {}
    GlobeSoundLinkIter& operator++() {
        ++mIterator;
        return *this;
    }
    GlobeSoundLinkIter operator++(int) {
        GlobeSoundLinkIter ret = *this;
        ++*this;
        return ret;
    }
    u8* operator->() const {
        GlobeSoundLink* node = mIterator.operator->();
        if (node == 0)
            Panic((const char*)lbl_1_data_14E88, 0x23D, (const char*)lbl_1_data_14E64);
        return (u8*)node - 0xE8;
    }
    u8& operator*() const { return *this->operator->(); }
    friend bool operator==(GlobeSoundLinkIter lhs, GlobeSoundLinkIter rhs) {
        return lhs.mIterator == rhs.mIterator;
    }
    friend bool operator!=(GlobeSoundLinkIter lhs, GlobeSoundLinkIter rhs) {
        return !(lhs == rhs);
    }
};

extern "C" {

namespace {
struct GlobeSoundHandleTmp {
    u32 mSound;
    GlobeSoundHandleTmp() : mSound(0) {}
    void Detach() { DetachSound__Q34nw4r3snd11SoundHandleFv((u32)this); }
    void AttachTemp(u8* sound) {
        if (sound == 0)
            Panic((const char*)lbl_1_data_14EB8, 0x193, (const char*)lbl_1_data_14E94);
        detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound((u32)this, (u32)sound);
    }
};

} // namespace

static inline GlobeSoundLinkIter GetBeginIter(GlobeSoundPlayerList* p) { return GlobeSoundLinkIter(GlobeSoundLinkIterBase(p->head)); }
static inline GlobeSoundLinkIter GetEndIter(GlobeSoundPlayerList* p) { return GlobeSoundLinkIter(GlobeSoundLinkIterBase((GlobeSoundLink*)&p->head)); }

static inline void ForEachSoundDetach(GlobeSoundPlayerList* player) {
    for (GlobeSoundLinkIter it = GetBeginIter(player); it != GetEndIter(player); ) {
        GlobeSoundLinkIter cur = it++;
        GlobeSoundHandleTmp handle;
        handle.AttachTemp(&*cur);
        fn_1_2039B0(&handle);
        handle.Detach();
    }
}

// 0x80716a20 (0x178B) | Audio::GlobeRSARPlayer::Calc
void AudioGlobeRSARPlayer_calc() {
    SinglePlayer_calc(*(u32*)sInstance__Q25Audio12SinglePlayer);
    ((u32*)((u8*)lbl_1_bss_5160))[0] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[1] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[2] = 0;
    ((u32*)((u8*)lbl_1_bss_5160))[3] = 0;
    ForEachSoundDetach((GlobeSoundPlayerList*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 1));
    ForEachSoundDetach((GlobeSoundPlayerList*)SoundArchivePlayer_GetSoundPlayer(*(u32*)(*(u8**)sInstance__Q25Audio7Manager + 0x5BC), 7));
}



// 0x80716b98 (0x10CB) | Audio::GlobeRSARPlayer::PrepareReverb
void AudioGlobeRSARPlayer_prepareReverb(u8* self) {
    ReverbParams p;
    u32 soundId;

    if ((*(u8**)sInstance__Q25Audio12SinglePlayer)[0x10] != 0)
        return;
    p.f00 = 0.02f;
    p.f04 = 3.0f;
    p.f08 = 0.6f;
    p.f0C = 0.4f;
    p.f10 = 1.0f;
    p.i14 = 5;
    p.f18 = 0.02f;
    p.i1C = 0;
    p.f20 = sZero;
    p.f24 = 1.0f;
    soundId = getSoundId__Q22UI7SectionFQ22UI9SectionId(*(u32*)(self + 0x10));
    if ((u32)(soundId - 1) > 1) {
        if (soundId == 3) {
            p.i14 = 5;
            p.f18 = 0.025f;
            p.f00 = 0.025f;
            p.i1C = 0;
            p.f04 = 1.5f;
            p.f08 = 0.5f;
            p.f0C = 0.5f;
            p.f20 = sZero;
            p.f24 = 0.5f;
            p.f10 = 1.0f;
        }
    } else {
        p.f10 = 0.73f;
    }
    AudioReverbMgr_prepare(*(u32*)lbl_1_bss_4C78, (u32)&p);
}

// 0x80716ca4 (0x58B) | Audio::GlobeRSARPlayer::Close
// vtable: lbl_1_data_16458+0x8
void AudioGlobeRSARPlayer_close(RSARPlayerView* self) {
    self->state = 4;
    ((_VC_0_2C_1_0_void*)self)->call();
    if (self->unk_0C != 1) {
        fn_1_1EFDD0(*(u32*)lbl_1_bss_4FB0);
    }
}

void fn_1_206948() {
    lbl_1_bss_514C.mSound = 0;
    __register_global_object(&lbl_1_bss_514C, (void*)fn_1_1E73CC, &lbl_1_bss_5140[0]);
    lbl_1_bss_515C.mSound = 0;
    __register_global_object(&lbl_1_bss_515C, (void*)fn_1_1E73CC, &s_dtor2[0]);
}

#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_206948 = (void*)fn_1_206948;
#pragma force_active reset

extern void fn_1_20351C();
extern void AudioRSARPlayer_stop();
extern void AudioRSARPlayer_close();
extern void AudioRSARPlayer_onLoad();

void* lbl_1_data_16448[] = {
    0, 0,
    (void*)fn_1_20351C,
    0,
};
void* lbl_1_data_16458[] = {
    0, 0,
    (void*)AudioGlobeRSARPlayer_close,
    (void*)AudioGlobeRSARPlayer_onDeactivate,
    (void*)AudioRSARPlayer_stop,
    (void*)AudioGlobeRSARPlayer_calc,
    (void*)fn_1_2041E4,
    (void*)AudioGlobeRSARPlayer_prepare,
    (void*)AudioRSARPlayer_playSound,
    (void*)AudioRSARPlayer_holdSound,
    (void*)AudioGlobeRSARPlayer_prepareReverb,
    (void*)fn_1_2056C0,
};
void* lbl_1_data_16488[] = {
    0, 0,
    (void*)AudioTestRSARPlayer_close,
    (void*)AudioTestRSARPlayer_onDeactivate,
    (void*)AudioRSARPlayer_stop,
    (void*)AudioRSARPlayer_calc,
    (void*)AudioRSARPlayer_onNewPageLayer,
    (void*)AudioTestRSARPlayer_prepare,
    (void*)AudioRSARPlayer_playSound,
    (void*)AudioRSARPlayer_holdSound,
    (void*)AudioRSARPlayer_prepareReverb,
    (void*)fn_1_2056C0,
};
void* lbl_1_data_164B8[] = {
    0, 0,
    (void*)AudioRaceRSARPlayer_close,
    (void*)AudioRaceRSARPlayer_onLoad,
    (void*)AudioRaceRSARPlayer_stop,
    (void*)AudioRaceRSARPlayer_calc,
    (void*)AudioRSARPlayer_onNewPageLayer,
    (void*)AudioRaceRSARPlayer_prepare,
    (void*)AudioRaceRSARPlayer_playSound,
    (void*)fn_1_2063C8,
    (void*)AudioRaceRSARPlayer_prepareReverb,
    (void*)fn_1_2056C0,
};
void* lbl_1_data_164E8[] = {
    0, 0,
    (void*)AudioMenuRSARPlayer_close,
    (void*)AudioMenuRSARPlayer_onLoad,
    (void*)AudioMenuRSARPlayer_stop,
    (void*)AudioRSARPlayer_calc,
    (void*)AudioMenuRSARPlayer_onNewPageLayer,
    (void*)AudioMenuRSARPlayer_prepare,
    (void*)AudioRSARPlayer_playSound,
    (void*)AudioRSARPlayer_holdSound,
    (void*)AudioMenuRSARPlayer_prepareReverb,
    (void*)fn_1_2056C0,
};
void* lbl_1_data_16518[] = {
    0, 0,
    (void*)AudioRSARPlayer_close,
    (void*)AudioRSARPlayer_onLoad,
    (void*)AudioRSARPlayer_stop,
    (void*)AudioRSARPlayer_calc,
    (void*)AudioRSARPlayer_onNewPageLayer,
    0,
    (void*)AudioRSARPlayer_playSound,
    (void*)AudioRSARPlayer_holdSound,
    (void*)AudioRSARPlayer_prepareReverb,
    (void*)fn_1_2056C0,
};

} // extern "C"
