#include "eggEffectMemoryManager.hpp"

namespace {

struct ActivityListLayout {
    nw4r::ut::List mActiveList;  // at 0x0
    nw4r::ut::List mClosingList; // at 0xC
    u16 mActiveCount;            // at 0x18
    u16 mClosingCount;           // at 0x1A
};

struct EffectSystemLayout {
    u8 pad_0x00[0xC018];
    ActivityListLayout* mActivityList; // at 0xC018
};

struct EffectLayout {
    u8 pad_0x00[0x0C];
    s32 mLifeStatus;                // at 0x0C
    u32 mRefCount;                  // at 0x10
    u8 pad_0x14[0x0C];
    EffectSystemLayout* mManagerES; // at 0x20
    ActivityListLayout mActivityList; // at 0x24 (mClosingList at 0x30)
    u32 mGroupID;                   // at 0x40
};

struct EmitterLayout {
    u8 pad_0x00[0x0C];
    s32 mLifeStatus;          // at 0x0C
    u32 mRefCount;            // at 0x10
    u8 pad_0x14[0xA8];
    EffectLayout* mManagerEF; // at 0xBC
    ActivityListLayout mActivityList; // at 0xC0 (mClosingList at 0xCC)
};

struct ParticleManagerLayout {
    u8 pad_0x00[0x0C];
    s32 mLifeStatus;           // at 0x0C
    u32 mRefCount;             // at 0x10
    u8 pad_0x14[0x0C];
    EmitterLayout* mManagerEM; // at 0x20
    u8 pad_0x24[0x14];
    ActivityListLayout mActivityList; // at 0x38 (mClosingList at 0x44)
};

struct ParticleLayout {
    u8 pad_0x00[0xC8];
    ParticleManagerLayout* mParticleManager; // at 0xC8
};

static inline void CollectParticleManagers(TParticleManagerOM* om) {
    void* pPtr = nw4r::ut::List_GetFirst(&om->mLeasedList);
    if (pPtr == NULL) {
        return;
    }

    void* pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    while (pPtr != NULL) {
        ParticleManagerLayout* pObj = static_cast<ParticleManagerLayout*>(pPtr);
        if (pObj->mLifeStatus == 3 && pObj->mRefCount == 0) {
            nw4r::ut::List_Remove(&pObj->mManagerEM->mActivityList.mClosingList, pObj);
            nw4r::ut::List_Remove(&om->mLeasedList, pObj);
            nw4r::ut::List_Append(&om->mFreeList, pObj);
        }
        pPtr = pNext;
        pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    }
}

static inline void CollectEmitters(TEmitterOM* om) {
    void* pPtr = nw4r::ut::List_GetFirst(&om->mLeasedList);
    if (pPtr == NULL) {
        return;
    }

    void* pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    while (pPtr != NULL) {
        EmitterLayout* pObj = static_cast<EmitterLayout*>(pPtr);
        if (pObj->mLifeStatus == 3 && pObj->mRefCount == 0) {
            nw4r::ut::List_Remove(&pObj->mManagerEF->mActivityList.mClosingList, pObj);
            nw4r::ut::List_Remove(&om->mLeasedList, pObj);
            nw4r::ut::List_Append(&om->mFreeList, pObj);
        }
        pPtr = pNext;
        pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    }
}

static inline void CollectEffects(TEffectOM* om) {
    void* pPtr = nw4r::ut::List_GetFirst(&om->mLeasedList);
    if (pPtr == NULL) {
        return;
    }

    void* pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    while (pPtr != NULL) {
        EffectLayout* pObj = static_cast<EffectLayout*>(pPtr);
        if (pObj->mLifeStatus == 3 && pObj->mRefCount == 0) {
            nw4r::ut::List_Remove(
                &pObj->mManagerES->mActivityList[pObj->mGroupID].mClosingList, pObj);
            nw4r::ut::List_Remove(&om->mLeasedList, pObj);
            nw4r::ut::List_Append(&om->mFreeList, pObj);
        }
        pPtr = pNext;
        pNext = nw4r::ut::List_GetNext(&om->mLeasedList, pPtr);
    }
}

} // namespace

extern "C" void MemoryManager_GarbageCollection(MemoryManager* self) {
    void* pPtr = nw4r::ut::List_GetFirst(&self->mParticleManagerOM->mLeasedList);
    while (pPtr != NULL) {
        void* pNext = nw4r::ut::List_GetNext(&self->mParticleManagerOM->mLeasedList, pPtr);
        ParticleManagerLayout* pMgr = static_cast<ParticleManagerLayout*>(pPtr);
        nw4r::ut::List* pClosing = &pMgr->mActivityList.mClosingList;
        for (ParticleLayout* pPtcl = static_cast<ParticleLayout*>(pClosing->head);
             pPtcl != NULL;) {
            ParticleLayout* pNextPtcl = static_cast<ParticleLayout*>(
                reinterpret_cast<nw4r::ut::Node*>(
                    reinterpret_cast<u8*>(pPtcl) + pClosing->intrusion_offset)->succ);
            nw4r::ut::List_Remove(&pPtcl->mParticleManager->mActivityList.mClosingList, pPtcl);
            nw4r::ut::List_Remove(&self->mParticleOM->mLeasedList, pPtcl);
            nw4r::ut::List_Append(&self->mParticleOM->mFreeList, pPtcl);
            pPtcl = pNextPtcl;
        }
        pPtr = pNext;
    }

    if (self->mParticleManagerOM != NULL) {
        CollectParticleManagers(self->mParticleManagerOM);
    }

    if (self->mEmitterOM != NULL) {
        CollectEmitters(self->mEmitterOM);
    }

    if (self->mEffectOM != NULL) {
        CollectEffects(self->mEffectOM);
    }
}
