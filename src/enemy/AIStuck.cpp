#include "field/Rail.hpp"
#include "enemy/AIInfo.hpp"
#include "enemy/AI.hpp"
#include "kart/KartMove.hpp"
using EGG::Vector3f;
using Enemy::AIInfo;
using Enemy::AI;
using Enemy::AIPathHandler;

extern "C" {
void KartAIBase_construct(void*);
bool AIBase_hasSameActions(void*, void*);
void fn_1_22B4C0(void*);
void fn_1_22B4E0(void*);
Vector3f fn_1_22C7C8(void*);
void fn_1_22D580(void*);
void fn_1_2334A4(void*, float);
void fn_1_63B10(void*, int, int, int);
bool isAwardsOrCredits();
float lbl_1_data_18A20 = 8.0f;
static float lowSpeed = 20.0f, highSpeed = 40.0f, nearDistance = 2000.0f, farDistance = 4000.0f;
static float acceleration = 0.01f, alignment = 0.8f, targetDistance = 300.0f;
float lbl_1_data_18A40 = 200.0f;
s16 lbl_1_data_18A44 = 90;
static s16 firstLimit = 120, secondLimit = 360, timeout = 600;
s16 lbl_1_data_18A4C = 10, lbl_1_data_18A4E = 15, lbl_1_data_18A50 = 1200;
}

namespace Enemy { struct AIControlBase; }
namespace Util {
struct StateBase {
    virtual ~StateBase() {}
    virtual void enter() = 0;
    virtual void update() = 0;
    virtual void leave() = 0;
};
template<class T> class State;
template<class T> class StateSequencer;
struct SequencerStorage {
    u8 storage[0x34];
    SequencerStorage() { KartAIBase_construct(this); }
};
template<> class StateSequencer<Enemy::AIControlBase> : public SequencerStorage {
public:
    virtual ~StateSequencer() {}
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
    void reset();
    void setNextState(State<Enemy::AIControlBase>*);
};
}

struct AIStuck;
struct RecoveryState : public Util::StateBase {
    virtual ~RecoveryState();
    typedef void (AIStuck::*Method)();
    AIStuck* owner;
    Method onEnter, onUpdate, onExit;
    virtual void enter();
    virtual void update();
    virtual void leave();
    RecoveryState() : owner(0), onEnter(0), onUpdate(0), onExit(0) {}
    void bind(AIStuck* ai, Method enter, Method update, Method exit) {
        owner = ai;
        onEnter = enter;
        onUpdate = update;
        onExit = exit;
    }
};

struct ContactTimer {
    virtual ~ContactTimer();
    virtual void update();
    AIInfo* info;
    int frames;
    bool active;
    ContactTimer(AIInfo* source) : info(source), frames(0), active(false) {}
    void reset() { frames = 0; active = false; }
};

struct AIStuck : Util::StateSequencer<Enemy::AIControlBase> {
    AIStuck(AIInfo*);
    virtual ~AIStuck();
    virtual void init();
    virtual void update(u8*);
    virtual void enterDriving();
    virtual void calcDriving();
    virtual void enterRecovery();
    virtual void calcRecovery();
    virtual void exitRecovery();
    virtual void requestRescue();
    virtual void calcRescue();
    virtual void vf3c() = 0;

    RecoveryState driving, recovery, rescue;
    AIInfo* info;
    void* controller;
    ContactTimer* contact;
    Vector3f previous, sampled;
    float steering;
    int slowFrames, stoppedSamples, pathFrames, sampleFrames, phase, phaseFrames;

    void change(RecoveryState& action) { setNextState((Util::State<Enemy::AIControlBase>*)&action); }
    float distanceMoved();
    bool movingSlowly(float distance);
    bool stopped() __attribute__((never_inline));
    bool offPath();
};

