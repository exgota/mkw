#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>
#include <stdio.h>
#include <egg/math/eggMath.hpp>
#include <nw4r/g3d/g3d_calcworld.hpp>
#include "camera/CameraManager.hpp"
#include "field/CourseModel.hpp"
#include "field/ObjectCollisionSphere.hpp"
#include "geo/course/EggEffect.hpp"
#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/RKGeom.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelCalc.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

class ObjQuicksand {
public:
  static s32 getPhase();
  static void setPhase(s32 phase);
  static void setPhaseTime(s32 time);
};

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column);
}

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, last one first.
inline void retainObjSanboBigDiagnostics() {
  const char* const nodeFile = "g3d_resnode_ac.h";
  const char* const validError = "NW4R:Failed assertion IsValid()";
}

extern "C" const f32 lbl_1_rodata_13E98[1] = { 0.0f };

// TU-local .data tuning parameters (0x808CC8D0 .. 0x808CC914)
#pragma force_active on
static s16 sData00 = 1200;      // +0x00
static s16 sTimerA = 800;       // +0x02
static s32 sTimerB = 600;       // +0x04
static s32 sData08 = 90;        // +0x08
static f32 sBounceMul = 0.4f;   // +0x0c
static s32 sWaitTime = 180;     // +0x10
static s32 sMidTime = 120;      // +0x14
static s32 sLimit = 270;        // +0x18
static s32 sData1c = 60;        // +0x1c
static f32 sData20 = -3000.0f;  // +0x20
static s32 sCooldown = 120;     // +0x24
static f32 sPushScale = 0.5f;   // +0x28
static f32 sPartSpeed = 35.0f;  // +0x2c
static s32 sData30 = 3600;      // +0x30
static s32 sStartTimer = 300;   // +0x34
static s32 sAimDur = 900;       // +0x38
static s32 sScoreAdd = 3;       // +0x3c
static f32 sSoundVel = 10.0f;   // +0x40
#pragma force_active reset

static inline void linkSanboAnms(Object* self) {
    const char* names[4] __attribute__((aligned(8))) = {"move", "damage", "shot", "revive"};
    AnmType types[4] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    u8 flags[4] = {1, 1, 1, 1};
    self->linkAnimations(names, types, 4, flags);
}

inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackA(nw4r::g3d::ChrAnmResult*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}
inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackC(nw4r::math::MTX34*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}

class ObjEggEffect : public EGG::Effect {
public:
    ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
    ~ObjEggEffect() override {}
};

// Classes declared in reverse vtable order so MWCC emits exact .data vtable layout:
// SanboCallback (19D44), ObjSanboBig (19D70), ObjSanboBody (19E60), ObjSanboHead (19F94), ObjSanboPart (1A0C8)
class ObjSanboBig;
class SanboCallback;

struct SanboVec3 {
    f32 x, y, z;
    inline void operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
    }
};

struct SanboMtx34 {
    f32 m[3][4];
};

class ObjSanboPart : public ObjectCollidable {
public:
    ObjSanboPart(const System::MapdataGeoObj& geo, ObjSanboBig* owner, const char* name);
    ~ObjSanboPart() override;
    void onStart() override;
    void update() override;
    u32 getPropertiesBitfield() override { return 1; }
    const char* getShadowModelName() const override;
    void loadModels() override;
    void loadCollision() override;
    KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                             ObjectReaction objectReaction, EGG::Vector3f& push) override;
    ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                 ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) override;

    virtual void vfEC();                                                                           // 0xec
    virtual void vfF0(const EGG::Vector3f*, const EGG::Vector3f*, const EGG::Matrix34f*);          // 0xf0
    virtual void vfF4();                                                                           // 0xf4
    virtual void vfF8();                                                                           // 0xf8
    virtual bool vfFC();                                                                           // 0xfc
    virtual bool vf100();                                                                          // 0x100
    virtual const EGG::Vector3f& vf104();                                                          // 0x104
    virtual void vf108(const EGG::Vector3f&);                                                      // 0x108
    virtual u8 vf10C();                                                                            // 0x10c
    virtual void vf110(void*);                                                                     // 0x110
    virtual void vf114();                                                                          // 0x114
    virtual void vf118();                                                                          // 0x118
    virtual void vf11C();                                                                          // 0x11c
    virtual void vf120();                                                                          // 0x120
    virtual void vf124();                                                                          // 0x124
    virtual EGG::Vector3f vf128();                                                                 // 0x128
    virtual void vf12C();                                                                          // 0x12c
    virtual void vf130(EGG::Vector3f*);                                                            // 0x130

    ObjSanboBig* mOwner;      // 0xB0
    s32 mState;               // 0xB4
    SanboVec3 mPrevPos;       // 0xB8
    EGG::Vector3f mDir;       // 0xC4
    f32 mSpinSpeed;           // 0xD0
    f32 mSpinAngle;           // 0xD4
    SanboMtx34 mBaseMtx;      // 0xD8
    s32 mBounceCount;         // 0x108
    s32 mTimer;               // 0x10C
    u32 mSoundId;             // 0x110
    u8 mActive;               // 0x114
    u8 mFx1Flag;              // 0x115
    u8 pad116[2];             // 0x116
    ObjEggEffect* mFx0;       // 0x118
    u8 mFx2Flag;              // 0x11C
    u8 mFlag11D;              // 0x11D
    u8 pad11E[2];             // 0x11E
    ObjEggEffect* mFx1;       // 0x120
    ObjEggEffect* mFx2;       // 0x124
    SanboVec3 mRot;           // 0x128
    SanboVec3 mRotVel;        // 0x134
    SanboMtx34 mOffsetMtx;    // 0x140
    u8 mFlag170;              // 0x170
    u8 pad171[3];             // 0x171
    s32 mAimCount;            // 0x174
};

class ObjSanboHead : public ObjSanboPart {
public:
    ObjSanboHead(const System::MapdataGeoObj& geo, ObjSanboBig* owner);
    void onStart() override;
    void update() override;
    const char* getSubFileName() const override;
    const char* getName() const override;
    KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                             ObjectReaction objectReaction, EGG::Vector3f& push) override;
    ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                 ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) override;
    void vf110(void*) override;

    u8 _178[4];
    s32 _17c;
    u8 _180[4];
};

class ObjSanboBody : public ObjSanboPart {
public:
    ObjSanboBody(const System::MapdataGeoObj& geo, ObjSanboBig* owner);
    const char* getSubFileName() const override;
    const char* getName() const override;
    u16 getId() const override { return 428; }
};

inline const char* ObjSanboBody::getName() const { return "big_sanbo_body"; }
inline const char* ObjSanboBody::getSubFileName() const { return "big_sanbo_body"; }
inline const char* ObjSanboHead::getName() const { return "big_sanbo_head"; }
inline const char* ObjSanboHead::getSubFileName() const { return "big_sanbo_head"; }
inline const char* ObjSanboPart::getShadowModelName() const { return "sanbo-shadow"; }

class ObjSanboBig : public ObjectCollidable {
public:
    ObjSanboBig(const System::MapdataGeoObj& geo);
    ~ObjSanboBig() override;
    void onStart() override;
    void update() override;
    u32 getPropertiesBitfield() override { return 1; }
    void loadModels() override;
    void loadAnimations() override;
    void updateCollision() override;
    KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                             ObjectReaction objectReaction, EGG::Vector3f& push) override;
    ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                 ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) override;
    EGG::Vector3f getSolidityCenter() const override;
    virtual s32 getAnimationCount() { return 4; }

    ObjSanboBody* getBody(int i) const { return mBody[i]; }

    ObjSanboHead* mHead;                // 0xB0
    ObjSanboBody* mBody[10];            // 0xB4
    u8 _dc[4];                          // 0xDC
    s32 mState;                         // 0xE0
    s32 mLevel;                         // 0xE4
    f32 mFade;                          // 0xE8
    f32 mFallSpeed;                     // 0xEC
    bool mRecovering;                   // 0xF0
    u8 _f1[3];                          // 0xF1
    s32 mRecoverTimer;                  // 0xF4
    bool mFading;                       // 0xF8
    bool mWaiting;                      // 0xF9
    u8 _fa[2];                          // 0xFA
    s32 mWaitTimer;                     // 0xFC
    ObjEggEffect* mFx[4];               // 0x100
    SanboCallback* mCallback;           // 0x110
    u32 mNodeIds[4];                    // 0x114
    SanboVec3 mHome;                    // 0x124
    s32 mStateTimer;                    // 0x130
    s32 _134;                           // 0x134
    u8 _138[4];                         // 0x138
    s32 mRound;                         // 0x13C
    s32 _140;                           // 0x140
    u8 _144;                            // 0x144
    bool mSequence;                     // 0x145
    u8 _146[2];                         // 0x146
    s32 mSeqTimer;                      // 0x148
    s32 mCooldown;                      // 0x14C
    u8 _150[4];                         // 0x150
    f32 mCollideDist;                   // 0x154
    f32 mTargetDist;                    // 0x158
};

class SanboCallback : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
public:
    SanboCallback(ModelDirector* model, ObjSanboBig* owner, u32 id0, u32 id1, u32 id2, u32 id3)
        : ModelCalcBase(model, 0) {
        for (s32 i = 0; i < 2; i++) {
            mModel->mScnMdls[i]->getScnMdlSimple()->SetScnMdlCallbackNodeID((u16)id0);
            mModel->mScnMdls[i]->getScnMdlSimple()->SetScnMdlCallback(this);
            mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
        }
        mOwner = owner;
        mNodeIds[0] = id0;
        mNodeIds[1] = id1;
        mNodeIds[2] = id2;
        mNodeIds[3] = id3;
        mCurNodeId = id0;
    }

    void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                       nw4r::g3d::FuncObjCalcWorld* function) override;
    void ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model,
                       nw4r::g3d::FuncObjCalcWorld* function) override;

    ObjSanboBig* mOwner; // 0x10
    u32 mNodeIds[4];     // 0x14
    u32 mCurNodeId;      // 0x24
};

ObjSanboBig::ObjSanboBig(const System::MapdataGeoObj& geo) : ObjectCollidable(geo, 0) {
    mFx[0] = new ObjEggEffect("rk_sanbo");
    mFx[1] = new ObjEggEffect("rk_qsandSanbo");
    mFx[2] = new ObjEggEffect("rk_hitA_sanbo");
    mFx[3] = new ObjEggEffect("rk_qsandSanboSmk1T");
    mHead = new ObjSanboHead(*mGobj, this);
    mHead->init();
    for (int i = 0; i < 10; i++) {
        ObjSanboBody*& slot = mBody[i];
        slot = new ObjSanboBody(*mGobj, this);
        mBody[i]->init();
    }
}

ObjSanboBig::~ObjSanboBig() {}

void ObjSanboBig::loadModels() {
    Object::loadModels();
    mModel->setLightSetIdx(2);
}

#ifndef __MWERKS__
namespace p9EE8 {
struct Obj24A;
}
extern "C" {
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f lbl_802A4100;
void fn_1_249B34(p9EE8::Obj24A*);
void fn_1_24A1E8(p9EE8::Obj24A*);
void fn_1_24A4B0(p9EE8::Obj24A*);
EGG::Vector3f fn_1_24A104(p9EE8::Obj24A*);
void fn_1_24A714(p9EE8::Obj24A*, const EGG::Vector3f*, const EGG::Vector3f*, u32);
void fn_1_24AADC(p9EE8::Obj24A*, u32);
}
#endif

