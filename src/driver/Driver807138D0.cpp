#include <rk_types.h>
#include <kart/KartObjectProxy.hpp>
#include <sound/AudioManager.hpp>
#include <sound/PlayersVolumeMgr.hpp>
#include <sound/SinglePlayer.hpp>

struct VC_2C {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void call();
};

struct InputObj {
    virtual void p0();
    virtual void p1();
    virtual u32 getKind();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual s32 getChannel();
};

struct KartInputView {
    void* unk_00;
    InputObj* obj;
};

struct BasicSoundView {
    u8 unk_00[0x88];
    u32 priority;
    u8 unk_8C[4];
    u32 id;
};

struct SoundHandleView {
    BasicSoundView* sound;
};

struct RaceRSARPlayerView {
    void* vtable;
    u32 unk_04;
    s32 state;
    u8 unk_0C;
    u8 unk_0D[3];
    s32 sectionId;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19[3];
};

struct SinglePlayerExt : Audio::SinglePlayer {
};

extern "C" { void* lbl_1_bss_5138; }
extern "C" void* lbl_1_data_16448[];
extern "C" void* lbl_1_data_16458[];
extern "C" void* lbl_1_data_16488[];
extern "C" void* lbl_1_data_164B8[];
extern "C" void* lbl_1_data_164E8[];
extern "C" void* lbl_1_data_16518[];
extern "C" u32 lbl_1_bss_5160[4];
extern "C" s32 lbl_1_bss_5174;
extern "C" RaceRSARPlayerView* sInstance__Q25Audio14RaceRSARPlayer;
extern "C" void* lbl_1_bss_4C70;
extern "C" void* lbl_1_bss_4C78;
extern "C" void* lbl_1_bss_4C4C;
extern "C" void* lbl_1_bss_4C50;
extern "C" void* lbl_1_bss_4FB0;
extern "C" const f32 lbl_1_rodata_127F0;
extern "C" const f64 lbl_1_rodata_127F8;

extern "C" void* __dt__Q23EGG8DisposerFv(void* self, s32 flag);
extern "C" void* fn_1_20351C(void* self, s32 flag);
extern "C" void fn_1_2036B0();
extern "C" void* fn_1_203764(void* self, s32 flag);
extern "C" u8 WPADGetSpeakerVolume();
extern "C" void BasicSound_SetOutputLine(void* sound, u32 mask);
extern "C" void BasicSound_SetRemoteOutVolume(void* sound, u32 chan, f32 vol);
extern "C" void AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(void* p);
extern "C" void AudioGameHeap_destroySoundHeap(void* p);
extern "C" u32 AudioRSARPlayer_hasFinishedLoadingGroups();
extern "C" void AudioPlayersVolumeMgr_muteAllButTrackUI(void* p);
extern "C" void* __ct__Q23EGG8DisposerFv(void* self);
extern "C" u32 fn_1_1EFDD0(void* arg);
extern "C" void SndThing_createInstance();
extern "C" void AudioManager_unlock(void* p);
extern "C" void SinglePlayer_stopInactiveSounds(void* p);
extern "C" void AudioReverbMgr_disable2(void* p);
extern "C" void AudioSinglePlayerValuesMgr_updateTracks(void* p);
extern "C" void AudioStreamsMgr_resetVolume(void* p);

