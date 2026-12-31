// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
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

extern "C" {
extern Manager* spInstance__Q25Enemy9AIManager;
extern void* lbl_1_data_18670[];
void __dl__FPv(void*);
int AiHolder_getCpuMode(Manager*);
u32 getRandU32__Q25Enemy9AIManagerFUl(Manager*, u32);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
ActionParams* AiParams_getAction(Params*, int);
ActionParams* fn_1_22EF74(ParamActionCalculator*);
void setDoTrick__Q25Enemy17AIProbabilityBaseFb();
int getStartBoostLevel__Q25Enemy17AIProbabilityBaseFv(ParamActionCalculator*);
}

extern "C" {
ParamActionCalculator* AIParamActionCalculator_construct(ParamActionCalculator* self, Info* info) {
    self->group = 0;
    self->startBoost = 0;
    self->table = lbl_1_data_18670;
    self->info = info;
    self->unk10 = 0;
    return self;
}

ParamActionCalculator* AIParamActionCalculator_destroy(ParamActionCalculator* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void AIParamActionCalculator_init(ParamActionCalculator* self) {
    self->drift = false;
    if (((u32**)self->info->kart->pointers)[1][5] & 0x10) self->enabled = false;
    else self->enabled = true;
}

void AIParamActionCalculator_calcStartBoost(ParamActionCalculator* self) {
    int difficulty = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
    bool leader = self->group == 1;
    u8 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    int boost = 0;
    ActionParams* params = fn_1_22EF74(self);
    if (random < params->rocketBoost) {
        u32 amount = (u8) getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 3);
        switch (difficulty) {
        case 0:
            boost = 3;
            if (!leader) boost = amount + 1;
            break;
        case 1:
            boost = 4;
            if (!leader) boost = amount + 2;
            break;
        case 2:
            boost = 5;
            if (!leader) boost = amount + 3;
            break;
        }
    }
    else if (random < params->rocketBoost + params->burnout) boost = -1;
    self->startBoost = boost;
}

bool AIParamActionCalculator_calcGotDrift(ParamActionCalculator* self, bool drifting) {
    if (drifting) {
        if (self->drift) return false;
    }
    else {
        self->drift = false;
        return false;
    }
    self->drift = true;
    u32 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    return (u8)random < params->drift;
}

bool AIParamActionCalculator_calcGotMT(ParamActionCalculator* self) {
    u8 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    if (self->enabled && random < params->miniTurbo) return true;
    return false;
}

bool AIParamActionCalculator_calcGotTrick(ParamActionCalculator* self) {
    u32 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    return (u8)random < params->trick;
}

bool AIParamActionCalculator_calcGotWheelie(ParamActionCalculator* self) {
    u32 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    return (u8)random < params->wheelie;
}

bool AIParamActionCalculator_calcGotParamAction6(ParamActionCalculator* self) {
    u32 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    return (u8)random < params->unk06;
}

bool AIParamActionCalculator_calcGotParamAction7(ParamActionCalculator* self) {
    u32 random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    ActionParams* params = fn_1_22EF74(self);
    return (u8)random < params->unk07;
}

ActionParams* fn_1_22EF74(ParamActionCalculator* self) {
    u8 player = getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->info->kart);
    int position = (u8)System::RaceManager::spInstance->players[player]->position;
    return AiParams_getAction(spInstance__Q25Enemy9AIManager->params, position - 1);
}

}
extern "C" {
void* lbl_1_data_18670[] = {
    0, 0, (void*)AIParamActionCalculator_destroy, (void*)AIParamActionCalculator_init, (void*)AIParamActionCalculator_calcStartBoost, (void*)setDoTrick__Q25Enemy17AIProbabilityBaseFb,
    (void*)getStartBoostLevel__Q25Enemy17AIProbabilityBaseFv, (void*)AIParamActionCalculator_calcGotDrift, (void*)AIParamActionCalculator_calcGotMT,
    (void*)AIParamActionCalculator_calcGotTrick, (void*)AIParamActionCalculator_calcGotWheelie, (void*)AIParamActionCalculator_calcGotParamAction6, (void*)AIParamActionCalculator_calcGotParamAction7, 0
};
}
