// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#pragma legacy_struct_alignment off
#include <rk_types.h>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>
#include <enemy/AI.hpp>
#include <enemy/AIPath.hpp>
#include <kart/KartMove.hpp>

using EGG::Vector3f;

extern "C" void KartAIBase_construct(void*);
namespace Enemy { class AIControlBase; }
namespace Util {
class StateBase {
public:
    virtual ~StateBase() {}
    virtual void enter() = 0;
    virtual void calc() = 0;
    virtual void leave() = 0;
};
template <typename T> class State : public StateBase {
public:
    typedef void (T::*StateFunction)();
    State() : mpStateSequencer(0), mInit(0), mUpdate(0), mExit(0) {}
    virtual ~State() {}
    virtual void enter() { if (mInit) (mpStateSequencer->*mInit)(); }
    virtual void calc() { (mpStateSequencer->*mUpdate)(); }
    virtual void leave() { if (mExit) (mpStateSequencer->*mExit)(); }
    void setFunctions(T* sequencer, StateFunction init, StateFunction update, StateFunction exit) {
        mpStateSequencer = sequencer;
        mInit = init;
        mUpdate = update;
        mExit = exit;
    }
private:
    T* mpStateSequencer;
    StateFunction mInit, mUpdate, mExit;
};
template <typename T> class StateSequencer;
struct SequencerStorage {
    u8 storage[0x34];
    SequencerStorage() { KartAIBase_construct(this); }
};
template <> class StateSequencer<Enemy::AIControlBase> : public SequencerStorage {
public:
    virtual ~StateSequencer() {}
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
    void reset();
    void setNextState(State<Enemy::AIControlBase>*);
};
}

namespace Enemy {
struct AIInfo {
    AI* mpAI;
    void* mpInput;
    AIPathHandler* mpPathHandler;
};

class AIManager {
public:
    static AIManager* spInstance;
    u8 unk00[0x98];
    int frame;
};

class AIProbabilityBase {
public:
    virtual ~AIProbabilityBase() {}
    virtual void determineIfCanMiniturbo() {}
    virtual void getStartBoost() {}
    virtual void setDoTrick(bool) {}
    virtual s32 getStartBoostLevel() { return mStartBoostLevel; }
    virtual bool getDrift(bool) { return true; }
    virtual bool getMiniturbo() { return false; }
    virtual bool getTrick() { return false; }
    virtual bool getWheelie() { return false; }
    virtual bool vf_0x2C() { return false; }
    // emitted here after the first virtual call to it
    virtual bool isLaunchBlockLine() { return false; }

protected:
    s32 mGroupKind;
    s32 mStartBoostLevel;
};
}

namespace AI {
struct CPUDriving {
    u8 unk00[0x34];
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(); virtual void onRaceStart();
    virtual void initRoute(); virtual void setStartBoost();
    virtual void v2C(); virtual void v30(); virtual void onPlayerGoal(); virtual void onCpuGoal();
    virtual void* getRank(); virtual void* getBlockLine();
    virtual Enemy::AIProbabilityBase* getAIProbability();
};
struct Player { u8 unk00[0x144]; CPUDriving* driving; };
struct KartAIController : Enemy::AI {
    Player* getEnginePlayer() { return reinterpret_cast<Player*>(mpEngine); }
};
}
using namespace AI;

extern "C" {
void VEC3_sub(Vector3f*, const Vector3f*, const Vector3f*);
void VEC3_fromCross(Vector3f*, const Vector3f*, const Vector3f*);
int getLocalPlayerCount(Enemy::AIManager*);
KartAIController* AiHolder_getPlayer(Enemy::AIManager*, int);
KartAIController* AiHolder_getRealPlayer(Enemy::AIManager*, int);
s16 lbl_1_data_17038 = 10;
s16 lbl_1_data_1703A = 300;
static s16 maxFrames = 300, activeFrames = 60, period = 120;
float lbl_1_data_17044 = 2500.0f;
float lbl_1_data_17048 = 0.7f;
static float range = 3000.0f, maxOffset = 800.0f, steering = 1.8f, offsetFactor = 0.025f;
float lbl_1_bss_5470;
#pragma force_active on
static const float zero[] = {0.0f};
#pragma force_active reset
}

namespace Enemy {

class AIBlockLine : public Util::StateSequencer<AIControlBase> {
public:
    AIBlockLine(const AIInfo& info);
    virtual ~AIBlockLine();
    virtual void init();
    virtual void update(DriveInfo* drive);
    virtual void enterReady();
    virtual void updateReady();
    virtual void enterWaiting();
    virtual void updateWaiting();
    virtual void enterBlocking();
    virtual void updateBlocking();
    void start();
    bool isInRange(KartAIController* other, float distance, float threshold) __attribute__((never_inline));
    float getSideOffset(KartAIController* other) __attribute__((never_inline));
    KartAIController* findTarget() __attribute__((never_inline));

