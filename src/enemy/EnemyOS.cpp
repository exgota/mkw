// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
namespace Util {
template <class T> struct State;
template <class T> struct StateSequencer {
    static void calc();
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
    Info* info;
    int startBoost;
    u8 unk0C[12];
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
struct Entry { Entry() : rank(0), sorted(0) {} Rank* rank; Rank* sorted; };
struct Adjustment { int state; float strength; };
struct RankStates : Sequencer {
    Action ready, wait, change, advantage;
    inline RankStates();
};
struct RankManager : RankStates {
    RankManager();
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
extern "C" {
extern const float lbl_1_rodata_131BC;
extern const int lbl_1_rodata_131F4;
extern void *lbl_1_data_188B4[], *lbl_1_data_188F8[];
extern Manager* spInstance__Q25Enemy9AIManager;
extern RaceManager* spInstance__Q26System11RaceManager;
extern RaceConfig* spInstance__Q26System10RaceConfig;
bool isCPU__Q25Enemy2AIFv(KartAIController*);
bool isTeamsEnabled__Fv();
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceManager*, int);
u8 fn_1_22F120(Rank*);
u8 getLapCount__Q26System11RaceManagerFv(RaceManager*);
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
bool AIBase_hasSameActions(RankManager*, Action*);
void fn_1_231938(RankManager*, bool);
void fn_1_23165C(RankManager*, bool);
void fn_1_22F66C(Group*, int);
void fn_1_23311C(Adjustment*, float);
void fn_1_22F578(Group*);
Rank* fn_1_231E48(RankManager*, int);
Rank* fn_1_231F18(RankManager*, int);
Rank* fn_1_231FE4(RankManager*, int);
static inline bool firstMode() { return spInstance__Q26System10RaceConfig->mode == 0; }
static inline RacePlayer& config(Rank* rank) {
    u8 id = fn_1_22F120(rank);
    return spInstance__Q26System10RaceConfig->players[id];
}
void fn_1_22F360(Group*);
struct SpeedInterface {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual float target();
};
int AiHolder_getCpuMode(Manager*);
int AiHolder_getEngineClass(Manager*);
int getLocalPlayerCount(Manager*);
void AiHolder_getRealPlayerCountPerTeam(Manager*, int*, int*);
float fn_1_2295B8(Manager*, float);
void fn_1_814E4(KartAIController*, int);
float getBaseSpeed__Q24Kart15KartObjectProxyFv(KartAIController*);
void fn_1_22F494(Group*);
void fn_1_22F544(Group*);
void fn_1_2321D0(RankManager*);
void fn_1_232330(RankManager*);
void fn_1_232590(RankManager*);
void fn_1_2324E4(RankManager*, Group*, Group*) __attribute__((never_inline));
void fn_1_231D58(RankManager*, Group*, int, int, int) __attribute__((never_inline));
static inline float clamp(float amount) {
    if (amount > 1.0f) amount = 1.0f;
    else if (amount < 0.0f) amount = 0.0f;
    return amount;
}
static inline void approach(Speed* speed, float base, float bonus, float strength) {
    float target = ((SpeedInterface*)speed)->target();
    float difference = (base + bonus) - target;
    speed->bonus += difference * strength;
}
struct RankSequence : Base {
    virtual void destroy(int);
    virtual void calc();
};
struct ChangingGroup {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void update(int);
};
static inline float value(float input) { return input; }
static inline Rank* getRank(Rank* rank) { return rank; }
static inline RankManager* getManager(RankManager* manager) { return manager; }
static inline Speed* getSpeed(Speed* speed) { return speed; }
static inline int asIndex(int index) { return index; }
static inline void addBonus(Speed* speed, float target) {
    speed->bonus += target - ((SpeedInterface*)speed)->target();
}
enum Selection { Position, Points, Random };
short lbl_1_data_187B8 = 300;
short lbl_1_data_187BA = 300;
short lbl_1_data_187BC = 300;
static float catchupStart = 6400;
static float catchupEnd = 12800;
static float catchupSpeed[] = {8, 10, 12};
static short easyChance = 60, normalChance = 80, hardChance = 80;
static short minDelay = 30, easyEnd = 100, normalEnd = 120, hardEnd = 140;
static short easyMin = 30, easyMax = 50, normalMin = 40, normalMax = 60, hardMin = 50, hardMax = 70;
static float maxBonus[] = {8, 9, 10};
static int intervals[] = {-1, 90, 52};
static float maxAdvantage[] = {8, 10, 12};
static float minAdvantage[] = {2, 3, 4};
static float positionAdvantage[] = {12, 4, -0.5f, -2, -4};
static short maxPosition = 4;
static float distanceStart = 500, distanceEnd = 6400, behindLimit = 8000;
struct Callback { int offset, slot, table; };
static Callback readyUpdate = {0, 0x24, 0x34};
static Callback readyStart = {0, 0x20, 0x34};
static Callback waitUpdate = {0, 0x2c, 0x34};
static Callback waitStart = {0, 0x28, 0x34};
static Callback changeUpdate = {0, 0x34, 0x34};
static Callback changeStart = {0, 0x30, 0x34};
static Callback advantageEnd = {0, 0x40, 0x34};
static Callback advantageUpdate = {0, 0x3c, 0x34};
static Callback advantageStart = {0, 0x38, 0x34};
#pragma section data_type ".data" ".data"
static float initialSpeed = 0.0f;
#pragma section data_type

static inline void updateRanks(RankManager* self) {
    for (int i = 0; i < self->cpuCount; ++i)
        self->cpu[i].rank->update();
    for (int i = 0; i < self->humanCount; ++i)
        self->human[i].rank->update();
}

static inline void updateGaps(RankManager* self) {
    Rank* rank;
    Rank* leader = self->cpu[0].sorted;
    if (!leader) return;
    float distance = value(leader->distance);
    leader->gap = 0.0f;
    for (int i = asIndex(1); i < self->cpuCount; ++i) {
        rank = self->cpu[i].sorted;
        float gap = distance - value(rank->distance);
        if (gap < 0.0f) gap = 0.0f;
        rank->gap = gap;
    }
}

static inline bool lastLap(RankManager* self) {
    Rank* rank = self->human[0].sorted;
    if (rank) {
        u8 id = fn_1_22F120(rank);
        u8 laps = getLapCount__Q26System11RaceManagerFv(spInstance__Q26System11RaceManager);
        u8 current = spInstance__Q26System11RaceManager->players[id]->lap;
        if (current == laps)
            return true;
    }
    return false;
}

static inline void assignTargets(RankManager* self, Group* group) {
    int target = group->start;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].sorted;
        if (rank->group == group)
            rank->target = target++;
    }
}

static inline void assignGroup(RankManager* self, Group* group, int count, int selection) {
    Rank* rank;
    for (int i = 0; i < count; ++i) {
        switch (selection) {
        case 0: rank = fn_1_231E48(self, -1); break;
        case 1: rank = fn_1_231F18(self, -1); break;
        case 2: rank = fn_1_231FE4(self, -1); break;
        }
        if (rank) {
            rank->group = group;
            group->add(rank);
        }
    }
}

static inline int countGroup(RankManager* self, Group* group, int team) {
    int count = 0;
    bool filter = team >= 0;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].rank;
        if (filter && team != config(rank).team) continue;
        if (rank->group == group) ++count;
    }
    return count;
}
static inline void updateAdjustment(Adjustment* self) {
    switch (self->state) {
    case 1:
        self->strength = 1.0f;
        fn_1_23311C(self, self->strength);
        break;
    case 2:
        self->strength -= 0.0008f;
        if (self->strength < 0.0f) {
            self->strength = 0.0f;
            self->state = 0;
        }
        fn_1_23311C(self, self->strength);
        break;
    }
}

