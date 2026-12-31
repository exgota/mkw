#include <rk_types.h>

struct SoundRange { u16 first, last; };
struct MiiVoice { int id, size, gender; float pitch; };
struct VoicePicker {
    virtual void destroy(int);
    virtual void* play(void*);
    u8 state[0x2c];
};
struct EnvelopeBase { u8 pad[8]; };
struct SoundEnvelope : EnvelopeBase {
    virtual void reset();
    virtual void update();
    virtual void fade(int, float, int);
    virtual void stop();
};
struct CharacterSoundMgr {
    void** vtable;
    u8 disposer[12];
    int alternate;
    void* menuHandle;
    u32 pending;
    int delay;
    int lastPage;
    bool queued;
    int cooldown;
    u32 pad2C;
    VoicePicker menu[48][4];
    void* handles[4];
    SoundEnvelope* menuEnvelope;
    u32 pad2444;
    VoicePicker voices[48][3];
    void* handle;
    int category;
    int duration;
    s16 speaker;
    int history[12][3];
    SoundEnvelope* envelope;
    void* actors[12];
    int pad401C;
    VoicePicker original[3][2];
    VoicePicker current[3][2];
    MiiVoice mii[4];
    int miiCount;
    int pad42A4;
    VoicePicker miiPickers[24];
    u32 seeds[12];
};
struct MenuContext { u8 pad[0x12c]; int characters[4]; };
struct SectionMgr { void* section; u8 pad[0x94]; MenuContext* context; };
struct Page { void* vtable; int id; };
struct RaceConfig { u8 pad[0x25]; u8 players; u8 pad26[0xb70 - 0x26]; int mode, type; };
struct SoundManager {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void* play(void*, u32);
    u8 pad[0x5b8];
    void* archive;
};
extern "C" {
extern SoundManager* sInstance__Q25Audio7Manager;
extern CharacterSoundMgr* sInstance__Q25Sound18DriverSoundManager;
extern void* lbl_1_bss_7058;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern void* lbl_1_data_292A8[];
extern const SoundRange* lbl_1_data_29268[];
extern const SoundRange* lbl_1_data_29160[];
void* __nw__FUl(unsigned long);
void __dl__FPv(void*);
void __ct__Q23EGG8DisposerFv(void*);
void __dt__Q23EGG8DisposerFv(void*,int);
void __construct_array(void*, void (*)(), void (*)(), int, int);
void __destroy_arr(void*, void (*)(), int, int);
void AudioRandomCharacterPicker_construct();
void AudioRandomCharacterPicker_destroy();
void AudioHandle_construct();
void fn_1_1E73CC();
void AudioRandomSoundPicker_construct();
void AudioRandomSoundPicker_destroy();
void fn_1_3573D4(VoicePicker*, u32, u32, u8, void*);
void fn_1_356DAC(VoicePicker*, u32, u32, u8);
void fn_1_35718C(VoicePicker*);
void fn_1_3572F0(VoicePicker*, VoicePicker*);
void fn_1_357118(VoicePicker*, u32, bool);
void DetachSound__Q34nw4r3snd11SoundHandleFv(void*);
void Stop__Q44nw4r3snd6detail10BasicSoundFi(void*, int);
void* SoundArchivePlayer_GetSoundPlayer(void*, int);
void SoundPlayer_SetPlayableSound(void*, int);
void CharacterActor_updateEnvelope(void*);
void fn_80214340();
SoundEnvelope* __ct__Q23EGG16SimpleAudioTrackFQ33EGG16SimpleAudioTrack4TypePQ34nw4r3snd11SoundHandle(SoundEnvelope*, int, void*);
u32 nextU32__Q24Util6RandomFUl(void*, u32);
Page* getTopLayerPage__Q22UI7SectionCFv(void*);
void fn_1_358E48(CharacterSoundMgr*) __attribute__((never_inline));
void* fn_1_358708(CharacterSoundMgr*, int, int, int) __attribute__((never_inline));
void* fn_1_35886C(CharacterSoundMgr*, int, int) __attribute__((never_inline));
static inline bool isMii(int id) { return id >= 0x18 && id <= 0x29; }
struct Mii { u8 pad[0x64]; u32 color; u8 pad68[0x34]; u32 flags; u8 padA0[8]; int size; };
struct VoiceIndex { int index, unk; };
void CharacterActor_getMiiVoiceIndex(VoiceIndex*, MiiVoice*);
void fn_1_358F90(CharacterSoundMgr*, const Mii*, MiiVoice*, int) __attribute__((never_inline));
void BasicSound_SetVolume(void*, float, int);
void BasicSound_SetPan(void*, float);
void BasicSound_SetPitch(void*, float);
void SeqSoundHandle_construct(void**, void**);
void SeqSoundHandle_DetachSound(void**);
void SeqSound_WriteVariable(void*, int, int);
struct GameState { u8 pad[0x21]; u8 state; };
struct CharacterActor {
    u8 pad[0x120];
    MiiVoice voice;
    u8 pad130[0x6fa - 0x130];
    bool local;
    bool isMii;
};
extern GameState* sInstance__12MenuModelMgr;
bool fn_1_3571D0(VoicePicker*, u32);
void fn_1_357238(VoicePicker*, u32);
u32 fn_1_356DE0(VoicePicker*);
u32 fn_1_356FF0(VoicePicker*);
void CharacterActor_setMiiVoice(void*, MiiVoice*);
void fn_1_359004(CharacterSoundMgr*, MiiVoice*) __attribute__((never_inline));
void fn_1_3590D4(CharacterSoundMgr*, MiiVoice*) __attribute__((never_inline));
void fn_1_3592A8(CharacterSoundMgr*, MiiVoice*);
void fn_1_358F14(CharacterSoundMgr*);
static inline void** getHandle(CharacterSoundMgr* self, int player) { return &self->handles[player]; }
static inline MiiVoice* getVoice(CharacterSoundMgr* self, int player) { return &self->mii[player]; }
static inline int getState() { return sInstance__12MenuModelMgr->state; }

static const SoundRange menuVoices[] = {
    {0x39b, 0x39d}, {0x3b9, 0x3bb}, {0x3ce, 0x3d0}, {0x3d1, 0x3d3},
    {0x3bc, 0x3be}, {0x3c5, 0x3c7}, {0x3b3, 0x3b5}, {0x39e, 0x3a0},
    {0x3c2, 0x3c4}, {0x3d4, 0x3d6}, {0x3a1, 0x3a3}, {0x3cb, 0x3cd},
    {0x3b6, 0x3b8}, {0x3bf, 0x3c1}, {0x3c8, 0x3ca}, {0x3a7, 0x3a9},
    {0x3a4, 0x3a6}, {0x3aa, 0x3ac}, {0x3b0, 0x3b2}, {0x3d7, 0x3d9},
    {0x3ad, 0x3af}, {0x3dd, 0x3df}, {0x3da, 0x3dc}, {0x3e0, 0x3e2},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
    {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d}, {0x39b, 0x39d},
};

static const SoundRange confirmVoices[] = {
    {0x42b, 0x42d}, {0x440, 0x442}, {0x449, 0x44b}, {0x392, 0x392},
    {0x443, 0x445}, {0x392, 0x392}, {0x43a, 0x43c}, {0x42e, 0x430},
    {0x392, 0x392}, {0x392, 0x392}, {0x431, 0x433}, {0x446, 0x448},
    {0x43d, 0x43f}, {0x392, 0x392}, {0x392, 0x392}, {0x437, 0x439},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
};

static const SoundRange bikeVoices[] = {
    {0x44c, 0x44c}, {0x45a, 0x45a}, {0x462, 0x462}, {0x464, 0x464},
    {0x392, 0x392}, {0x392, 0x392}, {0x456, 0x456}, {0x44e, 0x44e},
    {0x45e, 0x45e}, {0x392, 0x392}, {0x392, 0x392}, {0x460, 0x460},
    {0x458, 0x458}, {0x45c, 0x45c}, {0x392, 0x392}, {0x452, 0x452},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x454, 0x454}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
};