    void setNext(Util::State<AIBlockLine>* state) { setNextState(reinterpret_cast<Util::State<AIControlBase>*>(state)); }

    Util::State<AIBlockLine> mReady, mWaiting, mBlocking;
    bool mEnabled;
    int mTimer;
    const AIInfo* mInfo;
    KartAIController* mOpponent;
    float mTurnRate;
};

AIBlockLine::AIBlockLine(const AIInfo& info) : mEnabled(false), mTimer(0), mInfo(&info), mOpponent(0) {
    mReady.setFunctions(this, &AIBlockLine::enterReady, &AIBlockLine::updateReady, 0);
    mWaiting.setFunctions(this, &AIBlockLine::enterWaiting, &AIBlockLine::updateWaiting, 0);
    mBlocking.setFunctions(this, &AIBlockLine::enterBlocking, &AIBlockLine::updateBlocking, 0);
}

AIBlockLine::~AIBlockLine() {}

void AIBlockLine::init() {
    mTimer = 0;
    mOpponent = 0;
    mTurnRate = 1.0f;
    setNext(&mReady);
}

void AIBlockLine::update(DriveInfo* drive) {
    if (mEnabled) {
        mTurnRate = 1.0f;
        calc();
        drive->field_0x0C *= mTurnRate;
    }
}

void AIBlockLine::start() {
    setNext(&mWaiting);
}

bool AIBlockLine::isInRange(KartAIController* other, float distance, float threshold) {
    AI* kart = mInfo->mpAI;
    Vector3f position = kart->getPos();
    Vector3f otherPosition = other->getPos();
    Vector3f direction = kart->kartMove()->intVelDir();
    Vector3f delta;
    VEC3_sub(&delta, &position, &otherPosition);
    float length = EGG::Math<float>::sqrt(delta.dot(delta));
    float dot = delta.dot(direction);
    if (length < distance && dot > length * threshold) return true;
    return false;
}

float AIBlockLine::getSideOffset(KartAIController* other) {
    AI* kart = mInfo->mpAI;
    Vector3f up;
    up.set(zero[0], 1.0f, zero[0]);
    Vector3f direction = kart->kartMove()->intVelDir();
    Vector3f right, delta;
    VEC3_fromCross(&right, &direction, &up);
    VEC3_sub(&delta, &other->getPos(), &kart->getPos());
    right.normalise2();
    return right.dot(delta);
}

KartAIController* AIBlockLine::findTarget() {
    int index;
    AI* current;
    AI* kart;
    AIManager* manager = AIManager::spInstance;
    kart = mInfo->mpAI;
    int count = getLocalPlayerCount(manager);
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            KartAIController* other = AiHolder_getRealPlayer(manager, i);
            if (other && !other->isSameTeam(kart) && isInRange(other, lbl_1_data_17044, lbl_1_data_17048)) return other;
        }
    }
    else {
        index = manager->frame;
        current = mInfo->mpAI;
        if (index == current->getPlayerIdx()) {
            for (int i = 0; i < 12; i++) {
                KartAIController* other = AiHolder_getPlayer(manager, i);
                if (other && !other->isSameTeam(current) && isInRange(other, lbl_1_data_17044, lbl_1_data_17048)) return other;
            }
        }
    }
    return 0;
}

void AIBlockLine::enterReady() {
    mTimer = 0;
}

void AIBlockLine::updateReady() {
    if (++mTimer > lbl_1_data_17038) setNext(&mWaiting);
}

void AIBlockLine::enterWaiting() {
    mTimer = 0;
}

void AIBlockLine::updateWaiting() {
    KartAIController* kart = static_cast<KartAIController*>(mInfo->mpAI);
    if (mTimer > lbl_1_data_1703A) {
        KartAIController* other = findTarget();
        if (other) {
            if (kart->getEnginePlayer()->driving->getAIProbability()->isLaunchBlockLine()) {
                mOpponent = other;
                setNext(&mBlocking);
            }
            else mTimer = 0;
        }
    }
    else mTimer++;
}

void AIBlockLine::enterBlocking() {
    mTimer = 0;
}

static inline float clampSteering(float value, float low, float high) {
    if (value > high) value = high;
    else if (value < low) value = low;
    return value;
}

void AIBlockLine::updateBlocking() {
    mTurnRate = steering;
    AI* kart = mInfo->mpAI;
    kart->mFlags |= AI::AI_FLAG_BLOCK_LINE;
    AIPathHandler* route = mInfo->mpPathHandler;
    float value = getSideOffset(mOpponent);
    value = clampSteering(value, -maxOffset, maxOffset);
    route->addOffsetRateAndRecalcTargetTrans(value * offsetFactor);
    if (mTimer % period < activeFrames) kart->mFlags |= AI::AI_FLAG_LOOK_BACK_WHILE_BLOCKING_LINE;
    if (++mTimer > maxFrames || !isInRange(mOpponent, range, lbl_1_bss_5470)) setNext(&mWaiting);
}

} // namespace Enemy