static inline int randomDuration(short& start, short& end) {
    short range = end - start;
    int delay = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, range);
    return (start + delay) * 60;
}
void KartAIBase_construct(RankStates*);
Group* fn_1_22F7C4(void*);
Group* fn_1_230384(void*);
Group* fn_1_230734(void*);
extern Callback __ptmf_null;

static inline void initAction(Action& action) {
    action.table = lbl_1_data_188F8;
    action.owner = 0;
    action.start = 0;
    action.update = 0;
    action.end = 0;
}
static inline void configureAction(Action& action, RankManager* owner, Callback start, Callback update, Callback end) {
    action.owner = owner;
    *(Callback*)&action.start = start;
    *(Callback*)&action.update = update;
    *(Callback*)&action.end = end;
}

int OS_getCurrentContext() { return lbl_1_rodata_131F4; }

float fn_1_230920() { return lbl_1_rodata_131BC; }

void fn_1_23092C() {}

void fn_1_230930() {}

int fn_1_230934() { return 0; }

int fn_1_23093C() { return 3; }

int fn_1_230944() { return 2; }

int fn_1_23094C(Group* group) { return group->difficulty; }

int fn_1_230954() { return 1; }

void fn_1_23095C() {}

void fn_1_230960() {}

void fn_1_230964() {}

}

