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

extern Entry lbl_1_data_160E8[];

u32 AudioObjectActor_startSoundLimited(u8*, u32, f32);
u32 AudioObjectActor_holdSoundLimited(u8*, u32, f32);
u32 AudioObjectActor_startNewSoundLimited(u8*, u32, f32);
void AudioObjectActor_updateUserParam3(u8*);
void AudioObjectActor_disableConditional(u8*);
void AudioObjectActor_update(u8*);
u32 AudioObjectActor_unlink(u8*);
void AudioObjectActor_link(u8*, u32, u32);

u32 AudioObjectActor_startNew_thunk(u8* p, u32 id, f32 value) { return AudioObjectActor_startSoundLimited(p - 0x94, id, value); }
u32 AudioObjectActor_holdSoundLimited_thunk(u8* p, u32 id, f32 value) { return AudioObjectActor_holdSoundLimited(p - 0x94, id, value); }
u32 AudioObjectActor_startSoundLimited_thunk(u8* p, u32 id, f32 value) { return AudioObjectActor_startNewSoundLimited(p - 0x94, id, value); }
void AudioObjectActor_updateUserParam3_thunk(u8* p) { AudioObjectActor_updateUserParam3(p - 0x94); }
void AudioObjectActor_disableConditional_thunk(u8* p) { AudioObjectActor_disableConditional(p - 0x94); }
void AudioObjectActor_update_thunk(u8* p) { AudioObjectActor_update(p - 0x94); }
u32 AudioObjectActor_unlink_thunk(u8* p) { return AudioObjectActor_unlink(p - 0x94); }
void AudioObjectActor_link_thunk(u8* p, u32 object, u32 id) { AudioObjectActor_link(p - 0x94, object, id); }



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




#pragma auto_inline reset
}
