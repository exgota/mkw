// Effects::Player: every effect of one player, such as drift sparks, boosts, dust, items and damage. Class layout and names from Pulsar.
#include <rk_types.h>

// constants of the effects header, always read from memory
#pragma force_active on
static const float zeroConstant[] = {0.0f};
static const float oneConstant[] = {1.0f};
#pragma force_active reset
// emission of the effects with three or more screens
extern "C" float lbl_1_data_F300;
float lbl_1_data_F300 = 0.5f;
#define ZERO zeroConstant[0]
#define ONE oneConstant[0]

struct Vec2 {
    float x, y;
    inline void set(float valueX, float valueY) { x = valueX; y = valueY; }
};
struct Vec { float x, y, z; };
struct Vec3 : Vec {
    inline Vec3() {}
    inline Vec3(float valueX, float valueY, float valueZ) { x = valueX; y = valueY; z = valueZ; }
    inline void set(const Vec3& other) { x = other.x; y = other.y; z = other.z; }
    inline void set(float valueX, float valueY, float valueZ) { x = valueX; y = valueY; z = valueZ; }
    inline void clear() { float zero = ZERO; x = y = z = zero; }
    inline float squaredLength() const { return z * z + (x * x + y * y); }
    inline bool isZero() const { return squaredLength() <= 1.1920929e-7f; }
    inline float length() const;
};
struct Mtx34f {
    float m[3][4];
    inline void setAxis(int axis, const Vec3& v) { m[0][axis] = v.x; m[1][axis] = v.y; m[2][axis] = v.z; }
    inline void setAxes(const Vec3& forward, const Vec3& up, const Vec3& right) { setAxis(0, right); setAxis(1, up); setAxis(2, forward); }
    inline void setTranslation(const Vec3& v) { m[0][3] = v.x; m[1][3] = v.y; m[2][3] = v.z; }
    inline void set(const Mtx34f& other) {
        for (int i = 0; i < 12; i++) m[0][i] = other.m[0][i];
    }
};

struct Color { u8 r, g, b, a; };
struct ModelDirector {
    virtual void destroy();
    virtual void setVisible(bool visible);
};
struct ExhaustParticles {
    struct Set { int type; Vec3 position; float pitch, yaw; } sets[2];
    inline int getType(u8 index) const { return sets[index].type; }
    Vec3 unk30, unk3C;
};

struct EffectHandle { void* pointer; u32 id; };
extern "C" void* GetPtr__Q34nw4r2ef10HandleBaseCFv(const void*);

struct Effect {
    virtual void destroy();
    virtual int create();
    virtual void fade();
    virtual void followFade();
    virtual void kill();
    virtual void setDisableCalc(bool disable);
    virtual void setDisableDraw(bool disable);
    virtual void setDisableCalcDraw(bool disable);
    virtual void setLife(u16 frames);
    virtual void setEmitRatio(float ratio);
    virtual void setEmitInterval(u16 interval);
    virtual void setEmitDivision(u16 division);
    virtual void setPowerRadiationDirection(float power);
    virtual void setPowerDirection(float power);
    virtual void addPowerDirection(float power);
    virtual void setDirection(const Vec3* direction);
    virtual void addDirection(const Vec3* direction);
    virtual void setVelocity(const Vec3* velocity);
    virtual void setColor(u8 r, u8 g, u8 b, u8 a);
    virtual void setParticleSize(const Vec2* size);
    virtual void setParticleScale(const Vec2* scale);
    virtual void setParticleManagerRotation(const Vec3* rotation);
    virtual void setParticleRotation(const Vec3* rotation);
    virtual void setLocalScale(const Vec3* scale);
    virtual void setDynamicsScale(const Vec3* scale, const Vec2* other);
    virtual void setUniformScale(float scale);
    virtual void setScale(const Vec3* scale);
    virtual void setPosition(const Vec3* position);
    virtual void setMatrix(const Mtx34f* matrix);
    virtual void setAnimationStop(u32 index, bool stop);
    virtual void update();
    virtual void reset();
    char pad04[0x70];
    EffectHandle handle;
    inline int getState() const { void* p = GetPtr__Q34nw4r2ef10HandleBaseCFv(&handle); return !p ? 0 : *(int*)((char*)p + 0xc); }
    inline bool isActive() const { int state = getState(); return state == 1 || state == 2; }
};

struct ResFile {
    void* data;
    inline ResFile() { data = 0; }
    inline ResFile(const ResFile& other) { data = other.data; }
};
struct EffectsManager { char pad00[0x10]; u8 disabled; char pad11[3]; bool hasPocha, hasPochaYogan, hasEntry, hasEpropeller, hasEnvFire, hasKareha, hasCoin; float waterY[8]; };
struct MapObjManagerView { char pad00[0x50]; void* sea; };
struct KartState {
    void* vtable;
    u32 isRampBoost : 1; u32 isOnJumpPad : 1; u32 isWheelie : 1; u32 isAutoDrift : 1; u32 isChargingSlipstream : 1; u32 hasMushroomBoost : 1; u32 : 1; u32 isStickRight : 1; u32 isAirStart : 1; u32 : 2; u32 isBoosting : 1; u32 isHopping : 1; u32 isOnGround : 1; u32 : 1; u32 isOnStickyRoad : 1; u32 isInAirLong : 1; u32 : 1; u32 isStickLeft : 1; u32 hasAllWheelsCollision : 1; u32 hasAnyWheelCollision : 1; u32 hasBodyFloorCollision : 1; u32 isGroundStart : 1; u32 isAccelerationStart : 1; u32 isHopStart : 1; u32 hasWallCollision : 1; u32 hasWall3Collision : 1; u32 isBeforeRespawn : 1; u32 isManualDrift : 1; u32 isDriftInput : 1; u32 isBraking : 1; u32 isAccelerating : 1; // 0x04
    u32 isInStar : 1; u32 isOnTrickable : 1; u32 : 4; u32 isUnknown25 : 1; u32 : 2; u32 hasTrickBoost : 1; u32 isExploding : 1; u32 hasMiniTurboBoost : 1; u32 : 4; u32 isZipperTrick : 1; u32 : 1; u32 hasZipperBoost : 1; u32 : 1; u32 hasMushroomCollision : 1; u32 isOverZipper : 1; u32 hasZipperCollision : 1; u32 : 1; u32 isOffroadInvincible : 1; u32 isInTrick : 1; u32 isTrickStart : 1; u32 isInCannon : 1; u32 isCannonStart : 1; u32 : 1; u32 isRespawnStart : 1; u32 isHit : 1; // 0x08
    u32 : 2; u32 hasThunderCloud : 1; u32 isInked : 1; u32 isInBullet : 1; u32 : 4; u32 hasJumpPadDirection : 1; u32 : 2; u32 hasVanished : 1; u32 isStopped : 1; u32 : 1; u32 isCrushed : 1; u32 isInMega : 1; u32 isAfterRespawn2 : 1; u32 isAfterRespawn : 1; u32 : 5; u32 isShocked : 1; u32 : 2; u32 isWheelieRotating : 1; u32 : 1; u32 isWheelieBump : 1; u32 isSlipstreaming : 1; u32 isSlipstreamCharging : 1; // 0x0C
    u32 : 23; u32 isChargingStartBoost : 1; u32 : 2; u32 isWallGlitching : 1; u32 : 1; u32 hasWallHit : 1; u32 : 3; // 0x10
    u32 : 19; u32 hasEnded : 1; u32 : 5; u32 isGhost : 1; u32 : 1; u32 isAutomaticDrift : 1; u32 isRemote : 1; u32 isLocal : 1; u32 isRealLocal : 1; u32 isCpu : 1; // 0x14
};
struct KartValues { char pad00[8]; u32 characterId; };
struct KartPointers { KartValues* values; KartState* state; };
struct KartPlayer {
    KartPointers* pointers;
    inline const KartState* state() const { return pointers->state; }
    inline const u32* flags() const { return (const u32*)pointers->state; }
};
struct RacePlayer { char pad00[0x10]; int type; char pad14[0xb8]; int team; char padD0[0x20]; };
inline bool isOneOf(int value, int a, int b) { bool result = true; if (value != a && value != b) result = false; return result; }
inline bool isOneOf(int value, int a, int b, int c) { bool result = true; if (!isOneOf(value, a, b) && value != c) result = false; return result; }
struct RaceConfigView {
    char pad00[0x24];
    u8 playerCount, screenCount;
    char pad26[2];
    RacePlayer players[12];
    int course, unkB6C, gameMode, gameType;
    char padB78[0x18];
    u32 modeFlags;
    inline int team(u8 player) const { return players[player].team; }
    inline bool isPlayerType(u8 player, int type) const { return players[player].type == type; }
    inline bool isGameType2To4() const { return isOneOf(gameType, 2, 3, 4); }
    inline bool isBattle() const { return isOneOf(gameMode, 3, 9, 10); }
    inline bool isAwardOrCredits() const { return isOneOf(gameMode, 11, 12); }
};

struct RaceStatusView { char pad00[0x20]; u8 rank; char pad21[0x17]; u32 flags; };
struct RaceManagerView { char pad00[0xc]; RaceStatusView** players; char pad10[0x10]; u32 timer; };
struct KartInput { char pad00[0x2c]; u16 buttons; };
struct FloorMovement { char pad00[0x1c]; Vec3 direction; float speed; };
struct KartCollideView { char pad00[0x10]; FloorMovement* movement; };

extern "C" {
extern RaceManagerView* spInstance__Q26System11RaceManager;
int RaceInfo_getCountdown(RaceManagerView*);
int KartObjectProxy_getClosestFloorKCLFlags(KartPlayer*, u8);
int KartObjectProxy_getClosestFloorKCLSettingss(KartPlayer*, u8);
KartInput* getInput__Q24Kart15KartObjectProxyCFv(KartPlayer*);
KartCollideView* kartCollide__Q24Kart15KartObjectProxyFv(KartPlayer*);
Vec3 Vec3_fromScale(const Vec3*, float);
void fn_1_195A80(struct Player*, int, u8);
void fn_1_193994(struct Player*);
void fn_1_18BC8C(struct Player*);
extern RaceConfigView* spInstance__Q26System10RaceConfig;
extern MapObjManagerView* spInstance__13MapObjManager;
extern EffectsManager* sInstance__Q27Effects3Mgr;
extern void* lbl_1_data_F394[];
void* __nw__FUl(u32);
void __dl__FPv(void*);
extern void* lbl_1_bss_4B10;
void __destroy_arr(void*, void* (*)(void*, int), u32, u32);
void prepareAllAnimations__13ModelDirectorFv(ModelDirector*);
void EffectPlayer_reset(struct Player*);
void EffectPlayer_loadEffects(struct Player*);
void EffectPlayer_killEffects(struct Player*, int);
void EffectPlayer_updateValues(struct Player*);
bool EffectPlayer_updateInBillEffects(struct Player*);
void EffectPlayer_updateItemEffect(struct Player*);
void fn_1_184308(struct Player*);
void EffectPlayer_createStarEffect(struct Player*);
void EffectPlayer_updateStarEffect(struct Player*);
void EffectPlayer_updateThunderEffects(struct Player*);
void EffectPlayer_updatePowEffect(struct Player*);
void EffectPlayer_updatePow1Effect(struct Player*);
void rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(const Mtx34f*, const Vec3*, Vec3*);
void EffectPlayer_create25CEffect(struct Player*);
void EffectPlayer_create228Effect(struct Player*);
void EffectPlayer_updateNiseBoxBiriEffect(struct Player*);
void EffectPlayer_updateGessoEffectsVisibility(struct Player*);
void fn_1_190798(struct Player*);
void EffectPlayer_updateNonItemEffects(struct Player*);
void fn_1_18693C(struct Player*);
void fn_1_1A0524(struct Player*);
void EffectPlayer_updateKartEffects(struct Player*);
void EffectPlayer_updateBikeEffects(struct Player*);
void EffectPlayer_updateGasSmokeEffects(struct Player*);
void EffectPlayer_updateCollisionEffects(struct Player*);
void EffectPlayer_updateStartUpEffects(struct Player*);
void EffectPlayer_updateJumpSmokeEffects(struct Player*);
void EffectPlayer_updateSlipStreamEffects(struct Player*);
void EffectPlayer_updateWaterEffects(struct Player*);
void EffectPlayer_createAndUpdateEffectsByIdx(struct Player*, Effect**, int, int, const Mtx34f*, const Vec3*, bool);
void EffectPlayer_followFadeEffectsByIdx(struct Player*, Effect**, int, int, const Mtx34f*, const Vec3*, bool);
void EffectPlayer_createKartBrakeBackwardsEffects(struct Player*);
void EffectPlayer_killKartBrakeBackwardsEffects(struct Player*);
void EffectPlayer_createBikeBrakeBackwardsEffects(struct Player*);
void EffectPlayer_killBikeBrakeBackwardsEffects(struct Player*);
Vec3 Vec3_div(const Vec3*, float);
void fn_1_196238(struct Player*, const Vec3*);
void fn_1_81498(KartPlayer*);
void fn_1_80068(KartPlayer*, int, int, float);
void KartObjectProxy_playCharacterSound(KartPlayer*, int);
void* kartSnd__Q24Kart15KartObjectProxyFv(KartPlayer*);
void AudioKartActor_playWallCollisionSound(void*);
void EffectPlayer_updateInkEffect(struct Player*);
void fn_1_18A384(struct Player*);
void fn_1_19C768(struct Player*);
void fn_1_18F068(struct Player*);
void fn_1_18F2DC(struct Player*);
void fn_1_18F564(struct Player*);
u16 getWheelCount__Q24Kart15KartObjectProxyFv(KartPlayer*);
extern Vec3 lbl_802A4148;
Vec3 Vec3_scale(const Vec3*, float);
void multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(Vec3*, const Mtx34f*, const Vec3*);
void makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(Mtx34f*, const Vec3*);
void multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(const Mtx34f*, const Mtx34f*, Mtx34f*);
void* __nwa__FUl(u32);
void __construct_array(void*, void (*)(), void* (*)(void*, int), u32, u32);
void __ct__Q23EGG8Vector3fFv();
void* __dt__Q23EGG8Vector3fFv(void*, int);
int PlayerPointers_getVehicle(KartPlayer*);
int PlayerPointers_getVehicleType(KartPlayer*);
int PlayerPointers_isBike(KartPlayer*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(KartPlayer*);
bool isLocal__Q24Kart15KartObjectProxyFv(KartPlayer*);
bool isCpu__Q24Kart15KartObjectProxyCFv(KartPlayer*);
bool isGhost__Q24Kart15KartObjectProxyFv(KartPlayer*);
bool isTimeAttackReplay__Q26System10RaceConfigFv(RaceConfigView*);
int KartObjectProxy_getStatsWheelCount(KartPlayer*);
ExhaustParticles* KartObjectProxy_getExhaustParticleSet2(KartPlayer*);
void* __ct__Q23EGG6EffectFPCci(void*, const char*, int);
void* __ct__13ModelDirectorFUlUl(void*, int, int);
void bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(ResFile*, int, const char*);
void load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(ModelDirector*, const char*, ResFile*, int);
void linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(ModelDirector*, int, ResFile, const char*, int, int, int, int, int);
void EffectColor_construct_8068E844();
void* EffectColor_destroy(void*, int);
void fn_1_1A0A50(struct Player*);
extern int lbl_1_data_2020;
extern Vec3 lbl_802A4100;
extern Vec3 RKSystem_ey;
struct CameraManagerView { char pad00[0x18]; struct CameraView** cameras; };
extern CameraManagerView* spInstance__13CameraManager;
float* bsp__Q24Kart15KartObjectProxyCFv(KartPlayer*);
void makeIdentity__Q23EGG9Matrix34fFv(Mtx34f*);
int KartObjectProxy_getScreenIdx(KartPlayer*);
void fn_1_1A0DFC(struct Player*);
void EffectPlayer_setOffroadColors(struct Player*);
Vec3* getPos__Q24Kart15KartObjectProxyCFv(KartPlayer*);
u32* kartAccessor_50__Q24Kart15KartObjectProxyFv(KartPlayer*);
Mtx34f* getPose__Q24Kart15KartObjectProxyCFv(KartPlayer*);
Vec3* getScale__Q24Kart15KartObjectProxyFv(KartPlayer*);
int KartObjectProxy_getCurDamageType(KartPlayer*);
void fn_1_1A30A8(struct Player*);
Vec3* playerPointers_getSpeed(KartPlayer*);
float getVehicleSpeed__Q24Kart15KartObjectProxyFv(KartPlayer*);
struct KartMoveView* kartMove__Q24Kart15KartObjectProxyFv(KartPlayer*);
Vec3* KartObjectProxy_getWheelSpeed(KartPlayer*, int);
bool wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(KartPlayer*, u32);
struct WheelCollision* wheelColInfo__Q24Kart15KartObjectProxyCFl(KartPlayer*, int);
void normalise2__Q23EGG8Vector3fFv(Vec3*);
Vec3 getColumn__5FieldFRCQ23EGG9Matrix34fi(const Mtx34f*, int);
void makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const Vec3&, const Vec3&, Mtx34f*);
Vec3 VEC3_sub(const Vec3*, const Vec3*);
float getHeightAboveWater__13MapObjManagerFf(float);
s16 getDriftState__Q24Kart15KartObjectProxyFv(KartPlayer*);
bool isDrivingIdle__Q24Kart15KartObjectProxyFv(KartPlayer*);
void makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const Vec3*, Mtx34f*);
Vec3 Vec3_add(const Vec3*, const Vec3*);
void createEffect__7ObjectsFPCcRCQ23EGG9Matrix34fRCQ23EGG8Vector3f(const char*, const Mtx34f*, const Vec3*);
void createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f(const char*, const Mtx34f*);
void EffectPlayer_createSandEffect(struct Player*, int);
void EffectPlayer_createGrassEffect(struct Player*, int);
void EffectPlayer_createSnowDirtEffect(struct Player*, int);
void EffectPlayer_createWaterEffect(struct Player*, int);
void EffectPlayer_createSnowRoadEffect(struct Player*, int);
void EffectPlayer_createMudEffect(struct Player*, int);
void EffectPlayer_createFlowerEffect(struct Player*, int);
void EffectPlayer_createStoneEffect(struct Player*, int);
void fn_1_19DFF0(struct Player*, int);
void fn_1_19E538(struct Player*, int);
void fn_1_19EA08(struct Player*, int);
void fn_1_19F638(struct Player*, int);
void fn_1_19F11C(struct Player*, int);
void fn_1_19FB5C(struct Player*, int);
void fn_1_19FF80(struct Player*, int);
void fn_1_1A03A0(struct Player*, int);
void EffectPlayer_createAndUpdateEffectsByIdxVelocity(struct Player*, Effect**, int, int, int);
void EffectPlayer_followFadeEffectsByIdxVelocity(struct Player*, Effect**, int, int, int);
float getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(KartPlayer*);
void fn_1_192B6C(struct Player*, int, int, int, int, int, Vec3);
void fn_1_192DD0(struct Player*, int);
bool KartObjectProxy_isWheelieing(KartPlayer*);
float CosFIdx__Q24nw4r4mathFf(float);
void normalise2__Q23EGG8Vector2fFv(Vec2*);
void fn_1_1952AC(struct Player*, u8);
void fn_1_19564C(struct Player*, u8);
void fn_1_18A560(struct Player*);
void fn_1_18A840(struct Player*);
void fn_1_18A98C(struct Player*);
s16 getMtCharge__Q24Kart15KartObjectProxyFv(KartPlayer*);
s16 getSmtCharge__Q24Kart15KartObjectProxyFv(KartPlayer*);
}
namespace EGG { template <class T> struct Math { static T sqrt(T); }; }
struct CameraView { char pad00[0x9c]; u8 playerId; char pad9D[0x297]; u16 isFlag0to9 : 10; u16 flag10 : 1; u16 flag11 : 1; u16 flag12 : 1; u16 flag13 : 1; u16 : 2; };
struct KartMoveView { char pad00[0x18]; float softSpeedLimit; char pad1C[0xb0]; int hopStickX; };
struct WheelCollision { char pad00[0x10]; Vec3 floorNormal; char pad1C[0x3c]; Vec3 roadVelocity; };
inline float Vec3::length() const { return EGG::Math<float>::sqrt(squaredLength()); }

// a matrix as a local variable
union LocalMtx34f { double alignment; Mtx34f matrix; };

// the update functions return whether the effect still runs
static inline bool updateAt(Effect* effect, const Mtx34f* matrix) {
    if (!effect) return false;
    if (!effect->isActive()) return false;
    effect->setMatrix(matrix);
    effect->update();
    return true;
}
static inline bool updateAt(Effect* effect, const Vec3* position) {
    if (!effect) return false;
    if (!effect->isActive()) return false;
    effect->setPosition(position);
    effect->update();
    return true;
}
static inline bool updateAt(Effect* effect, const Mtx34f* matrix, const Vec3* scale, const bool& isScaled) {
    if (!effect) return false;
    if (!effect->isActive()) return false;
    effect->setMatrix(matrix);
    if (isScaled) effect->setScale(scale);
    effect->update();
    return true;
}
static inline void fadeAt(Effect* effect, const Mtx34f* matrix, const Vec3* scale, const bool& isScaled) {
    if (effect && effect->isActive()) {
        effect->followFade();
        effect->setMatrix(matrix);
        if (isScaled) effect->setScale(scale);
        effect->update();
    }
}
static inline void fadeAt(Effect* effect, const Vec3* position, const Vec3* scale, const bool& isScaled) {
    if (effect && effect->isActive()) {
        effect->followFade();
        effect->setPosition(position);
        if (isScaled) effect->setScale(scale);
        effect->update();
    }
}
static inline void createAt(Effect* effect, const Mtx34f* matrix, const Vec3* scale, const bool& isScaled) {
    if (effect) {
        effect->create();
        effect->setMatrix(matrix);
        if (isScaled) effect->setScale(scale);
        effect->update();
    }
}
static inline void createAt(Effect* effect, const Vec3* position, const Vec3* scale, const bool& isScaled) {
    if (effect) {
        effect->create();
        effect->setPosition(position);
        if (isScaled) effect->setScale(scale);
        effect->update();
    }
}
static inline void killIfActive(Effect* effect) {
    if (effect && effect->isActive()) effect->kill();
}
static inline float clamp(float value, float low, float high) { return value >= high ? high : value <= low ? low : value; }

static inline float interpolate(float low, float high, float value, float range) { return low + value * ((high - low) / range); }

// words of a class copied without its constructor
struct WordVec3 { u32 x, y, z; };
struct WordMtx34 { u32 m[12]; };
inline void* operator new[](size_t size) { return __nwa__FUl(size); }

inline bool hasStarted(bool isOn, const bool& wasOn) { return isOn && !wasOn; }
inline bool hasEnded(bool isOn, const bool& wasOn) { return !isOn && wasOn; }
inline bool hasAllFlags(const u32* flags, u32 mask) { return (mask & ~*flags) == 0; }

struct Player {
    void* vtable;
    bool automaticDisable;
    bool isDisabled[3];
    bool was0x7TruePrev;
    bool unknown_0x9;
    bool was0x9TruePrev;
    bool hasMultipleScreens;
    bool has3OrMoreScreens;
    bool isInsideDrift;
    bool isAutomaticDrift;
    bool isHumanPlayer;
    bool isCPUOrRealOnlineANDhasMultipleScreens;
    bool isLocalAndHas2Screens;
    bool isCPUOrRealOnlineANDHas2Screens;
    bool isLocalAndHas3OrMoreScreens;
    bool isCPUOrRealOnlineANDHas3OrMoreScreens;
    bool hasGottenStartBoost;
    s16 frameTimer;
    s16 startBoostDuration;
    u16 boostDuration;
    u32 frameTimer2;
    bool isBoosting;
    bool isOnBoostRamp;
    bool isOnJumpPad;
    bool hasMTBoost;
    bool isOverZipper;
    bool unknown_0x25; bool unknown_0x26; u8 unknown_0x27; u8 unknown_0x28; u8 unknown_0x29; u8 unknown_0x2A;
    bool hasMushroomBoost;
    u8 unknown_0x2C[2];
    bool isInExplosion;
    bool unknown_0x2F;
    u8 unknown_0x30;
    u8 unknown_0x31;
    u8 unknown_0x32; u8 unknown_0x33;
    u32 smtCharge;
    u8 unknown_0x38;
    u8 unknown_0x39;
    u8 unknown_0x3A;
    u8 unknown_0x3B;
    s16 unknown_0x3C;
    s16 unknown_0x3E;
    s16 unknown_0x40;
    bool isGoingBackwards;
    bool unknown_0x43;
    bool isBrakingAndBackwards;
    bool unknown_0x45;
    bool isInStar;
    bool isInMega;
    bool hasTC;
    bool isSquishedByNotACar;
    u8 unknown_0x4A; u8 unknown_0x4B;
    u32 unknown_0x4C;
    u32 unknown_0x50;
    u32 frameTimer3;
    u32 frameTimer4;
    bool isInCannon;
    u8 unknown_0x5D; u8 unknown_0x5E; u8 unknown_0x5F;
    int unknown_0x60;
    int unknown_0x64;
    u8 unknown_0x68;
    u8 unknown_0x69;
    u8 unknown_0x6A;
    u8 unknown_0x6B;
    u8 unknown_0x6C;
    u8 unknown_0x6D[3];
    float unknown_0x70;
    float initialYPos;
    u8 unknown_0x78;
    u8 unknown_0x79;
    u8 unknown_0x7A;
    u8 unknown_0x7B;
    bool unknown_0x7C;
    bool isInBullet;
    bool wasInBulletPrevFrame;
    u8 unknown_0x7F;
    u32 framesInAir[2];
    bool unknown_0x88;
    bool unknown_0x89;
    u8 unknown_0x8A; u8 unknown_0x8B;
    int unknown_0x8C;
    u8 unknown_0x90;
    u8 unknown_0x91;
    u8 unknown_0x92;
    u8 unknown_0x93;
    u8 unknown_0x94;
    u8 unknown_0x95;
    bool isInPreRespawn;
    bool isInPreRespawn1framedelayed;
    u8 unknown_0x98;
    u8 unknown_0x99; u8 unknown_0x9A; u8 unknown_0x9B;
    Vec3 cameraPosition;
    u8 unknown_0xA8;
    u8 unknown_0xA9;
    bool isManualDrifting;
    bool unknown_0xAB;
    u8 unknown_0xAC;
    u8 unknown_0xAD;
    bool hasTrickBoost;
    bool unknown_0xAF;
    bool unknown_0xB0;
    u8 unknown_0xB1;
    u8 unknown_0xB2;
    u8 unknown_0xB3;
    float unknown_0xb4;
    u8 unknown_0xB8;
    bool hasHitItem;
    u8 unknown_0xBA; bool unknown_0xBB; bool unknown_0xBC; u8 unknown_0xBD; u8 unknown_0xBE; u8 unknown_0xBF;
    u8 unknown_0xC0;
    u8 unknown_0xC1; u8 unknown_0xC2; u8 unknown_0xC3;
    Mtx34f playerMat2;
    u8 unknown_0xF4;
    bool hasVanished;
    u8 unknown_0xF6;
    u8 unknown_0xF7; u8 unknown_0xF8; u8 unknown_0xF9; bool unknown_0xFA; bool unknown_0xFB; u8 unknown_0xFC; u8 unknown_0xFD; u8 unknown_0xFE; u8 unknown_0xFF;
    Vec3 vector_0x100;
    u8 unknown_0x10C;
    u8 unknown_0x10D;
    bool isAcceleratingAtStart;
    u8 unknown_0x10F; u8 unknown_0x110; u8 unknown_0x111; u8 unknown_0x112; u8 unknown_0x113;
    u8 playerCountCategory;
    u8 playerCountCategoryParam;
    u8 playerCount;
    u8 padding2;
    KartPlayer* kartPlayer;
    u32 kartId;
    u32 characterId;
    int isBike;
    bool isBlueFalcon;
    bool isLocal;
    bool isCPUOrRealOnline;
    bool isGhost;
    bool isTTReplay;
    bool isRealOrNotGhost;
    u8 playerId;
    u8 wheelCount;
    u32 unknown_0x130;
    u32 playerIdPlus2;
    bool isCPURace;
    bool isReplay;
    bool isGameType2or3or4;
    bool isLiveView;
    bool isCompetition;
    bool isVsRace;
    bool isDKSC;
    bool isGV;
    bool isMT;
    bool isMG;
    bool isDDR;
    bool isDKM;
    bool isDC;
    bool isCM;
    bool isTF;
    bool isBC64;
    bool isBC3;
    bool isDKJP;
    bool isDelfinoPier;
    bool isGalaxyColosseum;
    bool hasPocha;
    bool hasPochaYogan;
    bool hasEntry;
    bool hasEpropeller;
    bool hasPseaOrVenice_Nami;
    bool isSL;
    bool hasEnvFire;
    bool hasKareha;
    bool isRedTeam;
    bool isBlueTeam;
    bool isBattle;
    bool effectHolder_0x1A;
    ModelDirector* pochaModel;
    ModelDirector* pochaYoganModel;
    ModelDirector* iceModel;
    int unknown_0x164[12];
    Color offroadColors[16];
    Color offroadColors2[4];
    Color class_0x1e4[2];
    Color class_0x1ec[1];
    Effect* rk_raceEffects[92];
    bool hasLoaded_1[0x38c - 0x360];
    bool hasLoaded_2[0x39A - 0x38C];
    bool hasLoaded_3[0x3AA - 0x39A];
    bool hasLoaded_4[0x3BC - 0x3AA];
    float unk_emission_value_0x3BC[44];
    float unk_emission_value_0x46C[14];
    float unk_emission_value_0x4A4[16];
    float unk_emission_value_0x4E4[18];
    Effect** kartEffects;
    Effect** kartDriftEffects;
    bool hasLoaded_5[8];
    bool hasLoaded_6[36];
    float unk_emission_value_0x560[8];
    float unk_emission_value_0x580[36];
    Effect** bikeEffects;
    Effect** bikeDriftEffects;
    bool hasLoaded_7[8];
    bool hasLoaded_8[28];
    float unk_emission_value_0x63C[8];
    float unk_emission_value_0x65C[28];
    ExhaustParticles* exhaustParticleSet2;
    Vec3 playerPosition;
    Vec3 speed;
    float speedNorm;
    float prevSpeedNorm;
    float softSpeedLimitOr50;
    Mtx34f playerMat;
    int screenIdx;
    float engineSpeed;
    Vec3 playerScale;
    Vec2 unknown_0x738;
    Vec3 lastWheelfloorNor;
    Mtx34f unknown_0x74C;
    Vec3 unknown_kartParam;
    Vec3 unknown_kartParam2;
    u8 unknown_0x794; u8 unknown_0x795; u8 unknown_0x796; u8 unknown_0x797; u8 unknown_0x798; u8 unknown_0x799; u8 unknown_0x79A; u8 unknown_0x79B;
    int unknown_0x79C;
    s16 driftState;
    u8 unknown_0x7A2[2];
    Vec3 hitboxPosition;
    int unknown_0x7B0;
    s8 framesSinceCollision[5]; // counters up to 100
    bool isBackWheelOnFloor[2];
    Vec3 backWheelPos[2];
    Vec3 prevBackWheelPos[2];
    Vec3 diffWheelPositions[2];
    float distanceBackWheels1Frame[2];
    Vec3 vector_0x80c;
    Mtx34f mat_0x818;
    bool bool_0x848[4];
    Vec3 vector_0x84C[4];
    Vec3 vector_0x84cPrev[4];
    Mtx34f boostMat[4];
    bool isAccelerating;
    u8 unknown_0x96D[4];
    u8 unknown_0x971[3];
    float float_0x974[2];
    Vec3 vector_0x97C;
    s16 unknown_0x988[3];
    u8 unknown_0x98E[2];
    float float_0x990;
    s16 unknown_0x994[7];
    u8 unknown_0x9B0; u8 unknown_0x9B1; u8 unknown_0x9B2; u8 unknown_0x9B3; u8 unknown_0x9B4; u8 unknown_0x9B5; u8 unknown_0x9B6; u8 unknown_0x9B7; u8 unknown_0x9B8; u8 unknown_0x9B9; u8 unknown_0x9BA; u8 unknown_0x9BB; u8 unknown_0x9BC; u8 unknown_0x9BD;
    float float_0x9B0[14];
    u8 unknown_0x9E8; u8 unknown_0x9E9; u8 unknown_0x9EA; u8 unknown_0x9EB; u8 unknown_0x9EC; u8 unknown_0x9ED; u8 unknown_0x9EE; u8 unknown_0x9EF;
    float float_0x9F0[22];
    u8 unknown_0xA48; u8 unknown_0xA49; u8 unknown_0xA4A; u8 unknown_0xA4B;
    u8 unknown_0xA4C;
    u8 unknown_0xA4D; u8 unknown_0xA4E; u8 unknown_0xA4F;
    float unknown_0xA50[5];
    u8 unknown_0xA64; u8 unknown_0xA65; u8 unknown_0xA66; u8 unknown_0xA67;
    float float_0xA68[6];
    u8 unknown_0xA80; u8 unknown_0xA81; u8 unknown_0xA82; u8 unknown_0xA83;
    float float_0xA84[6];
    float unknown_0xA9C;
    float unknown_0xAA0;
    float unknown_0xAA4;
    float unknown_0xAA8;
    float float_0xAAC[2];
    u16 unknown_0xAB4[3];
    u8 unknown_0xABA[2];
    float float_0xABC[5];
    u16 unknown_0xAD0[5];
    u16 unknown_0xADA; u16 unknown_0xADC; u16 unknown_0xADE;
    u8 unknown_0xAE0;
    u8 unknown_0xAE1[3];
    u32 unknown_0xAE4;
};

// target = new EGG::Effect(name, creator)
#define CREATE_EFFECT(target, name, creator) { \
    void* effect = __nw__FUl(0x7c); \
    if (effect) effect = __ct__Q23EGG6EffectFPCci(effect, name, creator); \
    target = (Effect*)effect; \
}

static inline ModelDirector* newModel() {
    void* model = __nw__FUl(0x4c);
    if (model) model = __ct__13ModelDirectorFUlUl(model, 17, 0);
    return (ModelDirector*)model;
}
static inline bool isCpuOrRemote(const Player* self) {
    bool result = true;
    if (!isCpu__Q24Kart15KartObjectProxyCFv(self->kartPlayer) && spInstance__Q26System10RaceConfig->players[self->playerId].type != 4) result = false;
    return result;
}
static inline void loadPocha(Player* self) {
    self->pochaModel = newModel();
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "pocha.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->pochaModel, "pocha", &file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 0, file, "pocha", 0, 0, 0, 9, 0);
    if (spInstance__Q26System10RaceConfig->course == 29) {
        linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 1, file, "pocha_Or", 1, 0, 0, 9, 0);
    } else {
        linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 1, file, "pocha", 1, 0, 0, 9, 0);
    }
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 2, file, "pocha", 2, 0, 0, 9, 0);
}
static inline void loadPochaYogan(Player* self) {
    self->pochaYoganModel = newModel();
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "pochaYogan.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->pochaYoganModel, "pochaYogan", &file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 0, file, "pochaYogan", 0, 0, 0, 9, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 1, file, "pochaYogan", 1, 0, 0, 9, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 2, file, "pochaYogan", 2, 0, 0, 9, 0);
}
static inline void loadIce(Player* self) {
    self->iceModel = newModel();
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "ice.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->iceModel, "ice", &file, 0);
}
/* EffectPlayer_construct, Effects::Player::Player */
extern "C" Player* EffectPlayer_construct(Player* self, KartPlayer* kart) {
    self->vtable = lbl_1_data_F394;
    self->isInsideDrift = PlayerPointers_getVehicleType(kart) == 2;
    self->isAutomaticDrift = kart->pointers->state->isAutomaticDrift;
    self->kartPlayer = kart;
    self->kartId = PlayerPointers_getVehicle(kart);
    self->characterId = kart->pointers->values->characterId;
    self->isBike = PlayerPointers_isBike(kart);
    self->isBlueFalcon = KartObjectProxy_getStatsWheelCount(kart) == 3;
    self->playerId = getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart);
    self->isCPURace = spInstance__Q26System10RaceConfig->gameType == 5;
    self->isReplay = spInstance__Q26System10RaceConfig->gameType == 1;
    self->isGameType2or3or4 = spInstance__Q26System10RaceConfig->isGameType2To4();
    self->isLiveView = spInstance__Q26System10RaceConfig->gameType == 6;
    self->isCompetition = spInstance__Q26System10RaceConfig->modeFlags & 4;
    self->isVsRace = spInstance__Q26System10RaceConfig->gameMode == 1;
    self->isDKSC = spInstance__Q26System10RaceConfig->course == 6;
    self->isGV = spInstance__Q26System10RaceConfig->course == 3;
    self->isMT = spInstance__Q26System10RaceConfig->course == 11;
    self->isMG = spInstance__Q26System10RaceConfig->course == 2;
    self->isDDR = spInstance__Q26System10RaceConfig->course == 14;
    self->isDKM = spInstance__Q26System10RaceConfig->course == 19;
    self->isDC = spInstance__Q26System10RaceConfig->course == 9;
    self->isCM = spInstance__Q26System10RaceConfig->course == 5;
    self->isTF = spInstance__Q26System10RaceConfig->course == 4;
    self->isBC64 = spInstance__Q26System10RaceConfig->course == 28;
    self->isBC3 = spInstance__Q26System10RaceConfig->course == 30;
    self->isDKJP = spInstance__Q26System10RaceConfig->course == 29;
    self->isDelfinoPier = spInstance__Q26System10RaceConfig->course == 32;
    self->isGalaxyColosseum = spInstance__Q26System10RaceConfig->course == 54;
    self->hasPocha = sInstance__Q27Effects3Mgr->hasPocha;
    self->hasPochaYogan = sInstance__Q27Effects3Mgr->hasPochaYogan;
    self->hasEntry = sInstance__Q27Effects3Mgr->hasEntry;
    self->hasEpropeller = sInstance__Q27Effects3Mgr->hasEpropeller;
    self->hasPseaOrVenice_Nami = spInstance__13MapObjManager->sea != 0;
    self->isSL = spInstance__Q26System10RaceConfig->course == 27;
    self->hasEnvFire = sInstance__Q27Effects3Mgr->hasEnvFire;
    self->hasKareha = sInstance__Q27Effects3Mgr->hasKareha;
    self->isRedTeam = spInstance__Q26System10RaceConfig->modeFlags & 2 && spInstance__Q26System10RaceConfig->team(getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart)) == 0;
    self->isBlueTeam = spInstance__Q26System10RaceConfig->modeFlags & 2 && spInstance__Q26System10RaceConfig->team(getPlayerIdx__Q24Kart15KartObjectProxyCFv(kart)) == 1;
    self->isBattle = spInstance__Q26System10RaceConfig->isBattle();
    self->effectHolder_0x1A = sInstance__Q27Effects3Mgr->hasCoin;
    __construct_array(self->offroadColors, EffectColor_construct_8068E844, EffectColor_destroy, 4, 16);
    __construct_array(self->offroadColors2, EffectColor_construct_8068E844, EffectColor_destroy, 4, 4);
    __construct_array(self->class_0x1e4, EffectColor_construct_8068E844, EffectColor_destroy, 4, 2);
    __construct_array(self->class_0x1ec, EffectColor_construct_8068E844, EffectColor_destroy, 4, 1);
    self->exhaustParticleSet2 = KartObjectProxy_getExhaustParticleSet2(kart);
    __construct_array(self->backWheelPos, __ct__Q23EGG8Vector3fFv, __dt__Q23EGG8Vector3fFv, 12, 2);
    __construct_array(self->prevBackWheelPos, __ct__Q23EGG8Vector3fFv, __dt__Q23EGG8Vector3fFv, 12, 2);
    __construct_array(self->diffWheelPositions, __ct__Q23EGG8Vector3fFv, __dt__Q23EGG8Vector3fFv, 12, 2);
    __construct_array(self->vector_0x84C, __ct__Q23EGG8Vector3fFv, __dt__Q23EGG8Vector3fFv, 12, 4);
    __construct_array(self->vector_0x84cPrev, __ct__Q23EGG8Vector3fFv, __dt__Q23EGG8Vector3fFv, 12, 4);
    self->isLocal = isLocal__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    self->isCPUOrRealOnline = isCpuOrRemote(self);
    self->isGhost = isGhost__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    self->isRealOrNotGhost = isLocal__Q24Kart15KartObjectProxyFv(self->kartPlayer) || isGhost__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    if (spInstance__Q26System10RaceConfig->isAwardOrCredits()) {
        self->isLocal = true;
        self->isCPUOrRealOnline = false;
    }
    self->isTTReplay = isTimeAttackReplay__Q26System10RaceConfigFv(spInstance__Q26System10RaceConfig);
    if (self->isTTReplay) {
        self->isLocal = true;
        self->isCPUOrRealOnline = false;
        self->isGhost = false;
    }
    if (self->hasPocha) loadPocha(self);
    if (self->hasPochaYogan) loadPochaYogan(self);
    if (self->isSL) loadIce(self);
    return self;
}

/* EffectPlayer_getRacedata, Effects::Player::GetRacedata */
extern "C" __declspec(noinline) RaceConfigView* EffectPlayer_getRacedata() { return spInstance__Q26System10RaceConfig; }

/* EffectPlayer_getCourseId, Effects::Player::GetCourseId */
extern "C" __declspec(noinline) int EffectPlayer_getCourseId(RaceConfigView* config) { return config->course; }

/* EffectColor_construct_8068E844, Effects::Player::Color::Color */
extern "C" void EffectColor_construct_8068E844() {}

/* EffectColor_destroy, Effects::Player::Color::~Color */
extern "C" __declspec(noinline) void* EffectColor_destroy(void* self, int type) {
    if (self && type > 0) __dl__FPv(self);
    return self;
}

/* EffectPlayer_destroy, Effects::Player::~Player */
extern "C" Player* EffectPlayer_destroy(Player* self, int type) {
    if (self) {
        lbl_1_bss_4B10 = 0;
        __destroy_arr(self->vector_0x84cPrev, __dt__Q23EGG8Vector3fFv, sizeof(Vec3), 4);
        __destroy_arr(self->vector_0x84C, __dt__Q23EGG8Vector3fFv, sizeof(Vec3), 4);
        __destroy_arr(self->diffWheelPositions, __dt__Q23EGG8Vector3fFv, sizeof(Vec3), 2);
        __destroy_arr(self->prevBackWheelPos, __dt__Q23EGG8Vector3fFv, sizeof(Vec3), 2);
        __destroy_arr(self->backWheelPos, __dt__Q23EGG8Vector3fFv, sizeof(Vec3), 2);
        __destroy_arr(self->class_0x1ec, EffectColor_destroy, sizeof(Color), 1);
        __destroy_arr(self->class_0x1e4, EffectColor_destroy, sizeof(Color), 2);
        __destroy_arr(self->offroadColors2, EffectColor_destroy, sizeof(Color), 4);
        __destroy_arr(self->offroadColors, EffectColor_destroy, sizeof(Color), 16);
        if (type > 0) __dl__FPv(self);
    }
    return self;
}

/* EffectPlayer_init, Effects::Player::Init */
extern "C" void EffectPlayer_init(Player* self) {
    EffectPlayer_reset(self);
    EffectPlayer_loadEffects(self);
    if (self->hasPocha) {
        prepareAllAnimations__13ModelDirectorFv(self->pochaModel);
        self->pochaModel->setVisible(false);
    }
    if (self->hasPochaYogan) {
        prepareAllAnimations__13ModelDirectorFv(self->pochaYoganModel);
        self->pochaYoganModel->setVisible(false);
    }
    if (self->isSL) self->iceModel->setVisible(false);
}

/* EffectPlayer_reset, Effects::Player::Reset */
extern "C" void EffectPlayer_reset(Player* self) {
    self->isDisabled[0] = false;
    self->isDisabled[1] = false;
    self->isDisabled[2] = false;
    self->was0x7TruePrev = false;
    self->unknown_0x9 = false;
    self->was0x9TruePrev = false;
    if (lbl_1_data_2020 >= 2) self->hasMultipleScreens = true;
    else self->hasMultipleScreens = false;
    if (lbl_1_data_2020 >= 3) self->has3OrMoreScreens = true;
    else self->has3OrMoreScreens = false;
    self->hasGottenStartBoost = 0;
    self->frameTimer = 0;
    self->unknown_0x25 = 0;
    self->unknown_0x26 = 0;
    self->unknown_0x27 = 0;
    self->unknown_0x28 = 0;
    self->unknown_0x29 = 0;
    self->unknown_0x2A = 0;
    self->unknown_0x2C[0] = 0;
    self->unknown_0x2C[1] = 0;
    self->unknown_0x31 = 0;
    self->boostDuration = 0;
    self->frameTimer2 = 1000;
    self->unknown_0x3A = 0;
    self->unknown_0x3B = 0;
    self->unknown_0x3E = 40;
    self->unknown_0x3C = 3;
    self->unknown_0x43 = 0;
    self->isBrakingAndBackwards = 0;
    self->unknown_0x45 = 0;
    self->unknown_0x60 = 35;
    self->unknown_0x64 = -1;
    self->unknown_0x6B = 0;
    self->unknown_0x6C = 0;
    self->unknown_0x70 = ZERO;
    self->unknown_0x78 = 0;
    self->unknown_0x79 = 0;
    self->unknown_0x7A = 0;
    self->unknown_0x7B = 0;
    self->isInBullet = 0;
    self->wasInBulletPrevFrame = 0;
    self->framesInAir[0] = 0;
    self->framesInAir[1] = 0;
    self->unknown_0xAE0 = 10;
    self->unknown_0x88 = 0;
    self->unknown_0x8C = -1;
    self->unknown_0x90 = 0;
    self->unknown_0x91 = 0;
    self->unknown_0x93 = 0;
    self->unknown_0x94 = 0;
    self->unknown_0x92 = 0;
    self->unknown_0x7C = 0;
    self->unknown_0x95 = 0;
    self->isBoosting = 0;
    self->isOnJumpPad = 0;
    self->isOnBoostRamp = 0;
    self->isOverZipper = 0;
    self->hasMTBoost = 0;
    self->unknown_0xA8 = 0;
    self->unknown_0xAE4 = 2;
    self->isManualDrifting = 0;
    self->unknown_0xAC = 0;
    self->unknown_0xAD = 0;
    self->hasTrickBoost = 0;
    self->unknown_0xB0 = 0;
    self->unknown_0x4C = 690;
    self->unknown_0x50 = 540;
    self->frameTimer3 = 1000;
    self->frameTimer4 = 1000;
    self->unknown_0xB8 = 255;
    self->float_0xABC[0] = 2.0f;
    self->hasHitItem = 0;
    self->unknown_0xBA = 0;
    self->unknown_0x794 = 0;
    self->unknown_0xBB = 0;
    self->unknown_0xBC = 0;
    self->unknown_0x994[6] = 255;
    self->unknown_0xBD = 0;
    self->unknown_0xBE = 0;
    self->unknown_0xBF = 0;
    self->unknown_0xC0 = 0;
    self->unknown_0xC1 = 0;
    self->unknown_0xC2 = 0;
    self->unknown_0xC3 = 0;
    self->unknown_0x130 = 0;
    self->unknown_0xF7 = 0;
    self->unknown_0xF6 = 0;
    self->unknown_0xF8 = 0;
    self->unknown_0xF9 = 0;
    self->unknown_0xFB = 1;
    self->unknown_0xFA = 1;
    self->unknown_0xFC = 0;
    self->unknown_0xFD = 0;
    self->float_0xABC[1] = 10.0f;
    self->float_0xABC[2] = 0.7f;
    self->vector_0x100.set(lbl_802A4100);
    self->unknown_0x10C = 0;
    self->float_0xABC[3] = 0.75f;
    self->float_0xABC[4] = 20.0f;
    self->unknown_0xA9 = 0;
    self->isAcceleratingAtStart = 0;
    u8 playerCount = spInstance__Q26System10RaceConfig->playerCount;
    u8 category = playerCount / 3;
    u8 remainder = playerCount % 3;
    if (remainder == 0) {
        self->playerCountCategory = category;
        self->playerCountCategoryParam = category * 2;
        self->playerCount = playerCount;
    }
    else if (remainder == 1) {
        self->playerCountCategory = category;
        self->playerCountCategoryParam = category * 2;
        self->playerCount = playerCount;
    }
    else if (remainder == 2) {
        self->playerCountCategory = category;
        self->playerCountCategoryParam = category * 2 + 1;
        self->playerCount = playerCount;
    }
    for (int i = 0; i < 3; i++) self->unknown_0xAB4[i] = 0;
    for (int i = 0; i < 4; i++) {
        self->unknown_0x164[i] = -1;
        self->unknown_0x164[4 + i] = -1;
        self->unknown_0x164[8 + i] = 0;
    }
    self->softSpeedLimitOr50 = 120.0f;
    self->unknown_0x795 = 0;
    self->unknown_0x79C = 200;
    self->driftState = 0;
    self->unknown_0x7B0 = 0;
    self->playerPosition.clear();
    self->speed.clear();
    self->speedNorm = ZERO;
    self->prevSpeedNorm = ZERO;
    self->hitboxPosition.clear();
    for (int i = 0; i < 2; i++) {
        self->backWheelPos[i].clear();
        self->prevBackWheelPos[i].clear();
        self->diffWheelPositions[i].clear();
        self->distanceBackWheels1Frame[i] = ZERO;
        self->isBackWheelOnFloor[i] = false;
    }
    self->vector_0x80c.clear();
    self->initialYPos = *bsp__Q24Kart15KartObjectProxyCFv(self->kartPlayer);
    if (self->isBike == 0) self->wheelCount = 4;
    else if (self->isBike == 1) self->wheelCount = 2;
    if (self->isBlueFalcon) self->wheelCount = 3;
    u8 count = 0;
    for (int i = 0; i < 2; i++) {
        if (self->exhaustParticleSet2->getType(i) == 0) {
            count += 2;
            self->bool_0x848[i * 2] = true;
            self->bool_0x848[i * 2 + 1] = true;
        }
        else if (self->exhaustParticleSet2->getType(i) == 1) {
            count += 1;
            self->bool_0x848[i * 2] = true;
        }
        else if (self->exhaustParticleSet2->getType(i) == 2) {
            count += 1;
            self->bool_0x848[i * 2 + 1] = true;
        }
    }
    self->unknown_0x38 = count;
    self->unknown_0x39 = count >= 3;
    for (int i = 0; i < 4; i++) {
        self->vector_0x84C[i].clear();
        self->vector_0x84cPrev[i].clear();
        makeIdentity__Q23EGG9Matrix34fFv(&self->boostMat[i]);
        self->unknown_0x96D[i] = 0;
    }
    self->isAccelerating = false;
    self->unknown_kartParam.set(self->exhaustParticleSet2->unk30);
    self->unknown_kartParam2.set(self->exhaustParticleSet2->unk3C);
    self->screenIdx = KartObjectProxy_getScreenIdx(self->kartPlayer);
    if (self->isLiveView) self->screenIdx = 0;
    if (self->isCPUOrRealOnline && self->screenIdx != -1) {
        self->isLocal = true;
        self->isCPUOrRealOnline = false;
    }
    fn_1_1A0DFC(self);
    EffectPlayer_setOffroadColors(self);
    self->float_0x974[0] = ZERO;
    self->float_0x974[1] = ZERO;
}

/* EffectPlayer_loadEffects, Effects::Player::LoadEffects */
extern "C" void EffectPlayer_loadEffects(Player* self) {
    self->playerIdPlus2 = self->playerId + 2;
    for (int i = 0; i < 44; i++) self->rk_raceEffects[i] = 0;
    for (int i = 44; i < 58; i++) self->rk_raceEffects[i] = 0;
    for (int i = 58; i < 74; i++) self->rk_raceEffects[i] = 0;
    for (int i = 74; i < 92; i++) self->rk_raceEffects[i] = 0;
    if (!self->isGhost) {
        if (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[74], "rk_dirtSmokeA", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[75], "rk_dirtSmokeA", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[76], "rk_weed", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[77], "rk_weed", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[80], "rk_water", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[81], "rk_water", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[86], "rk_mud", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[87], "rk_mud", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[88], "rk_flower", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[89], "rk_flower", self->playerIdPlus2);
            if (self->isDC) {
                CREATE_EFFECT(self->rk_raceEffects[90], "rk_stoneTile", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[91], "rk_stoneTile", self->playerIdPlus2);
            } else if (self->isGV) {
                CREATE_EFFECT(self->rk_raceEffects[90], "rk_stoneVolc", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[91], "rk_stoneVolc", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[90], "rk_stone", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[91], "rk_stone", self->playerIdPlus2);
            }
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[78], "rk_snowHDirt", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[78], "rk_snowHDirtS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer || self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[82], "rk_snowRoad0", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[83], "rk_snowRoad0", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[84], "rk_snowRoad1", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[85], "rk_snowRoad1", self->playerIdPlus2);
        }
    }
    if (!self->isGhost) {
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[0], "rk_crash", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[0], "rk_crashS", self->playerIdPlus2);
        }
        CREATE_EFFECT(self->rk_raceEffects[1], "rk_wave", self->playerIdPlus2);
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[2], "rk_uchiage", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[2], "rk_uchiageS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[3], "rk_slipStreamPre", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[3], "rk_slipStreamPreS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[4], "rk_slipStream", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[4], "rk_slipStreamS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[5], "rk_star", 15);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[5], "rk_starS", 15);
        }
        if (self->isHumanPlayer || self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[6], "rk_killer", 15);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[6], "rk_killerS", 15);
        }
        if (self->isHumanPlayer || self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[7], "rk_killer1T", 15);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[7], "rk_killer1TS", 15);
        }
        if (self->isRedTeam) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunder_B", 15);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunderS_B", 15);
            }
        } else if (self->isBlueTeam) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunder_R", 15);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunderS_R", 15);
            }
        } else if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunder", 15);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[8], "rk_thunderS", 15);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[9], "rk_kaminariGumo", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[9], "rk_kaminariGumoS", self->playerIdPlus2);
        }
        if (self->isRedTeam) {
            CREATE_EFFECT(self->rk_raceEffects[10], "rk_thunderBiri_B", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[11], "rk_thunderBiri", self->playerIdPlus2);
        } else if (self->isBlueTeam) {
            CREATE_EFFECT(self->rk_raceEffects[10], "rk_thunderBiri_R", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[11], "rk_thunderBiri", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[10], "rk_thunderBiri", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[11], "rk_thunderBiri", self->playerIdPlus2);
        }
        if (self->hasEpropeller) {
            CREATE_EFFECT(self->rk_raceEffects[12], "rk_epropellerBiri", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[13], "rk_kurokoge", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[13], "rk_kurokogeS", self->playerIdPlus2);
        }
        if (self->hasEntry) {
            CREATE_EFFECT(self->rk_raceEffects[14], "rk_entry", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[15], "rk_kyodai", 15);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[15], "rk_kyodaiS", 15);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[15], "rk_kyodaiSS", 15);
        }
        if (self->isBlueTeam) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[16], "rk_pow_R", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[16], "rk_powS_R", self->playerIdPlus2);
            }
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[17], "rk_pow1_R", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[17], "rk_pow1_RS", self->playerIdPlus2);
            }
            CREATE_EFFECT(self->rk_raceEffects[18], "rk_powUp_R", self->playerIdPlus2);
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[19], "rk_powReduce_R", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[19], "rk_powReduceS_R", self->playerIdPlus2);
            }
        } else {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[16], "rk_pow", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[16], "rk_powS", self->playerIdPlus2);
            }
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[17], "rk_pow1", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[17], "rk_pow1S", self->playerIdPlus2);
            }
            CREATE_EFFECT(self->rk_raceEffects[18], "rk_powUp", self->playerIdPlus2);
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[19], "rk_powReduce", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[19], "rk_powReduceS", self->playerIdPlus2);
            }
        }
        if (self->isRedTeam) {
            CREATE_EFFECT(self->rk_raceEffects[20], "rk_niseBoxBiri_B", self->playerIdPlus2);
            if (!self->hasMultipleScreens) {
                CREATE_EFFECT(self->rk_raceEffects[22], "rk_niseBox_B", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[22], "rk_niseBoxS_B", self->playerIdPlus2);
            }
        } else {
            CREATE_EFFECT(self->rk_raceEffects[20], "rk_niseBoxBiri", self->playerIdPlus2);
            if (!self->hasMultipleScreens) {
                CREATE_EFFECT(self->rk_raceEffects[22], "rk_niseBox", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->rk_raceEffects[22], "rk_niseBoxS", self->playerIdPlus2);
            }
        }
        CREATE_EFFECT(self->rk_raceEffects[21], "rk_niseBoxVan", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[23], "rk_pochaWaterMini", self->playerIdPlus2);
        if (self->hasPocha) {
            CREATE_EFFECT(self->rk_raceEffects[24], "rk_jugemWater", self->playerIdPlus2);
        }
        if (self->hasPocha) {
            CREATE_EFFECT(self->rk_raceEffects[25], "rk_jugemWaterGrd", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[26], "rk_startMiss", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[26], "rk_startMissS", self->playerIdPlus2);
        }
        if (self->isSL) {
            CREATE_EFFECT(self->rk_raceEffects[27], "rk_ice", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[28], "rk_spinHalfL", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[28], "rk_spinHalfLS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[29], "rk_spinL", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[29], "rk_spinLS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[30], "rk_spinHalfR", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[30], "rk_spinHalfRS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[31], "rk_spinR", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[31], "rk_spinRS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[32], "rk_crashWater", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[32], "rk_crashWaterS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[33], "rk_spinWaterHalf", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[33], "rk_spinWaterHalfS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[34], "rk_spinWater", self->playerIdPlus2);
        } else if (self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[34], "rk_spinWaterS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer || self->isCPUOrRealOnlineANDhasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[35], "rk_itemBox", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[35], "rk_itemBoxS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[41], "rk_oil", self->playerIdPlus2);
        }
        if (self->effectHolder_0x1A != 0) {
            CREATE_EFFECT(self->rk_raceEffects[42], "rk_coinGetS", self->playerIdPlus2);
        }
    }
    if (self->isLocal) {
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[44], "rk_koukasen", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[45], "rk_koukasenM", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[46], "rk_koukasenS", self->playerIdPlus2);
        }
        if (self->screenIdx != -1) {
            switch (self->playerId) {
            case 0:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_1P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_1P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_1P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_1P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_1P", self->playerIdPlus2);
                break;
            case 1:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_2P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_2P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_2P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_2P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_2P", self->playerIdPlus2);
                break;
            case 2:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_3P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_3P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_3P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_3P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_3P", self->playerIdPlus2);
                break;
            case 3:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_4P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_4P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_4P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_4P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_4P", self->playerIdPlus2);
                break;
            case 4:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_5P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_5P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_5P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_5P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_5P", self->playerIdPlus2);
                break;
            case 5:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_6P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_6P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_6P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_6P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_6P", self->playerIdPlus2);
                break;
            case 6:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_7P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_7P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_7P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_7P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_7P", self->playerIdPlus2);
                break;
            case 7:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_8P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_8P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_8P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_8P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_8P", self->playerIdPlus2);
                break;
            case 8:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_9P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_9P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_9P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_9P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_9P", self->playerIdPlus2);
                break;
            case 9:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_10P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_10P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_10P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_10P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_10P", self->playerIdPlus2);
                break;
            case 10:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_11P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_11P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_11P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_11P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_11P", self->playerIdPlus2);
                break;
            case 11:
                CREATE_EFFECT(self->rk_raceEffects[47], "rk_gessoA_12P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[48], "rk_gessoB_12P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[49], "rk_gessoA0_12P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[50], "rk_gessoB0_12P", self->playerIdPlus2);
                CREATE_EFFECT(self->rk_raceEffects[51], "rk_gessoC0_12P", self->playerIdPlus2);
                break;
            }
        }
        CREATE_EFFECT(self->rk_raceEffects[52], "rk_moyaW2D", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[53], "rk_housi2D", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[54], "rk_housi2Ddemo", self->playerIdPlus2);
        if (self->isDKSC) {
            CREATE_EFFECT(self->rk_raceEffects[55], "rk_snow", self->playerIdPlus2);
        }
        if (self->hasEnvFire) {
            CREATE_EFFECT(self->rk_raceEffects[56], "rk_EnvFire", self->playerIdPlus2);
        }
        if (self->hasKareha) {
            CREATE_EFFECT(self->rk_raceEffects[57], "rk_EnvKareha", self->playerIdPlus2);
        }
        CREATE_EFFECT(self->rk_raceEffects[36], "rk_housiJmp", self->playerIdPlus2);
        if (self->isDKSC) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->rk_raceEffects[37], "rk_jumpSeikou_SB", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
                CREATE_EFFECT(self->rk_raceEffects[37], "rk_jumpSeikouS_SB", self->playerIdPlus2);
            }
        } else if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[37], "rk_jumpSeikou", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[37], "rk_jumpSeikouS", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[38], "rk_jumpTailB", self->playerIdPlus2);
        }
        if (self->hasPseaOrVenice_Nami) {
            CREATE_EFFECT(self->rk_raceEffects[39], "rk_awa", self->playerIdPlus2);
        }
        CREATE_EFFECT(self->rk_raceEffects[40], "rk_weedWall", self->playerIdPlus2);
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->rk_raceEffects[43], "rk_hitA", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->rk_raceEffects[43], "rk_hitAS", self->playerIdPlus2);
        }
    }
    if (self->isLocal || self->isCPUOrRealOnline) {
        CREATE_EFFECT(self->rk_raceEffects[58], "rk_gasSmoke", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[59], "rk_gasSmoke", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[60], "rk_gasSmoke", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[61], "rk_gasSmoke", self->playerIdPlus2);
    }
    if (self->isLocal) {
        if (!self->hasMultipleScreens) {
            CREATE_EFFECT(self->rk_raceEffects[62], "rk_gasSmokeOneT", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[63], "rk_gasSmokeOneT", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[64], "rk_gasSmokeOneT", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[65], "rk_gasSmokeOneT", self->playerIdPlus2);
        } else {
            CREATE_EFFECT(self->rk_raceEffects[62], "rk_gasSmokeOneTS", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[63], "rk_gasSmokeOneTS", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[64], "rk_gasSmokeOneTS", self->playerIdPlus2);
            CREATE_EFFECT(self->rk_raceEffects[65], "rk_gasSmokeOneTS", self->playerIdPlus2);
        }
    }
    if (self->isHumanPlayer) {
        CREATE_EFFECT(self->rk_raceEffects[66], "rk_miniTurbo1T", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[67], "rk_miniTurbo1T", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[68], "rk_miniTurbo1T", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[69], "rk_miniTurbo1T", self->playerIdPlus2);
    }
    if (self->isHumanPlayer || self->isGhost) {
        CREATE_EFFECT(self->rk_raceEffects[70], "rk_miniTurbo", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[71], "rk_miniTurbo", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[72], "rk_miniTurbo", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[73], "rk_miniTurbo", self->playerIdPlus2);
    } else {
        CREATE_EFFECT(self->rk_raceEffects[70], "rk_miniTurboS", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[71], "rk_miniTurboS", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[72], "rk_miniTurboS", self->playerIdPlus2);
        CREATE_EFFECT(self->rk_raceEffects[73], "rk_miniTurboS", self->playerIdPlus2);
    }
    self->kartEffects = 0;
    self->kartDriftEffects = 0;
    self->bikeEffects = 0;
    self->bikeDriftEffects = 0;
    if (self->isBike == 0) {
        self->kartEffects = new Effect*[8];
        self->kartDriftEffects = new Effect*[36];
        for (int i = 0; i < 8; i++) self->kartEffects[i] = 0;
        for (int i = 0; i < 36; i++) self->kartDriftEffects[i] = 0;
        if (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens || self->isGhost) {
            if (self->isAutomaticDrift) {
                CREATE_EFFECT(self->kartDriftEffects[0], "rk_driftSmoke", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[1], "rk_driftSmoke", self->playerIdPlus2);
                if (self->isLocalAndHas3OrMoreScreens) {
                    CREATE_EFFECT(self->kartDriftEffects[32], "rk_autoDriftLS", self->playerIdPlus2);
                    CREATE_EFFECT(self->kartDriftEffects[33], "rk_autoDriftRS", self->playerIdPlus2);
                } else {
                    CREATE_EFFECT(self->kartDriftEffects[32], "rk_autoDriftL", self->playerIdPlus2);
                    CREATE_EFFECT(self->kartDriftEffects[33], "rk_autoDriftR", self->playerIdPlus2);
                }
            } else if (self->isLocal || self->isCPUOrRealOnline) {
                CREATE_EFFECT(self->kartDriftEffects[0], "rk_driftSmoke", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[1], "rk_driftSmoke", self->playerIdPlus2);
            }
        }
        if (self->isLocal || self->isCPUOrRealOnline) {
            CREATE_EFFECT(self->kartDriftEffects[34], "rk_brakeSmk", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[35], "rk_brakeSmk", self->playerIdPlus2);
        }
        if (self->isLocal || self->isGhost) {
            if (self->has3OrMoreScreens && self->isLocal) {
                CREATE_EFFECT(self->kartDriftEffects[3], "rk_driftSpark1L_Spark01S", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[5], "rk_driftSpark1R_Spark01S", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[7], "rk_driftSpark2L_Spark01S", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[9], "rk_driftSpark2R_Spark01S", self->playerIdPlus2);
            } else if (self->hasMultipleScreens && self->isLocal) {
                CREATE_EFFECT(self->kartDriftEffects[2], "rk_driftSpark1L_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[3], "rk_driftSpark1L_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[4], "rk_driftSpark1R_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[5], "rk_driftSpark1R_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[6], "rk_driftSpark2L_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[7], "rk_driftSpark2L_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[8], "rk_driftSpark2R_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[9], "rk_driftSpark2R_Spark01M", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->kartDriftEffects[2], "rk_driftSpark1L_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[3], "rk_driftSpark1L_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[4], "rk_driftSpark1R_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[5], "rk_driftSpark1R_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[6], "rk_driftSpark2L_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[7], "rk_driftSpark2L_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[8], "rk_driftSpark2R_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[9], "rk_driftSpark2R_Spark01", self->playerIdPlus2);
            }
        } else if (!self->has3OrMoreScreens) {
            CREATE_EFFECT(self->kartDriftEffects[3], "rk_driftSpark1L_Spark01S", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[5], "rk_driftSpark1R_Spark01S", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[7], "rk_driftSpark2L_Spark01S", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[9], "rk_driftSpark2R_Spark01S", self->playerIdPlus2);
        }
        if (self->isLocal) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->kartDriftEffects[10], "rk_driftSpark1L1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[11], "rk_driftSpark1L1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[12], "rk_driftSpark1L1T_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[13], "rk_driftSpark1R1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[14], "rk_driftSpark1R1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[15], "rk_driftSpark1R1T_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[16], "rk_driftSpark2L1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[17], "rk_driftSpark2L1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[18], "rk_driftSpark2L1T_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[19], "rk_driftSpark2R1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[20], "rk_driftSpark2R1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[21], "rk_driftSpark2R1T_Spark01", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens) {
                CREATE_EFFECT(self->kartDriftEffects[10], "rk_driftSpark1L1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[11], "rk_driftSpark1L1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[12], "rk_driftSpark1L1T_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[13], "rk_driftSpark1R1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[14], "rk_driftSpark1R1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[15], "rk_driftSpark1R1T_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[16], "rk_driftSpark2L1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[17], "rk_driftSpark2L1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[18], "rk_driftSpark2L1T_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[19], "rk_driftSpark2R1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[20], "rk_driftSpark2R1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[21], "rk_driftSpark2R1T_Spark01M", self->playerIdPlus2);
            }
        }
        if (self->isLocal) {
            if (self->hasMultipleScreens) {
                CREATE_EFFECT(self->kartDriftEffects[22], "rk_driftSpark1L_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[23], "rk_driftSpark1R_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[24], "rk_driftSpark2L_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[25], "rk_driftSpark2R_Chip00M", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->kartDriftEffects[22], "rk_driftSpark1L_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[23], "rk_driftSpark1R_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[24], "rk_driftSpark2L_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->kartDriftEffects[25], "rk_driftSpark2R_Chip00", self->playerIdPlus2);
            }
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->kartDriftEffects[26], "rk_start0", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[27], "rk_start1", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[28], "rk_start2", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[29], "rk_start0", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[30], "rk_start1", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[31], "rk_start2", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->kartDriftEffects[26], "rk_startS", self->playerIdPlus2);
            CREATE_EFFECT(self->kartDriftEffects[29], "rk_startS", self->playerIdPlus2);
        }
        if (!self->isGhost) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->kartEffects[0], "rk_jumpSmoke", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens) {
                CREATE_EFFECT(self->kartEffects[0], "rk_jumpSmokeS", self->playerIdPlus2);
            }
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->kartEffects[1], "rk_jumpSmokeMini", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
                CREATE_EFFECT(self->kartEffects[1], "rk_jumpSmokeMiniS", self->playerIdPlus2);
            }
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->kartEffects[2], "rk_wheelSpin0", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[3], "rk_wheelSpin1", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[4], "rk_wheelSpin2", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[5], "rk_wheelSpin0", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[6], "rk_wheelSpin1", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[7], "rk_wheelSpin2", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->kartEffects[2], "rk_wheelSpinS", self->playerIdPlus2);
            CREATE_EFFECT(self->kartEffects[5], "rk_wheelSpinS", self->playerIdPlus2);
        }
    } else if (self->isBike == 1) {
        for (int i = 74, j = 74; i < 83; i++, j += 2) self->rk_raceEffects[i] = self->rk_raceEffects[j];
        for (int i = 83; i < 92; i++) self->rk_raceEffects[i] = 0;
        self->bikeEffects = new Effect*[8];
        self->bikeDriftEffects = new Effect*[28];
        for (int i = 0; i < 8; i++) self->bikeEffects[i] = 0;
        for (int i = 0; i < 28; i++) self->bikeDriftEffects[i] = 0;
        if (!self->isGhost) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->bikeEffects[0], "rk_jumpSmokeBikeL", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeEffects[1], "rk_jumpSmokeBikeS", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeEffects[2], "rk_jumpSmokeBikeS", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isCPUOrRealOnlineANDHas2Screens || self->isLocalAndHas3OrMoreScreens) {
                CREATE_EFFECT(self->bikeEffects[0], "rk_jumpSmokeBikeL_S", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeEffects[1], "rk_jumpSmokeBikeS_S", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeEffects[2], "rk_jumpSmokeBikeS_S", self->playerIdPlus2);
            }
        }
        if (self->isLocal) {
            CREATE_EFFECT(self->bikeEffects[3], "rk_jumpSmokeBikeLMini", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->bikeEffects[4], "rk_wheelSpin0", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeEffects[5], "rk_wheelSpin1", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeEffects[6], "rk_wheelSpin2", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->bikeEffects[4], "rk_wheelSpinS", self->playerIdPlus2);
        }
        CREATE_EFFECT(self->bikeEffects[7], "rk_wheelie", self->playerIdPlus2);
        if (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas3OrMoreScreens || self->isGhost) {
            if (self->isLocal || self->isCPUOrRealOnline) {
                CREATE_EFFECT(self->bikeDriftEffects[0], "rk_driftSmoke", self->playerIdPlus2);
            }
            if (self->isAutomaticDrift) {
                if (self->isLocalAndHas3OrMoreScreens) {
                    CREATE_EFFECT(self->bikeDriftEffects[26], "rk_autoDriftLBS", self->playerIdPlus2);
                    CREATE_EFFECT(self->bikeDriftEffects[27], "rk_autoDriftRBS", self->playerIdPlus2);
                } else {
                    CREATE_EFFECT(self->bikeDriftEffects[26], "rk_autoDriftLB", self->playerIdPlus2);
                    CREATE_EFFECT(self->bikeDriftEffects[27], "rk_autoDriftRB", self->playerIdPlus2);
                }
            }
        }
        if (self->isLocal || self->isCPUOrRealOnline) {
            CREATE_EFFECT(self->bikeDriftEffects[25], "rk_brakeSmk", self->playerIdPlus2);
        }
        if (self->isLocal || self->isGhost) {
            if (self->has3OrMoreScreens && self->isLocal) {
                CREATE_EFFECT(self->bikeDriftEffects[2], "rk_driftSpark1LB_Spark01S", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[4], "rk_driftSpark1RB_Spark01S", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[6], "rk_driftSpark1CB_Spark01S", self->playerIdPlus2);
            } else if (self->hasMultipleScreens && self->isLocal) {
                CREATE_EFFECT(self->bikeDriftEffects[1], "rk_driftSpark1LB_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[2], "rk_driftSpark1LB_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[3], "rk_driftSpark1RB_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[4], "rk_driftSpark1RB_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[5], "rk_driftSpark1CB_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[6], "rk_driftSpark1CB_Spark01M", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->bikeDriftEffects[1], "rk_driftSpark1LB_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[2], "rk_driftSpark1LB_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[3], "rk_driftSpark1RB_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[4], "rk_driftSpark1RB_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[5], "rk_driftSpark1CB_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[6], "rk_driftSpark1CB_Spark01", self->playerIdPlus2);
            }
        } else if (!self->has3OrMoreScreens) {
            CREATE_EFFECT(self->bikeDriftEffects[2], "rk_driftSpark1LB_Spark01S", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeDriftEffects[4], "rk_driftSpark1RB_Spark01S", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeDriftEffects[6], "rk_driftSpark1CB_Spark01S", self->playerIdPlus2);
        }
        if (self->isLocal) {
            if (self->isHumanPlayer) {
                CREATE_EFFECT(self->bikeDriftEffects[7], "rk_driftSpark1LB1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[8], "rk_driftSpark1LB1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[9], "rk_driftSpark1LB1T_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[10], "rk_driftSpark1RB1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[11], "rk_driftSpark1RB1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[12], "rk_driftSpark1RB1T_Spark01", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[13], "rk_driftSpark1CB1T_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[14], "rk_driftSpark1CB1T_Spark00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[15], "rk_driftSpark1CB1T_Spark01", self->playerIdPlus2);
            } else if (self->isLocalAndHas2Screens) {
                CREATE_EFFECT(self->bikeDriftEffects[7], "rk_driftSpark1LB1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[8], "rk_driftSpark1LB1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[9], "rk_driftSpark1LB1T_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[10], "rk_driftSpark1RB1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[11], "rk_driftSpark1RB1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[12], "rk_driftSpark1RB1T_Spark01M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[13], "rk_driftSpark1CB1T_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[14], "rk_driftSpark1CB1T_Spark00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[15], "rk_driftSpark1CB1T_Spark01M", self->playerIdPlus2);
            }
        }
        if (self->isLocal) {
            if (self->hasMultipleScreens) {
                CREATE_EFFECT(self->bikeDriftEffects[16], "rk_driftSpark1LB_Chip00M", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[17], "rk_driftSpark1RB_Chip00M", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->bikeDriftEffects[16], "rk_driftSpark1LB_Chip00", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[17], "rk_driftSpark1RB_Chip00", self->playerIdPlus2);
            }
        }
        if (self->isInsideDrift && (self->isHumanPlayer || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens || self->isCPUOrRealOnlineANDhasMultipleScreens || self->isGhost)) {
            if (self->isDKSC) {
                CREATE_EFFECT(self->bikeDriftEffects[18], "rk_hangOnL_SB", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[19], "rk_hangOnR_SB", self->playerIdPlus2);
            } else {
                CREATE_EFFECT(self->bikeDriftEffects[18], "rk_hangOnL", self->playerIdPlus2);
                CREATE_EFFECT(self->bikeDriftEffects[19], "rk_hangOnR", self->playerIdPlus2);
            }
            CREATE_EFFECT(self->bikeDriftEffects[20], "rk_hangOnLTail", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeDriftEffects[21], "rk_hangOnRTail", self->playerIdPlus2);
        }
        if (self->isHumanPlayer) {
            CREATE_EFFECT(self->bikeDriftEffects[22], "rk_start0", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeDriftEffects[23], "rk_start1", self->playerIdPlus2);
            CREATE_EFFECT(self->bikeDriftEffects[24], "rk_start2", self->playerIdPlus2);
        } else if (self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
            CREATE_EFFECT(self->bikeDriftEffects[22], "rk_startS", self->playerIdPlus2);
        }
    }
    fn_1_1A0A50(self);
}

/* EffectPlayer_toggle, Effects::Player::Toggle */
extern "C" void EffectPlayer_toggle(Player* self, int isDisabled) {
    if (isDisabled) {
        self->isDisabled[0] = true;
        self->isDisabled[2] = true;
    }
    else {
        self->isDisabled[2] = false;
        self->isDisabled[0] = false;
        self->isDisabled[1] = false;
    }
}

/* EffectPlayer_update, Effects::Player::Update */
extern "C" void EffectPlayer_update(Player* self) {
    bool hasVanished = false;
    self->unknown_0x130++;
    self->hasVanished = self->kartPlayer->state()->hasVanished;
    if (self->hasVanished) {
        hasVanished = true;
        EffectPlayer_killEffects(self, true);
        self->automaticDisable = true;
    }
    if (!hasVanished) {
        EffectPlayer_updateValues(self);
        if (!self->isGhost) {
            if (EffectPlayer_updateInBillEffects(self)) return;
            EffectPlayer_updateItemEffect(self);
        }
        bool isDisabled = self->isDisabled[2];
        if (isDisabled && hasStarted(isDisabled, self->was0x7TruePrev)) EffectPlayer_killEffects(self, false);
        self->was0x7TruePrev = self->isDisabled[2];
        if (!self->isDisabled[2] || self->isLiveView) {
            fn_1_184308(self);
            EffectPlayer_updateNonItemEffects(self);
            fn_1_18693C(self);
        }
    }
}

/* EffectPlayer_updateValues, Effects::Player::UpdateValues */
extern "C" void EffectPlayer_updateValues(Player* self) {
    self->playerPosition.set(*getPos__Q24Kart15KartObjectProxyCFv(self->kartPlayer));
    self->automaticDisable = hasAllFlags(&kartAccessor_50__Q24Kart15KartObjectProxyFv(self->kartPlayer)[8], 0x1010101);
    self->playerMat.set(*getPose__Q24Kart15KartObjectProxyCFv(self->kartPlayer));
    self->playerScale.set(*getScale__Q24Kart15KartObjectProxyFv(self->kartPlayer));
    bool isSquished = false;
    if (KartObjectProxy_getCurDamageType(self->kartPlayer) == 14 || self->kartPlayer->flags()[3] & 0x10000) isSquished = true;
    self->isSquishedByNotACar = isSquished;
    fn_1_1A30A8(self);
    self->speed.set(*playerPointers_getSpeed(self->kartPlayer));
    self->speedNorm = self->speed.length();
    self->engineSpeed = getVehicleSpeed__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    self->softSpeedLimitOr50 = kartMove__Q24Kart15KartObjectProxyFv(self->kartPlayer)->softSpeedLimit;
    if (self->softSpeedLimitOr50 < 50.0f) self->softSpeedLimitOr50 = 50.0f;
    if (self->isBike == 0) {
        Vec3 frontNormal, backNormal, normal;
        if (!self->isBlueFalcon) {
            self->backWheelPos[0].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 2));
            self->backWheelPos[1].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 3));
            self->isBackWheelOnFloor[0] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 2);
            self->isBackWheelOnFloor[1] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 3);
            if (wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 0)) frontNormal.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 0)->floorNormal);
            else frontNormal.set(RKSystem_ey);
            if (wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 3)) backNormal.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 3)->floorNormal);
            else backNormal.set(RKSystem_ey);
            normal.set(Vec3_add(&frontNormal, &backNormal));
            normalise2__Q23EGG8Vector3fFv(&normal);
            makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, getColumn__5FieldFRCQ23EGG9Matrix34fi(&self->playerMat, 2), &self->mat_0x818);
            self->mat_0x818.setTranslation(self->playerPosition);
        }
        else {
            self->backWheelPos[0].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 1));
            self->backWheelPos[1].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 2));
            self->isBackWheelOnFloor[0] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 1);
            self->isBackWheelOnFloor[1] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 2);
            if (wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 0)) frontNormal.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 0)->floorNormal);
            else frontNormal.set(RKSystem_ey);
            if (wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 2)) backNormal.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 2)->floorNormal);
            else backNormal.set(RKSystem_ey);
            normal.set(Vec3_add(&frontNormal, &backNormal));
            normalise2__Q23EGG8Vector3fFv(&normal);
            makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, getColumn__5FieldFRCQ23EGG9Matrix34fi(&self->playerMat, 2), &self->mat_0x818);
            self->mat_0x818.setTranslation(self->playerPosition);
        }
    }
    else if (self->isBike == 1) {
        self->backWheelPos[0].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 0));
        self->backWheelPos[1].set(*KartObjectProxy_getWheelSpeed(self->kartPlayer, 1));
        self->isBackWheelOnFloor[0] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 0);
        self->isBackWheelOnFloor[1] = wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, 1);
        if (self->isBackWheelOnFloor[1]) self->vector_0x80c.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 1)->floorNormal);
        else self->vector_0x80c.set(RKSystem_ey);
        makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(self->vector_0x80c, getColumn__5FieldFRCQ23EGG9Matrix34fi(&self->playerMat, 2), &self->mat_0x818);
        self->mat_0x818.setTranslation(self->backWheelPos[1]);
    }
    self->isInStar = self->kartPlayer->state()->isInStar;
    self->isInBullet = self->kartPlayer->state()->isInBullet;
    self->isInMega = self->kartPlayer->state()->isInMega;
    self->hasTC = self->kartPlayer->state()->hasThunderCloud;
    self->hasHitItem = self->kartPlayer->state()->isHit;
    if (self->unknown_0x69) self->unknown_0x78 = 0;
    if (self->unknown_0x64 != -1 && self->unknown_0x64 <= self->unknown_0x60) self->unknown_0x64++;
    self->isInPreRespawn = self->kartPlayer->state()->isBeforeRespawn;
    self->unknown_0x98 = self->isInPreRespawn && !self->isInPreRespawn1framedelayed;
    self->isInPreRespawn1framedelayed = self->isInPreRespawn;
    self->was0x9TruePrev = self->unknown_0x9;
    self->unknown_0x9 = false;
    if (self->isLiveView) self->unknown_0x9 = true;
    self->unknown_0xC0 = spInstance__13CameraManager->cameras[self->screenIdx]->flag10;
    self->unknown_0xBE = self->unknown_0xC0 && !self->unknown_0xBD;
    self->unknown_0xBF = !self->unknown_0xC0 && self->unknown_0xBD;
    self->unknown_0xBD = self->unknown_0xC0;
    self->unknown_0xF4 = 0;
    if (self->isLiveView) {
        bool isWatched = spInstance__13CameraManager->cameras[0]->playerId == self->playerId;
        self->unknown_0xFC = 0;
        self->unknown_0xFD = 0;
        self->unknown_0xFA = isWatched;
        if (isWatched && !self->unknown_0xFB) self->unknown_0xFC = 1;
        if (!self->unknown_0xFA && self->unknown_0xFB) self->unknown_0xFD = 1;
        self->unknown_0xFB = self->unknown_0xFA;
    }
    self->unknown_0xF8 = 0;
    self->unknown_0xF9 = 0;
    self->unknown_0xF6 = spInstance__13CameraManager->cameras[self->screenIdx]->flag13;
    if (self->unknown_0xF6 && !self->unknown_0xF7) self->unknown_0xF8 = 1;
    if (!self->unknown_0xF6 && self->unknown_0xF7) self->unknown_0xF9 = 1;
    self->unknown_0xF7 = self->unknown_0xF6;
}

/* fn_1_184308 */
static inline bool hasRecentCollision(const Player* self) {
    bool result = false;
    if (self->framesSinceCollision[0] < 60 || self->framesSinceCollision[1] < 60 || self->framesSinceCollision[2] < 60) result = true;
    return result;
}
static inline bool isNearCollision(const Player* self) {
    bool result = true;
    if (!hasRecentCollision(self) && self->framesSinceCollision[3] >= 60) result = false;
    return result;
}
extern "C" void fn_1_184308(Player* self) {
    fn_1_190798(self);
    self->frameTimer2++;
    if (hasStarted(self->unknown_0x25, self->unknown_0x26)) self->unknown_0x27 = 1;
    else self->unknown_0x27 = 0;
    if (hasEnded(self->unknown_0x25, self->unknown_0x26)) self->unknown_0x28 = 1;
    else self->unknown_0x28 = 0;
    self->unknown_0x26 = self->unknown_0x25;
    for (int i = 0; i < 5; i++) self->framesSinceCollision[i]++;
    if (self->framesSinceCollision[0] > 100) self->framesSinceCollision[0] = 100;
    if (self->framesSinceCollision[1] > 100) self->framesSinceCollision[1] = 100;
    if (self->framesSinceCollision[2] > 100) self->framesSinceCollision[2] = 100;
    if (self->framesSinceCollision[3] > 100) self->framesSinceCollision[3] = 100;
    if (self->framesSinceCollision[4] > 100) self->framesSinceCollision[4] = 100;
    for (int i = 0; i < 2; i++) {
        self->diffWheelPositions[i].set(VEC3_sub(&self->backWheelPos[i], &self->prevBackWheelPos[i]));
        if (self->diffWheelPositions[i].isZero()) self->distanceBackWheels1Frame[i] = ZERO;
        else self->distanceBackWheels1Frame[i] = self->diffWheelPositions[i].length();
    }
    self->unknown_0x2C[1] = 0;
    if (self->isBike == 0 && self->unknown_0x164[2] == 3) self->unknown_0x2C[1] = 1;
    if (self->isBike == 1 && self->unknown_0x164[1] == 3) self->unknown_0x2C[1] = 1;
    self->isInExplosion = self->kartPlayer->state()->isExploding;
    for (int i = 0; i < 4; i++) {
        self->unknown_0x96D[i] = 0;
        if (self->isInExplosion && getHeightAboveWater__13MapObjManagerFf(self->vector_0x84C[i].y) < ZERO) self->unknown_0x96D[i] = 1;
    }
    self->unknown_0x2F = false;
    if (self->isInExplosion) self->unknown_0x2F = getHeightAboveWater__13MapObjManagerFf(50.0f + (self->playerPosition.y - self->initialYPos)) < ZERO;
    self->unknown_0x2F = self->unknown_0x2F || self->unknown_0x2C[1];
    for (int i = 0; i < 2; i++) {
        if (self->isBackWheelOnFloor[i]) self->framesInAir[i] = 0;
        else self->framesInAir[i]++;
    }
    self->isBoosting = self->kartPlayer->state()->isBoosting;
    self->isOnJumpPad = self->kartPlayer->state()->isOnJumpPad;
    self->isOnBoostRamp = self->kartPlayer->state()->isRampBoost;
    self->hasMTBoost = self->kartPlayer->state()->hasMiniTurboBoost;
    self->hasMushroomBoost = self->kartPlayer->state()->hasMushroomBoost;
    self->isManualDrifting = self->kartPlayer->state()->isManualDrift;
    self->unknown_0xAB = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 2;
    self->isOverZipper = self->kartPlayer->state()->isOverZipper;
    self->hasTrickBoost = self->kartPlayer->state()->hasTrickBoost;
    self->isInCannon = self->kartPlayer->state()->isInCannon;
    self->unknown_0x43 = self->kartPlayer->state()->isUnknown25;
    self->unknown_0x88 = self->kartPlayer->state()->isWheelie;
    bool isGoingBackwards = isDrivingIdle__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    if (isGoingBackwards && self->isGoingBackwards) self->unknown_0x40 = 0;
    self->isGoingBackwards = isGoingBackwards;
    bool isBraking = self->kartPlayer->state()->isBraking;
    self->unknown_0x40++;
    if (self->unknown_0x40 > 1000 || !isBraking) self->unknown_0x40 = 1000;
    self->isBrakingAndBackwards = isBraking && self->unknown_0x40 <= self->unknown_0x3E && self->unknown_0x40 >= self->unknown_0x3C;
    Vec3 direction = self->speed;
    normalise2__Q23EGG8Vector3fFv(&direction);
    bool hasCollided = isNearCollision(self);
    if (self->speedNorm > ONE && !hasCollided) makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(&direction, &self->playerMat2);
    else self->playerMat2.set(self->playerMat);
    self->playerMat2.setTranslation(self->playerPosition);
}

/* EffectPlayer_updateItemEffect, Effects::Player::UpdateItemEffect */
extern "C" void EffectPlayer_updateItemEffect(Player* self) {
    if (self->isInStar && !self->automaticDisable) EffectPlayer_createStarEffect(self);
    else EffectPlayer_updateStarEffect(self);
    if (self->automaticDisable) EffectPlayer_updateStarEffect(self);
    EffectPlayer_updateThunderEffects(self);
    EffectPlayer_updatePowEffect(self);
    EffectPlayer_updatePow1Effect(self);
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOffset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOffset);
    LocalMtx34f local;
    local.matrix = self->playerMat;
    local.matrix.setTranslation(Vec3_add(&self->playerPosition, &worldOffset));
    if (updateAt(self->rk_raceEffects[19], &local.matrix)) self->unknown_0x9 = true;
    if (self->unknown_0x68) {
        if (updateAt(self->rk_raceEffects[18], &self->playerMat)) self->unknown_0x9 = true;
    }
    else if (self->rk_raceEffects[18]->isActive()) {
        if (self->isLocal) fadeAt(self->rk_raceEffects[18], &self->playerMat, &self->playerScale, self->unknown_0xB0);
        else killIfActive(self->rk_raceEffects[18]);
        self->unknown_0x9 = true;
    }
    self->unknown_0x68 = 0;
    EffectPlayer_create25CEffect(self);
    EffectPlayer_create228Effect(self);
    if (self->isSL && self->rk_raceEffects[27]->isActive()) {
        if (updateAt(self->rk_raceEffects[27], &self->playerPosition)) self->unknown_0x9 = true;
    }
    if (self->unknown_0xAD) {
        if (self->rk_raceEffects[35]->isActive()) self->rk_raceEffects[35]->kill();
        self->rk_raceEffects[35]->create();
        clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    }
    if (self->rk_raceEffects[35]->isActive()) {
        float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
        self->rk_raceEffects[35]->setPowerDirection(interpolate(self->float_0xAAC[1], self->float_0xAAC[0], speed, self->softSpeedLimitOr50));
        self->rk_raceEffects[35]->setMatrix(&self->playerMat);
        self->rk_raceEffects[35]->update();
        self->unknown_0x9 = true;
    }
    self->unknown_0xAD = 0;
    EffectPlayer_updateNiseBoxBiriEffect(self);
    if (self->rk_raceEffects[22]->isActive()) {
        float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
        self->rk_raceEffects[22]->setPowerDirection(interpolate(self->float_0xAAC[1], self->float_0xAAC[0], speed, self->softSpeedLimitOr50));
        self->rk_raceEffects[22]->setMatrix(&self->playerMat);
        self->rk_raceEffects[22]->update();
        self->unknown_0x9 = true;
    }
    if (self->rk_raceEffects[21] && self->rk_raceEffects[21]->isActive()) {
        self->rk_raceEffects[21]->setPosition(&self->playerPosition);
        self->rk_raceEffects[21]->update();
        self->unknown_0x9 = true;
    }
    if (updateAt(self->rk_raceEffects[15], &self->playerMat, &self->playerScale, self->unknown_0xB0)) self->unknown_0x9 = true;
    EffectPlayer_updateGessoEffectsVisibility(self);
    if (self->screenIdx != -1 && self->unknown_0x69) {
        self->rk_raceEffects[47]->kill();
        self->rk_raceEffects[49]->kill();
        self->rk_raceEffects[48]->kill();
        self->rk_raceEffects[50]->kill();
        self->rk_raceEffects[51]->kill();
    }
    self->unknown_0x69 = 0;
    self->unknown_0x6A = 0;
}

/* fn_1_185250 */
extern "C" bool fn_1_185250(Player* self) {
    if (self->isDisabled[2]) {
        if (hasStarted(self->isDisabled[2], self->was0x7TruePrev)) EffectPlayer_killEffects(self, 0);
    }
    return self->was0x7TruePrev = self->isDisabled[2];
}

/* fn_1_1852B8 */
extern "C" void fn_1_1852B8(Player* self, bool isHidden) {
    if (hasStarted(self->isDisabled[0], self->isDisabled[1])) {
        for (int i = 0; i < 44; i++) self->rk_raceEffects[i]->setDisableDraw(isHidden);
        for (int i = 0; i < 14; i++) self->rk_raceEffects[44 + i]->setDisableDraw(isHidden);
        for (int i = 0; i < 16; i++) self->rk_raceEffects[58 + i]->setDisableDraw(isHidden);
        if (self->isBike == 0) {
            for (int i = 0; i < 8; i++) self->kartEffects[i]->setDisableDraw(isHidden);
            for (int i = 0; i < 36; i++) self->kartDriftEffects[i]->setDisableDraw(isHidden);
            for (int i = 0; i < 18; i++) self->rk_raceEffects[74 + i]->setDisableDraw(isHidden);
        }
        else if (self->isBike == 1) {
            for (int i = 0; i < 8; i++) self->bikeEffects[i]->setDisableDraw(isHidden);
            for (int i = 0; i < 28; i++) self->bikeDriftEffects[i]->setDisableDraw(isHidden);
            for (int i = 0; i < 9; i++) self->rk_raceEffects[74 + i]->setDisableDraw(isHidden);
        }
        self->isDisabled[1] = self->isDisabled[0];
    }
}

/* fn_1_185504 */
extern "C" void fn_1_185504(Player* self, bool isActive) {
    if (!isActive) return;
    if (hasStarted(self->isDisabled[2], self->was0x7TruePrev)) EffectPlayer_killEffects(self, 0);
}

/* EffectPlayer_killEffects, Effects::Player::KillEffects */
static inline Effect* getRaceEffect(Player* self, u32 index) { return self->rk_raceEffects[index]; }
static inline Effect* getCollisionEffect(Player* self, u32 index) { return self->rk_raceEffects[44 + index]; }
extern "C" void EffectPlayer_killEffects(Player* self, int killAll) {
    for (int i = 0; i < 44; i++) {
        if (getRaceEffect(self, i) && (killAll || !(i >= 5 && i <= 12 || i >= 14 && i <= 19 || i == 27 || i == 35))) getRaceEffect(self, i)->kill();
    }
    for (int i = 0; i < 14; i++) {
        if (getCollisionEffect(self, i) && !(i >= 3 && i <= 7)) getCollisionEffect(self, i)->kill();
    }
    for (int i = 0; i < 16; i++) {
        if (self->rk_raceEffects[58 + i]) self->rk_raceEffects[58 + i]->kill();
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 18; i++) {
            if (self->rk_raceEffects[74 + i]) self->rk_raceEffects[74 + i]->kill();
        }
    }
    else if (self->isBike == 1) {
        for (int i = 0; i < 9; i++) {
            if (self->rk_raceEffects[74 + i]) self->rk_raceEffects[74 + i]->kill();
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 8; i++) {
            if (self->kartEffects[i]) self->kartEffects[i]->kill();
        }
    }
    else if (self->isBike == 1) {
        for (int i = 0; i < 8; i++) {
            if (self->bikeEffects[i]) self->bikeEffects[i]->kill();
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 36; i++) {
            if (self->kartDriftEffects[i]) self->kartDriftEffects[i]->kill();
        }
    }
    else if (self->isBike == 1) {
        for (int i = 0; i < 28; i++) {
            if (self->bikeDriftEffects[i]) self->bikeDriftEffects[i]->kill();
        }
    }
}

/* EffectPlayer_updateNonItemEffects, Effects::Player::UpdateNonItemEffects */
static inline bool isRespawnStarting(const bool& isDriving, const u8& isOn) { bool result = false; if (isDriving && isOn) result = true; return result; }
static inline bool hasRespawnTimePassed(const bool& isDriving, const int& time, const int& limit) { bool result = false; if (isDriving && time >= limit) result = true; return result; }
static inline bool isTrickOrOther(u32 flags) { bool result = true; if ((flags & 0x40) == 0 && (flags & 0x8000) == 0) result = false; return result; }
static inline void killRange(Effect** effects, int first, int last) {
    for (int i = first; i < last; i++) {
        if (effects[i] && effects[i]->isActive()) effects[i]->kill();
    }
}
static inline void createGroundEffect(Player* self) {
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOffset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOffset);
    LocalMtx34f local;
    local.matrix = self->playerMat;
    local.matrix.setTranslation(Vec3_add(&self->playerPosition, &worldOffset));
    createAt(self->rk_raceEffects[38], &local.matrix, &self->playerScale, self->unknown_0xB0);
}
static inline void fadeGroundEffect(Player* self) {
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOffset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOffset);
    LocalMtx34f local;
    local.matrix = self->playerMat;
    local.matrix.setTranslation(Vec3_add(&self->playerPosition, &worldOffset));
    fadeAt(self->rk_raceEffects[38], &local.matrix, &self->playerScale, self->unknown_0xB0);
}
static inline void updateRespawnEffect(Player* self) {
    bool isShown = true;
    bool isDriving = !self->isInPreRespawn;
    if (!isRespawnStarting(isDriving, self->unknown_0x7A) && !hasRespawnTimePassed(isDriving, self->unknown_0x64, self->unknown_0x60)) isShown = false;
    if (self->isGalaxyColosseum) {
        isShown = false;
        if (isDriving && self->unknown_0x7A || isDriving && self->unknown_0x64 >= self->unknown_0x60 && self->unknown_0x10C) isShown = true;
    }
    if (KartObjectProxy_getCurDamageType(self->kartPlayer) == 9 || isShown) createAt(self->rk_raceEffects[13], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
    else fadeAt(self->rk_raceEffects[13], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
}
static inline void updateGroundEffect(Player* self) {
    if (isTrickOrOther(self->kartPlayer->flags()[2])) createGroundEffect(self);
    else fadeGroundEffect(self);
}
static inline float hitPower(float limit, float speed, float base, float span) {
    speed -= 30.0f;
    limit -= 30.0f;
    return base + speed * (span / limit);
}
static inline void updateHitbox(Player* self) {
    if (!self->isInPreRespawn && self->unknown_0x7B0 > 0 && self->speedNorm > 30.0f && self->framesSinceCollision[0] > 30) {
        if (self->isLocal) fn_1_196238(self, &Vec3_div(&self->hitboxPosition, self->unknown_0x7B0));
        if (!self->isOverZipper) fn_1_81498(self->kartPlayer);
        float speed = clamp(self->speedNorm, 30.0f, self->softSpeedLimitOr50);
        fn_1_80068(self->kartPlayer, 1, 1, hitPower(self->softSpeedLimitOr50, speed, 0.5f, ONE));
        KartObjectProxy_playCharacterSound(self->kartPlayer, 17);
        AudioKartActor_playWallCollisionSound(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer));
        self->framesSinceCollision[0] = 0;
    }
}
extern "C" void EffectPlayer_updateNonItemEffects(Player* self) {
    if (self->has3OrMoreScreens) fn_1_1A0524(self);
    if (!self->unknown_0x90) {
        if (self->isBike == 0) EffectPlayer_updateKartEffects(self);
        else if (self->isBike == 1) EffectPlayer_updateBikeEffects(self);
    }
    EffectPlayer_updateGasSmokeEffects(self);
    if (self->isGhost) return;
    EffectPlayer_updateCollisionEffects(self);
    EffectPlayer_updateStartUpEffects(self);
    EffectPlayer_updateJumpSmokeEffects(self);
    EffectPlayer_updateSlipStreamEffects(self);
    updateRespawnEffect(self);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[28]);
    else updateAt(self->rk_raceEffects[28], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[30]);
    else updateAt(self->rk_raceEffects[30], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[29]);
    else updateAt(self->rk_raceEffects[29], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[31]);
    else updateAt(self->rk_raceEffects[31], &self->playerMat);
    updateAt(self->rk_raceEffects[2], &self->playerMat);
    updateAt(self->rk_raceEffects[0], &self->playerMat);
    updateAt(self->rk_raceEffects[26], &self->playerMat);
    updateAt(self->rk_raceEffects[41], &self->playerPosition);
    updateAt(self->rk_raceEffects[42], &self->playerPosition);
    EffectPlayer_updateWaterEffects(self);
    if (self->isCPUOrRealOnline) return;
    if (self->isBike == 0) {
        if (self->unknown_0x90) killRange(self->kartEffects, 2, 8);
        else {
            if (self->unknown_0x43) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], true);
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], true);
            }
            else if (!self->isBrakingAndBackwards) {
                EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], true);
                EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], true);
            }
            if (self->isBrakingAndBackwards) EffectPlayer_createKartBrakeBackwardsEffects(self);
            else EffectPlayer_killKartBrakeBackwardsEffects(self);
        }
    }
    else if (self->isBike == 1) {
        if (self->unknown_0x90) killRange(self->bikeEffects, 4, 7);
        else {
            if (self->unknown_0x43) EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], true);
            else if (!self->isBrakingAndBackwards) EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], true);
            if (self->isBrakingAndBackwards) EffectPlayer_createBikeBrakeBackwardsEffects(self);
            else EffectPlayer_killBikeBrakeBackwardsEffects(self);
        }
    }
    updateAt(self->rk_raceEffects[37], &self->playerPosition);
    updateGroundEffect(self);
    updateHitbox(self);
    updateAt(self->rk_raceEffects[36], &self->playerMat);
    self->rk_raceEffects[40]->update();
    if (self->screenIdx != -1) {
        EffectPlayer_updateInkEffect(self);
        if (spInstance__Q26System10RaceConfig->screenCount == 1) {
            fn_1_18A384(self);
            if (!self->isLiveView) {
                if (self->isDKSC && spInstance__Q26System10RaceConfig->screenCount == 1 && self->screenIdx != -1) fn_1_19C768(self);
                fn_1_18F068(self);
                fn_1_18F2DC(self);
                fn_1_18F564(self);
            }
        }
    }
}

/* fn_1_18693C */
extern "C" void fn_1_18693C(Player* self) {
    self->prevSpeedNorm = self->speedNorm;
    self->driftState = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    for (int i = 0; i < 2; i++) self->prevBackWheelPos[i].set(self->backWheelPos[i]);
    for (int i = 0; i < 4; i++) self->unknown_0x164[4 + i] = self->unknown_0x164[i];
    for (int i = 0; i < 4; i++) {
        if (self->bool_0x848[i]) self->vector_0x84cPrev[i].set(self->vector_0x84C[i]);
    }
    self->isAccelerating = self->kartPlayer->state()->isAccelerating;
    self->hitboxPosition.clear();
    self->unknown_0x7B0 = 0;
    self->unknown_0x29 = 0;
    self->unknown_0x31 = 0;
    self->unknown_0x91 = self->unknown_0x90;
    self->unknown_0x90 = 0;
    self->unknown_0xAC = 0;
    self->unknown_0x6C = self->unknown_0x6B;
    self->unknown_0x6B = 0;
    self->unknown_0x92 = 0;
    self->unknown_0x93 = 0;
    self->unknown_0x94 = 0;
    self->lastWheelfloorNor.set(RKSystem_ey);
    for (int i = 0; i < getWheelCount__Q24Kart15KartObjectProxyFv(self->kartPlayer); i++) {
        if (wheelIdxHasFloorCollision__Q24Kart15KartObjectProxyFUl(self->kartPlayer, i)) self->lastWheelfloorNor.set(wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, i)->floorNormal);
    }
    makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(self->lastWheelfloorNor, lbl_802A4148, &self->unknown_0x74C);
    self->unknown_0x74C.setTranslation(self->playerPosition);
}

/* fn_1_186B68 */
extern "C" int fn_1_186B68(Player* self, Effect* effect, bool isScaled) {
    if (effect == 0) {
        return 0;
    }
    int result = effect->create();
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    return result;
}

/* fn_1_186C08 */
extern "C" void fn_1_186C08(Player*, Effect* effect) {
    if (effect && effect->isActive()) {
        effect->kill();
    }
}

/* fn_1_186C88 */
extern "C" int fn_1_186C88(Player* self, Effect* effect, const Mtx34f* matrix, bool isScaled) {
    if (effect == 0) {
        return 0;
    }
    if (!effect->isActive()) {
        return 0;
    }
    effect->setMatrix(matrix);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
    return 1;
}

/* fn_1_186D84 */
extern "C" int fn_1_186D84(Player* self, Effect* effect, const Vec3* position, bool isScaled) {
    if (effect == 0) {
        return 0;
    }
    if (!effect->isActive()) {
        return 0;
    }
    effect->setPosition(position);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
    return 1;
}

/* fn_1_186E80 */
extern "C" void fn_1_186E80(Player* self, Effect* effect, const Mtx34f* matrix, bool isScaled) {
    if (effect == 0) {
        return;
    }
    effect->create();
    effect->setMatrix(matrix);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
}

/* fn_1_186F40 */
extern "C" void fn_1_186F40(Player* self, Effect* effect, const Vec3* position, bool isScaled) {
    if (effect == 0) {
        return;
    }
    effect->create();
    effect->setPosition(position);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
}

/* fn_1_187000 */
extern "C" int fn_1_187000(Player* self, Effect* effect, const Mtx34f* matrix, bool isScaled) {
    if (effect == 0) {
        return 0;
    }
    if (!effect->isActive()) {
        return 0;
    }
    effect->followFade();
    effect->setMatrix(matrix);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
    return 1;
}

/* fn_1_187110 */
extern "C" int fn_1_187110(Player* self, Effect* effect, const Vec3* position, bool isScaled) {
    if (effect == 0) {
        return 0;
    }
    if (!effect->isActive()) {
        return 0;
    }
    effect->followFade();
    effect->setPosition(position);
    if (self->unknown_0xB0 && isScaled) {
        effect->setScale(&self->playerScale);
    }
    effect->update();
    return 1;
}

/* EffectPlayer_createAndUpdateEffectsByIdx */
// the effects of a list that scale by particle
static inline bool isKartSparkIndex(int index) {
    return (u32)(index - 2) <= 0x12 && ((1 << (index - 2)) & 0x49255) != 0;
}
static inline bool isBikeSparkIndex(int index) {
    return (u32)(index - 1) <= 0x0d && ((1 << (index - 1)) & 0x2495) != 0;
}
extern "C" void EffectPlayer_createAndUpdateEffectsByIdx(Player* self, Effect** effects, int start, int end, const Mtx34f* matrix, const Vec3* position, bool isScaled) {
    for (int i = start; i < end; i++) {
        if (effects[i] != 0) {
            effects[i]->create();
            effects[i]->setMatrix(matrix);
            effects[i]->setPosition(position);
            bool isParticleScaledKart = isKartSparkIndex(i);
            bool isParticleScaledBike = isBikeSparkIndex(i);
            int mode = self->isBike;
            bool isParticleScaled = false;
            bool isUnscaled = false;
            if (mode == 0) {
                isParticleScaled = isParticleScaledKart;
            } else if (mode == 1) {
                isParticleScaled = isParticleScaledBike;
            }
            if (mode == 0) {
                isUnscaled = false;
            } else if (mode == 1) {
                isUnscaled = false;
            }
            if (isParticleScaled) {
                if (self->unknown_0xB0 && isScaled) {
                    effects[i]->setParticleScale(&self->unknown_0x738);
                }
            } else if (!isUnscaled) {
                if (self->unknown_0xB0 && isScaled) {
                    effects[i]->setScale(&self->playerScale);
                }
            }
            effects[i]->update();
        }
    }
}

/* EffectPlayer_followFadeEffectsByIdx */
extern "C" void EffectPlayer_followFadeEffectsByIdx(Player* self, Effect** effects, int start, int end, const Mtx34f* matrix, const Vec3* position, bool isScaled) {
    for (int i = start; i < end; i++) {
        if (effects[i] != 0 && effects[i]->isActive()) {
            effects[i]->followFade();
            effects[i]->setMatrix(matrix);
            effects[i]->setPosition(position);
            bool isParticleScaledKart = isKartSparkIndex(i);
            bool isParticleScaledBike = isBikeSparkIndex(i);
            int mode = self->isBike;
            bool isParticleScaled = false;
            bool isUnscaled = false;
            if (mode == 0) {
                isParticleScaled = isParticleScaledKart;
            } else if (mode == 1) {
                isParticleScaled = isParticleScaledBike;
            }
            if (mode == 0) {
                isUnscaled = false;
            } else if (mode == 1) {
                isUnscaled = false;
            }
            if (isParticleScaled) {
                if (self->unknown_0xB0 && isScaled) {
                    effects[i]->setParticleScale(&self->unknown_0x738);
                }
            } else if (!isUnscaled) {
                if (self->unknown_0xB0 && isScaled) {
                    effects[i]->setScale(&self->playerScale);
                }
            }
            effects[i]->update();
        }
    }
}

/* EffectPlayer_createEffectsByIdx */
extern "C" void EffectPlayer_createEffectsByIdx(Player*, Effect** effects, int start, int end) {
    for (int i = start; i < end; i++) {
        if (effects[i] != 0) {
            effects[i]->create();
        }
    }
}

/* EffectPlayer_updateEffectsByIdx */
extern "C" void EffectPlayer_updateEffectsByIdx(Player* self, Effect** effects, int start, int end, const Mtx34f* matrix, const Vec3* position, bool isScaled) {
    for (int i = start; i < end; i++) {
        if (effects[i] != 0 && effects[i]->isActive()) {
            effects[i]->setMatrix(matrix);
            effects[i]->setPosition(position);
            int mode = self->isBike;
            bool isUnscaled = false;
            if (mode == 0) {
                isUnscaled = false;
            } else if (mode == 1) {
                isUnscaled = false;
            }
            if (!isUnscaled && self->unknown_0xB0 && isScaled) {
                effects[i]->setScale(&self->playerScale);
            }
            effects[i]->update();
        }
    }
}

/* EffectPlayer_killEffectsByIdx */
extern "C" void EffectPlayer_killEffectsByIdx(Player*, Effect** effects, int start, int end) {
    for (int i = start; i < end; i++) {
        if (effects[i] != 0 && effects[i]->isActive()) {
            effects[i]->kill();
        }
    }
}

/* EffectPlayer_updateCollisionEffects */
extern "C" void EffectPlayer_updateCollisionEffects(Player* self) {
    if (self->isBike == 0) {
        int start = 2;
        if (self->isBlueFalcon != 0) {
            start = 1;
        }
        for (int i = 0; i < 2; i++) {
            int cur = self->unknown_0x164[start + i];
            if (cur == 0 || self->unknown_0xADA != 0) {
                EffectPlayer_createSandEffect(self, i);
            } else if (cur == 1 || self->unknown_0xADC != 0) {
                EffectPlayer_createGrassEffect(self, i);
            } else if (cur == 2) {
                EffectPlayer_createSnowDirtEffect(self, i);
            } else if (cur == 3) {
                EffectPlayer_createWaterEffect(self, i);
            } else if (cur == 4) {
                EffectPlayer_createSnowRoadEffect(self, i);
            } else if (cur == 5 || self->unknown_0xADE != 0) {
                EffectPlayer_createMudEffect(self, i);
            } else if (cur == 6) {
                EffectPlayer_createFlowerEffect(self, i);
            } else if (cur == 7) {
                EffectPlayer_createStoneEffect(self, i);
            }
            int prev = self->unknown_0x164[4 + start + i];
            int cur2 = self->unknown_0x164[start + i];
            if (cur2 != prev) {
                switch (prev) {
                case 0: fn_1_19DFF0(self, i); break;
                case 1: fn_1_19E538(self, i); break;
                case 2: fn_1_19EA08(self, i); break;
                case 3: fn_1_19F638(self, i); break;
                case 4: fn_1_19F11C(self, i); break;
                case 5: fn_1_19FB5C(self, i); break;
                case 6: fn_1_19FF80(self, i); break;
                case 7: fn_1_1A03A0(self, i); break;
                }
            }
        }
    } else if (self->isBike == 1) {
        int cur = self->unknown_0x164[1];
        if (cur == 0 || self->unknown_0xADA != 0) {
            EffectPlayer_createSandEffect(self, 1);
        } else if (cur == 1 || self->unknown_0xADC != 0) {
            EffectPlayer_createGrassEffect(self, 1);
        } else if (cur == 2) {
            EffectPlayer_createSnowDirtEffect(self, 1);
        } else if (cur == 3) {
            EffectPlayer_createWaterEffect(self, 1);
        } else if (cur == 4) {
            EffectPlayer_createSnowRoadEffect(self, 1);
        } else if (cur == 5 || self->unknown_0xADE != 0) {
            EffectPlayer_createMudEffect(self, 1);
        } else if (cur == 6) {
            EffectPlayer_createFlowerEffect(self, 1);
        } else if (cur == 7) {
            EffectPlayer_createStoneEffect(self, 1);
        }
        int prev = self->unknown_0x164[4 + 1];
        if (self->unknown_0x164[1] != prev) {
            switch (prev) {
            case 0: fn_1_19DFF0(self, 1); break;
            case 1: fn_1_19E538(self, 1); break;
            case 2: fn_1_19EA08(self, 1); break;
            case 3: fn_1_19F638(self, 1); break;
            case 4: fn_1_19F11C(self, 1); break;
            case 5: fn_1_19FB5C(self, 1); break;
            case 6: fn_1_19FF80(self, 1); break;
            case 7: fn_1_1A03A0(self, 1); break;
            }
        }
    }
    bool fast = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 0.5f;
    if (self->unknown_0x6B != 0 && self->unknown_0x6C == 0 && fast && self->isLocal != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG9Matrix34fRCQ23EGG8Vector3f("rk_deepSnow", &self->playerMat, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f("rk_deepSnow", &self->playerMat);
        }
    }
}

/* fn_1_187C48 */
extern "C" void fn_1_187C48(Player* self) {
    if (self->unknown_0x90 != 0) {
        return;
    }
    if (self->isBike == 0) {
        EffectPlayer_updateKartEffects(self);
    } else if (self->isBike == 1) {
        EffectPlayer_updateBikeEffects(self);
    }
}

/* EffectPlayer_updateKartEffects */
// a back wheel counts as grounded for a few frames after it leaves the floor
static inline void updateWheelEffects(Player* self, Effect** effects, int start, int end, int wheel) {
    if (self->isBackWheelOnFloor[wheel] || self->framesInAir[wheel] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, effects, start, end, &self->playerMat, &self->backWheelPos[wheel], true);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, effects, start, end, &self->playerMat, &self->backWheelPos[wheel], true);
    }
}
static inline void createWheelEffects(Player* self, Effect** effects, int start, int end, int wheel) {
    if (self->isBackWheelOnFloor[wheel] || self->framesInAir[wheel] < self->unknown_0xAE0) EffectPlayer_createEffectsByIdx(self, effects, start, end);
}

extern "C" void EffectPlayer_updateKartEffects(Player* self) {
    bool isMiniTurboCharging = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 1;
    bool isMiniTurboCharged = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 2;
    bool isSuperMiniTurboCharged = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 3;
    const KartState* state = self->kartPlayer->state();
    bool isAutoDrift = state->isAutoDrift;
    bool isOnlyBraking = (self->kartPlayer->flags()[1] & 2) && !state->isAccelerating;
    if (isMiniTurboCharging || isAutoDrift || self->unknown_0xAD0[1]) {
        EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
        EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
        if (self->isAutomaticDrift) {
            updateWheelEffects(self, self->kartDriftEffects, 0x20, 0x21, 0);
            updateWheelEffects(self, self->kartDriftEffects, 0x21, 0x22, 1);
        }
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 2, 4, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 4, 6, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 6, 8, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 8, 10, &self->playerMat, &self->backWheelPos[1], true);
        if (getMtCharge__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= self->unknown_0x988[0] || self->unknown_0xAD0[4]) {
            updateWheelEffects(self, self->kartDriftEffects, 0x16, 0x17, 0);
            updateWheelEffects(self, self->kartDriftEffects, 0x17, 0x18, 1);
        }
    } else if (isMiniTurboCharged || self->unknown_0xAD0[2]) {
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
        if (self->isAutomaticDrift) {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x20, 0x21, &self->playerMat, &self->backWheelPos[0], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x21, 0x22, &self->playerMat, &self->backWheelPos[1], true);
        }
        if (self->driftState == 1 || self->unknown_0xAD0[3]) {
            createWheelEffects(self, self->kartDriftEffects, 10, 13, 0);
            createWheelEffects(self, self->kartDriftEffects, 13, 16, 1);
            self->smtCharge = 0;
        }
        if (self->smtCharge > self->unknown_0x988[2]) {
            EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 11, 13);
            EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 14, 16);
            updateWheelEffects(self, self->kartDriftEffects, 2, 4, 0);
            updateWheelEffects(self, self->kartDriftEffects, 4, 6, 1);
        }
        self->smtCharge++;
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 6, 8, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 8, 10, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 0x16, 0x17);
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 0x17, 0x18);
        if (getSmtCharge__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= self->unknown_0x988[1]) {
            updateWheelEffects(self, self->kartDriftEffects, 0x18, 0x19, 0);
            updateWheelEffects(self, self->kartDriftEffects, 0x19, 0x1a, 1);
        }
    } else if (isSuperMiniTurboCharged) {
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
        if (self->isAutomaticDrift) {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x20, 0x21, &self->playerMat, &self->backWheelPos[0], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x21, 0x22, &self->playerMat, &self->backWheelPos[1], true);
        }
        if (self->driftState == 2) {
            createWheelEffects(self, self->kartDriftEffects, 16, 19, 0);
            createWheelEffects(self, self->kartDriftEffects, 19, 22, 1);
            self->smtCharge = 0;
        }
        if (self->smtCharge > self->unknown_0x988[2]) {
            EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 17, 19);
            EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 20, 22);
            updateWheelEffects(self, self->kartDriftEffects, 6, 8, 0);
            updateWheelEffects(self, self->kartDriftEffects, 8, 10, 1);
        }
        self->smtCharge++;
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 2, 4);
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 4, 6);
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 0x18, 0x19);
        EffectPlayer_killEffectsByIdx(self, self->kartDriftEffects, 0x19, 0x1a);
    } else {
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
        EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
        if (self->isAutomaticDrift) {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x20, 0x21, &self->playerMat, &self->backWheelPos[0], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x21, 0x22, &self->playerMat, &self->backWheelPos[1], true);
        }
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 2, 4, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 4, 6, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 6, 8, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 8, 10, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x16, 0x17, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x17, 0x18, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x18, 0x19, &self->playerMat, &self->backWheelPos[0], true);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x19, 0x1a, &self->playerMat, &self->backWheelPos[1], true);
        if (isOnlyBraking && self->engineSpeed > 20.0f) {
            EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0x22, 0x23, 0);
            EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0x23, 0x24, 1);
        } else {
            EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0x22, 0x23, 0);
            EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0x23, 0x24, 1);
        }
    }
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 10, 13, &self->playerMat, &self->backWheelPos[0], true);
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 13, 16, &self->playerMat, &self->backWheelPos[1], true);
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 16, 19, &self->playerMat, &self->backWheelPos[0], true);
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 19, 22, &self->playerMat, &self->backWheelPos[1], true);
}

/* EffectPlayer_updateBikeEffects */
static inline void createDriftStartEffects(Player* self, int direction) {
    if (direction == -1) {
        if (self->isBackWheelOnFloor[1] || self->framesInAir[1] < self->unknown_0xAE0) EffectPlayer_createEffectsByIdx(self, self->bikeDriftEffects, 7, 10);
    } else if (direction == 1) {
        if (self->isBackWheelOnFloor[1] || self->framesInAir[1] < self->unknown_0xAE0) EffectPlayer_createEffectsByIdx(self, self->bikeDriftEffects, 10, 13);
    } else if (direction == 0) {
        if (self->isBackWheelOnFloor[1] || self->framesInAir[1] < self->unknown_0xAE0) EffectPlayer_createEffectsByIdx(self, self->bikeDriftEffects, 13, 16);
    }
}

static inline void updateChargedSparks(Player* self, int direction) { fn_1_192B6C(self, direction, 1, 3, 3, 5, self->backWheelPos[1]); }
static inline void updateChargeSparks(Player* self, int direction) { fn_1_192B6C(self, direction, 0x10, 0x11, 0x11, 0x12, self->backWheelPos[1]); }
static inline void updateInsideSparks(Player* self, int direction) {
    Vec3 position(self->playerPosition.x, self->backWheelPos[1].y, self->playerPosition.z);
    fn_1_192B6C(self, direction, 0x13, 0x14, 0x12, 0x13, position);
}
static inline void fadeInsideSparks(Player* self) {
    Vec3 position(self->playerPosition.x, self->backWheelPos[1].y, self->playerPosition.z);
    position.isZero();
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x12, 0x13, &self->mat_0x818, &self->backWheelPos[1], true);
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x13, 0x14, &self->mat_0x818, &self->backWheelPos[1], true);
}
static inline void updateRearSparks(Player* self, int direction) { fn_1_192B6C(self, direction, 0x15, 0x16, 0x14, 0x15, self->backWheelPos[1]); }

extern "C" void EffectPlayer_updateBikeEffects(Player* self) {
    bool isMiniTurboCharging = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 1;
    bool isMiniTurboCharged = getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 2 || getDriftState__Q24Kart15KartObjectProxyFv(self->kartPlayer) == 3;
    int direction = kartMove__Q24Kart15KartObjectProxyFv(self->kartPlayer)->hopStickX;
    const KartState* state = self->kartPlayer->state();
    bool isAutoDrift = state->isAutoDrift;
    bool isOnlyBraking = (self->kartPlayer->flags()[1] & 2) && !state->isAccelerating;
    if (isMiniTurboCharging || isAutoDrift) {
        if (self->isInsideDrift) {
            updateInsideSparks(self, direction);
            updateRearSparks(self, direction);
            if (getMtCharge__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= self->unknown_0x988[0]) updateChargeSparks(self, -direction);
        } else {
            EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->bikeDriftEffects, 0, 1, 1);
            if (self->isAutomaticDrift) {
                if (direction == -1) {
                    updateWheelEffects(self, self->bikeDriftEffects, 0x1a, 0x1b, 1);
                } else if (direction == 1) {
                    updateWheelEffects(self, self->bikeDriftEffects, 0x1b, 0x1c, 1);
                }
            }
            if (getMtCharge__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= self->unknown_0x988[0]) updateChargeSparks(self, direction);
        }
        fn_1_192DD0(self, 1);
        fn_1_192DD0(self, -1);
        fn_1_192DD0(self, 0);
    } else if (isMiniTurboCharged) {
        EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 0x10, 0x11);
        EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 0x11, 0x12);
        if (self->isInsideDrift) {
            updateInsideSparks(self, direction);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x14, 0x15, &self->mat_0x818, &self->backWheelPos[1], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x15, 0x16, &self->mat_0x818, &self->backWheelPos[1], true);
            if (self->driftState == 1) {
                createDriftStartEffects(self, -direction);
                self->smtCharge = 0;
            }
            self->smtCharge++;
            if (self->smtCharge > self->unknown_0x988[2]) {
                EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 8, 10);
                EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 11, 13);
                updateChargedSparks(self, -direction);
            }
        } else {
            EffectPlayer_followFadeEffectsByIdxVelocity(self, self->bikeDriftEffects, 0, 1, 1);
            if (self->isAutomaticDrift) {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1a, 0x1b, &self->playerMat, &self->backWheelPos[1], true);
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1b, 0x1c, &self->playerMat, &self->backWheelPos[1], true);
            }
            if (self->driftState == 1) {
                createDriftStartEffects(self, direction);
                self->smtCharge = 0;
            }
            self->smtCharge++;
            if (self->smtCharge > self->unknown_0x988[2]) {
                EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 8, 10);
                EffectPlayer_killEffectsByIdx(self, self->bikeDriftEffects, 11, 13);
                updateChargedSparks(self, direction);
            }
        }
    } else {
        if (self->isInsideDrift) {
                        fadeInsideSparks(self);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x14, 0x15, &self->mat_0x818, &self->backWheelPos[1], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x15, 0x16, &self->mat_0x818, &self->backWheelPos[1], true);
        } else {
            EffectPlayer_followFadeEffectsByIdxVelocity(self, self->bikeDriftEffects, 0, 1, 1);
            if (self->isAutomaticDrift) {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1a, 0x1b, &self->playerMat, &self->backWheelPos[1], true);
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1b, 0x1c, &self->playerMat, &self->backWheelPos[1], true);
            }
        }
        fn_1_192DD0(self, 1);
        fn_1_192DD0(self, -1);
        fn_1_192DD0(self, 0);
        if (!self->isInsideDrift) {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x10, 0x11, &self->playerMat, &self->backWheelPos[1], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x11, 0x12, &self->playerMat, &self->backWheelPos[1], true);
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x10, 0x11, &self->mat_0x818, &self->backWheelPos[1], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x11, 0x12, &self->mat_0x818, &self->backWheelPos[1], true);
        }
        if (isOnlyBraking && self->engineSpeed > 20.0f) {
            EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->bikeDriftEffects, 0x19, 0x1a, 1);
        } else {
            EffectPlayer_followFadeEffectsByIdxVelocity(self, self->bikeDriftEffects, 0x19, 0x1a, 1);
        }
    }
    if (!self->isInsideDrift) {
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 7, 10, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 10, 13, &self->playerMat, &self->backWheelPos[1], true);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 13, 16, &self->playerMat, &self->backWheelPos[1], true);
    } else {
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 7, 10, &self->mat_0x818, &self->backWheelPos[1], true);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 10, 13, &self->mat_0x818, &self->backWheelPos[1], true);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 13, 16, &self->mat_0x818, &self->backWheelPos[1], true);
    }
    if (self->unknown_0x88 && KartObjectProxy_isWheelieing(self->kartPlayer)) {
        updateWheelEffects(self, self->bikeEffects, 7, 8, 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 7, 8, &self->playerMat, &self->backWheelPos[1], true);
    }
}

/* EffectPlayer_updateJumpSmokeEffects */
static inline bool isAnyOf(bool a, const bool& b) {
    bool result = false;
    if (a || b) result = true;
    return result;
}
static inline bool updateAtPosition(Effect* effect, const Vec3& position) {
    if (!effect) return false;
    if (!effect->isActive()) return false;
    effect->setPosition(&position);
    effect->update();
    return true;
}
extern "C" void EffectPlayer_updateJumpSmokeEffects(Player* self) {
    if (spInstance__Q26System11RaceManager->timer == 0) return;
    if (self->isInPreRespawn) return;
    if (self->isDKM) {
        for (u8 i = 0; i < self->wheelCount; i++) {
            bool isOnFloor = KartObjectProxy_getClosestFloorKCLFlags(self->kartPlayer, i) & 1;
            bool isSand = KartObjectProxy_getClosestFloorKCLSettingss(self->kartPlayer, i) == 4;
            bool isOnSand = isOnFloor && isSand;
            if (isOnSand) return;
        }
    }
    bool isLanding = (self->kartPlayer->flags()[1] & 0x200) != 0;
    bool isExploding = false;
    if (self->isInExplosion && !self->unknown_0x2F) isExploding = true;
    if (self->isBike == 0) {
        if ((self->kartPlayer->flags()[3] & 0x40000000) && !self->isOnJumpPad) {
            if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->kartEffects[0], true)) self->kartEffects[0]->setMatrix(&self->unknown_0x74C);
        } else if (isLanding && self->isManualDrifting && !self->isOnJumpPad) {
            if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->kartEffects[1], true)) self->kartEffects[1]->setMatrix(&self->unknown_0x74C);
        }
        updateAt(self->kartEffects[0], &self->playerPosition);
        updateAt(self->kartEffects[1], &self->playerPosition);
    } else if (self->isBike == 1) {
        if ((self->kartPlayer->flags()[3] & 0x40000000) && !self->isOnJumpPad) {
            if (self->unknown_0x88) {
                if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->bikeEffects[2], true)) self->bikeEffects[2]->setMatrix(&self->unknown_0x74C);
            } else {
                if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->bikeEffects[0], true)) self->bikeEffects[0]->setMatrix(&self->unknown_0x74C);
            }
        } else if (isLanding && self->isManualDrifting && !self->isOnJumpPad) {
            if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->bikeEffects[3], true)) self->bikeEffects[3]->setMatrix(&self->unknown_0x74C);
        } else if (self->unknown_0x79C > 5 && (self->kartPlayer->flags()[1] & 0x1000) && !self->isOnJumpPad) {
            self->unknown_0x79C = 0;
            if (!self->unknown_0x2C[1] && !self->isInExplosion && fn_1_186B68(self, self->bikeEffects[1], true)) self->bikeEffects[1]->setMatrix(&self->unknown_0x74C);
        }
        updateAtPosition(self->bikeEffects[0], Vec3_scale(&Vec3_add(&self->backWheelPos[0], &self->backWheelPos[1]), 0.5f));
        updateAtPosition(self->bikeEffects[3], Vec3_scale(&Vec3_add(&self->backWheelPos[0], &self->backWheelPos[1]), 0.5f));
        updateAtPosition(self->bikeEffects[1], Vec3_scale(&Vec3_add(&self->backWheelPos[0], &self->backWheelPos[1]), 0.5f));
        updateAtPosition(self->bikeEffects[2], Vec3_scale(&Vec3_add(&self->backWheelPos[0], &self->backWheelPos[1]), 0.5f));
        if (self->unknown_0x88) self->unknown_0x79C++;
        if (self->unknown_0x79C > 10000) self->unknown_0x79C = 200;
    }
    bool isJumpEffect = false;
    if ((self->kartPlayer->flags()[3] & 0x40000000) && isAnyOf(self->unknown_0x2C[1], self->isInExplosion)) isJumpEffect = true;
    bool isLandingEffect = false;
    if (isLanding && isAnyOf(self->unknown_0x2C[1], isExploding)) isLandingEffect = true;
    if (isJumpEffect || isLandingEffect) fn_1_186B68(self, self->rk_raceEffects[23], true);
    updateAt(self->rk_raceEffects[23], &self->playerPosition);
    if (isLanding && self->isOnJumpPad) {
        bool isOnWater = false;
        for (u8 i = 0; i < self->wheelCount; i++) isOnWater |= KartObjectProxy_getClosestFloorKCLSettingss(self->kartPlayer, i) == 5;
        if (isOnWater) {
            Vec3 offset;
            offset.set(ZERO, -self->initialYPos, ZERO);
            Vec3 rotated;
            rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &rotated);
            const Vec3& position = Vec3_add(&self->playerPosition, &rotated);
            fn_1_196238(self, &position);
        }
    }
}

/* fn_1_18A384 */
extern "C" void fn_1_18A384(Player* self) {
    if (self->isGameType2or3or4) return;
    if (self->isInPreRespawn || self->unknown_0x3A) {
        if (self->rk_raceEffects[44]->isActive()) {
            self->rk_raceEffects[44]->kill();
            self->unknown_0xC1 = 0;
        }
        if (self->rk_raceEffects[45]->isActive()) {
            self->rk_raceEffects[45]->kill();
            self->unknown_0xC2 = 0;
        }
        if (self->rk_raceEffects[46]->isActive()) {
            self->rk_raceEffects[46]->kill();
            self->unknown_0xC3 = 0;
        }
    } else {
        fn_1_18A560(self);
        fn_1_18A840(self);
        fn_1_18A98C(self);
        if (self->unknown_0xBF) {
            self->rk_raceEffects[44]->setDisableDraw(false);
            self->rk_raceEffects[45]->setDisableDraw(false);
            self->rk_raceEffects[46]->setDisableDraw(false);
            self->unknown_0xC1 = 0;
            self->unknown_0xC2 = 0;
            self->unknown_0xC3 = 0;
        }
    }
}

/* fn_1_18A560 */
extern "C" void fn_1_18A560(Player* self) {
    if (self->unknown_0x994[0] > 0 && self->unknown_0x994[0] < self->unknown_0x994[3]) {
        fn_1_1952AC(self, 255 - self->unknown_0x994[0] * 250 / self->unknown_0x994[3]);
    } else if (self->unknown_0x994[0] >= self->unknown_0x994[3] || self->isOverZipper) {
        if (self->rk_raceEffects[44]->isActive()) {
            self->rk_raceEffects[44]->kill();
            self->unknown_0xC1 = 0;
        }
    }
    self->unknown_0x994[0]++;
    if (self->unknown_0x994[0] > 200) self->unknown_0x994[0] = 100;
    bool isBoosting = (self->isBoosting || self->isOnBoostRamp || self->isInCannon) && !self->isOverZipper;
    bool isStarting = hasStarted(isBoosting, self->unknown_0xAF);
    if (isBoosting) {
        if (isStarting) {
            if (self->rk_raceEffects[44]->isActive()) {
                self->rk_raceEffects[44]->kill();
                self->unknown_0xC1 = 0;
            }
        }
        fn_1_1952AC(self, 0);
        self->unknown_0x994[0] = 0;
    } else if (self->unknown_0x31 && self->isCM) {
        bool isDriving = !self->unknown_0x88 && !isBoosting;
        Vec3 roadVelocity = wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 0)->roadVelocity;
        Vec2 roadDirection;
        roadDirection.set(roadVelocity.x, roadVelocity.z);
        Vec2 direction;
        direction.set(self->speed.x, self->speed.z);
        normalise2__Q23EGG8Vector2fFv(&roadDirection);
        normalise2__Q23EGG8Vector2fFv(&direction);
        float alignment = roadDirection.x * direction.x + roadDirection.y * direction.y;
        bool isAlongRoad = alignment > CosFIdx__Q24nw4r4mathFf(7.111111f);
        if (self->speedNorm > 0.5f * self->softSpeedLimitOr50 && isDriving && isAlongRoad) {
            fn_1_1952AC(self, 0);
            self->unknown_0x994[0] = 0;
        }
    }
    self->unknown_0xAF = isBoosting;
}

/* fn_1_18A840 */
extern "C" void fn_1_18A840(Player* self) {
    if (self->unknown_0x994[1] > 0 && self->unknown_0x994[1] < self->unknown_0x994[3]) {
        fn_1_19564C(self, 0);
    } else if (self->unknown_0x994[1] >= self->unknown_0x994[3] || self->unknown_0x994[0] == 0) {
        if (self->rk_raceEffects[45]->isActive()) {
            self->rk_raceEffects[45]->kill();
            self->unknown_0xC2 = 0;
        }
    }
    self->unknown_0x994[1]++;
    if (self->unknown_0x994[1] > 200) self->unknown_0x994[1] = 100;
    bool isFast = (self->isInStar || self->isInMega || self->hasTC) && getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 0.8f;
    if (isFast) {
        fn_1_19564C(self, 0);
        self->unknown_0x994[1] = 0;
    }
}

/* fn_1_18A98C */
static inline bool isEither(bool a, const bool& b) {
    bool result = false;
    if (a || b) result = true;
    return result;
}
static inline bool isDrivingNormally(const Player* self) {
    bool result = false;
    if (!isEither(self->unknown_0x88, self->isBoosting) && !self->isOnBoostRamp) result = true;
    return result;
}
extern "C" void fn_1_18A98C(Player* self) {
    if (self->unknown_0x994[2] > 0 && self->unknown_0x994[2] < self->unknown_0x994[3]) {
        fn_1_195A80(self, (bool)(u8)(255 - self->unknown_0x994[2] * 250 / self->unknown_0x994[3]), 0);
    } else if (self->unknown_0x994[2] >= self->unknown_0x994[3] || self->unknown_0x994[0] == 0 || self->unknown_0x994[1] == 0) {
        if (self->rk_raceEffects[46]->isActive()) {
            self->rk_raceEffects[46]->kill();
            self->unknown_0xC3 = 0;
        }
    }
    self->unknown_0x994[2]++;
    if (self->unknown_0x994[2] > 200) self->unknown_0x994[2] = 100;
    bool isWheelie = self->unknown_0x88 && KartObjectProxy_isWheelieing(self->kartPlayer) && !self->isBoosting && !self->isOnBoostRamp && !(self->kartPlayer->flags()[3] & 4) && !self->isInCannon;
    if (isWheelie) {
        fn_1_195A80(self, 0, 0);
        self->unknown_0x994[2] = 0;
    } else if (self->unknown_0x31 && self->isTF) {
        bool isDriving = isDrivingNormally(self);
        Vec3 roadVelocity = wheelColInfo__Q24Kart15KartObjectProxyCFl(self->kartPlayer, 0)->roadVelocity;
        Vec2 roadDirection;
        roadDirection.set(roadVelocity.x, roadVelocity.z);
        Vec2 direction;
        direction.set(self->speed.x, self->speed.z);
        normalise2__Q23EGG8Vector2fFv(&roadDirection);
        normalise2__Q23EGG8Vector2fFv(&direction);
        float alignment = roadDirection.x * direction.x + roadDirection.y * direction.y;
        bool isAlongRoad = alignment > CosFIdx__Q24nw4r4mathFf(7.111111f);
        if (self->speedNorm > self->softSpeedLimitOr50 && isDriving && isAlongRoad) {
            fn_1_195A80(self, 0, 0);
            self->unknown_0x994[2] = 0;
        }
    } else if (self->kartPlayer->flags()[3] & 0x400) {
        const Vec3* floorDirection = &kartCollide__Q24Kart15KartObjectProxyFv(self->kartPlayer)->movement->direction;
        const Vec3& roadVelocity = Vec3_fromScale(floorDirection, kartCollide__Q24Kart15KartObjectProxyFv(self->kartPlayer)->movement->speed);
        bool isDriving = isDrivingNormally(self);
        Vec2 roadDirection;
        roadDirection.set(roadVelocity.x, roadVelocity.z);
        Vec2 direction;
        direction.set(self->speed.x, self->speed.z);
        normalise2__Q23EGG8Vector2fFv(&roadDirection);
        normalise2__Q23EGG8Vector2fFv(&direction);
        float alignment = roadDirection.x * direction.x + roadDirection.y * direction.y;
        bool isAlongRoad = alignment > CosFIdx__Q24nw4r4mathFf(7.111111f);
        if (self->speedNorm > self->softSpeedLimitOr50 && isDriving && isAlongRoad) {
            fn_1_195A80(self, 1, 0);
            self->unknown_0x994[2] = 0;
        }
    }
}

/* fn_1_18AD60 */
extern "C" void fn_1_18AD60(Player* self) {
    if (self->isBike == 0) {
        if (self->unknown_0x90) {
            EffectPlayer_killEffectsByIdx(self, self->kartEffects, 2, 8);
        } else {
            if (self->unknown_0x43) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], true);
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], true);
            } else if (!self->isBrakingAndBackwards) {
                EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], true);
                EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], true);
            }
            if (self->isBrakingAndBackwards) EffectPlayer_createKartBrakeBackwardsEffects(self);
            else EffectPlayer_killKartBrakeBackwardsEffects(self);
        }
    } else if (self->isBike == 1) {
        if (self->unknown_0x90) {
            EffectPlayer_killEffectsByIdx(self, self->bikeEffects, 4, 7);
        } else {
            if (self->unknown_0x43) EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], true);
            else if (!self->isBrakingAndBackwards) EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], true);
            if (self->isBrakingAndBackwards) EffectPlayer_createBikeBrakeBackwardsEffects(self);
            else EffectPlayer_killBikeBrakeBackwardsEffects(self);
        }
    }
}

/* EffectPlayer_updateStartUpEffects */
static inline void createStartEffects(Player* self) {
    if (self->isBike == 0) {
        if (self->isBackWheelOnFloor[0]) {
            EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], true);
            self->unknown_0xBA = 1;
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], true);
        }
        if (self->isBackWheelOnFloor[1]) {
            EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], true);
            self->unknown_0xBA = 1;
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], true);
        }
    } else if (self->isBike == 1) {
        if (self->isBackWheelOnFloor[1]) {
            EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], true);
            self->unknown_0xBA = 1;
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], true);
        }
    }
}
extern "C" void EffectPlayer_updateStartUpEffects(Player* self) {
    self->unknown_0xBA = 0;
    bool isStarting = self->hasGottenStartBoost && self->frameTimer == 0;
    if (!self->isLocal && !(self->isCPUOrRealOnline && isStarting)) return;
    if (spInstance__Q26System11RaceManager->timer > 2000) return;
    if (RaceInfo_getCountdown(spInstance__Q26System11RaceManager) > 0 && (getInput__Q24Kart15KartObjectProxyCFv(self->kartPlayer)->buttons & 1)) {
        createStartEffects(self);
    } else if (!isStarting) {
        if (self->hasGottenStartBoost && self->frameTimer < self->startBoostDuration) {
            createStartEffects(self);
        } else if (self->isBike == 0) {
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], true);
            EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], true);
        } else if (self->isBike == 1) {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], true);
        }
    }
    self->frameTimer++;
    if (self->frameTimer > 1000) self->frameTimer = 1000;
}

/* EffectPlayer_updateSlipStreamEffects */
static inline bool isOnWithout(bool isOn, const bool& isBlocked) {
    if (isOn) isOn = !isBlocked;
    return isOn;
}
extern "C" void EffectPlayer_updateSlipStreamEffects(Player* self) {
    const u32* flags = self->kartPlayer->flags();
    bool isSlipstreaming = (flags[3] & 2) != 0;
    if (isOnWithout(isOnWithout(flags[3] & 1, self->hasHitItem), self->isInPreRespawn)) createAt(self->rk_raceEffects[3], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
    else fadeAt(self->rk_raceEffects[3], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
    bool isActive = isSlipstreaming && !self->hasHitItem && !self->isInPreRespawn;
    if (isActive) createAt(self->rk_raceEffects[4], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
    bool isEnding = hasEnded(isActive, self->unknown_0x89);
    bool isRestarting = self->unknown_0x98 && isSlipstreaming;
    if (isEnding || isRestarting) self->unknown_0x8C = 0;
    int frame = self->unknown_0x8C;
    if (frame != -1) {
        self->rk_raceEffects[4]->create();
        self->rk_raceEffects[4]->setMatrix(&self->playerMat2);
        self->rk_raceEffects[4]->setColor(255, 255, 255, 255 - frame * 25);
        if (self->unknown_0xB0) self->rk_raceEffects[4]->setScale(&self->playerScale);
        self->rk_raceEffects[4]->update();
        self->unknown_0x8C++;
    }
    if (self->unknown_0x8C >= 10) {
        killIfActive(self->rk_raceEffects[4]);
        self->unknown_0x8C = -1;
    }
    self->unknown_0x89 = isActive;
}

/* EffectPlayer_updateGasSmokeEffects */
static inline void createMovingWheelEffects(Player* self, int start, int end) {
    for (int i = start; i < end; i++) {
        if (self->rk_raceEffects[58 + i] && self->bool_0x848[i % 4] && !self->unknown_0x96D[i % 4]) self->rk_raceEffects[58 + i]->create();
    }
}
static inline void updateMovingWheelEffects(Player* self, int start, int end) {
    for (int i = start; i < end; i++) {
        if (self->rk_raceEffects[58 + i] && self->rk_raceEffects[58 + i]->isActive() && self->bool_0x848[i % 4] && !self->unknown_0x96D[i % 4]) {
            self->rk_raceEffects[58 + i]->setMatrix(&self->boostMat[i % 4]);
            self->rk_raceEffects[58 + i]->update();
        }
    }
}
static inline void killMovingWheelEffects(Player* self, int start, int end) {
    for (int i = start; i < end; i++) {
        if (self->rk_raceEffects[58 + i] && self->bool_0x848[i % 4]) self->rk_raceEffects[58 + i]->kill();
    }
}
static inline bool isAnySet(bool a, bool b, bool c, const u8& d) {
    bool result = false;
    if (a || b || c || d) result = true;
    return result;
}
extern "C" void EffectPlayer_updateGasSmokeEffects(Player* self) {
    self->unknown_0x3A = false;
    if (self->unknown_0x2C[0] && RaceInfo_getCountdown(spInstance__Q26System11RaceManager) > -80) self->unknown_0x3A = true;
    self->unknown_0x3B = self->frameTimer2 < self->boostDuration;
    self->isAcceleratingAtStart = hasStarted(self->kartPlayer->flags()[1] & 0x100, self->isAcceleratingAtStart);
    bool isBoostStarting = self->isAcceleratingAtStart && !self->unknown_0x3B;
    bool isBoostRunning = !self->unknown_0x3A && !self->unknown_0x3B;
    bool isDisabled = self->unknown_0xBB;
    bool isHit = self->unknown_0xBC && self->hasHitItem;
    bool isCredits = spInstance__Q26System10RaceConfig->gameMode == 11 && spInstance__Q26System10RaceConfig->gameType == 12;
    bool isHidden = true;
    bool isAnyHidden = false;
    if (isDisabled || isHit || isCredits || self->unknown_0x794 || (self->isBattle && self->has3OrMoreScreens)) isAnyHidden = true;
    if (!isAnyHidden && self->unknown_0x130 != 1) isHidden = false;
    bool isStartHidden = true;
    if (!isAnySet(isDisabled, isHit, isCredits, self->unknown_0x794) && self->unknown_0x130 != 1) isStartHidden = false;
    if (isBoostStarting && !isStartHidden) {
        createMovingWheelEffects(self, 4, 8);
    } else if (isBoostRunning && !self->unknown_0xAD0[0] && !isHidden) {
        fn_1_193994(self);
    }
    if (self->unknown_0xAD0[0] == 1 || isHidden) {
        killMovingWheelEffects(self, 0, 4);
    }
    updateMovingWheelEffects(self, 4, 8);
    updateMovingWheelEffects(self, 8, 12);
    updateMovingWheelEffects(self, 12, 16);
    fn_1_18BC8C(self);
}

static inline void fadeBoostGroup(Player* self) {
    if (!self->unknown_0x3B) {
        for (int i = 12; i < 16; i++) {
            if (self->bool_0x848[i % 4]) self->rk_raceEffects[58 + i]->followFade();
        }
        self->frameTimer2 = 1000;
    }
}
extern "C" void fn_1_18BC8C(Player* self) {
    fadeBoostGroup(self);
    for (int i = 0; i < 4; i++) {
        if (self->rk_raceEffects[58 + i] && self->bool_0x848[i] && self->unknown_0x96D[i]) self->rk_raceEffects[58 + i]->fade();
    }
    // The second group continues past both four-byte flag arrays.
    const u8* bytes = (const u8*)self;
    for (int i = 4; i < 8; i++) {
        if (self->rk_raceEffects[58 + i] && bytes[0x848 + i] && bytes[0x96d + i]) self->rk_raceEffects[58 + i]->fade();
    }
    for (int i = 0; i < 4; i++) {
        if (self->rk_raceEffects[58 + i] && self->unknown_0x3A) self->rk_raceEffects[58 + i]->kill();
    }
}

struct KartSoundView {
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
    virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
    virtual void vd8(); virtual void vdc();
    virtual void play(int id, float value);
    virtual void playSound(int id, float value);
};
static inline bool effectsDisabled() { return ((const bool*)sInstance__Q27Effects3Mgr)[0x10]; }
static inline void createScaledEffect(Player* self, Effect* effect) {
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
}
extern "C" void fn_1_18BE08(Player* self) {
    if (self->isDisabled[2] || effectsDisabled() || !self->isLocal) return;
    if (self->hasHitItem) return;
    killIfActive(self->rk_raceEffects[37]);
    createScaledEffect(self, self->rk_raceEffects[37]);
    static_cast<KartSoundView*>(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->play(0x198, ZERO);
}

extern "C" void fn_1_18BF38(Player* self) {
    updateAt(self->rk_raceEffects[37], &self->playerPosition);
    if (isTrickOrOther(self->kartPlayer->flags()[2])) createGroundEffect(self);
    else fadeGroundEffect(self);
}

static inline void updateCollisionFeedback(Player* self) {
    if (!self->isInPreRespawn && self->unknown_0x7B0 > 0 && self->speedNorm > 30.0f && self->framesSinceCollision[0] > 30) {
        if (self->isLocal) fn_1_196238(self, &Vec3_div(&self->hitboxPosition, self->unknown_0x7B0));
        if (!self->isOverZipper) fn_1_81498(self->kartPlayer);
        float speed = clamp(self->speedNorm, 30.0f, self->softSpeedLimitOr50);
        float range = self->softSpeedLimitOr50 - 30.0f;
        fn_1_80068(self->kartPlayer, 1, 1, 0.5f + (speed - 30.0f) * (ONE / range));
        KartObjectProxy_playCharacterSound(self->kartPlayer, 17);
        AudioKartActor_playWallCollisionSound(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer));
        self->framesSinceCollision[0] = 0;
    }
}
extern "C" void fn_1_18C294(Player* self) {
    updateCollisionFeedback(self);
}

extern "C" float fn_1_18C3DC(Player* self) {
    float speed = clamp(self->speedNorm, 30.0f, self->softSpeedLimitOr50);
    float range = self->softSpeedLimitOr50 - 30.0f;
    return 0.5f + (speed - 30.0f) * (ONE / range);
}

extern "C" float fn_1_80FF4(KartPlayer*);
extern "C" void fn_1_1974A4(Player*, float);
extern "C" void AudioKartActor_setRoadState(void*, int);
static inline void fadeWaterWheels(Player* self) {
    if (!self->unknown_0x2C[1]) fn_1_19F638(self, 0);
    if (!self->unknown_0x2C[1]) fn_1_19F638(self, 1);
}
static inline void updateWaterWheels(Player* self, int sound) {
    fn_1_19DFF0(self, 0);
    fn_1_19DFF0(self, 1);
    AudioKartActor_setRoadState(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer), sound);
}
extern "C" void EffectPlayer_updateWaterEffects(Player* self) {
    if (self->isInExplosion) {
        float depth = getHeightAboveWater__13MapObjManagerFf(fn_1_80FF4(self->kartPlayer));
        float height = fn_1_80FF4(self->kartPlayer) - depth;
        const float& left = self->backWheelPos[0].y;
        const float& right = self->backWheelPos[1].y;
        float wheelDepth = getHeightAboveWater__13MapObjManagerFf(left < right ? left : right);
        if (depth >= ZERO && wheelDepth < ZERO && !self->unknown_0x2F) {
            fn_1_1974A4(self, height);
            EffectPlayer_createWaterEffect(self, 0);
            EffectPlayer_createWaterEffect(self, 1);
            if (self->rk_raceEffects[39] && self->rk_raceEffects[39]->isActive()) self->rk_raceEffects[39]->fade();
            updateWaterWheels(self, 1);
        }
        else if (depth >= ZERO && wheelDepth < ZERO && self->unknown_0x2F) {
            fn_1_1974A4(self, height);
            if (self->rk_raceEffects[39] && self->rk_raceEffects[39]->isActive()) self->rk_raceEffects[39]->fade();
            fadeWaterWheels(self);
            updateWaterWheels(self, 2);
        }
        else {
            createAt(self->rk_raceEffects[39], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
            float z = self->playerPosition.z;
            float x = self->playerPosition.x;
            Vec3 position(x, height, z);
            fadeAt(self->rk_raceEffects[1], &position, &self->playerScale, self->unknown_0xB0);
            fadeWaterWheels(self);
            updateWaterWheels(self, 3);
        }
        if (self->unknown_0x92) createScaledEffect(self, self->rk_raceEffects[32]);
        if (self->unknown_0x93) createScaledEffect(self, self->rk_raceEffects[34]);
        if (self->unknown_0x94) createScaledEffect(self, self->rk_raceEffects[33]);
    }
    else {
        if (self->rk_raceEffects[39] && self->rk_raceEffects[39]->isActive()) self->rk_raceEffects[39]->fade();
        if (self->rk_raceEffects[1] && self->rk_raceEffects[1]->isActive()) self->rk_raceEffects[1]->fade();
        fadeWaterWheels(self);
        AudioKartActor_setRoadState(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer), 0);
    }
    updateAt(self->rk_raceEffects[32], &self->playerPosition);
    updateAt(self->rk_raceEffects[34], &self->playerPosition);
    updateAt(self->rk_raceEffects[33], &self->playerPosition);
}

extern "C" void fn_1_18CB64(Player* self) {
    if (self->unknown_0xAD) {
        if (self->rk_raceEffects[35]->isActive()) self->rk_raceEffects[35]->kill();
        self->rk_raceEffects[35]->create();
        clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    }
    if (self->rk_raceEffects[35]->isActive()) {
        float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
        float high = self->float_0xAAC[0];
        float limit = self->softSpeedLimitOr50;
        float low = self->float_0xAAC[1];
        self->rk_raceEffects[35]->setPowerDirection(interpolate(low, high, speed, limit));
        self->rk_raceEffects[35]->setMatrix(&self->playerMat);
        self->rk_raceEffects[35]->update();
        self->unknown_0x9 = true;
    }
    self->unknown_0xAD = 0;
}

extern "C" void fn_1_18CD08(Player* self) {
    if (self->isInStar && !self->automaticDisable) EffectPlayer_createStarEffect(self);
    else EffectPlayer_updateStarEffect(self);
    if (self->automaticDisable) EffectPlayer_updateStarEffect(self);
}

static inline void updateItemGround(Player* self) {
    EffectPlayer_updatePowEffect(self);
    EffectPlayer_updatePow1Effect(self);
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOffset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOffset);
    LocalMtx34f local;
    local.matrix = self->playerMat;
    local.matrix.setTranslation(Vec3_add(&self->playerPosition, &worldOffset));
    if (updateAt(self->rk_raceEffects[19], &local.matrix)) self->unknown_0x9 = true;
    if (self->unknown_0x68) {
        if (updateAt(self->rk_raceEffects[18], &self->playerMat)) self->unknown_0x9 = true;
    }
    else if (self->rk_raceEffects[18]->isActive()) {
        if (self->isLocal) fadeAt(self->rk_raceEffects[18], &self->playerMat, &self->playerScale, self->unknown_0xB0);
        else killIfActive(self->rk_raceEffects[18]);
        self->unknown_0x9 = true;
    }
    self->unknown_0x68 = 0;
}
extern "C" void EffectPlayer_updateRKKiller(Player*);
static inline void updateBulletGround(Player* self) { updateItemGround(self); }
namespace VectorOutput {
extern "C" void getColumn__5FieldFRCQ23EGG9Matrix34fi(Vec3*, const Mtx34f*, int);
extern "C" void VEC3_fromNeg(Vec3*, const Vec3*);
}
extern "C" bool EffectPlayer_updateInBillEffects(Player* self) {
    if (self->isInBullet && !self->wasInBulletPrevFrame) EffectPlayer_killEffects(self, 1);
    if (self->isInBullet) {
        if (self->screenIdx != -1) EffectPlayer_updateInkEffect(self);
        if (self->unknown_0xAD) {
            if (self->rk_raceEffects[35]->isActive()) self->rk_raceEffects[35]->kill();
            self->rk_raceEffects[35]->create();
            clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
        }
        if (self->rk_raceEffects[35]->isActive()) {
            float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
            self->rk_raceEffects[35]->setPowerDirection(interpolate(self->float_0xAAC[1], self->float_0xAAC[0], speed, self->softSpeedLimitOr50));
            self->rk_raceEffects[35]->setMatrix(&self->playerMat);
            self->rk_raceEffects[35]->update();
            self->unknown_0x9 = true;
        }
        self->unknown_0xAD = 0;
        EffectPlayer_updateNiseBoxBiriEffect(self);
        if (self->rk_raceEffects[22]->isActive()) {
            float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
            self->rk_raceEffects[22]->setPowerDirection(interpolate(self->float_0xAAC[1], self->float_0xAAC[0], speed, self->softSpeedLimitOr50));
            self->rk_raceEffects[22]->setMatrix(&self->playerMat);
            self->rk_raceEffects[22]->update();
            self->unknown_0x9 = true;
        }
        if (self->rk_raceEffects[21] && self->rk_raceEffects[21]->isActive()) {
            self->rk_raceEffects[21]->setPosition(&self->playerPosition);
            self->rk_raceEffects[21]->update();
            self->unknown_0x9 = true;
        }
        EffectPlayer_updateThunderEffects(self);
        updateBulletGround(self);
        updateCollisionFeedback(self);
    }
    s16& counter = (s16&)self->unknown_0x994[4];
    if (!self->isInBullet && self->wasInBulletPrevFrame && !self->automaticDisable) {
        createScaledEffect(self, self->rk_raceEffects[7]);
        counter = -1;
    }
    if (!self->isInBullet || self->automaticDisable) EffectPlayer_updateRKKiller(self);
    LocalMtx34f local;
    local.matrix = self->playerMat;
    Vec3 forward, right, negative, x, y, z, position;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&forward, &self->playerMat, 2);
    local.matrix.setAxis(0, forward);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&right, &self->playerMat, 0);
    VectorOutput::VEC3_fromNeg(&negative, &right);
    local.matrix.setAxis(2, negative);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&x, &local.matrix, 3);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&y, &local.matrix, 3);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&z, &local.matrix, 3);
    position.set(x.x, self->unknown_0xb4 + y.y, z.z);
    local.matrix.setTranslation(position);
    position.isZero();
    updateAt(self->rk_raceEffects[7], &local.matrix);
    self->wasInBulletPrevFrame = self->isInBullet;
    const s16& limit = (const s16&)self->unknown_0x994[5];
    if (counter != -1) {
        counter++;
        if (counter > limit) counter = limit;
    }
    return self->isInBullet;
}

extern "C" bool fn_1_18D788(Player* self) {
    bool result = false;
    self->hasVanished = self->kartPlayer->state()->hasVanished;
    if (self->hasVanished) {
        result = true;
        EffectPlayer_killEffects(self, 1);
        self->automaticDisable = true;
    }
    return result;
}

extern "C" void fn_1_199318(Player*);
extern "C" void fn_1_199518(Player*);
extern "C" void fn_1_199794(Player*);
extern "C" void fn_1_199994(Player*);
extern "C" void fn_1_199C10(Player*);
static inline bool inThunderWindow(u32 frame, u8 player) {
    return (int)frame >= player % 6 + 1 && frame < 70;
}
static inline void createThunder(Player* self, Effect* effect) {
    if (effect) {
        effect->create();
        effect->setPosition(&self->playerPosition);
        effect->update();
    }
}
static inline void fadeThunder(Player* self) {
    if (self->isLocal) {
        Effect* effect = self->rk_raceEffects[9];
        if (effect && effect->isActive()) {
            effect->followFade();
            effect->setPosition(&self->playerPosition);
            effect->update();
        }
    }
    else killIfActive(self->rk_raceEffects[9]);
}
extern "C" void EffectPlayer_updateThunderEffects(Player* self) {
    if (self->isInPreRespawn) {
        self->unknown_0x4C = 690;
        self->unknown_0x50 = 690;
    }
    bool shocked = self->kartPlayer->state()->isShocked;
    bool first = self->unknown_0x4C < 70;
    if (first) self->unknown_0x50 = 540;
    if (inThunderWindow(self->unknown_0x4C, self->playerId) && !self->automaticDisable) {
        createThunder(self, self->rk_raceEffects[8]);
        self->unknown_0x9 = true;
    }
    else killIfActive(self->rk_raceEffects[8]);
    bool second = self->unknown_0x50 < 70;
    if (second) self->unknown_0x4C = 690;
    if (inThunderWindow(self->unknown_0x50, self->playerId) && !self->automaticDisable) {
        createThunder(self, self->rk_raceEffects[9]);
        self->unknown_0x9 = true;
    }
    else fadeThunder(self);
    bool showFirst = hasStarted(shocked, first) && (int)self->unknown_0x50 == 540;
    bool firstReady = self->unknown_0x4C >= self->playerId + 71 && (int)self->unknown_0x4C < 690;
    if (showFirst && firstReady && !self->automaticDisable) fn_1_199318(self);
    else fn_1_199518(self);
    if ((int)++self->unknown_0x4C > 690) self->unknown_0x4C = 690;
    bool showSecond = hasStarted(shocked, second) && (int)self->unknown_0x4C == 690;
    bool secondReady = self->unknown_0x50 >= self->playerId + 71 && (int)self->unknown_0x50 < 540;
    if (showSecond && secondReady && !self->automaticDisable) fn_1_199794(self);
    else fn_1_199994(self);
    if ((int)++self->unknown_0x50 > 540) self->unknown_0x50 = 540;
    if (self->automaticDisable) {
        killIfActive(self->rk_raceEffects[8]);
        fadeThunder(self);
        fn_1_199518(self);
        fn_1_199994(self);
    }
    bool active = self->rk_raceEffects[8]->isActive();
    if (!active) active = self->rk_raceEffects[9]->isActive();
    self->unknown_0xBC = active;
    if (self->hasEpropeller) {
        if (shocked && self->unknown_0xA9) createScaledEffect(self, self->rk_raceEffects[12]);
        if (shocked && !first && !second) fn_1_199C10(self);
        else killIfActive(self->rk_raceEffects[12]);
        self->unknown_0xA9 = false;
    }
}

extern "C" void fn_1_18DF50(Player* self) {
    updateRespawnEffect(self);
}

extern "C" void fn_1_18E160(Player* self) {
    updateItemGround(self);
}

extern "C" void EffectPlayer_create228Effect(Player* self) {
    if (!self->hasEntry) return;
    bool ready = self->unknown_0x64 >= self->unknown_0x60;
    bool below = self->playerPosition.y < self->unknown_0x70 - 700.0f;
    bool falling = true;
    if (self->isGalaxyColosseum) {
        falling = false;
        if (self->speed.y < -60.0f) falling = true;
    }
    if (ready && below && falling) {
        createScaledEffect(self, self->rk_raceEffects[14]);
        static_cast<KartSoundView*>(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSound(0x2f8, ZERO);
        if (self->isGalaxyColosseum) self->unknown_0x10C = true;
    }
    if (self->unknown_0x64 >= self->unknown_0x60) {
        LocalMtx34f local;
        Vec3 angles;
        angles.set(1.5707964f, ZERO, ZERO);
        makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&local.matrix, &angles);
        local.matrix.setTranslation(self->playerPosition);
        if (updateAt(self->rk_raceEffects[14], &local.matrix)) self->unknown_0x9 = true;
    }
    if (self->unknown_0x69 || (spInstance__Q26System11RaceManager->players[0]->flags & 2) && self->isGalaxyColosseum) {
        killIfActive(self->rk_raceEffects[14]);
        self->unknown_0x70 = ZERO;
    }
}

extern "C" void fn_1_815E4(KartPlayer*);
extern "C" void fn_1_81634(KartPlayer*);
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, const Mtx34f*);
struct IceModelView : ModelDirector {
    virtual void v10();
    virtual void setScale(const Vec3*);
    char pad04[0x10];
    void** objects[2];
};
static inline void stopRespawnParticles(Player* self) {
    if (self->isLocal) fadeAt(self->rk_raceEffects[24], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
    else killIfActive(self->rk_raceEffects[24]);
}
static inline void resetIce(Player* self) {
    if (self->unknown_0x7A) self->unknown_0x7A = false;
    self->unknown_0x64 = -1;
    if (self->isGalaxyColosseum) self->unknown_0x10C = false;
    if (self->unknown_0x7B) {
        if (!effectsDisabled() && !self->automaticDisable && !self->isGhost) {
            createScaledEffect(self, self->rk_raceEffects[27]);
            static_cast<KartSoundView*>(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSound(0x350, ZERO);
            KartObjectProxy_playCharacterSound(self->kartPlayer, 26);
        }
        self->iceModel->setVisible(false);
        self->unknown_0x7B = false;
        fn_1_81634(self->kartPlayer);
        self->unknown_0x794 = false;
    }
    if (self->unknown_0x7C) self->unknown_0x7C = false;
}
static inline void setIceMatrix(IceModelView* ice, const Mtx34f* matrix) {
    for (int i = 0; i < 2; i++) {
        void* object = *ice->objects[i];
        if (object) SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(object, 0, matrix);
    }
}
static inline void updateIceModel(Player* self) {
    self->iceModel->setVisible(true);
    self->unknown_kartParam.set(self->exhaustParticleSet2->unk30);
    self->unknown_kartParam2.set(self->exhaustParticleSet2->unk3C);
    LocalMtx34f rotation, model;
    rotation.matrix = self->playerMat;
    rotation.matrix.setTranslation(lbl_802A4100);
    Vec3 offset;
    multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&offset, &rotation.matrix, &self->unknown_kartParam2);
    model.matrix = self->playerMat;
    model.matrix.setTranslation(Vec3_add(&self->playerPosition, &offset));
    static_cast<IceModelView*>(self->iceModel)->setScale(&self->unknown_kartParam);
    setIceMatrix(static_cast<IceModelView*>(self->iceModel), &model.matrix);
    if (!self->unknown_0x794) {
        fn_1_815E4(self->kartPlayer);
        self->unknown_0x794 = true;
    }
}
extern "C" void EffectPlayer_create25CEffect(Player* self) {
    if (self->isLocal && (spInstance__Q26System11RaceManager->players[self->playerId]->flags & 2) && (self->isCompetition || self->isBattle)) {
        if (self->isDelfinoPier) resetIce(self);
        else {
            if (self->unknown_0x79) {
                if (!self->isGhost) {
                    stopRespawnParticles(self);
                    if (self->rk_raceEffects[25]->isActive()) {
                        if (self->isLocal) self->rk_raceEffects[25]->fade();
                        else self->rk_raceEffects[25]->kill();
                    }
                }
                self->unknown_0x79 = false;
            }
            resetIce(self);
        }
    }
    if (self->unknown_0x69 || self->unknown_0x6A) {
        if (self->unknown_0x79 && !self->unknown_0x7B && !self->unknown_0x7C) {
            if (!self->automaticDisable) {
                createAt(self->rk_raceEffects[24], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
                self->unknown_0x9 = true;
            }
            else stopRespawnParticles(self);
            if (self->rk_raceEffects[25]->isActive()) {
                self->rk_raceEffects[25]->update();
                self->unknown_0x9 = true;
            }
        }
        else if (self->unknown_0x7B) {
            updateIceModel(self);
        }
    }
}

extern "C" void fn_1_18F030(Player* self) {
    if (!self->isDKSC || spInstance__Q26System10RaceConfig->screenCount != 1 || self->screenIdx == -1) return;
    fn_1_19C768(self);
}

namespace Environment {
struct Camera {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual Vec3 getPosition();
};
struct Holder { char pad00[0x6c]; Camera* camera; };
struct Manager {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void invalidIndex();
    int count;
    Holder** holders;
    inline Holder* getHolder(int index) {
        bool valid = index >= 0 && index < count;
        if (!valid) invalidIndex();
        return holders[index];
    }
};
extern "C" Manager lbl_1_bss_4188;
}
extern "C" void* spInstance__Q26System9CourseMap;
extern "C" s16 findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(void*, const Vec3*, int, int);
extern "C" void fn_1_19CCD4(Player*);
extern "C" void fn_1_19D230(Player*);
static inline s16 environmentArea(const Vec3& position) {
    return findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(spInstance__Q26System9CourseMap, &position, -1, 1);
}
extern "C" void fn_1_18F068(Player* self) {
    if (!self->hasEnvFire || spInstance__Q26System10RaceConfig->screenCount != 1 || self->screenIdx == -1) return;
    if (self->isCPURace) {
        if (environmentArea(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition()) == -1) fn_1_19CCD4(self);
        else {
            self->cameraPosition.set(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition());
            self->rk_raceEffects[56]->fade();
        }
    }
    else {
        if (environmentArea(self->playerPosition) == -1) fn_1_19CCD4(self);
        else {
            self->cameraPosition.set(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition());
            self->rk_raceEffects[56]->fade();
        }
    }
}

extern "C" void fn_1_18F2DC(Player* self) {
    if (!self->hasKareha || spInstance__Q26System10RaceConfig->screenCount != 1 || self->screenIdx == -1) return;
    if (self->isCPURace) {
        if (environmentArea(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition()) != -1) fn_1_19D230(self);
        else {
            self->cameraPosition.set(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition());
            self->rk_raceEffects[57]->fade();
        }
    }
    else {
        if (environmentArea(self->playerPosition) != -1 && !self->unknown_0xA8) fn_1_19D230(self);
        else {
            self->cameraPosition.set(Environment::lbl_1_bss_4188.getHolder(self->screenIdx)->camera->getPosition());
            self->rk_raceEffects[57]->fade();
        }
    }
    self->unknown_0xA8 = false;
}

static inline float increasingParticleValue(float speed, float limit, float low, float high) {
    return low + speed * ((high - low) / limit);
}
static inline float decreasingParticleValue(float speed, float limit, float low, float high) {
    return high - speed * ((high - low) / limit);
}
static inline void createAreaParticles(Player* self, int index, const float* params) {
    float speed = clamp(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    float ratio = increasingParticleValue(speed, self->softSpeedLimitOr50, params[1], params[0]);
    float life = decreasingParticleValue(speed, self->softSpeedLimitOr50, params[3], params[2]);
    float power = increasingParticleValue(speed, self->softSpeedLimitOr50, params[5], params[4]);
    self->rk_raceEffects[index]->create();
    self->rk_raceEffects[index]->setPosition(&lbl_802A4100);
    self->rk_raceEffects[index]->setEmitRatio(ratio);
    self->rk_raceEffects[index]->setLife((u16)life);
    self->rk_raceEffects[index]->setPowerRadiationDirection(power);
    self->rk_raceEffects[index]->update();
    self->unknown_0xF4 = true;
}
extern "C" void fn_1_18F564(Player* self) {
    if (!self->isMG || spInstance__Q26System10RaceConfig->screenCount != 1 || self->screenIdx == -1) return;
    bool inside = false;
    if (spInstance__Q26System10RaceConfig->gameType != 0) return;
    if (environmentArea(self->playerPosition) != -1) inside = true;
    if (inside) {
        self->rk_raceEffects[52]->fade();
        if (!(spInstance__Q26System11RaceManager->players[self->playerId]->flags & 2)) createAreaParticles(self, 53, &self->float_0x9F0[11]);
        else {
            self->rk_raceEffects[54]->create();
            self->rk_raceEffects[54]->setPosition(&lbl_802A4100);
            self->rk_raceEffects[54]->update();
            self->unknown_0xF4 = true;
        }
    }
    else {
        if (spInstance__Q26System10RaceConfig->gameType == 0) createAreaParticles(self, 52, &self->float_0x9F0[5]);
        self->rk_raceEffects[53]->fade();
        self->rk_raceEffects[54]->fade();
    }
}

static inline void startInk(Player* self, int index, const Vec3* position, int animation, bool small, bool split, const Vec2* scale) {
    self->rk_raceEffects[index]->create();
    self->rk_raceEffects[index]->setPosition(position);
    self->rk_raceEffects[index]->setAnimationStop(animation, false);
    if (small) self->rk_raceEffects[index]->setUniformScale(0.5f);
    else if (split) self->rk_raceEffects[index]->setParticleScale(scale);
    if (self->unknown_0xF6 || !self->unknown_0xFA) self->rk_raceEffects[index]->setDisableDraw(true);
}
extern "C" void EffectPlayer_updateInkEffect(Player* self) {
    if (self->isGameType2or3or4) return;
    int inked = self->kartPlayer->state()->isInked;
    if (hasStarted(inked, (const bool&)self->unknown_0x95)) {
        u8 rank = spInstance__Q26System11RaceManager->players[self->playerId]->rank;
        int& category = (int&)self->unknown_0x110;
        if (rank <= self->playerCountCategory) category = 0;
        else if (rank <= self->playerCountCategoryParam) category = 1;
        else category = 2;
        Vec3 position;
        Vec2 scale;
        scale.y = scale.x = self->float_0xABC[3];
        position.set(ZERO, self->float_0xABC[4], ZERO);
        bool split = lbl_1_data_2020 == 2;
        bool small = lbl_1_data_2020 >= 3;
        if (category == 0) {
            startInk(self, 47, &position, 2, small, split, &scale);
            startInk(self, 49, &lbl_802A4100, 2, small, split, &scale);
        }
        else if (category == 1) {
            startInk(self, 48, &position, 1, small, split, &scale);
            startInk(self, 50, &lbl_802A4100, 2, small, split, &scale);
        }
        else if (category == 2) startInk(self, 51, &lbl_802A4100, 2, small, split, &scale);
        static_cast<KartSoundView*>(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->play(0x127, ZERO);
    }
    float fade = ONE - getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    (void)fade;
    for (int i = 3; i < 8; i++) {
        if (self->rk_raceEffects[44 + i]->isActive()) {
            if (i == 4) {
                if (self->unknown_0x10D) self->rk_raceEffects[44 + i]->setAnimationStop(1, true);
            }
            else if (self->unknown_0x10D) self->rk_raceEffects[44 + i]->setAnimationStop(self->unknown_0xAE4, true);
            self->rk_raceEffects[44 + i]->update();
            self->unknown_0xF4 = true;
        }
    }
    self->unknown_0x95 = inked;
    self->unknown_0x10D = false;
}

extern "C" void fn_1_18FF30(Player* self) {
    self->rk_raceEffects[47]->kill();
    self->rk_raceEffects[49]->kill();
    self->rk_raceEffects[48]->kill();
    self->rk_raceEffects[50]->kill();
    self->rk_raceEffects[51]->kill();
}

extern "C" void fn_1_18FFBC(Player* self) {
    updateAt(self->rk_raceEffects[36], &self->playerMat);
    self->rk_raceEffects[40]->update();
}

extern "C" void fn_1_190074(Player* self) {
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[28]);
    else updateAt(self->rk_raceEffects[28], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[30]);
    else updateAt(self->rk_raceEffects[30], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[29]);
    else updateAt(self->rk_raceEffects[29], &self->playerMat);
    if (self->unknown_0x4C < 70 || self->unknown_0x50 < 70 || self->rk_raceEffects[18]->isActive()) killIfActive(self->rk_raceEffects[31]);
    else updateAt(self->rk_raceEffects[31], &self->playerMat);
    updateAt(self->rk_raceEffects[2], &self->playerMat);
    updateAt(self->rk_raceEffects[0], &self->playerMat);
    updateAt(self->rk_raceEffects[26], &self->playerMat);
    updateAt(self->rk_raceEffects[41], &self->playerPosition);
    updateAt(self->rk_raceEffects[42], &self->playerPosition);
}

/* fn_1_190798 */
static inline float multiply(float a, float b) { return a * b; }
static inline float toRadians(float degrees) { return multiply(degrees, 0.017453292f); }
static inline void setScaledAxis(Mtx34f* target, const Mtx34f* matrix, int axis, const float& scale) {
    target->setAxis(axis, Vec3_scale(&getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, axis), scale));
}
static inline void setScaledAxes(Mtx34f* target, const Mtx34f* matrix, const Vec3& scale) {
    target->setAxes(Vec3_scale(&getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 2), scale.z), Vec3_scale(&getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 1), scale.y), Vec3_scale(&getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 0), scale.x));
}
extern "C" void fn_1_190798(Player* self) {
    for (int i = 0; i < 2; i++) {
        LocalMtx34f positionMatrix, rotationMatrix, rightRotation, leftRotation;
        positionMatrix.matrix = self->playerMat;
        Vec3 position = self->exhaustParticleSet2->sets[i].position;
        position.isZero();
        rotationMatrix.matrix = positionMatrix.matrix;
        setScaledAxis(&rotationMatrix.matrix, &self->playerMat, 0, self->playerScale.x);
        setScaledAxis(&rotationMatrix.matrix, &self->playerMat, 1, self->playerScale.y);
        setScaledAxis(&rotationMatrix.matrix, &self->playerMat, 2, self->playerScale.z);
        if (self->unknown_0xB0) {
            Vec3 scale = *getScale__Q24Kart15KartObjectProxyFv(self->kartPlayer);
            setScaledAxes(&positionMatrix.matrix, &self->playerMat, scale);
        }
        Vec3 right;
        multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&right, &positionMatrix.matrix, &self->exhaustParticleSet2->sets[i].position);
        Vec3 mirrored = self->exhaustParticleSet2->sets[i].position;
        mirrored.x *= -1.0f;
        Vec3 left;
        multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&left, &positionMatrix.matrix, &mirrored);
        self->vector_0x84C[i * 2].set(right);
        self->vector_0x84C[i * 2 + 1].set(left);
        Vec3 rightAngles;
        rightAngles.set(toRadians(self->exhaustParticleSet2->sets[i].pitch), toRadians(self->exhaustParticleSet2->sets[i].yaw), ZERO);
        Vec3 leftAngles;
        leftAngles.set(toRadians(self->exhaustParticleSet2->sets[i].pitch), -(toRadians(self->exhaustParticleSet2->sets[i].yaw)), ZERO);
        makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&rightRotation.matrix, &rightAngles);
        makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&leftRotation.matrix, &leftAngles);
        Mtx34f& rightMatrix = self->boostMat[i * 2];
        multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&rotationMatrix.matrix, &rightRotation.matrix, &rightMatrix);
        Mtx34f& leftMatrix = self->boostMat[i * 2 + 1];
        multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&rotationMatrix.matrix, &leftRotation.matrix, &leftMatrix);
        rightMatrix.setTranslation(self->vector_0x84C[i * 2]);
        leftMatrix.setTranslation(self->vector_0x84C[i * 2 + 1]);
        Vec3 hidden;
        hidden.set(ZERO, -10000.0f, ZERO);
        if (self->exhaustParticleSet2->sets[i].type == -1) {
            rightMatrix.setTranslation(hidden);
            leftMatrix.setTranslation(hidden);
        }
        else if (self->exhaustParticleSet2->sets[i].type == 1) leftMatrix.setTranslation(hidden);
        else if (self->exhaustParticleSet2->sets[i].type == 2) rightMatrix.setTranslation(hidden);
    }
}

static inline void setWheelEffect(Player* self, int wheel, int type, int color) {
    self->unknown_0x164[wheel] = type;
    (&self->unknown_0x164[8])[wheel] = color;
}
extern "C" void EffectPlayer_updateFromWheelCollision(Player* self, int wheel, u32 flags, int variant) {
    if (!self->unknown_0x29) {
        self->unknown_0x25 = false;
        self->unknown_0x29 = true;
        self->unknown_0x2A = false;
    }
    if (RaceInfo_getCountdown(spInstance__Q26System11RaceManager) <= 0) {
        bool boost = (flags & 0x40) || (flags & 0x80);
        self->unknown_0x25 |= boost;
        if (flags & 0x100) self->unknown_0x2A = true;
    }
    if (flags & 2) {
        switch (variant) {
        case 0: setWheelEffect(self, wheel, 0, 0); break;
        case 1: setWheelEffect(self, wheel, 0, 1); break;
        case 5:
            if (!self->hasMultipleScreens) setWheelEffect(self, wheel, 0, 2);
            else self->unknown_0x164[wheel] = -1;
            break;
        default: self->unknown_0x164[wheel] = -1; break;
        }
    }
    else if ((flags & 4) && !self->unknown_0xAB) {
        self->unknown_0xAC = true;
        switch (variant) {
        case 0: setWheelEffect(self, wheel, 0, 3); break;
        case 1: setWheelEffect(self, wheel, 0, 4); break;
        case 4: setWheelEffect(self, wheel, 0, 5); break;
        case 5: setWheelEffect(self, wheel, 0, 6); break;
        case 3: setWheelEffect(self, wheel, 1, 2); break;
        case 2: self->unknown_0x164[wheel] = 3; break;
        case 6: self->unknown_0x164[wheel] = 7; break;
        case 7: self->unknown_0x164[wheel] = 7; break;
        default: self->unknown_0x164[wheel] = -1; break;
        }
    }
    else if (flags & 8) {
        switch (variant) {
        case 0: setWheelEffect(self, wheel, 0, 7); break;
        case 1: setWheelEffect(self, wheel, 0, 8); break;
        case 5: setWheelEffect(self, wheel, 0, 9); break;
        case 7: setWheelEffect(self, wheel, 0, 10); break;
        case 2: setWheelEffect(self, wheel, 5, 0); break;
        case 6: self->unknown_0x164[wheel] = 7; break;
        case 4: setWheelEffect(self, wheel, 1, 0); break;
        default: self->unknown_0x164[wheel] = -1; break;
        }
    }
    else if (flags & 0x10) {
        switch (variant) {
        case 0: setWheelEffect(self, wheel, 0, 11); break;
        case 1: setWheelEffect(self, wheel, 0, 12); break;
        case 6: setWheelEffect(self, wheel, 0, 13); break;
        case 3: self->unknown_0x164[wheel] = 6; break;
        case 5:
            self->unknown_0x164[wheel] = 2;
            self->unknown_0x6B = true;
            break;
        case 2: setWheelEffect(self, wheel, 5, 1); break;
        case 4: setWheelEffect(self, wheel, 1, 1); break;
        default: self->unknown_0x164[wheel] = -1; break;
        }
    }
    else if (flags & 0x400) {
        if (variant == 7) setWheelEffect(self, wheel, 0, 14);
        else self->unknown_0x164[wheel] = -1;
    }
    else if ((flags & 1) && (self->isDKM || self->isDKJP)) {
        if (variant == 1) {
            if (self->isDKM) {
                if (!self->hasMultipleScreens) setWheelEffect(self, wheel, 0, 15);
            }
            else if (self->isDKJP) setWheelEffect(self, wheel, 0, 15);
        }
        else self->unknown_0x164[wheel] = -1;
    }
    else if ((flags & 0x800000) && self->isDKM) {
        if (variant == 2) {
            if (!self->hasMultipleScreens) setWheelEffect(self, wheel, 1, 3);
        }
        else self->unknown_0x164[wheel] = -1;
    }
    else if (flags & 0x400000) {
        if (variant == 7) setWheelEffect(self, wheel, 5, 0);
        else self->unknown_0x164[wheel] = -1;
    }
    else if ((flags & 0x800) && !self->unknown_0xAB && variant <= 3) self->unknown_0x164[wheel] = 3;
    else if ((flags & 1) && variant == 5) self->unknown_0x164[wheel] = 4;
    else if (flags & 0x200000) self->unknown_0x31 = true;
    else self->unknown_0x164[wheel] = -1;
}

struct KartPhysicsInner {
    u8 pad[0x8c];
    u8* unk8c;
};

struct KartPhysics {
    u8 pad[0x8];
    KartPhysicsInner* unk8;
};

extern "C" KartPhysics* kartPhysics__Q24Kart15KartObjectProxyFv(void*);
extern "C" void EffectPlayer_onBushCollision(Player*);

extern "C" void EffectPlayer_createAndUpdateEffectsByIdxVelocity(Player* self, Effect** arr, int start, int end, int idx);
extern "C" void EffectPlayer_followFadeEffectsByIdxVelocity(Player* self, Effect** arr, int start, int end, int idx);

extern "C" void EffectPlayer_updateFromKartCollision(Player* self, int idx, u32 flags, int surface) {
    u32 wall = flags & 0x40000000;
    bool condA = (flags & 0x40109000) != 0;
    bool skip = wall && surface == 1;
    bool callFn = (flags & 0x00001000) && surface == 5;
    bool condB = (flags & 0x00002000) && (surface == 1 || surface == 2);
    bool addPos = condA | condB;
    bool b5a = (flags & 0x00100000) && surface == 7;
    bool b5b = wall && surface == 3;
    bool b5c = wall && surface == 0;
    bool blocked = b5a || b5b || b5c;

    if (skip) {
        return;
    }
    if (callFn) {
        EffectPlayer_onBushCollision(self);
        return;
    }
    if (addPos && !blocked) {
        KartPhysics* phys = kartPhysics__Q24Kart15KartObjectProxyFv(self->kartPlayer);
        Vec3* v = (Vec3*)(phys->unk8->unk8c + (u8)idx * 0x30 + 0xc);
        self->hitboxPosition.x += v->x;
        self->hitboxPosition.y += v->y;
        self->hitboxPosition.z += v->z;
        self->unknown_0x7B0++;
    }
}

extern "C" void fn_1_191454(Player* self, u32 arg) {
    self->hasGottenStartBoost = true;
    self->startBoostDuration = (u16)arg;
    self->frameTimer = 0;
}

static inline void updateOrFade(Player* self, Effect** arr, int start, int end, const Mtx34f* a, const Vec3* b, int idx) {
    if (self->isBackWheelOnFloor[idx] != 0 || self->framesInAir[idx] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, arr, start, end, a, b, 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, arr, start, end, a, b, 1);
    }
}

extern "C" void fn_1_19146C(Player* self) {
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
    if (self->isAutomaticDrift != 0) {
        updateOrFade(self, self->kartDriftEffects, 0x20, 0x21, &self->playerMat, &self->backWheelPos[0], 0);
        updateOrFade(self, self->kartDriftEffects, 0x21, 0x22, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_191584(Player* self) {
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0, 1, 0);
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 1, 2, 1);
    if (self->isAutomaticDrift != 0) {
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x20, 0x21, &self->playerMat, &self->backWheelPos[0], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x21, 0x22, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

// These declarations expose the caller-provided result slot of vector operations.
namespace VectorOutput {
extern "C" void Vec3_scale(Vec3*, const Vec3*, float);
extern "C" void Vec3_add(Vec3*, const Vec3*, const Vec3*);
}
extern "C" void EffectPlayer_createAndUpdateEffectsByIdxVelocity(Player* self, Effect** arr, int start, int end, int idx) {
    if (self->isBackWheelOnFloor[idx] != 0 || self->framesInAir[(u8)idx] < self->unknown_0xAE0) {
        Vec3 v; VectorOutput::Vec3_scale(&v, &self->diffWheelPositions[idx], self->vector_0x97C.x);
        for (int i = start; i < end; i++) {
            Effect* e = arr[i];
            if (e != 0) {
                e->create();
                arr[i]->setMatrix(&self->playerMat);
                arr[i]->setPosition(&self->prevBackWheelPos[idx]);
                arr[i]->setVelocity(&v);
                arr[i]->setEmitRatio(self->vector_0x97C.y);
                arr[i]->setLife(self->vector_0x97C.z);
                if (self->unknown_0xB0 != 0 && self->isSquishedByNotACar == 0) {
                    arr[i]->setParticleScale(&self->unknown_0x738);
                }
                arr[i]->update();
            }
        }
    } else {
        EffectPlayer_followFadeEffectsByIdxVelocity(self, arr, start, end, idx);
    }
}

extern "C" void EffectPlayer_followFadeEffectsByIdxVelocity(Player* self, Effect** arr, int start, int end, int idx) {
    Vec3 v; VectorOutput::Vec3_scale(&v, &self->diffWheelPositions[idx], self->vector_0x97C.x);
    for (int i = start; i < end; i++) {
        Effect* e = arr[i];
        if (e != 0 && e->isActive()) {
            arr[i]->followFade();
            arr[i]->setMatrix(&self->playerMat);
            arr[i]->setPosition(&self->prevBackWheelPos[idx]);
            arr[i]->setVelocity(&v);
            if (self->unknown_0xB0 != 0 && self->isSquishedByNotACar == 0) {
                arr[i]->setParticleScale(&self->unknown_0x738);
            }
            arr[i]->update();
        }
    }
}

extern "C" void fn_1_191914(Player* self) {
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0x22, 0x23, 0);
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->kartDriftEffects, 0x23, 0x24, 1);
}

extern "C" void fn_1_191968(Player* self) {
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0x22, 0x23, 0);
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->kartDriftEffects, 0x23, 0x24, 1);
}

extern "C" void fn_1_1919BC(Player* self) {
    updateOrFade(self, self->kartDriftEffects, 2, 4, &self->playerMat, &self->backWheelPos[0], 0);
    updateOrFade(self, self->kartDriftEffects, 4, 6, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_191A98(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 2, 4, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 4, 6, &self->playerMat, &self->backWheelPos[1], 1);
}

static inline void killEffects(Effect** arr, int start, int end) {
    for (int i = start; i < end; i++) {
        Effect* e = arr[i];
        if (e != 0 && e->isActive()) {
            arr[i]->kill();
        }
    }
}

extern "C" void fn_1_191AFC(Player* self) {
    killEffects(self->kartDriftEffects, 2, 4);
    killEffects(self->kartDriftEffects, 4, 6);
}

extern "C" void fn_1_191C24(Player* self) {
    updateOrFade(self, self->kartDriftEffects, 6, 8, &self->playerMat, &self->backWheelPos[0], 0);
    updateOrFade(self, self->kartDriftEffects, 8, 0xa, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_191D00(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 6, 8, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 8, 0xa, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_191D64(Player* self) {
    updateOrFade(self, self->kartDriftEffects, 0x16, 0x17, &self->playerMat, &self->backWheelPos[0], 0);
    updateOrFade(self, self->kartDriftEffects, 0x17, 0x18, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_191E40(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x16, 0x17, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x17, 0x18, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_191EA4(Player* self) {
    Effect** arr = self->kartDriftEffects;
    Effect* e1 = arr[0x58 / 4];
    if (e1 != 0 && e1->isActive()) {
        arr[0x58 / 4]->kill();
    }
    arr = self->kartDriftEffects;
    Effect* e2 = arr[0x5c / 4];
    if (e2 != 0 && e2->isActive()) {
        arr[0x5c / 4]->kill();
    }
}

static inline void createWheelRange(Effect** list, int begin, int end) {
    for (int i = begin; i < end; i++) {
        if (list[i] != 0) {
            list[i]->create();
        }
    }
}

static inline void killWheelRange(Effect** list, int begin, int end) {
    for (int i = begin; i < end; i++) {
        if (list[i] != 0 && list[i]->isActive()) {
            list[i]->kill();
        }
    }
}

extern "C" void fn_1_191F94(Player* self) {
    Effect** list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[0] != 0 || self->framesInAir[0] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, list, 0x18, 0x19, &self->playerMat, &self->backWheelPos[0], 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, list, 0x18, 0x19, &self->playerMat, &self->backWheelPos[0], 1);
    }
    list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, list, 0x19, 0x1a, &self->playerMat, &self->backWheelPos[1], 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, list, 0x19, 0x1a, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_192070(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x18, 0x19, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x19, 0x1a, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_1920D4(Player* self) {
    Effect** list = self->kartDriftEffects;
    if (list[0x18] != 0 && list[0x18]->isActive()) {
        list[0x18]->kill();
    }
    list = self->kartDriftEffects;
    if (list[0x19] != 0 && list[0x19]->isActive()) {
        list[0x19]->kill();
    }
}

extern "C" void fn_1_1921C4(Player* self, Effect** list, int begin, int end, int wheelIdx) {
    if (self->isBackWheelOnFloor[wheelIdx] != 0 || self->framesInAir[(u8)wheelIdx] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, list, begin, end, &self->playerMat, &self->backWheelPos[wheelIdx], 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, list, begin, end, &self->playerMat, &self->backWheelPos[wheelIdx], 1);
    }
}

extern "C" void fn_1_19221C(Player* self, Effect** list, int begin, int end, int wheelIdx) {
    EffectPlayer_followFadeEffectsByIdx(self, list, begin, end, &self->playerMat, &self->backWheelPos[wheelIdx], 1);
}

extern "C" void fn_1_192238(Player* self, Effect** list, int begin, int end) {
    killWheelRange(list, begin, end);
}

extern "C" void fn_1_1922EC(Player* self) {
    Effect** list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[0] != 0 || self->framesInAir[0] < self->unknown_0xAE0) {
        createWheelRange(list, 0xa, 0xd);
    }
    list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
        createWheelRange(list, 0xd, 0x10);
    }
}

extern "C" void fn_1_1923CC(Player* self) {
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 0xa, 0xd, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 0xd, 0x10, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_192430(Player* self) {
    killWheelRange(self->kartDriftEffects, 0xb, 0xd);
    killWheelRange(self->kartDriftEffects, 0xe, 0x10);
}

extern "C" void fn_1_192558(Player* self) {
    Effect** list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[0] != 0 || self->framesInAir[0] < self->unknown_0xAE0) {
        createWheelRange(list, 0x10, 0x13);
    }
    list = self->kartDriftEffects;
    if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
        createWheelRange(list, 0x13, 0x16);
    }
}

extern "C" void fn_1_192638(Player* self) {
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 0x10, 0x13, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_updateEffectsByIdx(self, self->kartDriftEffects, 0x13, 0x16, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_19269C(Player* self) {
    killWheelRange(self->kartDriftEffects, 0x11, 0x13);
    killWheelRange(self->kartDriftEffects, 0x14, 0x16);
}

extern "C" void fn_1_1927C4(Player* self, Effect** list, int begin, int end, int wheelIdx) {
    if (self->isBackWheelOnFloor[wheelIdx] != 0 || self->framesInAir[(u8)wheelIdx] < self->unknown_0xAE0) {
        createWheelRange(list, begin, end);
    }
}

extern "C" void fn_1_192860(Player* self, Effect** list, int begin, int end, int wheelIdx) {
    EffectPlayer_updateEffectsByIdx(self, list, begin, end, &self->playerMat, &self->backWheelPos[wheelIdx], 1);
}

extern "C" void fn_1_19287C(Player* self, Effect** list, int begin, int end) {
    killWheelRange(list, begin, end);
}

extern "C" void fn_1_192930(Player* self, int dir) {
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->bikeDriftEffects, 0, 1, 1);
    if (self->isAutomaticDrift != 0) {
        if (dir == -1) {
            Effect** list = self->bikeDriftEffects;
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, list, 0x1a, 0x1b, &self->playerMat, &self->backWheelPos[1], 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, list, 0x1a, 0x1b, &self->playerMat, &self->backWheelPos[1], 1);
            }
        } else if (dir == 1) {
            Effect** list = self->bikeDriftEffects;
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, list, 0x1b, 0x1c, &self->playerMat, &self->backWheelPos[1], 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, list, 0x1b, 0x1c, &self->playerMat, &self->backWheelPos[1], 1);
            }
        }
    }
}

extern "C" void fn_1_192A50(Player* self) {
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->bikeDriftEffects, 0, 1, 1);
    if (self->isAutomaticDrift != 0) {
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1a, 0x1b, &self->playerMat, &self->backWheelPos[1], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x1b, 0x1c, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_192AD8(Player* self) {
    EffectPlayer_createAndUpdateEffectsByIdxVelocity(self, self->bikeDriftEffects, 0x19, 0x1a, 1);
}

extern "C" void fn_1_192AEC(Player* self) {
    EffectPlayer_followFadeEffectsByIdxVelocity(self, self->bikeDriftEffects, 0x19, 0x1a, 1);
}

extern "C" void fn_1_192B00(Player* self) {
    Effect** list = self->bikeEffects;
    if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, list, 7, 8, &self->playerMat, &self->backWheelPos[1], 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, list, 7, 8, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_192B50(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 7, 8, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" __declspec(noinline) void fn_1_192B6C(Player* self, int dir, int a0, int a1, int b0, int b1, Vec3 position) {
    if (dir == -1) {
        if (self->isInsideDrift == 0) {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, a0, a1, &self->playerMat, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, a0, a1, &self->playerMat, &position, 1);
            }
        } else {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, a0, a1, &self->mat_0x818, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, a0, a1, &self->mat_0x818, &position, 1);
            }
        }
    } else if (dir == 1) {
        if (self->isInsideDrift == 0) {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, b0, b1, &self->playerMat, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, b0, b1, &self->playerMat, &position, 1);
            }
        } else {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, b0, b1, &self->mat_0x818, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, b0, b1, &self->mat_0x818, &position, 1);
            }
        }
    } else if (dir == 0) {
        if (self->isInsideDrift == 0) {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->playerMat, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->playerMat, &position, 1);
            }
        } else {
            if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
                EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->mat_0x818, &position, 1);
            } else {
                EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->mat_0x818, &position, 1);
            }
        }
    }
}

extern "C" void fn_1_192D84(Player* self, int dir) {
    fn_1_192B6C(self, dir, 1, 3, 3, 5, self->backWheelPos[1]);
}

extern "C" __declspec(noinline) void fn_1_192DD0(Player* self, int dir) {
    if (dir == -1) {
        if (self->isInsideDrift == 0) {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 1, 3, &self->playerMat, &self->backWheelPos[1], 1);
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 1, 3, &self->mat_0x818, &self->backWheelPos[1], 1);
        }
    } else if (dir == 1) {
        if (self->isInsideDrift == 0) {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 3, 5, &self->playerMat, &self->backWheelPos[1], 1);
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 3, 5, &self->mat_0x818, &self->backWheelPos[1], 1);
        }
    } else if (dir == 0) {
        if (self->isInsideDrift == 0) {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->playerMat, &self->backWheelPos[1], 1);
        } else {
            EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 5, 7, &self->mat_0x818, &self->backWheelPos[1], 1);
        }
    }
}

extern "C" void fn_1_192EB8(Player* self, int dir) {
    if (dir == -1) {
        if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
            createWheelRange(self->bikeDriftEffects, 7, 0xa);
        }
    } else if (dir == 1) {
        if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
            createWheelRange(self->bikeDriftEffects, 0xa, 0xd);
        }
    } else if (dir == 0) {
        if (self->isBackWheelOnFloor[1] != 0 || self->framesInAir[1] < self->unknown_0xAE0) {
            createWheelRange(self->bikeDriftEffects, 0xd, 0x10);
        }
    }
}

extern "C" void fn_1_193000(Player* self) {
    if (self->isInsideDrift == 0) {
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 7, 0xa, &self->playerMat, &self->backWheelPos[1], 1);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 0xa, 0xd, &self->playerMat, &self->backWheelPos[1], 1);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 0xd, 0x10, &self->playerMat, &self->backWheelPos[1], 1);
    } else {
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 7, 0xa, &self->mat_0x818, &self->backWheelPos[1], 1);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 0xa, 0xd, &self->mat_0x818, &self->backWheelPos[1], 1);
        EffectPlayer_updateEffectsByIdx(self, self->bikeDriftEffects, 0xd, 0x10, &self->mat_0x818, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_1930F0(Player* self) {
    killWheelRange(self->bikeDriftEffects, 8, 0xa);
    killWheelRange(self->bikeDriftEffects, 0xb, 0xd);
}

extern "C" void fn_1_193218(Player* self, int dir) {
    fn_1_192B6C(self, dir, 0x10, 0x11, 0x11, 0x12, self->backWheelPos[1]);
}

extern "C" void fn_1_193264(Player* self) {
    if (self->isInsideDrift == 0) {
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x10, 0x11, &self->playerMat, &self->backWheelPos[1], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x11, 0x12, &self->playerMat, &self->backWheelPos[1], 1);
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x10, 0x11, &self->mat_0x818, &self->backWheelPos[1], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x11, 0x12, &self->mat_0x818, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_193314(Player* self) {
    Effect** list = self->bikeDriftEffects;
    if (list[0x10] != 0 && list[0x10]->isActive()) {
        list[0x10]->kill();
    }
    list = self->bikeDriftEffects;
    if (list[0x11] != 0 && list[0x11]->isActive()) {
        list[0x11]->kill();
    }
}

extern "C" float lbl_1_data_F300;
#define FADE_EFF2D8(self, begin, end) \
    for (int i = (begin); i < (end); i++) { \
        if (self->rk_raceEffects[58 + i] != 0 && self->rk_raceEffects[58 + i]->isActive() && self->bool_0x848[i % 4] != 0) { \
            self->rk_raceEffects[58 + i]->kill(); \
        } \
    }

#define START_EFF2D8(self, begin, end) \
    for (int i = (begin); i < (end); i++) { \
        if (self->rk_raceEffects[58 + i] != 0 && self->bool_0x848[i % 4] != 0 && self->unknown_0x96D[i % 4] == 0) { \
            self->rk_raceEffects[58 + i]->create(); \
        } \
    }

#define UPDATE_EFF2D8(self, begin, end) \
    for (int i = (begin); i < (end); i++) { \
        if (self->rk_raceEffects[58 + i] != 0 && self->rk_raceEffects[58 + i]->isActive()) { \
            int w = i % 4; \
            if (self->bool_0x848[w] != 0 && self->unknown_0x96D[w] == 0) { \
                self->rk_raceEffects[58 + i]->setMatrix(&self->boostMat[w]); \
                self->rk_raceEffects[58 + i]->update(); \
            } \
        } \
    }

static inline void killBoostRange(Player* self, int begin, int end) {
    for (int i = begin; i < end; i++) {
        if (self->rk_raceEffects[58 + i] != 0 && self->rk_raceEffects[58 + i]->isActive() && self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->kill();
        }
    }
}

static inline void createBoostRange(Player* self, int begin, int end) {
    for (int i = begin; i < end; i++) {
        if (self->rk_raceEffects[58 + i] != 0 && self->bool_0x848[i % 4] != 0 && self->unknown_0x96D[i % 4] == 0) {
            self->rk_raceEffects[58 + i]->create();
        }
    }
}

static inline float clampSpeed(float spd, float lo, float hi) {
    if (spd >= hi) return hi;
    if (spd <= lo) return lo;
    return spd;
}

static inline float lerpUp(float x, float m, float a, float b) {
    return a + x * ((b - a) / m);
}

static inline float lerpDown(float x, float m, float b, float a) {
    return a - x * ((a - b) / m);
}

extern "C" void fn_1_193404(Player* self, int dir) {
    Vec3 tmp;
    tmp.set(self->playerPosition.x, self->backWheelPos[1].y, self->playerPosition.z);
    fn_1_192B6C(self, dir, 0x13, 0x14, 0x12, 0x13, tmp);
}

extern "C" void fn_1_193468(Player* self) {
    Vec3 position;
    position.set(self->playerPosition.x, self->backWheelPos[1].y, self->playerPosition.z);
    position.isZero();
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x12, 0x13, &self->mat_0x818, &self->backWheelPos[1], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x13, 0x14, &self->mat_0x818, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_1934E4(Player* self, int dir) {
    fn_1_192B6C(self, dir, 0x15, 0x16, 0x14, 0x15, self->backWheelPos[1]);
}

extern "C" void fn_1_193530(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x14, 0x15, &self->mat_0x818, &self->backWheelPos[1], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x15, 0x16, &self->mat_0x818, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_193594(Player* self) {
    if ((self->unknown_0x25 != 0 && self->unknown_0x27 == 0) || self->unknown_0x28 != 0 || self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0) {
        return;
    }
    killBoostRange(self, 8, 12);
    createBoostRange(self, 8, 12);
}

extern "C" void fn_1_193710(Player* self, u16 val) {
    if ((self->unknown_0x25 != 0 && self->unknown_0x27 == 0) || self->unknown_0x28 != 0 || self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0) {
        return;
    }
    killBoostRange(self, 12, 16);
    for (int i = 0; i < 4; i++) {
        if (self->rk_raceEffects[58 + i] != 0 && self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->kill();
        }
    }
    killBoostRange(self, 4, 8);
    createBoostRange(self, 12, 16);
    self->boostDuration = val;
    self->frameTimer2 = 0;
}

extern "C" void fn_1_193994(Player* self) {
    float clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    float v29 = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9B0[1], self->float_0x9B0[0]);
    float v31 = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9B0[3], self->float_0x9B0[2]);
    float v30 = lerpDown(clamped, self->softSpeedLimitOr50, (float)((u8*)&self->float_0x9B0[4])[1], (float)((u8*)&self->float_0x9B0[4])[0]);
    if (self->has3OrMoreScreens != 0) {
        v29 *= lbl_1_data_F300;
    }

    for (int i = 0; i < 4; i++) {
        if (self->bool_0x848[i] != 0 && self->unknown_0x96D[i] == 0 && self->rk_raceEffects[58 + i] != 0) {
            self->rk_raceEffects[58 + i]->create();
            self->rk_raceEffects[58 + i]->setMatrix(&self->boostMat[i]);
            if (self->unknown_0xAB4[0] == 0) {
                self->rk_raceEffects[58 + i]->setEmitRatio(v29);
            }
            if (self->unknown_0xAB4[1] == 0) {
                self->rk_raceEffects[58 + i]->setLife((u16)v31);
            }
            if (self->unknown_0xAB4[2] == 0) {
                self->rk_raceEffects[58 + i]->setColor(0xff, 0xff, 0xff, (u8)v30);
            }
            self->rk_raceEffects[58 + i]->update();
        }
    }
}

extern "C" void fn_1_193BDC(Player* self) {
    for (int i = 0; i < 4; i++) {
        if (self->rk_raceEffects[58 + i] != 0 && self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->fade();
        }
    }
}

extern "C" void fn_1_193C6C(Player* self) {
    for (int i = 0; i < 4; i++) {
        if (self->rk_raceEffects[58 + i] != 0 && self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->kill();
        }
    }
}

extern "C" void fn_1_193CFC(Player* self) {
    START_EFF2D8(self, 4, 8);
}

extern "C" void fn_1_193D98(Player* self) {
    UPDATE_EFF2D8(self, 4, 8);
}

extern "C" void fn_1_193E94(Player* self) {
    FADE_EFF2D8(self, 4, 8);
}

extern "C" void fn_1_193F64(Player* self) {
    START_EFF2D8(self, 8, 12);
}

extern "C" void fn_1_194000(Player* self) {
    UPDATE_EFF2D8(self, 8, 12);
}

extern "C" void fn_1_1940FC(Player* self) {
    FADE_EFF2D8(self, 8, 12);
}

extern "C" void fn_1_1941CC(Player* self) {
    START_EFF2D8(self, 12, 16);
}

static inline int tryCreateScaledEffect(Player* self, Effect* eff) {
    if (eff == 0) {
        return 0;
    }
    int ok = eff->create();
    if (self->unknown_0xB0 != 0) {
        eff->setScale(&self->playerScale);
    }
    return ok;
}

static inline void updateKartWheelEffect(Player* self, int idx) {
    Effect* eff = self->kartEffects[idx];
    if (eff != 0 && eff->isActive()) {
        eff->setPosition(&self->playerPosition);
        eff->update();
    }
}

static inline void updateBikeWheelEffect(Player* self, int idx) {
    Vec3 half, sum;
    VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
    VectorOutput::Vec3_scale(&half, &sum, 0.5f);
    Effect* eff = self->bikeEffects[idx];
    if (eff != 0 && eff->isActive()) {
        eff->setPosition(&half);
        eff->update();
    }
}

extern "C" void fn_1_194268(Player* self) {
    for (int i = 12; i < 16; i++) {
        Effect* eff = self->rk_raceEffects[58 + i];
        if (eff != 0 && eff->isActive() && self->bool_0x848[i % 4] != 0 && self->unknown_0x96D[i % 4] == 0) {
            self->rk_raceEffects[58 + i]->setMatrix(&self->boostMat[i % 4]);
            self->rk_raceEffects[58 + i]->update();
        }
    }
}

extern "C" void fn_1_194364(Player* self) {
    for (int i = 12; i < 16; i++) {
        Effect* eff = self->rk_raceEffects[58 + i];
        if (eff != 0 && eff->isActive() && self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->kill();
        }
    }
}

extern "C" void fn_1_194434(Player* self) {
    for (int i = 12; i < 16; i++) {
        if (self->bool_0x848[i % 4] != 0) {
            self->rk_raceEffects[58 + i]->followFade();
        }
    }
}

extern "C" void fn_1_1944BC(Player* self) {
    if (tryCreateScaledEffect(self, self->kartEffects[0]) != 0) {
        self->kartEffects[0]->setMatrix(&self->unknown_0x74C);
    }
}

extern "C" void fn_1_19456C(Player* self) {
    updateKartWheelEffect(self, 0);
}

extern "C" void fn_1_194614(Player* self) {
    if (tryCreateScaledEffect(self, self->kartEffects[1]) != 0) {
        self->kartEffects[1]->setMatrix(&self->unknown_0x74C);
    }
}

extern "C" void fn_1_1946C4(Player* self) {
    updateKartWheelEffect(self, 1);
}

extern "C" void fn_1_19476C(Player* self) {
    Effect* eff = self->rk_raceEffects[23];
    if (eff != 0) {
        eff->create();
        if (self->unknown_0xB0 != 0) {
            eff->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_1947E0(Player* self) {
    Effect* eff = self->rk_raceEffects[23];
    if (eff != 0 && eff->isActive()) {
        eff->setPosition(&self->playerPosition);
        eff->update();
    }
}

extern "C" void fn_1_194884(Player* self) {
    if (tryCreateScaledEffect(self, self->bikeEffects[0]) != 0) {
        self->bikeEffects[0]->setMatrix(&self->unknown_0x74C);
    }
}

extern "C" void fn_1_194934(Player* self) {
    updateBikeWheelEffect(self, 0);
}

extern "C" void fn_1_1949F8(Player* self) {
    if (tryCreateScaledEffect(self, self->bikeEffects[3]) != 0) {
        self->bikeEffects[3]->setMatrix(&self->unknown_0x74C);
    }
}

extern "C" void fn_1_194AA8(Player* self) {
    updateBikeWheelEffect(self, 3);
}

extern "C" void fn_1_194B6C(Player* self) {
    if (tryCreateScaledEffect(self, self->bikeEffects[1]) != 0) {
        self->bikeEffects[1]->setMatrix(&self->unknown_0x74C);
    }
}

extern "C" void fn_1_194C1C(Player* self) {
    updateBikeWheelEffect(self, 1);
}

extern "C" void fn_1_194CE0(Player* self) {
    if (tryCreateScaledEffect(self, self->bikeEffects[2]) != 0) {
        self->bikeEffects[2]->setMatrix(&self->unknown_0x74C);
    }
}

struct Camera {
    virtual const Mtx34f* getViewMtx(); // 0x08
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual Vec3 getPos();            // 0x20
};

struct CameraHolder {
    u8 pad00[0x6c];
    Camera* cam;
};

struct CameraMgr {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    s32 count;          // 0x04
    CameraHolder** arr; // 0x08

    CameraHolder* getHolder(s32 idx) {
        bool ok = (idx >= 0 && idx < count);
        if (!ok) {
            v18();
        }
        return arr[idx];
    }
};

struct KartSnd {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
    virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
    virtual void vd8(); virtual void vdc(); virtual void playSndE0(int, float); virtual void playSndE4(int, float);
    virtual void playSound(s32, f32);
};

extern "C" {
extern CameraMgr lbl_1_bss_4188;
namespace VectorOutput { void VEC3_fromNeg(Vec3*, const Vec3*); }
void VEC3_fromCross(Vec3*, const Vec3*, const Vec3*);
void BaseCamera_getLookVector(Vec3*, Camera*);
void inverseTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(const Mtx34f*, Mtx34f*);
void setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(Mtx34f*, const Vec3*, f32);

void fn_1_1959D8(Vec3*, const Mtx34f*, u32);
}
namespace VectorOutput {
extern "C" void VEC3_sub(Vec3*, const Vec3*, const Vec3*);
extern "C" void getColumn__5FieldFRCQ23EGG9Matrix34fi(Vec3*, const Mtx34f*, int);
}
extern "C" void fn_1_194D90(Player* self) {
    Vec3 sum;
    Vec3 mid;
    VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
    VectorOutput::Vec3_scale(&mid, &sum, 0.5f);
    Effect* e = self->bikeEffects[2];
    if (e && e->isActive()) {
        e->setPosition(&mid);
        e->update();
    }
}

extern "C" void fn_1_194E54(Player* self) {
    Effect* e = self->rk_raceEffects[37];
    if (e && e->isActive()) {
        e->kill();
    }
    e = self->rk_raceEffects[37];
    if (e) {
        e->create();
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_194F24(Player* self) {
    Effect* e = self->rk_raceEffects[37];
    if (e && e->isActive()) {
        e->setPosition(&self->playerPosition);
        e->update();
    }
}

extern "C" void fn_1_194FC8(Player* self) {
    LocalMtx34f local;
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOff;
    Vec3 pos;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOff);
    local.matrix = self->playerMat;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &worldOff);
    local.matrix.setTranslation(pos);
    Effect* e = self->rk_raceEffects[38];
    if (e) {
        e->create();
        e->setMatrix(&local.matrix);
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
        e->update();
    }
}

extern "C" void fn_1_19511C(Player* self) {
    LocalMtx34f local;
    Vec3 offset;
    offset.set(ZERO, -self->initialYPos, ZERO);
    Vec3 worldOff;
    Vec3 pos;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &worldOff);
    local.matrix = self->playerMat;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &worldOff);
    local.matrix.setTranslation(pos);
    Effect* e = self->rk_raceEffects[38];
    if (e && e->isActive()) {
        e->followFade();
        e->setMatrix(&local.matrix);
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
        e->update();
    }
}

extern "C" void fn_1_1952AC(Player* self, u8 alpha) {
    LocalMtx34f local;
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 pos;
    Vec3 fwd;
    Vec3 right;
    Vec3 scaled;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    f32 dist = self->float_0x990;
    if (self->isInCannon != 0) {
        dist = 1300.0f;
    }
    VectorOutput::Vec3_scale(&scaled, &look, dist);
    VectorOutput::VEC3_sub(&pos, &camPos, &scaled);
    local.matrix = self->playerMat;
    if (self->hasTrickBoost != 0) {
        VectorOutput::VEC3_fromNeg(&fwd, &look);
        fwd.y = ZERO;
        normalise2__Q23EGG8Vector3fFv(&fwd);
        VEC3_fromCross(&right, &RKSystem_ey, &fwd);
        local.matrix.setAxes(fwd, RKSystem_ey, right);
    }
    local.matrix.setTranslation(pos);
    self->rk_raceEffects[44]->create();
    self->rk_raceEffects[44]->setMatrix(&local.matrix);
    if (alpha != 0) {
        self->rk_raceEffects[44]->setColor(0xff, 0xff, 0xff, alpha);
    }
    if (self->unknown_0xF6 != 0 || self->unknown_0xFA == 0) {
        self->rk_raceEffects[44]->setDisableDraw(1);
    }
    self->rk_raceEffects[44]->update();
    if (self->unknown_0xC0 != 0 && self->unknown_0xC1 == 0) {
        self->rk_raceEffects[44]->setDisableDraw(1);
        self->unknown_0xC1 = 1;
    }
}

extern "C" void fn_1_1955C8(Player* self) {
    if (self->rk_raceEffects[44]->isActive()) {
        self->rk_raceEffects[44]->kill();
        self->unknown_0xC1 = 0;
    }
}

extern "C" void fn_1_19564C(Player* self, u8 alpha) {
    Mtx34f finalMtx;
    Mtx34f viewMtx;
    Mtx34f invMtx;
    Mtx34f rotMtx;
    Vec3 pos;
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 axis;
    Vec3 scaled;
    Vec3 subRes;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    viewMtx = *lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getViewMtx();
    inverseTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(&viewMtx, &invMtx);
    invMtx.setTranslation(lbl_802A4100);
    fn_1_1959D8(&axis, &invMtx, 1);
    normalise2__Q23EGG8Vector3fFv(&axis);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&rotMtx, &axis, 3.1415927f);
    rotMtx.setTranslation(lbl_802A4100);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&invMtx, &rotMtx, &finalMtx);
    f32 dist = self->float_0x990;
    if (self->isInCannon != 0) {
        dist = 1300.0f;
    }
    VectorOutput::Vec3_scale(&scaled, &look, dist);
    VectorOutput::VEC3_sub(&subRes, &camPos, &scaled);
    pos.x = subRes.x;
    pos.y = subRes.y;
    pos.z = subRes.z;
    self->rk_raceEffects[45]->create();
    self->rk_raceEffects[45]->setMatrix(&self->playerMat);
    self->rk_raceEffects[45]->setPosition(&pos);
    if (alpha != 0) {
        self->rk_raceEffects[45]->setColor(0xff, 0xff, 0xff, alpha);
    }
    if (self->unknown_0xF6 != 0 || self->unknown_0xFA == 0) {
        self->rk_raceEffects[45]->setDisableDraw(1);
    }
    self->rk_raceEffects[45]->update();
    if (self->unknown_0xC0 != 0 && self->unknown_0xC2 == 0) {
        self->rk_raceEffects[45]->setDisableDraw(1);
        self->unknown_0xC2 = 1;
    }
}

extern "C" __declspec(noinline) void fn_1_1959D8(Vec3* dst, const Mtx34f* mtx, u32 row) {
    f32 x = mtx->m[row][0];
    f32 y = mtx->m[row][1];
    f32 z = mtx->m[row][2];
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

extern "C" void fn_1_1959FC(Player* self) {
    if (self->rk_raceEffects[45]->isActive()) {
        self->rk_raceEffects[45]->kill();
        self->unknown_0xC2 = 0;
    }
}

extern "C" void fn_1_195A80(Player* self, int useCustomColor, u8 alpha) {
    LocalMtx34f local;
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 pos;
    Vec3 up;
    Vec3 fwd;
    Vec3 right;
    Vec3 scaled;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    f32 dist = self->float_0x990;
    if (self->isInCannon != 0) {
        dist = 1300.0f;
    }
    VectorOutput::Vec3_scale(&scaled, &look, dist);
    VectorOutput::VEC3_sub(&pos, &camPos, &scaled);
    local.matrix = self->playerMat;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&up, &self->playerMat, 0);
    VectorOutput::VEC3_fromNeg(&fwd, &look);
    fwd.y = ZERO;
    normalise2__Q23EGG8Vector3fFv(&fwd);
    VEC3_fromCross(&right, &fwd, &up);
    local.matrix.setAxes(fwd, right, up);
    local.matrix.setTranslation(pos);
    self->rk_raceEffects[46]->create();
    self->rk_raceEffects[46]->setMatrix(&local.matrix);
    if (useCustomColor) {
        self->rk_raceEffects[46]->setEmitRatio(self->float_0x9F0[21]);
    }
    if (useCustomColor) {
        self->rk_raceEffects[46]->setColor(0xff, 0xff, 0xff, self->unknown_0xA4C);
    }
    if (alpha != 0) {
        self->rk_raceEffects[46]->setColor(0xff, 0xff, 0xff, alpha);
    }
    if (self->unknown_0xF6 != 0 || self->unknown_0xFA == 0) {
        self->rk_raceEffects[46]->setDisableDraw(1);
    }
    self->rk_raceEffects[46]->update();
    if (self->unknown_0xC0 != 0 && self->unknown_0xC3 == 0) {
        self->rk_raceEffects[46]->setDisableDraw(1);
        self->unknown_0xC3 = 1;
    }
    ((KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSound(0x1a6, ZERO);
}

extern "C" void fn_1_195DFC(Player* self) {
    if (self->rk_raceEffects[46]->isActive()) {
        self->rk_raceEffects[46]->kill();
        self->unknown_0xC3 = 0;
    }
}

extern "C" __declspec(noinline) void fn_1_195E80(Player* self) {
    if (self->isLocal != 0) {
        const Vec3& v = Vec3_div(&self->hitboxPosition, (f32)self->unknown_0x7B0);
        fn_1_196238(self, &v);
    }
}

extern "C" __declspec(noinline) Vec3 Vec3_div(const Vec3* src, f32 scalar) {
    f32 inv = ONE / scalar;
    return Vec3(src->x * inv, src->y * inv, src->z * inv);
}

extern "C" void fn_1_195F24(Player* self, const Vec3* arg1) {
    if (self->isInPreRespawn != 0) return;
    if (self->isLocal == 0) return;
    if (self->framesSinceCollision[1] <= 0x1e) return;
    fn_1_196238(self, arg1);
    self->framesSinceCollision[1] = 0;
}

static inline float collisionRatio(float speed, float limit, float base, float span) {
    speed -= 30.0f;
    limit -= 30.0f;
    return base + speed * (span / limit);
}
extern "C" void fn_1_195F80(Player* self, const Vec3* arg1) {
    if (self->isInPreRespawn != 0) return;
    if (self->isLocal == 0) return;
    if (self->framesSinceCollision[1] <= 0x1e) return;
    if (!(self->speedNorm > 30.0f)) return;
    fn_1_196238(self, arg1);
    if (self->isOverZipper == 0) {
        fn_1_81498(self->kartPlayer);
    }
    self->framesSinceCollision[1] = 0;
    f32 c = clampSpeed(self->speedNorm, 30.0f, self->softSpeedLimitOr50);
    fn_1_80068(self->kartPlayer, 1, 1, collisionRatio(c, self->softSpeedLimitOr50, 0.5f, ONE));
}

extern "C" {
extern void* spInstance__Q24Kart17KartObjectManager;
KartPlayer* getObject__Q24Kart17KartObjectManagerFl(void*, long);
float getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(KartPlayer*);
void AudioKartActor_playOtherKartCollisionSound(void*);
void AudioKartActor_playBushCollisionSound(void*);
void createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const char*, const Vec3*, const Vec3*);
void createEffect__7ObjectsFPCcRCQ23EGG8Vector3f(const char*, const Vec3*);
}
static inline void startSpinEffect(Player* self, int index, u8& flag) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[index];
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
    flag = 1;
}
extern "C" void fn_1_196074(Player* self, const Vec3* vel, long playerIdx) {
    if (self->isInPreRespawn == 0 && self->isLocal != 0) {
        bool hit = true;
        if (self->speedNorm > 30.0f) {
        } else {
            KartPlayer* obj = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, playerIdx);
            Vec3* sp = playerPointers_getSpeed(obj);
            f32 len = EGG::Math<f32>::sqrt(sp->z * sp->z + (sp->x * sp->x + sp->y * sp->y));
            if (!(len > 30.0f)) {
                hit = false;
            }
        }

        bool ready = (self->framesSinceCollision[4] > 10);
        if (hit && ready) {
            if (self->rk_raceEffects[43] != 0) {
                if (self->rk_raceEffects[43]->isActive()) {
                    self->rk_raceEffects[43]->kill();
                }
                self->rk_raceEffects[43]->create();
                self->rk_raceEffects[43]->setPosition(vel);
                if (self->unknown_0xB0 != 0) {
                    self->rk_raceEffects[43]->setScale(&self->playerScale);
                }
                self->rk_raceEffects[43]->update();
                AudioKartActor_playOtherKartCollisionSound(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer));
                self->framesSinceCollision[4] = 0;
            }
            self->framesSinceCollision[2] = 0;
        }
        self->unknown_0xB8 = playerIdx;
    }
}

extern "C" void fn_1_196238(Player* self, const Vec3* arg) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isLocal == 0) return;
    if (self->isHumanPlayer != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_hitA", arg, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_hitA", arg);
        }
        return;
    }
    if (self->isLocalAndHas2Screens != 0 || self->isLocalAndHas3OrMoreScreens != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_hitAS", arg, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_hitAS", arg);
        }
    }
}

extern "C" void EffectPlayer_onBushCollision(Player* self) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isLocal == 0) return;
    if (self->framesSinceCollision[3] <= 30) return;
    if (!(getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 0.5f)) return;

    LocalMtx34f mtxu;
    Mtx34f& mtx = mtxu.matrix;
    Vec3 dir = self->speed;
    normalise2__Q23EGG8Vector3fFv(&dir);
    makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(&dir, &mtx);
    mtx.m[0][3] = self->playerPosition.x;
    mtx.m[1][3] = self->playerPosition.y;
    mtx.m[2][3] = self->playerPosition.z;

    self->rk_raceEffects[40]->create();
    self->rk_raceEffects[40]->setMatrix(&mtx);
    if (self->unknown_0xB0 != 0) {
        self->rk_raceEffects[40]->setScale(&self->playerScale);
    }
    self->framesSinceCollision[3] = 0;
    if (self->isOverZipper == 0) {
        fn_1_81498(self->kartPlayer);
    }
    AudioKartActor_playBushCollisionSound(kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer));
}

extern "C" void fn_1_196430(Player* self) {
    self->rk_raceEffects[40]->update();
}

extern "C" void EffectPlayer_createSpinEffect(Player* self, int type, int side) {
    if (type == 1) {
        if (side != 0) {
            startSpinEffect(self, 28, self->unknown_0x94);
        } else {
            startSpinEffect(self, 30, self->unknown_0x94);
        }
    } else {
        if (side != 0) {
            startSpinEffect(self, 29, self->unknown_0x93);
        } else {
            startSpinEffect(self, 31, self->unknown_0x93);
        }
    }
}

extern "C" void fn_1_196678(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[28];
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
    self->unknown_0x94 = 1;
}

extern "C" void fn_1_196724(Player* self) {
    if (self->unknown_0x4C < 0x46 || self->unknown_0x50 < 0x46 || self->rk_raceEffects[18]->isActive()) {
        killIfActive(self->rk_raceEffects[28]);
    } else {
        updateAt(self->rk_raceEffects[28], &self->playerMat);
    }
}

extern "C" void fn_1_196880(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[30];
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
    self->unknown_0x94 = 1;
}

extern "C" void fn_1_19692C(Player* self) {
    if (self->unknown_0x4C < 0x46 || self->unknown_0x50 < 0x46 || self->rk_raceEffects[18]->isActive()) {
        killIfActive(self->rk_raceEffects[30]);
    } else {
        updateAt(self->rk_raceEffects[30], &self->playerMat);
    }
}

extern "C" void fn_1_196A88(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[29];
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
    self->unknown_0x93 = 1;
}

extern "C" void fn_1_196B34(Player* self) {
    if (self->unknown_0x4C < 0x46 || self->unknown_0x50 < 0x46 || self->rk_raceEffects[18]->isActive()) {
        killIfActive(self->rk_raceEffects[29]);
    } else {
        updateAt(self->rk_raceEffects[29], &self->playerMat);
    }
}

extern "C" void fn_1_196C90(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[31];
    if (effect) {
        effect->create();
        if (self->unknown_0xB0) effect->setScale(&self->playerScale);
    }
    self->unknown_0x93 = 1;
}

extern "C" void fn_1_196D3C(Player* self) {
    if (self->unknown_0x4C < 0x46 || self->unknown_0x50 < 0x46 || self->rk_raceEffects[18]->isActive()) {
        killIfActive(self->rk_raceEffects[31]);
    } else {
        updateAt(self->rk_raceEffects[31], &self->playerMat);
    }
}

extern "C" void fn_1_196E98(Player* self) {
    Effect* eff = self->rk_raceEffects[34];
    if (eff != 0) {
        eff->create();
        if (self->unknown_0xB0 != 0) {
            eff->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_196F0C(Player* self) {
    Effect* eff = self->rk_raceEffects[34];
    if (eff != 0 && eff->isActive()) {
        eff->setPosition(&self->playerPosition);
        eff->update();
    }
}

extern "C" void fn_1_196FB0(Player* self) {
    Effect* e = self->rk_raceEffects[33];
    if (e) {
        e->create();
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_197024(Player* self) {
    Effect* e = self->rk_raceEffects[33];
    if (e && e->isActive()) {
        e->setPosition(&self->playerPosition);
        e->update();
    }
}

extern "C" void fn_1_1970C8(Player* self) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isGhost != 0) {
        return;
    }
    Effect* e = self->rk_raceEffects[0];
    if (e) {
        e->create();
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
    }
    self->unknown_0x92 = 1;
}

extern "C" void fn_1_197174(Player* self) {
    Effect* e = self->rk_raceEffects[0];
    if (e && e->isActive()) {
        e->setMatrix(&self->playerMat);
        e->update();
    }
}

extern "C" void fn_1_197218(Player* self) {
    Effect* e = self->rk_raceEffects[32];
    if (e) {
        e->create();
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_19728C(Player* self) {
    Effect* e = self->rk_raceEffects[32];
    if (e && e->isActive()) {
        e->setPosition(&self->playerPosition);
        e->update();
    }
}

extern "C" void fn_1_197330(Player* self) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isGhost != 0) {
        return;
    }
    if (self->rk_raceEffects[2]) {
        self->rk_raceEffects[2]->create();
    }
    if (self->rk_raceEffects[1] && self->rk_raceEffects[1]->isActive()) {
        self->rk_raceEffects[1]->fade();
    }
}

extern "C" void fn_1_197400(Player* self) {
    Effect* e = self->rk_raceEffects[2];
    if (e && e->isActive()) {
        e->setMatrix(&self->playerMat);
        e->update();
    }
}

extern "C" void fn_1_1974A4(Player* self, f32 y) {
    if (self->isLocal == 0 && self->hasMultipleScreens != 0) {
        return;
    }
    f32 b;
    f32 a;
    f32 clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    a = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9F0[18], self->float_0x9F0[17]);
    b = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9F0[20], self->float_0x9F0[19]);
    if (self->has3OrMoreScreens != 0) {
        a *= lbl_1_data_F300;
    }
    self->rk_raceEffects[1]->create();
    Vec3 pos;
    pos.set(self->playerPosition.x, y, self->playerPosition.z);
    self->rk_raceEffects[1]->setPosition(&pos);
    self->rk_raceEffects[1]->setEmitRatio(a);
    self->rk_raceEffects[1]->setLife((u16)b);
    self->rk_raceEffects[1]->setParticleScale(&self->unknown_0x738);
    self->rk_raceEffects[1]->update();
}

extern "C" void fn_1_197640(Player* self, f32 y) {
    Vec3 pos;
    pos.set(self->playerPosition.x, y, self->playerPosition.z);
    Effect* e = self->rk_raceEffects[1];
    if (e && e->isActive()) {
        e->followFade();
        e->setPosition(&pos);
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
        e->update();
    }
}

extern "C" void fn_1_197730(Player* self) {
    if (self->rk_raceEffects[1] && self->rk_raceEffects[1]->isActive()) {
        self->rk_raceEffects[1]->fade();
    }
}

extern "C" void fn_1_1977B4(Player* self) {
    Effect* e = self->rk_raceEffects[39];
    if (e) {
        e->create();
        e->setPosition(&self->playerPosition);
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
        e->update();
    }
}

extern "C" void fn_1_197854(Player* self) {
    if (self->rk_raceEffects[39] && self->rk_raceEffects[39]->isActive()) {
        self->rk_raceEffects[39]->fade();
    }
}

extern "C" void fn_1_1978D8(Player* self) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isLocal == 0) {
        return;
    }
    Effect* e = self->rk_raceEffects[36];
    if (e) {
        e->create();
        if (self->unknown_0xB0) {
            e->setScale(&self->playerScale);
        }
    }
}

extern "C" void fn_1_19797C(Player* self) {
    Effect* e = self->rk_raceEffects[36];
    if (e && e->isActive()) {
        e->setMatrix(&self->playerMat);
        e->update();
    }
}

extern "C" void fn_1_197A20(Player* self) {
    if (self->isBackWheelOnFloor[0]) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], 1);
        self->unknown_0xBA = 1;
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], 1);
    }
    if (self->isBackWheelOnFloor[1]) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], 1);
        self->unknown_0xBA = 1;
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

static inline void buildBrakeMtx(Mtx34f* out, const Mtx34f* src) {
    Vec3 c3, neg2, c2, c1, c0;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c0, src, 0);
    out->setAxis(0, c0);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c1, src, 1);
    out->setAxis(1, c1);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c2, src, 2);
    VectorOutput::VEC3_fromNeg(&neg2, &c2);
    out->setAxis(2, neg2);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c3, src, 3);
    out->setAxis(3, c3);
}

extern "C" void fn_1_197AF0(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1a, 0x1d, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_followFadeEffectsByIdx(self, self->kartDriftEffects, 0x1d, 0x20, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_197B54(Player* self) {
    if (self->isBackWheelOnFloor[1]) {
        EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], 1);
        self->unknown_0xBA = 1;
    } else {
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_197BCC(Player* self) {
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeDriftEffects, 0x16, 0x19, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_197BE8() {}

extern "C" void fn_1_197BEC(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) {
        return;
    }
    Effect* obj = self->rk_raceEffects[26];
    if (obj) {
        obj->create();
        if (self->unknown_0xB0) {
            obj->setScale(&self->playerScale);
        }
    }
    self->unknown_0x2C[0] = 1;
}

extern "C" void fn_1_197C98(Player* self) {
    Effect* obj = self->rk_raceEffects[26];
    if (obj && obj->isActive()) {
        obj->setMatrix(&self->playerMat);
        obj->update();
    }
}

extern "C" void fn_1_197D3C(Player* self) {
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], 1);
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_197DA0(Player* self) {
    if (!self->isBrakingAndBackwards) {
        EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 2, 5, &self->playerMat, &self->backWheelPos[0], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 5, 8, &self->playerMat, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_197E10(Player* self) {
    int i = 2;
    Effect** p = &self->kartEffects[2];
    for (; i < 8; i++, p++) {
        if (*p && (*p)->isActive()) {
            (*p)->kill();
        }
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createKartBrakeBackwardsEffects(Player* self) {
    Mtx34f m __attribute__((aligned(8)));
    buildBrakeMtx(&m, &self->playerMat);
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 2, 5, &m, &self->backWheelPos[0], 1);
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->kartEffects, 5, 8, &m, &self->backWheelPos[1], 1);
}

extern "C" __declspec(noinline) void EffectPlayer_killKartBrakeBackwardsEffects(Player* self) {
    if (!self->unknown_0x43) {
        Mtx34f m __attribute__((aligned(8)));
        buildBrakeMtx(&m, &self->playerMat);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 2, 5, &m, &self->backWheelPos[0], 1);
        EffectPlayer_followFadeEffectsByIdx(self, self->kartEffects, 5, 8, &m, &self->backWheelPos[1], 1);
    }
}

extern "C" void fn_1_1980E8(Player* self) {
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_198104(Player* self) {
    if (self->isBrakingAndBackwards) return;
    EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 4, 7, &self->playerMat, &self->backWheelPos[1], 1);
}

extern "C" void fn_1_198130(Player* self) {
    int i = 4;
    Effect** p = &self->bikeEffects[4];
    for (; i < 7; i++, p++) {
        if (*p && (*p)->isActive()) {
            (*p)->kill();
        }
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createBikeBrakeBackwardsEffects(Player* self) {
    Mtx34f m __attribute__((aligned(8)));
    buildBrakeMtx(&m, &self->playerMat);
    EffectPlayer_createAndUpdateEffectsByIdx(self, self->bikeEffects, 4, 7, &m, &self->backWheelPos[1], 1);
}

extern "C" __declspec(noinline) void EffectPlayer_killBikeBrakeBackwardsEffects(Player* self) {
    if (!self->unknown_0x43) {
        LocalMtx34f local;
        buildBrakeMtx(&local.matrix, &self->playerMat);
        EffectPlayer_followFadeEffectsByIdx(self, self->bikeEffects, 4, 7, &local.matrix, &self->backWheelPos[1], true);
    }
}

extern "C" void fn_1_1983C8(Player* self) {
    createAt(self->rk_raceEffects[3], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
}

extern "C" void fn_1_198468(Player* self) {
    fadeAt(self->rk_raceEffects[3], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
}

extern "C" void fn_1_198544(Player* self) {
    createAt(self->rk_raceEffects[4], &self->playerMat2, &self->playerScale, self->unknown_0xB0);
}

extern "C" void fn_1_1985E4(Player* self) {
    killIfActive(self->rk_raceEffects[4]);
}

extern "C" void fn_1_198664(Player* self, u8 alpha) {
    self->rk_raceEffects[4]->create();
    self->rk_raceEffects[4]->setMatrix(&self->playerMat2);
    self->rk_raceEffects[4]->setColor(255, 255, 255, alpha);
    if (self->unknown_0xB0) self->rk_raceEffects[4]->setScale(&self->playerScale);
    self->rk_raceEffects[4]->update();
}

extern "C" void* kartModel__Q24Kart15KartObjectProxyFv(KartPlayer*);
extern "C" int fn_1_2C34B4(void*, Mtx34f*);
static inline void getStarMatrix(Player* self, Mtx34f* matrix) {
    Vec3 origin, right, forward, up, modelRight, modelForward, modelUp;
    if (fn_1_2C34B4(kartModel__Q24Kart15KartObjectProxyFv(self->kartPlayer), matrix)) {
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelUp, &self->playerMat, 1);
        matrix->setAxis(0, modelUp);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelForward, &self->playerMat, 2);
        matrix->setAxis(1, modelForward);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelRight, &self->playerMat, 0);
        matrix->setAxis(2, modelRight);
    } else {
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&up, &self->playerMat, 1);
        matrix->setAxis(0, up);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&forward, &self->playerMat, 2);
        matrix->setAxis(1, forward);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&right, &self->playerMat, 0);
        matrix->setAxis(2, right);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&origin, &self->playerMat, 3);
        matrix->setTranslation(origin);
    }
}
extern "C" __declspec(noinline) void EffectPlayer_createStarEffect(Player* self) {
    LocalMtx34f local;
    getStarMatrix(self, &local.matrix);
    createAt(self->rk_raceEffects[5], &local.matrix, &self->playerScale, self->unknown_0xB0);
    self->unknown_0x9 = true;
}

extern "C" __declspec(noinline) void EffectPlayer_updateStarEffect(Player* self) {
    if (self->isLocal) {
        LocalMtx34f local;
        getStarMatrix(self, &local.matrix);
        fadeAt(self->rk_raceEffects[5], &local.matrix, &self->playerScale, self->unknown_0xB0);
    } else {
        killIfActive(self->rk_raceEffects[5]);
    }
}

extern "C" void EffectPlayer_createRKKiller(Player* self, const Mtx34f* matrix) {
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable) return;
    self->rk_raceEffects[6]->create();
    self->rk_raceEffects[6]->setMatrix(matrix);
    s16 current = self->unknown_0x994[4];
    if (current != -1) {
        s16 total = self->unknown_0x994[5];
        self->rk_raceEffects[6]->setEmitRatio(0.25f - (0.15f * current) / total);
    }
    self->rk_raceEffects[6]->update();
    self->unknown_0x9 = true;
    Vec3 position, origin;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&position, matrix, 3);
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&origin, &self->playerMat, 3);
    self->unknown_0xb4 = position.y - origin.y;
}

extern "C" void EffectPlayer_updateRKKiller(Player* self) {
    if (self->isLocal) {
        Effect* effect = self->rk_raceEffects[6];
        if (effect && effect->isActive()) {
            LocalMtx34f local;
            Mtx34f& m = local.matrix;
            Vec3 c2, c0, neg0, x, y, z;
            m = self->playerMat;
            VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c2, &self->playerMat, 2);
            m.setAxis(0, c2);
            VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&c0, &self->playerMat, 0);
            VectorOutput::VEC3_fromNeg(&neg0, &c0);
            m.setAxis(2, neg0);
            VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&x, &m, 3);
            VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&y, &m, 3);
            VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&z, &m, 3);
            m.setTranslation(Vec3(x.x, self->unknown_0xb4 + y.y, z.z));
            self->rk_raceEffects[6]->followFade();
            self->rk_raceEffects[6]->setMatrix(&m);
            self->rk_raceEffects[6]->update();
        }
    } else {
        killIfActive(self->rk_raceEffects[6]);
    }
}

extern "C" void fn_1_198EF0(Player* self) {
    Effect* effect = self->rk_raceEffects[8];
    if (effect) {
        effect->create();
        effect->setPosition(&self->playerPosition);
        effect->update();
    }
    self->unknown_0x9 = true;
}

extern "C" void fn_1_198F74(Player* self) {
    killIfActive(self->rk_raceEffects[8]);
}

extern "C" void fn_1_198FF4(Player* self) {
    Effect* effect = self->rk_raceEffects[9];
    if (effect) {
        effect->create();
        effect->setPosition(&self->playerPosition);
        effect->update();
    }
    self->unknown_0x9 = true;
}

extern "C" void fn_1_199078(Player* self) {
    if (self->isLocal) {
        Effect* effect = self->rk_raceEffects[9];
        if (effect && effect->isActive()) {
            effect->followFade();
            effect->setPosition(&self->playerPosition);
            effect->update();
        }
    } else {
        killIfActive(self->rk_raceEffects[9]);
    }
}

extern "C" void fn_1_19919C(Player* self) {
    createAt(self->rk_raceEffects[13], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
}

extern "C" void fn_1_19923C(Player* self) {
    fadeAt(self->rk_raceEffects[13], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
}

extern "C" __declspec(noinline) void fn_1_199318(Player* self) {
    LocalMtx34f local;
    getStarMatrix(self, &local.matrix);
    createAt(self->rk_raceEffects[10], &local.matrix, &self->playerScale, self->unknown_0xB0);
    self->unknown_0x9 = true;
    ((KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSound(0x117, ZERO);
}

extern "C" __declspec(noinline) void fn_1_199518(Player* self) {
    if (self->isLocal) {
        LocalMtx34f local;
        getStarMatrix(self, &local.matrix);
        fadeAt(self->rk_raceEffects[10], &local.matrix, &self->playerScale, self->unknown_0xB0);
    } else {
        killIfActive(self->rk_raceEffects[10]);
    }
}

extern "C" __declspec(noinline) void fn_1_199794(Player* self) {
    LocalMtx34f local;
    getStarMatrix(self, &local.matrix);
    createAt(self->rk_raceEffects[11], &local.matrix, &self->playerScale, self->unknown_0xB0);
    self->unknown_0x9 = true;
    ((KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSound(0x117, ZERO);
}

extern "C" __declspec(noinline) void fn_1_199994(Player* self) {
    if (self->isLocal) {
        LocalMtx34f local;
        getStarMatrix(self, &local.matrix);
        fadeAt(self->rk_raceEffects[11], &local.matrix, &self->playerScale, self->unknown_0xB0);
    } else {
        killIfActive(self->rk_raceEffects[11]);
    }
}

extern "C" __declspec(noinline) void fn_1_199C10(Player* self) {
    LocalMtx34f local;
    getStarMatrix(self, &local.matrix);
    updateAt(self->rk_raceEffects[12], &local.matrix, &self->playerScale, self->unknown_0xB0);
    self->unknown_0x9 = true;
}

extern "C" void fn_1_199E14(Player* self) {
    self->unknown_0x68 = 1;
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable || self->isInPreRespawn) return;
    tryCreateScaledEffect(self, self->rk_raceEffects[18]);
}

extern "C" void fn_1_199EC0(Player* self) {
    if (updateAt(self->rk_raceEffects[18], &self->playerMat)) self->unknown_0x9 = true;
}

extern "C" void fn_1_199F88(Player* self) {
    if (!self->rk_raceEffects[18]->isActive()) return;
    if (self->isLocal) {
        fadeAt(self->rk_raceEffects[18], &self->playerMat, &self->playerScale, self->unknown_0xB0);
    } else {
        killIfActive(self->rk_raceEffects[18]);
    }
    self->unknown_0x9 = true;
}

extern "C" void fn_1_19A118(Player* self) {
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable || self->isInPreRespawn) return;
    self->frameTimer3 = 0;
}

extern "C" void fn_1_19A154(Player* self) {
    if (self->automaticDisable || self->isInPreRespawn) return;
    self->frameTimer4 = 0;
}

extern "C" void EffectPlayer_updatePowEffect(Player* self) {
    bool trigger;
    if (self->isOverZipper != 0) {
        trigger = (self->frameTimer3 == 1);
    } else {
        trigger = (self->frameTimer3 == (self->playerId % 6) + 1);
    }
    self->frameTimer3++;
    if ((int)self->frameTimer3 > 0x2B2) {
        self->frameTimer3 = 0x2B2;
    }
    if (trigger && self->automaticDisable == 0) {
        tryCreateScaledEffect(self, self->rk_raceEffects[16]);
    }
    Vec3 local;
    local.y = -self->initialYPos;
    local.x = ZERO;
    local.z = ZERO;
    Vec3 offset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &local, &offset);
    LocalMtx34f mtxu;
    mtxu.matrix = self->playerMat;
    Vec3 pos;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &offset);
    mtxu.matrix.m[0][3] = pos.x;
    mtxu.matrix.m[1][3] = pos.y;
    mtxu.matrix.m[2][3] = pos.z;
    if (updateAt(self->rk_raceEffects[16], &mtxu.matrix)) {
        self->unknown_0x9 = 1;
        self->unknown_0xBB = 1;
    } else {
        self->unknown_0xBB = 0;
    }
}

extern "C" void EffectPlayer_updatePow1Effect(Player* self) {
    bool trigger = (self->frameTimer4 == self->playerId + 1);
    self->frameTimer4++;
    if ((int)self->frameTimer4 > 0x2B2) {
        self->frameTimer4 = 0x2B2;
    }
    if (trigger && self->automaticDisable == 0) {
        tryCreateScaledEffect(self, self->rk_raceEffects[17]);
    }
    Vec3 local;
    local.y = -self->initialYPos;
    local.x = ZERO;
    local.z = ZERO;
    Vec3 offset;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &local, &offset);
    LocalMtx34f mtxu;
    mtxu.matrix = self->playerMat;
    Vec3 pos;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &offset);
    mtxu.matrix.m[0][3] = pos.x;
    mtxu.matrix.m[1][3] = pos.y;
    mtxu.matrix.m[2][3] = pos.z;
    if (updateAt(self->rk_raceEffects[17], &mtxu.matrix)) {
        self->unknown_0x9 = 1;
    }
}

extern "C" void fn_1_19A5D4(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->automaticDisable) return;
    tryCreateScaledEffect(self, self->rk_raceEffects[19]);
}

extern "C" void fn_1_19A678(Player* self) {
    LocalMtx34f local;
    Vec3 offset(ZERO, -self->initialYPos, ZERO);
    Vec3 world;
    rotateVector__7ObjectsFRCQ23EGG9Matrix34fRCQ23EGG8Vector3fRQ23EGG8Vector3f(&self->playerMat, &offset, &world);
    local.matrix = self->playerMat;
    Vec3 position;
    VectorOutput::Vec3_add(&position, &self->playerPosition, &world);
    local.matrix.setTranslation(position);
    if (updateAt(self->rk_raceEffects[19], &local.matrix)) self->unknown_0x9 = true;
}

extern "C" void fn_1_19A7F4(Player* self) {
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[15];
    if (effect) effect->create();
}

extern "C" void fn_1_19A844(Player* self) {
    if (updateAt(self->rk_raceEffects[15], &self->playerMat, &self->playerScale, self->unknown_0xB0)) self->unknown_0x9 = true;
}

extern "C" void fn_1_19A930(Player* self) {
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable) return;
    if (!self->isDisabled[2]) tryCreateScaledEffect(self, self->rk_raceEffects[20]);
    Effect* effect = self->rk_raceEffects[22];
    if (!effect) return;
    if (effect->isActive()) self->rk_raceEffects[22]->kill();
    if (self->rk_raceEffects[22]) self->rk_raceEffects[22]->create();
}

static inline float clampPower(f32 v, f32 maxV) {
    if (v >= maxV) {
        return maxV;
    }
    if (v <= ZERO) {
        return ZERO;
    }
    return v;
}

static inline void updateBoxPower(Player* self) {
    if (self->rk_raceEffects[22]->isActive()) {
        float speed = clampPower(self->speedNorm, self->softSpeedLimitOr50);
        float power = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xAAC[1], self->float_0xAAC[0]);
        self->rk_raceEffects[22]->setPowerDirection(power);
        self->rk_raceEffects[22]->setMatrix(&self->playerMat);
        self->rk_raceEffects[22]->update();
        self->unknown_0x9 = true;
    }
}
extern "C" void fn_1_19AA4C(Player* self) {
    EffectPlayer_updateNiseBoxBiriEffect(self);
    updateBoxPower(self);
}

extern "C" __declspec(noinline) void EffectPlayer_updateNiseBoxBiriEffect(Player* self) {
    LocalMtx34f local;
    Vec3 modelUp, modelForward, modelRight, up, forward, right, origin;
    if (fn_1_2C34B4(kartModel__Q24Kart15KartObjectProxyFv(self->kartPlayer), &local.matrix)) {
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelUp, &self->playerMat, 1);
        local.matrix.setAxis(0, modelUp);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelForward, &self->playerMat, 2);
        local.matrix.setAxis(1, modelForward);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&modelRight, &self->playerMat, 0);
        local.matrix.setAxis(2, modelRight);
    } else {
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&up, &self->playerMat, 1);
        local.matrix.setAxis(0, up);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&forward, &self->playerMat, 2);
        local.matrix.setAxis(1, forward);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&right, &self->playerMat, 0);
        local.matrix.setAxis(2, right);
        VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&origin, &self->playerMat, 3);
        local.matrix.setTranslation(origin);
    }
    updateAt(self->rk_raceEffects[20], &local.matrix);
}

extern "C" void fn_1_19AD20(Player* self) {
    if (self->rk_raceEffects[22]->isActive()) {
        float speed = clampPower(self->speedNorm, self->softSpeedLimitOr50);
        float limit = self->softSpeedLimitOr50;
        float high = self->float_0xAAC[0];
        float low = self->float_0xAAC[1];
        float power = low + ((high - low) / limit) * speed;
        self->rk_raceEffects[22]->setPowerDirection(power);
        self->rk_raceEffects[22]->setMatrix(&self->playerMat);
        self->rk_raceEffects[22]->update();
        self->unknown_0x9 = true;
    }
}

extern "C" void fn_1_19AE20(Player* self) {
    if (sInstance__Q27Effects3Mgr->disabled || self->automaticDisable) return;
    Effect* effect = self->rk_raceEffects[21];
    if (!effect) return;
    if (effect->isActive()) self->rk_raceEffects[21]->kill();
    if (self->rk_raceEffects[21]) self->rk_raceEffects[21]->create();
}

extern "C" void fn_1_19AEE4(Player* self) {
    Effect* effect = self->rk_raceEffects[21];
    if (effect && effect->isActive()) {
        self->rk_raceEffects[21]->setPosition(&self->playerPosition);
        self->rk_raceEffects[21]->update();
        self->unknown_0x9 = true;
    }
}

extern "C" void fn_1_19AF88(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    if (!(getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 0.5f)) return;
    Effect* effect = self->rk_raceEffects[41];
    if (effect && !effect->isActive()) {
        tryCreateScaledEffect(self, self->rk_raceEffects[41]);
        ((KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSndE0(0x213, ZERO);
    }
}

extern "C" void fn_1_19B0B4(Player* self) {
    updateAt(self->rk_raceEffects[41], &self->playerPosition);
}

extern "C" void fn_1_19B158(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled || self->isGhost) return;
    Effect* effect = self->rk_raceEffects[42];
    if (!effect) return;
    if (effect->isActive()) self->rk_raceEffects[42]->kill();
    tryCreateScaledEffect(self, self->rk_raceEffects[42]);
}

extern "C" void fn_1_19B258(Player* self) {
    updateAt(self->rk_raceEffects[42], &self->playerPosition);
}

struct CollisionEntry { u8 pad00[4]; u16 flags; };
extern "C" CollisionEntry* closestCollisionEntry__5Field;
extern "C" void EffectPlayer_createPochaEffect(Player*, float);
extern "C" void fn_1_19B988(Player*, int);
extern "C" void fn_1_19B2FC(Player* self, u32 r4, s32 r5) {
    if (r5 != 0) {
        return;
    }
    if ((!self->hasPocha && !self->hasPochaYogan && !self->hasEntry) || self->isGhost) return;
    s32 kind = (closestCollisionEntry__5Field->flags >> 5) & 7;
    if (self->unknown_0x79 || self->unknown_0x7A || self->unknown_0x64 != -1) {
        return;
    }
    if (kind == 1) {
        self->unknown_0x79 = 1;
    } else if (kind == 2) {
        self->unknown_0x7A = 1;
    } else if (kind == 3) {
        self->unknown_0x79 = 1;
        self->unknown_0x7B = 1;
    }
    if (self->automaticDisable) {
        return;
    }
    if (kind == 1) {
        u32 var = (closestCollisionEntry__5Field->flags >> 8) & 7;
        if (self->hasPocha) {
            EffectPlayer_createPochaEffect(self, sInstance__Q27Effects3Mgr->waterY[var]);
        }
    } else if (kind == 2) {
        u32 var = (closestCollisionEntry__5Field->flags >> 8) & 7;
        fn_1_19B988(self, var);
    } else if (kind == 3) {
        u32 var = (closestCollisionEntry__5Field->flags >> 8) & 7;
        if (self->hasPocha) {
            EffectPlayer_createPochaEffect(self, sInstance__Q27Effects3Mgr->waterY[var]);
        }
    } else if (kind == 5) {
        Effect* obj = self->rk_raceEffects[14];
        if (obj && !obj->isActive()) {
            f32 y = self->playerPosition.y;
            self->unknown_0x64 = 0;
            self->unknown_0x70 = y;
        }
    }
}

// EffectPlayer_triggerPochaEffect (Effects::Player::TriggerPochaEffect)
extern "C" void EffectPlayer_triggerPochaEffect(Player* self) {

    if (self->unknown_0x78 || self->isGhost) return;
    if (self->automaticDisable) return;
    if (self->hasPocha) {
        self->unknown_0x79 = 1;
    } else if (self->hasPochaYogan) {
        self->unknown_0x7A = 1;
    } else if (self->hasPocha) {
        self->unknown_0x79 = 1;
    }
    s32 course = spInstance__Q26System10RaceConfig->course;
    if (course == 0xa) {
        u32 var = (closestCollisionEntry__5Field->flags >> 8) & 7;
        self->unknown_0x7C = (var == 5);
        if (!self->unknown_0x7C) {
            u32 v2 = (closestCollisionEntry__5Field->flags >> 8) & 7;
            if (self->hasPocha) {
                EffectPlayer_createPochaEffect(self, sInstance__Q27Effects3Mgr->waterY[v2]);
            }
        } else {
            u32 v2 = (closestCollisionEntry__5Field->flags >> 8) & 7;
            Vec3 p = self->playerPosition;
            p.y = sInstance__Q27Effects3Mgr->waterY[v2];
            if (self->unknown_0xB0) {
                createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaLeaf", &p, &self->playerScale);
            } else {
                createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaLeaf", &p);
            }
        }
    } else if (course == 0x26) {
        u32 var = (closestCollisionEntry__5Field->flags >> 8) & 7;
        self->unknown_0x7C = (var == 0);
        if (self->unknown_0x7C) {
            u32 v2 = (closestCollisionEntry__5Field->flags >> 8) & 7;
            Vec3 p = self->playerPosition;
            p.y = sInstance__Q27Effects3Mgr->waterY[v2];
            if (self->unknown_0xB0) {
                createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaLeafY", &p, &self->playerScale);
            } else {
                createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaLeafY", &p);
            }
        }
    } else {
        u32 v2 = (closestCollisionEntry__5Field->flags >> 8) & 7;
        if (self->hasPocha) {
            EffectPlayer_createPochaEffect(self, sInstance__Q27Effects3Mgr->waterY[v2]);
        }
    }
    self->unknown_0x78 = 1;
}

extern "C" void fn_1_19B740(Player* self, int index) {
    if (self->hasPocha) EffectPlayer_createPochaEffect(self, sInstance__Q27Effects3Mgr->waterY[index]);
}

extern "C" void fn_1_19B768(Player* self, float y) {
    if (self->unknown_0x79 || self->isGhost) return;
    self->unknown_0x79 = 1;
    if (self->speed.y > -30.0f) return;
    EffectPlayer_createPochaEffect(self, y);
}

extern "C" {
u8* KartObjectProxy_getCharacterActor(KartPlayer*);
void PSMTXCopy(const void*, Mtx34f*);
void PSMTXIdentity(Mtx34f*);
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, const Mtx34f*);
}
struct SplashModel : ModelDirector {
    virtual void v10();
    virtual void setScale(const Vec3*); // 0x14

    u8 pad04[0xC];
    void** obj0;    // 0x10
    void** objs[2]; // 0x14, 0x18

    void setMtx(const Mtx34f* mtx) {
        for (int i = 0; i < 2; i++) {
            void* o = *objs[i];
            if (o != 0) {
                SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(o, 0, mtx);
            }
        }
    }
};

static inline void applySplashMatrix(ModelDirector* const& model, const Vec3& position, const Vec3& scale) {
    model->setVisible(true);
    SplashModel* splash = (SplashModel*)model;
    LocalMtx34f local;
    void* object = *splash->obj0;
    if (object) PSMTXCopy((u8*)object + 0xc, &local.matrix);
    else PSMTXIdentity(&local.matrix);
    local.matrix.setTranslation(position);
    splash->setMtx(&local.matrix);
    ((SplashModel*)model)->setScale(&scale);
    prepareAllAnimations__13ModelDirectorFv(model);
}
extern "C" void EffectPlayer_createPochaEffect(Player* self, f32 y) {
    if (self->hasPocha == 0) return;
    Vec3 pos;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &self->speed);
    pos.y = y;
    if (self->isLocal != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaWater", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaWater", &pos);
        }
    } else if (self->has3OrMoreScreens == 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaWaterS", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaWaterS", &pos);
        }
    }
    applySplashMatrix(self->pochaModel, pos, self->playerScale);
    KartSnd* snd = (KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    snd->playSndE0(0x1A1, ZERO);
    u8* st = KartObjectProxy_getCharacterActor(self->kartPlayer);
    *(u8*)(st + 0x700) = 1;
}

extern "C" void fn_1_19B988(Player* self, int idx) {
    if (self->hasPochaYogan == 0) return;
    Vec3 pos;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &self->speed);
    pos.y = sInstance__Q27Effects3Mgr->waterY[idx];
    if (self->isLocal != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaYogan", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaYogan", &pos);
        }
    } else if (self->has3OrMoreScreens == 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaYoganS", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaYoganS", &pos);
        }
    }
    applySplashMatrix(self->pochaYoganModel, pos, self->playerScale);
    KartSnd* snd = (KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    snd->playSndE0(0x1A2, ZERO);
}

extern "C" void fn_1_19BB5C(Player* self) {
    tryCreateScaledEffect(self, self->rk_raceEffects[14]);
    ((KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer))->playSndE4(0x2f8, ZERO);
}

extern "C" void fn_1_19BBF4(Player* self) {
    if (self->unknown_0x64 < self->unknown_0x60) return;
    Vec3 rot;
    rot.x = 1.5707964f;
    rot.y = ZERO;
    rot.z = ZERO;
    LocalMtx34f mtxu;
    makeR__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&mtxu.matrix, &rot);
    mtxu.matrix.m[0][3] = self->playerPosition.x;
    mtxu.matrix.m[1][3] = self->playerPosition.y;
    mtxu.matrix.m[2][3] = self->playerPosition.z;
    if (updateAt(self->rk_raceEffects[14], &mtxu.matrix)) {
        self->unknown_0x9 = 1;
    }
}

extern "C" void fn_1_19BD0C(Player* self) {
    killIfActive(self->rk_raceEffects[14]);
}

extern "C" void fn_1_19BD8C(Player* self, int idx, int mode) {
    Vec3 pos = self->playerPosition;
    pos.y = sInstance__Q27Effects3Mgr->waterY[idx];
    if (mode != 0) {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaLeaf", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaLeaf", &pos);
        }
    } else {
        if (self->unknown_0xB0 != 0) {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_pochaLeafY", &pos, &self->playerScale);
        } else {
            createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_pochaLeafY", &pos);
        }
    }
}

extern "C" void fn_1_19BE5C(Player* self) {
    createAt(self->rk_raceEffects[24], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
    self->unknown_0x9 = true;
}

extern "C" void fn_1_19BF04(Player* self) {
    if (self->isLocal) {
        fadeAt(self->rk_raceEffects[24], &self->playerPosition, &self->playerScale, self->unknown_0xB0);
    } else {
        killIfActive(self->rk_raceEffects[24]);
    }
}

namespace Field {
struct ColInfo {
    Vec3 v0;      // 0x00
    Vec3 v1;      // 0x0C
    Vec3 v2;      // 0x18
    Vec3 floorNormal;   // 0x24
    u8 pad30[0x18];
    f32 floorDistance;      // 0x48
    u8 pad4C[0xC];
    u32 unk58;    // 0x58
    u8 pad5C[0x4];
};
}

extern "C" {
extern const Vec3 VEC_INFINITY;
extern u32* lbl_1_rodata_16FAC;
extern void* spInstance__Q25Field11CourseModel;
bool checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(void*, const Vec3&, const Vec3&, u32, Field::ColInfo*, u32*, float, u32);
namespace VectorOutput { void Vec3_fromScale(Vec3*, const Vec3*, float); }
}
extern "C" void fn_1_19C04C(Player* self, const Vec3* pos) {

    if (sInstance__Q27Effects3Mgr->disabled != 0 || self->automaticDisable != 0 || self->isGhost != 0 || self->hasPocha == 0 || self->unknown_0x7B != 0 || self->unknown_0x7C != 0) return;
    f32 radius = 200.0f;
    f32 z = ZERO;
    Field::ColInfo col;
    col.v0.x = z; col.v0.y = z; col.v0.z = z;
    col.v1.x = z; col.v1.y = z; col.v1.z = z;
    col.unk58 = 0;
    if (!checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(spInstance__Q25Field11CourseModel, *pos, VEC_INFINITY, 0x64EBDFFF, &col, lbl_1_rodata_16FAC, radius, 0)) return;
    Vec3 normal;
    bool hasNorm = (col.floorDistance > -1.1754944e-38f);
    if (hasNorm) {
        normal = col.floorNormal;
    }
    f32 ny = normal.y;
    f32 len = EGG::Math<f32>::sqrt(col.v2.z * col.v2.z + (col.v2.x * col.v2.x + col.v2.y * col.v2.y));
    f32 dist = ((radius - len) / ny);
    Vec3 base;
    Vec3 adj;
    VectorOutput::Vec3_fromScale(&adj, &RKSystem_ey, (radius - dist) - radius);
    VectorOutput::Vec3_add(&base, pos, &adj);
    LocalMtx34f mtxu;
    makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(normal, lbl_802A4148, &mtxu.matrix);
    Vec3 lift;
    VectorOutput::Vec3_scale(&lift, &RKSystem_ey, self->float_0xABC[0]);
    Vec3 finalPos;
    VectorOutput::Vec3_add(&finalPos, &base, &lift);
    mtxu.matrix.m[0][3] = finalPos.x;
    mtxu.matrix.m[1][3] = finalPos.y;
    mtxu.matrix.m[2][3] = finalPos.z;
    self->rk_raceEffects[25]->create();
    self->rk_raceEffects[25]->setMatrix(&mtxu.matrix);
}

extern "C" void fn_1_19C264(Player* self) {
    if (self->rk_raceEffects[25]->isActive()) {
        self->rk_raceEffects[25]->update();
        self->unknown_0x9 = true;
    }
}

extern "C" void fn_1_19C2E8(Player* self) {
    if (!self->rk_raceEffects[25]->isActive()) return;
    if (self->isLocal) self->rk_raceEffects[25]->fade();
    else self->rk_raceEffects[25]->kill();
}

extern "C" void fn_1_19C388(Player* self) {
    if (sInstance__Q27Effects3Mgr->disabled != 0 || self->automaticDisable != 0 || self->isGhost != 0) return;
    Effect* eff = self->rk_raceEffects[27];
    if (eff != 0) {
        eff->create();
        if (self->unknown_0xB0 != 0) {
            eff->setScale(&self->playerScale);
        }
    }
    KartSnd* snd = (KartSnd*)kartSnd__Q24Kart15KartObjectProxyFv(self->kartPlayer);
    snd->playSndE4(0x350, ZERO);
    KartObjectProxy_playCharacterSound(self->kartPlayer, 0x1A);
}

extern "C" void fn_1_19C45C(Player* self) {
    if (self->isSL == 0) return;
    if (!self->rk_raceEffects[27]->isActive()) return;
    if (updateAt(self->rk_raceEffects[27], &self->playerPosition)) {
        self->unknown_0x9 = 1;
    }
}

extern "C" void fn_1_19C570(Player* self) {
    ((SplashModel*)self->iceModel)->setVisible(1);
    self->unknown_kartParam = self->exhaustParticleSet2->unk30;
    self->unknown_kartParam2 = self->exhaustParticleSet2->unk3C;
    Mtx34f m1 = self->playerMat;
    m1.setTranslation(lbl_802A4100);
    Vec3 off;
    multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&off, &m1, &self->unknown_kartParam2);
    LocalMtx34f m2u;
    m2u.matrix = self->playerMat;
    Vec3 pos;
    VectorOutput::Vec3_add(&pos, &self->playerPosition, &off);
    m2u.matrix.setTranslation(pos);
    ((SplashModel*)self->iceModel)->setScale(&self->unknown_kartParam);
    ((SplashModel*)self->iceModel)->setMtx(&m2u.matrix);
}

extern "C" void fn_1_19C750(Player* self) {
    ((SplashModel*)self->iceModel)->setVisible(0);
}

extern "C" void fn_1_19C768(Player* self) {
    f32 alpha;
    f32 scale;
    f32 clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    scale = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9B0[9], self->float_0x9B0[8]);
    alpha = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9B0[11], self->float_0x9B0[10]);
    if (self->has3OrMoreScreens != 0) {
        scale *= lbl_1_data_F300;
    }
    Vec3 unused;
    VectorOutput::Vec3_scale(&unused, &self->speed, self->float_0x9B0[7]);
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 axis;
    Vec3 target;
    Vec3 diff;
    Vec3 pos;
    Vec3 fwd;
    Vec3 d2;
    Vec3 scaled;
    Vec3 lift;
    Vec3 p2;
    LocalMtx34f outMtx, camMtx, inv, rot;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    camMtx.matrix = *lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getViewMtx();
    look.y = ZERO;
    normalise2__Q23EGG8Vector3fFv(&look);
    inverseTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(&camMtx.matrix, &inv.matrix);
    inv.matrix.setTranslation(lbl_802A4100);
    fn_1_1959D8(&axis, &inv.matrix, 1);
    normalise2__Q23EGG8Vector3fFv(&axis);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&rot.matrix, &axis, 3.1415927f);
    rot.matrix.setTranslation(lbl_802A4100);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&inv.matrix, &rot.matrix, &outMtx.matrix);
    VectorOutput::Vec3_scale(&fwd, &look, self->float_0x9B0[13]);
    VectorOutput::VEC3_sub(&target, &camPos, &fwd);
    VectorOutput::VEC3_sub(&diff, &target, &self->cameraPosition);
    if (self->isCPURace != 0) {
        VectorOutput::VEC3_sub(&d2, &camPos, &self->cameraPosition);
        diff = d2;
    }
    VectorOutput::Vec3_scale(&scaled, &diff, self->float_0x9B0[12]);
    VectorOutput::Vec3_add(&pos, &target, &scaled);
    if ((self->kartPlayer->flags()[2] & 0x400) != 0) {
        VectorOutput::Vec3_scale(&lift, &RKSystem_ey, ZERO);
        VectorOutput::Vec3_add(&p2, &self->playerPosition, &lift);
        pos = p2;
    }
    self->rk_raceEffects[55]->create();
    self->rk_raceEffects[55]->setPosition(&pos);
    self->rk_raceEffects[55]->setEmitRatio(scale);
    self->rk_raceEffects[55]->setLife((u16)alpha);
    self->rk_raceEffects[55]->update();
    self->cameraPosition = target;
    if (self->isCPURace != 0) {
        self->cameraPosition = camPos;
    }
}

extern "C" void fn_1_19CC08(Player* self) {
    self->cameraPosition = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    self->rk_raceEffects[55]->kill();
}

extern "C" void fn_1_19CCD4(Player* self) {
    f32 alpha;
    f32 scale;
    f32 clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    scale = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9B0[9], self->float_0x9B0[8]);
    alpha = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9B0[11], self->float_0x9B0[10]);
    if (self->has3OrMoreScreens != 0) {
        scale *= lbl_1_data_F300;
    }
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 axis;
    Vec3 target;
    Vec3 diff;
    Vec3 pos;
    Vec3 fwd;
    Vec3 d2;
    Vec3 scaled;
    Vec3 lift;
    Vec3 p2;
    LocalMtx34f outMtx, camMtx, inv, rot;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    camMtx.matrix = *lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getViewMtx();
    look.y = ZERO;
    normalise2__Q23EGG8Vector3fFv(&look);
    inverseTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(&camMtx.matrix, &inv.matrix);
    inv.matrix.setTranslation(lbl_802A4100);
    fn_1_1959D8(&axis, &inv.matrix, 1);
    normalise2__Q23EGG8Vector3fFv(&axis);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&rot.matrix, &axis, 3.1415927f);
    rot.matrix.setTranslation(lbl_802A4100);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&inv.matrix, &rot.matrix, &outMtx.matrix);
    VectorOutput::Vec3_scale(&fwd, &look, self->float_0x9B0[13]);
    VectorOutput::VEC3_sub(&target, &camPos, &fwd);
    VectorOutput::VEC3_sub(&diff, &target, &self->cameraPosition);
    if (self->isCPURace != 0) {
        VectorOutput::VEC3_sub(&d2, &camPos, &self->cameraPosition);
        diff = d2;
    }
    VectorOutput::Vec3_scale(&scaled, &diff, self->float_0x9B0[12]);
    VectorOutput::Vec3_add(&pos, &target, &scaled);
    if ((self->kartPlayer->flags()[2] & 0x400) != 0) {
        VectorOutput::Vec3_scale(&lift, &RKSystem_ey, ZERO);
        VectorOutput::Vec3_add(&p2, &self->playerPosition, &lift);
        pos = p2;
    }
    self->rk_raceEffects[56]->create();
    self->rk_raceEffects[56]->setPosition(&pos);
    self->rk_raceEffects[56]->setEmitRatio(scale);
    self->rk_raceEffects[56]->setLife((u16)alpha);
    self->rk_raceEffects[56]->update();
    self->cameraPosition = target;
    if (self->isCPURace != 0) {
        self->cameraPosition = camPos;
    }
}

extern "C" void fn_1_19D164(Player* self) {
    self->cameraPosition = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    self->rk_raceEffects[56]->fade();
}

extern "C" void fn_1_19D230(Player* self) {
    f32 alpha;
    f32 scale;
    f32 clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    scale = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9B0[9], self->float_0x9B0[8]);
    alpha = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9B0[11], self->float_0x9B0[10]);
    if (self->has3OrMoreScreens != 0) {
        scale *= lbl_1_data_F300;
    }
    Vec3 camPos = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    Vec3 look;
    Vec3 axis;
    Vec3 target;
    Vec3 diff;
    Vec3 pos;
    Vec3 fwd;
    Vec3 d2;
    Vec3 scaled;
    Vec3 lift;
    Vec3 p2;
    LocalMtx34f outMtx, camMtx, inv, rot;
    BaseCamera_getLookVector(&look, lbl_1_bss_4188.getHolder(self->screenIdx)->cam);
    camMtx.matrix = *lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getViewMtx();
    look.y = ZERO;
    normalise2__Q23EGG8Vector3fFv(&look);
    inverseTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(&camMtx.matrix, &inv.matrix);
    inv.matrix.setTranslation(lbl_802A4100);
    fn_1_1959D8(&axis, &inv.matrix, 1);
    normalise2__Q23EGG8Vector3fFv(&axis);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&rot.matrix, &axis, 3.1415927f);
    rot.matrix.setTranslation(lbl_802A4100);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(&inv.matrix, &rot.matrix, &outMtx.matrix);
    VectorOutput::Vec3_scale(&fwd, &look, self->float_0x9B0[13]);
    VectorOutput::VEC3_sub(&target, &camPos, &fwd);
    VectorOutput::VEC3_sub(&diff, &target, &self->cameraPosition);
    if (self->isCPURace != 0) {
        VectorOutput::VEC3_sub(&d2, &camPos, &self->cameraPosition);
        diff = d2;
    }
    VectorOutput::Vec3_scale(&scaled, &diff, self->float_0x9B0[12]);
    VectorOutput::Vec3_add(&pos, &target, &scaled);
    if ((self->kartPlayer->flags()[2] & 0x400) != 0) {
        VectorOutput::Vec3_scale(&lift, &RKSystem_ey, ZERO);
        VectorOutput::Vec3_add(&p2, &self->playerPosition, &lift);
        pos = p2;
    }
    self->rk_raceEffects[57]->create();
    self->rk_raceEffects[57]->setPosition(&pos);
    self->rk_raceEffects[57]->setEmitRatio(scale);
    self->rk_raceEffects[57]->setLife((u16)alpha);
    self->rk_raceEffects[57]->update();
    self->cameraPosition = target;
    if (self->isCPURace != 0) {
        self->cameraPosition = camPos;
    }
}

extern "C" void fn_1_19D6C0(Player* self) {
    self->cameraPosition = lbl_1_bss_4188.getHolder(self->screenIdx)->cam->getPos();
    self->rk_raceEffects[57]->fade();
}

extern "C" void* spInstance__Q26System9CourseMap;
extern "C" s16 findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(void*, const Vec3*, int, int);
extern "C" void fn_1_19D78C(Player* self) {
    if (spInstance__Q26System10RaceConfig->gameType != 0) {
        return;
    }
    float clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    float v30 = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9F0[6], self->float_0x9F0[5]);
    float v31 = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9F0[8], self->float_0x9F0[7]);
    float v29 = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9F0[10], self->float_0x9F0[9]);
    self->rk_raceEffects[52]->create();
    self->rk_raceEffects[52]->setPosition(&lbl_802A4100);
    self->rk_raceEffects[52]->setEmitRatio(v30);
    self->rk_raceEffects[52]->setLife((u16)v31);
    self->rk_raceEffects[52]->setPowerRadiationDirection(v29);
    self->rk_raceEffects[52]->update();
    self->unknown_0xF4 = 1;
}

extern "C" void fn_1_19D918(Player* self) {
    self->rk_raceEffects[52]->fade();
}

extern "C" void fn_1_19D92C(Player* self) {
    float clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    float v30 = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9F0[12], self->float_0x9F0[11]);
    float v31 = lerpDown(clamped, self->softSpeedLimitOr50, self->float_0x9F0[14], self->float_0x9F0[13]);
    float v29 = lerpUp(clamped, self->softSpeedLimitOr50, self->float_0x9F0[16], self->float_0x9F0[15]);
    self->rk_raceEffects[53]->create();
    self->rk_raceEffects[53]->setPosition(&lbl_802A4100);
    self->rk_raceEffects[53]->setEmitRatio(v30);
    self->rk_raceEffects[53]->setLife((u16)v31);
    self->rk_raceEffects[53]->setPowerRadiationDirection(v29);
    self->rk_raceEffects[53]->update();
    self->unknown_0xF4 = 1;
}

extern "C" void fn_1_19DAA4(Player* self) {
    self->rk_raceEffects[53]->fade();
}

extern "C" void fn_1_19DAB8(Player* self) {
    self->rk_raceEffects[54]->create();
    self->rk_raceEffects[54]->setPosition(&lbl_802A4100);
    self->rk_raceEffects[54]->update();
    self->unknown_0xF4 = 1;
}

extern "C" void fn_1_19DB2C(Player* self) {
    self->rk_raceEffects[54]->fade();
}

static inline int* offroadColorIndices(Player* self) { return self->unknown_0x164 + 8; }
static inline Effect** offroadEffects(Player* self) { return self->rk_raceEffects + 74; }

/* Effects::Player::CreateSandEffect */
extern "C" void EffectPlayer_createSandEffect(Player* self, int arg1) {
    if (self->isDisabled[2] != 0 || sInstance__Q27Effects3Mgr->disabled != 0 || self->isLocal == 0) {
        return;
    }
    if (self->isBike == 0 && self->rk_raceEffects[74] == 0) {
        return;
    }
    if (self->isBike == 1 && self->rk_raceEffects[74] == 0) {
        return;
    }

    int idx = arg1;
    if (self->isBike == 0) {
        idx = arg1 + 2;
    }
    if (self->isBlueFalcon != 0) {
        idx = arg1 + 1;
    }

    if (self->isDDR != 0) {
        s16 area = findArea__Q26System9CourseMapCFRCQ23EGG8Vector3fsl(spInstance__Q26System9CourseMap, &self->playerPosition, -1, 1);
        if (area == -1) {
            self->offroadColors[9].r = 0xe7;
            self->offroadColors[9].g = 0xb8;
            self->offroadColors[9].b = 0x57;
            self->offroadColors[9].a = 0xff;
        } else {
            self->offroadColors[9].r = 0xcf;
            self->offroadColors[9].g = 0xb7;
            self->offroadColors[9].b = 0x55;
            self->offroadColors[9].a = 0xff;
        }
    }

    float clamped = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    if (offroadColorIndices(self)[idx] == 0xe) {
        clamped = self->softSpeedLimitOr50;
    }
    bool isBoost = ((self->unknown_0x43 != 0 || self->unknown_0xBA != 0) ? true : false);
    if (isBoost && self->hasMultipleScreens == 0) {
        clamped = 0.5f * self->softSpeedLimitOr50;
    }

    float v30 = lerpUp(clamped, self->softSpeedLimitOr50, self->unknown_0xA50[2], self->unknown_0xA50[1]);
    float v31 = lerpDown(clamped, self->softSpeedLimitOr50, self->unknown_0xA50[4], self->unknown_0xA50[3]);
    if (self->has3OrMoreScreens != 0) {
        v30 *= lbl_1_data_F300;
    }

    Vec3 v2c;
    VectorOutput::Vec3_scale(&v2c, &self->diffWheelPositions[0], self->unknown_0xA50[0]);
    Vec3 v20;
    VectorOutput::Vec3_scale(&v20, &self->diffWheelPositions[1], self->unknown_0xA50[0]);

    if (self->isBike == 0) {
        self->rk_raceEffects[74]->create();
        self->rk_raceEffects[74]->setMatrix(&self->playerMat);
        Vec3 sum;
        VectorOutput::Vec3_add(&sum, &self->prevBackWheelPos[0], &self->prevBackWheelPos[1]);
        Vec3 mid;
        VectorOutput::Vec3_scale(&mid, &sum, 0.5f);
        self->rk_raceEffects[74]->setPosition(&mid);
        self->rk_raceEffects[74]->setVelocity(&v2c);
        self->rk_raceEffects[74]->setEmitRatio(v30);
        self->rk_raceEffects[74]->setLife((u16)v31);
        s32 colIdx = offroadColorIndices(self)[idx];
        self->rk_raceEffects[74]->setColor(self->offroadColors[colIdx].r, self->offroadColors[colIdx].g, self->offroadColors[colIdx].b, self->offroadColors[colIdx].a);
        if (self->unknown_0xB0 != 0) {
            self->rk_raceEffects[74]->setParticleScale(&self->unknown_0x738);
        }
        self->rk_raceEffects[74]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[74]->create();
        self->rk_raceEffects[74]->setMatrix(&self->playerMat);
        self->rk_raceEffects[74]->setPosition(&self->prevBackWheelPos[1]);
        self->rk_raceEffects[74]->setVelocity(&v20);
        self->rk_raceEffects[74]->setEmitRatio(v30);
        self->rk_raceEffects[74]->setLife((u16)v31);
        s32 colIdx = offroadColorIndices(self)[idx];
        self->rk_raceEffects[74]->setColor(self->offroadColors[colIdx].r, self->offroadColors[colIdx].g, self->offroadColors[colIdx].b, self->offroadColors[colIdx].a);
        if (self->unknown_0xB0 != 0) {
            self->rk_raceEffects[74]->setParticleScale(&self->unknown_0x738);
        }
        self->rk_raceEffects[74]->update();
    }
}

extern "C" __declspec(noinline) void EffectColor_construct_806AE36C(Color* self, u8 r, u8 g, u8 b, u8 a) {
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = a;
}

extern "C" __declspec(noinline) Color* EffectColor_operator_(Color* self, const Color* other) {
    self->r = other->r;
    self->g = other->g;
    self->b = other->b;
    self->a = other->a;
    return self;
}

extern "C" __declspec(noinline) void fn_1_19DFF0(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[74]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[74]) return;
    Vec3 velocity, left, right;
    VectorOutput::Vec3_scale(&velocity, &self->speed, self->unknown_0xA50[0]);
    VectorOutput::Vec3_scale(&left, &self->diffWheelPositions[0], self->unknown_0xA50[0]);
    VectorOutput::Vec3_scale(&right, &self->diffWheelPositions[1], self->unknown_0xA50[0]);
    if (self->isBike == 0) {
        self->rk_raceEffects[74]->followFade();
        self->rk_raceEffects[74]->setMatrix(&self->playerMat);
        Vec3 sum, middle;
        VectorOutput::Vec3_add(&sum, &self->prevBackWheelPos[0], &self->prevBackWheelPos[1]);
        VectorOutput::Vec3_scale(&middle, &sum, 0.5f);
        self->rk_raceEffects[74]->setPosition(&middle);
        self->rk_raceEffects[74]->setVelocity(&left);
        if (self->unknown_0xB0) self->rk_raceEffects[74]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[74]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[74]->followFade();
        self->rk_raceEffects[74]->setPosition(&self->prevBackWheelPos[1]);
        self->rk_raceEffects[74]->setMatrix(&self->playerMat);
        self->rk_raceEffects[74]->setVelocity(&right);
        if (self->unknown_0xB0) self->rk_raceEffects[74]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[74]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createGrassEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[76]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[75]) return;
    int index = wheel;
    if (self->isBike == 0) index = wheel + 2;
    if (self->isBlueFalcon) index = wheel + 1;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA68[1], self->float_0xA68[0]);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 2]->create();
        offroadEffects(self)[wheel + 2]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 2]->setPosition(&self->backWheelPos[wheel]);
        const Color& color = self->offroadColors2[offroadColorIndices(self)[index]];
        offroadEffects(self)[wheel + 2]->setColor(color.r, color.g, color.b, color.a);
        offroadEffects(self)[wheel + 2]->setEmitRatio(ratio);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 2]->setScale(&self->playerScale);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 2]->setParticleScale(&self->unknown_0x738);
        offroadEffects(self)[wheel + 2]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[75]->create();
        self->rk_raceEffects[75]->setMatrix(&self->playerMat);
        self->rk_raceEffects[75]->setPosition(&self->backWheelPos[1]);
        const Color& color = self->offroadColors2[offroadColorIndices(self)[index]];
        self->rk_raceEffects[75]->setColor(color.r, color.g, color.b, color.a);
        self->rk_raceEffects[75]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[75]->setScale(&self->playerScale);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 1]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[75]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19E538(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[76]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[75]) return;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 2]->followFade();
        offroadEffects(self)[wheel + 2]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 2]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 2]->setScale(&self->playerScale);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 2]->setParticleScale(&self->unknown_0x738);
        offroadEffects(self)[wheel + 2]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[75]->followFade();
        self->rk_raceEffects[75]->setMatrix(&self->playerMat);
        self->rk_raceEffects[75]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[75]->setScale(&self->playerScale);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 1]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[75]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createSnowDirtEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[78]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[76]) return;
    float maximum = 120.0f;
    float speed = clampSpeed(self->speedNorm, ZERO, maximum);
    float ratio = 0.5f;
    if (self->isBike == 0) ratio = self->unk_emission_value_0x4E4[4];
    else if (self->isBike == 1) ratio = self->unk_emission_value_0x4E4[2];
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * maximum;
    float limit = maximum * self->unknown_0xAA8;
    float minimum = 0.12f;
    ratio = speed > limit ? ratio : lerpUp(speed, limit, minimum, ratio);
    if (speed <= minimum) ratio = ZERO;
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    Vec3 lift, up;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&up, &self->playerMat, 1);
    VectorOutput::Vec3_scale(&lift, &up, 75.0f);
    if (self->isBike == 0) {
        self->rk_raceEffects[78]->create();
        self->rk_raceEffects[78]->setMatrix(&self->playerMat);
        Vec3 sum, middle;
        VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
        VectorOutput::Vec3_scale(&middle, &sum, 0.5f);
        Vec3 position;
        VectorOutput::Vec3_add(&position, &middle, &lift);
        self->rk_raceEffects[78]->setPosition(&position);
        self->rk_raceEffects[78]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[78]->setScale(&self->playerScale);
        self->rk_raceEffects[78]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[76]->create();
        self->rk_raceEffects[76]->setMatrix(&self->playerMat);
        Vec3 position;
        VectorOutput::Vec3_add(&position, &self->backWheelPos[1], &lift);
        self->rk_raceEffects[76]->setPosition(&position);
        self->rk_raceEffects[76]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[76]->setScale(&self->playerScale);
        self->rk_raceEffects[76]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19EA08(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[78]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[76]) return;
    Vec3 lift, up;
    VectorOutput::getColumn__5FieldFRCQ23EGG9Matrix34fi(&up, &self->playerMat, 1);
    VectorOutput::Vec3_scale(&lift, &up, 75.0f);
    if (self->isBike == 0) {
        self->rk_raceEffects[78]->followFade();
        self->rk_raceEffects[78]->setMatrix(&self->playerMat);
        Vec3 sum, middle;
        VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
        VectorOutput::Vec3_scale(&middle, &sum, 0.5f);
        Vec3 position;
        VectorOutput::Vec3_add(&position, &middle, &lift);
        self->rk_raceEffects[78]->setPosition(&position);
        if (self->unknown_0xB0) self->rk_raceEffects[78]->setScale(&self->playerScale);
        self->rk_raceEffects[78]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[76]->followFade();
        self->rk_raceEffects[76]->setMatrix(&self->playerMat);
        Vec3 position;
        VectorOutput::Vec3_add(&position, &self->backWheelPos[1], &lift);
        self->rk_raceEffects[76]->setPosition(&position);
        if (self->unknown_0xB0) self->rk_raceEffects[76]->setScale(&self->playerScale);
        self->rk_raceEffects[76]->update();
    }
}

extern "C" void fn_1_19EBD4(Player* self) {
    bool fast = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->kartPlayer) >= 0.5f;
    if (self->unknown_0x6B && !self->unknown_0x6C && fast && self->isLocal) {
        if (self->unknown_0xB0) createEffect__7ObjectsFPCcRCQ23EGG9Matrix34fRCQ23EGG8Vector3f("rk_deepSnow", &self->playerMat, &self->playerScale);
        else createEffect__7ObjectsFPCcRCQ23EGG9Matrix34f("rk_deepSnow", &self->playerMat);
    }
}

extern "C" void Vec2_multiplyByScalar(Vec2*, const Vec2*, float);
extern "C" __declspec(noinline) void EffectPlayer_createSnowRoadEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[82]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[78]) return;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA68[3], self->float_0xA68[2]);
    float scale = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA68[5], self->float_0xA68[4]);
    float alpha = lerpUp(speed, self->softSpeedLimitOr50, self->unknown_0xA81, self->unknown_0xA80);
    Vec2 size;
    Vec2 unit = {ONE, ONE};
    Vec2_multiplyByScalar(&size, &unit, scale);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 8]->create();
        offroadEffects(self)[wheel + 8]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 8]->setPosition(&self->backWheelPos[wheel]);
        offroadEffects(self)[wheel + 8]->setEmitRatio(ratio);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 8]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 8]->update();
        offroadEffects(self)[wheel + 10]->create();
        offroadEffects(self)[wheel + 10]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 10]->setPosition(&self->backWheelPos[wheel]);
        offroadEffects(self)[wheel + 10]->setParticleScale(&size);
        offroadEffects(self)[wheel + 10]->setColor(255, 255, 255, (u8)alpha);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 10]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 10]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[78]->create();
        self->rk_raceEffects[78]->setMatrix(&self->playerMat);
        self->rk_raceEffects[78]->setPosition(&self->backWheelPos[1]);
        self->rk_raceEffects[78]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[78]->setScale(&self->playerScale);
        self->rk_raceEffects[78]->update();
        self->rk_raceEffects[79]->create();
        self->rk_raceEffects[79]->setMatrix(&self->playerMat);
        self->rk_raceEffects[79]->setPosition(&self->backWheelPos[1]);
        self->rk_raceEffects[79]->setColor(255, 255, 255, (u8)alpha);
        self->rk_raceEffects[79]->setParticleScale(&size);
        if (self->unknown_0xB0) self->rk_raceEffects[79]->setScale(&self->playerScale);
        self->rk_raceEffects[79]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19F11C(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[82]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[78]) return;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 8]->followFade();
        offroadEffects(self)[wheel + 8]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 8]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 8]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 8]->update();
        offroadEffects(self)[wheel + 10]->followFade();
        offroadEffects(self)[wheel + 10]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 10]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 10]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 10]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[78]->followFade();
        self->rk_raceEffects[78]->setMatrix(&self->playerMat);
        self->rk_raceEffects[78]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[78]->setScale(&self->playerScale);
        self->rk_raceEffects[78]->update();
        self->rk_raceEffects[79]->followFade();
        self->rk_raceEffects[79]->setMatrix(&self->playerMat);
        self->rk_raceEffects[79]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[79]->setScale(&self->playerScale);
        self->rk_raceEffects[79]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createWaterEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[80]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[77]) return;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA84[1], self->float_0xA84[0]);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        if (!offroadEffects(self)[wheel + 6]) return;
        offroadEffects(self)[wheel + 6]->create();
        offroadEffects(self)[wheel + 6]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 6]->setPosition(&self->backWheelPos[wheel]);
        offroadEffects(self)[wheel + 6]->setEmitRatio(ratio);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 6]->setParticleScale(&self->unknown_0x738);
        offroadEffects(self)[wheel + 6]->update();
    } else if (self->isBike == 1) {
        if (!self->rk_raceEffects[77]) return;
        self->rk_raceEffects[77]->create();
        self->rk_raceEffects[77]->setMatrix(&self->playerMat);
        self->rk_raceEffects[77]->setPosition(&self->backWheelPos[1]);
        self->rk_raceEffects[77]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[77]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[77]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19F638(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[80]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[77]) return;
    if (self->isBike == 0) {
        if (!offroadEffects(self)[wheel + 6]) return;
        if (!offroadEffects(self)[wheel + 6]->isActive()) return;
        offroadEffects(self)[wheel + 6]->followFade();
        offroadEffects(self)[wheel + 6]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 6]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 6]->setParticleScale(&self->unknown_0x738);
        offroadEffects(self)[wheel + 6]->update();
    } else if (self->isBike == 1) {
        if (!self->rk_raceEffects[77]) return;
        if (!self->rk_raceEffects[77]->isActive()) return;
        self->rk_raceEffects[77]->followFade();
        self->rk_raceEffects[77]->setMatrix(&self->playerMat);
        self->rk_raceEffects[77]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[77]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[77]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createMudEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[86]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[80]) return;
    int index = wheel;
    if (self->isBike == 0) index = wheel + 2;
    if (self->isBlueFalcon) index = wheel + 1;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA84[3], self->float_0xA84[2]);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 12]->create();
        offroadEffects(self)[wheel + 12]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 12]->setPosition(&self->backWheelPos[wheel]);
        const Color& color = self->class_0x1e4[offroadColorIndices(self)[index]];
        offroadEffects(self)[wheel + 12]->setColor(color.r, color.g, color.b, color.a);
        offroadEffects(self)[wheel + 12]->setEmitRatio(ratio);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 12]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 12]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[80]->create();
        self->rk_raceEffects[80]->setMatrix(&self->playerMat);
        self->rk_raceEffects[80]->setPosition(&self->backWheelPos[1]);
        const Color& color = self->class_0x1e4[offroadColorIndices(self)[index]];
        self->rk_raceEffects[80]->setColor(color.r, color.g, color.b, color.a);
        self->rk_raceEffects[80]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[80]->setScale(&self->playerScale);
        self->rk_raceEffects[80]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19FB5C(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[86]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[80]) return;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 12]->followFade();
        offroadEffects(self)[wheel + 12]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 12]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 12]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 12]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[80]->followFade();
        self->rk_raceEffects[80]->setMatrix(&self->playerMat);
        self->rk_raceEffects[80]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[80]->setScale(&self->playerScale);
        self->rk_raceEffects[80]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createFlowerEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[88]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[81]) return;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    if (self->isBike == 0) self->float_0xA84[4] = self->unk_emission_value_0x4E4[14];
    else if (self->isBike == 1) self->float_0xA84[4] = self->unk_emission_value_0x4E4[7];
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->float_0xA84[5], self->float_0xA84[4]);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 14]->create();
        offroadEffects(self)[wheel + 14]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 14]->setPosition(&self->backWheelPos[wheel]);
        offroadEffects(self)[wheel + 14]->setEmitRatio(ratio);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 14]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 14]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[81]->create();
        self->rk_raceEffects[81]->setMatrix(&self->playerMat);
        self->rk_raceEffects[81]->setPosition(&self->backWheelPos[1]);
        self->rk_raceEffects[81]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[81]->setScale(&self->playerScale);
        self->rk_raceEffects[81]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_19FF80(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[88]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[81]) return;
    if (self->isBike == 0) {
        offroadEffects(self)[wheel + 14]->followFade();
        offroadEffects(self)[wheel + 14]->setMatrix(&self->playerMat);
        offroadEffects(self)[wheel + 14]->setPosition(&self->backWheelPos[wheel]);
        if (self->unknown_0xB0) offroadEffects(self)[wheel + 14]->setScale(&self->playerScale);
        offroadEffects(self)[wheel + 14]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[81]->followFade();
        self->rk_raceEffects[81]->setMatrix(&self->playerMat);
        self->rk_raceEffects[81]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[81]->setScale(&self->playerScale);
        self->rk_raceEffects[81]->update();
    }
}

extern "C" __declspec(noinline) void EffectPlayer_createStoneEffect(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[90]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[82]) return;
    float speed = clampSpeed(self->speedNorm, ZERO, self->softSpeedLimitOr50);
    if (self->isBike == 0) self->unknown_0xA9C = self->unk_emission_value_0x4E4[16];
    else if (self->isBike == 1) self->unknown_0xA9C = self->unk_emission_value_0x4E4[8];
    bool boosted = self->unknown_0x43 || self->unknown_0xBA;
    if (boosted && !self->hasMultipleScreens) speed = 0.5f * self->softSpeedLimitOr50;
    float ratio = lerpUp(speed, self->softSpeedLimitOr50, self->unknown_0xAA0, self->unknown_0xA9C);
    if (self->has3OrMoreScreens) ratio *= lbl_1_data_F300;
    if (self->isBike == 0) {
        self->rk_raceEffects[90]->create();
        self->rk_raceEffects[90]->setMatrix(&self->playerMat);
        Vec3 sum, middle;
        VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
        VectorOutput::Vec3_scale(&middle, &sum, 0.5f);
        self->rk_raceEffects[90]->setPosition(&middle);
        self->rk_raceEffects[90]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[90]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[90]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[82]->create();
        self->rk_raceEffects[82]->setMatrix(&self->playerMat);
        self->rk_raceEffects[82]->setPosition(&self->backWheelPos[1]);
        self->rk_raceEffects[82]->setEmitRatio(ratio);
        if (self->unknown_0xB0) self->rk_raceEffects[82]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[82]->update();
    }
}

extern "C" __declspec(noinline) void fn_1_1A03A0(Player* self, int wheel) {
    if (self->isBike == 0 && !self->rk_raceEffects[90]) return;
    if (self->isBike == 1 && !self->rk_raceEffects[82]) return;
    if (self->isBike == 0) {
        self->rk_raceEffects[90]->followFade();
        self->rk_raceEffects[90]->setMatrix(&self->playerMat);
        Vec3 sum, middle;
        VectorOutput::Vec3_add(&sum, &self->backWheelPos[0], &self->backWheelPos[1]);
        VectorOutput::Vec3_scale(&middle, &sum, 0.5f);
        self->rk_raceEffects[90]->setPosition(&middle);
        if (self->unknown_0xB0) self->rk_raceEffects[90]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[90]->update();
    } else if (self->isBike == 1) {
        self->rk_raceEffects[82]->followFade();
        self->rk_raceEffects[82]->setMatrix(&self->playerMat);
        self->rk_raceEffects[82]->setPosition(&self->backWheelPos[1]);
        if (self->unknown_0xB0) self->rk_raceEffects[82]->setParticleScale(&self->unknown_0x738);
        self->rk_raceEffects[82]->update();
    }
}

extern "C" void fn_1_1A0524(Player* self) {
    for (int i = 4; i < 16; i++) {
        if ((self->rk_raceEffects + 58)[i] && self->hasLoaded_3[i]) (self->rk_raceEffects + 58)[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x4A4[i]);
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 36; i++) {
            if (self->kartDriftEffects[i] && self->hasLoaded_6[i]) self->kartDriftEffects[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x580[i]);
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 28; i++) {
            if (self->bikeDriftEffects[i] && self->hasLoaded_8[i]) self->bikeDriftEffects[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x65C[i]);
        }
    }
    for (int i = 0; i < 44; i++) {
        if (self->rk_raceEffects[i] && self->hasLoaded_1[i]) self->rk_raceEffects[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x3BC[i]);
    }
    for (int i = 0; i < 14; i++) {
        if ((self->rk_raceEffects + 44)[i] && self->hasLoaded_2[i]) (self->rk_raceEffects + 44)[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x46C[i]);
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 8; i++) {
            if (self->kartEffects[i] && self->hasLoaded_5[i]) self->kartEffects[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x560[i]);
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 8; i++) {
            if (self->bikeEffects[i] && self->hasLoaded_7[i]) self->bikeEffects[i]->setEmitRatio(lbl_1_data_F300 * self->unk_emission_value_0x63C[i]);
        }
    }
}

extern "C" void fn_1_1A0800(Player* self) {
    for (int i = 0; i < 44; i++) {
        if (self->rk_raceEffects[i]) self->rk_raceEffects[i]->setScale(&self->playerScale);
    }
    for (int i = 0; i < 16; i++) {
        if ((self->rk_raceEffects + 58)[i]) (self->rk_raceEffects + 58)[i]->setScale(&self->playerScale);
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 18; i++) {
            if (offroadEffects(self)[i]) offroadEffects(self)[i]->setScale(&self->playerScale);
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 9; i++) {
            if (offroadEffects(self)[i]) offroadEffects(self)[i]->setScale(&self->playerScale);
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 8; i++) {
            if (self->kartEffects[i]) self->kartEffects[i]->setScale(&self->playerScale);
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 8; i++) {
            if (self->bikeEffects[i]) self->bikeEffects[i]->setScale(&self->playerScale);
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 36; i++) {
            if (self->kartDriftEffects[i]) self->kartDriftEffects[i]->setScale(&self->playerScale);
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 28; i++) {
            if (self->bikeDriftEffects[i]) self->bikeDriftEffects[i]->setScale(&self->playerScale);
        }
    }
}

extern "C" bool Effect_loadEmitter(Effect*, bool);
extern "C" float Effect_getEmissionRatio(Effect*);
extern "C" void fn_1_1A0A50(Player* self) {
    for (int i = 0; i < 16; i++) {
        if ((self->rk_raceEffects + 58)[i]) {
            self->hasLoaded_3[i] = Effect_loadEmitter((self->rk_raceEffects + 58)[i], true);
            self->unk_emission_value_0x4A4[i] = Effect_getEmissionRatio((self->rk_raceEffects + 58)[i]);
        } else {
            self->hasLoaded_3[i] = false;
            self->unk_emission_value_0x4A4[i] = ZERO;
        }
    }
    int count = 18;
    if (self->isBike == 1) count = count / 2;
    for (int i = 0; i < count; i++) {
        if (offroadEffects(self)[i]) {
            self->hasLoaded_4[i] = Effect_loadEmitter(offroadEffects(self)[i], true);
            self->unk_emission_value_0x4E4[i] = Effect_getEmissionRatio(offroadEffects(self)[i]);
        } else {
            self->hasLoaded_4[i] = false;
            self->unk_emission_value_0x4E4[i] = ZERO;
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 36; i++) {
            if (self->kartDriftEffects[i]) {
                self->hasLoaded_6[i] = Effect_loadEmitter(self->kartDriftEffects[i], true);
                self->unk_emission_value_0x580[i] = Effect_getEmissionRatio(self->kartDriftEffects[i]);
            } else {
                self->hasLoaded_6[i] = false;
                self->unk_emission_value_0x580[i] = ZERO;
            }
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 28; i++) {
            if (self->bikeDriftEffects[i]) {
                self->hasLoaded_8[i] = Effect_loadEmitter(self->bikeDriftEffects[i], true);
                self->unk_emission_value_0x65C[i] = Effect_getEmissionRatio(self->bikeDriftEffects[i]);
            } else {
                self->hasLoaded_8[i] = false;
                self->unk_emission_value_0x65C[i] = ZERO;
            }
        }
    }
    for (int i = 0; i < 44; i++) {
        if (self->rk_raceEffects[i]) {
            self->hasLoaded_1[i] = Effect_loadEmitter(self->rk_raceEffects[i], true);
            self->unk_emission_value_0x3BC[i] = Effect_getEmissionRatio(self->rk_raceEffects[i]);
        } else {
            self->hasLoaded_1[i] = false;
            self->unk_emission_value_0x3BC[i] = ZERO;
        }
    }
    for (int i = 0; i < 14; i++) {
        if ((self->rk_raceEffects + 44)[i]) {
            self->hasLoaded_2[i] = Effect_loadEmitter((self->rk_raceEffects + 44)[i], true);
            self->unk_emission_value_0x46C[i] = Effect_getEmissionRatio((self->rk_raceEffects + 44)[i]);
        } else {
            self->hasLoaded_2[i] = false;
            self->unk_emission_value_0x46C[i] = ZERO;
        }
    }
    if (self->isBike == 0) {
        for (int i = 0; i < 8; i++) {
            if (self->kartEffects[i]) {
                self->hasLoaded_5[i] = Effect_loadEmitter(self->kartEffects[i], true);
                self->unk_emission_value_0x560[i] = Effect_getEmissionRatio(self->kartEffects[i]);
            } else {
                self->hasLoaded_5[i] = false;
                self->unk_emission_value_0x560[i] = ZERO;
            }
        }
    } else if (self->isBike == 1) {
        for (int i = 0; i < 8; i++) {
            if (self->bikeEffects[i]) {
                self->hasLoaded_7[i] = Effect_loadEmitter(self->bikeEffects[i], true);
                self->unk_emission_value_0x63C[i] = Effect_getEmissionRatio(self->bikeEffects[i]);
            } else {
                self->hasLoaded_7[i] = false;
                self->unk_emission_value_0x63C[i] = ZERO;
            }
        }
    }
}

extern "C" void fn_1_1A0DFC(Player* self) {
    for (int i = 0; i < 5; i++) self->unknown_0xAD0[i] = 0;
    self->isHumanPlayer = self->isLocal && !self->hasMultipleScreens;
    self->isLocalAndHas2Screens = self->isLocal && self->hasMultipleScreens && !self->has3OrMoreScreens;
    self->isLocalAndHas3OrMoreScreens = self->isLocal && self->has3OrMoreScreens;
    self->isCPUOrRealOnlineANDhasMultipleScreens = self->isCPUOrRealOnline && !self->hasMultipleScreens;
    self->isCPUOrRealOnlineANDHas2Screens = self->isCPUOrRealOnline && self->hasMultipleScreens && !self->has3OrMoreScreens;
    self->isCPUOrRealOnlineANDHas3OrMoreScreens = self->isCPUOrRealOnline && self->has3OrMoreScreens;
    if (self->isBattle) {
        if (self->isLocalAndHas2Screens) {
            self->isLocalAndHas3OrMoreScreens = true;
            self->isLocalAndHas2Screens = false;
        }
        if (self->isCPUOrRealOnlineANDHas2Screens) {
            self->isCPUOrRealOnlineANDHas3OrMoreScreens = true;
            self->isCPUOrRealOnlineANDHas2Screens = false;
        }
        if (self->hasMultipleScreens && !self->has3OrMoreScreens) {
            self->hasMultipleScreens = false;
            self->has3OrMoreScreens = true;
        }
    }
    if (self->isHumanPlayer) {
        self->vector_0x97C.x = 1.25f;
        self->vector_0x97C.y = 0.5f;
        self->vector_0x97C.z = 15.0f;
    } else {
        self->vector_0x97C.x = 1.1f;
        self->vector_0x97C.y = 0.1f;
        self->vector_0x97C.z = 10.0f;
    }
    self->unknown_0x988[0] = 150;
    self->unknown_0x988[1] = 180;
    self->unknown_0x988[2] = 5;
    self->float_0x990 = 800.0f;
    self->unknown_0x994[0] = 200;
    self->unknown_0x994[1] = 200;
    self->unknown_0x994[2] = 200;
    self->unknown_0x994[3] = 10;
    self->unknown_0x994[4] = -1;
    self->unknown_0x994[5] = 90;
    if (self->isCPUOrRealOnlineANDhasMultipleScreens || self->isLocalAndHas2Screens || self->isLocalAndHas3OrMoreScreens) {
        self->float_0x9B0[0] = 0.5f;
        self->float_0x9B0[1] = 0.075f;
        self->float_0x9B0[2] = 12.0f;
        self->float_0x9B0[3] = 3.0f;
        ((u8*)&self->float_0x9B0[4])[0] = 135;
        ((u8*)&self->float_0x9B0[4])[1] = 78;
    } else if (self->isCPUOrRealOnlineANDHas2Screens || self->isCPUOrRealOnlineANDHas3OrMoreScreens) {
        self->float_0x9B0[0] = 0.2f;
        self->float_0x9B0[1] = 0.05f;
        self->float_0x9B0[2] = 10.0f;
        self->float_0x9B0[3] = 3.0f;
        ((u8*)&self->float_0x9B0[4])[0] = 135;
        ((u8*)&self->float_0x9B0[4])[1] = 78;
    } else {
        self->float_0x9B0[0] = ONE;
        self->float_0x9B0[1] = 0.2f;
        self->float_0x9B0[2] = 12.0f;
        self->float_0x9B0[3] = 4.0f;
        ((u8*)&self->float_0x9B0[4])[0] = 135;
        ((u8*)&self->float_0x9B0[4])[1] = 30;
    }
    self->float_0x9B0[5] = 3000.0f;
    self->float_0x9B0[6] = 1400.0f;
    self->float_0x9B0[7] = ZERO;
    self->float_0x9B0[8] = 2.0f;
    self->float_0x9B0[9] = 0.5f;
    self->float_0x9B0[10] = 150.0f;
    self->float_0x9B0[11] = 25.0f;
    self->float_0x9B0[12] = 20.0f;
    if (self->isCPURace) self->float_0x9B0[12] = 40.0f;
    self->float_0x9B0[13] = 1400.0f;
    self->float_0x9F0[0] = ONE;
    self->float_0x9F0[1] = ONE;
    self->float_0x9F0[2] = ZERO;
    self->float_0x9F0[3] = 200.0f;
    self->float_0x9F0[4] = 45.0f;
    self->float_0x9F0[5] = 0.02f;
    self->float_0x9F0[6] = 0.02f;
    self->float_0x9F0[7] = 125.0f;
    self->float_0x9F0[8] = 125.0f;
    self->float_0x9F0[9] = ONE;
    self->float_0x9F0[10] = ONE;
    self->float_0x9F0[11] = ONE;
    self->float_0x9F0[12] = 0.2f;
    self->float_0x9F0[13] = 125.0f;
    self->float_0x9F0[14] = 25.0f;
    self->float_0x9F0[15] = 5.0f;
    self->float_0x9F0[16] = ZERO;
    if (self->isHumanPlayer) {
        self->float_0x9F0[17] = 0.25f;
    } else {
        self->float_0x9F0[17] = 0.15f;
    }
    self->float_0x9F0[18] = 0.075f;
    self->float_0x9F0[19] = 60.0f;
    self->float_0x9F0[20] = 12.0f;
    self->float_0x9F0[21] = 0.7f;
    self->unknown_0xA4C = 240;
    self->float_0xAAC[0] = 200.0f;
    self->float_0xAAC[1] = ZERO;
    if (self->isHumanPlayer) {
        self->unknown_0xA50[1] = 0.5f;
        self->unknown_0xA50[3] = 30.0f;
        self->unknown_0xA50[4] = 15.0f;
    } else {
        self->unknown_0xA50[1] = 0.375f;
        self->unknown_0xA50[3] = 20.0f;
        self->unknown_0xA50[4] = 10.0f;
    }
    self->unknown_0xA50[0] = 0.92f;
    self->unknown_0xA50[2] = ZERO;
    self->unknown_0xA64 = 255;
    self->unknown_0xA65 = 255;
    self->unknown_0xA66 = 255;
    self->unknown_0xA67 = 255;
    if (self->isHumanPlayer) {
        self->float_0xA68[0] = 0.5f;
    } else {
        self->float_0xA68[0] = 0.15f;
    }
    self->float_0xA68[1] = ZERO;
    if (self->isHumanPlayer) {
        self->float_0xA68[2] = 0.5f;
    } else {
        self->float_0xA68[2] = 0.15f;
    }
    self->float_0xA68[3] = ZERO;
    self->float_0xA68[4] = ONE;
    self->float_0xA68[5] = ZERO;
    self->unknown_0xA80 = 255;
    self->unknown_0xA81 = 0;
    if (self->isHumanPlayer) {
        self->float_0xA84[0] = 0.5f;
    } else {
        self->float_0xA84[0] = 0.25f;
    }
    self->float_0xA84[1] = ZERO;
    if (self->isHumanPlayer) {
        self->unknown_0xA9C = 0.25f;
    } else {
        self->unknown_0xA9C = 0.2f;
    }
    self->unknown_0xAA0 = ZERO;
    if (self->isHumanPlayer) {
        self->float_0xA84[4] = 0.375f;
    } else {
        self->float_0xA84[4] = 0.2f;
    }
    self->float_0xA84[5] = ZERO;
    if (self->isHumanPlayer) {
        self->float_0xA84[2] = 0.5f;
    } else {
        self->float_0xA84[2] = 0.25f;
    }
    self->float_0xA84[3] = ZERO;
    self->unknown_0xAA8 = 0.1375f;
}

#define SET_OFFROAD_COLOR(dest, red, green, blue, alpha) { \
    Color color; \
    EffectColor_construct_806AE36C(&color, red, green, blue, alpha); \
    EffectColor_operator_(&dest, &color); \
    EffectColor_destroy(&color, -1); \
}
extern "C" __declspec(noinline) void EffectPlayer_setOffroadColors(Player* self) {
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 31) SET_OFFROAD_COLOR(self->offroadColors[0], 0xff, 0xee, 0x9d, 0x96)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 36) SET_OFFROAD_COLOR(self->offroadColors[0], 0xf1, 0xd2, 0x94, 0x96)
    else SET_OFFROAD_COLOR(self->offroadColors[0], 0xff, 0xff, 0xba, 0x96)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 22) SET_OFFROAD_COLOR(self->offroadColors[1], 0xf3, 0xe2, 0x8e, 0xc8)
    else SET_OFFROAD_COLOR(self->offroadColors[1], 0xe7, 0xc0, 0x6f, 0x96)
    SET_OFFROAD_COLOR(self->offroadColors[2], 0xf3, 0xdf, 0xa3, 0x96)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 35) SET_OFFROAD_COLOR(self->offroadColors[3], 0xff, 0xf1, 0x8a, 0x96)
    else SET_OFFROAD_COLOR(self->offroadColors[3], 0xcc, 0x8b, 0x54, 0xc8)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 3) SET_OFFROAD_COLOR(self->offroadColors[4], 0x7c, 0x50, 0x27, 0xff)
    else SET_OFFROAD_COLOR(self->offroadColors[4], 0x9f, 0x7d, 0x40, 0xc8)
    SET_OFFROAD_COLOR(self->offroadColors[5], 0xff, 0xff, 0xba, 0x96)
    SET_OFFROAD_COLOR(self->offroadColors[6], 0xe7, 0xe7, 0xc4, 0x64)
    SET_OFFROAD_COLOR(self->offroadColors2[2], 0x47, 0x6b, 0x3f, 0xff)
    SET_OFFROAD_COLOR(self->class_0x1ec[0], 0x9f, 0x70, 0x3c, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 0) SET_OFFROAD_COLOR(self->offroadColors[7], 0xf3, 0xe4, 0x90, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 12) SET_OFFROAD_COLOR(self->offroadColors[7], 0x46, 0x41, 0x32, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 26) SET_OFFROAD_COLOR(self->offroadColors[7], 0xf1, 0xdb, 0x9f, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 30) SET_OFFROAD_COLOR(self->offroadColors[7], 0x9f, 0x61, 0x57, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 24) SET_OFFROAD_COLOR(self->offroadColors[7], 0xd8, 0xc7, 0x8d, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 39) SET_OFFROAD_COLOR(self->offroadColors[7], 0xd8, 0xc7, 0x8d, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 40) SET_OFFROAD_COLOR(self->offroadColors[7], 0xff, 0xe0, 0xb0, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 14) SET_OFFROAD_COLOR(self->offroadColors[7], 0xcf, 0xb7, 0x55, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 2) SET_OFFROAD_COLOR(self->offroadColors[7], 0x45, 0x75, 0x55, 0x80)
    else SET_OFFROAD_COLOR(self->offroadColors[7], 0xf3, 0xe4, 0x78, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 18) SET_OFFROAD_COLOR(self->offroadColors[8], 0x69, 0x50, 0x34, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 29) SET_OFFROAD_COLOR(self->offroadColors[8], 0x75, 0x55, 0x33, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 19) SET_OFFROAD_COLOR(self->offroadColors[8], 0x6f, 0x57, 0x39, 0xff)
    else SET_OFFROAD_COLOR(self->offroadColors[8], 0xb7, 0x90, 0x54, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 21) SET_OFFROAD_COLOR(self->offroadColors[9], 0xe7, 0xb8, 0x57, 0xff)
    else SET_OFFROAD_COLOR(self->offroadColors[9], 0xf3, 0xe4, 0x85, 0xc8)
    SET_OFFROAD_COLOR(self->offroadColors[10], 0xb7, 0x9a, 0x87, 0xc8)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 18) SET_OFFROAD_COLOR(self->class_0x1e4[0], 0x52, 0x5b, 0x43, 0xff)
    else SET_OFFROAD_COLOR(self->class_0x1e4[0], 0x74, 0x4d, 0x00, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 0) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x3c, 0xa0, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 1) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x64, 0xe7, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 2) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x44, 0xca, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 11) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x8c, 0x78, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 15) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x28, 0xb9, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 29) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x49, 0x9e, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 22) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x32, 0xb9, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 31) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x3f, 0xb7, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 28) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x5a, 0xaf, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 26) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x55, 0xa7, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 17) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x55, 0xaa, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 16) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x9e, 0xe7, 0x30, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 23) SET_OFFROAD_COLOR(self->offroadColors2[0], 0xcf, 0xcf, 0x3f, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 12) SET_OFFROAD_COLOR(self->offroadColors2[0], 0x6b, 0x4d, 0x2f, 0xff)
    else SET_OFFROAD_COLOR(self->offroadColors2[0], 0x6e, 0xc3, 0x32, 0xff)
    SET_OFFROAD_COLOR(self->offroadColors[11], 0xf3, 0xe4, 0x78, 0xff)
    SET_OFFROAD_COLOR(self->offroadColors[12], 0xb7, 0x90, 0x54, 0xff)
    SET_OFFROAD_COLOR(self->offroadColors[13], 0xff, 0xd0, 0x6d, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 29) SET_OFFROAD_COLOR(self->class_0x1e4[1], 0x63, 0x4b, 0x2d, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 23) SET_OFFROAD_COLOR(self->class_0x1e4[1], 0x70, 0x45, 0x00, 0xff)
    else if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 12) SET_OFFROAD_COLOR(self->class_0x1e4[1], 0x6e, 0x27, 0x00, 0xff)
    else SET_OFFROAD_COLOR(self->class_0x1e4[1], 0x63, 0x4b, 0x2d, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 5) SET_OFFROAD_COLOR(self->offroadColors2[1], 0x3c, 0xc3, 0x00, 0xff)
    else SET_OFFROAD_COLOR(self->offroadColors2[1], 0x27, 0x87, 0x00, 0xff)
    SET_OFFROAD_COLOR(self->offroadColors[14], 0xbb, 0x86, 0x30, 0xff)
    if (EffectPlayer_getCourseId(EffectPlayer_getRacedata()) == 19) SET_OFFROAD_COLOR(self->offroadColors[15], 0xe7, 0xb2, 0x5f, 0x64)
    else SET_OFFROAD_COLOR(self->offroadColors[15], 0xe7, 0xc0, 0x6f, 0x96)
    SET_OFFROAD_COLOR(self->offroadColors2[3], 0x50, 0xf0, 0x00, 0xff)
}
#undef SET_OFFROAD_COLOR

extern "C" void fn_1_1A21F8(Player* self) {
    self->pochaModel = newModel();
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "pocha.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->pochaModel, "pocha", &file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 0, file, "pocha", 0, 0, 0, 9, 0);
    if (spInstance__Q26System10RaceConfig->course == 29) {
        linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 1, file, "pocha_Or", 1, 0, 0, 9, 0);
    } else {
        linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 1, file, "pocha", 1, 0, 0, 9, 0);
    }
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaModel, 2, file, "pocha", 2, 0, 0, 9, 0);
}

extern "C" void fn_1_1A2368(Player* self) {
    prepareAllAnimations__13ModelDirectorFv(self->pochaModel);
    self->pochaModel->setVisible(false);
}

extern "C" void fn_1_1A23B0(Player* self) {
    self->pochaYoganModel = newModel();
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 1, "pochaYogan.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->pochaYoganModel, "pochaYogan", &file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 0, file, "pochaYogan", 0, 0, 0, 9, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 1, file, "pochaYogan", 1, 0, 0, 9, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->pochaYoganModel, 2, file, "pochaYogan", 2, 0, 0, 9, 0);
}

extern "C" void fn_1_1A24CC(Player* self) {
    prepareAllAnimations__13ModelDirectorFv(self->pochaYoganModel);
    self->pochaYoganModel->setVisible(false);
}

extern "C" void fn_1_1A2514(Player* self) {
    loadIce(self);
}

extern "C" void fn_1_1A2598(Player* self) {
    self->iceModel->setVisible(false);
}

extern "C" void fn_1_81634(KartPlayer*);
extern "C" void fn_1_1A25B0(Player* self) {
    if (self->unknown_0x79) {
        if (!self->isGhost) {
            fn_1_19BF04(self);
            fn_1_19C2E8(self);
        }
        self->unknown_0x79 = 0;
    }
    if (self->unknown_0x7A) self->unknown_0x7A = 0;
    self->unknown_0x64 = -1;
    if (self->isGalaxyColosseum) self->unknown_0x10C = 0;
    if (self->unknown_0x7B) {
        fn_1_19C388(self);
        self->iceModel->setVisible(false);
        self->unknown_0x7B = 0;
        fn_1_81634(self->kartPlayer);
        self->unknown_0x794 = 0;
    }
    if (self->unknown_0x7C) self->unknown_0x7C = false;
}

extern "C" void fn_1_1A28AC(Player* self) {
    if (self->unknown_0x7A) self->unknown_0x7A = 0;
    self->unknown_0x64 = -1;
    if (self->isGalaxyColosseum) self->unknown_0x10C = 0;
    if (self->unknown_0x7B) {
        fn_1_19C388(self);
        self->iceModel->setVisible(false);
        self->unknown_0x7B = 0;
        fn_1_81634(self->kartPlayer);
        self->unknown_0x794 = 0;
    }
    if (self->unknown_0x7C) self->unknown_0x7C = false;
}

extern "C" void fn_1_1A29F8(Player* self) {
    if (self->isDisabled[2] || sInstance__Q27Effects3Mgr->disabled) return;
    const u32* flags = self->kartPlayer->flags();
    bool left = (flags[1] >> 13) & 1;
    bool right = (flags[1] & 0x1000000) != 0;
    if (!self->unknown_0x91) {
        int vehicle = self->isBike;
        if (vehicle == 0) {
            fn_1_1922EC(self);
        } else if (vehicle == 1) {
            if (left) fn_1_192EB8(self, 1);
            else if (right) fn_1_192EB8(self, -1);
            else fn_1_192EB8(self, 0);
        }
    } else {
        int vehicle = self->isBike;
        if (vehicle == 0) {
            fn_1_1919BC(self);
        } else if (vehicle == 1) {
            if (left) {
                fn_1_192D84(self, 1);
                fn_1_192DD0(self, -1);
                fn_1_192DD0(self, 0);
            } else if (right) {
                fn_1_192D84(self, -1);
                fn_1_192DD0(self, 1);
                fn_1_192DD0(self, 0);
            } else {
                fn_1_192D84(self, 0);
                fn_1_192DD0(self, -1);
                fn_1_192DD0(self, 1);
            }
        }
    }
    if (self->isBike == 0) fn_1_1923CC(self);
    else if (self->isBike == 1) fn_1_193000(self);
    self->unknown_0x90 = 1;
}

extern "C" void fn_1_1A2F48(Player* self, bool disabled) {
    if (self->rk_raceEffects[44]->isActive()) self->rk_raceEffects[44]->setDisableDraw(disabled);
    if (self->rk_raceEffects[46]->isActive()) self->rk_raceEffects[46]->setDisableDraw(disabled);
}

extern "C" void fn_1_1A302C(Player* self) {
    if (self->isLiveView) return;
    if (self->isDKSC && spInstance__Q26System10RaceConfig->screenCount == 1 && self->screenIdx != -1) fn_1_19C768(self);
    fn_1_18F068(self);
    fn_1_18F2DC(self);
    fn_1_18F564(self);
}

static inline void setPlayerScale(Player* self, const float& factor, const float& scale) {
    Vec3 scaled;
    Vec3 unit(ONE, ONE, ONE);
    VectorOutput::Vec3_scale(&scaled, &unit, factor);
    self->playerScale.set(scaled);
    Vec2 result;
    Vec2 unit2 = {ONE, ONE};
    Vec2_multiplyByScalar(&result, &unit2, scale);
    self->unknown_0x738.x = result.x;
    self->unknown_0x738.y = result.y;
}
extern "C" __declspec(noinline) void fn_1_1A30A8(Player* self) {
    if (self->isSquishedByNotACar) {
        self->unknown_0xB0 = true;
        setPlayerScale(self, self->float_0xABC[2], self->float_0xABC[2]);
    } else {
        self->unknown_0xB0 = __fabsf(self->playerScale.y - ONE) >= 0.05f;
        bool scaledX = __fabsf(self->playerScale.x - ONE) >= 0.05f;
        if (self->unknown_0xB0 && !scaledX) {
            float height = self->playerScale.y;
            float minimum = self->float_0xABC[2];
            if (height < minimum) setPlayerScale(self, minimum, self->float_0xABC[2]);
            else setPlayerScale(self, height, self->playerScale.y);
        } else {
            setPlayerScale(self, self->playerScale.x, self->playerScale.x);
        }
    }
}

extern "C" __declspec(noinline) void EffectPlayer_setGessoEffectsVisibility(Player* self, bool disabled) {
    if (self->rk_raceEffects[44]) self->rk_raceEffects[44]->setDisableDraw(disabled);
    if (self->rk_raceEffects[45]) self->rk_raceEffects[45]->setDisableDraw(disabled);
    if (self->rk_raceEffects[46]) self->rk_raceEffects[46]->setDisableDraw(disabled);
    if (self->rk_raceEffects[47]) self->rk_raceEffects[47]->setDisableDraw(disabled);
    if (self->rk_raceEffects[49]) self->rk_raceEffects[49]->setDisableDraw(disabled);
    if (self->rk_raceEffects[48]) self->rk_raceEffects[48]->setDisableDraw(disabled);
    if (self->rk_raceEffects[50]) self->rk_raceEffects[50]->setDisableDraw(disabled);
    if (self->rk_raceEffects[51]) self->rk_raceEffects[51]->setDisableDraw(disabled);
}

extern "C" __declspec(noinline) void EffectPlayer_updateGessoEffectsVisibility(Player* self) {
    if (!self->isLiveView) {
        if (self->unknown_0xF8) EffectPlayer_setGessoEffectsVisibility(self, true);
        else if (self->unknown_0xF9) EffectPlayer_setGessoEffectsVisibility(self, false);
    } else {
        if (self->unknown_0xF8) EffectPlayer_setGessoEffectsVisibility(self, true);
        else if (self->unknown_0xF9 && self->unknown_0xFA) EffectPlayer_setGessoEffectsVisibility(self, false);
        if (self->unknown_0xFD) EffectPlayer_setGessoEffectsVisibility(self, true);
        else if (self->unknown_0xFC && !self->unknown_0xF6) EffectPlayer_setGessoEffectsVisibility(self, false);
    }
}

// virtual function table
extern "C" void* lbl_1_data_F394[] = {0, 0, (void*)EffectPlayer_destroy};
