#include <rk_types.h>

struct ClipInfo {
    u8 pad[0x20];
    u32 flags;
};

struct Vec3 {
    f32 x, y, z;
};

struct Vec3Words {
    u32 x, y, z;
};

struct Mtx {
    union {
        f32 m[3][4];
        f64 _align;
    };
    Mtx& operator=(const Mtx& o) {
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

struct ResFile {
    void* data;
};

struct ModelDirector {
    virtual void d0();
    virtual void setVisible(u32);
    virtual void d2();
    virtual void d3();
    virtual void setScale(f32);
    u8 pad04[0x0c];
    void* mdl;
    void* scn[2];
    u8 pad1c[0xc];
    u32 anm;
};

struct ShadowModel {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void setScale(Vec3*);
    u8 pad04[0x0c];
    void* mdl;
    void* scn[2];
};

struct Animation {
    virtual f32 getFrameCount();
};

struct Vec3f {
    f32 x, y, z;
    Vec3f& operator=(const Vec3f& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct RoutePoint {
    f32 x, y, z;
    u32 settings;
};

struct Route {
    virtual void d0();
    virtual void d1();
    virtual void setPoint(s32, f32);
    virtual s32 update();
    virtual void setSpeed(f32);
    u8 pad04[4];
    RoutePoint* points;
    u8 pad0c[0xc];
    Vec3 pos;
    Vec3 dir;
    f32 speed;
    u8 pad34[0x14];
    s16 index;
};

struct ColInfo {
    Vec3 floorNormal;
    Vec3 wallNormal;
    Vec3 tangent;
    u8 pad24[0x34];
    u32 closestKclIdx;

    ColInfo() {
        f32 zero = 0.0f;
        floorNormal.x = zero;
        floorNormal.y = zero;
        floorNormal.z = zero;
        wallNormal.x = zero;
        wallNormal.y = zero;
        wallNormal.z = zero;
        closestKclIdx = 0;
    }
};

struct KoopaBall {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual ClipInfo* getClipInfo();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void vf68(u32);
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88(f32, f32);
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    u8 pad04[0x0c];
    ShadowModel* shadow;
    u8 pad14[0x0c];
    Route* route;
    u8 pad24[0x08];
    u16 flags;
    u8 pad2e[2];
    Vec3 pos;
    Vec3 scale;
    Vec3f rotation;
    u8 unk54;
    u8 pad55[3];
    Mtx matrix;
    u8 pad88[0x28];
    ModelDirector* modelB0;
    s32 state;
    Vec3f dir;
    f32 baseY;
    Vec3 velocity;
    u8 wasHit;
    u8 padD5[3];
    f32 rollSpeed;
    f32 shadowY;
    s32 waitTime;
    ModelDirector* modelE4;
    s32 timer;
    s32 duration;
    Mtx mtxF0;
    f32 rot;
    u8 canHitKarts;
    u8 pad125[3];
    f32 size;
    f32 sizeStep;

    void setPosX(f32 v) { flags |= 1; pos.x = v; }
    void setPosY(f32 v) { flags |= 1; pos.y = v; }
    void setPosZ(f32 v) { flags |= 1; pos.z = v; }
    void setScale(f32 v) {
        flags |= 8;
        scale.x = v;
        scale.y = v;
        scale.z = v;
    }
};

namespace EGG {
struct Effect {
    u8 data[0x7C];
    Effect(const char*, int);
    ~Effect();
    void create();
    void calc();
};
}

extern "C" {
extern void prepareAllAnimations__13ModelDirectorFv(ModelDirector*);
extern void* getActive__11AnmDirectorCF7AnmType(u32, u32);

extern Vec3 RKSystem_ey;
extern void* spInstance__13MapObjManager;
extern void bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(ResFile*, u32, const char*);
extern void PSMTXCopy(const void*, void*);
extern void PSMTXIdentity(void*);
extern void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, u32, const Mtx*);
extern void makeIdentity__Q23EGG9Matrix34fFv(Mtx*);
extern void setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(Mtx*, const Vec3*, f32);
extern void makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(Mtx*, const Vec3*);
extern void multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(const Mtx*, const Mtx*, Mtx*);
extern ModelDirector* __ct__13ModelDirectorFUlP8ClipInfoUl(ModelDirector*, u32, void*, u32);
extern void load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(ModelDirector*, const char*, ResFile*, void*);
extern void linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(
    ModelDirector*, u16, ResFile, const char*, u32, bool, const char*, long, u8);
extern void bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(ResFile*, u32, const char*);


extern void fn_1_2603F8(KoopaBall* self);
extern void fn_1_260F70(KoopaBall* self);
extern void normalise__Q23EGG8Vector3fFv(void*);
extern void setUpVector__6ObjectFRCQ23EGG8Vector3f(KoopaBall*, const Vec3*);
extern void updateMatrix__6ObjectFv(KoopaBall*);
extern void linkSound__6ObjectFUs(KoopaBall*, u16);
extern Vec3f getMatrixRotation__FRCQ23EGG9Matrix34f(const Mtx*);
extern Vec3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const Mtx*, s32);
extern void fn_1_261634(KoopaBall*);
extern void fn_1_261270(KoopaBall*);
extern void startSoundLimited__6ObjectFUlf(KoopaBall*, u32, f32);
extern void Vec3_scale(Vec3*, const Vec3f*, f32);
extern void Vec3_add(Vec3*, const Vec3*, const Vec3*);
extern void* spInstance__13DriverManager;
extern void fn_1_27D8B8(void*, const Vec3*, const Vec3f*, s32, s32, s32, s32, f32);
extern void* spInstance__Q24Item11ItemManager;
extern void hitObjs__Q24Item11ItemManagerFRCQ23EGG8Vector3fQ24Item9ItemObjIdf(void*, const Vec3*, s32, f32);
extern u32* const lbl_1_rodata_16FAC;
extern Vec3 VEC_INFINITY;
extern void* spInstance__Q25Field11CourseModel;
extern void* sInstance__Q27Effects3Mgr;
extern s32 checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
    void*, const Vec3*, const Vec3*, u32, ColInfo*, u32*, f32, u32);
extern void startNewSoundLimited__6ObjectFUlf(KoopaBall*, u32, f32);
extern s32 EffectMgr_isEveryoneLookingForwards(void*);
extern void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect*, const Mtx*);
extern void setScale__Q23EGG6EffectFf(EGG::Effect*, f32);
extern void fn_1_800C4(void*, s32);
}

