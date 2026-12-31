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
}
using namespace AI;

struct PathManager;
struct PathPoint {
    void* table;
    PathManager* manager;
    u8 start, next, current, previous[3];
    int state;
    float position[3], angle, width, offset, bias;
    int player;
};
struct AI::Route {
    u8 pad00[0x14];
    PathPoint* point;
    u8 pad18[8];
    bool active;
};
struct PathManager {
    void* table;
    Route* routes[12];
    int count;
};
extern "C" {
extern void* lbl_1_data_18464[];
float lbl_1_data_18460 = 0.08f;
int lbl_1_bss_5510[12];
}
#pragma force_active on
static const float pathSettings[] = {0.0f, 1.1920929e-7f, -1.0f, 299.0f, 1.9f, 10.0f};
static const float halfSlot[] = {0.5f};
static const int centerFirst[] = {0, 1,-1, 2,-2, 3,-3, 4,-4, 5,-5, 6,-6, 7,-7, 8,-8, 9,-9, 10,-10};
static const int slotOffsets[] = {2,-2, 3,-3, 1,-1, 4,-4, 5,-5, 6,-6, 7,-7, 8,-8, 9,-9, 10,-10};
static const float halfWidth[] = {6.0f};
#pragma force_active reset
static inline int clampSlot(int slot) {
    if (slot > 11) slot = 11;
    else if (slot < 0) slot = 0;
    return slot;
}

extern "C" {
PathManager* AIEnemyRouteHolder_construct(PathManager* self) {
    self->table = lbl_1_data_18464;
    self->count = 0;
    for (int i = 0; i < 12; i++) self->routes[i] = 0;
    return self;
}

PathManager* AIEnemyRouteHolder_destroy(PathManager* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void AIEnemyRouteHolder_addKartAIController(PathManager* self, KartAIController* kart) {
    self->routes[self->count] = kart->player->driving->route;
    self->routes[self->count]->point->manager = self;
    self->count++;
}

void fn_1_22BFD8(PathManager* self) {}

void fn_1_22BFDC(PathManager* self) {}

float fn_1_22BFE0(PathManager* self, PathPoint* point) {
    float offset = point->offset;
    u8 current = point->current;
    PathPoint* other;
    float width = point->width;
    PathManager* cursor = self;
    int* occupied = lbl_1_bss_5510;
    int ownSlot = -1;
    for (int i = 0; i < 12; i++) occupied[i] = 0;
    for (int i = 0; i < self->count; cursor = (PathManager*)((u8*)cursor + 4), i++) {
        Route* route = cursor->routes[0];
        other = route->point;
        if (current != other->current) continue;
        int slot = clampSlot((int)(halfWidth[0] * (other->offset / width) - halfSlot[0]) + 6);
        if (point == other) ownSlot = slot;
        else if (route->active) occupied[slot] = 1;
    }
    if ((u32)ownSlot <= 11 && lbl_1_bss_5510[ownSlot]) {
        for (int i = 0; i < 20; i++) {
            int slot = ownSlot + slotOffsets[i];
        if (slot > 11) slot = 11;
        else if (slot < 0) slot = 0;
            if (!lbl_1_bss_5510[slot]) {
                offset = width * ((halfSlot[0] + (slot - 6)) / halfWidth[0]);
                break;
            }
        }
    }
    return offset;
}

float fn_1_22C18C(PathManager* self) {
    return lbl_1_data_18460;
}

}
extern "C" { void* lbl_1_data_18464[] = {0, 0, (void*)AIEnemyRouteHolder_destroy}; }
#pragma force_active on
static const int pathDimensions[] = {12, 6};
static const float pathScale[] = {6.0f, 0.0f};
#pragma force_active reset
