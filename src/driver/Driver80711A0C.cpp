#include "system/RaceManager.hpp"
#include <rk_types.h>
struct VC_14 {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual u32 call();
};

struct VC_20 {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void call(s32, s32);
};

struct VC_B0 {
    virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
    virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
    virtual void p08(); virtual void p09(); virtual void p0a(); virtual void p0b();
    virtual void p0c(); virtual void p0d(); virtual void p0e(); virtual void p0f();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19(); virtual void p1a(); virtual void p1b();
    virtual void p1c(); virtual void p1d(); virtual void p1e(); virtual void p1f();
    virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
    virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
    virtual void p28(); virtual void p29();
    virtual void call(void*, u32);
};

struct AudioMgrView {
    u8 unk_00[0x5BC];
    u32 soundArchivePlayer;
};

struct BasicSoundView {
    u8 unk_00[0x90];
    u32 id;
};

struct SinglePlayerView {
    u8 unk_00[0x1C];
    BasicSoundView** handle;
};

struct RaceRSARPlayerView {
    u8 unk_00[0x8];
    s32 state;
    u8 unk_0C[0x4];
    s32 sectionId;
};

struct AudioRaceMgrView {
    u8 unk_00[0x10];
    s32 courseId;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16[0x16];
    void* handle2C;
    System::Time prevTime;
    u8 unk_3C[3];
    u8 bestPlayerId;
    s32 raceState;
    s32 gameMode;
    s32 gameType;
    u8 playerCount;
    u8 unk_4D[3];
    u16 unk_50;
    u8 unk_52[2];
    u8 track54[0x14];
    f32 nonTrackVol;
    u8 unk_6C[4];
    u8 isPaused;
    u8 unk_71;
    u8 unk_72[2];
    s32 compType;
    u8 actorList[0xC];
};

extern "C" AudioMgrView* sInstance__Q25Audio7Manager;
extern "C" SinglePlayerView* sInstance__Q25Audio12SinglePlayer;
extern "C" RaceRSARPlayerView* sInstance__Q25Audio14RaceRSARPlayer;
extern "C" u8* ptr_Nwc24Manager__6System;
extern "C" u8* lbl_1_bss_5110;
extern "C" u8* lbl_1_bss_4C4C;
extern "C" System::Time lbl_1_bss_5128;
extern "C" const f32 lbl_1_rodata_12770;
extern "C" const u32 lbl_1_rodata_12778[][3];
extern "C" const f32 lbl_1_rodata_127DC;

extern "C" f32 applyValueChange__Q23EGG10AudioTrackFUlf(u32 self, u32 arg1, f32 arg2);
extern "C" u32 SoundArchivePlayer_GetSoundPlayer(u32 self, u32 player);
extern "C" void SoundPlayer_SetVolume(u32 self, f32 vol);
extern "C" u32 fn_1_1FC4FC(u32 self);
extern "C" u32 List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32 list, u32 prev);
extern "C" void AudioRaceMgr_setRaceState(AudioRaceMgrView* self, s32 state);
extern "C" s32 AudioRSARPlayer_isDemo();
extern "C" void Stop__Q44nw4r3snd6detail10BasicSoundFi(void*, s32);
extern "C" void stopSound__Q25Audio12SinglePlayerFl(void*, s32);
extern "C" void playSound__Q25Audio12SinglePlayerFUls(void*, u32, s16);
extern "C" void prepareSound__Q25Audio12SinglePlayerFUlb(void*, u32, bool);
extern "C" u32 getSoundId__Q22UI7SectionFQ22UI9SectionId(s32);
extern "C" void getCompetitionWrapper(u8*, void*);
extern "C" u32 AudioItemAlterationMgr_getCourseSoundId(u8*);
extern "C" void fn_1_1E8B24(void*, u32, s32);
extern "C" void SinglePlayer_playPreparedSound(void*, s32);
extern "C" void fn_1_1E9AC4(u8*, s32, s32, f32);
extern "C" u32 fn_1_201E0C(AudioRaceMgrView*);
extern "C" s32 fn_1_27CBF0(u8);
extern "C" s32 TeamVSLeaderboardBasePage_calcTeamScoreDiff();

