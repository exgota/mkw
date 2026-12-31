#include <rk_types.h>

#include "sound/MotionControllerSub.hpp"

namespace nw4r {
namespace math {
f32 SinFIdx(f32);
f32 CosFIdx(f32);
f32 AtanFIdx(f32);
}
}

namespace EGG {
template <typename T>
struct Math {
    static T sqrt(T);
};
struct Vector2f {
    f32 x, y;
    f32 normalise2();
};
}

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Vec3& operator=(const Vec3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct Vec3w {
    u32 x, y, z;
};

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct Mtx22 {
    f32 xx, xy, yx, yy;
};

struct MotionOut {
    Vec3 vec00;
    Vec3 vec0C;
    Vec3 vec18;
    Vec2 v24;
    Vec2 v2C;
    Vec2 v34;
    f32 unk3C;
};

struct MotionController {
    u8* vtable;
    MotionControllerSub* helper;
    s32 timer;
    s32 dir;
    u8 trickHold;
    u8 driftHold;
    u8 pad12[2];
    f32 unk14;
    Vec3 vec18;
    Vec3 vec24;
    Vec3 vec30;
    f32 unk3C;
    f32 unk40;
    Mtx22 tilt;
    f32 unk54;
    f32 angle;
    f32 unk5C;
    f32 sinAngle;
    f32 cosAngle;
    f32 unk68;
    f32 unk6C;
    Mtx22 tilt2;
    u16 buttonMask;
    u8 altScheme;
    u8 pad83;
    s32 unk84;
    s32 unk88;
    s32 unk8C;
};

struct KPADStatus {
    u32 hold;
    u32 trig;
    u32 release;
    Vec3w acc;
    u8 pad18[0x45];
    s8 unk5D;
    u8 pad5E[2];
    f32 stickX;
    f32 stickY;
};

struct KPadRaceInputState {
    u8 pad00[4];
    u16 buttons;
    u16 rawButtons;
    u8 pad08[0xC];
    u8 flags;
};

struct MotionVtableAndStrings {
    void* p0;
    void* p1;
    void* dtor;
    char msg[36];
    char file[16];
};

extern "C" MotionController* MotionController_destroy(MotionController* self, s16 flag);

#pragma explicit_zero_data on
static u16 sData00 __attribute__((aligned(8))) = 0x0800;
static u16 sData02 = 0x0400;
static u16 sData04 = 0x2000;
static u16 sData06 = 0x4000;
static u16 sData08 = 0x0100;
static u16 sData0A = 0x0600;
static u16 sData0C = 0x0200;
static u16 sData0E = 0x0800;
static u16 sData10 = 0x000C;
extern "C" u16 lbl_1_data_18B3A = 0x0400;
static u16 sData14 = 0x0003;
static u16 sData16 = 0x0003;
static u8 sData18 = 7;
static u8 sData19 = 0;
static s16 sData1A = 2;
static f32 sData1C = 30.0f;
static f32 sData20 = 3.0f;
static f32 sData24 = 50.0f;
static f32 sData28 = 3.0f;
static f32 sData2C = -0.3f;
static f32 sData30 = -0.5f;
static f32 sData34 = 0.6f;
static f32 sData38 = 0.0046666665f;
static f32 sData3C = 1.2f;
static f32 sData40 = 1.4f;
static f32 sData44 = 1.1f;
static s16 sData48 = 15;
static s16 sData4A = 12;
static f32 sData4C = 0.8f;
static f32 sData50 = 0.6f;
static f32 sData54 = 1.3f;
static f32 sData58 = 1.0f;
static f32 sData5C = 1.0f;
static f32 sData60 = 1.0f;
static s16 sData64 = 15;
static s16 sData66 = 15;
static f32 sData68 = 1.5f;
static f32 sData6C = 0.9f;
static u8 sStickTbl[24] __attribute__((aligned(8))) = {
    0, 0, 2, 3, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 0, 0, 0,
};
static MotionVtableAndStrings sVtable __attribute__((aligned(8))) = {
    0, 0, (void*)MotionController_destroy,
    "FSqrt: Input is out of the domain.",
    "arithmetic.h",
};
#pragma explicit_zero_data reset

extern "C" {
extern const f32 lbl_1_rodata_594;
extern const char lbl_1_data_2B00[];
extern const char lbl_1_data_2B24[];
extern f32 lbl_1_bss_555C;
extern u16 lbl_1_bss_5560;
extern const Vec3 lbl_802A4100;
extern const Vec3 RKSystem_ex;

extern void __dl__FPv(u32);
extern u32 __nw__FUl(u32);
void setStickXMirrored__Q26System18KPadRaceInputStateFUc(KPadRaceInputState*, u8);
void setStickY__Q26System18KPadRaceInputStateFUc(KPadRaceInputState*, u8);
void setTrick__Q26System18KPadRaceInputStateFQ36System18KPadRaceInputState6eTrick(KPadRaceInputState*, s32);
f32 FrSqrt(f32);
void VWarning(const char*, int, const char*, ...);

// Forward declarations
void fn_1_235D78(MotionController* self, u16* buttons, KPADStatus* status, u8* stickY);
void fn_1_235F04(MotionController* self, u16* buttons, KPADStatus* status, u8* stickY);
s32 fn_1_236408(MotionController* self, s32 mode, void* accPtr);
f32 fn_1_2365BC(Vec2* a, Vec2* b, f32 threshold);
void fn_1_2368B0(MotionController* self, MotionOut* out, KPADStatus* status);

static inline s32 clampStick(f32 scale, f32 value) {
    s32 val = (s32)value;
    if ((s8)val > (s8)(s32)scale) {
        val = (s32)scale;
    } else if ((s8)val < (s8)(s32)(-scale)) {
        val = (s32)(-scale);
    }
    return val;
}

static inline f32 SinDeg(f32 deg) {
    return nw4r::math::SinFIdx(0.71111113f * deg);
}
static inline f32 CosDeg(f32 deg) {
    return nw4r::math::CosFIdx(0.71111113f * deg);
}

static inline f32 absF(f32 x) { return __fabsf(x); }

// 0x80745884 (0x98B) | MotionController::__ct
MotionController* __ct__Q26System16MotionControllerFv(MotionController* self) {
    self->vtable = (u8*)&sVtable;
    self->helper = 0;
    self->timer = 0;
    self->dir = 0;
    self->trickHold = 0;
    self->driftHold = 0;
    self->unk14 = 0.0f;
    self->angle = 0.0f;
    self->unk5C = 0.0f;
    self->sinAngle = 0.0f;
    self->cosAngle = 0.0f;
    self->buttonMask = 0;
    self->altScheme = 0;
    self->unk84 = 0;
    self->unk88 = 0;
    self->unk8C = 0;
    self->helper = new MotionControllerSub();
    return self;
}

// 0x8074591c (0x40B)
void* fn_1_235568(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 0x8074595c (0x88B) | MotionController::__dt
MotionController* MotionController_destroy(MotionController* self, s16 flag) {
    if (self != 0) {
        MotionControllerSub* helper = self->helper;
        self->vtable = (u8*)&sVtable;
        delete helper;
        self->helper = 0;
        if (flag > 0) {
            __dl__FPv((u32)self);
        }
    }
    return self;
}

// 0x807459e4
void reset__Q26System16MotionControllerFb(MotionController* self, bool alt) {
    self->helper->reset();
    self->helper->setBase(0, sData3C);
    self->helper->setBase(1, sData3C);

    self->timer = 0;
    self->dir = 0;
    self->trickHold = 0;
    self->driftHold = 0;
    self->unk14 = 0.0f;

    self->angle = alt ? sData24 : sData1C;
    self->unk5C = alt ? sData28 : sData20;

    self->unk6C = 0.0f;
    self->unk68 = 0.0f;
    self->tilt2.xy = 0.0f;
    self->tilt2.xx = 0.0f;
    self->tilt2.yy = 0.0f;
    self->tilt2.yx = 0.0f;

    u16 mask = sData0A;
    if (alt) {
        mask = sData0C;
    }
    self->buttonMask = mask;
    self->altScheme = alt;
    self->unk84 = 0;
    self->unk88 = 0;
    self->unk8C = 0;

    self->vec18 = self->vec24 = lbl_802A4100;
    self->vec30 = RKSystem_ex;
    self->unk3C = 0.0f;
    self->unk40 = 1.0f;

    self->sinAngle = alt ? SinDeg(sData24) : SinDeg(sData1C);
    self->cosAngle = alt ? CosDeg(sData24) : CosDeg(sData1C);

    self->tilt.xx = self->sinAngle;
    self->tilt.xy = self->cosAngle;
    self->tilt.yx = -self->sinAngle;
    self->tilt.yy = self->cosAngle;
    self->tilt2.xx = self->tilt.yx;
    self->tilt2.xy = self->tilt.yy;
    self->tilt2.yx = self->tilt.xx;
    self->tilt2.yy = self->tilt.xy;
    self->unk54 = 0.0f;
}

// 0x80745b78
void calcFreestyle__Q26System16MotionControllerFPQ26System18KPadRaceInputStatePC10KPADStatusUl(
    MotionController* self, KPadRaceInputState* out, KPADStatus* status, u32) {
    u16 buttons = 0;
    Vec3w raw = status->acc;
    Vec3w acc = status->acc;
    ((f32*)&acc)[1] += 1.0f;

    self->helper->setAxis(0, 0);
    self->helper->setTimes(0, sData48, sData4A);
    self->helper->setTimes(1, sData48, sData4A);
    self->helper->update(reinterpret_cast<const EGG::Vector3f&>(acc),
                         reinterpret_cast<const EGG::Vector3f&>(raw));
    s32 trick = fn_1_236408(self, 0, &acc);

    u32 hold;
    u32 hold2;
    u16 mask0;
    u16 mask2;
    mask0 = sData00;
    hold = status->hold;
    if (hold & mask0) {
        buttons |= 1;
    }
    mask2 = sData02;
    hold2 = hold & mask2;
    if (hold2) {
        buttons |= 2;
    }
    if (hold & sData04) {
        buttons |= 4;
    }
    if (hold & sData06) {
        buttons |= 0x20;
    }

    if (hold2 && (hold & mask0)) {
        if (status->trig & mask2) {
            self->trickHold = 1;
        }
    } else {
        self->trickHold = 0;
    }
    if (self->trickHold) {
        buttons |= 8;
    }

    out->buttons = buttons;
    out->rawButtons = (u16)status->hold;

    if (status->unk5D != -2) {
        setStickXMirrored__Q26System18KPadRaceInputStateFUc(
            out, (u8)((1.0f + status->stickX) * lbl_1_bss_555C));
        setStickY__Q26System18KPadRaceInputStateFUc(
            out, (u8)((1.0f + status->stickY) * lbl_1_bss_555C));
    }
    setTrick__Q26System18KPadRaceInputStateFQ36System18KPadRaceInputState6eTrick(out, trick);
    out->flags |= 0x80;
}

// 0x80745d78
void calcCore__Q26System16MotionControllerFPQ26System18KPadRaceInputStatePC10KPADStatusUl(
    MotionController* self, KPadRaceInputState* out, KPADStatus* status, u32) {
    u8 stickY;
    u16 buttons = 0;

    f32 yv = self->helper->getTilt();
    yv = -1.0f * yv;
    yv = 1.0f + yv;
    yv = yv * lbl_1_bss_555C;
    stickY = (u8)(s32)yv;

    Vec3w raw = status->acc;
    Vec3w acc = status->acc;

    f32 tilt = self->helper->getAverageAngle();
    if (tilt > -20.0f) {
        tilt = -20.0f;
    } else if (tilt < -70.0f) {
        tilt = -70.0f;
    }
    tilt = -1.0f * tilt;
    f32 t = (tilt - 20.0f) / 50.0f;
    t = 1.0f - t;
    ((f32*)&acc)[1] = ((f32*)&acc)[0] * -(sData58 * t) + ((f32*)&acc)[1] * sData5C;
    ((f32*)&acc)[1] += sData60;

    self->helper->setAxis(0, 2);
    self->helper->setBase(0, sData4C);
    self->helper->setTimes(0, sData64, sData66);
    self->helper->setTimes(1, sData64, sData66);
    self->helper->update(reinterpret_cast<const EGG::Vector3f&>(acc),
                         reinterpret_cast<const EGG::Vector3f&>(raw));
    s32 trick = fn_1_236408(self, 1, &acc);

    if (status->hold & sData08) {
        buttons |= 1;
    }
    if (status->hold & self->buttonMask) {
        buttons |= 2;
    }
    if (status->hold & sData0E) {
        buttons |= 0x20;
    }

    if (self->altScheme) {
        fn_1_235F04(self, &buttons, status, &stickY);
    } else {
        fn_1_235D78(self, &buttons, status, &stickY);
    }

    u16 maskB = sData08;
    u16 maskA = self->buttonMask;
    u32 hold = status->hold;
    if ((hold & maskA) && (hold & maskB)) {
        if (status->trig & maskA) {
            self->trickHold = 1;
        }
    } else {
        self->trickHold = 0;
    }
    if (self->trickHold) {
        buttons |= 8;
    }

    fn_1_2368B0(self, (MotionOut*)&self->vec18, status);

    f32 scale = lbl_1_rodata_594;
    s32 val = clampStick(scale, scale * (1.08f * self->unk54));
    u8 stickX = (u8)(val + (s32)lbl_1_rodata_594);

    out->buttons = buttons;
    out->rawButtons = (u16)status->hold;
    setStickXMirrored__Q26System18KPadRaceInputStateFUc(out, stickX);
    setStickY__Q26System18KPadRaceInputStateFUc(out, stickY);
    setTrick__Q26System18KPadRaceInputStateFQ36System18KPadRaceInputState6eTrick(out, trick);
    out->flags |= 0x80;
}

// 0x8074612c
void fn_1_235D78(MotionController* self, u16* buttons, KPADStatus* status, u8* stickY) {
    u32 hold = status->hold;
    s32 cond = (hold & sData14) != 0;
    if (hold & sData16) {
        cond = (hold & sData10) == 0;
    }

    s32 started = 0;
    if (cond) {
        if (self->driftHold == 0) {
            *buttons |= 4;
            self->driftHold = 1;
            started = 1;
        }
    } else {
        if (hold & sData10) {
            if (self->driftHold == 0) {
                *buttons |= 4;
            }
        } else {
            self->driftHold = 0;
        }
    }

    if (self->timer > 0) {
        self->timer = self->timer - 1;
    } else {
        self->timer = 0;
        self->dir = 0;
        if (started) {
            if (status->hold & 1) {
                self->timer = sData1A;
                self->dir = -1;
            } else if (status->hold & 2) {
                self->timer = sData1A;
                self->dir = 1;
            }
        } else {
            if (status->release & sData10) {
                *stickY = (u8)(s32)lbl_1_rodata_594;
            }
        }
    }

    if (self->dir != 0) {
        s32 prod = sData18 * self->dir;
        *stickY = (u8)(s32)(lbl_1_rodata_594 + (f32)prod);
    }
}

// 0x807462b8
void fn_1_235F04(MotionController* self, u16* buttons, KPADStatus* status, u8* stickY) {
    u32 hold = status->hold;
    s32 cond = (hold & sData14) != 0;
    if (hold & sData16) {
        cond = (hold & sData10) == 0;
    }

    s32 started = 0;
    if (cond) {
        if (self->driftHold == 0) {
            *buttons |= 4;
            self->driftHold = 1;
            started = 1;
        }
    } else {
        if (hold & lbl_1_bss_5560) {
            if (self->driftHold == 0) {
                *buttons |= 4;
            }
        } else {
            self->driftHold = 0;
        }
    }

    if (self->timer > 0) {
        self->timer = self->timer - 1;
    } else {
        self->timer = 0;
        self->dir = 0;
        if (started) {
            if (status->hold & 1) {
                self->timer = sData1A;
                self->dir = -1;
            } else if (status->hold & 2) {
                self->timer = sData1A;
                self->dir = 1;
            }
        } else {
            if (status->release & lbl_1_bss_5560) {
                *stickY = (u8)(s32)lbl_1_rodata_594;
            }
        }
    }

    if (self->dir != 0) {
        s32 prod = sData18 * self->dir;
        *stickY = (u8)(s32)(lbl_1_rodata_594 + (f32)prod);
    }
}

// 0x8074644c
void fn_1_236098(MotionController* self, u16* outButtons, KPADStatus* status, u32 reqMask, u32 trigMask) {
    u32 hold = status->hold;
    if ((hold & trigMask) && (hold & reqMask)) {
        if (status->trig & trigMask) {
            self->trickHold = 1;
        }
    } else {
        self->trickHold = 0;
    }
    if (self->trickHold) {
        *outButtons |= 8;
    }
}

// 0x8074649c
void fn_1_2360E8(MotionController* self, u8* out, KPADStatus* status) {
    fn_1_2368B0(self, (MotionOut*)&self->vec18, status);

    f32 k = 1.08f;
    f32 scale = lbl_1_rodata_594;
    s32 val = clampStick(scale, scale * (k * self->unk54));
    *out = (u8)(val + (s32)lbl_1_rodata_594);
}

// 0x80746568
static inline u8 mapStick(f32 a, f32 b) {
    s8 val = (s8)(sStickTbl[(s32)(20.0f * a)] * (s32)b);
    return (u8)(val + (s32)lbl_1_rodata_594);
}

void fn_1_2361B4(MotionController* self, u8* out, KPADStatus* status) {
    Vec3 acc(((f32*)&status->acc)[0], ((f32*)&status->acc)[1], ((f32*)&status->acc)[2]);
    f32 mag = EGG::Math<f32>::sqrt(acc.x * acc.x + acc.y * acc.y + acc.z * acc.z);
    f32 horizSq = mag * mag - acc.z * acc.z;
    if (!(horizSq >= 0.0f)) {
        VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
    }
    f32 horiz;
    if (horizSq <= 0.0f) {
        horiz = 0.0f;
    } else {
        horiz = horizSq * FrSqrt(horizSq);
    }

    EGG::Vector2f v;
    v.x = horiz;
    v.y = -acc.z;
    v.normalise2();

    f32 vx = v.x;
    f32 vy = v.y;
    f32 scale;
    f32 angle;
    if (0.0f != vx) {
        if (acc.x < sData2C) {
            angle = self->unk14;
        } else {
            angle = 1.40625f * nw4r::math::AtanFIdx(vy / vx);
        }
    } else {
        if (vy > 0.0f) {
            angle = 90.0f;
        } else {
            angle = -90.0f;
        }
    }

    self->unk14 = angle;
    scale = (angle >= 0.0f) ? 1.0f : -1.0f;

    f32 t = angle * scale;
    f32 maxAngle = self->angle;
    f32 minAngle = self->unk5C;
    if (t > maxAngle) {
        t = maxAngle;
    }
    t = t - minAngle;
    if (t < 0.0f) {
        t = 0.0f;
    }
    *out = mapStick(t / (maxAngle - minAngle), scale);
}

// 0x8074675c
u8 fn_1_2363A8(f32 a, f32 b) {
    return mapStick(a, b);
}

// 0x807467bc
s32 fn_1_236408(MotionController* self, s32 mode, void* accPtr) {
    s32 trick = 0;
    MotionControllerSub* helper = self->helper;
    f32* acc = (f32*)accPtr;
    f32 val0 = 0.0f;
    f32 val1 = 0.0f;
    bool allowLR = true;
    bool allowUD = true;

    if (mode != 0) {
        if (absF(acc[1]) > sData68) {
            allowLR = false;
        }
        if (absF(acc[2]) > sData6C) {
            allowUD = false;
        }
    }

    if (helper->getTrigger(0, &val0)) {
        f32 absV0 = __fabsf(val0);
        f32 thresh;
        if (mode != 0) {
            thresh = sData50;
        } else {
            thresh = sData40;
        }
        if (absV0 > thresh && self->unk84 == 0 && allowLR) {
            if (val0 < 0.0f) {
                trick = 3;
            } else {
                trick = 4;
            }
        }
    }

    if (self->unk88 > 0) {
        if (--self->unk88 == 0) {
            trick = self->unk8C;
            self->unk8C = 0;
        }
    }

    if (helper->getTrigger(1, &val1)) {
        f32 absV1 = __fabsf(val1);
        f32 thresh;
        if (mode != 0) {
            thresh = sData54;
        } else {
            thresh = sData44;
        }
        self->unk88 = 0;
        self->unk8C = 0;
        if (absV1 > thresh && allowUD) {
            if (val1 < 0.0f) {
                trick = 1;
            } else {
                trick = 2;
            }
        }
    }

    if (--self->unk84 < 0) {
        self->unk84 = 0;
    }
    return trick;
}

// 0x80746970
static inline f32 vec2SqLen(const Vec2& v) {
    return v.x * v.x + v.y * v.y;
}

f32 fn_1_2365BC(Vec2* a, Vec2* b, f32 threshold) {
    s32 n = 0;
    Vec2 v;
    v.x = a->x + b->x;
    v.y = a->y + b->y;
    f32 lenSq = v.x * v.x + v.y * v.y;
    if (0.0f == lenSq) {
        return 3.141593f;
    }
    do {
        n++;
        f32 inv = FrSqrt(lenSq);
        v.x = a->x + inv * v.x;
        v.y = a->y + inv * v.y;
        lenSq = v.x * v.x + v.y * v.y;
    } while (lenSq < threshold);

    f32 inv = FrSqrt(lenSq);
    v.x = inv * v.x - a->x;
    v.y = inv * v.y - a->y;
    f32 dSq = v.x * v.x + v.y * v.y;

    if (!(dSq >= 0.0f)) {
        VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
    }
    f32 root;
    if (dSq <= 0.0f) {
        root = 0.0f;
    } else {
        root = dSq * FrSqrt(dSq);
    }
    return (f32)(2 << n) * root;
}

// 0x80746afc
void fn_1_236748(MotionController* self, MotionOut* out, bool alt) {
    out->vec00 = out->vec0C = lbl_802A4100;
    out->vec18 = RKSystem_ex;
    out->v24.x = 0.0f;
    out->v24.y = 1.0f;

    self->sinAngle = alt ? SinDeg(sData24) : SinDeg(sData1C);
    self->cosAngle = alt ? CosDeg(sData24) : CosDeg(sData1C);

    out->v2C.x = self->sinAngle;
    out->v2C.y = self->cosAngle;
    out->v34.x = -self->sinAngle;
    out->v34.y = self->cosAngle;
    self->tilt2.xx = out->v34.x;
    self->tilt2.xy = out->v34.y;
    self->tilt2.yx = out->v2C.x;
    self->tilt2.yy = out->v2C.y;
    out->unk3C = 0.0f;
}

// 0x80746c64 (0x4F0B)
void fn_1_2368B0(MotionController* self, MotionOut* out, KPADStatus* status) {
    Vec2 up(0.0f, 1.0f);
    f32 sinA = self->sinAngle;
    f32 cosA = self->cosAngle;

    Vec3 accCopy;
    Vec3 tmp;
    Vec3 acc;
    acc.x = ((f32*)&status->acc)[0];
    acc.y = ((f32*)&status->acc)[1];
    acc.z = ((f32*)&status->acc)[2];
    accCopy.x = acc.x;
    accCopy.y = acc.y;
    accCopy.z = acc.z;
    out->vec00 = acc;

    f32 lenSq = acc.x * acc.x + acc.y * acc.y + acc.z * acc.z;
    if (!(lenSq >= 0.0f)) {
        VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
    }
    f32 len;
    if (lenSq <= 0.0f) {
        len = 0.0f;
    } else {
        len = lenSq * FrSqrt(lenSq);
    }

    if (len > 0.0f && len < 2.0f) {
        tmp.x = accCopy.x / len;
        tmp.y = accCopy.y / len;
        tmp.z = accCopy.z / len;

        f32 w = len;
        if (w > 1.0f) {
            w = 2.0f - w;
        }
        f32 factor = w * (w * sData34);
        tmp.x = out->vec18.x + factor * (tmp.x - out->vec18.x);
        tmp.y = out->vec18.y + factor * (tmp.y - out->vec18.y);
        tmp.z = out->vec18.z + factor * (tmp.z - out->vec18.z);

        f32 nLenSq = tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z;
        if (0.0f != nLenSq) {
            f32 inv = FrSqrt(nLenSq);
            out->vec18.x = inv * tmp.x;
            out->vec18.y = inv * tmp.y;
            out->vec18.z = inv * tmp.z;
        }
    }

    tmp.x = -out->vec18.z;
    tmp.y = 0.70710683f * out->vec18.x - 0.70710683f * out->vec18.y;
    f32 pLenSq = tmp.x * tmp.x + tmp.y * tmp.y;
    if (0.0f != pLenSq) {
        f32 inv = FrSqrt(pLenSq);
        out->v24.x = tmp.x * inv;
        out->v24.y = tmp.y * inv;
    }

    if (out->v24.x < 0.0f) {
        if (out->v24.y < out->v34.y) {
            out->v34 = out->v24;
        }
    } else {
        if (out->v24.y < out->v2C.y) {
            out->v2C = out->v24;
        }
    }

    if (out->v34.y < cosA) {
        if (out->v24.x > 0.0f) {
            out->v34.x = -sinA;
            out->v34.y = cosA;
        } else {
            f32 s = sData38;
            tmp.x = out->v34.x + s * out->v34.y;
            tmp.y = out->v34.y - s * out->v34.x;
            f32 rLenSq = tmp.x * tmp.x + tmp.y * tmp.y;
            if (0.0f != rLenSq) {
                f32 inv = FrSqrt(rLenSq);
                out->v34.x = tmp.x * inv;
                out->v34.y = tmp.y * inv;
            }
            if (out->v34.y > cosA) {
                out->v34.x = -sinA;
                out->v34.y = cosA;
            } else if (out->v34.y > out->v24.y) {
                out->v34 = out->v24;
            }
        }
    }

    if (out->v2C.y < cosA) {
        if (out->v24.x < 0.0f) {
            out->v2C.x = sinA;
            out->v2C.y = cosA;
        } else {
            f32 s = sData38;
            tmp.x = out->v2C.x - s * out->v2C.y;
            tmp.y = out->v2C.y + s * out->v2C.x;
            f32 rLenSq = tmp.x * tmp.x + tmp.y * tmp.y;
            if (0.0f != rLenSq) {
                f32 inv = FrSqrt(rLenSq);
                out->v2C.x = tmp.x * inv;
                out->v2C.y = tmp.y * inv;
            }
            if (out->v2C.y > cosA) {
                out->v2C.x = sinA;
                out->v2C.y = cosA;
            } else if (out->v2C.y > out->v24.y) {
                out->v2C = out->v24;
            }
        }
    }

    if (out->v24.y < sData30) {
        out->v24.x = self->unk68;
        out->v24.y = self->unk6C;
        out->v34.x = self->tilt2.xx;
        out->v34.y = self->tilt2.xy;
        out->v2C.x = self->tilt2.yx;
        out->v2C.y = self->tilt2.yy;
    }

    self->unk68 = out->v24.x;
    self->unk6C = out->v24.y;
    self->tilt2.xx = out->v34.x;
    self->tilt2.xy = out->v34.y;
    self->tilt2.yx = out->v2C.x;
    self->tilt2.yy = out->v2C.y;

    f32 ang = fn_1_2365BC(&up, &out->v24, 3.999f);
    if (out->v24.x < 0.0f) {
        f32 maxAng = fn_1_2365BC(&up, &out->v34, 3.999f);
        out->unk3C = -ang / maxAng;
    } else {
        f32 maxAng = fn_1_2365BC(&up, &out->v2C, 3.999f);
        out->unk3C = ang / maxAng;
    }
}

}
