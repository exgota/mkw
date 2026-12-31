#pragma explicit_zero_data on
extern "C" {
extern const unsigned int lbl_1_rodata_12FC8[1] __attribute__((aligned(8))) = {0x00000000};
extern const unsigned int lbl_1_rodata_12FCC[1] = {0x3F333333};
extern const unsigned int lbl_1_rodata_12FD0[1] __attribute__((aligned(8))) = {0x3F800000};
extern const unsigned int lbl_1_rodata_12FD4[4] = {0x3DCCCCCD, 0x34000000, 0x41700000, 0xBF800000};
extern const unsigned int lbl_1_rodata_12FE4[1] = {0x44BB8000};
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
}
using namespace AI;

// The disposer precedes the manager's virtual table.
struct Disposer { void* table; u8 links[12]; };
struct VirtualManager : Disposer { virtual void destroy(int); };
struct Object { virtual void destroy(int); virtual void init(); virtual void update(); virtual void add(int); };
struct Controller : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update();
};
struct ExtendedDriving : CPUDriving { virtual void v48(); virtual void v4C(); virtual void setAdjustment(int); };
struct AIManager : Manager {
    Object* objects;
    Controller* battle;
    int frame;
};
#pragma force_active on
static const int defaultMode[] = {2, 0, 0};
#pragma force_active reset
extern "C" {
extern void* lbl_1_data_183F0[], *lbl_1_data_183FC[];
AIManager* spInstance__Q25Enemy9AIManager;
void __ct__Q23EGG8DisposerFv(void*);
void __dt__Q23EGG8DisposerFv(void*, int);
void* __nw__FUl(u32);
void __dl__FPv(void*);
AIManager* AiHolder_construct(AIManager*);
void AiHolder_initEngineClassAndCpuMode(Manager*);
Params* AiParams_construct(void*, int);
bool AiHolder_isSpecialItemMode(Manager*);
RankManager* __ct__Q22AI11RankManagerFv(void*);
void* AIEnemyRouteHolder_construct(void*);
Object* fn_1_229984(void*);
Controller* __ct__Q25Enemy13AIBattleTeamsFv(void*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
bool isRealLocal__Q25Enemy2AIFv(KartAIController*);
bool isCPU__Q25Enemy2AIFv(KartAIController*);
void fn_1_231104(RankManager*, KartAIController*);
void AIEnemyRouteHolder_addKartAIController(void*, KartAIController*);
bool fn_1_229A60(Object*, int);
void fn_1_2296C8(Manager*);
void fn_1_22BFD8(void*);
void fn_1_22BFDC(void*);
void init__Q25Enemy13AIBattleTeamsFv(Controller*);
void update__Q25Enemy13AIBattleTeamsFv(Controller*);
int fn_1_2314C4(RankManager*);
void fn_1_2312A0(RankManager*,int);
int AiHolder_getBestPreviousScore(Manager*, bool);
u32 nextU32__Q24Util6RandomFUl(void*, u32);
float nextF32__Q24Util6RandomFf(void*, float);
}
static inline void destroyManager() {
    AIManager* instance = spInstance__Q25Enemy9AIManager;
    if (instance) {
        spInstance__Q25Enemy9AIManager = 0;
        if (instance) ((VirtualManager*)instance)->destroy(1);
    }
}
static inline void destroyDisposer(Disposer* self) {
    if (self) {
        self->table = lbl_1_data_183FC;
        destroyManager();
        __dt__Q23EGG8DisposerFv(self, 0);
    }
}
static inline bool isTimeTrialMode() {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 2 || mode == 5) result = true;
    return result;
}
static inline void addLocal(Manager* self, KartAIController* kart) {
    for (int i = 0; i < 12; i++) {
        if (!self->humans[i]) {
            self->humans[i] = kart;
            break;
        }
    }
}
static inline void initDriving(Manager* self) {
    CPUDriving* driving;
    for (int i = 0; i < self->playerCount; i++) {
        driving = self->players[i]->player->driving;
        Group* group = driving->getRank()->group;
        int kind = group ? group->kind() : 0;
        *(int*)&driving->getCalculator()->info = kind;
    }
}
static inline void updateDriving(Manager* self, RankManager* ranks) {
    int adjustment = fn_1_2314C4(ranks);
    for (int i = 0; i < self->playerCount; i++) {
        ((ExtendedDriving*)self->players[i]->player->driving)->setAdjustment(adjustment);
    }
}