inline AI::RankStates::RankStates() {
    RankStates* self = this;
    KartAIBase_construct(self);
    self->table = lbl_1_data_188B4;
    initAction(self->ready);
    initAction(self->wait);
    initAction(self->change);
    initAction(self->advantage);
}

AI::RankManager::RankManager() {
    RankManager* self = this;
    self->top = 0;
    self->middle = 0;
    self->bottom = 0;
    self->cpuCount = 0;
    self->humanCount = 0;
    self->timer = 0;
    self->adjustment = 0;
    Group* top = (Group*)::operator new(0x30);
    if (top) top = fn_1_22F7C4(top);
    self->top = top;
    Group* middle = (Group*)::operator new(0x2c);
    if (middle) middle = fn_1_230384(middle);
    self->middle = middle;
    Group* bottom = (Group*)::operator new(0x2c);
    if (bottom) bottom = fn_1_230734(bottom);
    self->bottom = bottom;
    self->adjustment = (Adjustment*)::operator new(sizeof(Adjustment));
    configureAction(self->ready, self, readyStart, readyUpdate, __ptmf_null);
    configureAction(self->wait, self, waitStart, waitUpdate, __ptmf_null);
    configureAction(self->change, self, changeStart, changeUpdate, __ptmf_null);
    configureAction(self->advantage, self, advantageStart, advantageUpdate, advantageEnd);
}

extern "C" {

void* fn_1_230FD4(void* self, int flag) {
    if (self && flag > 0)
        ::operator delete(self);
    return self;
}

RankManager* fn_1_231014(RankManager* self, int flag) {
    if (self) {
        self->table = lbl_1_data_188B4;
        if (self->top) self->top->destroy(1);
        self->top = 0;
        if (self->middle) self->middle->destroy(1);
        self->middle = 0;
        if (self->bottom) self->bottom->destroy(1);
        self->bottom = 0;
        if (self->adjustment) ::operator delete(self->adjustment);
        self->adjustment = 0;
        if (flag > 0) ::operator delete(self);
    }
    return self;
}

void fn_1_231104(RankManager* self, KartAIController* kart) {
    if (isCPU__Q25Enemy2AIFv(kart)) {
        Entry& entry = self->cpu[self->cpuCount];
        entry.rank = kart->player->driving->getRank();
        ++self->cpuCount;
    } else {
        Entry& entry = self->human[self->humanCount];
        entry.rank = kart->player->driving->getRank();
        ++self->humanCount;
    }
}

void fn_1_2311B4(RankManager* self) {
    self->top->init();
    self->middle->init();
    self->bottom->init();
    Adjustment* adjustment = self->adjustment;
    adjustment->state = 0;
    adjustment->strength = 1.0f;
    if (isTeamsEnabled__Fv())
        fn_1_231938(self, firstMode());
    else
        fn_1_23165C(self, firstMode());
    self->phase = 0;
    self->timer = 0;
    self->duration = 0;
    self->unk188 = 0;
    self->active = true;
    self->setNext(&self->ready);
}

void fn_1_2312A0(RankManager* self, int difficulty) {
    self->top->difficulty = difficulty;
}

void fn_1_2312AC(RankManager* self) {
    if (self->cpuCount > 0) {
        updateRanks(self);
        fn_1_2321D0(self);
        fn_1_232330(self);
        fn_1_232590(self);
        updateGaps(self);
        ((RankSequence*)self)->calc();
        updateAdjustment(self->adjustment);
        ++self->timer;
    }
}

Rank* fn_1_231450(RankManager* self, unsigned player) {
    Rank* result = 0;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].rank;
        if (player == fn_1_22F120(rank)) {
            result = rank;
            break;
        }
    }
    return result;
}

