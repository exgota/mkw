#include <rk_types.h>
#include <geo/MapObjManager.hpp>
#include <geo/Object.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>

namespace nw4r {
namespace snd {
namespace detail {

class BasicSound {
public:
    void Stop(int fadeFrames);

    u8 pad00[0x90];
    u32 mId;
};

} // namespace detail
} // namespace snd
} // namespace nw4r

struct AudioRaceInfo {
    u8 pad00[0x10];
    s32 courseId; // 0x10
    u8 pad14[0x2C];
    s32 state40;  // 0x40
};

struct RaceAmbience {
    u8 pad00[0x14];
    u8 unk14; // 0x14
};

extern "C" {
extern u32 lbl_1_bss_4FC4;
extern u32 lbl_1_bss_4FC8;
extern AudioRaceInfo* lbl_1_bss_5118;
extern void* lbl_1_bss_51C8;
extern RaceAmbience* spInstance__12RaceAmbience;
extern const f32 lbl_1_rodata_11F88[];
extern const f32 lbl_1_rodata_11F8C;

extern u32 AudioLinkedRaceActor_cannotPlaySounds(void* link);
extern s32 fn_1_1F2494(void* link, u32 soundId, u32* ids, s32 count);
extern void SoundStartable_detail_HoldSound(void* self, void* handle, u32 soundId, s32 arg);
extern void BasicSound_SetVolume(void* sound, f32 vol, s32 frames);
extern void BasicSound_SetPitch(void* sound, f32 pitch);
extern u32 AudioSoundTriggerMgr_isAPlayerOnVariant(void* obj, s32 idx);
extern void* AudioRaceActor_setupSound(void* self, void* a, u32 soundId, void* c, void* d);
extern bool AudioRaceAnimActor_startSound_80701140(void* self, u32 soundId);

struct SoundHandle {
    nw4r::snd::detail::BasicSound* sound;
    u32 id() const { return sound ? sound->mId : 0xffffffff; }
    bool isId(u32 target) const { return sound == 0 ? false : (id() == target); }
};

struct ObjAnimVt {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual void p43();
    virtual void p44();
    virtual void p45();
    virtual void p46();
    virtual void p47();
    virtual void p48();
    virtual void p49();
    virtual void p50();
    virtual void p51();
    virtual void p52();
    virtual void p53();
    virtual SoundHandle* startLimited(u32 soundId, f32 vol);
    virtual void startSound(u32 soundId, f32 vol);
    virtual void p56();
    virtual void p57();
    virtual void p58();
    virtual void p59();
    virtual void p60();
    virtual void p61();
    virtual void p62();
    virtual void p63();
    virtual void p64();
    virtual void p65();
    virtual void p66();
    virtual void p67();
    virtual void p68();
    virtual void p69();
    virtual void p70();
    virtual void p71();
    virtual void p72();
    virtual void p73();
    virtual void p74();
    virtual void vt134(s32 arg);
};

struct ObjectActorAnim {
    u8 pad00[0x60];
    u32 flags;
    u8 pad64[0x1C];
    SoundHandle handles[4];
    u32 handleCount;
    u8 link[4];
    Object* field98;
    u16 id;
    u8 pad9E[0x6];
    u16 unkA4;
    u8 padA6[0xB];
    u8 flagB1;
    u8 padB2[0x46];
    SoundHandle handleF8;
};

static inline SoundHandle* findHandle(SoundHandle* handles, u32 soundId) {
    SoundHandle* found = 0;
    for (int i = 0; i < 4; i++) {
        if (handles[i].sound && handles[i].id() == soundId) {
            found = &handles[i];
            break;
        }
    }
    return found;
}

void* AudioObjectActorAnim_holdSoundLimited(ObjectActorAnim* self, u32 soundId, f32 arg) {
    const f32* rodata = lbl_1_rodata_11F88;
    if (self->flagB1) {
        return 0;
    }
    if ((s32)self->id == 0xCD && soundId == 0x23B) {
        if ((s32)self->unkA4 % 3 != 0) {
            return 0;
        }
    }

    SoundHandle* handle = 0;
    if (AudioLinkedRaceActor_cannotPlaySounds(&self->link)) {
        handle = 0;
    } else {
        handle = findHandle(self->handles, soundId);
        if (handle == 0) {
            u32 ids[4];
            for (int i = 0; i < 4; i++) {
                if (self->handles[i].sound == 0) {
                    handle = &self->handles[i];
                    goto found_slot;
                }
                ids[i] = self->handles[i].id();
            }
            {
                s32 idx = fn_1_1F2494(&self->link, soundId, ids, 4);
                if (idx < 0) {
                    handle = 0;
                } else {
                    handle = &self->handles[idx];
                    if (handle->sound) {
                        handle->sound->Stop(0);
                    }
                }
            }
        }
    found_slot:
        if (handle) {
            SoundStartable_detail_HoldSound(self, handle, soundId, 0);
        } else {
            handle = 0;
        }
    }

    if (handle && (s32)self->id == 0x1A3) {
        if (arg < rodata[2]) {
            if (handle->sound) {
                BasicSound_SetVolume(handle->sound, rodata[0], 0);
            }
        } else if (findHandle(self->handles, 0x280)) {
            if (handle->sound) {
                BasicSound_SetVolume(handle->sound, rodata[3], 0);
            }
            if (handle->sound) {
                BasicSound_SetPitch(handle->sound, rodata[4]);
            }
        } else if (arg < rodata[5]) {
            if (handle->sound) {
                BasicSound_SetVolume(handle->sound, rodata[6], 0);
            }
            if (handle->sound) {
                BasicSound_SetPitch(handle->sound, rodata[7]);
            }
        } else if (arg >= rodata[5]) {
            if (handle->sound) {
                BasicSound_SetVolume(handle->sound, rodata[8], 0);
            }
            if (handle->sound) {
                BasicSound_SetPitch(handle->sound, rodata[9]);
            }
        }
    }
    return handle;
}

void* AudioObjectActorAnim_startNewSoundLimited(ObjectActorAnim* self, u32 soundId, f32 vol) {
    s32 id = self->id;
    if (id == 0xF0 || id == 0xF2) {
        UI::Section* section = UI::SectionMgr::sInstance->mCurSection;
        if (section->mSectionId == 0x2D) {
            AudioRaceInfo* race = lbl_1_bss_5118;
            if (race->courseId == 7) {
                if (soundId == 0x26C) {
                    return 0;
                }
            }
        }
    }

    SoundHandle* result = 0;
    if (AudioLinkedRaceActor_cannotPlaySounds(&self->link)) {
        result = 0;
    } else {
        SoundHandle* found = findHandle(self->handles, soundId);
        if (found == 0) {
            result = ((ObjAnimVt*)self)->startLimited(soundId, lbl_1_rodata_11F88[0]);
        }
    }

    if (result) {
        nw4r::snd::detail::BasicSound* sound = result->sound;
        if (sound) {
            id = self->id;
            if ((id == 0xF0 || id == 0xF2) && soundId == 0x271) {
                if (vol > lbl_1_rodata_11F8C) {
                    vol = lbl_1_rodata_11F8C;
                } else if (vol < lbl_1_rodata_11F88[0]) {
                    goto done;
                }
                if (sound) {
                    BasicSound_SetVolume(sound, vol, 0);
                }
            }
        }
    }
done:
    return result;
}

bool AudioObjectActorAnim_startSound(ObjectActorAnim* self, u32 soundId) {
    if (self->flagB1 && (s32)self->id != 0xF2 && (s32)self->id != 0x171) {
        return 0;
    }
    switch ((s32)self->id) {
    case 0xCD:
        if (soundId == 0x23E) {
            if ((s32)self->unkA4 % 3 != 1) {
                return 0;
            }
            if (self->handleF8.sound) {
                return 0;
            }
        }
        break;
    case 0x192:
        if (soundId == 0x26A && self->handleF8.sound) {
            switch (self->handleF8.id()) {
            case 0x269:
                ((ObjAnimVt*)self)->vt134(0);
                break;
            case 0x26A:
                return 0;
            }
        }
        break;
    case 0xF2:
        switch (soundId) {
        case 0x26F:
            if (self->handleF8.isId(soundId)) {
                return 0;
            }
            if (self->handleF8.isId(0x26E) || self->handleF8.isId(0x270)) {
                if (self->handleF8.sound) {
                    self->handleF8.sound->Stop(0);
                }
            }
            break;
        case 0x26E:
            if (self->handleF8.isId(soundId)) {
                return 0;
            }
            if (self->handleF8.isId(0x270)) {
                if (self->handleF8.sound) {
                    self->handleF8.sound->Stop(0);
                }
            }
            break;
        case 0x270:
            if (self->handleF8.isId(soundId)) {
                return 0;
            }
            break;
        case 0x272:
            if (self->handleF8.isId(soundId)) {
                return 0;
            }
            if (self->handleF8.sound) {
                self->handleF8.sound->Stop(0);
            }
            break;
        }
    case 0x193:
        if (soundId == 0x292 || soundId == 0x293) {
            if (findHandle(self->handles, soundId)) {
                return 0;
            }
        }
        break;
    }
    return AudioRaceAnimActor_startSound_80701140(self, soundId);
}

void* AudioObjectActorAnim_setupSound(ObjectActorAnim* self, void* arg1, u32 soundId, void* arg3, void* arg4) {
    const f32* rodata = lbl_1_rodata_11F88;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->link)) {
        return (void*)0x80;
    }
    if (self->flagB1) {
        s32 id = self->id;
        if (id != 0xF0 && id != 0xF2) {
            return (void*)0x80;
        }
    }

    s32 id = self->id;
    switch (id) {
    case 0xDB: {
        AudioRaceInfo* race = lbl_1_bss_5118;
        if (race->courseId != 0xC) {
            break;
        }
        void* obj = lbl_1_bss_51C8;
        if (AudioSoundTriggerMgr_isAPlayerOnVariant(obj, 3)) {
            break;
        }
        obj = lbl_1_bss_51C8;
        if (AudioSoundTriggerMgr_isAPlayerOnVariant(obj, 6)) {
            break;
        }
        return (void*)0x80;
    }
    case 0xF0: {
        UI::Section* section = UI::SectionMgr::sInstance->mCurSection;
        if (section->mSectionId != 0x2D) {
            break;
        }
        AudioRaceInfo* race = lbl_1_bss_5118;
        if (race->courseId != 7) {
            break;
        }
        if (soundId != 0x26B) {
            break;
        }
        return (void*)0x80;
    }
    case 0xF2: {
        UI::Section* section = UI::SectionMgr::sInstance->mCurSection;
        if (section->mSectionId != 0x2D) {
            break;
        }
        AudioRaceInfo* race = lbl_1_bss_5118;
        if (race->courseId != 7) {
            break;
        }
        if (soundId != 0x26B) {
            break;
        }
        if (id % 2 == 0) {
            ((ObjAnimVt*)self)->startSound(0x271, rodata[4]);
        } else {
            ((ObjAnimVt*)self)->startSound(0x271, rodata[1]);
        }
        return (void*)0x80;
    }
    case 0x171: {
        AudioRaceInfo* race = lbl_1_bss_5118;
        if (race->courseId != 0xC) {
            break;
        }
        if (race->state40 == 2) {
            RaceAmbience* amb = spInstance__12RaceAmbience;
            if (amb->unk14 == 2) {
                break;
            }
            return (void*)0x80;
        }
        void* obj = lbl_1_bss_51C8;
        if (AudioSoundTriggerMgr_isAPlayerOnVariant(obj, 4)) {
            break;
        }
        obj = lbl_1_bss_51C8;
        if (AudioSoundTriggerMgr_isAPlayerOnVariant(obj, 5)) {
            soundId++;
            break;
        }
        return (void*)0x80;
    }
    case 0x197: {
        if (soundId - 0x259 > 1) {
            break;
        }
        AudioRaceInfo* race = lbl_1_bss_5118;
        if (race->courseId != 0x10) {
            break;
        }
        s32 add = 2;
        f32 v = MapObjManager::getHeightAboveWater(self->field98->mPosition.y);
        if (v < rodata[10]) {
            add = 4;
        }
        soundId += add;
        break;
    }
    }
    return AudioRaceActor_setupSound(self, arg1, soundId, arg3, arg4);
}

