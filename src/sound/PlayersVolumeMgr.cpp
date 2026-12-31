#include <rk_types.h>

namespace {
struct Link { void* prev; void* next; };
struct Track : Link {
    virtual void reset();
    virtual bool calc();
    int remaining;
    f32 target, value, step;
};
struct AudioManager {
    u8 unk00[0x5bc];
    void* archive;
};
struct PlayersVolumeMgr {
    void* vtable;
    u8 disposer[12];
};
}

extern "C" {
extern Track lbl_1_bss_4FD8[11];
extern AudioManager* sInstance__Q25Audio7Manager;
void* SoundArchivePlayer_GetSoundPlayer(void*, u32);
void SoundPlayer_SetVolume(void*, f32);
void SoundPlayer_StopAllSound(void*, int);
void SoundPlayer_PauseAllSound(void*, bool, int);
bool AudioTrack_calc_80717D2C(Track*);
extern PlayersVolumeMgr* sInstance__Q25Audio16PlayersVolumeMgr;
PlayersVolumeMgr* AudioPlayersVolumeMgr_disposer__dt(PlayersVolumeMgr*, int) __attribute__((never_inline));
void AudioPlayersVolumeMgr_destroyInstance() __attribute__((never_inline));
PlayersVolumeMgr* AudioPlayersVolumeMgr_destroy(PlayersVolumeMgr*, int) __attribute__((never_inline));
void __ct__Q23EGG8DisposerFv(PlayersVolumeMgr*);
void __dt__Q23EGG8DisposerFv(PlayersVolumeMgr*, int);
PlayersVolumeMgr* __nw__FUl(u32);
void __dl__FPv(void*);
void applyValueChange__Q23EGG10AudioTrackFUlf(Track*, int, f32);
void* lbl_1_data_163C0[] = {0, 0, (void*)AudioPlayersVolumeMgr_disposer__dt, 0};
}

namespace {
static const f32 defaultVolume[11] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

inline void* player(u32 i) {
    return SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->archive, i);
}

inline void applyVolume(u32 index, f32 volume) {
    SoundPlayer_SetVolume(player(index), volume);
}

inline void initTracks() {
    for (u32 i = 0; i < 11; ++i) {
        Track& track = lbl_1_bss_4FD8[i];
        track.reset();
        f32 volume = 0.0f;
        if (i <= 1) volume = defaultVolume[i];
        track.value = volume;
        applyVolume(i, track.value);
    }
}

// The disposer calls DestroyInstance, which in turn destroys the disposer.
// The original compiler expanded this cycle to different depths at each entry.
template <int depth> inline void destroyInstance() {
    PlayersVolumeMgr* instance = sInstance__Q25Audio16PlayersVolumeMgr;
    if (instance) {
        sInstance__Q25Audio16PlayersVolumeMgr = 0;
        if (instance) {
            if (instance) {
                instance->vtable = lbl_1_data_163C0;
                destroyInstance<(depth > 0 ? depth - 1 : depth + 1)>();
                __dt__Q23EGG8DisposerFv(instance, 0);
            }
            __dl__FPv(instance);
        }
    }
}
template <> inline void destroyInstance<0>() { AudioPlayersVolumeMgr_destroyInstance(); }
template <> inline void destroyInstance<-1>() {
    PlayersVolumeMgr* instance = sInstance__Q25Audio16PlayersVolumeMgr;
    if (instance) {
        sInstance__Q25Audio16PlayersVolumeMgr = 0;
        AudioPlayersVolumeMgr_destroy(instance, 1);
    }
}
}

