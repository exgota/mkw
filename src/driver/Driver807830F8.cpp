#include <rk_types.h>

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

extern "C" {
extern const f32 lbl_1_rodata_15090;
extern f32 lbl_1_rodata_15094[];
extern const f32 lbl_1_rodata_15098;
}

// 0x807830f8
extern "C" bool fn_1_272D44(const Vec4* a, const Vec4* b) {
    f32 dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w;
    bool result = false;
    if (dot <= lbl_1_rodata_15090) {
        result = true;
    }
    return result;
}

// 0x80783150
extern "C" f32 fn_1_272D9C(const Vec4* a, const Vec3* b, const Vec3* c) {
    f32 ret = lbl_1_rodata_15094[0];
    f32 db = a->x * b->x + a->y * b->y + a->z * b->z;
    f32 dc = a->x * c->x + a->y * c->y + a->z * c->z;
    if (db == dc) {
        return ret;
    }
    return -(dc + a->w) / (db - dc);
}

// 0x807831c4
extern "C" void fn_1_272E10(u32 self, Vec3* out, const Vec3* a, const Vec3* b, f32 t) {
    if (t >= lbl_1_rodata_15090) {
        if (t <= lbl_1_rodata_15098) goto body;
    }
    return;
body:
    Vec3 d;
    f32 mx, by;
    f32 w;
    f32 bx, bz;
    f32 dx, dz;
    f32 dy, my;
    f32 az, ay, ax;
    bx = b->x;
    by = b->y;
    w = lbl_1_rodata_15098 - t;
    bz = b->z;
    az = a->z;
    ay = a->y;
    ax = a->x;
    dx = bx - ax;
    dy = by - ay;
    dz = bz - az;
    mx = dx * w;
    d.x = mx;
    my = dy * w;
    d.y = my;
    dz *= w;
    d.z = dz;
    out->x = ax + d.x;
    out->y = ay + d.y;
    out->z = az + d.z;
}
