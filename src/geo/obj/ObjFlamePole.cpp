#include <egg/math/eggVector.hpp>
#include <egg/math/eggMatrix.hpp>
using EGG::Vector3f;
/* Class and member names follow the community names published by the Pulsar project. */
/* The original file starts with this constant. */
static const float zeroConstant[] = {0.0f};
#define ZERO zeroConstant[0]

struct Matrix34 { float m[12]; };
struct ClipInfo { char pad[0x20]; u32 flags; };
struct Settings { char pad[0x2a]; short values[8]; };
struct MapObject { Settings* data; };
struct ModelHolder { char pad[0x14]; void** scenes[2]; char pad1C[0xc]; void* animation; };
struct Animation { virtual float getFrame(); virtual void vC(); virtual void setRate(float); virtual void setFrame(float); };
struct ColInfoPartial;
struct DrivableColInfo { u32 flags; void* object; Vector3f position; };
struct CollisionInfo { Vector3f low, high, offset; char pad24[0x34]; DrivableColInfo* drivable;
    inline void calcOffset() { nw4r::math::VEC3Add(&offset, &low, &high); } };
struct CollisionEntry { u32 type, attribute; float distance; };
struct ObjColManager { char pad[0x68]; Vector3f velocity; };

struct Object {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual u16 getId();
    virtual const char* getName();
    virtual void v2C();
    virtual ClipInfo* getClipInfo();
    virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50();
    virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void setVisible(int);
    virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84();
    virtual void resizeEntity(float, float);
    virtual void v8C();
    virtual void disableCollision();
    virtual void enableCollision();
    virtual void v98(); virtual void v9C();
    virtual float getCollisionDiameter(float);
    virtual void vA4(); virtual void vA8(); virtual void vAC(); virtual void vB0();
    virtual void* getCollision(void*, void*);
    virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC(); virtual void vD0(); virtual void vD4();
    virtual void vD8(); virtual void vDC(); virtual void vE0();
    virtual void registerEntity(float, float);
    virtual void vE8(); virtual void vEC(); virtual void vF0(); virtual void vF4(); virtual void vF8(); virtual void vFC(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10C(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11C();
    virtual void updateCollisionMatrix(u32);
    virtual void updateCollisionScale(u32);
    virtual void v128();
    virtual const Matrix34* getMatrix(int);
    virtual float getScale(int);
    virtual void v134();
    virtual bool isEnabled(u32, u32*);
    virtual bool onHit(u32, u32*);
    virtual bool isEnabledPush(u32, u32*);
    virtual bool onHitPush(u32, u32*);
    virtual bool checkSphereFullPush(const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float, u32);
    virtual bool checkSphereCachedFullPush(const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float, u32);
    int unk4; ModelHolder* model; char padC[0x20]; u16 flags; u16 pad2E; Vector3f position; Vector3f scale;      // 08, 2c, 30, 3c
    Vector3f rotation; u8 rotationValid; char pad55[3]; Matrix34 transform; char pad88[0x18];                      // 48, 54, 58
    MapObject* mapObject; char padA4[8];                                                                          // a0
    inline void setHeight(float y) { flags |= 1; position.y = y; }
    inline void setScale(float s) { flags |= 8; scale.x = s; scale.y = s; scale.z = s; }
    inline const Vector3f& getRotation();
};

struct HandleBase { struct EffectState* state; };
struct EffectState { char pad[0xc]; int state; };
extern "C" EffectState* GetPtr__Q34nw4r2ef10HandleBaseCFv(const HandleBase*);
struct Effect {
    virtual void v08();
    virtual void enable();
    virtual void disable();
    virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual void setScale(float);
    virtual void v70();
    virtual void setPosition(const Vector3f&);
    virtual void v78(); virtual void v7C();
    virtual void update();
    virtual void v84();
    char pad4[0x70]; HandleBase handle; int unk78;
    inline int getState() const { EffectState* e = GetPtr__Q34nw4r2ef10HandleBaseCFv(&handle); int r; if (e == 0) r = 0; else r = e->state; return r; }
    inline bool isPlaying() const { int state = getState(); return state == 1 || state == 2; }
};

/* the flame above the hole */
struct FlamePole : Object {
    char padAC[4]; Effect* effect; float height, radius; bool active, hidden;                                     // b0..bd
    inline void setActive(bool on);
};

struct MemberFunction { int thisOffset, virtualOffset; void* function; };
struct StateEntry { u16 id, pad; MemberFunction enter, calc; };
struct ObjFlamePole;
struct StateFunctions { u16 id, pad; void (ObjFlamePole::*enter)(); void (ObjFlamePole::*calc)(); };
struct StateManager { void* vtable; u16 state; u16 pad; int next; u32 frame; u16 count; u16 pad2; u16* ids; const StateFunctions* entries; ObjFlamePole* owner; };

/* the hole in the ground, which the drivers can touch */
struct ObjFlamePole : Object {
    ObjColManager* colManager; Vector3f velocity; char padBC[0x30]; Vector3f colPosition; char padF8[0xc];        // ac, b0, ec
    StateManager states;                                                                                          // 104
    Matrix34 colTransform; float radius; Effect* effect; FlamePole* flame;                                        // 124, 154, 158, 15c
    int pause, delay; float maxScale; u8 index; char pad16D[3];                                                   // 160..16c
    int durations[6]; int starts[6];                                                                              // 170, 188
    float scaleRate; int unk1A4; float maxHeight; int time; float height, endHeight, fallSpeed;                   // 1a0..1b8
    float acceleration, speed; u8 unk1C4; bool hidden; u16 pad1C6; float textureFrames;                           // 1bc..1c8
    inline void changeState(u32 next) { if (states.state != next) states.next = next; }
    inline bool isHidden();
    inline bool isStarting() const { bool r = false; if (states.state == 0 && time > starts[1] - 30) r = true; return r; }
    inline bool isBurning() const { bool r = false; if (states.state >= 1 && states.state <= 3) r = true; return r; }
    inline bool isActive() const { bool a = isStarting(); bool b = isBurning(); return a || b; }
};

#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
struct FlowEntry { short id; char name[32]; char assets[64]; short values[9]; };
struct ObjectFlow { char pad[4]; short count; short pad6; const FlowEntry* entries; const short* indices;
    inline const FlowEntry* getEntry(u32 id) { return &entries[indices[id]]; } };
struct MapObjManagerView { int unk0; ObjectFlow* flow; };

extern "C" {
extern MapObjManagerView* spInstance__13MapObjManager;
extern CollisionEntry* closestCollisionEntry__5Field;
extern const Vector3f lbl_802A4100;
extern void* sInstance__Q27Effects3Mgr;
u8 lbl_1_bss_4B00;
extern void* __vt__12ObjEggEffect[]; extern void* lbl_1_data_E4C8[]; extern void* lbl_1_data_E628[]; extern void* lbl_1_data_E638[];
void* __nwa__FUl(u32); void* __nw__FUl(u32); void __dla__FPv(void*); void __dl__FPv(void*);
int strcmp(const char*, const char*);
Vector3f VEC3_sub(const Vector3f&, const Vector3f&);
Vector3f Vec3_add(const Vector3f&, const Vector3f&);
float SinFIdx__Q24nw4r4mathFf(float);
void calcRPY__Q23EGG9Matrix34fCFv(const Matrix34*, Vector3f*);
void makeIdentity__Q23EGG9Matrix34fFv(void*);
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(void*, const Vector3f&);
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, const void*);
void __ct__Q26GeoObj12ObjExternKclFRCQ26System13MapdataGeoObjPCc(void*, MapObject*, const char*);
void __ct__16ObjectCollidableFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3fUl(void*, const char*, const Vector3f&, const Vector3f&, const Vector3f&, const char*);
void __ct__Q23EGG6EffectFPCci(void*, const char*, int);
void __dt__Q23EGG6EffectFv(void*, int);
int hasActive__11AnmDirectorCF7AnmType(void*, int);
Animation* getActive__11AnmDirectorCF7AnmType(void*, int);
void play__11AnmDirectorFUsff(void*, int, float, float);
int EffectMgr_isEveryoneLookingForwards(void*);
void linkSound__6ObjectFUs(void*, int);
void holdSoundLimited__6ObjectFUlf(void*, u32, float);
void updateMatrix__6ObjectFv(void*);
void SolveEquation2__Q24nw4r4mathFPffff(float*, float, float, float);
void set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(DrivableColInfo*, void*, int, float);
void startSoundLimited__6ObjectFUlf(void*, u32, float);
void linkAnimations__6ObjectFPCPCcPC7AnmTypelPCUc(void*, const char**, const u32*, u32, u32);
void findClosestCollisionEntry__5FieldFPUlUl(u32*, u32);
void setCurrentColTrickable__5FieldFPUlUl(u32*, u32);
u32 check__Q25Field19ObjectCollisionBaseFRQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f(void*, void*, void*);
void narrowScopeLocal__Q25Field13ObjColManagerFRCQ23EGG8Vector3fUlfUl(ObjColManager*, const Vector3f&, u32, float, u32);
bool checkPointPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*);
bool checkPointPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*);
bool checkPointFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*);
bool checkPointFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*);
bool checkSpherePartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*, float);
bool checkSpherePartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*, float);
bool checkSphereFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float);
int checkSphereFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float);
bool checkPointCachedPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*);
bool checkPointCachedPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*);
bool checkPointCachedFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*);
bool checkPointCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*);
bool checkSphereCachedPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*, float);
bool checkSphereCachedPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, ColInfoPartial*, u32*, float);
bool checkSphereCachedFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float);
int checkSphereCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(ObjColManager*, const Vector3f&, const Vector3f&, u32, CollisionInfo*, u32*, float);
}

