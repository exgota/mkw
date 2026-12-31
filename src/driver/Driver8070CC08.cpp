#include <rk_types.h>
#include <nw4r/math/mathCast.hpp>
#include <system/RaceConfig.hpp>
struct VC_24 {
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual u32 call();
};
struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};
struct ObjectActorUpdate {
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
    virtual void setPosition(const Vec3&);
};
extern "C" u32 AudioLinkedRaceActor_unlink(u32 self);
extern "C" void AudioLinkedRaceActor_link(u32 self, u32 arg1, u32 arg2);
extern "C" u32 isLocal__Q24Kart15KartObjectProxyFv(u32 self);
extern "C" u32 fn_1_203810(u32 self);
namespace { struct ObjectActor; }
extern "C" void fn_1_1FDA94(ObjectActor* self);
extern "C" Vec3* AudioLinkedRaceActor_getObjectPosition(u32 self);

// Leading .rodata constants [0..6] left over from header inlines omitted by the compiler.
static inline void useLeadingConstants() {
    f32 c0 = 0.0f;
    f32 c1 = 1.0f / 8388608.0f;
    f32 c2 = -1.0f;
    f32 c3 = 299.0f;
    f32 c4 = 1.9f;
    f32 c5 = 10.0f;
    f32 c6 = 0.5f;
    (void)c0; (void)c1; (void)c2; (void)c3; (void)c4; (void)c5; (void)c6;
}

// 0x8070cc08 (0x128) | Audio::ObjectActor::Update
extern "C" void AudioObjectActor_update(u32 self) {
    useLeadingConstants();
    fn_1_1FDA94((ObjectActor*)self);
    s32 type = *(u16*)(self + 0x9C);
    switch (type) {
    case 0x448:
        ((ObjectActorUpdate*)self)->setPosition(*(Vec3*)(*(u32*)(self + 0x98) + 0x10));
        break;
    case 0x204: {
        Vec3 pos(3800.0f, 18340.0f, -33000.0f);
        ((ObjectActorUpdate*)self)->setPosition(pos);
        break;
    }
    case 0x212:
    case 0x216: {
        Vec3* src = AudioLinkedRaceActor_getObjectPosition(self + 0x94);
        Vec3 pos(src->x, 2500.0f + src->y, src->z);
        ((ObjectActorUpdate*)self)->setPosition(pos);
        break;
    }
    default:
        if (*(u8*)(self + 0xB0) != 0)
            return;
        ((ObjectActorUpdate*)self)->setPosition(*AudioLinkedRaceActor_getObjectPosition(self + 0x94));
        break;
    }
}

// 0x8070cd30 (0x8) | Audio::ObjectActor::Unlink
extern "C" u32 AudioObjectActor_unlink(u32 self) {
    return AudioLinkedRaceActor_unlink(self + 0x94);
}

// 0x8070cd38 (0x70) | Audio::ObjectActor::Link
extern "C" void AudioObjectActor_link(u32 self, u32 arg1, u32 arg2) {
    if (arg2 == 0)
        arg2 = ((VC_24*)arg1)->call();
    if (*(u8*)(self + 0x9F) == 0)
        AudioLinkedRaceActor_link(self + 0x94, arg1, (u16)arg2);
}

// 0x8070cda8 (0x58)
extern "C" u32 fn_1_1FC9F4(u32 self, u32 arg1) {
    *(u32*)(self + 0xB4) = 0;
    u32 r = isLocal__Q24Kart15KartObjectProxyFv(arg1);
    if (r != 0) {
        r = fn_1_203810(arg1);
        *(u32*)(self + 0xB4) = r;
    }
    return r;
}

extern "C" u32 AudioLinkedRaceActor_cannotPlaySounds(void* link);
extern "C" s32 fn_1_1F2494(void* link, u32 soundId, u32* ids, s32 count);
extern "C" void AudioRSARPlayer_outputSoundToWiimotes(void* handle, u32 flags);
extern "C" void AudioManager_writeSeqVariable(void* handle, s16 param, u32 arg2);
extern "C" void Stop__Q44nw4r3snd6detail10BasicSoundFi(void* sound, s32 fadeFrames);
extern "C" u32 detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
    void* self, void* handle, u32 soundId, const void* startInfo);
extern "C" u32 SoundStartable_detail_HoldSound(
    void* self, void* handle, u32 soundId, const void* startInfo);
