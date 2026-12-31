#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
extern "C" u8 lbl_1_bss_4C40[];
extern "C" u8 lbl_1_bss_5118[];
extern "C" u8 sInstance__Q25Audio7Manager[];
extern "C" u8 spInstance__Q24Kart17KartObjectManager[];
extern "C" u8 sInstance__Q25Audio14RaceRSARPlayer[];

extern "C" void* __dl__FPv(void* p);
extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void* handle);
extern "C" u32 getObject__Q24Kart17KartObjectManagerFl(void* self, s32 id);
extern "C" u32 kartSnd__Q24Kart15KartObjectProxyFv(u32 self);
extern "C" void BasicSound_SetPan(u32 sound, f32 pan);
extern "C" void BasicSound_SetVolume(u32 sound, u32 frames, f32 volume);
extern "C" void SeqSoundHandle_construct(void* self, void* handle);
extern "C" void SeqSound_SetTempoRatio(u32 sound, f32 tempo);
extern "C" void SeqSoundHandle_DetachSound(void* self);
extern "C" u32 WPADGetSpeakerVolume(void* self);
extern "C" void AudioRSARPlayer_outputSoundToWiimotes(u32* handle, u32 value);

struct SoundStarter {
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03();
    virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42();
    virtual int startSound(void* handle, u32 soundId);
};

// 0x806f7698 (0x94) | Audio::ItemWarning::GetPan
extern "C" f32 AudioItemWarning_getPan(s32 mode, f32 pan) {
    u8* item = *(u8**)lbl_1_bss_4C40;
    f32 out = 0.0f;
    if (*(s8*)(item + 0x10) == 1) {
        if (pan >= 300.0f) {
            out = 0.8f;
        } else if (pan <= -300.0f) {
            out = -0.8f;
        } else {
            out = 0.0026666666f * pan;
        }
    } else {
        if (mode == 0) goto A;
        if (mode == 2) goto A;
        if (mode == 1) goto B;
        if (mode == 3) goto B;
        goto END;
    A:
        out = -0.8f;
        goto END;
    B:
        out = 0.8f;
    END:
        ;
    }
    return out;
}

namespace Audio {
struct SoundHandle {
  void* mSound;
  SoundHandle() : mSound(nullptr) {}
};
class ItemWarning {
public:
  ItemWarning();
  s8 unk_00;
  void* unk_04;
  SoundHandle soundHandle;
};
// 0x806f772c (0x14) | Audio::ItemWarning::__ct
ItemWarning::ItemWarning() : unk_00(-1) {}
} // namespace Audio

// 0x806f7740 (0x40)
extern "C" void* fn_1_1E738C(u8* self, s32 flag) {
    if (self != 0 && flag > 0)
        __dl__FPv(self);
    return self;
}

// 0x806f7780 (0x54)
extern "C" void* fn_1_1E73CC(u8* self, s32 flag) {
    if (self != 0) {
        DetachSound__Q34nw4r3snd11SoundHandleFv(self);
        if (flag > 0)
            __dl__FPv(self);
    }
    return self;
}

// 0x806f77d4 (0x54) | Audio::ItemWarning::Init
extern "C" u32 AudioItemWarning_init(u8* self, u8 arg1) {
    *(u8*)self = arg1;
    s8 hudId = System::RaceConfig::spInstance->getHudPlayerId(arg1);
    u8* kartMgr = *(u8**)spInstance__Q24Kart17KartObjectManager;
    u32 obj = getObject__Q24Kart17KartObjectManagerFl(kartMgr, hudId);
    u32 snd = kartSnd__Q24Kart15KartObjectProxyFv(obj);
    *(u32*)(self + 4) = snd;
    return snd;
}

enum PauseState { RACE_RUNNING, RACE_PAUSED };

