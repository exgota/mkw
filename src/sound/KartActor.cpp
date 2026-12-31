// Sounds of one kart: engine, road, drift, landing, collisions, items and horn.
// Class and function names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Audio/Actors/KartActor.hpp
#include <rk_types.h>

#include <egg/math/eggVector.hpp>

#include "sound/KartActorSounds.hpp"
#include "sound/LinkedRaceActor.hpp"

struct BasicSound {
    u8 unk_00[0x30];
    f32 volume; // 0x30
    u8 unk_34[0x48 - 0x34];
    s32 playerPriority; // 0x48
    u8 unk_4C[0x90 - 0x4C];
    u32 id; // 0x90
};

struct BasicSoundAmbientParam {
    f32 volume;
    u8 unk_04[0x18 - 0x04];
    s32 priority; // 0x18
};

struct SoundInfo {
    u8 unk_00[0xC];
    s32 playerPriority; // 0x0C
    u8 unk_10[0x20 - 0x10];
};

namespace Audio {
struct KartActor;
}
typedef Audio::KartActor KartActor;
struct KartObjectProxy;
namespace Audio {
class Handle;
}
typedef Audio::Handle SoundHandle;

extern "C" {
extern u32 lbl_1_bss_4FC4;
extern u32 lbl_1_bss_4FC8;
extern s32 lbl_1_bss_4FCC;
extern u8* lbl_1_bss_4C4C;
extern u8* lbl_1_bss_5110;
extern u8* lbl_1_bss_5118;
extern u8* lbl_1_bss_51C0;
extern u8* lbl_1_bss_51C8;
extern u8* sInstance__Q25Audio7Manager;
extern u8* sInstance__Q25Audio14RaceRSARPlayer;
extern u8* spInstance__12RaceAmbience;
extern u8* spInstance__13CameraManager;
extern u8* spInstance__Q26System10RaceConfig;
extern u8* spInstance__Q26System11RaceManager;

void __construct_array(void* array, void (*constructor)(), void (*destructor)(), int size, int count);
void __destroy_arr(void* array, void (*destructor)(), int size, int count);
void AudioHandle_construct();
void fn_1_1E73CC();
void Audio3DActor_destroy_80210530(void* actor, s32 flag);
void AudioLinkedRaceActor_destroy(void* link, s32 flag);
void AudioLinkedRaceActor_link(void* link, void* subject, u16 objectId);
void AudioLinkedRaceActor_unlink(void* link);
void* AudioLinkedRaceActor_getKartPosition(void* link);
bool AudioLinkedRaceActor_cannotPlaySounds(void* link);
s32 fn_1_1F2494(void* link, u32 soundId, u32* playingIds, s32 count);
void AudioPitchModuler__ct(void* moduler, f32 a, f32 b, f32 c);
void AudioEngineMgr_init(void* engineMgr, KartActor* actor);
void AudioEngineMgr_update(void* engineMgr);
void AudioRaceMgr_setKartSound(void* mgr, KartActor* actor);
void AudioRaceMgr_setRaceState(void* mgr, u32 state);
void AudioEchoMgr_setVolume(void* mgr, u32 playerIdx, u32 frames, f32 volume);
void AudioRaceAmbienceMgr_setAllAmbiencesVolume(void* mgr, u32 playerIdx, u32 frames);
void AudioRSARPlayer_outputSoundToWiimotes(SoundHandle* handle, u32 flags);
void AudioManager_writeSeqVariable(SoundHandle* handle, s16 value, s32 variable);
void AudioSoundTriggerMgr_applyTrigger(void* mgr, s8 trigger, s8 playerIdx, KartObjectProxy* kart);
void fn_1_1E9B08(void* mgr, SoundHandle* handle);
void DetachSound__Q34nw4r3snd11SoundHandleFv(SoundHandle* handle);
void Stop__Q44nw4r3snd6detail10BasicSoundFi(BasicSound* sound, int fadeFrames);
void BasicSound_SetVolume(BasicSound* sound, int frames, f32 volume);
void BasicSound_SetPitch(BasicSound* sound, f32 pitch);
void BasicSound_SetPlayerPriority(BasicSound* sound, s32 priority);
void SeqSoundHandle_construct(void* seqHandle, SoundHandle* handle);
void SeqSoundHandle_DetachSound(void* seqHandle);
u32 SeqSound_GetTick(void* seqSound);
bool SeqSound_WriteVariable(void* seqSound, int variable, s16 value);
s32 SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(void* actor, void* handle, u32 soundId, bool hold, void* startInfo);
u32 detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* startable, SoundHandle* handle, u32 soundId, const void* startInfo);
u32 SoundStartable_detail_HoldSound(void* startable, SoundHandle* handle, u32 soundId, const void* startInfo);
bool ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
    const void* archive, u32 soundId, SoundInfo* info);
s32 func_80632080__Q22UI7SectionFQ22UI9SectionId(s32 sectionId);
u32 getLocalPlayerCount__Q26System10RaceConfigFUc(void* config, u8 playerIdx);
bool isTimeAttackReplay__Q26System10RaceConfigFv(void* config);
u8 getLapCount__Q26System11RaceManagerFv(void* raceManager);
u32 PlayerPointers_getVehicle(KartObjectProxy* kart);
u32 getWheelCount__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartObjectProxy* kart);
u32 isLocal__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
u32 getDriftState__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
f32 getVehicleSpeed__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
u8* kartMove__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
s16 getMtCharge__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
s16 getMaxMtCharge__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
s16 getSmtCharge__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
s16 getMaxSmtCharge__Q24Kart15KartObjectProxyFv(KartObjectProxy* kart);
f32* playerPointers_getSpeed(KartObjectProxy* kart);
u32 fn_1_203810(KartObjectProxy* kart);
s32 fn_1_80E0C(KartObjectProxy* kart);
s32 KartObjectProxy_getBodyKCLIntensity(KartObjectProxy* kart);
u32 KartObjectProxy_getClosestFloorKCLFlags(KartObjectProxy* kart, s32 wheelIdx);
s16 KartObjectProxy_getClosestFloorKCLSettingss(KartObjectProxy* kart, s32 wheelIdx);
void KartObjectProxy_playCharacterSound(KartObjectProxy* kart, u32 sound);
}

class Audio::Handle {
public:
    BasicSound* sound;

    bool isAttached() const { return sound != 0; }
    u32 getId() const { return isAttached() ? sound->id : 0xFFFFFFFF; }
    void stop(int fadeFrames) {
        if (isAttached())
            Stop__Q44nw4r3snd6detail10BasicSoundFi(sound, fadeFrames);
    }
    void setVolume(f32 volume, int frames) {
        if (isAttached())
            BasicSound_SetVolume(sound, frames, volume);
    }
    void setPitch(f32 pitch) {
        if (isAttached())
            BasicSound_SetPitch(sound, pitch);
    }
    void setPlayerPriority(s32 priority) {
        if (isAttached())
            BasicSound_SetPlayerPriority(sound, priority);
    }
};

struct KartStatus {
    u32 unk_00;
    u32 flags0; // 0x04
    u32 flags1; // 0x08
    u32 flags2; // 0x0C
    u32 unk_10;
    u32 flags4; // 0x14
};

struct KartPointers {
    void* unk_00;
    KartStatus* status; // 0x04
};

struct KartObjectProxy {
    KartPointers* pointers;
};

struct ObjectSoundActor {
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void startSoundLimited(u32 soundId, f32 volume) = 0;    // 0x30
    virtual void holdSoundLimited(u32 soundId) = 0;                 // 0x34
    virtual void stopAllSound(int fadeFrames) = 0;                  // 0x38
    virtual void startNewSoundLimited(u32 soundId, f32 volume) = 0; // 0x3C
    virtual void startSound(u32 soundId) = 0;                       // 0x40
};

struct CourseObject {
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual u32 getId() = 0; // 0x24
};

struct RaceSoundPlayer {
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void playSound(u32 soundId, s32 playerIdx) = 0; // 0x20
};

namespace nw4r { namespace snd {
class SoundArchivePlayer;
class Sound3DManager;
} }

struct AudioManager {
    u8 unk_000[0x5BC];
    nw4r::snd::SoundArchivePlayer* archivePlayer; // 0x5BC
    u8 unk_5C0[0x6BC - 0x5C0];
    u8 sound3DManager[4]; // 0x6BC

    nw4r::snd::Sound3DManager& getSound3DManager() { return *(nw4r::snd::Sound3DManager*)sound3DManager; }
};