static const SoundRange kartVoices[] = {
    {0x44d, 0x44d}, {0x45b, 0x45b}, {0x463, 0x463}, {0x465, 0x465},
    {0x392, 0x392}, {0x392, 0x392}, {0x457, 0x457}, {0x44f, 0x44f},
    {0x45f, 0x45f}, {0x392, 0x392}, {0x392, 0x392}, {0x461, 0x461},
    {0x459, 0x459}, {0x45d, 0x45d}, {0x392, 0x392}, {0x453, 0x453},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x455, 0x455}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
};

static const SoundRange miiVoices[] = {
    {0x3e3, 0x3e5}, {0x3e6, 0x3e8}, {0x3e9, 0x3eb}, {0x3ec, 0x3ee},
    {0x3ef, 0x3f1}, {0x3f2, 0x3f4}, {0x3f5, 0x3f7}, {0x3f8, 0x3fa},
    {0x3fb, 0x3fd}, {0x3fe, 0x400}, {0x401, 0x403}, {0x404, 0x406},
    {0x407, 0x409}, {0x40a, 0x40c}, {0x40d, 0x40f}, {0x410, 0x412},
    {0x413, 0x415}, {0x416, 0x418}, {0x419, 0x41b}, {0x41c, 0x41e},
    {0x41f, 0x421}, {0x422, 0x424}, {0x425, 0x427}, {0x428, 0x42a},
};