/* Inline members of the two classes in their header, so their tables come before every other constant. */
#define ALIGNED __attribute__((aligned(4)))
static const char flameName0[] ALIGNED = "FlamePoleEff";
static const char flameName1[] ALIGNED = "FlamePoleEff";
static inline void loadFlameAnimations(void* self) {
    const char* names[] __attribute__((aligned(8))) = {flameName0, flameName1}; u32 types[] = {2, 0}; linkAnimations__6ObjectFPCPCcPC7AnmTypelPCUc(self, names, types, 2, 0);
}
static inline void loadFlameAnimations2(void* self) { loadFlameAnimations(self); }
extern "C" char lbl_1_data_E728[]; extern "C" char lbl_1_data_E734[];
/* ObjFlamePole loadAnimations, only for the pole itself */
static inline void loadPoleAnimation(Object* self) {
    if (strcmp(self->getName(), lbl_1_data_E728) == 0) {
        u32 types[1];
        const char* names[] = {"FlamePole"};
        { u32 values[] = {2}; types[0] = values[0]; }
        linkAnimations__6ObjectFPCPCcPC7AnmTypelPCUc(self, names, types, 1, 0);
    }
}
static const float oneConstant[] = {1.0f};
#define ONE oneConstant[0]

/* the settings of the eruption */
#define swayHeight lbl_1_data_E380
#define swayPeriod lbl_1_data_E384
#define cycleLength lbl_1_data_E388
#define burnShare lbl_1_data_E38C
#define textureLength lbl_1_data_E390
#define textureRate lbl_1_data_E394
extern "C" {
float swayHeight = 50.0f;
float swayPeriod = 30.0f;
int cycleLength = 540;
float burnShare = 1.0f;
int textureLength = 200;
float textureRate = 1.0f;
}

/* getMatrixRotation__FRCQ23EGG9Matrix34f, angles of a matrix */
extern "C" Vector3f getMatrixRotation__FRCQ23EGG9Matrix34f(const Matrix34*) __attribute__((never_inline));
inline const Vector3f& Object::getRotation() {
    if (rotationValid) return rotation;
    rotationValid = 1;
    rotation = getMatrixRotation__FRCQ23EGG9Matrix34f(&transform);
    return rotation;
}
/* Object3DEffect with its inline constructor */
struct NewEffect {
    void* vtable; char pad4[0x78];
    inline NewEffect(const char* name) { __ct__Q23EGG6EffectFPCci(this, name, 0); vtable = __vt__12ObjEggEffect; }
};
#define createEffect(name) (Effect*)new NewEffect(name)
#define SINGLE_SCREEN (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1)
/* fn_1_16DECC, FlamePole constructor */
extern "C" FlamePole* fn_1_16DECC(FlamePole* self, const Vector3f& position, const Vector3f& rotation, const Vector3f& scale) {
    __ct__16ObjectCollidableFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3fUl(self, "FlamePoleEff", position, rotation, scale, "\x89\xce\x92\x8c");
    *(void***)self = lbl_1_data_E638;
    self->height = 384.0f;
    self->radius = 70.0f;
    if (SINGLE_SCREEN) self->effect = createEffect("rk_flamePole");
    else self->effect = createEffect("rk_flamePoleS");
    return self;
}
/* __dt__16ObjectCollidableFv, ObjectCollidable destructor */
extern "C" void* __dt__16ObjectCollidableFv(void* self, int flag) { if (self && flag > 0) __dl__FPv(self); return self; }
/* Object destructor */
extern "C" void* __dt__6ObjectFv(void* self, int flag) { if (self && flag > 0) __dl__FPv(self); return self; }
/* ObjFlamePoleEff_onStart, FlamePole init */
extern "C" void ObjFlamePoleEff_onStart(FlamePole* self) { self->active = false; }

inline void resetAnimations(Object* self) {
    if (hasActive__11AnmDirectorCF7AnmType(self->model->animation, 2)) getActive__11AnmDirectorCF7AnmType(self->model->animation, 2)->setRate(ZERO);
    if (hasActive__11AnmDirectorCF7AnmType(self->model->animation, 0)) getActive__11AnmDirectorCF7AnmType(self->model->animation, 0)->setRate(ZERO);
}
/* ObjFlamePoleEff_update, FlamePole calc */
extern "C" void ObjFlamePoleEff_update(FlamePole* self) {
    if (self->active) {
        float size = self->scale.y;
        self->resizeEntity(self->radius * size, ZERO);
        if (!self->hidden) {
            self->effect->enable();
            self->effect->setPosition(self->position);
            self->effect->setScale(self->scale.y);
            self->effect->update();
        }
    } else {
        self->effect->disable();
    }
    if (self->hidden) {
        self->effect->v14();
        self->effect->setPosition(self->position);
        self->effect->setScale(self->scale.y);
        self->effect->update();
        resetAnimations(self);
    }
}
/* fn_1_16E214 */
extern "C" void fn_1_16E214(FlamePole* self) { resetAnimations(self); }

inline void FlamePole::setActive(bool on) {
    active = on;
    setVisible(on);
    if (on) enableCollision(); else disableCollision();
}
/* fn_1_16E2BC */
extern "C" void fn_1_16E2BC(FlamePole* self, bool on) { self->setActive(on); }
/* fn_1_16E338 */
extern "C" void fn_1_16E338(FlamePole* self, bool on) { self->hidden = on; }