// Tuning values. The names are guesses from how this file uses them.
f32 koopaBallRouteSpeed = 400.0f;
f32 koopaBallStartVelocityY = -30.0f;
f32 koopaBallBounceVelocityY = 60.0f;
f32 koopaBallHitVelocityY = 120.0f;
f32 koopaBallRollSpeed = 3.0f;
f32 koopaBallMinRollSpeed = 10.0f;
f32 koopaBallBounceFactor = 0.4f;
f32 koopaBallSlowDown = 3.0f;
s32 koopaBallWaitTime = 270;
s32 koopaBallWaitTimeTimeTrial = 210;
s32 koopaBallStartWaitTime = 221;
f32 koopaBallExplosionScale = 2.0f;
s32 koopaBallHitTime = 20;
f32 koopaBallPushRadius = 5000.0f;
f32 koopaBallPushA = 90.0f;
f32 koopaBallPushB = 60.0f;
f32 koopaBallPushC = 30.0f;
f32 koopaBallPushDistance = 2500.0f;

extern "C" extern void* lbl_1_data_1C840[59];

extern "C" {
struct MapdataGeoObj;
extern void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const MapdataGeoObj*, const char*);

KoopaBall* __ct__12ObjKoopaBallFRCQ26System13MapdataGeoObj(KoopaBall* self, const MapdataGeoObj* geo) {
    __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, geo, 0);
    *(void***)self = lbl_1_data_1C840;
    self->shadowY = 0.0f;
    1.0f; // the original has this constant here and never reads it
    return self;
}
}

static inline void copyMtx(Mtx* dst, const Mtx* src) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            dst->m[i][j] = src->m[i][j];
        }
    }
}

static inline void setTrans(Mtx* m, const Vec3* v) {
    m->m[0][3] = v->x;
    m->m[1][3] = v->y;
    m->m[2][3] = v->z;
}

static inline const Vec3f* getRotation(KoopaBall* self) {
    if (self->unk54) {
        return &self->rotation;
    }
    self->unk54 = 1;
    self->rotation = getMatrixRotation__FRCQ23EGG9Matrix34f(&self->matrix);
    return &self->rotation;
}

static inline void setupModelE4(KoopaBall* self) {
    void* mem = ::operator new(0x4c);
    ModelDirector* md = (ModelDirector*)mem;
    if (md) {
        md = __ct__13ModelDirectorFUlP8ClipInfoUl(md, 6, self->getClipInfo(), 0);
    }
    self->modelE4 = md;
    s32 zero = 0;
    ResFile file;
    file.data = 0;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 0, "bombCore.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->modelE4, "bombCore", &file, 0);
    ((void (*)(ModelDirector*, u32, ResFile, const char*, u32, s32, const char*, u32, u8))linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc)(
        self->modelE4, 0, file, "bombCore", 0, zero, 0, 9, zero);
    ((void (*)(ModelDirector*, u32, ResFile, const char*, u32, s32, const char*, u32, u8))linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc)(
        self->modelE4, 1, file, "bombCore", 2, zero, 0, 9, zero);
    ((void (*)(ModelDirector*, u32, ResFile, const char*, u32, s32, const char*, u32, u8))linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc)(
        self->modelE4, 2, file, "bombCoreRed", 1, zero, 0, 9, zero);
}