static const u32 characterClips[] = {
    0x39c, 0x3b9, 0x3ce, 0x3d1,
    0x3be, 0x3c7, 0x3b4, 0x39f,
    0x3c4, 0x3d4, 0x3a2, 0x3cc,
    0x3b8, 0x3bf, 0x3c8, 0x3a7,
    0x3a6, 0x3ab, 0x3b0, 0x3d8,
    0x3af, 0x3de, 0x3dc, 0x3e2,
    0x392, 0x392, 0x392, 0x392,
    0x392, 0x392, 0x392, 0x392,
    0x392, 0x392, 0x392, 0x392,
    0x392, 0x392, 0x392, 0x392,
    0x392, 0x392, 0x392, 0x392,
    0x392, 0x392, 0x392, 0x392,
};

static const u32 miiClips[] = {
    0x3e3, 0x3e6, 0x3e9, 0x3ec,
    0x3ef, 0x3f2, 0x3f5, 0x3f8,
    0x3fb, 0x3fe, 0x401, 0x404,
    0x407, 0x40a, 0x40d, 0x410,
    0x413, 0x416, 0x419, 0x41c,
    0x41f, 0x422, 0x425, 0x428,
};

const SoundRange* lbl_1_data_29268[] = {menuVoices, confirmVoices, bikeVoices, kartVoices};

CharacterSoundMgr* fn_1_357B58(CharacterSoundMgr*);
CharacterSoundMgr* fn_1_357C90(CharacterSoundMgr*, int) __attribute__((never_inline));
void fn_1_357DC8(CharacterSoundMgr*);
void fn_1_35802C(CharacterSoundMgr*);
void fn_1_3581A0(CharacterSoundMgr*);

static inline void dispose(CharacterSoundMgr* self) {
    if (self) {
        self->vtable = lbl_1_data_292A8;
        if (sInstance__Q25Sound18DriverSoundManager) {
            CharacterSoundMgr* mgr = sInstance__Q25Sound18DriverSoundManager;
            sInstance__Q25Sound18DriverSoundManager = 0;
            fn_1_357C90(mgr, 1);
        }
        __dt__Q23EGG8DisposerFv(self, 0);
    }
}

static inline void destroyMembers(CharacterSoundMgr* self) {
    __destroy_arr(self->miiPickers, AudioRandomCharacterPicker_destroy, 0x30, 24);
    __destroy_arr(self->current, AudioRandomSoundPicker_destroy, 0x30, 6);
    __destroy_arr(self->original, AudioRandomSoundPicker_destroy, 0x30, 6);
    if (&self->handle)
        DetachSound__Q34nw4r3snd11SoundHandleFv(&self->handle);
    __destroy_arr(self->voices, AudioRandomCharacterPicker_destroy, 0x30, 144);
    __destroy_arr(self->handles, fn_1_1E73CC, 4, 4);
    __destroy_arr(self->menu, AudioRandomCharacterPicker_destroy, 0x30, 192);
    if (&self->menuHandle)
        DetachSound__Q34nw4r3snd11SoundHandleFv(&self->menuHandle);
    dispose(self);
}

