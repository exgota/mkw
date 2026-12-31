// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceConfig.hpp>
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
}
using namespace AI;

#pragma force_active on
static const u32 parameterDimensions[] = {8, 12, 3, 32, 3, 128};
static const int actionFields = 8;
static const int playerSlots = 12;
#pragma force_active reset
extern "C" {
extern void* lbl_1_data_18438[];
extern void* spInstance__Q26System15ResourceManager;
void* __construct_new_array(void*, void*, void*, u32, u32);
float* getFile__Q26System15ResourceManagerFlPCcPUl(void*, int, const char*, u32*);
bool isGp();
bool isVs();
void AiParams_load(Params*, int);
void AiParams_loadAction(Params*, float*, int);
void fn_1_22AC18(Params*, float*);
void fn_1_22ABBC(Params*, SpeedParams*, int, int, int);
}
static inline void setSpeed(Params* self, SpeedParams& speed) {
    SpeedParams* out = self->speed;
    out->advantage = speed.advantage;
    out->bias = speed.bias;
    out->baseSpeed = speed.baseSpeed;
}

extern "C" {
Params* AiParams_construct(Params* self, int difficulty) {
    self->table = lbl_1_data_18438;
    self->speed = 0;
    self->actions = 0;
    self->parameter = 0;
    self->difficulty = difficulty;
    self->speed = (SpeedParams*)::operator new(sizeof(SpeedParams));
    self->actions = (ActionParams*)__construct_new_array(::operator new[](16 + playerSlots * sizeof(ActionParams)), 0, 0, sizeof(ActionParams), playerSlots);
    AiParams_load(self, difficulty);
    return self;
}

Params* AiParams_destroy(Params* self, int flag) {
    if (self) {
        self->table = lbl_1_data_18438;
        ::operator delete(self->speed);
        self->speed = 0;
        if (self->actions) ::operator delete[]((u8*)self->actions - 16);
        self->actions = 0;
        if (flag > 0) ::operator delete(self);
    }
    return self;
}

SpeedParams* AiParams_getSpeed(Params* self) {
    return self->speed;
}

ActionParams* AiParams_getAction(Params* self, int index) {
    return &self->actions[index];
}

float* AiParams_loadParamFile(Params* self, int archive, const char* name) {
    return getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, archive, name, 0);
}

__declspec(noinline) void AiParams_load(Params* self, int difficulty) {
    float* overrideFile = AiParams_loadParamFile(self, 1, "AIParam/AIParam.bas");
    int level = 2;
    int course = 0;
    int group = 0;
    if (overrideFile) {
        float* speed = AiParams_loadParamFile(self, 1, "AIParam/AIParam.bas");
        setSpeed(self, *(SpeedParams*)speed);
        fn_1_22AC18(self, speed);
        AiParams_loadAction(self, AiParams_loadParamFile(self, 1, "AIParam/AIParam.baa"), 0);
        return;
    }
    System::RaceConfig::Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
    int track = settings.mCourseId;
    int mirror = settings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_MIRROR;
    int engine = settings.mEngineClass;
    int cpu = settings.mCpuMode;
    if (track < 32) {
        course = track;
        if (isGp()) {
            group = 0;
            if (mirror) level = 3;
            else if (engine == 0) level = 0;
            else if (engine == 1) level = 1;
            else if (engine == 2) level = 2;
        }
        else if (isVs()) {
            if (engine == 0) group = 1;
            else if (engine == 1) group = 2;
            else if (engine == 2) group = 3;
            if (cpu == 0) level = 0;
            else if (cpu == 1) level = 1;
            else if (cpu == 2) level = 2;
        }
    }
    float* speed = AiParams_loadParamFile(self, 0, "kartAISpdParam.bin");
    fn_1_22ABBC(self, (SpeedParams*)speed, group, level, course);
    switch (difficulty) {
    case 0: group = 0; break;
    case 1: group = 1; break;
    case 2: group = 2; break;
    }
    AiParams_loadAction(self, AiParams_loadParamFile(self, 0, "kartAIActionParam.bin"), group);
}

void fn_1_22ABBC(Params* self, SpeedParams* table, int group, int level, int course) {
    int index;
    if (group == 0) index = level + (course + group * 32) * 4;
    else {
        index = 128;
        index += (course + (group - 1) * 32) * 3 + level;
    }
    table += index;
    setSpeed(self, *table);
}

void fn_1_22AC18(Params* self, float* data) {
    self->parameter = (int)data[3];
    self->difficulty = (int)data[4];
    int value = self->difficulty;
    if (value > 2) value = 2;
    else if (value < 0) value = 0;
    self->difficulty = value;
}

__declspec(noinline) void AiParams_loadAction(Params* self, float* data, int difficulty) {
    int start = difficulty * (actionFields * playerSlots);
    float* row = data + start;
    for (int i = 0; i < 12; i++) {
        ActionParams& action = self->actions[i];
        action.rocketBoost = (int)row[0];
        action.burnout = (int)row[1];
        action.drift = (int)row[2];
        action.miniTurbo = (int)row[3];
        action.trick = (int)row[4];
        action.wheelie = (int)row[5];
        action.unk06 = (int)row[6];
        action.unk07 = (int)row[7];
        row += actionFields;
    }
}

}
extern "C" { void* lbl_1_data_18438[] = {0, 0, (void*)AiParams_destroy, 0}; }