#pragma legacy_struct_alignment off
namespace p8F68 {
extern "C" {
extern const char lbl_1_rodata_13F7C[];
int snprintf(char* buf, u32 n, const char* fmt, ...);
void* __nw__FUl(u32 size);

struct AnmDir;

struct Actor {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v94();
};

struct Child {
    virtual void v00();
    virtual void v0C();
};

struct ObjA {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 pad04[4];
    /* 0x08 */ u8* owner;
    /* 0x0C */ u8 pad0C[0x20];
    /* 0x2C */ u16 flags;
    /* 0x2E */ u8 pad2E[2];
    /* 0x30 */ f32 x;
    /* 0x34 */ f32 y;
    /* 0x38 */ f32 z;
    /* 0x3C */ u8 pad3C[0x74];
    /* 0xB0 */ Child* unkB0;
    /* 0xB4 */ u8 padB4[0x2C];
    /* 0xE0 */ s32 unkE0;
    /* 0xE4 */ s32 unkE4;
    /* 0xE8 */ u8 padE8[0x3C];
    /* 0x124 */ f32 unk124;
    /* 0x128 */ f32 unk128;
    /* 0x12C */ f32 unk12C;
    /* 0x130 */ s32 unk130;
    /* 0x134 */ s32 unk134;
    /* 0x138 */ u8 pad138[4];
    /* 0x13C */ s32 unk13C;
    /* 0x140 */ s32 unk140;
};


}

struct VecBase { f32 x, y, z; };
struct Vec : VecBase {
    Vec() {}
    void set(f32 _x, f32 _y, f32 _z) { x = _x; y = _y; z = _z; }
    f32 length() const { return EGG::Math<f32>::sqrt(x * x + y * y + z * z); }
    f32 dot(const Vec& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Mtx34 { union { f32 m[3][4]; f64 _align; }; };

#ifdef __MWERKS__
extern "C" {
Vec VEC3_sub(const Vec&, const Vec&);
Vec Vec3_scale(const Vec&, f32);
Vec VEC3_fromNeg(const Vec&);
Vec VEC3_fromCross(const Vec&, const Vec&);
extern const Vec RKSystem_ey;
extern const Vec lbl_802A4100;
}

namespace outp {
extern "C" void Vec3_scale(Vec*, const Vec&, f32);
}
#else
static inline Vec toLocalVec(const EGG::Vector3f& v) {
    Vec out;
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    return out;
}
static inline Vec VEC3_sub(const Vec& a, const Vec& b) {
    return toLocalVec(::VEC3_sub(reinterpret_cast<const EGG::Vector3f&>(a), reinterpret_cast<const EGG::Vector3f&>(b)));
}
static inline Vec Vec3_scale(const Vec& a, f32 s) {
    return toLocalVec(::Vec3_scale(reinterpret_cast<const EGG::Vector3f&>(a), s));
}
static inline Vec VEC3_fromNeg(const Vec& a) {
    return toLocalVec(::VEC3_fromNeg(reinterpret_cast<const EGG::Vector3f&>(a)));
}
static inline Vec VEC3_fromCross(const Vec& a, const Vec& b) {
    return toLocalVec(::VEC3_fromCross(reinterpret_cast<const EGG::Vector3f&>(a), reinterpret_cast<const EGG::Vector3f&>(b)));
}

namespace outp {
static inline void Vec3_scale(Vec* out, const Vec& a, f32 s) {
    *out = p8F68::Vec3_scale(a, s);
}
}
#endif
#define Vec3_scale_out outp::Vec3_scale

struct Rodata {
    f32 zero;          // 00
    f32 pad04[14];
    f32 one;           // 3C
    f32 gravity;       // 40
    f32 pad44[2];
    f32 p[20];         // 4C .. 98
    f32 pad9C;
    f64 magic;         // A0
    f32 fadeStep;      // A8
};
struct Data {
    s16 unk0;
    s16 timerA;
    s32 timerB;
    s32 pad08[4];
    s32 limit;
};

struct Model {
    u8 pad00[0x28];
    void* anm;
};

struct Kid {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual bool isTargetable();   // 100
    virtual const Vec& getVel();   // 104
    virtual void setVel(const Vec&);      // 108
    virtual bool isActive();       // 10C
    virtual void d110();
    virtual void onHit();          // 114
    u8 pad04[4];
    Model* model;
    u8 pad0C[0x20];
    u16 flags;
    u16 pad2E;
    Vec pos;
    void setPos(const Vec& v) {
        f32 x, y, z;
        z = v.z;
        y = v.y;
        x = v.x;
        flags |= 1;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
    const Vec& getPosVec() const { return pos; }
    f32 getPosY() const { return pos.y; }
    void setXZ2(f32 x, f32 z) {
        setPos(x, getPosY(), z);
    }
    void setPos(f32 x, f32 y, f32 z) {
        flags |= 1;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
    void setXZ(f32 x, f32 z) {
        flags |= 1;
        pos.x = x;
        pos.z = z;
    }
    void setXZKeepY(f32 x, f32 z) {
        f32 y = pos.y;
        flags |= 1;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
    void setY(f32 y) {
        flags |= 1;
        pos.y = y;
    }
};


struct SanboHead8F : Kid {};
struct SanboBody8F : Kid {};

struct Boss : Kid {
    u8 pad3C[0x74];
    SanboHead8F* lead;        // B0
    SanboBody8F* kids[10];    // B4
    SanboHead8F* getHead() const { return lead; }
    SanboBody8F* getBody(s32 i) const { return kids[i]; }
    u8 padDC[4];
    s32 state;        // E0
    s32 level;        // E4
    f32 fade;         // E8
    f32 fallSpeed;    // EC
    bool recovering;  // F0
    u8 padF1[3];
    s32 recoverTimer; // F4
    bool fading;      // F8
    bool waiting;     // F9
    u8 padFA[2];
    s32 waitTimer;    // FC
    u8 pad100[0x24];
    Vec home;         // 124
    s32 stateTimer;   // 130
    s32 unk134;
    u8 pad138[4];
    s32 round;        // 13C
    s32 unk140;
    u8 pad144;
    bool sequence;    // 145
    u8 pad146[2];
    s32 seqTimer;     // 148
    s32 cooldown;     // 14C
    u8 pad150[4];
    f32 collideDist;  // 154
    f32 targetDist;   // 158
};

extern "C" {
void fn_1_24933C(Boss*);
void fn_1_249648(Boss*);
#ifdef __MWERKS__
void fn_1_249B34(Boss*);
void fn_1_24A1E8(Boss*);
void fn_1_24A4B0(Boss*);
Vec fn_1_24A104(Boss*);
void fn_1_24A714(Boss*, const Vec&, const Vec&, s32);
void fn_1_24AADC(Boss*, s32);
#endif
}
#ifndef __MWERKS__
static inline void fn_1_249B34(Boss* b) { ::fn_1_249B34(reinterpret_cast<p9EE8::Obj24A*>(b)); }
static inline void fn_1_24A1E8(Boss* b) { ::fn_1_24A1E8(reinterpret_cast<p9EE8::Obj24A*>(b)); }
static inline void fn_1_24A4B0(Boss* b) { ::fn_1_24A4B0(reinterpret_cast<p9EE8::Obj24A*>(b)); }
static inline Vec fn_1_24A104(Boss* b) { return toLocalVec(::fn_1_24A104(reinterpret_cast<p9EE8::Obj24A*>(b))); }
static inline void fn_1_24A714(Boss* b, const EGG::Vector3f& a, const Vec& c, s32 d) {
    ::fn_1_24A714(reinterpret_cast<p9EE8::Obj24A*>(b), &a, reinterpret_cast<const EGG::Vector3f*>(&c), (u32)d);
}
static inline void fn_1_24AADC(Boss* b, s32 i) { ::fn_1_24AADC(reinterpret_cast<p9EE8::Obj24A*>(b), (u32)i); }
#endif

static inline s32 plusTwo(s32 v) { return v + 2; }
static inline void setKidPos(Kid* k, f32 y, f32 x, f32 z) {
    k->setPos(x, y, z);
}

struct ResMdl8F {
    void* data;
    ResMdl8F(void* d) : data(d) {}
};
struct ScnMdl8F {
    u8 pad00[0x11c];
    void* callback;
    u16 pad120;
    u16 callbackNode;
};
struct MdlEntry8F {
    ScnMdl8F* scn;
    s32 type;
    bool isModel() { return type == 0 || type == 1; }
    ScnMdl8F* get() {
        if (isModel()) return scn;
        return 0;
    }
};
struct ModelDir8F {
    u8 pad00[0xC];
    void* resMdl;
    u32 pad10;
    MdlEntry8F* entries[2];
    u8 pad1C[0xC];
    void* anm;
};
struct CbBase8F {
    ModelDir8F* model;
    u32 pad04;
};
struct CbSlot8F {
    void* vt;
};

static inline u32 findNode8F(ModelDirector* m, const char* name) {
    nw4r::g3d::ResMdl mdl = m->getResMdl();
    return mdl.GetResNode(name).GetID();
}

static inline void advanceState(Boss* self, Data* dt) {
    s32 n = self->stateTimer + 1;
    self->stateTimer = n;
    if (n <= dt->limit) {
        return;
    }
    self->state = 2;
    self->round++;
    self->unk140 = plusTwo(self->round);
    self->level = self->unk140;
    self->setPos(self->home);
    ((ObjSanboBig*)self)->mModel->getAnmDirector()->play(3, lbl_1_rodata_13E98[0], 1.0f);
    ((Actor*)self)->v94();
    self->unk134 = 0;
    ((Child*)self->lead)->v0C();
    ((ObjSanboBig*)self)->startSoundLimited(0x24E, (f32)self->level);
}

extern "C" {

// 0x80758f68
}
}
void ObjSanboBig::onStart() {
    using namespace p8F68;
    char name[16];
    mModel->getAnmDirector()->play(0, lbl_1_rodata_13E98[0], 1.0f);
    mLevel = 2;
    mRound = 0;
    _140 = 2;
    snprintf(name, 16, "joint1");
    mNodeIds[0] = findNode8F(mModel, name);
    snprintf(name, 16, "joint2");
    mNodeIds[1] = findNode8F(mModel, name);
    snprintf(name, 16, "joint3");
    mNodeIds[2] = findNode8F(mModel, name);
    snprintf(name, 16, "joint4");
    mNodeIds[3] = findNode8F(mModel, name);
    mCallback = new SanboCallback(
        mModel, this,
        mNodeIds[0],
        mNodeIds[1],
        mNodeIds[2],
        mNodeIds[3]);
    ((Boss*)this)->home = ((Boss*)this)->pos;
    mRecovering = false;
    mFading = false;
    mWaiting = true;
    mFallSpeed = lbl_1_rodata_13E98[0];
    _144 = 0;
    mCooldown = 0;
    linkSound(0);
    mWaitTimer = sWaitTime;
    mCollideDist = 2.0f * (100.0f * mScale.x);
    mTargetDist = 1.5f * (100.0f * mScale.x);
}
namespace p8F68 {
extern "C" {
#pragma legacy_struct_alignment on

// 0x80759364
void fn_1_248FB0(Boss* self) {
    bool zero = false;
    self->recovering = zero;
    self->fading = zero;
    self->waiting = true;
    self->fallSpeed = lbl_1_rodata_13E98[0];
}

static inline void setDemoPositions(const Boss* self) {
    self->lead->setPos(80.0f, self->lead->getPosY(), 8000.0f);
    self->kids[0]->setPos(1400.0f, self->kids[0]->getPosY(), -1000.0f);
    self->kids[1]->setPos(-2850.0f, self->kids[1]->getPosY(), 1350.0f);
    self->kids[2]->setPos(3500.0f, self->kids[2]->getPosY(), 2300.0f);
    self->kids[3]->setPos(-6300.0f, self->kids[3]->getPosY(), -1500.0f);
    self->kids[4]->setPos(-4000.0f, self->kids[4]->getPosY(), -5200.0f);
    self->kids[5]->setPos(-370.0f, self->kids[5]->getPosY(), -6400.0f);
    self->kids[6]->setPos(4000.0f, self->kids[6]->getPosY(), -2000.0f);
    self->kids[7]->setPos(1000.0f, self->kids[7]->getPosY(), -3000.0f);
    self->kids[8]->setPos(-1000.0f, self->kids[8]->getPosY(), -8000.0f);
    self->kids[9]->setPos(-5000.0f, self->kids[9]->getPosY(), -5000.0f);
}

// 0x80759388
}
}
void ObjSanboBig::update() {
    using namespace p8F68;
    Boss* self = (Boss*)this;
    switch (self->state) {
    case 0:
        fn_1_249648(self);
        break;
    case 1: {
        s32 n = self->stateTimer + 1;
        self->stateTimer = n;
        if (n > sLimit) {
            self->state = 2;
            self->round++;
            self->unk140 = plusTwo(self->round);
            self->level = self->unk140;
            self->setPos(self->home);
            ((ObjSanboBig*)self)->mModel->getAnmDirector()->play(3, lbl_1_rodata_13E98[0], 1.0f);
            ((Actor*)self)->v94();
            self->unk134 = 0;
            ((Child*)self->lead)->v0C();
            ((ObjSanboBig*)self)->startSoundLimited(0x24E, (f32)self->level);
        }
        break;
    }
    case 2:
        fn_1_249B34(self);
        break;
    case 4:
        if (System::RaceManager::spInstance->isAtLeastStage((System::RaceStage)4)) {
            self->getHead()->setPos(80.0f, self->getHead()->getPosY(), 8000.0f);
            self->getBody(0)->setPos(1400.0f, self->getBody(0)->getPosY(), -1000.0f);
            self->getBody(1)->setPos(-2850.0f, self->getBody(1)->getPosY(), 1350.0f);
            self->getBody(2)->setPos(3500.0f, self->getBody(2)->getPosY(), 2300.0f);
            self->getBody(3)->setPos(-6300.0f, self->getBody(3)->getPosY(), -1500.0f);
            self->getBody(4)->setPos(-4000.0f, self->getBody(4)->getPosY(), -5200.0f);
            self->getBody(5)->setPos(-370.0f, self->getBody(5)->getPosY(), -6400.0f);
            self->getBody(6)->setPos(4000.0f, self->getBody(6)->getPosY(), -2000.0f);
            self->getBody(7)->setPos(1000.0f, self->getBody(7)->getPosY(), -3000.0f);
            self->getBody(8)->setPos(-1000.0f, self->getBody(8)->getPosY(), -8000.0f);
            self->getBody(9)->setPos(-5000.0f, self->getBody(9)->getPosY(), -5000.0f);
        }
        break;
    }
    if (self->sequence) {
        self->seqTimer++;
        switch (ObjQuicksand::getPhase()) {
        case 2:
            if (self->seqTimer == sTimerA) {
                ObjQuicksand::setPhase(0);
                self->seqTimer = 0;
            }
            break;
        case 0:
            if (self->seqTimer == sTimerB) {
                ObjQuicksand::setPhase(1);
                self->seqTimer = 0;
                self->sequence = false;
            }
            break;
        }
        ObjQuicksand::setPhaseTime(self->seqTimer);
    }
    fn_1_24933C(self);
    if (self->cooldown > 0) {
        self->cooldown--;
    }

}
namespace p8F68 {
extern "C" {

// 0x807596f0
void fn_1_24933C(Boss* self) {
    SanboBody8F** outer = self->kids;
    SanboBody8F** inner;
    s32 i;
    Kid* a;
    s32 j;
    Kid* b;
    for (i = 0; i < 10; i++, outer++) {
        a = *outer;
        if (a->isActive()) {
            Vec posA = a->pos;
            j = i + 1;
            inner = &self->kids[j];
            for (; j < 11; inner++, j++) {
                if (j == 10) b = self->lead;
                else b = *inner;
                if (b->isActive()) {
                    Vec posB = b->pos;
                    Vec diff = VEC3_sub(posA, posB);
                    f32 dist = diff.length();
                    if (dist < self->collideDist) {
                        diff.y = lbl_1_rodata_13E98[0];
                        reinterpret_cast<EGG::Vector3f&>(diff).normalise();
                        f32 speedB = b->getVel().length();
                        f32 speedA = a->getVel().length();
                        Vec push;
                        Vec scaled = Vec3_scale(diff, speedA + speedB);
                        Vec3_scale_out(&push, scaled, sPushScale);
                        a->onHit();
                        b->onHit();
                        Vec pushA = push;
                        a->setVel(pushA);
                        Vec pushB = VEC3_fromNeg(push);
                        b->setVel(pushB);
                        Vec sep = Vec3_scale(diff, self->collideDist - dist);
                        Vec next = VEC3_sub(posB, sep);
                        b->setPos(next);
                        ((Object*)a)->startSoundLimited(0x24F, lbl_1_rodata_13E98[0]);
                    }
                }
            }
        }
    }
}

// 0x807599d0
}
}
u8 ObjSanboPart::vf10C() {
    return mActive;
}
namespace p8F68 {
extern "C" {

// 0x807599d8
}
}
const EGG::Vector3f& ObjSanboPart::vf104() {
    return mDir;
}
namespace p8F68 {
extern "C" {

// 0x807599e0
}
}
void ObjSanboPart::vf108(const EGG::Vector3f& arg1_) {
    mDir = arg1_;
}
namespace p8F68 {
extern "C" {

static inline void restartWait(Boss* self) {
    self->waitTimer = 0;
    Vec dir = fn_1_24A104(self);
    dir.y = lbl_1_rodata_13E98[0];
    fn_1_24A714(self, lbl_802A4100, dir, 1);
    ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
    ((ObjSanboBig*)self)->startSoundLimited(0x254, lbl_1_rodata_13E98[0]);
}

static inline f32 crossLen(const Vec& a, const Vec& b) {
    return VEC3_fromCross(a, b).length();
}

// 0x807599fc
void fn_1_249648(Boss* self) {
    self->fallSpeed -= 2.0f;
    f32 y = self->pos.y;
    self->setY(self->fallSpeed + y);
    fn_1_24A1E8(self);
    fn_1_24A4B0(self);
    if (self->fading) {
        if (self->fade < 1.0f) {
            self->fade += 0.05f;
        } else {
            self->fading = false;
        }
    }
    if (self->waiting && System::RaceManager::spInstance->getCountdown() < 0) {
        if (++self->waitTimer > sWaitTime) {
            restartWait(self);
        }
        if (self->waitTimer == sMidTime) {
            ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(2, true, lbl_1_rodata_13E98[0], 1.0f);
        }
    }
    if (self->recovering) {
        if (--self->recoverTimer == 0) {
            ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
            self->recovering = false;
        }
    }
    Mtx34 rot;
    SanboBody8F** kids = self->kids;
    for (s32 i = 0; i < 10; i++) {
        if (kids[i]->isTargetable()) {
            Vec diff = VEC3_sub(kids[i]->pos, self->pos);
            diff.y = lbl_1_rodata_13E98[0];
            if (diff.length() < self->targetDist) {
                Vec back = VEC3_fromNeg(kids[i]->getVel());
                f32 speed = back.length();
                reinterpret_cast<EGG::Vector3f&>(back).normalise();
                Vec dir = diff;
                reinterpret_cast<EGG::Vector3f&>(dir).normalise();
                f32 d = back.dot(dir);
                f32 angle = EGG::Math<f32>::atan2(crossLen(back, dir), d);
                angle = angle > lbl_1_rodata_13E98[0] ? angle : -angle;
                reinterpret_cast<EGG::Matrix34f&>(rot).setAxisRotation(reinterpret_cast<const EGG::Vector3f&>(RKSystem_ey), -angle);
                EGG::Vector3f turned = reinterpret_cast<const EGG::Matrix34f&>(rot).multVector(reinterpret_cast<const EGG::Vector3f&>(dir));
                Vec vel = Vec3_scale(reinterpret_cast<const Vec&>(turned), speed);
                kids[i]->setVel(vel);
                kids[i]->onHit();
                fn_1_24AADC(self, i);
            }
        }
    }
}

// 0x80759db8
}
}
bool ObjSanboPart::vf100() {
    return mState == 1 && mTimer > 0x3C;
}
namespace p8F68 {
extern "C" {

static inline void advanceState9A(Boss* self) {
    s32 n = self->stateTimer + 1;
    self->stateTimer = n;
    if (n <= sLimit) {
        return;
    }
    self->state = 2;
    self->round++;
    self->unk140 = plusTwo(self->round);
    self->level = self->unk140;
    self->setPos(self->home);
    ((ObjSanboBig*)self)->mModel->getAnmDirector()->play(3, lbl_1_rodata_13E98[0], 1.0f);
    ((Actor*)self)->v94();
    self->unk134 = 0;
    ((Child*)self->lead)->v0C();
    ((ObjSanboBig*)self)->startSoundLimited(0x24E, (f32)self->level);
}

// 0x80759de0
void fn_1_249A2C(Boss* self) {
    advanceState9A(self);
}
}

} // namespace p8F68

namespace p9EE8 {
extern "C" {
extern u32* lbl_1_rodata_16FAC;
extern const EGG::Vector3f VEC_INFINITY;
extern const EGG::Vector3f lbl_802A4100;
extern const EGG::Vector3f RKSystem_ey;

extern void fn_1_2729C0(void*, s32, EGG::Vector3f*);
extern void fn_1_272A9C(void*, s32, EGG::Matrix34f*);
extern EGG::Vector3f VEC3_sub(const EGG::Vector3f&, const EGG::Vector3f&);
extern EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);
extern EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
extern EGG::Vector3f Vec3_scale(const EGG::Vector3f&, f32);
extern EGG::Vector3f Vec3_add(const EGG::Vector3f&, const EGG::Vector3f&);
extern void fn_1_24A714(struct Obj24A*, const EGG::Vector3f*, const EGG::Vector3f*, u32);
extern EGG::Vector3f fn_1_24A104(struct Obj24A*);

struct AnmObj {
    virtual f32 v08();
    virtual f32 v0C();
};

struct ModelHolder {
    u8 pad00[0x28];
    void* anm;
};

struct Obj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38(u32);
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70(const EGG::Vector3f*);
    virtual void v74(const EGG::Vector3f*);
    virtual void v78(const EGG::Matrix34f*);
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0(const EGG::Vector3f*, const EGG::Vector3f*, const EGG::Matrix34f*);
    virtual void vF4();
    virtual void vF8();
    virtual s32 vFC();
    virtual s32 v100();
    virtual const EGG::Vector3f& v104();
    virtual void v108(const EGG::Vector3f&);
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    u8 pad04[0x28];
    u16 flags;
    u16 pad2E;
    EGG::Vector3f pos;
};

struct Host {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68(u32);
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
};

struct Child {
    virtual void v08();
    virtual void v0C(u32);
};

struct RaceObj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual s32 v38(u32);
    u8 pad04[4];
    s32 count;
};

struct Obj24A {
    u8 pad00[0x8];
    ModelHolder* model;
    u8 pad0C[0x4];
    Child* child10;
    u8 pad14[0x18];
    u16 flags;
    u16 pad2E;
    EGG::Vector3f pos;
    EGG::Vector3f rot;
    u8 pad48[0x10];
    EGG::Matrix34f mtx58;
    u8 pad88[0x28];
    Obj* objB0;
    Obj* objsB4[10];
    u8 padDC[0x4];
    s32 state;
    s32 cur;
    f32 fE8;
    f32 velY;
    bool bF0;
    u8 padF1[3];
    s32 iF4;
    bool bF8;
    bool bF9;
    u8 padFA[2];
    s32 iFC;
    u8 pad100[4];
    Obj* eff104;
    Obj* eff108;
    Obj* eff10C;
    u8 pad110[4];
    s32 i114;
    u8 pad118[0x8];
    s32 i120;
    EGG::Vector3f homePos;
    s32 i130;
    s32 i134;
    s32 i138;
    s32 i13C;
    s32 end;
    bool b144;
    bool b145;
    u8 pad146[2];
    u32 i148;
    s32 i14C;
    bool b150;
    u8 pad151[7];
    f32 f158;
};

void fn_1_24A1E8(Obj24A*);
void fn_1_24A4B0(Obj24A*);

static inline bool anmIsEnd(AnmObj* anm) {
    f32 f0 = anm->v08();
    return anm->v0C() >= f0;
}

static inline f32 crossLen9E(const EGG::Vector3f& a, const EGG::Vector3f& b) {
    EGG::Vector3f c = VEC3_fromCross(a, b);
    return EGG::Math<f32>::sqrt(c.x * c.x + c.y * c.y + c.z * c.z);
}

// 0x80759ee8
void fn_1_249B34(Obj24A* self) {
    {
        u16 flags = self->flags;
        f32 c = 2.0f;
        f32 v = self->velY;
        flags |= 1;
        f32 d = self->pos.y;
        v = v - c;
        self->flags = flags;
        self->velY = v;
        d = v + d;
        self->pos.y = d;
    }
    fn_1_24A1E8(self);
    fn_1_24A4B0(self);

    AnmObj* anm = (AnmObj*)((ObjSanboBig*)self)->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    if (anmIsEnd(anm)) {
        self->state = 0;
        ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
        self->bF0 = false;
        self->bF8 = false;
        self->bF9 = true;
        self->velY = lbl_1_rodata_13E98[0];
    }

    f32 zero = lbl_1_rodata_13E98[0];
    Obj** p = self->objsB4;
    for (s32 i = 0; i < 10; i++) {
        if ((*p)->v100()) {
            EGG::Matrix34f rotMtx;
            EGG::Vector3f diff = VEC3_sub((*p)->pos, self->pos);
            diff.y = zero;
            f32 dist = EGG::Math<f32>::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            if (dist < self->f158) {
                EGG::Vector3f negVel = VEC3_fromNeg((*p)->v104());
                f32 speed = EGG::Math<f32>::sqrt(negVel.x * negVel.x + negVel.y * negVel.y + negVel.z * negVel.z);
                negVel.normalise();
                EGG::Vector3f dir = diff;
                dir.normalise();
                f32 dot = negVel.x * dir.x + negVel.y * dir.y + negVel.z * dir.z;
                f32 angle = EGG::Math<f32>::atan2(crossLen9E(negVel, dir), dot);
                angle = (angle > zero) ? angle : -angle;
                rotMtx.setAxisRotation(RKSystem_ey, -angle);
                EGG::Vector3f rotDir = rotMtx.multVector(dir);
                EGG::Vector3f newVel = Vec3_scale(rotDir, speed);
                (*p)->v108(newVel);

                f32 d2 = EGG::Math<f32>::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                diff.normalise();
                EGG::Vector3f push = Vec3_scale(diff, self->f158 - d2);
                EGG::Vector3f newPos = Vec3_add((*p)->pos, push);
                Obj* seg = *p;
                f32 z = newPos.z;
                f32 y = newPos.y;
                f32 x = newPos.x;
                seg->flags |= 1;
                seg->pos.x = x;
                seg->pos.y = y;
                seg->pos.z = z;
                (*p)->v114();
            }
        }
        p++;
    }

    self->i134++;
    switch (self->cur) {
    case 3:
        if (self->i134 == 0x21) {
            self->child10->v0C(1);
        }
        break;
    case 4:
        if (self->i134 == 0x0A) {
            self->child10->v0C(1);
        }
        break;
    }

    AnmObj* anm2 = (AnmObj*)((ObjSanboBig*)self)->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
    s32 frameInt = (s32)anm2->v0C();
    if (frameInt == 0x0D && self->cur == 4) {
        CameraManager::spInstance->startShake(0, 0x2C, 1.0f);
    } else if (frameInt == 0x23 && self->cur >= 3) {
        CameraManager::spInstance->startShake(0, 0x2C, 1.0f);
    } else if (frameInt == 0x35 && self->cur >= 2) {
        CameraManager::spInstance->startShake(0, 0x2C, 1.0f);
    } else if (frameInt == 0x47) {
        CameraManager::spInstance->startShake(0, 0x2C, 1.0f);
    }
}

// 0x8075a398
void fn_1_249FE4(Obj24A* self) {
    if (self->fE8 < 1.0f) {
        self->fE8 += 0.05f;
    } else {
        self->bF8 = false;
    }
}

// 0x8075a3cc
void fn_1_24A018(Obj24A* self) {
    s32 n = self->iFC + 1;
    self->iFC = n;
    if (n > sWaitTime) {
        self->iFC = 0;
        EGG::Vector3f v = fn_1_24A104(self);
        v.y = lbl_1_rodata_13E98[0];
        fn_1_24A714(self, &lbl_802A4100, &v, 1);
        ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
        ((ObjSanboBig*)self)->startSoundLimited(0x254, lbl_1_rodata_13E98[0]);
    }
    if (self->iFC == sMidTime) {
        ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(2, true, lbl_1_rodata_13E98[0], 1.0f);
    }
}

// 0x8075a4b8
EGG::Vector3f fn_1_24A104(Obj24A* self) {
    EGG::Vector3f pos;
    for (s32 i = 0; i < (s32)Kart::KartObjectManager::spInstance->getCount(); i++) {
        Kart::KartObject* obj = Kart::KartObjectManager::spInstance->getObject(i);
        if (obj->isLocal()) {
            const EGG::Vector3f& p = Kart::KartObjectManager::spInstance->getObject(i)->getPos();
            pos.x = p.x;
            pos.y = p.y;
            pos.z = p.z;
        }
    }
    return VEC3_sub(pos, self->pos);
}

// 0x8075a56c
void fn_1_24A1B8(Obj24A* self) {
    f32 c, v, d;
    u16 flags = self->flags;
    v = self->velY;
    c = 2.0f;
    flags |= 1;
    d = self->pos.y;
    v = v - c;
    self->flags = flags;
    self->velY = v;
    d = v + d;
    self->pos.y = d;
}

} // extern "C"

extern "C" {

// Local POD view: Field::ColInfo's inline ctor emits an extra 0.0f in .rodata before the TU pool.
struct ColInfoStub {
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;
    nw4r::math::VEC3 c;
    u8 pad[0x34];
    u32 flags;
};

static inline void setPos24A(Obj24A* s, const EGG::Vector3f& p) {
    f32 x;
    f32 y;
    f32 z;
    u16 flags = s->flags;
    z = p.z;
    y = p.y;
    x = p.x;
    s->pos.x = x;
    s->flags = flags | 1;
    s->pos.y = y;
    s->pos.z = z;
}

static inline void setPos24A_flagFirst(Obj24A* s, const EGG::Vector3f& p) {
    f32 x, y, z;
    z = p.z;
    y = p.y;
    x = p.x;
    s->flags |= 1;
    s->pos.x = x;
    s->pos.y = y;
    s->pos.z = z;
}

// 0x8075a59c
void fn_1_24A1E8(Obj24A* self) {
    ColInfoStub colInfo;
    f32 zero = lbl_1_rodata_13E98[0];
    colInfo.a.x = zero;
    colInfo.a.y = zero;
    colInfo.a.z = zero;
    colInfo.b.x = zero;
    colInfo.b.y = zero;
    colInfo.b.z = zero;
    colInfo.flags = 0;

    f32 r = 100.0f;
    if (Field::CourseModel::spInstance->checkSphereFull(
            Vec3_add(self->pos, EGG::Vector3f(zero, r, zero)),
            VEC_INFINITY,
            0x20E80FFF,
            reinterpret_cast<Field::ColInfo*>(&colInfo),
            lbl_1_rodata_16FAC,
            r,
            0)) {
        self->velY *= -sBounceMul;
        setPos24A(self, Vec3_add(self->pos, *(const EGG::Vector3f*)&colInfo.c));
        if (self->b144) {
            ObjQuicksand::setPhase(2);
            self->b145 = true;
            self->i148 = 0;
            self->b144 = false;
            self->eff104->v0C();
            self->eff104->v74(&self->pos);
            self->eff104->v70(&self->rot);
            self->eff104->v80();
            ((ObjSanboBig*)self)->startSoundLimited(0x250, lbl_1_rodata_13E98[0]);
            CameraManager::spInstance->startShake(1, 0x2C, 1.0f);
        }
        if (self->b150) {
            EGG::Vector3f toHome = VEC3_sub(self->homePos, self->pos);
            f32 len = EGG::Math<f32>::sqrt(toHome.x * toHome.x + toHome.y * toHome.y + toHome.z * toHome.z);
            if (len < 10.0f) {
                self->b150 = false;
                setPos24A_flagFirst(self, self->homePos);
            } else {
                toHome.normalise();
                setPos24A(self, Vec3_add(self->pos, Vec3_scale(toHome, 10.0f)));
            }
        }
    }
}

// 0x8075a824
void fn_1_24A470(Obj24A* self) {
    ObjQuicksand::setPhase(2);
    self->b145 = true;
    self->i148 = 0;
}

// 0x8075a864
void fn_1_24A4B0(Obj24A* self) {
    EGG::Vector3f v = fn_1_24A104(self);
    v.y = lbl_1_rodata_13E98[0];
    v.normalise();
    ((ObjSanboBig*)self)->updateMatrix();
    EGG::Vector3f col = Field::getColumn(self->mtx58, 2);
    col.normalise();
    EGG::Vector3f outv = Vec3_add(v, Vec3_scale(col, 9.0f));
    outv.normalise();
    ((ObjSanboBig*)self)->setUpVector(outv);
}

// 0x8075a904
}
}
KartReaction ObjSanboBig::onCollision(Kart::KartObjectProxy* kart_, KartReaction kartReaction_, ObjectReaction objectReaction_, EGG::Vector3f&) {
    using namespace p9EE8;
    Obj24A* self = (Obj24A*)this;
    KartReaction ret = kartReaction_;
    s32 skip = (s32)objectReaction_;
    s32 state = self->state;
    if (state == 4 || self->i14C > 0) {
        return KART_REACTION_NONE;
    }
    if (skip == 0 && state != 2) {
        mModel->getAnmDirector()->playBlend(1, true, lbl_1_rodata_13E98[0], 1.0f);
        self->iF4 = sData08;
        self->bF0 = true;
    }
    return ret;
}
namespace p9EE8 {
extern "C" {

// 0x8075a9a4
}
}
ItemReaction ObjSanboBig::onItemCollision(Item::ItemObj* other, ItemReaction ret, ObjectReaction kind, EGG::Vector3f& arg) {
    using namespace p9EE8;
    if (other == 0 || ((Obj24A*)this)->i14C > 0) {
        return ret;
    }
    switch ((s32)kind) {
    case 0:
        if (((Obj24A*)this)->state != 2) {
            mModel->getAnmDirector()->playBlend(1, true, lbl_1_rodata_13E98[0], 1.0f);
            ((Obj24A*)this)->iF4 = sData08;
            ((Obj24A*)this)->bF0 = true;
        }
        break;
    case 3:
    case 5:
        if (((Obj24A*)this)->state != 2) {
            fn_1_24A714((Obj24A*)this, &arg, (const EGG::Vector3f*)((u8*)other + 0x50), 0);
            ((Obj24A*)this)->eff108->v0C();
            ((Obj24A*)this)->eff108->v74((const EGG::Vector3f*)((u8*)other + 0x44));
            ((Obj24A*)this)->eff108->v80();
        }
        break;
    }
    return ret;
}
namespace p9EE8 {
extern "C" {

static inline void incSanboMissionScore(System::RaceManager* mgr) {
    System::RaceConfig* cfg = System::RaceConfig::spInstance;
    if (cfg->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        (s32)cfg->mRaceScenario.mCompetitionSettings.objective == 6) {
        RaceObj* obj = (RaceObj*)mgr->raceMode;
        if (obj->v38(0x1AB)) {
            obj->count = obj->count + 1;
        }
    }
}

// 0x8075aa44
void fn_1_24A714(Obj24A* self, const EGG::Vector3f* arg1, const EGG::Vector3f* arg2, u32 arg3) {
    if (self->cur == self->end) {
        self->bF9 = false;
        if (self->iFC > sMidTime) {
            ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
        }
        self->iFC = 0;
    }
    if (self->cur > 0) {
        self->cur = self->cur - 1;
    }
    if (self->cur > 0) {
        ((ObjSanboBig*)self)->updateMatrix();
        EGG::Matrix34f m80 = self->mtx58;
        s32 idx = self->i114 + (4 - self->cur);
        EGG::Vector3f v14;
        fn_1_2729C0(self->model, idx, &v14);
        EGG::Matrix34f m50;
        fn_1_272A9C(self->model, idx, &m50);
        setPos24A(self, v14);
        Obj** p = self->objsB4;
        for (s32 i = 0; i < 10; i++) {
            if ((*p)->vFC()) {
                self->objsB4[i]->vF0(arg1, arg2, &m80);
                break;
            }
            p++;
        }
        ((Host*)self)->v1C();
        self->b144 = true;
        if (arg3 == 0) {
            ((ObjSanboBig*)self)->startSoundLimited(0x253, lbl_1_rodata_13E98[0]);
        }
    } else {
        EGG::Vector3f v08;
        fn_1_2729C0(self->model, self->i120, &v08);
        EGG::Matrix34f m20;
        fn_1_272A9C(self->model, self->i120, &m20);
        ((ObjSanboBig*)self)->updateMatrix();
        self->objB0->vF0(arg1, arg2, &self->mtx58);
    }
    if (self->cur == 0) {
        if (self->i13C == 2) {
            self->state = 3;
            ((Host*)self)->v68(0);
            self->child10->v0C(0);
            ((Host*)self)->v90();
            ObjSanboHead* b0 = (ObjSanboHead*)self->objB0;
            b0->_17c = 0x3C;
            b0->set9d(true);
            ((ObjSanboBig*)self)->startSoundLimited(0x24C, lbl_1_rodata_13E98[0]);
        } else {
            self->state = 1;
            ((Host*)self)->v90();
            self->objB0->vF4();
            self->child10->v0C(0);
            self->i130 = 0;
            self->b144 = false;
            incSanboMissionScore(System::RaceManager::spInstance);
            ((ObjSanboBig*)self)->startSoundLimited(0x24C, lbl_1_rodata_13E98[0]);
        }
    }
    self->b150 = true;
    self->i14C = sCooldown;
}

// 0x8075ae80
}
}
bool ObjSanboPart::vfFC() {
    return mState == 0;
}
namespace p9EE8 {
extern "C" {

// 0x8075ae90
void fn_1_24AADC(Obj24A* self, u32 idx) {
    s32 state = self->state;
    if (state != 0) {
        return;
    }
    if (self->cur != self->end) {
        self->bF8 = true;
        self->cur++;
        if (self->cur == self->end) {
            self->bF9 = true;
        }
        self->fE8 = lbl_1_rodata_13E98[0];
        self->objsB4[idx]->vEC();
        ((ObjSanboBig*)self)->startSoundLimited(0x255, lbl_1_rodata_13E98[0]);
        self->eff10C->v0C();
        ((ObjSanboBig*)self)->updateMatrix();
        self->eff10C->v78(&self->mtx58);
        self->eff10C->v80();
    } else if (state != 2) {
        ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(1, true, lbl_1_rodata_13E98[0], 1.0f);
        self->iF4 = sData08;
        self->bF0 = true;
    }
}

// 0x8075afbc
void fn_1_24AC08(Obj24A* self) {
    self->state = 1;
    ((Host*)self)->v90();
    self->objB0->vF4();
    self->child10->v0C(0);
    self->i130 = 0;
    self->b144 = false;
    incSanboMissionScore(System::RaceManager::spInstance);
}

// 0x8075b08c
void fn_1_24ACD8(Obj24A* self) {
    self->state = 2;
    self->i13C++;
    self->end = self->i13C + 2;
    self->cur = self->end;
    setPos24A_flagFirst(self, self->homePos);
    ((ObjSanboBig*)self)->mModel->getAnmDirector()->play(3, lbl_1_rodata_13E98[0], 1.0f);
    ((Host*)self)->v94();
    self->i134 = 0;
    self->objB0->v0C();
    ((ObjSanboBig*)self)->startSoundLimited(0x24E, (f32)self->cur);
}

// 0x8075b178
void fn_1_24ADC4(Obj24A* self) {
    self->state = 0;
    ((ObjSanboBig*)self)->mModel->getAnmDirector()->playBlend(0, true, lbl_1_rodata_13E98[0], 1.0f);
    f32 z = lbl_1_rodata_13E98[0];
    self->bF0 = false;
    self->bF8 = false;
    self->bF9 = true;
    self->velY = z;
}


}

} // namespace p9EE8

namespace pB1F4 {
extern "C" {
extern u32 lbl_1_bss_5630[];
EGG::Vector3f Vec3_add(const EGG::Vector3f&, const EGG::Vector3f&);
#ifdef __MWERKS__
u32 __fpclassifyf(f32);
#endif
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);
EGG::Vector3f Vec3_scale(const EGG::Vector3f&, f32);
EGG::Vector3f VEC3_sub(const EGG::Vector3f&, const EGG::Vector3f&);
extern const EGG::Vector3f RKSystem_ey;
#ifdef __MWERKS__
extern u32* const lbl_1_rodata_16FAC;
#else
extern u32* lbl_1_rodata_16FAC;
#endif
extern const EGG::Vector3f VEC_INFINITY;

struct Obj24AE {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void vf68(s32);
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void vf90();
};

struct Child24AE {
    virtual void v0();
    virtual void v1(s32);
};

struct VCallF8 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d1a();
    virtual void d1b();
    virtual void d1c();
    virtual void d1d();
    virtual void d1e();
    virtual void d1f();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d2a();
    virtual void d2b();
    virtual void d2c();
    virtual void d2d();
    virtual void d2e();
    virtual void d2f();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d3a();
    virtual void d3b();
    virtual void call();
};

struct VCall38 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual s32 call(s32);
};

struct VCall68 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void call(s32);
};

