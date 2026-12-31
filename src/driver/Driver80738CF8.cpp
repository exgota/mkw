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

namespace EGG { template<typename T> struct Math { static T sqrt(T); }; }
namespace CharacterExtra {
struct Vector { float x, y, z; };
struct Move { u8 pad[0x74]; Vector direction; };
struct Target { KartAIController* kart; int kind; };
struct Look { Target* target; KartAIController* kart; int timer; float weight; };
struct LookCharacter : Sequencer { Action actions[10]; Info* info; Target* target; KartAIController* targetKart; int timer; float weight; };
struct Model {
    u8 pad[0x2a8];
    Vector position;
    float unk2B4, weight;
    int mode;
    void start(int next, float value) { if (!mode || mode == next) { weight = value; mode = next; } }
    void reset() { if (mode == 1) mode = 0; }
};
struct VirtualCharacter : Base {
    virtual void v8();
    virtual void vc();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual bool findTarget(Target*);
    virtual bool inRange(KartAIController*, float);
};
inline Look& look(Character* self) { return *(Look*)((u8*)self + 0x1f4); }
inline bool distracted(Character* self) { return *((u8*)self + 0x20c); }
inline u32 flags(KartAIController* kart) { return ((u32**)kart->pointers)[1][3]; }
extern "C" {
void __ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(Character*, Info*);
Character* AICharacter_destroy(Character*, int);
void AICharacter_init(Character*);
void __dl__FPv(void*);
extern void* lbl_1_data_18258[];
extern void* lbl_1_data_181C0[];
extern void* lbl_1_data_18128[];
extern float lbl_1_data_17EF4[];
extern float lbl_1_data_17F48[];
extern s16 lbl_1_data_17EF0[];
extern s16 lbl_1_data_17F4C, lbl_1_data_17F4E, lbl_1_data_17F50;
extern float lbl_1_bss_5500;
extern const float lbl_1_rodata_12FC8, lbl_1_rodata_12FE4;
extern Manager* spInstance__Q25Enemy9AIManager;
KartAIController* AiHolder_getPlayer(Manager*, int);
Move* kartMove__Q24Kart15KartObjectProxyFv(KartAIController*);
Vector* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
Vector VEC3_sub(const Vector*, const Vector*);
Model* kartModel__Q24Kart15KartObjectProxyFv(KartAIController*);
int nextU32__Q24Util6RandomFUl(void*, u32);
}
}

extern "C" {
void AICharacterActions_onStart(Action* self) {
    if (self->start) (((Action*)self->owner)->*self->start)();
}
void AICharacterActions_update(Action* self) {
    (((Action*)self->owner)->*self->update)();
}
void AICharacterActions_onEnd(Action* self) {
    if (self->end) (((Action*)self->owner)->*self->end)();
}
}