namespace EGG {

/// Library part at the start of the actor
struct Sound3DActorBase {
    virtual ~Sound3DActorBase();
    virtual void vf0C();
    virtual void vf10();
    virtual void setupSound();
    virtual void vf18();
    u8 unk_04[0x54 - 0x04];
};

struct AmbientArgUpdateCallback {
    virtual ~AmbientArgUpdateCallback();
    virtual void vf0C();
    virtual void vf10();
    u8 unk_58[0x60 - 0x58];
    u32 userParam; // 0x60
    u8 unk_64[0x80 - 0x64];
};

struct Audio3DActor : Sound3DActorBase, AmbientArgUpdateCallback {
    Audio3DActor(nw4r::snd::SoundArchivePlayer& archivePlayer, nw4r::snd::Sound3DManager& manager);
    virtual ~Audio3DActor();
};

} // namespace EGG

namespace Audio {

/// Sound actor with four handles
struct ActorBase : EGG::Audio3DActor {
    ActorBase()
        : Audio3DActor(*((AudioManager*)sInstance__Q25Audio7Manager)->archivePlayer,
              ((AudioManager*)sInstance__Q25Audio7Manager)->getSound3DManager()) {
        __construct_array(handles, AudioHandle_construct, fn_1_1E73CC, sizeof(SoundHandle), 4);
        handleCount = 4;
    }
    virtual ~ActorBase();
    virtual void setPosition(const void* position); // 0x30
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();

    SoundHandle handles[4]; // 0x80
    u32 handleCount;        // 0x90
};

struct SimpleRaceActor : ActorBase, LinkedRaceActor {
    SimpleRaceActor() {}
    virtual ~SimpleRaceActor();
    virtual SoundHandle* startSoundLimited(u32 soundId, f32 volume); // 0xE0
    virtual SoundHandle* startNewSoundLimited(u32 soundId, f32 volume); // 0xE4
    virtual SoundHandle* holdSoundLimited(u32 soundId, f32 volume); // 0xE8
    virtual void stopAllSound(s32 fadeFrames); // 0xEC
    virtual bool startSound(u32 soundId, SoundHandle* handle); // 0xF0
    virtual bool startSoundWithInfo(u32 soundId, SoundHandle* handle, const void* startInfo); // 0xF4
    virtual bool holdSound(u32 soundId, SoundHandle* handle); // 0xF8
    virtual bool holdSoundWithInfo(u32 soundId, SoundHandle* handle, const void* startInfo); // 0xFC
    virtual void reset(); // 0x100
    virtual EGG::Vector3f& getPosition() const; // 0x104
    virtual void updateUserParam(u8 param); // 0x108
    virtual void updateUserParam2(u8 param); // 0x10C
    virtual void disableConditional(); // 0x110
    virtual void updateUserParam3(); // 0x114
    virtual void setupBrasd(void* file); // 0x118
    virtual void updateBrasdFrame(f32 frame); // 0x11C

    LinkedRaceActor* getLinkedActor() { return &static_cast<LinkedRaceActor&>(*this); }
};

struct KartActor : SimpleRaceActor {
    KartActor();
    virtual ~KartActor();
    virtual void link(void* subject, u16 objectId); // 0x120
    virtual void unlink(); // 0x124
    virtual void update(); // 0x128
    virtual u32 getRoadSoundId(); // 0x12C
    virtual u32 getBrakingSoundId(); // 0x130
    virtual u32 getDriftRoadSoundId(); // 0x134
    virtual u32 getLandingSoundId(); // 0x138

    bool isOnDriftRoad; // 0xB4
    void* engineMgr;    // 0xB8
    SoundHandle engineHandle; // 0xBC
    SoundHandle driftHandle;  // 0xC0
    SoundHandle turboHandle;  // 0xC4
    SoundHandle roadHandle;   // 0xC8
    u16 unk_CC;
    u16 unk_CE;
    u16 unk_D0;
    s8 objectCollisionTimer; // 0xD2
    s8 hornTimer;            // 0xD3
    u8 hornCount;            // 0xD4
    u8 bridgeSoundIdx;       // 0xD5
    s16 bridgeDistance;      // 0xD6
    u8 unk_D8;
    u8 unk_D9;
    u8 isFinished; // 0xDA
    u8 lap;        // 0xDB
    KartObjectProxy* kart; // 0xDC
    u8 isLocal;    // 0xE0
    u8 isGhost;    // 0xE1
    u8 wheelCount; // 0xE2
    s32 playerType; // 0xE4
    u8 isOnGround;  // 0xE8
    u8 driftState;  // 0xE9
    f32 speed;      // 0xEC
    u16 surface;    // 0xF0
    s16 surfaceSetting; // 0xF2
    u32 wiimoteFlags;   // 0xF4
    s32 roadState;      // 0xF8

    SoundHandle* findHandle(u32 soundId) {
        SoundHandle* found = 0;
        for (int i = 0; i < 4; i++) {
            if (handles[i].isAttached() && handles[i].getId() == soundId) {
                found = &handles[i];
                break;
            }
        }
        return found;
    }

    void stopHandles(int fadeFrames) {
        for (int i = 0; i < 4; i++)
            handles[i].stop(fadeFrames);
    }

    SoundHandle* getFreeHandle(u32 soundId) {
        u32 playingIds[4];
        for (int i = 0; i < 4; i++) {
            if (!handles[i].isAttached())
                return &handles[i];
            playingIds[i] = handles[i].getId();
        }
        s32 idx = fn_1_1F2494(getLinkedActor(), soundId, playingIds, 4);
        if (idx < 0)
            return 0;
        SoundHandle* handle = &handles[idx];
        handle->stop(0);
        return handle;
    }
};

} // namespace Audio

static_assert(sizeof(KartActor) == 0xFC);

static inline int isInvincible(KartObjectProxy* kart) {
    KartStatus* status = kart->pointers->status;
    if ((status->flags1 & 0x80000000) || (status->flags2 & 0x8000) || (status->flags2 & 0x8000000))
        return true;
    else
        return false;
}

static const f32 sZero[] = {0.0f};

/// Surface types from the most to the least important
static const u32 sSurfacePriority[16] = {8, 7, 6, 22, 21, 19, 11, 17, 5, 4, 3, 2, 1, 29, 23, 0};

extern "C" {
void AudioKartActor_updateLapSounds(KartActor* self);
void AudioKartActor_updateKCLValues(KartActor* self);
void AudioKartActor_setNonLocalVolumeAndPriority(KartActor* self);
void AudioKartActor_playMTSounds(KartActor* self);
void AudioKartActor_playRoadSound(KartActor* self);
void AudioKartActor_playObjectCollisionSounds(
    KartActor* self, void* object, s32 objectId, s32 isInvincible, s32 isSoundPlayed);
void fn_1_1F7A90(KartActor* self);
void fn_1_1F876C(KartActor* self, SoundHandle* handle);
void fn_1_1F9470(KartActor* self);
void fn_1_1F9524(KartActor* self);
void fn_1_1FAD48(KartActor* self);
void fn_1_1FADF4(KartActor* self);
void fn_1_1FAE1C(KartActor* self);
void fn_1_1FB464(KartActor* self);
void fn_1_1FC0B4(KartActor* self, SoundHandle* handle);
void fn_1_1FC4B4(KartActor* self);
void fn_1_1FC5D4(KartActor* self, u32 soundId);

}

Audio::KartActor::KartActor() : isOnDriftRoad(false) {
    engineHandle.sound = 0;
    driftHandle.sound = 0;
    turboHandle.sound = 0;
    roadHandle.sound = 0;
    unk_D0 = 0;
    hornTimer = 0;
    hornCount = 0;
    bridgeSoundIdx = 0;
    bridgeDistance = 0;
    unk_D8 = 0;
    unk_D9 = 0;
    isFinished = 0;
    lap = 1;
    speed = sZero[0];
    wiimoteFlags = 0;
    roadState = 0;
    u8* engineMgr = (u8*)::operator new(0x58);
    if (engineMgr)
        AudioPitchModuler__ct(engineMgr + 0x30, 0.1f, sZero[0], 0.01f);
    this->engineMgr = engineMgr;
}

