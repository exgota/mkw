// The Mii heads that ride along on karts and in menus: model set-up, colours, blinking and expressions.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 fx, f32 fy, f32 fz) : x(fx), y(fy), z(fz) {}
};

struct Mtx34 {
    union {
        f32 m[3][4];
        double _align;
    };
};

struct Color4 {
    u8 r, g, b, a;
};

struct ScnObjHolder {
    void* obj;
    s32 type;
};

struct MiiData {
    u8 pad00[0x64];
    u32 f64;
    u8 pad68[0x38];
    Color4 fA0; // 0xa0
};

struct Sub6C {
    u8 pad00[0x4];
    void* f04;
};

struct Random {
    u8 pad00[0x18];
};

struct MiiHeadsModel {
    virtual ~MiiHeadsModel();             // 0x08
    virtual void v0c();                   // 0x0c
    virtual void v10();                   // 0x10
    virtual void setScale(const Vec3*);   // 0x14

    u32 f04;                    // 0x04
    u8 pad08[0x8];
    void** f10;                 // 0x10
    ScnObjHolder* holders[2];   // 0x14, 0x18
    u8 pad1C[0x8];
    u32 f24;                    // 0x24
    u8 pad28[0x24];
    MiiData* mii;               // 0x4c
    void* driverModel;          // 0x50
    u32 id;                     // 0x54
    s32 f58;                    // 0x58
    s32 f5C;                    // 0x5c
    u32 f60;                    // 0x60
    u32 f64;                    // 0x64
    Random* rng;                // 0x68
    Sub6C* f6C;                 // 0x6c
};

static const f32 zero[] = {0.0f};
static const u32 flags[] = {127, 1, 1, 99, 3, 35, 35};
static const u32 blinkIntervals[] = {10, 10, 30, 50, 80, 90, 100, 130, 170, 190, 270};

extern "C" {
extern u32 lbl_1_bss_4274;
extern u32 lbl_1_bss_6770;
u32 lbl_1_data_20200[] = {10, 10, 12, 0, 0, 2, 2};
extern void* lbl_1_data_20240[];
extern u8* spInstance__Q26System10RaceConfig;
extern void* spInstance__13DriverManager;

extern u32 SetExpression__Q34nw4r3g3d6ScnRflF13RFLExpression(void*, u32);
extern void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, const Mtx34*);
extern void makeRT__Q23EGG9Matrix34fFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(Mtx34*, const Vec3*, const Vec3*);
extern void PSMTXCopy(const void*, Mtx34*);
extern void PSMTXIdentity(Mtx34*);
extern u32 OSGetTick();
extern Random* __ct__Q24Util6RandomFUl(void*, u32);
extern u32 nextU32__Q24Util6RandomFUl(Random*, u32);
extern void __ct__13ModelDirectorFUlP8ClipInfoUl(MiiHeadsModel*, u32, u32, u32);
extern void __ct__13ModelDirectorFlUlUl(MiiHeadsModel*, u32, u32, u32);
extern void __dt__13ModelDirectorFv(MiiHeadsModel*, u32);
extern Sub6C* loadMii__13ModelDirectorFPQ26System3MiiP13ModelDirectorUlUlll(MiiHeadsModel*, MiiData*, void*, u32, u32, u32, u32);
extern void setMii__13ModelDirectorFPQ26System3Mii(MiiHeadsModel*, MiiData*);
extern const Vec3* Kart_getMiiDispEntry(u32);
extern Color4 fn_1_27CB84(void*, u32);
extern void fn_1_2C09B4(void*, const Color4*);
extern void fn_1_2C0ABC(void*, const Color4*);
extern void MiiHeadsModel_init(MiiHeadsModel*, s32, s32, u32, u32);
}

static inline MiiData* getRaceConfigMii(u32 idx) {
    u8* base = spInstance__Q26System10RaceConfig + ((u8)idx) * 0xf0;
    return (MiiData*)(base + 0xc2c);
}