// 0x806f7828 | Audio::ItemWarningMgr::PlayTargetedWarning
extern "C" void AudioItemWarningMgr_playTargetedWarning(u8* self, f32 dist) {
    u8* race = *(u8**)lbl_1_bss_5118;
    PauseState pause = (PauseState)(race != 0 ? race[0x70] : RACE_RUNNING);
    if (pause != RACE_RUNNING) return;
    if (*(s8*)self < 0) return;

    s8 hudId = System::RaceConfig::spInstance->getHudPlayerId(*(u8*)self);
    System::RaceManagerPlayer* player = System::RaceManager::spInstance->players[(u8)hudId];
    if ((player->flags & System::FINISHED) != 0) return;
    if (*(s32*)(*(u8**)sInstance__Q25Audio14RaceRSARPlayer + 8) >= 3) return;
    if (dist > 6000.0f || dist < 0.0f) return;

    if (((SoundStarter*)*(void**)sInstance__Q25Audio7Manager)->startSound(self + 8, 0x118) == 0) return;

    f32 pan;
    u8 playerId = *(u8*)self;
    u8 count = (*(u8**)lbl_1_bss_4C40)[0x10];
    if (count <= 1) {
        pan = 0.0f;
    } else {
        switch (playerId) {
        case 0:
        case 2:
            pan = -0.8f;
            break;
        case 1:
        case 3:
            pan = 0.8f;
            break;
        default:
            pan = 0.0f;
            break;
        }
    }

    f32 t = (6000.0f - dist) / 6000.0f;
    f32 volume = 0.2f + 0.8f * t;
    f32 tempo = 1.0f + 0.6f * t;

    u32 sound = *(u32*)(self + 8);
    if (sound != 0) BasicSound_SetPan(sound, pan);
    sound = *(u32*)(self + 8);
    if (sound != 0) BasicSound_SetVolume(sound, 0, volume);

    u32 seq;
    SeqSoundHandle_construct(&seq, self + 8);
    if (seq != 0) SeqSound_SetTempoRatio(seq, tempo);

    if (*(u32*)(self + 8) != 0) {
        u8* kart = *(u8**)(self + 4);
        u32 speaker = *(u32*)(kart + 0xF4);
        if (speaker != 0) {
            u32 vol = WPADGetSpeakerVolume(kart);
            if ((u8)vol > 0x1E)
                AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), speaker);
            else
                AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), speaker | 1);
        }
    }
    SeqSoundHandle_DetachSound(&seq);
}

// 0x806f7a54 (0x54)
extern "C" void* fn_1_1E76A0(u8* self, s32 flag) {
    if (self != 0) {
        SeqSoundHandle_DetachSound(self);
        if (flag > 0)
            __dl__FPv(self);
    }
    return self;
}

struct _BasicSound {
    u32 getId() const { return *(u32*)((u8*)this + 0x90); }
};
struct _SoundHandle {
    _BasicSound* mSound;
    bool isAttached() const { return mSound != 0; }
    u32 getId() const { return isAttached() ? mSound->getId() : (u32)-1; }
};

// 0x806f7a98 (0x238) | Audio::ItemWarningMgr::PlayApproachingWarning
extern "C" void AudioItemWarningMgr_playUntargetedWarning(u8* self, f32 x, f32 ratio) {
    u8* race = *(u8**)lbl_1_bss_5118;
    PauseState pause = (PauseState)(race != 0 ? race[0x70] : RACE_RUNNING);
    if (pause != RACE_RUNNING) return;
    if (*(s8*)self < 0) return;

    s8 hudId = System::RaceConfig::spInstance->getHudPlayerId(*(u8*)self);
    System::RaceManagerPlayer* player = System::RaceManager::spInstance->players[(u8)hudId];
    if ((player->flags & System::FINISHED) != 0) return;
    if (*(s32*)(*(u8**)sInstance__Q25Audio14RaceRSARPlayer + 8) >= 3) return;

    _SoundHandle* h = (_SoundHandle*)(self + 8);
    if (h->isAttached() && h->getId() == 0x118) return;

    if (((SoundStarter*)*(void**)sInstance__Q25Audio7Manager)->startSound(self + 8, 0x119) == 0) return;

    f32 pan = AudioItemWarning_getPan(*(u8*)self, x);
    f32 volume;
    if (ratio >= 1.6f) {
        volume = 1.0f;
    } else if (ratio < 0.0f) {
        volume = 0.2f;
    } else {
        volume = 0.2f + 0.5f * ratio;
    }

    if (*(u32*)(self + 8) != 0) BasicSound_SetPan(*(u32*)(self + 8), pan);
    if (*(u32*)(self + 8) != 0) BasicSound_SetVolume(*(u32*)(self + 8), 0, volume);

    f32 tempo;
    if (ratio >= 1.6f) {
        tempo = 2.0f;
    } else if (ratio < 0.0f) {
        tempo = 1.0f;
    } else {
        tempo = 1.0f + 0.625f * ratio;
    }

    u32 seq;
    SeqSoundHandle_construct(&seq, self + 8);
    if (seq != 0) SeqSound_SetTempoRatio(seq, tempo);

    if (*(u32*)(self + 8) != 0) {
        u8* kart = *(u8**)(self + 4);
        u32 speaker = *(u32*)(kart + 0xF4);
        if (speaker != 0) {
            u32 vol = WPADGetSpeakerVolume(kart);
            if ((u8)vol > 0x1E)
                AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), speaker);
            else
                AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), speaker | 1);
        }
    }
    SeqSoundHandle_DetachSound(&seq);
}

// 0x806f7ce0 (0x78) | Audio::ItemWarningMgr::PlayWarningOnWiimote
extern "C" void AudioItemWarningMgr_playWarningOnWiimote(u8* self) {
    if (*(u32*)(self + 8) == 0) return;
    u8* kart = *(u8**)(self + 4);
    u32 snd = *(u32*)(kart + 0xF4);
    if (snd == 0) return;
    u32 vol = WPADGetSpeakerVolume(kart);
    if ((u8)vol > 0x1E)
        AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), snd);
    else
        AudioRSARPlayer_outputSoundToWiimotes((u32*)(self + 8), snd | 1);
}