extern "C" void BasicSound_SetPitch(void* sound, f32 pitch);
extern "C" u8* lbl_1_bss_5118;

struct BasicSound_D8 {
    u8 unk00[0x90];
    u32 id;
};
struct Handle_D8 {
    BasicSound_D8* sound;
    inline u32 id() const { return sound ? sound->id : 0xffffffff; }
    inline void stop(s32 fadeFrames) {
        if (sound) {
            Stop__Q44nw4r3snd6detail10BasicSoundFi(sound, fadeFrames);
        }
    }
};

struct ObjectActorV_E0 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4();
    virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4();
    virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4();
    virtual void vD8(); virtual void vDC();
    virtual Handle_D8* vE0(u32 soundId, f32 param);
    virtual Handle_D8* vE4(u32 soundId, f32 param);
    virtual Handle_D8* vE8(u32 soundId, f32 param);

    u8 unk04[0x7C];
    Handle_D8 handles[4];
    u32 count;
    u8 link[0x4];
    u8* obj;
    u16 linkId;
    u8 unk9E[0x12];
    u8 unkB0;
    u8 unkB1;
    u8 unkB2[0x2];
    u32 unkB4;
};

static inline Handle_D8* matchingHandle_D8(ObjectActorV_E0* self, u32 id) {
    Handle_D8* result = 0;
    for (int i = 0; i < 4; ++i) {
        if (self->handles[i].sound && id == self->handles[i].id()) {
            result = &self->handles[i];
            break;
        }
    }
    return result;
}

static inline Handle_D8* allocHandle_D8(ObjectActorV_E0* self, u32 soundId) {
    u32 ids[4];
    for (int i = 0; i < 4; ++i) {
        if (self->handles[i].sound == 0) {
            return &self->handles[i];
        }
        ids[i] = self->handles[i].id();
    }
    s32 idx = fn_1_1F2494(self->link, soundId, ids, 4);
    if (idx < 0) {
        return 0;
    }
    Handle_D8* h = &self->handles[idx];
    h->stop(0);
    return h;
}

