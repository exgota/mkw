// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
namespace Util {
template <class T> struct State;
template <class T> struct StateSequencer {
    static void calc();
    static void vf_0x10();
    static void vf_0x14();
    void reset();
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
    float stickX, stickY;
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

struct Vec { float x, y, z; };
struct DriveInfo {
    Vec target;
    float turnRate, correction, scale, driftDirection, steering, unk20;
    bool drift, endDrift, release, changed, unk28;
    void reset() {
        target.x = target.y = target.z = 0.0f;
        turnRate = 0.0f;
        correction = 0.0f;
        scale = 1.0f;
        driftDirection = 0.0f;
        unk20 = 0.0f;
        drift = false;
        endDrift = false;
        release = false;
        changed = false;
        unk28 = false;
    }
};
struct Component {
    virtual void destroy(int);
    virtual void init();
    virtual void update(DriveInfo*);
};
struct Probability {
    virtual void destroy(int); virtual void init(); virtual void rollBoost();
    virtual void v14();
    virtual int startBoost();
    virtual bool drift(bool);
    virtual bool miniTurbo();
};
namespace AI { struct PointParam; }
struct AI::Route {
    virtual void destroy(int);
    virtual void init();
    virtual void update(KartAIController*);
    u8 pad04[8];
    struct PointParam* current;
    struct PointParam* next;
    void* point;
    u8 pad18[0x24];
    float remaining;
};
struct AI::PointParam {
    virtual void destroy(int);
    virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2c(); virtual void v30(); virtual bool driftAllowed();
    u8 pad04[12]; float angle;
};
struct Driver : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(DriveInfo*);
};
struct AirTracker {
    virtual void destroy(int); virtual void init(int); virtual void update();
    Info* info;
    int duration, airtime, timer;
};
struct PowAvoider {
    virtual void destroy(int); virtual void init(); virtual void update();
    Info* info; int chance;
};
struct Control : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(); virtual void onRaceStart();
    virtual void initRoute(); virtual void setStartBoost();
    virtual void v2C(); virtual void v30(); virtual void onPlayerGoal(); virtual void onCpuGoal();
    virtual Rank* getRank(); virtual void* getBlockLine();
    virtual ParamActionCalculator* getCalculator();
    virtual Vec getTarget();
    Info* info;
    Route* route;
    Driver* stuck;
    Probability* probability;
    Driver* steering;
    Component* drift;
    DriveInfo* drive;
    AirTracker* airtime;
    PowAvoider* pow;
    int mode;
};
struct Paths { void* entries; u16 count; };
struct Course {
    u8 pad00[0xc]; Paths* paths;
    bool hasPaths() { return paths && paths->count != 0; }
};
extern "C" {
extern Course* spInstance__Q26System9CourseMap;
extern Manager* spInstance__Q25Enemy9AIManager;
extern void* spInstance__Q24Kart17KartObjectManager;
extern void* lbl_1_data_1712C[], *lbl_1_data_17190[], *lbl_1_data_171A4[];
s16 lbl_1_data_17110 = 20;
static float turnRate = 0.04f;
static float correction = 0.05f;
static float driftDistance = 5000.0f;
static float turnFactor = 1.5f;
static float steeringBlend = 0.01f;
#pragma explicit_zero_data on
static float steeringNeutral = 0.0f;
#pragma explicit_zero_data reset
void KartAIBase_construct(Control*);
Route* AIEnemyRouteController_construct(void*);
Driver* __ct__7AIStuckFPQ25Enemy6AIInfo(void*, Info*);
Driver* __ct__Q25Enemy11AIAutoSteerFRCQ25Enemy6AIInfo(void*, Info*);
Component* fn_1_2213C8(void*, Info*);
Component* fn_1_22078C(void*, Info*);
bool fn_1_2209EC(Component*);
void fn_1_22B47C(Route*, int);
void AIENPTController_setStartingENPT(void*, int);
void fn_1_22B79C(Route*, const void*);
void fn_1_234870(Driver*);
void restart__Q25Enemy11AIAutoSteerFv(Driver*);
void fn_1_22B874(Route*, const Vec*);
void fn_1_22B738(Route*);
void fn_1_22B78C(Route*);
void fn_1_22C7C8(Vec*, void*);
void setStartBoostIdx__Q24Kart15KartObjectProxyFl(KartAIController*, int);
bool fn_1_22B530(Route*);
bool fn_1_22B5D4(Route*);
bool isSwitchingPath__Q25Enemy13AIPathHandlerFv(Route*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
void* kartMove__Q24Kart15KartObjectProxyFv(KartAIController*);
bool canStartDrift__Q24Kart8KartMoveFv(void*);
bool AI_isInABill(KartAIController*);
void fn_1_22B50C(Route*, bool);
bool isActive__Q24Item10PowManagerFv();
int getTimeLeft__Q24Item10PowManagerFv();
u8 getPlayerIdx__Q24Item10PowManagerFv();
void* getObject__Q24Kart17KartObjectManagerFl(void*, int);
KartAIController* kartEnemy__Q24Kart15KartObjectProxyFv(void*);
bool isSameTeam__Q25Enemy2AIFPQ25Enemy2AI(KartAIController*, KartAIController*);
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
void avoidPow__Q25Enemy14AITrickHandlerFv(void*);
void setBattleType__Q25Enemy13AIControlBaseFl(Control*);
void setDoNotSelectBackward__Q25Enemy13AIControlBaseFb(Control*);
ParamActionCalculator* getAIProbability__Q25Enemy13AIControlBaseFv(Control*);
AirTracker* __ct__Q25Enemy16AIAirtimeTrackerFRCQ25Enemy6AIInfo(AirTracker*, Info*);
PowAvoider* __ct__Q25Enemy12AIPowAvoiderFRCQ25Enemy6AIInfo(PowAvoider*, Info*);
bool isSameTeam__Q25Enemy12AIPowAvoiderFl(PowAvoider*, int);
}

extern "C" {
Control* __ct__Q25Enemy13AIControlBaseFRCQ25Enemy6AIInfo(Control* self, Info* info) {
    KartAIBase_construct(self);
    *(void**)((u8*)self + 0x34) = lbl_1_data_1712C;
    self->info = info;
    self->route = 0;
    self->stuck = 0;
    self->probability = 0;
    self->steering = 0;
    self->drift = 0;
    self->drive = 0;
    self->airtime = 0;
    self->pow = 0;
    self->mode = 0;
    Route* route = (Route*)::operator new(0x40);
    if (route) route = AIEnemyRouteController_construct(route);
    self->route = route;
    Driver* stuck = (Driver*)::operator new(0xfc);
    if (stuck) stuck = __ct__7AIStuckFPQ25Enemy6AIInfo(stuck, info);
    self->stuck = stuck;
    Driver* steering = (Driver*)::operator new(0x160);
    if (steering) steering = __ct__Q25Enemy11AIAutoSteerFRCQ25Enemy6AIInfo(steering, info);
    self->steering = steering;
    DriveInfo* drive = (DriveInfo*)::operator new(sizeof(DriveInfo));
    if (drive) {
        drive->steering = 0.0f;
        drive->reset();
    }
    self->drive = drive;
    AirTracker* airtime = (AirTracker*)::operator new(sizeof(AirTracker));
    if (airtime) airtime = __ct__Q25Enemy16AIAirtimeTrackerFRCQ25Enemy6AIInfo(airtime, info);
    self->airtime = airtime;
    PowAvoider* pow = (PowAvoider*)::operator new(sizeof(PowAvoider));
    if (pow) pow = __ct__Q25Enemy12AIPowAvoiderFRCQ25Enemy6AIInfo(pow, info);
    self->pow = pow;
    return self;
}

Control* __dt__Q25Enemy13AIControlBaseFv(Control* self, int flag) {
    if (self) {
        *(void**)((u8*)self + 0x34) = lbl_1_data_1712C;
        if (self->route) self->route->destroy(1);
        self->route = 0;
        if (self->stuck) self->stuck->destroy(1);
        self->stuck = 0;
        if (self->steering) self->steering->destroy(1);
        self->steering = 0;
        if (self->drift) self->drift->destroy(1);
        self->drift = 0;
        if (self->drive) ::operator delete(self->drive);
        self->drive = 0;
        if (self->airtime) self->airtime->destroy(1);
        self->airtime = 0;
        if (self->probability) self->probability->destroy(1);
        self->probability = 0;
        if (self->pow) self->pow->destroy(1);
        self->pow = 0;
        if (flag > 0) ::operator delete(self);
    }
    return self;
}

Component* __dt__Q25Enemy17AIProbabilityBaseFv(Component* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void init__Q25Enemy13AIControlBaseFv(Control* self) {
    if (((u32**)self->info->kart->pointers)[1][5] & 0x10) {
        Component* drift = (Component*)::operator new(0x30);
        if (drift) drift = fn_1_2213C8(drift, self->info);
        self->drift = drift;
    }
    else {
        Component* drift = (Component*)::operator new(0x30);
        if (drift) drift = fn_1_22078C(drift, self->info);
        self->drift = drift;
    }
    self->stuck->init();
    self->airtime->init(15);
    self->steering->init();
    self->drift->init();
    self->drive->reset();
    self->pow->init();
}

void initAfterManager__Q25Enemy13AIControlBaseFv(Control* self) {
    int id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->info->kart);
    if (spInstance__Q26System9CourseMap->hasPaths()) {
        fn_1_22B47C(self->route, id);
        AIENPTController_setStartingENPT(self->route->point, id);
    }
}

void onOutOfBoundsInner__Q25Enemy13AIControlBaseFRCQ26System17MapdataJugemPoint(Control* self, const void* respawn) {
    fn_1_22B79C(self->route, respawn);
    fn_1_234870(self->stuck);
    restart__Q25Enemy11AIAutoSteerFv(self->steering);
}

void onForceRecalculation__Q25Enemy13AIControlBaseFRCQ23EGG8Vector3f(Control* self, const Vec* position) {
    fn_1_22B874(self->route, position);
}

void onPlayerGoal__Q25Enemy13AIControlBaseFv(Control* self) {
    fn_1_22B738(self->route);
}

void onCpuGoal__Q25Enemy13AIControlBaseFv(Control* self) {
    fn_1_22B78C(self->route);
}

void vf_0x48__Q25Enemy13AIControlBaseFv(Vec* out, Control* self) {
    fn_1_22C7C8(out, self->info->route->point);
}

void setStartDashTypeToKart__Q25Enemy13AIControlBaseFv(Control* self) {
    self->probability->rollBoost();
    int boost = self->probability->startBoost();
    setStartBoostIdx__Q24Kart15KartObjectProxyFl(self->info->kart, boost);
}

void getStartBoost__Q25Enemy17AIProbabilityBaseFv(ParamActionCalculator* self) {}

int getStartBoostLevel__Q25Enemy17AIProbabilityBaseFv(ParamActionCalculator* self) {
    return self->startBoost;
}

void setBasicDriveInfo___Q25Enemy13AIControlBaseFRQ25Enemy9DriveInfo(Control* self, DriveInfo* drive) {
    KartAIController* kart = self->info->kart;
    Route* route = self->info->route;
    Probability* probability = self->probability;
    const Vec& target = self->getTarget();
    drive->target.x = target.x;
    drive->target.y = target.y;
    drive->target.z = target.z;
    drive->turnRate = turnRate * drive->scale;
    drive->correction = correction * drive->scale;
    if (!fn_1_2209EC(self->drift) && fn_1_22B530(route) && canStartDrift__Q24Kart8KartMoveFv(kartMove__Q24Kart15KartObjectProxyFv(kart)) && route->remaining < driftDistance) {
        if (probability->drift(true)) {
            drive->drift = true;
            drive->driftDirection = route->next->angle > 0.0f ? -1.0f : 1.0f;
        }
    }
    else probability->drift(false);
    if (isSwitchingPath__Q25Enemy13AIPathHandlerFv(route)) {
        drive->changed = true;
        float angle = route->current->angle;
        drive->steering = turnFactor * angle;
        if (fn_1_22B5D4(route)) {
            drive->endDrift = true;
            if (route->current->driftAllowed() && probability->miniTurbo()) drive->release = true;
        }
    }
    float goal = steeringNeutral;
    float steering = drive->steering;
    float blend = steeringBlend;
    drive->steering = steering + blend * (goal - steering);
}

bool getDrift__Q25Enemy17AIProbabilityBaseFb(Control* self) {
    return true;
}

bool getMiniturbo__Q25Enemy17AIProbabilityBaseFv(Control* self) {
    return false;
}

void doUpdate___Q25Enemy13AIControlBaseFRCQ25Enemy9DriveInfo(Control* self, DriveInfo* drive) {
    KartAIController* kart = self->info->kart;
    bool bullet = AI_isInABill(kart);
    fn_1_22B50C(self->route, bullet);
    self->route->update(kart);
    self->steering->update(drive);
    self->stuck->update(drive);
    if (!bullet) self->drift->update(drive);
    self->airtime->update();
}

AirTracker* __ct__Q25Enemy16AIAirtimeTrackerFRCQ25Enemy6AIInfo(AirTracker* self, Info* info) {
    *(void**)self = lbl_1_data_171A4;
    self->info = info;
    self->duration = 0;
    self->airtime = 0;
    self->timer = 0;
    return self;
}

AirTracker* __dt__Q25Enemy16AIAirtimeTrackerFv(AirTracker* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void init__Q25Enemy16AIAirtimeTrackerFl(AirTracker* self, int duration) {
    self->duration = duration;
    self->airtime = 0;
    self->timer = 0;
}

bool isCurrentGroundStartTimerZero__Q25Enemy16AIAirtimeTrackerFv(AirTracker* self) {
    return self->timer > 0;
}

void update__Q25Enemy16AIAirtimeTrackerFv(AirTracker* self) {
    KartAIController* kart = self->info->kart;
    if ((((u32**)kart->pointers)[1][1] & 0x200) && self->airtime > lbl_1_data_17110) self->timer = self->duration;
    self->airtime = ((int**)kart->pointers)[1][7];
    if (--self->timer < 0) self->timer = 0;
}

PowAvoider* __ct__Q25Enemy12AIPowAvoiderFRCQ25Enemy6AIInfo(PowAvoider* self, Info* info) {
    *(void**)self = lbl_1_data_17190;
    self->info = info;
    return self;
}

PowAvoider* __dt__Q25Enemy12AIPowAvoiderFv(PowAvoider* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void init__Q25Enemy12AIPowAvoiderFv(PowAvoider* self) {
    self->chance = 100;
}

void update__Q25Enemy12AIPowAvoiderFv(PowAvoider* self) {
    if (!isActive__Q24Item10PowManagerFv()) return;
    u8 id = getPlayerIdx__Q24Item10PowManagerFv();
    if (isSameTeam__Q25Enemy12AIPowAvoiderFl(self, id)) return;
    if (getTimeLeft__Q24Item10PowManagerFv() == 1 && getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100) < self->chance)
        avoidPow__Q25Enemy14AITrickHandlerFv(self->info->kart->player->tricks);
}

bool isSameTeam__Q25Enemy12AIPowAvoiderFl(PowAvoider* self, int id) {
    void* object = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, id);
    return isSameTeam__Q25Enemy2AIFPQ25Enemy2AI(self->info->kart, kartEnemy__Q24Kart15KartObjectProxyFv(object));
}

bool isAllStopAfterGoal__Q25Enemy13AIControlBaseFv(Control* self) {
    return false;
}

void setAIRankTopOfPlayer__Q25Enemy13AIControlBaseFPQ25Enemy6AIRank(Control* self) {}

void* getAIBlockLine__Q25Enemy13AIControlBaseFv(Control* self) {
    return 0;
}

Rank* getAIRank__Q25Enemy13AIControlBaseFv(Control* self) {
    return 0;
}

void onRaceStart__Q25Enemy13AIControlBaseFv(Control* self) {}

}
typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
extern "C" {
void* lbl_1_data_1712C[] = {
    0,
    0,
    (void*)__dt__Q25Enemy13AIControlBaseFv,
    (void*)Sequence::calc,
    (void*)Sequence::vf_0x10,
    (void*)Sequence::vf_0x14,
    (void*)init__Q25Enemy13AIControlBaseFv,
    0,
    (void*)onRaceStart__Q25Enemy13AIControlBaseFv,
    (void*)initAfterManager__Q25Enemy13AIControlBaseFv,
    (void*)setStartDashTypeToKart__Q25Enemy13AIControlBaseFv,
    (void*)onOutOfBoundsInner__Q25Enemy13AIControlBaseFRCQ26System17MapdataJugemPoint,
    (void*)onForceRecalculation__Q25Enemy13AIControlBaseFRCQ23EGG8Vector3f,
    (void*)onPlayerGoal__Q25Enemy13AIControlBaseFv,
    (void*)onCpuGoal__Q25Enemy13AIControlBaseFv,
    (void*)getAIRank__Q25Enemy13AIControlBaseFv,
    (void*)getAIBlockLine__Q25Enemy13AIControlBaseFv,
    (void*)getAIProbability__Q25Enemy13AIControlBaseFv,
    (void*)vf_0x48__Q25Enemy13AIControlBaseFv,
    (void*)setBattleType__Q25Enemy13AIControlBaseFl,
    (void*)setAIRankTopOfPlayer__Q25Enemy13AIControlBaseFPQ25Enemy6AIRank,
    (void*)setDoNotSelectBackward__Q25Enemy13AIControlBaseFb,
    (void*)isAllStopAfterGoal__Q25Enemy13AIControlBaseFv,
    (void*)doUpdate___Q25Enemy13AIControlBaseFRCQ25Enemy9DriveInfo,
    (void*)setBasicDriveInfo___Q25Enemy13AIControlBaseFRQ25Enemy9DriveInfo
};
void* lbl_1_data_17190[] = {
    0,
    0,
    (void*)__dt__Q25Enemy12AIPowAvoiderFv,
    (void*)init__Q25Enemy12AIPowAvoiderFv,
    (void*)update__Q25Enemy12AIPowAvoiderFv
};
void* lbl_1_data_171A4[] = {
    0,
    0,
    (void*)__dt__Q25Enemy16AIAirtimeTrackerFv,
    (void*)init__Q25Enemy16AIAirtimeTrackerFl,
    (void*)update__Q25Enemy16AIAirtimeTrackerFv
};
}
