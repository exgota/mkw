#pragma explicit_zero_data on
extern "C" {
extern const unsigned int lbl_1_rodata_131A0[4] __attribute__((aligned(8))) = {0x00000000, 0x00000000, 0x00000000, 0x00000000};
}
#pragma explicit_zero_data reset

// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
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
}
using namespace AI;

struct RankGroup {
    void* table;
    int count, start;
    Rank* members[6];
    int phase, timer, difficulty;
};
struct MapView { u8 pad[0x20]; void* checkpoints; };
struct Color { u8 r, g, b, a; };
extern "C" {
extern Manager* spInstance__Q25Enemy9AIManager;
extern MapView* spInstance__Q26System9CourseMap;
void __dl__FPv(void*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
float computeMeanTotalDistance__Q26System25MapdataCheckPointAccessorCFv(void*);
bool isTeamsEnabled__Fv();
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
float fn_1_2295B8(Manager*, float);
int fn_1_23B4F0(int);
void fn_1_23B5F4(int, int, int*);
int lbl_1_bss_5540[6];
s16 lbl_1_data_186A8 = 600, lbl_1_data_186AA = 600, lbl_1_data_186AC = 240;
s16 lbl_1_data_186AE = 1;
float lbl_1_data_186B0 = 1.0f;
s16 lbl_1_data_186B4 = 2;
float lbl_1_data_186B8 = 2.0f;
s16 lbl_1_data_186BC = 4;
float lbl_1_data_186C0 = 4.0f;
extern void* lbl_1_data_186C4[];
extern void* lbl_1_data_186D8[];
extern void* lbl_1_data_18710[];
extern void* lbl_1_data_18748[];
extern void* lbl_1_data_18780[];
void OS_getCurrentContext();
void fn_1_230920();
void fn_1_23092C();
void fn_1_230930();
void fn_1_230934();
void fn_1_23093C();
void fn_1_230944();
void fn_1_23094C();
void fn_1_230954();
void fn_1_23095C();
void fn_1_230960();
void fn_1_230964();

#pragma force_active on
extern const float lbl_1_rodata_131B0[] = {0.0f};
static const Color red = {255, 0, 0, 255};
static const Color blue = {0, 0, 255, 255};
extern const float lbl_1_rodata_131BC[] = {1.0f};
#pragma force_active reset
}
static inline void clearMembers(RankGroup* self) {
    for (int i = 0; i < 6; i++) self->members[i] = 0;
}
static inline void clearGroup(RankGroup* self) {
    clearMembers(self);
    self->count = 0;
    self->phase = 0;
    self->timer = 0;
    self->start = 0;
}
static inline System::RaceManagerPlayer* racer(Rank* rank) {
    u8 player = getPlayerIdx__Q24Kart15KartObjectProxyCFv(rank->info->kart);
    return System::RaceManager::spInstance->players[player];
}

extern "C" void fn_1_22F658(RankGroup*, Rank*, Rank*);
extern "C" void fn_1_22FCFC(RankGroup*);
static inline void randomizeFractions(RankGroup* self, float base, float range) {
    for (int i = 0; i < self->count; i++) {
        Rank* member = self->members[i];
        member->fraction = base + (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, range);
    }
}

extern "C" {
Rank* fn_1_22EFC8(Rank* self, Info* info) {
    self->info = info;
    *(void**)self = lbl_1_data_186C4;
    self->group = 0;
    self->speed = 0;
    self->id = -1;
    self->initialRank = 0;
    self->target = -1;
    self->fraction = lbl_1_rodata_131B0[0];
    self->distance = lbl_1_rodata_131B0[0];
    self->gap = lbl_1_rodata_131B0[0];
    return self;
}

Rank* fn_1_22F00C(Rank* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22F04C(Rank* self) {
    self->speed = self->info->kart->player->speed;
    self->initialRank = 0;
    self->target = -1;
    self->fraction = lbl_1_rodata_131B0[0];
    self->distance = lbl_1_rodata_131B0[0];
    self->gap = lbl_1_rodata_131B0[0];
}

static inline float distanceAlongTrack(float fraction, float length) { return fraction * length; }
void fn_1_22F088(Rank* self) {
    u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->info->kart);
    self->initialRank = (u8)System::RaceManager::spInstance->players[id]->position;
    void* checkpoints = spInstance__Q26System9CourseMap->checkpoints;
    float length = checkpoints ? computeMeanTotalDistance__Q26System25MapdataCheckPointAccessorCFv(checkpoints) : lbl_1_rodata_131B0[0];
    self->distance = distanceAlongTrack(System::RaceManager::spInstance->players[id]->raceCompletion, length);
}

u8 fn_1_22F120(Rank* self) {
    return getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->info->kart);
}

bool fn_1_22F12C(Rank* self) {
    return self->initialRank == 1;
}

void fn_1_22F140(Rank* self, int minimum) {
    self->target = self->initialRank;
    if (self->target < minimum) self->target = minimum;
}

u32 fn_1_22F158(Rank* self) {
    if (isTeamsEnabled__Fv()) {
        Color result;
        Color first = red;
        Color second = blue;
        if (System::RaceConfig::spInstance->mRaceScenario.mPlayers[fn_1_22F120(self)].mTeam ==
            System::BATTLE_TEAM_RED) result = first;
        else result = second;
        return *(u32*)&result;
    }
    return self->group->v30();
}

float fn_1_22F260(Rank* self) {
    if (isTeamsEnabled__Fv()) return self->group->v34();
    return lbl_1_rodata_131BC[0];
}

RankGroup* fn_1_22F2B4(RankGroup* self) {
    self->table = lbl_1_data_18780;
    self->count = 0;
    self->start = 0;
    self->phase = 0;
    self->timer = 0;
    clearMembers(self);
    return self;
}

RankGroup* fn_1_22F2F0(RankGroup* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22F330(RankGroup* self) {
    clearGroup(self);
}

void fn_1_22F360(RankGroup* self) {
    clearMembers(self);
    self->count = 0;
}

void fn_1_22F384(RankGroup* self, Rank* rank) {
    self->members[self->count] = rank;
    self->members[self->count]->id = self->count;
    self->count++;
}

Rank* fn_1_22F3B8(RankGroup* self, int target) {
    Rank* result = 0;
    for (int i = 0; i < self->count; i++) {
        Rank* rank = self->members[i];
        if (target == rank->target) {
            result = rank;
            break;
        }
    }
    return result;
}

Rank* fn_1_22F3F4(RankGroup* self, Rank* skip) {
    int count = self->count;
    int offset, index;
    if (skip) {
        index = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, count - 1);
        offset = skip->id + 1;
        offset %= count;
    }
    else {
        index = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, count);
        offset = 0;
    }
    int sum = offset + index;
    sum %= count;

    return self->members[sum];
}