extern "C" StateEntry lbl_1_data_E398[6];
/* __ct__12ObjFlamePoleFRCQ26System13MapdataGeoObj */
extern "C" ObjFlamePole* __ct__12ObjFlamePoleFRCQ26System13MapdataGeoObj(ObjFlamePole* self, MapObject* object) {
    __ct__Q26GeoObj12ObjExternKclFRCQ26System13MapdataGeoObjPCc(self, object, "\x92\x6e\x96\xca");
    self->states.state = 0;
    self->states.next = -1;
    self->states.frame = 0;
    *(void***)self = lbl_1_data_E4C8;
    self->states.vtable = lbl_1_data_E4C8 + 0x150 / 4;
    self->states.owner = self;
    self->states.entries = (const StateFunctions*)lbl_1_data_E398;
    self->states.count = 6;
    self->states.ids = (u16*)__nwa__FUl(12);
    for (u16 i = 0; i < 6; i++) self->states.ids[i] = 0xffff;
    for (u16 i = 0; i < 6; i++) self->states.ids[lbl_1_data_E398[i].id] = i;
    self->index = lbl_1_bss_4B00;
    lbl_1_bss_4B00++;
    self->pause = object->data->values[0];
    self->delay = object->data->values[1];
    self->maxScale = object->data->values[2];
    if (self->delay == 0) self->delay = object->data->values[1];
    if (ZERO == self->maxScale) self->maxScale = 3.0f + (float)(lbl_1_bss_4B00 % 3);
    if (SINGLE_SCREEN) self->effect = createEffect("rk_flamePoleFoot");
    else self->effect = createEffect("rk_flamePoleFootS");
    const Vector3f* place; const Vector3f* scale;
    FlamePole* flame = (FlamePole*)__nw__FUl(0xc0);
    if (flame) {
        place = &self->position;
        scale = &self->scale;
        flame = fn_1_16DECC(flame, *place, self->getRotation(), *scale);
    }
    self->flame = flame;
    flame->v20();
    short size = self->mapObject->data->values[2];
    self->radius = 245.0f * 245.0f * (float)size * (float)size;
    return self;
}

