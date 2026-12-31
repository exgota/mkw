#include <rk_types.h>

struct RandomSoundPicker {
    void** vtable;
    u8 state[20];
    u32 first;
    u32 last;
    u32 used;
    s16 usedCount;
    u8 count;
    u8 chance;
    bool initialized;
};

extern "C" {
extern void* lbl_1_data_29238[];
extern void* lbl_1_bss_7058;
void AudioRandomSoundPicker_destroy();
void __ct__Q24Util6RandomFv(RandomSoundPicker*);
u32 nextU32__Q24Util6RandomFUl(RandomSoundPicker*, u32);
bool fn_1_356C0C(void*, int);

RandomSoundPicker* AudioRandomSoundPicker_construct(RandomSoundPicker* self) {
    __ct__Q24Util6RandomFv(self);
    self->vtable = lbl_1_data_29238;
    self->initialized = false;
    return self;
}

void fn_1_356DAC(RandomSoundPicker*, u32, u32, u8);

RandomSoundPicker* fn_1_356D1C(RandomSoundPicker* self, u32 first, u32 last, u8 chance) {
    __ct__Q24Util6RandomFv(self);
    self->vtable = lbl_1_data_29238;
    fn_1_356DAC(self, first, last, chance);
    return self;
}

void fn_1_356DAC(RandomSoundPicker* self, u32 first, u32 last, u8 chance) {
    self->first = first;
    self->last = -1;
    self->used = 0;
    self->usedCount = 0;
    self->count = last - first + 1;
    self->chance = chance;
    self->initialized = true;
}

u32 fn_1_356DE0(RandomSoundPicker* self) {
    if (self->usedCount >= self->count)
        return -1;
    if (!fn_1_356C0C(lbl_1_bss_7058, self->chance))
        return -1;

    u32 sound = self->last;
    if (self->count == 1)
        return self->first;
    if (self->count == 2) {
        sound = self->first + nextU32__Q24Util6RandomFUl(self, 2);
    } else {
        int remaining = self->count - self->usedCount;
        if (remaining == 1) {
            for (int i = 0; i < self->count; i++)
                if ((1 << i) & ~self->used)
                    sound = self->first + i;
        } else {
            while (self->last == sound) {
                int selected = nextU32__Q24Util6RandomFUl(self, remaining);
                int index = 0;
                for (int i = 0; i < self->count; i++) {
                    if ((1 << i) & ~self->used) {
                        if (index == selected)
                            sound = self->first + i;
                        ++index;
                    }
                }
            }
        }
    }
    return sound;
}

u32 fn_1_356F40(RandomSoundPicker* self) {
    if (self->usedCount >= self->count)
        return -1;
    if (!fn_1_356C0C(lbl_1_bss_7058, self->chance))
        return -1;
    if (self->count == 1)
        return self->first;
    for (int i = 0; i < self->count; i++)
        if ((1 << i) & ~self->used)
            return self->first + i;
    return -1;
}

u32 fn_1_356FF0(RandomSoundPicker* self) {
    if (!fn_1_356C0C(lbl_1_bss_7058, self->chance))
        return -1;
    u32 sound = self->first + nextU32__Q24Util6RandomFUl(self, self->count);
    return sound;
}

u32 fn_1_35704C(RandomSoundPicker* self) {
    if (!fn_1_356C0C(lbl_1_bss_7058, self->chance))
        return -1;
    u32 sound = self->last;
    if (self->count == 1)
        return self->first;
    if (self->count == 2) {
        if (sound == -1)
            sound = self->first + nextU32__Q24Util6RandomFUl(self, 2);
        else if (sound == self->first)
            sound = self->first + 1;
        else
            sound = self->first;
    } else {
        while (self->last == sound)
            sound = self->first + nextU32__Q24Util6RandomFUl(self, self->count);
    }
    return sound;
}

void fn_1_357118(RandomSoundPicker* self, u32 sound, bool reset) {
    if (sound == -1)
        return;
    if (self->count < 2)
        return;
    u32 bit = 1 << (sound - self->first);
    if (!(self->used & bit)) {
        self->used |= bit;
        ++self->usedCount;
    }
    if (reset && self->usedCount >= self->count) {
        self->used = 0;
        self->usedCount = 0;
    }
    self->last = sound;
}

void fn_1_35718C(RandomSoundPicker* self) {
    self->used = 0;
    self->usedCount = 0;
}

int fn_1_35719C(RandomSoundPicker* self, u32 sound) {
    if (sound < self->first)
        return -1;
    if (sound > self->first + self->count - 1)
        return -1;
    return sound - self->first;
}

bool fn_1_3571D0(RandomSoundPicker* self, u32 sound) {
    if (sound < self->first)
        return false;
    if (sound > self->first + self->count - 1)
        return false;
    u32 bit = 1 << fn_1_35719C(self, sound);
    return (bit & self->used) != 0;
}

void fn_1_357238(RandomSoundPicker* self, u32 sound) {
    if (sound < self->first)
        return;
    if (sound > self->first + self->count - 1)
        return;
    if (fn_1_3571D0(self, sound)) {
        u32 bit = 1 << fn_1_35719C(self, sound);
        self->used &= ~bit;
        --self->usedCount;
    }
}

void fn_1_3572F0(RandomSoundPicker* self, RandomSoundPicker* other) {
    self->first = other->first;
    self->last = other->last;
    self->used = other->used;
    self->usedCount = other->usedCount;
    self->count = other->count;
    self->chance = other->chance;
}

u32 fn_1_357324(RandomSoundPicker* self, u32 limit) {
    return nextU32__Q24Util6RandomFUl(self, limit);
}

u32 fn_1_357328(RandomSoundPicker* self, u32 limit) {
    return nextU32__Q24Util6RandomFUl(self, limit);
}

void* lbl_1_data_29238[] = {0, 0, (void*)AudioRandomSoundPicker_destroy, 0};
}
