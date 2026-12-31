// CharacterActor layout adapted from Pulsar (MIT).
#include <rk_types.h>

struct Voice { int id, size, gender; float pitch; };
struct VoiceRange { u16 first, last; };
struct VoiceRule { u8 replace, priority; };
struct VoiceMapping { u32 original, replacement, group; int other[4]; };
struct Picker {
    void** vtable;
    u32 pad;
    u64 seed, initial;
    u8 state[0x18];
};
struct EnvelopeBase { u8 data[8]; };
struct Envelope : EnvelopeBase {
    virtual void reset();
    virtual void update();
    virtual void fade(int, float, int);
    virtual void set(int, float);
};
struct Sound {
    u8 pad[0x90]; u32 id;
};
struct Handle { Sound* sound; };
struct KartState { u8 pad[8]; u32 flags8; u32 flags; int pad10; u32 flags14; };
struct KartParams { u8 pad[8]; int character; };
struct KartPointers { KartParams* params; KartState* state; };
struct Driver { KartPointers* pointers; u8 pad04[0xfc]; void* mii; u8 pad104[0x1c8]; int airTime; };
struct VoiceMgr { u8 pad[0x3f48]; Handle handle; u8 pad3F4C[0x354]; int count; u8 pad42A4[0x484]; u32 seeds[12]; };
struct RacePlayer { u8 pad[0x38]; u32 flags; };
struct RaceMgr { u8 pad[12]; RacePlayer** players; };
struct Player { u8 pad[0x10]; int type; u8 pad14[0xc0]; int team; u8 padD8[0x18]; };
struct RaceConfig {
    u8 pad[0x20];
    Player players[12];
    u8 padB60[8]; int course; int padB6C;
    int mode, camera; u8 padB78[0x18]; u32 flags;
};
struct StartInfo {
    u32 flags, unk04, unk08;
    int player;
    u32 unk10, unk14, unk18, unk1C;
};
struct Actor {
    void** vtable;
    u8 pad04[0x50];
    void** actorVtable;
    u8 pad58[8];
    int actorFlags;
    u8 pad64[0x1c];
    Handle handles[4];
    int unk90;
    void** linkedVtable;
    Driver* linkedDriver;
    u16 character;
    u8 pad9E[2];
    u32 handleCount;
    u8 padA4[13];
    bool muted;
    u8 padB2[2];
    u8 animation[0x44];
    Handle handle;
    int requested, delay;
    Handle secondary;
    u32 secondaryId; int secondaryDelay;
    float volume;
    int secondaryType;
    bool resultVoice;
    u8 pad119[3];
    int miiIndex;
    Voice voice;
    bool pitchSet;
    u8 pad131[3];
    void (*remap)(int*, bool);
    Envelope* envelope;
    Handle* resultHandle;
    u32 results[3];
    int pad14C;
    Picker pickers[29];
    Driver* driver;
    int channel, previous, effect, elapsed, finishFrames, draftFrames, cooldown, unk6E0;
    float pitch;
    int team;
    u8 player, hud;
    u8 pad6EE[2];
    int fade, timer;
    bool drafting, finished, local, mii, ghost, replay, delayedEcho, active;
    bool respawn;
    u8 pad701[7];
};
typedef char CheckActorSize[sizeof(Actor)==0x708 ? 1 : -1];
struct AudioManager { u8 pad[0x5bc]; void* archive; };
struct AudioActor {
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
    virtual void v30(void*);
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
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual Handle* play(u32, float);
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0();
    virtual bool vF4(u32, Handle*, StartInfo*);
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108(int);
    virtual void v10C(int);
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual bool start(u32);
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void stop(int);
};

extern "C" {
extern void* lbl_1_data_29020[];
extern const VoiceRange* lbl_1_data_28E20[];
extern const VoiceRange* lbl_1_data_28EE0[];
extern VoiceMgr* sInstance__Q25Sound18DriverSoundManager;
extern void* lbl_1_bss_4C38;
extern RaceMgr* spInstance__Q26System11RaceManager;
extern RaceConfig* spInstance__Q26System10RaceConfig;
void AudioRaceAnimActor_construct(Actor*);
void AudioLinkedRaceActor_unlink(void*);
void AudioRandomCharacterPicker_construct();
void* AudioRandomCharacterPicker_destroy(void*, int);
void __construct_array(void*, void (*)(), void* (*)(void*, int), int, int);
void __destroy_arr(void*, void*, int, int);
void __dl__FPv(void*);
void* __nw__FUl(unsigned long);
void __dt__Q24Util6RandomFv(void*, int);
void __dt__Q44nw4r3snd6detail15AnimEventPlayerFv();
void __dt__Q44nw4r3snd6detail13AnimSoundImplFv(void*, int);
void AudioLinkedRaceActor_destroy(void*, int);
void fn_1_1E73CC();
void Audio3DActor_destroy_80210530(void*, int);
void DetachSound__Q34nw4r3snd11SoundHandleFv(Handle*);
void Stop__Q44nw4r3snd6detail10BasicSoundFi(Sound*, int);
void BasicSound_SetPitch(Sound*, float);
void BasicSound_SetPan(Sound*, float);
float fn_1_1E6838(void*, s8, int);
void AudioRSARPlayer_outputSoundToWiimotes(Handle*, int);
void fn_1_35718C(Picker*);
void fn_1_3573D4(Picker*, u32, u32, u8, Actor*);
int fn_1_35719C(Picker*, u32);
u32 fn_1_356DE0(Picker*);
Picker* fn_1_358B68(VoiceMgr*, int, int);
void CharacterActor_initVoicePickers(Actor*) __attribute__((never_inline));
bool CharacterActor_playCharacterSound(Actor*, int) __attribute__((never_inline));
bool CharacterActor_playResultVoice(Actor*, int) __attribute__((never_inline));
void CharacterActor_getMiiVoiceIndex(int*, Voice*) __attribute__((never_inline));
bool fn_1_1F0E14(Actor*, u32, StartInfo*);
bool AudioRaceAnimActor_startSound_80701140(Actor*, u32);
bool CharacterActor_usesSharedGroup(Actor*);
int CharacterActor_comparePriority(Actor*, int, int) __attribute__((never_inline));
void CharacterActor_clearEcho(Actor*);
void CharacterActor_applyMiiPitch(Actor*);
static inline void stopSound(Handle* handle, int frames) {
    if (handle->sound)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(handle->sound, frames);
}
int fn_1_1F2494(void*, u32, u32*, int);
bool AudioLinkedRaceActor_cannotPlaySounds(void*);
int detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(Actor*, Handle*, u32, StartInfo*);
extern AudioManager* sInstance__Q25Audio7Manager;
void AudioLinkedRaceActor_link(void*, void*, int);
bool isLocal__Q24Kart15KartObjectProxyFv(Driver*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(Driver*);
u8 getLocalPlayerCount__Q26System10RaceConfigFUc(RaceConfig*, u8);
void* SoundArchivePlayer_GetSoundPlayer(void*, int);
void fn_1_358CE4(VoiceMgr*, u8, Actor*);
Voice* fn_1_358D48(VoiceMgr*, u8);
void* fn_1_2C2D40(Driver*);
void fn_1_358F90(VoiceMgr*, void*, Voice*, bool);
void CharacterActor_setMiiVoice(Actor*, Voice*) __attribute__((never_inline));
int fn_1_203810(Driver*);

int fn_1_358CA0(VoiceMgr*, u8, int);
Envelope* __ct__Q23EGG16SimpleAudioTrackFQ33EGG16SimpleAudioTrack4TypePQ34nw4r3snd11SoundHandle(Envelope*, int, Handle*);
void CharacterActor_setPitch(Actor*, Handle*) __attribute__((never_inline));
void CharacterActor_scheduleEcho(Actor*, u32, int, int) __attribute__((never_inline));
void BasicSound_SetVolume(Sound*, float, int);
struct RaceSound { u8 pad[0x10]; int state; };
extern RaceSound* lbl_1_bss_5118;
struct SoundPlayer {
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
    virtual void v30(void*);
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
    virtual bool play(Handle*, u32);
};
void fn_1_356274(Actor*, int) __attribute__((never_inline));
int CharacterActor_checkVoice(Actor*, int) __attribute__((never_inline));
void CharacterActor_configureVoice(Actor*, u32, int, Handle*, bool, bool, int) __attribute__((never_inline));
void fn_1_357118(Picker*, u32, bool);
void fn_1_358CB8(VoiceMgr*, u8, int, u32);
void SeqSoundHandle_construct(void**, Handle*);
void SeqSoundHandle_DetachSound(void**);
void SeqSound_WriteVariable(void*, int, int);
float getVehicleSpeed__Q24Kart15KartObjectProxyFv(Driver*);
bool KartObjectProxy_isWheelieing(Driver*);
u32 KartObjectProxy_getClosestFloorKCLFlags(Driver*, int);
int KartObjectProxy_getClosestFloorKCLSettingss(Driver*, int);
u16 getWheelCount__Q24Kart15KartObjectProxyFv(Driver*);

static inline void queueVoice(Actor* self, int type, int delay) {
    if (self->requested == -1 || CharacterActor_comparePriority(self, self->requested, type)) {
        self->requested = type;
        self->delay = delay;
    }
}

static inline void applyPan(Actor* self, Handle* handle) {
    if (self->hud <= 4) {
        float pan = fn_1_1E6838(lbl_1_bss_4C38, self->hud, 255);
        if (handle->sound)
            BasicSound_SetPan(handle->sound, pan);
    }
}
struct Effects { u8 pad[0x50]; struct Entry { float echo; u8 pad[0x18]; } entries[4]; };
extern Effects* lbl_1_bss_4C78;
extern bool isBattle__11RaceGlobals;
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceMgr*, int);
int fn_1_27CBF0(u8);
void* AudioLinkedRaceActor_getKartPosition(void*);
void CharacterActor_link(Actor*, void*, u16) __attribute__((never_inline));
void CharacterActor_unlink(Actor*) __attribute__((never_inline));
void CharacterActor_update(Actor*) __attribute__((never_inline));
bool CharacterActor_startSound(Actor*, u32) __attribute__((never_inline));
bool CharacterActor_holdSound(Actor*, u32) __attribute__((never_inline));
void CharacterActor_stopSound(Actor*, int) __attribute__((never_inline));
Actor* CharacterActor_destroy(Actor*, int) __attribute__((never_inline));
static inline VoiceMgr* voiceManager() { return sInstance__Q25Sound18DriverSoundManager; }
namespace groups { extern const VoiceMapping lbl_1_rodata_209C8[]; }

typedef void (*Remap)(int*, bool);
void fn_1_352E80(int*, bool);
void fn_1_352EE8(int*, bool);
void fn_1_352F10(int*, bool);
void fn_1_352FA8(int*, bool);
void fn_1_352FD0(int*, bool);
void fn_1_352FF8(int*, bool);
void fn_1_3530E8(int*, bool);
void fn_1_3531CC(int*, bool);
void fn_1_353284(int*, bool);
void fn_1_3532AC(int*, bool);
void fn_1_3533A8(int*, bool);
void fn_1_353474(int*, bool);
void fn_1_353534(int*, bool);
extern const VoiceRange ranges20ED0[];
extern const VoiceRange ranges20F44[];
extern const VoiceRange ranges20FB8[];
extern const VoiceRange ranges2102C[];
extern const VoiceRange ranges210A0[];
extern const VoiceRange ranges21114[];
extern const VoiceRange ranges21188[];
extern const VoiceRange ranges211FC[];
extern const VoiceRange ranges21270[];
extern const VoiceRange ranges212E4[];
extern const VoiceRange ranges21358[];
extern const VoiceRange ranges213CC[];
extern const VoiceRange ranges21440[];
extern const VoiceRange ranges214B4[];
extern const VoiceRange ranges21528[];
extern const VoiceRange ranges2159C[];
extern const VoiceRange ranges21610[];
extern const VoiceRange ranges21684[];
extern const VoiceRange ranges216F8[];
extern const VoiceRange ranges2176C[];
extern const VoiceRange ranges217E0[];
extern const VoiceRange ranges21854[];
extern const VoiceRange ranges218C8[];
extern const VoiceRange ranges2193C[];
extern const VoiceRange ranges219B0[];
extern const VoiceRange ranges21A24[];
extern const VoiceRange ranges21A98[];
extern const VoiceRange ranges21B0C[];
extern const VoiceRange ranges21B80[];
extern const VoiceRange ranges21BF4[];
extern const VoiceRange ranges21C68[];
extern const VoiceRange ranges21CDC[];
extern const VoiceRange ranges21D50[];
extern const VoiceRange ranges21DC4[];
extern const VoiceRange ranges21E38[];
extern const VoiceRange ranges21EAC[];
extern const VoiceRange ranges21F20[];
extern const VoiceRange ranges21F94[];
extern const VoiceRange ranges22008[];
extern const VoiceRange ranges2207C[];
extern const VoiceRange ranges220F0[];
extern const VoiceRange ranges22164[];
extern const VoiceRange ranges221D8[];
extern const VoiceRange ranges2224C[];
extern const VoiceRange ranges222C0[];
extern const VoiceRange ranges22334[];
extern const VoiceRange ranges223A8[];

const VoiceRange* lbl_1_data_28E20[] = {
    ranges20ED0, ranges217E0, ranges21D50, ranges21E38,
    ranges218C8, ranges21B80, ranges21610, ranges20FB8,
    ranges21A98, ranges21F20, ranges210A0, ranges21C68,
    ranges216F8, ranges219B0, ranges21BF4, ranges21270,
    ranges21188, ranges21358, ranges21528, ranges22008,
    ranges21440, ranges22164, ranges2207C, ranges2224C,
    ranges22334, ranges22334, ranges22334, ranges22334,
    ranges22334, ranges22334, ranges22334, ranges22334,
    ranges22334, ranges22334, ranges22334, ranges22334,
    ranges22334, ranges22334, ranges22334, ranges22334,
    ranges22334, ranges22334, ranges22334, ranges22334,
    ranges22334, ranges21188, ranges21188, ranges21188,
};

const VoiceRange* lbl_1_data_28EE0[] = {
    ranges20F44, ranges21854, ranges21DC4, ranges21EAC,
    ranges2193C, ranges21B80, ranges21684, ranges2102C,
    ranges21B0C, ranges21F94, ranges21114, ranges21CDC,
    ranges2176C, ranges21A24, ranges21BF4, ranges212E4,
    ranges211FC, ranges213CC, ranges2159C, ranges22008,
    ranges214B4, ranges221D8, ranges220F0, ranges222C0,
    ranges223A8, ranges223A8, ranges223A8, ranges223A8,
    ranges223A8, ranges223A8, ranges223A8, ranges223A8,
    ranges223A8, ranges223A8, ranges223A8, ranges223A8,
    ranges223A8, ranges223A8, ranges223A8, ranges223A8,
    ranges223A8, ranges223A8, ranges223A8, ranges223A8,
    ranges223A8, ranges211FC, ranges211FC, ranges211FC,
};

Actor* DriverSnd_ct(Actor* self) {
    float silence = 0.0f;
    AudioRaceAnimActor_construct(self);
    self->vtable = lbl_1_data_29020;
    self->actorVtable = lbl_1_data_29020 + 7;
    self->linkedVtable = lbl_1_data_29020 + 31;
    self->secondary.sound = 0;
    self->envelope = 0;
    __construct_array(self->pickers, AudioRandomCharacterPicker_construct, AudioRandomCharacterPicker_destroy, sizeof(Picker), 29);
    self->handleCount = 4;
    return self;
}

void* fn_1_3535F4(void* self, int deleting) {
    if (self && deleting > 0)
        __dl__FPv(self);
    return self;
}

void* AudioRandomCharacterPicker_destroy(void* self, int deleting) {
    if (self) {
        if (self)
            __dt__Q24Util6RandomFv(self, 0);
        if (deleting > 0)
            __dl__FPv(self);
    }
    return self;
}

void* AudioRandomSoundPicker_destroy(void* self, int deleting) {
    if (self) {
        __dt__Q24Util6RandomFv(self, 0);
        if (deleting > 0)
            __dl__FPv(self);
    }
    return self;
}

static const u32 groupIds[] __attribute__((aligned(8))) = {
    70, 224, 303, 323, 237, 281, 188, 86,
    265, 336, 106, 283, 206, 250, 282, 134,
    119, 147, 175, 349, 160, 363, 350, 376,
    4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295,
    4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 4294967295,
    4294967295, 4294967295, 4294967295, 4294967295, 4294967295, 119, 119, 119,
};

static const Remap remapByCharacter[] = {
    fn_1_353474, fn_1_352FD0, fn_1_353474, fn_1_353474,
    fn_1_353474, fn_1_352FF8, fn_1_352FA8, fn_1_353474,
    fn_1_353474, fn_1_353474, fn_1_352E80, fn_1_353474,
    fn_1_353474, fn_1_353474, fn_1_3530E8, fn_1_353474,
    fn_1_352EE8, fn_1_352F10, fn_1_353474, fn_1_3531CC,
    fn_1_353474, fn_1_3532AC, fn_1_353284, fn_1_3533A8,
    fn_1_353534, fn_1_353534, fn_1_353534, fn_1_353534,
    fn_1_353534, fn_1_353534, fn_1_353534, fn_1_353534,
    fn_1_353534, fn_1_353534, fn_1_353534, fn_1_353534,
    fn_1_353534, fn_1_353534, fn_1_353534, fn_1_353534,
    fn_1_353534, fn_1_353534, fn_1_353534, fn_1_353534,
    fn_1_353534, fn_1_352EE8, fn_1_352EE8, fn_1_352EE8,
};

static const float volumeByCharacter[] = {
    0.82f, 0.7954f, 0.9f, 0.85f, 0.779f, 1.0f,
    0.7134f, 0.779f, 0.738f, 0.8f, 1.0f, 1.0f,
    0.82f, 0.82f, 0.92f, 0.738f, 0.82f, 0.95f,
    0.779f, 0.656f, 0.82f, 1.0f, 0.82f, 0.84f,
    0.82f, 0.82f, 0.82f, 0.82f, 0.82f, 0.82f,
    0.82f, 0.82f, 0.82f, 0.82f, 0.82f, 0.82f,
    0.82f, 0.82f, 0.82f, 0.82f, 0.82f, 0.82f,
    0.82f, 0.82f, 0.82f, 0.82f, 0.82f, 0.82f,
};

static const float resultVolumeByCharacter[] = {
    0.9f, 0.71999997f, 0.97f, 0.93f, 0.85499996f, 1.0f,
    0.783f, 0.85499996f, 0.9f, 0.9f, 1.0f, 1.0f,
    0.9f, 0.9f, 1.0f, 0.80999994f, 0.9f, 0.93f,
    0.85499996f, 0.71999997f, 0.9f, 1.0f, 0.9f, 0.92f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
};

static const float volumeByMii[] = {
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
    0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f,
};

static const float resultVolumeByMii[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

static const VoiceRule rules[] = {
    {1, 80}, {1, 80}, {1, 90}, {0, 100},
    {0, 40}, {0, 90}, {0, 89}, {1, 80},
    {1, 60}, {1, 85}, {1, 85}, {1, 90},
    {1, 90}, {0, 10}, {0, 86}, {0, 90},
    {0, 30}, {0, 20}, {0, 110}, {0, 120},
    {0, 120}, {1, 120}, {0, 125}, {0, 125},
    {0, 125}, {0, 125}, {1, 127}, {1, 127},
    {0, 40}, {0, 100}, {0, 100}, {0, 100},
};

namespace mapping { extern const u32 lbl_1_rodata_209C4; }
extern const VoiceMapping lbl_1_rodata_209C8[];

void CharacterActor_link(Actor* self, void* model, u16) {
    AudioLinkedRaceActor_link(&self->linkedVtable, model, 0);
    self->driver = self->linkedDriver;
    self->local = isLocal__Q24Kart15KartObjectProxyFv(self->driver);
    self->mii = self->driver->mii != 0;
    self->ghost = (self->driver->pointers->state->flags14 >> 6) & 1;
    if (spInstance__Q26System10RaceConfig->camera == 1)
        self->replay = true;
    else
        self->replay = false;
    if (self->ghost)
        return;
    self->character = self->driver->pointers->params->character;
    self->player = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->driver);
    self->hud = getLocalPlayerCount__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, self->player);
    if ((s8)self->hud < 0 && self->local)
        self->local = false;
    self->active = true;
    if (!self->local && spInstance__Q26System10RaceConfig) {
        SoundArchivePlayer_GetSoundPlayer(sInstance__Q25Audio7Manager->archive, 9);
        if (spInstance__Q26System10RaceConfig->mode == 3 && ((u8*)spInstance__Q26System10RaceConfig)[0x25] >= 2) {
            self->active = false;
            return;
        }
    }
    fn_1_358CE4(sInstance__Q25Sound18DriverSoundManager, self->player, self);
    self->miiIndex = -1;
    self->voice.id = -1;
    self->voice.size = 0;
    self->voice.gender = 0;
    self->voice.pitch = 1.0f;
    self->pitch = 1.0f;
    self->pitchSet = false;
    if (!self->player)
        sInstance__Q25Sound18DriverSoundManager->count = 0;
    if (self->mii) {
        bool local = self->local;
        if (local) {
            Voice* voice = fn_1_358D48(sInstance__Q25Sound18DriverSoundManager, self->player);
            if (voice->id == -1) {
                VoiceMgr* manager = voiceManager();
                fn_1_358F90(manager, fn_1_2C2D40(self->driver), &self->voice, self->local);
                voice = &self->voice;
            }
            CharacterActor_setMiiVoice(self, voice);
        } else {
            VoiceMgr* manager = sInstance__Q25Sound18DriverSoundManager;
            fn_1_358F90(manager, fn_1_2C2D40(self->driver), &self->voice, local);
        }
    }
    CharacterActor_initVoicePickers(self);
    self->previous = -1;
    self->effect = 0;
    self->fade = 0;
    self->timer = 0;
    self->elapsed = -1;
    self->finishFrames = 0;
    self->draftFrames = 0;
    self->drafting = false;
    self->delayedEcho = false;
    self->finished = false;
    self->respawn = 0;
    if (!self->local)
        self->finished = true;
    if (spInstance__Q26System10RaceConfig->flags & 2)
        self->team = spInstance__Q26System10RaceConfig->players[self->player].team;
    else
        self->team = 2;
    self->cooldown = 0;
    if (self->local)
        self->channel = fn_1_203810(self->driver);
    else
        self->channel = 0;
    self->requested = -1;
    self->delay = 0;
    if (self->mii)
        self->remap = fn_1_353534;
    else {
        self->remap = remapByCharacter[self->character];
    }
    if (self->local) {
        for (int event = 0; event < 3; event++) {
            Picker* picker = fn_1_358B68(sInstance__Q25Sound18DriverSoundManager, self->character, event);
            if (self->replay)
                self->results[event] = fn_1_358CA0(sInstance__Q25Sound18DriverSoundManager, self->player, event);
            else
                self->results[event] = fn_1_356DE0(picker);
        }
    }
    Envelope* envelope = (Envelope*)__nw__FUl(0x28);
    if (envelope)
        envelope = __ct__Q23EGG16SimpleAudioTrackFQ33EGG16SimpleAudioTrack4TypePQ34nw4r3snd11SoundHandle(envelope, 0, &self->handle);
    self->envelope = envelope;
    self->secondaryId = -1;
    self->secondaryDelay = 0;
    self->volume = 0.0f;
    self->resultVoice = false;
    self->secondaryType = 0;
    ((AudioActor*)self)->v108(1);
    ((AudioActor*)self)->v10C(1);
    if (self->local)
        self->actorFlags |= 0x200;
}

