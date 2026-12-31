// Class layouts adapted from Pulsar (MIT).
#include <rk_types.h>

extern "C" {
extern void* lbl_80386D98;
void* GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(void*);
u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(void*, const char*);
void Stop__Q44nw4r3snd6detail10BasicSoundFi(void*, int);
int detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(void*, void*, u32, const void*);
void detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(void*, void*, u32, const void*);
int SoundStartable_detail_HoldSound(void*, void*, u32, const void*);
}

namespace {
struct BasicSound {
    u8 unk00[0x90];
    u32 id;
};
struct Handle {
    BasicSound* sound;
    u32 id() const { return sound ? sound->id : 0xffffffff; }
    void stop(int frames) {
        if (sound) Stop__Q44nw4r3snd6detail10BasicSoundFi(sound, frames);
    }
};
inline u32 lookup(const char* name) {
    void* archive = GetSoundArchive__Q34nw4r3snd18SoundArchivePlayerCFv(lbl_80386D98);
    return ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(archive, name);
}

template<int Capacity> struct Actor {
    u8 base[0x80];
    Handle handles[Capacity];
    int count;

    Handle* available() {
        for (int i = 0; i < count; ++i)
            if (!handles[i].sound) return &handles[i];
        return 0;
    }
    Handle* find(u32 soundId) {
        for (int i = 0; i < count; ++i)
            if (soundId == handles[i].id()) return &handles[i];
        return 0;
    }
    Handle* replace(int index) {
        if (index < Capacity) {
            Handle* handle = &handles[index];
            if (handle->sound) handle->stop(0);
            return handle;
        }
        return 0;
    }
};
}
extern "C" {
extern void* lbl_1_data_155F8[], *lbl_1_data_15838[], *lbl_1_data_158B4[], *lbl_1_data_15AF8[];
extern u32 lbl_1_bss_4FC4, lbl_1_bss_4FC8;
extern u8* sInstance__Q25Audio7Manager;
extern u8 lbl_1_bss_5178[];
void SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(void*, const void*);
void __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(void*, void*, void*);
void Audio3DActor_destroy_80210530(void*, int);
void __dl__FPv(void*);
void AudioHandle_construct();
void fn_1_1E73CC();
void __construct_array(void*, void (*)(), void (*)(), int, int);
void __destroy_arr(void*, void (*)(), int, int);
void __ct__Q25Audio15LinkedRaceActorFv(void*);
void AudioLinkedRaceActor_destroy(void*, int);
void AudioLinkedRaceActor_link(void*, void*, u16);
void AudioLinkedRaceActor_unlink(void*);
bool AudioLinkedRaceActor_cannotPlaySounds(void*);
int fn_1_1F2494(void*, u32, u32*, int);
void fn_1_1F25B8(void*);
void Sound3DActor_SetVelocity(void*, void*);
void at_0x0c__Q34nw4r3snd12Sound3DActorFPvPQ44nw4r3snd6detail10BasicSound(void*, void*, BasicSound*);
}
namespace {
struct Item {
    u8 unk00[0x44];
    f32 position[3];
    u8 unk50[0x28];
    u32 flags, state;
    bool active() const { return !(state & 64) && (flags & 2); }
};
struct LinkMethods {
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual void setSoundParams(void*, BasicSound*);
};
struct Link {
    void* table;
    Item* item;
    u16 id;
    bool unlinked, linked;
    u32 type;
    u8 unk10[13];
    bool disabled;
    u8 userData, index;
};
struct Dispatch {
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
    virtual void setPosition(const void*);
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
    virtual Handle* startLimited(u32, f32);
};
struct ActorState {
    void* vtable;
    u8 unk04[0x50];
    void* ambientTable;
    u8 unk58[8];
    u32 flags;
    f32 position[3];
    u8 unk70[16];
    void low(u32 value) { flags = (flags & ~15u) | value; }
    void high(u32 value) { flags = (flags & ~0xf0u) | (value << 4); }
};
template<int Capacity> struct LinkedActor : ActorState {
    Handle handles[Capacity];
    int count;
    Link link;

    Handle* matching(u32 id) {
        Handle* result = 0;
        for (int i = 0; i < Capacity; ++i) {
            if (handles[i].sound && id == handles[i].id()) {
                result = &handles[i];
                break;
            }
        }
        return result;
    }

    Handle* choose(u32 id) {
        u32 ids[Capacity];
        for (int i = 0; i < Capacity; ++i) {
            if (!handles[i].sound) return &handles[i];
            ids[i] = handles[i].id();
        }
        int slot = fn_1_1F2494(&link, id, ids, Capacity);
        if (slot < 0) return 0;
        Handle* handle = &handles[slot];
        handle->stop(0);
        return handle;
    }
    Handle* start(u32 id) {
        if (AudioLinkedRaceActor_cannotPlaySounds(&link)) return 0;
        Handle* handle = choose(id);
        if (handle) {
            detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(this, handle, id, 0);
            return handle;
        }
        return 0;
    }
    Handle* hold(u32 id) {
        if (AudioLinkedRaceActor_cannotPlaySounds(&link)) return 0;
        Handle* handle = matching(id);
        if (!handle) handle = choose(id);
        if (handle) {
            SoundStartable_detail_HoldSound(this, handle, id, 0);
            return handle;
        }
        return 0;
    }
    Handle* startNew(u32 id, f32 volume) {
        Handle* handle = 0;
        if (AudioLinkedRaceActor_cannotPlaySounds(&link)) return 0;
        if (!matching(id)) handle = ((Dispatch*)this)->startLimited(id, volume);
        return handle;
    }
};
typedef LinkedActor<2> ItemActor;
typedef LinkedActor<1> GessoActor;
}