extern "C" {

static inline void destroyRaceActor(KartActor* self) {
    if (self) {
        AudioLinkedRaceActor_destroy(self->getLinkedActor(), 0);
        if (self) {
            __destroy_arr(self->handles, fn_1_1E73CC, sizeof(SoundHandle), 4);
            Audio3DActor_destroy_80210530(self, 0);
        }
    }
}

KartActor* AudioSimpleRaceActor_destroy(KartActor* self, s32 flag) {
    if (self) {
        destroyRaceActor(self);
        if (flag > 0)
            ::operator delete(self);
    }
    return self;
}

KartActor* AudioKartActor_destroy(KartActor* self, s32 flag) {
    if (self) {
        SoundHandle* handle = &self->roadHandle;
        if (handle)
            DetachSound__Q34nw4r3snd11SoundHandleFv(handle);
        handle = &self->turboHandle;
        if (handle)
            DetachSound__Q34nw4r3snd11SoundHandleFv(handle);
        handle = &self->driftHandle;
        if (handle)
            DetachSound__Q34nw4r3snd11SoundHandleFv(handle);
        handle = &self->engineHandle;
        if (handle)
            DetachSound__Q34nw4r3snd11SoundHandleFv(handle);
        if (self)
            destroyRaceActor(self);
        if (flag > 0)
            ::operator delete(self);
    }
    return self;
}

void AudioKartActor_setActorType(KartActor* self, s32 type) {
    if (type == 6)
        self->mActorType = 6;
    else
        self->mActorType = 5;
}

// Keep the constant in its own register.
#pragma push
#pragma opt_propagation off
void AudioKartActor_disableConditional(KartActor* self) {
    u32 value = lbl_1_bss_4FC4;
    self->userParam = (self->userParam & ~0xF) | value;
    s32 gameMode = *(s32*)(spInstance__Q26System10RaceConfig + 0xB74);
    if (gameMode < 7)
        return;
    if (gameMode > 12)
        return;
    self->userParam = (self->userParam & ~0xF) | 1;
}
#pragma pop

void AudioKartActor_updateUserParam3(KartActor* self) {
    u32 value = lbl_1_bss_4FC8;
    u32 param = self->userParam;
    param = param & ~0xF0;
    value = value << 4;
    param = param | value;
    self->userParam = param;
}

void KartSnd_init(KartActor* self, void* subject, u16 objectId) {
    AudioLinkedRaceActor_link(self->getLinkedActor(), subject, objectId);
    self->kart = (KartObjectProxy*)self->mSubject;
    self->mObjectId = PlayerPointers_getVehicle(self->kart);
    self->isGhost = (self->kart->pointers->status->flags4 >> 6) & 1;
    self->wheelCount = getWheelCount__Q24Kart15KartObjectProxyFv(self->kart);
    u8 playerIdx = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->kart);
    self->mId = getLocalPlayerCount__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, playerIdx);
    u8 idx = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->kart);
    self->playerType = *(s32*)(spInstance__Q26System10RaceConfig + idx * 0xF0 + 0xF4);
    if (self->mId >= 0) {
        self->isLocal = isLocal__Q24Kart15KartObjectProxyFv(self->kart);
        if (self->isLocal)
            AudioRaceMgr_setKartSound(lbl_1_bss_5118, self);
    } else {
        self->isLocal = 0;
    }
    if (self->isLocal)
        self->userParam |= 0x300;
    AudioEngineMgr_init(self->engineMgr, self);
    self->unk_CC = 0;
    self->unk_CE = 0;
}

void AudioKartActor_unlink(KartActor* self) {
    AudioLinkedRaceActor_unlink(self->getLinkedActor());
    self->engineHandle.stop(0);
    self->driftHandle.stop(0);
    self->turboHandle.stop(0);
    self->roadHandle.stop(0);
    ::operator delete(self->engineMgr);
}

static inline void stopHandle(SoundHandle* handle, int fadeFrames) {
    if (handle)
        handle->stop(fadeFrames);
}

void AudioKartActor_update(KartActor* self) {
    if (func_80632080__Q22UI7SectionFQ22UI9SectionId(lbl_1_bss_4FCC) == 2)
        return;
    switch (lbl_1_bss_4FCC) {
    case 0xF:
    case 0x39:
    case 0x3A:
        return;
    case 0xD:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
        if (*(s32*)(spInstance__Q26System10RaceConfig + 0xB74) == 12)
            return;
        break;
    }
    AudioKartActor_updateLapSounds(self);
    if (sInstance__Q25Audio14RaceRSARPlayer[0x14])
        return;
    if (self->kart->pointers->status->flags2 & 0x80000)
        return;
    if (self->isLocal)
        fn_1_1FC4B4(self);
    self->setPosition(AudioLinkedRaceActor_getKartPosition(self->getLinkedActor()));
    if (self->isGhost)
        return;
    KartStatus* status = self->kart->pointers->status;
    u32 isRespawning = (status->flags0 >> 4) & 1;
    u32 b2 = (status->flags1 >> 1) & 1;
    u32 b3 = (status->flags2 >> 13) & 1;
    if (isRespawning || b2 || b3)
        self->reset();
    if (isRespawning)
        return;
    if (b2) {
        stopHandle(self->findHandle(0x19C), 10);
        stopHandle(self->findHandle(0x19D), 10);
        stopHandle(self->findHandle(0x19E), 10);
    }
    fn_1_1FB464(self);
    fn_1_1F7A90(self);
    if (self->mIsDisabled)
        return;
    if (self->unk_D8)
        return;
    fn_1_1F9524(self);
    AudioKartActor_playMTSounds(self);
    AudioKartActor_playRoadSound(self);
    AudioEngineMgr_update(self->engineMgr);
    fn_1_1FAD48(self);
    fn_1_1FADF4(self);
    fn_1_1FAE1C(self);
    AudioKartActor_setNonLocalVolumeAndPriority(self);
}

void fn_1_1F7A90(KartActor* self) {
    self->unk_D8 = (self->kart->pointers->status->flags2 >> 27) & 1;
    if (self->unk_D8)
        self->holdSoundLimited(0x11C, sZero[0]);
    if (self->unk_D9) {
        SoundHandle* handle = self->findHandle(0x11B);
        if (!handle) {
            self->unk_D9 = 0;
            self->userParam &= ~0x400;
        }
    }
}

void AudioKartActor_stopAllSound(KartActor* self, int fadeFrames) {
    self->stopHandles(fadeFrames);
    self->engineHandle.stop(fadeFrames);
    self->driftHandle.stop(fadeFrames);
    self->turboHandle.stop(fadeFrames);
    self->roadHandle.stop(fadeFrames);
}

s32 AudioKartActor_setupSound(KartActor* self, void* handle, u32 soundId, bool hold, void* startInfo) {
    return SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(self, handle, soundId, hold, startInfo);
}

static inline SoundHandle* holdRaceActorSound(KartActor* self, u32 soundId) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->getLinkedActor()))
        return 0;
    SoundHandle* handle = self->findHandle(soundId);
    if (!handle)
        handle = self->getFreeHandle(soundId);
    if (handle) {
        SoundStartable_detail_HoldSound(self, handle, soundId, 0);
        return handle;
    }
    return 0;
}

static inline SoundHandle* startRaceActorSound(KartActor* self, u32 soundId) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->getLinkedActor()))
        return 0;
    SoundHandle* handle = self->getFreeHandle(soundId);
    if (handle) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
            self, handle, soundId, 0);
        return handle;
    }
    return 0;
}

SoundHandle* AudioKartActor_holdSoundLimited(KartActor* self, u32 soundId) {
    if (self->mIsDisabled) {
        if (soundId != 0x10E && soundId != 0x112 && soundId != 0x11C)
            return 0;
    }
    switch (soundId) {
    case 0x1A6:
        if (!self->isLocal)
            return 0;
        if (lbl_1_bss_5118[0x4C] > 1)
            return 0;
        break;
    case 0x117:
        if (!self->isLocal)
            return 0;
        break;
    }
    return holdRaceActorSound(self, soundId);
}

SoundHandle* AudioKartActor_startSoundLimited(KartActor* self, u32 soundId, f32 volume) {
    if (!isTimeAttackReplay__Q26System10RaceConfigFv(spInstance__Q26System10RaceConfig) && self->isGhost == 1)
        return 0;
    if (self->mIsDisabled) {
        if (soundId - 0x1D0 > 1 && soundId - 0x2F9 > 1 && soundId != 0xDB && soundId != 0xED)
            return 0;
    }
    switch (soundId) {
    case 0x2B9:
    case 0x2BA:
    case 0x30D:
    case 0x30E:
    case 0x198:
        if (!self->isLocal)
            return 0;
        break;
    case 0x197:
        if (!self->isLocal)
            return 0;
        if (*(u32*)(spInstance__Q26System10RaceConfig + 0xB74) != 0)
            return 0;
        break;
    }

    switch ((s32)soundId) {
    case 0x11B:
        if (self->userParam & 0x400)
            self->unk_D9 = 1;
        break;
    case 0x1F4:
        if (self->findHandle(soundId))
            return 0;
        break;
    case 0x198:
        if (*(s32*)(lbl_1_bss_5118 + 0x40) == 3)
            return 0;
        break;
    case 0x2B9:
        if ((s32)(lbl_1_bss_51C8 + self->mId)[0x12] != 4)
            return 0;
        if (self->findHandle(0x2BA))
            return 0;
        break;
    case 0x2BA:
        if ((s32)(lbl_1_bss_51C8 + self->mId)[0x12] != 4)
            return 0;
        stopHandle(self->findHandle(0x2B9), 0);
        if (self->findHandle(soundId))
            return 0;
        break;
    case 0x30D:
        return 0;
    case 0x30E:
        return 0;
    case 0x233:
    case 0x267:
    case 0x2F9:
        if (self->findHandle(soundId))
            return 0;
        break;
    case 0x19C:
    case 0x19D:
    case 0x19E:
        for (int i = 0; i < 4; i++) {
            u32 id = self->handles[i].getId();
            if (id == soundId)
                self->handles[i].stop(0);
        }
        break;
    }

    SoundHandle* handle = startRaceActorSound(self, soundId);

    switch (soundId) {
    case 0x198:
    case 0x17F:
        fn_1_1F876C(self, handle);
        break;
    case 0x2F9:
        AudioManager_writeSeqVariable(handle, 2.0f * volume, 0);
        break;
    case 0x197:
        if (handle && (self->kart->pointers->status->flags2 & 0x80)) {
            handle->setPitch(2.0f);
            handle->setVolume(0.8f, 0);
        }
        break;
    }
    return handle;
}

