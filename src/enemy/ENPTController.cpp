// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceManager.hpp>
#include <util/State.hpp>
namespace Enemy {
struct AIControlBase;
/// The class in enemy/InfluenceMap.hpp, as far as this file needs it.
template <typename T> class InfluenceMap {
public:
    s32 getInfluence(u8 fromId, u8 toId) const;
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

struct Vec3 {
    float x, y, z;
    void set(float a, float b, float c) { x = a; y = b; z = c; }
    void set(const Vec3& v) { x = v.x; y = v.y; z = v.z; }
    void clear() { x = y = z = 0.0f; }
    float dot(const Vec3& other) const { return z * other.z + (x * other.x + y * other.y); }
    bool isZero() const { return dot(*this) <= 1.1920929e-7f; }
};
struct PointData { Vec3 position; float width; s16 param1; u8 param2, flags; };
struct Point { void* table; PointData* data; };
struct PointParam {
    virtual void destroy(int);
    virtual bool useRoute(); virtual bool useMushroom(); virtual bool wheelie(); virtual bool endWheelie();
    virtual bool minSpeed(); virtual bool endDrift(); virtual bool forbidDrift();
    int param1, param2;
    u8 flags;
    float angle;
};
struct RespawnPoint { u8 pad[0x18]; s16 param; };
struct Paths { void* entries; u16 count; };
struct Course {
    u8 pad[12];
    Paths* paths;
    bool hasPaths() { return paths && paths->count != 0; }
};
struct Advance {
    bool reset;
    Vec3 position;
    u8 point, previous;
    int count, selected;
    bool mushroom, avoidPrevious, inBullet;
    int mode;
    bool separate;
    float rate;
    Advance() {
        reset = false;
        point = 0;
        previous = 0;
        count = 0;
        selected = 0;
        mushroom = false;
        avoidPrevious = false;
        inBullet = false;
        mode = 0;
        separate = false;
        rate = 0.0f;
        position.clear();
    }
};
struct Searcher {
    virtual void destroy(int); virtual void v0c(); virtual void v10(); virtual void* coins();
    virtual void* own(int); virtual void* opponent(int); virtual void* nearest();
};
struct Battle { u8 pad[0xbc]; Searcher* searcher; };
struct PathManagerView : Manager { void* objects; Battle* battle; };
struct PathPoint {
    virtual void destroy(int);
    virtual void init(bool, float);
    virtual void update(KartAIController*);
    virtual void setTarget(const Vec3*);
    virtual u8 choose(Advance*);
    void* manager;
    u8 start, next, current, previous, previous2, previous3;
    int state;
    Vec3 position;
    float angle, width, offset, bias;
    int player;
    Searcher* searcher;
    Vec3 target;
};
extern "C" {
extern const float lbl_1_rodata_300[];
extern Vec3 ey__Q23EGG8Vector3f;
extern PathManagerView* spInstance__Q25Enemy9AIManager;
extern Course* spInstance__Q26System9CourseMap;
bool lbl_1_data_18470 = true;
float lbl_1_data_18474 = 50.0f;
static float variation = 100.0f;
float lbl_1_data_1847C = 0.3f;
float lbl_1_data_18480 = 0.3f;
extern void* lbl_1_data_184DC[];
extern void* lbl_1_data_18520[];
extern void* lbl_1_data_18564[];
extern void* lbl_1_data_185A8[];
extern void* lbl_1_data_185C4[];
extern void* lbl_1_data_185E0[];

void AIENPTSettingsHolder_destroy();
void vf_0x14__Q25Enemy15AIPathPointInfoFQ23EGG8Vector3f();
bool isEflag2__Q25Enemy10PointParamFv();
bool isEflag3__Q25Enemy10PointParamFv();
bool isEflag4__Q25Enemy10PointParamFv();
void __dl__FPv(void*);
u8 Raceinfo_getStartENPT(System::RaceManager*, u8);
Point* getEnemyPoint__Q26System9CourseMapCFUs(Course*, u16);
u8 CourseMap_getNextENPT(Course*, u8*, u8);
u8 CourseMap_getNextENPTCount(Course*, u8*);
int getRandU32__Q25Enemy9AIManagerFUl(Manager*, int);
float fn_1_2295B8(Manager*, float);
float fn_1_22BFE0(void*, PathPoint*);
void VEC3_sub(Vec3*, const Vec3*, const Vec3*);
void VEC3_fromCross(Vec3*, const Vec3*, const Vec3*);
void normalise2__Q23EGG8Vector3fFv(Vec3*);
void Vec3_add(Vec3*, const Vec3*, const Vec3*);
void Vec3_scale(Vec3*, const Vec3*, float);
void AI_calcLinearTransfo(Vec3*, const Vec3*, const Vec3*, float);
double acos(double);
float __fabsf(float);
extern char lbl_1_data_2C48[], lbl_1_data_2C74[], lbl_1_data_2C84[], lbl_1_data_2CAC[];
void Panic(const char*, int, const char*, ...);
void VWarning(const char*, int, const char*, ...);
void fn_1_22D338(PathPoint*);
void AIENPTController_calcNextPosition(PathPoint*, float);
void AIENPTController_calcNext(PathPoint*, Advance*);
void fn_1_22CCAC(PathPoint*, Advance*);
void fn_1_22D1E8(PathPoint*, u8, bool);
void fn_1_22D710(PathPoint*, u8);
void fn_1_22D818(PathPoint*, u8);
u8 fn_1_22CF1C(PathPoint*, Advance*);
u8 fn_1_22D000(PathPoint*, Advance*);
u8 fn_1_22DE18(PathPoint*, Advance*);
u8 fn_1_22E168(PathPoint*, Advance*, void*);
u8 fn_1_22E21C(PathPoint*, Advance*, void*);
u8 fn_1_22E2D4(PathPoint*, Advance*);
u8 fn_1_22E3E4(PathPoint*, Advance*);
void fn_1_22E7D8(PointParam*, u8);
}
static inline float clampOffset(float value, float width) {
    float low = -width;
    if (value > width) value = width;
    else if (value < low) value = low;
    return value;
}
static inline bool inDomain(float x) { return x <= 1.0f && x >= -1.0f; }
static inline void calculateOffset(PathPoint* self, u8 current, bool separate) {
    float range = 2.0f * variation;
    float delta = (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, range) - variation;
    float low;
    float scale;
    float offset;
    float limit;
    float width;
    scale = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, current)->data->width;
    limit = lbl_1_data_18474;
    width = limit * scale;
    offset = self->offset + delta;
    self->offset = offset;
    self->width = width;
    low = -width;
    if (offset > width) offset = width;
    else if (offset < low) offset = low;
    self->offset = offset;
    if (self->manager && separate && lbl_1_data_18470) self->offset = fn_1_22BFE0(self->manager, self);
    float value;
    float minWidth;
    float maxWidth;
    maxWidth = self->width;
    value = self->offset;
    minWidth = -maxWidth;
    if (value > maxWidth) value = maxWidth;
    else if (value < minWidth) value = minWidth;
    self->offset = value;
}
static inline u8 chooseNext(PathPoint* self, Advance* advance) {
    u8 index = advance->point;
    u8 choice = 0;
    advance->count = CourseMap_getNextENPTCount(spInstance__Q26System9CourseMap, &index);
    if (advance->count > 1 && !advance->inBullet) choice = self->choose(advance);
    u8 result = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &index, choice);
    index = result;
    advance->selected = choice;
    return result;
}
static inline void calculateBranchOffset(PathPoint* self, u8 current, bool separate) {
    float range = 2.0f * variation;
    float delta = (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, range) - variation;
    float width;
    float limit;
    float offset;
    float scale;
    float low;
    scale = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, current)->data->width;
    limit = lbl_1_data_18474;
    width = limit * scale;
    offset = self->offset + delta;
    self->offset = offset;
    self->width = width;
    low = -width;
    if (offset > width) offset = width;
    else if (offset < low) offset = low;
    self->offset = offset;
    if (self->manager && separate && lbl_1_data_18470) self->offset = fn_1_22BFE0(self->manager, self);
    float value;
    float minWidth;
    float maxWidth;
    maxWidth = self->width;
    value = self->offset;
    minWidth = -maxWidth;
    if (value > maxWidth) value = maxWidth;
    else if (value < minWidth) value = minWidth;
    self->offset = value;
}
static inline void positionPoint(PathPoint* self, Advance* advance) {
    u8 next;
    u8 current;
    u8 previous;
    bool separate;
    separate = advance->separate;
    float rate = advance->rate;
    previous = self->previous;
    current = self->current;
    next = self->next;
    calculateBranchOffset(self, current, separate);
    if (previous == current || next == current) self->angle = 0.0f;
    else fn_1_22D338(self);
    AIENPTController_calcNextPosition(self, rate);
}
static inline void advanceBattlePoint(PathPoint* self, Advance* advance) {
    if (advance->reset) fn_1_22D710(self, advance->point);
    else {
        advance->point = self->next;
        advance->previous = self->current;
        fn_1_22D818(self, chooseNext(self, advance));
        self->state = advance->selected;
    }
    positionPoint(self, advance);
}
static inline void initPath(PathPoint* self, bool separate, float offset) {
    self->offset = offset;
    self->bias = 0.0f;
    if (spInstance__Q26System9CourseMap->hasPaths()) {
        Advance advance;
        advance.reset = true;
        advance.rate = 0.0f;
        advance.separate = separate;
        advance.point = self->start;
        advanceBattlePoint(self, &advance);
    }
}
static inline void updatePoint(PathPoint* self, Advance* advance) {
    u8 branchIndex;
    u8 index;
    bool separate;
    u8 previous;
    u8 selected;
    u8 current;
    u8 next;
    if (advance->reset) {
        u8 point = advance->point;
        Advance branch;
        branch.point = point;
        index = branch.point;
        selected = 0;
        branch.count = CourseMap_getNextENPTCount(spInstance__Q26System9CourseMap, &index);
        if (branch.count > 1 && !branch.inBullet) selected = self->choose(&branch);
        u8 result = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &index, selected);
        index = result;
        branch.selected = selected;
        self->next = result;
        self->state = branch.selected;
        self->current = point;
        self->previous = point;
        self->previous2 = point;
        self->previous3 = point;
    }
    else {
        advance->point = self->next;
        advance->previous = self->current;
        branchIndex = advance->point;
        u8 choice = 0;
        advance->count = CourseMap_getNextENPTCount(spInstance__Q26System9CourseMap, &branchIndex);
        if (advance->count > 1 && !advance->inBullet) choice = self->choose(advance);
        u8 result = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &branchIndex, choice);
        branchIndex = result;
        advance->selected = choice;
        fn_1_22D818(self, result);
        self->state = advance->selected;
    }
    separate = advance->separate;
    float rate = advance->rate;
    previous = self->previous;
    current = self->current;
    next = self->next;
    calculateOffset(self, current, separate);
    if (previous == current || next == current) self->angle = 0.0f;
    else fn_1_22D338(self);
    AIENPTController_calcNextPosition(self, rate);
}
static inline void advanceStartPoint(PathPoint* self, Advance* advance) { updatePoint(self, advance); }
extern "C" u8 fn_1_22E098(PathPoint*, Advance*);
extern "C" u8 fn_1_22E100(PathPoint*, Advance*);
extern "C" u8 fn_1_22DF48(PathPoint*, Advance*);
extern "C" u8 fn_1_22DFB8(PathPoint*, Advance*);
extern "C" u8 fn_1_22E028(PathPoint*, Advance*);
extern "C" u8 fn_1_22E760(PathPoint*, Advance*);