void CharacterActor_initVoicePickers(Actor* self) {
    if (!self->active)
        return;
    if (self->character >= 48)
        return;
    for (int i = 0; i < 29; i++) {
        const VoiceRange* range = self->local ? &lbl_1_data_28E20[self->character][i] :
                                                &lbl_1_data_28EE0[self->character][i];
        u32 first = range->first;
        u32 last = range->last;
        if (self->mii) {
            first += self->miiIndex * 118;
            last += self->miiIndex * 118;
        }
        fn_1_35718C(&self->pickers[i]);
        fn_1_3573D4(&self->pickers[i], first, last, 100, self);
        u32 base = sInstance__Q25Sound18DriverSoundManager->seeds[self->player];
        u64 seed = (u32)(base + i);
        if (seed > 0xffffffffULL)
            ++seed;
        self->pickers[i].seed = (u32)seed;
        self->pickers[i].initial = (u32)seed;
    }
}

void CharacterActor_unlink(Actor* self) { AudioLinkedRaceActor_unlink(&self->linkedVtable); }

static inline void clearEcho(Actor* self) {
    self->secondaryId = -1;
    self->secondaryDelay = 0;
    self->volume = 0.0f;
    self->resultVoice = false;
    self->secondaryType = 0;
}

void CharacterActor_update(Actor* self) {
    if (self->ghost)
        return;
    if (!self->active)
        return;
    ((AudioActor*)self)->v30(AudioLinkedRaceActor_getKartPosition(&self->linkedVtable));
    if (self->cooldown > 0)
        --self->cooldown;
    if (self->resultHandle && !sInstance__Q25Sound18DriverSoundManager->handle.sound)
        self->resultHandle = 0;
    int frames = 5;
    float pitch = self->pitch;
    bool changed = false;
    KartState* state = self->driver->pointers->state;
    if (state->flags & 0x80) {
        --self->timer;
        if (self->effect != 1) {
            pitch = 1.5f * pitch;
            self->effect = 1;
            self->fade = 0;
            self->timer = 4;
            frames = 4;
            changed = true;
        } else if (self->timer <= 0) {
            if (!self->fade) {
                pitch = 1.5f * pitch - 0.1f;
                self->fade = 1;
            } else {
                pitch = 0.1f + 1.5f * pitch;
                self->fade = 0;
            }
            self->timer = 4;
            frames = 0;
            changed = true;
        }
    } else if (state->flags & 0x10000) {
        --self->timer;
        if (self->effect != 4) {
            pitch = 1.2f * pitch;
            self->effect = 4;
            self->fade = 0;
            self->timer = 5;
            frames = 5;
            changed = true;
        } else if (self->timer <= 0) {
            if (!self->fade) {
                pitch = 1.2f * pitch - 0.2f;
                self->fade = 1;
            } else {
                pitch = 0.2f + 1.2f * pitch;
                self->fade = 0;
            }
            self->timer = 5;
            frames = 0;
            changed = true;
        }
    } else if (state->flags8 & 0x80000000) {
        if (self->effect != 3) {
            self->effect = 3;
            changed = true;
        }
    } else if (state->flags & 0x8000) {
        if (self->effect != 2) {
            self->effect = 2;
            changed = true;
            pitch = 0.87f * pitch;
        }
    } else if (self->effect) {
        self->effect = 0;
        changed = true;
        s8 hud = getLocalPlayerCount__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, self->player);
        float echo = lbl_1_bss_4C78->entries[hud].echo;
        if (echo == 0.0f) {
            stopSound(&self->secondary, 10);
            clearEcho(self);
        }
    }
    if (changed) {
        self->envelope->set(frames, pitch);
        if ((u32)self->effect <= 1 || self->effect == 4) {
            stopSound(&self->secondary, 10);
            clearEcho(self);
        }
    }
    if (self->draftFrames > 0) {
        if (!self->drafting)
            --self->draftFrames;
        if (self->draftFrames < 30 && self->previous == 28 && self->handle.sound)
            ((AudioActor*)self)->stop(20);
    }
    self->drafting = false;
    if (self->handle.sound)
        ++self->elapsed;
    else
        self->elapsed = -1;
    bool finished;
    if (isBattle__11RaceGlobals) {
        finished = isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(spInstance__Q26System11RaceManager, 4)
                && (self->driver->pointers->state->flags14 & 0x4000);
    } else {
        finished = (spInstance__Q26System11RaceManager->players[self->player]->flags & 2) != 0;
    }
    if (self->local && finished && !self->finished &&
        !(self->driver->pointers->state->flags & 0x08000000) && ++self->finishFrames > 120 &&
        !(self->driver->pointers->state->flags8 & 1)) {
        int type = -1;
        bool play = true;
        switch (fn_1_27CBF0(self->player)) {
        case 0: type = 29; break;
        case 1: type = 30; break;
        case 2: type = 31; break;
        case 3:
            self->finished = true;
            play = false;
            break;
        default: play = false;
        }
        if (play)
            CharacterActor_playResultVoice(self, type);
    }
    if (self->requested != -1 && --self->delay <= 0) {
        CharacterActor_playCharacterSound(self, self->requested);
        self->requested = -1;
        self->delay = 0;
    }
    if (self->secondaryId != -1) {
        if (self->secondaryDelay >= 0) {
            if (--self->secondaryDelay < 0) {
                StartInfo info;
                info.unk18 = 0;
                info.unk1C = 0;
                info.flags = 2;
                info.player = 10;
                bool started;
                if (self->secondaryType == 1) {
                    started = detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
                        (Actor*)((u8*)sInstance__Q25Audio7Manager->archive + 12), &self->secondary, self->secondaryId, &info) == 0;
                    if (started)
                        applyPan(self, &self->secondary);
                } else {
                    started = ((AudioActor*)self)->vF4(self->secondaryId, &self->secondary, &info);
                }
                if (started)
                    CharacterActor_configureVoice(self, self->secondaryId, self->previous, &self->secondary, true, self->resultVoice, self->secondaryType);
                clearEcho(self);
            }
        } else {
            stopSound(&self->secondary, 0);
            clearEcho(self);
        }
    }
}

