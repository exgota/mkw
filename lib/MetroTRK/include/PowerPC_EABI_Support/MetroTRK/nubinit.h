#ifndef TRK_NUBINIT
#define TRK_NUBINIT

#include "PowerPC_EABI_Support/MetroTRK/dstypes.h"
#include "PowerPC_EABI_Support/MetroTRK/trk.h"

#ifdef __cplusplus
extern "C"{
#endif

extern bool gTRKBigEndian;

DSError TRKInitializeNub(void);
DSError TRKTerminateNub(void);
void TRKNubWelcome(void);

#ifdef __cplusplus
}
#endif
#endif
