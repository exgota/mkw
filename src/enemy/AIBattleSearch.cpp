// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

#include "enemy/InfluenceMap.hpp"

namespace Util {
template <class T> struct State;
template <class T> struct StateSequencer {
    static void calc();
    static void vf_0x10();
    static void vf_0x14();
    void reset();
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

/// The destructor calls show that the map is the base of another class here.
struct Search : Enemy::InfluenceMap<u16> {
    Search(const char* name, u16 count, float range, u16 maxPerLink, float radiusScale)
        : Enemy::InfluenceMap<u16>(name, count, range, maxPerLink, radiusScale) {}
};
struct Team { KartAIController* players[6]; int count; };
struct BattleSearch {
    void* table;
    Search* teams[2];
    Search* items;
    int indices[100];
    int count;
    float radius;
    Search* coins;
};
struct ManagerView : Manager { void* objects; void* battle; };
struct Object { void* table; int id; u8 pad08[0x28]; EGG::Vector3f position; };
struct Objects { u8 pad00[0x18]; u16 count; Object** entries; };
struct CoinState { u32 type; u8 pad04[12]; };
struct Coin : Object {
    u8 pad3C[0x124];
    CoinState* states;
    u32 previous, current;
    bool unk16C, active;
    bool visible() {
        bool result = true;
        u32 type = states[current].type;
        if (type != 2 && type != 3) result = false;
        return result;
    }
    bool stationary() { return previous == current && active; }
};
struct CoinEntry { Coin* coin; u8 pad04[0x18]; };
struct Coins {
    u8 count;
    u8 pad01[11];
    CoinEntry entries[1];
    Coin* get(u8 i) { return i < count ? entries[i].coin : 0; }
};
#pragma force_active on
static const float searchSettings[] = {-1.0f, 299.0f, 1.9f, 10.0f, 0.5f};
static const float searchWeight[] = {1.0f};
#pragma force_active reset
extern "C" {
extern void* lbl_1_data_16FEC[], *lbl_1_data_17010[];
extern ManagerView* spInstance__Q25Enemy9AIManager;
extern Coins* spInstance__Q26Battle11CoinManager;
extern Objects* spInstance__13MapObjManager;
int lbl_1_data_16FE0 = 10;
static s16 normalWeight = 1000, mediumWeight = 2000, hardWeight = 3000;
bool isOfflineBattle();
Team* getTeam__Q25Enemy13AIBattleTeamsFl(void*, int);
void __dl__FPv(void*);
void setMovable__Q26Battle11CoinManagerFUc(Coins*, u8);
bool isRealLocal__Q25Enemy2AIFv(KartAIController*);
int AiHolder_getCpuMode(Manager*);
EGG::Vector3f* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
void fn_1_2187C8(BattleSearch*);
void fn_1_2189E0(BattleSearch*);
void fn_1_218914(BattleSearch*, Search*, Team*);
void fn_1_218E64(BattleSearch*);
}
static inline float radiusOf(BattleSearch* self) { return self->radius; }
#define RED_SEARCH "\x90\xd4\x83\x60\x81\x5b\x83\x80\x83\x54\x81\x5b\x83\x60"
#define BLUE_SEARCH "\x90\xc2\x83\x60\x81\x5b\x83\x80\x83\x54\x81\x5b\x83\x60"
#define ITEM_SEARCH "\x83\x41\x83\x43\x83\x65\x83\x80\x83\x54\x81\x5b\x83\x60"
#define COIN_SEARCH "\x83\x52\x83\x43\x83\x93\x83\x54\x81\x5b\x83\x60"

extern "C" {
__declspec(noinline) BattleSearch* __ct__Q25Enemy22AIBalloonBattleObjectsFv(BattleSearch* self) {
    self->table = lbl_1_data_17010;
    self->items = 0;
    self->count = 0;
    self->radius = searchSettings[0];
    for (int i = 0; i < 2; i++) self->teams[i] = 0;
    for (int i = 0; i < 100; i++) self->indices[i] = -1;
    return self;
}

BattleSearch* fn_1_218404(BattleSearch* self, int flag) {
    if (self) {
        self->table = lbl_1_data_17010;
        for (int i = 0; i < 2; i++) {
            delete self->teams[i];
            self->teams[i] = 0;
        }
        delete self->items;
        self->items = 0;
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_2184BC(BattleSearch* self) {
    Search* first;
    Search* second;
    if (isOfflineBattle()) {
        void* battle = spInstance__Q25Enemy9AIManager->battle;
        int red = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0)->count;
        int i;
        int blue = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1)->count;
        first = new Search(RED_SEARCH, red, radiusOf(self), red, searchWeight[0]);
        self->teams[0] = first;
        second = new Search(BLUE_SEARCH, blue, self->radius, blue, searchWeight[0]);
        self->teams[1] = second;
        fn_1_2187C8(self);
        BattleSearch* cursor = self;
        for (i = 0; i < 2; i++) {
            if (cursor->teams[0]) cursor->teams[0]->reset();
            cursor = (BattleSearch*)((Search**)cursor + 1);
        }
        if (self->items) self->items->reset();
    }
    fn_1_2189E0(self);
}

void fn_1_2185F0(BattleSearch* self) {
    void* battle = spInstance__Q25Enemy9AIManager->battle;
    fn_1_218914(self, self->teams[0], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0));
    fn_1_218914(self, self->teams[1], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1));
}

Search* fn_1_218664(BattleSearch* self, int player) {
    int team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[(u8)player].mTeam;
    Search* search = 0;
    if (team == 0) search = self->teams[0];
    else if (team == 1) search = self->teams[1];
    return search;
}

Search* fn_1_2186A4(BattleSearch* self, int player) {
    int team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[(u8)player].mTeam;
    Search* search = 0;
    if (team == 0) search = self->teams[1];
    else if (team == 1) search = self->teams[0];
    return search;
}

void fn_1_2186E4(BattleSearch* self) {
    Search* first;
    Search* second;
    void* battle = spInstance__Q25Enemy9AIManager->battle;
    int red = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0)->count;
    int blue = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1)->count;
    first = new Search(RED_SEARCH, red, self->radius, red, searchWeight[0]);
    self->teams[0] = first;
    second = new Search(BLUE_SEARCH, blue, self->radius, blue, searchWeight[0]);
    self->teams[1] = second;
}

