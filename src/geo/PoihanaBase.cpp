

#include "geo/obj/ObjectUtil.hpp"
#include "field/CourseModel.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartMove.hpp"

using EGG::Vector3f;
using EGG::Matrix34f;
extern Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
extern "C" {
void KartAIBase_construct(void*);
void __dl__FPv(void*);
Vector3f AI_calcLinearTransfo(const Vector3f&, const Vector3f&);
Vector3f fn_1_23ACF8(const Vector3f&, const Vector3f&);
float fn_1_23AD44(const Vector3f&, const Vector3f&, Vector3f&);
float lbl_1_data_18BF0 = -0.3f;
float lbl_1_data_18BF4 = 30.0f;
}
namespace Enemy { class AIControlBase; }
namespace Util {
struct SequenceStorage {
    u8 storage[0x34];
    SequenceStorage() { KartAIBase_construct(this); }
};
template <class T> class StateSequencer;
template <> class StateSequencer<Enemy::AIControlBase> : public SequenceStorage {
public:
    virtual ~StateSequencer() {}
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
};
}

// In search mode each frame checks one kart. Tracking mode predicts its next position.
struct TargetTracker {
    TargetTracker();
    virtual ~TargetTracker();
    virtual void reset();
    virtual void update(const Vector3f&,float,float);
    virtual bool tooFar(float);
    Vector3f target;
    int mode, count, current, candidate, selected;
    float distance;
};
struct KartTracker : TargetTracker {
    KartTracker();
    virtual ~KartTracker();
    virtual void reset();
    virtual void update(const Vector3f&,float,float);
    virtual bool tooFar(float);
    bool near;
};
struct PoihanaBase : ObjectCollidable, Util::StateSequencer<Enemy::AIControlBase> {
    PoihanaBase(const System::MapdataGeoObj&, const char*);
    virtual ~PoihanaBase();
    virtual void onStart();
    virtual void update();
    virtual u32 getPropertiesBitfield();
    virtual void enterAction() = 0;
    int flags, mode;
    Vector3f up, forward;
    Matrix34f pose;
    Vector3f acceleration, velocity, drift, floorNormal;
    float height, radius;
    bool grounded;
    Vector3f translation() const {
        Vector3f result;
        result.x = pose.mtx[0][3];
        result.y = pose.mtx[1][3];
        result.z = pose.mtx[2][3];
        return result;
    }
    void translateBy(const Vector3f& delta) { translate(delta); }
    void translate(const Vector3f& delta) {
        const Vector3f& v = Vec3_add(translation(), delta);
        pose.mtx[0][3] = v.x;
        pose.mtx[1][3] = v.y;
        pose.mtx[2][3] = v.z;
    }
};

PoihanaBase::PoihanaBase(const System::MapdataGeoObj& gobj, const char* name)
    : ObjectCollidable(gobj, name), flags(0), mode(0), height(0.0f), radius(150.0f) {}