void AudioObjectActorAnim_disableConditional(ObjectActorAnim* self) {
    u32 flags = self->flags;
    flags = (flags & ~0xFu) | lbl_1_bss_4FC4;
    self->flags = flags;
    s32 id = self->id;
    switch (id) {
    case 0xCB:
        self->flags = (flags & ~0xFu) | 4;
        break;
    case 0xDB:
        self->flags = (flags & ~0xFu) | 4;
        break;
    case 0xE2:
        self->flags = (flags & ~0xFu) | 3;
        break;
    case 0xF0:
        self->flags = (flags & ~0xFu) | 8;
        break;
    case 0xF2:
        {
            UI::Section* section = UI::SectionMgr::sInstance->mCurSection;
            if (section->mSectionId == 0x2D) {
                AudioRaceInfo* race = lbl_1_bss_5118;
                if (race->courseId == 7) {
                    self->flags = (flags & ~0xFu) | 0xC;
                    return;
                }
            }
            self->flags = (self->flags & ~0xFu) | 3;
            break;
        }
    case 0xE9:
        self->flags = (flags & ~0xFu) | 4;
        break;
    case 0xEB:
        self->flags = (flags & ~0xFu) | 0xC;
        break;
    case 0x171:
        self->flags = (flags & ~0xFu) | 8;
        break;
    case 0x1AB:
        self->flags = (flags & ~0xFu) | 6;
        break;
    case 0x20C:
        self->flags = (flags & ~0xFu) | 0xB;
        break;
    case 0x1478:
        self->flags = (flags & ~0xFu) | 0xE;
        break;
    }
}

void AudioObjectActorAnim_updateUserParam3(ObjectActorAnim* self) {
    u32 flags = self->flags;
    flags &= ~0xF0u;
    flags |= (lbl_1_bss_4FC8 << 4);
    self->flags = flags;
    switch (self->id) {
    case 0xF0:
        self->flags = (flags & ~0xF0u) | 0x30;
        break;
    case 0xF2: {
        UI::Section* section = UI::SectionMgr::sInstance->mCurSection;
        if (section->mSectionId == 0x2D) {
            AudioRaceInfo* race = lbl_1_bss_5118;
            if (race->courseId == 7) {
                self->flags = (flags & ~0xF0u) | 0x30;
            }
        }
        break;
    }
    case 0x1AB:
        self->flags = (flags & ~0xF0u) | 0x20;
        break;
    case 0x1478:
        self->flags = (flags & ~0xF0u) | 0xB0;
        break;
    }
}
}
