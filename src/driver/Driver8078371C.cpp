#include <rk_types.h>
#define VEC3_DTOR_INLINE
#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>
#include <host_system/RKSystem.hpp>
#include <kart/KartObjectManager.hpp>
#include <system/KPadDirector.hpp>
#include <system/RaceConfig.hpp>

typedef EGG::Vector3f SimpleVec3;

struct RaceEndTallies {
    u8 unk_00[0x10];
    bool isVS;
    bool isBattle;
    u8 unk_12[2];
    f32 totalDistance;
    f32 distance2;
    f32 distance3;
    s32 character;
    s32 vehicle;
    s32 course;
    s32 arena;
    bool wheelVS;
    bool wheelBattle;
    u8 unk_32[2];
    u32 items;
    u32 items2;
    u32 tricks;
};

struct LicenseStats {
    u8 unk_00[0x9294];
    u32 vsRaces;        // 0x9294
    u32 battles;        // 0x9298
    u32 wheelVS;        // 0x929C
    u32 wheelBattle;    // 0x92A0
    u32 unk_92A4[2];
    u32 items;          // 0x92AC
    u32 items2;         // 0x92B0
    u32 tricks;         // 0x92B4
    u32 unk_92B8;
    f32 totalDistance;  // 0x92BC
    f32 distance2;      // 0x92C0
    f32 distance3;      // 0x92C4
    u16 unk_92C8;
    u16 characters[25]; // 0x92CA
    u16 vehicles[36];   // 0x92FC
    u16 courses[64];    // 0x9344
};

struct PathNode;
struct PathOwner;

template <typename T>
struct CheckedArray {
    virtual void destroy();
    virtual void allocate(s32 count, s32 arg);
    virtual void v2();
    virtual void v3();
    virtual void onError();
    s32 count;
    T* data;

    bool inRange(s32 i) { return i >= 0 && i < count; }
    void set(s32 i, const T& v) {
        if (!inRange(i)) onError();
        data[i] = v;
    }
    T& operator[](s32 i) {
        if (!inRange(i)) onError();
        return data[i];
    }
};

extern "C" {
extern SimpleVec3 RKSystem_ey;
extern SimpleVec3 lbl_802A4100;
extern void* lbl_1_data_1EBE0[7];
extern void* lbl_1_data_1EBFC[7];
extern const f32 lbl_1_rodata_150A0;
extern const f32 lbl_1_rodata_150A4;
extern const f32 lbl_1_rodata_150A8;
extern const f32 lbl_1_rodata_150B0;
extern f32 lbl_1_data_1EBD0;
extern f32 lbl_1_data_1EBD4;
extern f32 lbl_1_data_1EBD8;
extern f32 lbl_1_data_1EBDC;

void RaceEndTallies_disposer__dt(void* self, s32 flag);
void fn_1_27428C(void* self, s32 freeMemory);
void fn_1_274F98(void* self, s32 count);
void fn_1_274FE8(void* self, s32 count, void* heap);
void fn_1_275060();
void fn_1_274304();
void fn_1_275064(void* self, s32 count);
void fn_1_2750B4(void* self, s32 count, void* heap);
void fn_1_27512C();
void fn_1_274308();

s32 PlayerPointers_getVehicle(Kart::KartObject* obj);
u32 isMii(s32 character);
SimpleVec3 VEC3_sub(const SimpleVec3& a, const SimpleVec3& b);
SimpleVec3 VEC3_fromNeg(const SimpleVec3& v);
f32 normalise__Q23EGG8Vector3fFv(SimpleVec3* v);
SimpleVec3 Vec3_scale(const SimpleVec3& v, f32 s);
SimpleVec3 Vec3_add(const SimpleVec3& a, const SimpleVec3& b);

void RaceEndTallies_reset(RaceEndTallies* self);
void RaceEndTallies_setVSBattleBool(RaceEndTallies* self);
void RaceEndTallies_setTotalDistance(RaceEndTallies* self, Kart::RaceStats* stats);
void RaceEndTallies_setTotalDistanceVS(RaceEndTallies* self, Kart::RaceStats* stats);
s32 RaceEndTallies_setCharacterAndKart(RaceEndTallies* self, s32 playerIdx);
void RaceEndTallies_setCourseId(RaceEndTallies* self);
void RaceEndTallies_setWheelBool(RaceEndTallies* self, s32 playerIdx);
void RaceEndTallies_setItemsTricksCounts(RaceEndTallies* self, Kart::RaceStats* stats);
void fn_1_273C48(PathNode* self);
void fn_1_273C9C(PathNode* self);
void fn_1_273CF4(PathNode* self, const PathNode* target, f32 length);
void fn_1_273E9C(PathNode* self);
PathOwner* fn_1_273FAC(PathOwner* self, s32 nodeCount, f32* lengths, u8 flag, u32 arg44, u32 arg48);
void* fn_1_274214(CheckedArray<PathNode*>* self, s32 flag);
} // extern "C"

