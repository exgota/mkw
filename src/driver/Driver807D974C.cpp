#include <nw4r/g3d/g3d_resmdl.hpp>

struct Mtx34 {
    f32 m[3][4];
    inline Mtx34& operator=(const Mtx34& o) {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        return *this;
    }
};

struct ModelRes {
    u8 p00[0x18];
    void* f18;
    s32 f1C;
    u8 p20[0x4f8 - 0x20];
    void* f4F8;
    s32 f4FC;
    u8 p500[0x558 - 0x500];
    nw4r::g3d::ResNode f558;
};

struct Driver {
    u8 p00[0x104];
    ModelRes* res;
    u8 p108[0x114 - 0x108];
    Mtx34 f114;
    u8 p144[0x147 - 0x144];
    u8 f147;
};

struct ScnMdlSimple {
    u8 p00[0x11c];
    void* f11C;
    u8 p120[2];
    u16 f122;
};

struct ScnObjHandle {
    ScnMdlSimple* ptr;
    s32 type;
};

struct BaseObj {
    ScnObjHandle* handles[1];
    u8 p04[4];
};

struct ICallback {
    void* vt;
};

struct DriverCalcWorldCB : BaseObj, ICallback {
    void* vtC;
    Driver* driver;
    u32 f14;
    Mtx34 f18;
    Mtx34 f48;
    u8 f78;
    u8 f79;
    u8 p7A[2];
    s32 f7C;
    s32 f80;
};

extern "C" {
extern void* lbl_1_data_20128[];

void __ct__13ModelCalcBaseFP13ModelDirectorP13ModelDirector(void*, void*, int);
void EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(ScnMdlSimple*, int);
}

static inline ScnMdlSimple* getScnMdl(ScnObjHandle* h) {
    bool ok = (h->type == 0 || h->type == 1);
    return ok ? h->ptr : 0;
}

/* DriverController_getBoneMatId */
extern "C" u32 DriverController_getBoneMatId(u32 self, u32 arg1) {
    u32 v0;
    self = *(u32*)((u8*)self + 0x10);
    v0 = (u32)((s32)arg1 * 0x60);
    self = *(u32*)((u8*)self + 0x104);
    self = self + v0;
    v0 = *(u32*)((u8*)self + 0x18);
    if ((s32)v0 != 0) {
        self = *(u32*)((u8*)self + 0x1C);
        return (u32)self;
    }
    self = -1;
    return (u32)self;
}

static inline void copyMtx34(Mtx34& dst, const Mtx34& src) {
    const f32* s = &src.m[0][0];
    f32* d = &dst.m[0][0];
    for (s32 i = 0; i < 12; i++) {
        d[i] = s[i];
    }
}

/* DriverCalcWorldCB::DriverCalcWorldCB */
extern "C" DriverCalcWorldCB* __ct__17DriverCalcWorldCBFPvPv(DriverCalcWorldCB* self, void* arg4, Driver* drv) {
    __ct__13ModelCalcBaseFP13ModelDirectorP13ModelDirector(self, arg4, 0);
    self->vtC = lbl_1_data_20128;
    self->vt = lbl_1_data_20128 + 2;
    self->driver = drv;
    self->f14 = 0;

    for (s32 i = 0; i < 2; i++) {
        u8* base = (u8*)self->handles[0];
        ScnMdlSimple* mdl = getScnMdl(*(ScnObjHandle**)(base + i * 4 + 0x14));
        mdl->f11C = static_cast<ICallback*>(self);
        if (self->driver->f147 != 0) {
            u32 id = self->driver->res->f558.GetID();
            mdl->f122 = (u16)id;
            EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(mdl, 2);
        }
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(mdl, 4);
    }

    {
        ModelRes* res = self->driver->res;
        self->f7C = res->f4F8 ? res->f4FC : -1;
    }
    {
        ModelRes* res = self->driver->res;
        self->f80 = res->f18 ? res->f1C : -1;
    }
    copyMtx34(self->f18, self->driver->f114);
    copyMtx34(self->f48, self->driver->f114);
    self->f78 = 0;
    self->f79 = 0;
    return self;
}

extern "C" {
void DriverCalcWorldCB_destroy_thunk();
void ExecCallbackA__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld();
void DriverCalcWorldCB_execCallbackB_thunk();
void DriverCalcWorldCB_execCallbackC_thunk();
void __dt__17DriverCalcWorldCBFv();
void DriverCalcWorldCB_execCallbackC();
void DriverCalcWorldCB_execCallbackB();
void fn_1_2B948C();
void fn_1_2BBDBC();
void vf34__17DriverCalcWorldCBFv();
void fn_1_2BB964();
void fn_1_2BB96C();

void* lbl_1_data_20128[] = {
    0,
    0,
    0,
    0,
    (void*)DriverCalcWorldCB_destroy_thunk,
    (void*)ExecCallbackA__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld,
    (void*)DriverCalcWorldCB_execCallbackB_thunk,
    (void*)DriverCalcWorldCB_execCallbackC_thunk,
    (void*)__dt__17DriverCalcWorldCBFv,
    (void*)DriverCalcWorldCB_execCallbackC,
    (void*)DriverCalcWorldCB_execCallbackB,
    (void*)fn_1_2B948C,
    (void*)fn_1_2BBDBC,
    (void*)vf34__17DriverCalcWorldCBFv,
    (void*)fn_1_2BB964,
    (void*)fn_1_2BB96C,
};
}