void CharacterActor_updateEnvelope(Actor* self) {
    if (self->active && self->envelope)
        self->envelope->update();
}

bool CharacterActor_playCharacterSoundConditional(Actor* self, int type) {
    if (!self->active)
        return false;
    int delay = 60;
    switch (type) {
    case 26:
        if (lbl_1_bss_5118->state == 27)
            delay = 20;
        if (self->respawn || self->previous == 23)
            type = 27;
        ((AudioActor*)self)->stop(5);
        queueVoice(self, type, delay);
        return true;
    case 27:
        if (lbl_1_bss_5118->state == 27) {
            self->previous = 27;
            return false;
        }
        if (!self->respawn && self->previous != 23)
            type = 26;
        ((AudioActor*)self)->stop(5);
        queueVoice(self, type, delay);
        return true;
    case 22: case 24: case 25:
        if ((u32)(self->previous - 22) <= 2 || self->previous == 25)
            return false;
        break;
    case 23:
        if ((u32)(self->previous - 22) <= 2 || self->previous == 25)
            return false;
        queueVoice(self, type, 10);
        return true;
    case 11:
        fn_1_356274(self, 1);
        break;
    case 12:
        if (lbl_1_bss_5118->state == 29)
            return false;
        break;
    }
    return CharacterActor_playCharacterSound(self, type);
}

static inline void playExtra(Actor* self, u32 sound) {
    Handle* extra = ((AudioActor*)self)->play(sound, 0.0f);
    if (extra && !self->local && extra->sound)
        BasicSound_SetVolume(extra->sound, 1.0f, 0);
}

bool CharacterActor_playCharacterSound(Actor* self, int type) {
    if (!self->active)
        return false;
    self->respawn = 0;
    if (self->ghost)
        return false;
    if (self->driver->pointers->state->flags & 0x80000)
        return false;
    int source = type;
    int decision = CharacterActor_checkVoice(self, type);
    if (!decision)
        return false;
    switch (type) {
    case 24:
        source = 20;
        self->delayedEcho = true;
        break;
    case 25:
        if (self->local) {
            switch (self->character) {
            default: source = 7; break;
            case 1: source = 18; break;
            case 4: source = 19; break;
            }
        } else {
            return false;
        }
        break;
    case 27:
        if (self->previous == 24)
            source = type = 26;
        break;
    }
    self->remap(&source, self->local);
    if (source == -1) {
        self->delayedEcho = false;
        return false;
    }
    if (decision == 3)
        ((AudioActor*)self)->stop(2);
    Picker* picker = &self->pickers[source];
    u32 sound = fn_1_356DE0(picker);
    bool direct = false;
    if (sound == 0x392)
        return false;
    bool started;
    if (decision == 2 || (self->local && self->previous != 24 && (u32)(type - 22) <= 2)) {
        if (!self->replay) {
            started = ((SoundPlayer*)sInstance__Q25Audio7Manager)->play(&self->handle, sound);
            applyPan(self, &self->handle);
            direct = true;
        } else {
            started = ((AudioActor*)self)->start(sound);
        }
    } else {
        started = ((AudioActor*)self)->start(sound);
    }
    if (started) {
        CharacterActor_configureVoice(self, sound, type, &self->handle, false, false, direct);
        if (picker)
            fn_1_357118(picker, sound, true);
        switch (self->character) {
        case 23:
            switch (type) {
            case 11: playExtra(self, 0xf68); break;
            case 19: playExtra(self, 0xf69); break;
            }
            break;
        case 21:
            if (self->local) {
                void* track;
                SeqSoundHandle_construct(&track, &self->handle);
                if (track)
                    SeqSound_WriteVariable(track, 7, 1);
                SeqSoundHandle_DetachSound(&track);
            }
            break;
        }
    }
    self->delayedEcho = false;
    return started;
}

bool CharacterActor_playResultVoice(Actor* self, int type) {
    if (!self->active)
        return false;
    self->respawn = 0;
    if (!(spInstance__Q26System11RaceManager->players[self->player]->flags & 2))
        return false;
    if (self->ghost)
        return false;
    if (self->driver->pointers->state->flags & 0x80000)
        return false;
    if (self->driver->pointers->state->flags & 0x8000000)
        return false;
    if (!self->local)
        return false;
    if (self->finished)
        return false;
    int event = -1;
    switch (type) {
    case 29: event = 0; break;
    case 30: event = 1; break;
    case 31: event = 2; break;
    }
    Picker* picker;
    u32 sound;
    if (self->character == 14 || self->character == 5) {
        int source = type;
        self->remap(&source, true);
        picker = &self->pickers[source];
        sound = fn_1_356DE0(picker);
    } else {
        picker = fn_1_358B68(sInstance__Q25Sound18DriverSoundManager, self->character, event);
        sound = self->results[type - 29];
    }
    u32 original = sound;
    int mode = spInstance__Q26System10RaceConfig->mode;
    if (mode < 0 || (int)(u32)mode > 1) {
        u32 count = mapping::lbl_1_rodata_209C4;
    for (u32 i = 0; i < count; ++i) {
            if (sound == lbl_1_rodata_209C8[i].original) {
                sound = lbl_1_rodata_209C8[i].replacement;
                break;
            }
        }
    }
    if (self->mii)
        sound += self->miiIndex * 118;
    if (self->handle.sound)
        ((AudioActor*)self)->stop(2);
    if (((SoundPlayer*)sInstance__Q25Audio7Manager)->play(&self->handle, sound))
        self->resultHandle = &self->handle;
    else
        self->resultHandle = 0;
    if (self->resultHandle) {
        CharacterActor_configureVoice(self, sound, type, self->resultHandle, false, true, 1);
        if (picker)
            fn_1_357118(picker, original, true);
        fn_1_358CB8(sInstance__Q25Sound18DriverSoundManager, self->player, event, original);
        if (self->character == 23) {
            u32 extra = 0xf6b;
            switch (type) {
            case 29: extra = 0xf6a; break;
            case 31: extra = 0xf6c; break;
            }
            ((AudioActor*)self)->play(extra, 0.0f);
        }
        applyPan(self, self->resultHandle);
        self->finished = true;
        return true;
    }
    return false;
}

bool CharacterActor_playTrickVoice(Actor* self, int trick) {
    if (!self->active)
        return false;
    u32 type = -1;
    switch (trick) {
    case 0: type = 8; break;
    case 1: case 4: type = 9; break;
    case 2: case 3:
        type = 10;
        fn_1_356274(self, 0);
        break;
    }
    float speed = getVehicleSpeed__Q24Kart15KartObjectProxyFv(self->driver);
    if (speed < 45.0f)
        return false;
    if (speed < 80.0f && trick != 4 && type != 8)
        --type;
    return CharacterActor_playCharacterSound(self, type);
}

bool CharacterActor_playLandingVoice(Actor* self) {
    if (!self->active)
        return false;
    if (!self->local)
        return false;
    bool suppress = false;
    for (int i = 0; i < getWheelCount__Q24Kart15KartObjectProxyFv(self->driver); i++) {
        u32 flags = KartObjectProxy_getClosestFloorKCLFlags(self->driver, i);
        int surface = 0;
        for (int j = 0; j < 32; j++)
            if (flags & (1 << j))
                surface = j;
        if (surface == 8 && KartObjectProxy_getClosestFloorKCLSettingss(self->driver, i) == 4) {
            suppress = true;
            break;
        }
    }
    if (suppress)
        return false;
    float air = self->linkedDriver->airTime;
    if (air < 60.0f)
        return false;
    int type = 13;
    switch (self->previous) {
    case 22: case 23: case 24: case 26: case 27: return false;
    case 9: case 10: case 12:
        if (air >= 120.0f)
            type = 14;
        break;
    default:
        if (air < 120.0f)
            return false;
        if (air >= 180.0f)
            type = 14;
    }
    if (type == 13 && self->handle.sound)
        return false;
    return CharacterActor_playCharacterSound(self, type);
}

bool CharacterActor_requestWheelieVoice(Actor* self) {
    if (!self->active)
        return false;
    if (KartObjectProxy_isWheelieing(self->linkedDriver)) {
        queueVoice(self, 15, 10);
        return true;
    }
    queueVoice(self, 16, 20);
    return true;
}

bool CharacterActor_playCollisionVoice(Actor* self, int damage) {
    if (!self->active)
        return 0;
    int source = 17;
    switch (damage) {
    case 0: case 1: source = 21; break;
    case 2: case 3: case 5: case 11: case 12: case 13: source = 18; break;
    case 4: case 6: case 7: case 8: case 10: source = 19; break;
    case 9: source = 20; break;
    }
    return CharacterActor_playCharacterSound(self, source);
}

bool fn_1_3550F4(Actor* self, int event) {
    if (!self->active)
        return 0;
    enum Source { None = -1 };
    Source source = None;
    if (self->local) {
        switch (event) {
        case 8: return CharacterActor_playResultVoice(self, 29);
        case 9: return CharacterActor_playResultVoice(self, 30);
        case 10: return CharacterActor_playResultVoice(self, 31);
        }
    }
    if (source != -1)
        return CharacterActor_playCharacterSound(self, source);
    return 0;
}

bool fn_1_355164(Actor* self) {
    if (self->active)
        return CharacterActor_playCharacterSound(self, 3);
    return 0;
}

bool fn_1_355180(Actor* self, float speed) {
    if (!self->active)
        return 0;
    int source = 5;
    if (speed < 0.0f)
        speed *= -1.0f;
    if (speed > 24.0f)
        source = 18;
    return CharacterActor_playCharacterSound(self, source);
}

bool fn_1_3551CC(Actor* self) {
    if (!self->active)
        return 0;
    if (self->cooldown > 0)
        return 0;
    return CharacterActor_playCharacterSound(self, 4);
}

void CharacterActor_updateDraft(Actor* self) {
    if (self->active) {
        if (self->draftFrames < 60) {
            if (self->draftFrames == 30)
                CharacterActor_playCharacterSound(self, 28);
            ++self->draftFrames;
        }
        self->drafting = true;
    }
}

bool CharacterActor_startSound(Actor* self, u32 sound) {
    if (self->muted)
        return false;
    if (self->driver->pointers->state->flags & 0x08000000)
        return false;
    if (sound == 0x392)
        return false;
    if (self->ghost)
        return false;
    if (!self->local) {
        StartInfo info;
        info.unk18 = 0;
        info.unk1C = 0;
        info.flags = 2;
        info.player = 9;
        return fn_1_1F0E14(self, sound, &info);
    }
    return AudioRaceAnimActor_startSound_80701140(self, sound);
}

bool CharacterActor_holdSound(Actor*, u32) { return false; }

void CharacterActor_configureVoice(Actor* self, u32 id, int type, Handle* handle, bool secondary, bool far, int event) {
    CharacterActor_setPitch(self, handle);
    if (type != 28)
        self->draftFrames = 0;
    self->elapsed = 0;
    self->requested = -1;
    self->delay = 0;
    if (type == 4)
        self->cooldown = 120;
    float volume = 1.0f;
    if (!secondary) {
        self->previous = type;
        CharacterActor_scheduleEcho(self, id, type, event);
    } else if (self->volume <= 0.0f) {
        switch (self->effect) {
        case 2: volume = 0.5f; break;
        case 3: volume = 0.6f; break;
        }
    } else {
        volume = self->volume;
    }
    if (far) {
        if (self->mii)
            volume *= resultVolumeByMii[self->miiIndex];
        else
            volume *= resultVolumeByCharacter[self->character];
    } else {
        if (self->mii)
            volume *= volumeByMii[self->miiIndex];
        else
            volume *= volumeByCharacter[self->character];
    }
    switch (self->previous) {
    case 16: volume *= 0.75f; break;
    case 28: volume *= 0.85f; break;
    }
    if (volume > 1.0f)
        volume = 1.0f;
    if (handle->sound)
        BasicSound_SetVolume(handle->sound, volume, 0);
    if (type == 24 && self->handle.sound)
        BasicSound_SetVolume(self->handle.sound, 0.0f, 80);
}

static inline u8 getPriority(int type) { return rules[type].priority; }
void CharacterActor_setPan(Actor* self, Handle* handle) {
    if (self->hud <= 4) {
        float pan = fn_1_1E6838(lbl_1_bss_4C38, self->hud, 255);
        if (handle->sound)
            BasicSound_SetPan(handle->sound, pan);
    }
}

bool CharacterActor_usesSharedGroup(Actor* self) {
    switch (self->character) {
    case 19: case 14: case 5: return true;
    default: return false;
    }
}