static inline void releaseInstance() {
    CharacterSoundMgr* mgr = sInstance__Q25Sound18DriverSoundManager;
    if (mgr) {
        sInstance__Q25Sound18DriverSoundManager = 0;
        if (mgr) {
            destroyMembers(mgr);
            __dl__FPv(mgr);
        }
    }
}

CharacterSoundMgr* fn_1_357788(CharacterSoundMgr* self, int deleting) {
    if (self) {
        self->vtable = lbl_1_data_292A8;
        releaseInstance();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (deleting > 0)
            __dl__FPv(self);
    }
    return self;
}

static inline void construct(CharacterSoundMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->vtable = lbl_1_data_292A8;
    self->menuHandle = 0;
    __construct_array(self->menu, AudioRandomCharacterPicker_construct, AudioRandomCharacterPicker_destroy, 0x30, 192);
    __construct_array(self->handles, AudioHandle_construct, fn_1_1E73CC, 4, 4);
    __construct_array(self->voices, AudioRandomCharacterPicker_construct, AudioRandomCharacterPicker_destroy, 0x30, 144);
    self->handle = 0;
    __construct_array(self->original, AudioRandomSoundPicker_construct, AudioRandomSoundPicker_destroy, 0x30, 6);
    __construct_array(self->current, AudioRandomSoundPicker_construct, AudioRandomSoundPicker_destroy, 0x30, 6);
    __construct_array(self->miiPickers, AudioRandomCharacterPicker_construct, AudioRandomCharacterPicker_destroy, 0x30, 24);
    fn_1_357DC8(self);
}

CharacterSoundMgr* fn_1_357904() {
    if (!sInstance__Q25Sound18DriverSoundManager) {
        CharacterSoundMgr* mgr = (CharacterSoundMgr*)__nw__FUl(sizeof(CharacterSoundMgr));
        if (mgr)
            construct(mgr);
        sInstance__Q25Sound18DriverSoundManager = mgr;
    }
    return sInstance__Q25Sound18DriverSoundManager;
}

void fn_1_357A28() { releaseInstance(); }

CharacterSoundMgr* fn_1_357B58(CharacterSoundMgr* self) {
    construct(self);
    return self;
}

void* fn_1_357C50(void* self, int deleting) {
    if (self && deleting > 0)
        __dl__FPv(self);
    return self;
}

CharacterSoundMgr* fn_1_357C90(CharacterSoundMgr* self, int deleting) {
    if (self) {
        destroyMembers(self);
        if (deleting > 0)
            __dl__FPv(self);
    }
    return self;
}

static inline SoundEnvelope* createEnvelope(int player, void* handle) {
    SoundEnvelope* envelope = (SoundEnvelope*)__nw__FUl(0x28);
    if (envelope)
        envelope = __ct__Q23EGG16SimpleAudioTrackFQ33EGG16SimpleAudioTrack4TypePQ34nw4r3snd11SoundHandle(envelope, player, handle);
    return envelope;
}

