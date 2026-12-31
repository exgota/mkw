#include "sound/LinkedRaceActor.hpp"

using Audio::LinkedRaceActor;

namespace {
struct AudioManager {
    u8 unk00[0x100];
    void* archive;
    u8 unk104[0x7a0];
    u8 suspended, muted;
};
struct RaceManager {
    u8 unk00[0x70];
    bool paused;
    u8 unk71[7];
    u8 actors[12];
};
struct ArchivePlayer { u8 unk00[8]; int state; };
struct SoundInfo { u8 unk00[12]; int priority; u8 unk10[0x18]; };
}
extern "C" {
extern void* lbl_1_data_15450[];
extern u16 lbl_1_bss_4FC0;
extern void* lbl_1_bss_4FB0;
extern void* lbl_1_bss_4C38;
extern RaceManager* lbl_1_bss_5118;
extern AudioManager* sInstance__Q25Audio7Manager;
extern ArchivePlayer* sInstance__Q25Audio14RaceRSARPlayer;
void __dl__FPv(void*);
void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void*,void*);
void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void*,void*);
void requestLoad__Q25Audio18GroupBankRequesterFUs(void*, u16);
void ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(void*, u32, SoundInfo*);
void* getPos__Q24Kart15KartObjectProxyCFv(void*);
void AudioEngine3D_setCurSound(void*, void*);

LinkedRaceActor* __ct__Q25Audio15LinkedRaceActorFv(LinkedRaceActor* self) {
    *(void**)self = lbl_1_data_15450;
    self->mSubject = 0;
    self->mObjectId = 0xffff;
    self->mIsUnlinked = false;
    self->mIsLinked = false;
    self->mActorType = 8;
    self->_1c = false;
    self->mIsDisabled = false;
    self->mActorIdx = lbl_1_bss_4FC0;
    ++lbl_1_bss_4FC0;
    return self;
}

LinkedRaceActor* AudioLinkedRaceActor_destroy(LinkedRaceActor* self, int freeMemory) {
    if (self) {
        self->mSubject = 0;
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void AudioLinkedRaceActor_link(LinkedRaceActor* self, void* subject, u16 id) {
    if (self->mIsLinked) return;
    List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(lbl_1_bss_5118->actors, self);
    self->mSubject = subject;
    self->mObjectId = id;
    self->mIsUnlinked = false;
    self->mIsLinked = true;
    self->disableConditional();
    self->updateUserParam3();
    if (self->mActorType <= 2)
        requestLoad__Q25Audio18GroupBankRequesterFUs(lbl_1_bss_4FB0, self->mObjectId);
}

void AudioLinkedRaceActor_unlink(LinkedRaceActor* self) {
    if (self->mIsUnlinked) return;
    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(lbl_1_bss_5118->actors, self);
    self->mSubject = 0;
    self->mIsUnlinked = true;
}

bool fn_1_1F2474() {
    if (lbl_1_bss_5118) return lbl_1_bss_5118->paused;
    return false;
}

int fn_1_1F2494(LinkedRaceActor*, u32 id, const u32* ids, int count) {
    void* archive = sInstance__Q25Audio7Manager->archive;
    SoundInfo info;
    ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(archive, id, &info);
    int priority = info.priority;
    int slot = 0;
    int lowest = 127;
    for (int i = 0; i < count; ++i) {
        ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(archive, ids[i], &info);
        if (info.priority < lowest) {
            slot = i;
            lowest = info.priority;
        }
    }
    return priority > lowest ? slot : -1;
}

bool AudioLinkedRaceActor_cannotPlaySounds(LinkedRaceActor*) {
    if (sInstance__Q25Audio7Manager->suspended == 1) return true;
    if (sInstance__Q25Audio7Manager->muted == 1) return true;
    if (fn_1_1F2474()) return true;
    u32 state = sInstance__Q25Audio14RaceRSARPlayer->state;
    if ((int)state >= 3 && (int)state <= 4) return true;
    return false;
}
void fn_1_1F25B8(LinkedRaceActor*) {}
void AudioLinkedRaceActor_toggle(LinkedRaceActor* self, bool disabled) {
    if (!disabled && (u8)self->mIsDisabled == 1) self->reset();
    self->mIsDisabled = disabled;
}
void* AudioLinkedRaceActor_getKartPosition(LinkedRaceActor* self) {
    return getPos__Q24Kart15KartObjectProxyCFv(self->mSubject);
}
void* AudioLinkedRaceActor_getObjectPosition(LinkedRaceActor* self) {
    return (u8*)self->mSubject + 0x30;
}
void AudioLinkedRaceActor_setSoundParams(LinkedRaceActor*, void*, void* sound) {
    AudioEngine3D_setCurSound(lbl_1_bss_4C38, sound);
}
void AudioRaceActor_startSound_807013A0();
void AudioRaceActor_holdSound_80701398();
void AudioRaceActor_stopSound();
void* lbl_1_data_15450[] = {
    0, 0, (void*)AudioLinkedRaceActor_link, (void*)AudioLinkedRaceActor_unlink, 0, 0, (void*)fn_1_1F25B8, 0,
    0, 0, 0, (void*)AudioLinkedRaceActor_setSoundParams, 0, 0, 0, 0,
    (void*)AudioRaceActor_startSound_807013A0, (void*)AudioRaceActor_holdSound_80701398, (void*)AudioRaceActor_stopSound, 0, 0, 0, 0, 0, 0, 0
};
}