struct VCall30 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void* call();
};

struct VCall90 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d1a();
    virtual void d1b();
    virtual void d1c();
    virtual void d1d();
    virtual void d1e();
    virtual void d1f();
    virtual void d20();
    virtual void d21();
    virtual void call();
};

struct VCallD4 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d1a();
    virtual void d1b();
    virtual void d1c();
    virtual void d1d();
    virtual void d1e();
    virtual void d1f();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d2a();
    virtual void d2b();
    virtual void d2c();
    virtual void d2d();
    virtual void d2e();
    virtual void d2f();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual u32 call();
};

struct VCall10 {
    virtual void d00();
    virtual void d01();
    virtual void call(void*, void*, u32);
};

struct VCall114 {
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d1a();
    virtual void d1b();
    virtual void d1c();
    virtual void d1d();
    virtual void d1e();
    virtual void d1f();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d2a();
    virtual void d2b();
    virtual void d2c();
    virtual void d2d();
    virtual void d2e();
    virtual void d2f();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d3a();
    virtual void d3b();
    virtual void d3c();
    virtual void d3d();
    virtual void d3e();
    virtual void d3f();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void call();
};

struct Vec3Words {
    u32 x, y, z;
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

struct VCallObj {
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03();
    virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d0a(); virtual void d0b();
    virtual void d0c(); virtual void d0d(); virtual void d0e(); virtual void d0f();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13();
    virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void d1a(); virtual void d1b();
    virtual void d1c(); virtual void d1d(); virtual void d1e(); virtual void d1f();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d2a(); virtual void d2b();
    virtual void d2c(); virtual void d2d(); virtual void d2e(); virtual void d2f();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33();
    virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37();
    virtual void d38(); virtual void d39(); virtual void d3a(); virtual void d3b();
    virtual void d3c(); virtual void d3d(); virtual void d3e(); virtual void d3f();
    virtual void d40(); virtual void d41(); virtual void vf110(void*); virtual void vf114();
    virtual void vf118(); virtual void vf11c(); virtual void vf120(); virtual void vf124();
    virtual Vec3f vf128(); virtual void vf12c(); virtual void vf130(void*);
};

struct EffectVCall {
    virtual void d00(); virtual void vf0c(); virtual void vf10(); virtual void d03();
    virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d0a(); virtual void d0b();
    virtual void d0c(); virtual void d0d(); virtual void d0e(); virtual void d0f();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13();
    virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void vf70(void*); virtual void vf74(void*);
    virtual void d1c(); virtual void d1d(); virtual void vf80();
};

struct MtxWords {
    u32 w[12];
};

struct MtxF {
    f32 m00, m01, m02, m03;
    f32 m10, m11, m12, m13;
    f32 m20, m21, m22, m23;
    MtxF& operator=(const MtxF& o) {
        m00 = o.m00; m01 = o.m01; m02 = o.m02; m03 = o.m03;
        m10 = o.m10; m11 = o.m11; m12 = o.m12; m13 = o.m13;
        m20 = o.m20; m21 = o.m21; m22 = o.m22; m23 = o.m23;
        return *this;
    }
};

}