static inline f32 multiply(f32 a, f32 b) {
    return a * b;
}
static inline void updateBallMatrix(KoopaBall* self) {
    self->rot += multiply(-self->rollSpeed, 0.017453292f);
    Mtx rotm;
    Mtx out;
    Vec3 e;
    makeIdentity__Q23EGG9Matrix34fFv(&rotm);
    e.x = self->rot;
    e.y = 0.0f;
    e.z = 0.0f;
    makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&rotm, &e);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&rotm, &self->mtxF0, &out);
    u16 fl = self->flags;
    self->unk54 = 0;
    self->flags = fl | 4;
    copyMtx(&self->matrix, &out);
    setTrans(&self->matrix, &self->pos);
}

static inline void setPosXZ(KoopaBall* o, Vec3 v) {
    o->setPosX(v.x);
    o->setPosZ(v.z);
}

static inline void setVel(KoopaBall* o, f32 x, f32 y, f32 z) {
    o->velocity.x = x;
    o->velocity.y = y;
    o->velocity.z = z;
}

static inline void updateModelPos(ModelDirector* m, const Vec3& pos) {
    s32 i;
    Mtx cur;
    void* obj = *(void**)m->mdl;
    if (obj) {
        PSMTXCopy((u8*)obj + 0xc, &cur);
    } else {
        PSMTXIdentity(&cur);
    }
    cur.m[0][3] = pos.x;
    cur.m[1][3] = pos.y;
    cur.m[2][3] = pos.z;
    for (i = 0; i < 2; i++) {
        void* scn = *(void**)m->scn[i];
        if (scn) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(scn, 0, &cur);
        }
    }
}

static inline void state0UpdateInlined(KoopaBall* self) {
    switch (self->route->update()) {
    case 1:
        if (!self->wasHit) {
            self->velocity.y = koopaBallBounceVelocityY;
            self->route->setSpeed(koopaBallRouteSpeed / koopaBallSlowDown);
        }
        break;
    case 2: {
        self->state = 2;
        self->vf68(0);
        self->modelB0->setVisible(0);
        f32 f4 = 870.0f;
        f32 f3 = 940.0f;
        f32 f2 = 0.5f;
        f32 f1 = f4 * koopaBallExplosionScale;
        f1 = f1 / f3;
        f1 = f1 * f2;
        self->sizeStep = f1 / 25.0f;
        f32 s = f4 * koopaBallExplosionScale;
        self->flags |= 8;
        s = s / f3;
        s = s * f2;
        self->size = s;
        self->scale.x = s;
        self->scale.y = s;
        self->scale.z = s;
        fn_1_261634(self);
        self->timer = self->duration;
        startSoundLimited__6ObjectFUlf(self, 0x2ee, 0.0f);
        Vec3 t2;
        Vec3 t1;
        Vec3_scale(&t1, &self->dir, koopaBallPushDistance);
        Vec3_add(&t2, &self->pos, &t1);
        s32 c = koopaBallPushC;
        s32 b = koopaBallPushB;
        s32 a = koopaBallPushA;
        fn_1_27D8B8(spInstance__13DriverManager, &self->pos, (const Vec3f*)&t2, a, b, c, 0xc, koopaBallPushRadius);
        break;
    }
    }
    setPosXZ(self, self->route->pos);
    self->velocity.y -= 2.0f;
    self->setPosY(self->velocity.y + self->pos.y);
    fn_1_261270(self);
    updateBallMatrix(self);
}

static inline void state1Update(KoopaBall* self) {
    if (self->waitTime < 0) {
        self->state = 0;
        self->route->setSpeed(koopaBallRouteSpeed);
        self->rollSpeed = koopaBallRollSpeed;
        self->velocity.y = koopaBallStartVelocityY;
        if (((u8*)spInstance__13MapObjManager)[0x55]) {
            self->waitTime = koopaBallWaitTimeTimeTrial;
        } else {
            self->waitTime = koopaBallWaitTime;
        }
        self->vf68(1);
        self->modelB0->setVisible(1);
        self->canHitKarts = 1;
        self->wasHit = 0;
    }
}