void fn_1_1F876C(KartActor* self, SoundHandle* handle) {
    if (handle && self->wiimoteFlags)
        AudioRSARPlayer_outputSoundToWiimotes(handle, self->wiimoteFlags | 1);
}

void fn_1_1F8790(KartActor* self, u32 trigger) {
    if (trigger > 7)
        return;
    if (!self->isLocal) {
        if ((u32)lbl_1_bss_4FCC - 0x32 > 2)
            return;
    }
    if (lbl_1_bss_5118[0x70])
        return;
    self->mUserData = trigger;
    AudioSoundTriggerMgr_applyTrigger(lbl_1_bss_51C8, self->mUserData, self->mId, self->kart);
}

struct SeqSoundHandle {
    void* sound;
    u32 getTick() const { return sound ? SeqSound_GetTick(sound) : 0; }
};

static inline bool isLongPlaying(SoundHandle* handle) {
    SeqSoundHandle seqHandle;
    SeqSoundHandle_construct(&seqHandle, handle);
    if (seqHandle.getTick() > 0x30) {
        SeqSoundHandle_DetachSound(&seqHandle);
        return true;
    }
    SeqSoundHandle_DetachSound(&seqHandle);
    return false;
}

void AudioKartActor_playBoostSound(KartActor* self) {
    if (self->isGhost == 1)
        return;
    SoundHandle* handle = self->findHandle(0x19C);
    if (handle) {
        if (isLongPlaying(handle)) {
            handle->stop(0);
            self->startSoundLimited(0x19C, sZero[0]);
        }
    } else {
        self->startSoundLimited(0x19C, sZero[0]);
    }
}

void AudioKartActor_playRampSound(KartActor* self) {
    if (self->isGhost == 1)
        return;
    SoundHandle* handle = self->findHandle(0x19D);
    if (handle) {
        if (isLongPlaying(handle)) {
            handle->stop(0);
            self->startSoundLimited(0x19D, sZero[0]);
        }
    } else {
        self->startSoundLimited(0x19D, sZero[0]);
    }
}

void fn_1_1F8B30(KartActor* self, bool isHigh) {
    if (self->isGhost == 1)
        return;
    if (isHigh) {
        if (self->findHandle(0x212))
            return;
        f32 pitch = 1.0f;
        if (self->unk_CC) {
            if (self->unk_CE < 4)
                self->unk_CE++;
            pitch += 0.1f * self->unk_CE;
        }
        self->unk_CC = 140;
        SoundHandle* handle = self->startSoundLimited(0x212, sZero[0]);
        if (handle)
            handle->setPitch(pitch);
    } else {
        u32 soundId = 0x19E;
        if (self->surfaceSetting == 7)
            soundId = 0x303;
        if (!self->findHandle(soundId))
            self->startSoundLimited(soundId, sZero[0]);
    }
}

void fn_1_1F8D9C(KartActor* self) {
    if (!self->isLocal)
        return;
    if (*(s32*)(spInstance__Q26System10RaceConfig + 0xB68) == 13)
        self->startSoundLimited(0x2FA, sZero[0]);
    else
        self->startSoundLimited(0x1D1, sZero[0]);
}

void AudioKartActor_playHornSound(KartActor* self, KartActor* other) {
    u32 flags = self->kart->pointers->status->flags1;
    if (flags & 0x10)
        return;
    if (flags & 1)
        return;
    if (self->playerType < 2 && self->playerType == other->playerType)
        return;
    if (self->hornTimer < 120)
        return;
    self->hornCount++;
    if (self->hornCount == 2) {
        self->hornCount = 0;
        return;
    }
    SoundHandle* handle = self->startNewSoundLimited(self->mObjectId + 0x1AB, sZero[0]);
    if (*(s32*)(spInstance__Q26System10RaceConfig + 0xB70) == 3 && handle) {
        SeqSoundHandle seqHandle;
        SeqSoundHandle_construct(&seqHandle, handle);
        if (seqHandle.sound)
            SeqSound_WriteVariable(seqHandle.sound, 1, 1);
        SeqSoundHandle_DetachSound(&seqHandle);
    }
    self->hornTimer = 0;
}

bool AudioKartActor_startSound(KartActor* self, u32 soundId, SoundHandle* handle) {
    if (soundId == 0)
        return false;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->getLinkedActor()))
        return false;
    return detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
               self, handle, soundId, 0) == 0;
}

bool AudioKartActor_holdSound(KartActor* self, u32 soundId, SoundHandle* handle) {
    if (soundId == 0 || soundId == 0x173)
        return false;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->getLinkedActor()))
        return false;
    return SoundStartable_detail_HoldSound(self, handle, soundId, 0) == 0;
}

static inline void playBridgeSound(KartActor* self) {
    s32 speed = (s32)getVehicleSpeed__Q24Kart15KartObjectProxyFv(self->kart);
    s32 distance = self->bridgeDistance;
    s32 sum = distance + speed;
    self->bridgeDistance = sum;
    s32 value = (s16)sum;
    int isNextBoard = false;
    if (value >= 460) {
        self->bridgeDistance = value - 460;
        isNextBoard = true;
    } else if (value <= -460) {
        self->bridgeDistance = value + 460;
        isNextBoard = true;
    }
    if (isNextBoard) {
        self->startSound(self->bridgeSoundIdx + 0x17C, &self->roadHandle);
        self->bridgeSoundIdx = self->bridgeSoundIdx == 0;
    }
}

static inline void readDriftCharge(const KartActor* self) {
    switch (self->driftState) {
    case 1:
        getMtCharge__Q24Kart15KartObjectProxyFv(self->kart);
        getMaxMtCharge__Q24Kart15KartObjectProxyFv(self->kart);
        break;
    case 2:
        getSmtCharge__Q24Kart15KartObjectProxyFv(self->kart);
        getMaxSmtCharge__Q24Kart15KartObjectProxyFv(self->kart);
        break;
    }
}

static inline void updateDriftCharge(KartActor* self) {
    4503601774854144.0; // Guess: a conversion of the charge that the compiler removed. Only its constant is left.
    u32 state = self->driftState;
    if (state >= 1 && state <= 2)
        readDriftCharge(self);
}

void AudioKartActor_playMTSounds(KartActor* self) {
    if (!self->isOnGround)
        return;
    if (self->kart->pointers->status->flags0 & 0x10000000)
        self->driftState = 1;
    if (*(u16*)(kartMove__Q24Kart15KartObjectProxyFv(self->kart) + 0x254) & 4) {
        u32 soundId = self->getDriftRoadSoundId();
        if (soundId == 0x15D)
            soundId = 0x159;
        self->holdSound(soundId, &self->driftHandle);
        self->holdSound(0x19A, &self->turboHandle);
        return;
    }
    if (self->driftState == 0)
        return;
    updateDriftCharge(self);
    if (self->driftState && !self->isOnDriftRoad) {
        u32 soundId = self->getDriftRoadSoundId();
        if (soundId == 0x15D)
            playBridgeSound(self);
        else
            self->holdSound(soundId, &self->driftHandle);
    }
    switch (self->driftState) {
    case 2:
        self->holdSound(0x19A, &self->turboHandle);
        break;
    case 3:
        self->holdSound(0x19B, &self->turboHandle);
        break;
    }
}

void AudioKartActor_playRoadSound(KartActor* self) {
    if (!self->isOnGround)
        return;
    if (self->driftState)
        return;
    if (self->isOnDriftRoad)
        return;
    if (*(s32*)((u8*)self->engineMgr + 4) == 1)
        return;
    for (u32 soundId = 0x166; soundId < 0x173; soundId++) {
        if (self->findHandle(soundId))
            return;
    }
    f32 speed = getVehicleSpeed__Q24Kart15KartObjectProxyFv(self->kart);
    if (__fabsf(speed) < 3.0f)
        return;
    u32 soundId = self->getRoadSoundId();
    if (soundId == 0)
        return;
    if (soundId == 0x17C)
        playBridgeSound(self);
    else
        self->holdSound(soundId, &self->roadHandle);
}