// 0x80711a0c (0x8) | Audio::RaceMgr::SetEngineVolume
extern "C" f32 AudioRaceMgr_setEngineVolume(AudioRaceMgrView* self, u32 arg1, f32 farg0) {
    return applyValueChange__Q23EGG10AudioTrackFUlf((u32)self->track54, arg1, farg0);
}

static inline void setNonTrackVolume(AudioRaceMgrView* self, f32 farg0) {
    self->nonTrackVol = farg0;
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 2), farg0);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 6), farg0);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 3), farg0);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 4), farg0);
    SoundPlayer_SetVolume(SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->soundArchivePlayer, 5), farg0);
}

// 0x80711a14 (0xB0) | Audio::RaceMgr::SetNonTrackAndEngineVolume
extern "C" void AudioRaceMgr_setNonTrackAndEngineVolume(AudioRaceMgrView* self, f32 farg0) {
    setNonTrackVolume(self, farg0);
}

struct CompWrap {
    u8 a;
    u8 pad[3];
    u8* ptr;
    u8 pad2[0x1C];
};

static inline void stopHandle(void** h) {
    if (*h != 0) {
        Stop__Q44nw4r3snd6detail10BasicSoundFi(*h, 0);
    }
}

struct ActorBase;
struct ActorDerived;
static inline ActorDerived* toDerived(ActorBase* p);