extern "C" {

void fn_1_24AE40(ObjSanboBig* self) {
    if (self->mState != 2) {
        self->mModel->getAnmDirector()->playBlend(1, true, lbl_1_rodata_13E98[0], 1.0f);
        self->mRecoverTimer = sData08;
        self->mRecovering = true;
    }
}

void fn_1_24AEAC(ObjSanboBig* self) {
    self->mState = 3;
    self->setVisible(false);
    ((Child24AE*)self->mShadowModel)->v1(0);
    self->disableCollision();
    ObjSanboHead* obj = self->mHead;
    obj->_17c = 0x3C;
    obj->set9d(true);
}

void fn_1_24AF30(ObjSanboBig* self) {
    self->mState = 4;
    self->mHead->vfF8();
    ObjSanboBody** p = self->mBody;
    s32 i = 0;
    do {
        (*p)->vfF8();
        i++;
        p++;
    } while (i < 10);
    p9EE8::incSanboMissionScore(System::RaceManager::spInstance);
    self->startSoundLimited(0x24D, lbl_1_rodata_13E98[0]);
}

}
}
void ObjSanboBig::updateCollision() {
    using namespace pB1F4;
    updateMatrix();
    MtxWords mtx __attribute__((aligned(8)));
    mtx = *(const MtxWords*)&mTransform;
    f32 tx = *(f32*)&mtx.w[3];
    f32 ty = *(f32*)&mtx.w[7];
    f32 tz = *(f32*)&mtx.w[11];
    f32 mag = (f32)(4 - mLevel) * (200.0f * mScale.x);
    EGG::Vector3f trans;
    trans.x = tx;
    trans.y = ty;
    trans.z = tz;
    EGG::Vector3f off;
    off.x = lbl_1_rodata_13E98[0];
    off.y = -mag;
    off.z = lbl_1_rodata_13E98[0];
    EGG::Vector3f sum = Vec3_add(trans, off);
    *(f32*)&mtx.w[3] = sum.x;
    *(f32*)&mtx.w[7] = sum.y;
    *(f32*)&mtx.w[11] = sum.z;
    const EGG::Vector3f& extra = getCollisionTranslation();
    mCollision->transform(*(const EGG::Matrix34f*)&mtx, mScale, extra);

}
namespace pB1F4 {
extern "C" {

}
} // namespace pB1F4

