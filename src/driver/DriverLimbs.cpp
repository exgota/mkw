// DriverLimbs TU (0x807D42E8..0x807D976C, .ctors 0x8088F5BC..0x8088F5C0,
// .rodata 0x808A7400..0x808A7598, .data 0x808D2BB8..0x808D2CF8, .bss 0x809C3E48..0x809C3E50).
// MWCC emits strings from inline functions in reverse definition order.
// The checks use shared strings, but this unit retains its own diagnostics.
inline void retainResourceDiagnostics() {
    const char* const arithmeticFile = "arithmetic.h";
    const char* const domainError = "FSqrt: Input is out of the domain.";
}

#include <nw4r/g3d/g3d_calcworld.hpp>
#include <nw4r/math/mathCast.hpp>
#include <nw4r/math/mathTypes.hpp>

namespace nw4r {
namespace g3d {
class FuncObjCalcWorld {
public:
    u8 pad[6];
    u16 id;
};
} // namespace g3d
} // namespace nw4r

namespace EGG {
struct Vector3f : public nw4r::math::VEC3 {
    Vector3f();
    ~Vector3f();
};
} // namespace EGG

using nw4r::math::VEC3;

struct Vec3Words {
    u32 w[3];
};

struct BoneInfo {
    u8 pad00[0x18];
    nw4r::g3d::ResNode node;
    u8 pad1C[0x8];
    Mtx mtx;
    u8 pad54[0xc];
}; // 0x60

struct DriverParam {
    f32 f[45];
};

enum CharacterId {
    CHAR_PEACH = 0x10,
    CHAR_DAISY = 0x0f,
    CHAR_ROSALINA = 0x17
};

enum DriverAnimId {
    ANIM_DRIVE = 0,
    ANIM_WAIT = 7,
    ANIM_TRICK = 0x1d
};

struct ModelParamInner {
    u8 pad00[8];
    CharacterId charId; // 0x08
};

struct ModelParamWrap {
    ModelParamInner* inner;
};

struct AnmActive {
    virtual f32 v08();
    virtual f32 v0c();
};

struct AnmDirectorHolder {
    u8 pad00[0x28];
    void* anmDir;
};

struct Driver {
    ModelParamWrap* p00;     // 0x00
    u32* p04;                // 0x04
    u8 pad08[0x64];
    AnmDirectorHolder* p6c;  // 0x6c
    u8 pad70[0x4c];
    f32 scaleX;              // 0xbc
    f32 scaleY;              // 0xc0
    f32 scaleZ;              // 0xc4
    u8 padC8[0x32];
    u16 animation;           // 0xfa
    u8 padFC[0x8];
    BoneInfo* bones;         // 0x104
    u8 pad108[0xc];
    Mtx pose;                // 0x114
    u8 b144;                 // 0x144
    u8 b145;                 // 0x145
    bool enabled;            // 0x146
    u8 b147;                 // 0x147
    u8 pad148[2];
    u8 b14a;                 // 0x14a
    u8 b14b;                 // 0x14b
    u8 pad14c[0x140];
    VEC3 boundL;             // 0x28c
    VEC3 boundR;             // 0x298
    DriverParam* param;      // 0x2a4
    u8 pad2a8[0x44];
    VEC3 seatOffset;         // 0x2ec
    u8 pad2f8[0x248];
    Mtx armBase[2];          // 0x540
    Mtx armAttach[2];        // 0x5a0
    Mtx legBase[2];          // 0x600
    union {
        Mtx legAttach[2];    // 0x660
        struct {
            u8 pad660[0x1c];
            f32 f67c;        // 0x67c
            u8 pad680[0x5c];
            int itemCount;   // 0x6dc
            void* itemObj;   // 0x6e0
        };
    };

    s32 getCharId() const { return p00->inner->charId; }
    u32 boneId(int i) { return bones[i].node.GetID(); }
    f32& fAt(int off) { return *(f32*)((u8*)this + off); }
};

struct Transform {
    Quaternion rotation;
    VEC3 translation;
};

struct SceneModel {
    u8 pad[0x11c];
    void* callback;
    u16 unk120;
    u16 node;
};

struct Holder {
    SceneModel* model;
    int type;
    bool valid() { return type == 0 || type == 1; }
    SceneModel* get() { return valid() ? model : 0; }
};

struct Director {
    u8 pad[0x14];
    Holder* holders[2];
};

struct RKSystem {
    u8 pad00[0x69];
    u8 b69;
};

struct LimbEntry {
    s32 charId;
    s32 boneA;
    s32 boneB;
    const char* driveName;
    const char* waitName;
    u8 b14;
    u8 b15;
    u8 pad16[2];
};

struct Base {
    Director* director;
    u32 unk4;
};

struct Collision {
    VEC3 minimum, maximum, offset, normal;
    u8 pad[0x28];
    u32 flags;
};

struct Race {
    u8 pad[8];
    void* random;
};

class DriverCalcWorldCB : public Base, public nw4r::g3d::ICalcWorldCallback {
public:
    DriverCalcWorldCB(void* model, void* driver);
    virtual ~DriverCalcWorldCB() {}
    virtual void ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function);
    virtual void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function);
    virtual void vf2c();
    virtual void vf30();
    virtual s32 vf34() { return 0; }
    virtual u32 vf38();
    virtual void vf3c();

    // 0x10
    Driver* driver;
    DriverParam* params;
    Mtx headMtx;             // 0x18
    Mtx bodyMtx;             // 0x48
    bool headUpdated;        // 0x78
    bool bodyUpdated;        // 0x79
    u8 pad7a[0xa];
};

class DriverLimbs : public DriverCalcWorldCB {
public:
    DriverLimbs(void* model, void* driver);
    virtual ~DriverLimbs();
    virtual void ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function);
    virtual void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function);
    virtual void vf2c();
    virtual void vf30();
    virtual u32 vf38();
    virtual void vf3c();
    virtual void ExecCallbackA(nw4r::g3d::ChrAnmResult* result, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function);

    typedef void (DriverLimbs::*MethodA)(nw4r::g3d::ChrAnmResult*, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*);
    typedef void (DriverLimbs::*MethodB)(nw4r::g3d::WorldMtxManip*, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*);

    u32* nodes;              // 0x84
    u32* phases;             // 0x88
    int count;               // 0x8c
    int index;               // 0x90
    s32 boneMatIds[8];       // 0x94..0xb3
    union {
        Mtx sources[4];          // 0xb4..0x173
        struct {
            Mtx armSources[2];   // 0xb4..0x113
            Mtx legSources[2];   // 0x114..0x173
        };
    };
    union {
        Mtx targets[4];          // 0x174..0x233
        struct {
            Mtx armTargets[2];   // 0x174..0x1d3
            Mtx legTargets[2];   // 0x1d4..0x233
        };
    };
    MethodA* phaseA;         // 0x234
    MethodB* phaseB;         // 0x238
    u8 unk23C;               // 0x23c
    bool playing;            // 0x23d
    bool active;             // 0x23e
    u8 fast;                 // 0x23f
    f32 weights[4];          // 0x240..0x24f
    f32 bends[4];            // 0x250..0x25f
    bool hasAnim;            // 0x260
    u8 pad261[3];
    int length;              // 0x264
    int frameA;              // 0x268
    int frameB;              // 0x26c
    Transform* normal[3];    // 0x270
    Transform* alternate[3]; // 0x27c
    Transform** current;     // 0x288
    bool hasExtra;           // 0x28c
    u8 pad28d[3];
    int lengthB;             // 0x290
    int frameExtra;          // 0x294
    Transform* extra[3];     // 0x298
    Transform** currentB;    // 0x2a4
    Transform* drive[2];     // 0x2a8
    Transform* wait[2];      // 0x2b0
    int hairCount;           // 0x2b8
    f32 hairTime;            // 0x2bc
    int hairFirst;           // 0x2c0
    int hairSecond;          // 0x2c4
    f32 hairFraction;        // 0x2c8
    int hairPeriod;          // 0x2cc
    int hairStep;            // 0x2d0
    s32 hairBoneA;           // 0x2d4
    s32 hairBoneB;           // 0x2d8
    f32 hairSpeed;           // 0x2dc
    f32 hairAmount;          // 0x2e0
    Mtx hairBase[2];         // 0x2e4
    f32 hairBlend;           // 0x344
    f32 hairWeight;          // 0x348
    f32 hairRotation;        // 0x34c
    f32 hairPrevious;        // 0x350
    f32 hairVelocity;        // 0x354
    f32 hairCorrection;      // 0x358
    Mtx hairRest[2];         // 0x35c
    f32 hairTwist;           // 0x3bc
    u8 hairRotate;           // 0x3c0
    u8 hairDynamic;          // 0x3c1
    u8 pad3c2[2];
    VEC3 axes[3];            // 0x3c4..0x3e7
    f32 armTwist;            // 0x3e8
    f32 footRadius;          // 0x3ec
    bool left;               // 0x3f0
    bool right;              // 0x3f1
    u8 pad3f2[2];
    EGG::Vector3f prevPos[2];      // 0x3f4
    EGG::Vector3f impulse[2];      // 0x40c
    EGG::Vector3f displacement[2]; // 0x424
    EGG::Vector3f drift[2];        // 0x43c
    f32 angles[2];           // 0x454
    f32 angleScale[2];       // 0x45c
    int cooldown[2];         // 0x464

    void next(nw4r::g3d::FuncObjCalcWorld* n) {
        if (++index >= count) index = 0;
        n->id = nodes[index];
    }

    // Member callbacks referenced by PMF table in fn_1_2C4954
    void calcLeftArm(MtxPtr* src);
    void calcRightArm(MtxPtr* src);
    void calcLeftLeg(MtxPtr* src);
    void calcRightLeg(MtxPtr* src);
    void fn_1_2C75D8(MtxPtr* input);
    void fn_1_2C8250(MtxPtr* input);
    void fn_1_2C82D4(MtxPtr* input);
    void fn_1_2C8358(MtxPtr* input);
    void fn_1_2C8640(u32 result);
    void fn_1_2C8A7C(u32 result);
    void fn_1_2C7C50(MtxPtr* input);
    void fn_1_2C7F30(MtxPtr* input);
};

