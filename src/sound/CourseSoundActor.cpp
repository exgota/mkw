// The sounds of course objects: picks the sound for each object and plays it from the nearest point of a rail.
#include <rk_types.h>

namespace {
struct Vec { f32 x, y, z; };
struct AudioManager { u8 unk00[0x5bc]; void* archive; u8 unk5C0[0xfc]; u8 engine; };
struct RaceManager {
    u8 unk00[0x10];
    int course;
    u8 unk14[0x2c];
    int mode;
    u8 unk44[0x100];
    Vec listeners[4];
};
struct CourseObject {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual u32 type();
};
struct Entry { u16 type; u32 sound; };
struct Handle { void* sound; };
struct CourseSoundActor {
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
    virtual void setPosition(const Vec&);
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
    virtual void vE0();
    virtual void vE4();
    virtual Handle* hold(u32, f32);
    virtual void stop(int);
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void unlink();
    u8 unk04[0x50];
    void* actorTable;
    u8 unk58[8];
    u32 flags;
    u8 unk64[0x1c];
    Handle handle;
    int count;
    void* linkTable;
    u8 unk8C[4];
    u16 type;
    bool detached, linked;
    int category;
    u8 unk98[0xd];
    bool muted;
    u32 sound;
    u16 rail;
    int getType() const { return type; }
    u32 getFlags() const { return flags; }
    void setFlags(u32 f) { flags = f; }
    void setLow(u32 value) { setFlags((getFlags() & ~15u) | value); }
    void setHigh(u32 value) { setFlags((getFlags() & ~0xf0u) | (value << 4)); }
};
}