extern "C" {
PlayersVolumeMgr* AudioPlayersVolumeMgr_disposer__dt(PlayersVolumeMgr* self, int freeMemory) {
    if (self) {
        self->vtable = lbl_1_data_163C0;
        destroyInstance<4>();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

PlayersVolumeMgr* AudioPlayersVolumeMgr_createInstance() {
    if (!sInstance__Q25Audio16PlayersVolumeMgr) {
        PlayersVolumeMgr* self = __nw__FUl(sizeof(PlayersVolumeMgr));
        if (self) {
            __ct__Q23EGG8DisposerFv(self);
            self->vtable = lbl_1_data_163C0;
            u32 i = 0;
            Track* track = lbl_1_bss_4FD8;
            const f32* initial = defaultVolume;
            do {
                track->reset();
                f32 volume = 0.0f;
                if (i <= 1) volume = *initial;
                track->value = volume;
                applyVolume(i, track->value);
                ++i;
                ++track;
                ++initial;
            } while (i < 11);
        }
        sInstance__Q25Audio16PlayersVolumeMgr = self;
    }
    return sInstance__Q25Audio16PlayersVolumeMgr;
}

void AudioPlayersVolumeMgr_destroyInstance() { destroyInstance<-3>(); }

PlayersVolumeMgr* AudioPlayersVolumeMgr_destroy(PlayersVolumeMgr* self, int freeMemory) {
    if (self) {
        if (self) {
            self->vtable = lbl_1_data_163C0;
            PlayersVolumeMgr* instance = sInstance__Q25Audio16PlayersVolumeMgr;
            if (instance) {
                sInstance__Q25Audio16PlayersVolumeMgr = 0;
                if (instance) {
                    AudioPlayersVolumeMgr_disposer__dt(instance, -1);
                    __dl__FPv(instance);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

PlayersVolumeMgr* fn_1_1FEE8C(PlayersVolumeMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->vtable = lbl_1_data_163C0;
    initTracks();
    return self;
}

void fn_1_1FEF54(PlayersVolumeMgr*) {
    for (u32 i = 0; i < 11; ++i) {
        Track& track = lbl_1_bss_4FD8[i];
        track.reset();
        f32 volume = 0.0f;
        if (i <= 1) volume = defaultVolume[i];
        track.value = volume;
        applyVolume(i, track.value);
    }
}

void fn_1_1FF004(PlayersVolumeMgr*, u32 i, f32 volume) {
    lbl_1_bss_4FD8[i].value = volume;
}

void fn_1_1FF01C(PlayersVolumeMgr*, u32 i, int frames, f32 volume) {
    applyValueChange__Q23EGG10AudioTrackFUlf(&lbl_1_bss_4FD8[i], frames, volume);
}

void AudioPlayersVolumeMgr_calc(PlayersVolumeMgr*) {
    for (u32 i = 0; i < 11; ++i) {
        AudioTrack_calc_80717D2C(&lbl_1_bss_4FD8[i]);
        applyVolume(i, lbl_1_bss_4FD8[i].value);
    }
}

void AudioPlayersVolumeMgr_stopAllPlayersButTrackUI(PlayersVolumeMgr*) {
    for (u32 i = 0; i < 11; ++i)
        if (i > 1) SoundPlayer_StopAllSound(player(i), 0);
}

static inline Track* volumeTrack(int i) {
    return (Track*)((u32)lbl_1_bss_4FD8 + i * sizeof(Track));
}

void AudioPlayersVolumeMgr_muteAllButTrackUI(PlayersVolumeMgr*) {
    for (int i = 0; i < 11u; ++i) {
        if (i <= 1u) continue;
        SoundPlayer_StopAllSound(player(i), 20);
        applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 20, 0.0f);
    }
}

void AudioPlayersVolumeMgr_resetAllButUI(PlayersVolumeMgr*) {
    for (int i = 0; i < 11; ++i)
        if (i != 1) volumeTrack(i)->value = defaultVolume[i];
}

void AudioPlayersVolumeMgr_reset(PlayersVolumeMgr*) {
    for (int i = 0; i < 11u; ++i) {
        if (i <= 1u) volumeTrack(i)->value = defaultVolume[i];
        else {
            volumeTrack(i)->value = 0.0f;
            applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 120, defaultVolume[i]);
        }
    }
}

void AudioPlayersVolumeMgr_pauseAllButTrackUI(PlayersVolumeMgr*, bool pause) {
    for (int i = 0; i < 11u; ++i)
        if (i > 1u) SoundPlayer_PauseAllSound(player(i), pause, 10);
}

void AudioPlayersVolumeMgr_setVolume(PlayersVolumeMgr*, u32 mode) {
    if (mode == 1) {
        for (int i = 0; i < 11u; ++i)
            if (i != 1u) applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 30, 0.5f * defaultVolume[i]);
    } else {
        for (int i = 0; i < 11u; ++i)
            if (i != 1u) applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 10, defaultVolume[i]);
    }
}

void fade__Q25Audio16PlayersVolumeMgrFb(PlayersVolumeMgr*, bool fast) {
    for (int i = 0; i < 11u; ++i) {
        if (i <= 1u || i == 7) continue;
        if (fast) applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 30, 0.35f * defaultVolume[i]);
        else applyValueChange__Q23EGG10AudioTrackFUlf(volumeTrack(i), 180, 0.35f * defaultVolume[i]);
    }
}
}