typedef void (DriverLimbs::*PhaseAPMF)(u32);
typedef void (DriverLimbs::*PhaseBPMF)(MtxPtr*);

struct OpBuilder {
    u32 boneIdx[36];
    u32 opType[36];
    u32 count;
    Vec3Words vecA[36];
    Vec3Words vecB[36];
};

struct OpBuilderPMF {
    u32 node[36];
    u32 kind[36];
    int count;
    PhaseAPMF p1[36];
    PhaseBPMF p2[36];
    OpBuilderPMF() : count(0) {}
    void add2(PhaseBPMF f, u32 id) { p2[count] = f; node[count] = id; kind[count] = 2; count++; }
    void add1(PhaseAPMF f, u32 id) { p1[count] = f; node[count] = id; kind[count] = 1; count++; }
};

extern "C" {
extern EGG::Vector3f lbl_802A4100;
extern Vec3Words __ptmf_null;
extern Race* spInstance__Q26System11RaceManager;
extern u32* lbl_1_rodata_16FAC;
extern void* spInstance__Q25Field11CourseModel;
extern const char lbl_1_data_2B24[], lbl_1_data_2B00[];

s32 fn_1_2B9CB4(Driver*, void*, f32, f32);
s32 fn_1_2B9C70(Driver*, void*, f32, f32);
void EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(SceneModel*, s32);
RKSystem* getStaticInstance__Q26System8RKSystemFv();
s32 DriverController_getBoneMatId(DriverLimbs*, s32);
s32 fn_1_2C30A4(Driver*, void*, const char*, s32, s32, s32);
void fn_1_2BA9B4(Driver*, s32, f32, s32, s32);
const EGG::Vector3f* getPos__Q24Kart15KartObjectProxyCFv(Driver*);
void* __nwa__FUl(u32);
bool fn_1_2C1844(Driver*, u32);
bool fn_1_2C18C4(Driver*, u32);
bool fn_1_2C18FC(Driver*, u32);
bool fn_1_27DA00();
bool fn_1_2B6658(Driver*);
bool fn_1_2B6B58(Driver*);
bool fn_1_2B6FA4(Driver*);
bool fn_1_2C2A38(Driver*);
bool fn_1_2C2AC4(Driver*);
bool fn_1_2C2B50(Driver*);
bool fn_1_2C2BF8(Driver*);
bool fn_1_2C2CA0(Driver*);
bool fn_1_2C2CF0(Driver*);
bool fn_1_2C2D4C(Driver*);
int PlayerPointers_isBike(Driver*);
void VWarning(const char*, int, const char*, ...);
f32 FrSqrt(f32);
void fn_1_2CE818(const VEC3*, const VEC3*, const VEC3*, VEC3*);
void fn_1_2CE4A4(const VEC3*, const VEC3*, VEC3*);
void fn_1_2CDE24(Mtx, VEC3*);
void fn_1_2CD204(Mtx, const VEC3*);
void fn_1_2CD50C(Mtx, const VEC3*);
void fn_1_2CEAD8(Mtx, f32);
void fn_1_2CC9EC(Mtx);
void fn_1_2CF010(Quaternion*, Quaternion*, f32);
void PSMTXRotRad_807DED14(Mtx, f32);
void rotateMtxZ__FRQ23EGG9Matrix34ff(Mtx, f32);
void ClipInfoMgr_normalizeVector(VEC3*, VEC3);
void calcHandPos__Q24Item7ItemObjFRCQ23EGG9Matrix34f(void*, Mtx);
void MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(Mtx, Mtx, f32);
void MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(Mtx, f32, Mtx, Mtx);
void MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(Mtx, VEC3*, f32);
void VEC3TransformNormal__Q24nw4r4mathFPQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3(VEC3*, Mtx, VEC3*);
bool checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(void*, VEC3*, VEC3*, u32, Collision*, u32*, f32, u32);
f32 nextF32__Q24Util6RandomFf(void*, f32);
u32 nextU32__Q24Util6RandomFUl(void*, u32);
f32 getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(Driver*);
f32 getSpeedRatio__Q24Kart15KartObjectProxyFv(Driver*);
f32 getVehicleSpeed__Q24Kart15KartObjectProxyFv(Driver*);
VEC3* playerPointers_getSpeed(Driver*);
void GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(u32, Mtx);
void SetRotTrans__Q34nw4r3g3d12ChrAnmResultFPCQ34nw4r4math5MTX34(u32, Mtx);
AnmActive* getActive__11AnmDirectorCF7AnmType(void*, int);

// Forward decls for intra-TU calls (preserve exact original function order)
void fn_1_2C434C(DriverLimbs*);
void fn_1_2C476C(OpBuilder*, u32**, u32**, u32*, Vec3Words**, Vec3Words**);
void fn_1_2C4954(DriverLimbs*);
void fn_1_2C5784(DriverLimbs*, const VEC3*, const VEC3*, const VEC3*, const VEC3*, const f32*, VEC3*, f32, f32, f32, f32, f32, f32, f32);
f32 fn_1_2C5ADC(DriverLimbs*, const Mtx, const Mtx, Mtx, Mtx, VEC3*);
void fn_1_2C6208(DriverLimbs*, const Mtx, Mtx, Mtx, int, f32);
void fn_1_2C6490(DriverLimbs*, const Mtx, Mtx, Mtx, f32);
void fn_1_2C6D58(DriverLimbs*, MtxPtr*, int);
void fn_1_2C70A4(DriverLimbs*, Mtx, int, int*, bool);
void fn_1_2C71D4(DriverLimbs*, Mtx, int, int*, bool);
f32 fn_1_2C7334(DriverLimbs*, Mtx);
f32 fn_1_2C7420(DriverLimbs*, Mtx, VEC3*, int);
void fn_1_2C83DC(DriverLimbs*, Transform*, Transform*, Mtx, Mtx);
}

static inline f32 element(const Mtx m, int row, int column) { return m[row][column]; }
static inline void getColumn(VEC3& v, const Mtx m, int i) {
    v.x = element(m, 0, i); v.y = element(m, 1, i); v.z = element(m, 2, i);
}
static inline void setColumn(Mtx m, int i, const VEC3& v) {
    m[0][i] = v.x; m[1][i] = v.y; m[2][i] = v.z;
}
static inline void copyMtx(MtxPtr* input, MtxPtr out) {
    if (out != 0) PSMTXCopy(*input, out);
}
static inline f32 lengthFromSquare(f32 x) {
    retainResourceDiagnostics();
    if (!(x >= 0.0f)) VWarning(lbl_1_data_2B24, 627, lbl_1_data_2B00);
    return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}
static inline f32 clampF(f32 x, f32 a, f32 b) {
    return x < a ? a : x > b ? b : x;
}
static inline f32 remapClamped(f32 x, f32 a, f32 b, f32 from, f32 to) {
    f32 range = b;
    range -= a;
    f32 value = 0.0f == range ? from : from + (to - from) * (x - a) / range;
    return value < from ? from : value > to ? to : value;
}

static inline void initCallbacks(DriverLimbs* self) {
    for (s32 i = 0; i < 2; i++) {
        SceneModel* scn = self->director->holders[i]->get();
        scn->node = (u16)self->nodes[self->index];
        scn->callback = static_cast<nw4r::g3d::ICalcWorldCallback*>(self);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(scn, 1);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(scn, 2);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(scn, 4);
    }
}

template <typename T, s32 N>
inline s32 arrayCount(const T (&)[N]) {
    return N;
}

// ===== Part 1: 0x807D42E8..0x807D4D08 =====

DriverLimbs::DriverLimbs(void* model, void* driver) : DriverCalcWorldCB(model, driver) {
    DriverParam* param = this->driver->param;
    this->params = param;
    this->normal[2] = 0;
    this->normal[1] = 0;
    this->normal[0] = 0;
    this->alternate[2] = 0;
    this->alternate[1] = 0;
    this->alternate[0] = 0;
    this->current = 0;
    this->length = fn_1_2B9CB4(this->driver, this->normal, param->f[32], param->f[33]);
    s32 r = fn_1_2B9CB4(this->driver, this->alternate, this->params->f[34], this->params->f[35]);
    this->length = r;
    this->frameB = 0;
    this->frameA = 0;
    this->hasAnim = (r > 0);

    this->extra[2] = 0;
    this->extra[1] = 0;
    this->extra[0] = 0;
    this->currentB = 0;
    s32 r2 = fn_1_2B9C70(this->driver, this->extra, this->params->f[32], this->params->f[33]);
    this->lengthB = r2;
    this->frameExtra = 0;
    this->hasExtra = (r2 > 0);

    fn_1_2C434C(this);
    fn_1_2C4954(this);

    initCallbacks(this);

    this->unk23C = 1;
    this->playing = true;
    this->active = false;
    this->fast = getStaticInstance__Q26System8RKSystemFv()->b69;
    f32 z = 0.0f;
    this->left = false;
    this->right = false;
    ((f32*)this->axes)[0] = z;
    ((f32*)this->axes)[1] = z;
    ((f32*)this->axes)[2] = z;
    ((f32*)this->axes)[3] = z;
    ((f32*)this->axes)[4] = z;
    ((f32*)this->axes)[5] = z;
    ((f32*)this->axes)[6] = z;
    ((f32*)this->axes)[7] = z;
    ((f32*)this->axes)[8] = z;
    this->armTwist = z;

    this->boneMatIds[0] = DriverController_getBoneMatId(this, 8);
    this->boneMatIds[2] = DriverController_getBoneMatId(this, 9);
    this->boneMatIds[1] = DriverController_getBoneMatId(this, 0xb);
    this->boneMatIds[3] = DriverController_getBoneMatId(this, 0xc);
    this->boneMatIds[4] = DriverController_getBoneMatId(this, 1);
    this->boneMatIds[6] = DriverController_getBoneMatId(this, 2);
    this->boneMatIds[5] = DriverController_getBoneMatId(this, 4);
    this->boneMatIds[7] = DriverController_getBoneMatId(this, 5);
}