extern "C" bool isAwardsOrCredits(Manager*);

extern "C" {
Disposer* AiHolder_disposer__dt(Disposer* self, int flag) {
    if (self) {
        self->table = lbl_1_data_183FC;
        destroyManager();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

AIManager* AiHolder_initStaticInstance() {
    if (!spInstance__Q25Enemy9AIManager) {
        AIManager* instance = (AIManager*)__nw__FUl(sizeof(AIManager));
        if (instance) instance = AiHolder_construct(instance);
        spInstance__Q25Enemy9AIManager = instance;
    }
    return spInstance__Q25Enemy9AIManager;
}

void AiHolder_destroyStaticInstance() {
    destroyManager();
}

__declspec(noinline) AIManager* AiHolder_construct(AIManager* self) {
    *(void**)&self->unk00[0x10] = lbl_1_data_183F0;
    __ct__Q23EGG8DisposerFv(self);
    *(void**)self = lbl_1_data_183FC;
    self->playerCount = -1;
    self->engineClass = -1;
    self->difficulty = -1;
    self->timeTrial = false;
    self->ranks = 0;
    self->routes = 0;
    self->params = 0;
    self->objects = 0;
    self->battle = 0;
    self->frame = 0;
    self->playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
    self->timeTrial = isTimeTrialMode();
    for (int i = 0; i < 12; i++) {
        self->players[i] = 0;
        self->humans[i] = 0;
    }
    AiHolder_initEngineClassAndCpuMode(self);
    Params* params = (Params*)__nw__FUl(0x14);
    if (params) params = AiParams_construct(params, self->difficulty);
    self->params = params;
    self->difficulty = params->difficulty;
    if (AiHolder_isSpecialItemMode(self)) {
        RankManager* ranks = (RankManager*)__nw__FUl(0x194);
        if (ranks) ranks = __ct__Q22AI11RankManagerFv(ranks);
        self->ranks = ranks;
    }
    void* routes = __nw__FUl(0x38);
    if (routes) routes = AIEnemyRouteHolder_construct(routes);
    self->routes = routes;
    Object* objects = (Object*)__nw__FUl(0x34);
    if (objects) objects = fn_1_229984(objects);
    self->objects = objects;
    bool offlineBattle = false;
    System::RaceConfig::Settings::GameMode mode =
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    if (mode == 3) offlineBattle = true;
    if (offlineBattle) {
        Controller* battle = (Controller*)__nw__FUl(0xd0);
        if (battle) battle = __ct__Q25Enemy13AIBattleTeamsFv(battle);
        self->battle = battle;
    }
    return self;
}

AIManager* AiHolder_destroy(AIManager* self, int flag) {
    if (self) {
        *(void**)&self->unk00[0x10] = lbl_1_data_183F0;
        if (self->battle) {
            if (self->battle) self->battle->destroy(1);
            self->battle = 0;
        }
        if (self->params) {
            if (self->params) ((Object*)self->params)->destroy(1);
            self->params = 0;
        }
        if (self->ranks) {
            if (self->ranks) ((Controller*)self->ranks)->destroy(1);
            self->ranks = 0;
        }
        if (self->routes) ((Object*)self->routes)->destroy(1);
        self->routes = 0;
        if (self->objects) self->objects->destroy(1);
        self->objects = 0;
        destroyDisposer((Disposer*)self);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void AiHolder_insert(AIManager* self, KartAIController* kart) {
    int index = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    self->players[index] = kart;
    if (isRealLocal__Q25Enemy2AIFv(kart)) addLocal(self, kart);
    if (self->ranks) fn_1_231104(self->ranks, kart);
    AIEnemyRouteHolder_addKartAIController(self->routes, kart);
    self->objects->add(index);
}

KartAIController* AiHolder_getPlayer(Manager* self, int index) {
    return self->players[index];
}

KartAIController* AiHolder_getRealPlayer(Manager* self, int index) {
    return self->humans[index];
}

bool fn_1_228F6C(AIManager* self, int id) {
    return fn_1_229A60(self->objects, id);
}

void AiHolder_init(AIManager* self) {
    if (self->ranks) {
        ((Controller*)self->ranks)->init();
        fn_1_2296C8(self);
        initDriving(self);
    }
    fn_1_22BFD8(self->routes);
    self->objects->init();
    if (self->battle) init__Q25Enemy13AIBattleTeamsFv(self->battle);
    self->frame = 0;
}

void AiHolder_update(AIManager* self) {
    if (self->ranks) {
        ((Controller*)self->ranks)->update();
        updateDriving(self, self->ranks);
    }
    fn_1_22BFDC(self->routes);
    self->objects->update();
    if (self->battle) update__Q25Enemy13AIBattleTeamsFv(self->battle);
    self->frame = (self->frame + 1) % 12;
}

int getLocalPlayerCount() {
    return System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount;
}

int AiHolder_getEngineClass(Manager* self) {
    return self->engineClass;
}

int AiHolder_getCpuMode(Manager* self) {
    return self->difficulty;
}

int fn_1_22919C(Manager* self) {
    int value = 0;
    switch (self->difficulty) {
    case 0: value = 0; break;
    case 1: value = 1; break;
    case 2: value = 2; break;
    }
    return value;
}

int fn_1_2291D8(Manager* self) {
    int value = 0;
    switch (self->engineClass) {
    case 0:
        switch (self->difficulty) {
        case 0: value = 0; break;
        case 1: value = 1; break;
        case 2: value = 2; break;
        }
        break;
    case 1:
        switch (self->difficulty) {
        case 0: value = 3; break;
        case 1: value = 4; break;
        case 2: value = 5; break;
        }
        break;
    case 2:
        switch (self->difficulty) {
        case 0: value = 6; break;
        case 1: value = 7; break;
        case 2: value = 8; break;
        }
        break;
    }
    return value;
}

bool isGp(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 0 || mode == 7) result = true;
    return result;
}

bool isVs(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 1) result = true;
    return result;
}

bool isTt(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 2 || mode == 5) result = true;
    return result;
}

bool isMissionTournament(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 4) result = true;
    return result;
}

bool isOnline(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode >= 7 && 10 >= System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) result = true;
    return result;
}

