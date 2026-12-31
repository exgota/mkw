#include "ax.h"

#include <rvl/os/os.h>

#include "alloc.h"
#include "axAux.h"
#include "cl.h"
#include "out.h"
#include "spb.h"
#include "vpb.h"

void __AXAllocInit(void);
void __AXVPBInit(void);
void __AXAuxInit(void);
void __AXClInit(void);
void __AXOutInit(u32 mode);

char _unk_8027e778[] =
    "<< RVL_SDK - AX \trelease build: Aug  8 2007 01:58:18 (0x4199_60831) >>";
char* _unk_803857f8 = _unk_8027e778;
u32 _unk_80386488;

// Symbol: AXInit
void AXInit(void) {
    if (!_unk_80386488) {
        OSRegisterVersion(_unk_803857f8);
        __AXAllocInit();
        __AXVPBInit();
        __AXSPBInit();
        __AXAuxInit();
        __AXClInit();
        __AXOutInit(0);
        _unk_80386488 = 1;
    }
}

// Symbol: AXIsInit
u32 AXIsInit() { return _unk_80386488; }
