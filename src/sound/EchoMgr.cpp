#include <rk_types.h>

namespace {
struct Link { void* prev; void* next; };
struct Track : Link {
    virtual void destroy();
    virtual bool calc();
    int remaining;
    f32 target, value, step;
};
struct Channel {
    Track volume;
    Track echo;
    u32 unk38;
};
struct EchoMgr {
    void* vtable;
    u8 disposer[12];
    Channel channels[4];
};
}

extern "C" {
extern EchoMgr* lbl_1_bss_51C0;
extern void* lbl_1_data_16610[];
EchoMgr* AudioEchoMgr_disposer__dt(EchoMgr*, int) __attribute__((never_inline));
void AudioEchoMgr_destroyInstance() __attribute__((never_inline));
EchoMgr* AudioEchoMgr_destroy(EchoMgr*, int) __attribute__((never_inline));
void __ct__Q23EGG8DisposerFv(EchoMgr*);
void __dt__Q23EGG8DisposerFv(EchoMgr*, int);
EchoMgr* __nw__FUl(u32);
void __dl__FPv(void*);
void __ct__Q23EGG10AudioTrackFv(Track*);
void clampValue__Q23EGG10AudioTrackFff(Track*, f32, f32);
void applyValueChange__Q23EGG10AudioTrackFUlf(Track*, int, f32);
void* lbl_1_data_16620[] = {0, 0, (void*)AudioEchoMgr_disposer__dt, 0};
}

namespace {
inline void initChannel(Channel* channel, void* trackTable) {
    __ct__Q23EGG10AudioTrackFv(&channel->volume);
    *(void**)((u8*)&channel->volume + 8) = trackTable;
    __ct__Q23EGG10AudioTrackFv(&channel->echo);
    *(void**)((u8*)&channel->echo + 8) = trackTable;
}

// The disposer calls DestroyInstance, which in turn destroys the disposer.
// The original compiler expanded this cycle to different depths at each entry.
template <int depth> inline void destroyInstance() {
    EchoMgr* instance = lbl_1_bss_51C0;
    if (instance) {
        lbl_1_bss_51C0 = 0;
        if (instance) {
            if (instance) {
                instance->vtable = lbl_1_data_16620;
                destroyInstance<(depth > 0 ? depth - 1 : depth + 1)>();
                __dt__Q23EGG8DisposerFv(instance, 0);
            }
            __dl__FPv(instance);
        }
    }
}
template <> inline void destroyInstance<0>() { AudioEchoMgr_destroyInstance(); }
template <> inline void destroyInstance<-1>() {
    EchoMgr* instance = lbl_1_bss_51C0;
    if (instance) {
        lbl_1_bss_51C0 = 0;
        AudioEchoMgr_destroy(instance, 1);
    }
}
}

extern "C" {
EchoMgr* AudioEchoMgr_disposer__dt(EchoMgr* self, int freeMemory) {
    if (self) {
        self->vtable = lbl_1_data_16620;
        destroyInstance<4>();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

EchoMgr* AudioEchoMgr_createInstance() {
    if (!lbl_1_bss_51C0) {
        Channel* end;
        void* trackTable;
        EchoMgr* self = __nw__FUl(sizeof(EchoMgr));
        if (self) {
            __ct__Q23EGG8DisposerFv(self);
            self->vtable = lbl_1_data_16620;
            Channel* channel = self->channels;
            trackTable = lbl_1_data_16610;
            end = (Channel*)(self + 1);
            do {
                initChannel(channel, trackTable);
            } while (++channel < end);
        }
        lbl_1_bss_51C0 = self;
    }
    return lbl_1_bss_51C0;
}

void AudioEchoMgr_destroyInstance() { destroyInstance<-3>(); }

static inline void construct(EchoMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->vtable = lbl_1_data_16620;
    Channel* channel = self->channels;
    void* trackTable = lbl_1_data_16610;
    Channel* end = (Channel*)(self + 1);
    do {
        initChannel(channel, trackTable);
    } while (++channel < end);
}

EchoMgr* AudioEchoMgr_construct(EchoMgr* self) {
    construct(self);
    return self;
}

EchoMgr* AudioEchoMgr_destroy(EchoMgr* self, int freeMemory) {
    if (self) {
        if (self) {
            self->vtable = lbl_1_data_16620;
            EchoMgr* instance = lbl_1_bss_51C0;
            if (instance) {
                lbl_1_bss_51C0 = 0;
                if (instance) {
                    AudioEchoMgr_disposer__dt(instance, -1);
                    __dl__FPv(instance);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void AudioEchoMgr_init(EchoMgr* self, f32 volume, f32 echo) {
    for (int i = 0; i < 4; ++i) {
        self->channels[i].volume.value = volume;
        self->channels[i].echo.value = echo;
    }
}

void AudioEchoMgr_Shutdown(EchoMgr*) {}

void AudioEchoMgr_update(EchoMgr* self) {
    for (int i = 0; i < 4; ++i) {
        self->channels[i].volume.calc();
        clampValue__Q23EGG10AudioTrackFff(&self->channels[i].volume, 0.0f, 1.0f);
        self->channels[i].echo.calc();
        clampValue__Q23EGG10AudioTrackFff(&self->channels[i].echo, 0.0f, 1.0f);
    }
}

void AudioEchoMgr_setVolume(EchoMgr* self, int index, int frames, f32 volume) {
    applyValueChange__Q23EGG10AudioTrackFUlf(&self->channels[index].volume, frames, volume);
}

void AudioEchoMgr_setEcho(EchoMgr* self, int index, int frames, f32 echo) {
    applyValueChange__Q23EGG10AudioTrackFUlf(&self->channels[index].echo, frames, echo);
}
}