void fn_1_1F9470(KartActor* self) { playBridgeSound(self); }

void fn_1_1F9524(KartActor* self) {
    if (!self->isOnGround) {
        self->isOnDriftRoad = false;
        return;
    }
    if (self->kart->pointers->status->flags1 & 0x2000000) {
        self->isOnDriftRoad = true;
    } else {
        self->isOnDriftRoad = false;
        return;
    }
    u32 soundId = self->getDriftRoadSoundId();
    if (soundId == 0x15D)
        soundId = 0x159;
    self->holdSound(soundId, &self->driftHandle);
}

SoundHandle* AudioKartActor_startNewSoundLimited(KartActor* self, u32 soundId, f32 volume) {
    SoundHandle* result = 0;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->getLinkedActor())) {
        result = 0;
    } else {
        SoundHandle* found = self->findHandle(soundId);
        if (!found)
            result = self->startSoundLimited(soundId, volume);
    }
    if (result && soundId == 0x1AA) {
        if ((u32)lbl_1_bss_4FCC - 0x32 <= 2)
            result->setVolume(0.5f, 0);
    }
    return result;
}

static inline u32 getObjectId(u8* object) {
    void* parameters = *(void**)(object + 0x18);
    u32 objectId;
    if (parameters) {
        objectId = *(u16*)((u8*)parameters + 8);
        if (objectId == 0xFFFF)
            objectId = ((CourseObject*)object)->getId();
    } else {
        objectId = ((CourseObject*)object)->getId();
    }
    return objectId;
}

void AudioKartActor_onObjectNormalCollision(KartActor* self, u8* object) {
    if (self->objectCollisionTimer > 30) {
        self->objectCollisionTimer = 0;
    } else {
        u32 objectId = getObjectId(object);
        if ((s32)(u16)objectId == 0x1A3 && self->objectCollisionTimer >= 10)
            self->objectCollisionTimer = 0;
        else
            return;
    }
    int isSoundPlayed = false;
    int invincible = isInvincible(self->kart);
    if (invincible) {
        self->startNewSoundLimited(0x110, sZero[0]);
        isSoundPlayed = true;
    }
    u32 objectId = getObjectId(object);
    AudioKartActor_playObjectCollisionSounds(self, object, (u16)objectId, invincible, isSoundPlayed);
}

void AudioKartActor_onObjectWallCollision(KartActor* self, u8* object) {
    if (self->objectCollisionTimer > 30 && self->speed > 30.0f)
        self->objectCollisionTimer = 0;
    else
        return;
    u32 objectId;
    void* parameters = *(void**)(object + 0x18);
    if (parameters) {
        objectId = *(u16*)((u8*)parameters + 8);
        if (objectId == 0xFFFF)
            objectId = ((CourseObject*)object)->getId();
    } else {
        objectId = ((CourseObject*)object)->getId();
    }
    int isSoundPlayed = false;
    int invincible = isInvincible(self->kart);
    if (invincible) {
        s32 id = (u16)objectId;
        if (id == 0xDB || id == 0x191) {
            self->startNewSoundLimited(0x110, sZero[0]);
            isSoundPlayed = true;
        }
    }
    AudioKartActor_playObjectCollisionSounds(self, object, (u16)objectId, invincible, isSoundPlayed);
}

void AudioKartActor_playObjectCollisionSounds(
    KartActor* self, void* object_, s32 objectId, s32 isInvincible, s32 isSoundPlayed) {
    if (!self->isLocal)
        return;
    u8* object = (u8*)object_;
    ObjectSoundActor* objectSound = *(ObjectSoundActor**)(object + 0x18);
    switch (objectId) {
    case 0x66: {
        s16 variant = *(s16*)(**(u8***)(object + 0xA0) + 0x2A);
        u32 soundId = 0;
        if ((u16)variant <= 7) {
            soundId = sLightCollisionSounds[variant];
        } else if ((u16)(variant - 8) <= 7) {
            soundId = sHeavyCollisionSounds[variant - 8];
        } else if (variant == 0x10) {
            soundId = 0x1D6;
        } else if (variant == 0x11) {
            soundId = 0x186;
        }
        if (soundId != 0)
            fn_1_1FC5D4(self, soundId);
        break;
    }
    case 0x70:
    case 0x2780:
        fn_1_1F876C(self, self->startNewSoundLimited(0x181, sZero[0]));
        break;
    case 0xD5:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x180, sZero[0]));
        break;
    case 0xDB:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x244, sZero[0]));
        break;
    case 0xF1:
    case 0x20C:
        fn_1_1F876C(self, self->startNewSoundLimited(0x244, sZero[0]));
        break;
    case 0x130:
    case 0x134:
    case 0x138:
    case 0x145:
    case 0x146:
    case 0x14A:
    case 0x151:
    case 0x158:
    case 0x15A:
    case 0x15B:
        fn_1_1F876C(self, self->startNewSoundLimited(0x181, sZero[0]));
        break;
    case 0x12E:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x1D6, sZero[0]));
        break;
    case 0x13F:
    case 0x1A2:
        fn_1_1F876C(self, self->startNewSoundLimited(0x1D6, sZero[0]));
        break;
    case 0x16E:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x32A, sZero[0]));
        break;
    case 0x191:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x229, sZero[0]);
        }
        break;
    case 0x19F:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x181, sZero[0]));
        break;
    case 0x1AB:
    case 0x1AC:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x24F, sZero[0]));
        break;
    case 0x210:
        fn_1_1F876C(self, self->startNewSoundLimited(0x31E, sZero[0]));
        break;
    case 0xCC:
    case 0xE7:
    case 0xE8:
        if (!isSoundPlayed) {
            objectSound->startNewSoundLimited(0x2AD, sZero[0]);
            objectSound->startNewSoundLimited(0x2B0, sZero[0]);
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
        }
        break;
    case 0xCB:
        fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
        objectSound->startNewSoundLimited(0x36D, sZero[0]);
        break;
    case 0xCD:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x23C, sZero[0]));
        break;
    case 0xCF:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x2EF, sZero[0]));
        break;
    case 0xD0:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
        objectSound->startSoundLimited(0x20A, sZero[0]);
        break;
    case 0xD1:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
        objectSound->startSoundLimited(0x201, sZero[0]);
        break;
    case 0xD3:
    case 0x27E3:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x181, sZero[0]));
        break;
    case 0xD6:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x2D9, sZero[0]));
        break;
    case 0xD7:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x344, sZero[0]);
            objectSound->startSound(0x34E);
        }
        break;
    case 0xD8:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x34D, sZero[0]);
            objectSound->startSound(0x345);
        }
        break;
    case 0xE2:
    case 0xF0:
    case 0xF2:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x26D, sZero[0]));
        break;
    case 0xE5:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x330, sZero[0]);
        }
        break;
    case 0xE9:
    case 0x196:
        if (!isSoundPlayed) {
            objectSound->startNewSoundLimited(0x232, sZero[0]);
            fn_1_1F876C(self, self->startNewSoundLimited(0x186, sZero[0]));
        }
        break;
    case 0xEB:
        if (!isSoundPlayed) {
            objectSound->startNewSoundLimited(0x236, sZero[0]);
            fn_1_1F876C(self, self->startNewSoundLimited(0x186, sZero[0]));
        }
        break;
    case 0xEA:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x186, sZero[0]));
        break;
    case 0x144:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x1F9, sZero[0]));
        break;
    case 0x192:
    case 0x19A:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x266, sZero[0]);
            objectSound->startSound(0x26A);
        }
        break;
    case 0x193:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
            objectSound->startNewSoundLimited(0x291, sZero[0]);
            objectSound->startSound(0x293);
        }
        break;
    case 0x194:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x182, sZero[0]));
            objectSound->startNewSoundLimited(0x27B, sZero[0]);
        }
        break;
    case 0x197:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
        break;
    case 0x198:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x373, sZero[0]));
        break;
    case 0x199:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x248, sZero[0]));
        break;
    case 0x19B:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x2C0, sZero[0]));
        break;
    case 0x19C:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x2B7, sZero[0]));
        break;
    case 0x19D:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x29C, sZero[0]));
        break;
    case 0x1AA:
        if (!isSoundPlayed) {
            fn_1_1F876C(self, self->startNewSoundLimited(0x182, sZero[0]));
            objectSound->startNewSoundLimited(0x277, sZero[0]);
        }
        break;
    case 0x195:
    case 0x1A1:
    case 0x1A5:
        fn_1_1F876C(self, self->startNewSoundLimited(0x1A3, sZero[0]));
        break;
    case 0x1A3:
        fn_1_1F876C(self, self->startSoundLimited(0x27C, sZero[0]));
        break;
    case 0x1A4:
    case 0x1A8:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x258, sZero[0]));
        break;
    case 0x1A6:
        fn_1_1F876C(self, self->startNewSoundLimited(0x2C7, sZero[0]));
        break;
    case 0x1A9:
        fn_1_1F876C(self, self->startNewSoundLimited(0x323, sZero[0]));
        break;
    case 0x203:
    case 0x212:
        if (!isSoundPlayed)
            fn_1_1F876C(self, self->startNewSoundLimited(0x1DD, sZero[0]));
        break;
    }

    if (isInvincible)
        KartObjectProxy_playCharacterSound(self->kart, 5);
    else
        KartObjectProxy_playCharacterSound(self->kart, 17);
}

