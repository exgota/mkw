#include <rk_types.h>
#include <system/RaceManager.hpp>

struct Vector {
    float x, y, z;

    float dot(const Vector& other) const {
        return z * other.z + (x * other.x + y * other.y);
    }
    bool isZero() const { return dot(*this) <= 1.1920929e-7f; }
};

struct Info;
struct Rank {
    u8 unk00[4];
    Info* info;
    u8 unk08[12];
    int mode, position;
    float fraction, distance, gap;
};
struct Action {
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual bool hasSpeedFloor();
};
struct Control { u8 unk00[16]; Action* action; };
struct EngineBase { u8 unk00[0x34]; };
struct Engine : EngineBase {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual Rank* getRank(); virtual void v40(); virtual void v44();
    virtual Vector getTarget();
    u8 unk38[4];
    Control* control;
};
struct Player { u8 unk00[0x144]; Engine* engine; };
struct KartState { u8 unk00[12]; u32 flags; };
struct Pointers { u8 unk00[4]; KartState* state; };
struct Kart { Pointers* pointers; u8 unk04[12]; Player* player; };
struct Movement { u8 unk00[0x1c]; float speed; };
struct Settings { u8 unk00[4]; int speed; };
struct Parameters { u8 unk00[16]; Settings* settings; };
struct Info { Kart* kart; u8 unk04[4]; Parameters* parameters; };
struct SpeedParams { float advantage, bias, baseSpeed; };
struct Manager { u8 unk00[0x8c]; void* parameters; };
// The derived constructors retain the base table store where the original does.
struct Speed {
    void** vtable;
    Info* info;
    SpeedParams* params;
    float bonus, rankBonus;
};
struct RaceSpeed : Speed {
    Rank* rank;
    float ramp, maxBoost, initialBoost, decay, target;
};
struct BossSpeed : Speed { Rank* rank; Rank* human; };

