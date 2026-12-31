#include <rvl/os/osMutex.h>

void OS_initMutex(OSMutex* mutex) {
    OSInitMutex(mutex);
}

void OS_lockMutex(OSMutex* mutex) {
    OSLockMutex(mutex);
}

void OS_unlockMutex(OSMutex* mutex) {
    OSUnlockMutex(mutex);
}
