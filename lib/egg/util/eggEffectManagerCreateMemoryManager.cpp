// MemoryManager creation for EGG's effect manager.
// Layout and logic adapted from the CC0 ogws nw4r/ef/ef_memorymanagerimpl.h.
#include <rk_types.h>
#include <nw4r/ut/utInlines.hpp>

namespace EGG {
class Heap {
public:
    static Heap* sCurrentHeap;
    static void* alloc(u32 size, int align, Heap* heap);
};
} // namespace EGG

namespace nw4r {
namespace ef {
class EffectSystem {
public:
    static EffectSystem* GetInstance();
    void Initialize(u32 maxGroupID);
    void* mMemoryManager;
};
} // namespace ef
} // namespace nw4r

void* operator new(size_t size, EGG::Heap* heap, int align);

#pragma explicit_zero_data on
extern "C" {
void MemoryManager_destroy();
void MemoryManager_GarbageCollection();
void AllocEffect__13MemoryManagerFv();
void FreeEffect__13MemoryManagerFPv();
void GetNumAllocEffect__13MemoryManagerCFv();
void GetNumActiveEffect__13MemoryManagerCFv();
void GetNumFreeEffect__13MemoryManagerCFv();
void AllocEmitter__13MemoryManagerFv();
void FreeEmitter__13MemoryManagerFPv();
void GetNumAllocEmitter__13MemoryManagerCFv();
void GetNumActiveEmitter__13MemoryManagerCFv();
void GetNumFreeEmitter__13MemoryManagerCFv();
void AllocParticleManager__13MemoryManagerFv();
void FreeParticleManager__13MemoryManagerFPv();
void GetNumAllocParticleManager__13MemoryManagerCFv();
void GetNumActiveParticleManager__13MemoryManagerCFv();
void GetNumFreeParticleManager__13MemoryManagerCFv();
void AllocParticle__13MemoryManagerFv();
void FreeParticle__13MemoryManagerFPv();
void GetNumAllocParticle__13MemoryManagerCFv();
void GetNumActiveParticle__13MemoryManagerCFv();
void GetNumFreeParticle__13MemoryManagerCFv();
void AllocHeap__13MemoryManagerFUl();
void FreeHeap__13MemoryManagerFPv();

void* lbl_802A2E70[26] = {
    0,
    0,
    (void*)MemoryManager_destroy,
    (void*)MemoryManager_GarbageCollection,
    (void*)AllocEffect__13MemoryManagerFv,
    (void*)FreeEffect__13MemoryManagerFPv,
    (void*)GetNumAllocEffect__13MemoryManagerCFv,
    (void*)GetNumActiveEffect__13MemoryManagerCFv,
    (void*)GetNumFreeEffect__13MemoryManagerCFv,
    (void*)AllocEmitter__13MemoryManagerFv,
    (void*)FreeEmitter__13MemoryManagerFPv,
    (void*)GetNumAllocEmitter__13MemoryManagerCFv,
    (void*)GetNumActiveEmitter__13MemoryManagerCFv,
    (void*)GetNumFreeEmitter__13MemoryManagerCFv,
    (void*)AllocParticleManager__13MemoryManagerFv,
    (void*)FreeParticleManager__13MemoryManagerFPv,
    (void*)GetNumAllocParticleManager__13MemoryManagerCFv,
    (void*)GetNumActiveParticleManager__13MemoryManagerCFv,
    (void*)GetNumFreeParticleManager__13MemoryManagerCFv,
    (void*)AllocParticle__13MemoryManagerFv,
    (void*)FreeParticle__13MemoryManagerFPv,
    (void*)GetNumAllocParticle__13MemoryManagerCFv,
    (void*)GetNumActiveParticle__13MemoryManagerCFv,
    (void*)GetNumFreeParticle__13MemoryManagerCFv,
    (void*)AllocHeap__13MemoryManagerFUl,
    (void*)FreeHeap__13MemoryManagerFPv,
};
#pragma explicit_zero_data reset
void fn_8022500C(void* self);
u32 fn_80224FF4(u32 a, u32 b);
void* fn_80224E94(u32 size, void* buffer);
void* fn_80224E9C(u32 size, void* buffer);
void* fn_80224DF0(void* self, int num, void* buffer);
void* fn_80224D4C(void* self, int num, void* buffer);
void* fn_80224CA8(void* self, int num, void* buffer);
void* MemoryManagerTmp_construct(void* self, int num, void* buffer);
void* __construct_new_array(void* ptr, void (*ctor)(), void (*dtor)(), u32 elemSize, u32 count);
void __ct__Q34nw4r2ef6EffectFv();
void __dt__Q34nw4r2ef6EffectFv();
void __ct__Q34nw4r2ef7EmitterFv();
void __dt__Q34nw4r2ef7EmitterFv();
void EGG_ExpParticleManager_construct();
void EGG_ExpParticleManager_destroy();
void __ct__Q34nw4r2ef8ParticleFv();
void __dt__Q34nw4r2ef8ParticleFv();
}