bool CharacterActor_isResultVoice(Actor*, int type) { return (u32)(type - 29) <= 2; }
bool CharacterActor_isDamageVoice(Actor*, int type) { return (u32)(type - 22) <= 2; }

static inline void resetSecondary(Actor* self) {
    self->secondaryId = -1;
    self->secondaryDelay = 0;
    self->volume = 0.0f;
    self->resultVoice = false;
    self->secondaryType = 0;
}

void CharacterActor_stopSound(Actor* self, int frames) {
    self->elapsed = -1;
    self->requested = -1;
    self->delay = 0;
    stopSound(&self->handle, frames);
    stopSound(&self->secondary, frames);
    resetSecondary(self);
}

void CharacterActor_stopBoth(Actor* self, int frames) {
    ((AudioActor*)self)->stop(2);
    stopSound(&self->secondary, frames);
    resetSecondary(self);
}

void CharacterActor_setPitch(Actor* self, Handle* handle) {
    float pitch = self->pitch;
    switch (self->effect) {
    case 1: pitch *= 1.5f; break;
    case 2: pitch *= 0.87f; break;
    case 4: pitch *= 1.2f; break;
    }
    if (pitch < 0.5f)
        pitch = 0.5f;
    else if (pitch > 2.0f)
        pitch = 2.0f;
    if (handle->sound)
        BasicSound_SetPitch(handle->sound, pitch);
    switch (self->effect) {
    case 1:
        self->envelope->set(0, 0.1f + 1.5f * self->pitch);
        self->fade = 0; self->timer = 0;
        break;
    case 4:
        self->envelope->set(0, 0.2f + 1.2f * self->pitch);
        self->fade = 0; self->timer = 0;
        break;
    }
}

int CharacterActor_checkVoice(Actor* self, int type) {
    if (type >= 28 && !self->local)
        return 0;
    int decision = 1;
    if (spInstance__Q26System11RaceManager->players[self->player]->flags & 2) {
        if (!self->local)
            return 0;
        if (self->handle.sound && (u32)(self->previous - 29) <= 2) {
            if ((u32)(type - 18) <= 6) {
                CharacterActor_stopBoth(self, 2);
                return 2;
            }
        } else if ((u32)(type - 18) > 3) {
            if ((u32)(type - 26) <= 1 && self->handle.sound && (u32)(self->previous - 22) <= 2) {
                ((AudioActor*)self)->stop(2);
                return 2;
            }
        } else {
            if (self->finished)
                return 0;
            decision = 2;
        }
        if (!self->finished && (u32)(type - 22) <= 2)
            self->finished = true;
        else if ((u32)(type - 18) > 3)
            return 0;
    }
    if (self->handle.sound) {
        int old = decision;
        decision = CharacterActor_comparePriority(self, self->previous, type);
        if (decision == 1)
            decision = old;
    } else if (type != self->requested && self->requested != -1) {
        int old = decision;
        decision = CharacterActor_comparePriority(self, self->requested, type);
        if (decision == 1)
            decision = old;
    }
    return decision;
}

int CharacterActor_comparePriority(Actor* self, int previous, int type) {
    u8 priority;
    u8 oldPriority = getPriority(previous);
    priority = rules[type].priority;
    if (oldPriority && priority) {
        if ((u32)(previous - 8) <= 3) {
            if (type == 6) {
                if (previous == 11 && self->elapsed < 90)
                    return 0;
                return 3;
            }
        } else if (previous == 6) {
            if ((u32)(type - 9) <= 1) {
                if (self->elapsed < 60)
                    return 0;
            } else if (type == 8 && self->elapsed > 90)
                return 3;
        } else if ((u32)(previous - 26) <= 1 && type == 6)
            return 3;
        if (oldPriority < priority)
            return 3;
        if (oldPriority > priority)
            return 0;
        switch (rules[type].replace) {
        case 0: return 0;
        case 1: return 3;
        }
    }
    return 1;
}

void CharacterActor_setRemoteChannel(Actor* self, Handle* handle) {
    if (self->local && self->channel) {
        if (!handle)
            handle = &self->handle;
        AudioRSARPlayer_outputSoundToWiimotes(handle, self->channel);
    }
}

u8 CharacterActor_getPriority(Actor*, int type) { return rules[type].priority; }
u8 CharacterActor_getReplacementRule(Actor*, int type) { return rules[type].replace; }

void CharacterActor_requestVoice(Actor* self, int type, int delay) {
    if (self->requested == -1 || CharacterActor_comparePriority(self, self->requested, type)) {
        self->requested = type;
        self->delay = delay;
    }
}

void CharacterActor_clearRequest(Actor* self) {
    self->requested = -1;
    self->delay = 0;
}

void CharacterActor_scheduleEcho(Actor* self, u32 sound, int type, int event) {
    if (self->secondary.sound)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(self->secondary.sound, 0);
    self->secondaryId = -1;
    self->secondaryDelay = 0;
    self->volume = 0.0f;
    self->resultVoice = false;
    self->secondaryType = 0;
    if (self->local && self->delayedEcho) {
        self->secondaryId = sound;
        self->secondaryDelay = 6;
        self->volume = 0.6f;
    } else if (self->effect == 2) {
        self->secondaryId = sound;
        self->secondaryDelay = 7;
        self->volume = 0.5f;
    } else if (self->effect == 3) {
        self->secondaryId = sound;
        self->secondaryDelay = 7;
        self->volume = 0.6f;
    } else if (type == 2) {
        self->secondaryId = sound;
        self->secondaryDelay = 7;
        self->volume = 0.0f;
    }
    if ((u32)(type - 29) <= 2)
        self->resultVoice = true;
    else
        self->resultVoice = false;
    self->secondaryType = event;
}

void CharacterActor_stopEcho(Actor* self, int frames) {
    if (self->secondary.sound)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(self->secondary.sound, frames);
    CharacterActor_clearEcho(self);
}

void CharacterActor_clearEcho(Actor* self) {
    self->secondaryId = -1;
    self->secondaryDelay = 0;
    self->volume = 0.0f;
    self->resultVoice = false;
    self->secondaryType = 0;
}

void CharacterActor_setMiiVoice(Actor* self, Voice* voice) {
    if (self->mii && voice) {
        self->voice.id = voice->id;
        self->voice.size = voice->size;
        self->voice.gender = voice->gender;
        self->voice.pitch = voice->pitch;
        CharacterActor_getMiiVoiceIndex(&self->miiIndex, &self->voice);
        CharacterActor_applyMiiPitch(self);
        CharacterActor_initVoicePickers(self);
    }
}

void CharacterActor_getMiiVoiceIndex(int* index, Voice* voice) {
    *index = -1;
    switch (voice->id) {
    case -1: return;
    case 0: *index = 0; break;
    case 1: *index = 3; break;
    case 2: *index = 6; break;
    case 3: *index = 9; break;
    }
    switch (voice->size) {
    case 1: *index += 1; break;
    case 2: *index += 2; break;
    }
    if (voice->gender == 1)
        *index += 12;
}

void CharacterActor_applyMiiPitch(Actor* self) {
    if (!self->pitchSet) {
        self->pitch *= self->voice.pitch;
        self->pitchSet = true;
    }
}

static inline bool sharedGroup(int character) {
    if (character == 19 || character == 14 || character == 5)
        return true;
    return false;
}

static inline u32 characterGroup(Actor* self, u16 character) {
    u32 group = groupIds[character];
    if (self->mii)
        group = 0x188 + self->miiIndex * 4;
    if (!self->local && group != -1 && !sharedGroup(character))
        ++group;
    return group;
}

u32 fn_1_355F58(Actor* self) { return characterGroup(self, self->character); }
u32 CharacterActor_getCharacterGroupId(Actor* self) { return characterGroup(self, self->character); }

u32 CharacterActor_getCharacterCannonGroupId(Actor* self) {
    int character = self->character;
    if (sharedGroup(character))
        return -1;
    u32 group = characterGroup(self, character);
    if (group != -1)
        group += 2;
    return group;
}

u32 CharacterActor_getResultGroupId(Actor* self, int event) {
    int character;
    if (!self->local || self->mii || sharedGroup(character = self->character))
        return -1;
    u32 group = groupIds[(u16)character] + 4;
    Picker* picker = fn_1_358B68(sInstance__Q25Sound18DriverSoundManager, character, event);
    u32& result = self->results[event];
    int index = fn_1_35719C(picker, result);
    if (self->replay && index == -1) {
        result = fn_1_356DE0(picker);
        index = fn_1_35719C(picker, result);
    }
    group = 3 * event + (group + index);
    u32 sound = result;
    int mode = spInstance__Q26System10RaceConfig->mode;
    if (mode < 0 || (int)(u32)mode > 1) {
        const VoiceMapping* entry = lbl_1_rodata_209C8;
        u32 count = mapping::lbl_1_rodata_209C4;
        for (u32 i = 0; i < count; ++entry, ++i) {
            if (sound == entry->original) {
                group = groups::lbl_1_rodata_209C8[i].group;
                break;
            }
        }
    }
    return group;
}

static inline u32 soundId(Handle* handle) {
    return handle->sound ? handle->sound->id : -1;
}

static inline Handle* findHandle(Actor* self, u32 id) {
    Handle* match = 0;
    for (int i = 0; i < 4; i++) {
        if (self->handles[i].sound && id == soundId(&self->handles[i])) {
            match = &self->handles[i];
            break;
        }
    }
    return match;
}

static inline Handle* freeHandle(Actor* self, u32 id) {
    u32 playing[4];
    for (int i = 0; i < 4; ++i) {
        if (!self->handles[i].sound)
            return &self->handles[i];
        playing[i] = soundId(&self->handles[i]);
    }
    int index = fn_1_1F2494(&self->linkedVtable, id, playing, 4);
    if (index < 0)
        return 0;
    Handle* handle = &self->handles[index];
    stopSound(handle, 0);
    return handle;
}

void fn_1_356274(Actor* self, int event) {
    if (self->muted) return;
    if (spInstance__Q26System11RaceManager->players[self->player]->flags & 2) return;
    if (self->ghost) return;
    if (!self->local)
        return;
    int course = spInstance__Q26System10RaceConfig->course;
    u32 sound = -1;
    if (course == 18 || course == 35) {
        u32 first = 0x36a, second = 0x36b;
        if (course == 35) {
            first = 0x30d;
            second = 0x30e;
        }
        sound = first;
        if (event == 1)
            sound = second;
        if (sound == second) {
            Handle* handle = findHandle(self, first);
            if (!handle)
                handle = findHandle(self, second);
            if (handle)
                stopSound(handle, 30);
        } else {
            if (findHandle(self, second))
                return;
            Handle* handle = findHandle(self, first);
            if (handle)
                stopSound(handle, 30);
        }
    }
    if (sound != -1 && !AudioLinkedRaceActor_cannotPlaySounds(&self->linkedVtable)) {
        Handle* handle = freeHandle(self, sound);
        if (handle)
            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(self, handle, sound, 0);
    }
}

void CharacterActor_remapResultSound(Actor*, u32* sound) {
    int mode = spInstance__Q26System10RaceConfig->mode;
    if (mode >= 0 && (int)(u32)mode <= 1)
        return;
    u32 count = mapping::lbl_1_rodata_209C4;
    for (u32 i = 0; i < count; ++i)
        if (*sound == lbl_1_rodata_209C8[i].original) {
            *sound = lbl_1_rodata_209C8[i].replacement;
            return;
        }
}

void CharacterActor_remapResultGroup(Actor*, u32 sound, u32* group) {
    int mode = spInstance__Q26System10RaceConfig->mode;
    if (mode >= 0 && (int)(u32)mode <= 1)
        return;
    u32 count = mapping::lbl_1_rodata_209C4;
    for (u32 i = 0; i < count; ++i)
        if (sound == lbl_1_rodata_209C8[i].original) {
            *group = groups::lbl_1_rodata_209C8[i].group;
            return;
        }
}

Actor* CharacterActor_destroy(Actor* self, int deleting) {
    if (self) {
        __destroy_arr(self->pickers, (void*)AudioRandomCharacterPicker_destroy, 0x30, 29);
        if (&self->secondary)
            DetachSound__Q34nw4r3snd11SoundHandleFv(&self->secondary);
        if (self) {
            if (&self->handle)
                DetachSound__Q34nw4r3snd11SoundHandleFv(&self->handle);
            if (self) {
                u32 animation = (u32)self->animation;
                if (animation) {
                    __destroy_arr((void*)(animation + 0x28), (void*)__dt__Q44nw4r3snd6detail15AnimEventPlayerFv, 12, 2);
                    __dt__Q44nw4r3snd6detail13AnimSoundImplFv((void*)animation, -1);
                }
                if (self) {
                    AudioLinkedRaceActor_destroy(&self->linkedVtable, 0);
                    if (self) {
                        __destroy_arr(self->handles, (void*)fn_1_1E73CC, 4, 4);
                        Audio3DActor_destroy_80210530(self, 0);
                    }
                }
            }
        }
        if (deleting > 0)
            __dl__FPv(self);
    }
    return self;
}

Actor* CharacterActor_destroy_thunk(u8* actor, int deleting) { return CharacterActor_destroy((Actor*)(actor - 0x54), deleting); }
void CharacterActor_stopSound_thunk(u8* linked, int frames) { CharacterActor_stopSound((Actor*)(linked - 0x94), frames); }
bool CharacterActor_holdSound_thunk(u8* linked, u32 sound) { return CharacterActor_holdSound((Actor*)(linked - 0x94), sound); }
bool CharacterActor_startSound_thunk(u8* linked, u32 sound) { return CharacterActor_startSound((Actor*)(linked - 0x94), sound); }
void CharacterActor_update_thunk(u8* linked) { CharacterActor_update((Actor*)(linked - 0x94)); }
void CharacterActor_unlink_thunk(u8* linked) { CharacterActor_unlink((Actor*)(linked - 0x94)); }
void CharacterActor_link_thunk(u8* linked, void* model, u16 id) { CharacterActor_link((Actor*)(linked - 0x94), model, id); }

struct PitchSettings { float upper, lower; int frames; };
#pragma force_active on
static const PitchSettings pitchSettings = {2.0f, 0.5f, 120};
#pragma force_active reset