bool isBattle(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if ((u32)(mode - 9) <= 1 || mode == 3) result = true;
    return result;
}

bool isOfflineBattle(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 3) result = true;
    return result;
}

bool AiHolder_isBallonBattle(Manager* self) {
    return System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0;
}

bool AiHolder_isCoinRunners(Manager* self) {
    return System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1;
}

bool AiHolder_isTT2(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 2 || mode == 5) result = true;
    return result;
}

__declspec(noinline) bool AiHolder_isSpecialItemMode(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result;
    switch (mode) {
    case 0: case 1: result = true; break;
    case 2: case 3: case 5: result = false; break;
    case 4:
        if (self->params->parameter == 1) result = false;
        else result = true;
        break;
    default: result = true; break;
    }
    bool online = false;
    if (mode >= 7 && static_cast<const System::RaceConfig*>(System::RaceConfig::spInstance)->mRaceScenario.mSettings.mGameMode <= 10) online = true;
    if (online || isAwardsOrCredits(self)) result = false;
    return result;
}

bool isTeamsEnabled__Fv() {
    return (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags & 2) != 0;
}

bool FUN_80739880__Fv() {
    return false;
}

bool isAwardsOrCredits(Manager* self) {
    int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
    bool result = false;
    if (mode == 11 || mode == 12) result = true;
    return result;
}