extern "C" {

void fn_1_2C4274(DriverLimbs* self) {
    self->length = fn_1_2B9CB4(self->driver, self->normal, self->params->f[32], self->params->f[33]);
    s32 r = fn_1_2B9CB4(self->driver, self->alternate, self->params->f[34], self->params->f[35]);
    self->length = r;
    self->frameB = 0;
    self->frameA = 0;
    self->hasAnim = (r > 0);
}

void fn_1_2C42F0(DriverLimbs* self) {
    s32 r = fn_1_2B9C70(self->driver, self->extra, self->params->f[32], self->params->f[33]);
    self->lengthB = r;
    self->frameExtra = 0;
    self->hasExtra = (r > 0);
}

static inline CharacterId getDriverCharId(Driver* d) { return d->p00->inner->charId; }

static const LimbEntry sHairTable[] = {
    { 0x10, 0x1f, 0x20, "pc_hair_drive", "pc_hair_wait", 1, 1, {0, 0} },
    { 0x0f, 0x1d, 0x1e, "ds_hair_drive", "ds_hair_wait", 0, 0, {0, 0} },
    { 0x17, 0x1d, 0x1e, "rs_hair_drive", "rs_hair_wait", 1, 0, {0, 0} },
};
static const s32 sHairCount = arrayCount(sHairTable);

void fn_1_2C434C(DriverLimbs* self) {
    self->drive[1] = 0;
    self->drive[0] = 0;
    self->wait[1] = 0;
    self->wait[0] = 0;
    self->hairPeriod = 0;
    self->hairCount = 0;
    self->hairCorrection = 0.0f;
    self->hairVelocity = 0.0f;
    self->hairPrevious = 0.0f;
    self->hairRotation = 0.0f;
    self->hairDynamic = false;
    self->hairRotate = false;

    for (s32 i = 0; i < sHairCount; i++) {
        const LimbEntry& ep = sHairTable[i];
        if (ep.charId == (s32)getDriverCharId(self->driver)) {
            self->hairCount = fn_1_2C30A4(self->driver, self->drive, ep.driveName, 0, ep.boneA, ep.boneB);
            self->hairPeriod = fn_1_2C30A4(self->driver, self->wait, ep.waitName, 7, ep.boneA, ep.boneB);
            s32 zero = 0;
            self->hairStep = zero;
            self->hairTime = (f32)zero;
            self->hairBoneA = ep.boneA;
            self->hairBoneB = ep.boneB;
            if (self->vf38() != 0) {
                fn_1_2BA9B4(self->driver, 7, 0.0f, 1, 1);
                PSMTXInverse(self->driver->bones[0xe].mtx, self->hairRest[0]);
                PSMTXConcat(self->hairRest[0], self->driver->bones[ep.boneA].mtx, self->hairRest[0]);
                PSMTXInverse(self->driver->bones[ep.boneA].mtx, self->hairRest[1]);
                PSMTXConcat(self->hairRest[1], self->driver->bones[ep.boneB].mtx, self->hairRest[1]);
            }
            self->hairRotate = ep.b14;
            self->hairDynamic = ep.b15;
        }
    }
    self->hairTwist = 0.0f;
    self->hairBlend = 1.0f;
    self->hairWeight = 1.0f;
}

} // extern "C"

u32 DriverLimbs::vf38() {
    u32 ret = 0;
    if (this->hairCount != 0 && this->hairPeriod != 0) {
        ret = 1;
    }
    return ret;
}

void DriverLimbs::vf2c() {
    f32 v;
    if (this->driver->b145 != 0) {
        v = nw4r::math::FAbs(this->driver->f67c);
    } else {
        v = 10.0f;
    }
    this->footRadius = v;
    const EGG::Vector3f* pos = getPos__Q24Kart15KartObjectProxyCFv(this->driver);
    this->prevPos[0] = this->prevPos[1] = *pos;
    this->impulse[0] = this->impulse[1] = lbl_802A4100;
    this->displacement[0] = this->displacement[1] = lbl_802A4100;
    this->drift[0] = this->drift[1] = lbl_802A4100;
    this->angles[0] = this->angles[1] = 0.0f;
    this->angleScale[0] = this->angleScale[1] = 0.0f;
    this->cooldown[1] = 0;
    this->cooldown[0] = 0;
}

extern "C" {

void fn_1_2C468C(OpBuilder* self) {
    self->count = 0;
}

void fn_1_2C4698(OpBuilder* self, u32 bone, const Vec3Words* v) {
    self->vecA[self->count] = *v;
    self->boneIdx[self->count] = bone;
    self->opType[self->count] = 1;
    self->count++;
}

void fn_1_2C46EC(OpBuilder* self, u32 bone, const Vec3Words* v) {
    self->vecB[self->count] = *v;
    self->boneIdx[self->count] = bone;
    self->opType[self->count] = 2;
    self->count++;
}

void fn_1_2C4740(OpBuilder* self, u32 op, u32 bone) {
    self->boneIdx[self->count] = bone;
    self->opType[self->count] = op;
    self->count++;
}

void fn_1_2C476C(OpBuilder* self, u32** outBones, u32** outOps, u32* outCount, Vec3Words** outVecA, Vec3Words** outVecB) {
    *outBones = (u32*)__nwa__FUl(self->count * 4);
    *outOps = (u32*)__nwa__FUl(self->count * 4);
    *outVecA = (Vec3Words*)__nwa__FUl(self->count * 0xc);
    *outVecB = (Vec3Words*)__nwa__FUl(self->count * 0xc);

    s32 off4;
    s32 off12;
    s32 i = 0;
    off4 = 0;
    off12 = 0;
    for (; i < (s32)self->count; i++, off4 += 4, off12 += 0xc) {
        u32 bestBone = 0x24;
        u32 bestOp = 2;
        s32 bestIdx = 0x24;
        for (u32 j = 0; j < self->count; j++) {
            u32 b = self->boneIdx[j];
            u32 o = self->opType[j];
            if (b < bestBone || (b == bestBone && o < bestOp)) {
                bestBone = b;
                bestOp = o;
                bestIdx = j;
            }
        }
        *(u32*)((u8*)(*outBones) + off4) = bestBone;
        *(u32*)((u8*)(*outOps) + off4) = bestOp;
        Vec3Words tmpA;
        if (bestOp == 1) {
            tmpA = self->vecA[bestIdx];
        } else {
            tmpA = __ptmf_null;
        }
        *(Vec3Words*)((u8*)(*outVecA) + off12) = tmpA;
        Vec3Words tmpB;
        if (bestOp == 2) {
            tmpB = self->vecB[bestIdx];
        } else {
            tmpB = __ptmf_null;
        }
        *(Vec3Words*)((u8*)(*outVecB) + off12) = tmpB;
        self->boneIdx[bestIdx] = 0x24;
    }
    *outCount = self->count;
}

// ===== Part 2: 0x807D4D08..0x807D5E90 =====

void fn_1_2C4954(DriverLimbs* self) {
    OpBuilderPMF l;
    { PhaseBPMF f = &DriverLimbs::calcLeftArm; l.add2(f, self->driver->boneId(10)); }
    { PhaseBPMF f = &DriverLimbs::calcRightArm; l.add2(f, self->driver->boneId(13)); }
    if (self->driver->b14b) {
        { PhaseBPMF f = &DriverLimbs::calcLeftLeg; l.add2(f, self->driver->boneId(3)); }
        { PhaseBPMF f = &DriverLimbs::calcRightLeg; l.add2(f, self->driver->boneId(6)); }
    }
    { PhaseBPMF f = &DriverLimbs::fn_1_2C75D8; l.add2(f, self->driver->boneId(0)); }
    if (self->hasExtra) {
        { PhaseBPMF f = &DriverLimbs::fn_1_2C8250; l.add2(f, self->driver->boneId(25)); }
        { PhaseBPMF f = &DriverLimbs::fn_1_2C82D4; l.add2(f, self->driver->boneId(26)); }
        { PhaseBPMF f = &DriverLimbs::fn_1_2C8358; l.add2(f, self->driver->boneId(27)); }
    }
    if (self->vf38()) {
        { PhaseAPMF f = &DriverLimbs::fn_1_2C8640; l.add1(f, self->driver->boneId(self->hairBoneA)); }
        { PhaseAPMF f = &DriverLimbs::fn_1_2C8A7C; l.add1(f, self->driver->boneId(self->hairBoneB)); }
    }
    { PhaseBPMF f = &DriverLimbs::fn_1_2C7C50; l.add2(f, self->driver->boneId(7)); }
    if (self->driver->b147) { PhaseBPMF f = &DriverLimbs::fn_1_2C7F30; l.add2(f, self->driver->boneId(14)); }
    fn_1_2C476C((OpBuilder*)&l, &self->nodes, &self->phases, (u32*)&self->count, (Vec3Words**)&self->phaseA, (Vec3Words**)&self->phaseB);
    self->index = 0;
}

void fn_1_2C52CC(DriverLimbs* self) {
    for (int i = 0; i < 2; ++i) {
        SceneModel* model = self->director->holders[i]->get();
        model->node = self->nodes[self->index];
        model->callback = static_cast<nw4r::g3d::ICalcWorldCallback*>(self);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(model, 1);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(model, 2);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(model, 4);
    }
}

static inline f32 lengthSquared(const VEC3& v) { return nw4r::math::VEC3LenSq(&v); }

static inline bool checkLeftFootActive(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CA0(self->driver)) return true;
    f32 limit = 0.1f;
    bool below = lengthSquared(self->displacement[0]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[0];
        bool still = angle * angle < 0.010000001f;
        if (still) active = false;
    }
    return active;
}