struct PathNode {
    SimpleVec3 pos;
    SimpleVec3 prev;
    SimpleVec3 vel;
    SimpleVec3 force;
    SimpleVec3 grav;
    u8 fixed;
    u8 unk_3D[3];
    PathNode() {
        pos = lbl_802A4100;
        vel = lbl_802A4100;
        grav = lbl_802A4100;
    }
};
static_assert(sizeof(PathNode) == 0x40);

struct PathOwner {
    f32 scale;
    CheckedArray<PathNode*> nodes;
    u8 nodeCount;
    u8 unk_11[3];
    CheckedArray<f32> lengths;
    f32 totalLength;
    u8 unk_24[4];
    u8 flag;
    u8 unk_29[0x1B];
    u32 arg44;
    u32 arg48;
};

static inline System::RaceConfig::Settings& raceSettings() {
    return System::RaceConfig::spInstance->mRaceScenario.mSettings;
}
static inline Kart::KartObject* kartObj(s32 i) {
    return Kart::KartObjectManager::spInstance->getObject(i);
}
static inline Kart::KartSettings* kartParams(s32 i) {
    return kartObj(i)->kartSettings();
}

static inline void setMode(RaceEndTallies* self) {
    switch (raceSettings().mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
    case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
        self->isVS = true;
        break;
    case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
        self->isBattle = true;
        break;
    }
}

static inline void setDist(RaceEndTallies* self, const Kart::RaceStats& st) {
    self->totalDistance = lbl_1_rodata_150A4 * st.distanceTraveled;
}

static inline void setCharKart(RaceEndTallies* self, s32 idx) {
    s32 ch = kartParams(idx)->character;
    if (isMii(ch)) ch = 0x18;
    self->character = ch;
    self->vehicle = PlayerPointers_getVehicle(kartObj(idx));
}

static inline void setCourse(RaceEndTallies* self) {
    System::RaceConfig::Settings& cfg = raceSettings();
    if (cfg.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_COMPETITION) return;
    switch (cfg.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
    case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
        self->course = cfg.mCourseId; break;
    case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
        self->arena = cfg.mCourseId; break;
    case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    case System::RaceConfig::Settings::GAMEMODE_UNKNOWN: break;
    default: return;
    }
}

static inline void setWheel(RaceEndTallies* self, s32 playerIdx) {
    s8 padId = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerInputIdx;
    System::KPadPlayer* pad = 0;
    if (padId >= 0) {
        pad = &System::KPadDirector::spInstance->mPlayers[(u8)padId];
    }
    if (pad == 0) {
        return;
    }
    if (pad->getControlSource() != System::CONTROL_SOURCE_CORE) {
        return;
    }
    switch (raceSettings().mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
    case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
        self->wheelVS = true;
        break;
    case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
        self->wheelBattle = true;
        break;
    }
}