// 0x8070ce00 (0xB78)
extern "C" Handle_D8* AudioObjectActor_startNewSoundLimited(ObjectActorV_E0* self, u32 soundId, f32 param) {
    Handle_D8* handle;
    if (self->unkB1 != 0) {
        switch (self->linkId) {
        case 0xCF:
        case 0xD6:
        case 0xEA:
        case 0x1FC:
            break;
        case 0x212:
        case 0x216:
            if (soundId != 0x1DA) {
                return 0;
            }
            break;
        case 0x219A:
            if (soundId != 0x1F5 && soundId != 0x1F7) {
                return 0;
            }
            break;
        default:
            return 0;
        }
    }

    switch (self->linkId) {
    case 0xD0:
        switch (soundId) {
        case 0x207:
            for (int i = 0; i < 4; ++i) {
                u32 id = self->handles[i].id();
                if (id >= 0x20A && id <= 0x20C) {
                    return 0;
                }
            }
            break;
        case 0x20A:
            for (int i = 0; i < 4; ++i) {
                u32 id = self->handles[i].id();
                if (id >= 0x207 && id <= 0x209) {
                    self->handles[i].stop(0);
                }
            }
            break;
        }
        if (soundId == 0x207 || soundId == 0x20A) {
            soundId += *(s32*)(self->obj + 0xA4) % 3;
            for (int i = 0; i < 4; ++i) {
                if (soundId == self->handles[i].id()) {
                    return 0;
                }
            }
        }
        break;
    case 0xD1:
        switch (soundId) {
        case 0x1FD:
            for (int i = 0; i < 4; ++i) {
                u32 id = self->handles[i].id();
                if (id >= 0x201 && id <= 0x204) {
                    return 0;
                }
            }
            break;
        case 0x201:
            for (int i = 0; i < 4; ++i) {
                u32 id = self->handles[i].id();
                if (id >= 0x1FD && id <= 0x200) {
                    self->handles[i].stop(0);
                }
            }
            break;
        }
        if (soundId == 0x1FD || soundId == 0x201) {
            soundId += *(s32*)(self->obj + 0xA4) % 4;
            for (int i = 0; i < 4; ++i) {
                if (soundId == self->handles[i].id()) {
                    return 0;
                }
            }
        }
        break;
    case 0x19B:
        switch (soundId) {
        case 0x2C0:
            if (matchingHandle_D8(self, soundId) != 0) {
                return 0;
            }
            break;
        case 0x2BE:
        case 0x2C1: {
            Handle_D8* h = matchingHandle_D8(self, soundId);
            if (h != 0) {
                h->stop(0);
            }
            break;
        }
        }
        break;
    case 0xCC:
    case 0xE7:
    case 0xE8:
        if (soundId == 0x2B0) {
            if (matchingHandle_D8(self, soundId) != 0) {
                return 0;
            }
        }
        break;
    case 0xD6:
        if (soundId == 0x2D6) {
            Handle_D8* h = matchingHandle_D8(self, 0x2D5);
            if (h != 0) {
                h->stop(0);
            }
        }
        break;
    case 0x219A:
        if (*(s32*)(lbl_1_bss_5118 + 0x40) == 2) {
            return 0;
        }
        break;
    }

    if (AudioLinkedRaceActor_cannotPlaySounds(self->link)) {
        handle = 0;
    } else {
        handle = allocHandle_D8(self, soundId);
        if (handle != 0) {
            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
                self, handle, soundId, 0);
        } else {
            handle = 0;
        }
    }

    if (handle != 0 && soundId == 0xF4 && self->unkB4 != 0) {
        AudioRSARPlayer_outputSoundToWiimotes(handle, self->unkB4 | 1);
    }

    if (handle != 0 && handle->sound != 0) {
        switch (self->linkId) {
        case 0xEA:
            if (soundId == 0x336) {
                self->unkB0 = 1;
            } else {
                self->unkB0 = 0;
            }
            break;
        case 0x198: {
            f32 v = 1.8f + -1.0f * param;
            if (v < 0.9f) {
                v = 0.9f;
            } else if (v > 1.5f) {
                v = 1.5f;
            }
            if (handle->sound != 0) {
                BasicSound_SetPitch(handle->sound, v);
            }
            if (soundId >= 0x374 && soundId <= 0x375) {
                self->unkB0 = 1;
            } else {
                self->unkB0 = 0;
            }
            break;
        }
        case 0x17A:
            if (soundId == 0x2F9) {
                AudioManager_writeSeqVariable(handle, (s16)(2.0f * param), 0);
            }
            break;
        case 0x20A:
            if (soundId == 0x308) {
                Handle_D8* h = matchingHandle_D8(self, 0x307);
                if (h != 0) {
                    h->stop(0x14);
                }
            }
            break;
        }
    }

    return handle;
}

// 0x8070d978 (0x314)
extern "C" Handle_D8* AudioObjectActor_holdSoundLimited(ObjectActorV_E0* self, u32 soundId, f32 param) {
    if (self->unkB1 != 0) {
        switch (self->linkId) {
        case 0xEA:
            break;
        default:
            return 0;
        }
    }
    switch (self->linkId) {
    case 0x17A:
        return 0;
    case 0x25E:
        self->unkB0 = 1;
        break;
    }
    Handle_D8* handle;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->link)) {
        handle = 0;
    } else {
        handle = matchingHandle_D8(self, soundId);
        if (handle == 0) {
            handle = allocHandle_D8(self, soundId);
        }
        if (handle != 0) {
            SoundStartable_detail_HoldSound(self, handle, soundId, 0);
        } else {
            handle = 0;
        }
    }
    if (soundId == 0x20E) {
        self->vE8(0x20F, 0.0f);
    }
    if (handle != 0) {
        switch (self->linkId) {
        case 0xEA:
            self->unkB0 = 0;
            break;
        case 0x198: {
            f32 v = 1.8f + -1.0f * param;
            if (v < 0.9f) {
                v = 0.9f;
            } else if (v > 1.5f) {
                v = 1.5f;
            }
            if (handle->sound != 0) {
                BasicSound_SetPitch(handle->sound, v);
            }
            break;
        }
        }
    }
    return handle;
}



