// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceManager.hpp>
#include <util/State.hpp>
namespace Enemy { struct AIControlBase; }

namespace Util {
// The functions are static here so that the tables at the end can hold their address.
template <> struct StateSequencer<Enemy::AIControlBase> {
    void setNextState(State<Enemy::AIControlBase>*);
    static void calc();
    static void vf_0x10();
    static void vf_0x14();
};
}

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
float lbl_1_bss_5500;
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
Character* __ct__Q25Enemy14AILookAtBattleFRCQ25Enemy6AIInfo(Character* self, Info* info) {
    CharacterExtra::__ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(self, info);
    self->table = CharacterExtra::lbl_1_data_18258;
    return self;
}
Character* AICharacterBattle_destroy(Character* self, int flag) {
    if (self) {
        CharacterExtra::AICharacter_destroy(self, 0);
        if (flag > 0) CharacterExtra::__dl__FPv(self);
    }
    return self;
}
void AICharacterBattle_init(Character* self) {
    CharacterExtra::AICharacter_init(self);
    self->setNext(&self->actions[1]);
}
void AICharacterBattle_onStartAction1(Character* self) {}
void fn_1_228274(Character* self) {
    if (CharacterExtra::flags(self->info->kart) & 0x10000000) self->setNext(&self->actions[7]);
    else if (CharacterExtra::distracted(self)) self->setNext(&self->actions[6]);
}
Character* __ct__Q25Enemy14AILookAtUnusedFRCQ25Enemy6AIInfo(Character* self, Info* info) {
    CharacterExtra::__ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(self, info);
    self->table = CharacterExtra::lbl_1_data_181C0;
    return self;
}
Character* AICharacterAwards_destroy(Character* self, int flag) {
    if (self) {
        CharacterExtra::AICharacter_destroy(self, 0);
        if (flag > 0) CharacterExtra::__dl__FPv(self);
    }
    return self;
}
void AICharacterAwards_init(Character* self) {
    CharacterExtra::AICharacter_init(self);
    self->setNext(&self->actions[1]);
}
void AICharacterAwards_onStartAction1(Character* self) {}
void fn_1_228380(Character* self) {
    if (CharacterExtra::flags(self->info->kart) & 0x10000000) self->setNext(&self->actions[7]);
    else if (CharacterExtra::distracted(self)) self->setNext(&self->actions[6]);
}
Character* __ct__Q25Enemy12AILookAtDemoFRCQ25Enemy6AIInfo(Character* self, Info* info) {
    CharacterExtra::__ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(self, info);
    self->table = CharacterExtra::lbl_1_data_18128;
    return self;
}
Character* fn_1_2283F8(Character* self, int flag) {
    if (self) {
        CharacterExtra::AICharacter_destroy(self, 0);
        if (flag > 0) CharacterExtra::__dl__FPv(self);
    }
    return self;
}
void fn_1_228450(Character* self) {
    CharacterExtra::AICharacter_init(self);
    CharacterExtra::look(self).weight = CharacterExtra::lbl_1_data_17EF4[0];
    self->setNext(&self->actions[1]);
}
bool fn_1_228494(Character* self, KartAIController* other, float limit) {
    using namespace CharacterExtra;
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(other), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float dot = delta.z * direction.z + (delta.x * direction.x + delta.y * direction.y);
    float squaredLength = delta.z * delta.z + (delta.x * delta.x + delta.y * delta.y);
    float distance = EGG::Math<float>::sqrt(squaredLength);
    if (dot > lbl_1_rodata_12FC8 && dot < limit && distance < lbl_1_rodata_12FE4) return true;
    return false;
}
bool fn_1_2285AC(Character* self, CharacterExtra::Target* result) {
    using namespace CharacterExtra;
    int count;
    KartAIController* kart;
    Manager* manager = spInstance__Q25Enemy9AIManager;
    kart = self->info->kart;
    count = manager->playerCount;
    bool found = false;
    if (!(flags(kart) & 0x80000)) {
        for (int i = 0; i < count; i++) {
            KartAIController* other = AiHolder_getPlayer(manager, i);
            if (!other || kart == other || (flags(other) & 0x80000)) continue;
            if (((VirtualCharacter*)self)->inRange(other, lbl_1_data_17F48[0])) {
                result->kind = 0;
                found = true;
                result->kart = other;
                break;
            }
        }
    }
    return found;
}
void fn_1_228694(Character* self) {}
void fn_1_228698(Character* self) {
    using namespace CharacterExtra;
    if (((VirtualCharacter*)self)->findTarget(look(self).target)) {
        look(self).kart = look(self).target->kart;
        self->setNext(&self->actions[4]);
    }
    else if (distracted(self)) self->setNext(&self->actions[6]);
}
void fn_1_228710(Character* self) {
    using namespace CharacterExtra;
    s16* params = lbl_1_data_17EF0;
    Util::Random* random = System::RaceManager::spInstance->random2;
    if (nextU32__Q24Util6RandomFUl(random, 100) < params[0x30]) {
        float weight = look(self).weight;
        Model* model = kartModel__Q24Kart15KartObjectProxyFv(self->info->kart);
        model->start(1, weight);
    } else {
        kartModel__Q24Kart15KartObjectProxyFv(self->info->kart)->reset();
    }
    look(self).timer = params[0x2E] + nextU32__Q24Util6RandomFUl(random, (u32)params[0x2F]);
}
void fn_1_2287F0(Character* self) {
    using namespace CharacterExtra;
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(((LookCharacter*)self)->targetKart);
    position.y += lbl_1_bss_5500;
    Model* model = kartModel__Q24Kart15KartObjectProxyFv(self->info->kart);
    if (model->mode == 1) {
        model->position.x = position.x;
        model->position.y = position.y;
        model->position.z = position.z;
    }
    ((LookCharacter*)self)->timer--;
    if (distracted(self)) self->setNext(&self->actions[6]);
    else if (((LookCharacter*)self)->timer < 0) {
        kartModel__Q24Kart15KartObjectProxyFv(self->info->kart)->reset();
        if (!((VirtualCharacter*)self)->inRange(((LookCharacter*)self)->targetKart, lbl_1_data_17F48[0])) self->setNext(&self->actions[1]);
    }
}
void fn_1_228900(Character* self) {
    CharacterExtra::kartModel__Q24Kart15KartObjectProxyFv(self->info->kart)->reset();
}
bool AICharacterAwards_vf_0x94(Character* self) {
    return true;
}
}