void fn_1_22F494(RankGroup* self) {
    if (self->count <= 0) return;
    int start = self->start;
    int index = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, fn_1_23B4F0(self->count));
    fn_1_23B5F4(self->count, index, lbl_1_bss_5540);
    for (int i = 0; i < self->count; i++) self->members[i]->target = start + lbl_1_bss_5540[i] - 1;
}

void fn_1_22F544(RankGroup* self) {
    int start = self->start;
    for (int i = 0; i < self->count; i++) self->members[i]->target = start + i;
}

void fn_1_22F578(RankGroup* self) {
    if (self->count > 1) {
        Rank* first = fn_1_22F3F4(self, 0);
        Rank* second = fn_1_22F3F4(self, first);
        fn_1_22F658(self, first, second);
    }
}

void fn_1_22F658(RankGroup* self, Rank* a, Rank* b) {
    int tmp = a->target;
    a->target = b->target;
    b->target = tmp;
}

void fn_1_22F66C(RankGroup* self, int minimum) {
    int i;
    Rank* member;
    for (i = 0; i < self->count; i++) {
        member = self->members[i];
        fn_1_22F140(member, minimum);
    }
}

void fn_1_22F6A8(RankGroup* self, int target) {
    for (int i = 0; i < self->count; i++) self->members[i]->target = target;
}

void fn_1_22F6D4(RankGroup* self, float value) {
    for (int i = 0; i < self->count; i++) self->members[i]->fraction = value;
}

void fn_1_22F700(RankGroup* self, float base, float range) {
    RankGroup* cursor = self;
    for (int i = 0; i < self->count;) {
        Rank* member = cursor->members[0];
        member->fraction = base + (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, range);
        ++i;
        cursor = (RankGroup*)((u8*)cursor + sizeof(Rank*));
    }
}

RankGroup* fn_1_22F7C4(RankGroup* self) {
    self->count = 0;
    self->start = 0;
    self->phase = 0;
    self->timer = 0;
    clearMembers(self);
    self->table = lbl_1_data_18748;
    self->difficulty = 0;
    return self;
}