PoihanaBase::~PoihanaBase() {}
void PoihanaBase::onStart() {
    pose.makeIdentity();
    acceleration.setZero();
    velocity.setZero();
    drift.setZero();
    up.setUp();
    forward.set(0.0f, 0.0f, 1.0f);
    floorNormal.setUp();
    flags = 0;
    grounded = false;
    pose.mtx[0][3] = mPosition.x;
    pose.mtx[1][3] = mPosition.y;
    pose.mtx[2][3] = mPosition.z;
}
void PoihanaBase::update() { calc(); }
extern "C" {
Vector3f Objects_poihanaBase_GetTranslation(PoihanaBase* self) __attribute__((never_inline));
Vector3f Objects_poihanaBase_GetTranslation(PoihanaBase* self) { return self->translation(); }
Vector3f fn_1_236F70(PoihanaBase* self) __attribute__((never_inline));
Vector3f fn_1_236F70(PoihanaBase* self) {
    Vector3f position = Objects_poihanaBase_GetTranslation(self);
    return Vec3_add(position, Vec3_scale(self->floorNormal, self->height));
}
void fn_1_236FCC(PoihanaBase* self, const Vector3f& pos) {
    float z, y, x;
    x = pos.x; y = pos.y; z = pos.z;
    self->pose.mtx[0][3] = x;
    self->pose.mtx[1][3] = y;
    self->pose.mtx[2][3] = z;
}
void fn_1_236FE8(PoihanaBase* self, const Vector3f& delta) { self->translate(delta); }
void fn_1_237050(PoihanaBase* self) {
    self->mDirtyFlags |= Object::DIRTY_MATRIX;
    self->mUsesRotation = false;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            self->mTransform.mtx[row][col] = self->pose.mtx[row][col];
    float x = self->pose.mtx[0][3], y = self->pose.mtx[1][3], z = self->pose.mtx[2][3];
    self->mPosition.set(x, y, z);
}
void fn_1_2370E0(PoihanaBase* self, const Vector3f& axis, float angle) {
    Matrix34f rotation;
    rotation.setAxisRotation(axis, angle);
    PSMTXMultVec(rotation.mtx, (Vec*)&self->forward, (Vec*)&self->forward);
    PSMTXMultVec(rotation.mtx, (Vec*)&self->up, (Vec*)&self->up);
}
void fn_1_237130(PoihanaBase* self, float rate) {
    self->mModel->getAnmDirector()->getActive((AnmType)0)->setUpdateRate(rate);
}
static inline bool isSmall(const Vector3f& vec) { return vec.squaredLength() <= FLT_EPSILON; }
void fn_1_23717C(PoihanaBase* self) {
    self->up = AI_calcLinearTransfo(self->up, self->floorNormal);
    if (isSmall(self->up)) self->up.setUp();
    else self->up.normalise2();
}
void fn_1_237228(PoihanaBase* self) {
    Vector3f right = VEC3_fromCross(self->up, self->forward);
    right.normalise2();
    if (isSmall(right)) right.set(1.0f, 0.0f, 0.0f);
    Vector3f forward = VEC3_fromCross(right, self->up);
    forward.normalise2();
    for (int i = 0; i < 3; ++i) self->pose.mtx[i][0] = (&right.x)[i];
    for (int i = 0; i < 3; ++i) self->pose.mtx[i][1] = (&self->up.x)[i];
    for (int i = 0; i < 3; ++i) self->pose.mtx[i][2] = (&forward.x)[i];
}
void fn_1_2373D4(PoihanaBase* self) __attribute__((never_inline));
void fn_1_237324(PoihanaBase* self) {
    self->velocity += self->acceleration;
    self->translateBy(Vec3_add(self->velocity, self->drift));
    fn_1_2373D4(self);
}
static inline bool hasContact(float distance) { return distance > -FLT_MIN; }
static inline bool checkContact(PoihanaBase*, const Vector3f& pos, const Vector3f& last, u32 mask, Field::ColInfo* info, u32* flags, float radius, u32 start) {
    return Field::CourseModel::spInstance->checkSphereFull(pos, last, mask, info, flags, radius, start);
}
void fn_1_2373D4(PoihanaBase* self) {
    Field::ColInfo info;
    if (checkContact(self, fn_1_236F70(self), VEC_INFINITY, 0x64ebdfff, &info, lbl_1_rodata_16FAC, self->radius, 0)) {
        self->translateBy(info.tangentOff);
        if (hasContact(info.wallDist)) {
            Vector3f projection = fn_1_23ACF8(self->velocity, info.wallNrm);
            self->velocity += Vec3_scale(projection, -2.0f);
        }
        if (hasContact(info.floorDist)) {
            self->floorNormal = info.floorNrm;
            self->velocity.setZero();
            self->grounded = true;
        }
    } else self->grounded = false;
}
}