const VoiceRange ranges20898[] = {
    {0x4dd, 0x4df}, {0x4e0, 0x4e2}, {0x4e3, 0x4e5},
};

const VoiceRange ranges208A4[] = {
    {0x561, 0x563}, {0x564, 0x566}, {0x567, 0x569},
};

const VoiceRange ranges208B0[] = {
    {0x5dd, 0x5df}, {0x5e0, 0x5e2}, {0x5e3, 0x5e5},
};

const VoiceRange ranges208BC[] = {
    {0x65b, 0x65d}, {0x65e, 0x660}, {0x661, 0x663},
};

const VoiceRange ranges208C8[] = {
    {0x6de, 0x6e0}, {0x6e1, 0x6e3}, {0x6e4, 0x6e6},
};

const VoiceRange ranges208D4[] = {
    {0x747, 0x749}, {0x74a, 0x74c}, {0x74d, 0x74f},
};

const VoiceRange ranges208E0[] = {
    {0x7c8, 0x7ca}, {0x7cb, 0x7cd}, {0x7ce, 0x7d0},
};

const VoiceRange ranges208EC[] = {
    {0x84b, 0x84d}, {0x84e, 0x850}, {0x851, 0x853},
};

const VoiceRange ranges208F8[] = {
    {0x8c9, 0x8cb}, {0x8cc, 0x8ce}, {0x8cf, 0x8d1},
};

const VoiceRange ranges20904[] = {
    {0x94f, 0x951}, {0x952, 0x954}, {0x955, 0x957},
};

const VoiceRange ranges20910[] = {
    {0x9d2, 0x9d4}, {0x9d5, 0x9d7}, {0x9d8, 0x9da},
};

const VoiceRange ranges2091C[] = {
    {0xa53, 0xa55}, {0xa56, 0xa58}, {0xa59, 0xa5b},
};

const VoiceRange ranges20928[] = {
    {0xad4, 0xad6}, {0xad7, 0xad9}, {0xada, 0xadc},
};

const VoiceRange ranges20934[] = {
    {0xb58, 0xb5a}, {0xb5b, 0xb5d}, {0xb5e, 0xb60},
};

const VoiceRange ranges20940[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
};

const VoiceRange ranges2094C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
};

const VoiceRange ranges20958[] = {
    {0xc3f, 0xc41}, {0xc42, 0xc44}, {0xc45, 0xc47},
};

const VoiceRange ranges20964[] = {
    {0xcc7, 0xcc9}, {0xcca, 0xccc}, {0xccd, 0xccf},
};

const VoiceRange ranges20970[] = {
    {0xd4f, 0xd51}, {0xd52, 0xd54}, {0xd55, 0xd57},
};

const VoiceRange ranges2097C[] = {
    {0xdd0, 0xdd2}, {0xdd3, 0xdd5}, {0xdd6, 0xdd8},
};

const VoiceRange ranges20988[] = {
    {0xe16, 0xe18}, {0xe19, 0xe1b}, {0xe1c, 0xe1e},
};

const VoiceRange ranges20994[] = {
    {0xe90, 0xe92}, {0xe93, 0xe95}, {0xe96, 0xe98},
};

const VoiceRange ranges209A0[] = {
    {0xecd, 0xecf}, {0xed0, 0xed2}, {0xed3, 0xed5},
};

const VoiceRange ranges209AC[] = {
    {0xf4c, 0xf4e}, {0xf4f, 0xf51}, {0xf52, 0xf54},
};

const VoiceRange ranges209B8[] = {
    {0xfb5, 0xfb7}, {0xfb8, 0xfba}, {0xfbb, 0xfbd},
};

extern const u32 lbl_1_rodata_209C4 = 46;

const VoiceMapping lbl_1_rodata_209C8[] = {
    {0x4dd, 0x4e6, 0x53, {-1, -1, -1, -1}},
    {0x4df, 0x4e7, 0x54, {-1, -1, -1, -1}},
    {0x4e5, 0x4e8, 0x55, {-1, -1, -1, -1}},
    {0x561, 0x56a, 0x63, {-1, -1, -1, -1}},
    {0x562, 0x56b, 0x64, {-1, -1, -1, -1}},
    {0x563, 0x56c, 0x65, {-1, -1, -1, -1}},
    {0x564, 0x56d, 0x66, {-1, -1, -1, -1}},
    {0x567, 0x56e, 0x67, {-1, -1, -1, -1}},
    {0x568, 0x56f, 0x68, {-1, -1, -1, -1}},
    {0x569, 0x570, 0x69, {-1, -1, -1, -1}},
    {0x65c, 0x664, 0x84, {-1, -1, -1, -1}},
    {0x65d, 0x665, 0x85, {-1, -1, -1, -1}},
    {0x7c8, 0x7d1, 0xad, {-1, -1, -1, -1}},
    {0x7ca, 0x7d2, 0xae, {-1, -1, -1, -1}},
    {0x8c9, 0x8d2, 0xc9, {-1, -1, -1, -1}},
    {0x8ca, 0x8d3, 0xca, {-1, -1, -1, -1}},
    {0x8cb, 0x8d4, 0xcb, {-1, -1, -1, -1}},
    {0x8cf, 0x8d5, 0xcc, {-1, -1, -1, -1}},
    {0x8d1, 0x8d6, 0xcd, {-1, -1, -1, -1}},
    {0x952, 0x958, 0xdb, {-1, -1, -1, -1}},
    {0x953, 0x959, 0xdc, {-1, -1, -1, -1}},
    {0x955, 0x95a, 0xdd, {-1, -1, -1, -1}},
    {0x956, 0x95b, 0xde, {-1, -1, -1, -1}},
    {0x957, 0x95c, 0xdf, {-1, -1, -1, -1}},
    {0xad4, 0xadd, 0x107, {-1, -1, -1, -1}},
    {0xad6, 0xade, 0x108, {-1, -1, -1, -1}},
    {0xb58, 0xb61, 0x116, {-1, -1, -1, -1}},
    {0xb59, 0xb62, 0x117, {-1, -1, -1, -1}},
    {0xb5a, 0xb63, 0x118, {-1, -1, -1, -1}},
    {0xc3f, 0xc48, 0x128, {-1, -1, -1, -1}},
    {0xc41, 0xc49, 0x129, {-1, -1, -1, -1}},
    {0xc42, 0xc4a, 0x12a, {-1, -1, -1, -1}},
    {0xc43, 0xc4b, 0x12b, {-1, -1, -1, -1}},
    {0xc45, 0xc4c, 0x12c, {-1, -1, -1, -1}},
    {0xc46, 0xc4d, 0x12d, {-1, -1, -1, -1}},
    {0xc47, 0xc4e, 0x12e, {-1, -1, -1, -1}},
    {0xcc7, 0xcd0, 0x13c, {-1, -1, -1, -1}},
    {0xcc9, 0xcd1, 0x13d, {-1, -1, -1, -1}},
    {0xcca, 0xcd2, 0x13e, {-1, -1, -1, -1}},
    {0xccc, 0xcd3, 0x13f, {-1, -1, -1, -1}},
    {0xccd, 0xcd4, 0x140, {-1, -1, -1, -1}},
    {0xcce, 0xcd5, 0x141, {-1, -1, -1, -1}},
    {0xccf, 0xcd6, 0x142, {-1, -1, -1, -1}},
    {0xf4c, 0xf55, 0x185, {-1, -1, -1, -1}},
    {0xf4d, 0xf56, 0x186, {-1, -1, -1, -1}},
    {0xf4e, 0xf57, 0x187, {-1, -1, -1, -1}},
};

const VoiceRange ranges20ED0[] = {
    {0x4ab, 0x4ad}, {0x4ae, 0x4b0}, {0x4b4, 0x4b6}, {0x4b1, 0x4b3},
    {0x48d, 0x48f}, {0x469, 0x46b}, {0x46c, 0x471}, {0x484, 0x486},
    {0x47b, 0x47d}, {0x478, 0x47a}, {0x475, 0x477}, {0x472, 0x474},
    {0x4b7, 0x4b9}, {0x481, 0x483}, {0x47e, 0x480}, {0x487, 0x489},
    {0x48a, 0x48c}, {0x496, 0x498}, {0x493, 0x495}, {0x490, 0x492},
    {0x49c, 0x49e}, {0x499, 0x49b}, {0x49f, 0x4a1}, {0x4a2, 0x4a4},
    {0x392, 0x392}, {0x392, 0x392}, {0x4a5, 0x4a7}, {0x4a8, 0x4aa},
    {0x4e9, 0x4eb},
};

const VoiceRange ranges20F44[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x4db, 0x4db}, {0x4da, 0x4da},
    {0x4cb, 0x4cd}, {0x4ba, 0x4be}, {0x4bf, 0x4c4}, {0x392, 0x392},
    {0x392, 0x392}, {0x4c5, 0x4c7}, {0x392, 0x392}, {0x392, 0x392},
    {0x4dc, 0x4dc}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x4c8, 0x4ca}, {0x4d1, 0x4d3}, {0x392, 0x392}, {0x4ce, 0x4d0},
    {0x392, 0x392}, {0x4d4, 0x4d6}, {0x4d7, 0x4d7}, {0x4d8, 0x4d8},
    {0x392, 0x392}, {0x392, 0x392}, {0x4d9, 0x4d9}, {0x392, 0x392},
    {0x4ec, 0x4ec},
};

const VoiceRange ranges20FB8[] = {
    {0x52f, 0x531}, {0x532, 0x534}, {0x538, 0x53a}, {0x535, 0x537},
    {0x511, 0x513}, {0x4ed, 0x4ef}, {0x4f0, 0x4f5}, {0x508, 0x50a},
    {0x4ff, 0x501}, {0x4fc, 0x4fe}, {0x4f9, 0x4fb}, {0x4f6, 0x4f8},
    {0x53b, 0x53d}, {0x505, 0x507}, {0x502, 0x504}, {0x50b, 0x50d},
    {0x50e, 0x510}, {0x51a, 0x51c}, {0x517, 0x519}, {0x514, 0x516},
    {0x520, 0x522}, {0x51d, 0x51f}, {0x523, 0x525}, {0x526, 0x528},
    {0x392, 0x392}, {0x392, 0x392}, {0x529, 0x52b}, {0x52c, 0x52e},
    {0x571, 0x573},
};

const VoiceRange ranges2102C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x55f, 0x55f}, {0x55e, 0x55e},
    {0x54f, 0x551}, {0x53e, 0x542}, {0x543, 0x548}, {0x392, 0x392},
    {0x392, 0x392}, {0x549, 0x54b}, {0x392, 0x392}, {0x392, 0x392},
    {0x560, 0x560}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x54c, 0x54e}, {0x555, 0x557}, {0x392, 0x392}, {0x552, 0x554},
    {0x392, 0x392}, {0x558, 0x55a}, {0x55b, 0x55b}, {0x55c, 0x55c},
    {0x392, 0x392}, {0x392, 0x392}, {0x55d, 0x55d}, {0x392, 0x392},
    {0x574, 0x574},
};

const VoiceRange ranges210A0[] = {
    {0x5ae, 0x5b0}, {0x5b1, 0x5b3}, {0x392, 0x392}, {0x5b4, 0x5b6},
    {0x596, 0x598}, {0x575, 0x577}, {0x578, 0x57d}, {0x392, 0x392},
    {0x587, 0x589}, {0x584, 0x586}, {0x581, 0x583}, {0x57e, 0x580},
    {0x5b7, 0x5b9}, {0x58d, 0x58f}, {0x58a, 0x58c}, {0x590, 0x592},
    {0x593, 0x595}, {0x59f, 0x5a1}, {0x59c, 0x59e}, {0x599, 0x59b},
    {0x392, 0x392}, {0x5a2, 0x5a4}, {0x5a5, 0x5a7}, {0x5a8, 0x5aa},
    {0x392, 0x392}, {0x392, 0x392}, {0x5ab, 0x5ad}, {0x392, 0x392},
    {0x5e6, 0x5e8},
};

const VoiceRange ranges21114[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x5db, 0x5db}, {0x5da, 0x5da},
    {0x5cb, 0x5cd}, {0x5ba, 0x5be}, {0x5bf, 0x5c4}, {0x392, 0x392},
    {0x392, 0x392}, {0x5c5, 0x5c7}, {0x392, 0x392}, {0x392, 0x392},
    {0x5dc, 0x5dc}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x5c8, 0x5ca}, {0x5d1, 0x5d3}, {0x392, 0x392}, {0x5ce, 0x5d0},
    {0x392, 0x392}, {0x5d4, 0x5d6}, {0x5d7, 0x5d7}, {0x5d8, 0x5d8},
    {0x392, 0x392}, {0x392, 0x392}, {0x5d9, 0x5d9}, {0x392, 0x392},
    {0x5e9, 0x5e9},
};

const VoiceRange ranges21188[] = {
    {0x629, 0x62b}, {0x62c, 0x62e}, {0x632, 0x634}, {0x62f, 0x631},
    {0x60b, 0x60d}, {0x5ea, 0x5ec}, {0x5ed, 0x5f2}, {0x392, 0x392},
    {0x5fc, 0x5fe}, {0x5f9, 0x5fb}, {0x5f6, 0x5f8}, {0x5f3, 0x5f5},
    {0x635, 0x637}, {0x602, 0x604}, {0x5ff, 0x601}, {0x605, 0x607},
    {0x608, 0x60a}, {0x614, 0x616}, {0x611, 0x613}, {0x60e, 0x610},
    {0x61a, 0x61c}, {0x617, 0x619}, {0x61d, 0x61f}, {0x620, 0x622},
    {0x392, 0x392}, {0x392, 0x392}, {0x623, 0x625}, {0x626, 0x628},
    {0x666, 0x668},
};

const VoiceRange ranges211FC[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x659, 0x659}, {0x658, 0x658},
    {0x649, 0x64b}, {0x638, 0x63c}, {0x63d, 0x642}, {0x392, 0x392},
    {0x392, 0x392}, {0x643, 0x645}, {0x392, 0x392}, {0x392, 0x392},
    {0x65a, 0x65a}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x646, 0x648}, {0x64f, 0x651}, {0x392, 0x392}, {0x64c, 0x64e},
    {0x392, 0x392}, {0x652, 0x654}, {0x655, 0x655}, {0x656, 0x656},
    {0x392, 0x392}, {0x392, 0x392}, {0x657, 0x657}, {0x392, 0x392},
    {0x669, 0x669},
};