extern "C" {
void ObjKoopaBall_onStart(KoopaBall* self) {
    self->state = 1;
    self->waitTime = koopaBallStartWaitTime;
    fn_1_2603F8(self);
    self->route->setPoint(0, 0.0f);
    self->route->setSpeed(koopaBallRouteSpeed);
    self->route->update();
    self->baseY = self->route->pos.y;
    self->setPosY(self->baseY);
    Mtx rotm;
    Vec3 up = self->route->dir;
    normalise__Q23EGG8Vector3fFv(&up);
    setUpVector__6ObjectFRCQ23EGG8Vector3f(self, &up);
    updateMatrix__6ObjectFv(self);
    copyMtx(&self->mtxF0, &self->matrix);
    self->rot = 0.0f;
    self->rollSpeed = koopaBallRollSpeed;
    Route* route = self->route;
    self->shadowY = 940.0f + route->points[route->index].y;
    self->velocity.y = koopaBallStartVelocityY;

    setupModelE4(self);

    prepareAllAnimations__13ModelDirectorFv(self->modelE4);
    Animation* anim = (Animation*)getActive__11AnmDirectorCF7AnmType(self->modelE4->anm, 0);
    f32 f = anim->getFrameCount();
    ModelDirector* model = self->modelE4;
    self->duration = (s32)f;
    model->setVisible(0);
    self->timer = -1;
    self->wasHit = 0;
    self->vf68(0);
    self->modelB0->setVisible(0);
    linkSound__6ObjectFUs(self, 0);
    self->canHitKarts = 1;
    makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&rotm, (const Vec3*)getRotation(self));
    self->dir = getColumn__5FieldFRCQ23EGG9Matrix34fi(&rotm, 2);
    normalise__Q23EGG8Vector3fFv(&self->dir);
    self->vf88(870.0f * koopaBallExplosionScale, 0.0f);
}

void fn_1_2603E8(KoopaBall* self) {
    self->waitTime = koopaBallStartWaitTime;
}

void fn_1_2603F8(KoopaBall* self) {
    void* mem = ::operator new(0x4c);
    ModelDirector* md = (ModelDirector*)mem;
    if (md) {
        md = __ct__13ModelDirectorFUlP8ClipInfoUl(md, 6, self->getClipInfo(), 0);
    }
    self->modelB0 = md;
    ResFile file;
    file.data = 0;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "koopaBall.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->modelB0, "ef_koopaBall", &file, 0);
    ResFile file2 = file;
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(
        self->modelB0, 0, file2, "ef_koopaBall", 2, false, 0, 9, 0);
    prepareAllAnimations__13ModelDirectorFv(self->modelB0);
    Mtx cur;
    Mtx rot;
    Mtx out;
    makeIdentity__Q23EGG9Matrix34fFv(&rot);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&rot, &RKSystem_ey, 1.5707964f);
    void* obj = *(void**)self->modelB0->mdl;
    if (obj) {
        PSMTXCopy((u8*)obj + 0xc, &cur);
    } else {
        PSMTXIdentity(&cur);
    }
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&cur, &rot, &out);
    s32 i;
    ModelDirector* m = self->modelB0;
    for (i = 0; i < 2; i++) {
        void* scn = *(void**)m->scn[0];
        if (scn) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(scn, 0, &out);
        }
        m = (ModelDirector*)((u8*)m + sizeof(void*));
    }
}

void fn_1_260570(KoopaBall* self) {
    void* mem = ::operator new(0x4c);
    ModelDirector* md = (ModelDirector*)mem;
    if (md) {
        md = __ct__13ModelDirectorFUlP8ClipInfoUl(md, 6, self->getClipInfo(), 0);
    }
    self->modelE4 = md;
    ResFile file;
    file.data = 0;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 0, "bombCore.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->modelE4, "bombCore", &file, 0);
    ResFile a = file;
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(
        self->modelE4, 0, a, "bombCore", 0, false, 0, 9, 0);
    ResFile b = file;
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(
        self->modelE4, 1, b, "bombCore", 2, false, 0, 9, 0);
    ResFile c = file;
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(
        self->modelE4, 2, c, "bombCoreRed", 1, false, 0, 9, 0);
}

void fn_1_2606B0(KoopaBall* self) {
    prepareAllAnimations__13ModelDirectorFv(self->modelE4);
    Animation* anim = (Animation*)getActive__11AnmDirectorCF7AnmType(self->modelE4->anm, 0);
    f32 f = anim->getFrameCount();
    ModelDirector* model = self->modelE4;
    self->duration = (s32)f;
    model->setVisible(0);
}

void ObjKoopaBall_update(KoopaBall* self) {
    switch (self->state) {
    case 0:
        state0UpdateInlined(self);
        break;
    case 2:
        fn_1_260F70(self);
        break;
    case 1:
        state1Update(self);
        break;
    }
    self->waitTime--;
    updateModelPos(self->modelB0, self->pos);
    Route* route = self->route;
    Vec3 vel;
    Vec3_scale(&vel, (const Vec3f*)&route->dir, route->speed);
    setVel(self, vel.x, self->velocity.y, vel.z);
}

