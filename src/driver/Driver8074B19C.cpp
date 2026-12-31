// Texts of the square root check that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the other data, last one first.
inline void retainKeyTrackDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h";
  const char* const squareRootError = "FSqrt: Input is out of the domain.";
}

#include <rk_types.h>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/gx/gxVert.h>
#include <rvl/mtx/mtx.h>

struct Mat12 {
    u32 w[12];
};

extern "C" {
extern u8 __ptmf_null[];
extern f32 lbl_1_data_190A8;
extern f32 lbl_1_data_190AC;
extern const char lbl_1_data_2B00[];
extern const char lbl_1_data_2B24[];
extern Mat12 lbl_80384140;

extern s32 rand();
extern void GXSetLineWidth(u8 width, u32 offset);
extern f32 FrSqrt(f32);
extern f32 VEC3_fromCross(EGG::Vector3f*, const EGG::Vector3f*, const EGG::Vector3f*);
extern void __dl__FPv(void*);
extern u32 fn_8021A588(u32, u32);
extern u32 DrawGX_beginDrawScreen(u32, u32, u32);
extern void fn_8021A884(const EGG::Vector3f*, u32, GXColor, u8);
extern u32 DrawGX_drawDL_8021C058(u32, const Mtx, GXColor);
}

namespace warnv {
extern "C" void VWarning(const char*, s32, const char*, ...);
}

static inline f32 mulF(f32 a, f32 b) { return a * b; }