// 0x8070dc8c (0x1BC)
extern "C" Handle_D8* AudioObjectActor_startSoundLimited(ObjectActorV_E0* self, u32 soundId, f32 param) {
    Handle_D8* handle = 0;
    if (AudioLinkedRaceActor_cannotPlaySounds(self->link)) {
        handle = 0;
    } else {
        if (matchingHandle_D8(self, soundId) == 0) {
            handle = self->vE0(soundId, param);
        }
    }
    switch (self->linkId) {
    case 0x73:
        if (soundId == 0x1F1 || soundId == 0x1F2) {
            u32 val = self->unkB4;
            if (val != 0) {
                AudioRSARPlayer_outputSoundToWiimotes(handle, val | 1);
            }
        }
        break;
    }
    if (handle != 0 && handle->sound != 0) {
        switch (self->linkId) {
        case 0x210:
            if (soundId == 0x31B) {
                AudioManager_writeSeqVariable(handle, (s16)nw4r::math::f32_to_u16(param), 0);
            }
            break;
        }
    }
    return handle;
}

namespace {
struct Object {
    u8 unk00[0x3C];
    f32 scaleY;
};

struct ObjectActor {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4();
    virtual void vA8(); virtual void vAC(); virtual void vB0(); virtual void vB4();
    virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4();
    virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4();
    virtual void vD8(); virtual void vDC(); virtual void vE0(); virtual void vE4();
    virtual void hold(u32, f32);

    u8 unk04[0x5C];
    u32 flags;
    u8 unk64[0x34];
    Object* object;
    u16 type;

    int getType() const { return type; }
    u32 getFlags() const { return flags; }
    void setFlags(u32 f) { flags = f; }
    void setLow(u32 value) { setFlags((getFlags() & ~0xFu) | value); }
    void setHigh(u32 value) { setFlags((getFlags() & ~0xF0u) | (value << 4)); }
};
}

extern "C" u32 lbl_1_bss_4FC4;
extern "C" u32 lbl_1_bss_4FC8;
extern "C" u8* spInstance__12RaceAmbience;
extern "C" u8* lbl_1_bss_51C8;

extern "C" u32 AudioSoundTriggerMgr_isAPlayerOnVariant(u32 self, u32 a);
extern "C" u32 SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(u32 self, u32 a, u32 b, u32 c, u32 d);
extern "C" u32 __dt__Q25Audio11ObjectActorFv(u32 self, u32 arg1);

// 0x8070de48 (0x340)
extern "C" void fn_1_1FDA94(ObjectActor* self) {
    switch (self->getType()) {
    case 0x152:
    case 0x153:
    case 0x156:
    case 0x180:
    case 0x182:
        self->hold(0x1D4, 0.0f);
        break;
    case 0x154:
    case 0x155:
        self->hold(0x1D5, 0.0f);
        break;
    case 0x140:
        self->hold(0x353, 0.0f);
        break;
    case 0x141:
        self->hold(0x223, 0.0f);
        break;
    case 0x165:
    case 0x20B:
    case 0x2970:
        self->hold(0x1E2, 0.0f);
        break;
    case 0x185:
    case 0x2C9:
        self->hold(0x1E4, 0.0f);
        break;
    case 0x2BD:
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_AWARDS) {
            self->hold(0x1ED, 0.0f);
        } else {
            self->hold(0x1E8, 0.0f);
        }
        break;
    case 0x2BE:
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_AWARDS) {
            self->hold(0x1ED, 0.0f);
        } else {
            self->hold(0x1E9, 0.0f);
        }
        break;
    case 0x2C3:
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_AWARDS) {
            self->hold(0x1ED, 0.0f);
        } else {
            self->hold(0x1E7, 0.0f);
        }
        break;
    case 0x2C6:
        self->hold(0x1EA, 0.0f);
        break;
    case 0x2C8:
        self->hold(0x1EB, 0.0f);
        break;
    case 0x2CA:
        self->hold(0x1EC, 0.0f);
        break;
    case 0x2DC:
    case 0x2DD:
        self->hold(0x1ED, 0.0f);
        break;
    case 0x2EB:
        self->hold(0x1E6, 0.0f);
        break;
    case 0x2EC:
        self->hold(0x1E6, 0.0f);
        break;
    }
}