Rank* fn_1_2314C4(RankManager* self) { return self->human[0].sorted; }

Rank* fn_1_2314CC(RankManager* self) { return self->cpu[0].sorted; }

Rank* fn_1_2314D4(RankManager* self, int index) { return self->cpu[index].sorted; }

void fn_1_2314E4(RankManager* self) {
    fn_1_22F578(self->top);
    fn_1_22F578(self->middle);
    fn_1_22F578(self->bottom);
}

bool isStateSpeedAdvantage__Q25Enemy13AIRankManagerFv(RankManager* self) {
    return AIBase_hasSameActions(self, &self->advantage);
}

void fn_1_23152C(RankManager* self) {
    for (int i = 0; i < self->cpuCount; ++i)
        self->cpu[i].rank->update();
    for (int i = 0; i < self->humanCount; ++i)
        self->human[i].rank->update();
}

bool fn_1_2315CC() { return firstMode(); }

bool fn_1_2315E4(RankManager* self) {
    Rank* rank = self->human[0].sorted;
    if (rank) {
        u8 id = fn_1_22F120(rank);
        u8 laps = getLapCount__Q26System11RaceManagerFv(spInstance__Q26System11RaceManager);
        u8 current = spInstance__Q26System11RaceManager->players[id]->lap;
        if (current == laps)
            return true;
    }
    return false;
}

void fn_1_23165C(RankManager* self, bool first) {
    int total = spInstance__Q25Enemy9AIManager->playerCount;
    int selection;
    int count = total - getLocalPlayerCount(spInstance__Q25Enemy9AIManager);
    if (count > 12) count = 12;
    else if (count < 0) count = 0;
    int sizes[13][3] = {
        {0, 0, 0},
        {1, 0, 0},
        {1, 1, 0},
        {1, 1, 1},
        {2, 1, 1},
        {2, 2, 1},
        {2, 2, 2},
        {3, 2, 2},
        {3, 3, 2},
        {3, 3, 3},
        {3, 4, 3},
        {3, 5, 3},
        {3, 6, 3}
    };
    int top = sizes[count][0];
    int middle = sizes[count][1];
    int bottom = sizes[count][2];
    if (top > 0) {
        selection = first ? Position : Points;
        assignGroup(self, self->top, top, selection);
        self->top->start = 1;
        fn_1_22F494(self->top);
    }
    if (middle > 0) {
        assignGroup(self, self->middle, middle, first ? Position : Random);
        self->middle->start = top + 1;
        fn_1_22F544(self->middle);
    }
    if (bottom > 0) {
        assignGroup(self, self->bottom, bottom, first ? Position : Random);
        self->bottom->start = top + middle + 1;
        fn_1_22F544(self->bottom);
    }
}

