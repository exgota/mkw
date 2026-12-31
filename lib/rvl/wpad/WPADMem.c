// Memory reads of the remote's stored face data. The control block declarations
// come from the CC0 Petari decompilation.
#include "revolution/wpad.h"

WPADMEMControlBlock _wmb[WPAD_MAX_CONTROLLERS];

s32 fn_801CB8BC(s32 chan, void* buf, u16 len, u32 addr, WPADCallback callback);

void fn_801CB7A4(s32 chan, s32 result) {
    WPADCallback callback;

    _wmb[chan].used = FALSE;
    callback = _wmb[chan].callback;
    _wmb[chan].callback = NULL;

    if (callback != NULL) {
        callback(chan, result);
    }
}

/* The read helper stays a call; this file's flags would otherwise inline it. */
#pragma dont_inline on

s32 WPADReadFaceData(s32 chan, void* buf, u16 len, u16 addr, WPADCallback callback) {
    BOOL enabled;
    s32 status;
    BOOL used;
    WPADControlBlock* p_wpd = _wpdcb[chan];

    enabled = OSDisableInterrupts();
    status = p_wpd->status;
    used = p_wpd->setup;

    if (status != -1) {
        if (!used) {
            status = -2;
        } else if (!_wmb[chan].used) {
            _wmb[chan].used = TRUE;
            _wmb[chan].callback = callback;
            OSRestoreInterrupts(enabled);
            return fn_801CB8BC(chan, buf, len, addr + 0xFCA, fn_801CB7A4);
        } else {
            status = -2;
        }
    }

    OSRestoreInterrupts(enabled);

    if (callback != NULL) {
        callback(chan, status);
    }

    return status;
}

#pragma dont_inline reset

s32 fn_801CB8BC(s32 chan, void* buf, u16 len, u32 addr, WPADCallback callback) {
    WPADControlBlock* p_wpd = _wpdcb[chan];
    BOOL enabled;
    BOOL used;
    s32 status;

    enabled = OSDisableInterrupts();
    status = p_wpd->status;
    used = p_wpd->setup;
    OSRestoreInterrupts(enabled);

    if (status != -1) {
        if (!used) {
            status = -2;
        } else {
            status = WPADiSendReadData(&p_wpd->cmdq, buf, len, addr, callback) ? 0 : -2;
        }
    }

    if (status != 0 && callback != NULL) {
        callback(chan, status);
    }

    return status;
}