RankGroup* fn_1_22F804(RankGroup* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22F844(RankGroup* self) {
    clearGroup(self);
}

#pragma force_active on
static const Color topColors[] = {{255,0,0,255}, {255,128,0,255}, {255,255,0,255}};
#pragma force_active reset
u32 fn_1_22F874(RankGroup* self) {
    return *(const u32*)&topColors[0];
}

float fn_1_22F880(RankGroup* self) {
    return 1.5f;
}

bool fn_1_22F88C(RankGroup* self) {
    u8 laps = System::RaceManager::spInstance->getLapCount();
    for (int i = 0; i < self->count; i++) {
        if (laps != racer(self->members[i])->maxLap) return false;
    }
    return true;
}

bool fn_1_22F91C(RankGroup* self) {
    u8 laps = System::RaceManager::spInstance->getLapCount();
    Rank* leader = fn_1_22F3B8(self, 1);
    if (leader && laps == racer(leader)->maxLap) return true;
    return false;
}

static inline void updateTopOrder(RankGroup* self) { fn_1_22FCFC(self); }
__declspec(noinline) void fn_1_22F9D4(RankGroup* self) {
    switch (self->phase) {
    case 0:
        updateTopOrder(self);
        if (fn_1_22F91C(self)) {
            int duration = lbl_1_data_186A8;
            self->timer = duration / 2;
            self->phase++;
        }
        break;
    case 1:
        if (++self->timer > lbl_1_data_186A8) {
            fn_1_22F578(self);
            if (self->count > 1 && self->members[0]->target == 1) {
                Rank* first = self->members[0];
                fn_1_22F658(self, first, fn_1_22F3F4(self, first));
            }
            self->timer = 0;
        }
        break;
    }
}

void fn_1_22FCFC(RankGroup* self) {
    if (++self->timer > lbl_1_data_186A8) {
        fn_1_22F578(self);
        self->timer = 0;
    }
}

static inline Rank* findLeader(RankGroup*& cursor, int count) {
    Rank* result = 0;
    for (int i = 0; i < count; i++) {
        Rank* rank = cursor->members[0];
        if (rank->target == 1) {
            result = rank;
            break;
        }
        cursor = (RankGroup*)((u8*)cursor + sizeof(Rank*));
    }
    return result;
}
__declspec(noinline) void fn_1_22FE00(RankGroup* self) {
    switch (self->phase) {
    case 0:
        updateTopOrder(self);
        if (fn_1_22F91C(self)) {
            int duration = lbl_1_data_186A8;
            self->timer = duration / 5;
            self->phase++;
        }
        break;
    case 1:
        if (++self->timer > lbl_1_data_186A8) {
            fn_1_22F578(self);
            RankGroup* cursor;
            int oldTarget;
            if (self->count > 1 && (oldTarget = self->members[0]->target) != 1) {
                Rank* first = self->members[0];
                cursor = self;
                Rank* leader = findLeader(cursor, self->count);
                int old = oldTarget;
                first->target = leader->target;
                leader->target = old;
            }
            self->timer = 0;
        }
        break;
    }
}

void fn_1_230104(RankGroup* self) {
    self->timer = 0;
    self->phase = 0;
}

void fn_1_230114(RankGroup* self) {
    if (self->count <= 0) return;
    switch (self->difficulty) {
    case 1: fn_1_22F9D4(self); break;
    case 2: fn_1_22FCFC(self); break;
    case 3: fn_1_22FE00(self); break;
    }
}

void fn_1_230250(RankGroup* self) {
    fn_1_22F6A8(self, lbl_1_data_186AE);
    randomizeFractions(self, 0.5f, lbl_1_data_186B0);
}

void fn_1_23034C(RankGroup* self) {}

void fn_1_230350(RankGroup* self) {
    fn_1_22F6D4(self, lbl_1_rodata_131B0[0]);
}

RankGroup* fn_1_230384(RankGroup* self) {
    self->count = 0;
    self->start = 0;
    self->phase = 0;
    self->timer = 0;
    clearMembers(self);
    self->table = lbl_1_data_18710;
    return self;
}

RankGroup* fn_1_2303C0(RankGroup* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_230400(RankGroup* self) {
    clearGroup(self);
}

#pragma force_active on
static const Color middleFirst = {255,0,0,255};
static const Color middleColors[] = {{255,128,0,255}, {255,255,0,255}};
#pragma force_active reset
u32 fn_1_230430(RankGroup* self) {
    return *(const u32*)&middleColors[0];
}

float fn_1_23043C(RankGroup* self) {
    return 1.25f;
}

void fn_1_230448(RankGroup* self) {
    self->timer = 0;
    self->phase = 0;
}

void fn_1_230458(RankGroup* self, int minimum) {
    if (self->count <= 0) return;
    switch (self->phase) {
    case 0:
        fn_1_22F578(self);
        self->timer = 0;
        self->phase++;
        break;
    case 1:
        if (++self->timer > lbl_1_data_186AA) {
            self->timer = 0;
            self->phase++;
        }
        break;
    case 2:
        fn_1_22F66C(self, minimum);
        if (++self->timer > lbl_1_data_186AC) self->phase = 0;
        break;
    }
}

void fn_1_230600(RankGroup* self) {
    fn_1_22F6A8(self, lbl_1_data_186B4);
    randomizeFractions(self, lbl_1_rodata_131B0[0], lbl_1_data_186B8);
}

void fn_1_2306FC(RankGroup* self) {}

void fn_1_230700(RankGroup* self) {
    fn_1_22F6D4(self, lbl_1_rodata_131B0[0]);
}

RankGroup* fn_1_230734(RankGroup* self) {
    self->count = 0;
    self->start = 0;
    self->phase = 0;
    self->timer = 0;
    clearMembers(self);
    self->table = lbl_1_data_186D8;
    return self;
}

RankGroup* fn_1_230770(RankGroup* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_2307B0(RankGroup* self) {
    clearGroup(self);
}

void fn_1_2307E0(RankGroup* self) {
    fn_1_22F6A8(self, lbl_1_data_186BC);
    randomizeFractions(self, lbl_1_rodata_131B0[0], lbl_1_data_186C0);
}

void fn_1_2308DC(RankGroup* self) {}

#pragma force_active on
static const u32 bottomColors[] = {0xff0000ff, 0xff8000ff};
extern const u32 lbl_1_rodata_131F4[] = {0xffff00ff};
#pragma force_active reset
void fn_1_2308E0(RankGroup* self) {
    fn_1_22F6D4(self, lbl_1_rodata_131B0[0]);
}

}
extern "C" {
void* lbl_1_data_186C4[] = {
    0,
    0,
    (void*)fn_1_22F00C,
    (void*)fn_1_22F04C,
    (void*)fn_1_22F088
};
void* lbl_1_data_186D8[] = {
    0,
    0,
    (void*)fn_1_230770,
    (void*)fn_1_2307B0,
    (void*)fn_1_23093C,
    (void*)fn_1_230934,
    (void*)fn_1_22F384,
    (void*)fn_1_230930,
    (void*)fn_1_23092C,
    (void*)fn_1_2307E0,
    (void*)fn_1_2308DC,
    (void*)fn_1_2308E0,
    (void*)OS_getCurrentContext,
    (void*)fn_1_230920
};
void* lbl_1_data_18710[] = {
    0,
    0,
    (void*)fn_1_2303C0,
    (void*)fn_1_230400,
    (void*)fn_1_230944,
    (void*)fn_1_230934,
    (void*)fn_1_22F384,
    (void*)fn_1_230448,
    (void*)fn_1_230458,
    (void*)fn_1_230600,
    (void*)fn_1_2306FC,
    (void*)fn_1_230700,
    (void*)fn_1_230430,
    (void*)fn_1_23043C
};
void* lbl_1_data_18748[] = {
    0,
    0,
    (void*)fn_1_22F804,
    (void*)fn_1_22F844,
    (void*)fn_1_230954,
    (void*)fn_1_23094C,
    (void*)fn_1_22F384,
    (void*)fn_1_230104,
    (void*)fn_1_230114,
    (void*)fn_1_230250,
    (void*)fn_1_23034C,
    (void*)fn_1_230350,
    (void*)fn_1_22F874,
    (void*)fn_1_22F880
};
void* lbl_1_data_18780[] = {
    0,
    0,
    (void*)fn_1_22F2F0,
    (void*)fn_1_22F330,
    0,
    (void*)fn_1_230934,
    (void*)fn_1_22F384,
    (void*)fn_1_230930,
    (void*)fn_1_23092C,
    (void*)fn_1_230964,
    (void*)fn_1_230960,
    (void*)fn_1_23095C,
    0,
    0
};
}