/* getMatrixRotation__FRCQ23EGG9Matrix34f */
extern "C" Vector3f getMatrixRotation__FRCQ23EGG9Matrix34f(const Matrix34* matrix) { Vector3f angles; calcRPY__Q23EGG9Matrix34fCFv(matrix, &angles); return angles; }
/* __dt__Q26GeoObj12ObjExternKclFv, ObjExternKcl destructor */
extern "C" void* __dt__Q26GeoObj12ObjExternKclFv(void* self, int flag) { if (self && flag > 0) __dl__FPv(self); return self; }
/* __dt__Q26GeoObj11ObjDrivableFv, ObjDrivable destructor */
extern "C" void* __dt__Q26GeoObj11ObjDrivableFv(void* self, int flag) { if (self && flag > 0) __dl__FPv(self); return self; }
/* fn_1_16E7C8, state manager destructor */
extern "C" StateManager* fn_1_16E7C8(StateManager* self, int flag) {
    if (self) {
        self->vtable = lbl_1_data_E628;
        __dla__FPv(self->ids);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}
inline void resetSettings() { swayHeight = 50.0f; swayPeriod = 30.0f; cycleLength = 540; burnShare = ONE; textureLength = 200; textureRate = ONE; }
/* ObjFlamePole_destroy, ObjFlamePole destructor */
extern "C" ObjFlamePole* ObjFlamePole_destroy(ObjFlamePole* self, int flag) {
    if (self) {
        lbl_1_bss_4B00 = 0;
        resetSettings();
        if (&self->states) {
            self->states.vtable = lbl_1_data_E628;
            __dla__FPv(self->states.ids);
        }
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}
/* where a flame of this size starts to be under the ground */
inline float topBelow(float ground, float scale, float height) { return ground - height * scale; }
/* ObjFlamePole_onStart, ObjFlamePole init */
extern "C" void ObjFlamePole_onStart(ObjFlamePole* self) {
    self->states.next = 0;
    self->time = 0;
    self->hidden = false;
    float total = 7.0f;
    float rest = total - burnShare;
    self->durations[0] = 0.3f * (cycleLength * rest) / total;
    self->durations[1] = 0.1f * (cycleLength * rest) / total;
    self->durations[2] = cycleLength * burnShare / total;
    self->durations[3] = 0.2f * (cycleLength * rest) / total;
    self->durations[4] = 0.4f * (cycleLength * rest) / total;
    self->durations[5] = self->pause;
    self->starts[0] = 0;
    for (int i = 1; i < 6; i++) self->starts[i] = self->starts[i - 1] + self->durations[i - 1];
    self->scaleRate = (self->maxScale - ONE) / self->durations[0];
    textureRate = 100.0f / textureLength;
    self->maxHeight = self->flame->height * self->maxScale;
    self->fallSpeed = (300.0f + self->maxHeight) / self->durations[3];
    self->flame->setActive(false);
    self->flame->setHeight(topBelow(self->position.y, self->maxScale, self->flame->height));
    play__11AnmDirectorFUsff(self->model->animation, 0, ZERO, ONE);
    self->textureFrames = getActive__11AnmDirectorCF7AnmType(self->model->animation, 2)->getFrame();
    getActive__11AnmDirectorCF7AnmType(self->model->animation, 2)->setFrame(ZERO);
    linkSound__6ObjectFUs(self, 0);
}

inline bool ObjFlamePole::isHidden() { bool r = false; ClipInfo* clip = getClipInfo(); if ((~clip->flags & 0x01010101) == 0 && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) r = true; return r; }
extern "C" void fn_1_16F304(ObjFlamePole* self) __attribute__((never_inline));
extern "C" void fn_1_16F530(ObjFlamePole* self) __attribute__((never_inline));
inline void updateStates(StateManager* self) {
    const StateFunctions* entry;
    if (self->next >= 0) {
        self->state = self->next;
        self->next = -1;
        self->frame = 0;
        entry = &self->entries[self->ids[self->state]];
        if (entry->enter) (self->owner->*(entry->enter))();
    } else {
        self->frame++;
        entry = &self->entries[self->ids[self->state]];
    }
    if (entry->calc) (self->owner->*(entry->calc))();
}
inline void updateSizes(ObjFlamePole* self) {
    self->setScale(self->getScale(0));
    self->flame->setHeight(self->height + (self->position.y - self->maxHeight));
    self->flame->setScale(self->maxScale);
}
inline void updateTexture(ObjFlamePole* self) {
    int time = self->time; int elapsed = time - self->starts[3]; int half = self->durations[3] / 2;
    if (elapsed >= half) {
        float frame = self->textureFrames - textureRate * (float)(elapsed - half);
        if (frame < ZERO) frame = ZERO;
        getActive__11AnmDirectorCF7AnmType(self->model->animation, 2)->setFrame(frame);
    } else if (time >= 0) {
        float frame = textureRate * (float)time;
        if (frame > self->textureFrames) frame = self->textureFrames;
        getActive__11AnmDirectorCF7AnmType(self->model->animation, 2)->setFrame(frame);
    }
}
inline void updateHidden(ObjFlamePole* self) {
    bool hidden = self->isHidden();
    self->hidden = hidden;
    self->flame->hidden = hidden;
}
/* ObjFlamePole_onUpdate, ObjFlamePole calc */
extern "C" void ObjFlamePole_onUpdate(ObjFlamePole* self) {
    if (System::RaceManager::spInstance->timer < self->delay) return;
    fn_1_16F304(self);
    updateStates(&self->states);
    updateSizes(self);
    updateHidden(self);
    fn_1_16F530(self);
    updateTexture(self);
}
/* ObjFlamePole_updateModelMatrix, ObjFlamePole updateModelMatrix */
extern "C" void ObjFlamePole_updateModelMatrix(ObjFlamePole* self) {
    float z = self->position.z;
    float low = self->position.y;
    float y = 5.0f + low;
    float x = self->position.x;
    Vector3f place;
    place.x = x; place.y = y; place.z = z;
    double matrix[6];
    makeIdentity__Q23EGG9Matrix34fFv(matrix);
    makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(matrix, place);
    int i;
    char* holder = (char*)self->model;
    for (i = 0; i < 2; i++, holder += 4) {
        void* scene = *((ModelHolder*)holder)->scenes[0];
        if (scene) SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(scene, 0, matrix);
    }
}

/* fn_1_16EF28, waiting */
extern "C" void fn_1_16EF28(ObjFlamePole* self) {
    self->height = ZERO;
    startSoundLimited__6ObjectFUlf(self, 0x1d9, ZERO);
}
extern "C" void fn_1_16EF3C(ObjFlamePole*) {}
/* ObjFlamePole_calcOtherEntityDistance, eruption starts */
extern "C" void ObjFlamePole_calcOtherEntityDistance(ObjFlamePole* self) {
    FlamePole* flame = self->flame;
    play__11AnmDirectorFUsff(flame->model->animation, 0, ZERO, ONE);
    play__11AnmDirectorFUsff(flame->model->animation, 1, ZERO, ONE);
    self->flame->setActive(true);
    self->height = ZERO;
    float roots[2];
    roots[0] = -1.0f;
    roots[1] = -1.0f;
    int length = self->durations[1];
    SolveEquation2__Q24nw4r4mathFPffff(roots, length * length, -4.0f * self->maxHeight * length, 4.0f * self->maxHeight * self->maxHeight);
    float speed = -1.0f;
    for (int i = 0; i < 2; i++) {
        if (roots[i] <= ZERO) roots[i] = -1.0f; else speed = roots[i];
    }
    self->speed = speed;
    self->acceleration = self->speed * self->speed / (2.0f * self->maxHeight);
    startSoundLimited__6ObjectFUlf(self, 0x1da, ZERO);
}
/* fn_1_16F0D0, eruption */
extern "C" void fn_1_16F0D0(ObjFlamePole* self) {
    int elapsed = self->time - self->starts[1];
    self->height = self->speed * elapsed - (float)elapsed * (0.5f * self->acceleration * elapsed);
    if (self->height > self->maxHeight) self->height = self->maxHeight;
    holdSoundLimited__6ObjectFUlf(self, 0x1db, self->height / self->maxHeight);
}
/* fn_1_16F184, burning starts */
extern "C" void fn_1_16F184(ObjFlamePole* self) { self->endHeight = self->maxHeight; }
/* fn_1_16F190, burning */
extern "C" void fn_1_16F190(ObjFlamePole* self) {
    int elapsed = self->time - self->starts[2];
    float angle = 360.0f * (float)elapsed / swayPeriod;
    self->height = self->endHeight + swayHeight * SinFIdx__Q24nw4r4mathFf(0.7111111f * angle);
    holdSoundLimited__6ObjectFUlf(self, 0x1db, self->height / self->maxHeight);
}
/* fn_1_16F238, going out starts */
extern "C" void fn_1_16F238(ObjFlamePole* self) {
    self->endHeight = self->height;
    startSoundLimited__6ObjectFUlf(self, 0x1dc, ZERO);
}
/* fn_1_16F250, going out */
extern "C" void fn_1_16F250(ObjFlamePole* self) {
    int elapsed = self->time - self->starts[3];
    self->height = self->endHeight - self->fallSpeed * elapsed;
}
/* fn_1_16F29C, out */
extern "C" void fn_1_16F29C(ObjFlamePole* self) { self->flame->setActive(false); }
extern "C" void fn_1_16F2F8(ObjFlamePole*) {}
extern "C" void fn_1_16F2FC(ObjFlamePole*) {}
extern "C" void fn_1_16F300(ObjFlamePole*) {}
/* fn_1_16F304, choose the state for the current time */
extern "C" void fn_1_16F304(ObjFlamePole* self) {
    self->time = System::RaceManager::spInstance->timer - self->delay;
    self->time %= self->pause + cycleLength;
    int time = self->time;
    if (time >= self->starts[5]) self->changeState(5);
    else if (time >= self->starts[4]) self->changeState(4);
    else if (time >= self->starts[3]) self->changeState(3);
    else if (time >= self->starts[2]) self->changeState(2);
    else if (time >= self->starts[1]) self->changeState(1);
    else if (time >= self->starts[0]) self->changeState(0);
}
/* fn_1_16F414 */
extern "C" void fn_1_16F414(ObjFlamePole* self) { updateSizes(self); }
extern "C" void fn_1_16F4B0(ObjFlamePole*) {}
/* fn_1_16F4B4 */
extern "C" void fn_1_16F4B4(ObjFlamePole* self) { updateHidden(self); }
/* fn_1_16F530 */
extern "C" void fn_1_16F530(ObjFlamePole* self) {
    bool hidden = self->isHidden();
    bool active = self->isActive(); bool stopped = !active;
    if (active && !hidden) {
        self->effect->enable();
        self->effect->setPosition(self->position);
        self->effect->setScale(self->scale.y);
    }
    if (stopped || hidden) self->effect->disable();
    if (self->effect->isPlaying()) self->effect->update();
}
/* fn_1_16F6D8 */
extern "C" void fn_1_16F6D8(ObjFlamePole* self) { updateTexture(self); }
/* ObjFlamePole_getTransformationMatrix, ObjFlamePole getMatrix */
extern "C" const Matrix34* ObjFlamePole_getTransformationMatrix(ObjFlamePole* self) {
    updateMatrix__6ObjectFv(self);
    for (int i = 0; i < 12; i++) self->colTransform.m[i] = self->transform.m[i];
    updateMatrix__6ObjectFv(self);
    return &self->transform;
}
/* fn_1_16F89C, ObjFlamePole getScale */
extern "C" float fn_1_16F89C(ObjFlamePole* self, int offset) {
    int now = System::RaceManager::spInstance->timer - offset;
    float scale = ONE;
    if (now >= self->delay) {
        int time = now - self->delay;
        time %= self->pause + cycleLength;
        if (time >= self->starts[5]) return scale;
        if (time >= self->starts[4]) {
            int half = self->durations[3] / 2;
            scale = self->maxScale - self->scaleRate * (float)half - self->scaleRate * (float)(time - self->starts[4]);
            if (scale < ONE) scale = ONE;
        } else if (time >= self->starts[3]) {
            int half = self->durations[3] / 2;
            int elapsed = time - self->starts[3];
            if (elapsed > half) scale = self->maxScale - self->scaleRate * (float)(elapsed - half);
            else scale = self->maxScale;
        } else if (time >= self->starts[2]) {
            scale = self->maxScale;
        } else if (time >= self->starts[1]) {
            scale = self->maxScale;
        } else if (time >= 0) {
            scale += self->scaleRate * (float)time;
            if (scale > self->maxScale) scale = self->maxScale;
        }
    }
    return scale;
}
/* fn_1_16FA40, calcOtherEntityDistance */
extern "C" void fn_1_16FA40(ObjFlamePole*, DrivableColInfo* info, const Vector3f& position) {
    info->position.x = position.x;
    info->position.y = position.y;
    info->position.z = position.z;
    info->flags |= 0x40;
}
/* ObjFlamePole_updateOtherEntityPosWithRot, updateOtherEntityPosWithRot */
extern "C" void ObjFlamePole_updateOtherEntityPosWithRot(ObjFlamePole*, DrivableColInfo* info, Vector3f& out) {
    if (info->flags >> 16 == 1) {
        out.x = info->position.x; out.y = info->position.y; out.z = info->position.z;
        out.y -= 3.0f;
        info->position.x = out.x; info->position.y = out.y; info->position.z = out.z;
    } else {
        out.x = info->position.x; out.y = info->position.y; out.z = info->position.z;
    }
}
struct Components { float x, y, z; };
/* ObjFlamePole_isCollidingNoTriangleCheckImpl, ObjFlamePole checkSphereFullPush */
extern "C" int ObjFlamePole_isCollidingNoTriangleCheckImpl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* maskOut, float radius, int time) {
    DrivableColInfo* drivable = info->drivable;
    self->updateCollisionMatrix(time);
    self->updateCollisionScale(time);
    float scale = self->getScale(time);
    if (drivable) {
        u32 locked = drivable->flags & 0x100;
        bool mine = false;
        if (locked && drivable->object == self) mine = true;
        if (!mine && !locked) {
            if (checkSphereFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) {
                if (*maskOut) findClosestCollisionEntry__5FieldFPUlUl(maskOut, 0xffffffff);
                set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(drivable, self, 1, closestCollisionEntry__5Field->distance);
                return 1;
            }
            if (*maskOut & 0x20e80fff) {
                Vector3f delta = VEC3_sub(position, self->position);
                if (delta.x * delta.x + delta.z * delta.z < self->radius) {
                    if (*maskOut) findClosestCollisionEntry__5FieldFPUlUl(maskOut, 0xffffffff);
                    set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(drivable, self, 0, closestCollisionEntry__5Field->distance);
                }
                return 0;
            }
        } else {
            bool held = false;
            if (locked && drivable->object == self) held = true;
            if (held) {
                if (0.99f * (float)self->mapObject->data->values[2] <= scale) drivable->flags |= 2;
                if (drivable->flags >> 16 == 0) {
                    if (checkSphereFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) drivable->flags = (drivable->flags & 0xffff) | 0x10000;
                } else if (checkSphereFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) {
                    info->calcOffset();
                    Components offset = *(Components*)&info->offset;
                    Components place = *(Components*)&drivable->position;
                    place.y += offset.y;
                    drivable->position.x = place.x;
                    drivable->position.y = place.y;
                    drivable->position.z = place.z;
                } else {
                    drivable->flags &= 0xffff;
                }
            }
        }
        return 0;
    }
    int hit = checkSphereFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius);
    if (hit && 2.0f < scale) setCurrentColTrickable__5FieldFPUlUl(maskOut, 1);
    return hit;
}
/* fn_1_16FE64, ObjFlamePole checkSphereCachedFullPush */
extern "C" int fn_1_16FE64(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* maskOut, float radius, int time) {
    DrivableColInfo* drivable = info->drivable;
    self->updateCollisionMatrix(time);
    self->updateCollisionScale(time);
    float scale = self->getScale(time);
    if (drivable) {
        u32 locked = drivable->flags & 0x100;
        bool mine = false;
        if (locked && drivable->object == self) mine = true;
        if (!mine && !locked) {
            if (checkSphereCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) {
                if (*maskOut) findClosestCollisionEntry__5FieldFPUlUl(maskOut, 0xffffffff);
                set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(drivable, self, 1, closestCollisionEntry__5Field->distance);
                return 1;
            }
            if (*maskOut & 0x20e80fff) {
                Vector3f delta = VEC3_sub(position, self->position);
                if (delta.x * delta.x + delta.z * delta.z < self->radius) {
                    if (*maskOut) findClosestCollisionEntry__5FieldFPUlUl(maskOut, 0xffffffff);
                    set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(drivable, self, 0, closestCollisionEntry__5Field->distance);
                }
                return 0;
            }
        } else {
            bool held = false;
            if (locked && drivable->object == self) held = true;
            if (held) {
                if (0.99f * (float)self->mapObject->data->values[2] <= scale) drivable->flags |= 2;
                if (drivable->flags >> 16 == 0) {
                    if (checkSphereCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) drivable->flags = (drivable->flags & 0xffff) | 0x10000;
                } else if (checkSphereCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius)) {
                    info->calcOffset();
                    Components offset = *(Components*)&info->offset;
                    Components place = *(Components*)&drivable->position;
                    place.y += offset.y;
                    drivable->position.x = place.x;
                    drivable->position.y = place.y;
                    drivable->position.z = place.z;
                } else {
                    drivable->flags &= 0xffff;
                }
            }
        }
        return 0;
    }
    int hit = checkSphereCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, maskOut, radius);
    if (hit && 2.0f < scale) setCurrentColTrickable__5FieldFPUlUl(maskOut, 1);
    return hit;
}