// 0x8070e188 (0x468)
extern "C" void AudioObjectActor_disableConditional(ObjectActor* self) {
    u32 bits = self->flags;
    bits &= ~0xFu;
    bits |= lbl_1_bss_4FC4;
    self->flags = bits;
    switch (self->getType()) {
    case 0xCE:
        self->setLow(0xF);
        break;
    case 0xCF:
        self->setLow(0xF);
        break;
    case 0xD6:
        self->setLow(0xA);
        break;
    case 0xDD:
        self->setLow(0x6);
        break;
    case 0xEA:
        self->setLow(0x9);
        break;
    case 0x140:
        self->setLow(0x8);
        break;
    case 0x17A:
        self->setLow(0x4);
        break;
    case 0x18B:
        if (self->object->scaleY >= 2.0f) {
            self->setLow(0x9);
        } else {
            self->setLow(0x3);
        }
        break;
    case 0x165:
    case 0x185:
    case 0x2C6:
    case 0x2EB:
    case 0x2EC:
    case 0x2970:
        self->setLow(0x3);
        break;
    case 0x2C8:
    case 0x2CA:
        self->setLow(0x2);
        break;
    case 0x2BD:
    case 0x2BE:
    case 0x2C3:
    case 0x2DC:
    case 0x2DD:
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_AWARDS) {
            self->setLow(0x2);
        } else {
            self->setLow(0x3);
        }
        break;
    case 0x1A1:
        self->setLow(0x1);
        break;
    case 0x1A5:
        if (self->object->scaleY > 5.0f) {
            self->setLow(0x7);
        }
        break;
    case 0x1F7:
    case 0x1FC:
        self->setLow(0x6);
        break;
    case 0x1FD:
        self->setLow(0x1);
        break;
    case 0x1FF:
        self->setLow(0xE);
        break;
    case 0x200:
        self->setLow(0x7);
        break;
    case 0x204:
        self->setLow(0xC);
        break;
    case 0x205:
        self->setLow(0x9);
        break;
    case 0x206:
        self->setLow(0xE);
        break;
    case 0x20A:
        self->setLow(0xE);
        break;
    case 0x20B:
        self->setLow(0xA);
        break;
    case 0x20D:
        self->setLow(0x9);
        break;
    case 0x210:
        self->setLow(0x1);
        break;
    case 0x212:
        if (*(s32*)(lbl_1_bss_5118 + 0x10) == 0xC) {
            self->setLow(0x3);
        } else {
            self->setLow(0x6);
        }
        break;
    case 0x216:
        self->setLow(0xE);
        break;
    case 0x25C:
    case 0x25D:
        self->setLow(0xE);
        break;
    case 0x2C9:
        self->setLow(0xE);
        break;
    case 0x219A:
        self->setLow(0x1);
        break;
    }
}

// 0x8070e5f0 (0x84)
extern "C" void AudioObjectActor_updateUserParam3(ObjectActor* self) {
    u32 bits = self->flags;
    bits &= ~0xF0u;
    bits |= (lbl_1_bss_4FC8 << 4);
    self->flags = bits;
    switch (self->getType()) {
    case 0x1FF:
        self->setHigh(4);
        break;
    case 0x205:
        self->setHigh(3);
        break;
    case 0x20A:
        self->setHigh(7);
        break;
    case 0x20D:
        self->setHigh(4);
        break;
    }
}

// 0x8070e674 (0xB8) | Audio::ObjectActor::SetupSound
extern "C" u32 AudioObjectActor_setupSound(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 v0 = *(u16*)(self + 0x9C);
    if ((s32)v0 == 0xCF) {
        u8* g = lbl_1_bss_5118;
        if (*(s32*)(g + 0x10) == 0xC) {
            if (*(s32*)(g + 0x40) == 2) {
                u8* r = spInstance__12RaceAmbience;
                if (*(u8*)(r + 0x14) != 2)
                    return 0x80;
            } else {
                u8* x = lbl_1_bss_51C8;
                if (AudioSoundTriggerMgr_isAPlayerOnVariant((u32)x, 4) == 0)
                    return 0x80;
            }
        }
    }
    return SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(self, arg1, arg2, arg3, arg4);
}

// 0x8070e72c (0x44)
extern "C" bool fn_1_1FE378(u8* self) {
    if (*(u16*)(self + 0x9C) == 0x73) {
        bool ret = true;
        u8* obj = *(u8**)(self + 0x98);
        u32 idx = *(u32*)(obj + 0x168);
        u8* arr = *(u8**)(obj + 0x160);
        u32 val = *(u32*)(arr + (idx << 4));
        if (val != 7 && val != 0) {
            ret = false;
        }
        return ret;
    }
    return false;
}

// 0x8070e770 (0x8) | Audio::ObjectActor::__dt(thunk)
extern "C" u32 AudioObjectActor_destroy_thunk(u32 self, u32 arg1) {
    return __dt__Q25Audio11ObjectActorFv(self - 0x54, arg1);
}
