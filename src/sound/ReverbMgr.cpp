// Class layout adapted from Pulsar (MIT).
#include <rk_types.h>

namespace {
struct Track {
    u8 link[8];
    void* vtable;
    int remaining;
    f32 target, value, step;
};
struct Parameters {
    f32 preDelayTime, fusedTime, coloration, damping, crosstalk;
    u32 earlyMode;
    f32 preDelayTimeMax;
    u32 fusedMode;
    f32 earlyGain, fusedGain;
};
struct Node { Node* next; Node* prev; };
struct Iterator {
    Node* node;
    Iterator(Node* p) : node(p) {}
    Iterator operator++(int) {
        Iterator previous = *this;
        node = node->next;
        return previous;
    }
    bool operator!=(Iterator other) const { return node != other.node; }
};
struct Player {
    u32 count;
    Node end;
    Iterator begin() { return end.next; }
    Iterator finish() { return &end; }
};
struct AudioManager { u8 unk00[0x5bc]; void* archive; u8 unk5C0[0x28c]; u8 effects; };
struct ReverbMgr {
    void* vtable;
    u8 disposer[12];
    bool prepared;
    Parameters params;
    Track tracks[4];
};
}

extern "C" {
extern AudioManager* sInstance__Q25Audio7Manager;
Player* SoundArchivePlayer_GetSoundPlayer(void*, u32);
extern char lbl_1_data_14E64[], lbl_1_data_14E88[], lbl_1_data_14E94[], lbl_1_data_14EB8[];
void Panic(const char*, int, const char*, ...);
void detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(void**, void*);
void BasicSound_SetFxSend(void*, int, f32);
void DetachSound__Q34nw4r3snd11SoundHandleFv(void**);
void AudioFxMgr_clearFx(void*, int, int);
void AudioFxMgr_createFxReverb(void*, int, Parameters*);
void AXSetAuxAReturnVolume(u16);
extern ReverbMgr* lbl_1_bss_4C78;
extern void* lbl_1_data_16610[];
ReverbMgr* AudioReverbMgr_disposer__dt(ReverbMgr*, int) __attribute__((never_inline));
void AudioReverbMgr_destroyInstance() __attribute__((never_inline));
ReverbMgr* AudioReverbMgr_destroy(ReverbMgr*, int) __attribute__((never_inline));
void __ct__Q23EGG8DisposerFv(ReverbMgr*);
void __dt__Q23EGG8DisposerFv(ReverbMgr*, int);
ReverbMgr* __nw__FUl(u32);
void __dl__FPv(void*);
void __ct__Q23EGG10AudioTrackFv(Track*);
void* lbl_1_data_14E58[] = {0, 0, (void*)AudioReverbMgr_disposer__dt};
}

namespace {
inline void initTrack(Track* track, void* trackTable) {
    __ct__Q23EGG10AudioTrackFv(track);
    track->vtable = trackTable;
}

// The disposer calls DestroyInstance, which in turn destroys the disposer.
// The original compiler expanded this cycle to different depths at each entry.
template <int depth> inline void destroyInstance() {
    ReverbMgr* instance = lbl_1_bss_4C78;
    if (instance) {
        lbl_1_bss_4C78 = 0;
        if (instance) {
            if (instance) {
                instance->vtable = lbl_1_data_14E58;
                destroyInstance<(depth > 0 ? depth - 1 : depth + 1)>();
                __dt__Q23EGG8DisposerFv(instance, 0);
            }
            __dl__FPv(instance);
        }
    }
}
template <> inline void destroyInstance<0>() { AudioReverbMgr_destroyInstance(); }
template <> inline void destroyInstance<-1>() {
    ReverbMgr* instance = lbl_1_bss_4C78;
    if (instance) {
        lbl_1_bss_4C78 = 0;
        AudioReverbMgr_destroy(instance, 1);
    }
}
}