void fn_1_260B98(KoopaBall* self) {
    switch (self->route->update()) {
    case 1:
        if (!self->wasHit) {
            self->velocity.y = koopaBallBounceVelocityY;
            self->route->setSpeed(koopaBallRouteSpeed / koopaBallSlowDown);
        }
        break;
    case 2: {
        self->state = 2;
        self->vf68(0);
        self->modelB0->setVisible(0);
        f32 f2 = 0.5f;
        f32 f3 = 940.0f;
        f32 f4 = 870.0f;
        f32 f1 = f4 * koopaBallExplosionScale;
        f1 = f1 / f3;
        f1 = f1 * f2;
        self->sizeStep = f1 / 25.0f;
        f32 s = f4 * koopaBallExplosionScale;
        self->flags |= 8;
        s = s / f3;
        s = s * f2;
        self->size = s;
        self->scale.x = s;
        self->scale.y = s;
        self->scale.z = s;
        fn_1_261634(self);
        self->timer = self->duration;
        startSoundLimited__6ObjectFUlf(self, 0x2ee, 0.0f);
        Vec3 t2;
        Vec3 t1;
        Vec3_scale(&t1, &self->dir, koopaBallPushDistance);
        Vec3_add(&t2, &self->pos, &t1);
        s32 c = koopaBallPushC;
        s32 b = koopaBallPushB;
        s32 a = koopaBallPushA;
        fn_1_27D8B8(spInstance__13DriverManager, &self->pos, (const Vec3f*)&t2, a, b, c, 0xc, koopaBallPushRadius);
        break;
    }
    }
    setPosXZ(self, self->route->pos);
    self->velocity.y -= 2.0f;
    self->setPosY(self->velocity.y + self->pos.y);
    fn_1_261270(self);
    updateBallMatrix(self);
}

void fn_1_260E94(KoopaBall* self) {
    state1Update(self);
}

}
static inline void hitItems(KoopaBall* o) {
    void* mgr = spInstance__Q24Item11ItemManager;
    f32 radius = 870.0f * koopaBallExplosionScale;
    hitObjs__Q24Item11ItemManagerFRCQ23EGG8Vector3fQ24Item9ItemObjIdf(mgr, &o->pos, 9, radius);
}
extern "C" {
void fn_1_260F70(KoopaBall* self) {
    s32 i;
    ModelDirector* m = self->modelE4;
    Mtx cur;
    void* obj = *(void**)m->mdl;
    if (obj) {
        PSMTXCopy((u8*)obj + 0xc, &cur);
    } else {
        PSMTXIdentity(&cur);
    }
    cur.m[0][3] = self->pos.x;
    cur.m[1][3] = self->pos.y;
    cur.m[2][3] = self->pos.z;
    for (i = 0; i < 2; i++) {
        void* scn = *(void**)m->scn[i];
        if (scn) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(scn, 0, &cur);
        }
    }
    if (self->timer > 30) {
        self->size += self->sizeStep;
        self->setScale(self->size);
    }
    if (self->timer == koopaBallHitTime) {
        self->vf90();
    }
    if (--self->timer == 0) {
        self->size = 1.01f;
        self->setScale(self->size);
        self->modelE4->setVisible(0);
        self->route->setPoint(0, 0.0f);
        Route* route = self->route;
        f32 z = route->pos.z;
        f32 x = route->pos.x;
        f32 y = self->baseY;
        self->pos.x = x;
        self->pos.z = z;
        self->flags |= 1;
        self->pos.y = y;
        self->vf94();
        self->state = 1;
    }
    if (self->timer > koopaBallHitTime) {
        hitItems(self);
    }
}

void fn_1_261168(KoopaBall* self) {
    self->rot += multiply(-self->rollSpeed, 0.017453292f);
    Mtx rotm;
    Mtx out;
    Vec3 e;
    makeIdentity__Q23EGG9Matrix34fFv(&rotm);
    e.x = self->rot;
    e.y = 0.0f;
    e.z = 0.0f;
    makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&rotm, &e);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&rotm, &self->mtxF0, &out);
    u16 fl = self->flags;
    self->unk54 = 0;
    self->flags = fl | 4;
    copyMtx(&self->matrix, &out);
    setTrans(&self->matrix, &self->pos);
}
}

static inline s32 checkCourse(const Vec3& pos, ColInfo& col, f32 radius) {
    return checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
        spInstance__Q25Field11CourseModel, &pos, &VEC_INFINITY, 0x20e80fff, &col, lbl_1_rodata_16FAC,
        radius, 0);
}