extern "C" {
__declspec(noinline) PathPoint* AIENPTController_construct(PathPoint* self) {
    *(void**)self = lbl_1_data_185E0;
    self->manager = 0;
    self->start = 0;
    self->state = 0;
    float defaultWidth = lbl_1_rodata_300[0];
    self->angle = 0.0f;
    self->width = 0.0f;
    self->offset = 0.0f;
    self->bias = 0.0f;
    self->player = 0;
    lbl_1_data_18474 = defaultWidth;
    self->position.x = self->position.y = self->position.z = 0.0f;
    self->next = 0;
    self->current = 0;
    self->previous = 0;
    self->previous2 = 0;
    self->previous3 = 0;
    return self;
}

PathPoint* AIENPTController_destroy(PathPoint* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void AIENPTController_setStartingENPT(PathPoint* self, int player) {
    self->start = Raceinfo_getStartENPT(System::RaceManager::spInstance, player);
    self->player = player;
}

void AIENPTController_init(PathPoint* self, bool separate, float offset) {
    self->offset = offset;
    self->bias = 0.0f;
    if (spInstance__Q26System9CourseMap->hasPaths()) {
        Advance advance;
        advance.reset = true;
        advance.rate = 0.0f;
        advance.separate = separate;
        advance.point = self->start;
        advanceStartPoint(self, &advance);
    }
}

void AIENPTController_update(PathPoint* self) {}

__declspec(noinline) void AIENPTController_getPrevPrevPrevENPTPosition(Vec3* out, PathPoint* self) {
    Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->previous3)->data->position;
    out->set(v.x, v.y, v.z);
}

__declspec(noinline) void AIENPTController_getPrevPrevENPTPosition(Vec3* out, PathPoint* self) {
    Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->previous2)->data->position;
    out->set(v.x, v.y, v.z);
}