void fn_1_231938(RankManager* self, bool first) {
    int topRed, topBlue, middleRed, middleBlue, bottomRed, bottomBlue;
    int count = getLocalPlayerCount(spInstance__Q25Enemy9AIManager);
    topRed = 0;
    topBlue = 0;
    middleRed = 0;
    middleBlue = 0;
    bottomRed = 0;
    bottomBlue = 0;
    int red = 0, blue = 0;
    AiHolder_getRealPlayerCountPerTeam(spInstance__Q25Enemy9AIManager, &red, &blue);
    switch (count) {
    case 0: {
        int sizes[1][6] = {
            {2, 2, 2, 2, 2, 2}
        };
        topRed = sizes[0][0];
        topBlue = sizes[0][1];
        middleRed = sizes[0][2];
        middleBlue = sizes[0][3];
        bottomRed = sizes[0][4];
        bottomBlue = sizes[0][5];
        break;
    }
    case 1: {
        int sizes[2][6] = {
            {2, 1, 2, 2, 2, 2},
            {1, 2, 2, 2, 2, 2}
        };
        topRed = sizes[red][0];
        topBlue = sizes[red][1];
        middleRed = sizes[red][2];
        middleBlue = sizes[red][3];
        bottomRed = sizes[red][4];
        bottomBlue = sizes[red][5];
        break;
    }
    case 2: {
        int sizes[3][6] = {
            {2, 0, 2, 2, 2, 2},
            {1, 1, 2, 2, 2, 2},
            {0, 2, 2, 2, 2, 2}
        };
        topRed = sizes[red][0];
        topBlue = sizes[red][1];
        middleRed = sizes[red][2];
        middleBlue = sizes[red][3];
        bottomRed = sizes[red][4];
        bottomBlue = sizes[red][5];
        break;
    }
    case 3: {
        int sizes[4][6] = {
            {3, 0, 2, 2, 1, 1},
            {2, 1, 2, 2, 1, 1},
            {1, 2, 2, 2, 1, 1},
            {0, 3, 2, 2, 1, 1}
        };
        topRed = sizes[red][0];
        topBlue = sizes[red][1];
        middleRed = sizes[red][2];
        middleBlue = sizes[red][3];
        bottomRed = sizes[red][4];
        bottomBlue = sizes[red][5];
        break;
    }
    case 4: {
        int sizes[5][6] = {
            {3, 0, 2, 1, 1, 1},
            {2, 0, 2, 2, 1, 1},
            {1, 1, 2, 2, 1, 1},
            {0, 2, 2, 2, 1, 1},
            {0, 3, 1, 2, 1, 1}
        };
        topRed = sizes[red][0];
        topBlue = sizes[red][1];
        middleRed = sizes[red][2];
        middleBlue = sizes[red][3];
        bottomRed = sizes[red][4];
        bottomBlue = sizes[red][5];
        break;
    }
    }
    int top = topRed + topBlue;
    int middle = middleRed + middleBlue;
    int bottom = bottomRed + bottomBlue;
    if (top > 0) {
        fn_1_231D58(self, self->top, topRed, topBlue, 0);
        self->top->start = 1;
        fn_1_22F494(self->top);
    }
    if (middle > 0) {
        Group* group = self->middle;
        fn_1_231D58(self, group, middleRed, middleBlue, first ? Position : Random);
        self->middle->start = top + 1;
        fn_1_22F544(self->middle);
    }
    if (bottom > 0) {
        Group* group = self->bottom;
        fn_1_231D58(self, group, bottomRed, bottomBlue, first ? Position : Random);
        self->bottom->start = top + middle + 1;
        fn_1_22F544(self->bottom);
    }
}

void fn_1_231C98(RankManager* self, Group* group, int count, int selection) {
    Rank* rank;
    for (int i = 0; i < count; ++i) {
        switch (selection) {
        case 0: rank = fn_1_231E48(self, -1); break;
        case 1: rank = fn_1_231F18(self, -1); break;
        case 2: rank = fn_1_231FE4(self, -1); break;
        }
        if (rank) {
            rank->group = group;
            group->add(rank);
        }
    }
}

void fn_1_231D58(RankManager* self, Group* group, int red, int blue, int selection) {
    int count;
    Rank* rank;
    for (int i = 0; i < 2; ++i) {
        count = blue;
        if (i == 0) count = red;
        int team = i != 0;
        for (int j = 0; j < count; ++j) {
            switch (selection) {
            case 0: rank = fn_1_231E48(self, team); break;
            case 1: rank = fn_1_231F18(self, team); break;
            case 2: rank = fn_1_231FE4(self, team); break;
            }
            if (rank) {
                rank->group = group;
                group->add(rank);
            }
        }
    }
}

Rank* fn_1_231E48(RankManager* self, int team) {
    bool filter = team >= 0;
    RankManager* cursor = self;
    int best = 99;
    Rank* result = 0;
    for (int i = 0; i < self->cpuCount; cursor = (RankManager*)((u8*)cursor + 8), ++i) {
        Rank* rank = cursor->cpu[0].rank;
        if (filter && team != config(rank).team) continue;
        if (rank->group) continue;
        int position = spInstance__Q26System11RaceManager->players[fn_1_22F120(rank)]->position;
        if (best > position) {
            best = position;
            result = rank;
        }
    }
    return result;
}