extern "C" void AudioRaceMgr_setRaceState(AudioRaceMgrView* self, s32 state) {
    if (sInstance__Q25Audio14RaceRSARPlayer->state >= 3) return;
    if (AudioRSARPlayer_isDemo() != 0) return;
    if (self->isPaused != 0 && state != 1) return;

    if (state == 5 && self->raceState == 6) {
        void** h = &self->handle2C;
        if (*h != 0) {
            stopHandle(h);
        }
        ((VC_B0*)sInstance__Q25Audio7Manager)->call(&self->handle2C, 0x74);
        return;
    }

    SinglePlayerView* sp = sInstance__Q25Audio12SinglePlayer;
    BasicSoundView** h = sp->handle;
    if (h != 0) {
        u32 id = (*h != 0) ? (*h)->id : (u32)-1;
        if (id != 0x54) {
            stopSound__Q25Audio12SinglePlayerFl(sp, 0);
        }
    }

    switch (state) {
    case 1: {
        s32 sec = sInstance__Q25Audio14RaceRSARPlayer->sectionId;
        switch (sec) {
        case 0xd:
        case 0x35:
            if (self->gameType == 0xc) {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xcd, 0);
            } else {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xca, 0);
            }
            break;
        case 0x36:
        case 0x37:
        case 0x38:
            if (self->gameType == 0xc) {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xcd, 0);
            } else {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xcb, 0);
            }
            break;
        default: {
            u32 id = getSoundId__Q22UI7SectionFQ22UI9SectionId(sec);
            if (id == 0xce) {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, id, 0x1c);
            } else {
                playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, id, 0);
            }
            break;
        }
        }
        break;
    }
    case 2: {
        setNonTrackVolume(self, lbl_1_rodata_12770);
        applyValueChange__Q23EGG10AudioTrackFUlf((u32)self->track54, 0x78, lbl_1_rodata_127DC);
        u32 soundId = (u32)-1;
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_COMPETITION) {
            CompWrap wrap;
            wrap.a = 0;
            wrap.ptr = 0;
            getCompetitionWrapper(ptr_Nwc24Manager__6System, &wrap);
            s32 val = wrap.ptr[0x44];
            self->compType = val;
            switch (val) {
            case 1: soundId = 0x57; break;
            case 2: soundId = 0x56; break;
            case 3: soundId = 0x58; break;
            }
        } else {
            soundId = getSoundId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q25Audio14RaceRSARPlayer->sectionId);
        }
        playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, soundId, 0);
        switch (self->gameMode) {
        case 0: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x1e), false);
            break;
        }
        case 1: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x20), false);
            break;
        }
        case 2: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x1e), false);
            break;
        }
        case 3: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x28), false);
            break;
        }
        case 4: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x2c), false);
            break;
        }
        case 5: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x30), false);
            break;
        }
        default: {
            void* p = sInstance__Q25Audio12SinglePlayer;
            prepareSound__Q25Audio12SinglePlayerFUlb(p, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x1f), false);
            break;
        }
        }
        break;
    }
    case 3: {
        setNonTrackVolume(self, lbl_1_rodata_12770);
        applyValueChange__Q23EGG10AudioTrackFUlf((u32)self->track54, 0x78, lbl_1_rodata_127DC);
        u32 id = getSoundId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q25Audio14RaceRSARPlayer->sectionId);
        playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, id, 0);
        u32 id2 = AudioItemAlterationMgr_getCourseSoundId(lbl_1_bss_5110);
        if (self->courseId == 4) {
            fn_1_1E8B24(sInstance__Q25Audio12SinglePlayer, id2, 0);
        } else {
            prepareSound__Q25Audio12SinglePlayerFUlb(sInstance__Q25Audio12SinglePlayer, id2, false);
        }
        break;
    }
    case 4: {
        SinglePlayer_playPreparedSound(sInstance__Q25Audio12SinglePlayer, 0x24);
        if (self->courseId == 4 &&
            (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
             System::RaceConfig::Settings::MODE_FLAG_COMPETITION) == 0) {
            prepareSound__Q25Audio12SinglePlayerFUlb(sInstance__Q25Audio12SinglePlayer, 0x7b, false);
        }
        break;
    }
    case 5: {
        playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0x74, 0);
        u32 id = AudioItemAlterationMgr_getCourseSoundId(lbl_1_bss_5110) + 1;
        if (self->courseId == 4) {
            fn_1_1E8B24(sInstance__Q25Audio12SinglePlayer, id, 0);
        } else {
            prepareSound__Q25Audio12SinglePlayerFUlb(sInstance__Q25Audio12SinglePlayer, id, false);
        }
        break;
    }
    case 6: {
        SinglePlayer_playPreparedSound(sInstance__Q25Audio12SinglePlayer, 0);
        if (self->courseId == 4 &&
            (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
             System::RaceConfig::Settings::MODE_FLAG_COMPETITION) == 0) {
            prepareSound__Q25Audio12SinglePlayerFUlb(sInstance__Q25Audio12SinglePlayer, 0x7c, false);
        }
        break;
    }
    case 7: {
        ActorBase* cur = 0;
        while ((cur = (ActorBase*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv((u32)self->actorList, (u32)cur)) != 0) {
            u32 t = *(u32*)((u8*)cur + 0xc);
            if ((s32)t < 5) continue;
            if ((s32)t > 6) continue;
            fn_1_1FC4FC((u32)toDerived(cur));
        }
        void* snd = self->handle2C;
        if (snd != 0) {
            Stop__Q44nw4r3snd6detail10BasicSoundFi(snd, 0);
        }
        fn_1_1E9AC4(lbl_1_bss_4C4C, 4, 0, lbl_1_rodata_127DC);
        s32 mode = self->gameMode;
        if (mode >= 7 && mode <= 10) {
            self->unk_50 = 0x3c;
        } else {
            void* p = sInstance__Q25Audio12SinglePlayer;
            playSound__Q25Audio12SinglePlayerFUls(p, fn_1_201E0C(self), 0x1e);
        }
        break;
    }
    }
    self->raceState = state;
}

