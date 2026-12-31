#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

namespace {
struct CompWrap {
    u8 _0;
    u8 _pad[3];
    u8* ptr;
    u8 _8[0x14];
    CompWrap() : _0(0), ptr(0) {}
};

struct SectionInfo {
    s32 sectionId;
};

struct SectionMgr {
    SectionInfo* currentSection;
    inline bool isDemo() const {
        if (currentSection->sectionId >= 0x32 && currentSection->sectionId <= 0x34) {
            return true;
        }
        return false;
    }
};

struct RaceRSARPlayer {
    u8 _0[0x10];
    u32 sectionId;
};

struct RaceInfo {
    u8 _0[0x10];
    u32 courseId;
    u8 _14[0x2C];
    s32 state;
    u8 _44[8];
    u8 playerCount;
};

struct SoundTriggerMgr {
    void* vtable;
    u8 disposer[12];
    bool active;
    u8 count;
    s8 variant[4];
};
} // namespace

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern void* sInstance__Q25Audio12SinglePlayer;
extern void* lbl_1_bss_4C4C;
extern void* lbl_1_bss_4C50;
extern RaceInfo* lbl_1_bss_5118;
extern RaceRSARPlayer* sInstance__Q25Audio14RaceRSARPlayer;
extern void* lbl_1_bss_51C0;
extern SoundTriggerMgr* lbl_1_bss_51C8;
extern void* ptr_Nwc24Manager__6System;
extern void* spInstance__12RaceAmbience;

void __ct__Q23EGG8DisposerFv(void*);
void __dt__Q23EGG8DisposerFv(void*, int);
SoundTriggerMgr* __nw__FUl(u32);
void __dl__FPv(void*);
s32 func_80632080__Q22UI7SectionFQ22UI9SectionId(u32);
void prepareSound__Q25Audio12SinglePlayerFUlb(void*, u32, bool);
void SinglePlayer_playPreparedSound(void*, u32);
void stopSound__Q25Audio12SinglePlayerFl(void*, s32);
void fn_1_1E9AC4(void*, u32, u32, f32);
void AudioStreamsMgr_changeStream(void*, u32, u32);
void AudioRaceAmbienceMgr_playAmbience(void*, u32, u8);
void AudioRaceAmbienceMgr_setAmbienceVolume(void*, u32, u32, u8, f32);
void* fn_1_1ED62C(void*, u32, u8);
void AudioManager_writeSeqVariable(void*, u32, u32);
void AudioEchoMgr_setEcho(void*, u8, u32, f32);
void getCompetitionWrapper(void*, CompWrap*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(void*);
void playSound__12RaceAmbienceFUl(void*, u32);

SoundTriggerMgr* AudioSoundTriggerMgr_disposer__dt(SoundTriggerMgr*, int) __attribute__((never_inline));
void AudioSoundTriggerMgr_destroyInstance() __attribute__((never_inline));
SoundTriggerMgr* AudioSoundTriggerMgr_destroy(SoundTriggerMgr*, int) __attribute__((never_inline));
void AudioSoundTriggerMgr_applyTrigger(SoundTriggerMgr*, s8, s8, void*) __attribute__((never_inline));

extern void* lbl_1_data_16848[];
}