static inline void setCounts(RaceEndTallies* self, const Kart::RaceStats& st) {
    self->items = st.itemsHitCount;
    self->items2 = st.itemsCollisionCount;
    self->tricks = st.trickCount;
}

static inline void setDistVS(RaceEndTallies* self, Kart::RaceStats* stats) {
    System::RaceConfig::Settings& cfg = raceSettings();
    if (cfg.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_COMPETITION) return;
    if (cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_VS_RACE &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS) return;
    self->distance3 = lbl_1_rodata_150A4 * stats->distanceTraveled;
    self->distance2 = lbl_1_rodata_150A4 * stats->distanceInFirst;
}

// 0x8078371c | RaceEndTallies::Init
extern "C" void RaceEndTallies_init(RaceEndTallies* self, u8 hudIdx) {
    u8 playerIdx = (u8)System::RaceConfig::spInstance->getHudPlayerId(hudIdx);
    if ((s32)playerIdx == -1 || hudIdx != 0 || !kartObj(playerIdx)->isLocal()) {
        return;
    }
    Kart::RaceStats stats = *kartParams(playerIdx)->raceStats;
    setMode(self);
    setDist(self, stats);
    setCharKart(self, playerIdx);
    setCourse(self);
    setWheel(self, playerIdx);
    setCounts(self, stats);
    setDistVS(self, &stats);
}

static inline void incCount(u32& c) {
    if (c < 99999) c++;
}

static inline void incShort(u16& c) {
    if (c < 0xFFFF) c++;
}

static inline void addDistance(f32& d, f32 add) {
    if (d < lbl_1_rodata_150A8) {
        f32 v = d + add;
        if (v > lbl_1_rodata_150A8) v = lbl_1_rodata_150A8;
        d = v;
    }
}

static inline void addCount(u32& c, u32 add) {
    if (c < 99999) {
        u64 v = c + add;
        if (v > 99999) v = 99999;
        c = v;
    }
}

static inline void resetTallies(RaceEndTallies* self) {
    self->isVS = false;
    self->isBattle = false;
    self->totalDistance = lbl_1_rodata_150A0;
    self->distance2 = lbl_1_rodata_150A0;
    self->distance3 = lbl_1_rodata_150A0;
    self->character = -1;
    self->vehicle = -1;
    self->course = -1;
    self->arena = -1;
    self->items = 0;
    self->items2 = 0;
    self->tricks = 0;
}

// 0x80783a08 | RaceEndTallies::UpdateLicenseTallies
extern "C" void RaceEndTallies_updateLicenseTallies(RaceEndTallies* self, LicenseStats* lic) {
    if (self->isVS) incCount(lic->vsRaces);
    if (self->isBattle) incCount(lic->battles);
    addDistance(lic->totalDistance, self->totalDistance);
    addDistance(lic->distance3, self->distance3);
    addDistance(lic->distance2, self->distance2);
    if (self->character != -1) incShort(lic->characters[self->character]);
    if (self->vehicle != -1) incShort(lic->vehicles[self->vehicle]);
    if (self->course != -1) incShort(lic->courses[self->course]);
    if (self->arena != -1) incShort(lic->courses[self->arena]);
    if (self->wheelVS) incCount(lic->wheelVS);
    if (self->wheelBattle) incCount(lic->wheelBattle);
    addCount(lic->items, self->items);
    addCount(lic->items2, self->items2);
    addCount(lic->tricks, self->tricks);
    resetTallies(self);
}

// 0x80783d14 (0x44B) | RaceEndTallies::Reset
extern "C" void RaceEndTallies_reset(RaceEndTallies* self) {
    resetTallies(self);
}

// 0x80783d58 (0x58B) | RaceEndTallies::SetVSBattleBool
extern "C" void RaceEndTallies_setVSBattleBool(RaceEndTallies* self) {
    setMode(self);
}

// 0x80783db0 (0x18B) | RaceEndTallies::SetTotalDistance
extern "C" void RaceEndTallies_setTotalDistance(RaceEndTallies* self, Kart::RaceStats* stats) {
    self->totalDistance = lbl_1_rodata_150A4 * stats->distanceTraveled;
}