extern "C" {
extern Manager* spInstance__Q25Enemy9AIManager;
extern void *lbl_1_data_18994[], *lbl_1_data_189B0[], *lbl_1_data_189CC[];
extern void *lbl_1_data_189E8[], *lbl_1_data_18A04[];
float lbl_1_data_18928[] = {10, 10, 10};
float lbl_1_data_18934 = 4500;
float lbl_1_data_18938 = 4800;
float lbl_1_data_1893C = 0.0003f;
float lbl_1_data_18940 = 0.0005f;
float lbl_1_data_18944 = 0.8f;
float lbl_1_data_18948[] = {
    -1, -0.5f, 1, 2, 3.1f, 4.3f, 5.5f, 6.8f, 8.1f, 9.4f, 10.8f, 12.2f, 13.6f, 15
};
float lbl_1_data_18980 = 70;
float lbl_1_data_18984 = 20;
float lbl_1_data_18988 = 90;
float lbl_1_data_1898C = 1;
float lbl_1_data_18990 = 0.1f;

void __dl__FPv(void*);
Movement* kartMove__Q24Kart15KartObjectProxyFv(Kart*);
float getBaseSpeed__Q24Kart15KartObjectProxyFv(Kart*);
const Vector* getPos__Q24Kart15KartObjectProxyCFv(Kart*);
void PlayerPointers_getBodyFront(Kart*, Vector*);
void KartObjectProxy_getBodyMatCol1_80590C6C(Kart*, Vector*);
void VEC3_sub(Vector*, const Vector&, const Vector&);
void VEC3_fromCross(Vector*, const Vector&, const Vector&);
void fn_1_23ACF8(Vector*, const Vector&, const Vector&);
SpeedParams* AiParams_getSpeed(void*);
int fn_1_2291D8(Manager*);
int AiHolder_getEngineClass(Manager*);
Kart* AiHolder_getRealPlayer(Manager*, int);
u8 fn_1_22F120(Rank*);
void fn_1_233C04(RaceSpeed*);
float fn_1_232750(Speed*);

static inline void construct(Speed* self, Info* info) {
    self->vtable = lbl_1_data_18A04;
    self->info = info;
    self->params = 0;
    self->bonus = 0.0f;
    self->rankBonus = 0.0f;
}

static inline Speed* destroy(Speed* self, int flag) {
    if (self && flag > 0)
        __dl__FPv(self);
    return self;
}

static inline void setSpeed(Speed* self, float speed) {
    kartMove__Q24Kart15KartObjectProxyFv(self->info->kart)->speed = speed;
}

static inline void initialize(Speed* self) {
    self->bonus = 0.0f;
    self->rankBonus = 0.0f;
    self->params = AiParams_getSpeed(spInstance__Q25Enemy9AIManager->parameters);
}

static inline void afterGoal(Speed* self) {
    float base = getBaseSpeed__Q24Kart15KartObjectProxyFv(self->info->kart);
    setSpeed(self, base * lbl_1_data_18944);
}

static inline void adjustSpeed(Speed* self, float& speed) {
    if (self->info->kart->pointers->state->flags & 0x10000000)
        speed *= 0.8f;
}

static inline float clamp(float value) {
    if (value > 1.0f)
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return value;
}

Speed* __ct__Q25Enemy11AISpeedBaseFRCQ25Enemy6AIInfo(Speed* self, Info* info) {
    construct(self, info);
    return self;
}
Speed* fn_1_233464(Speed* self, int flag) { return destroy(self, flag); }
void fn_1_2334A4(Speed* self, float speed) { setSpeed(self, speed); }
void fn_1_2334DC(Speed* self) { initialize(self); }

void fn_1_233528(Speed* self) {
    float advantage = self->params->advantage;
    setSpeed(self, lbl_1_data_18980 + advantage);
}

void fn_1_233578(Speed* self) { afterGoal(self); }
float fn_1_2335D8(Speed* self) { return self->params->advantage; }
static inline float biasDistance(Speed* self) {
    float bias = self->params->bias;
    return lbl_1_data_18934 * bias;
}
float fn_1_2335E4(Speed* self) { return biasDistance(self); }
float fn_1_2335FC(Speed* self) { return self->params->baseSpeed; }
void fn_1_233608(Speed* self, float& speed) { adjustSpeed(self, speed); }

void fn_1_23363C(Speed* self, float& speed, float low, float high, float start, float end) {
    Kart* kart = self->info->kart;
    // Measure the turn in the plane perpendicular to the kart up vector.
    Vector delta, front, up, projection;
    const Vector& target = kart->player->engine->getTarget();
    VEC3_sub(&delta, target, *getPos__Q24Kart15KartObjectProxyCFv(kart));
    PlayerPointers_getBodyFront(kart, &front);
    KartObjectProxy_getBodyMatCol1_80590C6C(kart, &up);
    if (up.isZero())
        return;
    Vector planar;
    fn_1_23ACF8(&projection, delta, up);
    VEC3_sub(&planar, delta, projection);
    delta.x = planar.x;
    delta.y = planar.y;
    delta.z = planar.z;
    if (delta.isZero())
        return;

    float dot = delta.dot(front);
    Vector cross;
    VEC3_fromCross(&cross, delta, front);
    float angle = EGG::Math<float>::atan2(EGG::Math<float>::sqrt(cross.dot(cross)), dot);
    float degrees = 57.29578f * (angle > 0.0f ? angle : -angle);
    float factor = clamp((degrees - low) / (high - low));
    speed *= start + factor * (end - start);
}

// Keep these values in separate temporaries across the interpolation.
static inline float speedLimit(float value) { return value; }
static inline float rankFraction(float value) { return value; }

RaceSpeed* __ct__Q25Enemy11AISpeedRaceFRCQ25Enemy6AIInfo(RaceSpeed* self, Info* info) {
    construct(self, info);
    (void** volatile&)self->vtable = lbl_1_data_189E8;
    self->rank = 0;
    self->ramp = 0.0f;
    self->maxBoost = 0.0f;
    self->initialBoost = 0.0f;
    self->decay = 1.0f;
    self->target = lbl_1_data_18980;
    return self;
}

Speed* fn_1_2338E0(Speed* self, int flag) { return destroy(self, flag); }

void fn_1_233920(RaceSpeed* self) {
    initialize(self);
    self->rank = self->info->kart->player->engine->getRank();
    self->ramp = 0.0f;
    self->target = lbl_1_data_18980;
    self->decay = 1.0f;
    int index = fn_1_2291D8(spInstance__Q25Enemy9AIManager);
    float boosts[] = {2.5f, 4, 5.5f, 3.5f, 5, 6.5f, 4.5f, 6, 7.5f};
    self->initialBoost = boosts[index];
    self->maxBoost = lbl_1_data_18928[AiHolder_getEngineClass(spInstance__Q25Enemy9AIManager)];
}

void fn_1_233A40(RaceSpeed* self) {
    self->ramp += lbl_1_data_1893C;
    if (self->ramp > 1.0f)
        self->ramp = 1.0f;
    fn_1_233C04(self);
}

void fn_1_233A6C(Speed* self) { afterGoal(self); }

static inline float targetSpeed(RaceSpeed* self) {
    u8 player = fn_1_22F120(self->rank);
    if (System::RaceManager::spInstance->players[player]->maxLap > 1) {
        self->decay -= lbl_1_data_18940;
        if (self->decay < 0.0f)
            self->decay = 0.0f;
    }
    float advantage = self->params->advantage;
    return self->initialBoost * self->decay + (lbl_1_data_18980 + advantage);
}

float fn_1_233ACC(RaceSpeed* self) { return targetSpeed(self); }

float fn_1_233B68(RaceSpeed*, int) __attribute__((never_inline));
float fn_1_233B68(RaceSpeed* self, int position) {
    float current = lbl_1_data_18948[position];
    float previous = lbl_1_data_18948[position - 1];
    float next = lbl_1_data_18948[position + 1];
    const float fraction = rankFraction(self->rank->fraction);
    if (fraction < 0.0f) {
        float distance = biasDistance(self);
        return (current + (-1.0f * fraction) * (previous - current)) * distance;
    } else {
        float distance = biasDistance(self);
        return (current + fraction * (next - current)) * distance;
    }
}

static inline Rank* readRank(RaceSpeed* self) { return self->rank; }
static inline int readMode(Rank* rank) { return rank->mode; }
void fn_1_233C04(RaceSpeed* self) {
    Rank* rank = readRank(self);
    float gap, base, speed;
    self->target = targetSpeed(self);
    float unadjusted = self->target + self->bonus;
    base = self->rankBonus + unadjusted;
    int mode = readMode(rank);
    gap = rank->gap;
    float desired = fn_1_233B68(self, rank->position);
    if (mode == 1) {
        speed = unadjusted;
    } else {
        float difference = desired;
        difference -= gap;
        float limit = speedLimit(self->params->baseSpeed);
        if (difference > 0.0f) {
            float factor = clamp(difference / lbl_1_data_18938);
            factor *= self->ramp;
            speed = base + factor * (limit - base);
        } else {
            float factor = clamp(-difference / lbl_1_data_18938);
            speed = base + factor * ((base + self->maxBoost) - base);
        }
    }
    adjustSpeed(self, speed);
    setSpeed(self, speed);
    self->bonus = 0.0f;
}

Speed* __ct__Q25Enemy13AISpeedBattleFRCQ25Enemy6AIInfo(Speed* self, Info* info) {
    construct(self, info);
    (void** volatile&)self->vtable = lbl_1_data_189CC;
    return self;
}

Speed* fn_1_233E18(Speed* self, int flag) { return destroy(self, flag); }
void fn_1_233E58(Speed* self) { initialize(self); }

void fn_1_233EA4(Speed* self) {
    float speed = getBaseSpeed__Q24Kart15KartObjectProxyFv(self->info->kart);
    speed -= self->info->parameters->settings->speed;
    if (speed < 0.0f)
        speed = 0.0f;
    adjustSpeed(self, speed);
    fn_1_23363C(self, speed, lbl_1_data_18984, lbl_1_data_18988,
                lbl_1_data_1898C, lbl_1_data_18990);
    setSpeed(self, speed);
}

BossSpeed* __ct__Q25Enemy15AISpeedBossRaceFRCQ25Enemy6AIInfo(BossSpeed* self, Info* info) {
    construct(self, info);
    self->vtable = lbl_1_data_189B0;
    self->rank = 0;
    self->human = 0;
    return self;
}

Speed* fn_1_233FE4(Speed* self, int flag) { return destroy(self, flag); }

void fn_1_234024(BossSpeed* self) {
    initialize(self);
    self->rank = self->info->kart->player->engine->getRank();
    self->human = AiHolder_getRealPlayer(spInstance__Q25Enemy9AIManager, 0)->player->engine->getRank();
}

void fn_1_2340C4(BossSpeed* self) {
    Kart* kart = self->info->kart;
    float advantage = self->params->advantage;
    float speed = self->params->baseSpeed;
    float target = lbl_1_data_18980 + advantage;
    float humanSpeed = getBaseSpeed__Q24Kart15KartObjectProxyFv(self->human->info->kart);
    Rank* cpu = self->rank;
    Rank* human = self->human;
    SpeedParams* params = self->params;
    float zero = 0.0f;
    float humanDistance = human->distance;
    float cpuDistance = cpu->distance;
    float bias = params->bias;
    float gap = cpuDistance - humanDistance;
    float difference = lbl_1_data_18934 * bias - gap;
    if (difference < zero) {
        float factor = clamp(-difference / lbl_1_data_18938);
        speed = humanSpeed + factor * (speed - humanSpeed);
    } else {
        float factor = clamp(difference / lbl_1_data_18938);
        speed = humanSpeed + factor * (target - humanSpeed);
    }

    if (kart->player->engine->control->action->hasSpeedFloor() && speed < lbl_1_data_18980)
        speed = lbl_1_data_18980;
    setSpeed(self, speed);
}

Speed* __ct__Q25Enemy11AISpeedDemoFRCQ25Enemy6AIInfo(Speed* self, Info* info) {
    construct(self, info);
    (void** volatile&)self->vtable = lbl_1_data_18994;
    return self;
}

Speed* fn_1_234280(Speed* self, int flag) { return destroy(self, flag); }
void fn_1_2342C0(Speed* self) { initialize(self); }

void fn_1_23430C(Speed* self) {
    setSpeed(self, self->info->parameters->settings->speed);
}

float fn_1_234374(RaceSpeed* self) { return self->target; }

void* lbl_1_data_18994[] = {
    0, 0, (void*)fn_1_234280, (void*)fn_1_2342C0, (void*)fn_1_23430C, (void*)fn_1_233578, (void*)fn_1_232750
};
void* lbl_1_data_189B0[] = {
    0, 0, (void*)fn_1_233FE4, (void*)fn_1_234024, (void*)fn_1_2340C4, (void*)fn_1_233578, (void*)fn_1_232750
};
void* lbl_1_data_189CC[] = {
    0, 0, (void*)fn_1_233E18, (void*)fn_1_233E58, (void*)fn_1_233EA4, (void*)fn_1_233578, (void*)fn_1_232750
};
void* lbl_1_data_189E8[] = {
    0, 0, (void*)fn_1_2338E0, (void*)fn_1_233920, (void*)fn_1_233A40, (void*)fn_1_233A6C, (void*)fn_1_234374
};
void* lbl_1_data_18A04[] = {
    0, 0, (void*)fn_1_233464, (void*)fn_1_2334DC, (void*)fn_1_233528, (void*)fn_1_233578, (void*)fn_1_232750
};
}