namespace {
template <int depth> inline void destroyInstance() {
    SoundTriggerMgr* instance = lbl_1_bss_51C8;
    if (instance) {
        lbl_1_bss_51C8 = 0;
        if (instance) {
            if (instance) {
                instance->vtable = lbl_1_data_16848;
                destroyInstance<(depth > 0 ? depth - 1 : depth + 1)>();
                __dt__Q23EGG8DisposerFv(instance, 0);
            }
            __dl__FPv(instance);
        }
    }
}
template <> inline void destroyInstance<0>() { AudioSoundTriggerMgr_destroyInstance(); }
template <> inline void destroyInstance<-1>() {
    SoundTriggerMgr* instance = lbl_1_bss_51C8;
    if (instance) {
        lbl_1_bss_51C8 = 0;
        AudioSoundTriggerMgr_destroy(instance, 1);
    }
}

inline bool isDemoSection() {
    u32 id = sInstance__Q25Audio14RaceRSARPlayer->sectionId;
    return (u32)(id - 0x32) <= 2u;
}

inline bool isSectionMgrDemo() {
    return sInstance__Q22UI10SectionMgr->isDemo();
}

inline void initVariant(SoundTriggerMgr* self, s8 variant) {
    if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
         System::RaceConfig::Settings::MODE_FLAG_COMPETITION) != 0) {
        CompWrap w;
        getCompetitionWrapper(ptr_Nwc24Manager__6System, &w);
        u16 val = *(u16*)(w.ptr + 0x24);
        if (val != 0) {
            variant = (s8)(val - 1);
        }
    }
    for (s32 i = 0; i < self->count; i++) {
        AudioSoundTriggerMgr_applyTrigger(self, variant, (s8)i, 0);
    }
}
} // namespace