extern "C" {
extern AudioManager* sInstance__Q25Audio7Manager;
extern RaceManager* lbl_1_bss_5118;
extern s8 lbl_1_bss_4FD4;
extern int lbl_1_bss_4FD0;
extern u32 lbl_1_bss_4FC4, lbl_1_bss_4FC8;
extern void* sInstance__Q25Field11RailManager;
extern void* lbl_1_data_15838[];
extern void* lbl_1_data_16170[];
void __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(void*, void*, void*);
void AudioHandle_construct();
void fn_1_1E73CC();
void __construct_array(void*, void (*)(), void (*)(), u32, u32);
void __destroy_arr(void*, void (*)(), u32, u32);
void __ct__Q25Audio15LinkedRaceActorFv(void*);
void AudioLinkedRaceActor_destroy(void*, int);
void Audio3DActor_destroy_80210530(void*, int);
void __dl__FPv(void*);
void AudioLinkedRaceActor_link(void*, CourseObject*, u16);
void AudioLinkedRaceActor_unlink(void*);
void* getRail__Q25Field11RailManagerCFl(void*, long);
f32 findNearestRailPoint__7ObjectsFPCQ25Field4RailRCQ23EGG8Vector3fRQ23EGG8Vector3f(void*, const Vec&, Vec&);
void BasicSound_SetVolume(void*, int, f32);

Entry lbl_1_data_160E8[] = {
    {5, 0x21d}, {6, 0x21f}, {8, 0x221}, {9, 0x220},
    {10, 0x222}, {11, 0x223}, {12, 0x226}, {13, 0x224},
    {14, 0x21e}, {15, 0x2cd}, {16, 0x2b4}, {21, 0x225}
};

CourseSoundActor* __ct__16CourseSoundActorFv(CourseSoundActor* self) {
    AudioManager* manager = sInstance__Q25Audio7Manager;
    __ct__Q23EGG12Audio3DActorFRQ34nw4r3snd18SoundArchivePlayerRQ34nw4r3snd14Sound3DManager(self, manager->archive, &manager->engine);
    *(void**)self = lbl_1_data_15838;
    self->actorTable = lbl_1_data_15838 + 7;
    __construct_array(&self->handle, AudioHandle_construct, fn_1_1E73CC, 4, 1);
    self->count = 1;
    __ct__Q25Audio15LinkedRaceActorFv(&self->linkTable);
    *(void**)self = lbl_1_data_16170;
    self->actorTable = lbl_1_data_16170 + 7;
    self->linkTable = lbl_1_data_16170 + 31;
    self->sound = 0;
    self->rail = 0xffff;
    self->category = 7;
    return self;
}

void* fn_1_1FE4C0(void* self, int freeMemory) {
    if (self && freeMemory > 0) __dl__FPv(self);
    return self;
}

static inline void destroyBase(CourseSoundActor* self) {
    if (self) {
        if (self) {
            AudioLinkedRaceActor_destroy(&self->linkTable, 0);
            if (self) {
                __destroy_arr(&self->handle, fn_1_1E73CC, 4, 1);
                Audio3DActor_destroy_80210530(self, 0);
            }
        }
    }
}

#pragma auto_inline off
CourseSoundActor* fn_1_1FE500(CourseSoundActor* self, int freeMemory) {
    if (self) {
        if (self) {
            AudioLinkedRaceActor_destroy(&self->linkTable, 0);
            if (self) {
                __destroy_arr(&self->handle, fn_1_1E73CC, 4, 1);
                Audio3DActor_destroy_80210530(self, 0);
            }
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

CourseSoundActor* fn_1_1FE58C(CourseSoundActor* self, int freeMemory) {
    if (self) {
        *(void**)self = lbl_1_data_16170;
        self->actorTable = lbl_1_data_16170 + 7;
        self->linkTable = lbl_1_data_16170 + 31;
        if (!self->detached) self->unlink();
        self->stop(0);
        destroyBase(self);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_1FE670(CourseSoundActor* self, CourseObject* object, int rail) {
    if (self->linked) return;
    u32 type = object->type();
    AudioLinkedRaceActor_link(&self->linkTable, object, type);
    for (int i = 0; i < 12; ++i) {
        if ((u16)type == lbl_1_data_160E8[i].type) {
            self->sound = lbl_1_data_160E8[i].sound;
            break;
        }
    }
    int course = lbl_1_bss_5118->course;
    if (self->sound == 0x222) {
        switch (course) {
        case 16: self->sound = 0x362; break;
        case 23: self->sound = 0x381; break;
        }
    }
    self->rail = rail;
}

void fn_1_1FE77C(CourseSoundActor* self) {
    AudioLinkedRaceActor_unlink(&self->linkTable);
}

}

// The address is written as a sum on purpose: the offset of the listener then becomes its own counter in the loop.
static inline const Vec& getListener(int i) {
    u32 address = (u32)lbl_1_bss_5118 + i * sizeof(Vec);
    address += 0x144;
    return *(const Vec*)address;
}

static inline int getMode(RaceManager* manager) { return manager->mode; }

extern "C" {
void fn_1_1FE784(CourseSoundActor* self) {
    0.0f; // first constant of the file
    if (!self->sound) return;
    Vec points[4];
    f32 nearest = 3.402823466e38f;
    Vec* point = points;
    u8 index;
    for (int i = 0; i < lbl_1_bss_4FD4; ++point, ++i) {
        const Vec* listener = &getListener(i);
        void* rail = getRail__Q25Field11RailManagerCFl(sInstance__Q25Field11RailManager, (s16)self->rail);
        f32 distance = findNearestRailPoint__7ObjectsFPCQ25Field4RailRCQ23EGG8Vector3fRQ23EGG8Vector3f(rail, *listener, *point);
        if (distance < nearest) {
            nearest = distance;
            index = i;
        }
    }
    self->setPosition(points[index]);
    if (self->muted) return;
    int mode = getMode(lbl_1_bss_5118);
    if (mode == 2 && mode == 2 && self->sound == 0x362) return; // the second test compiles to nothing
    Handle* handle = self->hold(self->sound, 0.0f);
    if (handle && (int)self->type == 13 && handle->sound)
        BasicSound_SetVolume(handle->sound, 0, 0.5f);
}

void fn_1_1FE8DC(CourseSoundActor* self) {
    u32 bits = self->flags;
    bits &= ~15u;
    bits |= lbl_1_bss_4FC4;
    self->flags = bits;
    switch (self->getType()) {
    case 5:
        switch (lbl_1_bss_4FD0) {
        case 29: self->setLow(8); break;
        case 20: self->setLow(8); break;
        }
        break;
    case 6: self->setLow(10); break;
    case 8: self->setLow(10); break;
    case 9:
        if (lbl_1_bss_4FD0 == 29) self->setLow(12);
        else self->setLow(6);
        break;
    case 10:
        switch (lbl_1_bss_4FD0) {
        case 16: self->setLow(14); break;
        case 23: self->setLow(10); break;
        }
        break;
    case 11: if (lbl_1_bss_4FD0 == 9) self->setLow(8); break;
    case 12: self->setLow(14); break;
    case 14: if (lbl_1_bss_4FD0 == 20) self->setLow(9); break;
    }
}

void fn_1_1FEA34(CourseSoundActor* self) {
    u32 bits = self->flags;
    bits &= ~0xf0u;
    bits |= (lbl_1_bss_4FC8 << 4);
    self->flags = bits;
    switch (self->getType()) {
    case 5:
        switch (lbl_1_bss_4FD0) {
        case 29: self->setHigh(7); break;
        case 20: self->setHigh(8); break;
        }
        break;
    case 14: if (lbl_1_bss_4FD0 == 20) self->setHigh(9); break;
    }
}

void fn_1_1FEAC4(CourseSoundActor*) {}
void fn_1_1FEAC8(CourseSoundActor*) {}
#pragma auto_inline reset

CourseSoundActor* fn_1_1FEACC(u8* p, int flag) { return fn_1_1FE500((CourseSoundActor*)(p - 0x54), flag); }
CourseSoundActor* fn_1_1FEAD4(u8* p, int flag) { return fn_1_1FE58C((CourseSoundActor*)(p - 0x54), flag); }
void fn_1_1FEADC(u8* p) { fn_1_1FEAC8((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEAE4(u8* p) { fn_1_1FEAC4((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEAEC(u8* p) { fn_1_1FEA34((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEAF4(u8* p) { fn_1_1FE8DC((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEAFC(u8* p) { fn_1_1FE784((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEB04(u8* p) { fn_1_1FE77C((CourseSoundActor*)(p - 0x88)); }
void fn_1_1FEB0C(u8* p, CourseObject* object, int rail) {
    fn_1_1FE670((CourseSoundActor*)(p - 0x88), object, rail);
}
}
extern "C" {
CourseSoundActor* fn_1_1FE58C(CourseSoundActor* self, int freeMemory); void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo(); void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc(); void SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv();
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv(); CourseSoundActor* fn_1_1FEAD4(u8* p, int flag); void AudioGessoActor_detail_UpdateAmbientArg_thunk(); void AudioGessoActor_detail_UpdateAmbientArg();
void fn_1_1F49E0(); void fn_1_1F53D8(); void fn_1_1F55B0(); void fn_1_1F5464();
void fn_1_1F5644(); void fn_1_1F54F0(); void fn_1_1F56D8(); void fn_1_1F5794();
void fn_1_1F5A80(); void fn_1_1F587C(); void fn_1_1F5AE8(); void fn_1_1F5964();
void fn_1_1F5B50(); void fn_1_1F5BF4(); void fn_1_1F5DCC(); void fn_1_1F5C80();
void fn_1_1F5E60(); void fn_1_1F5D0C(); void fn_1_1F5EF4(); void fn_1_1FEB0C(u8* p, CourseObject* object, int rail);
void fn_1_1FEB04(u8* p); void fn_1_1FEAFC(u8* p); void AudioGessoActor_getPosition_thunk(); void AudioGessoActor_reset_thunk();
void AudioGessoActor_updateUserParam_thunk(); void AudioGessoActor_updateUserParam2_thunk(); void fn_1_1FEAF4(u8* p); void fn_1_1FEAEC(u8* p);
void AudioLinkedRaceActor_setSoundParams(); void fn_1_1F6D90(); void AudioGessoActor_holdSoundLimited_thunk(); void AudioGessoActor_stopAllSound_thunk();
void AudioGessoActor_startNewSoundLimited_thunk(); void AudioRaceActor_startSound_807013A0(); void AudioRaceActor_holdSound_80701398(); void AudioRaceActor_stopSound();
void AudioGessoActor_startSound_thunk(); void AudioGessoActor_startSound_StartInfo__thunk(); void AudioGessoActor_holdSound_thunk(); void AudioGessoActor_holdSound_StartInfo__thunk();
void fn_1_1FEAE4(u8* p); void fn_1_1FEADC(u8* p); void fn_1_1F4ADC(); void AudioGessoActor_startNewSoundLimited();
void AudioGessoActor_holdSoundLimited(); void fn_1_1F4DA4(); void AudioGessoActor_startSound_8070516C(); void AudioGessoActor_startSound_807051E0();
void AudioGessoActor_holdSound_80705260(); void AudioGessoActor_holdSound_807052D4(); void AudioGessoActor_reset(); void AudioGessoActor_getPosition();
void AudioGessoActor_updateUserParam(); void AudioGessoActor_updateUserParam2(); void fn_1_1FE8DC(CourseSoundActor* self); void fn_1_1FEA34(CourseSoundActor* self);
void fn_1_1FEAC4(CourseSoundActor*); void fn_1_1FEAC8(CourseSoundActor*); void fn_1_1FE670(CourseSoundActor* self, CourseObject* object, int rail); void fn_1_1FE77C(CourseSoundActor* self);
void fn_1_1FE784(CourseSoundActor* self); CourseSoundActor* fn_1_1FE500(CourseSoundActor* self, int freeMemory); CourseSoundActor* fn_1_1FEACC(u8* p, int flag); void AudioLinkedRaceActor_link(void*, CourseObject*, u16);
void AudioLinkedRaceActor_unlink(void*); void AudioGessoActor_disableConditional_thunk(); void AudioGessoActor_updateUserParam3_thunk(); void AudioGessoActor_disableConditional();
void AudioGessoActor_updateUserPar();
void* lbl_1_data_16170[] = {
    0, 0, (void*)fn_1_1FE58C, (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc, (void*)SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv, (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv, 0,
    0, (void*)fn_1_1FEAD4, (void*)AudioGessoActor_detail_UpdateAmbientArg_thunk, (void*)AudioGessoActor_detail_UpdateAmbientArg,
    (void*)fn_1_1F49E0, (void*)fn_1_1F53D8, (void*)fn_1_1F55B0, (void*)fn_1_1F5464,
    (void*)fn_1_1F5644, (void*)fn_1_1F54F0, (void*)fn_1_1F56D8, (void*)fn_1_1F5794,
    (void*)fn_1_1F5A80, (void*)fn_1_1F587C, (void*)fn_1_1F5AE8, (void*)fn_1_1F5964,
    (void*)fn_1_1F5B50, (void*)fn_1_1F5BF4, (void*)fn_1_1F5DCC, (void*)fn_1_1F5C80,
    (void*)fn_1_1F5E60, (void*)fn_1_1F5D0C, (void*)fn_1_1F5EF4, 0,
    0, (void*)fn_1_1FEB0C, (void*)fn_1_1FEB04, (void*)fn_1_1FEAFC,
    (void*)AudioGessoActor_getPosition_thunk, (void*)AudioGessoActor_reset_thunk, (void*)AudioGessoActor_updateUserParam_thunk, (void*)AudioGessoActor_updateUserParam2_thunk,
    (void*)fn_1_1FEAF4, (void*)fn_1_1FEAEC, (void*)AudioLinkedRaceActor_setSoundParams, (void*)fn_1_1F6D90,
    (void*)AudioGessoActor_holdSoundLimited_thunk, (void*)AudioGessoActor_stopAllSound_thunk, (void*)AudioGessoActor_startNewSoundLimited_thunk, (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398, (void*)AudioRaceActor_stopSound, (void*)AudioGessoActor_startSound_thunk, (void*)AudioGessoActor_startSound_StartInfo__thunk,
    (void*)AudioGessoActor_holdSound_thunk, (void*)AudioGessoActor_holdSound_StartInfo__thunk, (void*)fn_1_1FEAE4, (void*)fn_1_1FEADC,
    (void*)fn_1_1F4ADC, (void*)AudioGessoActor_startNewSoundLimited, (void*)AudioGessoActor_holdSoundLimited, (void*)fn_1_1F4DA4,
    (void*)AudioGessoActor_startSound_8070516C, (void*)AudioGessoActor_startSound_807051E0, (void*)AudioGessoActor_holdSound_80705260, (void*)AudioGessoActor_holdSound_807052D4,
    (void*)AudioGessoActor_reset, (void*)AudioGessoActor_getPosition, (void*)AudioGessoActor_updateUserParam, (void*)AudioGessoActor_updateUserParam2,
    (void*)fn_1_1FE8DC, (void*)fn_1_1FEA34, (void*)fn_1_1FEAC4, (void*)fn_1_1FEAC8,
    (void*)fn_1_1FE670, (void*)fn_1_1FE77C, (void*)fn_1_1FE784, 0,
    0, 0, (void*)fn_1_1FE500, (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo,
    (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc, (void*)SetupSound__Q34nw4r3snd12Sound3DActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv, (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv, 0,
    0, (void*)fn_1_1FEACC, (void*)AudioGessoActor_detail_UpdateAmbientArg_thunk, (void*)AudioGessoActor_detail_UpdateAmbientArg,
    (void*)fn_1_1F49E0, (void*)fn_1_1F53D8, (void*)fn_1_1F55B0, (void*)fn_1_1F5464,
    (void*)fn_1_1F5644, (void*)fn_1_1F54F0, (void*)fn_1_1F56D8, (void*)fn_1_1F5794,
    (void*)fn_1_1F5A80, (void*)fn_1_1F587C, (void*)fn_1_1F5AE8, (void*)fn_1_1F5964,
    (void*)fn_1_1F5B50, (void*)fn_1_1F5BF4, (void*)fn_1_1F5DCC, (void*)fn_1_1F5C80,
    (void*)fn_1_1F5E60, (void*)fn_1_1F5D0C, (void*)fn_1_1F5EF4, 0,
    0, (void*)AudioLinkedRaceActor_link, (void*)AudioLinkedRaceActor_unlink, 0,
    (void*)AudioGessoActor_getPosition_thunk, (void*)AudioGessoActor_reset_thunk, (void*)AudioGessoActor_updateUserParam_thunk, (void*)AudioGessoActor_updateUserParam2_thunk,
    (void*)AudioGessoActor_disableConditional_thunk, (void*)AudioGessoActor_updateUserParam3_thunk, (void*)AudioLinkedRaceActor_setSoundParams, (void*)fn_1_1F6D90,
    (void*)AudioGessoActor_holdSoundLimited_thunk, (void*)AudioGessoActor_stopAllSound_thunk, (void*)AudioGessoActor_startNewSoundLimited_thunk, (void*)AudioRaceActor_startSound_807013A0,
    (void*)AudioRaceActor_holdSound_80701398, (void*)AudioRaceActor_stopSound, (void*)AudioGessoActor_startSound_thunk, (void*)AudioGessoActor_startSound_StartInfo__thunk,
    (void*)AudioGessoActor_holdSound_thunk, (void*)AudioGessoActor_holdSound_StartInfo__thunk, (void*)fn_1_1FEAE4, (void*)fn_1_1FEADC,
    (void*)fn_1_1F4ADC, (void*)AudioGessoActor_startNewSoundLimited, (void*)AudioGessoActor_holdSoundLimited, (void*)fn_1_1F4DA4,
    (void*)AudioGessoActor_startSound_8070516C, (void*)AudioGessoActor_startSound_807051E0, (void*)AudioGessoActor_holdSound_80705260, (void*)AudioGessoActor_holdSound_807052D4,
    (void*)AudioGessoActor_reset, (void*)AudioGessoActor_getPosition, (void*)AudioGessoActor_updateUserParam, (void*)AudioGessoActor_updateUserParam2,
    (void*)AudioGessoActor_disableConditional, (void*)AudioGessoActor_updateUserPar, (void*)fn_1_1FEAC4, (void*)fn_1_1FEAC8,
};
}