/* Everything below is inline code from the headers of the base classes. */
/* __dt__12ObjEggEffectFv, effect destructor */
extern "C" void* __dt__12ObjEggEffectFv(void* self, int flag) { if (self) { __dt__Q23EGG6EffectFv(self, 0); if (flag > 0) __dl__FPv(self); } return self; }
extern "C" int usesShadowMatrix__6ObjectFv() { return 0; }
extern "C" int isMat1Shp1__6ObjectFv() { return 0; }
extern "C" int hasRandomAnimations__6ObjectFv() { return 1; }
/* getEntity__6ObjectCFv, Object getEntity */
extern "C" void* getEntity__6ObjectCFv(Object* self) { return *(void**)(self->padC + 0x18); }
extern "C" int vf84__6ObjectFv() { return 0; }
extern "C" int getShadowListIdx__6ObjectFv() { return 0; }
struct Scalable { virtual void v8(); virtual void vC(); virtual void v10(); virtual void setScale(const Vector3f&); };
struct ObjectModels { char pad[8]; Scalable* model; Scalable* lowModel; Scalable* shadow; char pad14[0x28]; Vector3f scale; char pad48[0x44]; const char* lowModelName; u8 hasLowModel; };
/* updateShadowScale__6ObjectFv, Object updateShadowScale. The compiler adds a second blr, listed in the symbols as fn_1_1702A4. */
extern "C" void updateShadowScale__6ObjectFv(ObjectModels* self) { if (self->shadow == 0) return; self->shadow->setScale(self->scale); }
/* updateModelScale__6ObjectFv, Object updateModelScale */
extern "C" void updateModelScale__6ObjectFv(ObjectModels* self) {
    if (self->model) self->model->setScale(self->scale);
    if (self->hasLowModel) self->lowModel->setScale(self->scale);
}
/* getShadowModelName__6ObjectCFv, Object getShadowModelName */
extern "C" const char* getShadowModelName__6ObjectCFv(Object* self) { return *(const char**)(self->padC + 0x1c); }
/* getLowModelName__6ObjectCFv, Object getLowModelName */
extern "C" const char* getLowModelName__6ObjectCFv(ObjectModels* self) { return self->lowModelName; }
/* Object getSubFileName, getBrresName and getName */
extern "C" const char* getSubFileName__6ObjectCFv(Object* self) { return spInstance__13MapObjManager->flow->getEntry(self->getId())->assets; }
extern "C" const char* getBrresName__6ObjectCFv(Object* self) { return spInstance__13MapObjManager->flow->getEntry(self->getId())->assets; }
extern "C" const char* getName__6ObjectCFv(Object* self) { return spInstance__13MapObjManager->flow->getEntry(self->getId())->name; }
extern "C" void vf18__6ObjectFv() {}
extern "C" void drawDebug__6ObjectFv() {}
extern "C" int getDrawPriority__Q26GeoObj11ObjDrivableCFv() { return 7; }
/* narrowScopeLocal__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3ffUlUl, narrowScopeLocal */
extern "C" void narrowScopeLocal__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3ffUlUl(ObjFlamePole* self, const Vector3f& position, u32 mask, bool big, float radius) {
    narrowScopeLocal__Q25Field13ObjColManagerFRCQ23EGG8Vector3fUlfUl(self->colManager, position, mask, radius, big);
}
extern "C" bool checkSphereCachedPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabled(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionMatrix(time);
        self->updateCollisionScale(time);
        res = false;
        if (checkSphereCachedPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    }
    return res;
}
extern "C" bool isEnabled__Q26GeoObj12ObjExternKclFUlPUl() {
    return true;
}
extern "C" bool onHit__Q26GeoObj12ObjExternKclFUlPUl() {
    return true;
}
extern "C" bool checkSphereCachedPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabledPush(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionMatrix(time);
        self->updateCollisionScale(time);
        res = false;
        if (checkSphereCachedPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHitPush(mask, attribute))
                res = true;
        }
    }
    return res;
}
extern "C" bool isEnabledPush__Q26GeoObj12ObjExternKclFUlPUl() {
    return true;
}
extern "C" bool onHitPush__Q26GeoObj12ObjExternKclFUlPUl() {
    return true;
}
extern "C" bool checkSphereCachedFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabled(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionMatrix(time);
        self->updateCollisionScale(time);
        res = false;
        if (checkSphereCachedFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    }
    return res;
}
extern "C" bool checkSphereCachedFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute, u32 time, float radius) {
    return self->checkSphereCachedFullPush(position, previous, mask, info, attribute, radius, time);
}
extern "C" bool checkPointCachedPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute) {
    bool res;
    if (self->isEnabled(mask, attribute)) {
        res = false;
        res = false;
        if (checkPointCachedPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(self->colManager, position, previous, mask, info, attribute)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    } else {
        res = false;
    }
    return res;
}
extern "C" bool checkPointCachedPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute) {
    bool res;
    if (self->isEnabledPush(mask, attribute)) {
        res = false;
        res = false;
        if (checkPointCachedPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(self->colManager, position, previous, mask, info, attribute)) {
            if (self->onHitPush(mask, attribute))
                res = true;
        }
    } else {
        res = false;
    }
    return res;
}
extern "C" bool checkPointCachedFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute) {
    bool res;
    if (self->isEnabled(mask, attribute)) {
        res = false;
        res = false;
        if (checkPointCachedFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(self->colManager, position, previous, mask, info, attribute)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    } else {
        res = false;
    }
    return res;
}
extern "C" bool checkPointCachedFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute) {
    bool res;
    if (self->isEnabledPush(mask, attribute)) {
        res = false;
        res = false;
        if (checkPointCachedFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(self->colManager, position, previous, mask, info, attribute)) {
            if (self->onHitPush(mask, attribute))
                res = true;
        }
    } else {
        res = false;
    }
    return res;
}
extern "C" bool checkSpherePartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabled(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionScale(time);
        self->updateCollisionMatrix(time);
        res = false;
        if (checkSpherePartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    }
    return res;
}
extern "C" bool checkSpherePartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabledPush(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionScale(time);
        self->updateCollisionMatrix(time);
        res = false;
        if (checkSpherePartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHitPush(mask, attribute))
                res = true;
        }
    }
    return res;
}
extern "C" bool checkSphereFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute, u32 time, float radius) {
    bool res;
    if (!self->isEnabled(mask, attribute)) {
        res = false;
    } else {
        self->updateCollisionScale(time);
        self->updateCollisionMatrix(time);
        res = false;
        if (checkSphereFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlf(self->colManager, position, previous, mask, info, attribute, radius)) {
            if (self->onHit(mask, attribute))
                res = true;
        }
    }
    return res;
}
/* checkSphereFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl, checkSphereFullPush */
extern "C" void checkSphereFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute, u32 time, float radius) {
    self->checkSphereFullPush(position, previous, mask, info, attribute, radius, time);
}
/* checkPointPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, checkPointPartial */
extern "C" bool checkPointPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute) {
    if (self->isEnabled(mask, attribute)) {
        return checkPointPartial__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(self->colManager, position, previous, mask, info, attribute) && self->onHit(mask, attribute);
    }
    return false;
}
/* checkPointPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, checkPointPartialPush */
extern "C" bool checkPointPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute) {
    if (self->isEnabledPush(mask, attribute)) {
        return checkPointPartialPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(self->colManager, position, previous, mask, info, attribute) && self->onHitPush(mask, attribute);
    }
    return false;
}
/* checkPointFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, checkPointFull */
extern "C" bool checkPointFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute) {
    if (self->isEnabled(mask, attribute)) {
        return checkPointFull__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(self->colManager, position, previous, mask, info, attribute) && self->onHit(mask, attribute);
    }
    return false;
}
/* checkPointFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, checkPointFullPush */
extern "C" bool checkPointFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute) {
    if (self->isEnabledPush(mask, attribute)) {
        return checkPointFullPush__Q25Field13ObjColManagerFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(self->colManager, position, previous, mask, info, attribute) && self->onHitPush(mask, attribute);
    }
    return false;
}
/* updateOtherEntityPos__Q26GeoObj12ObjExternKclFPQ25Field15DrivableColInfoRQ23EGG8Vector3f, updateOtherEntityPos */
extern "C" void updateOtherEntityPos__Q26GeoObj12ObjExternKclFPQ25Field15DrivableColInfoRQ23EGG8Vector3f(ObjFlamePole* self, const DrivableColInfo* info, Vector3f& out) { out = Vec3_add(info->position, self->position); }
/* calcOtherEntityDistance__Q26GeoObj12ObjExternKclCFPQ25Field15DrivableColInfo, setDistanceCalcBit */
extern "C" void calcOtherEntityDistance__Q26GeoObj12ObjExternKclCFPQ25Field15DrivableColInfo(ObjFlamePole*, DrivableColInfo* info) { info->flags |= 0x20; }
/* getMoveRange__Q26GeoObj12ObjExternKclFv, getMoveRange */
extern "C" float getMoveRange__Q26GeoObj12ObjExternKclFv() { return ZERO; }
/* getPosition__Q26GeoObj12ObjExternKclFv, getPosition */
extern "C" Vector3f* getPosition__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self) { return &self->colPosition; }
/* setVelocity__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3f, setVelocity */
extern "C" void setVelocity__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3f(ObjFlamePole* self, const Vector3f& velocity) { self->velocity = velocity; self->colManager->velocity = velocity; }
/* updateCurrentCollisionScale__Q26GeoObj12ObjExternKclFv, updateCurrentCollisionScale */
extern "C" void updateCurrentCollisionScale__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self) { self->updateCollisionScale(0); }
/* updateCollision__Q26GeoObj12ObjExternKclFv, updateCollision */
extern "C" void updateCollision__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self) { self->updateCollisionMatrix(0); }
extern "C" u32 ObjFlamePole_vf__0x11c() { return 0x20e80fff; }
extern "C" float ObjFlamePole_vf_0x108() { return 100.0f; }
extern "C" int ObjFlamePole_areItemsAllowed() { return 1; }
/* ObjFlamePole_getCollisionDiameter, getCollisionDiameter */
extern "C" float ObjFlamePole_getCollisionDiameter(ObjFlamePole* self) { return 245.0f * self->mapObject->data->values[2]; }
/* ObjFlamePole_loadAnimations, ObjFlamePole loadAnimations */
extern "C" void ObjFlamePole_loadAnimations(Object* self) { loadPoleAnimation(self); }
extern "C" int fn_1_1711D4() { return 1; }
extern "C" int ObjFlamePole_getPropertiesBitfield() { return 1; }