struct EffectManagerData {
    u32 mGroupNum;
    u8 _04[0x28];
    void* mMemBuf;
};

struct EffectMemoryManagerParam {
    EGG::Heap* mHeap;
    u32 mMaxEffect;
    u32 mMaxEmitter;
    u32 mMaxParticleManager;
    u32 mMaxParticle;
};

struct MemInfo {
    MemInfo* prev;
    MemInfo* next;
    MemInfo* chainPrev;
    MemInfo* chainNext;
    u32 size;
    bool active;
    u8 pad[3];
};

class MemoryManagerVirtual {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void* AllocHeap(u32 size);
};

class MemoryManagerObj {
public:
    void* mVtable;
    int mLeastEffect;
    int mMaxEffect;
    void* mEffectOM;
    int mLeastEmitter;
    int mMaxEmitter;
    void* mEmitterOM;
    int mLeastParticleManager;
    int mMaxParticleManager;
    void* mParticleManagerOM;
    int mLeastParticle;
    int mMaxParticle;
    void* mParticleOM;
    void* mHeapStartAddr;
    void* mHeapEndAddr;
    MemInfo* mActiveMem;
    MemInfo* mFreeMem;
    MemInfo* mFreeMemTail;
    MemInfo* mAllChain;

    void* AllocHeap(u32 size) {
        return reinterpret_cast<MemoryManagerVirtual*>(this)->AllocHeap(size);
    }