const VoiceRange ranges21270[] = {
    {0x6ac, 0x6ae}, {0x6af, 0x6b1}, {0x6b5, 0x6b7}, {0x6b2, 0x6b4},
    {0x68e, 0x690}, {0x66a, 0x66c}, {0x66d, 0x672}, {0x685, 0x687},
    {0x67c, 0x67e}, {0x679, 0x67b}, {0x676, 0x678}, {0x673, 0x675},
    {0x6b8, 0x6ba}, {0x682, 0x684}, {0x67f, 0x681}, {0x688, 0x68a},
    {0x68b, 0x68d}, {0x697, 0x699}, {0x694, 0x696}, {0x691, 0x693},
    {0x69d, 0x69f}, {0x69a, 0x69c}, {0x6a0, 0x6a2}, {0x6a3, 0x6a5},
    {0x392, 0x392}, {0x392, 0x392}, {0x6a6, 0x6a8}, {0x6a9, 0x6ab},
    {0x6e7, 0x6e9},
};

const VoiceRange ranges212E4[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x6dc, 0x6dc}, {0x6db, 0x6db},
    {0x6cc, 0x6ce}, {0x6bb, 0x6bf}, {0x6c0, 0x6c5}, {0x392, 0x392},
    {0x392, 0x392}, {0x6c6, 0x6c8}, {0x392, 0x392}, {0x392, 0x392},
    {0x6dd, 0x6dd}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x6c9, 0x6cb}, {0x6d2, 0x6d4}, {0x392, 0x392}, {0x6cf, 0x6d1},
    {0x392, 0x392}, {0x6d5, 0x6d7}, {0x6d8, 0x6d8}, {0x6d9, 0x6d9},
    {0x392, 0x392}, {0x392, 0x392}, {0x6da, 0x6da}, {0x392, 0x392},
    {0x6ea, 0x6ea},
};

const VoiceRange ranges21358[] = {
    {0x715, 0x717}, {0x718, 0x71a}, {0x71e, 0x720}, {0x71b, 0x71d},
    {0x703, 0x705}, {0x392, 0x392}, {0x6eb, 0x6f0}, {0x392, 0x392},
    {0x6f7, 0x6f9}, {0x6f4, 0x6f6}, {0x392, 0x392}, {0x6f1, 0x6f3},
    {0x721, 0x723}, {0x6fd, 0x6ff}, {0x6fa, 0x6fc}, {0x392, 0x392},
    {0x700, 0x702}, {0x709, 0x70b}, {0x392, 0x392}, {0x706, 0x708},
    {0x392, 0x392}, {0x70c, 0x70e}, {0x70f, 0x711}, {0x712, 0x714},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x750, 0x752},
};

const VoiceRange ranges213CC[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x745, 0x745}, {0x744, 0x744},
    {0x735, 0x737}, {0x724, 0x728}, {0x729, 0x72e}, {0x392, 0x392},
    {0x392, 0x392}, {0x72f, 0x731}, {0x392, 0x392}, {0x392, 0x392},
    {0x746, 0x746}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x732, 0x734}, {0x73b, 0x73d}, {0x392, 0x392}, {0x738, 0x73a},
    {0x392, 0x392}, {0x73e, 0x740}, {0x741, 0x741}, {0x742, 0x742},
    {0x392, 0x392}, {0x392, 0x392}, {0x743, 0x743}, {0x392, 0x392},
    {0x753, 0x753},
};

const VoiceRange ranges21440[] = {
    {0x796, 0x798}, {0x799, 0x79b}, {0x79f, 0x7a1}, {0x79c, 0x79e},
    {0x778, 0x77a}, {0x754, 0x756}, {0x757, 0x75c}, {0x76f, 0x771},
    {0x766, 0x768}, {0x763, 0x765}, {0x760, 0x762}, {0x75d, 0x75f},
    {0x7a2, 0x7a4}, {0x76c, 0x76e}, {0x769, 0x76b}, {0x772, 0x774},
    {0x775, 0x777}, {0x781, 0x783}, {0x77e, 0x780}, {0x77b, 0x77d},
    {0x787, 0x789}, {0x784, 0x786}, {0x78a, 0x78c}, {0x78d, 0x78f},
    {0x392, 0x392}, {0x392, 0x392}, {0x790, 0x792}, {0x793, 0x795},
    {0x7d3, 0x7d5},
};

const VoiceRange ranges214B4[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x7c6, 0x7c6}, {0x7c5, 0x7c5},
    {0x7b6, 0x7b8}, {0x7a5, 0x7a9}, {0x7aa, 0x7af}, {0x392, 0x392},
    {0x392, 0x392}, {0x7b0, 0x7b2}, {0x392, 0x392}, {0x392, 0x392},
    {0x7c7, 0x7c7}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x7b3, 0x7b5}, {0x7bc, 0x7be}, {0x392, 0x392}, {0x7b9, 0x7bb},
    {0x392, 0x392}, {0x7bf, 0x7c1}, {0x7c2, 0x7c2}, {0x7c3, 0x7c3},
    {0x392, 0x392}, {0x392, 0x392}, {0x7c4, 0x7c4}, {0x392, 0x392},
    {0x7d6, 0x7d6},
};

const VoiceRange ranges21528[] = {
    {0x819, 0x81b}, {0x81c, 0x81e}, {0x822, 0x824}, {0x81f, 0x821},
    {0x7fb, 0x7fd}, {0x7d7, 0x7d9}, {0x7da, 0x7df}, {0x7f2, 0x7f4},
    {0x7e9, 0x7eb}, {0x7e6, 0x7e8}, {0x7e3, 0x7e5}, {0x7e0, 0x7e2},
    {0x825, 0x827}, {0x7ef, 0x7f1}, {0x7ec, 0x7ee}, {0x7f5, 0x7f7},
    {0x7f8, 0x7fa}, {0x804, 0x806}, {0x801, 0x803}, {0x7fe, 0x800},
    {0x80a, 0x80c}, {0x807, 0x809}, {0x80d, 0x80f}, {0x810, 0x812},
    {0x392, 0x392}, {0x392, 0x392}, {0x813, 0x815}, {0x816, 0x818},
    {0x854, 0x856},
};

const VoiceRange ranges2159C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x849, 0x849}, {0x848, 0x848},
    {0x839, 0x83b}, {0x828, 0x82c}, {0x82d, 0x832}, {0x392, 0x392},
    {0x392, 0x392}, {0x833, 0x835}, {0x392, 0x392}, {0x392, 0x392},
    {0x84a, 0x84a}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x836, 0x838}, {0x83f, 0x841}, {0x392, 0x392}, {0x83c, 0x83e},
    {0x392, 0x392}, {0x842, 0x844}, {0x845, 0x845}, {0x846, 0x846},
    {0x392, 0x392}, {0x392, 0x392}, {0x847, 0x847}, {0x392, 0x392},
    {0x857, 0x857},
};

const VoiceRange ranges21610[] = {
    {0x897, 0x899}, {0x89a, 0x89c}, {0x8a0, 0x8a2}, {0x89d, 0x89f},
    {0x879, 0x87b}, {0x392, 0x392}, {0x858, 0x85d}, {0x870, 0x872},
    {0x867, 0x869}, {0x864, 0x866}, {0x861, 0x863}, {0x85e, 0x860},
    {0x8a3, 0x8a5}, {0x86d, 0x86f}, {0x86a, 0x86c}, {0x873, 0x875},
    {0x876, 0x878}, {0x882, 0x884}, {0x87f, 0x881}, {0x87c, 0x87e},
    {0x888, 0x88a}, {0x885, 0x887}, {0x88b, 0x88d}, {0x88e, 0x890},
    {0x392, 0x392}, {0x392, 0x392}, {0x891, 0x893}, {0x894, 0x896},
    {0x8d7, 0x8d9},
};

const VoiceRange ranges21684[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x8c7, 0x8c7}, {0x8c6, 0x8c6},
    {0x8b7, 0x8b9}, {0x8a6, 0x8aa}, {0x8ab, 0x8b0}, {0x392, 0x392},
    {0x392, 0x392}, {0x8b1, 0x8b3}, {0x392, 0x392}, {0x392, 0x392},
    {0x8c8, 0x8c8}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x8b4, 0x8b6}, {0x8bd, 0x8bf}, {0x392, 0x392}, {0x8ba, 0x8bc},
    {0x392, 0x392}, {0x8c0, 0x8c2}, {0x8c3, 0x8c3}, {0x8c4, 0x8c4},
    {0x392, 0x392}, {0x392, 0x392}, {0x8c5, 0x8c5}, {0x392, 0x392},
    {0x8da, 0x8da},
};

const VoiceRange ranges216F8[] = {
    {0x91d, 0x91f}, {0x920, 0x922}, {0x926, 0x928}, {0x923, 0x925},
    {0x8ff, 0x901}, {0x8db, 0x8dd}, {0x8de, 0x8e3}, {0x8f6, 0x8f8},
    {0x8ed, 0x8ef}, {0x8ea, 0x8ec}, {0x8e7, 0x8e9}, {0x8e4, 0x8e6},
    {0x929, 0x92b}, {0x8f3, 0x8f5}, {0x8f0, 0x8f2}, {0x8f9, 0x8fb},
    {0x8fc, 0x8fe}, {0x908, 0x90a}, {0x905, 0x907}, {0x902, 0x904},
    {0x90e, 0x910}, {0x90b, 0x90d}, {0x911, 0x913}, {0x914, 0x916},
    {0x392, 0x392}, {0x392, 0x392}, {0x917, 0x919}, {0x91a, 0x91c},
    {0x95d, 0x95f},
};

const VoiceRange ranges2176C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x94d, 0x94d}, {0x94c, 0x94c},
    {0x93d, 0x93f}, {0x92c, 0x930}, {0x931, 0x936}, {0x392, 0x392},
    {0x392, 0x392}, {0x937, 0x939}, {0x392, 0x392}, {0x392, 0x392},
    {0x94e, 0x94e}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x93a, 0x93c}, {0x943, 0x945}, {0x392, 0x392}, {0x940, 0x942},
    {0x392, 0x392}, {0x946, 0x948}, {0x949, 0x949}, {0x94a, 0x94a},
    {0x392, 0x392}, {0x392, 0x392}, {0x94b, 0x94b}, {0x392, 0x392},
    {0x960, 0x960},
};

const VoiceRange ranges217E0[] = {
    {0x9a0, 0x9a2}, {0x9a3, 0x9a5}, {0x9a9, 0x9ab}, {0x9a6, 0x9a8},
    {0x982, 0x984}, {0x961, 0x963}, {0x964, 0x969}, {0x392, 0x392},
    {0x973, 0x975}, {0x970, 0x972}, {0x96d, 0x96f}, {0x96a, 0x96c},
    {0x9ac, 0x9ae}, {0x979, 0x97b}, {0x976, 0x978}, {0x97c, 0x97e},
    {0x97f, 0x981}, {0x98b, 0x98d}, {0x988, 0x98a}, {0x985, 0x987},
    {0x991, 0x993}, {0x98e, 0x990}, {0x994, 0x996}, {0x997, 0x999},
    {0x392, 0x392}, {0x392, 0x392}, {0x99a, 0x99c}, {0x99d, 0x99f},
    {0x9db, 0x9dd},
};

const VoiceRange ranges21854[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x9d0, 0x9d0}, {0x9cf, 0x9cf},
    {0x9c0, 0x9c2}, {0x9af, 0x9b3}, {0x9b4, 0x9b9}, {0x392, 0x392},
    {0x392, 0x392}, {0x9ba, 0x9bc}, {0x392, 0x392}, {0x392, 0x392},
    {0x9d1, 0x9d1}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x9bd, 0x9bf}, {0x9c6, 0x9c8}, {0x392, 0x392}, {0x9c3, 0x9c5},
    {0x392, 0x392}, {0x9c9, 0x9cb}, {0x9cc, 0x9cc}, {0x9cd, 0x9cd},
    {0x392, 0x392}, {0x392, 0x392}, {0x9ce, 0x9ce}, {0x392, 0x392},
    {0x9de, 0x9de},
};

const VoiceRange ranges218C8[] = {
    {0xa21, 0xa23}, {0xa24, 0xa26}, {0xa2a, 0xa2c}, {0xa27, 0xa29},
    {0xa03, 0xa05}, {0x9df, 0x9e1}, {0x9e2, 0x9e7}, {0x9fa, 0x9fc},
    {0x9f1, 0x9f3}, {0x9ee, 0x9f0}, {0x9eb, 0x9ed}, {0x9e8, 0x9ea},
    {0xa2d, 0xa2f}, {0x9f7, 0x9f9}, {0x9f4, 0x9f6}, {0x9fd, 0x9ff},
    {0xa00, 0xa02}, {0xa0c, 0xa0e}, {0xa09, 0xa0b}, {0xa06, 0xa08},
    {0xa12, 0xa14}, {0xa0f, 0xa11}, {0xa15, 0xa17}, {0xa18, 0xa1a},
    {0x392, 0x392}, {0x392, 0x392}, {0xa1b, 0xa1d}, {0xa1e, 0xa20},
    {0xa5c, 0xa5e},
};

const VoiceRange ranges2193C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xa51, 0xa51}, {0xa50, 0xa50},
    {0xa41, 0xa43}, {0xa30, 0xa34}, {0xa35, 0xa3a}, {0x392, 0x392},
    {0x392, 0x392}, {0xa3b, 0xa3d}, {0x392, 0x392}, {0x392, 0x392},
    {0xa52, 0xa52}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xa3e, 0xa40}, {0xa47, 0xa49}, {0x392, 0x392}, {0xa44, 0xa46},
    {0x392, 0x392}, {0xa4a, 0xa4c}, {0xa4d, 0xa4d}, {0xa4e, 0xa4e},
    {0x392, 0x392}, {0x392, 0x392}, {0xa4f, 0xa4f}, {0x392, 0x392},
    {0xa5f, 0xa5f},
};