// Written in two steps: this keeps the pointer in its own variable, which decides the registers in MiiHeadsModel_init.
static inline u8* getRacer(u32 idx) {
    u8* racer = spInstance__Q26System10RaceConfig;
    racer += idx * 0xf0;
    return racer;
}

static inline void setMtxAll(MiiHeadsModel* self, const Mtx34* mtx) {

    for (s32 i = 0; i < 2; i++) {
        void* obj = self->holders[i]->obj;
        if (obj != 0) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj, 0, mtx);
        }
    }
}

static inline void setRflExpr(MiiHeadsModel* self, u32 expr) {
    ScnObjHolder* h0 = self->holders[0];
    void* obj0 = (h0->type == 4) ? h0->obj : (void*)0;
    SetExpression__Q34nw4r3g3d6ScnRflF13RFLExpression(obj0, expr);
    ScnObjHolder* h1 = self->holders[1];
    void* obj1 = (h1->type == 4) ? h1->obj : (void*)0;
    SetExpression__Q34nw4r3g3d6ScnRflF13RFLExpression(obj1, expr);
}

extern "C" {

MiiHeadsModel* fn_1_2CB918(MiiHeadsModel* self, u32 type, void* driver, u32 id, u32 player) {
    __ct__13ModelDirectorFUlP8ClipInfoUl(self, lbl_1_data_20200[type], *(u32*)((u8*)driver + 0x44), 0);
    *(void**)self = lbl_1_data_20240;
    self->driverModel = driver;
    self->id = id;
    if (type - 3 <= 3u || type <= 1u) {
        self->mii = getRaceConfigMii(player);
    }
    MiiHeadsModel_init(self, type, 0, 0, 12);
    return self;
}

MiiHeadsModel* __ct__13MiiHeadsModelFUlP13ModelDirectorUlPQ26System3Miil(MiiHeadsModel* self, u32 type, void* driver, u32 id, MiiData* mii, u32 option) {
    __ct__13ModelDirectorFUlP8ClipInfoUl(self, lbl_1_data_20200[type], *(u32*)((u8*)driver + 0x44), 0);
    *(void**)self = lbl_1_data_20240;
    self->mii = mii;
    self->driverModel = driver;
    self->id = id;
    MiiHeadsModel_init(self, type, 0, option, 12);
    return self;
}

// MiiHeadsModel::__ct(miiIdx, r9)
MiiHeadsModel* MiiHeadsModel___ct_miiIdx_r9_(MiiHeadsModel* self, u32 arg1, void* arg2, u32 arg3, u32 arg4, u32, u32 arg6) {
    __ct__13ModelDirectorFUlP8ClipInfoUl(self, lbl_1_data_20200[arg1], lbl_1_bss_4274, 0x100);
    *(void**)self = lbl_1_data_20240;
    self->driverModel = arg2;
    self->id = arg3;
    if ((u32)(arg1 - 3) <= 3u || arg1 <= 1u) {
        self->mii = getRaceConfigMii(arg4);
    }
    MiiHeadsModel_init(self, (s32)arg1, 0, 0, arg6);
    return self;
}

MiiHeadsModel* fn_1_2CBB14(MiiHeadsModel* self, u32 arg1, void* arg2, u32 arg3, u32 arg4) {
    __ct__13ModelDirectorFlUlUl(self, 1, lbl_1_data_20200[arg1], 0);
    *(void**)self = lbl_1_data_20240;
    self->driverModel = arg2;
    self->id = arg3;
    if ((u32)(arg1 - 3) <= 3u || arg1 <= 1u) {
        self->mii = getRaceConfigMii(arg4);
    }
    MiiHeadsModel_init(self, (s32)arg1, 0, 0, 0xc);
    return self;
}

void fn_1_2CBBC8(MiiHeadsModel* self, u32 arg1, u32 arg2, u32 arg3) {
    if ((u32)(arg1 - 3) <= 3u || arg1 <= 1u) {
        self->mii = getRaceConfigMii(arg2);
    }
    MiiHeadsModel_init(self, (s32)arg1, 0, 0, arg3);
}

// MiiHeadsModel::__ct(Mii, r9)
MiiHeadsModel* MiiHeadsModel___ct_Mii_r9_(MiiHeadsModel* self, u32 arg1, void* arg2, u32 arg3, MiiData* arg4, u32, u32 arg6) {
    __ct__13ModelDirectorFlUlUl(self, 1, lbl_1_data_20200[arg1], 0);
    *(void**)self = lbl_1_data_20240;
    self->mii = arg4;
    self->driverModel = arg2;
    self->id = arg3;
    MiiHeadsModel_init(self, (s32)arg1, 0, arg6, 0xc);
    return self;
}

// MiiHeadsModel::Init
void MiiHeadsModel_init(MiiHeadsModel* self, s32 arg1, s32 arg2, u32 arg3, u32 arg4) {
    if (arg2 != 1 && arg2 != 2) {
        if (arg4 < 0xc) {
            u8* cfg = getRacer(arg4);
            if (*(s32*)(cfg + 0x38) == 3 && (self->f04 & 0x00100000) == 0) {
                self->f24 = 1;
            }
            u32 opt = (arg1 == 6) ? 0x40u : 0x80u;
            self->f6C = loadMii__13ModelDirectorFPQ26System3MiiP13ModelDirectorUlUlll(self, self->mii, self->driverModel, opt, flags[arg1], arg3, arg4);
        } else {
            u32 opt = (arg1 == 6) ? 0x40u : 0x80u;
            self->f6C = loadMii__13ModelDirectorFPQ26System3MiiP13ModelDirectorUlUlll(self, self->mii, self->driverModel, opt, flags[arg1], arg3, (u32)-1);
        }
    } else if (arg2 == 1) {
        setMii__13ModelDirectorFPQ26System3Mii(self, self->mii);
    } else {
        self->f6C->f04 = self->driverModel;
    }

    const Vec3* v = Kart_getMiiDispEntry(self->id);
    Mtx34 mtx;
    f32 sx = v->x;
    Vec3 scale;
    scale.x = sx;
    scale.y = sx;
    scale.z = sx;
    Vec3 rot;
    rot.x = zero[0];
    rot.y = -1.57079637f;
    rot.z = 3.14159274f;
    const f32 unitScale = 1.0f;
    Vec3 trans(v->z, -v->y, zero[0]);
    makeRT__Q23EGG9Matrix34fFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(&mtx, &rot, &trans);

    setMtxAll(self, &mtx);
    self->setScale(&scale);

    if ((u32)(arg1 - 3) <= 3u || (u32)arg1 <= 1u) {
        Color4 col1 = fn_1_27CB84(spInstance__13DriverManager, self->mii->f64);
        fn_1_2C09B4(self->driverModel, &col1);

        Color4 col2 = self->mii->fA0;
        fn_1_2C0ABC(self->driverModel, &col2);
    }

    if (arg2 == 0) {
        u32 tick = OSGetTick();
        void* mem = ::operator new(0x18);
        if (mem != 0) {
            mem = __ct__Q24Util6RandomFUl(mem, (tick >> 8) | (tick << 24));
        }
        self->rng = (Random*)mem;
    }

    self->f58 = arg1;
}

void fn_1_2CBEF8(MiiHeadsModel* self, s32 arg1, u32, MiiData* arg3) {
    self->mii = arg3;
    MiiHeadsModel_init(self, arg1, 1, 0, 0xc);
}

// MiiHeadsModel::UpdateParams
void MiiHeadsModel_updateParams(MiiHeadsModel* self, s32 arg1, u32, u32 arg3, MiiData* arg4) {
    self->mii = arg4;
    self->id = arg3;
    MiiHeadsModel_init(self, arg1, 1, 0, 0xc);
}

void fn_1_2CBF24(MiiHeadsModel* self, s32 arg1, void* arg2, u32 arg3) {
    self->driverModel = arg2;
    self->id = arg3;
    MiiHeadsModel_init(self, arg1, 2, 0, 0xc);
}

void setPositionAndScale__13MiiHeadsModelFfff(MiiHeadsModel* self, f32 x, f32 y, f32 s) {
    Vec3 pos(x, y, zero[0]);
    Mtx34 mtx;
    u8* sub = (u8*)(*self->f10);
    if (sub != 0) {
        PSMTXCopy(sub + 0xc, &mtx);
    } else {
        PSMTXIdentity(&mtx);
    }
    mtx.m[0][3] = pos.x;
    mtx.m[1][3] = pos.y;
    mtx.m[2][3] = pos.z;

    setMtxAll(self, &mtx);

    Vec3 scale(s, s, s);
    self->setScale(&scale);
}

// MiiHeadsModel::SetExpression
void MiiHeadsModel_setExpression(MiiHeadsModel* self, s32 expr) {
    if (self->f58 == 1) {
        expr = 0;
    }
    if (self->f5C == expr) {
        return;
    }
    switch (expr) {
    case 5:
        setRflExpr(self, 4);
        break;
    case 6:
        setRflExpr(self, 2);
        break;
    case 7:
        setRflExpr(self, 6);
        break;
    case 4:
        setRflExpr(self, 3);
        break;
    case 2:
        setRflExpr(self, 1);
        break;
    case 1:
        setRflExpr(self, 3);
        break;
    case 0:
        setRflExpr(self, 0);
        break;
    case 3:
        setRflExpr(self, 5);
        self->f60 = 0;
        self->f64 = 5;
        break;
    }
    self->f5C = expr;
}

void fn_1_2CC314(MiiHeadsModel* self) {
    if (self->f5C != 3) {
        return;
    }
    if (self->f60 == 0) {
        if (--self->f64 == 0) {
            setRflExpr(self, 0);
            self->f60 = blinkIntervals[nextU32__Q24Util6RandomFUl(self->rng, lbl_1_bss_6770)];
        }
    } else {
        if (--self->f60 == 0) {
            setRflExpr(self, 5);
            self->f64 = 5;
        }
    }
}

u32 fn_1_2CC430(MiiHeadsModel* self, u32 arg1) {
    ScnObjHolder* h0 = self->holders[0];
    void* obj0 = (h0->type == 4) ? h0->obj : (void*)0;
    SetExpression__Q34nw4r3g3d6ScnRflF13RFLExpression(obj0, arg1);
    ScnObjHolder* h1 = self->holders[1];
    void* obj1 = (h1->type == 4) ? h1->obj : (void*)0;
    return SetExpression__Q34nw4r3g3d6ScnRflF13RFLExpression(obj1, arg1);
}

// MiiHeadsModel::__dt
MiiHeadsModel* MiiHeadsModel_destroy(MiiHeadsModel* self, s32 flag) {
    if (self != 0) {
        __dt__13ModelDirectorFv(self, 0);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

}

extern "C" {
MiiHeadsModel* MiiHeadsModel_destroy(MiiHeadsModel* self, s32 flag); void setVisible__13ModelDirectorFb(); void setDraw__13ModelDirectorFb(); void setScale__13ModelDirectorFRCQ23EGG8Vector3f();
void setScale__13ModelDirectorFf(); void getScale__13ModelDirectorCFRQ23EGG8Vector3f(); void setScnMdlOptions__13ModelDirectorFPQ34nw4r3g3d6ScnObjbb(); void appendToScene__13ModelDirectorFv();
void* lbl_1_data_20240[] __attribute__((aligned(8))) = {
    0, 0, (void*)MiiHeadsModel_destroy, (void*)setVisible__13ModelDirectorFb,
    (void*)setDraw__13ModelDirectorFb, (void*)setScale__13ModelDirectorFRCQ23EGG8Vector3f, (void*)setScale__13ModelDirectorFf, (void*)getScale__13ModelDirectorCFRQ23EGG8Vector3f,
    (void*)setScnMdlOptions__13ModelDirectorFPQ34nw4r3g3d6ScnObjbb, (void*)appendToScene__13ModelDirectorFv,
};
}