/* getPosition__6ObjectFv, Object getPosition */
extern "C" Vector3f* getPosition__6ObjectFv(Object* self) { return &self->position; }
inline float product(float a, float b) { return a * b; }
/* getCollisionDiameter__16ObjectCollidableCFv, ObjectCollidable getCollisionDiameter */
extern "C" float getCollisionDiameter__16ObjectCollidableCFv(Object* self) {
    float depth = product(self->scale.z, spInstance__13MapObjManager->flow->getEntry(self->getId())->values[7]);
    float width = product(self->scale.x, spInstance__13MapObjManager->flow->getEntry(self->getId())->values[5]);
    return width > depth ? width : depth;
}
/* getSolidityCenter__16ObjectCollidableCFv, getSolidityCenter */
extern "C" Vector3f getSolidityCenter__16ObjectCollidableCFv() { return lbl_802A4100; }
/* initEntity__16ObjectCollidableFf, initEntity */
extern "C" void initEntity__16ObjectCollidableFf(Object* self, float height) { self->registerEntity(self->getCollisionDiameter(height), height); }
extern "C" int isSolid__16ObjectCollidableCFv() { return 0; }
/* getCollisionTranslation__16ObjectCollidableCFv, getCollisionTranslation */
extern "C" const Vector3f* getCollisionTranslation__16ObjectCollidableCFv() { return &lbl_802A4100; }
/* checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, checkCollision */
extern "C" u32 checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f(Object* self, void* other, void* distance) {
    void* collision = self->getCollision(other, distance);
    return check__Q25Field19ObjectCollisionBaseFRQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f(other, collision, distance);
}
extern "C" int onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f(int, int, int reaction) { return reaction; }
extern "C" int onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f(int, int, int reaction) { return reaction; }
extern "C" int getDrawPriority__16ObjectCollidableCFv() { return 12; }
/* ObjFlamePoleEff_loadAnimations, FlamePole loadAnimations */
extern "C" void ObjFlamePoleEff_loadAnimations(void* self) { loadFlameAnimations2(self); }
extern "C" int ObjFlamePoleEff_vf_0xec() { return 2; }
/* ObjFlamePoleEff_getBrresName, getBrresName */
extern "C" const char* ObjFlamePoleEff_getBrresName() { return lbl_1_data_E734; }
extern "C" int ObjFlamePoleEff_getPropertiesBitfield() { return 1; }

