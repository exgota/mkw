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

struct Vec3 {
    float x, y, z;
    void set(const Vec3& v) { x = v.x; y = v.y; z = v.z; }
};
struct ObjectCheck {
    void* table;
    KartAIController* kart;
    int index, probability;
};
struct ObjectChecks { void* table; ObjectCheck* checks[12]; };
struct Reaction {
    Vec3 origin, position, obstacle;
    float strength, chance;
    int state;
};
struct ObjectView {
    virtual void destroy(int);
    virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1c(); virtual void v20(); virtual u16 type();
    char pad04[0x2c];
    Vec3 position;
};
struct ItemView { u8 pad00[0x44]; Vec3 position; u8 pad50[0x28]; u32 flags; };
struct CollisionTable { u8 pad00[0xc]; s16** rows; s16* types; };
struct MapObjects { u8 pad00[0x10]; CollisionTable* collisions; };
#pragma force_active on
static const float zero[] = {0.0f};
#pragma force_active reset
extern "C" {
float lbl_1_data_18408 = 400.0f;
float lbl_1_data_1840C = 600.0f;
extern void* lbl_1_data_18410[], *lbl_1_data_18428[];
extern void* spInstance__Q24Kart17KartObjectManager;
extern Manager* spInstance__Q25Enemy9AIManager;
extern void* spInstance__13BoxColManager;
extern MapObjects* spInstance__13MapObjManager;
void* __nw__FUl(u32);
void __dl__FPv(void*);
KartAIController* getObject__Q24Kart17KartObjectManagerFl(void*, int);
int AiHolder_getCpuMode(Manager*);
void initIterators__13BoxColManagerFRCQ23EGG8Vector3ffUl(void*, const Vec3*, float, u32);
ObjectView* nextObject__13BoxColManagerFv(void*);
ItemView* nextItem__13BoxColManagerFv(void*);
s16 getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(KartAIController*);
bool canBounce__Q24Item7ItemObjCFv(ItemView*);
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, u32);
ObjectCheck* fn_1_229C50(ObjectCheck*, int);
void fn_1_229CB0(ObjectCheck*);
int fn_1_229FD0(ObjectCheck*, Reaction*);
bool fn_1_22A230(ObjectCheck*, Reaction*);
bool fn_1_22A2C0(ObjectCheck*, Reaction*);
bool fn_1_22A4CC(ObjectCheck*, Reaction*);
bool fn_1_22A5E0(ObjectCheck*, Reaction*);
bool fn_1_22A77C(ObjectCheck*, const Vec3*, const Vec3*);
}

static inline bool findItem(ObjectCheck* self, Reaction* reaction) {
    u32* state = ((u32**)self->kart->pointers)[1];
    if ((state[2] & 0x80000000) || (state[3] & 0x8000)) return false;
    ItemView* item;
    bool found = false;
    while ((item = nextItem__13BoxColManagerFv(spInstance__13BoxColManager))) {
        if (!fn_1_22A77C(self, &reaction->position, &item->position)) continue;
        if (canBounce__Q24Item7ItemObjCFv(item) && (item->flags & 8)) {
            reaction->chance = 1.0f;
            reaction->strength = 0.6f;
            reaction->obstacle.set(item->position);
            found = true;
            break;
        }
    }
    return found;
}

static inline int chooseReaction(ObjectCheck* self, Reaction* reaction) {
    int result;
    bool found;
    if (fn_1_22A4CC(self, reaction)) found = true;
    else found = findItem(self, reaction);
    if (found) {
        int random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
        if (random < (int)(self->probability * reaction->chance)) result = 1;
        else result = 3;
    }
    else result = 0;
    return result;
}
static inline int evaluateReaction(ObjectCheck* self, Reaction* reaction) { return chooseReaction(self, reaction); }