    static u32 CalcMemorySize(u16 maxEffect, u16 maxEmitter, u16 maxParticleManager,
                              u16 maxParticle, u32 maxGroupID) {
        return ROUND_UP(sizeof(MemInfo), 32) + nw4r::ut::RoundUp<u32>(maxEffect * 0xA0U + 32, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + nw4r::ut::RoundUp<u32>(maxEmitter * 0x138U + 32, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + nw4r::ut::RoundUp<u32>(maxParticleManager * 0xDCU + 32, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + nw4r::ut::RoundUp<u32>(maxParticle * 0xE8U + 32, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + nw4r::ut::RoundUp<u32>(maxGroupID * 0x1CU + 32, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + ROUND_UP(0x24U, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + ROUND_UP(0x24U, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + ROUND_UP(0x24U, 32) +
               ROUND_UP(sizeof(MemInfo), 32) + ROUND_UP(0x24U, 32);
    }

    MemoryManagerObj(void* pStartAddr, u32 size, int maxEffect, int maxEmitter,
                     int maxParticleManager, int maxParticle) {
        fn_8022500C(this);
        mVtable = lbl_802A2E70;

        u32 headerSize = fn_80224FF4(sizeof(MemInfo), 32);

        mLeastEffect = 0;
        mLeastEmitter = 0;
        mLeastParticleManager = 0;
        mLeastParticle = 0;

        mMaxEffect = 0;
        mMaxEmitter = 0;
        mMaxParticleManager = 0;
        mMaxParticle = 0;

        mEffectOM = NULL;
        mEmitterOM = NULL;
        mParticleManagerOM = NULL;
        mParticleOM = NULL;

        mActiveMem = NULL;
        mFreeMem = NULL;
        mFreeMemTail = NULL;
        mAllChain = NULL;

        mHeapEndAddr = static_cast<u8*>(pStartAddr) + size;
        mHeapStartAddr =
            reinterpret_cast<void*>(fn_80224FF4(reinterpret_cast<u32>(pStartAddr), 32));

        mLeastEffect = maxEffect;
        mLeastEmitter = maxEmitter;
        mLeastParticleManager = maxParticleManager;
        mLeastParticle = maxParticle;

        mMaxEffect = mLeastEffect;
        mMaxEmitter = mLeastEmitter;
        mMaxParticleManager = mLeastParticleManager;
        mMaxParticle = mLeastParticle;

        mFreeMem = static_cast<MemInfo*>(mHeapStartAddr);
        mFreeMem->prev = NULL;
        mFreeMem->next = NULL;
        mFreeMem->chainPrev = NULL;
        mFreeMem->chainNext = NULL;
        mFreeMem->active = false;
        mFreeMem->size =
            static_cast<u8*>(mHeapEndAddr) - static_cast<u8*>(mHeapStartAddr) - headerSize;

        mAllChain = mFreeMem;
        mActiveMem = NULL;

        int numEffects = mLeastEffect;
        void* pEffects = NULL;
        if (numEffects > 0) {
            void* raw = AllocHeap(static_cast<u32>(numEffects) * 0xA0U + 32);
            void* arr = fn_80224E9C(numEffects * 0xA0 + 0x10, raw);
            pEffects = __construct_new_array(arr, __ct__Q34nw4r2ef6EffectFv,
                                             __dt__Q34nw4r2ef6EffectFv, 0xA0, numEffects);
        }
        void* om = fn_80224E94(0x24, AllocHeap(0x24));
        if (om != NULL) {
            om = fn_80224DF0(om, mLeastEffect, pEffects);
        }
        mEffectOM = om;

        int numEmitters = mLeastEmitter;
        void* pEmitters = NULL;
        if (numEmitters > 0) {
            void* raw = AllocHeap(static_cast<u32>(numEmitters) * 0x138U + 32);
            void* arr = fn_80224E9C(numEmitters * 0x138 + 0x10, raw);
            pEmitters = __construct_new_array(arr, __ct__Q34nw4r2ef7EmitterFv,
                                              __dt__Q34nw4r2ef7EmitterFv, 0x138, numEmitters);
        }
        om = fn_80224E94(0x24, AllocHeap(0x24));
        if (om != NULL) {
            om = fn_80224D4C(om, mLeastEmitter, pEmitters);
        }
        mEmitterOM = om;

        int numPM = mLeastParticleManager;
        void* pPM = NULL;
        if (numPM > 0) {
            void* raw = AllocHeap(static_cast<u32>(numPM) * 0xDCU + 32);
            void* arr = fn_80224E9C(numPM * 0xDC + 0x10, raw);
            pPM = __construct_new_array(arr, EGG_ExpParticleManager_construct,
                                        EGG_ExpParticleManager_destroy, 0xDC, numPM);
        }
        om = fn_80224E94(0x24, AllocHeap(0x24));
        if (om != NULL) {
            om = fn_80224CA8(om, mLeastParticleManager, pPM);
        }
        mParticleManagerOM = om;

        int numParticles = mLeastParticle;
        void* pParticles = NULL;
        if (numParticles > 0) {
            void* raw = AllocHeap(static_cast<u32>(numParticles) * 0xE8U + 32);
            void* arr = fn_80224E9C(numParticles * 0xE8 + 0x10, raw);
            pParticles = __construct_new_array(arr, __ct__Q34nw4r2ef8ParticleFv,
                                               __dt__Q34nw4r2ef8ParticleFv, 0xE8, numParticles);
        }
        om = fn_80224E94(0x24, AllocHeap(0x24));
        if (om != NULL) {
            om = MemoryManagerTmp_construct(om, mLeastParticle, pParticles);
        }
        mParticleOM = om;
    }
};

extern "C" u32 EffectManager_createMemoryManager(EffectManagerData* self,
                                                 EffectMemoryManagerParam* param) {
    if (param->mHeap == NULL) {
        param->mHeap = EGG::Heap::sCurrentHeap;
    }

    u32 size = MemoryManagerObj::CalcMemorySize(
        param->mMaxEffect, param->mMaxEmitter, param->mMaxParticleManager, param->mMaxParticle,
        self->mGroupNum);

    self->mMemBuf = EGG::Heap::alloc(size, 0x20, param->mHeap);

    MemoryManagerObj* memMgr = new (param->mHeap, 4) MemoryManagerObj(
        self->mMemBuf, size, param->mMaxEffect, param->mMaxEmitter,
        param->mMaxParticleManager, param->mMaxParticle);

    nw4r::ef::EffectSystem* sys = nw4r::ef::EffectSystem::GetInstance();
    u32 groupNum = self->mGroupNum;
    sys->mMemoryManager = memMgr;
    if (memMgr != NULL) {
        sys->Initialize(groupNum);
    }

    return size;
}
