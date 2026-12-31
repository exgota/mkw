// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
namespace Util {
template <class T> struct State;
template <class T> struct StateSequencer {
    static void calc();
    void reset();
    static void vf_0x10();
    static void vf_0x14();
    void setNextState(State<T>*);
};
}
namespace Enemy { struct AIControlBase; }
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
    Action actions[8], lookAhead, lookAtCamera;
    Info* info;
    u8 unk1F4[16];
    int otherPlayer;
    u8 unk208[20];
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
}
using namespace AI;
namespace EGG {
template <typename T> struct Math {
    static T sqrt(T);
    static T atan2(T, T);
};
}
namespace AI {
struct Vector {
    float x, y, z;
    float dot(const Vector& b) const { return z * b.z + (x * b.x + y * b.y); }
    bool nearZero() const { return dot(*this) <= 1.1920929e-7f; }
    void set(const Vector& b) { x = b.x; y = b.y; z = b.z; }
};
struct Stick {
    float x, y;
    Stick(float x, float y) : x(x), y(y) {}
    void set(float x, float y) { this->x = x; this->y = y; }
};
struct Quaternion {
    float w, x, y, z;
    void set(const Quaternion& q) { w = q.w; x = q.x; y = q.y; z = q.z; }
};
struct Dynamics { u8 unk00[0xf0]; Quaternion rotation; };
struct Movement {
    u8 unk00[0x38]; Vector up;
    u8 unk44[0x30]; Vector forward;
    u8 unk80[0x1c]; float heading;
    u8 unkA0[0x28c - 0xa0]; float steering;
};
struct DriveInfo {
    Vector target;
    float correction, driftCorrection, unk14, driftSteer, steer, turn;
    bool begin, end, keepAccelerating, restart, overrideSteer;
};
struct Steering { float steer, turn; bool overrideSteer; };
struct Drift { float steer, frames, ramp, timeout; bool restart; };
struct DriftDrive {
    void* table;
    Info* info;
    int state;
    float heading;
    Drift drift;
    Steering steering;
};
struct DriveInterface {
    virtual void destroy(int);
    virtual void init();
    virtual void update(DriveInfo*);
    virtual void steer(Steering*);
    virtual void slide(Drift*);
};
}
extern "C" {
void setAction__Q25Enemy6AIInfoFUs(Info*, int);
void resetAction__Q25Enemy6AIInfoFUs(Info*, int);
void setStickX__Q25Enemy6AIInfoFf(Info*, float);
bool isHopping__Q25Enemy2AIFv(KartAIController*);
bool isOnGround__Q25Enemy2AIFv(KartAIController*);
bool isAutoDrift__Q25Enemy2AIFv(KartAIController*);
bool isInBullet__Q25Enemy2AIFv(KartAIController*);
bool isDriftingOnGround__Q25Enemy2AIFv(KartAIController*);
int PlayerPointers_getVehicleType(KartAIController*);
Movement* kartMove__Q24Kart15KartObjectProxyFv(KartAIController*);
Dynamics* kartDynamics__Q24Kart15KartObjectProxyFv(KartAIController*);
Vector* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
void VEC3_sub(Vector*, const Vector*, const Vector*);
void VEC3_fromCross(Vector*, const Vector*, const Vector*);
void VEC3_fromQuaternionRotated__FRQ23EGG8Vector3fRCQ23EGG5QuatfRCQ23EGG8Vector3f(Vector*, const Quaternion*, const Vector*);
void normalise2__Q23EGG8Vector3fFv(Vector*);
void normalise__Q23EGG5QuatfFv(Quaternion*);
void makeVectorRotation__Q23EGG5QuatfFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(Quaternion*, const Vector*, const Vector*);
void setAxisRotation__Q23EGG5QuatfFRCQ23EGG8Vector3ff(Quaternion*, const Vector*, float);
void fn_1_23ACF8(Vector*, const Vector*, const Vector*);
void AI_calcLinearTransfo(Vector*, const Vector*, const Vector*, float);
void fn_1_8C3E4(Quaternion*, const Quaternion*, const Quaternion*);
void fn_1_220E50(DriftDrive*, const Vector&, const Vector&) __attribute__((never_inline));
void fn_1_2210EC(DriftDrive*, bool, bool, bool, DriveInfo*) __attribute__((never_inline));
void fn_1_220C90(DriftDrive*, const Vector&, const Vector&, const Vector&, float) __attribute__((never_inline));
void fn_1_220D94(DriftDrive*, const Vector&, float) __attribute__((never_inline));
void fn_1_220F1C(DriftDrive*, const Vector&, const Vector&, const Vector&, float) __attribute__((never_inline));
extern const Vector lbl_802A4148;
extern void *lbl_1_data_17A88[], *lbl_1_data_17AA4[];
float lbl_1_data_17A68 = 10;
static float correction = 0.5f, maxTurn = 0.08f, delay = 8, steerTime = 30, pause = 10, turnScale = 3;
float lbl_1_data_17A84 = 0.5f;

static inline void steer(DriftDrive* self, DriveInfo* drive) {
    self->steering.overrideSteer = drive->overrideSteer;
    self->steering.turn = drive->turn;
    self->steering.steer = drive->steer;
    ((DriveInterface*)self)->steer(&self->steering);
}
static inline void timeout(DriftDrive* self) {
    if (self->drift.timeout > lbl_1_data_17A68) self->state = 0;
    else self->drift.timeout += 1.0f;
}
static inline float clamp(float x, float low, float high) {
    if (x > high) x = high;
    else if (x < low) x = low;
    return x;
}
static inline bool isZero(float x) { return __fabsf(x) <= 1.1920929e-7f; }
static inline void getDirection(Vector& direction, Dynamics* dynamics) {
    Vector rotated;
    VEC3_fromQuaternionRotated__FRQ23EGG8Vector3fRCQ23EGG5QuatfRCQ23EGG8Vector3f(&rotated, &dynamics->rotation, &lbl_802A4148);
    direction.set(rotated);
}
static inline bool isDrifting(KartAIController* kart) { return isDriftingOnGround__Q25Enemy2AIFv(kart); }

DriftDrive* fn_1_22078C(DriftDrive* self, Info* info) {
    self->table = lbl_1_data_17AA4;
    self->info = info;
    self->heading = 0.0f;
    return self;
}

void* fn_1_2207AC(void* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void fn_1_2207EC(DriftDrive* self) {
    self->drift.steer = 0.0f;
    self->drift.frames = 0.0f;
    self->drift.ramp = 0.0f;
    self->drift.timeout = 0.0f;
    self->drift.restart = false;
    self->steering.steer = 0.0f;
    self->steering.turn = 0.0f;
    self->steering.overrideSteer = false;
    self->state = 0;
    self->heading = 0.0f;
}

void fn_1_220824(DriftDrive* self, DriveInfo* drive) {
    bool drifting;
    Info* info;
    KartAIController* kart;
    bool sliding;
    info = self->info;
    kart = info->kart;
    drifting = isDrifting(kart);
    sliding = true;
    switch (self->state) {
    case 0:
        sliding = false;
        steer(self, drive);
        setAction__Q25Enemy6AIInfoFUs(info, 1);
        if (drive->begin) {
            self->drift.steer = drive->driftSteer;
            self->drift.ramp = self->drift.timeout = 0.0f;
            self->state = 1;
        }
        break;
    case 1:
        self->drift.restart = drive->restart;
        ((DriveInterface*)self)->slide(&self->drift);
        setAction__Q25Enemy6AIInfoFUs(info, 1);
        setAction__Q25Enemy6AIInfoFUs(info, 8);
        if (isHopping__Q25Enemy2AIFv(kart) || isAutoDrift__Q25Enemy2AIFv(kart)) {
            if (drive->end) {
                if (!drive->keepAccelerating) {
                    resetAction__Q25Enemy6AIInfoFUs(info, 1);
                    resetAction__Q25Enemy6AIInfoFUs(info, 8);
                    setAction__Q25Enemy6AIInfoFUs(info, 2);
                }
                self->state = 0;
            }
            self->drift.timeout = 0.0f;
        } else timeout(self);
        break;
    }
    fn_1_2210EC(self, sliding, drifting, false, drive);
}

bool fn_1_2209EC(DriftDrive* self) { return self->state == 1; }

void fn_1_220A00(DriftDrive* self, Steering* input) {
    KartAIController* kart = self->info->kart;
    Movement* move = kartMove__Q24Kart15KartObjectProxyFv(kart);
    float amount = clamp(input->steer, -1.0f, 1.0f);
    if (input->overrideSteer) amount = input->turn < 0.0f ? 1.0f : -1.0f;
    move->steering = amount;
    if (-1.0f > move->steering) move->steering = -1.0f;
    else if (1.0f < move->steering) move->steering = 1.0f;
    Stick stick(amount, 0.0f);
    kart->stickX = stick.x;
    kart->stickY = stick.y;
}

void fn_1_220AE8(DriftDrive* self, Drift* drift) {
    KartAIController* kart = self->info->kart;
    float amount = drift->steer;
    if (!isOnGround__Q25Enemy2AIFv(kart) || isAutoDrift__Q25Enemy2AIFv(kart)) amount = -amount;
    else amount *= drift->ramp;
    setStickX__Q25Enemy6AIInfoFf(self->info, amount);
    if (drift->restart) drift->frames = 0.0f;
    Stick stick(amount, 0.0f);
    if (drift->frames < delay) stick.x = stick.y = 0.0f;
    else if (drift->frames < delay + steerTime) stick.set(amount, 0.0f);
    else if (drift->frames < pause + (delay + steerTime)) stick.x = stick.y = 0.0f;
    else stick.set(amount, 0.0f);
    kart->stickX = stick.x;
    kart->stickY = stick.y;
    drift->ramp += 0.05f;
    if (drift->ramp > 1.0f) drift->ramp = 1.0f;
    drift->frames += 1.0f;
    if (drift->frames > 9999.9f) drift->frames = 9999.9f;
}

bool fn_1_220C50(DriftDrive* self) { return PlayerPointers_getVehicleType(self->info->kart) == 2; }

bool fn_1_220C84(DriftDrive* self) { return isDriftingOnGround__Q25Enemy2AIFv(self->info->kart); }

void fn_1_220C90(DriftDrive* self, const Vector& heading, const Vector& delta, const Vector& up, float ratio) {
    Vector projection, planar;
    fn_1_23ACF8(&projection, &delta, &up);
    VEC3_sub(&planar, &delta, &projection);
    normalise2__Q23EGG8Vector3fFv(&planar);
    Vector forward = heading;
    normalise2__Q23EGG8Vector3fFv(&forward);
    Vector target;
    AI_calcLinearTransfo(&target, &forward, &planar, ratio);
    normalise2__Q23EGG8Vector3fFv(&target);
    if (!target.nearZero()) fn_1_220E50(self, forward, target);
}

void fn_1_220D94(DriftDrive* self, const Vector& axis, float angle) {
    Dynamics* dynamics = kartDynamics__Q24Kart15KartObjectProxyFv(self->info->kart);
    Quaternion result, adjustment, product;
    setAxisRotation__Q23EGG5QuatfFRCQ23EGG8Vector3ff(&adjustment, &axis, angle);
    fn_1_8C3E4(&product, &adjustment, &dynamics->rotation);
    result.set(product);
    normalise__Q23EGG5QuatfFv(&result);
    dynamics->rotation.set(result);
}

void fn_1_220E50(DriftDrive* self, const Vector& from, const Vector& to) {
    Vector a = from;
    Vector b = to;
    Dynamics* dynamics = kartDynamics__Q24Kart15KartObjectProxyFv(self->info->kart);
    Quaternion result, adjustment, product;
    makeVectorRotation__Q23EGG5QuatfFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(&adjustment, &a, &b);
    fn_1_8C3E4(&product, &adjustment, &dynamics->rotation);
    result.set(product);
    normalise__Q23EGG5QuatfFv(&result);
    dynamics->rotation.set(result);
}

void fn_1_220F1C(DriftDrive* self, const Vector& heading, const Vector& delta, const Vector& up, float ratio) {
    Vector projection, planar;
    fn_1_23ACF8(&projection, &delta, &up);
    VEC3_sub(&planar, &delta, &projection);
    normalise2__Q23EGG8Vector3fFv(&planar);
    Vector forward = heading;
    normalise2__Q23EGG8Vector3fFv(&forward);
    Vector right, cross, turn;
    VEC3_fromCross(&cross, &forward, &up);
    right.set(cross);
    float sign = planar.dot(right) > 0.0f ? 1.0f : -1.0f;
    float cosine = forward.dot(planar);
    VEC3_fromCross(&turn, &forward, &planar);
    float angle = EGG::Math<float>::atan2(EGG::Math<float>::sqrt(turn.dot(turn)), cosine);
    float amount = ratio * (angle > 0.0f ? angle : -angle);
    setStickX__Q25Enemy6AIInfoFf(self->info, clamp(sign * amount, -1.0f, 1.0f));
}

void fn_1_2210EC(DriftDrive* self, bool sliding, bool drifting, bool overrideSteer, DriveInfo* drive) {
    KartAIController* kart = self->info->kart;
    Movement* move = kartMove__Q24Kart15KartObjectProxyFv(kart);
    Vector target = drive->target;
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    Vector delta;
    VEC3_sub(&delta, &target, &position);
    Dynamics* dynamics = kartDynamics__Q24Kart15KartObjectProxyFv(kart);
    Vector direction;
    getDirection(direction, dynamics);
    Vector up = move->up;
    if (up.nearZero()) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    }
    Vector forward = move->forward;
    if (drive->overrideSteer) {
        fn_1_220D94(self, up, drive->turn);
        drifting = false;
    }
    float degrees = move->heading;
    float angle = 0.017453292f * degrees;
    float change = angle - self->heading;
    if (!isZero(change) && isHopping__Q25Enemy2AIFv(kart)) {
        change = clamp(change, -maxTurn, maxTurn);
        fn_1_220D94(self, up, -change * correction);
    }
    self->heading = angle;
    float ratio = sliding ? drive->driftCorrection : drive->correction;
    Vector facing = *(sliding ? &forward : &direction);
    if (drifting) fn_1_220C90(self, facing, delta, up, ratio);
    if (overrideSteer) fn_1_220F1C(self, facing, delta, up, turnScale);
}

void fn_1_221384(DriftDrive* self) {
    getPos__Q24Kart15KartObjectProxyCFv(self->info->kart);
    // The original initializes these components but never reads them.
    Vector from, to, offset;
    from.x = 0.0f;
    offset.y = 100.0f;
    to.z = 0.0f;
}

DriftDrive* fn_1_2213C8(DriftDrive* self, Info* info) {
    self->table = lbl_1_data_17AA4;
    self->info = info;
    self->heading = 0.0f;
    (void* volatile&)self->table = lbl_1_data_17A88;
    return self;
}

void* fn_1_2213F4(void* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void fn_1_221434(DriftDrive* self, DriveInfo* drive) {
    Info* info = self->info;
    KartAIController* kart = info->kart;
    isDriftingOnGround__Q25Enemy2AIFv(kart);
    switch (self->state) {
    case 0:
        steer(self, drive);
        setAction__Q25Enemy6AIInfoFUs(info, 1);
        break;
    case 1:
        self->drift.restart = drive->restart;
        ((DriveInterface*)self)->slide(&self->drift);
        setAction__Q25Enemy6AIInfoFUs(info, 1);
        if (isInBullet__Q25Enemy2AIFv(kart)) {
            if (drive->end) self->state = 0;
            self->drift.timeout = 0.0f;
        } else timeout(self);
        break;
    }
    fn_1_2210EC(self, true, false, true, drive);
    if (__fabsf(kart->stickX) > lbl_1_data_17A84) kart->flags |= 0x10;
}

typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
void* lbl_1_data_17A88[] = {
    0, 0, (void*)fn_1_2213F4, (void*)fn_1_2207EC,
    (void*)fn_1_221434, (void*)fn_1_220A00, (void*)fn_1_220AE8
};
void* lbl_1_data_17AA4[] = {
    0, 0, (void*)fn_1_2207AC, (void*)fn_1_2207EC,
    (void*)fn_1_220824, (void*)fn_1_220A00, (void*)fn_1_220AE8
};
}