static inline bool checkRightFootActive(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CF0(self->driver)) return true;
    f32 limit = 100.0f;
    bool below = lengthSquared(self->displacement[1]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[1];
        bool still = angle * angle < 10000.0f;
        if (still) active = false;
    }
    return active;
}

static inline void updateFlagsInline(DriverLimbs* self) {
    self->playing = !fn_1_27DA00();
    self->active = fn_1_2B6658(self->driver);
    self->left = checkLeftFootActive(self);
    self->right = checkRightFootActive(self);
}

} // extern "C"

void DriverLimbs::ExecCallbackA(nw4r::g3d::ChrAnmResult* result, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function) {
    if (!this->index) updateFlagsInline(this);
    if (this->phases[this->index] == 1) {
        (this->*this->phaseA[this->index])(result, model, function);
        this->next(function);
    }
}

extern "C" {

static inline bool checkLeftFootDirect(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CA0(self->driver)) return true;
    f32 limit = 0.1f;
    bool below = lengthSquared(self->displacement[0]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[0];
        bool still = angle * angle < 0.010000001f;
        if (still) active = false;
    }
    return active;
}

static inline bool checkRightFootDirect(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CF0(self->driver)) return true;
    f32 limit = 100.0f;
    bool below = lengthSquared(self->displacement[1]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[1];
        bool still = angle * angle < 10000.0f;
        if (still) active = false;
    }
    return active;
}

void fn_1_2C5590(DriverLimbs* self) {
    self->playing = !fn_1_27DA00();
    self->active = fn_1_2B6658(self->driver);
    self->left = checkLeftFootDirect(self);
    self->right = checkRightFootDirect(self);
}

} // extern "C"

void DriverLimbs::ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model, nw4r::g3d::FuncObjCalcWorld* function) {
    if (this->phases[this->index] == 2) {
        (this->*this->phaseB[this->index])(manip, model, function);
        this->next(function);
    }
}

extern "C" {

static inline f32 sqF(f32 x) { return x * x; }
static inline void lerpVec3(VEC3& out, const VEC3& a, const VEC3& b, f32 t) { nw4r::math::VEC3Lerp(&out, &a, &b, t); }
static inline void addScaled(VEC3& dst, f32 px, f32 py, f32 pz, f32 s) {
    f32 z = dst.z + s * pz;
    f32 y = dst.y + s * py;
    f32 x = dst.x + s * px;
    dst.z = z;
    dst.x = x;
    dst.y = y;
}

void fn_1_2C5784(DriverLimbs* self, const VEC3* root, const VEC3* oldSpan, const VEC3* newSpan,
                 const VEC3* up, const f32* bound, VEC3* joint,
                 f32 upperSq, f32 lowerSq, f32 newSq, f32 oldLen, f32 newLen, f32 stretch, f32 ratio) {
    upperSq = upperSq * (stretch * stretch);
    lowerSq = lowerSq * (stretch * stretch);
    f32 t = ((upperSq - lowerSq) / newSq + 1.0f) * 0.5f;

    VEC3 mid, dirOld, dirNew, rotUp, rotCur, perp;
    nw4r::math::VEC3Scale(&mid, newSpan, t);
    nw4r::math::VEC3Add(&mid, root, &mid);
    nw4r::math::VEC3Scale(&dirOld, oldSpan, 1.0f / oldLen);
    nw4r::math::VEC3Scale(&dirNew, newSpan, 1.0f / newLen);

    fn_1_2CE818(&dirOld, &dirNew, up, &rotUp);
    nw4r::math::VEC3Sub(&rotUp, joint, root);
    fn_1_2CE818(&dirOld, &dirNew, &rotUp, &rotCur);
    ClipInfoMgr_normalizeVector(&rotCur, rotCur);
    fn_1_2CE818(&dirOld, &dirNew, up, &rotUp);

    lerpVec3(rotUp, rotCur, rotUp, ratio > 1.0f ? 1.0f : ratio);
    fn_1_2CE4A4(&rotUp, &dirNew, &perp);
    ClipInfoMgr_normalizeVector(&perp, perp);

    f32 hSq = upperSq - newSq * (t * t);
    hSq = hSq < 0.0f ? 0.0f : hSq;
    f32 h = lengthFromSquare(hSq);

    joint->x = mid.x + perp.x * h;
    joint->y = mid.y + perp.y * h;
    joint->z = mid.z + perp.z * h;

    if (bound != 0) {
        Driver* d = self->driver;
        f32 proj = (joint->z - d->pose[2][3]) * element(d->pose, 2, 0) +
                   ((joint->x - d->pose[0][3]) * element(d->pose, 0, 0) + (joint->y - d->pose[1][3]) * element(d->pose, 1, 0));
        f32 limit = (*bound) * d->scaleX;
        f32 p2 = proj * proj;
        f32 l2 = sqF(limit);
        if (p2 < l2) {
            f32 corr = 0.75f * (limit - proj);
            addScaled(*joint, element(d->pose, 0, 0), element(d->pose, 1, 0), element(d->pose, 2, 0), corr);
        }
    }
}

// ===== Part 3: 0x807D5E90..0x807D710C =====

static inline void readColumn(VEC3& v, const Mtx m, int column) {
    f32 x = element(m, 0, column);
    f32 y = element(m, 1, column);
    f32 z = element(m, 2, column);
    v.x = x; v.y = y; v.z = z;
}
static inline void copyColumn(Mtx out, const Mtx m, int column) {
    out[0][column] = element(m, 0, column);
    out[1][column] = element(m, 1, column);
    out[2][column] = element(m, 2, column);
}
// The position of v along one axis of m
static inline f32 projectOnAxis(const VEC3& v, const Mtx m, int axis) {
    return element(m, 0, axis) * (v.x - m[0][3]) + (v.y - m[1][3]) * element(m, 1, axis) + (v.z - m[2][3]) * element(m, 2, axis);
}

static inline f32 squareLength(const VEC3& v) { return nw4r::math::VEC3LenSq(&v); }
static inline f32 squareDistance(const VEC3& a, const VEC3& b) { return PSVECSquareDistance(a, b); }

f32 fn_1_2C5ADC(DriverLimbs* self, const Mtx start, const Mtx end, Mtx upper, Mtx lower, VEC3* bound) {
    VEC3 rest, target, root, joint, up, oldSpan, newSpan, axis, first;
    getColumn(rest, start, 3); getColumn(target, end, 3);
    getColumn(root, upper, 3); getColumn(joint, lower, 3);
    getColumn(up, upper, 1);
    nw4r::math::VEC3Sub(&oldSpan, &rest, &root);
    nw4r::math::VEC3Sub(&newSpan, &target, &root);
    f32 upperSq = squareDistance(root, joint);
    f32 lowerSq = squareDistance(joint, rest);
    f32 oldSq = nw4r::math::VEC3LenSq(&oldSpan);
    f32 newSq = nw4r::math::VEC3LenSq(&newSpan);
    f32 lowerLength = lengthFromSquare(lowerSq);
    f32 upperLength = lengthFromSquare(upperSq);
    f32 total = upperLength + lowerLength;
    f32 oldLength = lengthFromSquare(oldSq);
    f32 newLength = lengthFromSquare(newSq);
    f32 ratio = newLength / total;
    f32 stretch = 1.0f;
    if (newLength > oldLength) {
        f32 value = newLength > total ? newLength + 0.1f * (total - oldLength) : total + 0.1f * (newLength - oldLength);
        stretch = value / total;
    }
    fn_1_2C5784(self, &root, &oldSpan, &newSpan, &up, (f32*)bound, &joint, upperSq, lowerSq, newSq, oldLength, newLength, stretch, ratio);
    setColumn(lower, 3, joint);
    getColumn(axis, upper, 0);
    nw4r::math::VEC3Sub(&first, &joint, &root);
    f32 axisLength = nw4r::math::VEC3LenSq(&axis);
    setColumn(upper, 0, first);
    nw4r::math::_VEC3 scaleA = { 0.0f, 1.0f, 1.0f };
    scaleA.x = axisLength / upperSq;
    fn_1_2CDE24(upper, (VEC3*)&scaleA);
    VEC3 second;
    nw4r::math::VEC3Sub(&second, &target, &joint);
    readColumn(axis, lower, 0);
    setColumn(lower, 0, second);
    nw4r::math::VEC3Cross(&first, &first, &second);
    VEC3 normal;
    readColumn(normal, lower, 2);
    nw4r::math::VEC3Add(&first, &first, &normal);
    setColumn(lower, 2, first);
    nw4r::math::_VEC3 scaleB = { 0.0f, 1.0f, 0.0f };
    scaleB.x = squareLength(axis) / lowerSq;
    scaleB.z = nw4r::math::VEC3LenSq(&normal) / nw4r::math::VEC3LenSq(&first);
    fn_1_2CDE24(lower, (VEC3*)&scaleB);
    return stretch;
}

} // extern "C"

