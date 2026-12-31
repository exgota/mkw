#ifndef VF_LOCAL_MEM_H
#define VF_LOCAL_MEM_H
#include "revolution/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct MEMiHeapHead MEMiHeapHead;
typedef MEMiHeapHead* MEMHeapHandle;
MEMHeapHandle MEMCreateExpHeapEx(void*, u32, u16);
void* MEMDestroyExpHeap(MEMHeapHandle);
void* MEMAllocFromExpHeapEx(MEMHeapHandle, u32, int);
void MEMFreeToExpHeap(MEMHeapHandle, void*);
#ifdef __cplusplus
}
#endif
#endif