extern "C" {
void AICharacter_update();
void AICharacter_vf_0x20();
void AICharacter_startDriving();
void AICharacter_onStartAction0();
void AICharacter_updateAction0();
void AICharacter_onStartAction2();
void AICharacter_updateAction2();
void AICharacter_onEndAction2();
void AICharacter_onStartAction3();
void AICharacter_updateAction3();
void AICharacter_onStartAction5();
void AICharacter_updateAction5();
void AICharacter_onEndAction5();
void AICharacter_onStartAction6();
void AICharacter_updateAction6();
void AICharacter_onEndAction6();
void AICharacter_onStartAction7();
void AICharacter_updateAction7();
void AICharacter_onEndAction7();
void AICharacter_onStartLookAhead();
void AICharacter_updateLookAhead();
void AICharacter_onStartLookAtCamera();
void AICharacter_updateLookAtCamera();
void AICharacter_vf_0x94();
void AICharacter_onStartAction4();
void AICharacter_updateAction4();
void AICharacter_onEndAction4();
void AICharacter_vf_0x8c();
void AICharacter_arePlayersClose();

void* lbl_1_data_18128[] = {
    0,
    0,
    (void*)fn_1_2283F8,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::calc,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x10,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x14,
    (void*)fn_1_228450,
    (void*)AICharacter_update,
    (void*)AICharacter_vf_0x20,
    (void*)AICharacter_startDriving,
    (void*)AICharacter_onStartAction0,
    (void*)AICharacter_updateAction0,
    (void*)fn_1_228694,
    (void*)fn_1_228698,
    (void*)AICharacter_onStartAction2,
    (void*)AICharacter_updateAction2,
    (void*)AICharacter_onEndAction2,
    (void*)AICharacter_onStartAction3,
    (void*)AICharacter_updateAction3,
    (void*)fn_1_228710,
    (void*)fn_1_2287F0,
    (void*)fn_1_228900,
    (void*)AICharacter_onStartAction5,
    (void*)AICharacter_updateAction5,
    (void*)AICharacter_onEndAction5,
    (void*)AICharacter_onStartAction6,
    (void*)AICharacter_updateAction6,
    (void*)AICharacter_onEndAction6,
    (void*)AICharacter_onStartAction7,
    (void*)AICharacter_updateAction7,
    (void*)AICharacter_onEndAction7,
    (void*)AICharacter_onStartLookAhead,
    (void*)AICharacter_updateLookAhead,
    (void*)AICharacter_onStartLookAtCamera,
    (void*)AICharacter_updateLookAtCamera,
    (void*)fn_1_2285AC,
    (void*)fn_1_228494,
    (void*)AICharacter_vf_0x94,
};

void* lbl_1_data_181C0[] = {
    0,
    0,
    (void*)AICharacterAwards_destroy,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::calc,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x10,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x14,
    (void*)AICharacterAwards_init,
    (void*)AICharacter_update,
    (void*)AICharacter_vf_0x20,
    (void*)AICharacter_startDriving,
    (void*)AICharacter_onStartAction0,
    (void*)AICharacter_updateAction0,
    (void*)AICharacterAwards_onStartAction1,
    (void*)fn_1_228380,
    (void*)AICharacter_onStartAction2,
    (void*)AICharacter_updateAction2,
    (void*)AICharacter_onEndAction2,
    (void*)AICharacter_onStartAction3,
    (void*)AICharacter_updateAction3,
    (void*)AICharacter_onStartAction4,
    (void*)AICharacter_updateAction4,
    (void*)AICharacter_onEndAction4,
    (void*)AICharacter_onStartAction5,
    (void*)AICharacter_updateAction5,
    (void*)AICharacter_onEndAction5,
    (void*)AICharacter_onStartAction6,
    (void*)AICharacter_updateAction6,
    (void*)AICharacter_onEndAction6,
    (void*)AICharacter_onStartAction7,
    (void*)AICharacter_updateAction7,
    (void*)AICharacter_onEndAction7,
    (void*)AICharacter_onStartLookAhead,
    (void*)AICharacter_updateLookAhead,
    (void*)AICharacter_onStartLookAtCamera,
    (void*)AICharacter_updateLookAtCamera,
    (void*)AICharacter_vf_0x8c,
    (void*)AICharacter_arePlayersClose,
    (void*)AICharacterAwards_vf_0x94,
};

void* lbl_1_data_18258[] = {
    0,
    0,
    (void*)AICharacterBattle_destroy,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::calc,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x10,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x14,
    (void*)AICharacterBattle_init,
    (void*)AICharacter_update,
    (void*)AICharacter_vf_0x20,
    (void*)AICharacter_startDriving,
    (void*)AICharacter_onStartAction0,
    (void*)AICharacter_updateAction0,
    (void*)AICharacterBattle_onStartAction1,
    (void*)fn_1_228274,
    (void*)AICharacter_onStartAction2,
    (void*)AICharacter_updateAction2,
    (void*)AICharacter_onEndAction2,
    (void*)AICharacter_onStartAction3,
    (void*)AICharacter_updateAction3,
    (void*)AICharacter_onStartAction4,
    (void*)AICharacter_updateAction4,
    (void*)AICharacter_onEndAction4,
    (void*)AICharacter_onStartAction5,
    (void*)AICharacter_updateAction5,
    (void*)AICharacter_onEndAction5,
    (void*)AICharacter_onStartAction6,
    (void*)AICharacter_updateAction6,
    (void*)AICharacter_onEndAction6,
    (void*)AICharacter_onStartAction7,
    (void*)AICharacter_updateAction7,
    (void*)AICharacter_onEndAction7,
    (void*)AICharacter_onStartLookAhead,
    (void*)AICharacter_updateLookAhead,
    (void*)AICharacter_onStartLookAtCamera,
    (void*)AICharacter_updateLookAtCamera,
    (void*)AICharacter_vf_0x8c,
    (void*)AICharacter_arePlayersClose,
    (void*)AICharacter_vf_0x94,
};
}