extern "C" {

void AudioActor_2_setPosition(ItemActor* self, const void* position) {
    SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(self, position);
}

#pragma push
#pragma opt_propagation off
void AudioItemActor_disableConditional(ItemActor* self) {
    u32 value = lbl_1_bss_4FC4;
    self->flags = (self->flags & ~15u) | value;
}
#pragma pop



void fn_1_1F3F54(ItemActor* self) {
    u32 flags = self->flags;
    flags &= ~15u;
    flags |= lbl_1_bss_4FC4;
    self->flags = flags;
}

void AudioItemActor_updateUserParam3(ItemActor* self) {
    u32 flags = self->flags;
    flags &= ~0xf0u;
    flags |= lbl_1_bss_4FC8 << 4;
    self->flags = flags;
}

void fn_1_1F3F90(ItemActor* self) {
    u32 flags = self->flags;
    flags &= ~0xf0u;
    flags |= lbl_1_bss_4FC8 << 4;
    self->flags = flags;
}

Handle* AudioItemActor_startSoundLimited(ItemActor* self, u32 id, f32 volume) {
    if (self->link.disabled && id != 0x120 && id != 0x100) return 0;
    switch (id) {
    case 0xfa:
        if (Handle* h = self->matching(0xf9)) h->stop(0);
        break;
    case 0xf9:
        if (Handle* h = self->matching(id)) h->stop(0);
        break;
    }
    return self->start(id);
}

Handle* fn_1_1F41E0(ItemActor* self, u32 id, f32 volume) {
    if (AudioLinkedRaceActor_cannotPlaySounds(&self->link)) return 0;
    Handle* handle = self->choose(id);
    if (handle) {
        detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(self, handle, id, 0);
        return handle;
    }
    return 0;
}

Handle* AudioItemActor_holdSoundLimited(ItemActor* self, u32 id) {
    if (self->link.disabled && id - 0x103 > 1u) return 0;
    return self->hold(id);
}

Handle* fn_1_1F4478(ItemActor* self, u32 id) {
    if (AudioLinkedRaceActor_cannotPlaySounds(&self->link)) return 0;
    Handle* handle = self->matching(id);
    if (!handle) handle = self->choose(id);
    if (handle) {
        SoundStartable_detail_HoldSound(self, handle, id, 0);
        return handle;
    }
    return 0;
}

Handle* AudioItemActor_startNewSoundLimited(ItemActor* self, u32 id, f32 volume) {
    if (self->link.disabled) return 0;
    return self->startNew(id, volume);
}

Handle* fn_1_1F46E0(ItemActor* self, u32 id, f32 volume) {
    Handle* handle = 0;
    if (AudioLinkedRaceActor_cannotPlaySounds(&self->link)) return 0;
    if (!self->matching(id)) handle = ((Dispatch*)self)->startLimited(id, volume);
    return handle;
}

bool fn_1_1F47C8(ItemActor* self) {
    if (self->link.id <= 1 || (int)self->link.id == 9) {
        if (self->link.item->active()) return true;
        return false;
    }
    return false;
}

#pragma push
#pragma opt_prelinearize off
GessoActor* __ct__Q25Audio10GessoActorFv(GessoActor* self) {
    u8* manager = sInstance__Q25Audio7Manager;
    __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(self, *(void**)(manager + 0x5bc), manager + 0x6bc);
    self->vtable = lbl_1_data_15838;
    self->ambientTable = lbl_1_data_15838 + 7;
    __construct_array(self->handles, AudioHandle_construct, fn_1_1E73CC, 4, 1);
    self->count = 1;
    __ct__Q25Audio15LinkedRaceActorFv(&self->link);
    Link* const& binding = &self->link;
    void** table = lbl_1_data_155F8;
    self->vtable = table;
    void** ambient = table + 7;
    self->ambientTable = ambient;
    void** linked = table + 31;
    self->link.table = linked;
    binding->type = 3;
    return self;
}
#pragma pop

GessoActor* fn_1_1F48C8(GessoActor* self, int freeMemory) {
    if (self) {
        __destroy_arr(self->handles, fn_1_1E73CC, 4, 1);
        Audio3DActor_destroy_80210530(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

GessoActor* fn_1_1F493C(GessoActor* self, int freeMemory) {
    if (self) {
        AudioLinkedRaceActor_destroy(&self->link, 0);
        if (self) {
            __destroy_arr(self->handles, fn_1_1E73CC, 4, 1);
            Audio3DActor_destroy_80210530(self, 0);
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void AudioGessoActor_link(GessoActor* self, void* subject, u16 id) {
    AudioLinkedRaceActor_link(&self->link, subject, id);
}
}