__declspec(noinline) void fn_1_2187C8(BattleSearch* self) {
    Search* search;
    Objects* objects = spInstance__13MapObjManager;
    int count = 0;
    int total = objects->count;
    for (int i = 0; i < total; i++) {
        if (objects->entries[i]->id == 1) self->indices[count] = i, count++;
    }
    self->count = count;
    if (count > 0) {
        search = new Search(ITEM_SEARCH, self->count, radiusOf(self), lbl_1_data_16FE0, searchWeight[0]);
        self->items = search;
    }
}

void fn_1_2188A0(BattleSearch* self) {
    void* battle = spInstance__Q25Enemy9AIManager->battle;
    fn_1_218914(self, self->teams[0], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0));
    fn_1_218914(self, self->teams[1], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1));
}

__declspec(noinline) void fn_1_218914(BattleSearch* self, Search* search, Team* team) {
    if (!search) return;
    KartAIController* kart;
    u32 index = System::RaceManager::spInstance->timer % team->count;
    kart = team->players[index];
    int weight = normalWeight;
    if (isRealLocal__Q25Enemy2AIFv(kart)) {
        int difficulty = AiHolder_getCpuMode(spInstance__Q25Enemy9AIManager);
        if (difficulty == 1) weight = mediumWeight;
        else if (difficulty == 2) weight = hardWeight;
    }
    EGG::Vector3f position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    search->setObject(index, position, weight);
}

__declspec(noinline) void fn_1_2189E0(BattleSearch* self) {
    Search* search = self->items;
    if (search) {
        Objects* objects = spInstance__13MapObjManager;
        for (int i = 0; i < self->count; i++) {
            EGG::Vector3f position = objects->entries[self->indices[i]]->position;
            search->setObject(i, position, 1000);
        }
    }
}

