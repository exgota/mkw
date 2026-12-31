#include <rk_types.h>

struct CharacterActor {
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
    virtual void v30();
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
    virtual void vE8();
    virtual void vEC();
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
    virtual void* play(u32);
};

struct SoundManager {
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
    virtual void v30();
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
    virtual void* play(void*, u32);
};

struct RandomCharacterPicker {
    void** vtable;
    u8 state[0x28];
    CharacterActor* actor;
};

extern "C" {
extern void* lbl_1_data_29248[];
extern SoundManager* sInstance__Q25Audio7Manager;
void AudioRandomCharacterPicker_destroy();
void AudioRandomSoundPicker_construct(RandomCharacterPicker*);
void fn_1_356DAC(RandomCharacterPicker*, u32, u32, u8);
void fn_1_357118(RandomCharacterPicker*, u32, bool);
u32 fn_1_356DE0(RandomCharacterPicker*);
u32 fn_1_356F40(RandomCharacterPicker*);
u32 fn_1_356FF0(RandomCharacterPicker*);
u32 fn_1_35704C(RandomCharacterPicker*);

RandomCharacterPicker* AudioRandomCharacterPicker_construct(RandomCharacterPicker* self) {
    AudioRandomSoundPicker_construct(self);
    self->vtable = lbl_1_data_29248;
    self->actor = 0;
    return self;
}

RandomCharacterPicker* fn_1_357370(RandomCharacterPicker* self, u32 first, u32 last,
                                  u8 chance, CharacterActor* actor) {
    AudioRandomSoundPicker_construct(self);
    self->actor = actor;
    self->vtable = lbl_1_data_29248;
    fn_1_356DAC(self, first, last, chance);
    return self;
}

void fn_1_3573D4(RandomCharacterPicker* self, u32 first, u32 last, u8 chance, CharacterActor* actor) {
    self->actor = actor;
    fn_1_356DAC(self, first, last, chance);
}

void* fn_1_3576DC(RandomCharacterPicker* self, u32 sound, void* player);

void* fn_1_3573DC(RandomCharacterPicker* self, void* player) {
    u32 sound = fn_1_356DE0(self);
    void* handle = 0;
    if (sound != -1) {
        if (self->actor)
            handle = self->actor->play(sound);
        else
            handle = sInstance__Q25Audio7Manager->play(player, sound);
        if (handle)
            fn_1_357118(self, sound, true);
    }
    return handle;
}

void* fn_1_35749C(RandomCharacterPicker* self, void* player) {
    u32 sound = fn_1_356F40(self);
    void* handle = 0;
    if (sound != -1) {
        if (self->actor)
            handle = self->actor->play(sound);
        else
            handle = sInstance__Q25Audio7Manager->play(player, sound);
        if (handle)
            fn_1_357118(self, sound, true);
    }
    return handle;
}

void* fn_1_35755C(RandomCharacterPicker* self, void* player) {
    u32 sound = fn_1_356FF0(self);
    void* handle = 0;
    if (sound != -1) {
        if (self->actor)
            handle = self->actor->play(sound);
        else
            handle = sInstance__Q25Audio7Manager->play(player, sound);
        if (handle)
            fn_1_357118(self, sound, true);
    }
    return handle;
}

void* fn_1_35761C(RandomCharacterPicker* self, void* player) {
    u32 sound = fn_1_35704C(self);
    void* handle = 0;
    if (sound != -1) {
        if (self->actor)
            handle = self->actor->play(sound);
        else
            handle = sInstance__Q25Audio7Manager->play(player, sound);
        if (handle)
            fn_1_357118(self, sound, true);
    }
    return handle;
}

void* fn_1_3576DC(RandomCharacterPicker* self, u32 sound, void* player) {
    void* handle = 0;
    if (sound != -1) {
        if (self->actor)
            handle = self->actor->play(sound);
        else
            handle = sInstance__Q25Audio7Manager->play(player, sound);
        if (handle)
            fn_1_357118(self, sound, true);
    }
    return handle;
}

void* lbl_1_data_29248[] = {
    0, 0, (void*)AudioRandomCharacterPicker_destroy, (void*)fn_1_3573DC, (void*)fn_1_35749C,
    (void*)fn_1_35755C, (void*)fn_1_35761C, 0
};
}