extern "C" {

// 0x807182e8 | Audio::SoundTriggerMgr::Disposer__dt
SoundTriggerMgr* AudioSoundTriggerMgr_disposer__dt(SoundTriggerMgr* self, int freeMemory) {
    if (self) {
        self->vtable = lbl_1_data_16848;
        destroyInstance<4>();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (freeMemory > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x80718414 | Audio::SoundTriggerMgr::CreateInstance
SoundTriggerMgr* AudioSoundTriggerMgr_createInstance() {
    if (!lbl_1_bss_51C8) {
        SoundTriggerMgr* self = __nw__FUl(sizeof(SoundTriggerMgr));
        if (self) {
            __ct__Q23EGG8DisposerFv(self);
            self->vtable = lbl_1_data_16848;
            s8 m1 = -1;
            self->active = false;
            self->variant[0] = m1;
            self->variant[1] = m1;
            self->variant[2] = m1;
            self->variant[3] = m1;
        }
        lbl_1_bss_51C8 = self;
    }
    return lbl_1_bss_51C8;
}

// 0x80718498 | Audio::SoundTriggerMgr::DestroyInstance
void AudioSoundTriggerMgr_destroyInstance() {
    destroyInstance<-3>();
}

// 0x8071854c | Audio::SoundTriggerMgr::__ct
SoundTriggerMgr* AudioSoundTriggerMgr_construct(SoundTriggerMgr* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->vtable = lbl_1_data_16848;
    s8 m1 = -1;
    self->active = false;
    self->variant[0] = m1;
    self->variant[1] = m1;
    self->variant[2] = m1;
    self->variant[3] = m1;
    return self;
}

// 0x807185a4 | Audio::SoundTriggerMgr::__dt
SoundTriggerMgr* AudioSoundTriggerMgr_destroy(SoundTriggerMgr* self, int freeMemory) {
    if (self) {
        if (self) {
            self->vtable = lbl_1_data_16848;
            SoundTriggerMgr* instance = lbl_1_bss_51C8;
            if (instance) {
                lbl_1_bss_51C8 = 0;
                if (instance) {
                    AudioSoundTriggerMgr_disposer__dt(instance, -1);
                    __dl__FPv(instance);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (freeMemory > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x80718648 | Audio::SoundTriggerMgr::Init
void AudioSoundTriggerMgr_init(SoundTriggerMgr* self) {
    self->active = true;
    self->count = lbl_1_bss_5118->playerCount;
    switch (lbl_1_bss_5118->courseId) {
        case 8:
        case 58:
            initVariant(self, 2);
            break;
        case 1:
        case 2:
            initVariant(self, 0);
            break;
        case 4:
            initVariant(self, 7);
            break;
        case 0:
            initVariant(self, 0);
            break;
        case 5:
            initVariant(self, 5);
            break;
        case 6:
            initVariant(self, 2);
            break;
        case 3:
        case 7:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
            initVariant(self, 0);
            break;
        case 12:
            initVariant(self, 7);
            break;
        case 24:
        case 25:
        case 27:
        case 30:
        case 31:
            initVariant(self, 0);
            break;
        case 26:
            initVariant(self, 1);
            break;
        case 29:
            initVariant(self, 1);
            break;
        case 16:
        case 17:
        case 18:
        case 28:
            initVariant(self, 0);
            break;
        case 19:
            initVariant(self, 1);
            break;
        case 20:
            initVariant(self, 0);
            break;
        case 23:
            initVariant(self, 3);
            break;
        case 21:
        case 22:
            initVariant(self, 0);
            break;
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
            initVariant(self, 0);
            break;
        default:
            break;
    }
}

// 0x80718ef8 | Audio::SoundTriggerMgr::IsAPlayerOnVariant
bool AudioSoundTriggerMgr_isAPlayerOnVariant(SoundTriggerMgr* self, s8 target) {
    for (s32 i = 0; i < self->count; i++) {
        if (self->variant[i] == target) {
            return true;
        }
    }
    return false;
}

// 0x80718f3c | Audio::SoundTriggerMgr::Shutdown
void AudioSoundTriggerMgr_Shutdown(SoundTriggerMgr* self) {
    self->active = false;
}

// 0x80718f48 | Audio::SoundTriggerMgr::Update
void AudioSoundTriggerMgr_update(SoundTriggerMgr* self) {
    if (self->active) {
        if (func_80632080__Q22UI7SectionFQ22UI9SectionId(sInstance__Q25Audio14RaceRSARPlayer->sectionId) != 2) {
            return;
        }
    }
}

// 0x80718f84 | Audio::SoundTriggerMgr::IsPlayerAheadOfOtherLocal
bool AudioSoundTriggerMgr_isPlayerAheadOfOtherLocal(SoundTriggerMgr* self, s8 playerIdx) {
    u8 positions[4];
    u8 playerPos;
    for (u8 i = 0; i < self->count; i++) {
        u8 hudId = System::RaceConfig::spInstance->getHudPlayerId(i);
        positions[i] = System::RaceManager::spInstance->players[hudId]->position;
        if (i == playerIdx) {
            playerPos = positions[i];
        }
    }
    for (u8 i = 0; i < self->count; i++) {
        if (positions[i] < playerPos) {
            return false;
        }
    }
    return true;
}

// 0x80719044 | Audio::SoundTriggerMgr::ApplyTrigger
void AudioSoundTriggerMgr_applyTrigger(SoundTriggerMgr* self, s8 variant, s8 playerIdx, void* kartProxy) {
    if (kartProxy != 0) {
        u8 pid = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kartProxy);
        if ((System::RaceManager::spInstance->players[pid]->flags & System::FINISHED) != 0) {
            return;
        }
    }
    s32 state = lbl_1_bss_5118->state;
    if (!(3 <= state && state <= 6) && state != 1) {
        return;
    }
    if (variant != self->variant[playerIdx]) {
        bool ahead = AudioSoundTriggerMgr_isPlayerAheadOfOtherLocal(self, playerIdx);
        switch (lbl_1_bss_5118->courseId) {
        case 8:
        case 58:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    break;
                case 1:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.2f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == -1 || self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.4f);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.8f);
                    break;
            }
            break;
        case 2:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 1.0f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x299, (u8)playerIdx);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 0.7f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x299, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x298, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0x3C, (u8)playerIdx, 0.6f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.15f);
                    break;
                case 2:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 0.6f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x299, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x298, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0x3C, (u8)playerIdx, 0.8f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.3f);
                    break;
                case 3:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 0.5f);
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x298, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x298, 0x3C, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.4f);
                    break;
            }
            break;
        case 4:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A3, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A3, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A3, 0, (u8)playerIdx, 0.01f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A3, 0x78, (u8)playerIdx, 0.5f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 2:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A3, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 3:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0xB4);
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A4, (u8)playerIdx);
                    if (self->variant[playerIdx] == 2) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0x78, (u8)playerIdx, 0.2f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 4:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x3C);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A4, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0, (u8)playerIdx, 0.2f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0x78, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 5:
                    if (ahead && !isDemoSection()) {
                        if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
                             System::RaceConfig::Settings::MODE_FLAG_COMPETITION) == 0) {
                            u8 pid = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kartProxy);
                            s32 lap = System::RaceManager::spInstance->players[pid]->maxLap;
                            stopSound__Q25Audio12SinglePlayerFl(sInstance__Q25Audio12SinglePlayer, 0);
                            SinglePlayer_playPreparedSound(sInstance__Q25Audio12SinglePlayer, 0x16);
                            if (lap == 1) {
                                prepareSound__Q25Audio12SinglePlayerFUlb(sInstance__Q25Audio12SinglePlayer, 0x7B, false);
                            }
                        } else {
                            if (ahead && !isDemoSection()) {
                                AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                            }
                        }
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A4, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.8f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 6:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 7:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    if (self->variant[playerIdx] == -1) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x96, (u8)playerIdx, 0.45f);
                    } else {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.6f);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
            }
            break;
        case 0:
            switch (variant) {
                case 0:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.0f);
                    break;
                case 1:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.08f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.15f);
                    break;
            }
            break;
        case 5:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A8, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.4f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 2:
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A8, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.7f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.2f);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 4:
                    if (self->variant[playerIdx] == 3 || self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2A8, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.8f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 5:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2A8, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
            }
            break;
        case 6:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    break;
                case 1:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.2f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == -1 || self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.4f);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.8f);
                    break;
            }
            break;
        case 7:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x78);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.07f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 3:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.23f);
                    break;
            }
            break;
        case 15:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x5A);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x5A);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.23f);
                    break;
                case 3:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x5A);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2C5, 0x5A, (u8)playerIdx, 0.0f);
                    if (self->variant[playerIdx] == 6 || self->variant[playerIdx] == 5 || self->variant[playerIdx] == 0) {
                        fn_1_1ED62C(spInstance__12RaceAmbience, 0x2C4, (u8)playerIdx);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 4:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2C5, (u8)playerIdx);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
                case 5:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    if (self->variant[playerIdx] == 3) {
                        fn_1_1ED62C(spInstance__12RaceAmbience, 0x2C4, (u8)playerIdx);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
                case 6:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 2, 0x5A);
                    }
                    break;
            }
            break;
        case 9:
            switch (variant) {
                case 0:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
            }
            break;
        case 14:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2CE, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (self->variant[playerIdx] == 0) {
                        if (ahead && !isDemoSection()) {
                            AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x78);
                        }
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2CE, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2CE, 0, (u8)playerIdx, 0.01f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2CE, 0x78, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.1f);
                    break;
                case 2:
                    if (self->variant[playerIdx] == 0) {
                        if (ahead && !isDemoSection()) {
                            AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x78);
                        }
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2CE, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.2f);
                    break;
                case 3:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
            }
            break;
        case 3:
            switch (variant) {
                case 0:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.2f);
                    break;
                case 3:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.2f);
                    break;
            }
            break;
        case 10:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x3C);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x3C);
                    }
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2DD, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 0.4f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2DD, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 0.7f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2DD, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 4:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2DD, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 0.5f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 5:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2DD, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2DD, 0x78, (u8)playerIdx, 0.2f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
            }
            break;
        case 11:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2E6, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.2f);
                    break;
                case 3:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
                case 4:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2E6, (u8)playerIdx);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
            }
            break;
        case 12:
            switch (variant) {
                case 0:
                    if (self->variant[playerIdx] == 5 && ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    if (self->variant[playerIdx] == 7) {
                        fn_1_1ED62C(spInstance__12RaceAmbience, 0x2E9, (u8)playerIdx);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
                case 2:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 2, 0x1E);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.4f);
                    break;
                case 3:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 4:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 1, 0x78);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.3f);
                    break;
                case 5:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.2f);
                    break;
                case 6:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.1f);
                    break;
                case 7:
                    if (ahead && !isDemoSection()) {
                        AudioStreamsMgr_changeStream(lbl_1_bss_4C50, 0, 0x78);
                    }
                    break;
            }
            break;
        case 13:
            if (isDemoSection()) {
                switch (variant) {
                    case 0:
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0x3C, (u8)playerIdx, 0.0f);
                        break;
                    case 6:
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2FC, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0, (u8)playerIdx, 0.01f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0x1E, (u8)playerIdx, 1.0f);
                        break;
                }
            } else {
                switch (variant) {
                    case 0:
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0x3C, (u8)playerIdx, 0.0f);
                        break;
                    case 1:
                        AudioManager_writeSeqVariable(fn_1_1ED62C(spInstance__12RaceAmbience, 0x2F7, (u8)playerIdx), 0, 0);
                        break;
                    case 2:
                        AudioManager_writeSeqVariable(fn_1_1ED62C(spInstance__12RaceAmbience, 0x2F7, (u8)playerIdx), 2, 0);
                        break;
                    case 3:
                        AudioManager_writeSeqVariable(fn_1_1ED62C(spInstance__12RaceAmbience, 0x2F7, (u8)playerIdx), 4, 0);
                        break;
                    case 4:
                        AudioManager_writeSeqVariable(fn_1_1ED62C(spInstance__12RaceAmbience, 0x2F7, (u8)playerIdx), 6, 0);
                        break;
                    case 5:
                        AudioManager_writeSeqVariable(fn_1_1ED62C(spInstance__12RaceAmbience, 0x2F7, (u8)playerIdx), 8, 0);
                        break;
                    case 6:
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x2FC, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0, (u8)playerIdx, 0.01f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x2FC, 0x1E, (u8)playerIdx, 1.0f);
                        break;
                }
            }
            break;
        case 30:
            if (variant == 0 && playerIdx == 0 && self->variant[playerIdx] == -1) {
                u32 soundId = 0x339;
                if (isSectionMgrDemo()) {
                    soundId = 0x33A;
                }
                playSound__12RaceAmbienceFUl(spInstance__12RaceAmbience, soundId);
            }
            break;
        case 31:
            if (variant == 0) {
                if (self->variant[playerIdx] == -1) {
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x327, (u8)playerIdx);
                }
            }
            break;
        case 27:
            switch (variant) {
                case 0:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 1.0f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x34F, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 0.6f);
                    }
                    if (self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x34F, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x34F, 0, (u8)playerIdx, 0.6f);
                    } else {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x34F, 0x3C, (u8)playerIdx, 0.5f);
                    }
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.08f);
                    break;
                case 2:
                    if (ahead && !isDemoSection()) {
                        fn_1_1E9AC4(lbl_1_bss_4C4C, 0, 0x3C, 0.3f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x34F, 0x3C, (u8)playerIdx, 0.8f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
            }
            break;
        case 26:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.0f);
                    break;
                case 1:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x224, (u8)playerIdx);
                    if (self->variant[playerIdx] == -1 || self->variant[playerIdx] == 0) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x3C, (u8)playerIdx, 0.3f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x224, 0x78, (u8)playerIdx, 0.4f);
                    break;
                case 3:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.16f);
                    break;
            }
            break;
        case 28:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x35C, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0, (u8)playerIdx, 0.01f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0x78, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.0f);
                    break;
                case 1:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.0f);
                    break;
                case 2:
                    fn_1_1ED62C(spInstance__12RaceAmbience, 0x35B, (u8)playerIdx);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.1f);
                    break;
                case 4:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.15f);
                    break;
                case 5:
                    if (self->variant[playerIdx] != 6) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x35C, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0x1E, (u8)playerIdx, 0.6f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.15f);
                    break;
                case 6:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x35C, 0x1E, (u8)playerIdx, 1.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.2f);
                    break;
            }
            break;
        case 29:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.0f);
                    break;
                case 1:
                    if (self->variant[playerIdx] != 2) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x1EE, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x3C, (u8)playerIdx, 0.3f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x3C, 0.0f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x3C, (u8)playerIdx, 0.7f);
                    break;
                case 3:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x78, (u8)playerIdx, 0.0f);
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x78, 0.15f);
                    break;
            }
            break;
        case 18:
            if (variant == 0 && playerIdx == 0 && self->variant[playerIdx] == -1) {
                u32 soundId = 0x368;
                if (isSectionMgrDemo()) {
                    soundId = 0x369;
                }
                playSound__12RaceAmbienceFUl(spInstance__12RaceAmbience, soundId);
            }
            break;
        case 17:
            switch (variant) {
                case 0:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.0f);
                    break;
                case 1:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.06f);
                    break;
                case 2:
                    AudioEchoMgr_setEcho(lbl_1_bss_51C0, (u8)playerIdx, 0x1E, 0.12f);
                    break;
            }
            break;
        case 19:
            switch (variant) {
                case 0:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x377, 0x78, (u8)playerIdx, 0.0f);
                    break;
                case 1:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x377, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x1EE, (u8)playerIdx);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0, (u8)playerIdx, 0.01f);
                    if (self->variant[playerIdx] == -1) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x78, (u8)playerIdx, 0.4f);
                    } else {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x3C, (u8)playerIdx, 0.5f);
                    }
                    break;
                case 2:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1EE, 0x3C, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x377, (u8)playerIdx);
                    break;
            }
            break;
        case 20:
            if (variant == 0) {
                if (self->variant[playerIdx] == -1) {
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x37A, (u8)playerIdx);
                }
            }
            break;
        case 22:
            if (variant == 0) {
                if (self->variant[playerIdx] == -1) {
                    AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x38B, (u8)playerIdx);
                }
            }
            break;
        case 23:
            switch (variant) {
                case 0:
                case 7:
                    if (self->variant[playerIdx] == 1) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x3C, (u8)playerIdx, 0.1f);
                    } else {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x78, (u8)playerIdx, 0.0f);
                    }
                    break;
                case 1:
                    if ((s32)self->variant[playerIdx] == 4 || (s32)self->variant[playerIdx] == 5) {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x382, 0x78, (u8)playerIdx, 0.0f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x383, 0x78, (u8)playerIdx, 0.0f);
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x1E5, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0, (u8)playerIdx, 0.01f);
                    }
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x3C, (u8)playerIdx, 0.2f);
                    break;
                case 2:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x3C, (u8)playerIdx, 0.4f);
                    break;
                case 3:
                    if (self->variant[playerIdx] == -1) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x1E5, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0, (u8)playerIdx, 0.01f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0xF0, (u8)playerIdx, 0.4f);
                    } else {
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x3C, (u8)playerIdx, 0.7f);
                    }
                    break;
                case 4:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x382, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x383, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x78, (u8)playerIdx, 0.0f);
                    if (self->variant[playerIdx] == 5) {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x382, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x382, 0, (u8)playerIdx, 0.01f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x382, 0x3C, (u8)playerIdx, 1.0f);
                    } else {
                        AudioRaceAmbienceMgr_playAmbience(spInstance__12RaceAmbience, 0x383, (u8)playerIdx);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x383, 0, (u8)playerIdx, 0.01f);
                        AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x383, 0x3C, (u8)playerIdx, 1.0f);
                    }
                    break;
                case 5:
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x382, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x383, 0x78, (u8)playerIdx, 0.0f);
                    AudioRaceAmbienceMgr_setAmbienceVolume(spInstance__12RaceAmbience, 0x1E5, 0x78, (u8)playerIdx, 0.0f);
                    break;
            }
            break;
        case 35:
            if (variant == 0 && playerIdx == 0 && self->variant[playerIdx] == -1) {
                playSound__12RaceAmbienceFUl(spInstance__12RaceAmbience, 0x30C);
            }
            break;
            default:
                break;
        }
    }
    self->variant[playerIdx] = variant;
}

void* lbl_1_data_16848[] = {0, 0, (void*)AudioSoundTriggerMgr_disposer__dt, 0};

} // extern "C"
