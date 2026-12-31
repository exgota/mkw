#include "eggEffectMemoryManager.hpp"

#include <nw4r/ut/utInlines.hpp>

TEffect* MemoryManager::AllocEffect() {
    if (mEffectOM == NULL) {
        return NULL;
    } else {
        return mEffectOM->Alloc();
    }
}

void MemoryManager::FreeEffect(void* pObj) {
    if (mEffectOM != NULL) {
        mEffectOM->Free(static_cast<TEffect*>(pObj));
    }
}

u32 MemoryManager::GetNumAllocEffect() const {
    if (mEffectOM == NULL) {
        return 0;
    } else {
        return mEffectOM->GetNumAllocObject();
    }
}

u32 MemoryManager::GetNumActiveEffect() const {
    if (mEffectOM == NULL) {
        return 0;
    } else {
        return mEffectOM->GetNumActiveObject();
    }
}

u32 MemoryManager::GetNumFreeEffect() const {
    if (mEffectOM == NULL) {
        return 0;
    } else {
        return mEffectOM->GetNumFreeObject();
    }
}

TEmitter* MemoryManager::AllocEmitter() {
    if (mEmitterOM == NULL) {
        return NULL;
    } else {
        return mEmitterOM->Alloc();
    }
}

void MemoryManager::FreeEmitter(void* pObj) {
    if (mEmitterOM != NULL) {
        mEmitterOM->Free(static_cast<TEmitter*>(pObj));
    }
}

u32 MemoryManager::GetNumAllocEmitter() const {
    if (mEmitterOM == NULL) {
        return 0;
    } else {
        return mEmitterOM->GetNumAllocObject();
    }
}

u32 MemoryManager::GetNumActiveEmitter() const {
    if (mEmitterOM == NULL) {
        return 0;
    } else {
        return mEmitterOM->GetNumActiveObject();
    }
}

u32 MemoryManager::GetNumFreeEmitter() const {
    if (mEmitterOM == NULL) {
        return 0;
    } else {
        return mEmitterOM->GetNumFreeObject();
    }
}

TParticleManager* MemoryManager::AllocParticleManager() {
    if (mParticleManagerOM == NULL) {
        return NULL;
    } else {
        return mParticleManagerOM->Alloc();
    }
}

void MemoryManager::FreeParticleManager(void* pObj) {
    if (mParticleManagerOM != NULL) {
        mParticleManagerOM->Free(static_cast<TParticleManager*>(pObj));
    }
}

u32 MemoryManager::GetNumAllocParticleManager() const {
    if (mParticleManagerOM == NULL) {
        return 0;
    } else {
        return mParticleManagerOM->GetNumAllocObject();
    }
}

u32 MemoryManager::GetNumActiveParticleManager() const {
    if (mParticleManagerOM == NULL) {
        return 0;
    } else {
        return mParticleManagerOM->GetNumActiveObject();
    }
}

u32 MemoryManager::GetNumFreeParticleManager() const {
    if (mParticleManagerOM == NULL) {
        return 0;
    } else {
        return mParticleManagerOM->GetNumFreeObject();
    }
}

TParticle* MemoryManager::AllocParticle() {
    if (mParticleOM == NULL) {
        return NULL;
    } else {
        return mParticleOM->Alloc();
    }
}

void MemoryManager::FreeParticle(void* pObj) {
    if (mParticleOM != NULL) {
        mParticleOM->Free(static_cast<TParticle*>(pObj));
    }
}

u32 MemoryManager::GetNumAllocParticle() const {
    if (mParticleOM == NULL) {
        return 0;
    } else {
        return mParticleOM->GetNumAllocObject();
    }
}

u32 MemoryManager::GetNumActiveParticle() const {
    if (mParticleOM == NULL) {
        return 0;
    } else {
        return mParticleOM->GetNumActiveObject();
    }
}

u32 MemoryManager::GetNumFreeParticle() const {
    if (mParticleOM == NULL) {
        return 0;
    } else {
        return mParticleOM->GetNumFreeObject();
    }
}

void MemoryManager::FreeHeap(void* pPtr) {
    u32 headerSize = nw4r::ut::RoundUp(sizeof(MemInfo), 32);

    MemInfo* pInfo =
        reinterpret_cast<MemInfo*>(static_cast<u8*>(pPtr) - headerSize);

    if (pInfo->prev != NULL) {
        pInfo->prev->next = pInfo->next;
    } else {
        mActiveMem = pInfo->next;
    }

    if (pInfo->next != NULL) {
        pInfo->next->prev = pInfo->prev;
    }

    MemInfo* pPrev = NULL;
    if (pInfo->chainPrev != NULL && !pInfo->chainPrev->active) {
        pPrev = pInfo->chainPrev;
    }

    MemInfo* pNext = NULL;
    if (pInfo->chainNext != NULL && !pInfo->chainNext->active) {
        pNext = pInfo->chainNext;
    }

    if (pPrev != NULL) {
        if (pNext != NULL) {
            if (pNext->prev != NULL) {
                pNext->prev->next = pNext->next;
            } else {
                mFreeMem = pNext->next;
            }

            if (pNext->next != NULL) {
                pNext->next->prev = pNext->prev;
            }

            pPrev->size +=
                pNext->size + pInfo->size + headerSize + headerSize;

            pPrev->chainNext = pNext->chainNext;

            if (pNext->chainNext != NULL) {
                pNext->chainNext->chainPrev = pPrev;
            }
        } else {
            pPrev->size += pInfo->size + headerSize;
            pPrev->chainNext = pInfo->chainNext;

            if (pInfo->chainNext != NULL) {
                pInfo->chainNext->chainPrev = pPrev;
            }
        }
    } else if (pNext != NULL) {
        if (pNext->prev != NULL) {
            pNext->prev->next = pInfo;
        } else {
            mFreeMem = pInfo;
        }

        if (pNext->next != NULL) {
            pNext->next->prev = pInfo;
        }

        pInfo->prev = pNext->prev;
        pInfo->next = pNext->next;
        pInfo->size += pNext->size + headerSize;
        pInfo->active = false;
        pInfo->chainNext = pNext->chainNext;

        if (pNext->chainNext != NULL) {
            pNext->chainNext->chainPrev = pPrev;
        }
    } else {
        if (mFreeMem != NULL) {
            mFreeMem->prev = pInfo;
        }

        pInfo->next = mFreeMem;
        pInfo->prev = 0;
        pInfo->active = false;
        mFreeMem = pInfo;
    }
}
