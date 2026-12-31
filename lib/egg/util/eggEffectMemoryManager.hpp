#ifndef EGG_EFFECT_MEMORY_MANAGER_HPP
#define EGG_EFFECT_MEMORY_MANAGER_HPP
// Layout and methods adapted from the CC0 ogws nw4r/ef/ef_memorymanager
// headers; MKW builds EGG's copy of MemoryManager in the global namespace.
#include <rk_types.h>

#include <nw4r/ut/utList.hpp>

namespace nw4r {
namespace ef {

class Effect;
class Emitter;
class Particle;
class ParticleManager;

} // namespace ef
} // namespace nw4r

// Object pool used for each of the four effect object types.
template <typename T> class MemoryManagerTmp {
public:
    T* mHead;                   // at 0x0
    nw4r::ut::List mFreeList;   // at 0x4
    nw4r::ut::List mLeasedList; // at 0x10
    int mStructSize;            // at 0x1C

    virtual void AssignObjectID(void* pObj); // at 0x8

    T* Alloc() {
        void* pPtr = nw4r::ut::List_GetFirst(&mFreeList);
        if (pPtr == NULL) {
            return NULL;
        }

        AssignObjectID(pPtr);
        nw4r::ut::List_Remove(&mFreeList, pPtr);
        nw4r::ut::List_Append(&mLeasedList, pPtr);

        return static_cast<T*>(pPtr);
    }

    void Free(T* pObj) {
        nw4r::ut::List_Remove(&mLeasedList, pObj);
        nw4r::ut::List_Append(&mFreeList, pObj);
    }

    u32 GetNumAllocObject() const {
        return GetNumActiveObject() + GetNumFreeObject();
    }

    u32 GetNumActiveObject() const {
        return mLeasedList.count;
    }

    u32 GetNumFreeObject() const {
        return mFreeList.count;
    }
};

typedef nw4r::ef::Effect TEffect;
typedef nw4r::ef::Emitter TEmitter;
typedef nw4r::ef::ParticleManager TParticleManager;
typedef nw4r::ef::Particle TParticle;
typedef MemoryManagerTmp<TEffect> TEffectOM;
typedef MemoryManagerTmp<TEmitter> TEmitterOM;
typedef MemoryManagerTmp<TParticleManager> TParticleManagerOM;
typedef MemoryManagerTmp<TParticle> TParticleOM;

class MemoryManager {
public:
    struct MemInfo {
        MemInfo* prev;      // at 0x0
        MemInfo* next;      // at 0x4
        MemInfo* chainPrev; // at 0x8
        MemInfo* chainNext; // at 0xC
        u32 size;           // at 0x10
        bool active;        // at 0x14
        u8 PADDING_0x15[3]; // at 0x15
    };

    virtual ~MemoryManager();         // at 0x8
    virtual void GarbageCollection(); // at 0xC
    virtual TEffect* AllocEffect();
    virtual void FreeEffect(void* pObj);
    virtual u32 GetNumAllocEffect() const;
    virtual u32 GetNumActiveEffect() const;
    virtual u32 GetNumFreeEffect() const;
    virtual TEmitter* AllocEmitter();
    virtual void FreeEmitter(void* pObj);
    virtual u32 GetNumAllocEmitter() const;
    virtual u32 GetNumActiveEmitter() const;
    virtual u32 GetNumFreeEmitter() const;
    virtual TParticleManager* AllocParticleManager();
    virtual void FreeParticleManager(void* pObj);
    virtual u32 GetNumAllocParticleManager() const;
    virtual u32 GetNumActiveParticleManager() const;
    virtual u32 GetNumFreeParticleManager() const;
    virtual TParticle* AllocParticle();
    virtual void FreeParticle(void* pObj);
    virtual u32 GetNumAllocParticle() const;
    virtual u32 GetNumActiveParticle() const;
    virtual u32 GetNumFreeParticle() const;
    virtual void FreeHeap(void* pPtr);
    virtual void* AllocHeap(u32 size);

    int mLeastEffect;                       // at 0x4
    int mMaxEffect;                         // at 0x8
    TEffectOM* mEffectOM;                   // at 0xC
    int mLeastEmitter;                      // at 0x10
    int mMaxEmitter;                        // at 0x14
    TEmitterOM* mEmitterOM;                 // at 0x18
    int mLeastParticleManager;              // at 0x1C
    int mMaxParticleManager;                // at 0x20
    TParticleManagerOM* mParticleManagerOM; // at 0x24
    int mLeastParticle;                     // at 0x28
    int mMaxParticle;                       // at 0x2C
    TParticleOM* mParticleOM;               // at 0x30
    void* mHeapStartAddr;                   // at 0x34
    void* mHeapEndAddr;                     // at 0x38
    MemInfo* mActiveMem;                    // at 0x3C
    MemInfo* mFreeMem;                      // at 0x40
    MemInfo* mFreeMemTail;                  // at 0x44
    MemInfo* mAllChain;                     // at 0x48
};

#endif