extern "C" {

// 0x8074b19c (0x1B0B)
void fn_1_23ADE8(EGG::Quatf* q, const EGG::Vector3f* arg1, const EGG::Vector3f* arg2) {
    retainKeyTrackDiagnostics();
    EGG::Vector3f v1 = *arg1;
    EGG::Vector3f v2 = *arg2;
    v1.normalise2();
    v2.normalise2();
    EGG::Vector3f cross;
    EGG::Vector3f c;
    VEC3_fromCross(&c, &v1, &v2);
    cross.x = c.x;
    cross.y = c.y;
    cross.z = c.z;
    f32 dot = v1.z * v2.z + (v1.x * v2.x + v1.y * v2.y);
    if (dot <= -1.0f) {
        cross.z = 0.0f;
        cross.y = 0.0f;
        cross.x = 0.0f;
        dot = 1.0f;
    }
    f32 s2 = 2.0f * (1.0f + dot);
    if (!(s2 >= 0.0f)) {
        warnv::VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
    }
    f32 s;
    if (2.0f * (1.0f + dot) <= 0.0f) {
        s = 0.0f;
    } else {
        s = (2.0f * (1.0f + dot)) * FrSqrt(2.0f * (1.0f + dot));
    }
    f32 inv = 1.0f / s;
    f32 fx = cross.x * inv;
    f32 fy = cross.y * inv;
    f32 fz = cross.z * inv;
    f32 fw = mulF(0.5f, s);
    q->x = fx;
    q->y = fy;
    q->z = fz;
    q->w = fw;
}

// 0x8074b34c (0xD0B)
void fn_1_23AF98(Mtx dstMtx, Mtx aMtx, Mtx bMtx, f32 t) {
    Quaternion qOut;
    Quaternion qA;
    Quaternion qB;
    C_QUATMtx(&qA, aMtx);
    C_QUATMtx(&qB, bMtx);
    C_QUATSlerp(&qA, &qB, &qOut, t);
    PSMTXQuat(dstMtx, &qOut);
    f32* dst = &dstMtx[0][0];
    f32* a = &aMtx[0][0];
    f32* b = &bMtx[0][0];
    dst[3] = a[3] + t * (b[3] - a[3]);
    dst[7] = a[7] + t * (b[7] - a[7]);
    dst[11] = a[11] + t * (b[11] - a[11]);
}

// 0x8074b41c (0x24CB)
void fn_1_23B068(Mtx dstMtx, Mtx aMtx, Mtx bMtx, u32 idx0, u32 idx1, u32 idx2, f32 t) {
    EGG::Vector3f cols[4];
    EGG::Vector3f* c0 = &cols[idx0];
    EGG::Vector3f* c1 = &cols[idx1];
    EGG::Vector3f* c2 = &cols[idx2];
    f32* a = &aMtx[0][0];
    f32* b = &bMtx[0][0];
    cols[0].x = a[0] + t * (b[0] - a[0]);
    cols[0].y = a[4] + t * (b[4] - a[4]);
    cols[0].z = a[8] + t * (b[8] - a[8]);
    cols[1].x = a[1] + t * (b[1] - a[1]);
    cols[1].y = a[5] + t * (b[5] - a[5]);
    cols[1].z = a[9] + t * (b[9] - a[9]);
    cols[2].x = a[2] + t * (b[2] - a[2]);
    cols[2].y = a[6] + t * (b[6] - a[6]);
    cols[2].z = a[10] + t * (b[10] - a[10]);
    cols[3].x = a[3] + t * (b[3] - a[3]);
    cols[3].y = a[7] + t * (b[7] - a[7]);
    cols[3].z = a[11] + t * (b[11] - a[11]);
    EGG::Vector3f t1, t2;
    VEC3_fromCross(&t1, c0, c1);
    *c2 = t1;
    VEC3_fromCross(&t2, c1, c2);
    *c0 = t2;
    c0->normalise2();
    c1->normalise2();
    c2->normalise2();
    f32* dst = &dstMtx[0][0];
    dst[0] = cols[0].x;
    dst[4] = cols[0].y;
    dst[8] = cols[0].z;
    dst[1] = cols[1].x;
    dst[5] = cols[1].y;
    dst[9] = cols[1].z;
    dst[2] = cols[2].x;
    dst[6] = cols[2].y;
    dst[10] = cols[2].z;
    dst[3] = cols[3].x;
    dst[7] = cols[3].y;
    dst[11] = cols[3].z;
}

// 0x8074b668 (0x18CB)
s32 fn_1_23B2B4(EGG::Vector3f& srcRef, u32 axis, s32 dir, f32 limit) {
    struct V3 {
        f32 x, y, z;
        V3() {}
        V3(const V3& o) : x(o.x), y(o.y), z(o.z) {}
        V3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
        f32& operator[](u32 i) { return (&x)[i]; }
        V3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    };
    V3* src = (V3*)&srcRef;
    V3 v(*src);
    s32 changed = 0;
    f32 val = v[axis];
    if (dir > 0) {
        if (val > limit) {
            changed = 1;
        }
    } else {
        if (val < limit) {
            changed = 1;
        }
    }
    if (changed) {
        v[axis] = 0.0f;
        V3 n(v.x, v.y, v.z);
        ((EGG::Vector3f*)&n)->normalise();
        f32 sq = 1.0f - limit * limit;
        if (!(sq >= 0.0f)) {
            warnv::VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
        }
        f32 mag;
        if (1.0f - limit * limit <= 0.0f) {
            mag = 0.0f;
        } else {
            mag = (1.0f - limit * limit) * FrSqrt(1.0f - limit * limit);
        }
        n *= mag;
        v = n;
        v[axis] = limit;
        *src = v;
    }
    return changed;
}

// 0x8074b7f4 (0x38B)
s32 fn_1_23B440(s32 maxVal) {
    s32 r = rand();
    s32 q = r / maxVal;
    q = q * maxVal;
    return r - q;
}

// 0x8074b82c (0x78B)
f32 fn_1_23B478(f32 maxVal) {
    s32 r = rand() % 32768;
    return maxVal * ((f32)r / 32767.0f);
}

static inline s32 factorial(s32 n) {
    s32 r = 1;
    s32 i;
    for (i = 1; i < n + 1; i++) {
        r *= i;
    }
    return r;
}

// 0x8074b8a4 (0x104B)
s32 fn_1_23B4F0(s32 n) {
    s32 r = 1;
    s32 i = 1;
    for (; i < n + 1; i++) {
        r *= i;
    }
    return r;
}

// 0x8074b9a8 (0x18CB)
void fn_1_23B5F4(s32 n, s32 index, s32* out) {
    s32 fact = factorial(n);
    s32 bit;
    s32 used = 0;
    s32 k = 0;
    for (; k < n; k++) {
        fact /= (n - k);
        s32 pick = index / fact;
        s32 seen = 0;
        s32 i = 0;
        for (; i < n; i++) {
            bit = 1 << i;
            if ((used & bit) == 0) {
                if (seen == pick) {
                    *out = i + 1;
                    used |= bit;
                    out++;
                    break;
                }
                seen++;
            }
        }
        index %= fact;
    }
}

// 0x8074bb34 (0x98B)
void fn_1_23B780() {
    Mat12 m;
    PSMTXIdentity(*(Mtx*)&m);
    lbl_80384140 = m;
}

// 0x8074bbcc (0x104B)
void fn_1_23B818(u32 nverts, u32 width, GXColor color) {
    struct {
        u32 pad;
        Mat12 m;
        Mat12 m2;
    } s;
    PSMTXIdentity(*(Mtx*)&s.m);
    lbl_80384140 = s.m;
    fn_8021A588(1, 0);
    PSMTXIdentity(*(Mtx*)&s.m2);
    GXLoadPosMtxImm(*(Mtx*)&s.m2, 0);
    GXSetChanMatColor(4, color);
    GXSetLineWidth((u8)width, 0);
    GXBegin(0xB0, 0, (u16)nverts);
}

// 0x8074bcd0 (0x1CB)
void fn_1_23B91C(f32 x, f32 y) {
    volatile f32* fifo = (volatile f32*)0xCC008000;
    *fifo = x;
    *fifo = y;
    *fifo = 0.0f;
}

// 0x8074bcec (0x4B)
void fn_1_23B938() {}

// 0x8074bcf0 (0x150B)
void fn_1_23B93C(GXColor color, u32 width, f32 x0, f32 y0, f32 x1, f32 y1) {
    struct {
        u32 pad;
        EGG::Vector3f pts[2];
        Mat12 m;
    } s;
    PSMTXIdentity(*(Mtx*)&s.m);
    lbl_80384140 = s.m;
    fn_8021A588(1, 0);
    s.pts[0].x = x0;
    s.pts[0].y = y0;
    s.pts[0].z = 0.0f;
    s.pts[1].x = x1;
    s.pts[1].y = y1;
    s.pts[1].z = 0.0f;
    fn_8021A884(s.pts, 2, color, (u8)width);
}

// 0x8074be40 (0xE8B)
u32 fn_1_23BA8C(GXColor color, f32 x, f32 y, f32 w, f32 h) {
    struct {
        u32 pad;
        Mtx m;
    } s;
    DrawGX_beginDrawScreen(0, 0, 0);
    PSMTXScale(s.m, w, h, 1.0f);
    f32 posY = y - h;
    f32 posZ = 0.0f;
    s.m[0][3] = x;
    s.m[2][3] = posZ;
    s.m[1][3] = posY;
    return DrawGX_drawDL_8021C058(0x11, s.m, color);
}

}