extern "C" {
void fn_1_1EDEE0(void** handle) {
    void* sound = *handle;
    f32 volume = lbl_1_bss_4C78->tracks[0].value;
    if (!sound) return;
    BasicSound_SetFxSend(sound, 0, volume);
}

ReverbMgr* AudioReverbMgr_disposer__dt(ReverbMgr* self, int freeMemory) {
    if (self) {
        self->vtable = lbl_1_data_14E58;
        destroyInstance<4>();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

ReverbMgr* AudioReverbMgr_createInstance() {
    if (!lbl_1_bss_4C78) {
        ReverbMgr* self = __nw__FUl(sizeof(ReverbMgr));
        if (self) {
            __ct__Q23EGG8DisposerFv(self);
            self->vtable = lbl_1_data_14E58;
            self->prepared = false;
            self->params.preDelayTime = 0.02f;
            self->params.fusedTime = 3.0f;
            self->params.coloration = 0.6f;
            self->params.damping = 0.4f;
            self->params.crosstalk = 1.0f;
            self->params.earlyMode = 5;
            self->params.preDelayTimeMax = 0.02f;
            self->params.fusedMode = 0;
            self->params.earlyGain = 0.0f;
            self->params.fusedGain = 1.0f;
            Track* track = self->tracks;
            do {
                initTrack(track, lbl_1_data_16610);
            } while (++track < (Track*)(self + 1));
        }
        lbl_1_bss_4C78 = self;
    }
    return lbl_1_bss_4C78;
}

void AudioReverbMgr_destroyInstance() { destroyInstance<-3>(); }

static inline void construct(ReverbMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->vtable = lbl_1_data_14E58;
    self->prepared = false;
    self->params.preDelayTime = 0.02f;
    self->params.fusedTime = 3.0f;
    self->params.coloration = 0.6f;
    self->params.damping = 0.4f;
    self->params.crosstalk = 1.0f;
    self->params.earlyMode = 5;
    self->params.preDelayTimeMax = 0.02f;
    self->params.fusedMode = 0;
    self->params.earlyGain = 0.0f;
    self->params.fusedGain = 1.0f;
    Track* track = self->tracks;
    void* trackTable = lbl_1_data_16610;
    Track* end = (Track*)(self + 1);
    do {
        initTrack(track, trackTable);
    } while (++track < end);
}

ReverbMgr* AudioReverbMgr_construct(ReverbMgr* self) {
    construct(self);
    return self;
}

ReverbMgr* AudioReverbMgr_destroy(ReverbMgr* self, int freeMemory) {
    if (self) {
        if (self) {
            self->vtable = lbl_1_data_14E58;
            ReverbMgr* instance = lbl_1_bss_4C78;
            if (instance) {
                lbl_1_bss_4C78 = 0;
                if (instance) {
                    AudioReverbMgr_disposer__dt(instance, -1);
                    __dl__FPv(instance);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}


void AudioReverbMgr_disable(ReverbMgr* self) {
    for (int i = 0; i < 4; ++i) self->tracks[i].value = 0.0f;
    self->prepared = false;
}

static inline void clearPlayer(Player* player, Iterator next) {
    while (next != player->finish()) {
        Node* node = (next++).node;
        void* handle = 0;
        if (!node) Panic(lbl_1_data_14E88, 573, lbl_1_data_14E64);
        void* sound = (u8*)node - 0xe8;
        if (!sound) Panic(lbl_1_data_14EB8, 403, lbl_1_data_14E94);
        detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(&handle, sound);
        f32 volume = lbl_1_bss_4C78->tracks[0].value;
        if (handle) BasicSound_SetFxSend(handle, 0, volume);
        DetachSound__Q34nw4r3snd11SoundHandleFv(&handle);
    }
}

void AudioReverbMgr_clear(ReverbMgr* self) {
    AudioReverbMgr_disable(self);
    for (u32 i = 0; i < 11; ++i) {
        if (i <= 1) continue;
        Player* player = SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->archive, i);
        clearPlayer(player, player->begin());
    }
    AudioFxMgr_clearFx(&sInstance__Q25Audio7Manager->effects, 0, 0);
    AudioFxMgr_clearFx(&sInstance__Q25Audio7Manager->effects, 1, 0);
    AudioFxMgr_clearFx(&sInstance__Q25Audio7Manager->effects, 2, 0);
}

void* fn_1_1EE4B8(void* self, int freeMemory) {
    if (self && freeMemory > 0) __dl__FPv(self);
    return self;
}

void AudioReverbMgr_prepare(ReverbMgr* self, Parameters& params) {
    self->params.preDelayTime = params.preDelayTime;
    self->params.fusedTime = params.fusedTime;
    self->params.coloration = params.coloration;
    self->params.damping = params.damping;
    self->params.crosstalk = params.crosstalk;
    self->params.earlyMode = params.earlyMode;
    self->params.preDelayTimeMax = params.preDelayTimeMax;
    self->params.fusedMode = params.fusedMode;
    self->params.earlyGain = params.earlyGain;
    self->params.fusedGain = params.fusedGain;
    AudioFxMgr_createFxReverb(&sInstance__Q25Audio7Manager->effects, 0, &self->params);
    self->prepared = true;
}

void AudioReverbMgr_play(ReverbMgr* self) {
    AudioFxMgr_clearFx(&sInstance__Q25Audio7Manager->effects, 0, 0);
    if (self->prepared) {
        AudioFxMgr_createFxReverb(&sInstance__Q25Audio7Manager->effects, 0, &self->params);
        AXSetAuxAReturnVolume(0x8000);
    }
}

void AudioReverbMgr_disable2(ReverbMgr* self) {
    AudioReverbMgr_disable(self);
}

char lbl_1_data_14E64[36] = "NW4R:Pointer must not be NULL (p)";
char lbl_1_data_14E88[12] = "LinkList.h";
char lbl_1_data_14E94[36] = "NW4R:Pointer must not be NULL (p)";
char lbl_1_data_14EB8[12] = "LinkList.h";
}
