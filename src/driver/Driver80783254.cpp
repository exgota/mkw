#include <rk_types.h>
#include <egg/math/eggVector.hpp>

typedef EGG::Vector3f Vec3;

struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct RaceResults {
    void* table;
    u8 disposer[0xc];
    u8 flag1, flag2;
    Vec3 position;
    s32 indices[4];
    u32 unknown;
    u32 values[3];
};
static_assert(sizeof(RaceResults) == 0x40);

extern "C" {
RaceResults* lbl_1_bss_5808;
extern void* lbl_1_data_1EB90[];
extern const f32 lbl_1_rodata_150A0;
extern const f32 lbl_1_rodata_15090[3];

void* __ct__Q23EGG8DisposerFv(void* self);
void* __dt__Q23EGG8DisposerFv(void* self, s32 dtor);
RaceResults* RaceEndTallies_disposer__dt(RaceResults* self, s32 arg1);
RaceResults* RaceEndTallies_destroy(RaceResults* self, s32 arg1);
void RaceEndTallies_destroyInstance();
}

static inline f32 calcT(Vec4* a, const Vec3* b, Vec3* c, const f32* ro) {
    f32 ret = ro[1];
    f32 db = a->x * b->x + a->y * b->y + a->z * b->z;
    f32 dc = a->x * c->x + a->y * c->y + a->z * c->z;
    if (db == dc) {
        return ret;
    }
    return -(dc + a->w) / (db - dc);
}

// 0x80783254
extern "C" bool fn_1_272EA0(Vec4* plane, Vec3* out, const Vec3* a, Vec3* b) {
    const f32* ro = lbl_1_rodata_15090;
    bool hit = false;
    f32 t = calcT(plane, a, b, ro);
    if (t >= ro[0] && t <= ro[2]) {
        if (t >= ro[0] && t <= ro[2]) {
            Vec3 d;
            f32 mx, by;
            f32 w;
            f32 bx, bz;
            f32 dx, dz;
            f32 dy, my;
            f32 az, ay, ax;
            bx = b->x;
            by = b->y;
            w = ro[2] - t;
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
        hit = true;
    }
    return hit;
}

// 0x80783374 | RaceEndTallies::__dt
extern "C" RaceResults* RaceEndTallies_disposer__dt(RaceResults* self, s32 flag) {
    if (self != 0) {
        self->table = lbl_1_data_1EB90;
        RaceResults* p1 = lbl_1_bss_5808;
        if (p1 != 0) {
            lbl_1_bss_5808 = 0;
            if (p1 != 0) {
                if (p1 != 0) {
                    p1->table = lbl_1_data_1EB90;
                    RaceResults* p2 = lbl_1_bss_5808;
                    if (p2 != 0) {
                        lbl_1_bss_5808 = 0;
                        if (p2 != 0) {
                            if (p2 != 0) {
                                p2->table = lbl_1_data_1EB90;
                                RaceResults* p3 = lbl_1_bss_5808;
                                if (p3 != 0) {
                                    lbl_1_bss_5808 = 0;
                                    if (p3 != 0) {
                                        if (p3 != 0) {
                                            p3->table = lbl_1_data_1EB90;
                                            RaceResults* p4 = lbl_1_bss_5808;
                                            if (p4 != 0) {
                                                lbl_1_bss_5808 = 0;
                                                if (p4 != 0) {
                                                    if (p4 != 0) {
                                                        p4->table = lbl_1_data_1EB90;
                                                        RaceEndTallies_destroyInstance();
                                                        __dt__Q23EGG8DisposerFv(p4, 0);
                                                    }
                                                    ::operator delete(p4);
                                                }
                                            }
                                            __dt__Q23EGG8DisposerFv(p3, 0);
                                        }
                                        ::operator delete(p3);
                                    }
                                }
                                __dt__Q23EGG8DisposerFv(p2, 0);
                            }
                            ::operator delete(p2);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(p1, 0);
                }
                ::operator delete(p1);
            }
        }
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

static inline void initResults(RaceResults* self) {
    __ct__Q23EGG8DisposerFv(self);
    self->table = lbl_1_data_1EB90;
    self->flag1 = 0;
    self->flag2 = 0;
    self->position.x = lbl_1_rodata_150A0;
    self->position.y = lbl_1_rodata_150A0;
    self->position.z = lbl_1_rodata_150A0;
    self->indices[0] = -1;
    self->indices[1] = -1;
    self->indices[2] = -1;
    self->indices[3] = -1;
    self->values[0] = 0;
    self->values[1] = 0;
    self->values[2] = 0;
}

// 0x807834a0 (0xA8B) | RaceEndTallies::CreateInstance
extern "C" RaceResults* RaceResults_createInstance() {
    if (!lbl_1_bss_5808) {
        RaceResults* self = (RaceResults*)::operator new(sizeof(RaceResults));
        if (self) initResults(self);
        lbl_1_bss_5808 = self;
    }
    return lbl_1_bss_5808;
}

// 0x80783548 (0xB4B) | RaceEndTallies::DestroyInstance
#pragma dont_inline on
extern "C" void RaceEndTallies_destroyInstance() {
    RaceResults* inst = lbl_1_bss_5808;
    if (inst != 0) {
        lbl_1_bss_5808 = 0;
        if (inst != 0) {
            if (inst != 0) {
                inst->table = lbl_1_data_1EB90;
                RaceResults* inner = lbl_1_bss_5808;
                if (inner != 0) {
                    lbl_1_bss_5808 = 0;
                    if (inner != 0) {
                        if (inner != 0) {
                            inner->table = lbl_1_data_1EB90;
                            RaceResults* innermost = lbl_1_bss_5808;
                            if (innermost != 0) {
                                lbl_1_bss_5808 = 0;
                                RaceEndTallies_destroy(innermost, 1);
                            }
                            __dt__Q23EGG8DisposerFv(inner, 0);
                        }
                        ::operator delete(inner);
                    }
                }
                __dt__Q23EGG8DisposerFv(inst, 0);
            }
            ::operator delete(inst);
        }
    }
}
#pragma dont_inline reset

// 0x807835fc (0xA4B) | RaceEndTallies::__dt
#pragma dont_inline on
extern "C" RaceResults* RaceEndTallies_destroy(RaceResults* self, s32 flag) {
    if (self != 0) {
        if (self != 0) {
            self->table = lbl_1_data_1EB90;
            RaceResults* inst = lbl_1_bss_5808;
            if (inst != 0) {
                lbl_1_bss_5808 = 0;
                if (inst != 0) {
                    RaceEndTallies_disposer__dt(inst, -1);
                    ::operator delete(inst);
                }
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
#pragma dont_inline reset

// 0x807836a0 (0x7CB) | RaceEndTallies::__ct
extern "C" RaceResults* RaceEndTallies_construct(RaceResults* self) {
    initResults(self);
    return self;
}