Rank* fn_1_231F18(RankManager* self, int team) {
    bool filter = team >= 0;
    int best = -1;
    Rank* result = 0;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].rank;
        if (filter && team != config(rank).team) continue;
        if (rank->group) continue;
        int points = config(rank).points;
        if (best < points) {
            best = points;
            result = rank;
        }
    }
    return result;
}

Rank* fn_1_231FE4(RankManager* self, int team) {
    Rank* result = 0;
    int index;
    bool filter;
    int seen;
    int i;
    Rank* rank;
    int count = countGroup(self, 0, team);
    if (!count) return 0;
    filter = team >= 0;
    index = asIndex(getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, count));
    seen = 0;
    for (i = 0; i < self->cpuCount; ++i) {
        rank = self->cpu[i].rank;
        if (filter && team != config(rank).team) continue;
        if (rank->group) continue;
        if (index == seen) {
            result = rank;
            break;
        }
        ++seen;
    }
    return result;
}

int fn_1_23212C(RankManager* self, Group* group, int team) {
    int count = 0;
    bool filter = team >= 0;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].rank;
        if (filter && team != config(rank).team) continue;
        if (rank->group == group) ++count;
    }
    return count;
}

void fn_1_2321D0(RankManager* self) {
    Rank* rank;

    int count;
    int i;
    Rank* order[12] = {};
    for (i = 0; i < self->cpuCount; ++i) {
        rank = self->cpu[i].rank;
        if (rank->initialRank >= 0)
            order[rank->initialRank - 1] = rank;
    }
    count = 0;
    for (int j = 0; j < 12; ++j) {
        if (order[j]) {
            order[j]->initialRank = count + 1;
            self->cpu[count].sorted = order[j];
            ++count;
        }
    }
}

void fn_1_232330(RankManager* self) {
    Rank* rank;
    int i;
    Rank* order[12] = {};
    for (i = 0; i < self->humanCount; ++i) {
        rank = self->human[i].rank;
        if (rank->initialRank >= 0)
            order[rank->initialRank - 1] = rank;
    }
    int count = 0;
    for (i = 0; i < 12; ++i) {
        if (order[i]) {
            self->human[count].sorted = order[i];
            ++count;
        }
    }
}

void fn_1_232444(RankManager* self) {
    Rank* rank;
    Rank* leader = getRank(self->cpu[0].sorted);
    if (!leader) return;
    float distance = value(leader->distance);
    leader->gap = 0.0f;
    for (int i = 1; i < self->cpuCount; ++i) {
        rank = self->cpu[i].sorted;
        float gap = distance - value(rank->distance);
        if (gap < 0.0f) gap = 0.0f;
        rank->gap = gap;
    }
}

void fn_1_2324A0() {}

void fn_1_2324A4(RankManager* self, Group* group) {
    int target = group->start;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].sorted;
        if (rank->group == group)
            rank->target = target++;
    }
}

void fn_1_2324E4(RankManager* self, Group* first, Group* second) {
    int count = first->count;
    fn_1_22F360(first);
    fn_1_22F360(second);
    int assigned = 0;
    for (int i = 0; i < self->cpuCount; ++i) {
        Rank* rank = self->cpu[i].sorted;
        if (rank->group == first || rank->group == second) {
            Group* group = assigned < count ? first : second;
            rank->group = group;
            group->add(rank);
            ++assigned;
        }
    }
}

void fn_1_232590(RankManager* self) {
    int last = self->humanCount - 1;
    int engine = AiHolder_getEngineClass(spInstance__Q25Enemy9AIManager);
    if (last < 0) return;
    Rank* cpu = self->cpu[0].sorted;
    Rank* human = self->human[last].sorted;
    if (!cpu) return;
    float cpuDistance = cpu->distance;
    float humanDistance = human->distance;
    float delta = humanDistance - cpuDistance;
    if (delta > *(const float*)&catchupStart) {
        float amount = clamp((delta - catchupStart) / (catchupEnd - catchupStart));
        float bonus = initialSpeed + amount * (catchupSpeed[engine] - initialSpeed);
        for (int i = 0; i < self->cpuCount; ++i)
            self->cpu[i].rank->speed->bonus += bonus;
    }
}