void DriverLimbs::ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*) {
    if (this->active) return;
    Mtx* matrices = (Mtx*)mtxs;
    if (this->driver->b14a) {
        if (this->weights[0] > 0.0f)
            this->bends[0] = fn_1_2C5ADC(this, this->sources[0], this->targets[0], matrices[this->boneMatIds[0]], matrices[this->boneMatIds[2]], 0);
        if (this->weights[1] > 0.0f) {
            Mtx& m = matrices[this->boneMatIds[1]];
            bool bike = PlayerPointers_isBike(this->driver) == 1;
            if (bike) PSMTXRotRad_807DED14(m, 0.5f * -this->armTwist);
            this->bends[1] = fn_1_2C5ADC(this, this->sources[1], this->targets[1], m, matrices[this->boneMatIds[3]], 0);
        }
    }
    if (this->driver->b14b) {
        if (this->weights[2] > 0.0f || this->left)
            this->bends[2] = fn_1_2C5ADC(this, this->sources[2], this->targets[2], matrices[this->boneMatIds[4]], matrices[this->boneMatIds[6]], &this->driver->boundL);
        if (this->weights[3] > 0.0f || this->right)
            this->bends[3] = fn_1_2C5ADC(this, this->sources[3], this->targets[3], matrices[this->boneMatIds[5]], matrices[this->boneMatIds[7]], &this->driver->boundR);
    }
    if (this->unk23C) this->unk23C = 0;
}

extern "C" {

void fn_1_2C6208(DriverLimbs* self, const Mtx a, Mtx b, Mtx out, int side, f32 weight) {
    Mtx original;
    if (weight < 1.0f) MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(original, out, 1.0f - weight);
    VEC3 v;
    readColumn(v, out, 3);
    f32 delta = projectOnAxis(v, a, 2) - b[2][3];
    readColumn(v, out, 1);
    copyColumn(out, a, 1);
    copyColumn(out, a, 3);
    f32 length = nw4r::math::VEC3LenSq(&v);
    nw4r::math::_VEC3 scale = { 1.0f, 0.0f, 1.0f };
    scale.y = length;
    fn_1_2CD204(out, (VEC3*)&scale);
    f32 angle = 0.0f;
    if (side) {
        if (self->playing) {
            for (int i = 0; i < (self->fast ? 2 : 1); ++i) {
                if (fn_1_2C2D4C(self->driver)) {
                    f32 target = (*(u32***)self->driver)[1][1] & 1 ? -0.25f : 0.25f;
                    self->armTwist += 0.14f * (target - self->armTwist);
                } else self->armTwist *= 0.86f;
            }
        }
        angle += self->armTwist;
    }
    f32 tilt = 0.025f * delta / self->driver->scaleY;
    angle += tilt;
    fn_1_2CEAD8(out, angle);
    PSMTXConcat(out, b, out);
    if (weight < 1.0f) MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(out, weight, out, original);
}

void fn_1_2C6490(DriverLimbs* self, const Mtx a, Mtx b, Mtx out, f32 weight) {
    Mtx original;
    if (weight < 1.0f) MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(original, out, 1.0f - weight);
    VEC3 v;
    readColumn(v, out, 3);
    f32 delta = projectOnAxis(v, a, 0) - b[0][3];
    readColumn(v, out, 2);
    copyColumn(out, a, 2);
    copyColumn(out, a, 3);
    f32 length = nw4r::math::VEC3LenSq(&v);
    nw4r::math::_VEC3 scale = { 1.0f, 1.0f, 0.0f };
    scale.z = length;
    fn_1_2CD50C(out, (VEC3*)&scale);
    rotateMtxZ__FRQ23EGG9Matrix34ff(out, 0.02f * delta / self->driver->scaleY);
    PSMTXConcat(out, b, out);
    if (weight < 1.0f) MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(out, weight, out, original);
}

static inline f32 clampMax(f32 v, f32 hi) { return v > hi ? hi : v; }
static inline f32 clampMin(f32 v, f32 lo) { return v < lo ? lo : v; }

static inline f32 clampMax2(f32 hi, f32 v) { return v > hi ? hi : v; }
static inline f32 clampMin2(f32 lo, f32 v) { return v < lo ? lo : v; }

} // extern "C"

void DriverLimbs::calcLeftArm(MtxPtr* src) {
    if (this->active) return;
    if (this->playing) {
        f32 value;
        if (fn_1_2C2A38(this->driver)) {
            f32 step = 0.1f;
            if (this->fast) step *= 2.0f;
            value = clampMax2(1.0f, this->weights[0] + step);
        } else {
            f32 step = 0.15f;
            if (this->fast) step *= 2.0f;
            value = clampMin2(0.0f, this->weights[0] - step);
        }
        this->weights[0] = value;
    }
    if (0.0f != this->weights[0]) {
        Mtx local;
        copyMtx(src, this->sources[0]);
        PSMTXCopy(this->sources[0], local);
        fn_1_2C6208(this, this->driver->armBase[0], this->driver->armAttach[0], local, 0, this->weights[0]);
        PSMTXCopy(local, *src);
        PSMTXCopy(local, this->targets[0]);
    }
}

static inline bool hasHeldItem(Driver* d) {
    bool ret = false;
    if (d->itemCount > 0) ret = true;
    return ret;
}

void DriverLimbs::calcRightArm(MtxPtr* src) {
    Mtx local;
    if (hasHeldItem(this->driver)) {
        copyMtx(src, local);
        calcHandPos__Q24Item7ItemObjFRCQ23EGG9Matrix34f(this->driver->itemObj, local);
    }
    if (this->active) return;
    if (this->playing) {
        f32 value;
        if (fn_1_2C2AC4(this->driver)) {
            f32 step = 0.1f;
            if (this->fast) step *= 2.0f;
            value = clampMax2(1.0f, this->weights[1] + step);
        } else {
            f32 step = 0.15f;
            if (this->fast) step *= 2.0f;
            value = clampMin2(0.0f, this->weights[1] - step);
        }
        this->weights[1] = value;
    }
    if (0.0f != this->weights[1]) {
        copyMtx(src, this->sources[1]);
        PSMTXCopy(this->sources[1], local);
        fn_1_2C6208(this, this->driver->armBase[1], this->driver->armAttach[1], local, 1, this->weights[1]);
        PSMTXCopy(local, *src);
        PSMTXCopy(local, this->targets[1]);
    }
}

static inline void leg(DriverLimbs* self, MtxPtr* src, int i) {
    copyMtx(src, self->sources[i]);
    PSMTXCopy(self->sources[i], self->targets[i]);
    fn_1_2C6490(self, self->driver->legBase[i - 2], self->driver->legAttach[i - 2], self->legTargets[i - 2], self->weights[i]);
    PSMTXCopy(self->targets[i], *src);
}

void DriverLimbs::calcLeftLeg(MtxPtr* src) {
    if (this->active) return;
    Mtx local;
    for (int j = 0; j < (this->fast ? 2 : 1); ++j) {
        bool enabled = fn_1_2C2B50(this->driver);
        if (this->playing) {
            f32 value;
            if (enabled) {
                f32 w = this->weights[2];
                w += 0.1f;
                value = clampMax(w, 1.0f);
            } else {
                value = clampMin(this->weights[2] - 0.15f, 0.0f);
            }
            this->weights[2] = value;
        }
        if (this->left) fn_1_2C6D58(this, src, 0);
        if (enabled || this->weights[2] > 0.0f) {
            copyMtx(src, this->sources[2]);
            PSMTXCopy(this->sources[2], this->targets[2]);
            fn_1_2C6490(this, this->driver->legBase[0], this->driver->legAttach[0], this->targets[2], this->weights[2]);
            PSMTXCopy(this->targets[2], *src);
        }
        copyMtx(src, local);
        VEC3& pos = this->prevPos[0];
        pos.x = local[0][3]; pos.y = local[1][3]; pos.z = local[2][3];
    }
}

extern "C" {
void fn_1_2C6AAC(DriverLimbs* self, MtxPtr* src) { leg(self, src, 2); }
void fn_1_2C6B28(DriverLimbs* self, MtxPtr* src) { leg(self, src, 3); }
}

void DriverLimbs::calcRightLeg(MtxPtr* src) {
    if (this->active) return;
    Mtx local;
    for (int j = 0; j < (this->fast ? 2 : 1); ++j) {
        bool enabled = fn_1_2C2BF8(this->driver);
        if (this->playing) {
            f32 value;
            if (enabled) {
                f32 w = this->weights[3];
                w += 0.1f;
                value = clampMax(w, 1.0f);
            } else {
                value = clampMin(this->weights[3] - 0.15f, 0.0f);
            }
            this->weights[3] = value;
        }
        if (this->right) fn_1_2C6D58(this, src, 1);
        if (enabled || this->weights[3] > 0.0f) {
            copyMtx(src, this->sources[3]);
            PSMTXCopy(this->sources[3], this->targets[3]);
            fn_1_2C6490(this, this->driver->legBase[1], this->driver->legAttach[1], this->targets[3], this->weights[3]);
            PSMTXCopy(this->targets[3], *src);
        }
        copyMtx(src, local);
        VEC3& pos = this->prevPos[1];
        pos.x = local[0][3]; pos.y = local[1][3]; pos.z = local[2][3];
    }
}

// ===== Part 4: 0x807D710C..0x807D82E4 =====