void AiHolder_getRealPlayerCountPerTeam(Manager* self, int* red, int* blue) {
    for (int i = 0; i < 12; i++) {
        KartAIController* kart = self->humans[i];
        if (!kart) continue;
        u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
        int team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[id].mTeam;
        if (team == 0) ++*red;
        else if (team == 1) ++*blue;
    }
}

u32 getRandU32__Q25Enemy9AIManagerFUl(Manager* self, u32 range) {
    if (self->timeTrial) return range / 2;
    return nextU32__Q24Util6RandomFUl(System::RaceManager::spInstance->random1, range);
}


float fn_1_2295B8(Manager* self, float range) {
    if (self->timeTrial) return 0.5f * range;
    return nextF32__Q24Util6RandomFf(System::RaceManager::spInstance->random1, range);
}


__declspec(noinline) void AiHolder_initEngineClassAndCpuMode(Manager* self) {
    int engine = System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass;
    int cpu = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCpuMode;
    switch (engine) {
    case 0: self->engineClass = 0; break;
    case 1: self->engineClass = 1; break;
    case 2: self->engineClass = 2; break;
    }
    if (isGp(self)) {
        if (engine == 0) self->difficulty = 0;
        else if (engine == 1) self->difficulty = 1;
        else self->difficulty = 2;
    }
    else {
        if (cpu == 0) self->difficulty = 0;
        else if (cpu == 1) self->difficulty = 1;
        else self->difficulty = 2;
    }
}

__declspec(noinline) void fn_1_2296C8(Manager* self) {
    int human = AiHolder_getBestPreviousScore(self, false);
    int cpu = AiHolder_getBestPreviousScore(self, true);
    int difference = human - cpu;
    if (isTeamsEnabled__Fv()) fn_1_2312A0(self->ranks, 2);
    else if (difference <= -4) fn_1_2312A0(self->ranks, 1);
    else if (difference <= 3) fn_1_2312A0(self->ranks, 2);
    else fn_1_2312A0(self->ranks, 3);
}

static inline void initPlayerDriving(KartAIController* kart) {
    CPUDriving* driving;
    Group* group;
    int kind;
        driving = kart->player->driving;
        group = driving->getRank()->group;
        kind = group ? group->kind() : 0;
        *(int*)&driving->getCalculator()->info = kind;
}
void fn_1_229774(Manager* self) {
    for (int i = 0; i < self->playerCount; i++) {
        initPlayerDriving(self->players[i]);
    }
}

__declspec(noinline) int AiHolder_getBestPreviousScore(Manager* self, bool cpu) {
    u8 count = self->playerCount;
    int best = 0;
    for (u8 i = 0; i < count; i++) {
        KartAIController* kart = self->players[i];
        int score = System::RaceConfig::spInstance->mRaceScenario.mPlayers[i].mPreviousScore;
        if ((cpu ? isCPU__Q25Enemy2AIFv(kart) : isRealLocal__Q25Enemy2AIFv(kart)) && score > best) best = score;
    }
    return best;
}

void fn_1_2298BC(Manager* self, KartAIController* kart) {
    for (int i = 0; i < 12; i++) {
        if (!self->humans[i]) {
            self->humans[i] = kart;
            break;
        }
    }
}

void fn_1_2298F8(Manager* self, RankManager* ranks) {
    int adjustment = fn_1_2314C4(ranks);
    for (int i = 0; i < self->playerCount; i++) {
        ((ExtendedDriving*)self->players[i]->player->driving)->setAdjustment(adjustment);
    }
}

}
extern "C" {
void* lbl_1_data_183F0[] = {0, 0, (void*)AiHolder_destroy};
void* lbl_1_data_183FC[] = {0, 0, (void*)AiHolder_disposer__dt};
}