__declspec(noinline) void AIENPTController_getPrevENPTPosition(Vec3* out, PathPoint* self) {
    Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->previous)->data->position;
    out->set(v.x, v.y, v.z);
}

__declspec(noinline) void AIENPTController_getCurENPTPosition(Vec3* out, PathPoint* self) {
    Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->current)->data->position;
    out->set(v.x, v.y, v.z);
}

__declspec(noinline) void AIENPTController_getNextENPTPosition(Vec3* out, PathPoint* self) {
    Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->next)->data->position;
    out->set(v.x, v.y, v.z);
}

Vec3 AIENPTController_getCurPosition(PathPoint* self) {
    return self->position;
}

void fn_1_22C7C8(Vec3* out, PathPoint* self) {
    Vec3 a, b, first, c, d, second, e, last;
    if (self->bias > 2.0f) {
        float t = self->bias - 2.0f;
        AIENPTController_getPrevPrevENPTPosition(&a, self);
        AIENPTController_getPrevPrevPrevENPTPosition(&b, self);
        AI_calcLinearTransfo(&first, &a, &b, t);
        out->set(first);
    }
    else if (self->bias > 1.0f) {
        float t = self->bias - 1.0f;
        AIENPTController_getPrevENPTPosition(&c, self);
        AIENPTController_getPrevPrevENPTPosition(&d, self);
        AI_calcLinearTransfo(&second, &c, &d, t);
        out->set(second);
    }
    else {
        AIENPTController_getPrevENPTPosition(&e, self);
        AI_calcLinearTransfo(&last, &self->position, &e, self->bias);
        out->set(last);
    }
}