extern "C" {

static inline void applyRandom(DriverLimbs* self, int side, Collision& contact, f32 scale, bool reduced, VEC3& impulse, void* random) {
    f32 strength = 3.0f + nextF32__Q24Util6RandomFf(random, 5.0f);
    if (scale > 1.0f) strength *= 1.0f + 0.5f * (scale - 1.0f);
    else strength *= scale;
    if (reduced) strength *= 0.5f;
    nw4r::math::VEC3Scale(&impulse, &contact.normal, strength);
    self->angleScale[side] = nextF32__Q24Util6RandomFf(random, 0.07f);
    if (reduced) self->angleScale[side] *= 0.5f;
    self->angleScale[side] += 0.03f;
    self->cooldown[side] = nextU32__Q24Util6RandomFUl(random, 8) + 6;
}

static inline f32 easeCurve(f32 x) {
    f32 curve = 0.20000005f + 0.79999995f * x;
    return curve * x;
}

static inline void copyAndGetPos(MtxPtr source, Mtx& result, VEC3& pos) {
    PSMTXCopy(source, result);
    getColumn(pos, source, 3);
}

static inline MtxPtr getLegSource(DriverLimbs* self, int side) {
    return self->legSources[side];
}

void fn_1_2C6D58(DriverLimbs* self, MtxPtr* input, int side) {
    Mtx* sources = self->legSources;
    if (sources[side]) PSMTXCopy(*input, sources[side]);
    Mtx& result = self->legTargets[side];
    Collision contact;
    VEC3 pos;
    copyAndGetPos(getLegSource(self, side), result, pos);
    f32 scale = self->driver->scaleY;
    VEC3& delta = self->displacement[side];
    VEC3& impulse = self->impulse[side];
    if (self->playing) {
        bool hit = false;
        if (side == 0 ? fn_1_2C2CA0(self->driver) : fn_1_2C2CF0(self->driver)) {
            contact.minimum.z = contact.minimum.y = contact.minimum.x = 0.0f;
            contact.maximum.z = contact.maximum.y = contact.maximum.x = 0.0f;
            contact.flags = 0;
            hit = checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
                spInstance__Q25Field11CourseModel, &pos, &self->prevPos[side],
                0x20e80fff, &contact, lbl_1_rodata_16FAC, self->footRadius * scale, 0);
            if (hit) {
                nw4r::math::VEC3Lerp(&delta, &delta, &contact.offset, 0.2f);
                if (--self->cooldown[side] < 0) {
                    bool reduced = fn_1_2B6B58(self->driver);
                    applyRandom(self, side, contact, scale, reduced, impulse, spInstance__Q26System11RaceManager->random);
                }
            }
            impulse *= 0.7f;
            nw4r::math::VEC3Add(&delta, &delta, &impulse);
        }
        if (!hit) delta *= 0.8f;
    }
    nw4r::math::VEC3Add(&pos, &pos, &delta);
    setColumn(result, 3, pos);
    f32 angle = self->angleScale[side];
    f32 y = delta.y / scale;
    f32 curve = easeCurve(y / 8.0f);
    rotateMtxZ__FRQ23EGG9Matrix34ff(result, angle * curve);
    if (result) PSMTXCopy(result, *input);
    else PSMTXIdentity(*input);
}

static inline void applyTransform(Mtx m, Transform* t) {
    Mtx local;
    PSMTXQuat(local, &t->rotation);
    local[0][3] = t->translation.x;
    local[1][3] = t->translation.y;
    local[2][3] = t->translation.z;
    PSMTXConcat(m, local, m);
}

void fn_1_2C70A4(DriverLimbs* self, Mtx matrix, int slot, int* frame, bool advance) {
    if (!*frame) {
        if (self->driver->animation == 0) self->current = self->normal;
        else if (self->driver->animation == 6) self->current = self->alternate;
        else self->current = 0;
    }
    if (self->current) {
        applyTransform(matrix, &self->current[slot][*frame]);
        if (self->playing && advance) {
            for (int i = 0; i < (self->fast ? 2 : 1); ++i)
                if (++*frame >= self->length) *frame = 0;
        }
    }
}

void fn_1_2C71D4(DriverLimbs* self, Mtx matrix, int slot, int* frame, bool advance) {
    if (!*frame) {
        bool skip;
        bool excluded;
        skip = true;
        excluded = true;
        if (fn_1_2C1844(self->driver, self->driver->animation) && self->driver->animation != 7) excluded = false;
        if (!excluded && self->driver->animation != 5) skip = false;
        self->currentB = skip ? 0 : self->extra;
    }
    if (self->currentB) {
        applyTransform(matrix, &self->currentB[slot][*frame]);
        if (self->playing && advance) {
            for (int i = 0; i < (self->fast ? 2 : 1); ++i)
                if (++*frame >= self->lengthB) *frame = 0;
        }
    }
}

f32 fn_1_2C7334(DriverLimbs* self, Mtx m) {
    if (!self->left && !self->right) return 0.0f;
    VEC3 pos;
    f32* mp = (f32*)m;
    pos.x = mp[3];
    pos.y = mp[7];
    pos.z = mp[11];
    f32 angle = 0.0f;
    if (self->left) angle += fn_1_2C7420(self, m, &pos, 0);
    if (self->right) angle -= fn_1_2C7420(self, m, &pos, 1);
    setColumn(m, 3, pos);
    return angle;
}

f32 fn_1_2C7420(DriverLimbs* self, Mtx m, VEC3* position, int side) {
    f32 inverse = 1.0f / self->driver->scaleY;
    VEC3& drift = self->drift[side];
    int i;
    for (i = 0; i < (self->fast ? 2 : 1); ++i) {
        drift *= 0.9f;
        f32 vx = self->displacement[side].x;
        drift.x += vx * (0.06f * inverse);
        f32 vy = self->displacement[side].y;
        drift.y += vy * (0.06f * inverse);
        f32 vz = self->displacement[side].z;
        drift.z += vz * (0.06f * inverse);
    }
    nw4r::math::VEC3Add(position, position, &drift);
    if (self->playing) {
        VEC3& v = self->displacement[side];
        f32 cy = m[1][2];
        f32 cx = m[0][2];
        f32 cz = m[2][2];
        f32 projected = v.z * cz + (v.x * cx + v.y * cy);
        f32 target = inverse * (0.5f * projected);
        for (i = 0; i < (self->fast ? 2 : 1); ++i)
            self->angles[side] += 0.13f * (target - self->angles[side]);
    }
    f32 angle = self->angles[side];
    f32 cz = m[2][2];
    f32 cy = m[1][2];
    f32 cx = m[0][2];
    f32 nz = position->z + angle * cz;
    f32 ny = position->y + angle * cy;
    f32 nx = position->x + angle * cx;
    position->z = nz;
    position->x = nx;
    position->y = ny;
    return inverse * (0.15f * self->drift[side].y);
}

static inline void rotateAxis(DriverLimbs* self, Mtx m, Mtx rotation, int i, f32 angle) {
    MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(rotation, &self->axes[i], 0.7111111f * angle);
    PSMTXConcat(rotation, m, m);
}

static inline f32 mulF(f32 a, f32 b) { return a * b; }

static inline f32 degToRad(f32 deg) { return 0.017453292f * deg; }

static inline void normalizeAxis(VEC3& axis) {
    VEC3* dest = &axis;
    ClipInfoMgr_normalizeVector(dest, axis);
}

} // extern "C"