struct KeyTrackKey {
    f32 a[2];
    u32 b[3];
    KeyTrackKey();
};

struct KeyTrack {
    virtual ~KeyTrack();
    KeyTrackKey* mArray;
    u32 mCount;
    KeyTrack(u32 count);
};

// 0x8074bf28 (0x78B)
KeyTrack::KeyTrack(u32 count) : mArray(0), mCount(0) {
    mArray = new KeyTrackKey[count];
}

// 0x8074bfa0 (0x30B)
KeyTrackKey::KeyTrackKey() {
    f32 fv0 = 0.0f;
    a[0] = fv0;
    a[1] = fv0;
    u32* v2 = (u32*)__ptmf_null;
    u32 v1 = v2[0];
    u32 v0 = v2[1];
    b[1] = v0;
    b[0] = v1;
    b[2] = v2[2];
}

struct Track;
typedef f32 (Track::*EaseFn)(f32, f32, f32);

struct Key {
    f32 value;
    f32 time;
    EaseFn ease;
    Key() {}
};

struct Track {
    void* vtable;
    Key* keys;
    s32 count;
    f32 ease0(f32, f32, f32);
    f32 ease1(f32, f32, f32);
    f32 ease2(f32, f32, f32);
    f32 ease3(f32, f32, f32);
};