const VoiceRange ranges219B0[] = {
    {0xaa2, 0xaa4}, {0xaa5, 0xaa7}, {0xaab, 0xaad}, {0xaa8, 0xaaa},
    {0xa84, 0xa86}, {0xa60, 0xa62}, {0xa63, 0xa68}, {0xa7b, 0xa7d},
    {0xa72, 0xa74}, {0xa6f, 0xa71}, {0xa6c, 0xa6e}, {0xa69, 0xa6b},
    {0xaae, 0xab0}, {0xa78, 0xa7a}, {0xa75, 0xa77}, {0xa7e, 0xa80},
    {0xa81, 0xa83}, {0xa8d, 0xa8f}, {0xa8a, 0xa8c}, {0xa87, 0xa89},
    {0xa93, 0xa95}, {0xa90, 0xa92}, {0xa96, 0xa98}, {0xa99, 0xa9b},
    {0x392, 0x392}, {0x392, 0x392}, {0xa9c, 0xa9e}, {0xa9f, 0xaa1},
    {0xadf, 0xae1},
};

const VoiceRange ranges21A24[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xad2, 0xad2}, {0xad1, 0xad1},
    {0xac2, 0xac4}, {0xab1, 0xab5}, {0xab6, 0xabb}, {0x392, 0x392},
    {0x392, 0x392}, {0xabc, 0xabe}, {0x392, 0x392}, {0x392, 0x392},
    {0xad3, 0xad3}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xabf, 0xac1}, {0xac8, 0xaca}, {0x392, 0x392}, {0xac5, 0xac7},
    {0x392, 0x392}, {0xacb, 0xacd}, {0xace, 0xace}, {0xacf, 0xacf},
    {0x392, 0x392}, {0x392, 0x392}, {0xad0, 0xad0}, {0x392, 0x392},
    {0xae2, 0xae2},
};

const VoiceRange ranges21A98[] = {
    {0xb25, 0xb27}, {0xb28, 0xb2b}, {0xb2f, 0xb31}, {0xb2c, 0xb2e},
    {0xb07, 0xb09}, {0xae3, 0xae5}, {0xae6, 0xaeb}, {0xafe, 0xb00},
    {0xaf5, 0xaf7}, {0xaf2, 0xaf4}, {0xaef, 0xaf1}, {0xaec, 0xaee},
    {0xb32, 0xb34}, {0xafb, 0xafd}, {0xaf8, 0xafa}, {0xb01, 0xb03},
    {0xb04, 0xb06}, {0xb10, 0xb12}, {0xb0d, 0xb0f}, {0xb0a, 0xb0c},
    {0xb16, 0xb18}, {0xb13, 0xb15}, {0xb19, 0xb1b}, {0xb1c, 0xb1e},
    {0x392, 0x392}, {0x392, 0x392}, {0xb1f, 0xb21}, {0xb22, 0xb24},
    {0xb64, 0xb66},
};

const VoiceRange ranges21B0C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xb56, 0xb56}, {0xb55, 0xb55},
    {0xb46, 0xb48}, {0xb35, 0xb39}, {0xb3a, 0xb3f}, {0x392, 0x392},
    {0x392, 0x392}, {0xb40, 0xb42}, {0x392, 0x392}, {0x392, 0x392},
    {0xb57, 0xb57}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xb43, 0xb45}, {0xb4c, 0xb4e}, {0x392, 0x392}, {0xb49, 0xb4b},
    {0x392, 0x392}, {0xb4f, 0xb51}, {0xb52, 0xb52}, {0xb53, 0xb53},
    {0x392, 0x392}, {0x392, 0x392}, {0xb54, 0xb54}, {0x392, 0x392},
    {0xb67, 0xb67},
};

const VoiceRange ranges21B80[] = {
    {0xb90, 0xb95}, {0x392, 0x392}, {0x392, 0x392}, {0xb96, 0xb9b},
    {0x392, 0x392}, {0x392, 0x392}, {0xb68, 0xb6d}, {0x392, 0x392},
    {0x392, 0x392}, {0xb74, 0xb79}, {0x392, 0x392}, {0xb6e, 0xb73},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0xb81, 0xb83}, {0x392, 0x392}, {0xb7d, 0xb80},
    {0x392, 0x392}, {0xb84, 0xb86}, {0xb87, 0xb89}, {0xb8a, 0xb8c},
    {0x392, 0x392}, {0x392, 0x392}, {0xb8d, 0xb8f}, {0x392, 0x392},
    {0xb7a, 0xb7c},
};

const VoiceRange ranges21BF4[] = {
    {0xbc5, 0xbc7}, {0x392, 0x392}, {0x392, 0x392}, {0xbc8, 0xbca},
    {0xbb1, 0xbb3}, {0x392, 0x392}, {0xb9c, 0xba1}, {0x392, 0x392},
    {0x392, 0x392}, {0xba8, 0xbad}, {0x392, 0x392}, {0xba2, 0xba7},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0x392, 0x392}, {0xbb8, 0xbba}, {0x392, 0x392}, {0xbb4, 0xbb7},
    {0x392, 0x392}, {0xbbb, 0xbbd}, {0xbbe, 0xbbf}, {0xbc0, 0xbc1},
    {0x392, 0x392}, {0x392, 0x392}, {0xbc2, 0xbc4}, {0x392, 0x392},
    {0xbae, 0xbb0},
};

const VoiceRange ranges21C68[] = {
    {0xc0d, 0xc0f}, {0xc10, 0xc12}, {0xc16, 0xc18}, {0xc13, 0xc15},
    {0xbef, 0xbf1}, {0xbcb, 0xbcd}, {0xbce, 0xbd3}, {0xbe6, 0xbe8},
    {0xbdd, 0xbdf}, {0xbda, 0xbdc}, {0xbd7, 0xbd9}, {0xbd4, 0xbd6},
    {0xc19, 0xc1b}, {0xbe3, 0xbe5}, {0xbe0, 0xbe2}, {0xbe9, 0xbeb},
    {0xbec, 0xbee}, {0xbf8, 0xbfa}, {0xbf5, 0xbf7}, {0xbf2, 0xbf4},
    {0xbfe, 0xc00}, {0xbfb, 0xbfd}, {0xc01, 0xc03}, {0xc04, 0xc06},
    {0x392, 0x392}, {0x392, 0x392}, {0xc07, 0xc09}, {0xc0a, 0xc0c},
    {0xc4f, 0xc51},
};

const VoiceRange ranges21CDC[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xc3d, 0xc3d}, {0xc3c, 0xc3c},
    {0xc2d, 0xc2f}, {0xc1c, 0xc20}, {0xc21, 0xc26}, {0x392, 0x392},
    {0x392, 0x392}, {0xc27, 0xc29}, {0x392, 0x392}, {0x392, 0x392},
    {0xc3e, 0xc3e}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xc2a, 0xc2c}, {0xc33, 0xc35}, {0x392, 0x392}, {0xc30, 0xc32},
    {0x392, 0x392}, {0xc36, 0xc38}, {0xc39, 0xc39}, {0xc3a, 0xc3a},
    {0x392, 0x392}, {0x392, 0x392}, {0xc3b, 0xc3b}, {0x392, 0x392},
    {0xc52, 0xc52},
};

const VoiceRange ranges21D50[] = {
    {0xc95, 0xc97}, {0xc98, 0xc9a}, {0xc9e, 0xca0}, {0xc9b, 0xc9d},
    {0xc77, 0xc79}, {0xc53, 0xc55}, {0xc56, 0xc5b}, {0xc6e, 0xc70},
    {0xc65, 0xc67}, {0xc62, 0xc64}, {0xc5f, 0xc61}, {0xc5c, 0xc5e},
    {0xca1, 0xca3}, {0xc6b, 0xc6d}, {0xc68, 0xc6a}, {0xc71, 0xc73},
    {0xc74, 0xc76}, {0xc80, 0xc82}, {0xc7d, 0xc7f}, {0xc7a, 0xc7c},
    {0xc86, 0xc88}, {0xc83, 0xc85}, {0xc89, 0xc8b}, {0xc8c, 0xc8e},
    {0x392, 0x392}, {0x392, 0x392}, {0xc8f, 0xc91}, {0xc92, 0xc94},
    {0xcd7, 0xcd9},
};

const VoiceRange ranges21DC4[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xcc5, 0xcc5}, {0xcc4, 0xcc4},
    {0xcb5, 0xcb7}, {0xca4, 0xca8}, {0xca9, 0xcae}, {0x392, 0x392},
    {0x392, 0x392}, {0xcaf, 0xcb1}, {0x392, 0x392}, {0x392, 0x392},
    {0xcc6, 0xcc6}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xcb2, 0xcb4}, {0xcbb, 0xcbd}, {0x392, 0x392}, {0xcb8, 0xcba},
    {0x392, 0x392}, {0xcbe, 0xcc0}, {0xcc1, 0xcc1}, {0xcc2, 0xcc2},
    {0x392, 0x392}, {0x392, 0x392}, {0xcc3, 0xcc3}, {0x392, 0x392},
    {0xcda, 0xcda},
};

const VoiceRange ranges21E38[] = {
    {0xd1d, 0xd1f}, {0xd20, 0xd22}, {0xd26, 0xd28}, {0xd23, 0xd25},
    {0xcff, 0xd01}, {0xcdb, 0xcdd}, {0xcde, 0xce3}, {0xcf6, 0xcf8},
    {0xced, 0xcef}, {0xcea, 0xcec}, {0xce7, 0xce9}, {0xce4, 0xce6},
    {0xd29, 0xd2b}, {0xcf3, 0xcf5}, {0xcf0, 0xcf2}, {0xcf9, 0xcfb},
    {0xcfc, 0xcfe}, {0xd08, 0xd0a}, {0xd05, 0xd07}, {0xd02, 0xd04},
    {0xd0e, 0xd10}, {0xd0b, 0xd0d}, {0xd11, 0xd13}, {0xd14, 0xd16},
    {0x392, 0x392}, {0x392, 0x392}, {0xd17, 0xd19}, {0xd1a, 0xd1c},
    {0xd58, 0xd5a},
};

const VoiceRange ranges21EAC[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xd4d, 0xd4d}, {0xd4c, 0xd4c},
    {0xd3d, 0xd3f}, {0xd2c, 0xd30}, {0xd31, 0xd36}, {0x392, 0x392},
    {0x392, 0x392}, {0xd37, 0xd39}, {0x392, 0x392}, {0x392, 0x392},
    {0xd4e, 0xd4e}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xd3a, 0xd3c}, {0xd43, 0xd45}, {0x392, 0x392}, {0xd40, 0xd42},
    {0x392, 0x392}, {0xd46, 0xd48}, {0xd49, 0xd49}, {0xd4a, 0xd4a},
    {0x392, 0x392}, {0x392, 0x392}, {0xd4b, 0xd4b}, {0x392, 0x392},
    {0xd5b, 0xd5b},
};

const VoiceRange ranges21F20[] = {
    {0xd9e, 0xda0}, {0xda1, 0xda3}, {0xda7, 0xda9}, {0xda4, 0xda6},
    {0xd80, 0xd82}, {0xd5c, 0xd5e}, {0xd5f, 0xd64}, {0xd77, 0xd79},
    {0xd6e, 0xd70}, {0xd6b, 0xd6d}, {0xd68, 0xd6a}, {0xd65, 0xd67},
    {0xdaa, 0xdac}, {0xd74, 0xd76}, {0xd71, 0xd73}, {0xd7a, 0xd7c},
    {0xd7d, 0xd7f}, {0xd89, 0xd8b}, {0xd86, 0xd88}, {0xd83, 0xd85},
    {0xd8f, 0xd91}, {0xd8c, 0xd8e}, {0xd92, 0xd94}, {0xd95, 0xd97},
    {0x392, 0x392}, {0x392, 0x392}, {0xd98, 0xd9a}, {0xd9b, 0xd9d},
    {0xdd9, 0xddb},
};

const VoiceRange ranges21F94[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xdce, 0xdce}, {0xdcd, 0xdcd},
    {0xdbe, 0xdc0}, {0xdad, 0xdb1}, {0xdb2, 0xdb7}, {0x392, 0x392},
    {0x392, 0x392}, {0xdb8, 0xdba}, {0x392, 0x392}, {0x392, 0x392},
    {0xdcf, 0xdcf}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xdbb, 0xdbd}, {0xdc4, 0xdc6}, {0x392, 0x392}, {0xdc1, 0xdc3},
    {0x392, 0x392}, {0xdc7, 0xdc9}, {0xdca, 0xdca}, {0xdcb, 0xdcb},
    {0x392, 0x392}, {0x392, 0x392}, {0xdcc, 0xdcc}, {0x392, 0x392},
    {0xddc, 0xddc},
};

const VoiceRange ranges22008[] = {
    {0xe07, 0xe09}, {0x392, 0x392}, {0xe0d, 0xe0f}, {0xe0a, 0xe0c},
    {0x392, 0x392}, {0xddd, 0xddf}, {0xde0, 0xde5}, {0x392, 0x392},
    {0xdec, 0xdee}, {0xde9, 0xdeb}, {0x392, 0x392}, {0xde6, 0xde8},
    {0xe13, 0xe15}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xdef, 0xdf4}, {0xdf8, 0xdfa}, {0x392, 0x392}, {0xdf5, 0xdf7},
    {0x392, 0x392}, {0xdfb, 0xdfd}, {0xdfe, 0xe00}, {0xe01, 0xe03},
    {0x392, 0x392}, {0x392, 0x392}, {0xe04, 0xe06}, {0x392, 0x392},
    {0xe10, 0xe12},
};