extern "C" u32 fn_1_201E0C(AudioRaceMgrView* self) {
    s32 rank;
    s32 row = 0;
    s32 isDraw = 0;
    s32 isCompFail = 0;

    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
        System::RaceConfig::Settings::MODE_FLAG_COMPETITION) {
        row = 4;
        rank = fn_1_27CBF0(self->bestPlayerId);
        if (rank == 3) {
            isCompFail = 1;
        }
    } else {
        switch (self->gameMode) {
        case 0:
            rank = fn_1_27CBF0(self->bestPlayerId);
            row = 0;
            break;
        case 1:
        case 7:
        case 8:
            rank = fn_1_27CBF0(self->bestPlayerId);
            row = 1;
            break;
        case 2:
            rank = fn_1_27CBF0((u8)System::RaceConfig::spInstance->getHudPlayerId(0));
            row = 2;
            break;
        case 3:
        case 9:
        case 10:
            if (TeamVSLeaderboardBasePage_calcTeamScoreDiff() == 0) {
                isDraw = 1;
            } else if (self->playerCount > 1) {
                s32 cnt0, cnt1, cnt3;
                cnt3 = 0;
                cnt1 = 0;
                cnt0 = 0;
                for (s32 i = 0; i < self->playerCount; i++) {
                    s32 r = fn_1_27CBF0((u8)System::RaceConfig::spInstance->getHudPlayerId((u8)i));
                    switch (r) {
                    case 0:
                        cnt0 = (u8)(cnt0 + 1);
                        break;
                    case 1:
                        cnt1 = (u8)(cnt1 + 1);
                        break;
                    case 3:
                        cnt3 = (u8)(cnt3 + 1);
                        break;
                    }
                }
                if (cnt3 != 0) {
                    isDraw = 1;
                } else if (cnt0 == 0 && cnt1 == 0) {
                    rank = 2;
                } else if (cnt0 != 0) {
                    rank = 0;
                } else {
                    rank = 1;
                }
            } else {
                rank = fn_1_27CBF0((u8)System::RaceConfig::spInstance->getHudPlayerId(0));
                if (rank == 3) {
                    isDraw = 1;
                }
            }
            row = 3;
            break;
        case 4:
            rank = fn_1_27CBF0((u8)System::RaceConfig::spInstance->getHudPlayerId(0));
            row = 4;
            break;
        case 5:
            rank = fn_1_27CBF0((u8)System::RaceConfig::spInstance->getHudPlayerId(0));
            row = 2;
            break;
        case 6:
            break;
        }
    }

    u32 soundId;
    if (isDraw || isCompFail) {
        soundId = 0x6e;
    } else {
        soundId = lbl_1_rodata_12778[row][rank];
    }

    s32 sec = sInstance__Q25Audio14RaceRSARPlayer->sectionId;
    if (sec >= 0x2e && sec <= 0x2f) {
        soundId++;
    }

    if ((soundId == 0x70 || soundId == 0x71) &&
        (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
         System::RaceConfig::Settings::MODE_FLAG_COMPETITION) &&
        self->compType == 3) {
        soundId = 0x6f;
    }

    return soundId;
}

extern "C" void fn_1_202098(AudioRaceMgrView* self) {
    bool isSpectator = System::RaceManager::spInstance->spectatorMode != false;
    bool isLiveView = false;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.getCameraMode() ==
        System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
        isLiveView = true;
    }
    if (isSpectator || isLiveView) {
        self->isPaused = 1;
    } else {
        self->isPaused = 0;
    }
}

// 0x807124a8 (0x98) | Audio::RaceMgr::...
extern "C" u8 fn_1_2020F4(AudioRaceMgrView* self) {
    do {
        if (self->unk_71 == 1) break;
        u32 state = (u32)self->raceState;
        if ((s32)state < 2) break;
        if ((s32)state > 3) break;
        BasicSoundView** h = sInstance__Q25Audio12SinglePlayer->handle;
        if (h == 0) break;
        BasicSoundView* snd = *h;
        u8 playing = 0;
        if (snd != 0 && ((VC_14*)snd)->call() != 0) {
            playing = 1;
        }
        self->unk_71 = playing;
    } while (0);
    return self->unk_71;
}

// 0x80712540 (0x94) | Audio::RaceMgr::...
extern "C" void fn_1_20218C(AudioRaceMgrView* self) {
    if (self->unk_71 == 1) return;
    if (self->raceState < 2) return;
    if (self->raceState > 3) return;
    BasicSoundView** h = sInstance__Q25Audio12SinglePlayer->handle;
    if (h == 0) return;
    BasicSoundView* snd = *h;
    u8 playing = 0;
    if (snd != 0 && ((VC_14*)snd)->call() != 0) {
        playing = 1;
    }
    self->unk_71 = playing;
}