// 0x80783dc8 (0x5CB) | RaceEndTallies::SetTotalDistanceVS
extern "C" void RaceEndTallies_setTotalDistanceVS(RaceEndTallies* self, Kart::RaceStats* stats) {
    System::RaceConfig::Settings& cfg = raceSettings();
    if (cfg.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_COMPETITION) return;
    if (cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_VS_RACE &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS &&
        cfg.mGameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS) return;
    self->distance3 = lbl_1_rodata_150A4 * stats->distanceTraveled;
    self->distance2 = lbl_1_rodata_150A4 * stats->distanceInFirst;
}

// 0x80783e24 (0x84B) | RaceEndTallies::SetCharacterAndKart
extern "C" s32 RaceEndTallies_setCharacterAndKart(RaceEndTallies* self, s32 playerIdx) {
    s32 ch = kartParams(playerIdx)->character;
    if (isMii(ch)) {
        ch = 0x18;
    }
    self->character = ch;
    s32 veh = PlayerPointers_getVehicle(kartObj(playerIdx));
    self->vehicle = veh;
    return veh;
}

// 0x80783ea8 (0x50B) | RaceEndTallies::SetCourseId
extern "C" void RaceEndTallies_setCourseId(RaceEndTallies* self) {
    System::RaceConfig::Settings& cfg = raceSettings();
    if (cfg.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_COMPETITION) return;
    switch (cfg.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
    case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
        self->course = cfg.mCourseId; break;
    case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
        self->arena = cfg.mCourseId;
    case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    case System::RaceConfig::Settings::GAMEMODE_UNKNOWN: return;
    }
}

// 0x80783ef8 | RaceEndTallies::SetWheelBool
extern "C" void RaceEndTallies_setWheelBool(RaceEndTallies* self, s32 playerIdx) {
    s8 padId = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerInputIdx;
    System::KPadPlayer* pad = 0;
    if (padId >= 0) {
        pad = &System::KPadDirector::spInstance->mPlayers[(u8)padId];
    }
    if (pad == 0 || pad->getControlSource() != System::CONTROL_SOURCE_CORE) {
        return;
    }
    switch (raceSettings().mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
    case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
        self->wheelVS = true;
        break;
    case System::RaceConfig::Settings::GAMEMODE_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
    case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
        self->wheelBattle = true;
        break;
    }
}

// 0x80783fe0 (0x1CB) | RaceEndTallies::SetItemsTricksCounts
extern "C" void RaceEndTallies_setItemsTricksCounts(RaceEndTallies* self, Kart::RaceStats* stats) {
    self->items = stats->itemsHitCount;
    self->items2 = stats->itemsCollisionCount;
    self->tricks = stats->trickCount;
}

// 0x80783ffc (0x54B)
extern "C" void fn_1_273C48(PathNode* self) {
    self->pos.x = lbl_802A4100.x;
    self->pos.y = lbl_802A4100.y;
    self->pos.z = lbl_802A4100.z;
    self->vel.x = lbl_802A4100.x;
    self->vel.y = lbl_802A4100.y;
    self->vel.z = lbl_802A4100.z;
    self->grav.x = lbl_802A4100.x;
    self->grav.y = lbl_802A4100.y;
    self->grav.z = lbl_802A4100.z;
}

// 0x80784050 (0x58B)
extern "C" void fn_1_273C9C(PathNode* self) {
    if (self->fixed) return;
    self->prev = self->pos;
    self->pos += self->vel;
}

static inline bool isNan(f32 x) {
    return __fpclassifyf(x) == 1;
}

