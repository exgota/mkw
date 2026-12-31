// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <util/State.hpp>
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
struct Vec3 {
    float x, y, z;
    void set(float a, float b, float c) { x = a; y = b; z = c; }
    void set(const Vec3& v) { x = v.x; y = v.y; z = v.z; }
    void add(const Vec3& v) { x += v.x; y += v.y; z += v.z; }
    float dot(const Vec3& v) const { return z * v.z + (x * v.x + y * v.y); }
    bool isZero() const { return dot(*this) <= 1.1920929e-7f; }
    float length() const { return EGG::Math<float>::sqrt(dot(*this)); }
};
struct PointParam {
    virtual void destroy(int);
    virtual bool useRoute(); virtual bool useMushroom(); virtual bool wheelie();
    virtual bool endWheelie(); virtual bool minSpeed(); virtual bool endDrift();
    virtual bool forbidDrift(); virtual bool forceDrift();
    int param1, param2;
    u8 flags;
    float angle;
    void reset() { param1 = 0; param2 = 0; flags = 0; angle = 0.0f; }
};
struct PathPoint {
    virtual void destroy(int);
    virtual void init(u8, float);
    virtual void update(KartAIController*);
    void* manager;
    u8 start, next, current, previous, previous2, previous3;
    int state;
    Vec3 position;
    float angle, width, offset, bias;
    int player;
};
struct InitArg {
    float startOffset, offset, distance;
    int mode, test;
    u8 point;
    bool unk15;
};
struct Advance {
    bool reset;
    Vec3 position;
    u8 point;
    bool unk11;
    int unk14, unk18;
    bool special, unk1D, inBullet;
    int player;
    bool advance;
    float offset;
    Advance() {
        reset = false;
        point = 0;
        unk11 = false;
        unk14 = 0;
        unk18 = 0;
        special = false;
        unk1D = false;
        inBullet = false;
        player = 0;
        advance = false;
        offset = 0.0f;
    }
};
struct AI::Route {
    void* table;
    bool switching;
    PointParam *previous, *current, *next;
    PathPoint* point;
    int mode;
    bool special;
    u8 pad1D[3];
    bool recalculate, unk21, inBullet;
    int test, initialTest, previousTest;
    float distance, initialDistance, offset, remaining;
};
struct EnemyPoint { void* table; Vec3* position; };
struct Points { void* entries; u16 count; };
struct Course { u8 pad00[16]; Points* points; };
struct AreaData { u8 pad00[0x2d]; u8 point; };
struct Area { void* table; AreaData* data; };
struct Respawn { u8 pad00[0x28]; u8 point; };
extern "C" {
extern void* lbl_1_data_1844C[], *lbl_1_data_184DC[], *lbl_1_data_18520[], *lbl_1_data_18564[];
float lbl_1_data_18448 = 300.0f;
extern Manager* spInstance__Q25Enemy9AIManager;
extern RaceManager* spInstance__Q26System11RaceManager;
extern Course* spInstance__Q26System9CourseMap;
void* __nw__FUl(u32);
void __dl__FPv(void*);
bool isBattle();
bool AiHolder_isBallonBattle();
bool AiHolder_isCoinRunners();
bool FUN_80739880__Fv();
bool isAwardsOrCredits();
PathPoint* fn_1_22D840(void*);
PathPoint* fn_1_22E4F4(void*);
PathPoint* AIENPTController_construct(void*);
void fn_1_22C938(PathPoint*);
void AIENPTController_calcNext(PathPoint*, Advance*);
Vec3* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
void AIENPTController_getCurPosition(Vec3*, PathPoint*);
void AIENPTController_getCurENPTPosition(Vec3*, PathPoint*);
void AIENPTController_getNextENPTPosition(Vec3*, PathPoint*);
void AIENPTController_getPrevENPTPosition(Vec3*, PathPoint*);
void VEC3_sub(Vec3*, const Vec3*, const Vec3*);
void Vec3_add(Vec3*, const Vec3*, const Vec3*);
void normalise2__Q23EGG8Vector3fFv(Vec3*);
bool AIEnemyRouteController_isOutCurENPTBounds(Route*, const Vec3*, float);
bool fn_1_22BC88(Route*, const Vec3*, const Vec3*, const Vec3*);
void AIEnemyRouteHolder_advanceToNextENPT(Route*, Advance*);
void* Raceinfo_getKTPTHolder(RaceManager*, u8);
void fn_1_22E7C8(PointParam*, void*);
void fn_1_22E7D8(PointParam*, u8);
bool fn_1_22CED0(float);
u32 getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
EnemyPoint* getEnemyPoint__Q26System9CourseMapCFUs(Course*, u16);
Area* getArea__Q26System9CourseMapCFUs(Course*, u16);
s16 findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(Course*, const Vec3*, int, int);
void fn_1_22CE3C(PathPoint*, float);
void AIENPTController_calcNextPosition(PathPoint*, float);
}
static inline PointParam* newParam(void* table, bool derived = false) {
    PointParam* param = (PointParam*)__nw__FUl(0x14);
    if (param) {
        *(void**)param = lbl_1_data_18564;
        param->reset();
        if (derived) *(void**)param = table;
    }
    return param;
}
static inline void resetAtPoint(Route* self, u8 index) {
    Vec3* point = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, index)->position;
    Vec3 position;
    float z = point->z;
    float y = point->y;
    float x = point->x;
    position.set(x, y, z);
    position.isZero();
    Advance advance;
    advance.position.set(position);
    advance.reset = true;
    advance.point = index;
    advance.offset = 0.0f;
    AIEnemyRouteHolder_advanceToNextENPT(self, &advance);
}

