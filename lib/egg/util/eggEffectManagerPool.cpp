// Pool constructors of the effect memory manager. Layout adapted from the CC0
// ogws nw4r/ef/ef_memorymanager headers.
#include <nw4r/ut/utList.hpp>

#pragma explicit_zero_data on
extern "C" {

void fn_80225304();
void fn_802252F4();
void fn_802252E4();
void fn_802252D4();

void* lbl_802A2ED8[3] = {0, 0, (void*)fn_80225304};
void* lbl_802A2EE4[3] = {0, 0, (void*)fn_802252F4};
void* lbl_802A2EF0[3] = {0, 0, (void*)fn_802252E4};
void* lbl_802A2EFC[3] = {0, 0, (void*)fn_802252D4};

}
#pragma explicit_zero_data reset

struct EffectPool {
    u8* mHead;
    nw4r::ut::List mFreeList;
    nw4r::ut::List mLeasedList;
    int mStructSize;
    void* mVtable;
};

struct EffectPoolEntry {
    u8 _00[8];
    u32 mId;
};

#define EGG_EFFECT_POOL_CTOR(name, vtable, size)                               \
    extern "C" EffectPool* name(EffectPool* self, u32 num, u8* buffer) {       \
        self->mVtable = vtable;                                                \
        nw4r::ut::List_Init(&self->mFreeList, 0);                              \
        nw4r::ut::List_Init(&self->mLeasedList, 0);                            \
        self->mStructSize = size;                                              \
        u8* obj = buffer;                                                      \
        self->mHead = obj;                                                     \
        for (u32 i = 0; i < num; i++) {                                        \
            reinterpret_cast<EffectPoolEntry*>(obj)->mId = i;                  \
            nw4r::ut::List_Append(&self->mFreeList, obj);                      \
            obj += size;                                                       \
        }                                                                      \
        return self;                                                           \
    }

extern "C" void* MemoryManagerBase_destroy(void* self, int flag) {
    if (self != NULL) {
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

EGG_EFFECT_POOL_CTOR(MemoryManagerTmp_construct, lbl_802A2ED8, 0xE8)
EGG_EFFECT_POOL_CTOR(fn_80224CA8, lbl_802A2EE4, 0xDC)
EGG_EFFECT_POOL_CTOR(fn_80224D4C, lbl_802A2EF0, 0x138)
EGG_EFFECT_POOL_CTOR(fn_80224DF0, lbl_802A2EFC, 0xA0)

extern "C" void* fn_80224E94(u32, void* buffer) {
    return buffer;
}

extern "C" void* fn_80224E9C(u32, void* buffer) {
    return buffer;
}