void AudioKartActor_playWallCollisionSound(KartActor* self) {
    s32 intensity = KartObjectProxy_getBodyKCLIntensity(self->kart);
    u32 variant = fn_1_80E0C(self->kart);
    if (intensity == 0)
        return;
    u32 soundId;
    switch (intensity) {
    case 30:
        soundId = sHeavyCollisionSounds[variant];
        break;
    case 20:
        soundId = sMediumCollisionSounds[variant];
        break;
    default:
        soundId = sLightCollisionSounds[variant];
        break;
    }
    fn_1_1F876C(self, self->startSoundLimited(soundId, sZero[0]));
}

void AudioKartActor_playBushCollisionSound(KartActor* self) {
    fn_1_1F876C(self, self->startSoundLimited(0x182, sZero[0]));
}

void fn_1_1FAD48(KartActor* self) {
    if (*(s32*)(lbl_1_bss_5118 + 0x40) == 3)
        return;
    KartStatus* status = self->kart->pointers->status;
    if ((status->flags0 & 0x200) && (status->flags2 & 0x80000000))
        fn_1_1F876C(self, self->startSoundLimited(self->getLandingSoundId(), sZero[0]));
}

void fn_1_1FADF4(KartActor* self) {
    if (self->unk_CC) {
        self->unk_CC--;
    } else {
        self->unk_CC = 0;
        self->unk_CE = 0;
    }
}

void fn_1_1FAE1C(KartActor* self) {
    s32 course = *(s32*)(spInstance__Q26System10RaceConfig + 0xB68);
    if (course != 6 && course != 0x23)
        return;
    if (self->kart->pointers->status->flags1 & 0x400) {
        self->unk_D0++;
        if (self->unk_D0 == 10) {
            u32 soundId = 0;
            if (course == 6)
                soundId = 0x2B9;
            self->startSoundLimited(soundId, sZero[0]);
        }
    } else {
        self->unk_D0 = 0;
    }
}

static inline u8* getRacePlayer(KartObjectProxy* kart) {
    u8 idx = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    return (*(u8***)(spInstance__Q26System11RaceManager + 0xC))[idx];
}

void AudioKartActor_updateLapSounds(KartActor* self) {
    u8 lap = getRacePlayer(self->kart)[0x26];
    u32 isFinished = (*(u32*)(getRacePlayer(self->kart) + 0x38) >> 1) & 1;

    if (self->isLocal) {
        if (lap != self->lap) {
            if (lap != getLapCount__Q26System11RaceManagerFv(spInstance__Q26System11RaceManager)) {
                ((RaceSoundPlayer*)sInstance__Q25Audio14RaceRSARPlayer)->playSound(0xDA, self->mId);
            } else {
                u8* mgr = lbl_1_bss_5118;
                s32 state = *(s32*)(mgr + 0x40);
                if (state == 4 || state == 6)
                    AudioRaceMgr_setRaceState(mgr, 5);
            }
        }
        if (!self->isFinished && isFinished == true) {
            s32 mode = *(s32*)(spInstance__Q26System10RaceConfig + 0xB70);
            if ((mode >= 9 && 10 >= mode) || mode == 3) {
                self->startSoundLimited(0xED, sZero[0]);
            } else {
                self->startSoundLimited(0xDB, sZero[0]);
                lbl_1_bss_5118[0x14] = 0;
            }
            AudioEchoMgr_setVolume(lbl_1_bss_51C0, (u8)self->mId, 180, sZero[0]);
            AudioRaceAmbienceMgr_setAllAmbiencesVolume(spInstance__12RaceAmbience, (u8)self->mId, 300);
            lbl_1_bss_5118[0x29]--;
        }
    } else {
        s32 section = lbl_1_bss_4FCC;
        if (section >= 0x32 && section <= 0x34) {
            if (lap != self->lap)
                ((RaceSoundPlayer*)sInstance__Q25Audio14RaceRSARPlayer)->playSound(0xDA, -1);
            if (!self->isFinished && isFinished == true)
                ((RaceSoundPlayer*)sInstance__Q25Audio14RaceRSARPlayer)->playSound(0xDB, -1);
        }
    }
    self->isFinished = isFinished;
    self->lap = lap;
}

struct WheelSurface {
    u16 type;
    s16 setting;
    WheelSurface() : type(0xFFFF), setting(-1) {}
};

static inline s32 findLowestBit(u32 flags) {
    for (s32 bit = 0; bit < 32; bit++) {
        if (flags & (1 << bit))
            return bit;
    }
    return 0;
}

static inline void readSurfaceTypes(KartActor* self, u16* types) {
    for (s32 i = 0; i < self->wheelCount; i++)
        types[i] = findLowestBit(KartObjectProxy_getClosestFloorKCLFlags(self->kart, i));
}
static inline void readSurfaceSettings(const KartActor* self, s16* settings) {
    for (s32 i = 0; i < self->wheelCount; i++)
        settings[i] = KartObjectProxy_getClosestFloorKCLSettingss(self->kart, i);
}
void AudioKartActor_updateKCLValues(KartActor* self) {
    WheelSurface surfaces[4];
    u16 types[4];
    s16 settings[4];

    readSurfaceTypes(self, types);
    readSurfaceSettings(self, settings);
    for (s32 i = 0; i < self->wheelCount; i++) {
        WheelSurface surface;
        surface.type = types[i];
        surface.setting = settings[i];
        surfaces[i] = surface;
    }

    s32 best = 0xFFFF;
    for (s32 i = 0; i < self->wheelCount; i++) {
        for (s32 j = 0; j < 16; j++) {
            if (surfaces[i].type == sSurfacePriority[j]) {
                if (best > j)
                    best = j;
                break;
            }
        }
    }
    if (best == 0xFFFF)
        self->surface = 0;
    else
        self->surface = sSurfacePriority[best];

    s32 maxSetting = 0;
    for (s32 i = 0; i < self->wheelCount; i++) {
        if (self->surface == surfaces[i].type) {
            if (surfaces[i].setting > maxSetting)
                maxSetting = surfaces[i].setting;
        }
    }
    self->surfaceSetting = maxSetting;
}

void fn_1_1FB464(KartActor* self) {
    AudioKartActor_updateKCLValues(self);
    self->isOnGround = (self->kart->pointers->status->flags0 >> 11) & 1;
    self->driftState = getDriftState__Q24Kart15KartObjectProxyFv(self->kart);
    self->objectCollisionTimer++;
    if (self->objectCollisionTimer > 100)
        self->objectCollisionTimer = 100;
    f32* speed = playerPointers_getSpeed(self->kart);
    self->speed = EGG::Math<f32>::sqrt(speed[0] * speed[0] + speed[1] * speed[1] + speed[2] * speed[2]);
    self->hornTimer++;
    if (self->hornTimer > 126)
        self->hornTimer = 126;
}

void AudioKartActor_setRoadState(KartActor* self, s32 roadState) {
    if (self->isLocal)
        self->roadState = roadState;
}

u32 AudioKartActor_getDriftAndSSMTRoadSoundId(KartActor* self) {
    switch (self->roadState) {
    case 1:
        return 0x15C;
    case 2:
        return 0;
    case 3:
        return 0;
    }
    u16 surface = self->surface;
    u32 soundId = sDriftSounds0[0];
    s16 setting = self->surfaceSetting;
    switch (surface) {
    case 22:
        soundId = sDriftSounds22[setting];
        break;
    case 21:
        soundId = sDriftSounds21[0];
        break;
    case 19:
        soundId = sDriftSounds19[setting];
        break;
    case 11:
        soundId = sDriftSounds11[setting];
        break;
    case 5:
        soundId = sDriftSounds5[setting];
        break;
    case 4:
        soundId = sDriftSounds4[setting];
        break;
    case 3:
        soundId = sDriftSounds3[setting];
        break;
    case 2:
        soundId = sDriftSounds2[setting];
        break;
    case 1:
        soundId = sDriftSounds1[setting];
        break;
    case 0:
        soundId = sDriftSounds0[setting];
        break;
    case 23:
        soundId = sDriftSounds23[setting];
        break;
    case 29:
        soundId = sDriftSounds29[setting];
        break;
    }
    return soundId;
}