extern "C" {
void fn_1_261270(KoopaBall* self) {
    ColInfo col;
    f32 radius = 100.0f;
    f32 offsetY = -900.0f;
    Vec3 offset;
    offset.x = 0.0f;
    offset.y = offsetY;
    offset.z = 0.0f;
    Vec3 center;
    Vec3_add(&center, &self->pos, &offset);
    if (checkCourse(center, col, radius)) {
        self->velocity.y *= -koopaBallBounceFactor;
        if (self->rollSpeed < koopaBallMinRollSpeed) {
            self->rollSpeed = koopaBallMinRollSpeed;
        }
        Vec3 pos;
        Vec3_add(&pos, &self->pos, &col.tangent);
        f32 z = pos.z;
        f32 y = pos.y;
        f32 x = pos.x;
        self->flags |= 1;
        self->pos.x = x;
        self->pos.y = y;
        self->pos.z = z;
        if (self->velocity.y > 10.0f) {
            startNewSoundLimited__6ObjectFUlf(self, 0x2ec, 0.0f);
        }
    }
}

void fn_1_2613C0(KoopaBall* self) {
    self->state = 2;
    self->vf68(0);
    self->modelB0->setVisible(0);
    f32 f2 = 0.5f;
    f32 f3 = 940.0f;
    f32 f4 = 870.0f;
    f32 f1 = f4 * koopaBallExplosionScale;
    f1 = f1 / f3;
    f1 = f1 * f2;
    self->sizeStep = f1 / 25.0f;
    f32 s = f4 * koopaBallExplosionScale;
    self->flags |= 8;
    s = s / f3;
    s = s * f2;
    self->size = s;
    self->scale.x = s;
    self->scale.y = s;
    self->scale.z = s;
    fn_1_261634(self);
    self->timer = self->duration;
    startSoundLimited__6ObjectFUlf(self, 0x2ee, 0.0f);
    Vec3 t1;
    Vec3 t2;
    Vec3_scale(&t1, &self->dir, koopaBallPushDistance);
    Vec3_add(&t2, &self->pos, &t1);
    s32 i8 = (s32)koopaBallPushC;
    s32 i7 = (s32)koopaBallPushB;
    s32 i6 = (s32)koopaBallPushA;
    f32 pitch = koopaBallPushRadius;
    fn_1_27D8B8(spInstance__13DriverManager, &self->pos, (const Vec3f*)&t2, i6, i7, i8, 0xc, pitch);
}

void fn_1_26151C(KoopaBall* self) {
    self->state = 0;
    self->route->setSpeed(koopaBallRouteSpeed);
    f32 h = koopaBallRollSpeed;
    self->rollSpeed = h;
    self->velocity.y = koopaBallStartVelocityY;
    if (((u8*)spInstance__13MapObjManager)[0x55]) {
        self->waitTime = koopaBallWaitTimeTimeTrial;
    } else {
        self->waitTime = koopaBallWaitTime;
    }
    self->vf68(1);
    self->modelB0->setVisible(1);
    self->canHitKarts = 1;
    self->wasHit = 0;
}

void fn_1_2615EC(KoopaBall* self) {
    self->velocity.y = koopaBallBounceVelocityY;
    self->route->setSpeed(koopaBallRouteSpeed / koopaBallSlowDown);
}

void fn_1_26161C(KoopaBall* self) {
    self->velocity.y = koopaBallHitVelocityY;
    self->wasHit = 1;
}

void fn_1_261634(KoopaBall* self) {
    s32 ok = 0;
    ClipInfo* c = self->getClipInfo();
    if (!(0x01010101 & ~c->flags)) {
        if (EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) {
            ok = 1;
        }
    }
    if (!ok) {
        EGG::Effect fx("rk_bombHei", 0);
        fx.create();
        updateMatrix__6ObjectFv(self);
        setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&fx, &self->matrix);
        setScale__Q23EGG6EffectFf(&fx, koopaBallExplosionScale);
        fx.calc();
        Mtx mtx;
        makeIdentity__Q23EGG9Matrix34fFv(&mtx);
        mtx.m[0][3] = self->pos.x;
        mtx.m[1][3] = self->pos.y;
        mtx.m[2][3] = self->pos.z;
        self->modelE4->setVisible(1);
        s32 i;
        ModelDirector* m = self->modelE4;
        for (i = 0; i < 2; i++) {
            void* obj = *(void**)m->scn[0];
            if (obj) {
                SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj, 0, &mtx);
            }
            m = (ModelDirector*)((u8*)m + sizeof(void*));
        }
        self->modelE4->setScale(koopaBallExplosionScale);
        prepareAllAnimations__13ModelDirectorFv(self->modelE4);
    }
}

void fn_1_26179C(KoopaBall* self) {
    self->modelE4->setVisible(0);
}

void fn_1_2617B4(KoopaBall* self) {
    f32 f2 = 0.5f;
    f32 f3 = 940.0f;
    f32 f4 = 870.0f;
    f32 f1 = f4 * koopaBallExplosionScale;
    u16 fl = self->flags | 8;
    f1 = f1 / f3;
    f1 = f1 * f2;
    self->sizeStep = f1 / 25.0f;
    f32 s = f4 * koopaBallExplosionScale;
    self->flags = fl;
    s = s / f3;
    s = s * f2;
    self->size = s;
    self->scale.x = s;
    self->scale.y = s;
    self->scale.z = s;
}