BattleSearch* __ct__Q25Enemy19AICoinBattleObjectsFv(BattleSearch* self) {
    __ct__Q25Enemy22AIBalloonBattleObjectsFv(self);
    self->table = lbl_1_data_16FEC;
    self->coins = 0;
    return self;
}

BattleSearch* fn_1_218ABC(BattleSearch* self, int flag) {
    if (self) {
        self->table = lbl_1_data_16FEC;
        delete self->coins;
        self->coins = 0;
        fn_1_218404(self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_218BAC(BattleSearch* self) {
    int i;
    Search* search;
    u8 count;
    if (isOfflineBattle()) {
        void* battle = spInstance__Q25Enemy9AIManager->battle;
        int red = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0)->count;
        BattleSearch* cursor;
        int blue = getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1)->count;
        search = new Search(RED_SEARCH, red, radiusOf(self), red, searchWeight[0]);
        self->teams[0] = search;
        search = new Search(BLUE_SEARCH, blue, self->radius, blue, searchWeight[0]);
        self->teams[1] = search;
        fn_1_2187C8(self);
        cursor = self;
        for (i = 0; i < 2; i++) {
            if (cursor->teams[0]) cursor->teams[0]->reset();
            cursor = (BattleSearch*)((Search**)cursor + 1);
        }
        if (self->items) self->items->reset();
    }
    fn_1_2189E0(self);
    if (isOfflineBattle()) {
        count = spInstance__Q26Battle11CoinManager->count;
        if (count) {
            search = new Search(COIN_SEARCH, count, radiusOf(self), lbl_1_data_16FE0, searchWeight[0]);
            self->coins = search;
        }
        if (self->coins) self->coins->reset();
    }
}

void fn_1_218D58(BattleSearch* self) {
    void* battle = spInstance__Q25Enemy9AIManager->battle;
    fn_1_218914(self, self->teams[0], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 0));
    fn_1_218914(self, self->teams[1], getTeam__Q25Enemy13AIBattleTeamsFl(battle, 1));
    fn_1_218E64(self);
}

void fn_1_218DD4(BattleSearch* self) {
    Search* search;
    u8 count = spInstance__Q26Battle11CoinManager->count;
    if (count) {
        search = new Search(COIN_SEARCH, count, radiusOf(self), lbl_1_data_16FE0, searchWeight[0]);
        self->coins = search;
    }
}

__declspec(noinline) void fn_1_218E64(BattleSearch* self) {
    Search* search = self->coins;
    if (!search) return;
    Coins* coins = spInstance__Q26Battle11CoinManager;
    u32 index = System::RaceManager::spInstance->timer % coins->count;
    Coin* coin = coins->get(index);
    if (coin->visible() && coin->stationary()) {
        EGG::Vector3f position = coin->position;
        bool failed = !search->setObject(index, position, 1000);
        if (failed) setMovable__Q26Battle11CoinManagerFUc(coins, index);
    }
    else search->removeObject(index);
}

Search* fn_1_218F84(BattleSearch* self) {
    return self->items;
}

Search* fn_1_218F8C(BattleSearch* self) {
    return self->coins;
}

Search* fn_1_218F94(BattleSearch* self) {
    return 0;
}

}
typedef Util::StateSequencer<Enemy::AIControlBase> Sequence;
extern "C" {
void* lbl_1_data_16FEC[] = {
    0,
    0,
    (void*)fn_1_218ABC,
    (void*)fn_1_218BAC,
    (void*)fn_1_218D58,
    (void*)fn_1_218F8C,
    (void*)fn_1_218664,
    (void*)fn_1_2186A4,
    (void*)fn_1_218F84
};
void* lbl_1_data_17010[] = {
    0,
    0,
    (void*)fn_1_218404,
    (void*)fn_1_2184BC,
    (void*)fn_1_2185F0,
    (void*)fn_1_218F94,
    (void*)fn_1_218664,
    (void*)fn_1_2186A4,
    (void*)fn_1_218F84,
    0
};
}