void fn_1_357DC8(CharacterSoundMgr* self) {
    for (int character = 0; character < 48; character++) {
        for (int i = 0; i < 4; i++) {
            const SoundRange& range = lbl_1_data_29268[i][character];
            fn_1_3573D4(&self->menu[character][i], range.first, range.last, 100, 0);
        }
        for (int i = 0; i < 3; i++) {
            const SoundRange& range = lbl_1_data_29160[character][i];
            if (range.first != 0x392 && range.last != 0x392)
                fn_1_3573D4(&self->voices[character][i], range.first, range.last, 100, 0);
        }
    }
    self->envelope = createEnvelope(0, &self->handle);
    for (int i = 0; i < 12; ++i)
        for (int j = 0; j < 3; ++j)
            self->history[i][j] = -1;
    fn_1_35802C(self);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j) {
            fn_1_356DAC(&self->original[i][j], 0, 3, 100);
            fn_1_356DAC(&self->current[i][j], 0, 3, 100);
        }
    }
    self->miiCount = 0;
    fn_1_358E48(self);
    for (int i = 0; i < 24; ++i)
        fn_1_3573D4(&self->miiPickers[i], miiVoices[i].first, miiVoices[i].last, 100, 0);
    self->pending = -1;
    self->alternate = 0;
    self->queued = false;
    self->cooldown = 0;
    self->menuEnvelope = createEnvelope(2, &self->menuHandle);
}

void fn_1_35802C(CharacterSoundMgr* self) {
    fn_1_3581A0(self);
    self->category = -1;
    self->speaker = -1;
    self->duration = 0;
    self->miiCount = 0;
    self->envelope->reset();
    fn_80214340();
    fn_1_358F14(self);
    if (spInstance__Q26System10RaceConfig && spInstance__Q26System10RaceConfig->type != 1) {
        for (int i = 0; i < 12; i++)
            self->seeds[i] = nextU32__Q24Util6RandomFUl(lbl_1_bss_7058, -1);
    }
    if (spInstance__Q26System10RaceConfig) {
        void* player = SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->archive, 9);
        if (spInstance__Q26System10RaceConfig->mode == 3 && spInstance__Q26System10RaceConfig->players >= 2)
            SoundPlayer_SetPlayableSound(player, 2);
        else
            SoundPlayer_SetPlayableSound(player, 4);
    }
}

void fn_1_3581A0(CharacterSoundMgr* self) {
    for (int i = 0; i < 12; ++i)
        self->actors[i] = 0;
}

void fn_1_3581D8(CharacterSoundMgr* self) {
    if (self->handle)
        ++self->duration;
    else if (self->speaker != -1) {
        self->speaker = -1;
        self->duration = 0;
    }
    for (int i = 0; i < 12; i++)
        if (self->actors[i])
            CharacterActor_updateEnvelope(self->actors[i]);
    self->envelope->update();
}

void fn_1_358284(CharacterSoundMgr* self) {
    int page = getTopLayerPage__Q22UI7SectionCFv(sInstance__Q22UI10SectionMgr->section)->id;
    if (self->queued && --self->delay <= 0) {
        if (self->pending != -1 && page == 0x57 && sInstance__Q25Audio7Manager->play(&self->menuHandle, self->pending)) {
            if (self->alternate == 1)
                self->cooldown = 10;
            else if (--self->cooldown < 0)
                self->cooldown = 0;
        }
        self->pending = -1;
        self->queued = false;
    }
    if (self->menuHandle) {
        if (self->lastPage == 0x57 && page != 0x57)
            self->menuEnvelope->fade(0xffff, 0.5f, 30);
        self->menuEnvelope->update();
        self->lastPage = page;
    }
}

void fn_1_3583C0(CharacterSoundMgr* self) { self->pending = -1; }

void fn_1_3583CC(CharacterSoundMgr* self) {
    self->queued = true;
    self->delay = 60;
}

void playTitleSound__Q25Sound18DriverSoundManagerFUl(CharacterSoundMgr* self, int event) {
    self->pending = -1;
    self->menuEnvelope->reset();
    if (self->menuHandle) {
        self->queued = false;
        return;
    }
    self->pending = -1;
    switch (event) {
    default:
        self->queued = false;
        break;
    case 0:
        self->pending = 0x393;
        self->alternate = 0;
        break;
    case 1:
        if (!nextU32__Q24Util6RandomFUl(lbl_1_bss_7058, 15) && self->alternate != 1 && self->cooldown <= 0) {
            self->pending = 0x395;
            self->delay += 60;
            self->alternate = 1;
        } else {
            self->pending = 0x394;
            self->alternate = 0;
        }
        break;
    case 2:
        if (!nextU32__Q24Util6RandomFUl(lbl_1_bss_7058, 5) && self->alternate != 1 && self->cooldown <= 0) {
            self->pending = 0x399;
            self->alternate = 1;
        } else {
            self->pending = 0x398;
            self->alternate = 0;
        }
        break;
    case 3:
        if (!nextU32__Q24Util6RandomFUl(lbl_1_bss_7058, 5) && self->alternate != 1 && self->cooldown <= 0) {
            self->pending = 0x397;
            self->alternate = 1;
        } else {
            self->pending = 0x396;
            self->alternate = 0;
        }
        break;
    case 4:
        self->pending = 0x39a;
        self->alternate = 0;
        break;
    }
}