extern "C" {
Route* AIEnemyRouteController_construct(Route* self) {
    self->table = lbl_1_data_1844C;
    self->switching = false;
    self->previous = 0;
    self->current = 0;
    self->next = 0;
    self->point = 0;
    self->mode = 0;
    self->special = false;
    self->recalculate = false;
    self->unk21 = false;
    self->inBullet = false;
    self->test = 2;
    self->initialTest = 2;
    self->previousTest = 2;
    self->distance = -1.0f;
    self->initialDistance = -1.0f;
    self->offset = 0.0f;
    self->remaining = 0.0f;
    if (isBattle()) {
        if (AiHolder_isBallonBattle()) {
            PathPoint* point = (PathPoint*)__nw__FUl(0x44);
            if (point) point = fn_1_22D840(point);
            self->point = point;
        }
        else if (AiHolder_isCoinRunners()) {
            PathPoint* point = (PathPoint*)__nw__FUl(0x44);
            if (point) point = fn_1_22E4F4(point);
            self->point = point;
        }
        else {
            PathPoint* point = (PathPoint*)__nw__FUl(0x44);
            if (point) point = fn_1_22D840(point);
            self->point = point;
        }
        self->previous = newParam(0);
        self->current = newParam(lbl_1_data_18520, true);
        self->next = newParam(lbl_1_data_18520, true);
    }
    else if (FUN_80739880__Fv() || isAwardsOrCredits()) {
        PathPoint* point = (PathPoint*)__nw__FUl(0x34);
        if (point) point = AIENPTController_construct(point);
        self->point = point;
        self->previous = newParam(0);
        self->current = newParam(lbl_1_data_184DC, true);
        self->next = newParam(lbl_1_data_184DC, true);
    }
    else {
        PathPoint* point = (PathPoint*)__nw__FUl(0x34);
        if (point) point = AIENPTController_construct(point);
        self->point = point;
        self->previous = newParam(0);
        self->current = newParam(0);
        self->next = newParam(0);
    }
    return self;
}

PointParam* AIENPTSettingsHolder_destroy(PointParam* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

Route* AIEnemyRouteController_destroy(Route* self, int flag) {
    if (self) {
        self->table = lbl_1_data_1844C;
        if (self->point) self->point->destroy(1);
        self->point = 0;
        if (self->previous) self->previous->destroy(1);
        self->previous = 0;
        if (self->current) self->current->destroy(1);
        self->current = 0;
        if (self->next) self->next->destroy(1);
        self->next = 0;
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void AIEnemyRouteController_init(Route* self, InitArg* arg) {
    self->recalculate = false;
    self->unk21 = arg->unk15;
    self->inBullet = false;
    self->test = arg->test;
    self->initialTest = arg->test;
    self->previousTest = arg->test;
    float distance = arg->distance;
    self->distance = distance;
    self->initialDistance = distance;
    self->offset = arg->offset;
    self->remaining = 0.0f;
    self->switching = false;
    self->point->init(arg->point, arg->startOffset);
    self->mode = arg->mode;
    self->special = false;
}

void AIEnemyRouteController_update(Route* self, KartAIController* kart) {
    PathPoint* point = self->point;
    self->recalculate = true;
    self->switching = false;
    point->update(kart);
    Vec3 target;
    AIENPTController_getCurPosition(&target, point);
    Vec3 position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    Vec3 delta;
    VEC3_sub(&delta, &target, &position);
    self->remaining = delta.length();
    if (AIEnemyRouteController_isOutCurENPTBounds(self, &position, self->remaining)) {
        Advance advance;
        advance.position.set(position);
        advance.offset = self->offset;
        advance.player = *(int*)((u8*)kart->player->driving + 0x5c);
        advance.inBullet = self->inBullet;
        AIEnemyRouteHolder_advanceToNextENPT(self, &advance);
    }
}

Advance* fn_1_22B43C(Advance* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22B47C(Route* self, int id) {
    fn_1_22E7C8(self->previous, Raceinfo_getKTPTHolder(spInstance__Q26System11RaceManager, id));
}

void fn_1_22B4C0(Route* self) {
    self->distance = lbl_1_data_18448;
    self->point->bias = 0.0f;
}

void fn_1_22B4E0(Route* self) {
    self->distance = self->initialDistance;
    self->point->bias = 0.0f;
}

void fn_1_22B4FC(Route* self, bool value) {
    self->special = value;
}

bool fn_1_22B504(Route* self) {
    return self->special;
}

void fn_1_22B50C(Route* self, bool inBullet) {
    self->inBullet = inBullet;
    if (inBullet && self->point->state > 0) fn_1_22C938(self->point);
}


bool fn_1_22B530(Route* self) {
    if (self->next->endDrift() || self->next->forbidDrift()) return false;
    if (fn_1_22CED0(self->point->angle) || self->next->forceDrift()) return true;
    return false;
}

bool fn_1_22B5D4(Route* self) {
    if (self->switching) {
        if (self->current->forceDrift()) return false;
        float current = self->current->angle;
        float next = self->next->angle;
        bool opposite = current * next < 0.0f;
        if (!fn_1_22CED0(self->next->angle) || opposite) return true;
        if (self->current->endDrift() || self->current->forbidDrift()) return true;
    }
    return false;
}

bool isSwitchingPath__Q25Enemy13AIPathHandlerFv(Route* self) {
    return self->switching;
}

bool fn_1_22B6C4(Route* self) {
    bool result = false;
    switch (self->mode) {
    case 0: result = false; break;
    case 1: result = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100) < 50; break;
    case 2: result = true; break;
    }
    return result;
}

void fn_1_22B738(Route* self) {
    self->point->init(1, 0.0f);
    self->mode = 0;
    self->special = false;
}

void fn_1_22B78C(Route* self) {
    self->mode = 0;
    self->special = false;
}

void fn_1_22B79C(Route* self, const Respawn* respawn) {
    u8 index = respawn->point;
    Points* points = spInstance__Q26System9CourseMap->points;
    if (index < (points ? points->count : 0)) resetAtPoint(self, index);
}

void fn_1_22B874(Route* self, const Vec3* position) {
    s16 index = findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(spInstance__Q26System9CourseMap, position, -1, 4);
    if (index >= 0) resetAtPoint(self, getArea__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, index)->data->point);
}

void addOffsetRateAndRecalcTargetTrans__Q25Enemy13AIPathHandlerFf(Route* self, float offset) {
    if (self->recalculate) {
        fn_1_22CE3C(self->point, offset);
        AIENPTController_calcNextPosition(self->point, self->offset);
    }
}

__declspec(noinline) bool AIEnemyRouteController_isOutCurENPTBounds(Route* self, const Vec3* position, float distance) {
    if (distance < self->distance) return true;
    bool crossed = false;
    PathPoint* point = self->point;
    Vec3 target, current, forward, previous, after, before, end, straight;
    AIENPTController_getCurPosition(&target, point);
    AIENPTController_getCurENPTPosition(&current, point);
    AIENPTController_getNextENPTPosition(&after, point);
    VEC3_sub(&forward, &after, &current);
    AIENPTController_getPrevENPTPosition(&before, point);
    VEC3_sub(&previous, &current, &before);
    normalise2__Q23EGG8Vector3fFv(&forward);
    switch (self->test) {
    case 1:
        if (!previous.isZero()) {
            normalise2__Q23EGG8Vector3fFv(&previous);
            forward.add(previous);
            if (forward.isZero()) forward.set(previous);
        }
        Vec3_add(&end, &target, &forward);
        crossed = fn_1_22BC88(self, &target, &end, position);
        break;
    case 2:
        Vec3_add(&straight, &target, &forward);
        crossed = fn_1_22BC88(self, &target, &straight, position);
        break;
    }
    return crossed;
}

bool fn_1_22BB70(Route* self, const Vec3* position) {
    Vec3 before, current, after, forward, previous, end;
    AIENPTController_getPrevENPTPosition(&before, self->point);
    AIENPTController_getCurENPTPosition(&current, self->point);
    AIENPTController_getNextENPTPosition(&after, self->point);
    VEC3_sub(&forward, &after, &current);
    VEC3_sub(&previous, &current, &before);
    normalise2__Q23EGG8Vector3fFv(&forward);
    if (!previous.isZero()) {
        normalise2__Q23EGG8Vector3fFv(&previous);
        forward.add(previous);
    }
    Vec3_add(&end, &current, &forward);
    return fn_1_22BC88(self, &current, &end, position);
}

__declspec(noinline) bool fn_1_22BC88(Route* self, const Vec3* start, const Vec3* end, const Vec3* position) {
    Vec3 direction, relative;
    VEC3_sub(&direction, end, start);
    VEC3_sub(&relative, position, start);
    if (direction.isZero()) return false;
    return !(direction.dot(relative) < 0.0f);
}

__declspec(noinline) void AIEnemyRouteHolder_advanceToNextENPT(Route* self, Advance* advance) {
    self->distance = self->initialDistance;
    PathPoint* point = self->point;
    point->bias = 0.0f;
    if (advance->reset) {
        point->offset = 0.0f;
        self->test = self->initialTest;
        self->current->reset();
    }
    else {
        self->test = 1;
        fn_1_22E7D8(self->current, point->current);
        self->current->angle = point->angle;
    }
    self->previousTest = self->test;
    advance->advance = true;
    advance->special = self->special;
    advance->unk1D = self->unk21;
    AIENPTController_calcNext(point, advance);
    fn_1_22E7D8(self->next, point->current);
    self->next->angle = point->angle;
    Vec3 delta, target;
    AIENPTController_getCurPosition(&target, point);
    VEC3_sub(&delta, &target, &advance->position);
    self->remaining = delta.length();
    self->switching = true;
}

bool fn_1_22BE98(int* mode) {
    bool result = false;
    switch (*mode) {
    case 0: result = false; break;
    case 1: result = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100) < 50; break;
    case 2: result = true; break;
    }
    return result;
}

}
extern "C" { void* lbl_1_data_1844C[] = {0, 0, (void*)AIEnemyRouteController_destroy, (void*)AIEnemyRouteController_init, (void*)AIEnemyRouteController_update}; }