/* the six states: waiting, erupting, burning, going out, out, paused */
StateEntry lbl_1_data_E398[6] = {
    {0, 0, {0, -1, (void*)fn_1_16EF28}, {0, -1, (void*)fn_1_16EF3C}}, {1, 0, {0, -1, (void*)ObjFlamePole_calcOtherEntityDistance}, {0, -1, (void*)fn_1_16F0D0}},
    {2, 0, {0, -1, (void*)fn_1_16F184}, {0, -1, (void*)fn_1_16F190}}, {3, 0, {0, -1, (void*)fn_1_16F238}, {0, -1, (void*)fn_1_16F250}},
    {4, 0, {0, -1, (void*)fn_1_16F29C}, {0, -1, (void*)fn_1_16F2F8}}, {5, 0, {0, -1, (void*)fn_1_16F2FC}, {0, -1, (void*)fn_1_16F300}},
};

/* virtual functions */
extern "C" {
void* __dt__12ObjEggEffectFv(void* self, int flag); void create__Q23EGG6EffectFv(); void Effect_fade(); void Effect_followFade();
void Effect_kill(); void Effect_setDisableCalc(); void Effect_setDisableDraw(); void Effect_setDisableCalcDraw();
void Effect_setLife(); void Effect_setEmitRatio(); void Effect_setEmitInterval(); void Effect_setEmitEmitDiv();
void Effect_setPowerRadiationDir(); void Effect_setPowerSpecDir(); void Effect_setPowerSpecDirAddBase(); void Effect_setSpecDir();
void Effect_setSpecDirAddBase(); void Effect_setVelocity(); void Effect_setColor(); void Effect_setParticleSize();
void Effect_setParticleScale(); void Effect_setExpParticleManagerRotate(); void Effect_setParticleRotate(); void Effect_setLocalScle();
void Effect_setDynamicsScale(); void setScale__Q23EGG6EffectFf(); void setScale__Q23EGG6EffectFRCQ23EGG8Vector3f(); void setPos__Q23EGG6EffectFRCQ23EGG8Vector3f();
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(); void Effect_setAnimStop(); void calc__Q23EGG6EffectFv(); void Effect_reset();
void* __vt__12ObjEggEffect[] = {
    0, 0, (void*)__dt__12ObjEggEffectFv, (void*)create__Q23EGG6EffectFv,
    (void*)Effect_fade, (void*)Effect_followFade, (void*)Effect_kill, (void*)Effect_setDisableCalc,
    (void*)Effect_setDisableDraw, (void*)Effect_setDisableCalcDraw, (void*)Effect_setLife, (void*)Effect_setEmitRatio,
    (void*)Effect_setEmitInterval, (void*)Effect_setEmitEmitDiv, (void*)Effect_setPowerRadiationDir, (void*)Effect_setPowerSpecDir,
    (void*)Effect_setPowerSpecDirAddBase, (void*)Effect_setSpecDir, (void*)Effect_setSpecDirAddBase, (void*)Effect_setVelocity,
    (void*)Effect_setColor, (void*)Effect_setParticleSize, (void*)Effect_setParticleScale, (void*)Effect_setExpParticleManagerRotate,
    (void*)Effect_setParticleRotate, (void*)Effect_setLocalScle, (void*)Effect_setDynamicsScale, (void*)setScale__Q23EGG6EffectFf,
    (void*)setScale__Q23EGG6EffectFRCQ23EGG8Vector3f, (void*)setPos__Q23EGG6EffectFRCQ23EGG8Vector3f, (void*)setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f, (void*)Effect_setAnimStop,
    (void*)calc__Q23EGG6EffectFv, (void*)Effect_reset,
};
}

extern "C" {
ObjFlamePole* ObjFlamePole_destroy(ObjFlamePole* self, int flag); void ObjFlamePole_onStart(ObjFlamePole* self); void drawDebug__6ObjectFv(); void ObjFlamePole_onUpdate(ObjFlamePole* self);
void vf18__6ObjectFv(); void updateModel__Q26GeoObj11ObjDrivableFv(); void init__Q26GeoObj11ObjDrivableFv(); void getId__6ObjectCFv();
int ObjFlamePole_getPropertiesBitfield(); void getClipInfo__6ObjectCFv(); 
const char* getLowModelName__6ObjectCFv(ObjectModels* self); const char* getShadowModelName__6ObjectCFv(Object* self); void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light(); void loadGraphics__6ObjectFP5Light(); void loadShadow__6ObjectFv(); void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv(); void ObjFlamePole_loadAnimations(Object* self); void loadCollision__Q26GeoObj12ObjExternKclFv(); void loadRoute__6ObjectFv();
void setVisible__6ObjectFb(); void ObjFlamePole_updateModelMatrix(ObjFlamePole* self); void updateShadow__6ObjectFv(); void updateCollision__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self); 
void updateModelScale__6ObjectFv(ObjectModels* self); void updateShadowScale__6ObjectFv(ObjectModels* self); 
void resizeEntity__6ObjectFff(); void removeEntity__6ObjectFv(); void disableCollision__6ObjectFv(); void enableCollision__6ObjectFv();
void* getEntity__6ObjectCFv(Object* self); Vector3f* getPosition__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self); float ObjFlamePole_getCollisionDiameter(ObjFlamePole* self); 
void updateCurrentCollisionScale__Q26GeoObj12ObjExternKclFv(ObjFlamePole* self); 
void initCollision__Q26GeoObj12ObjExternKclFv(); void registerBoxColUnit__Q26GeoObj11ObjDrivableFf(); bool checkPointPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute); bool checkPointPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, ColInfoPartial* info, u32* attribute); 
bool checkPointFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute); bool checkPointFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute); 
void checkSphereFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* attribute, u32 time, float radius); void narrowScopeLocal__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3ffUlUl(ObjFlamePole* self, const Vector3f& position, u32 mask, bool big, float radius); 