static inline u32& kartFlags(AI* ai) { return *(u32*)((u8*)ai->kartState() + 8); }
AIStuck::AIStuck(AIInfo* source) : info(source), controller(0), contact(0) {
    contact = new ContactTimer(source);
    driving.bind(this, &AIStuck::enterDriving, &AIStuck::calcDriving, 0);
    recovery.bind(this, &AIStuck::enterRecovery, &AIStuck::calcRecovery, &AIStuck::exitRecovery);
    rescue.bind(this, &AIStuck::requestRescue, &AIStuck::calcRescue, 0);
    reset();
}
RecoveryState::~RecoveryState() {}
AIStuck::~AIStuck() {
    delete contact;
    contact = 0;
}
void AIStuck::init() {
    controller = *(void**)(*(u8**)((u8*)info->mpAI + 0x10) + 0x148);
    contact->reset();
    previous.setZero();
    sampled.setZero();
    slowFrames = 0; phaseFrames = 0;
    steering = 1.0f;
    stoppedSamples = 0; pathFrames = 0; sampleFrames = 0;
    if (!FUN_80739880() && !isAwardsOrCredits()) change(driving);
}
void AIStuck::update(u8* input) {
    steering = 1.0f;
    contact->update();
    calc();
    *(float*)(input + 0xc) *= steering;
}
extern "C" bool fn_1_234868(AIStuck* self) { return AIBase_hasSameActions(self, &self->recovery); }
extern "C" void fn_1_234870(AIStuck* self) {
    self->contact->reset();
    self->stoppedSamples = 0;
    self->pathFrames = 0;
    self->sampleFrames = 0;
    self->change(self->driving);
}
float AIStuck::distanceMoved() {
    Vector3f now = info->mpAI->getPos();
    Vector3f diff = VEC3_sub(now,previous);
    previous = now;
    return EGG::Mathf::sqrt(diff.squaredLength());
}
extern "C" void fn_1_23492C(AIStuck* self) { self->slowFrames = 0; }
bool AIStuck::movingSlowly(float distance) {
    if (distance < lbl_1_data_18A20) {
        AI* ai = info->mpAI;
        if (ai->isDriftingOnGround() && !(kartFlags(ai) & 1)) {
            slowFrames++;
            if (contact->active) slowFrames += 2;
        }
    } else slowFrames = 0;
    if (slowFrames > lbl_1_data_18A44) {
        slowFrames = lbl_1_data_18A44;
        return true;
    }
    return false;
}
bool AIStuck::stopped() {
    AI* ai = info->mpAI;
    if (!ai->isDriftingOnGround() || (kartFlags(ai) & 1)) return false;
    if (++sampleFrames > 30) {
        Vector3f position = ai->getPos();
        Vector3f diff = VEC3_sub(position, sampled);
        if (EGG::Mathf::sqrt(diff.squaredLength()) < lbl_1_data_18A40) ++stoppedSamples;
        else stoppedSamples = 0;
        sampled = position;
        sampleFrames = 0;
    }
    if (stoppedSamples >= lbl_1_data_18A4E) {
        stoppedSamples = lbl_1_data_18A4E;
        return true;
    }
    return false;
}
bool AIStuck::offPath() {
    if (kartFlags(info->mpAI) & 1) return false;
    ++pathFrames;
    if (info->mpPathHandler->isSwitchingPath()) pathFrames = 0;
    if (pathFrames > lbl_1_data_18A50) {
        pathFrames = lbl_1_data_18A50;
        return true;
    }
    return false;
}
void AIStuck::enterDriving() {
    slowFrames = 0;
    phaseFrames = 0;
    phase = 0;
}
void AIStuck::calcDriving() {
    if (movingSlowly(distanceMoved())) change(recovery);
    if (stopped() || offPath()) change(rescue);
}
void AIStuck::enterRecovery() {
    fn_1_22B4C0(info->mpPathHandler);
    *(u16*)((u8*)info->mpAI->kartMove()+0x254) |= 8;
    kartFlags(info->mpAI) |= 0x4000000;
    phaseFrames = 0; phase = 0;
}
static inline bool small(const Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }
static inline Vector3f distanceToPoint(const Vector3f& point, AI* ai) {
    return VEC3_sub(point, ai->getPos());
}
static inline AI* getDriver(AIInfo* info) { return info->mpAI; }
static inline bool getContact(ContactTimer* timer) { return timer->active; }
void AIStuck::calcRecovery() {
    AI* ai = getDriver(info);
    AIPathHandler* path = info->mpPathHandler;
    u8* point = (u8*)path->mpPathPoint;
    Vector3f diff = distanceToPoint(fn_1_22C7C8(point), ai);
    Vector3f direction = ai->kartMove()->intVelDir();
    float rate = *(float*)(point + 0x2c);
    float distance = EGG::Mathf::sqrt(diff.squaredLength());
    bool finished = false;
    bool touching = getContact(contact);
    distanceMoved();
    steering = 2.0f;
    switch (phase) {
    case 0: {
        ++phaseFrames;
        float limit = phaseFrames < firstLimit ? 1.0f : (phaseFrames < secondLimit ? 2.0f : 3.0f);
        rate += acceleration;
        if (!touching) {
            rate = (int)rate;
            ++phase;
        }
        if (rate > limit) rate = limit;
        else if (rate < 0) rate = 0;
        break;
    }
    case 1:
        diff.y = 0;
        if (touching) phase = 0;
        else if (EGG::Mathf::sqrt(diff.squaredLength()) < targetDistance) {
            rate = 0;
            ++phase;
        }
        break;
    case 2:
        if (!small(diff)) diff.normalise2();
        if (!small(direction)) direction.normalise2();
        float dot = diff.dot(direction);
        if (touching) phase = 0;
        else if (dot > alignment) finished = true;
        break;
    }
    fn_1_22D580(point);
    *(float*)(point + 0x2c) = rate;
    float weight = (distance - nearDistance) / (farDistance - nearDistance);
    if (weight > 1.0f) weight = 1.0f;
    else if (weight < 0.0f) weight = 0.0f;
    fn_1_2334A4(controller, lowSpeed + weight * (highSpeed - lowSpeed));
    if (path->isSwitchingPath()) finished = true;
    if (finished) change(driving);
    else if (phaseFrames > timeout) change(rescue);
    if (stopped() || offPath()) change(rescue);
}
void AIStuck::exitRecovery() {
    fn_1_22B4E0(info->mpPathHandler);
    *(u16*)((u8*)info->mpAI->kartMove()+0x254) &= ~8;
    kartFlags(info->mpAI) &= ~0x4000000;
}
void AIStuck::requestRescue() { fn_1_63B10(info->mpAI->kartCollide(),1,1,0); }
void AIStuck::calcRescue() {}
#pragma use_simple_stdpnew on
inline void* operator new(unsigned long, void* p) { return p; }
extern "C" ContactTimer* fn_1_235348(ContactTimer* self, AIInfo* info) {
    return new (self) ContactTimer(info);
}
ContactTimer::~ContactTimer() {}
extern "C" void fn_1_2353A8(ContactTimer* self) { self->reset(); }
void ContactTimer::update() {
    if (*(u32*)((u8*)info->mpAI->kartState()+4) & 0x60) frames = lbl_1_data_18A4C;
    if (--frames < 0) frames = 0;
    active = frames > 0;
}
void RecoveryState::enter() { if (onEnter) (owner->*onEnter)(); }
void RecoveryState::update() { (owner->*onUpdate)(); }
void RecoveryState::leave() { if (onExit) (owner->*onExit)(); }

extern "C" const float recoveryLimits[] = {1.0f, 2.0f, 3.0f};