u32 AudioKartActor_getLandingSoundId(KartActor* self) {
    if (self->roadState == 1)
        return 0x16E;
    u16 surface = self->surface;
    u32 soundId = sLandingSounds0[0];
    s16 setting = self->surfaceSetting;
    switch (surface) {
    case 22:
        soundId = sLandingSounds22[setting];
        break;
    case 21:
        soundId = sLandingSounds21[0];
        break;
    case 19:
        soundId = sLandingSounds19[setting];
        break;
    case 11:
        soundId = sLandingSounds11[setting];
        break;
    case 5:
        soundId = sLandingSounds5[setting];
        break;
    case 4:
        soundId = sLandingSounds4[setting];
        break;
    case 3:
        soundId = sLandingSounds3[setting];
        break;
    case 2:
        soundId = sLandingSounds2[setting];
        break;
    case 1:
        soundId = sLandingSounds1[setting];
        break;
    case 0:
        soundId = sLandingSounds0[setting];
        break;
    case 23:
        soundId = sLandingSounds23[setting];
        break;
    case 29:
        soundId = sLandingSounds29[setting];
        break;
    }
    return soundId;
}

u32 AudioKartActor_getRoadSoundId(KartActor* self) {
    switch (self->roadState) {
    case 1:
        return 0x176;
    case 2:
        return 0;
    case 3:
        return 0;
    }
    u16 surface = self->surface;
    u32 soundId = sRoadSounds0[0];
    s16 setting = self->surfaceSetting;
    switch (surface) {
    case 22:
        soundId = sRoadSounds22[setting];
        break;
    case 21:
        soundId = sRoadSounds21[0];
        break;
    case 19:
        soundId = sRoadSounds19[setting];
        break;
    case 11:
        soundId = sRoadSounds11[setting];
        break;
    case 5:
        soundId = sRoadSounds5[setting];
        break;
    case 4:
        soundId = sRoadSounds4[setting];
        break;
    case 3:
        soundId = sRoadSounds3[setting];
        break;
    case 2:
        soundId = sRoadSounds2[setting];
        break;
    case 1:
        soundId = sRoadSounds1[setting];
        break;
    case 0:
        soundId = sRoadSounds0[setting];
        break;
    case 23:
        soundId = sRoadSounds23[setting];
        break;
    case 29:
        soundId = sRoadSounds29[setting];
        break;
    }
    return soundId;
}

u32 AudioKartActor_getBrakingSoundId(KartActor* self) {
    switch (self->roadState) {
    case 1:
        return 0x18F;
    case 2:
        return 0;
    case 3:
        return 0;
    }
    u16 surface = self->surface;
    u32 soundId = sBrakingSounds0[0];
    s16 setting = self->surfaceSetting;
    switch (surface) {
    case 22:
        soundId = sBrakingSounds22[setting];
        break;
    case 21:
        soundId = sBrakingSounds21[0];
        break;
    case 19:
        soundId = sBrakingSounds19[setting];
        break;
    case 11:
        soundId = sBrakingSounds11[setting];
        break;
    case 5:
        soundId = sBrakingSounds5[setting];
        break;
    case 4:
        soundId = sBrakingSounds4[setting];
        break;
    case 3:
        soundId = sBrakingSounds3[setting];
        break;
    case 2:
        soundId = sBrakingSounds2[setting];
        break;
    case 1:
        soundId = sBrakingSounds1[setting];
        break;
    case 0:
        soundId = sBrakingSounds0[setting];
        break;
    case 23:
        soundId = sBrakingSounds23[setting];
        break;
    case 29:
        soundId = sBrakingSounds29[setting];
        break;
    }
    return soundId;
}

void AudioKartActor_setNonLocalVolumeAndPriority(KartActor* self) {
    if (self->isLocal)
        return;
    for (int i = 0; i < 4; i++)
        fn_1_1FC0B4(self, &self->handles[i]);
    fn_1_1FC0B4(self, &self->engineHandle);
    fn_1_1FC0B4(self, &self->driftHandle);
    fn_1_1FC0B4(self, &self->turboHandle);
    fn_1_1FC0B4(self, &self->roadHandle);

    s32 raceState = *(s32*)(lbl_1_bss_5118 + 0x40);
    if (raceState != 4 && raceState != 6)
        return;
    KartStatus* status = self->kart->pointers->status;
    if (status->flags1 & 0x80000000) {
        if (*(s32*)(lbl_1_bss_5110 + 0x10) != 1) {
            SoundHandle* handle = self->findHandle(0x10E);
            if (handle)
                fn_1_1E9B08(lbl_1_bss_4C4C, handle);
            self->holdSoundLimited(0x10E, sZero[0]);
        }
    } else if (status->flags2 & 0x8000) {
        if (*(s32*)(lbl_1_bss_5110 + 0x10) != 0) {
            SoundHandle* handle = self->findHandle(0x112);
            if (handle)
                fn_1_1E9B08(lbl_1_bss_4C4C, handle);
            self->holdSoundLimited(0x112, sZero[0]);
        }
    }
}

void fn_1_1FC0B4(KartActor* self, SoundHandle* handle) {
    if (!handle->isAttached())
        return;
    BasicSoundAmbientParam* param = handle->isAttached() ? (BasicSoundAmbientParam*)((u8*)handle->sound + 0x30) : 0;
    SoundInfo info;
    ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
        *(void**)(sInstance__Q25Audio7Manager + 0x100), handle->getId(), &info);
    f32 volume = param->volume;
    volume = 0.8f * volume;
    s32 priority = 0.8 * (param->priority + info.playerPriority);
    if (priority < 0)
        priority = 0;
    handle->setVolume(volume, 0);
    handle->setPlayerPriority(priority);
}

bool AudioKartActor_playEngineSound(KartActor* self, u32 soundId, f32 pitch, f32 volume) {
    if (soundId == 0)
        return false;
    bool result = self->holdSound(soundId, &self->engineHandle);
    if (self->isLocal) {
        switch (lbl_1_bss_5118[0x29]) {
        case 2:
            volume *= 0.9f;
            break;
        case 3:
            volume *= 0.8f;
            break;
        case 4:
            volume *= 0.7f;
            break;
        }
    } else if (*(s32*)(spInstance__Q26System10RaceConfig + 0xB74) == 1) {
        u8* camera = **(u8***)(spInstance__13CameraManager + 0x18);
        if (!(*(u16*)(camera + 0x334) & 4))
            volume *= 0.8f;
    } else if (spInstance__Q26System10RaceConfig[0x26]) {
        volume *= 0.8f;
    }
    u32 flags = self->kart->pointers->status->flags2;
    if (flags & 0x8000) {
        self->engineHandle.setPitch(0.5f * pitch);
        self->engineHandle.setVolume(volume, 0);
    } else if (flags & 0x80) {
        self->engineHandle.setPitch(2.0f * pitch);
        self->engineHandle.setVolume(0.8f * volume, 0);
    } else {
        self->engineHandle.setPitch(pitch);
        self->engineHandle.setVolume(volume, 0);
    }
    return result;
}

void fn_1_1FC3A4(KartActor* self, f32 ratio) {
    SoundHandle* handle = self->findHandle(0x11C);
    if (!handle)
        return;
    f32 pitch;
    if (ratio >= 1.0f)
        pitch = 0.6f;
    else if (ratio <= sZero[0])
        pitch = 1.0f;
    else
        pitch = 1.0f + (0.6f - 1.0f) * ratio;
    handle->setPitch(pitch);
}

void fn_1_1FC4B4(KartActor* self) {
    self->wiimoteFlags = 0;
    if (self->isLocal)
        self->wiimoteFlags = fn_1_203810(self->kart);
}

void fn_1_1FC4FC(KartActor* self) {
    if (self->isLocal && (self->kart->pointers->status->flags2 & 0x8000000))
        self->userParam |= 0x400;
}

void AudioKartActor_playOtherKartCollisionSound(KartActor* self) {
    if (isInvincible(self->kart))
        return;
    fn_1_1F876C(self, self->startNewSoundLimited(0x17F, sZero[0]));
}

void fn_1_1FC5D4(KartActor* self, u32 soundId) {
    SoundHandle* handle;
    if (soundId == 0x27C)
        handle = self->startSoundLimited(soundId, sZero[0]);
    else
        handle = self->startNewSoundLimited(soundId, sZero[0]);
    fn_1_1F876C(self, handle);
}

void AudioSimpleRaceActor_setupBRASD() {}
void AudioSimpleRaceActor_updateBRASDFrame() {}
}