extern "C" {
ObjectChecks* fn_1_229984(ObjectChecks* self) {
    self->table = lbl_1_data_18410;
    for (int i = 0; i < 12; i++) self->checks[i] = 0;
    return self;
}

ObjectChecks* fn_1_2299C8(ObjectChecks* self, int flag) {
    if (self) {
        self->table = lbl_1_data_18410;
        for (int i = 0; i < 12; i++) {
            if (self->checks[i]) {
                if (self->checks[i]) ((ObjectView*)self->checks[i])->destroy(1);
                self->checks[i] = 0;
            }
        }
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

bool fn_1_229A60(ObjectChecks* self, int id) {
    bool result = false;
    switch (id) {
    case 0xcc: case 0xd6: case 0xd7: case 0xd8: case 0xdb: case 0xde:
    case 0xe2: case 0xe5: case 0xe7: case 0xe8: case 0xe9: case 0xea:
    case 0x191: case 0x193: case 0x196: case 0x197: case 0x199:
    case 0x1a4: case 0x1a8: case 0x203:
        result = true;
        break;
    }
    return result;
}

void fn_1_229B2C(ObjectChecks* self, int index) {
    ObjectCheck* check = (ObjectCheck*)__nw__FUl(sizeof(ObjectCheck));
    if (check) check = fn_1_229C50(check, index);
    self->checks[index] = check;
}

void fn_1_229B98(ObjectChecks* self) {
    for (int i = 0; i < 12; i++) {
        if (self->checks[i]) fn_1_229CB0(self->checks[i]);
    }
}

void fn_1_229C3C(ObjectChecks* self) {}

ObjectCheck* fn_1_229C40(ObjectChecks* self, int index) {
    return self->checks[index];
}

ObjectCheck* fn_1_229C50(ObjectCheck* self, int index) {
    self->table = lbl_1_data_18428;
    self->kart = 0;
    self->index = index;
    self->probability = 0;
    return self;
}

ObjectCheck* fn_1_229C70(ObjectCheck* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_229CB0(ObjectCheck* self) {
    self->kart = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, self->index);
    switch (AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager)) {
    case 0: self->probability = 25; break;
    case 1: self->probability = 50; break;
    case 2: self->probability = 75; break;
    }
}

void fn_1_229D34(ObjectCheck* self, Reaction* reaction) {
    if ((self->index & 1) == (System::RaceManager::spInstance->timer & 1)) {
        float radius = lbl_1_data_18408;
        initIterators__13BoxColManagerFRCQ23EGG8Vector3ffUl(spInstance__13BoxColManager, &reaction->position, radius, 6);
        reaction->state = evaluateReaction(self, reaction);
    }
}

}

// The nested inline functions of fn_1_229FD0 are only here for its registers: the compiler numbers the variables of
// each level separately, and that order decides which value gets which register.
static inline bool isLevelWith(ObjectCheck* self, const Vec3* a, const Vec3* b) {
    float y = b->y - a->y;
    if (y < -lbl_1_data_1840C || y > lbl_1_data_1840C) return false;
    return true;
}

static inline s16 getReaction(const CollisionTable* table, s32 type, s32 column) {
    return table->rows[table->types[type]][(s16)column];
}

static inline bool takeObject(ObjectCheck* self, Reaction* reaction, ObjectView*& object) {
    bool found = false;
    object = nextObject__13BoxColManagerFv(spInstance__13BoxColManager);
    if (object && isLevelWith(self, &reaction->position, &object->position)) {
        u16 type = object->type();
        s16 column = getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(self->kart);
        s16 hit = getReaction(spInstance__13MapObjManager->collisions, type, column);
        if (hit != 0 && hit != 0) { // the second test compiles to nothing
            reaction->chance = 1.5f;
            reaction->strength = 1.5f;
            reaction->obstacle.set(object->position);
            found = true;
        }
    }
    return found;
}

static inline bool findObject(ObjectCheck* self, Reaction* reaction) {
    ObjectView* object;
    return takeObject(self, reaction, object);
}

static inline bool findNearItem(ObjectCheck* self, Reaction* reaction) {
    u32* state = ((u32**)self->kart->pointers)[1];
    if ((state[2] & 0x80000000) || (state[3] & 0x8000)) return false;
    ItemView* item;
    bool found = false;
    while ((item = nextItem__13BoxColManagerFv(spInstance__13BoxColManager))) {
        if (!isLevelWith(self, &reaction->position, &item->position)) continue;
        if (canBounce__Q24Item7ItemObjCFv(item) && (item->flags & 8)) {
            reaction->chance = 1.0f;
            reaction->strength = 0.6f;
            reaction->obstacle.set(item->position);
            found = true;
            break;
        }
    }
    return found;
}

static inline bool findAny(ObjectCheck* self, Reaction* reaction) {
    bool found;
    if (findObject(self, reaction)) found = true;
    else found = findNearItem(self, reaction);
    return found;
}

static inline int react(ObjectCheck* self, Reaction* reaction) {
    int result;
    if (findAny(self, reaction)) {
        int random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
        if (random < (int)(self->probability * reaction->chance)) result = 1;
        else result = 3;
    } else result = 0;
    return result;
}

extern "C" {
int fn_1_229FD0(ObjectCheck* self, Reaction* reaction) { return react(self, reaction); }

bool fn_1_22A230(ObjectCheck* self, Reaction* reaction) {
    int random = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, 100);
    return random < (int)(self->probability * reaction->chance);
}

bool fn_1_22A2C0(ObjectCheck* self, Reaction* reaction) {
    if (fn_1_22A4CC(self, reaction)) return true;
    if (findItem(self, reaction)) return true;
    return false;
}

bool fn_1_22A4CC(ObjectCheck* self, Reaction* reaction) {
    ObjectView* object;
    bool found = false;
    object = nextObject__13BoxColManagerFv(spInstance__13BoxColManager);
    if (object && fn_1_22A77C(self, &reaction->position, &object->position)) {
        u16 type = object->type();
        s16 column = getHitTableColumn__13MapObjManagerFPCQ24Kart15KartObjectProxy(self->kart);
        CollisionTable* table = spInstance__13MapObjManager->collisions;
        if (table->rows[table->types[type]][column]) {
            reaction->chance = 1.5f;
            reaction->strength = 1.5f;
            reaction->obstacle.set(object->position);
            found = true;
        }
    }
    return found;
}

bool fn_1_22A5E0(ObjectCheck* self, Reaction* reaction) {
    u32* state = ((u32**)self->kart->pointers)[1];
    if ((state[2] & 0x80000000) || (state[3] & 0x8000)) return false;
    ItemView* item;
    bool found = false;
    while ((item = nextItem__13BoxColManagerFv(spInstance__13BoxColManager))) {
        if (!fn_1_22A77C(self, &reaction->position, &item->position)) continue;
        if (canBounce__Q24Item7ItemObjCFv(item) && (item->flags & 8)) {
            reaction->chance = 1.0f;
            reaction->strength = 0.6f;
            reaction->obstacle.set(item->position);
            found = true;
            break;
        }
    }
    return found;
}

bool fn_1_22A6F0(ObjectCheck* self, const Vec3* a, const Vec3* b) {
    float x = b->x - a->x;
    if (x < -lbl_1_data_18408 || x > lbl_1_data_18408) return false;
    float z = b->z - a->z;
    if (z < -lbl_1_data_18408 || z > lbl_1_data_18408) return false;
    float y = b->y - a->y;
    if (y < -lbl_1_data_1840C || y > lbl_1_data_1840C) return false;
    return true;
}

bool fn_1_22A77C(ObjectCheck* self, const Vec3* a, const Vec3* b) {
    float y = b->y - a->y;
    if (y < -lbl_1_data_1840C || y > lbl_1_data_1840C) return false;
    return true;
}

}
extern "C" {
void* lbl_1_data_18410[] = {0, 0, (void*)fn_1_2299C8, (void*)fn_1_229B98, (void*)fn_1_229C3C, (void*)fn_1_229B2C};
void* lbl_1_data_18428[] = {0, 0, (void*)fn_1_229C70, 0};
}