float fn_1_22C8F4(PathPoint* self) {
    return lbl_1_data_18474 * getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, self->start)->data->width;
}

void fn_1_22C938(PathPoint* self) {
    u8 index = self->current;
    self->next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &index, 0);
    self->state = 0;
}

void AIENPTController_calcNext(PathPoint* self, Advance* advance) {
    if (advance->reset) {
        u8 start = advance->point;
        fn_1_22D710(self, start);
    }
    else {
        advance->point = self->next;
        advance->previous = self->current;
        fn_1_22D818(self, chooseNext(self, advance));
        self->state = advance->selected;
    }
    positionPoint(self, advance);
}

void fn_1_22CCAC(PathPoint* self, Advance* advance) {
    u8 previous, current, next;
    bool separate = advance->separate;
    float rate = advance->rate;
    previous = self->previous;
    current = self->current;
    next = self->next;
    calculateOffset(self, current, separate);
    if (previous == current || next == current) self->angle = 0.0f;
    else fn_1_22D338(self);
    AIENPTController_calcNextPosition(self, rate);
}

void fn_1_22CE3C(PathPoint* self, float value) {
    self->offset += value;
    self->offset = clampOffset(self->offset, self->width);
}

float fn_1_22CE74(PathPoint* self) {
    if (0.0f == self->width) return 0.0f;
    return self->offset / self->width;
}

float fn_1_22CE94(PathPoint* self, u8 previous, u8 current, u8 next) {
    self->next = next;
    self->current = current;
    self->previous = previous;
    fn_1_22D338(self);
    return self->angle;
}

bool fn_1_22CED0(float angle) {
    return __fabsf(angle) >= lbl_1_data_1847C;
}

bool fn_1_22CEF0(float angle) {
    return __fabsf(angle) >= lbl_1_data_18480;
}

float fn_1_22CF10(PathPoint* self) {
    return lbl_1_data_18474;
}

u8 fn_1_22CF1C(PathPoint* self, Advance* advance) {
    u8 index = advance->point;
    u8 choice = 0;
    advance->count = CourseMap_getNextENPTCount(spInstance__Q26System9CourseMap, &index);
    if (advance->count > 1 && !advance->inBullet) choice = self->choose(advance);
    u8 result = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &index, choice);
    advance->selected = choice;
    return result;
}

u8 fn_1_22CFC8(PathPoint* self, Advance* advance) {
    u8 choice = 0;
    if ((u32)advance->mode <= 1) choice = fn_1_22D000(self, advance);
    return choice;
}