void fn_1_261818(KoopaBall* self) {
    u16 f = self->flags | 8;
    f32 s = 1.01f;
    self->size = s;
    self->flags = f;
    self->scale.x = s;
    self->scale.y = s;
    self->scale.z = s;
}

s32 ObjKoopaBall_onCollision(KoopaBall* self, void* col, s32 result, s32 type) {
    switch (type) {
    case 3:
    case 5:
        if (!self->wasHit) {
            self->velocity.y = koopaBallHitVelocityY;
            self->wasHit = 1;
        }
        if (self->canHitKarts) {
            fn_1_800C4(col, 0);
            self->canHitKarts = 0;
        }
        break;
    case 4:
    case 6:
        if (self->state == 0) {
            self->state = 2;
            self->vf68(0);
            self->modelB0->setVisible(0);
            f32 f2 = 0.5f;
            f32 f3 = 940.0f;
            f32 f4 = 870.0f;
            f32 f1 = f4 * koopaBallExplosionScale;
            f1 = f1 / f3;
            f1 = f1 * f2;
            self->sizeStep = f1 / 25.0f;
            f32 s = f4 * koopaBallExplosionScale;
            self->flags |= 8;
            s = s / f3;
            s = s * f2;
            self->size = s;
            self->scale.x = s;
            self->scale.y = s;
            self->scale.z = s;
            fn_1_261634(self);
            self->timer = self->duration;
            startSoundLimited__6ObjectFUlf(self, 0x2ee, 0.0f);
            Vec3 t2;
            Vec3 t1;
            Vec3_scale(&t1, &self->dir, koopaBallPushDistance);
            Vec3_add(&t2, &self->pos, &t1);
            s32 i8 = (s32)koopaBallPushC;
            s32 i7 = (s32)koopaBallPushB;
            s32 i6 = (s32)koopaBallPushA;
            f32 pitch = koopaBallPushRadius;
            fn_1_27D8B8(spInstance__13DriverManager, &self->pos, (const Vec3f*)&t2, i6, i7, i8, 0xc, pitch);
        }
        if (self->canHitKarts) {
            fn_1_800C4(col, 0);
            self->canHitKarts = 0;
        }
        break;
    }
    void* a = *(void**)col;
    void* b = *(void**)((u8*)a + 4);
    u32 bits1 = *(u32*)((u8*)b + 0xc);
    u32 bits0;
    if (bits1 & 0x08000000) goto keep;
    bits0 = *(u32*)((u8*)b + 8);
    if (bits0 & 0x80000000) goto keep;
    if (bits1 & 0x8000) goto keep;
    if (self->timer <= 0) goto keep;
    return 0x20;
keep:
    return result;
}

void ObjKoopaBall_updateShadow(KoopaBall* self) {
    s32 i;
    ShadowModel* sh = self->shadow;
    if (sh != 0) {
        Vec3Words p;
        p.y = *(u32*)&self->pos.y;
        void* obj = *(void**)sh->mdl;
        p.x = *(u32*)&self->pos.x;
        p.z = *(u32*)&self->pos.z;
        *(f32*)&p.y = self->shadowY;
        Mtx mtx;
        if (obj != 0) {
            PSMTXCopy((u8*)obj + 0xc, &mtx);
        } else {
            PSMTXIdentity(&mtx);
        }
        mtx.m[0][3] = *(f32*)&p.x;
        mtx.m[1][3] = *(f32*)&p.y;
        mtx.m[2][3] = *(f32*)&p.z;
        i = 0;
        do {
            void* scn = *(void**)sh->scn[0];
            if (scn != 0) {
                SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(scn, 0, &mtx);
            }
            i++;
            sh = (ShadowModel*)((u8*)sh + sizeof(void*));
        } while (i < 2);
        f32 dc;
        f32 one;
        f32 c4;
        f32 k;
        f32 kt;
        f32 zero;
        f32 posY;
        f32 num;
        f32 t;
        f32 den;
        f32 s;
        c4 = self->baseY;
        dc = self->shadowY;
        den = c4 - dc;
        zero = 0.0f;
        if (zero != den) {
            posY = self->pos.y;
            num = posY - dc;
            t = num / den;
            ShadowModel* s2 = self->shadow;
            Vec3 sc;
            k = 0.3f;
            one = 1.0f;
            sc.y = one;
            kt = k * t;
            s = one - kt;
            sc.x = s;
            sc.z = s;
            s2->setScale(&sc);
        }
    }
}