void DriverLimbs::fn_1_2C75D8(MtxPtr* input) {
    if (!this->active) {
        if (this->driver->b144) {
            copyMtx(input, this->bodyMtx);
            if (this->hasAnim) fn_1_2C70A4(this, this->bodyMtx, 0, &this->frameA, false);
            f32 bend = fn_1_2C7334(this, this->bodyMtx);
            Mtx rotation __attribute__((aligned(8)));
            VEC3 pos, origin, shifted, offset, a, b;
            {
                f32 x = this->bodyMtx[0][3], y = this->bodyMtx[1][3], z = this->bodyMtx[2][3];
                pos.x = x; pos.y = y; pos.z = z;
            }
            {
                f32* params = this->params->f;
                PSMTXMultVec(this->driver->pose, (Vec*)&this->driver->seatOffset, (Vec*)&origin);
                f32 ratio;
                if (params[18] < params[19]) {
                    f32 speed = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(this->driver);
                    ratio = remapClamped(speed, params[4], params[5], params[18], params[19]);
                } else {
                    f32 speed = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(this->driver);
                    ratio = remapClamped(speed, params[5], params[4], params[19], params[18]);
                }
                nw4r::math::VEC3Sub(&pos, &pos, &origin);
                origin.x += pos.x * (1.0f - ratio);
                origin.y += pos.y * (1.0f - ratio);
                origin.z += pos.z * (1.0f - ratio);
                pos *= ratio;
            }
            setColumn(this->bodyMtx, 3, pos);
            getColumn(this->axes[0], this->driver->pose, 2);
            rotateAxis(this, this->bodyMtx, rotation, 0, this->driver->fAt(0x3d4) + (bend + this->driver->fAt(0x30c)));
            getColumn(this->axes[1], this->driver->pose, 0);
            {
                f32 x = this->bodyMtx[0][3], y = this->bodyMtx[1][3], z = this->bodyMtx[2][3];
                pos.x = x; pos.y = y; pos.z = z;
            }
            rotateAxis(this, this->bodyMtx, rotation, 1, this->driver->fAt(0x308) + this->driver->fAt(0x3d0));
            PSMTXRotRad_807DED14(this->bodyMtx, degToRad(this->driver->fAt(0x4b4)));
            nw4r::math::VEC3Add(&pos, &pos, &origin);
            setColumn(this->bodyMtx, 3, pos);
            {
                f32 x = this->bodyMtx[0][3], y = this->bodyMtx[1][3], z = this->bodyMtx[2][3];
                shifted.x = x; shifted.y = y; shifted.z = z;
            }
            f32* params2 = this->params->f;
            {
                Driver* d = this->driver;
                f32 oz = d->fAt(0x360) > 0.0f ? params2[38] : params2[39];
                f32 oy = d->fAt(0x35c) > 0.0f ? params2[40] : params2[41];
                offset.x = params2[37];
                offset.y = oy;
                offset.z = oz;
                const VEC3& v = *(VEC3*)((u8*)d + 0x358);
                f32 bz = offset.z;
                f32 by = offset.y;
                f32 bx = offset.x;
                f32 z = v.z * bz;
                f32 y = v.y * by;
                f32 x = v.x * bx;
                offset.z = z;
                offset.x = x;
                offset.y = y;
            }
            {
                Driver* d2 = this->driver;
                f32 sz = d2->scaleZ;
                f32 sy = d2->scaleY;
                f32 sx = d2->scaleX;
                f32 z = offset.z * sz;
                f32 y = offset.y * sy;
                f32 x = offset.x * sx;
                offset.z = z;
                offset.x = x;
                offset.y = y;
            }
            VEC3TransformNormal__Q24nw4r4mathFPQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3(&offset, this->driver->pose, &offset);
            nw4r::math::VEC3Add(&shifted, &shifted, &offset);
            setColumn(this->bodyMtx, 3, shifted);
            {
                f32 x = this->bodyMtx[0][1];
                a.x = x;
                a.y = this->bodyMtx[1][1];
                a.z = this->bodyMtx[2][1];
            }
            normalizeAxis(a);
            getColumn(b, this->driver->pose, 2);
            normalizeAxis(b);
            f32 dot = nw4r::math::VEC3Dot(&a, &b);
            this->driver->fAt(0x3b8) = dot * (dot > 0.0f ? params2[43] : params2[44]);
            getColumn(a, this->bodyMtx, 2);
            normalizeAxis(a);
            getColumn(b, this->driver->pose, 0);
            normalizeAxis(b);
            this->driver->fAt(0x3b8 + 12) = nw4r::math::VEC3Dot(&a, &b);
            this->driver->fAt(0x3b8 + 12) *= params2[42];
            PSMTXCopy(this->bodyMtx, *input);
            this->bodyUpdated = true;
        }
    }
}

void DriverLimbs::fn_1_2C7C50(MtxPtr* input) {
    if (!this->active) {
        if (this->driver->b144) {
            Mtx m __attribute__((aligned(8))), rotation __attribute__((aligned(8)));
            VEC3 pos, a, b;
            copyMtx(input, m);
            if (this->hasAnim) fn_1_2C70A4(this, m, 1, &this->frameA, true);
            {
                f32 x = m[0][3], y = m[1][3], z = m[2][3];
                pos.x = x; pos.y = y; pos.z = z;
            }
            rotateAxis(this, m, rotation, 0, this->driver->fAt(0x314) + this->driver->fAt(0x3dc));
            rotateAxis(this, m, rotation, 1, this->driver->fAt(0x310) + this->driver->fAt(0x3d8));
            PSMTXRotRad_807DED14(m, degToRad(this->driver->fAt(0x4b8)));
            f32* params = this->params->f;
            {
                f32 x = m[0][1], y = m[1][1], z = m[2][1];
                a.x = x; a.y = y; a.z = z;
            }
            normalizeAxis(a);
            getColumn(b, this->driver->pose, 2);
            normalizeAxis(b);
            f32 dot = nw4r::math::VEC3Dot(&a, &b);
            this->driver->fAt(0x3bc) = dot * (dot > 0.0f ? params[43] : params[44]);
            {
                f32 x = m[0][2], y = m[1][2], z = m[2][2];
                a.x = x; a.y = y; a.z = z;
            }
            normalizeAxis(a);
            getColumn(b, this->driver->pose, 0);
            normalizeAxis(b);
            this->driver->fAt(0x3bc + 12) = nw4r::math::VEC3Dot(&a, &b);
            this->driver->fAt(0x3bc + 12) *= params[42];
            setColumn(m, 3, pos);
            PSMTXCopy(m, *input);
        }
    }
}

// ===== Part 5: 0x807D82E4..0x807D91CC =====

void DriverLimbs::fn_1_2C7F30(MtxPtr* input) {
    if (this->active) return;
    if (!this->driver->b144) return;
    copyMtx(input, this->headMtx);
    if (this->hasAnim) fn_1_2C70A4(this, this->headMtx, 2, &this->frameB, true);
    Mtx rotation __attribute__((aligned(8)));
    VEC3 pos, a, b;
    f32 x, y, z, axisX, axisY, axisZ;
    x = this->headMtx[0][3];
    y = this->headMtx[1][3];
    z = this->headMtx[2][3];
    pos.x = x;
    pos.y = y;
    pos.z = z;
    f32* p = this->params->f;
    axisX = this->headMtx[0][0];
    a.x = axisX;
    axisY = this->headMtx[1][0];
    a.y = axisY;
    axisZ = this->headMtx[2][0];
    a.z = axisZ;
    normalizeAxis(a);
    getColumn(b, this->driver->pose, 2);
    normalizeAxis(b);
    f32 dot = nw4r::math::VEC3Dot(&a, &b);
    this->driver->fAt(0x3c0) = dot * (dot > 0.0f ? p[43] : p[44]);
    getColumn(a, this->headMtx, 2);
    normalizeAxis(a);
    getColumn(b, this->driver->pose, 0);
    normalizeAxis(b);
    this->driver->fAt(0x3cc) = nw4r::math::VEC3Dot(&a, &b);
    this->driver->fAt(0x3cc) *= p[42];
    {
        f32 upX = this->headMtx[0][1];
        f32 upY = this->headMtx[1][1];
        f32 upZ = this->headMtx[2][1];
        this->axes[2].x = upX;
        this->axes[2].y = upY;
        this->axes[2].z = upZ;
    }
    rotateAxis(this, this->headMtx, rotation, 0, this->driver->fAt(0x31c) + this->driver->fAt(0x3e4));
    rotateAxis(this, this->headMtx, rotation, 1, this->driver->fAt(0x4c0) + (this->driver->fAt(0x318) + this->driver->fAt(0x3e0)));
    rotateAxis(this, this->headMtx, rotation, 2, -this->driver->fAt(0x4bc));
    this->headMtx[0][3] = pos.x; this->headMtx[1][3] = pos.y; this->headMtx[2][3] = pos.z;
    PSMTXCopy(this->headMtx, *input);
    this->headUpdated = true;
}

static inline void applyExtraSlot(DriverLimbs* self, MtxPtr* input, int slot, bool advance) {
    if (!self->active) {
        Mtx m;
        copyMtx(input, m);
        if (self->hasExtra) fn_1_2C71D4(self, m, slot, &self->frameExtra, advance);
        PSMTXCopy(m, *input);
    }
}

void DriverLimbs::fn_1_2C8250(MtxPtr* input) { applyExtraSlot(this, input, 0, false); }
void DriverLimbs::fn_1_2C82D4(MtxPtr* input) { applyExtraSlot(this, input, 1, false); }
void DriverLimbs::fn_1_2C8358(MtxPtr* input) { applyExtraSlot(this, input, 2, true); }

extern "C" {

void fn_1_2C83DC(DriverLimbs* self, Transform* drive, Transform* wait, Mtx base, Mtx out) {
    if (self->unk23C) PSMTXCopy(out, base);
    if (self->playing) {
        if (1.0f == self->hairBlend) PSMTXCopy(out, base);
        else {
            MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(out, out, self->hairBlend);
            MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(base, 1.0f - self->hairBlend, base, out);
        }
    }
    if (0.0f == self->hairWeight) { PSMTXCopy(base, out); return; }
    Mtx local __attribute__((aligned(8)));
    const Transform* to;
    VEC3* translation;
    Transform t;
    t = drive[self->hairFirst];
    {
        to = &drive[self->hairSecond];
        f32 ratio = self->hairFraction;
        C_QUATLerp(&t.rotation, &to->rotation, &t.rotation, ratio);
        PSQUATNormalize(&t.rotation, &t.rotation);
        translation = &t.translation;
        nw4r::math::VEC3Lerp(translation, translation, &to->translation, ratio);
    }
    {
        to = &wait[self->hairStep];
        f32 ratio = 1.0f - self->hairSpeed;
        C_QUATLerp(&t.rotation, &to->rotation, &t.rotation, ratio);
        PSQUATNormalize(&t.rotation, &t.rotation);
        nw4r::math::VEC3Lerp(translation, translation, &to->translation, ratio);
    }
    fn_1_2CF010(&t.rotation, &t.rotation, self->hairAmount);
    PSMTXQuat(local, &t.rotation);
    local[0][3] = t.translation.x; local[1][3] = t.translation.y; local[2][3] = t.translation.z;
    PSMTXConcat(base, local, out);
    if (self->hairWeight < 1.0f) {
        MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(out, out, self->hairWeight);
        MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(out, 1.0f - self->hairWeight, base, out);
    }
}

static inline f32 absF(f32 x) {
    f32 r = nw4r::math::FAbs(x);
    return r;
}
static inline f32 remapHair(f32 x0, f32 x1, f32 x, f32 y0, f32 y1) {
    return 0.0f == (x1 -= x0) ? y0 : y0 + (y1 - y0) * (x - x0) / x1;
}
static inline void approachRef(f32& cur, f32 target, f32 rate) {
    cur += rate * (target - cur);
}
static inline void lerpMtx(Mtx out, Mtx a, Mtx b, f32 t) {
    MTX34Mult__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34f(out, b, t);
    MTX34MAdd__Q24nw4r4mathFPQ34nw4r4math5MTX34fPCQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34(out, 1.0f - t, a, out);
}

} // extern "C"

