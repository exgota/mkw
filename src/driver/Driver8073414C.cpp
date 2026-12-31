// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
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
struct Item : Base {
    virtual void destroy(int); virtual void calc(); virtual void v10(); virtual void v14();
    virtual void init(); virtual void update(); virtual void goal();
    virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40();
    virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50();
    virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60();
    virtual void v64(); virtual bool shouldHold();
    Action waiting, stock, neutral, mushroom, forward, backward, hold, finished;
    Info* info;
    int phase;
    bool use, canHold, forceBack;
    int direction, delay;
    bool atGoal;

    void select(Action& action) {
        ((Util::StateSequencer<Enemy::AIControlBase>*)this)->setNextState((Util::State<Enemy::AIControlBase>*)&action);
    }
};
struct RouteFlags {
    virtual void v08(); virtual void v0C(); virtual bool ready(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual bool blocked();
};
struct Route { u8 unk00[12]; RouteFlags* flags; };
struct Inventory {
    u8 unk00[0x58];
    int roulette;
    u8 unk5C[0x30];
    int item;
    u8 unk90[0x38];
    int heldObject, heldItem;
    u8 unkD0[0x34];
    int count;
    u8 unk108[0x100];
    bool disabled;
    u8 unk209[0x3f];
    bool holding() const {
        bool result = false;
        if (heldObject != 16 && !disabled) result = true;
        return result;
    }
};
struct ItemManager { u8 unk00[0x14]; Inventory* inventories; };
struct Behavior { int unk00, object; u8 unk08[0x14]; };
struct Callback { int offset, slot, table; };
}