void* playSelectSound__Q25Sound18DriverSoundManagerFUll(CharacterSoundMgr* self, int player, int character) {
    if (player >= 4)
        return 0;
    if (character == -1)
        character = sInstance__Q22UI10SectionMgr->context->characters[player];
    if (isMii(character))
        return fn_1_35886C(self, 0, player);
    return fn_1_358708(self, 0, character, player);
}

void* playVehicleSound__Q25Sound18DriverSoundManagerFl(CharacterSoundMgr* self, int player) {
    if (player >= 4)
        return 0;
    int character = sInstance__Q22UI10SectionMgr->context->characters[player];
    if (isMii(character))
        return fn_1_35886C(self, 1, player);
    return fn_1_358708(self, 1, character, player);
}

void* playTeamSound__Q25Sound18DriverSoundManagerFUll(CharacterSoundMgr* self, int player, int vehicle) {
    if (player >= 4)
        return 0;
    int event = 2;
    if (vehicle == 0)
        event = 3;
    else if (vehicle != 1)
        event = -2;
    int character = sInstance__Q22UI10SectionMgr->context->characters[player];
    if (isMii(character))
        return fn_1_35886C(self, event, player);
    return fn_1_358708(self, event, character, player);
}

static inline void setVoiceTrack(void** handle) {
    void* sound;
    SeqSoundHandle_construct(&sound, handle);
    if (sound)
        SeqSound_WriteVariable(sound, 12, 1);
    SeqSoundHandle_DetachSound(&sound);
}

void* fn_1_358708(CharacterSoundMgr* self, int event, int character, int player) {
    if (character < 0)
        return 0;
    if ((u32)character > 47)
        return 0;
    void** handle;
    int index = event;
    if (event == -2)
        index = 0;
    if (index != 0) {
        if ((u32)index > 3)
            index = 0;
        else if (character == 4 && event >= 2 && event <= 3)
            index = 1;
        else if (lbl_1_data_29268[event][character].first == 0x392)
            index = 0;
    }
    handle = &self->handles[player];
    if (*handle)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(*handle, 2);
    void* result = self->menu[character][index].play(handle);
    if (result) {
        if (*handle)
            BasicSound_SetVolume(*handle, 0.85f, 0);
        if (event == 1)
            setVoiceTrack(handle);
    }
    return result;
}

static inline void setPitch(void** handle, float pitch) {
    if (*handle)
        BasicSound_SetPitch(*handle, pitch);
}

void* fn_1_35886C(CharacterSoundMgr* self, int event, int player) {
    void** handle;
    VoiceIndex voice;
    CharacterActor_getMiiVoiceIndex(&voice, getVoice(self, player));
    handle = getHandle(self, player);
    if (*handle)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(*handle, 2);
    void* result = self->miiPickers[voice.index].play(handle);
    if (result) {
        if (*handle)
            BasicSound_SetVolume(*handle, 0.6f, 0);
        if (*handle)
            BasicSound_SetPan(*handle, 0.0f);
        setPitch(handle, self->mii[player].pitch);
        if (event == 1)
            setVoiceTrack(handle);
    }
    return result;
}

void* playMiiSound__Q25Sound18DriverSoundManagerFUl(CharacterSoundMgr* self, int player) {
    return fn_1_35886C(self, 0, player);
}

float fn_1_358994() { return 0.0f; }