const VoiceRange ranges2207C[] = {
    {0xe5e, 0xe60}, {0xe61, 0xe63}, {0xe67, 0xe69}, {0xe64, 0xe66},
    {0xe43, 0xe45}, {0xe1f, 0xe21}, {0xe22, 0xe27}, {0xe3a, 0xe3c},
    {0xe31, 0xe33}, {0xe2e, 0xe30}, {0xe2b, 0xe2d}, {0xe28, 0xe2a},
    {0xe6a, 0xe6c}, {0xe37, 0xe39}, {0xe34, 0xe36}, {0xe3d, 0xe3f},
    {0xe40, 0xe42}, {0xe4c, 0xe4e}, {0xe49, 0xe4b}, {0xe46, 0xe48},
    {0xe52, 0xe54}, {0xe4f, 0xe51}, {0xe55, 0xe57}, {0xe58, 0xe5a},
    {0x392, 0x392}, {0x392, 0x392}, {0xe5b, 0xe5d}, {0x392, 0x392},
    {0xe99, 0xe9b},
};

const VoiceRange ranges220F0[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xe8e, 0xe8e}, {0xe8d, 0xe8d},
    {0xe7e, 0xe80}, {0xe6d, 0xe71}, {0xe72, 0xe77}, {0x392, 0x392},
    {0x392, 0x392}, {0xe78, 0xe7a}, {0x392, 0x392}, {0x392, 0x392},
    {0xe8f, 0xe8f}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xe7b, 0xe7d}, {0xe84, 0xe86}, {0x392, 0x392}, {0xe81, 0xe83},
    {0x392, 0x392}, {0xe87, 0xe89}, {0xe8a, 0xe8a}, {0xe8b, 0xe8b},
    {0x392, 0x392}, {0x392, 0x392}, {0xe8c, 0xe8c}, {0x392, 0x392},
    {0xe9c, 0xe9c},
};

const VoiceRange ranges22164[] = {
    {0xec1, 0xec3}, {0x392, 0x392}, {0x392, 0x392}, {0xec4, 0xec6},
    {0x392, 0x392}, {0xe9d, 0xe9f}, {0xea0, 0xea5}, {0x392, 0x392},
    {0x392, 0x392}, {0xea9, 0xeab}, {0x392, 0x392}, {0xea6, 0xea8},
    {0xeca, 0xecc}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xeac, 0xeae}, {0xeaf, 0xeb1}, {0x392, 0x392}, {0x392, 0x392},
    {0xeb5, 0xeb7}, {0xeb2, 0xeb4}, {0xeb8, 0xeba}, {0xebb, 0xebd},
    {0x392, 0x392}, {0x392, 0x392}, {0xebe, 0xec0}, {0x392, 0x392},
    {0xec7, 0xec9},
};

const VoiceRange ranges221D8[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0xef7, 0xef9},
    {0x392, 0x392}, {0xed6, 0xedb}, {0xedc, 0xee1}, {0x392, 0x392},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xefd, 0xeff}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xee2, 0xee4}, {0xee5, 0xee7}, {0x392, 0x392}, {0x392, 0x392},
    {0xeeb, 0xeed}, {0xee8, 0xeea}, {0xeee, 0xef0}, {0xef1, 0xef3},
    {0x392, 0x392}, {0x392, 0x392}, {0xef4, 0xef6}, {0x392, 0x392},
    {0xefa, 0xefc},
};

const VoiceRange ranges2224C[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xf2d, 0xf2f}, {0xf2a, 0xf2c},
    {0x392, 0x392}, {0xf00, 0xf02}, {0xf5c, 0xf61}, {0xf09, 0xf0b},
    {0xf06, 0xf08}, {0x392, 0x392}, {0x392, 0x392}, {0xf03, 0xf05},
    {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392}, {0xf0c, 0xf0e},
    {0xf0f, 0xf11}, {0xf18, 0xf1a}, {0xf15, 0xf17}, {0xf12, 0xf14},
    {0xf1e, 0xf20}, {0xf1b, 0xf1d}, {0xf21, 0xf23}, {0xf24, 0xf26},
    {0x392, 0x392}, {0x392, 0x392}, {0xf27, 0xf29}, {0x392, 0x392},
    {0xf58, 0xf5a},
};

const VoiceRange ranges222C0[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xf4a, 0xf4a}, {0xf49, 0xf49},
    {0xf3a, 0xf3c}, {0xf30, 0xf34}, {0xf62, 0xf67}, {0x392, 0x392},
    {0x392, 0x392}, {0xf35, 0xf36}, {0x392, 0x392}, {0x392, 0x392},
    {0xf4b, 0xf4b}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xf37, 0xf39}, {0xf40, 0xf42}, {0x392, 0x392}, {0xf3d, 0xf3f},
    {0x392, 0x392}, {0xf43, 0xf45}, {0xf46, 0xf46}, {0xf47, 0xf47},
    {0x392, 0x392}, {0x392, 0x392}, {0xf48, 0xf48}, {0x392, 0x392},
    {0xf5b, 0xf5b},
};

const VoiceRange ranges22334[] = {
    {0xfa9, 0xfab}, {0xfac, 0xfae}, {0xfb2, 0xfb4}, {0xfaf, 0xfb1},
    {0xf85, 0xf87}, {0xf6d, 0xf6f}, {0xf70, 0xf75}, {0x392, 0x392},
    {0xf7c, 0xf7e}, {0xf79, 0xf7b}, {0x392, 0x392}, {0xf76, 0xf78},
    {0xfbe, 0xfc0}, {0xf82, 0xf84}, {0xf7f, 0xf81}, {0xf88, 0xf8a},
    {0xf8b, 0xf8d}, {0xf94, 0xf96}, {0xf91, 0xf93}, {0xf8e, 0xf90},
    {0xf9a, 0xf9c}, {0xf97, 0xf99}, {0xf9d, 0xf9f}, {0xfa0, 0xfa2},
    {0x392, 0x392}, {0x392, 0x392}, {0xfa3, 0xfa5}, {0xfa6, 0xfa8},
    {0xfdf, 0xfe1},
};

const VoiceRange ranges223A8[] = {
    {0x392, 0x392}, {0x392, 0x392}, {0xfdd, 0xfdd}, {0xfdc, 0xfdc},
    {0xfcd, 0xfcf}, {0xfc1, 0xfc3}, {0xfc4, 0xfc6}, {0x392, 0x392},
    {0x392, 0x392}, {0xfc7, 0xfc9}, {0x392, 0x392}, {0x392, 0x392},
    {0xfde, 0xfde}, {0x392, 0x392}, {0x392, 0x392}, {0x392, 0x392},
    {0xfca, 0xfcc}, {0xfd3, 0xfd5}, {0x392, 0x392}, {0xfd0, 0xfd2},
    {0x392, 0x392}, {0xfd6, 0xfd8}, {0xfd9, 0xfd9}, {0xfda, 0xfda},
    {0x392, 0x392}, {0x392, 0x392}, {0xfdb, 0xfdb}, {0x392, 0x392},
    {0xfe2, 0xfe2}, {0x0, 0x0},
};

void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo();
void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc();
void AudioRaceActor_setupSound();
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv();
void AudioRaceActor_detail_UpdateAmbientArg_807025C8();
void AudioRaceActor_detail_UpdateAmbientArg_80701794();
void AudioActor_4_setPosition();
void AudioActor_4_tryStartSound_807017F8();
void AudioActor_4_tryStopAndStartSound_807019D0();
void AudioActor_4_tryStartSound_80701884();
void AudioActor_4_tryStopAndStartSound_80701A64();
void AudioActor_4_tryStartSound_80701910();
void AudioActor_4_tryStopAndStartSound_80701AF8();
void AudioActor_4_tryHoldSound_80701BB4();
void AudioActor_4_tryHoldSound_u32_handleId_();
void AudioActor_4_tryHoldSound_80701C9C();
void AudioActor_4_tryHoldSound_u3l_handleId_();
void AudioActor_4_tryHoldSound_80701D84();
void AudioActor_4_tryHoldSound_str_handleId_();
void AudioActor_4_tryPrepareSound_80702014();
void AudioActor_4_tryStopAndPrepareSound_807021EC();
void AudioActor_4_tryPrepareSound_807020A0();
void AudioActor_4_tryStopAndPrepareSound_80702280();
void AudioActor_4_tryPrepareSound_8070212C();
void AudioActor_4_tryStopAndPrepareSound_80702314();
void AudioRaceActor_getPosition_80702668();
void AudioRaceActor_reset();
void AudioRaceActor_updateUserParam_80702658();
void AudioRaceActor_updateUserParam2_80702650();
void AudioRaceActor_disableCondition();
void AudioRaceActor_updateUserParam3_80702640();
void AudioLinkedRaceActor_setSoundParams();
void AudioRaceActor_startSoundLimited_80702638();
void AudioRaceActor_holdSoundLimited_80702630();
void AudioRaceActor_stopAllSound_80702628();
void AudioRaceActor_startNewSoundLimited_80702620();
void AudioRaceActor_startSound_807025F8();
void AudioRaceActor_startSound_80702600();
void AudioRaceActor_holdSound_807025E8();
void AudioRaceActor_holdSound_807025F0();
void AudioRaceActor_setupBRASD();
void AudioRaceActor_updateBRASDFrame_807025D8();
void AudioRaceActor_startSoundLimited_80700D4C();
void AudioRaceActor_startNewSoundLimited_807013A8();
void AudioRaceActor_holdSoundLimited_807014E8();
void AudioRaceActor_stopAllSound_807016FC();
void AudioRaceActor_startSound_80701154();
void AudioRaceActor_startSound_807011E0();
void fn_1_1F0EC0();
void AudioRaceActor_holdSound_80701300();
void AudioKartActor_reset();
void AudioRaceActor_getPosition_80701760();
void AudioRaceActor_updateUserParam_80701768();
void AudioRaceActor_updateUserParam2_8070177C();
void AudioRaceActor_disableConditional();
void AudioRaceActor_updateUserParam3_80700BBC();
void fn_1_1F0374();
void AudioRaceActor_updateBRASDFrame_80700754();
void fn_1_1F0F34();

void* lbl_1_data_29020[] __attribute__((aligned(8))) = {
    0, 0, (void*)CharacterActor_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo, (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc, (void*)AudioRaceActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv, 0, 0,
    (void*)CharacterActor_destroy_thunk, (void*)AudioRaceActor_detail_UpdateAmbientArg_807025C8, (void*)AudioRaceActor_detail_UpdateAmbientArg_80701794,
    (void*)AudioActor_4_setPosition, (void*)AudioActor_4_tryStartSound_807017F8, (void*)AudioActor_4_tryStopAndStartSound_807019D0,
    (void*)AudioActor_4_tryStartSound_80701884, (void*)AudioActor_4_tryStopAndStartSound_80701A64, (void*)AudioActor_4_tryStartSound_80701910,
    (void*)AudioActor_4_tryStopAndStartSound_80701AF8, (void*)AudioActor_4_tryHoldSound_80701BB4, (void*)AudioActor_4_tryHoldSound_u32_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701C9C, (void*)AudioActor_4_tryHoldSound_u3l_handleId_, (void*)AudioActor_4_tryHoldSound_80701D84,
    (void*)AudioActor_4_tryHoldSound_str_handleId_, (void*)AudioActor_4_tryPrepareSound_80702014, (void*)AudioActor_4_tryStopAndPrepareSound_807021EC,
    (void*)AudioActor_4_tryPrepareSound_807020A0, (void*)AudioActor_4_tryStopAndPrepareSound_80702280, (void*)AudioActor_4_tryPrepareSound_8070212C,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702314, 0, 0,
    (void*)CharacterActor_link_thunk, (void*)CharacterActor_unlink_thunk, (void*)CharacterActor_update_thunk,
    (void*)AudioRaceActor_getPosition_80702668, (void*)AudioRaceActor_reset, (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650, (void*)AudioRaceActor_disableCondition, (void*)AudioRaceActor_updateUserParam3_80702640,
    (void*)AudioLinkedRaceActor_setSoundParams, (void*)AudioRaceActor_startSoundLimited_80702638, (void*)AudioRaceActor_holdSoundLimited_80702630,
    (void*)AudioRaceActor_stopAllSound_80702628, (void*)AudioRaceActor_startNewSoundLimited_80702620, (void*)CharacterActor_startSound_thunk,
    (void*)CharacterActor_holdSound_thunk, (void*)CharacterActor_stopSound_thunk, (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600, (void*)AudioRaceActor_holdSound_807025E8, (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioRaceActor_setupBRASD, (void*)AudioRaceActor_updateBRASDFrame_807025D8, (void*)AudioRaceActor_startSoundLimited_80700D4C,
    (void*)AudioRaceActor_startNewSoundLimited_807013A8, (void*)AudioRaceActor_holdSoundLimited_807014E8, (void*)AudioRaceActor_stopAllSound_807016FC,
    (void*)AudioRaceActor_startSound_80701154, (void*)AudioRaceActor_startSound_807011E0, (void*)fn_1_1F0EC0,
    (void*)AudioRaceActor_holdSound_80701300, (void*)AudioKartActor_reset, (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768, (void*)AudioRaceActor_updateUserParam2_8070177C, (void*)AudioRaceActor_disableConditional,
    (void*)AudioRaceActor_updateUserParam3_80700BBC, (void*)fn_1_1F0374, (void*)AudioRaceActor_updateBRASDFrame_80700754,
    (void*)CharacterActor_update, (void*)CharacterActor_startSound, (void*)fn_1_1F0E14,
    (void*)CharacterActor_holdSound, (void*)fn_1_1F0F34, (void*)CharacterActor_stopSound,
    (void*)CharacterActor_link, (void*)CharacterActor_unlink,
};

const VoiceRange* lbl_1_data_29160[] = {
    ranges20898, ranges20910, ranges20964, ranges20970,
    ranges2091C, ranges20940, ranges208F8, ranges208A4,
    ranges20934, ranges2097C, ranges208B0, ranges20958,
    ranges20904, ranges20928, ranges2094C, ranges208C8,
    ranges208BC, ranges208D4, ranges208EC, ranges20988,
    ranges208E0, ranges209A0, ranges20994, ranges209AC,
    ranges209B8, ranges209B8, ranges209B8, ranges209B8,
    ranges209B8, ranges209B8, ranges209B8, ranges209B8,
    ranges209B8, ranges209B8, ranges209B8, ranges209B8,
    ranges209B8, ranges209B8, ranges209B8, ranges209B8,
    ranges209B8, ranges209B8, ranges209B8, ranges209B8,
    ranges209B8, ranges208BC, ranges208BC, ranges208BC,
};
}
