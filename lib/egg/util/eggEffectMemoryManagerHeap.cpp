#include "eggEffectMemoryManager.hpp"

#include <nw4r/ut/utInlines.hpp>

void* MemoryManager::AllocHeap(u32 size) {
    u32 headerSize = nw4r::ut::RoundUp(sizeof(MemInfo), 32);
    size = nw4r::ut::RoundUp(size, 32);

    for (MemInfo* pIt = mFreeMem; pIt != NULL; pIt = pIt->next) {
        if (pIt->size < size) {
            continue;
        }

        if (pIt->size < size + headerSize + 32) {
            if (pIt->prev != NULL) {
                pIt->prev->next = pIt->next;
            } else {
                mFreeMem = pIt->next;
            }

            if (pIt->next != NULL) {
                pIt->next->prev = pIt->prev;
            }

            if (mActiveMem != NULL) {
                mActiveMem->prev = pIt;
            }

            pIt->next = mActiveMem;
            pIt->prev = NULL;
            pIt->active = true;
            mActiveMem = pIt;
        } else {
            MemInfo* pNewFree = reinterpret_cast<MemInfo*>(
                (reinterpret_cast<u8*>(pIt) + headerSize + size));

            pNewFree->prev = pIt->prev;
            pNewFree->next = pIt->next;
            pNewFree->size = pIt->size - size - headerSize;
            pNewFree->active = false;
            pNewFree->chainNext = pIt->chainNext;

            if (pIt->chainNext != NULL) {
                pIt->chainNext->chainPrev = pNewFree;
            }

            pNewFree->chainPrev = pIt;
            pIt->chainNext = pNewFree;

            if (pIt->prev != NULL) {
                pIt->prev->next = pNewFree;
            } else {
                mFreeMem = pNewFree;
            }

            if (pIt->next != NULL) {
                pNewFree->next->prev = pNewFree;
            }

            if (mActiveMem != NULL) {
                mActiveMem->prev = pIt;
            }

            pIt->next = mActiveMem;
            pIt->prev = NULL;
            pIt->size = size;
            pIt->active = true;
            mActiveMem = pIt;
        }

        return reinterpret_cast<u8*>(pIt) + headerSize;
    }

    return NULL;
}