void* fn_1_3589A0(CharacterSoundMgr* self, u32 character) {
    if (character > 47)
        return 0;
    u32 sound = characterClips[character];
    if (sound == 0x392)
        return 0;
    void* result = sInstance__Q25Audio7Manager->play(self->handles, sound);
    if (result) {
        if (self->handles[0])
            BasicSound_SetVolume(self->handles[0], 0.85f, 0);
        fn_1_357118(&self->menu[character][0], sound, true);
    }
    return result;
}

void* fn_1_358A78(CharacterSoundMgr* self, Mii* mii) {
    if (!mii)
        return 0;
    MiiVoice info;
    fn_1_358F90(self, mii, &info, 1);
    VoiceIndex voice;
    CharacterActor_getMiiVoiceIndex(&voice, &info);
    void* result = sInstance__Q25Audio7Manager->play(self->handles, miiClips[voice.index]);
    if (result) {
        if (self->handles[0])
            BasicSound_SetVolume(self->handles[0], 0.8f, 0);
        setPitch(self->handles, info.pitch);
        fn_1_357118(&self->miiPickers[voice.index], miiClips[voice.index], true);
    }
    return result;
}

VoicePicker* fn_1_358B68(CharacterSoundMgr* self, int character, int index) {
    return &self->voices[character][index];
}

void** fn_1_358B80(CharacterSoundMgr* self, int character, s16 player, int event, u32 sound) {
    if (character >= 48)
        return 0;
    if (self->handle)
        if (self->handle)
            Stop__Q44nw4r3snd6detail10BasicSoundFi(self->handle, 2);
    if (sInstance__Q25Audio7Manager->play(&self->handle, sound)) {
        switch (event) {
        case 0: self->category = 29; break;
        case 1: self->category = 30; break;
        case 2: self->category = 31; break;
        }
        self->speaker = player;
        self->duration = 0;
        return &self->handle;
    }
    return 0;
}

void fn_1_358C70(CharacterSoundMgr* self, int frames) {
    if (self->handle)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(self->handle, frames);
}

int fn_1_358C84(CharacterSoundMgr* self) {
    if (self->handle)
        return self->category;
    return -1;
}

int fn_1_358CA0(CharacterSoundMgr* self, int player, int event) {
    return self->history[player][event];
}

void fn_1_358CB8(CharacterSoundMgr* self, int player, int event, int value) {
    self->history[player][event] = value;
}

void fn_1_358CD0(CharacterSoundMgr* self) { self->envelope->stop(); }

void fn_1_358CE4(CharacterSoundMgr* self, u8 player, void* actor) {
    self->actors[player] = actor;
}

void* fn_1_358CF4(CharacterSoundMgr* self, u8 player) { return self->actors[player]; }

void* fn_1_358D04(CharacterSoundMgr* self) {
    if (self->handle)
        return self->actors[self->speaker];
    return 0;
}

int fn_1_358D2C(CharacterSoundMgr* self) {
    if (self->handle)
        return self->speaker;
    return -1;
}

MiiVoice* fn_1_358D48(CharacterSoundMgr* self) {
    MiiVoice* voice = &self->mii[self->miiCount];
    ++self->miiCount;
    return voice;
}

void setMii__Q25Sound18DriverSoundManagerFPCQ26System3MiiUl(CharacterSoundMgr* self, Mii* mii, int player) {

    fn_1_3592A8(self, &self->mii[player]);
    fn_1_358F90(self, mii, &self->mii[player], 1);
    int state = getState();
    if ((u32)(state - 3) <= 1)
        fn_1_359004(self, &self->mii[player]);
}

void fn_1_358E48(CharacterSoundMgr* self) {
    for (int i = 0; i < 4; i++) {
        self->mii[i].id = -1;
        self->mii[i].size = 0;
        self->mii[i].gender = 0;
        self->mii[i].pitch = 1.0f;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {
            fn_1_35718C(&self->original[i][j]);
            fn_1_35718C(&self->current[i][j]);
        }
    }
}

void fn_1_358F14(CharacterSoundMgr* self) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j) {
            fn_1_35718C(&self->current[i][j]);
            fn_1_3572F0(&self->current[i][j], &self->original[i][j]);
        }
    }
}