extern "C" {
void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo();
void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc();
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv();
void AudioKartActor_destroy_thunk();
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
void AudioKartActor_link_thunk();
void AudioKartActor_unlink_thunk();
void AudioKartActor_update_thunk();
void AudioRaceActor_getPosition_80702668();
void AudioRaceActor_reset();
void AudioRaceActor_updateUserParam_80702658();
void AudioRaceActor_updateUserParam2_80702650();
void AudioKartActor_disableConditional_thunk();
void AudioKartActor_updateUserParam3_thunk();
void AudioLinkedRaceActor_setSoundParams();
void AudioKartActor_startSoundLimited_thunk();
void AudioKartActor_holdSoundLimited_thunk();
void AudioKartActor_stopAllSound_thunk();
void AudioKartActor_startNewSoundLimited_thunk();
void AudioRaceActor_startSound_807013A0();
void AudioRaceActor_holdSound_80701398();
void AudioRaceActor_stopSound();
void AudioKartActor_startSound_thunk();
void AudioRaceActor_startSound_80702600();
void AudioKartActor_holdSound_thunk();
void AudioRaceActor_holdSound_807025F0();
void AudioSimpleRaceActor_setupBRASD_thunk();
void AudioSimpleRaceActor_updateBRASDFrame_thunk();
void AudioRaceActor_startSound_807011E0();
void AudioRaceActor_holdSound_80701300();
void AudioKartActor_reset();
void AudioRaceActor_getPosition_80701760();
void AudioRaceActor_updateUserParam_80701768();
void AudioRaceActor_updateUserParam2_8070177C();
void AudioSimpleRaceActor_destroy_thunk();
void AudioRaceActor_disableCondition();
void AudioRaceActor_updateUserParam3_80702640();
void AudioRaceActor_startSoundLimited_80702638();
void AudioRaceActor_holdSoundLimited_80702630();
void AudioRaceActor_stopAllSound_80702628();
void AudioRaceActor_startNewSoundLimited_80702620();
void AudioRaceActor_startSound_807025F8();
void AudioRaceActor_holdSound_807025E8();
void AudioRaceActor_startSoundLimited_80700D4C();
void AudioRaceActor_startNewSoundLimited_807013A8();
void AudioRaceActor_holdSoundLimited_807014E8();
void AudioRaceActor_stopAllSound_807016FC();
void AudioRaceActor_startSound_80701154();
void fn_1_1F0EC0();
void AudioRaceActor_disableConditional();
void AudioRaceActor_updateUserParam3_80700BBC();

void* __vt__Q25Audio9KartActor[] = {
    0,
    0,
    (void*)AudioKartActor_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)AudioKartActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)AudioKartActor_destroy_thunk,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_807025C8,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_80701794,
    (void*)AudioActor_4_setPosition,
    (void*)AudioActor_4_tryStartSound_807017F8,
    (void*)AudioActor_4_tryStopAndStartSound_807019D0,
    (void*)AudioActor_4_tryStartSound_80701884,
    (void*)AudioActor_4_tryStopAndStartSound_80701A64,
    (void*)AudioActor_4_tryStartSound_80701910,
    (void*)AudioActor_4_tryStopAndStartSound_80701AF8,
    (void*)AudioActor_4_tryHoldSound_80701BB4,
    (void*)AudioActor_4_tryHoldSound_u32_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701C9C,
    (void*)AudioActor_4_tryHoldSound_u3l_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701D84,
    (void*)AudioActor_4_tryHoldSound_str_handleId_,
    (void*)AudioActor_4_tryPrepareSound_80702014,
    (void*)AudioActor_4_tryStopAndPrepareSound_807021EC,
    (void*)AudioActor_4_tryPrepareSound_807020A0,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702280,
    (void*)AudioActor_4_tryPrepareSound_8070212C,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702314,
    0,
    0,
    (void*)AudioKartActor_link_thunk,
    (void*)AudioKartActor_unlink_thunk,
    (void*)AudioKartActor_update_thunk,
    (void*)AudioRaceActor_getPosition_80702668,
    (void*)AudioRaceActor_reset,
    (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650,
    (void*)AudioKartActor_disableConditional_thunk,
    (void*)AudioKartActor_updateUserParam3_thunk,
    (void*)AudioLinkedRaceActor_setSoundParams,
    (void*)AudioKartActor_startSoundLimited_thunk,
    (void*)AudioKartActor_holdSoundLimited_thunk,
    (void*)AudioKartActor_stopAllSound_thunk,
    (void*)AudioKartActor_startNewSoundLimited_thunk,
    (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398,
    (void*)AudioRaceActor_stopSound,
    (void*)AudioKartActor_startSound_thunk,
    (void*)AudioRaceActor_startSound_80702600,
    (void*)AudioKartActor_holdSound_thunk,
    (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioSimpleRaceActor_setupBRASD_thunk,
    (void*)AudioSimpleRaceActor_updateBRASDFrame_thunk,
    (void*)AudioKartActor_startSoundLimited,
    (void*)AudioKartActor_startNewSoundLimited,
    (void*)AudioKartActor_holdSoundLimited,
    (void*)AudioKartActor_stopAllSound,
    (void*)AudioKartActor_startSound,
    (void*)AudioRaceActor_startSound_807011E0,
    (void*)AudioKartActor_holdSound,
    (void*)AudioRaceActor_holdSound_80701300,
    (void*)AudioKartActor_reset,
    (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768,
    (void*)AudioRaceActor_updateUserParam2_8070177C,
    (void*)AudioKartActor_disableConditional,
    (void*)AudioKartActor_updateUserParam3,
    (void*)AudioSimpleRaceActor_setupBRASD,
    (void*)AudioSimpleRaceActor_updateBRASDFrame,
    (void*)KartSnd_init,
    (void*)AudioKartActor_unlink,
    (void*)AudioKartActor_update,
    (void*)AudioKartActor_getRoadSoundId,
    (void*)AudioKartActor_getBrakingSoundId,
    (void*)AudioKartActor_getDriftAndSSMTRoadSoundId,
    (void*)AudioKartActor_getLandingSoundId,
    0,
    0,
    0,
    (void*)AudioSimpleRaceActor_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)AudioSimpleRaceActor_destroy_thunk,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_807025C8,
    (void*)AudioRaceActor_detail_UpdateAmbientArg_80701794,
    (void*)AudioActor_4_setPosition,
    (void*)AudioActor_4_tryStartSound_807017F8,
    (void*)AudioActor_4_tryStopAndStartSound_807019D0,
    (void*)AudioActor_4_tryStartSound_80701884,
    (void*)AudioActor_4_tryStopAndStartSound_80701A64,
    (void*)AudioActor_4_tryStartSound_80701910,
    (void*)AudioActor_4_tryStopAndStartSound_80701AF8,
    (void*)AudioActor_4_tryHoldSound_80701BB4,
    (void*)AudioActor_4_tryHoldSound_u32_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701C9C,
    (void*)AudioActor_4_tryHoldSound_u3l_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701D84,
    (void*)AudioActor_4_tryHoldSound_str_handleId_,
    (void*)AudioActor_4_tryPrepareSound_80702014,
    (void*)AudioActor_4_tryStopAndPrepareSound_807021EC,
    (void*)AudioActor_4_tryPrepareSound_807020A0,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702280,
    (void*)AudioActor_4_tryPrepareSound_8070212C,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702314,
    0,
    0,
    (void*)AudioLinkedRaceActor_link,
    (void*)AudioLinkedRaceActor_unlink,
    0,
    (void*)AudioRaceActor_getPosition_80702668,
    (void*)AudioRaceActor_reset,
    (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650,
    (void*)AudioRaceActor_disableCondition,
    (void*)AudioRaceActor_updateUserParam3_80702640,
    (void*)AudioLinkedRaceActor_setSoundParams,
    (void*)AudioRaceActor_startSoundLimited_80702638,
    (void*)AudioRaceActor_holdSoundLimited_80702630,
    (void*)AudioRaceActor_stopAllSound_80702628,
    (void*)AudioRaceActor_startNewSoundLimited_80702620,
    (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398,
    (void*)AudioRaceActor_stopSound,
    (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600,
    (void*)AudioRaceActor_holdSound_807025E8,
    (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioSimpleRaceActor_setupBRASD_thunk,
    (void*)AudioSimpleRaceActor_updateBRASDFrame_thunk,
    (void*)AudioRaceActor_startSoundLimited_80700D4C,
    (void*)AudioRaceActor_startNewSoundLimited_807013A8,
    (void*)AudioRaceActor_holdSoundLimited_807014E8,
    (void*)AudioRaceActor_stopAllSound_807016FC,
    (void*)AudioRaceActor_startSound_80701154,
    (void*)AudioRaceActor_startSound_807011E0,
    (void*)fn_1_1F0EC0,
    (void*)AudioRaceActor_holdSound_80701300,
    (void*)AudioKartActor_reset,
    (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768,
    (void*)AudioRaceActor_updateUserParam2_8070177C,
    (void*)AudioRaceActor_disableConditional,
    (void*)AudioRaceActor_updateUserParam3_80700BBC,
    (void*)AudioSimpleRaceActor_setupBRASD,
    (void*)AudioSimpleRaceActor_updateBRASDFrame,
};
}
