// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
struct LookData17F0C { short s[8]; float f[3]; };
struct LookData17F30 { float f0; short s[6]; float f1[2]; };
struct LookData17F48 { float f0; short s[4]; };
extern "C" {
void KartAIBase_construct(void*);
extern const float lbl_1_rodata_12FC8[], lbl_1_rodata_12FCC, lbl_1_rodata_12FD0, lbl_1_rodata_12FD4;
extern void* __vt__Q25Enemy8AILookAt[];
float lbl_1_data_17EF0 = 0.96f;
float lbl_1_data_17EF4[4] = {0.2f, 0.6f, 1.0f, 1000.0f};
float lbl_1_data_17F04 = 50.0f;
short lbl_1_data_17F08 = 60;
short lbl_1_data_17F0A = 25;
LookData17F0C lbl_1_data_17F0C = {{10, 60, 180, 25, 30, 10, 80, 80}, {2500.0f, 0.7f, 1000.0f}};
float lbl_1_data_17F28 = 200.0f;
float lbl_1_data_17F2C = 500.0f;
LookData17F30 lbl_1_data_17F30 = {8.0f, {10, 10, 30, 20, 1, 0}, {900.0f, -0.2f}};
LookData17F48 lbl_1_data_17F48 = {400.0f, {60, 60, 80, 0}};
}
namespace Enemy { struct AIControlBase; struct AIInfo; struct AILookAt; }
namespace Util {
struct StateBase {
    StateBase() {}
    virtual ~StateBase();
    virtual void enter() = 0;
    virtual void calc() = 0;
    virtual void leave() = 0;
};
template <class T> struct State;
template <> struct State<Enemy::AILookAt> : public StateBase {
    typedef void (Enemy::AILookAt::*StateFunction)();
    Enemy::AILookAt* mpStateSequencer;
    StateFunction mInit;
    StateFunction mUpdate;
    StateFunction mExit;
    inline State() {
        mpStateSequencer = 0;
        mInit = 0;
        mUpdate = 0;
        mExit = 0;
    }
    virtual ~State();
    virtual void enter();
    virtual void calc();
    virtual void leave();
    inline void setFunctions(Enemy::AILookAt* owner, StateFunction init, StateFunction update, StateFunction exit) {
        mpStateSequencer = owner;
        mInit = init;
        mUpdate = update;
        mExit = exit;
    }
};
template <class T> struct StateSequencer;
struct SequencerStorage {
    u8 storage[0x34];
    SequencerStorage() { KartAIBase_construct(this); }
};
template <> struct StateSequencer<Enemy::AIControlBase> : public SequencerStorage {
    virtual ~StateSequencer();
    virtual void calc();
    virtual void vf_0x10();
    virtual void vf_0x14();
    void reset();
    void setNextState(State<Enemy::AIControlBase>*);
};
}
namespace CharacterExtra { struct Target; struct Tracking; struct Vector { float x, y, z; }; }
namespace Enemy {
struct AILookAtNextInfo {
    void* mpNextPlayer;
    s32 mIsBeingBumped;
    AILookAtNextInfo() : mpNextPlayer(0), mIsBeingBumped(0) {}
};
struct AILookAtTracking {
    const AIInfo* mpInfo;
    s32 field_0x04;
    s32 field_0x08;
    s32 field_0x0C;
    f32 field_0x10;
    AILookAtTracking(const AIInfo& info) : mpInfo(&info), field_0x04(0), field_0x08(0), field_0x10(lbl_1_rodata_12FD0) {}
};
struct AILookAt : public Util::StateSequencer<AIControlBase> {
    AILookAt(const AIInfo& info);
    virtual ~AILookAt();
    virtual void init();
    virtual void update();
    virtual void onOutOfBounds();
    virtual void onGoal();
    virtual void vf_28(); virtual void vf_2C();
    virtual void vf_30(); virtual void vf_34();
    virtual void vf_38(); virtual void vf_3C(); virtual void vf_40();
    virtual void vf_44(); virtual void vf_48();
    virtual void vf_4C(); virtual void vf_50(); virtual void vf_54();
    virtual void vf_58(); virtual void vf_5C(); virtual void vf_60();
    virtual void vf_64(); virtual void vf_68(); virtual void vf_6C();
    virtual void vf_70(); virtual void vf_74(); virtual void vf_78();
    virtual void vf_7C(); virtual void vf_80();
    virtual void vf_84(); virtual void vf_88();
    virtual void vf_8C(); virtual void vf_90(); virtual void vf_94();
    Util::State<AILookAt> mState0;
    Util::State<AILookAt> mState1;
    Util::State<AILookAt> mState2;
    Util::State<AILookAt> mState3;
    Util::State<AILookAt> mState4;
    Util::State<AILookAt> mState5;
    Util::State<AILookAt> mState6;
    Util::State<AILookAt> mState7;
    Util::State<AILookAt> mState8;
    Util::State<AILookAt> mState9;
    const AIInfo* mpInfo;
    AILookAtNextInfo* mpNextInfo;
    void* mpLookAtTarget;
    u32 mTimeUntilStopLookingAtCamera;
    f32 mHeadRotationSpeed;
    s32 mPlayerLookingAtIdx;
    AILookAtTracking* mpTracking;
    bool mbIsBeingBumped;
    CharacterExtra::Vector mBump;
};
AILookAt::AILookAt(const AIInfo& info)
    : mpInfo(&info), mpNextInfo(0), mpLookAtTarget(0), mTimeUntilStopLookingAtCamera(0),
      mHeadRotationSpeed(lbl_1_rodata_12FCC), mPlayerLookingAtIdx(0), mpTracking(0), mbIsBeingBumped(false) {
    mpNextInfo = new AILookAtNextInfo();
    mpTracking = new AILookAtTracking(info);
    mState0.setFunctions(this, &AILookAt::vf_28, &AILookAt::vf_2C, 0);
    mState1.setFunctions(this, &AILookAt::vf_30, &AILookAt::vf_34, 0);
    mState2.setFunctions(this, &AILookAt::vf_38, &AILookAt::vf_3C, &AILookAt::vf_40);
    mState3.setFunctions(this, &AILookAt::vf_44, &AILookAt::vf_48, 0);
    mState4.setFunctions(this, &AILookAt::vf_4C, &AILookAt::vf_50, &AILookAt::vf_54);
    mState5.setFunctions(this, &AILookAt::vf_58, &AILookAt::vf_5C, &AILookAt::vf_60);
    mState6.setFunctions(this, &AILookAt::vf_64, &AILookAt::vf_68, &AILookAt::vf_6C);
    mState7.setFunctions(this, &AILookAt::vf_70, &AILookAt::vf_74, &AILookAt::vf_78);
    mState8.setFunctions(this, &AILookAt::vf_7C, &AILookAt::vf_80, 0);
    mState9.setFunctions(this, &AILookAt::vf_84, &AILookAt::vf_88, 0);
    reset();
}
}
namespace AI {
struct Player;
struct Character;
struct CPUDriving;
struct Rank;
struct RankManager;
struct Input;
struct Speed;
struct Item;
struct Route;
struct KartAIController {
    void* pointers;
    u8 unk04[12];
    Player* player;
    float stickX, stickY; u32 flags;
};
struct Info {
    KartAIController* kart;
    Input* input;
    Route* route;
    u16 actions;
    float stickX;
};
struct Action {
    void* table;
    void* owner;
    void (Action::*start)();
    void (Action::*update)();
    void (Action::*end)();
};
struct Base {
    Action* current;
    Action* next;
    Action idle;
};
struct Sequencer : Base {
    void* table;
    void setNext(Action* action) {
        typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
        ((Sequence*)this)->setNextState((Util::State<Enemy::AIControlBase>*)action);
    }
};
struct Player : Sequencer {
    Action ready, cpu, human, ghost, finish, stop;
    Info* info;
    CPUDriving* driving;
    Speed* speed;
    Item* item;
    Input* input;
    void* tricks;
    Character* character;
    int unk15C;
    bool recalculate, recalculating, disableRecalculation, finished;
};
struct Character : Sequencer {
    Action actions[10];
    Info* info;
    CharacterExtra::Target* target;
    KartAIController* targetKart;
    int timer;
    float weight;
    int otherPlayer;
    CharacterExtra::Tracking* tracking;
    bool bumped;
    CharacterExtra::Vector bump;
};
struct ENPTController {
    void* table;
    void* holder;
    u8 unk08, next, current, previous, previous2, previous3;
    u8 unk0E[6];
    float position[3], angle, width;
};
struct ParamActionCalculator {
    void* table;
    int group, startBoost;
    Info* info;
    int unk10;
    bool drift, enabled;
};
struct CPUDriving : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(); virtual void onRaceStart();
    virtual void initRoute(); virtual void setStartBoost();
    virtual void v2C(); virtual void v30(); virtual void onPlayerGoal(); virtual void onCpuGoal();
    virtual Rank* getRank(); virtual void* getBlockLine();
    virtual ParamActionCalculator* getCalculator();
    Info* info;
    Route* route;
    void* stuck;
    ParamActionCalculator* calculator;
    u8 unk48[24];
};
struct ActionParams {
    u8 rocketBoost, burnout, drift, miniTurbo, trick, wheelie, unk06, unk07;
};
struct SpeedParams { float advantage, bias, baseSpeed; };
struct Params {
    void* table;
    SpeedParams* speed;
    ActionParams* actions;
    int parameter, difficulty;
};
struct Manager {
    u8 unk00[0x14];
    int playerCount, engineClass, difficulty;
    bool timeTrial;
    KartAIController* players[12];
    KartAIController* humans[12];
    RankManager* ranks;
    void* routes;
    Params* params;
};
struct Speed {
    void* table;
    Info* info;
    SpeedParams* params;
    float bonus, rankBonus;
};
struct Group;
struct Rank {
    virtual void destroy(int); virtual void init(); virtual void update();
    Info* info;
    Group* group;
    Speed* speed;
    int id, initialRank, target;
    float fraction, distance, gap;
};
struct Group {
    virtual void destroy(int); virtual void init(); virtual int kind(); virtual int type();
    virtual void add(Rank*); virtual void initChange(); virtual void change();
    virtual void v24(); virtual void v28(); virtual void reset();
    virtual int v30(); virtual float v34();
    int count, start;
    Rank* members[3];
    int unk18;
    float unk1C, unk20, unk24, unk28;
    int difficulty;
};
struct Entry { Rank* rank; Rank* sorted; };
struct Adjustment { int state; float strength; };
struct RankManager : Sequencer {
    Action ready, wait, change, advantage;
    Entry cpu[12], human[4];
    Group *top, *middle, *bottom;
    int phase, cpuCount, humanCount, timer, duration, unk188;
    bool active;
    Adjustment* adjustment;
};
struct Racer {
    u8 unk00[0x20];
    u8 position;
    u8 unk21[5];
    u8 lap;
};
struct RaceManager { u8 unk00[12]; Racer** players; };
struct RacePlayer { u8 unk00[0xd4]; int team; u8 unkD8[8]; u16 points; u8 unkE2[14]; };
struct RaceConfig { u8 unk00[0x20]; RacePlayer players[12]; u8 unkB60[0x2c]; u8 mode; };
}
using namespace AI;
namespace EGG { template<typename T> struct Math { static T sqrt(T); }; }
namespace CharacterExtra {

struct Move { u8 pad[0x38]; Vector up; u8 unk44[0x30]; Vector direction; u8 unk80[0x6c]; int airtime; };
struct Target { KartAIController* kart; int kind; };
struct Look { Target* target; KartAIController* kart; int timer; float weight; };
struct LookCharacter : Sequencer { Action actions[10]; Info* info; Target* target; KartAIController* targetKart; int timer; float weight; };
struct Model {
    u8 pad[0x2a8];
    Vector position;
    float unk2B4, weight;
    int mode;
    void start(int next, float value) { if (!mode || mode == next) { weight = value; mode = next; } }
    void reset() { if (mode == 1) mode = 0; }
};
struct VirtualCharacter : Base {
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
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
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual bool findTarget(Target*);
    virtual bool inRange(KartAIController*, float);
    virtual bool ahead(KartAIController*);
};
inline Look& look(Character* self) { return *(Look*)((u8*)self + 0x1f4); }
inline bool distracted(Character* self) { return *((u8*)self + 0x20c); }
inline u32 flags(KartAIController* kart) { return ((u32**)kart->pointers)[1][3]; }
struct Race { u8 pad[8]; void* random; Racer** players; };
extern "C" {
Character* AICharacter_destroy(Character*, int) __attribute__((never_inline));
void AICharacter_init(Character*) __attribute__((never_inline));
void __dl__FPv(void*);
extern void* lbl_1_data_18258[];
extern void* lbl_1_data_181C0[];
extern void* lbl_1_data_18128[];
extern float lbl_1_bss_5500;
extern Race* spInstance__Q26System11RaceManager;
extern Manager* spInstance__Q25Enemy9AIManager;
KartAIController* AiHolder_getPlayer(Manager*, int);
Move* kartMove__Q24Kart15KartObjectProxyFv(KartAIController*);
Vector* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
Vector VEC3_sub(const Vector*, const Vector*);
Model* kartModel__Q24Kart15KartObjectProxyFv(KartAIController*);
int nextU32__Q24Util6RandomFUl(void*, u32);
}
}
namespace CharacterExtra {
struct Tracking {
    Info* info;
    int state, timer;
    int turns; float weight;
};
struct BlockLine { u8 unk00[0xc8]; KartAIController* kart; };
struct Settings { u8 unk00[0xb74]; int camera; };
struct Callback { int offset, slot, table; };

extern "C" {
void* __nw__FUl(unsigned);
extern Callback __ptmf_null;
extern Settings* spInstance__Q26System10RaceConfig;
bool isTt();
bool PlayerModel_isMii(KartAIController*);
bool isHopping__Q25Enemy2AIFv(KartAIController*);
bool isInBullet__Q25Enemy2AIFv(KartAIController*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
void* KartObjectProxy_getCharacterActor(KartAIController*);
void fn_1_3551CC(void*);
bool AIBase_hasSameActions(Character*, Action*);
float normalise__Q23EGG8Vector3fFv(const Vector*);
void fn_1_2261D4(Character*) __attribute__((never_inline));
void fn_1_227DF0(Tracking*);
void fn_1_227B18(Tracking*);
struct LookConstants {
    float minUp, low, normalWeight, fullWeight, lookDistance, passed;
    short initialWait, minTime, step, minFrames, maxFrames, minBump, maxBump, delay, chance, turnChance;
    float rearDistance, rearCosine, trackDistance, distanceY, distanceZ, bumpThreshold;
    short step1, step2, step3, step4, step5;
    float farDistance, threshold;
};
extern u8 __vt__Q24Util9StateBase[];
void AICharacter_init(Character*) __attribute__((never_inline));
Character* AICharacter_destroy(Character*, int) __attribute__((never_inline));
bool fn_1_226498(Character*, KartAIController*, float, float) __attribute__((never_inline));
void VEC3_fromCross(Vector*, const Vector*, const Vector*);
void Vec3_scale(Vector*, const Vector*, float);
void normalise2__Q23EGG8Vector3fFv(const Vector*);
struct Eye : Vector { Eye(const Eye&); };
struct Camera {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual Eye position();
    u8 unk04[0x330];
    u16 flags;
};
struct CameraManager { u8 unk00[0x18]; Camera** cameras; };
extern CameraManager* spInstance__13CameraManager;
extern char lbl_1_data_2B24[], lbl_1_data_2B00[];
void VWarning(const char*, int, const char*, ...);
float FrSqrt(float);
int KartObjectProxy_getScreenIdx(KartAIController*);
void fn_1_2278E8(Tracking*, float) __attribute__((never_inline));
struct CameraDistances { u8 pad[12]; float squared[4]; };
static inline KartAIController* getKart(KartAIController* kart) { return kart; }
static inline Move* getMove(Move* move) { return move; }
static inline Character* getCharacter(Character* character) { return character; }
static inline int indexValue(int index) { return index; }
static inline float scalar(float v) { return v; }
static inline int getPosition(KartAIController* kart) {
    u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    return spInstance__Q26System11RaceManager->players[id]->position;
}
static inline bool testFlag(bool flag) { return flag; }
static inline bool isBehind(float distance, float limit) {
    if (distance < -limit) return true;
    return false;
}
static inline Race* getRace(Race* race) { return race; }
struct KartRef { KartAIController* kart; };
struct CharacterRef { Character* character; };
struct Timer { int frames; };
static inline KartAIController* unwrapKart(KartRef value) { return value.kart; }
static inline Character* unwrapCharacter(CharacterRef value) { return value.character; }
static inline int unwrapTime(Timer value) { return value.frames; }
static inline int positionOf(KartRef value) { return getPosition(value.kart); }
static inline int viewIndex(KartAIController* kart) { return KartObjectProxy_getScreenIdx(kart); }
static inline bool visible(int mode) { return mode == 1; }
static inline bool belowLimit(float distance, float limit) {
    bool result;
    if (distance < -limit) result = true;
    else result = false;
    return result;
}
static inline const Vector* getVector(const Vector* v) { return v; }
enum BehindResult { NotBehind, IsBehind };
static inline BehindResult behindResult(float projection, float limit) {
    return projection < -limit ? IsBehind : NotBehind;
}
struct LookParams {
    float minUp, low, normal, high, distance, passed;
    short delay, minTime, step, minFrames, maxFrames;
    short unk22[9];
    float trackingDistance;
};
static inline LookParams* params(LookParams* values) { return values; }
static inline float dot(const Vector& a, const Vector& b) { return a.z * b.z + (a.x * b.x + a.y * b.y); }
static inline Model* modelFor(Character* self) {
    return kartModel__Q24Kart15KartObjectProxyFv(self->info->kart);
}
static inline void startLook(Character* self) {
    float weight = self->weight;
    modelFor(self)->start(1, weight);
}
static inline void pointAt(Character* self, const Vector& position) {
    Model* model = modelFor(self);
    if (model->mode == 1) {
        model->position.x = position.x;
        model->position.y = position.y;
        model->position.z = position.z;
    }
}
static inline void follow(Character* self, KartAIController* kart) {
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    position.y += lbl_1_bss_5500;
    pointAt(self, position);
}
static inline void checkBump(Character* self) {
    if (self->bumped) self->setNext(&self->actions[6]);
}
static inline void chooseIdle(Character* self) {
    if (isTt()) self->setNext(&self->idle);
    else self->setNext(&self->actions[0]);
}
static inline int behind(Character* self, KartAIController* other, float limit) {
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(other), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float projection = dot(delta, direction);
    if (isBehind(projection, limit)) return true;
    return false;
}
static inline void followActive(Character* self, KartAIController* kart) {
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    position.y += lbl_1_bss_5500;
    Model* model = modelFor(self);
    if (model->mode && (long)model->mode == 1) {
        model->position.x = position.x;
        model->position.y = position.y;
        model->position.z = position.z;
    }
}
static inline bool nearZero(const Vector& vector) {
    return dot(vector, vector) <= 1.1920929e-7f;
}
static inline void add(Vector& target, const Vector& value) {
    target.x += value.x; target.y += value.y; target.z += value.z;
}
static inline void subtract(Vector& target, const Vector& value) {
    target.x -= value.x; target.y -= value.y; target.z -= value.z;
}
static inline int variation(const Vector& position) {
    return (int)(0.1f * __fabsf(position.x + position.z));
}
static inline float cameraDistance(float squared) {
    if (!(squared >= lbl_1_rodata_12FC8[0])) VWarning(lbl_1_data_2B24, 627, lbl_1_data_2B00);
    return squared <= lbl_1_rodata_12FC8[0] ? lbl_1_rodata_12FC8[0] : squared * FrSqrt(squared);
}
static inline int behindOther(Character* self, KartAIController* other, float limit) {
    KartRef target = {other};
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(unwrapKart(target)), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float projection = dot(delta, direction);
    if (behindResult(projection, limit) != NotBehind) return true;
    return false;
}
static inline Vector cameraOffset(const Vector& eye, const Vector& position) {
    return VEC3_sub(&eye, &position);
}
void* AICharacterActions_destroy(void* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

Character* AICharacter_destroy(Character* self, int flag) {
    if (self) {
        self->table = __vt__Q25Enemy8AILookAt;
        __dl__FPv(self->target);
        self->target = 0;
        if (self->tracking) __dl__FPv(self->tracking);
        self->tracking = 0;
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void AICharacter_init(Character* self) {
    self->bump.x = self->bump.y = self->bump.z = lbl_1_rodata_12FC8[0];
    self->otherPlayer = 0;
    self->timer = 0;
    self->bumped = false;
    self->tracking->state = 0;
    fn_1_2261D4(self);
    if (PlayerModel_isMii(self->info->kart)) {
        if (spInstance__Q26System10RaceConfig->camera == 1)
            self->setNext(&self->actions[9]);
        else chooseIdle(self);
    } else chooseIdle(self);
}

void AICharacter_update(Character* self) {
    ((VirtualCharacter*)self)->vc();
    self->bumped = false;
}

void AICharacter_vf_0x20(Character* self) {
    if (!AIBase_hasSameActions(self, &self->idle) && !AIBase_hasSameActions(self, &self->actions[0]) &&
        !AIBase_hasSameActions(self, &self->actions[8]) && !AIBase_hasSameActions(self, &self->actions[9]))
        self->setNext(&self->actions[1]);
}

void AICharacter_startDriving(Character* self) {
    if (PlayerModel_isMii(self->info->kart)) self->setNext(&self->actions[9]);
    else self->setNext(&self->actions[8]);
}

void registerBump__Q25Enemy8AILookAtFRCQ23EGG8Vector3fRCQ25Enemy2AI(Character* self, const Vector& bump, KartAIController* other) {
    Vector delta = bump;
    if (EGG::Math<float>::sqrt(dot(delta, delta)) > lbl_1_data_17F30.f0) {
        self->bumped = true;
        self->bump.x = bump.x;
        self->bump.y = bump.y;
        self->bump.z = bump.z;
        self->targetKart = other;
    }
}

void fn_1_2261D4(Character* self) {
    LookConstants& params = *(LookConstants*)&lbl_1_data_17EF0;
    float weight = params.normalWeight;
    int id = ((int**)self->info->kart->pointers)[0][2];
    switch (id) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 12:
    case 13:
    case 14:
    case 18:
    case 20:
        weight = params.fullWeight;
        break;
    case 0:
    case 2:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
    case 17:
    case 22:
    case 23:
        weight = params.normalWeight;
        break;
    case 3:
    case 9:
    case 11:
    case 19:
    case 21:
        weight = params.low;
        break;
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        weight = params.fullWeight;
        break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
        weight = params.normalWeight;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
        weight = params.low;
        break;
    }
    self->weight = weight;
}

void fn_1_226240(Character* self) { startLook(self); }

void fn_1_22629C(Character* self) { modelFor(self)->reset(); }

void fn_1_2262D8(Character* self, const Vector& position) { pointAt(self, position); }

void fn_1_226330(Character* self) {
    Vector up = kartMove__Q24Kart15KartObjectProxyFv(self->info->kart)->up;
    if (up.y < lbl_1_data_17EF0) modelFor(self)->reset();
}

bool AICharacter_arePlayersClose(Character* self, KartAIController* other, float limit) {
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(other), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float distance = normalise__Q23EGG8Vector3fFv(&delta);
    float projection = dot(delta, direction);
    if (distance < limit && projection > lbl_1_rodata_12FC8[0]) return true;
    return false;
}

bool fn_1_226498(Character* self, KartAIController* other, float limit, float cosine) {
    if ((flags(other) & 1) && (short)kartMove__Q24Kart15KartObjectProxyFv(other)->airtime > 20) {
        KartAIController* kart = self->info->kart;
        Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
        Vector target = *getPos__Q24Kart15KartObjectProxyCFv(other);
        Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
        const Vector& delta = VEC3_sub(&position, &target);
        float distance = EGG::Math<float>::sqrt(dot(delta, delta));
        float projection = dot(delta, direction);
        if (distance < limit && projection > distance * cosine) return true;
    }
    return false;
}

bool AICharacter_vf_0x8c(Character* self, Target* target) {
    LookConstants& params = *(LookConstants*)&lbl_1_data_17EF0;
    int count;
    KartAIController* kart;
    Manager* manager = spInstance__Q25Enemy9AIManager;
    int index = self->otherPlayer;
    count = manager->playerCount;
    kart = self->info->kart;
    bool found = false;
    for (int i = 0; i < 2; ++i) {
        KartAIController* other = AiHolder_getPlayer(manager, index);
        if (kart != other && !(flags(other) & 0x80000)) {
            if (((VirtualCharacter*)self)->inRange(other, params.lookDistance)) {
                target->kind = 0;
                target->kart = other;
                found = true;
                break;
            }
            if (fn_1_226498(self, other, params.rearDistance, params.rearCosine)) {
                target->kind = 1;
                target->kart = other;
                found = true;
                break;
            }
        }
        ++index;
        index %= count;
    }
    self->otherPlayer = (self->otherPlayer + 2) % count;
    return found;
}

}
}