ObjSanboPart::ObjSanboPart(const System::MapdataGeoObj& geo, ObjSanboBig* owner, const char* name)
    : ObjectCollidable(geo, name), mOwner(owner) {
    mFx0 = new ObjEggEffect("rk_qsandSanboSmk");
    mFx1 = new ObjEggEffect("rk_qsandSanbo");
    mFx2 = new ObjEggEffect("rk_hitA_sanbo");
}

namespace pB1F4 {
extern "C" {

}
}
ObjSanboPart::~ObjSanboPart() {}
namespace pB1F4 {
extern "C" {

}
}
void ObjSanboPart::loadModels() {
    Object::loadModels();
    mModel->setLightSetIdx(2);
}
namespace pB1F4 {
extern "C" {

}
}
void ObjSanboPart::onStart() {
    using namespace pB1F4;
    setVisible(false);
    ClipInfo* clip = getClipInfo();
    clip->hide();
    disableCollision();
    f32 z = lbl_1_rodata_13E98[0];
    mState = 0;
    mDir.x = z;
    mDir.y = z;
    mDir.z = z;
    mActive = 0;
    mFx1Flag = 0;
    mFx2Flag = 0;
    linkSound(0);
    mSoundId = lbl_1_bss_5630[0];
    mAimCount = 0;
}
namespace pB1F4 {
extern "C" {

static inline void copyMtx12(f32* dst, const f32* src) {
    for (s32 i = 0; i < 12; i++) {
        dst[i] = src[i];
    }
}

struct VecBaseB3 { f32 x, y, z; };
struct VecB3 : VecBaseB3 {
    VecB3() {}
};

} // end extern "C" temporarily
namespace retv {
#ifdef __MWERKS__
extern "C" VecB3 Vec3_add(const VecB3&, const VecB3&);
#else
static inline VecB3 Vec3_add(const VecB3& a, const VecB3& b) {
    EGG::Vector3f r = ::Vec3_add(reinterpret_cast<const EGG::Vector3f&>(a), reinterpret_cast<const EGG::Vector3f&>(b));
    VecB3 out;
    out.x = r.x;
    out.y = r.y;
    out.z = r.z;
    return out;
}
#endif
}
extern "C" {

struct ObjB3A0 {
    u8 pad00[0x2C];
    u16 flags;
    u16 pad2E;
    VecB3 pos;
    f32 scaleX;
    u8 pad40[0x14];
    u8 dirty;
    u8 pad55[3];
    f32 mtx[12];
    u8 pad88[0x28];
    u8* parent;
    s32 state;
    VecB3 prevPos;
    VecB3 vel;
    f32 fD0;
    u8 padD4[0x34];
    s32 countdown;
    s32 timer;
    s32 score;
    u8 pad114;
    u8 fx1Flag;
    u8 pad116[2];
    EffectVCall* fx1;
    u8 fx2Flag;
    u8 b11d;
    u8 pad11E[2];
    EffectVCall* fx2;
    u8 pad124[4];
    VecB3 rot;
    VecB3 rotVel;
    MtxF baseMtx;

    void setPos(const VecB3& v) {
        f32 x, y, z;
        z = v.z;
        y = v.y;
        x = v.x;
        flags |= 1;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
};

struct Mtx34B3 {
    union {
        struct {
            f32 m00, m01, m02, m03;
            f32 m10, m11, m12, m13;
            f32 m20, m21, m22, m23;
        };
        f64 _align;
    };
};

}
}
void ObjSanboPart::update() {
    using namespace pB1F4;
    ObjB3A0* obj = (ObjB3A0*)this;
    switch (obj->state) {
        case 1: {
            VecB3* p = &obj->pos;
            f32 vy, z, y, x;
            x = p->x;
            y = p->y;
            z = p->z;
            vy = obj->vel.y - 2.0f;
            obj->prevPos.x = x;
            obj->prevPos.y = y;
            obj->prevPos.z = z;
            obj->vel.y = vy;
            VecB3 np = retv::Vec3_add(*p, obj->vel);
            obj->setPos(np);
            ((VCallObj*)obj)->vf118();
            ((VCallObj*)obj)->vf120();
            obj->timer += 1;
            obj->countdown -= 1;
            break;
        }
        case 2: {
            Mtx34B3 rot;
            Mtx34B3 out;
            obj->vel.y -= 2.0f;
            VecB3 np = retv::Vec3_add(obj->pos, obj->vel);
            obj->setPos(np);
            obj->rot.x += obj->rotVel.x;
            obj->rot.y += obj->rotVel.y;
            obj->rot.z += obj->rotVel.z;
            reinterpret_cast<EGG::Matrix34f&>(rot).makeR(reinterpret_cast<const EGG::Vector3f&>(obj->rot));
            reinterpret_cast<const EGG::Matrix34f&>(obj->baseMtx).multiplyTo(
                reinterpret_cast<const EGG::Matrix34f&>(rot), reinterpret_cast<EGG::Matrix34f&>(out));
            out.m03 = obj->pos.x;
            out.m13 = obj->pos.y;
            out.m23 = obj->pos.z;
            u16 fl = obj->flags;
            obj->dirty = 0;
            obj->flags = fl | 4;
            copyMtx12(obj->mtx, &out.m00);
            obj->pos.x = out.m03;
            obj->pos.y = out.m13;
            obj->pos.z = out.m23;
            ((VCallObj*)obj)->vf11c();
            break;
        }
        case 3: {
            Mtx34B3 rot;
            Mtx34B3 out;
            obj->vel.y -= 2.0f;
            VecB3 np = retv::Vec3_add(obj->pos, obj->vel);
            obj->setPos(np);
            obj->rot.x += obj->rotVel.x;
            obj->rot.y += obj->rotVel.y;
            obj->rot.z += obj->rotVel.z;
            reinterpret_cast<EGG::Matrix34f&>(rot).makeR(reinterpret_cast<const EGG::Vector3f&>(obj->rot));
            reinterpret_cast<const EGG::Matrix34f&>(obj->baseMtx).multiplyTo(
                reinterpret_cast<const EGG::Matrix34f&>(rot), reinterpret_cast<EGG::Matrix34f&>(out));
            out.m03 = obj->pos.x;
            out.m13 = obj->pos.y;
            out.m23 = obj->pos.z;
            u16 fl = obj->flags;
            obj->dirty = 0;
            obj->flags = fl | 4;
            copyMtx12(obj->mtx, &out.m00);
            obj->pos.x = out.m03;
            obj->pos.y = out.m13;
            obj->pos.z = out.m23;
            ((VCallObj*)obj)->vf11c();
            break;
        }
    }
    if (System::RaceManager::spInstance->getCountdown() < 0) {
        obj->score += sScoreAdd;
    }
    if (obj->fx1Flag != 0) {
        obj->fx1->vf0c();
        EGG::Vector3f s1 = Vec3_scale(RKSystem_ey, 100.0f);
        EGG::Vector3f s2 = Vec3_scale(s1, obj->scaleX);
        EGG::Vector3f p = VEC3_sub(*(const EGG::Vector3f*)&obj->pos, s2);
        obj->fx1->vf74(&p);
        obj->fx1->vf70(&obj->scaleX);
        obj->fx1->vf80();
        holdSoundLimited(0x252, lbl_1_rodata_13E98[0]);
    } else {
        obj->fx1->vf10();
    }
    if (obj->fx2Flag != 0) {
        obj->fx2->vf0c();
        EGG::Vector3f s1 = Vec3_scale(RKSystem_ey, 100.0f);
        EGG::Vector3f s2 = Vec3_scale(s1, obj->scaleX);
        EGG::Vector3f p = VEC3_sub(*(const EGG::Vector3f*)&obj->pos, s2);
        obj->fx2->vf74(&p);
        obj->fx2->vf70(&obj->scaleX);
        obj->fx2->vf80();
    }
    obj->fx1Flag = 0;
    obj->fx2Flag = 0;

}
namespace pB1F4 {
extern "C" {

static inline bool isNan(f32 v) {
    return __fpclassifyf(v) == 1;
}

}
}
void ObjSanboPart::vf124() {
  retainObjSanboBigDiagnostics();
    using namespace pB1F4;
    bool nan = true;
    bool nanXY = true;
    if (!isNan(mPosition.x) && !isNan(mPosition.y)) {
        nanXY = false;
    }
    if (!nanXY) {
        if (!isNan(mPosition.z)) {
            nan = false;
        }
    }
    if (!nan) {
        Vec3Words flat;
        flat = *(const Vec3Words*)&mPosition;
        *(f32*)&flat.y = lbl_1_rodata_13E98[0];
        f32 x = *(f32*)&flat.x;
        f32 y = *(f32*)&flat.y;
        f32 z = *(f32*)&flat.z;
        f32 len = EGG::Math<f32>::sqrt(x * x + y * y + z * z);
        if (len > 12600.0f) {
            EGG::Vector3f dir = VEC3_fromNeg(mPosition);
            dir.normalise();
            EGG::Vector3f scaled = Vec3_scale(dir, sPartSpeed);
            mDir.x = scaled.x;
            mDir.y = scaled.y;
            mDir.z = scaled.z;
            vf114();
        }
    }

}
namespace pB1F4 {
extern "C" {

struct Rodata13E98 {
    f32 f00;
    u8 pad04[0x38];
    f32 f3c;
    f32 f40;
    f32 f44;
    u8 pad48[0x64];
    f32 fac;
    u8 padb0[4];
    f32 fb4;
    u8 padb8[4];
    f32 fbc;
    f32 fc0;
    f32 fc4;
    f32 fc8;
    f32 fcc;
};

struct Data19D00 {
    u8 pad00[0x0C];
    f32 f0c;
    u8 pad10[0x1C];
    f32 f2c;
    u8 pad30[0x10];
    f32 f40;
};

struct ColInfoB {
    VecB3 v00;
    VecB3 v0c;
    VecB3 push;
    u8 pad24[0x34];
    u32 flags;

    void init(f32 zero) {
        v00.x = zero;
        v00.y = zero;
        v00.z = zero;
        v0c.x = zero;
        v0c.y = zero;
        v0c.z = zero;
        flags = 0;
    }
};

static inline f32 getPi() { return 3.1415927f; }

}
}
void ObjSanboPart::vf118() {
    using namespace pB1F4;
    ObjB3A0* obj = (ObjB3A0*)this;
    ColInfoB colInfo;
    colInfo.init(lbl_1_rodata_13E98[0]);
    u32 colFlags = 0;
    f32 radius = 100.0f * obj->scaleX;
    Field::CourseModel::spInstance->narrowScopeLocal(
        reinterpret_cast<const EGG::Vector3f&>(obj->pos), 100.0f + radius, 0xF4FBFFFF, 1);
    if (Field::CourseModel::spInstance->checkSphereCachedFull(
            reinterpret_cast<const EGG::Vector3f&>(obj->pos),
            reinterpret_cast<const EGG::Vector3f&>(obj->prevPos),
            0xF4FBFFFF, reinterpret_cast<Field::ColInfo*>(&colInfo), &colFlags, radius, 0)) {
        if (colFlags & 0x20E80FFF) {
            obj->vel.y *= -sBounceMul;
            obj->fD0 += 1.0f;
            f32 nextD0 = obj->fD0;
            f32 maxD0 = (360.0f * sPartSpeed) / ((200.0f * obj->scaleX) * getPi());
            if (nextD0 > maxD0) {
                obj->fD0 = maxD0;
            }
            if (obj->vel.y > sSoundVel) {
                startSoundLimited(0x250, lbl_1_rodata_13E98[0]);
            }
            obj->fx1Flag = 1;
        }
        if (colFlags & 0xD010F000) {
            ((VCallObj*)obj)->vf110(&colInfo);
            ((VCallObj*)obj)->vf114();
            startSoundLimited(0x24F, lbl_1_rodata_13E98[0]);
        }
        VecB3 np = retv::Vec3_add(obj->pos, colInfo.push);
        obj->setPos(np);
    }

}
namespace pB1F4 {
extern "C" {

}
}
void ObjSanboPart::vf114() {
    using namespace pB1F4;
    updateMatrix();
    const f32* src = (const f32*)&mTransform;
    f32* d = (f32*)&mBaseMtx;
    for (s32 j = 0; j < 12; j++) {
        d[j] = src[j];
    }
    f32* colx = &mBaseMtx.m[0][0];
    f32* coly = &mBaseMtx.m[0][0];
    for (s32 i = 0; i < 3; i++) {
        EGG::Vector3f col;
        col = Field::getColumn(reinterpret_cast<const EGG::Matrix34f&>(mBaseMtx), i);
        col.normalise();
        colx[0] = col.x;
        coly[4] = col.y;
        coly[8] = col.z;
        colx++;
        coly++;
    }
    mSpinAngle = lbl_1_rodata_13E98[0];
}
namespace pB1F4 {
extern "C" {

Vec3Words fn_1_24BEEC(Object* obj);

static inline void assignSanboDir(EGG::Vector3f& dst, const EGG::Vector3f& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

}
}
void ObjSanboPart::vf110(void* other) {
    using namespace pB1F4;
    const Object* otherObj = static_cast<const Object*>(other);
    EGG::Vector3f heading;
    f32 z = otherObj->mPosition.z;
    f32 x = otherObj->mPosition.x;
    heading.x = x;
    heading.y = lbl_1_rodata_13E98[0];
    heading.z = z;
    s32 v = mBounceCount;
    if (v <= 0 && (v % 3) == 0) {
#ifdef __MWERKS__
        EGG::Vector3f diff = VEC3_sub(*(const EGG::Vector3f*)&fn_1_24BEEC(mOwner), mPosition);
#else
        Vec3Words ownerPos = fn_1_24BEEC(mOwner);
        EGG::Vector3f diff = VEC3_sub(*(const EGG::Vector3f*)&ownerPos, mPosition);
#endif
        diff.normalise();
        assignSanboDir(mDir, Vec3_scale(diff, sPartSpeed));
        vf130(&mDir);
    } else {
        if (sStartTimer < mTimer && mTimer < sStartTimer + sAimDur && mFlag170 == 0) {
            assignSanboDir(mDir, Vec3_scale(vf128(), sPartSpeed));
            mAimCount += 1;
            if (mAimCount > 5) {
                mFlag170 = 1;
            }
        } else {
            EGG::Vector3f proj, rej;
            RKGeom::projAndRej(proj, rej, mDir, heading);
            EGG::Vector3f bounce = VEC3_sub(rej, proj);
            if (lbl_1_rodata_13E98[0] != bounce.normalise()) {
                assignSanboDir(mDir, Vec3_scale(bounce, sPartSpeed));
                vf130(&mDir);
            }
        }
    }
}
namespace pB1F4 {
extern "C" {

#pragma dont_inline on
Vec3Words fn_1_24BEEC(Object* obj) {
    return *(const Vec3Words*)&obj->mPosition;
}
#pragma dont_inline reset

}
}
void ObjSanboPart::vf11C() {
    using namespace pB1F4;
    ColInfoB colInfo;
    f32 zero = lbl_1_rodata_13E98[0];
    f32 offY = 25.0f;
    colInfo.init(zero);
    f32 radius = 10.0f;
    VecB3 off;
    off.x = zero;
    off.y = offY;
    off.z = zero;
    VecB3 checkPos = retv::Vec3_add(*(const VecB3*)&mPosition, off);
    if (Field::CourseModel::spInstance->checkSphereFull(
            reinterpret_cast<const EGG::Vector3f&>(checkPos), VEC_INFINITY, 0x20E80FFF,
            reinterpret_cast<Field::ColInfo*>(&colInfo), lbl_1_rodata_16FAC, radius, 0)) {
        if (mFlag11D != 0) {
            mFlag11D = 0;
            CameraManager::spInstance->startShake(2, 0x2C, 1.0f);
            mFx2Flag = 1;
            ObjSanboBig* parent = mOwner;
            ObjQuicksand::setPhase(2);
            parent->mSequence = true;
            parent->mSeqTimer = 0;
            startNewSoundLimited(0x251, lbl_1_rodata_13E98[0]);
        }
        if (mState == 3) {
            mDir.y *= -0.1f;
            VecB3 np = retv::Vec3_add(*(const VecB3*)&mPosition, colInfo.push);
            ((ObjB3A0*)this)->setPos(np);
            mRotVel.x *= 0.1f;
            mRotVel.y *= 0.1f;
            mRotVel.z *= 0.1f;
        }
    }
}
namespace pB1F4 {
extern "C" {

}
}
EGG::Vector3f ObjSanboPart::vf128() {
    using namespace pB1F4;
    EGG::Vector3f localPos;
    for (s32 i = 0; i < (s32)Kart::KartObjectManager::spInstance->getCount(); i++) {
        if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal()) {
            localPos = Kart::KartObjectManager::spInstance->getObject(i)->getPos();
        }
    }
    EGG::Vector3f out = VEC3_sub(localPos, mPosition);
    out.y = lbl_1_rodata_13E98[0];
    out.normalise();
    return out;
}
namespace pB1F4 {
extern "C" {
}

} // namespace pB1F4

namespace pC51C {
extern "C" {

struct FlagBlock {
    u8 pad00[0x20];
    u32 flags;
};

struct SceneObj {
    virtual void _v08();
    virtual void _v0C();
    virtual void _v10();
    virtual void _v14();
    virtual void _v18();
    virtual void _v1C();
    virtual void _v20();
    virtual void _v24();
    virtual void _v28();
    virtual void _v2C();
    virtual FlagBlock* getFlags();
    virtual void _v34();
    virtual void _v38();
    virtual void _v3C();
    virtual void _v40();
    virtual void _v44();
    virtual void _v48();
    virtual void _v4C();
    virtual void _v50();
    virtual void _v54();
    virtual void _v58();
    virtual void _v5C();
    virtual void _v60();
    virtual void _v64();
    virtual void setFlag(u32);
    virtual void _v6C();
    virtual void _v70();
    virtual void _v74();
    virtual void _v78();
    virtual void _v7C();
    virtual void _v80();
    virtual void _v84();
    virtual void _v88();
    virtual void _v8C();
    virtual void finish();
    virtual void _v94();
    virtual void _v98();
    virtual void _v9C();
    virtual void _vA0();
    virtual void _vA4();
    virtual void _vA8();
    virtual void _vAC();
    virtual void _vB0();
    virtual void _vB4();
    virtual void _vB8();
    virtual void _vBC();
    virtual void _vC0();
    virtual void _vC4();
    virtual void _vC8();
    virtual void _vCC();
    virtual void _vD0();
    virtual void _vD4();
    virtual void _vD8();
    virtual void _vDC();
    virtual void _vE0();
    virtual void _vE4();
    virtual void _vE8();
    virtual void _vEC();
    virtual void _vF0();
    virtual void _vF4();
    virtual void _vF8();
    virtual void _vFC();
    virtual void _v100();
    virtual void _v104();
    virtual void _v108();
    virtual void _v10C();
    virtual void _v110();
    virtual void _v114();
    virtual void _v118();
    virtual void _v11C();
    virtual void _v120();
    virtual void _v124();
    virtual void _v128();
    virtual void start();

    u8 pad04[0xB0];
    s32 state;
    u8 padB8[0x114 - 0xB8];
    u8 flag114;
    u8 pad115[0x11D - 0x115];
    u8 flag11D;
};

struct Vec3Words {
    u32 w[3];
};

struct Vec3 {
    f32 x, y, z;
};

struct Mtx34 {
    f32 m[3][4];
    Mtx34& operator=(const Mtx34& o) {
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

struct EffectObj {
    virtual void _v08();
    virtual void _v0C();
    virtual void _v10();
    virtual void _v14();
    virtual void _v18();
    virtual void _v1C();
    virtual void _v20();
    virtual void _v24();
    virtual void _v28();
    virtual void _v2C();
    virtual void _v30();
    virtual void _v34();
    virtual void _v38();
    virtual void _v3C();
    virtual void _v40();
    virtual void _v44();
    virtual void _v48();
    virtual void _v4C();
    virtual void _v50();
    virtual void _v54();
    virtual void _v58();
    virtual void _v5C();
    virtual void _v60();
    virtual void _v64();
    virtual void _v68();
    virtual void _v6C();
    virtual void _v70();
    virtual void setPos(void*);
    virtual void _v78();
    virtual void _v7C();
    virtual void play();
};

struct HitObj {
    virtual void _v08();
    virtual void _v0C();
    virtual void _v10();
    virtual void _v14();
    virtual void _v18();
    virtual void _v1C();
    virtual void _v20();
    virtual void _v24();
    virtual void _v28();
    virtual void _v2C();
    virtual FlagBlock* getFlags();
    virtual void _v34();
    virtual void _v38();
    virtual void _v3C();
    virtual void _v40();
    virtual void _v44();
    virtual void _v48();
    virtual void _v4C();
    virtual void _v50();
    virtual void _v54();
    virtual void _v58();
    virtual void _v5C();
    virtual void _v60();
    virtual void _v64();
    virtual void setFlag(u32);
    virtual void _v6C();
    virtual void _v70();
    virtual void _v74();
    virtual void _v78();
    virtual void _v7C();
    virtual void _v80();
    virtual void _v84();
    virtual void _v88();
    virtual void _v8C();
    virtual void finish();
    virtual void _v94();
    virtual void _v98();
    virtual void _v9C();
    virtual void _vA0();
    virtual void _vA4();
    virtual void _vA8();
    virtual void _vAC();
    virtual void _vB0();
    virtual void _vB4();
    virtual void _vB8();
    virtual void _vBC();
    virtual void _vC0();
    virtual void _vC4();
    virtual void _vC8();
    virtual void _vCC();
    virtual void _vD0();
    virtual void _vD4();
    virtual void _vD8();
    virtual void _vDC();
    virtual void _vE0();
    virtual void _vE4();
    virtual void _vE8();
    virtual void _vEC();
    virtual void _vF0();
    virtual void _vF4();
    virtual void _vF8();
    virtual void _vFC();
    virtual void _v100();
    virtual void _v104();
    virtual void _v108();
    virtual void _v10C();
    virtual void _v110();
    virtual void _v114();
    virtual void _v118();
    virtual void _v11C();
    virtual void _v120();
    virtual void _v124();
    virtual void _v128();
    virtual void start();
    virtual void applyVec(Vec3*);

    u8 pad04[0x28];
    u16 flags;
    u8 pad2E[2];
    Vec3 pos;
    f32 rotX;
    u8 pad40[0x54 - 0x40];
    u8 dirty;
    u8 pad55[3];
    Mtx34 modelMtx;
    u8 pad88[0xAC - 0x88];
    void* collision;
    void* owner;
    s32 state;
    u8 padB8[0xC4 - 0xB8];
    Vec3 dir;
    f32 spinSpeed;
    f32 spinAngle;
    Mtx34 baseMtx;
    u32 activeSound;
    s32 soundTimer;
    u32 soundId;
    u8 flag114;
    u8 flag115;
    u8 pad116[0x11C - 0x116];
    u8 flag11C;
    u8 flag11D;
    u8 pad11E[2];
    EffectObj* effect120;
    EffectObj* effect;
    Vec3 offset;
    Vec3 offsetVel;
    Mtx34 offsetMtx;
    u8 flag170;
    u8 pad171[0x174 - 0x171];
    s32 unk174;
    u8 flag178;
    u8 pad179[3];
    s32 timer;
    u8 flag180;
};

#ifdef __MWERKS__
extern const Vec3 RKSystem_ey;
#else
extern const EGG::Vector3f RKSystem_ey;
#endif
extern const EGG::Vector3f lbl_802A4100;
extern u32 lbl_1_bss_5630[];

EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);
EGG::Vector3f Vec3_scale(const EGG::Vector3f&, f32);
EGG::Vector3f Vec3_add(const EGG::Vector3f&, const EGG::Vector3f&);
EGG::Vector3f VEC3_sub(const EGG::Vector3f&, const EGG::Vector3f&);
void fn_1_24B3A0(void*);

static inline f32 vecDot(const Vec3* a, const Vec3* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

struct MtxFlat {
    f32 a[12];
};

static inline void copyMtx(Mtx34* d, const Mtx34* s) {
    MtxFlat* dst = (MtxFlat*)d;
    const MtxFlat* src = (const MtxFlat*)s;
    for (int i = 0; i < 12; i++)
        dst->a[i] = src->a[i];
}

struct PadVec {
    Vec3 v;
    u32 pad;
};

static inline f32 deg2radC1() { return 0.017453292f; }

}
}
void ObjSanboPart::vf120() {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    Mtx34 out;
    Mtx34 rot;
    PadVec axisCopy;
    Vec3Words dirBits;

    dirBits = *(Vec3Words*)&self->dir;
    ((Vec3*)&dirBits)->y = lbl_1_rodata_13E98[0];
    reinterpret_cast<EGG::Vector3f&>(dirBits).normalise();
    EGG::Vector3f axis = VEC3_fromCross(*(const EGG::Vector3f*)&RKSystem_ey, *(const EGG::Vector3f*)&dirBits);
    axisCopy.v.x = axis.x;
    axisCopy.v.y = axis.y;
    axisCopy.v.z = axis.z;
    self->spinAngle = self->spinAngle + self->spinSpeed * deg2radC1();
    reinterpret_cast<EGG::Matrix34f&>(rot).setAxisRotation(
        reinterpret_cast<const EGG::Vector3f&>(axisCopy.v), self->spinAngle);
    reinterpret_cast<const EGG::Matrix34f&>(rot).multiplyTo(
        reinterpret_cast<const EGG::Matrix34f&>(self->baseMtx),
        reinterpret_cast<EGG::Matrix34f&>(out));
    u16 flags = self->flags;
    self->dirty = 0;
    self->flags = flags | 4;
    copyMtx(&self->modelMtx, &out);
    self->modelMtx.m[0][3] = self->pos.x;
    self->modelMtx.m[1][3] = self->pos.y;
    self->modelMtx.m[2][3] = self->pos.z;

}
namespace pC51C {
extern "C" {

void fn_1_27799C(FlagBlock*);

static inline void copyVec(Vec3& d, const Vec3& s) {
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
}

static inline void setVec(Vec3& d, f32 x, f32 y, f32 z) {
    d.x = x;
    d.y = y;
    d.z = z;
}

static inline void setObjPos(HitObj* self, const Vec3& p) {
    f32 x, y, z;
    z = p.z;
    y = p.y;
    x = p.x;
    u16 flags = self->flags | 1;
    self->pos.x = x;
    self->flags = flags;
    self->pos.y = y;
    self->pos.z = z;
}



}
}
void ObjSanboPart::vfF0(const EGG::Vector3f* from, const EGG::Vector3f* to, const EGG::Matrix34f* mtx) {
    using namespace pC51C;
    EGG::Vector3f origin;
    EGG::Vector3f lift;
    int on = 1;
    mState = on;
    ((HitObj*)this)->_v94();
    ((HitObj*)this)->setFlag(1);
    fn_1_27799C(((HitObj*)this)->getFlags());
    mActive = on;
    origin.x = mtx->mtx[0][3];
    origin.y = mtx->mtx[1][3];
    origin.z = mtx->mtx[2][3];
    setVec(*(Vec3*)&lift, lbl_1_rodata_13E98[0], 100.0f * ((HitObj*)this)->rotX, lbl_1_rodata_13E98[0]);
#ifdef __MWERKS__
    setObjPos((HitObj*)this, *(const Vec3*)&Vec3_add(origin, lift));
#else
    EGG::Vector3f posSum = Vec3_add(origin, lift);
    setObjPos((HitObj*)this, *(const Vec3*)&posSum);
#endif
    EGG::Vector3f up = Field::getColumn(*mtx, 2);
    up.normalise();
    setUpVector(up);
#ifdef __MWERKS__
    copyVec(*(Vec3*)&mDir, *(const Vec3*)&Vec3_add(VEC3_fromNeg(*from), *to));
#else
    EGG::Vector3f dirSum = Vec3_add(VEC3_fromNeg(*from), *to);
    copyVec(*(Vec3*)&mDir, *(const Vec3*)&dirSum);
#endif
    mDir.y = lbl_1_rodata_13E98[0];
    mDir.normalise();
    mDir *= sPartSpeed;
    updateMatrix();
    copyMtx((Mtx34*)&mBaseMtx, (const Mtx34*)&mTransform);
    mSpinAngle = lbl_1_rodata_13E98[0];
    mSpinSpeed = lbl_1_rodata_13E98[0];
    int zero = 0;
    mTimer = zero;
    mBounceCount = mSoundId;
    mAimCount = zero;
    u8 off = 0;
    ((HitObj*)this)->_v1C();
    mFlag170 = off;
}
namespace pC51C {
extern "C" {

}
}
void ObjSanboPart::vfEC() {
    using namespace pC51C;
    SceneObj* self = (SceneObj*)this;
    self->state = 0;
    self->setFlag(0);
    FlagBlock* block = self->getFlags();
    block->flags |= 0x21212121;
    self->finish();
    self->flag114 = 0;

}
namespace pC51C {
extern "C" {

}
}
void ObjSanboPart::vfF4() {
    using namespace pC51C;
    SceneObj* self = (SceneObj*)this;
    self->state = 2;
    self->start();
    self->flag11D = 1;

}
namespace pC51C {
extern "C" {

}
}
void ObjSanboPart::vfF8() {
    using namespace pC51C;
    SceneObj* self = (SceneObj*)this;
    self->state = 3;
    self->start();
    self->flag11D = 1;

}
namespace pC51C {
extern "C" {

extern EGG::Vector3f lbl_1_bss_5624;

static inline f32 deg2rad() { return 0.017453292f; }
static inline f32 randomStep() {
    return (f32)System::RaceManager::spInstance->random2->nextU32(12) * deg2rad();
}

struct Vec3Init {
    Vec3 v;
    Vec3Init(f32 s) {
        v.x = s;
        v.y = s;
        v.z = s;
    }
    Vec3Init(f32 x, f32 y, f32 z) {
        v.x = x;
        v.y = y;
        v.z = z;
    }
};

}
namespace outp_c5 {
#ifdef __MWERKS__
extern "C" void Vec3_scale(EGG::Vector3f*, const EGG::Vector3f&, f32);
#else
static inline void Vec3_scale(EGG::Vector3f* out, const EGG::Vector3f& v, f32 s) {
    *out = ::Vec3_scale(v, s);
}
#endif
}
}
void ObjSanboPart::vf12C() {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    // Keeping named scaled + out-ptr here: return-by-value in ternary/else places the unnamed temp below base (0x20 vs 0x2c).
    EGG::Vector3f scaled;
    Vec3 base;
    const EGG::Vector3f* src;
    if (self->state == 2) {
        src = &lbl_1_bss_5624;
    } else {
        outp_c5::Vec3_scale(&scaled, lbl_1_bss_5624, 1.5f);
        src = &scaled;
    }
    copyVec(self->dir, *(const Vec3*)src);
    setVec(base, -0.10471976f, -0.10471976f, -0.10471976f);
    Vec3Init jitter(randomStep(), randomStep(), randomStep());
    EGG::Vector3f velSum = Vec3_add(*(const EGG::Vector3f*)&base, *(const EGG::Vector3f*)&jitter.v);
    copyVec(self->offsetVel, *(const Vec3*)&velSum);
    switch (System::RaceManager::spInstance->random2->nextU32(3)) {
    case 0:
        self->offsetVel.x = lbl_1_rodata_13E98[0];
        break;
    case 1:
        self->offsetVel.y = lbl_1_rodata_13E98[0];
        break;
    case 2:
        self->offsetVel.z = lbl_1_rodata_13E98[0];
        break;
    }
    setVec(self->offset, lbl_1_rodata_13E98[0], lbl_1_rodata_13E98[0], lbl_1_rodata_13E98[0]);
    updateMatrix();
    copyMtx(&self->offsetMtx, &self->modelMtx);

}
namespace pC51C {
extern "C" {

}
}
void ObjSanboPart::loadCollision() {
    using namespace pC51C;
    mCollision = new Field::ObjectCollisionSphere(100.0f, lbl_802A4100);
}
namespace pC51C {
extern "C" {

}
}
KartReaction ObjSanboPart::onCollision(Kart::KartObjectProxy*, KartReaction result, ObjectReaction, EGG::Vector3f&) {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    self->flag170 = 1;
    if ((u32)(self->state - 2) <= 1)
        result = KART_REACTION_WALL_ALL_SPEED;
    return result;

}
namespace pC51C {
extern "C" {

}
}
ItemReaction ObjSanboPart::onItemCollision(Item::ItemObj* other, ItemReaction result, ObjectReaction type, EGG::Vector3f& hitVec) {
    using namespace pC51C;
    if (other == 0 || (u32)(mState - 2) <= 1)
        return result;
    if ((int)type == 3 || (int)type == 5) {
        EGG::Vector3f negated = VEC3_fromNeg(hitVec);
        mDir.x = negated.x;
        mDir.y = negated.y;
        mDir.z = negated.z;
        mDir.normalise();
        mDir *= sPartSpeed;
        vf130(&mDir);
        ((EffectObj*)mFx2)->_v0C();
        ((EffectObj*)mFx2)->setPos((u8*)other + 0x44);
        ((EffectObj*)mFx2)->play();
    }
    return result;
}
namespace pC51C {
extern "C" {

}
}
void ObjSanboPart::vf130(EGG::Vector3f* vec) {
    using namespace pC51C;
    f32 savedY = vec->y;
    vec->y = lbl_1_rodata_13E98[0];
    vec->normalise();
    EGG::Vector3f scaled = Vec3_scale(*vec, sPartSpeed);
    EGG::Vector3f up;
    up.x = lbl_1_rodata_13E98[0];
    up.y = savedY;
    up.z = lbl_1_rodata_13E98[0];
    EGG::Vector3f sum = Vec3_add(scaled, up);
    vec->x = sum.x;
    vec->y = sum.y;
    vec->z = sum.z;
}
namespace pC51C {
extern "C" {

}
} // namespace pC51C

ObjSanboHead::ObjSanboHead(const System::MapdataGeoObj& geo, ObjSanboBig* owner)
    : ObjSanboPart(geo, owner, "sanbo_head") {}

namespace pC51C {
extern "C" {

}
}
void ObjSanboHead::onStart() {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    self->setFlag(0);
    FlagBlock* block = self->getFlags();
    block->flags |= 0x21212121;
    self->finish();
    self->state = 0;
    self->dir.x = lbl_1_rodata_13E98[0];
    self->dir.y = lbl_1_rodata_13E98[0];
    self->dir.z = lbl_1_rodata_13E98[0];
    self->flag114 = 0;
    self->flag115 = 0;
    self->flag11C = 0;
    linkSound(0);
    self->soundId = lbl_1_bss_5630[0];
    self->unk174 = 0;
    self->flag178 = 0;
    self->flag180 = 0;
    set9d(false);

}
namespace pC51C {
extern "C" {

void fn_1_24CC4C(HitObj* self) {
    self->timer = 0x3C;
    ((Object*)self)->set9d(true);
}

}
}
void ObjSanboHead::update() {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    if (self->timer > 0) {
        if (--self->timer == 0)
            self->flag178 = 1;
    }
    ObjSanboPart::update();
}
namespace pC51C {
extern "C" {

}
}
void ObjSanboHead::vf110(void* other_) {
    using namespace pC51C;
    HitObj* self = (HitObj*)this;
    HitObj* other = (HitObj*)other_;
    Vec3 heading;
    Vec3Words dirBits;
    Vec3 proj;
    Vec3 rej;
    f32 zero = lbl_1_rodata_13E98[0];
    f32 hz = other->pos.z;
    f32 hx = other->pos.x;
    heading.x = hx;
    heading.y = zero;
    heading.z = hz;

    dirBits = *(Vec3Words*)&self->dir;
    reinterpret_cast<EGG::Vector3f&>(dirBits).normalise();

    if (nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&dirBits, (const nw4r::math::VEC3*)&heading) < lbl_1_rodata_13E98[0]) {
        RKGeom::projAndRej(
            reinterpret_cast<EGG::Vector3f&>(proj),
            reinterpret_cast<EGG::Vector3f&>(rej),
            reinterpret_cast<const EGG::Vector3f&>(self->dir),
            reinterpret_cast<const EGG::Vector3f&>(heading));
        EGG::Vector3f bounce = VEC3_sub(*(const EGG::Vector3f*)&rej, *(const EGG::Vector3f*)&proj);
        bounce.normalise();
        EGG::Vector3f scaled = Vec3_scale(bounce, sPartSpeed);
        self->dir.x = scaled.x;
        self->dir.y = scaled.y;
        self->dir.z = scaled.z;
        self->applyVec(&self->dir);
    }

}
namespace pC51C {
extern "C" {

}
}
KartReaction ObjSanboHead::onCollision(Kart::KartObjectProxy*, KartReaction, ObjectReaction, EGG::Vector3f&) {
    return (KartReaction)27;
}
namespace pC51C {
extern "C" {
}

} // namespace pC51C

namespace pD144 {
extern "C" {
void __dl__FPv(void*);

struct Vec3 {
    f32 x, y, z;
};

struct Actor {
    virtual void _v08();
    virtual void _v0C();
    virtual void _v10();
    virtual void _v14();
    virtual void _v18();
    virtual void _v1C();
    virtual void _v20();
    virtual u16 getId();
    virtual void _v28();
    virtual void _v2C();
    virtual void _v30();
    virtual void _v34();
    virtual void _v38();
    virtual void _v3C();
    virtual void _v40();
    virtual void _v44();
    virtual void _v48();
    virtual void _v4C();
    virtual void _v50();
    virtual void _v54();
    virtual void _v58();
    virtual void _v5C();
    virtual void _v60();
    virtual void _v64();
    virtual void _v68();
    virtual void _v6C();
    virtual void _v70();
    virtual void _v74();
    virtual void _v78();
    virtual void _v7C();
    virtual void _v80();
    virtual void _v84();
    virtual void _v88();
    virtual void _v8C();
    virtual void _v90();
    virtual void _v94();
    virtual void _v98();
    virtual void _v9C();
    virtual void _vA0();
    virtual void _vA4();
    virtual void _vA8();
    virtual void _vAC();
    virtual void _vB0();
    virtual void _vB4();
    virtual void _vB8();
    virtual void _vBC();
    virtual void _vC0();
    virtual void _vC4();
    virtual void _vC8();
    virtual void _vCC();
    virtual void _vD0();
    virtual void _vD4();
    virtual void _vD8();
    virtual void _vDC();
    virtual void _vE0();
    virtual void _vE4();
    virtual void _vE8();
    virtual void _vEC();
    virtual void _vF0();
    virtual void _vF4();
    virtual void despawn();
};

struct Counter {
    virtual void _v08();
    virtual void _v0C();
    virtual void _v10();
    virtual void _v14();
    virtual void _v18();
    virtual void _v1C();
    virtual void _v20();
    virtual void _v24();
    virtual void _v28();
    virtual void _v2C();
    virtual void _v30();
    virtual void _v34();
    virtual int has(int);
    u8 pad04[4];
    s32 count;
};

struct MapObjEntry {
    u8 pad00[0x6E];
    s16 angle;
    u8 pad70[0x74 - 0x70];
};

struct MapObjTable {
    u8 pad00[8];
    MapObjEntry* objects;
    s16* indices;
};

struct MapObjManager {
    u8 pad00[4];
    MapObjTable* table;
};

struct OwnerObj {
    u8 pad00[0xB0];
    Actor* lead;
    Actor* crew[10];
    u8 padDC[0xE0 - 0xDC];
    s32 state;
};

struct HitObj {
    u8 pad00[0xB0];
    OwnerObj* owner;
    u8 padB4[0x178 - 0xB4];
    u8 flag178;
    u8 pad179[0x180 - 0x179];
    u8 flag180;
};

struct NameList {
    const char* n[4];
};
struct TypeList {
    s32 t[4];
};
struct FlagList {
    u8 f[4];
};

static inline void addRaceCounter(System::RaceManager* mgr, int id) {
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        (s32)System::RaceConfig::spInstance->mRaceScenario.mCompetitionSettings.objective == 6) {
        Counter* c = (Counter*)mgr->raceMode;
        if (c->has(id))
            c->count++;
    }
}

static inline void onOwnerHit(OwnerObj* owner) {
    owner->state = 4;
    owner->lead->despawn();
    Actor** slot = owner->crew;
    int i = 0;
    do {
        (*slot)->despawn();
        i++;
        slot++;
    } while (i < 10);
    addRaceCounter(System::RaceManager::spInstance, 0x1AB);
    ((ObjSanboBig*)owner)->startSoundLimited(0x24D, lbl_1_rodata_13E98[0]);
}

}
}
ItemReaction ObjSanboHead::onItemCollision(Item::ItemObj* other, ItemReaction result,
                                           ObjectReaction type, EGG::Vector3f& hitVec) {
    using namespace pD144;
    HitObj* self = (HitObj*)this;
    result = ObjSanboPart::onItemCollision(other, result, type, hitVec);
    if ((int)type == 3 || (int)type == 5) {
        if (self->flag178 && !self->flag180) {
            onOwnerHit(self->owner);
            self->flag180 = 1;
        }
    }
    return result;
}
namespace pD144 {
extern "C" {

}
} // namespace pD144

ObjSanboBody::ObjSanboBody(const System::MapdataGeoObj& geo, ObjSanboBig* owner)
    : ObjSanboPart(geo, owner, "sanbo_body") {}

namespace pD144 {
extern "C" {

#ifdef __MWERKS__
extern const Vec3 lbl_802A4100;
#else
extern const EGG::Vector3f lbl_802A4100;
#endif
extern const char lbl_1_data_19CC8[];
extern const char lbl_1_data_19CE8[];

struct ResMdl {
    void* data;
};

struct ModelHolder {
    u8 pad00[0xC];
    ResMdl resMdl;
};

struct ScaleOwner {
    u8 pad00[8];
    ModelHolder* model;
    u8 pad0C[0xE4 - 0xC];
    s32 count;
    f32 scale;
    u8 padEC[0xF8 - 0xEC];
    u8 scaling;
};

struct NodeCallback {
    u8 pad00[0x10];
    ScaleOwner* owner;
    u32 nodeIds[4];
    u32 currentId;
};

struct CalcWorldInfo {
    u8 pad00[6];
    u16 nodeId;
};

struct ResNodeData {
    u8 pad00[0x10];
    u32 mtxId;
};

union Mtx {
    f32 m[3][4];
    f64 align;
};

void WorldMtxManip_SetScale(void*, f32, f32, f32);
EGG::Vector3f Vec3_scale(const EGG::Vector3f&, f32);
void Panic(const char*, int, const char*, ...);
#ifdef __MWERKS__
void PSMTXScaleApply(const Mtx*, Mtx*, f32, f32, f32);
#else
static inline void PSMTXScaleApply(const Mtx* src, Mtx* dst, f32 sx, f32 sy, f32 sz) {
    ::PSMTXScaleApply(src->m, dst->m, sx, sy, sz);
}
#endif

static inline void setCalcScale(void* result, const EGG::Vector3f& v) {
    WorldMtxManip_SetScale(result, v.x, v.y, v.z);
}

static inline void applyNodeScale(NodeCallback* self, void* result, const EGG::Vector3f& one, int level) {
    ScaleOwner* owner = self->owner;
    if (owner->count < level) {
        setCalcScale(result, *(const EGG::Vector3f*)&lbl_802A4100);
    } else if (owner->count == level && owner->scaling) {
        EGG::Vector3f scaled = Vec3_scale(one, owner->scale);
        setCalcScale(result, scaled);
    }
}

}
}
void SanboCallback::ExecCallbackB(nw4r::g3d::WorldMtxManip* result, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld* info) {
    using namespace pD144;
    EGG::Vector3f one;
    one.x = 1.0f;
    one.y = 1.0f;
    one.z = 1.0f;
    if (((NodeCallback*)this)->currentId == ((NodeCallback*)this)->nodeIds[0]) {
        applyNodeScale((NodeCallback*)this, (void*)result, one, 4);
        ((NodeCallback*)this)->currentId = ((NodeCallback*)this)->nodeIds[1];
    } else if (((NodeCallback*)this)->currentId == ((NodeCallback*)this)->nodeIds[1]) {
        applyNodeScale((NodeCallback*)this, (void*)result, one, 3);
        ((NodeCallback*)this)->currentId = ((NodeCallback*)this)->nodeIds[2];
    } else if (((NodeCallback*)this)->currentId == ((NodeCallback*)this)->nodeIds[2]) {
        applyNodeScale((NodeCallback*)this, (void*)result, one, 2);
        ((NodeCallback*)this)->currentId = ((NodeCallback*)this)->nodeIds[3];
    } else if (((NodeCallback*)this)->currentId == ((NodeCallback*)this)->nodeIds[3]) {
        if (((NodeCallback*)this)->owner->count < 1)
            setCalcScale((void*)result, *(const EGG::Vector3f*)&lbl_802A4100);
        ((NodeCallback*)this)->currentId = ((NodeCallback*)this)->nodeIds[0];
    }
    ((CalcWorldInfo*)info)->nodeId = ((NodeCallback*)this)->currentId;
}
namespace pD144 {
extern "C" {

static inline u32 getMtxId(ResNodeData* node) {
    if (!node)
        Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
    if (node)
        return node->mtxId;
    return 0;
}

static inline void hideNode(SanboCallback* self, Mtx* mtxArray, int i) {
    Mtx scaled;
    nw4r::g3d::ResMdl mdl = self->mOwner->mModel->getResMdl();
    nw4r::g3d::ResNode node = mdl.GetResNode(self->mNodeIds[i]);
    Mtx* mtx = &mtxArray[getMtxId((ResNodeData*)node.ptr())];
    PSMTXScaleApply(mtx, &scaled, lbl_802A4100.x, lbl_802A4100.y, lbl_802A4100.z);
    *mtx = scaled;
}

}
}
void SanboCallback::ExecCallbackC(nw4r::math::MTX34* mtxArray_, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld*) {
    using namespace pD144;
    pD144::Mtx* mtxArray = (pD144::Mtx*)mtxArray_;
    if (mOwner->mLevel < 4)
        hideNode(this, mtxArray, 0);
    if (mOwner->mLevel < 3)
        hideNode(this, mtxArray, 1);
    if (mOwner->mLevel < 2)
        hideNode(this, mtxArray, 2);

}
namespace pD144 {
extern "C" {

}
}
EGG::Vector3f ObjSanboBig::getSolidityCenter() const {
    using namespace pD144;
    u16 id = getId();
    MapObjTable* table = (MapObjTable*)::MapObjManager::spInstance->mObjFlow;
    s16 idx = table->indices[id];
    f32 y = table->objects[idx].angle;
    EGG::Vector3f dest;
    dest.x = lbl_1_rodata_13E98[0];
    dest.z = lbl_1_rodata_13E98[0];
    dest.y = y;
    return dest;
}
namespace pD144 {
extern "C" {

}
}
#pragma legacy_struct_alignment on
static inline void linkAllSanboAnms(Object* self) { linkSanboAnms(self); }
void ObjSanboBig::loadAnimations() {
    linkAllSanboAnms(this);
}
#pragma legacy_struct_alignment off
namespace pD144 {
extern "C" {

}
} // namespace pD144

// Static initializer __sinit_\Driver80758F68_cpp and .bss
extern "C" {
EGG::Vector3f lbl_1_bss_5624(lbl_1_rodata_13E98[0], 120.0f, lbl_1_rodata_13E98[0]);
u32 lbl_1_bss_5630[2];
}
inline EGG::Vector3f::~Vector3f() {}

