// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceManager.hpp>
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
namespace AI {
struct Vector { float x, y, z; };
struct InitArg {
    float offset, bias, length;
    int difficulty, kind;
    u8 flags;
    bool alternate;
    InitArg() {
        bias = 0.0f;
        length = 0.0f;
        difficulty = 0;
        kind = 2;
        flags = 0;
        alternate = false;
        offset = 0.0f;
    }
};
struct Route {
    virtual void destroy(int); virtual void init(const InitArg&);
    u8 unk04[0x10];
    ENPTController* points;
};
struct DriveInfo {
    Vector direction, up;
    float steering;
    int unk1C;
    float unk20;
    bool flags[5];
};
struct Helper {
    virtual void destroy(int); virtual void init(); virtual void update();
    Info* info;
    int chance;
};
struct RaceDriving : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(); virtual void v20(); virtual void initRoute();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void drive(DriveInfo*); virtual void prepare(DriveInfo*);
    Info* info;
    Route* route;
    void* stuck;
    Helper* calculator;
    void* steering;
    void* drift;
    DriveInfo* driveInfo;
    void* airtime;
    Helper* powAvoider;
    int unk5C;
    Action action;
    Rank* rank;
    Rank* human;
    CPUDriving* block;
};
struct CoursePaths { void* table; u16 count; };
struct CourseMap { u8 unk00[12]; CoursePaths* paths; };
struct StageData { u8 unk00, polePosition; };
struct Stage { StageData* data; };
struct Physics { u8 unk00[0x5c]; float unk5C; };
struct Callback { int offset, slot, table; };
}
extern "C" {
void __ct__Q25Enemy13AIControlBaseFRCQ25Enemy6AIInfo(RaceDriving*, Info*);
void __dt__Q25Enemy13AIControlBaseFv(RaceDriving*, int);
void init__Q25Enemy13AIControlBaseFv(RaceDriving*);
void initAfterManager__Q25Enemy13AIControlBaseFv(RaceDriving*);
void onOutOfBoundsInner__Q25Enemy13AIControlBaseFRCQ26System17MapdataJugemPoint(RaceDriving*, void*);
void doUpdate___Q25Enemy13AIControlBaseFRCQ25Enemy9DriveInfo(RaceDriving*, DriveInfo*);
void* __nw__FUl(unsigned);
void __dl__FPv(void*);
Rank* fn_1_22EFC8(Rank*, Info*);
Helper* AIParamActionCalculator_construct(Helper*, Info*);
CPUDriving* __ct__Q25Enemy11AIBlockLineFRCQ25Enemy6AIInfo(CPUDriving*, Info*);
void start__Q25Enemy11AIBlockLineFv(CPUDriving*);
extern Manager* spInstance__Q25Enemy9AIManager;
extern CourseMap* spInstance__Q26System9CourseMap;
int AiHolder_getCpuMode(Manager*);
int getLocalPlayerCount(Manager*);
KartAIController* AiHolder_getRealPlayer(Manager*, int);
Stage* getStage__Q26System9CourseMapCFv(CourseMap*);
float fn_1_22C8F4(ENPTController*);
u8 fn_1_22F120(Rank*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
Vector* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
Physics* kartPhysicsEngine__Q24Kart15KartObjectProxyFv(KartAIController*);
void setCpuModeArg__Q25Enemy13AIControlRaceFRQ35Enemy13AIPathHandler7InitArg(RaceDriving*, InitArg*) __attribute__((never_inline));
void fn_1_220528(RaceDriving*, bool) __attribute__((never_inline));
extern void* lbl_1_data_179C8[];
extern void* lbl_1_data_17A38[];
float lbl_1_bss_54F8;
short lbl_1_bss_54FC;
float lbl_1_data_17998 = 1000;
static float easyBias = -0.3f, hardBias = 0.7f;
float lbl_1_data_179A4 = 5000;
float lbl_1_data_179A8 = 0.5f;
short lbl_1_data_179AC = 20;
short lbl_1_data_179AE = 40;
Callback lbl_1_data_179B0 = {0, 0x68, 0x34};
Callback lbl_1_data_179BC = {0, 0x64, 0x34};

typedef void (Action::*Method)();
static inline void bind(Action& action, RaceDriving* owner, Method start, Method update, Method end) {
    action.owner = owner;
    action.start = start;
    action.update = update;
    action.end = end;
}
static inline u32& flags(KartAIController* kart) { return ((u32**)kart->pointers)[1][3]; }
static inline float distanceValue(float value) { return value; }
static inline void copyPosition(Vector& target, const Vector& position) {
    target.x = position.x;
    target.y = position.y;
    target.z = position.z;
}
static inline bool pathPresent(CourseMap* map) {
    bool result = false;
    if (map->paths && map->paths->count) result = true;
    return result;
}

RaceDriving* __ct__Q25Enemy13AIControlRaceFRCQ25Enemy6AIInfo(RaceDriving* self, Info* info) {
    __ct__Q25Enemy13AIControlBaseFRCQ25Enemy6AIInfo(self, info);
    ((Sequencer*)self)->table = lbl_1_data_179C8;
    self->action.table = lbl_1_data_17A38;
    self->action.owner = 0;
    self->action.start = 0;
    self->action.update = 0;
    self->action.end = 0;
    self->rank = 0;
    self->human = 0;
    self->block = 0;
    Rank* rank = (Rank*)__nw__FUl(0x28);
    if (rank) rank = fn_1_22EFC8(rank, info);
    self->rank = rank;
    Helper* calculator = (Helper*)__nw__FUl(0x18);
    if (calculator) calculator = AIParamActionCalculator_construct(calculator, info);
    self->calculator = calculator;
    CPUDriving* block = (CPUDriving*)__nw__FUl(0xd0);
    if (block) block = __ct__Q25Enemy11AIBlockLineFRCQ25Enemy6AIInfo(block, info);
    self->block = block;
    bind(self->action, self, *(Method*)&lbl_1_data_179BC, *(Method*)&lbl_1_data_179B0, 0);
    ((Util::StateSequencer<Enemy::AIControlBase>*)self)->reset();
    return self;
}

void* AICPUDrivingAction_destroy(void* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

RaceDriving* __dt__Q25Enemy13AIControlRaceFv(RaceDriving* self, int flag) {
    if (self) {
        ((Sequencer*)self)->table = lbl_1_data_179C8;
        if (self->rank) self->rank->destroy(1);
        self->rank = 0;
        if (self->block) self->block->destroy(1);
        self->block = 0;
        __dt__Q25Enemy13AIControlBaseFv(self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void init__Q25Enemy13AIControlRaceFv(RaceDriving* self) {
    init__Q25Enemy13AIControlBaseFv(self);
    self->unk5C = 1;
    self->rank->init();
    self->calculator->init();
    self->block->init();
    self->initRoute();
    switch (AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager)) {
    case 0: self->powAvoider->chance = lbl_1_bss_54FC; break;
    case 1: self->powAvoider->chance = lbl_1_data_179AC; break;
    case 2: self->powAvoider->chance = lbl_1_data_179AE; break;
    }
    ((Sequencer*)self)->setNext(&self->action);
}

void initAfterManager__Q25Enemy13AIControlRaceFv(RaceDriving* self) {
    initAfterManager__Q25Enemy13AIControlBaseFv(self);
    KartAIController* kart = self->info->kart;
    int lane = 0;
    Route* route = self->route;
    float width = 0.0f;
    if (pathPresent(spInstance__Q26System9CourseMap)) {
        width = 0.5f * fn_1_22C8F4(route->points);
        u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
        lane = ((u8)System::RaceManager::spInstance->players[id]->position - 1) % 3 - 1;
        Stage* stage = getStage__Q26System9CourseMapCFv(spInstance__Q26System9CourseMap);
        if (stage) {
            int side = stage->data->polePosition;
            if (side == 1) lane = -lane;
        }
    }
    AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
    InitArg arg;
    arg.offset = lane * width;
    setCpuModeArg__Q25Enemy13AIControlRaceFRQ35Enemy13AIPathHandler7InitArg(self, &arg);
    route->init(arg);
}

void setCpuModeArg__Q25Enemy13AIControlRaceFRQ35Enemy13AIPathHandler7InitArg(RaceDriving*, InitArg* arg) {
    int difficulty = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
    arg->length = lbl_1_data_17998;
    arg->flags = 0;
    arg->alternate = false;
    switch (difficulty) {
    case 0: arg->difficulty = 0; arg->bias = easyBias; break;
    case 1: arg->difficulty = 1; arg->bias = lbl_1_bss_54F8; break;
    case 2: arg->difficulty = 2; arg->bias = hardBias; break;
    }
}

void onOutOfBoundsInner__Q25Enemy13AIControlRaceFRCQ26System17MapdataJugemPoint(RaceDriving* self, void* point) {
    onOutOfBoundsInner__Q25Enemy13AIControlBaseFRCQ26System17MapdataJugemPoint(self, point);
    start__Q25Enemy11AIBlockLineFv(self->block);
}

void update__Q25Enemy13AIControlRaceFv(RaceDriving* self) {
    self->calc();
    DriveInfo* drive = self->driveInfo;
    drive->direction.x = drive->direction.y = drive->direction.z = 0.0f;
    drive->up.x = 0.0f;
    drive->up.y = 0.0f;
    drive->up.z = 1.0f;
    drive->steering = 0.0f;
    drive->unk20 = 0.0f;
    for (int i = 0; i < 5; ++i) drive->flags[i] = false;
    self->prepare(self->driveInfo);
    self->drive(self->driveInfo);
    self->powAvoider->update();
    fn_1_220528(self, true);
    float value = lbl_1_data_179A8;
    kartPhysicsEngine__Q24Kart15KartObjectProxyFv(self->info->kart)->unk5C = value;
}

void doUpdate___Q25Enemy13AIControlRaceFRCQ25Enemy9DriveInfo(RaceDriving* self, DriveInfo* drive) {
    self->block->update();
    doUpdate___Q25Enemy13AIControlBaseFRCQ25Enemy9DriveInfo(self, drive);
}

void fn_1_220528(RaceDriving* self, bool enabled) {
    KartAIController* kart = self->info->kart;
    unsigned id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    if ((id & 1) != (System::RaceManager::spInstance->timer & 1)) return;
    Manager* manager = spInstance__Q25Enemy9AIManager;
    flags(kart) &= ~0x1000000;
    if (!self->human) return;
    u8 humanId = fn_1_22F120(self->human);
    System::RaceManagerPlayer** players = System::RaceManager::spInstance->players;
    if ((u8)players[humanId]->position > (u8)players[(u8)id]->position) return;
    int count = getLocalPlayerCount(manager);
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    for (int i = 0; i < count; ++i) {
        KartAIController* other = AiHolder_getRealPlayer(manager, i);
        float dx, dz;
        Vector target;
        copyPosition(target, *getPos__Q24Kart15KartObjectProxyCFv(other));
        dx = __fabsf(distanceValue(position.x - target.x));
        dz = __fabsf(distanceValue(position.z - target.z));
        if (dx < lbl_1_data_179A4 &&
            dz < lbl_1_data_179A4)
            return;
    }
    u32& state = flags(kart);
    if (enabled) state |= 0x1000000;
    else state &= ~0x1000000;
}

void stateInitRun__Q25Enemy13AIControlRaceFv() {}

void stateRun__Q25Enemy13AIControlRaceFv() {}

void AICPUDrivingAction_onStart(Action* self) {
    if (self->start) (((Action*)self->owner)->*self->start)();
}

void AICPUDrivingAction_update(Action* self) {
    (((Action*)self->owner)->*self->update)();
}

void AICPUDrivingAction_onEnd(Action* self) {
    if (self->end) (((Action*)self->owner)->*self->end)();
}

void onRaceStart__Q25Enemy13AIControlBaseFv();
void setStartDashTypeToKart__Q25Enemy13AIControlBaseFv();
void onForceRecalculation__Q25Enemy13AIControlBaseFRCQ23EGG8Vector3f();
void onPlayerGoal__Q25Enemy13AIControlBaseFv();
void onCpuGoal__Q25Enemy13AIControlBaseFv();
void getAIRank__Q25Enemy13AIControlRaceFv();
void getAIBlockLine__Q25Enemy13AIControlRaceFv();
void getAIProbability__Q25Enemy13AIControlBaseFv();
void vf_0x48__Q25Enemy13AIControlBaseFv();
void setBattleType__Q25Enemy13AIControlBaseFl();
void setAIRankTopOfPlayer__Q25Enemy13AIControlRaceFPQ25Enemy6AIRank();
void setDoNotSelectBackward__Q25Enemy13AIControlBaseFb();
void isAllStopAfterGoal__Q25Enemy13AIControlBaseFv();
void setBasicDriveInfo___Q25Enemy13AIControlBaseFRQ25Enemy9DriveInfo();
typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
void* lbl_1_data_179C8[] = {
    0, 0, (void*)__dt__Q25Enemy13AIControlRaceFv, (void*)Sequence::calc,
    (void*)Sequence::vf_0x10, (void*)Sequence::vf_0x14, (void*)init__Q25Enemy13AIControlRaceFv, (void*)update__Q25Enemy13AIControlRaceFv,
    (void*)onRaceStart__Q25Enemy13AIControlBaseFv, (void*)initAfterManager__Q25Enemy13AIControlRaceFv, (void*)setStartDashTypeToKart__Q25Enemy13AIControlBaseFv, (void*)onOutOfBoundsInner__Q25Enemy13AIControlRaceFRCQ26System17MapdataJugemPoint,
    (void*)onForceRecalculation__Q25Enemy13AIControlBaseFRCQ23EGG8Vector3f, (void*)onPlayerGoal__Q25Enemy13AIControlBaseFv, (void*)onCpuGoal__Q25Enemy13AIControlBaseFv, (void*)getAIRank__Q25Enemy13AIControlRaceFv,
    (void*)getAIBlockLine__Q25Enemy13AIControlRaceFv, (void*)getAIProbability__Q25Enemy13AIControlBaseFv, (void*)vf_0x48__Q25Enemy13AIControlBaseFv, (void*)setBattleType__Q25Enemy13AIControlBaseFl,
    (void*)setAIRankTopOfPlayer__Q25Enemy13AIControlRaceFPQ25Enemy6AIRank, (void*)setDoNotSelectBackward__Q25Enemy13AIControlBaseFb, (void*)isAllStopAfterGoal__Q25Enemy13AIControlBaseFv, (void*)doUpdate___Q25Enemy13AIControlRaceFRCQ25Enemy9DriveInfo,
    (void*)setBasicDriveInfo___Q25Enemy13AIControlBaseFRQ25Enemy9DriveInfo, (void*)stateInitRun__Q25Enemy13AIControlRaceFv, (void*)stateRun__Q25Enemy13AIControlRaceFv, 0
};
void* lbl_1_data_17A38[] = {
    0, 0, (void*)AICPUDrivingAction_destroy, (void*)AICPUDrivingAction_onStart,
    (void*)AICPUDrivingAction_update, (void*)AICPUDrivingAction_onEnd, 0, 0,
    0, 0, 0, 0
};
}
