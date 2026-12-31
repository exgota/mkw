// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceManager.hpp>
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
void __dl__FPv(void*);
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
static inline Inventory& inventoryRef(Inventory& inv) { return inv; }
static inline int value(int x) { return x; }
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

void fn_1_2242C0(Item* self) { updateItem(self); }

void fn_1_224304(Item* self) { self->atGoal = true; }

bool fn_1_224310(Item* self) {
    Rank* rank = self->info->kart->player->driving->getRank();
    bool result = false;
    if (rank && rank->group && rank->group->kind() == 1) {
        int mode = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
        int roll = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
        switch (mode) {
        case 0: result = false; break;
        case 1: result = roll < 25; break;
        case 2: result = roll < 60; break;
        }
    }
    return result;
}

int fn_1_224404(Item* self, int position) {
    int count;
    KartAIController* kart;
    Manager* manager = spInstance__Q25Enemy9AIManager;
    kart = self->info->kart;
    count = getLocalPlayerCount(manager);
    if (count > 4) count = 4;
    else if (count < 0) count = 0;
    if (count > 0) {
        int index = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, count);
        for (int i = 0; i < count; ++i) {
            KartAIController* other = AiHolder_getRealPlayer(manager, index);
            u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(other);
            int delta = position - (u8)System::RaceManager::spInstance->players[id]->position;
            if (!isSameTeam__Q25Enemy2AIFPQ25Enemy2AI(kart, other)) {
                if (delta == 1) return 1;
                if (delta == -1) return 2;
            }
            ++index;
            index %= count;
        }
    }
    return 0;
}

int fn_1_22450C(Item* self, bool held) {
    int direction;
    u8 id = playerId(self);
    int position = (u8)System::RaceManager::spInstance->players[id]->position;
    int count = spInstance__Q25Enemy9AIManager->playerCount;
    direction = 0;
    if (position == 1) direction = 2;
    else if (position == count) direction = 1;
    else {
        int roll = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
        int mode = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
        bool fixed = held ? inventory(id).heldObject == 1 : inventory(id).item == 1;
        if (fixed) direction = 0;
        else switch (mode) {
        case 0: direction = 0; break;
        case 1: {
            int choice = fn_1_224404(self, position);
            if (!choice) direction = 0;
            else {
                if (roll < 80) choice = 0;
                direction = choice;
            }
            break;
        }
        case 2: {
            int choice = fn_1_224404(self, position);
            if (!choice) direction = 0;
            else {
                if (roll < 20) choice = 0;
                direction = choice;
            }
            break;
        }
        }
    }
    return direction;
}

void fn_1_224698(Item* self) { self->phase = 0; }

void fn_1_2246A4(Item* self) {
    if (self->atGoal) self->select(self->finished);
    else fn_1_223A70(self);
}

#pragma opt_propagation off
void fn_1_2246BC(Item* self) {
    short* delays = &lbl_1_data_17CA0;
    u8 id = playerId(self);
    Inventory& inv = inventory(id);
    int count = 0;
    bool holding = isHeld(inv);
    if (holding) count = inv.count;
    if (count == 3) {
        int wait = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, delays[3]);
        self->delay = delays[2] + wait;
    } else {
        int wait = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, delays[5]);
        self->delay = delays[4] + wait;
    }
}
#pragma opt_propagation reset

#pragma opt_propagation off
void fn_1_22478C(Item* self) {
    if (isHeld(inventory(playerId(self))) && available(self)) {
        self->direction = 0;
        self->delay = value(self->delay) - 1;
        if (self->forceBack) {
            self->use = true;
            self->direction = 2;
        } else if (self->delay < 0) {
            self->use = true;
            self->direction = fn_1_22450C(self, true);
        }
    }
    fn_1_223CB0(self);
}
#pragma opt_propagation reset

void fn_1_224880(Item* self) {
    self->delay = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, lbl_1_data_17CA2);
}

void fn_1_2248C0(Item* self) {
    int item;
    if (hasItem(self, item) && available(self)) {
        --self->delay;
        if (self->forceBack) {
            if ((u32)item <= 3 || item == 6) {
                self->use = true;
                self->direction = 2;
            }
        } else if (self->delay < 0) {
            self->use = true;
            self->direction = fn_1_22450C(self, false);
        }
    }
    throwItem(self);
}

void fn_1_224A58(Item* self) {
    self->delay = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, lbl_1_data_17CA2);
    Route* route;
    int item;
    bool stocked = hasItem(self, item);
    route = self->info->route;
    int mode = fn_1_22B6C4(route);
    if (stocked) {
        bool golden = false;
        if (item == 10) golden = true;
        if (golden) fn_1_22B4FC(route, 0);
        else fn_1_22B4FC(route, mode);
    }
}

void fn_1_224B30(Item* self) {
    int item;
    if (hasItem(self, item) && available(self)) {
        Route* route = self->info->route;
        bool enabled = fn_1_22B504(route);
        bool switching = isSwitchingPath__Q25Enemy13AIPathHandlerFv(route);
        bool use = false;
        if (!route->flags->blocked()) {
            if (--self->delay < 0) use = true;
        }
        if (enabled && switching && route->flags->ready()) use = true;
        if (use) {
            self->use = true;
            if (repeatMushroom(item)) self->delay = lbl_1_data_17CA0;
        }
    }
    useMushroom(self);
}

void fn_1_224D1C(Item* self) { fn_1_22B4FC(self->info->route, 0); }

void fn_1_224D2C() {}

void fn_1_224D30(Item* self) {
    int item;
    if (hasItem(self, item) && available(self)) {
        self->use = true;
        self->direction = fn_1_22450C(self, false);
    }
    holdItem(self);
}

}