Vec3* ObjKoopaBall_getCollisionTranslation(KoopaBall* self) {
    return &self->velocity;
}

int ObjKoopaBall_getPropertiesBitfield() { return 1; }

void* ObjKoopaBall_destroy(void* self, int release) {
    4503601774854144.0; // Guess: an integer conversion that the compiler removed. Only its constant is left.
    if (self && release > 0) ::operator delete(self);
    return self;
}
}

extern "C" {
void drawDebug__6ObjectFv();
void vf18__6ObjectFv();
void updateModel__6ObjectFv();
void init__16ObjectCollidableFv();
void getId__6ObjectCFv();
void getName__6ObjectCFv();
void getClipInfo__6ObjectCFv();
void getBrresName__6ObjectCFv();
void getSubFileName__6ObjectCFv();
void getLowModelName__6ObjectCFv();
void getShadowModelName__6ObjectCFv();
void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light();
void loadGraphics__6ObjectFP5Light();
void loadShadow__6ObjectFv();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadAnimations__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
void getShadowListIdx__6ObjectFv();
void vf84__6ObjectFv();
void resizeEntity__6ObjectFff();
void removeEntity__6ObjectFv();
void disableCollision__6ObjectFv();
void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv();
void getPosition__6ObjectFv();
void getCollisionDiameter__16ObjectCollidableCFv();
void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv();
void usesShadowMatrix__6ObjectFv();
void getDrawPriority__16ObjectCollidableCFv();
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction();
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction();
void onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f();
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy();
void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f();
void checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f();
void isSolid__16ObjectCollidableCFv();
void registerManagedObject__16ObjectCollidableFv();
void initEntity__16ObjectCollidableFf();
void registerEntity__16ObjectCollidableFff();
void getSolidityCenter__16ObjectCollidableCFv();

void* lbl_1_data_1C840[59] = {
    0,
    0,
    (void*)ObjKoopaBall_destroy,
    (void*)ObjKoopaBall_onStart,
    (void*)drawDebug__6ObjectFv,
    (void*)ObjKoopaBall_update,
    (void*)vf18__6ObjectFv,
    (void*)updateModel__6ObjectFv,
    (void*)init__16ObjectCollidableFv,
    (void*)getId__6ObjectCFv,
    (void*)getName__6ObjectCFv,
    (void*)ObjKoopaBall_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv,
    (void*)getBrresName__6ObjectCFv,
    (void*)getSubFileName__6ObjectCFv,
    (void*)getLowModelName__6ObjectCFv,
    (void*)getShadowModelName__6ObjectCFv,
    (void*)loadModels__6ObjectFv,
    (void*)loadModels__6ObjectFP5Light,
    (void*)loadGraphics__6ObjectFP5Light,
    (void*)loadShadow__6ObjectFv,
    (void*)loadSound__6ObjectFv,
    (void*)loadClipInfo__6ObjectFv,
    (void*)loadAnimations__6ObjectFv,
    (void*)loadCollision__16ObjectCollidableFv,
    (void*)loadRoute__6ObjectFv,
    (void*)setVisible__6ObjectFb,
    (void*)updateModelMatrix__6ObjectFv,
    (void*)ObjKoopaBall_updateShadow,
    (void*)updateCollision__16ObjectCollidableFv,
    (void*)updateModelScale__6ObjectFv,
    (void*)updateShadowScale__6ObjectFv,
    (void*)getShadowListIdx__6ObjectFv,
    (void*)vf84__6ObjectFv,
    (void*)resizeEntity__6ObjectFff,
    (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv,
    (void*)enableCollision__6ObjectFv,
    (void*)getEntity__6ObjectCFv,
    (void*)getPosition__6ObjectFv,
    (void*)getCollisionDiameter__16ObjectCollidableCFv,
    (void*)hasRandomAnimations__6ObjectFv,
    (void*)isMat1Shp1__6ObjectFv,
    (void*)usesShadowMatrix__6ObjectFv,
    (void*)getDrawPriority__16ObjectCollidableCFv,
    (void*)getCollision__16ObjectCollidableCFv,
    (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction,
    (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)ObjKoopaBall_onCollision,
    (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f,
    (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy,
    (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f,
    (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f,
    (void*)ObjKoopaBall_getCollisionTranslation,
    (void*)isSolid__16ObjectCollidableCFv,
    (void*)registerManagedObject__16ObjectCollidableFv,
    (void*)initEntity__16ObjectCollidableFf,
    (void*)registerEntity__16ObjectCollidableFff,
    (void*)getSolidityCenter__16ObjectCollidableCFv,
};
}

// Left behind by the resource file header
char lbl_1_data_1C92C[0x28] = "NW4R:Failed assertion !((u32)p & 0x1f)";
char lbl_1_data_1C954[0x14] = "g3d_resfile_ac.h";