extern "C" {
extern void* __vt__8KeyTrack[];

// 0x8074bfd0 (0x78B)
Track* fn_1_23BC1C(Track* t, s32 arg1) {
    if (t != 0) {
        t->vtable = __vt__8KeyTrack;
        delete[] t->keys;
        t->keys = 0;
        if (arg1 > 0) {
            __dl__FPv(t);
        }
    }
    return t;
}

// 0x8074c048 (0x6CB)
void fn_1_23BC94(Track* t, f32 val) {
    t->keys[t->count].value = val;
    t->keys[t->count].time = 0.0f;
    t->keys[t->count].ease = 0;
    t->count++;
}

// 0x8074c0b4 (0x12CB)
void fn_1_23BD00(Track* t, s32 mode, f32 val, f32 deltaTime) {
    t->keys[t->count].value = val;
    u32 count = t->count;
    t->keys[count].time = t->keys[count - 1u].time + deltaTime;
    switch (mode) {
    case 0:
        t->keys[t->count].ease = &Track::ease0;
        break;
    case 1:
        t->keys[t->count].ease = &Track::ease1;
        break;
    case 2:
        t->keys[t->count].ease = &Track::ease2;
        break;
    case 3:
        t->keys[t->count].ease = &Track::ease3;
        break;
    }
    t->count++;
}

// 0x8074c1e0 (0xC4B)
f32 fn_1_23BE2C(Track* t, f32 time) {
    Key* b;
    Key* a;
    a = 0;
    b = 0;
    for (s32 i = 0; i < t->count - 1; i++) {
        Key* keys = t->keys;
        a = &keys[i];
        b = &keys[i + 1u];
        if (a->time <= time && time < b->time) {
            break;
        }
    }
    f32 dt = time - a->time;
    f32 span = b->time - a->time;
    if (dt > span) {
        dt = span;
    } else if (dt < 0.0f) {
        dt = 0.0f;
    }
    f32 frac = dt / span;
    return (t->*(b->ease))(a->value, b->value, frac);
}

}

// 0x8074c2a4 (0x10B)
f32 Track::ease0(f32 start, f32 end, f32 t) {
    return start + t * (end - start);
}

// 0x8074c2b4 (0x98B)
f32 Track::ease1(f32 start, f32 end, f32 frac) {
    f32 rad = 1.5707963705062866f * frac;
    f32 t = nw4r::math::SinFIdx(rad * 40.7436637878418f);
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    return start + t * (end - start);
}

// 0x8074c34c (0xA4B)
f32 Track::ease2(f32 start, f32 end, f32 frac) {
    f32 t = 1.0f + nw4r::math::SinFIdx(1.5707963705062866f * (frac - 1.0f) * 40.7436637878418f);
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    return start + t * (end - start);
}

// 0x8074c3f0 (0xB8B)
f32 Track::ease3(f32 start, f32 end, f32 frac) {
    f32 t = 0.5f * (1.0f + nw4r::math::SinFIdx(40.7436637878418f * (lbl_1_data_190A8 + frac * (lbl_1_data_190AC - lbl_1_data_190A8))));
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    return start + t * (end - start);
}

// The strings of inline functions come out here, and they are 4 byte aligned.
#pragma legacy_struct_alignment off
extern "C" {
f32 lbl_1_data_190A8 = -1.5707964f;

f32 lbl_1_data_190AC = 1.5707964f;

void* __vt__8KeyTrack[] = {
    0,
    0,
    (void*)fn_1_23BC1C,
};
}
