#define VEC3_DTOR_INLINE
#include <rk_types.h>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>
#include <host_system/RKSystem.hpp>
#include <nw4r/g3d/g3d_resmdl.hpp>

struct _VC_0_14_2_0_void {
    virtual void _p0();
    virtual void _p1();
    virtual void _p2();
    virtual void call(void*);
};

struct _VC_0_18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void call();
};

typedef EGG::Vector3f Vec3;

struct Particle {
    Vec3 pos;
    Vec3 prev;
    Vec3 vel;
    Vec3 accel;
    Vec3 extra;
    u8 skip;
};

typedef nw4r::g3d::ResMdl ModelResource;

struct ParticleModel {
    u8 unk_00[0xc];
    ModelResource resource;
};

struct ParticleMgr {
    void* vtbl;
    _VC_0_18 bounds;
    s32 size;
    Particle** items;
    u8 count;
    u8 unk_11[3];
    _VC_0_18 weightBounds;
    s32 weightCount;
    f32* weights;
    u32 unk_20;
    f32 strength;
    bool usePlane;
    u8 unk_29[3];
    Vec3 direction;
    Vec3 center;
    void* driver;
    ParticleModel* model;
};

struct ParticleArray {
    void* table;
    s32 size;
    Particle** items;
};

struct FloatArray {
    _VC_0_14_2_0_void vtbl;
    s32 size;
    f32* items;
};

struct PtrArray {
    _VC_0_14_2_0_void vtbl;
    s32 size;
    Particle** items;
};

struct Plane {
    Vec3 normal;
    f32 distance;
};

extern "C" {
extern void* lbl_1_data_1EBE0[];
extern void* lbl_1_data_1EBFC[];
extern void* sCurrentHeap__Q23EGG4Heap;
extern f32 lbl_1_data_1EBD0;
extern f32 lbl_1_data_1EBD4;
extern f32 lbl_1_data_1EBD8;
extern f32 lbl_1_data_1EBDC;
extern f32 lbl_802A4100[3];
extern const f32 lbl_1_rodata_150B4, lbl_1_rodata_150B8;
extern const char lbl_1_rodata_150BC[];

void* __nwa__FUlPQ23EGG4Heapi(u32 size, void* heap, s32 align);
Vec3 VEC3_sub(const Vec3& a, const Vec3& b);
f32 normalise__Q23EGG8Vector3fFv(Vec3*);
Vec3 Vec3_scale(const Vec3&, f32);
Vec3 Vec3_add(const Vec3&, const Vec3&);
Plane* fn_1_272BF4(Plane*, const Vec3&, const Vec3&);
int fn_1_272EA0(const Plane*, Vec3*, const Vec3&, const Vec3&);
Vec3 fn_1_2CA89C(void*);
u32 fn_1_2729C0(ParticleModel*, u32, Vec3*);
f32 fn_1_273CF4(Particle*, Particle*, f32);
void fn_1_274608(ParticleMgr*);
void fn_1_2748A4(ParticleMgr*);
}