// 0x807840a8 (0x1A8B)
extern "C" __declspec(noinline) void fn_1_273CF4(PathNode* self, const PathNode* target, f32 length) {
    if (self->fixed) return;
    SimpleVec3 diff = VEC3_sub(self->pos, target->pos);
    bool invalid = isNan(diff.x) || isNan(diff.y) || isNan(diff.z);
    if (invalid) {
        diff = VEC3_fromNeg(RKSystem_ey);
    } else if (lbl_1_rodata_150B0 == EGG::Math<f32>::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z)) {
        diff = VEC3_fromNeg(RKSystem_ey);
    } else {
        normalise__Q23EGG8Vector3fFv(&diff);
    }
    SimpleVec3 next = Vec3_add(target->pos, Vec3_scale(diff, length));
    self->pos = next;
}

// 0x80784250
extern "C" void fn_1_273E9C(PathNode* self) {
    if (self->fixed) {
        return;
    }
    self->vel = VEC3_sub(self->pos, self->prev);
    self->vel += self->grav;
    self->vel += self->force;
    if (System::RKSystem::spInstance->mSceneMgr->getCurrentSceneID() == 2) {
        self->vel *= lbl_1_data_1EBD0;
    } else {
        self->vel *= lbl_1_data_1EBD4;
    }
    self->force = lbl_802A4100;
}

// 0x80784360
extern "C" PathOwner* fn_1_273FAC(PathOwner* self, s32 nodeCount, f32* lengths, u8 flag, u32 arg44, u32 arg48) {
    self->scale = lbl_1_data_1EBD8;
    *(void**)&self->nodes = lbl_1_data_1EBFC;
    self->nodes.count = 0;
    self->nodes.data = 0;
    self->nodeCount = nodeCount;
    *(void**)&self->lengths = lbl_1_data_1EBE0;
    self->lengths.count = 0;
    self->lengths.data = 0;
    self->flag = flag;
    self->arg44 = arg44;
    self->arg48 = arg48;
    self->lengths.allocate(self->nodeCount, 0);
    self->totalLength = lbl_1_rodata_150B0;
    self->lengths[0] = lbl_1_rodata_150B0;
    for (s32 i = 1; i < self->nodeCount; i++) {
        self->lengths[i] = lengths[i - 1];
        self->totalLength += self->lengths[i];
    }
    self->nodes.allocate(self->nodeCount, 0);
    for (s32 i = 0; i < self->nodeCount; i++) {
        self->nodes.set(i, new PathNode);
    }
    return self;
}

// 0x807845c8 (0x78B)
extern "C" void* fn_1_274214(CheckedArray<PathNode*>* self, s32 flag) {
    if (self != 0) {
        *(void**)self = lbl_1_data_1EBFC;
        if (self->data != 0) {
            ::operator delete[](self->data);
            self->data = 0;
        }
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

struct RaceEndTalliesDisposerData {
    void* vtable[3];
    u32 pad;
    f32 params0[8];
    s32 paramInt;
    f32 params1[3];
};

extern "C" {
RaceEndTalliesDisposerData lbl_1_data_1EB90 = {
    { 0, 0, (void*)RaceEndTallies_disposer__dt },
    0,
    { 0.01f, 1.5f, 1.0f, 0.3f, 40.0f, 45.0f, 60.0f, 100.0f },
    120,
    { 1.0f, 0.3f, 0.1f },
};

f32 lbl_1_data_1EBD0 = 0.96f;
f32 lbl_1_data_1EBD4 = 0.7f;
f32 lbl_1_data_1EBD8 = 10.0f;
f32 lbl_1_data_1EBDC = 20.0f;

void* lbl_1_data_1EBE0[7] = {
    0,
    0,
    (void*)fn_1_27428C,
    (void*)fn_1_274F98,
    (void*)fn_1_274FE8,
    (void*)fn_1_275060,
    (void*)fn_1_274304,
};

void* lbl_1_data_1EBFC[7] = {
    0,
    0,
    (void*)fn_1_274214,
    (void*)fn_1_275064,
    (void*)fn_1_2750B4,
    (void*)fn_1_27512C,
    (void*)fn_1_274308,
};
} // extern "C"