extern "C" {
void* fn_1_20351C(void* self, s32 flag) {
    if (self != 0) {
        *(void**)self = lbl_1_data_16448;
        void* p = lbl_1_bss_5138;
        if (p != 0) {
            lbl_1_bss_5138 = 0;
            if (p != 0) {
                if (p != 0) {
                    *(void**)p = lbl_1_data_16448;
                    void* q = lbl_1_bss_5138;
                    if (q != 0) {
                        lbl_1_bss_5138 = 0;
                        if (q != 0) {
                            if (q != 0) {
                                *(void**)q = lbl_1_data_16448;
                                void* r = lbl_1_bss_5138;
                                if (r != 0) {
                                    lbl_1_bss_5138 = 0;
                                    if (r != 0) {
                                        if (r != 0) {
                                            *(void**)r = lbl_1_data_16448;
                                            void* s = lbl_1_bss_5138;
                                            if (s != 0) {
                                                lbl_1_bss_5138 = 0;
                                                if (s != 0) {
                                                    if (s != 0) {
                                                        *(void**)s = lbl_1_data_16448;
                                                        fn_1_2036B0();
                                                        __dt__Q23EGG8DisposerFv(s, 0);
                                                    }
                                                    ::operator delete(s);
                                                }
                                            }
                                            __dt__Q23EGG8DisposerFv(r, 0);
                                        }
                                        ::operator delete(r);
                                    }
                                }
                                __dt__Q23EGG8DisposerFv(q, 0);
                            }
                            ::operator delete(q);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(p, 0);
                }
                ::operator delete(p);
            }
        }
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
void* fn_1_203648() {
    if (lbl_1_bss_5138 == 0) {
        void* inst = ::operator new(0x10);
        if (inst != 0) {
            __ct__Q23EGG8DisposerFv(inst);
            *(void**)inst = lbl_1_data_16448;
        }
        lbl_1_bss_5138 = inst;
    }
    return lbl_1_bss_5138;
}
#pragma dont_inline on
void fn_1_2036B0() {
    void* p = lbl_1_bss_5138;
    if (p != 0) {
        lbl_1_bss_5138 = 0;
        if (p != 0) {
            if (p != 0) {
                *(void**)p = lbl_1_data_16448;
                void* q = lbl_1_bss_5138;
                if (q != 0) {
                    lbl_1_bss_5138 = 0;
                    if (q != 0) {
                        if (q != 0) {
                            *(void**)q = lbl_1_data_16448;
                            void* r = lbl_1_bss_5138;
                            if (r != 0) {
                                lbl_1_bss_5138 = 0;
                                fn_1_203764(r, 1);
                            }
                            __dt__Q23EGG8DisposerFv(q, 0);
                        }
                        ::operator delete(q);
                    }
                }
                __dt__Q23EGG8DisposerFv(p, 0);
            }
            ::operator delete(p);
        }
    }
}
void* fn_1_203764(void* self, s32 flag) {
    if (self != 0) {
        if (self != 0) {
            *(void**)self = lbl_1_data_16448;
            void* p = lbl_1_bss_5138;
            if (p != 0) {
                lbl_1_bss_5138 = 0;
                if (p != 0) {
                    fn_1_20351C(p, -1);
                    ::operator delete(p);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
#pragma dont_inline reset
s32 fn_1_203808() {
    return 0;
}
u32 fn_1_203810(const Kart::KartObjectProxy* self) {
    u32 result = 0;
    KartInputView* input = (KartInputView*)&self->getInput();
    InputObj* obj = input->obj;
    if (obj == 0) {
        return 0;
    }
    if (obj->getKind() <= 1) {
        switch (obj->getChannel()) {
        case 0:
            result = 2;
            break;
        case 1:
            result = 4;
            break;
        case 2:
            result = 8;
            break;
        case 3:
            result = 0x10;
            break;
        }
    }
    return result;
}
void AudioRSARPlayer_outputSoundToWiimotes(SoundHandleView* self, u32 mask) {
    if (WPADGetSpeakerVolume() == 0) {
        return;
    }
    if (self == 0) {
        return;
    }
    if (self->sound != 0) {
        BasicSound_SetOutputLine(self->sound, mask);
    }
    for (s32 i = 0; i < 4; i++) {
        if ((mask & (1U << (i + 1))) != 0) {
            f32 fvol = (f32)WPADGetSpeakerVolume() / lbl_1_rodata_127F0;
            if (self->sound != 0) {
                BasicSound_SetRemoteOutVolume(self->sound, (u32)i, fvol);
            }
        }
    }
}
void fn_1_2039B0(SoundHandleView* handle) {
    BasicSoundView* snd = handle->sound;
    if (snd->priority > 2) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (lbl_1_bss_5160[i] == 0) {
            lbl_1_bss_5160[i] = (snd != 0) ? snd->id : 0xFFFFFFFF;
            return;
        }
    }
}
bool AudioRSARPlayer_isDemo() {
    return sInstance__Q25Audio14RaceRSARPlayer->sectionId == 0x44;
}
void fn_1_203A34(RaceRSARPlayerView* self) {
    self->vtable = lbl_1_data_16518;
    self->state = 0;
    self->unk_0C = 0;
    self->unk_14 = 0;
    sInstance__Q25Audio14RaceRSARPlayer = self;
}
void* fn_1_203A5C(RaceRSARPlayerView* self, s32 flag) {
    if (self != 0) {
        self->vtable = lbl_1_data_16518;
        sInstance__Q25Audio14RaceRSARPlayer = 0;
        AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(Audio::PlayersVolumeMgr::sInstance);
        AudioGameHeap_destroySoundHeap(lbl_1_bss_4C70);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
static inline void initRSARPlayerBase(RaceRSARPlayerView* p, void* vtbl) {
    p->vtable = lbl_1_data_16518;
    p->state = 0;
    p->unk_0C = 0;
    p->unk_14 = 0;
    sInstance__Q25Audio14RaceRSARPlayer = p;
    p->vtable = vtbl;
}
void createInstance__Q25Audio14RaceRSARPlayerFUl(s32 arg) {
    switch (arg) {
    case 1: {
        RaceRSARPlayerView* p = (RaceRSARPlayerView*)::operator new(0x18);
        if (p != 0) {
            initRSARPlayerBase(p, lbl_1_data_164E8);
        }
        break;
    }
    case 2: {
        RaceRSARPlayerView* p = (RaceRSARPlayerView*)::operator new(0x1C);
        if (p != 0) {
            initRSARPlayerBase(p, lbl_1_data_164B8);
            if (p->sectionId != 0x44) {
                p->unk_15 = 0;
                p->unk_16 = 0;
                p->unk_17 = 0;
                p->unk_18 = 0;
                SndThing_createInstance();
            }
        }
        break;
    }
    case 3: {
        RaceRSARPlayerView* p = (RaceRSARPlayerView*)::operator new(0x18);
        if (p != 0) {
            initRSARPlayerBase(p, lbl_1_data_16488);
        }
        break;
    }
    case 4: {
        RaceRSARPlayerView* p = (RaceRSARPlayerView*)::operator new(0x18);
        if (p != 0) {
            initRSARPlayerBase(p, lbl_1_data_16458);
            p->unk_15 = 1;
        }
        break;
    }
    default: {
        RaceRSARPlayerView* p = (RaceRSARPlayerView*)::operator new(0x18);
        if (p != 0) {
            initRSARPlayerBase(p, lbl_1_data_16488);
        }
        break;
    }
    }
    lbl_1_bss_5174 = arg;
    AudioManager_unlock(Audio::Manager::sInstance);
    SinglePlayer_stopInactiveSounds(Audio::SinglePlayer::sInstance);
    if (((u8*)Audio::SinglePlayer::sInstance)[0x10] == 0) {
        AudioReverbMgr_disable2(lbl_1_bss_4C78);
        ((u8*)Audio::SinglePlayer::sInstance)[0x24] = 0;
        AudioSinglePlayerValuesMgr_updateTracks(lbl_1_bss_4C4C);
        AudioStreamsMgr_resetVolume(lbl_1_bss_4C50);
    }
}
void destroyInstance__Q25Audio14RaceRSARPlayerFv() {
    RaceRSARPlayerView* p = sInstance__Q25Audio14RaceRSARPlayer;
    if (p != 0) {
        if (p != 0) {
            p->vtable = lbl_1_data_16518;
            sInstance__Q25Audio14RaceRSARPlayer = 0;
            AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(Audio::PlayersVolumeMgr::sInstance);
            AudioGameHeap_destroySoundHeap(lbl_1_bss_4C70);
            ::operator delete(p);
        }
        sInstance__Q25Audio14RaceRSARPlayer = 0;
    }
}
void AudioRSARPlayer_close(RaceRSARPlayerView* self) {
    self->state = 4;
    ((VC_2C*)self)->call();
    if (self->unk_0C != 1) {
        fn_1_1EFDD0(lbl_1_bss_4FB0);
    }
}
void AudioRSARPlayer_onLoad(RaceRSARPlayerView* self) {
    self->state = 2;
}
void AudioRSARPlayer_stop(RaceRSARPlayerView* self) {
    self->state = 3;
    if (self->unk_0C != 1) {
        Audio::SinglePlayer::sInstance->stopSound(0x14);
    }
    if (AudioRSARPlayer_hasFinishedLoadingGroups() == 0) {
        DVDCancelAll();
    }
    AudioPlayersVolumeMgr_muteAllButTrackUI(Audio::PlayersVolumeMgr::sInstance);
}
}