// 0x80784640 (0x78B)
extern "C" ParticleArray* fn_1_27428C(ParticleArray* self, s32 freeMemory) {
    if (self) {
        Particle** items = self->items;
        self->table = lbl_1_data_1EBE0;
        if (items) {
            ::operator delete[](items);
            self->items = nullptr;
        }
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

// 0x807846b8 (0x4B)
extern "C" void fn_1_274304() {}

// 0x807846bc (0x4B)
extern "C" void fn_1_274308() {}

static inline Particle*& particleAt(ParticleMgr* self, s32 index) {
    s32 inRange = 0;
    if (index >= 0 && index < self->size) inRange = 1;
    if (!inRange) {
        self->bounds.call();
    }
    return self->items[index];
}

static inline void accelerate(Particle* particle, const Vec3& force) {
    particle->accel.x += force.x;
    particle->accel.y += force.y;
    particle->accel.z += force.z;
}

static inline bool isNan(f32 x) { return __fpclassifyf(x) == 1; }

static inline f32& particleWeight(ParticleMgr* self, s32 index) {
    s32 inRange = 0;
    if (index >= 0 && index < self->weightCount) inRange = 1;
    if (!inRange) self->weightBounds.call();
    return self->weights[index];
}

#pragma push
#pragma opt_prelinearize off
extern "C" void fn_1_27430C(ParticleMgr* self) {
    self->direction = fn_1_2CA89C(self->driver);
    const char* const& name = lbl_1_rodata_150BC;
    ModelResource model = self->model->resource;
    nw4r::g3d::ResNode node = model.GetResNode(name);
    fn_1_2729C0(self->model, node.GetID(), &self->center);
    for (s32 i = 0; i < self->count; ++i) {
        Particle* p = particleAt(self, i);
        if (!p->skip) {
            p->prev = p->pos;
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
        }
    }
    for (s32 i = 0; i < self->count; ++i) {
        Particle* p = particleAt(self, i);
        p->accel.x = lbl_802A4100[0];
        p->accel.y = lbl_802A4100[1];
        p->accel.z = lbl_802A4100[2];
    }
    fn_1_274608(self);
    if (self->usePlane) fn_1_2748A4(self);
    for (s32 i = 1; i < self->count; ++i) {
        Particle*& current = particleAt(self, i);
        Particle*& previous = particleAt(self, i - 1);
        fn_1_273CF4(current, previous, self->strength * particleWeight(self, i));
    }
}
#pragma pop

extern "C" void fn_1_274608(ParticleMgr* self) {
    for (s32 i = 1; i < self->count; i++) {
        Vec3 delta = VEC3_sub(particleAt(self, (u8)i)->pos, self->center);
        bool invalid = isNan(delta.x) || isNan(delta.y) || isNan(delta.z);
        if (invalid) {
            continue;
        }
        f32 length = EGG::Math<f32>::sqrt(
            delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (length < lbl_1_data_1EBDC) {
            normalise__Q23EGG8Vector3fFv(&delta);
            Vec3 offset = Vec3_scale(delta, lbl_1_data_1EBDC);
            Vec3 force = Vec3_scale(
                VEC3_sub(Vec3_add(self->center, offset), particleAt(self, (u8)i)->pos),
                lbl_1_rodata_150B4);
            particleAt(self, (u8)i)->pos = Vec3_add(self->center, offset);
            accelerate(particleAt(self, i), force);
        }
    }
}

extern "C" void fn_1_2748A4(ParticleMgr* self) {
    for (s32 i = 1; i < self->count; i++) {
        normalise__Q23EGG8Vector3fFv(&self->direction);
        Vec3 normal = self->direction;
        f32 scale = lbl_1_data_1EBD8;
        self->direction.x *= scale;
        self->direction.y *= scale;
        self->direction.z *= scale;
        Plane plane;
        struct Hit {
            Vec3 point;
        } __attribute__((aligned(8)));
        Hit hit;

        if (self->size <= 0) self->bounds.call();
        fn_1_272BF4(&plane, VEC3_sub(self->items[0]->pos, self->direction), normal);

        if (self->size <= 0) self->bounds.call();
        Particle* root = self->items[0];
        if (fn_1_272EA0(&plane, &hit.point, root->pos, particleAt(self, (u8)i)->pos)) {
            Vec3 projected;
            fn_1_272EA0(&plane, &projected, particleAt(self, (u8)i)->pos,
                Vec3_add(particleAt(self, (u8)i)->pos, Vec3_scale(self->direction, lbl_1_rodata_150B8)));

            Vec3 force = Vec3_scale(
                VEC3_sub(projected, particleAt(self, (u8)i)->pos),
                lbl_1_rodata_150B4);
            particleAt(self, (u8)i)->pos = projected;
            accelerate(particleAt(self, i), force);
        }
    }
}

static inline void stepParticle(Particle* p) {
    if (p->skip == 0) {
        Vec3 diff = VEC3_sub(p->pos, p->prev);
        f32 dy, dz, dx;
        dx = diff.x;
        p->vel.x = dx;
        dy = diff.y;
        p->vel.y = dy;
        dz = diff.z;
        dx += p->extra.x;
        f32 y = dy + p->extra.y;
        f32 z = dz + p->extra.z;
        p->vel.x = dx + p->accel.x;
        p->vel.y = y + p->accel.y;
        p->vel.z = z + p->accel.z;
        f32 scale;
        if (System::RKSystem::spInstance->mSceneMgr->getCurrentSceneID() == 2) {
            scale = lbl_1_data_1EBD0;
            p->vel.x *= scale;
            p->vel.y *= scale;
            p->vel.z *= scale;
        } else {
            scale = lbl_1_data_1EBD4;
            p->vel.x *= scale;
            p->vel.y *= scale;
            p->vel.z *= scale;
        }
        p->accel.x = lbl_802A4100[0];
        p->accel.y = lbl_802A4100[1];
        p->accel.z = lbl_802A4100[2];
    }
}

// 0x80784f94 (0x190B)
extern "C" void fn_1_274BE0(ParticleMgr* self) {
    for (s32 i = 1; i < self->count; i++) {
        stepParticle(particleAt(self, i));
    }
}

static inline Particle*& particleAtU8(ParticleMgr* self, s32 index) {
    bool ok = false;
    if (index >= 0 && index < self->size) ok = true;
    if (!ok) self->bounds.call();
    return self->items[(u8)index];
}

// 0x80785124 (0x98B)
extern "C" void fn_1_274D70(ParticleMgr* self, s32 index, const Vec3* pos) {
    particleAtU8(self, index)->pos = *pos;
}

// 0x807851bc (0x98B)
extern "C" void fn_1_274E08(ParticleMgr* self, s32 index, const Vec3* extra) {
    particleAtU8(self, index)->extra = *extra;
}

// 0x80785254 (0x84B)
extern "C" Particle* fn_1_274EA0(ParticleMgr* self, s32 index, u8 skip) {
    Particle* p = particleAtU8(self, index);
    p->skip = skip;
    return p;
}

// 0x807852d8 (0x74B)
extern "C" Particle* fn_1_274F24(ParticleMgr* self, s32 index) {
    return particleAtU8(self, index);
}

// 0x8078534c (0x50B)
// vtable: lbl_1_data_1EBE0+0xC
extern "C" void fn_1_274F98(FloatArray* self, s32 count) {
    self->size = count;
    self->items = (f32*)::operator new[](count * sizeof(f32));
    self->vtbl.call(0);
}

// 0x8078539c (0x78B)
// vtable: lbl_1_data_1EBE0+0x10
extern "C" void fn_1_274FE8(FloatArray* self, s32 count, void* heap) {
    self->size = count;
    if (heap == 0) {
        heap = sCurrentHeap__Q23EGG4Heap;
    }
    self->items = (f32*)__nwa__FUlPQ23EGG4Heapi(self->size * sizeof(f32), heap, 4);
    self->vtbl.call(heap);
}

// 0x80785414 (0x4B)
// vtable: lbl_1_data_1EBE0+0x14
extern "C" void fn_1_275060() {}

// 0x80785418 (0x50B)
// vtable: lbl_1_data_1EBFC+0xC
extern "C" void fn_1_275064(PtrArray* self, s32 count) {
    self->size = count;
    self->items = (Particle**)::operator new[](count * sizeof(Particle*));
    self->vtbl.call(0);
}

// 0x80785468 (0x78B)
// vtable: lbl_1_data_1EBFC+0x10
extern "C" void fn_1_2750B4(PtrArray* self, s32 count, void* heap) {
    self->size = count;
    if (heap == 0) {
        heap = sCurrentHeap__Q23EGG4Heap;
    }
    self->items = (Particle**)__nwa__FUlPQ23EGG4Heapi(self->size * sizeof(Particle*), heap, 4);
    self->vtbl.call(heap);
}
