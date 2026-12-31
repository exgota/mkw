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
struct Link {
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual void setSoundParams(void*, BasicSound*);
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
    virtual void vE4(); virtual void vE8(); virtual void vEC();
    virtual bool start(u32, Handle*);
    virtual bool startInfo(u32, Handle*, const void*);
    virtual bool hold(u32, Handle*);
    virtual bool holdInfo(u32, Handle*, const void*);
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
struct FrameInfo { u8 unk00[8]; u32 frames; };
struct EventPlayer { u8 data[12]; };
struct Animation {
    void* vtable;
    void* file;
    FrameInfo* info;
    u8 unk0C[0x1c];
    EventPlayer events[2];
};
struct RaceActor : LinkedActor<4> {
    Animation animation;
    void* resource;
    Handle extra;
};
struct Object {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual u32 id();
};
typedef LinkedActor<1> GessoActor;
}

extern "C" {
#pragma auto_inline off

extern void* lbl_1_data_14F30[], *lbl_1_data_15068[], *lbl_1_data_15190[], *__vt__Q25Audio9ActorBase[];
extern void* lbl_1_bss_4FB8;
void __ct__Q44nw4r3snd6detail15AnimEventPlayerFv();
void __dt__Q44nw4r3snd6detail15AnimEventPlayerFv();
void __dt__Q44nw4r3snd6detail13AnimSoundImplFv(void*, int);
void AnimSoundImpl_construct(Animation*, void*, EventPlayer*, int);
void AnimSoundImpl_Setup(Animation*, void*, void*);
void UpdateFrame__Q44nw4r3snd6detail13AnimSoundImplFfQ54nw4r3snd6detail13AnimSoundImpl13PlayDirection(Animation*, f32, int);
void* AudioLinkedRaceActor_getObjectPosition(Link*);
int SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(void*, void*, u32, void*, void*);
void AudioKartActor_reset(RaceActor*);
void DetachSound__Q34nw4r3snd11SoundHandleFv(Handle*);
void SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(void*, const void*);

static inline void destroyAnimation(Animation* animation) {
    __destroy_arr(animation->events, __dt__Q44nw4r3snd6detail15AnimEventPlayerFv, 12, 2);
    __dt__Q44nw4r3snd6detail13AnimSoundImplFv(animation, -1);
}

void AudioGroupBankRequester_constructRequests(u8* request) {
    *(int*)request = -1;
    request[4] = 0;
}

#pragma push
#pragma opt_prelinearize off
RaceActor* AudioRequest_construct(RaceActor* self) {
    u8* manager = sInstance__Q25Audio7Manager;
    __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(self, *(void**)(manager + 0x5bc), manager + 0x6bc);
    self->vtable = __vt__Q25Audio9ActorBase;
    self->ambientTable = __vt__Q25Audio9ActorBase + 7;
    __construct_array(self->handles, AudioHandle_construct, fn_1_1E73CC, 4, 4);
    self->count = 4;
    __ct__Q25Audio15LinkedRaceActorFv(&self->link);
    void** table = lbl_1_data_15190;
    Animation* animation = &self->animation;
    self->vtable = table;
    void** ambient = table + 7;
    self->ambientTable = ambient;
    EventPlayer* const& events = animation->events;
    void** const& link = table + 31;
    *(void**)&self->link = link;
    AnimSoundImpl_construct(animation, self, events, 2);
    __construct_array(animation->events, __ct__Q44nw4r3snd6detail15AnimEventPlayerFv, __dt__Q44nw4r3snd6detail15AnimEventPlayerFv, 12, 2);
    if (!lbl_1_bss_4FB8) lbl_1_bss_4FB8 = *(void**)(sInstance__Q25Audio7Manager + 0x100);
    return self;
}
#pragma pop

void* fn_1_1F01C4(void* self, int freeMemory) {
    if (self && freeMemory > 0) __dl__FPv(self);
    return self;
}

RaceActor* AudioActor_4_destroy(RaceActor* self, int freeMemory) {
    if (self) {
        __destroy_arr(self->handles, fn_1_1E73CC, 4, 4);
        Audio3DActor_destroy_80210530(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

RaceActor* fn_1_1F0278(RaceActor* self, int freeMemory) {
    if (self) {
        AudioLinkedRaceActor_destroy(&self->link, 0);
        if (self) {
            __destroy_arr(self->handles, fn_1_1E73CC, 4, 4);
            Audio3DActor_destroy_80210530(self, 0);
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

Animation* fn_1_1F0300(Animation* self, int freeMemory) {
    if (self) {
        destroyAnimation(self);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_1F0374(RaceActor* self, void* resource) {
    if (resource == self->resource) return;
    self->resource = resource;
    if (resource) AnimSoundImpl_Setup(&self->animation, resource, lbl_1_bss_4FB8);
}


void AudioRaceActor_updateBRASDFrame_80700754(RaceActor* self, f32 frame) {
    if (!self->resource) return;
    u32 length = self->animation.file ? self->animation.info->frames : 0;
    if (frame >= length) return;
    UpdateFrame__Q44nw4r3snd6detail13AnimSoundImplFfQ54nw4r3snd6detail13AnimSoundImpl13PlayDirection(&self->animation, frame, 0);
    const double zero = 0.0;
}

void AudioRaceActor_update_807007CC(RaceActor* self) {
    ((Dispatch*)self)->setPosition(AudioLinkedRaceActor_getObjectPosition(&self->link));
}
#pragma auto_inline reset
}

// The tables of the classes in this file and in the next three, derived classes first: they were one file once.
extern "C" {
void AudioRaceAnimActor_destroy();
void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo();
void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc();
void AudioRaceActor_setupSound();
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv();
void fn_1_1F221C();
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
void AudioRaceActor_update_80702670();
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
void AudioRaceAnimActor_startSound_80702618();
void AudioRaceAnimActor_holdSound_80702610();
void AudioRaceAnimActor_stopSound();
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
void AudioRaceActor_getPosition_80701760();
void AudioRaceActor_updateUserParam_80701768();
void AudioRaceActor_updateUserParam2_8070177C();
void AudioRaceActor_disableConditional();
void AudioRaceActor_updateUserParam3_80700BBC();
void AudioRaceAnimActor_startSound_80701140();
void fn_1_1F0E14();
void AudioRaceAnimActor_holdSound_80701260();
void fn_1_1F0F34();
void fn_1_1F0FCC();
void ObjectSoundAnimNoHandle_destroy_807023D0();
void ObjectSoundAnimNoHandle_destroy_80702590();
void ObjectSoundAnimNoHandle_link_807025C0();
void ObjectSoundAnimNoHandle_update_807025B8();
void ObjectSoundAnimNoHandle_disableConditional_807025B0();
void ObjectSoundAnimNoHandle_updateUserParam3_807025A8();
void ObjectSoundAnimNoHandle_startSoundLimited_807025A0();
void ObjectSoundAnimNoHandle_holdSoundLimited_80702598();
void AudioRaceActor_startSound_807013A0();
void AudioRaceActor_holdSound_80701398();
void AudioRaceActor_stopSound();
void ObjectSoundAnimNoHandle_startSoundLimited_80700BDC();
void ObjectSoundAnimNoHandle_holdSoundLimited_80700EA8();
void ObjectSoundAnimNoHandle_disableConditional_80700B38();
void ObjectSoundAnimNoHandle_updateUserParam3_80700B9C();
void ObjectSoundAnimNoHandle_update_80700A80();
void ObjectSoundAnimNoHandle_link_80700AC8();
void AudioRaceActor_destroy_807009BC();
void AudioRaceActor_destroy_80702588();
void fn_1_1F21CC();
void fn_1_1F21C4();
void AudioActor_detail_UpdateAmbientArg();

void* lbl_1_data_14F30[] = {
    0,
    0,
    (void*)AudioRaceAnimActor_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)AudioRaceActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)fn_1_1F221C,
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
    (void*)AudioRaceActor_update_80702670,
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
    (void*)AudioRaceAnimActor_startSound_80702618,
    (void*)AudioRaceAnimActor_holdSound_80702610,
    (void*)AudioRaceAnimActor_stopSound,
    (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600,
    (void*)AudioRaceActor_holdSound_807025E8,
    (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioRaceActor_setupBRASD,
    (void*)AudioRaceActor_updateBRASDFrame_807025D8,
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
    (void*)fn_1_1F0374,
    (void*)AudioRaceActor_updateBRASDFrame_80700754,
    (void*)AudioRaceActor_update_807007CC,
    (void*)AudioRaceAnimActor_startSound_80701140,
    (void*)fn_1_1F0E14,
    (void*)AudioRaceAnimActor_holdSound_80701260,
    (void*)fn_1_1F0F34,
    (void*)fn_1_1F0FCC,
};

void* lbl_1_data_15068[] = {
    0,
    0,
    (void*)ObjectSoundAnimNoHandle_destroy_807023D0,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)AudioRaceActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)ObjectSoundAnimNoHandle_destroy_80702590,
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
    (void*)ObjectSoundAnimNoHandle_link_807025C0,
    (void*)AudioLinkedRaceActor_unlink,
    (void*)ObjectSoundAnimNoHandle_update_807025B8,
    (void*)AudioRaceActor_getPosition_80702668,
    (void*)AudioRaceActor_reset,
    (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650,
    (void*)ObjectSoundAnimNoHandle_disableConditional_807025B0,
    (void*)ObjectSoundAnimNoHandle_updateUserParam3_807025A8,
    (void*)AudioLinkedRaceActor_setSoundParams,
    (void*)ObjectSoundAnimNoHandle_startSoundLimited_807025A0,
    (void*)ObjectSoundAnimNoHandle_holdSoundLimited_80702598,
    (void*)AudioRaceActor_stopAllSound_80702628,
    (void*)AudioRaceActor_startNewSoundLimited_80702620,
    (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398,
    (void*)AudioRaceActor_stopSound,
    (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600,
    (void*)AudioRaceActor_holdSound_807025E8,
    (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioRaceActor_setupBRASD,
    (void*)AudioRaceActor_updateBRASDFrame_807025D8,
    (void*)ObjectSoundAnimNoHandle_startSoundLimited_80700BDC,
    (void*)AudioRaceActor_startNewSoundLimited_807013A8,
    (void*)ObjectSoundAnimNoHandle_holdSoundLimited_80700EA8,
    (void*)AudioRaceActor_stopAllSound_807016FC,
    (void*)AudioRaceActor_startSound_80701154,
    (void*)AudioRaceActor_startSound_807011E0,
    (void*)fn_1_1F0EC0,
    (void*)AudioRaceActor_holdSound_80701300,
    (void*)AudioKartActor_reset,
    (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768,
    (void*)AudioRaceActor_updateUserParam2_8070177C,
    (void*)ObjectSoundAnimNoHandle_disableConditional_80700B38,
    (void*)ObjectSoundAnimNoHandle_updateUserParam3_80700B9C,
    (void*)fn_1_1F0374,
    (void*)AudioRaceActor_updateBRASDFrame_80700754,
    (void*)ObjectSoundAnimNoHandle_update_80700A80,
    (void*)ObjectSoundAnimNoHandle_link_80700AC8,
};

void* lbl_1_data_15190[] = {
    0,
    0,
    (void*)AudioRaceActor_destroy_807009BC,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)AudioRaceActor_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)AudioRaceActor_destroy_80702588,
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
    (void*)AudioRaceActor_update_80702670,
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
    (void*)AudioRaceActor_setupBRASD,
    (void*)AudioRaceActor_updateBRASDFrame_807025D8,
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
    (void*)fn_1_1F0374,
    (void*)AudioRaceActor_updateBRASDFrame_80700754,
    (void*)AudioRaceActor_update_807007CC,
    0,
    0,
    0,
    (void*)fn_1_1F0278,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)fn_1_1F21CC,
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
    0,
    0,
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
};

void* __vt__Q25Audio9ActorBase[] = {
    0,
    0,
    (void*)AudioActor_4_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc,
    (void*)SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv,
    0,
    0,
    (void*)fn_1_1F21C4,
    (void*)AudioActor_detail_UpdateAmbientArg,
    (void*)at_0x0c__Q34nw4r3snd12Sound3DActorFPvPQ44nw4r3snd6detail10BasicSound,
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
};
}
