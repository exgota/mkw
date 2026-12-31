typedef float f32;
typedef unsigned char u8;

struct FxVTable {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void Shutdown() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void ReleaseWorkBuffer() = 0;
};

extern "C" {
extern const f32 lbl_80387ED0; // 0.0f
extern const f32 lbl_80387ED4; // -0.0002f
extern const f32 lbl_80387ED8; // 0.0002f
extern const f32 lbl_80387EDC; // 1.0f
extern const f32 lbl_80387EE0; // -1.0f
extern const f32 lbl_80387EE4; // 2.0f
f32 FrSqrt(f32 x);
extern void* __vt__Q34nw4r3snd14FxReverbHiDpl2[];
extern void* __vt__Q34nw4r3snd15FxReverbStdDpl2[];
extern void* __vt__Q34nw4r3snd12FxChorusDpl2[];
extern void* __vt__Q34nw4r3snd11FxDelayDpl2[];
}

namespace nw4r {
namespace math {

static inline f32 FSqrtLocal(f32 x, f32 zero) {
    return (x <= zero) ? zero : x * FrSqrt(x);
}

int SolveEquation2(f32* pRoot, f32 a, f32 b, f32 c) {
    f32 zero = lbl_80387ED0;
    if (zero != b) {
        f32 p = b / (lbl_80387EE4 * a);
        f32 q = c / (p * (a * p));
        f32 d = lbl_80387EDC - q;
        if (d > lbl_80387ED8) {
            f32 s = FSqrtLocal(d, zero);
            f32 t = lbl_80387EE0 - s;
            pRoot[1] = (p * q) / t;
            pRoot[0] = p * t;
            return 2;
        }
        if (d >= lbl_80387ED4) {
            pRoot[0] = -p;
            return 1;
        }
        return 0;
    } else {
        f32 d = -c / a;
        if (d > lbl_80387ED8) {
            f32 s = FSqrtLocal(d, zero);
            pRoot[0] = s;
            pRoot[1] = -s;
            return 2;
        }
        if (d >= lbl_80387ED4) {
            pRoot[0] = zero;
            return 1;
        }
        return 0;
    }
}

} // namespace math
} // namespace nw4r

extern "C" {

void* __dt__Q34nw4r3snd14FxReverbHiDpl2Fv(void** self, int flag) {
    if (self != 0) {
        *self = __vt__Q34nw4r3snd14FxReverbHiDpl2;
        ((FxVTable*)self)->Shutdown();
        ((FxVTable*)self)->ReleaseWorkBuffer();
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

void* __dt__Q34nw4r3snd15FxReverbStdDpl2Fv(void** self, int flag) {
    if (self != 0) {
        *self = __vt__Q34nw4r3snd15FxReverbStdDpl2;
        ((FxVTable*)self)->Shutdown();
        ((FxVTable*)self)->ReleaseWorkBuffer();
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

void* __dt__Q34nw4r3snd12FxChorusDpl2Fv(void** self, int flag) {
    if (self != 0) {
        *self = __vt__Q34nw4r3snd12FxChorusDpl2;
        ((FxVTable*)self)->Shutdown();
        ((FxVTable*)self)->ReleaseWorkBuffer();
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

void* __dt__Q34nw4r3snd11FxDelayDpl2Fv(void** self, int flag) {
    if (self != 0) {
        *self = __vt__Q34nw4r3snd11FxDelayDpl2;
        ((FxVTable*)self)->Shutdown();
        ((FxVTable*)self)->ReleaseWorkBuffer();
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// Defined after their uses so the pool keeps this order.
const f32 lbl_80387ED0 = 0.0f;
const f32 lbl_80387ED4 = -0.0002f;
const f32 lbl_80387ED8 = 0.0002f;
const f32 lbl_80387EDC = 1.0f;
const f32 lbl_80387EE0 = -1.0f;
const f32 lbl_80387EE4 = 2.0f;

} // extern "C"
