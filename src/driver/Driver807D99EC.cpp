typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct Mtx34 {
    f32 m[3][4];
};

struct CallbackArg {
    Mtx34* mtx;
};

struct Driver {
    u8 p00[0x114];
    Mtx34 f114;
    u8 p144[0x4bc - 0x144];
    f32 f4BC;
    f32 f4C0;
    u8 p4C4[0x6dc - 0x4c4];
    s32 f6DC;
    void* f6E0;
};

struct DriverCalcWorldCB {
    u8 p00[0x10];
    Driver* driver;
    u8 p14[4];
    Mtx34 f18;
    Mtx34 f48;
    u8 f78;
    u8 f79;
    u8 p7A[2];
    s32 f7C;
    s32 f80;
};

extern "C" {
extern const f32 lbl_1_rodata_17E7C;

void PSMTXCopy(const Mtx34*, Mtx34*);
void PSMTXConcat(const Mtx34*, const Mtx34*, Mtx34*);
void MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(Mtx34*, const Vec3*, f32);
u32 calcHandPos__Q24Item7ItemObjFRCQ23EGG9Matrix34f(void*, Mtx34*);
u32 __dt__17DriverCalcWorldCBFv(u32, u32);
}

extern "C" {

// 0x807d99ec | DriverCalcWorldCB::ExecCallbackB
void DriverCalcWorldCB_execCallbackB(DriverCalcWorldCB* self, CallbackArg* arg) {
    Mtx34* m = &self->f18;
    if (m != 0) {
        PSMTXCopy(arg->mtx, m);
    }
    Driver* drv = self->driver;
    Mtx34 rot;
    Vec3 pos;
    f32 x = self->f18.m[0][3], y = self->f18.m[1][3], z = self->f18.m[2][3];
    pos.x = x; pos.y = y; pos.z = z;
    Vec3 axis;
    axis.x = drv->f114.m[0][0];
    axis.y = drv->f114.m[1][0];
    axis.z = drv->f114.m[2][0];
    MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(
        &rot, &axis, lbl_1_rodata_17E7C * (f32)drv->f4C0);
    PSMTXConcat(&rot, &self->f18, &self->f18);

    drv = self->driver;
    axis.x = drv->f114.m[0][1];
    axis.y = drv->f114.m[1][1];
    axis.z = drv->f114.m[2][1];
    MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(
        &rot, &axis, lbl_1_rodata_17E7C * (f32)drv->f4BC);
    PSMTXConcat(&rot, &self->f18, &self->f18);

    self->f18.m[0][3] = pos.x;
    self->f18.m[1][3] = pos.y;
    self->f18.m[2][3] = pos.z;
    PSMTXCopy(&self->f18, arg->mtx);
    self->f78 = 1;
}

// 0x807d9b0c (0xB4B) | DriverCalcWorldCB::ExecCallbackC
void DriverCalcWorldCB_execCallbackC(DriverCalcWorldCB* self, Mtx34* mtxs) {
    Driver* drv = self->driver;
    if (drv->f6DC > 0) {
        calcHandPos__Q24Item7ItemObjFRCQ23EGG9Matrix34f(drv->f6E0, &mtxs[self->f7C]);
    }
    PSMTXCopy(&mtxs[self->f80], &self->f48);
    self->f79 = 1;
}

// 0x807d9b80 (0x8B) | DriverCalcWorldCB::ExecCallbackC(thunk)
#pragma dont_inline on
void DriverCalcWorldCB_execCallbackC_thunk(u32 self, u32 arg1) {
    self = self - 8;
    DriverCalcWorldCB_execCallbackC((DriverCalcWorldCB*)self, (Mtx34*)arg1);
    return;
}
#pragma dont_inline reset

// 0x807d9b88 (0x8B) | DriverCalcWorldCB::ExecCallbackB(thunk)
void DriverCalcWorldCB_execCallbackB_thunk(u32 self, u32 arg1) {
    self = self - 8;
    DriverCalcWorldCB_execCallbackB((DriverCalcWorldCB*)self, (CallbackArg*)arg1);
    return;
}

// 0x807d9b90 (0x8B) | DriverCalcWorldCB::__dt(thunk)
u32 DriverCalcWorldCB_destroy_thunk(u32 self, u32 arg1) {
    self = self - 8;
    return (u32)__dt__17DriverCalcWorldCBFv(self, arg1);
}

}