__declspec(noinline) u8 fn_1_22D000(PathPoint* self, Advance* advance) {
    bool avoid = advance->avoidPrevious;
    int count = advance->count;
    u8 point = advance->point;
    u8 previous = advance->previous;
    PointParam param;
    *(void**)&param = lbl_1_data_18564;

    param.param1 = 0;
    param.param2 = 0;
    param.flags = 0;
    param.angle = 0.0f;
    int kinds[16] = {0};
    int shortcuts = 0, normal = 0;
    bool hasShortcut = false;
    for (u8 i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        fn_1_22E7D8(&param, next);
        if (avoid && next == previous) kinds[i] = 2;
        else if (param.param1 == 1) {
            kinds[i] = 1;
            hasShortcut = true;
            shortcuts++;
        }
        else normal++;
    }
    int pick, kind;
    if (hasShortcut && advance->mushroom) {
        pick = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, shortcuts);
        kind = 1;
    }
    else {
        pick = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, normal);
        kind = 0;
    }
    int matched = 0;
    for (int i = 0; i < count; i++) {
        if (kinds[i] == kind) {
            if (pick == matched) return i;
            matched++;
        }
    }
    return 0;
}

void fn_1_22D1E8(PathPoint* self, u8 current, bool separate) {
    float delta = (u32)fn_1_2295B8(spInstance__Q25Enemy9AIManager, 2.0f * variation) - variation;
    float width;
    float limit;
    float offset;
    float scale;
    float low;
    scale = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, current)->data->width;
    limit = lbl_1_data_18474;
    width = limit * scale;
    offset = self->offset + delta;
    self->offset = offset;
    self->width = width;
    low = -width;
    if (offset > width) offset = width;
    else if (offset < low) offset = low;
    self->offset = offset;
    if (self->manager && separate && lbl_1_data_18470) self->offset = fn_1_22BFE0(self->manager, self);
    float maxWidth = self->width;
    self->offset = clampOffset(self->offset, maxWidth);
}

__declspec(noinline) void fn_1_22D338(PathPoint* self) {
    Vec3 previous, current, next, incoming, outgoing;
    AIENPTController_getPrevENPTPosition(&previous, self);
    AIENPTController_getCurENPTPosition(&current, self);
    AIENPTController_getNextENPTPosition(&next, self);
    VEC3_sub(&incoming, &current, &previous);
    VEC3_sub(&outgoing, &next, &current);
    Vec3 up = ey__Q23EGG8Vector3f;
    Vec3 right;
    VEC3_fromCross(&right, &up, &incoming);
    incoming.y = 0.0f;
    outgoing.y = 0.0f;
    if (!incoming.isZero()) normalise2__Q23EGG8Vector3fFv(&incoming);
    normalise2__Q23EGG8Vector3fFv(&outgoing);
    float side = right.dot(outgoing);
    float dot = incoming.dot(outgoing);
    if (dot > 1.0f) dot = 1.0f;
    else if (dot < -1.0f) dot = -1.0f;
    if (!inDomain(dot)) VWarning(lbl_1_data_2CAC, 242, lbl_1_data_2C84);
    if (!inDomain(dot)) Panic(lbl_1_data_2C74, 243, lbl_1_data_2C48);
    self->angle = acos(dot);
    if (side > 0.0f) self->angle *= -1.0f;
}

void fn_1_22D580(PathPoint* self) {
    self->offset = 0.0f;
    Vec3 current;
    AIENPTController_getCurENPTPosition(&current, self);
    self->position.set(current);
}

__declspec(noinline) void AIENPTController_calcNextPosition(PathPoint* self, float rate) {
    Vec3 current, next, direction;
    AIENPTController_getCurENPTPosition(&current, self);
    AIENPTController_getNextENPTPosition(&next, self);
    VEC3_sub(&direction, &next, &current);
    normalise2__Q23EGG8Vector3fFv(&direction);
    Vec3 up = ey__Q23EGG8Vector3f;
    Vec3 right, target, scaled;
    VEC3_fromCross(&right, &direction, &up);
    normalise2__Q23EGG8Vector3fFv(&right);
    float offset = self->offset;
    if (__fabsf(self->angle) >= lbl_1_data_18480) {
        float magnitude = __fabsf(rate);
        float weight = 1.0f - magnitude;
        rate = self->angle > 0.0f ? rate : -rate;
        offset = self->width * rate + offset * weight;
    }
    Vec3_scale(&scaled, &right, offset);
    Vec3_add(&target, &current, &scaled);
    self->position.set(target);
}

u8 fn_1_22D704(PathPoint* self, int i) {
    return (&self->next)[i];
}

void fn_1_22D710(PathPoint* self, u8 point) {
    Advance advance;
    advance.point = point;
    self->next = chooseNext(self, &advance);
    self->state = advance.selected;
    self->current = point;
    self->previous = point;
    self->previous2 = point;
    self->previous3 = point;
}

void fn_1_22D818(PathPoint* self, u8 next) {
    self->previous3 = self->previous2;
    self->previous2 = self->previous;
    self->previous = self->current;
    self->current = self->next;
    self->next = next;
}