int ObjFlamePole_areItemsAllowed();
float ObjFlamePole_vf_0x108(); void calcOtherEntityDistance__Q26GeoObj12ObjExternKclCFPQ25Field15DrivableColInfo(ObjFlamePole*, DrivableColInfo* info); void fn_1_16FA40(ObjFlamePole*, DrivableColInfo* info, const Vector3f& position); void updateOtherEntityPos__Q26GeoObj12ObjExternKclFPQ25Field15DrivableColInfoRQ23EGG8Vector3f(ObjFlamePole* self, const DrivableColInfo* info, Vector3f& out); 
void ObjFlamePole_updateOtherEntityPosWithRot(ObjFlamePole*, DrivableColInfo* info, Vector3f& out); u32 ObjFlamePole_vf__0x11c(); void updateCollisionMatrix__Q26GeoObj12ObjExternKclFUl(); void updateCollisionScale__Q26GeoObj12ObjExternKclFUl();
void setVelocity__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3f(ObjFlamePole* self, const Vector3f& velocity); const Matrix34* ObjFlamePole_getTransformationMatrix(ObjFlamePole* self); float fn_1_16F89C(ObjFlamePole* self, int offset); float getMoveRange__Q26GeoObj12ObjExternKclFv(); 

int ObjFlamePole_isCollidingNoTriangleCheckImpl(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* maskOut, float radius, int time); int fn_1_16FE64(ObjFlamePole* self, const Vector3f& position, const Vector3f& previous, u32 mask, CollisionInfo* info, u32* maskOut, float radius, int time); void ObjFlamePole_destroy_thunk(); int fn_1_1711D4();
void* lbl_1_data_E4C8[] = {
    0, 0, (void*)ObjFlamePole_destroy, (void*)ObjFlamePole_onStart,
    (void*)drawDebug__6ObjectFv, (void*)ObjFlamePole_onUpdate, (void*)vf18__6ObjectFv, (void*)updateModel__Q26GeoObj11ObjDrivableFv,
    (void*)init__Q26GeoObj11ObjDrivableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjFlamePole_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv,
    (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light,
    (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)ObjFlamePole_loadAnimations,
    (void*)loadCollision__Q26GeoObj12ObjExternKclFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)ObjFlamePole_updateModelMatrix,
    (void*)updateShadow__6ObjectFv, (void*)updateCollision__Q26GeoObj12ObjExternKclFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv,
    (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__Q26GeoObj12ObjExternKclFv,
    (void*)ObjFlamePole_getCollisionDiameter, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv,
    (void*)getDrawPriority__Q26GeoObj11ObjDrivableCFv, (void*)updateCurrentCollisionScale__Q26GeoObj12ObjExternKclFv, (void*)initCollision__Q26GeoObj12ObjExternKclFv, (void*)registerBoxColUnit__Q26GeoObj11ObjDrivableFf,
    (void*)checkPointPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, (void*)checkPointFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl,
    (void*)checkSpherePartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSpherePartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl, (void*)checkSphereFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl,
    (void*)narrowScopeLocal__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3ffUlUl, (void*)checkPointCachedPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointCachedPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUl, (void*)checkPointCachedFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl,
    (void*)checkPointCachedFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUl, (void*)checkSphereCachedPartial__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereCachedPartialPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field14ColInfoPartialPUlUl, (void*)checkSphereCachedFull__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl,
    (void*)checkSphereCachedFullPush__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3fRCQ23EGG8Vector3ffUlPQ25Field7ColInfoPUlUl, (void*)ObjFlamePole_areItemsAllowed, (void*)ObjFlamePole_vf_0x108, (void*)calcOtherEntityDistance__Q26GeoObj12ObjExternKclCFPQ25Field15DrivableColInfo,
    (void*)fn_1_16FA40, (void*)updateOtherEntityPos__Q26GeoObj12ObjExternKclFPQ25Field15DrivableColInfoRQ23EGG8Vector3f, (void*)ObjFlamePole_updateOtherEntityPosWithRot, (void*)ObjFlamePole_vf__0x11c,
    (void*)updateCollisionMatrix__Q26GeoObj12ObjExternKclFUl, (void*)updateCollisionScale__Q26GeoObj12ObjExternKclFUl, (void*)setVelocity__Q26GeoObj12ObjExternKclFRCQ23EGG8Vector3f, (void*)ObjFlamePole_getTransformationMatrix,
    (void*)fn_1_16F89C, (void*)getMoveRange__Q26GeoObj12ObjExternKclFv, (void*)isEnabled__Q26GeoObj12ObjExternKclFUlPUl, (void*)onHit__Q26GeoObj12ObjExternKclFUlPUl,
    (void*)isEnabledPush__Q26GeoObj12ObjExternKclFUlPUl, (void*)onHitPush__Q26GeoObj12ObjExternKclFUlPUl, (void*)ObjFlamePole_isCollidingNoTriangleCheckImpl, (void*)fn_1_16FE64,
    0, 0, (void*)ObjFlamePole_destroy_thunk, (void*)fn_1_1711D4,
};
}

extern "C" {
StateManager* fn_1_16E7C8(StateManager* self, int flag);
void* lbl_1_data_E628[] = {
    0, 0, (void*)fn_1_16E7C8, 0,
};
}

extern "C" {
void ObjFlamePoleEff_destroy(); void ObjFlamePoleEff_onStart(FlamePole* self); void drawDebug__6ObjectFv(); void ObjFlamePoleEff_update(FlamePole* self);
void vf18__6ObjectFv(); void updateModel__6ObjectFv(); void init__16ObjectCollidableFv(); void getId__6ObjectCFv();
int ObjFlamePoleEff_getPropertiesBitfield(); void getClipInfo__6ObjectCFv(); const char* ObjFlamePoleEff_getBrresName();
void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light(); void loadGraphics__6ObjectFP5Light(); void loadShadow__6ObjectFv(); void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv(); void ObjFlamePoleEff_loadAnimations(void* self); void loadCollision__16ObjectCollidableFv(); void loadRoute__6ObjectFv();
void setVisible__6ObjectFb(); void updateModelMatrix__6ObjectFv(); void updateShadow__6ObjectFv(); void updateCollision__16ObjectCollidableFv();

void resizeEntity__6ObjectFff(); void removeEntity__6ObjectFv(); void disableCollision__6ObjectFv(); void enableCollision__6ObjectFv();
Vector3f* getPosition__6ObjectFv(Object* self); float getCollisionDiameter__16ObjectCollidableCFv(Object* self); 
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction(); void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction(); 
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy(); void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f(); u32 checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f(Object* self, void* other, void* distance); const Vector3f* getCollisionTranslation__16ObjectCollidableCFv(); 
void registerManagedObject__16ObjectCollidableFv(); void initEntity__16ObjectCollidableFf(Object* self, float height); void registerEntity__16ObjectCollidableFff();
Vector3f getSolidityCenter__16ObjectCollidableCFv(); int ObjFlamePoleEff_vf_0xec();
void* lbl_1_data_E638[] = {
    0, 0, (void*)ObjFlamePoleEff_destroy, (void*)ObjFlamePoleEff_onStart,
    (void*)drawDebug__6ObjectFv, (void*)ObjFlamePoleEff_update, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv,
    (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjFlamePoleEff_getPropertiesBitfield,
    (void*)getClipInfo__6ObjectCFv, (void*)ObjFlamePoleEff_getBrresName, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv,
    (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light,
    (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)ObjFlamePoleEff_loadAnimations,
    (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv,
    (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv,
    (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv,
    (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv,
    (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv,
    (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction,
    (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f,
    (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv,
    (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)ObjFlamePoleEff_vf_0xec,
};
}

extern "C" {
char lbl_1_data_E728[] ALIGNED = "FlamePole";
char lbl_1_data_E734[] ALIGNED = "FlamePole";
}