TargetTracker::TargetTracker() : mode(0), count(0), current(0), candidate(-1), selected(0), distance(0.0f) {
    count = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
}
TargetTracker::~TargetTracker() {}
void TargetTracker::reset() {
    mode = current = selected = 0;
    distance = 0.0f;
}
void TargetTracker::update(const Vector3f& pos, float range, float factor) {
    switch (mode) {
    case 1: {
        Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(current);
        Vector3f diff = VEC3_sub(kart->getPos(), pos);
        float dot = diff.dot(*playerPointers_getSpeed(kart));
        if (EGG::Mathf::sqrt(diff.squaredLength()) < range && dot < 0.0f) candidate = current;
        else candidate = -1;
        current = (current + 1) % count;
        break;
    }
    case 2: {
        Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(selected);
        Vector3f origin = kart->getPos();
        Vector3f forward;
        kart->getBodyFront(forward);
        forward.y = 0.0f;
        Vector3f diff = VEC3_sub(pos, origin);
        distance = EGG::Mathf::sqrt(diff.squaredLength());
        Vector3f projected;
        if (fn_1_23AD44(diff, forward, projected) < 0.0f) factor = 0.0f;
        projected *= factor;
        target = Vec3_add(origin, projected);
        break;
    }
    }
}
extern "C" int fn_1_237848(TargetTracker* self) {
    if (self->mode == 1) return self->candidate;
    return -1;
}
bool TargetTracker::tooFar(float range) { return mode == 2 ? distance > range : false; }
KartTracker::KartTracker() : near(false) {}
KartTracker::~KartTracker() {}
void KartTracker::reset() { TargetTracker::reset(); near = false; }
extern "C" bool fn_1_237BAC(KartTracker*, Kart::KartObject*, const Vector3f&, float) __attribute__((never_inline));
void KartTracker::update(const Vector3f& pos, float range, float factor) {
    Kart::KartObject* selectedKart;
    switch (mode) {
    case 1: {
        near = false;
        int index = current;
        candidate = -1;
        for (int i = 0; i < count; ++i) {
            if (fn_1_237BAC(this, Kart::KartObjectManager::spInstance->getObject(index), pos, range)) {
                candidate = index;
                near = true;
                break;
            }
            ++index;
            index %= count;
        }
        current = (current + 1) % count;
        break;
    }
    case 2: {
        selectedKart = Kart::KartObjectManager::spInstance->getObject(selected);
        near = fn_1_237BAC(this, selectedKart, pos, range);
        Vector3f origin = selectedKart->getPos();
        Vector3f forward;
        selectedKart->getBodyFront(forward);
        forward.y = 0.0f;
        forward *= selectedKart->kartMove()->speed() > 0.0f ? 1.0f : -1.0f;
        Vector3f diff = VEC3_sub(pos, origin);
        distance = EGG::Mathf::sqrt(diff.squaredLength());
        Vector3f projected;
        if (fn_1_23AD44(diff, forward, projected) < 0.0f) factor = 0.0f;
        projected *= factor;
        target = Vec3_add(origin, projected);
        break;
    }
    }
}
extern "C" bool fn_1_237BAC(KartTracker*, Kart::KartObject* kart, const Vector3f& pos, float range) {
    Vector3f origin = kart->getPos();
    if (origin.x - pos.x < -range || origin.x - pos.x > range) return false;
    if (origin.z - pos.z < -range || origin.z - pos.z > range) return false;
    Vector3f diff = VEC3_sub(pos, origin);
    diff.normalise2();
    Vector3f forward = *(Vector3f*)((u8*)kart->kartMove() + 0x74);
    float speed = kart->kartMove()->speed();
    if (__fabs(speed) > lbl_1_data_18BF4) {
        forward.x *= speed > 0.0f ? 1.0f : -1.0f;
        forward.y *= speed > 0.0f ? 1.0f : -1.0f;
        forward.z *= speed > 0.0f ? 1.0f : -1.0f;
        forward.normalise2();
        if (diff.dot(forward) < lbl_1_data_18BF0) return false;
    }
    return true;
}
bool KartTracker::tooFar(float) { return mode == 2 ? !near : false; }
u32 PoihanaBase::getPropertiesBitfield() { return 1; }