PathPoint* fn_1_22D840(PathPoint* self) {
    AIENPTController_construct(self);
    *(void**)self = lbl_1_data_185C4;
    self->searcher = 0;
    return self;
}

PathPoint* fn_1_22D884(PathPoint* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22D8C4(PathPoint* self, bool separate, float offset) {
    initPath(self, separate, offset);
    Battle* battle = spInstance__Q25Enemy9AIManager->battle;
    if (battle) self->searcher = battle->searcher;
    self->target.clear();
}

u8 fn_1_22DC68(PathPoint* self, Advance* advance) {
    u8 choice = 0;
    switch (advance->mode) {
    case 0: case 2: choice = fn_1_22DE18(self, advance); break;
    case 3: choice = fn_1_22E098(self, advance); break;
    case 4: choice = fn_1_22E100(self, advance); break;
    case 5: choice = fn_1_22DF48(self, advance); break;
    case 6: choice = fn_1_22DFB8(self, advance); break;
    case 7: choice = fn_1_22E028(self, advance); break;
    case 9: choice = fn_1_22E2D4(self, advance); break;
    case 10: choice = fn_1_22E3E4(self, advance); break;
    }
    return choice;
}

__declspec(noinline) u8 fn_1_22DE18(PathPoint* self, Advance* advance) {
    int count = advance->count;
    bool avoid = advance->avoidPrevious;
    u8 point = advance->point;
    union { int kinds[16]; double align; } slots = {{0}};
    u8 previous = advance->previous;
    int total = 0;
    for (u8 i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        if (avoid && next == previous) slots.kinds[i] = 2;
        else total++;
    }
    int pick = getRandU32__Q25Enemy9AIManagerFUl(spInstance__Q25Enemy9AIManager, total);
    int matched = 0;
    for (int i = 0; i < count; i++) {
        if (!slots.kinds[i]) {
            if (pick == matched) return i;
            matched++;
        }
    }
    return 0;
}

u8 fn_1_22DF48(PathPoint* self, Advance* advance) {
    void* target = 0;
    int player = self->player;
    if (self->searcher) target = self->searcher->own(player);
    return fn_1_22E168(self, advance, target);
}

u8 fn_1_22DFB8(PathPoint* self, Advance* advance) {
    void* target = 0;
    int player = self->player;
    if (self->searcher) target = self->searcher->opponent(player);
    return fn_1_22E168(self, advance, target);
}

u8 fn_1_22E028(PathPoint* self, Advance* advance) {
    void* target = 0;
    int player = self->player;
    if (self->searcher) target = self->searcher->opponent(player);
    return fn_1_22E21C(self, advance, target);
}

u8 fn_1_22E098(PathPoint* self, Advance* advance) {
    void* target = 0;
    if (self->searcher) target = self->searcher->nearest();
    return fn_1_22E168(self, advance, target);
}

u8 fn_1_22E100(PathPoint* self, Advance* advance) {
    void* target = 0;
    if (self->searcher) target = self->searcher->nearest();
    return fn_1_22E21C(self, advance, target);
}

__declspec(noinline) u8 fn_1_22E168(PathPoint* self, Advance* advance, void* target) {
    int count = advance->count;
    bool avoid = advance->avoidPrevious;
    u8 point = advance->point;
    u8 previous = advance->previous;
    int best = -1;
    int choice = 0;
    for (int i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        if (avoid && next == previous) continue;
        int score = 0;
        if (target) score = ((const Enemy::InfluenceMap<u16>*)target)->getInfluence(point, next);
        if (score > best) {
            best = score;
            choice = i;
        }
    }
    return choice;
}

__declspec(noinline) u8 fn_1_22E21C(PathPoint* self, Advance* advance, void* target) {
    int count = advance->count;
    bool avoid = advance->avoidPrevious;
    u8 point = advance->point;
    u8 previous = advance->previous;
    int best = 0x7fffffff;
    int choice = 0;
    for (int i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        if (avoid && next == previous) continue;
        int score = 0;
        if (target) score = ((const Enemy::InfluenceMap<u16>*)target)->getInfluence(point, next);
        if (score < best) {
            best = score;
            choice = i;
        }
    }
    return choice;
}

__declspec(noinline) u8 fn_1_22E2D4(PathPoint* self, Advance* advance) {
    int count = advance->count;
    bool avoid = advance->avoidPrevious;
    u8 point = advance->point;
    u8 previous = advance->previous;
    float best = 99999.9f;
    int choice = 0;
    for (int i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        if (avoid && next == previous) continue;
        Vec3 position, delta;
        Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, next)->data->position;
        position.set(v.x, v.y, v.z);
        VEC3_sub(&delta, &position, &self->target);
        float score = EGG::Math<float>::sqrt(delta.dot(delta));
        if (score < best) {
            best = score;
            choice = i;
        }
    }
    return choice;
}