extern "C" {
extern ItemManager* spInstance__Q24Item11ItemManager;
extern Manager* spInstance__Q25Enemy9AIManager;
extern Behavior sBehaviors__Q24Item12ItemBehavior[];
extern Callback __ptmf_null;
extern u8 __vt__Q24Util9StateBase[];
extern void *lbl_1_data_17D78[], *lbl_1_data_17DE4[], *lbl_1_data_17E50[];
void KartAIBase_construct(Item*);
void stateExitAfterGoal__Q25Enemy8AIEngineFv();
void setAction__Q25Enemy6AIInfoFUs(Info*, int);
bool AIBase_hasSameActions(Item*, Action*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
void setStickY__Q26System18KPadRaceInputStateFUc(Input*, u8);
bool fn_1_234868(void*);
int AiHolder_getCpuMode(Manager*);
int getLocalPlayerCount(Manager*);
KartAIController* AiHolder_getRealPlayer(Manager*, int);
bool isSameTeam__Q25Enemy2AIFPQ25Enemy2AI(KartAIController*, KartAIController*);
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
int fn_1_22B6C4(Route*);
void fn_1_22B4FC(Route*, int);
bool fn_1_22B504(Route*);
bool isSwitchingPath__Q25Enemy13AIPathHandlerFv(Route*);
Item* __ct__Q25Enemy10AIItemBaseFRCQ25Enemy6AIInfo(Item*, Info*) __attribute__((never_inline));
void fn_1_223A70(Item*) __attribute__((never_inline));
void fn_1_223CB0(Item*) __attribute__((never_inline));
int fn_1_224404(Item*, int) __attribute__((never_inline));
int fn_1_22450C(Item*, bool) __attribute__((never_inline));

extern short lbl_1_data_17CA0, lbl_1_data_17CA2;
static inline ItemManager* getItemManager(ItemManager* manager) { return manager; }
static inline Inventory* getInventories(Inventory* players) { return players; }
static inline Inventory* getInventory(Inventory* inv) { return inv; }
struct InventoryRef { Inventory* value; };
struct HeldStatus { bool held; };
static inline bool present(InventoryRef ref) { return ref.value->holding(); }
static inline bool isPresent(HeldStatus status) { return status.held; }
static inline bool hasObject(Inventory* inv) {
    if (inv->heldObject != 16 && !inv->disabled) return true;
    return false;
}
static inline Input* getInput(Input* input) { return input; }
static inline u8 playerIndex(u8 id) { return id; }
static inline Item* getController(Item* controller) { return controller; }
static inline bool checkInventory(Inventory* inv, int& item) {
    if (inv->item != 20) {
        item = inv->item;
        return true;
    }
    return false;
}

static inline bool isHeld(Inventory& inv) {
    bool holding = false;
    if (inv.heldObject != 16 && !inv.disabled) holding = true;
    return holding;
}
static inline Inventory& inventory(u8 id) {
    ItemManager* manager = getItemManager(spInstance__Q24Item11ItemManager);
    Inventory* players = getInventories(manager->inventories);
    return players[id];
}
static inline u8 playerId(Item* self) {
    return getPlayerIdx__Q24Kart15KartObjectProxyCFv(self->info->kart);
}
static inline bool hasItem(Item* self, int& item) {
    int current = inventory(playerId(self)).item;
    if (current != 20) {
        item = current;
        return true;
    }
    return false;
}
static inline bool available(Item* self) {
    return !fn_1_234868(self->info->kart->player->driving->stuck);
}
static inline void press(Item* self) { setAction__Q25Enemy6AIInfoFUs(self->info, 4); }
static inline void resetItem(Item* self) {
    self->phase = 0;
    self->use = false;
    self->canHold = false;
    self->forceBack = false;
    self->direction = 0;
    self->select(self->waiting);
}
static inline void updateItem(Item* self) {
    self->calc();
    self->use = false;
    self->forceBack = false;
}
static inline bool isMushroom(int item) {
    bool result = false;
    if ((item >= 4 && item <= 5) || item == 10) result = true;
    return result;
}
static inline bool repeatMushroom(int item) {
    bool result = false;
    if (item == 5 || item == 10) result = true;
    return result;
}
static inline bool isTriple(int item) {
    bool result = false;
    if (item >= 16 && item <= 18) result = true;
    return result;
}
static inline bool canTrail(int item) {
    bool result = false;
    if (item == 0 || item == 2) result = true;
    return result;
}
static inline void throwItem(Item* self) {
    int item;
    if (!hasItem(self, item)) self->select(self->waiting);
    else if (self->use) {
        switch (self->direction) {
        case 0: press(self); self->select(self->waiting); break;
        case 1: self->select(self->forward); break;
        case 2: self->select(self->backward); break;
        }
    }
}
static inline void useMushroom(Item* self) {
    int item;
    if (!hasItem(self, item)) self->select(self->waiting);
    else if (self->use) {
        press(self);
        if (!repeatMushroom(item)) self->select(self->waiting);
    }
}
static inline void aim(Item* self, u8 stick) {
    u8 id;
    Input* input = self->info->input;
    id = playerId(self);
    setStickY__Q26System18KPadRaceInputStateFUc(input, stick);
    switch (self->phase) {
    case 0: press(self); ++self->phase; break;
    case 1: ++self->phase; break;
    case 2:
        if (isHeld(inventory(id))) self->select(self->stock);
        else self->select(self->waiting);
        break;
    }
}
static inline void holdItem(Item* self) {
    press(self);
    if (self->use) {
        switch (self->direction) {
        case 0: self->select(self->waiting); break;
        case 1: self->select(self->forward); break;
        case 2: self->select(self->backward); break;
        }
    }
}

void fn_1_223D98() {}

void fn_1_223D9C(Item* self) { throwItem(self); }

void fn_1_223E68() {}

void fn_1_223E6C(Item* self) { useMushroom(self); }

void fn_1_223F34() {}

void fn_1_223F38(Item* self) { self->phase = 0; }

#pragma opt_propagation off
void fn_1_223F44(Item* self) {
    u8 id;
    Input* input = self->info->input;
    id = playerId(self);
    setStickY__Q26System18KPadRaceInputStateFUc(input, 12);
    switch (self->phase) {
    case 0: press(self); ++self->phase; break;
    case 1: ++self->phase; break;
    case 2:
        if (isHeld(inventory(id))) self->select(self->stock);
        else self->select(self->waiting);
        break;
    }
}
#pragma opt_propagation reset

void fn_1_224040(Item* self) { self->phase = 0; }

#pragma opt_propagation off
void fn_1_22404C(Item* self) {
    u8 id;
    Input* input = self->info->input;
    id = playerId(self);
    setStickY__Q26System18KPadRaceInputStateFUc(input, 0);
    switch (self->phase) {
    case 0: press(self); ++self->phase; break;
    case 1: ++self->phase; break;
    case 2:
        if (isHeld(inventory(id))) self->select(self->stock);
        else self->select(self->waiting);
        break;
    }
}
#pragma opt_propagation reset

void fn_1_224148() {}

void fn_1_22414C(Item* self) { holdItem(self); }

void fn_1_2241D8() {}

void fn_1_2241DC() {}

Item* __ct__Q25Enemy10AIItemRaceFRCQ25Enemy6AIInfo(Item* self, Info* info) {
    __ct__Q25Enemy10AIItemBaseFRCQ25Enemy6AIInfo(self, info);
    ((Sequencer*)self)->table = lbl_1_data_17D78;
    self->delay = 0;
    self->atGoal = false;
    return self;
}

void* fn_1_224228(void* self, int flag) {
    if (self && flag > 0) ::operator delete(self);
    return self;
}

void fn_1_224268(Item* self) {
    resetItem(self);
    self->delay = 0;
    self->atGoal = false;
}

}

extern "C" {
void fn_1_2242C0();
void fn_1_224304();
void fn_1_224698();
void fn_1_2246A4();
void fn_1_2246BC();
void fn_1_22478C();
void fn_1_224880();
void fn_1_2248C0();
void fn_1_224A58();
void fn_1_224B30();
void fn_1_224D1C();
void fn_1_224D2C();
void fn_1_224D30();
void fn_1_224310();

void* lbl_1_data_17D78[] = {
    0,
    0,
    (void*)fn_1_224228,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::calc,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x10,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x14,
    (void*)fn_1_224268,
    (void*)fn_1_2242C0,
    (void*)fn_1_224304,
    (void*)fn_1_224698,
    (void*)fn_1_2246A4,
    (void*)fn_1_2246BC,
    (void*)fn_1_22478C,
    (void*)fn_1_224880,
    (void*)fn_1_2248C0,
    (void*)fn_1_224A58,
    (void*)fn_1_224B30,
    (void*)fn_1_224D1C,
    (void*)fn_1_223F38,
    (void*)fn_1_223F44,
    (void*)fn_1_224040,
    (void*)fn_1_22404C,
    (void*)fn_1_224D2C,
    (void*)fn_1_224D30,
    (void*)fn_1_2241D8,
    (void*)fn_1_2241DC,
    (void*)fn_1_224310,
};
}