/* AudioRaceMgr_checkRaceState */
extern "C" void AudioRaceMgr_checkRaceState(AudioRaceMgrView* self) {
    switch (self->raceState) {
    case 1:
    case 2:
        return;
    case 7: {
        self->unk_14++;
        bool atLeast4 = System::RaceManager::spInstance->isAtLeastStage((System::RaceStage)4);
        if (self->unk_14 >= 0xb4) {
            self->unk_14 = 0xb4;
            if (self->unk_15 == 0 && atLeast4 == 1) {
                RaceRSARPlayerView* rp = sInstance__Q25Audio14RaceRSARPlayer;
                s32 sec = rp->sectionId;
                if ((sec >= 0x68 && sec <= 0x69) || (sec >= 0x70 && sec <= 0x71) || (sec >= 0x74 && sec <= 0x75)) {
                    ((VC_20*)rp)->call(0xdc, -1);
                }
            }
        }
        self->unk_15 = atLeast4;
        break;
    }
    default:
        if ((s32)System::RaceManager::spInstance->stage == 4) {
            AudioRaceMgr_setRaceState(self, 7);
            return;
        }
        break;
    }

    switch (self->raceState) {
    case 4: {
        s32 mode = self->gameMode;
        if ((mode >= 9 && mode <= 10) || mode == 3) {
            System::Time t;
            System::RaceManager::spInstance->getTime(&t);
            if (lbl_1_bss_5128 < self->prevTime && t <= lbl_1_bss_5128) {
                AudioRaceMgr_setRaceState(self, 5);
            }
            self->prevTime = t;
        }
        break;
    }
    case 5: {
        BasicSoundView** h = sInstance__Q25Audio12SinglePlayer->handle;
        if (h != 0 && *h == 0) {
            AudioRaceMgr_setRaceState(self, 6);
        }
        break;
    }
    case 6: {
        s32 mode = self->gameMode;
        if ((mode >= 9 && mode <= 10) || mode == 3) {
            System::Time t;
            System::RaceManager::spInstance->getTime(&t);
            for (u8 s = 10; s > 0; s--) {
                System::Time mark(0, s, 0);
                if (mark < self->prevTime && t <= mark) {
                    if (s >= 4 && s <= 10) {
                        ((VC_20*)sInstance__Q25Audio14RaceRSARPlayer)->call(0xeb, -1);
                    } else {
                        ((VC_20*)sInstance__Q25Audio14RaceRSARPlayer)->call(0xec, -1);
                    }
                    break;
                }
            }
            self->prevTime = t;
        } else {
            System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(self->bestPlayerId);
            if (player->hasFinished()) {
                AudioRaceMgr_setRaceState(self, 7);
            }
        }
        break;
    }
    }
}

struct ActorBase {
    u8 pad[0xC];
    s32 type;
};

struct ActorPad {
    u8 pad[0x94];
};

struct ActorDerived : ActorPad, ActorBase {
};

static inline ActorDerived* toDerived(ActorBase* p) {
    return static_cast<ActorDerived*>(p);
}

// 0x80712728 (0x? ) | Audio::RaceMgr::RemoveActor?
extern "C" void fn_1_202728(AudioRaceMgrView* self) {
    ActorBase* cur = 0;
    while ((cur = (ActorBase*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv((u32)self->actorList, (u32)cur)) != 0) {
        u32 t = (u32)cur->type;
        if ((s32)t < 5) continue;
        if ((s32)t > 6) continue;
        fn_1_1FC4FC((u32)toDerived(cur));
    }
}

// Audio::RaceMgr's virtual table and the file's LinkList.h check
extern "C" {
void AudioRaceMgr_disposer__dt();

void* lbl_1_data_1640C[] = {
    0,
    0,
    (void*)AudioRaceMgr_disposer__dt,
};
char lbl_1_data_16418[36] = "NW4R:Pointer must not be NULL (p)";
char lbl_1_data_1643C[] = "LinkList.h";
}