__declspec(noinline) u8 fn_1_22E3E4(PathPoint* self, Advance* advance) {
    int count = advance->count;
    bool avoid = advance->avoidPrevious;
    u8 point = advance->point;
    u8 previous = advance->previous;
    float best = 0.0f;
    int choice = 0;
    for (int i = 0; i < count; i++) {
        u8 next = CourseMap_getNextENPT(spInstance__Q26System9CourseMap, &point, i);
        if (avoid && next == previous) continue;
        Vec3 position, delta;
        Vec3& v = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, next)->data->position;
        position.set(v.x, v.y, v.z);
        VEC3_sub(&delta, &position, &self->target);
        float score = EGG::Math<float>::sqrt(delta.dot(delta));
        if (score > best) {
            best = score;
            choice = i;
        }
    }
    return choice;
}

PathPoint* fn_1_22E4F4(PathPoint* self) {
    AIENPTController_construct(self);
    self->searcher = 0;
    *(void**)self = lbl_1_data_185A8;
    return self;
}

PathPoint* fn_1_22E538(PathPoint* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

u8 fn_1_22E578(PathPoint* self, Advance* advance) {
    u8 choice = 0;
    switch (advance->mode) {
    case 0: case 2: choice = fn_1_22DE18(self, advance); break;
    case 3: choice = fn_1_22E098(self, advance); break;
    case 4: choice = fn_1_22E100(self, advance); break;
    case 5: choice = fn_1_22DF48(self, advance); break;
    case 6: choice = fn_1_22DFB8(self, advance); break;
    case 7: choice = fn_1_22E028(self, advance); break;
    case 8: choice = fn_1_22E760(self, advance); break;
    case 9: choice = fn_1_22E2D4(self, advance); break;
    case 10: choice = fn_1_22E3E4(self, advance); break;
    }
    return choice;
}

u8 fn_1_22E760(PathPoint* self, Advance* advance) {
    void* target = 0;
    if (self->searcher) target = self->searcher->coins();
    return fn_1_22E168(self, advance, target);
}

void fn_1_22E7C8(PointParam* self, RespawnPoint** respawn) {
    self->param1 = (*respawn)->param;
}

void fn_1_22E7D8(PointParam* self, u8 index) {
    Point* point = getEnemyPoint__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, index);
    self->param1 = point->data->param1;
    self->param2 = point->data->param2;
    self->flags = point->data->flags;
}

bool AIENPTSettingsHolder_isCutPoint(PointParam* self) {
    return self->param1 == 1;
}

bool AIENPTSettingsHolder_isUseOffroadCutItem(PointParam* self) {
    return self->param1 == 2;
}

bool AIENPTSettingsHolder_mustWheelie(PointParam* self) {
    return self->param1 == 3;
}

bool AIENPTSettingsHolder_mustEndWheelie(PointParam* self) {
    return self->param1 == 4;
}

bool AIENPTSettingsHolder_isSetting1Equal5(PointParam* self) {
    return self->param1 == 5;
}

bool AIENPTSettingsHolder_mustEndDrift(PointParam* self) {
    return self->param2 == 1;
}

bool AIENPTSettingsHolder_isDriftForbidden(PointParam* self) {
    return self->param2 == 2;
}

bool AIENPTSettingsHolder_mustDrift(PointParam* self) {
    return self->param2 == 3;
}

bool AIENPTSettingsHolder_isSetting3HighestBitSet(PointParam* self) {
    return (self->flags & 128) != 0;
}

bool fn_1_22E8DC(PointParam* self) {
    return self->angle > 0.0f;
}

bool AIENPTSettingsHolder_isDriftAllowed(PointParam* self) {
    return !self->forbidDrift();
}

bool fn_1_22E92C(PointParam* self) {
    return self->param2 == 4;
}

bool fn_1_22E940(PointParam* self) {
    return self->param2 == 5;
}

bool fn_1_22E954(PointParam* self) {
    return self->param2 == 4;
}

bool fn_1_22E968(PointParam* self) {
    return self->param2 == 5;
}

bool fn_1_22E97C(PointParam* self) {
    return (self->flags & 64) != 0;
}

