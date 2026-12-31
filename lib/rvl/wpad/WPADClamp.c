// Stick calibration helpers of the WPAD library; the clamping approach follows
// the SDK's PAD clamp routines.
#include "revolution/wpad.h"

double sqrt(double x);

typedef struct WPADClampRegion {
    s16 min;
    s16 max;
    s16 xy;
    s16 radius;
} WPADClampRegion;

static const WPADClampRegion FSStickRegion = {15, 67, 43, 58};
static const WPADClampRegion FSStickRegion2 = {0, 82, 58, 75};
static const WPADClampRegion CLStickRegion = {60, 288, 188, 254};
static const WPADClampRegion CLStickRegion2 = {0, 348, 248, 322};

void fn_801CB4C0(void* px, void* py, s32 max, s32 xy, s32 min, BOOL wide);
void fn_801CB674(void* px, void* py, s32 radius, s32 min, BOOL wide);

void fn_801CB364(s32 chan, WPADStatus* status, u32 type) {
    const WPADClampRegion* region;
    WPADFSStatus* fs = (WPADFSStatus*)status;
    WPADCLStatus* cl = (WPADCLStatus*)status;

    if (status->err == 0) {
        switch ((s32)WPADGetDataFormat(chan)) {
        case 3:
        case 4:
        case 5:
            if (type == 0 || type == 2) {
                region = &FSStickRegion;
            } else {
                region = &FSStickRegion2;
            }
            if (type <= 1) {
                fn_801CB4C0(&fs->fsStickX, &fs->fsStickY, region->max, region->xy, region->min,
                            FALSE);
            } else {
                fn_801CB674(&fs->fsStickX, &fs->fsStickY, region->radius, region->min, FALSE);
            }
            break;
        case 6:
        case 7:
        case 8:
            if (type == 0 || type == 2) {
                region = &CLStickRegion;
            } else {
                region = &CLStickRegion2;
            }
            if (type <= 1) {
                fn_801CB4C0(&cl->clLStickX, &cl->clLStickY, region->max, region->xy, region->min,
                            TRUE);
                fn_801CB4C0(&cl->clRStickX, &cl->clRStickY, region->max, region->xy, region->min,
                            TRUE);
            } else {
                fn_801CB674(&cl->clLStickX, &cl->clLStickY, region->radius, region->min, TRUE);
                fn_801CB674(&cl->clRStickX, &cl->clRStickY, region->radius, region->min, TRUE);
            }
            break;
        }
    }
}

void fn_801CB4C0(void* px, void* py, s32 max, s32 xy, s32 min, BOOL wide) {
    s32 x;
    s32 y;
    s32 signX;
    s32 signY;
    s32 d;

    if (!wide) {
        x = *(s8*)px;
        y = *(s8*)py;
    } else {
        x = *(s16*)px;
        y = *(s16*)py;
    }

    if (x >= 0) {
        signX = 1;
    } else {
        signX = -1;
        x = -x;
    }

    if (y >= 0) {
        signY = 1;
    } else {
        signY = -1;
        y = -y;
    }

    if (x <= min) {
        x = 0;
    } else {
        x -= min;
    }
    if (y <= min) {
        y = 0;
    } else {
        y -= min;
    }

    if (x == 0 && y == 0) {
        if (!wide) {
            *(s8*)px = 0;
            *(s8*)py = 0;
        } else {
            *(s16*)px = 0;
            *(s16*)py = 0;
        }
        return;
    }

    if (xy * y <= xy * x) {
        d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            if (!wide) {
                x = (s8)(xy * max * x / d);
                y = (s8)(xy * max * y / d);
            } else {
                x = (s16)(xy * max * x / d);
                y = (s16)(xy * max * y / d);
            }
        }
    } else {
        d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            if (!wide) {
                x = (s8)(xy * max * x / d);
                y = (s8)(xy * max * y / d);
            } else {
                x = (s16)(xy * max * x / d);
                y = (s16)(xy * max * y / d);
            }
        }
    }

    if (!wide) {
        *(s8*)px = signX * x;
        *(s8*)py = signY * y;
    } else {
        *(s16*)px = signX * x;
        *(s16*)py = signY * y;
    }
}

void fn_801CB674(void* px, void* py, s32 radius, s32 min, BOOL wide) {
    s32 x;
    s32 y;
    s32 squared;
    s32 length;

    if (!wide) {
        x = *(s8*)px;
        y = *(s8*)py;
    } else {
        x = *(s16*)px;
        y = *(s16*)py;
    }

    if (-min < x && x < min) {
        x = 0;
    } else if (x > 0) {
        x -= min;
    } else {
        x += min;
    }

    if (-min < y && y < min) {
        y = 0;
    } else if (y > 0) {
        y -= min;
    } else {
        y += min;
    }

    squared = x * x + y * y;
    if (radius * radius < squared) {
        length = (float)sqrt((float)squared);
        x = x * radius / length;
        y = y * radius / length;
    }

    if (!wide) {
        *(s8*)px = x;
        *(s8*)py = y;
    } else {
        *(s16*)px = x;
        *(s16*)py = y;
    }
}