void reset__Q25Sound18DriverSoundManagerFv(CharacterSoundMgr* self) { fn_1_358E48(self); }

void fn_1_358F90(CharacterSoundMgr*, const Mii* mii, MiiVoice* voice, int) {
    switch (mii->color) {
    default:
    case 0: case 4: case 8: voice->id = 0; break;
    case 1: case 5: case 9: voice->id = 1; break;
    case 2: case 6: case 10: voice->id = 2; break;
    case 3: case 7: case 11: voice->id = 3; break;
    }
    voice->size = mii->size;
    voice->gender = mii->flags >> 31;
    voice->pitch = 1.0f;
}

void fn_1_359004(CharacterSoundMgr* self, MiiVoice* voice) {
    int size = voice->size;
    int gender = voice->gender;
    int id = voice->id;
    if (!fn_1_3571D0(&self->original[size][gender], id)) {
        fn_1_357118(&self->original[size][gender], id, false);
        fn_1_357118(&self->current[size][gender], id, false);
    } else {
        id = fn_1_356DE0(&self->original[size][gender]);
        fn_1_357118(&self->original[size][gender], id, false);
        fn_1_357118(&self->current[size][gender], id, false);
        voice->id = id;
    }
}

void fn_1_3590D4(CharacterSoundMgr* self, MiiVoice* voice) {
    int size = voice->size;
    int gender = voice->gender;
    VoicePicker* fallback;
    VoicePicker* picker;
    u32 id = voice->id;
    voice->pitch *= 1.122462f;
    picker = &self->current[size][gender];
    if (!fn_1_3571D0(picker, id)) {
        fn_1_357118(picker, id, false);
        return;
    }
    id = fn_1_356DE0(picker);
    if (id != -1) {
        voice->id = id;
        voice->size = size;
        fn_1_357118(picker, id, false);
        return;
    }
    int order = nextU32__Q24Util6RandomFUl(lbl_1_bss_7058, 1);
    int first = 1, second = 2;
    switch (size) {
    case 0:
        if (!order) { first = 2; second = 1; }
        break;
    case 1:
        if (!order) { first = 0; second = 2; }
        else { first = 2; second = 0; }
        break;
    case 2:
        if (!order) { first = 0; second = 1; }
        else { first = 1; second = 0; }
        break;
    }
    picker = &self->current[first][gender];
    id = fn_1_356DE0(picker);
    if (id != -1) {
        voice->id = id;
        voice->size = size;
        fn_1_357118(picker, id, false);
        return;
    }
    fallback = &self->current[second][gender];
    id = fn_1_356DE0(fallback);
    if (id != -1) {
        voice->id = id;
        voice->size = size;
        fn_1_357118(fallback, id, false);
        return;
    }
    voice->id = fn_1_356FF0(fallback);
    voice->size = size;
}

void fn_1_3592A8(CharacterSoundMgr* self, MiiVoice* voice) {
    int id = voice->id;
    int size = voice->size;
    int gender = voice->gender;
    if (id != -1) {
        if (fn_1_3571D0(&self->original[size][gender], id))
            fn_1_357238(&self->original[size][gender], id);
        if (fn_1_3571D0(&self->current[size][gender], id))
            fn_1_357238(&self->current[size][gender], id);
    }
}

void fn_1_359344(CharacterSoundMgr* self) {
    for (int i = 0; i < 12; ++i) {
        CharacterActor* actor = (CharacterActor*)self->actors[i];
        if (actor && actor->isMii) {
            MiiVoice voice;
            voice.id = actor->voice.id;
            voice.size = actor->voice.size;
            voice.gender = actor->voice.gender;
            voice.pitch = actor->voice.pitch;
            if (actor->local)
                break;
            fn_1_3590D4(self, &voice);
            CharacterActor_setMiiVoice(self->actors[i], &voice);
        }
    }
}

bool fn_1_3593F0(CharacterSoundMgr*, int character) {
    return character >= 0x18 && character <= 0x29;
}

void* lbl_1_data_292A8[] = {0, 0, (void*)fn_1_357788, 0};
}