bool fn_1_22E988(PointParam* self) {
    return (self->flags & 32) != 0;
}

bool fn_1_22E994(PointParam* self) {
    return (self->flags & 16) != 0;
}

PointParam* fn_1_22E9A0(PointParam* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

PointParam* fn_1_22E9E0(PointParam* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_22EA20(PathPoint* self, const Vec3* target) {
    self->target.set(*target);
}

}
extern "C" {
void* lbl_1_data_184DC[] = {
    0,
    0,
    (void*)fn_1_22E9A0,
    (void*)AIENPTSettingsHolder_isCutPoint,
    (void*)AIENPTSettingsHolder_isUseOffroadCutItem,
    (void*)fn_1_22E954,
    (void*)fn_1_22E968,
    (void*)AIENPTSettingsHolder_isSetting1Equal5,
    (void*)AIENPTSettingsHolder_mustEndDrift,
    (void*)AIENPTSettingsHolder_isDriftForbidden,
    (void*)AIENPTSettingsHolder_mustDrift,
    (void*)AIENPTSettingsHolder_isSetting3HighestBitSet,
    (void*)fn_1_22E8DC,
    (void*)AIENPTSettingsHolder_isDriftAllowed,
    (void*)fn_1_22E97C,
    (void*)fn_1_22E988,
    (void*)fn_1_22E994
};
void* lbl_1_data_18520[] = {
    0,
    0,
    (void*)fn_1_22E9E0,
    (void*)AIENPTSettingsHolder_isCutPoint,
    (void*)AIENPTSettingsHolder_isUseOffroadCutItem,
    (void*)fn_1_22E92C,
    (void*)fn_1_22E940,
    (void*)AIENPTSettingsHolder_isSetting1Equal5,
    (void*)AIENPTSettingsHolder_mustEndDrift,
    (void*)AIENPTSettingsHolder_isDriftForbidden,
    (void*)AIENPTSettingsHolder_mustDrift,
    (void*)AIENPTSettingsHolder_isSetting3HighestBitSet,
    (void*)fn_1_22E8DC,
    (void*)AIENPTSettingsHolder_isDriftAllowed,
    (void*)isEflag2__Q25Enemy10PointParamFv,
    (void*)isEflag3__Q25Enemy10PointParamFv,
    (void*)isEflag4__Q25Enemy10PointParamFv
};
void* lbl_1_data_18564[] = {
    0,
    0,
    (void*)AIENPTSettingsHolder_destroy,
    (void*)AIENPTSettingsHolder_isCutPoint,
    (void*)AIENPTSettingsHolder_isUseOffroadCutItem,
    (void*)AIENPTSettingsHolder_mustWheelie,
    (void*)AIENPTSettingsHolder_mustEndWheelie,
    (void*)AIENPTSettingsHolder_isSetting1Equal5,
    (void*)AIENPTSettingsHolder_mustEndDrift,
    (void*)AIENPTSettingsHolder_isDriftForbidden,
    (void*)AIENPTSettingsHolder_mustDrift,
    (void*)AIENPTSettingsHolder_isSetting3HighestBitSet,
    (void*)fn_1_22E8DC,
    (void*)AIENPTSettingsHolder_isDriftAllowed,
    (void*)isEflag2__Q25Enemy10PointParamFv,
    (void*)isEflag3__Q25Enemy10PointParamFv,
    (void*)isEflag4__Q25Enemy10PointParamFv
};
void* lbl_1_data_185A8[] = {
    0,
    0,
    (void*)fn_1_22E538,
    (void*)fn_1_22D8C4,
    (void*)AIENPTController_update,
    (void*)fn_1_22EA20,
    (void*)fn_1_22E578
};
void* lbl_1_data_185C4[] = {
    0,
    0,
    (void*)fn_1_22D884,
    (void*)fn_1_22D8C4,
    (void*)AIENPTController_update,
    (void*)fn_1_22EA20,
    (void*)fn_1_22DC68
};
void* lbl_1_data_185E0[] = {
    0,
    0,
    (void*)AIENPTController_destroy,
    (void*)AIENPTController_init,
    (void*)AIENPTController_update,
    (void*)vf_0x14__Q25Enemy15AIPathPointInfoFQ23EGG8Vector3f,
    (void*)fn_1_22CFC8
};

#pragma force_active on
static char assertion[] = "NW4R:Failed assertion x <= 1.f && x >= -1.f";
static char assertionFile[16] = "triangular.h";
static char warning[40] = "AcosRad: Input is out of the domain.";
static char warningFile[16] = "triangular.h";
#pragma force_active reset
}