void fn_1_2326AC(RankManager* self, int count, float target) {
    Speed* speed;
    RankManager* cursor = self;
    for (int i = 0; i < count; cursor = (RankManager*)((u8*)cursor + sizeof(Entry)), ++i) {
        Rank* rank = getRank(cursor->cpu[0].sorted);
        if (rank) {
            speed = getSpeed(rank->speed);
            addBonus(speed, target);
        }
    }
}

float fn_1_232750() { return 0.0f; }

void fn_1_23275C(RankManager* self) {
    int mode = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
    int roll = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    int chance = -1;
    switch (mode) {
    case 0: chance = easyChance; break;
    case 1: chance = normalChance; break;
    case 2: chance = hardChance; break;
    }
    self->active = chance > roll;
}

void fn_1_23280C(RankManager* self) {
    if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(spInstance__Q26System11RaceManager, 2))
        self->setNext(&self->wait);
}

void fn_1_232858(RankManager* self) {
    int delay = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, lbl_1_data_187BA);
    self->duration = lbl_1_data_187B8 + delay;
}

void fn_1_2328A4(RankManager* self) {
    int first = self->top->count + 1;
    fn_1_22F66C(self->middle, first);
    fn_1_22F66C(self->bottom, first);
    if (self->timer > self->duration)
        self->setNext(&self->change);
}

void fn_1_232914(RankManager* self) {
    fn_1_2324E4(self, self->middle, self->bottom);
    assignTargets(self, self->top);
    assignTargets(self, self->middle);
    assignTargets(self, self->bottom);
    self->top->initChange();
    self->middle->initChange();
    int mode = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
    short range = 0;
    switch (mode) {
    case 0: range = easyEnd - minDelay; break;
    case 1: range = normalEnd - minDelay; break;
    case 2: range = hardEnd - minDelay; break;
    }
    if (range < 0) range = 0;
    int delay = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, range);
    self->duration = (minDelay + delay) * 60;
}

void fn_1_232ACC(RankManager* self) {
    int first = self->top->count + 1;
    ((ChangingGroup*)self->top)->update(1);
    ((ChangingGroup*)self->middle)->update(first);
    fn_1_22F66C(self->bottom, first);
    if (self->timer % lbl_1_data_187BC == 0)
        fn_1_2324E4(self, self->middle, self->bottom);
    if (self->active && AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager) <= 1 && lastLap(self))
        self->active = false;
    bool advance = false;
    if (self->active && self->timer > self->duration)
        advance = true;
    if (advance)
        self->setNext(&self->advantage);
}

void fn_1_232C2C(RankManager* self) {
    int i;
    int engine;
    Rank* rank;
    self->top->v24();
    self->middle->v24();
    self->bottom->v24();
    engine = AiHolder_getEngineClass(spInstance__Q25Enemy9AIManager);
    float limit = maxBonus[engine];
    for (i = 0; i < self->cpuCount; ++i) {
        rank = self->cpu[i].rank;
        rank->speed->rankBonus = (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, limit);
    }
    int duration = 0;
    switch (AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager)) {
    case 0: duration = randomDuration(easyMin, easyMax); break;
    case 1: duration = randomDuration(normalMin, normalMax); break;
    case 2: duration = randomDuration(hardMin, hardMax); break;
    }
    self->duration = self->timer + duration;
    Adjustment* adjustment = self->adjustment;
    if (adjustment->state == 0) adjustment->state = 1;
    self->unk188 = intervals[engine];
    self->phase = 0;
}