void DriverLimbs::fn_1_2C8640(u32 result) {
    if (this->active) return;
    Mtx m;
    GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(result, m);
    f32 velocity = getVehicleSpeed__Q24Kart15KartObjectProxyFv(this->driver);
    f32 speed = velocity < 0.0f ? 0.0f : getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(this->driver);
    lerpMtx(m, this->hairRest[0], m, speed + (1.0f - this->hairWeight) * (1.0f - speed));
    f32 heading = this->driver->fAt(0x4c0);
    f32 rotation = 0.017453292f * heading;
    if ((*(int***)this->driver)[1][2] & 4) {
        f32 maximum = (*(int***)this->driver)[0][2] == 15 ? 0.3f : 1.3f;
        f32 speedY = playerPointers_getSpeed(this->driver)->y;
        f32 adjustment = remapHair(10.0f, -60.0f, speedY, 0.0f, maximum);
        if (adjustment < 0.0f) adjustment = 0.0f;
        f32 target = 0.5f * adjustment;
        if (adjustment > target) approachRef(adjustment, target, 0.8f);
        rotation -= this->hairWeight * adjustment;
    }
    if (this->hairRotate) {
        rotation += -0.1f * this->driver->fAt(0x35c);
        rotateMtxZ__FRQ23EGG9Matrix34ff(m, rotation);
    }
    if (this->playing) {
        f32 vertical = absF(m[1][0]);
        f32 tilt = degToRad(this->driver->fAt(0x4bc) + (this->driver->fAt(0x4b4) + this->driver->fAt(0x4b8)));
        f32 factor = clampMax(2.0f * speed, 1.0f);
        approachRef(this->hairTwist, factor * (tilt * clampMax(1.0f - vertical, 1.0f)), 1.0f);
        if (this->hairDynamic) {
            approachRef(this->hairRotation, tilt * clampMax(1.5f - vertical, 1.0f), 0.05f);
            f32 prevR = this->hairPrevious;
            this->hairPrevious = this->hairRotation;
            f32 rate = this->hairRotation - prevR;
            f32 prevV = this->hairVelocity;
            this->hairVelocity = rate;
            f32 change = rate - prevV;
            f32 v = clampF(remapHair(1.0f, 0.4f, vertical, 0.0f, 1.0f), 0.0f, 1.0f);
            f32 gain = clampF(remapHair(0.2f, 0.3f, nw4r::math::FAbs(this->hairRotation - tilt), 200.0f - 180.0f * v, 200.0f), 200.0f - 180.0f * v, 200.0f);
            f32 prod = gain * change;
            this->hairCorrection = clampF(prod, -1.0f, 1.0f);
        } else this->hairCorrection = 0.0f;
    }
    f32 angle = this->hairCorrection;
    if (this->hairRotate) {
        f32 factor = fn_1_2B6FA4(this->driver) ? 0.1f : -0.1f;
        angle += mulF(this->driver->fAt(0x3d4), factor);
    }
    fn_1_2CEAD8(m, this->hairTwist + angle);
    fn_1_2C83DC(this, this->drive[0], this->wait[0], this->hairBase[0], m);
    fn_1_2CC9EC(m);
    SetRotTrans__Q34nw4r3g3d12ChrAnmResultFPCQ34nw4r4math5MTX34(result, m);
}

void DriverLimbs::fn_1_2C8A7C(u32 result) {
    if (this->active) return;
    Mtx m;
    GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(result, m);
    f32 speed = getVehicleSpeed__Q24Kart15KartObjectProxyFv(this->driver);
    f32 ratio = speed < 0.0f ? 0.0f : getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(this->driver);
    lerpMtx(m, this->hairRest[1], m, ratio);
    if (this->hairRotate) rotateMtxZ__FRQ23EGG9Matrix34ff(m, 0.1f * this->driver->fAt(0x35c));
    f32 angle = -1.0f * this->hairCorrection;
    if (this->hairRotate) {
        f32 value;
        f32 factor;
        if (fn_1_2B6FA4(this->driver)) factor = -0.1f;
        else factor = 0.1f;
        value = this->driver->fAt(0x3d4);
        angle += value * factor;
    }
    fn_1_2CEAD8(m, angle);
    fn_1_2C83DC(this, this->drive[1], this->wait[1], this->hairBase[1], m);
    fn_1_2CC9EC(m);
    SetRotTrans__Q34nw4r3g3d12ChrAnmResultFPCQ34nw4r4math5MTX34(result, m);
}

extern "C" {
bool fn_1_2C8BD4(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CA0(self->driver)) return true;
    f32 limit = 0.1f;
    bool below = lengthSquared(self->displacement[0]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[0];
        bool still = angle * angle < 0.010000001f;
        if (still) active = false;
    }
    return active;
}

bool fn_1_2C8C84(DriverLimbs* self) {
    if (!self->driver->enabled) return false;
    if (fn_1_2C2CF0(self->driver)) return true;
    f32 limit = 100.0f;
    bool below = lengthSquared(self->displacement[1]) < limit * limit;
    bool active = true;
    if (below) {
        f32 angle = self->angles[1];
        bool still = angle * angle < 10000.0f;
        if (still) active = false;
    }
    return active;
}

void fn_1_2C8D34(DriverLimbs* self, u32 result) {
    if (!self->active) {
        Mtx m;
        GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(result, m);
        SetRotTrans__Q34nw4r3g3d12ChrAnmResultFPCQ34nw4r4math5MTX34(result, m);
    }
}

} // extern "C"

void DriverLimbs::vf30() {
    if (!fn_1_2C2A38(this->driver)) this->weights[0] = 0.0f;
    if (!fn_1_2C2AC4(this->driver)) this->weights[1] = 0.0f;
    if (!fn_1_2C2B50(this->driver)) this->weights[2] = 0.0f;
    if (!fn_1_2C2BF8(this->driver)) this->weights[3] = 0.0f;
}

extern "C" {

// ===== Part 6: 0x807D91CC..0x807D973C =====

static inline s32 floorToS32(f32 x) {
    if (x < 0.0f) x -= 1.0f;
    return nw4r::math::F32ToS16(x);
}

static inline f32 remapCore(f32 x, f32 a, f32 b, f32 from, f32 to) {
    b -= a;
    f32 zero = 0.0f;
    if (zero == b) return from;
    return from + (to - from) * (x - a) / b;
}

static inline f32 remapClamped2(f32 x, f32 a, f32 b, f32 from, f32 to) {
    f32 value = remapCore(x, a, b, from, to);
    return value < from ? from : value > to ? to : value;
}

static inline f32 invLerp(f32 a, f32 b, f32 x) {
    return (x - a) / (b - a);
}

static inline bool isHairAnim(DriverLimbs* self, u32 anim) {
    bool ok = false;
    if (fn_1_2C1844(self->driver, anim) || anim == 7 || anim == 0x1d || fn_1_2C18FC(self->driver, anim)) {
        ok = true;
    }
    return ok;
}

static inline bool isActDone(AnmActive* act) {
    f32 a = act->v08();
    return act->v0c() >= a;
}

static inline f32 approachLinear(f32 cur, f32 target, f32 step) {
    if (target > cur) {
        return clampMax2(target, cur + step);
    } else {
        return clampMin2(target, cur - step);
    }
}

} // extern "C"

void DriverLimbs::vf3c() {
    f32 speed = getSpeedRatio__Q24Kart15KartObjectProxyFv(this->driver);
    this->hairTime += remapClamped2(speed, 0.7f, 1.5f, 0.8f, 2.0f);
    speed = getSpeedRatio__Q24Kart15KartObjectProxyFv(this->driver);
    this->hairAmount = remapClamped2(speed, 1.5f, 0.7f, 0.4f, 1.0f);

    this->hairStep++;
    s32 n;
    while (this->hairTime >= (f32)(n = this->hairCount)) {
        this->hairTime -= (f32)n;
    }
    while (n = this->hairPeriod, this->hairStep >= n) {
        this->hairStep -= n;
    }

    this->hairFirst = floorToS32(this->hairTime);
    this->hairSecond = floorToS32(this->hairTime) + 1;
    this->hairFraction = invLerp((f32)this->hairFirst, (f32)this->hairSecond, this->hairTime);
    if (this->hairFirst < 0) this->hairFirst += this->hairCount;
    {
        s32 count = this->hairCount;
        if (this->hairSecond >= count) this->hairSecond -= count;
    }

    speed = getSpeedRatio__Q24Kart15KartObjectProxyFv(this->driver);
    this->hairSpeed = remapClamped2(speed, 0.0f, 0.5f, 0.0f, 1.0f);

    bool useHair = true;
    u32 anim = this->driver->animation;
    if (!isHairAnim(this, anim)) {
        AnmActive* act;
        bool ok = false;
        if (fn_1_2C18C4(this->driver, anim)) {
            act = getActive__11AnmDirectorCF7AnmType(this->driver->p6c->anmDir, 0);
            if (isActDone(act)) ok = true;
        }
        if (!ok) useHair = false;
    }
    this->hairBlend = approachLinear(this->hairBlend, useHair ? 0.1f : 1.0f, 0.1f);
    this->hairWeight = approachLinear(this->hairWeight, useHair ? 1.0f : 0.0f, 0.1f);
}

DriverLimbs::~DriverLimbs() {}
