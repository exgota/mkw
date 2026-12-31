// Class layouts adapted from Pulsar (MIT) and the project's Enemy headers.
#include <rk_types.h>
#include <system/RaceManager.hpp>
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
namespace CharacterExtra { struct Target; struct Tracking; struct Vector { float x, y, z; }; }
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
    float stickX, stickY; u32 flags;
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
    Action actions[10];
    Info* info;
    CharacterExtra::Target* target;
    KartAIController* targetKart;
    int timer;
    float weight;
    int otherPlayer;
    CharacterExtra::Tracking* tracking;
    bool bumped;
    CharacterExtra::Vector bump;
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

struct Move { u8 pad[0x38]; Vector up; u8 unk44[0x30]; Vector direction; u8 unk80[0x6c]; int airtime; };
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
    virtual bool ahead(KartAIController*);
};
inline Look& look(Character* self) { return *(Look*)((u8*)self + 0x1f4); }
inline bool distracted(Character* self) { return *((u8*)self + 0x20c); }
inline u32 flags(KartAIController* kart) { return ((u32**)kart->pointers)[1][3]; }
extern "C" {
Character* __ct__Q25Enemy8AILookAtFRCQ25Enemy6AIInfo(Character*, Info*);
Character* AICharacter_destroy(Character*, int) __attribute__((never_inline));
void AICharacter_init(Character*) __attribute__((never_inline));
void __dl__FPv(void*);
extern void* lbl_1_data_18258[];
extern void* lbl_1_data_181C0[];
extern void* lbl_1_data_18128[];
extern float lbl_1_data_17EF4[];
extern float lbl_1_data_17F48[];
extern float lbl_1_bss_5500;
extern Manager* spInstance__Q25Enemy9AIManager;
KartAIController* AiHolder_getPlayer(Manager*, int);
Move* kartMove__Q24Kart15KartObjectProxyFv(KartAIController*);
Vector* getPos__Q24Kart15KartObjectProxyCFv(KartAIController*);
Vector VEC3_sub(const Vector*, const Vector*);
Model* kartModel__Q24Kart15KartObjectProxyFv(KartAIController*);
int nextU32__Q24Util6RandomFUl(void*, u32);
}
}
namespace CharacterExtra {
struct Tracking {
    Info* info;
    int state, timer;
    int turns; float weight;
};
struct BlockLine { u8 unk00[0xc8]; KartAIController* kart; };
struct Callback { int offset, slot, table; };

extern "C" {
void* __nw__FUl(unsigned);
void KartAIBase_construct(Character*);
extern Callback __ptmf_null;
extern const float lbl_1_rodata_12FC8[], lbl_1_rodata_12FCC, lbl_1_rodata_12FD0, lbl_1_rodata_12FD4;
extern void* lbl_1_data_182F0[];
extern void* lbl_1_data_18388[];
bool isTt();
bool PlayerModel_isMii(KartAIController*);
bool isHopping__Q25Enemy2AIFv(KartAIController*);
bool isInBullet__Q25Enemy2AIFv(KartAIController*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartAIController*);
void* KartObjectProxy_getCharacterActor(KartAIController*);
void fn_1_3551CC(void*);
bool AIBase_hasSameActions(Character*, Action*);
float normalise__Q23EGG8Vector3fFv(const Vector*);
void fn_1_2261D4(Character*) __attribute__((never_inline));
void fn_1_227DF0(Tracking*);
void fn_1_227B18(Tracking*);
extern float lbl_1_data_17F04, lbl_1_data_17F28, lbl_1_data_17F2C, lbl_1_data_17F30;
extern short lbl_1_data_17F08, lbl_1_data_17F0A, lbl_1_data_17F0C;
struct LookConstants {
    float minUp, low, normalWeight, fullWeight, lookDistance, passed;
    short initialWait, minTime, step, minFrames, maxFrames, minBump, maxBump, delay, chance, turnChance;
    float rearDistance, rearCosine, trackDistance, distanceY, distanceZ, bumpThreshold;
    short step1, step2, step3, step4, step5;
    float farDistance, threshold;
};
extern LookConstants lbl_1_data_17EF0;
extern u8 __vt__Q24Util9StateBase[];
void AICharacter_init(Character*) __attribute__((never_inline));
Character* AICharacter_destroy(Character*, int) __attribute__((never_inline));
bool fn_1_226498(Character*, KartAIController*, float, float) __attribute__((never_inline));
void VEC3_fromCross(Vector*, const Vector*, const Vector*);
void Vec3_scale(Vector*, const Vector*, float);
void normalise2__Q23EGG8Vector3fFv(const Vector*);
struct Eye : Vector { Eye(const Eye&); };
struct Camera {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual Eye position();
    u8 unk04[0x330];
    u16 flags;
};
struct CameraManager { u8 unk00[0x18]; Camera** cameras; };
extern CameraManager* spInstance__13CameraManager;
extern char lbl_1_data_2B24[], lbl_1_data_2B00[];
void VWarning(const char*, int, const char*, ...);
float FrSqrt(float);
int KartObjectProxy_getScreenIdx(KartAIController*);
void fn_1_2278E8(Tracking*, float) __attribute__((never_inline));
struct CameraDistances { u8 pad[12]; float squared[4]; };
static inline KartAIController* getKart(KartAIController* kart) { return kart; }
static inline Move* getMove(Move* move) { return move; }
static inline Character* getCharacter(Character* character) { return character; }
static inline int indexValue(int index) { return index; }
static inline float scalar(float v) { return v; }
static inline int getPosition(KartAIController* kart) {
    u8 id = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    return (u8)System::RaceManager::spInstance->players[id]->position;
}
static inline bool testFlag(bool flag) { return flag; }
static inline bool isBehind(float distance, float limit) {
    if (distance < -limit) return true;
    return false;
}
static inline System::RaceManager* getRace(System::RaceManager* race) { return race; }
struct KartRef { KartAIController* kart; };
struct CharacterRef { Character* character; };
struct Timer { int frames; };
static inline KartAIController* unwrapKart(KartRef value) { return value.kart; }
static inline Character* unwrapCharacter(CharacterRef value) { return value.character; }
static inline int unwrapTime(Timer value) { return value.frames; }
static inline int positionOf(KartRef value) { return getPosition(value.kart); }
static inline int viewIndex(KartAIController* kart) { return KartObjectProxy_getScreenIdx(kart); }
static inline bool visible(int mode) { return mode == 1; }
static inline bool belowLimit(float distance, float limit) {
    bool result;
    if (distance < -limit) result = true;
    else result = false;
    return result;
}
static inline const Vector* getVector(const Vector* v) { return v; }
enum BehindResult { NotBehind, IsBehind };
static inline BehindResult behindResult(float projection, float limit) {
    return projection < -limit ? IsBehind : NotBehind;
}
struct LookParams {
    float minUp, low, normal, high, distance, passed;
    short delay, minTime, step, minFrames, maxFrames;
    short unk22[9];
    float trackingDistance;
};
static inline LookParams* params(LookParams* values) { return values; }
static inline float dot(const Vector& a, const Vector& b) { return a.z * b.z + (a.x * b.x + a.y * b.y); }
static inline Model* modelFor(Character* self) {
    return kartModel__Q24Kart15KartObjectProxyFv(self->info->kart);
}
static inline void startLook(Character* self) {
    float weight = self->weight;
    modelFor(self)->start(1, weight);
}
static inline void pointAt(Character* self, const Vector& position) {
    Model* model = modelFor(self);
    if (model->mode == 1) {
        model->position.x = position.x;
        model->position.y = position.y;
        model->position.z = position.z;
    }
}
static inline void follow(Character* self, KartAIController* kart) {
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    position.y += lbl_1_bss_5500;
    pointAt(self, position);
}
static inline void checkBump(Character* self) {
    if (self->bumped) self->setNext(&self->actions[6]);
}
static inline void chooseIdle(Character* self) {
    if (isTt()) self->setNext(&self->idle);
    else self->setNext(&self->actions[0]);
}
static inline int behind(Character* self, KartAIController* other, float limit) {
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(other), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float projection = dot(delta, direction);
    if (isBehind(projection, limit)) return true;
    return false;
}
static inline void followActive(Character* self, KartAIController* kart) {
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    position.y += lbl_1_bss_5500;
    Model* model = modelFor(self);
    if (model->mode && (long)model->mode == 1) {
        model->position.x = position.x;
        model->position.y = position.y;
        model->position.z = position.z;
    }
}
static inline bool nearZero(const Vector& vector) {
    return dot(vector, vector) <= 1.1920929e-7f;
}
static inline void add(Vector& target, const Vector& value) {
    target.x += value.x; target.y += value.y; target.z += value.z;
}
static inline void subtract(Vector& target, const Vector& value) {
    target.x -= value.x; target.y -= value.y; target.z -= value.z;
}
static inline int variation(const Vector& position, const float* k) {
    return (int)(k[3] * __fabsf(position.x + position.z));
}
static inline bool isNearZero(const Vector& v, const float* k) { return dot(v, v) <= k[4]; }
static inline float cameraDistance(float squared) {
    if (!(squared >= lbl_1_rodata_12FC8[0])) VWarning(lbl_1_data_2B24, 627, lbl_1_data_2B00);
    return squared <= lbl_1_rodata_12FC8[0] ? lbl_1_rodata_12FC8[0] : squared * FrSqrt(squared);
}
static inline int behindOther(Character* self, KartAIController* other, float limit) {
    KartRef target = {other};
    KartAIController* kart = self->info->kart;
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    const Vector& delta = VEC3_sub(getPos__Q24Kart15KartObjectProxyCFv(unwrapKart(target)), getPos__Q24Kart15KartObjectProxyCFv(kart));
    float projection = dot(delta, direction);
    if (behindResult(projection, limit) != NotBehind) return true;
    return false;
}
static inline Vector cameraOffset(const Vector& eye, const Vector& position) {
    return VEC3_sub(&eye, &position);
}
void AICharacter_onStartAction6(Character* self) {
    struct Words { u32 x, y, z; };
    const float* k = lbl_1_rodata_12FC8;
    Words bits = *(Words*)getPos__Q24Kart15KartObjectProxyCFv(self->info->kart);
    Vector& position = *(Vector*)&bits;
    float length;
    if (isNearZero(self->bump, k)) {
        self->bump.x = k[0];
        self->bump.y = k[0];
        self->bump.z = k[2];
        length = k[2];
    } else {
        length = normalise__Q23EGG8Vector3fFv(&self->bump);
    }
    if (length < k[5])
        self->timer = (int)(k[3] * __fabsf(position.x + position.z)) % 10 + 15;
    else
        self->timer = (int)(k[3] * __fabsf(position.x + position.z)) % 20 + 30;
}

void AICharacter_updateAction6(Character* self) {
    startLook(self);
    followActive(self, self->targetKart);
    if (--self->timer < 0)
        self->setNext(&self->actions[1]);
}

void AICharacter_onEndAction6(Character* self) { modelFor(self)->reset(); }

void AICharacter_onStartAction7(Character* self) { self->tracking->state = 0; }

void AICharacter_updateAction7(Character* self) {
    KartAIController* kart = self->info->kart;
    fn_1_227DF0(self->tracking);
    if (!(flags(kart) & 0x10000000)) self->setNext(&self->actions[1]);
}

void AICharacter_onEndAction7(Character* self) { modelFor(self)->reset(); }

void AICharacter_onStartLookAhead(Character* self) { modelFor(self)->reset(); }

void AICharacter_updateLookAhead() {}

void AICharacter_onStartLookAtCamera(Character* self) { self->timer = 0; }

void AICharacter_updateLookAtCamera(Character* self) {
    LookConstants& params = lbl_1_data_17EF0;
    int offset;
    KartAIController* kart = getKart(self->info->kart);
    Model* model = kartModel__Q24Kart15KartObjectProxyFv(kart);
    int index = KartObjectProxy_getScreenIdx(kart);
    modelFor(getCharacter(self))->reset();
    if (index >= 0) {
        offset = index << 2;
        Camera* camera = *(Camera**)((u8*)spInstance__13CameraManager->cameras + offset);
        if (camera != 0 && (camera->flags & 4)) {
            Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
            Eye eye = camera->position();
            const Vector& delta = VEC3_sub(&eye, &position);
            Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
            normalise2__Q23EGG8Vector3fFv(&delta);
            float cosine = dot(direction, delta);
            float raw = *(float*)((u8*)(*(CameraDistances**)((u8*)model + 0xb8))->squared + offset);
            float distance = cameraDistance(scalar(raw));
            if (cosine > params.threshold && distance < params.farDistance) self->timer = params.step5;
            else if (--self->timer < 0) self->timer = 0;
            if (self->timer > 0) {
                startLook(self);
                Model* active = modelFor(self);
                if (active->mode && (long)active->mode == 1) {
                    active->position.x = eye.x;
                    active->position.y = eye.y;
                    active->position.z = eye.z;
                }
            }
        }
    }
}

void fn_1_22787C(Tracking* self, Info* info) {
    self->info = info;
    self->state = 0;
    self->timer = 0;
    self->weight = lbl_1_rodata_12FD0;
}

void* fn_1_22789C(void* self, int flag) {
    if (self && flag > 0) __dl__FPv(self);
    return self;
}

void fn_1_2278DC(Tracking* self) { self->state = 0; }

void fn_1_2278E8(Tracking* self, float side) {
    KartAIController* kart = getKart(self->info->kart);
    Move* move = kartMove__Q24Kart15KartObjectProxyFv(kart);
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    Vector direction = move->direction;
    Vector up = move->up;
    Vector right;
    VEC3_fromCross(&right, &up, &direction);
    normalise2__Q23EGG8Vector3fFv(&right);
    startLook(kart->player->character);
    Vector target;
    target.x = position.x;
    target.y = position.y;
    target.z = position.z;
    Vector height, lateral, offset;
    Vec3_scale(&height, &up, lbl_1_bss_5500);
    add(target, height);
    Vec3_scale(&lateral, &right, lbl_1_data_17F28);
    Vec3_scale(&offset, &lateral, side);
    add(target, offset);
    Vector back;
    Vec3_scale(&back, &direction, lbl_1_data_17F2C);
    subtract(target, back);
    pointAt(kart->player->character, target);
}

void fn_1_227B18(Tracking* self) {
    LookConstants& params = *(LookConstants*)&lbl_1_data_17EF0;
    const float* k = lbl_1_rodata_12FC8;
    KartAIController* kart = self->info->kart;
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    Vector direction = kartMove__Q24Kart15KartObjectProxyFv(kart)->direction;
    --self->timer;
    switch (self->state) {
    case 0: {
        float sum = scalar(position.x + position.z);
        self->turns = (int)(k[3] * __fabsf(sum)) % 3 + 1;
        float phase = __fabsf(scalar(position.z + (position.x + (direction.x + direction.z))));
        int side = indexValue((int)(k[3] * phase));
        self->weight = side % 2 == 0 ? k[2] : k[6];
        ++self->state;
    }
    case 1: {
        float random = __fabsf(position.x + position.z);
        self->weight *= k[6];
        int ticks = indexValue((int)(k[3] * random));
        int start = params.minBump;
        self->timer = start + ticks % params.maxBump;
        ++self->state;
    }
    case 2:
        fn_1_2278E8(self, self->weight);
        if (self->timer < 0) {
            if (--self->turns <= 0) {
                self->timer = params.chance + variation(position, k) % params.turnChance;
                self->state = 4;
            } else {
                self->timer = params.delay;
                ++self->state;
            }
        }
        break;
    case 3:
        modelFor(kart->player->character)->reset();
        if (self->timer < 0) self->state = 1;
        break;
    case 4:
        modelFor(kart->player->character)->reset();
        if (self->timer < 0) self->state = 0;
        break;
    }
}

void fn_1_227DF0(Tracking* self) {
    LookConstants* paramsPtr;
    const float* k = lbl_1_rodata_12FC8;
    paramsPtr = (LookConstants*)&lbl_1_data_17EF0;
    LookConstants& params = *paramsPtr;
    KartAIController* kart = self->info->kart;
    Move* move = kartMove__Q24Kart15KartObjectProxyFv(kart);
    Vector position = *getPos__Q24Kart15KartObjectProxyCFv(kart);
    Vector direction = move->direction;
    Vector up = move->up;
    Vector right;
    VEC3_fromCross(&right, &up, &direction);
    normalise2__Q23EGG8Vector3fFv(&right);
    --self->timer;
    switch (self->state) {
    case 0: {
        int side = (int)(k[3] * __fabsf(position.z + (position.x + (direction.x + direction.z))));
        self->weight = side % 2 == 0 ? k[2] : k[6];
        ++self->state;
    }
    case 1:
        self->turns = variation(position, k) % 2 + 2;
        self->timer = params.step1 + variation(position, k) % params.step2;
        ++self->state;
    case 2: {
        startLook(kart->player->character);
        Vector target;
        target.x = position.x;
        target.y = position.y;
        target.z = position.z;
        Vector height, lateral, offset;
        Vec3_scale(&height, &up, lbl_1_bss_5500);
        add(target, height);
        Vec3_scale(&lateral, &right, params.distanceY);
        Vec3_scale(&offset, &lateral, self->weight);
        add(target, offset);
        pointAt(kart->player->character, target);
        if (self->timer < 0) {
            if (--self->turns < 0) {
                self->state = 1;
                self->weight *= k[6];
            } else if (self->turns == 0) {
                self->timer = params.step3 + variation(position, k) % params.step4;
            } else {
                float random = __fabsf(position.x + position.z);
                self->weight *= k[6];
                int ticks = indexValue((int)(k[3] * random));
                int start = params.step1;
                self->timer = start + ticks % params.step2;
            }
        }
        break;
    }
    }
}

}
}