void fn_1_232E08(RankManager* self) {
    self->top->v28();
    self->middle->v28();
    self->bottom->v28();
    switch (self->phase) {
    case 0:
        if (self->timer > self->duration) {
            Adjustment* adjustment = self->adjustment;
            if (adjustment->state == 1) adjustment->state = 2;
            ++self->phase;
        }
        if (self->unk188 > 0 && self->timer % self->unk188 == 0) {
            for (int i = 0; i < self->humanCount; ++i)
                fn_1_814E4(self->human[i].rank->info->kart, 1);
        }
        break;
    case 1:
        for (int i = 0; i < self->cpuCount; ++i) {
            Speed* speed = self->cpu[i].rank->speed;
            float bonus = speed->rankBonus - 0.005f;
            if (bonus < 0.0f) bonus = 0.0f;
            speed->rankBonus = bonus;
        }
        if (self->timer > self->duration + 1200)
            self->setNext(&self->change);
        break;
    }
}

void fn_1_232F90(RankManager* self) {
    self->top->reset();
    self->middle->reset();
    self->bottom->reset();
    for (int i = 0; i < self->cpuCount; ++i)
        self->cpu[i].rank->speed->rankBonus = 0.0f;
    self->active = false;
}

void fn_1_233030() {}

void* fn_1_233034(void* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void fn_1_233074(Adjustment* self) {
    self->state = 0;
    self->strength = 1.0f;
}

void fn_1_23308C(Adjustment* self) {
    if (self->state == 0) self->state = 1;
}

void fn_1_2330A4(Adjustment* self) {
    if (self->state == 1) self->state = 2;
}

void fn_1_2330BC(Adjustment* self) { updateAdjustment(self); }

void fn_1_23311C(Adjustment*, float strength) {
    float base, bonus, second, third;
    RankManager* self = getManager(spInstance__Q25Enemy9AIManager->ranks);
    Rank* human = self->human[0].sorted;
    Rank* cpu = self->cpu[0].sorted;
    if (!human) return;
    if (!cpu) return;
    
    u8 id = fn_1_22F120(human);
    int position = spInstance__Q26System11RaceManager->players[id]->position;
    if (position > maxPosition) return;
    float distance = cpu->distance;
    float humanDistance = human->distance;
    float gap = humanDistance - distance;
    second = -1.0f;
    third = -1.0f;
    if (!(gap > -behindLimit)) return;
    if (position == 1) {
        int engine = AiHolder_getEngineClass(spInstance__Q25Enemy9AIManager);
        float high = maxAdvantage[engine];
        float low = minAdvantage[engine];
        float amount = clamp((gap - distanceStart) / (distanceEnd - distanceStart));
        bonus = low + amount * (high - low);
        second = 0.5f * bonus;
        third = 0.2f * bonus;
    } else {
        bonus = positionAdvantage[position];
    }
    base = getBaseSpeed__Q24Kart15KartObjectProxyFv(human->info->kart);
    Speed* speed = cpu->speed;
    approach(speed, base, bonus, strength);
    Rank* next = self->cpu[1].sorted;
    if (next && second > 0.0f) {
        Speed* speed = next->speed;
        approach(speed, base, second, strength);
    }
    Rank* last = self->cpu[2].sorted;
    if (last && third > 0.0f) {
        Speed* speed = last->speed;
        approach(speed, base, third, strength);
    }
}

void fn_1_233378(Action* action) {
    if (action->start) (((Action*)action->owner)->*action->start)();
}

void fn_1_2333C0(Action* action) {
    (((Action*)action->owner)->*action->update)();
}

void fn_1_2333F0(Action* action) {
    if (action->end) (((Action*)action->owner)->*action->end)();
}

typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
void* lbl_1_data_188B4[] = {
    0, 0, (void*)fn_1_231014, (void*)Sequence::calc, (void*)Sequence::vf_0x10, (void*)Sequence::vf_0x14,
    (void*)fn_1_2311B4, (void*)fn_1_2312AC, (void*)fn_1_23275C, (void*)fn_1_23280C,
    (void*)fn_1_232858, (void*)fn_1_2328A4, (void*)fn_1_232914, (void*)fn_1_232ACC,
    (void*)fn_1_232C2C, (void*)fn_1_232E08, (void*)fn_1_232F90
};
void* lbl_1_data_188F8[] = {
    0, 0, (void*)fn_1_230FD4, (void*)fn_1_233378, (void*)fn_1_2333C0, (void*)fn_1_2333F0,
    0, 0, 0, 0, 0, 0
};

}
