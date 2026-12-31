// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#define EGG_VECTOR3F_DESTRUCTOR
#define COLINFO_PARTIAL_DTOR_OUTLINE
#define OBJECT_GET_ID_OUTLINE
#define NW4R_MATH_BROADWAY

#include "KartCollide.hpp"
#include "RKGeom.hpp"

#include <enemy/AI.hpp>
#include <geo/MapObjManager.hpp>
#include <geo/Object.hpp>
#include <geo/ObjectCollidable.hpp>
#include <item/ItemManager.hpp>
#include <kart/KartHalfPipe.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartScale.hpp>
#include <kart/KartPhysics.hpp>
#include <system/CourseMap.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

extern EGG::Vector3f lbl_802A4100;
extern EGG::Vector3f lbl_802A4148;
extern "C" {
extern EGG::Vector3f RKSystem_ex;
extern EGG::Vector3f VEC_INFINITY;
extern Field::ColInfoPartial* gColInfo;
extern u32* const lbl_1_rodata_16FAC;
extern Kart::KartCollide* lbl_1_bss_41F8;
extern void* sInstance__Q27Effects3Mgr;
extern const char lbl_1_data_2B24[];
extern const char lbl_1_data_2B00[];
extern void* spInstance__13DriverManager;

void VWarning(const char* file, int line, const char* msg, ...);
f32 FrSqrt(f32 x);
EGG::Vector3f Vec3_scale(const EGG::Vector3f&, f32);
EGG::Vector3f Vec3_add(const EGG::Vector3f&, const EGG::Vector3f&);
void VEC3_fromCross(EGG::Vector3f*, const EGG::Vector3f*, const EGG::Vector3f*);
void fn_1_80068(Kart::KartObjectProxy&, s32, f32, bool);
void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
void KartObjectProxy_playCharacterSound(Kart::KartObjectProxy&, u32);
f32 KartObjectProxy_getTriggersCollisionRadius(Kart::KartObjectProxy*);
void fn_1_80984(Kart::KartObjectProxy&, const EGG::Vector3f&);
const EGG::Vector3f& KartObjectProxy_getBodyMatCol1_80590CD0(Kart::KartObjectProxy&);
const EGG::Vector3f& PlayerPointers_getMalCol2(Kart::KartObjectProxy&);
void KartObjectProxy_setCamera(Kart::KartObjectProxy&);
void KartObjectProxy_stopCameraMovAndRotation(Kart::KartObjectProxy&);
void KartObjectProxy_updateCameraOnOOBHit(Kart::KartObjectProxy&);
void fn_1_813D0(Kart::KartObjectProxy&, s32);
void fn_1_81474(Kart::KartObjectProxy&, u8, s32);
void KartObjectProxy_incrementItemsCollisionCount(void*);
void KartObjectProxy_setLightObjIdx(Kart::KartObjectProxy&, u32);
void fn_1_715F4(Kart::KartMove*);
void fn_1_196074(void*, const EGG::Vector3f&, u8);
void fn_1_19A930(void*);
void fn_1_19AE20(void*);
void fn_1_19B2FC(void*, u32*, bool);
void EffectPlayer_triggerPochaEffect(void*, u32*);
void fn_1_1F8790(Kart::KartSnd*, u32);
void AudioKartActor_playHornSound(Kart::KartSnd*, Kart::KartSnd*);
s32 PlayerPointers_isBike(Kart::KartObjectProxy*);
void fn_1_2C1614(void*);
void fn_1_2C35B8(Kart::KartModel*, const EGG::Vector3f&, s32, s32);
void fn_1_355164(void*, u8);
void fn_1_355180(void*, f32);
void clearBoost__Q24Kart8KartMoveFv(Kart::KartMove*, bool);
void clearBoost__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy&, bool);
bool activateShrink__Q24Kart8KartMoveFv(Kart::KartMove*);
void PlayerSub18_findCollisionInner(Kart::KartCollide*, u8, Kart::KartDynamics*,
                                    Kart::HitboxGroup*, const EGG::Quatf&, const EGG::Vector3f&,
                                    bool, const EGG::Vector3f&, f32, f32);
void fn_1_A6F04(Kart::KartCollide*, Kart::KartDynamics*, Kart::HitboxGroup*, bool, bool, f32, f32);
EGG::Vector3f VEC3_sub(const EGG::Vector3f&, const EGG::Vector3f&);
s32 getOobWipeState__Q24Kart10KartObjectCFv(Kart::KartObjectProxy&);

void PlayerSub18_processTriggers(Kart::KartCollide*, u32*);
void fn_1_5F388(Kart::KartCollide*, u32*);
void PlayerSub18_checkPlayerCollision(Kart::KartCollide*, Kart::KartObjectProxy*);
void fn_1_609F4(Kart::KartCollide*, Kart::KartObjectProxy*, Kart::KartObjectProxy*,
                const EGG::Vector3f&, const EGG::Vector3f&, f32);
bool fn_1_60E80(EGG::Vector3f&, f32*, const EGG::Vector3f&, const EGG::Vector3f&, f32, f32);
void fn_1_61024(Kart::KartCollide*);
void fn_1_61048(Kart::KartCollide*);
void fn_1_610D0(Kart::KartCollide*, u32*, bool);
bool fn_1_611BC(Kart::KartCollide*, u32*, u32*, bool);
void PlayerSub18_checkOob(Kart::KartCollide*);
void fn_1_61520(Kart::KartCollide*, u32*, const EGG::Vector3f&, bool);
void fn_1_618A8(Kart::KartCollide*);
void fn_1_61950(Kart::KartCollide*);
void fn_1_619E4(Kart::KartCollide*, u32*, bool);
void PlayerSub18_checkObjectCollision(Kart::KartCollide*);
EGG::Vector3f fn_1_62190(void*, s32) NEVER_INLINE;
void PlayerSub18_checkItemCollision(Kart::KartCollide*);
void fn_1_627E0(Kart::KartCollide*, Item::ItemObj*, bool);
void PlayerSub18_findCollision(Kart::KartCollide*);
void fn_1_62B98(Kart::KartCollide*);
void PlayerSub18_initHitboxes(Kart::KartCollide*);
s32 PlayerSub18_handleNoopCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleBananaCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleShellCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleBlueShellCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleBombCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleMushroomCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleStarCollision(Kart::KartCollide*, void*);
s32 PlayerSub18_handleFibCollision(Kart::KartCollide*, void*);
s32 fn_1_63010(Kart::KartCollide*, s32);
s32 fn_1_63018(Kart::KartCollide*, s32);
s32 fn_1_63020(Kart::KartCollide*, s32);
s32 fn_1_63028(Kart::KartCollide*, s32);
s32 fn_1_63030(Kart::KartCollide*, s32);
s32 fn_1_63038(Kart::KartCollide*, s32);
s32 fn_1_63040(Kart::KartCollide*, s32);
EGG::Vector3f fn_1_630B0(void*, s32) NEVER_INLINE;
EGG::Vector3f fn_1_6316C(const Field::ObjectCollisionBase*) NEVER_INLINE;
s32 fn_1_63188(Kart::KartCollide*, s32);
s32 fn_1_631F8(Kart::KartCollide*, s32);
s32 fn_1_63200(Kart::KartCollide*, s32);
s32 fn_1_63208(Kart::KartCollide*, s32);
s32 fn_1_63220(Kart::KartCollide*, s32);
s32 fn_1_63228(Kart::KartCollide*, s32);
s32 fn_1_63230(Kart::KartCollide*, s32);
s32 fn_1_63238(Kart::KartCollide*, s32);
s32 fn_1_63288(Kart::KartCollide*, s32);
s32 fn_1_63314(Kart::KartCollide*, s32);
s32 fn_1_633A0(Kart::KartCollide*, s32);
s32 fn_1_633DC(Kart::KartCollide*, s32);
s32 fn_1_63404(Kart::KartCollide*, s32);
s32 fn_1_63470(Kart::KartCollide*, s32);
s32 fn_1_63678(Kart::KartCollide*, s32);
void PlayerSub18_activateOob(Kart::KartCollide*, bool, u32*, bool, bool);
void fn_1_63B10(Kart::KartCollide*, bool, bool, bool);
void PlayerSub18_updateRespawn(Kart::KartCollide*);
}

typedef s32 (Kart::KartCollide::*ObjReactionFn)(s32);
typedef s32 (Kart::KartCollide::*ItemReactionFn)(Item::ItemObj*);
extern "C" ObjReactionFn lbl_1_data_294C[];
extern "C" ItemReactionFn lbl_1_data_2898[];

struct BoundBox3f {
  nw4r::math::VEC3 minPos;
  nw4r::math::VEC3 maxPos;
  inline void sum(EGG::Vector3f& out) const { nw4r::math::VEC3Add(&out, static_cast<const EGG::Vector3f*>(&minPos), static_cast<const EGG::Vector3f*>(&maxPos)); }
};
struct Ks84 {
  u8 pad[0x84];
  u16 bits;
  inline bool has(u8 i) const { return (bits & (1 << i)) != 0; }
  inline void setBit(u8 i) { bits |= 1 << i; }
};

extern "C" {
bool fn_1_5EB40(Kart::KartCollide*, BoundBox3f&, BoundBox3f&,
                Kart::KartObjectProxy*);
}

namespace {

struct KartActionAccess {
  virtual void vf08();
  virtual bool start(s32 action, s32 a, s32 b, s32 c, s32 d, s32 e);
  u8 _04[0x30 - 0x04];
  EGG::Vector3f hitDepth; // 0x30
  u8 _3c[0x48 - 0x3c];
  EGG::Vector3f vel; // 0x48
  u8 _54[0xcc - 0x54];
  u16 flags; // 0xcc
};

struct KartActionBase {
  u8 _00[0x0c];
};

struct KartActionVtblWrap : public KartActionBase {
  virtual void vf08();
  virtual bool start(s32 action, s32 a, s32 b, s32 c, s32 d, s32 e);
};

struct ObjColKartAccess {
  virtual void vf08();
  virtual void vf0c();
  virtual s32 checkCollision(const EGG::Matrix34f& pose, const EGG::Vector3f& speed);
};

struct EffectMgrAccess {
  u8 _00[0x68];
  void** players; // 0x68
};

struct KartSndAccess {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3c();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4c();
  virtual void vf50();
  virtual void vf54();
  virtual void vf58();
  virtual void vf5c();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual void vf9c();
  virtual void vfa0();
  virtual void vfa4();
  virtual void vfa8();
  virtual void vfac();
  virtual void vfb0();
  virtual void vfb4();
  virtual void vfb8();
  virtual void vfbc();
  virtual void vfc0();
  virtual void vfc4();
  virtual void vfc8();
  virtual void vfcc();
  virtual void vfd0();
  virtual void vfd4();
  virtual void vfd8();
  virtual void vfdc();
  virtual void playSfxE0(s32 id, f32 arg);
  virtual void playSfxE4(s32 id, f32 arg);
};

struct RaceModeBattleAccess {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void onBattleHit(u8 victim, u8 attacker); // 0x2c
  virtual void vf30(u8 a, u8 b); // 0x30
  virtual void onBattleSelfHit(u8 victim); // 0x34
  virtual bool vf38(u8 playerIdx); // 0x38
  u32 _04;
  u32 missionScore; // 0x08
};

struct DriverAccess {
  u8 _00[0x0c];
  void* _0c;
};

struct DriverMgrAccess {
  u8 _00[0x10];
  DriverAccess* drivers[12]; // 0x10
};

static inline f32 maxF(f32 a, f32 b) {
  return a > b ? a : b;
}

static inline f32 eggSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

static inline bool doSphereVsSphere(EGG::Vector3f& outDir, f32* outDepth,
                                    const EGG::Vector3f& posA, const EGG::Vector3f& posB,
                                    f32 rA, f32 rB) {
  bool hit = false;
  outDir = VEC3_sub(posB, posA);
  f32 rSum = rA + rB;
  f32 distSq = outDir.x * outDir.x + outDir.y * outDir.y + outDir.z * outDir.z;
  f32 rSumSq = rSum * rSum;
  if (rSumSq - distSq > 0.0f) {
    f32 dist = eggSqrt(distSq);
    *outDepth = eggSqrt(rSumSq) - dist;
    outDir.normalise();
    hit = true;
  }
  return hit;
}

static inline bool doSphereVsSphereLoop(EGG::Vector3f& outDir, f32* outDepth,
                                        const EGG::Vector3f& posA, const EGG::Vector3f& posB,
                                        f32 rB, f32 rA) {
  bool hit = false;
  outDir = VEC3_sub(posB, posA);
  f32 rSum = rA + rB;
  f32 rSumSq = rSum * rSum;
  f32 distSq = outDir.x * outDir.x + outDir.y * outDir.y + outDir.z * outDir.z;
  if (rSumSq - distSq > 0.0f) {
    f32 dist = eggSqrt(distSq);
    *outDepth = eggSqrt(rSumSq) - dist;
    outDir.normalise();
    hit = true;
  }
  return hit;
}

static inline void doPlayItemBreakSfx(Kart::KartCollide* self, Item::ItemObj* item,
                                      bool sameTeam) {
  s32 kind = item->mObjId;
  if ((kind >= 0 && 2 >= kind) || kind == 7) {
    if (sameTeam || self->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD) ||
        self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET) ||
        self->kartState()->on(Kart::KART_FLAG_MEGA)) {
      reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE4(0x10f, 0.0f);
    }
  }
}

static inline bool isBattleMode(System::RaceConfig* rc) {
  System::RaceConfig::Settings::GameMode mode = rc->mRaceScenario.mSettings.mGameMode;
  return mode == System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}
static inline bool isBattleMode() { return isBattleMode(System::RaceConfig::spInstance); }
static inline bool isBattleModeDirect() {
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  return rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

static inline void notifyMissionHit(System::RaceManager* rm, u8 ownerIdx) {
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)*reinterpret_cast<u16*>(reinterpret_cast<u8*>(rc) + 0xb9e) == 0xb) {
    RaceModeBattleAccess* rmMission = reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode);
    if ((s32)ownerIdx < 1 || rmMission->vf38(ownerIdx)) {
      rmMission->missionScore++;
    }
  }
}

static inline bool isSameTeam(System::RaceConfig* rc, u8 a, u8 b) {
  s32 ta = rc->mRaceScenario.getPlayerTeam(a);
  if (ta == 2) {
    return false;
  }
  s32 tb = rc->mRaceScenario.getPlayerTeam(b);
  if (tb == 2) {
    return false;
  }
  return ta == tb;
}

struct BitFlag32 {
  u32 bits;
  bool on(u32 m) const { return (bits & m) != 0; }
  void set(u32 m) { bits |= m; }
  void reset(u32 m) { bits &= ~m; }
  void change(u32 m, bool v) {
    if (v) {
      set(m);
    } else {
      reset(m);
    }
  }
};

static inline void notifyBattleSelfHit(System::RaceManager* rm, u8 playerIdx) {
  System::RaceConfig::Settings::GameMode gameMode =
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (gameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(playerIdx);
    } else if (battleType == 1) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(playerIdx);
    }
  } else if (!(gameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               gameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(playerIdx);
    } else if (battleType == 1) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(playerIdx);
    }
  }
}

static inline void notifyBattleHit(System::RaceManager* rm, u8 victim, u8 attacker) {
  System::RaceConfig::Settings::GameMode gameMode =
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (gameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(victim, attacker);
    } else if (battleType == 1) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(victim, attacker);
    }
  } else if (!(gameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               gameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(victim, attacker);
    } else if (battleType == 1) {
      reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(victim, attacker);
    }
  }
}

template <bool useVf30>
static inline void dispatchPlayerBattleHit(System::RaceManager* rm, u8 a, u8 b) {
  RaceModeBattleAccess* battle = reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode);
  if (useVf30) {
    battle->vf30(a, b);
  } else {
    battle->onBattleHit(a, b);
  }
}

template <bool useVf30>
static inline void notifyPlayerBattleHit(System::RaceManager* rm, u8 a, u8 b) {
  System::RaceConfig::Settings::GameMode gameMode;
  System::RaceConfig* config = System::RaceConfig::spInstance;
  gameMode = config->mRaceScenario.mSettings.mGameMode;
  if (gameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = config->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      dispatchPlayerBattleHit<useVf30>(rm, a, b);
    } else if (battleType == 1) {
      dispatchPlayerBattleHit<useVf30>(rm, a, b);
    }
  } else if (!(gameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               gameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = config->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      dispatchPlayerBattleHit<useVf30>(rm, a, b);
    } else if (battleType == 1) {
      dispatchPlayerBattleHit<useVf30>(rm, a, b);
    }
  }
}
template <bool useVf30>
static inline void notifyBattleHitR(u8 a, u8 b) {
  System::RaceManager* rm = System::RaceManager::spInstance;
  // volatile only for the registers: a plain read compiles to the same instructions with other register numbers.
  System::RaceConfig* config = static_cast<System::RaceConfig* volatile&>(System::RaceConfig::spInstance);
  System::RaceConfig::Settings::GameMode gameMode = config->mRaceScenario.mSettings.mGameMode;
  if (gameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = config->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) dispatchPlayerBattleHit<useVf30>(rm, a, b);
    else if (battleType == 1) dispatchPlayerBattleHit<useVf30>(rm, a, b);
  } else if (!(gameMode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               gameMode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = config->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) dispatchPlayerBattleHit<useVf30>(rm, a, b);
    else if (battleType == 1) dispatchPlayerBattleHit<useVf30>(rm, a, b);
  }
}

struct RawVec3KC { u32 w[3]; };
static inline void calcProjLatWith(EGG::Vector3f& projectedDirection,
                                   Kart::KartObjectProxy* kartProxy,
                                   const EGG::Vector3f& inputDirection,
                                   EGG::Vector3f& lateralAxis) {
  kartProxy->getBodyForward(lateralAxis);
  VEC3_perpInPlane(lateralAxis, lateralAxis, kartProxy->kartMove()->dir(), true);
  RKGeom::projUnit(projectedDirection, inputDirection, lateralAxis);
  projectedDirection.normalise();
}


static inline bool isPlayerColDisabled(Kart::KartObjectProxy& p) {
  return (p.kartState()->field(1) & 0x00000102U) != 0 ||
         (p.kartState()->field(2) & 0x020C6000U) != 0 ||
         p.isGhost() ||
         (p.kartState()->field(1) & 0x18U) != 0 ||
         (p.kartState()->field(2) & 0x100U) != 0 ||
         (p.kartState()->on(Kart::KART_FLAG_CRUSHED) &&
          p.kartState()->on(Kart::KART_FLAG_CRUSHED_2)) ||
         p.kartState()->on(Kart::KART_FLAG_AFTER_CANNON);
}

static inline bool isMushroomStealBlocked(Kart::KartState* ks) {
  return (ks->field(1) & 0x00000102U) != 0 || (ks->field(2) & 0x020C6000U) != 0 ||
         (ks->field(0) & 0x10U) != 0 || (ks->field(4) & 0x80U) != 0 ||
         (ks->field(1) & 0x80000019U) != 0 || (ks->field(2) & 0x0A008000U) != 0;
}
static inline bool chkSt1(Kart::KartObjectProxy* p) {
  return (p->kartState()->field(1) & 0x00000102U) != 0 || (p->kartState()->field(2) & 0x020C6000U) != 0;
}
static inline bool chkSt2(Kart::KartObjectProxy* p) {
  return chkSt1(p) || (p->kartState()->field(0) & 0x10U) != 0;
}
static inline bool chkSt3(Kart::KartObjectProxy* p) {
  return chkSt2(p) || (p->kartState()->field(4) & 0x80U) != 0;
}
static inline bool chkSt4(Kart::KartObjectProxy* p) {
  return chkSt3(p) || (p->kartState()->field(1) & 0x80000019U) != 0;
}
static inline bool isMushroomStealBlockedP(Kart::KartObjectProxy* p) {
  return chkSt4(p) || (p->kartState()->field(2) & 0x0A008000U) != 0;
}

static inline void doCheckNonDirSurface(Kart::KartCollide* self, u32* colTypeMask) {
  if (Field::lookupCollisionEntry(colTypeMask, 0x20e80fffU)) {
    KartObjectProxy_setLightObjIdx(*self, (Field::closestCollisionEntry->attribute >> 8) & 7);
  }
  if ((*colTypeMask & 0xd010f000U) != 0) {
    self->surfaceFlags |= SURF_FLAG_WALL;
  }
  if ((*colTypeMask & 0x00000400U) != 0) {
    self->surfaceFlags |= SURF_FLAG_SOLID_OOB;
  }
}

static inline void doCheckWallFallBoundary(Kart::KartCollide* self) {
  if (self->kartState()->field(0) & 0x60) {
    u32 maskOut = 0;
    f32 radius = self->boundingRadius;
    if (Field::CourseModel::spInstance->checkSphereCachedPartialPush(
            self->getPos(), VEC_INFINITY, 0x00010000U, gColInfo, &maskOut, radius, 0)) {
      fn_1_619E4(self, &maskOut, true);
    }
  }
}

static inline void doCheckOobArea(Kart::KartCollide* self) {
  s16 curIdx = self->oobAreaIdx;
  const EGG::Vector3f& pos = self->getPos();
  s16 idx = System::CourseMap::instance()->findArea(pos, curIdx, 10);
  if (idx >= 0) {
    self->oobAreaIdx = idx;
    if (!self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
      KartObjectProxy_setCamera(*self);
      PlayerSub18_activateOob(self, false, nullptr, false, false);
    }
  }
}

static inline bool testBit5Ref(const u32& w) {
  return (w & 0x20U) != 0;
}

static inline bool testBit22Ref(const u32& w) {
  return (w & 0x00400000U) != 0;
}

static inline void calcBodyCol(Kart::KartCollide* self, Kart::HitboxGroup* hGroup,
                               const EGG::Quatf& rot) {
  const EGG::Vector3f* softWallNrm = &self->kartState()->softWallNrm();
  bool hwg = testBit5Ref(*reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(*reinterpret_cast<Kart::KartState* volatile*>(
          reinterpret_cast<u8*>(
              *reinterpret_cast<Kart::KartAccessor**>(reinterpret_cast<u8*>(self) + 4)) +
          4)) +
      0x10));
  f32 totalScale;
  f32 sinkDepth;
  sinkDepth = self->kartBody()->getSinkDepth();
  totalScale = self->kartMove()->totalScale();
  const EGG::Vector3f& scale = self->getScale();
  Kart::KartDynamics* dyn = self->kartDynamics();
  u8 idx = self->getPlayerIdx();
  PlayerSub18_findCollisionInner(self, idx, dyn, hGroup, rot, scale, hwg, *softWallNrm, totalScale,
                                 sinkDepth);
}

static inline void doCalcRebound(Kart::KartCollide* self) {
  (void)self->kartPhysics();
  f32 reboundVelAdd =
      (self->inRespawn() || self->kartState()->on(Kart::KART_FLAG_BOOST) ||
       self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) ||
       self->kartState()->on(Kart::KART_FLAG_ZIPPER_INVISIBLE_WALL) ||
       self->kartState()->on(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL) ||
       self->kartState()->on(Kart::KART_FLAG_HALFPIPE_RAMP))
          ? 0.0f
          : 0.05f;
  bool fastFall = reboundVelAdd > 0.0f &&
                  self->kartState()->on(Kart::KART_FLAG_ALL_WHEELS_COLLISION) &&
                  self->kartDynamics()->speed.y < -50.0f;
  Kart::KartState* ks = self->kartState();
  bool disableYSus = testBit22Ref(ks->field(2));
  f32 reboundScalar = ks->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) ? 0.3f : 0.01f;
  Kart::KartPhysics* phys = self->kartPhysics();
  Kart::KartDynamics* dyn = self->kartDynamics();
  fn_1_A6F04(self, dyn, phys->mpHitboxGroup, fastFall, !disableYSus, reboundScalar, reboundVelAdd);
}

static inline f32 constOne() {
  return 1.0f;
}

} // namespace

using namespace Field;

namespace Kart {
__declspec(weak) void KartScale::startCrush() {
  mCrush.mFrame = 0.0f;
  mCrush.mScale.x = 1.0f;
}

KartCollide::KartCollide() {
  this->boundingRadius = 100.0f;
  this->surfaceFlags = 0;
  this->kartCollideArea = new KartCollideArea();
}

struct _Dummy {
  ~_Dummy();
};
_Dummy::~_Dummy() {}


void KartCollide::init() {
  this->kartCollideArea->init();
  this->updateBbox();
  this->playerBumpTimer = 0;
  _1c = 0.8f;
  _20.setZero();
  this->surfaceFlags = 0;
  this->tangentOff.setZero();
  this->movement.setZero();
  this->respawnTimer = 0;
  this->solidOobTimer = 0;
  this->someLightningTimer = 0;
  _50 = 0.0f;
  this->suspBottomHeightNonSoftWall = 0.0f;
  this->suspBottomHeightSoftWall = 0.0f;
  this->someNonSoftWallTimer = 0;
  this->someSoftWallTimer = 0;
  this->someAngVel3FrameTimer = 0;
  this->someYawAngVel = 0.0f;
  _68 = 0.0f;
  this->oobAreaIdx = -1;
  _70 = 0.0f;
}

void KartCollide::updateBbox() {
  this->boundingRadius = this->hitboxGroup()->getBoundingRadius() * this->kartMove()->hitboxScale();
}

void KartCollide::processBody(KartCollisionInfo& kartColInfo, const Hitbox& hitbox, const Field::ColInfo& colInfo, u32* colTypeMask) {
  this->processMovingWater(kartColInfo, colTypeMask);

  //bool hasWallCol = this->processWall(kartColInfo, colInfo, colTypeMask); // regswap
  bool hasWallCol;
  if (Field::lookupCollisionEntry(colTypeMask, KCL_TYPE_PLAYER_WALL_CAT1)) {
    u32 wallKclType = KCL_ATTRIBUTE_TYPE(Field::closestCollisionEntry->attribute);
    u32 wallKclVariant = KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute);

    if (Field::lookupCollisionEntry(colTypeMask, KCL_TYPE_PLAYER_WALL_CAT2)) {
      kartColInfo.wallKclType = wallKclType;
      kartColInfo.wallKclVariant = wallKclVariant;
      if ((Field::closestCollisionEntry->attribute & KCL_SOFT_WALL_MASK) != 0) {
        kartColInfo.flags |= COL_FLAG_SOFT_WALL;
      }
    }
    hasWallCol = true;
  } else {
    hasWallCol = false;
  }

  this->processFloor(kartColInfo, hitbox, colInfo, colTypeMask, false);
  if (hasWallCol) {
    this->checkNeighborhood(kartColInfo, hitbox, colInfo);
  }

  this->processCannon(colTypeMask);
}

void KartCollide::processWheels(KartCollisionInfo& kartColInfo, const Hitbox& hitbox, const Field::ColInfo& colInfo, u32* colTypeMask) {
  this->processMovingWater(kartColInfo, colTypeMask);
  this->processFloor(kartColInfo, hitbox, colInfo, colTypeMask, true);
}

void KartCollide::processMovingWater(KartCollisionInfo& kartColInfo, u32* colTypeMask) {
  if (Field::lookupCollisionEntry(colTypeMask, KCL_MOVING_WATER_MASK)) {
    kartState()->set(KART_FLAG_STICKY_ROAD);
    s32 variant = KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute);
    if (variant == 1) {
      kartColInfo.flags |= (COL_FLAG_MOVING_WATER_V0 | COL_FLAG_MOVING_WATER_STRONG_CURRENT | COL_FLAG_MOVING_WATER_DISABLE_ACC);
    } else if (variant == 2) {
      kartColInfo.flags |= COL_FLAG_MOVING_WATER_V2;
    } else if (variant == 3) {
      kartColInfo.flags |= (COL_FLAG_MOVING_WATER_V2 | COL_FLAG_MOVING_WATER_DISABLE_ACC| COL_FLAG_MOVING_WATER_V3);
    } else {
      kartColInfo.flags |= COL_FLAG_MOVING_WATER_V0;
    }
  }
}

void KartCollide::processFloor(KartCollisionInfo& kartColInfo, const Hitbox& hitbox, const Field::ColInfo& colInfo, u32* colTypeMask, bool isWheel) {
  if ((kartColInfo.flags & COL_FLAG_SOFT_WALL) != 0) {
    this->someSoftWallTimer++;
    f32 radius = hitbox.radius;
    this->suspBottomHeightSoftWall += hitbox.pos.y - radius;
  }

  if (Field::lookupCollisionEntry(colTypeMask, KCL_TYPE_FLOOR)) {
    if ((Field::closestCollisionEntry->attribute & KCL_TRICKABLE_MASK) != 0) {
      kartColInfo.flags |= COL_FLAG_TRICKABLE;
      this->surfaceFlags |= SURF_FLAG_TRICKABLE;
    } else {
      this->surfaceFlags |= SURF_FLAG_NOT_TRICKABLE;
    }

    kartColInfo.sinkDepth = KCL_ATTRIBUTE_SINK_DEPTH(Field::closestCollisionEntry->attribute);
    f32 speedFactor = kartStats()->getSpeedFactor(KCL_ATTRIBUTE_TYPE(Field::closestCollisionEntry->attribute));
    if (kartColInfo.speedFactor > speedFactor) {
      kartColInfo.speedFactor = speedFactor;
    }
    kartColInfo.handlingFactor += kartStats()->getHandlingFactor(KCL_ATTRIBUTE_TYPE(Field::closestCollisionEntry->attribute));

    if ((Field::closestCollisionEntry->attribute & KCL_REJECT_ROAD_MASK) != 0) {
      kartMove()->kartState()->set(KART_FLAG_REJECT_ROAD);
    }

    kartColInfo.floorKclTypeMask = closestCollisionEntry->typeMask;
    kartColInfo.floorKclVariant = KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute);

    if ((*colTypeMask & KCL_TYPE_OFFROAD_ANY) != 0) {
      this->surfaceFlags |= SURF_FLAG_OFFROAD;
    }

    if (isWheel && (*colTypeMask & KCL_BOOST_PAD_MASK) != 0) {
      kartMove()->setPadType(PAD_TYPE_BOOST_PANEL);
      this->surfaceFlags |= SURF_FLAG_BOOST_PANEL;
    }

    if (Field::lookupCollisionEntry(colTypeMask, KCL_BOOST_RAMP_MASK)) {
      kartMove()->setPadType(PAD_TYPE_BOOST_RAMP);
      kartState()->setBoostRampType(KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute));
      this->surfaceFlags |= (SURF_FLAG_BOOST_PANEL | SURF_FLAG_BOOST_RAMP | SURF_FLAG_TRICKABLE);
    } else {
      kartState()->setBoostRampType(-1);
      this->surfaceFlags |= SURF_FLAG_NOT_TRICKABLE;
    }

    if ((kartColInfo.flags & COL_FLAG_SOFT_WALL) == 0) {
      this->someNonSoftWallTimer++;
      f32 radius = hitbox.radius;
      this->suspBottomHeightNonSoftWall += hitbox.pos.y - radius;
    }

    if ((*colTypeMask & KCL_STICKY_ROAD_MASK) != 0) {
      kartMove()->kartState()->set(KART_FLAG_STICKY_ROAD);
    }

    if (Field::lookupCollisionEntry(colTypeMask, KCL_HALFPIPE_RAMP_MASK)) {
      kartMove()->kartState()->set(KART_FLAG_HALFPIPE_RAMP);
      if (!kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
        kartMove()->kartState()->set(KART_FLAG_HALFPIPE_RAMP_LOCAL);
      }
      this->surfaceFlags |= SURF_FLAG_HALFPIPE_RAMP;
      kartState()->setHalfpipeInvisibilityTimer(2);
      if (KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 1) {
        kartMove()->setPadType(PAD_TYPE_BOOST_PANEL);

      }
    }

    if (Field::lookupCollisionEntry(colTypeMask, KCL_JUMP_PAD_MASK)) {
      KartState* ks = kartState();
      if ((!ks->on(KART_FLAG_TOUCHING_GROUND) || !ks->on(KART_FLAG_JUMPPAD)) && !ks->on(KART_FLAG_JUMPPAD_VELY_INCREASE)) {
	kartMove()->setPadType(PAD_TYPE_JUMP_PAD);
	kartState()->setJumpPadType(KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute));
      }
      kartColInfo.flags |= COL_FLAG_TRICKABLE;
    }

    if ((*colTypeMask & KCL_MOVING_ROAD_MASK) != 0) {
      this->surfaceFlags |= SURF_FLAG_MOVING_ROAD;
    }
  }
}

void KartCollide::updateHitboxes() {
  KartDynamics* dynamics = kartDynamics();
  HitboxGroup* hGroup = hitboxGroup();
  for (s32 i = 0; (u16)i < hGroup->getHitboxCount(); i++) {
    Hitbox& hbox = hGroup->getHitbox(i);
    hbox.update(getScale(), dynamics->fullRot, dynamics->pos, kartMove()->totalScale(), kartBody()->getSinkDepth());
  }
}
} // namespace Kart

extern "C" bool fn_1_5EB40(Kart::KartCollide* self, BoundBox3f& outOffset,
                           BoundBox3f& outPoint, Kart::KartObjectProxy* other) {
  const EGG::Vector3f* posA;
  bool anyHit = false;
  Kart::HitboxGroup* hGroupA = self->hitboxGroup();
  Kart::HitboxGroup* hGroupB = other->hitboxGroup();
  u16 countA = hGroupA->getHitboxCount();
  u16 countB = hGroupB->getHitboxCount();
  for (u16 i = 0; i < countA; i++) {
    const Kart::Hitbox& hbA = hGroupA->getHitbox(i);
    u16 j = 0;
    if (countB != 0) {
      posA = &hbA.pos;
      for (; j < countB; j++) {
        const Kart::Hitbox& hbB = hGroupB->getHitbox(j);
        EGG::Vector3f dir;
        f32 depth;
        if (doSphereVsSphereLoop(dir, &depth, *posA, hbB.pos, hbB.radius, hbA.radius)) {
          EGG::Vector3f scaled = Vec3_scale(dir, hbA.radius);
          EGG::Vector3f pt = Vec3_add(hbA.pos, scaled);
          nw4r::math::VEC3Minimize(&outPoint.minPos, &outPoint.minPos, &pt);
          nw4r::math::VEC3Maximize(&outPoint.maxPos, &outPoint.maxPos, &pt);
          dir.x *= depth;
          dir.y *= depth;
          dir.z *= depth;
          nw4r::math::VEC3Minimize(&outOffset.minPos, &outOffset.minPos, &dir);
          nw4r::math::VEC3Maximize(&outOffset.maxPos, &outOffset.maxPos, &dir);
          anyHit = true;
        }
      }
    }
  }
  return anyHit;
}

namespace Kart {
bool KartCollide::processWall(KartCollisionInfo& kartColInfo, const Field::ColInfo& colInfo, u32* colTypeMask) {
  if (Field::lookupCollisionEntry(colTypeMask, KCL_TYPE_PLAYER_WALL_CAT1)) {
    u32 wallKclType = KCL_ATTRIBUTE_TYPE(Field::closestCollisionEntry->attribute);
    u32 wallKclVariant = KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute);

    if (Field::lookupCollisionEntry(colTypeMask, KCL_TYPE_PLAYER_WALL_CAT2)) {
      kartColInfo.wallKclType = wallKclType;
      kartColInfo.wallKclVariant = wallKclVariant;
      if ((Field::closestCollisionEntry->attribute & KCL_SOFT_WALL_MASK) != 0) {
        kartColInfo.flags |= COL_FLAG_SOFT_WALL;
      }
    }
    return true;
  } else {
    return false;
  }
}
}

namespace Kart {
static inline f32 getBspPosX(const Hitbox& hitbox) {
  return hitbox.bsp->pos.x;
}

void KartCollide::checkNeighborhood(KartCollisionInfo& kartColInfo, const Hitbox& hitbox,
                                    const Field::ColInfo& colInfo) {
  f32 colPerp = colInfo.colPerpendicularity;
  if (colPerp > 0.0f) {
    if (colPerp > _68) {
      _68 = colPerp;
    }

    BitFlag32& colFlags = reinterpret_cast<BitFlag32&>(kartColInfo.flags);
    if (!colFlags.on(COL_FLAG_WALL_AT_RIGHT_CLOSER | COL_FLAG_WALL_AT_LEFT_CLOSER)) {
      f32 bspX = getBspPosX(hitbox);
      if (fabsf(bspX) > 10.0f) {
        if (bspX > 0.0f) {
          colFlags.set(COL_FLAG_WALL_AT_RIGHT_CLOSER);
        } else {
          colFlags.set(COL_FLAG_WALL_AT_LEFT_CLOSER);
        }
        kartColInfo.colPerpendicularity = colInfo.colPerpendicularity;
      } else {
        EGG::Vector3f localRight;
        kartDynamics()->mainRot.rotateVector(RKSystem_ex, localRight);
        f32 offs[2] = {0.0f, 0.0f};
        const EGG::Vector3f& lastPos = hitbox.lastPos;
        u32* const maskPtr = lbl_1_rodata_16FAC;
        ColInfoPartial tmpInfo;
        for (u32 i = 0; i < 2; i++) {
          f32 sign = ((u8)i == 1) ? -1.0f : constOne();
          f32 effR = sign * hitbox.radius;
          EGG::Vector3f offset;
          offset.x = hitbox.pos.x + effR * localRight.x;
          offset.y = hitbox.pos.y + effR * localRight.y;
          offset.z = hitbox.pos.z + effR * localRight.z;
          tmpInfo.bboxLow.x = 0.0f;
          tmpInfo.bboxLow.y = 0.0f;
          tmpInfo.bboxLow.z = 0.0f;
          tmpInfo.bboxHigh.x = 0.0f;
          tmpInfo.bboxHigh.y = 0.0f;
          tmpInfo.bboxHigh.z = 0.0f;
          if (CourseModel::spInstance->checkSphereCachedPartial(
                  offset, lastPos, KCL_TYPE_DRIVER_WALL, &tmpInfo, maskPtr,
                  hitbox.radius, 0)) {
            offs[(u8)i] = colInfo.tangentOff.squaredLength();
          }
        }

        if (offs[0] > offs[1]) {
          colFlags.set(COL_FLAG_WALL_AT_RIGHT_CLOSER);
          kartColInfo.colPerpendicularity = colInfo.colPerpendicularity;
        } else if (offs[1] > offs[0]) {
          colFlags.set(COL_FLAG_WALL_AT_LEFT_CLOSER);
          kartColInfo.colPerpendicularity = colInfo.colPerpendicularity;
        }
      }
    }
  }
}

void KartCollide::processCannon(u32* colTypeMask) {
  if (Field::lookupCollisionEntry(colTypeMask, KCL_CANNON_TRIGGER_MASK)) {
    kartState()->setCannonPointId(KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute));
    kartState()->set(KART_FLAG_CANNON_START);
  }
}

} // namespace Kart

extern "C" {

void PlayerSub18_processTriggers(Kart::KartCollide* self, u32* colTypeMask) {
  if (Field::lookupCollisionEntry(colTypeMask, 0x01000000U)) {
    fn_1_1F8790(self->kartSnd(), KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute));
  }

  fn_1_619E4(self, colTypeMask, false);

  if (*colTypeMask & 0x00040000U) {
    reinterpret_cast<Enemy::AI*>(self->kartEnemy())->forceRecalculation(true);
    const EGG::Vector3f& pos = self->getPos();
    u8 idx = self->getPlayerIdx();
    Item::ItemManager::spInstance->mPlayers[idx].resetPoint(pos);
  } else {
    reinterpret_cast<Enemy::AI*>(self->kartEnemy())->forceRecalculation(false);
  }

  self->processCannon(colTypeMask);

  if (Field::lookupCollisionEntry(colTypeMask, 0x04000000U)) {
    u16 attr = Field::closestCollisionEntry->attribute;
    if (KCL_ATTRIBUTE_VARIANT(attr) == 1) {
      KartObjectProxy_setLightObjIdx(*self, (attr >> 8) & 7);
    }

    u16 attr2 = Field::closestCollisionEntry->attribute;
    s32 variant = KCL_ATTRIBUTE_VARIANT(attr2);
    if (variant == 0) {
      KartObjectProxy_setLightObjIdx(*self, (attr2 >> 8) & 7);
      self->hasCamera();
    } else if (variant == 2) {
      EffectPlayer_triggerPochaEffect(reinterpret_cast<EffectMgrAccess*>(sInstance__Q27Effects3Mgr)->players[self->getPlayerIdx()],
                  colTypeMask);
    } else if (variant == 4) {
      const_cast<Kart::KartHalfPipe*>(self->kartHalfPipe())->end(true);
      self->kartState()->field(3) |= 0x800;
      self->surfaceFlags |= SURF_FLAG_HALFPIPE_END;
    }
  }
}

void fn_1_5F388(Kart::KartCollide* self, u32* colTypeMask) {
  doCheckNonDirSurface(self, colTypeMask);
}

static inline void addCollisionPush(Kart::KartCollide* col, const EGG::Vector3f& push) {
  col->tangentOff.x += push.x;
  col->tangentOff.y += push.y;
  col->tangentOff.z += push.z;
  col->movement.x += push.x;
  col->movement.y += push.y;
  col->movement.z += push.z;
}

static inline void calcHitPos(EGG::Vector3f& pos, const EGG::Vector3f& mid,
                              const EGG::Vector3f& dir, f32 scale) {
  pos.x = mid.x + scale * dir.x;
  pos.y = mid.y + scale * dir.y;
  pos.z = mid.z + scale * dir.z;
}


static inline void resolvePlayerCollision(
    Kart::KartCollide* self, Kart::KartObjectProxy* other,
    const EGG::Vector3f& dir, const EGG::Vector3f& sparkPos,
    bool& selfStar, bool& inBattle, bool& otherStar, bool& selfMega, bool& otherMega,
    bool& selfCrushed, bool& otherCrushed, bool& selfBullet, bool& otherBullet, bool& doNormalBump,
    EGG::Vector3f& negDir1, EGG::Vector3f& negDir2, EGG::Vector3f& latSelf, EGG::Vector3f& latOther,
    EGG::Vector3f& latAxis1, EGG::Vector3f& latAxis2) {
  bool sameTeam;
  System::RaceConfig* rc;
  // volatile only for the registers: a plain read compiles to the same instructions with other register numbers.
  rc = static_cast<System::RaceConfig* volatile&>(System::RaceConfig::spInstance);
  Kart::KartState* selfKs = self->kartState();
  Kart::KartState* otherKs = other->kartState();
  sameTeam = (rc->mRaceScenario.mSettings.mModeFlags & 2) != 0;
  selfMega = (selfKs->field(2) & 0x00008000U) != 0;
  otherMega = (otherKs->field(2) & 0x00008000U) != 0;
  selfStar = (selfKs->field(1) & 0x80000000U) != 0;
  selfCrushed = (selfKs->field(2) & 0x00010000U) != 0;
  otherStar = (otherKs->field(1) & 0x80000000U) != 0;
  otherCrushed = (otherKs->field(2) & 0x00010000U) != 0;
  selfBullet = (selfKs->field(2) & 0x08000000U) != 0;
  otherBullet = (otherKs->field(2) & 0x08000000U) != 0;
  if (sameTeam) {
    u8 otherPIdx = other->getPlayerIdx();
    u8 selfPIdx = self->getPlayerIdx();
    sameTeam = isSameTeam(rc, selfPIdx, otherPIdx);
  }

  typedef System::RaceConfig::Settings Settings;
  enum {
    BATTLE_MODES = 1 | (1 << (Settings::GAMEMODE_PUBLIC_BATTLE - Settings::GAMEMODE_BATTLE)) |
                   (1 << (Settings::GAMEMODE_PRIVATE_BATTLE - Settings::GAMEMODE_BATTLE))
  };
  u32 mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  inBattle = false;
  if ((mode - Settings::GAMEMODE_BATTLE) <= Settings::GAMEMODE_PRIVATE_BATTLE - Settings::GAMEMODE_BATTLE &&
      ((1u << (mode - Settings::GAMEMODE_BATTLE)) & BATTLE_MODES)) {
    inBattle = true;
  }
  doNormalBump = false;

  if (!sameTeam) {
    if ((selfBullet && !otherBullet) || (!selfBullet && otherBullet)) {
      bool otherHit;
      bool selfHit;
      selfHit = false;
      otherHit = false;
      if (otherBullet && !selfBullet && !selfStar) {
        selfHit = true;
      } else if (selfBullet && !otherBullet && !otherStar) {
        otherHit = true;
      }

      if (selfHit) {
        *reinterpret_cast<RawVec3KC*>(&negDir1) = *reinterpret_cast<const RawVec3KC*>(&dir);
        negDir1.x = -negDir1.x;
        negDir1.y = -negDir1.y;
        negDir1.z = -negDir1.z;
        fn_1_80984(*self, negDir1);
        u8 attackerIdx = other->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(self->kartAction())
                ->start(6, 1, 1, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE4(0x110, 0.0f);
          KartObjectProxy_incrementItemsCollisionCount(&static_cast<Kart::KartObjectProxy&>(*self));
          other->incItemHitCount();
        }
      } else if (otherHit) {
        fn_1_80984(*other, dir);
        u8 attackerIdx = self->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(other->kartAction())
                ->start(6, 1, 1, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(other->kartSnd())->playSfxE4(0x110, 0.0f);
          self->incItemHitCount();
          KartObjectProxy_incrementItemsCollisionCount(other);
        }
      } else {
        doNormalBump = true;
      }
    } else if ((selfStar && !otherStar) || (!selfStar && otherStar)) {
      bool otherHit;
      bool selfHit;
      selfHit = false;
      otherHit = false;
      if (otherStar && !selfBullet && !selfStar) {
        selfHit = true;
      } else if (selfStar && !otherBullet && !otherStar) {
        otherHit = true;
      }

      if (selfHit) {
        *reinterpret_cast<RawVec3KC*>(&negDir2) = *reinterpret_cast<const RawVec3KC*>(&dir);
        negDir2.x = -negDir2.x;
        negDir2.y = -negDir2.y;
        negDir2.z = -negDir2.z;
        fn_1_80984(*self, negDir2);
        u8 attackerIdx = other->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(self->kartAction())
                ->start(3, 1, 1, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE4(0x110, 0.0f);
          KartObjectProxy_playCharacterSound(*other, 5);
          fn_1_80068(*other, 0x18, 1.0f, true);
          if (inBattle) {
            u8 atk = other->getPlayerIdx();
            u8 vic = self->getPlayerIdx();
            notifyBattleHitR<true>(vic, atk);
          }
          KartObjectProxy_incrementItemsCollisionCount(&static_cast<Kart::KartObjectProxy&>(*self));
          other->incItemHitCount();
        }
      } else if (otherHit) {
        fn_1_80984(*other, dir);
        u8 attackerIdx = self->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(other->kartAction())
                ->start(3, 1, 1, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(other->kartSnd())->playSfxE4(0x110, 0.0f);
          KartObjectProxy_playCharacterSound(*self, 5);
          fn_1_80068(*self, 0x18, 1.0f, true);
          if (inBattle) {
            u8 atk = self->getPlayerIdx();
            u8 vic = other->getPlayerIdx();
            notifyBattleHitR<true>(vic, atk);
          }
          self->incItemHitCount();
          KartObjectProxy_incrementItemsCollisionCount(other);
        }
      } else {
        doNormalBump = true;
      }
    } else if ((selfMega && !otherMega && !otherCrushed) ||
               (!selfMega && !selfCrushed && otherMega)) {
      bool otherHit;
      bool selfHit;
      selfHit = false;
      otherHit = false;
      if (otherMega && !selfMega) {
        selfHit = true;
      } else if (selfMega && !otherMega) {
        otherHit = true;
      }

      if (selfHit) {
        u8 attackerIdx = other->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(self->kartAction())
                ->start(0xd, 1, 0, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE4(0x110, 0.0f);
          KartObjectProxy_playCharacterSound(*other, 5);
          fn_1_80068(*other, 0x1c, 1.0f, true);
          if (inBattle) {
            u8 vic = self->getPlayerIdx();
            u8 atk = other->getPlayerIdx();
            notifyBattleHitR<false>(atk, vic);
          }
          KartObjectProxy_incrementItemsCollisionCount(&static_cast<Kart::KartObjectProxy&>(*self));
          other->incItemHitCount();
        }
      } else if (otherHit) {
        u8 attackerIdx = self->getPlayerIdx();
        if (reinterpret_cast<KartActionVtblWrap*>(other->kartAction())
                ->start(0xd, 1, 0, 0, attackerIdx, 0)) {
          reinterpret_cast<KartSndAccess*>(other->kartSnd())->playSfxE4(0x110, 0.0f);
          KartObjectProxy_playCharacterSound(*self, 5);
          fn_1_80068(*self, 0x1c, 1.0f, true);
          if (inBattle) {
            u8 vic = other->getPlayerIdx();
            u8 atk = self->getPlayerIdx();
            notifyBattleHitR<false>(atk, vic);
          }
          self->incItemHitCount();
          KartObjectProxy_incrementItemsCollisionCount(other);
        }
      } else {
        doNormalBump = true;
      }
    } else {
      doNormalBump = true;
    }
  } else {
    doNormalBump = true;
  }

  if (!doNormalBump) {
    return;
  }

  calcProjLatWith(latOther, other, dir, latAxis1);
  calcProjLatWith(latSelf, self, latOther, latAxis2);

  if (!other->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    fn_1_609F4(self, self, other, latOther, dir, 1.0f);
  }
  if (!self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    fn_1_609F4(self, other, self, latSelf, dir, -1.0f);
  }

  fn_1_2C35B8(self->kartModel(), sparkPos, 1, 0);
  fn_1_2C35B8(other->kartModel(), sparkPos, 1, 0);

  if (PlayerPointers_isBike(&static_cast<Kart::KartObjectProxy&>(*self)) == 1 &&
      self->kartState()->on(Kart::KART_FLAG_WHEELIE)) {
    u8 idx = other->getPlayerIdx();
    self->kartMove()->setFlag66(idx);
  }
  if (PlayerPointers_isBike(other) == 1 && other->kartState()->on(Kart::KART_FLAG_WHEELIE)) {
    u8 idx = self->getPlayerIdx();
    other->kartMove()->setFlag66(idx);
  }

  Kart::KartState* selfKs2 = self->kartState();
  if ((selfKs2->field(0) & 0x04000000U) != 0 &&
      (other->kartState()->field(0) & 0x04000000U) == 0 &&
      !isMushroomStealBlockedP(other)) {
    if (inBattle && !sameTeam) {
      fn_1_715F4(other->kartMove());
    }
    if (!sameTeam) {
      u8 atk = self->getPlayerIdx();
      u8 vic = other->getPlayerIdx();
      notifyBattleHitR<true>(vic, atk);
    }
  } else if ((selfKs2->field(0) & 0x04000000U) == 0 && !isMushroomStealBlocked(selfKs2) &&
             (other->kartState()->field(0) & 0x04000000U) != 0) {
    if (inBattle && !sameTeam) {
      fn_1_715F4(self->kartMove());
    }
    if (!sameTeam) {
      u8 atk = other->getPlayerIdx();
      u8 vic = self->getPlayerIdx();
      notifyBattleHitR<true>(vic, atk);
    }
  }

  self->kartMove()->onWallCollision();
  other->kartMove()->onWallCollision();
  Kart::KartSnd* selfSnd = self->kartSnd();
  AudioKartActor_playHornSound(other->kartSnd(), selfSnd);
}

void PlayerSub18_checkPlayerCollision(Kart::KartCollide* self, Kart::KartObjectProxy* other) {
  if (isPlayerColDisabled(*self) || isPlayerColDisabled(*other)) {
    return;
  }

  if (reinterpret_cast<Ks84*>(self->kartState())->has(other->getPlayerIdx())) {
    return;
  }
  if (self->getPlayerIdx() == other->getPlayerIdx()) {
    return;
  }
  reinterpret_cast<Ks84*>(self->kartState())->setBit(other->getPlayerIdx());
  reinterpret_cast<Ks84*>(other->kartState())->setBit(self->getPlayerIdx());

  BoundBox3f offsetBox;
  BoundBox3f pointBox;
  EGG::Vector3f dir = lbl_802A4148;
  offsetBox.minPos.x = 0.0f;
  offsetBox.minPos.y = 0.0f;
  offsetBox.minPos.z = 0.0f;
  offsetBox.maxPos.x = 0.0f;
  offsetBox.maxPos.y = 0.0f;
  offsetBox.maxPos.z = 0.0f;
  pointBox.minPos.x = 0.0f;
  pointBox.minPos.y = 0.0f;
  pointBox.minPos.z = 0.0f;
  pointBox.maxPos.x = 0.0f;
  pointBox.maxPos.y = 0.0f;
  pointBox.maxPos.z = 0.0f;

  if (!fn_1_5EB40(self, offsetBox, pointBox, other)) {
    return;
  }

  offsetBox.sum(dir);
  f32 depth = dir.normalise();

  EGG::Vector3f hitMid;
  EGG::Vector3f push = dir;
  push *= -0.5f * depth;
  pointBox.sum(hitMid);
  addCollisionPush(self, push);

  push.x = -push.x;
  push.y = -push.y;
  push.z = -push.z;
  addCollisionPush(other->kartCollide(), push);

  EGG::Vector3f hitPos;
  calcHitPos(hitPos, hitMid, dir, 0.5f * (-depth));
  EGG::Vector3f sparkPos = hitPos;

  void* effPlayer =
      reinterpret_cast<EffectMgrAccess*>(sInstance__Q27Effects3Mgr)->players[self->getPlayerIdx()];
  fn_1_196074(effPlayer, hitPos, other->getPlayerIdx());

  bool selfStar;
  bool inBattle;
  bool otherStar;
  bool selfMega;
  bool otherMega;
  bool selfCrushed;
  bool otherCrushed;
  bool selfBullet;
  bool otherBullet;
  bool doNormalBump;
  EGG::Vector3f negDir1;
  EGG::Vector3f negDir2;
  EGG::Vector3f latSelf;
  EGG::Vector3f latOther;
  EGG::Vector3f latAxis1;
  EGG::Vector3f latAxis2;
  resolvePlayerCollision(self, other, dir, sparkPos, selfStar, inBattle, otherStar, selfMega, otherMega, selfCrushed, otherCrushed, selfBullet, otherBullet, doNormalBump, negDir1, negDir2, latSelf, latOther, latAxis1, latAxis2);
}

} // extern "C"

namespace Kart {

void KartMove::onWallCollision() {}

void KartCollide::calcProjectedLateralDirection(EGG::Vector3f& projectedDirection,
                                                KartObjectProxy* kartProxy,
                                                const EGG::Vector3f& inputDirection) {
  EGG::Vector3f lateralAxis;
  kartProxy->getBodyForward(lateralAxis);
  VEC3_perpInPlane(lateralAxis, lateralAxis, kartProxy->kartMove()->dir(), true);
  RKGeom::projUnit(projectedDirection, inputDirection, lateralAxis);
  projectedDirection.normalise();
}

} // namespace Kart

extern "C" {

void fn_1_609F4(Kart::KartCollide* self, Kart::KartObjectProxy* attacker,
                Kart::KartObjectProxy* victim, const EGG::Vector3f& bumpDir,
                const EGG::Vector3f& hitOffset, f32 bumpStrength) {
  if (victim->kartCollide()->playerBumpTimer > 0) {
    return;
  }

  Item::ItemManager* itemMgr = Item::ItemManager::spInstance;
  itemMgr->passKumo(attacker->getPlayerIdx(), victim->getPlayerIdx());

  f32 wA = attacker->kartStats()->weight;
  f32 wB = victim->kartStats()->weight;
  if (attacker->kartState()->on(Kart::KART_FLAG_STH_65)) {
    if (wA < wB) {
      wA = wB;
    }
  }
  if (victim->kartState()->on(Kart::KART_FLAG_STH_65)) {
    if (wB < wA) {
      wB = wA;
    }
  }

  if (*reinterpret_cast<u16*>(reinterpret_cast<u8*>(attacker->kartMove()) + 0x118) & 4) {
    wA *= 1.5f;
  }
  if (*reinterpret_cast<u16*>(reinterpret_cast<u8*>(victim->kartMove()) + 0x118) & 4) {
    wA *= 0.5f;
  }

  f32 ratio = wA / wB;

  EGG::Vector3f dirPlane;
  VEC3_perpInPlane(dirPlane, bumpDir, victim->kartMove()->smoothedUp(), true);

  f32 impulse = ratio * (3.0f + 0.11f * fabsf(attacker->getVehicleSpeed()));
  if (100.0f < impulse) {
    impulse = 100.0f;
  }

  f32 weightFactor = 0.3f * (1.0f + (f32)(u32)self->kartStats()->weightClass);
  EGG::Vector3f wrenchPos = hitOffset;
  f32 s = weightFactor * (-bumpStrength * KartObjectProxy_getTriggersCollisionRadius(victim));
  wrenchPos.x *= s;
  wrenchPos.y *= s;
  wrenchPos.z *= s;

  const EGG::Vector3f& vPos = victim->getPos();
  f32 forceMag = bumpStrength * impulse;
  EGG::Vector3f worldHitPos;
  worldHitPos.x = vPos.x + wrenchPos.x;
  worldHitPos.y = vPos.y + wrenchPos.y;
  worldHitPos.z = vPos.z + wrenchPos.z;

  if (victim->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    forceMag *= 0.2f;
  } else if (victim->kartState()->on(Kart::KART_FLAG_ALL_WHEELS_COLLISION)) {
    forceMag *= 0.5f;
  }

  EGG::Vector3f force = dirPlane;
  force.x *= forceMag;
  force.y *= forceMag;
  force.z *= forceMag;
  RKGeom::rejUnit(force, force, victim->kartMove()->smoothedUp());
  victim->kartDynamics()->addForce(force);

  victim->kartDynamics()->applyWrenchScaled(worldHitPos, force, self->kartStats()->yawInertia);

  f32 vSpeed = *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(victim->kartMove()) + 0x20);
  f32 absSpeed = fabsf(vSpeed);
  f32 halfAbs = 0.5f * absSpeed;
  f32 halfImp = 0.5f * impulse;
  f32 newSpeed = absSpeed - halfImp;
  if (halfAbs > newSpeed) {
    newSpeed = halfAbs;
  }
  newSpeed *= (vSpeed < 0.0f) ? -1.0f : 1.0f;
  victim->kartMove()->setSpeed(newSpeed);

  Kart::KartCollide* vc1 = victim->kartCollide();
  vc1->playerBumpTimer = 10;
  Kart::KartCollide* vc = victim->kartCollide();
  vc->_1c = 0.01f;
  vc->kartState()->field(1) |= 0x01000000U;

  EGG::Vector3f crossVec;
  VEC3_fromCross(&crossVec, &dirPlane, &PlayerPointers_getMalCol2(*self));
  f32 sign = (crossVec.y < 0.0f) ? 1.0f : -1.0f;
  f32 zAng = 0.05f * impulse;
  EGG::Vector3f angDelta(0.0f, 0.0f, sign * zAng);
  Kart::KartDynamics* vDyn = victim->kartDynamics();
  vDyn->angVel0.x += angDelta.x;
  vDyn->angVel0.y += angDelta.y;
  vDyn->angVel0.z += angDelta.z;

  reinterpret_cast<Enemy::AI*>(victim->kartEnemy())
      ->handleBump(force, *reinterpret_cast<Enemy::AI*>(attacker->kartEnemy()));

  fn_1_355180(KartObjectProxy_getCharacterActor(victim), forceMag);

  f32 sndVol = 0.05f * impulse;
  if (1.0f < sndVol) {
    sndVol = 1.0f;
  }
  fn_1_80068(*victim, 0, sndVol, true);
}

bool fn_1_60E80(EGG::Vector3f& outDir, f32* outDepth, const EGG::Vector3f& posA,
                const EGG::Vector3f& posB, f32 rA, f32 rB) {
  return doSphereVsSphere(outDir, outDepth, posA, posB, rA, rB);
}

} // extern "C"

namespace Kart {

void KartCollide::decrementPlayerBumpTimer() {
  if (--playerBumpTimer < 0) playerBumpTimer = 0;
}

} // namespace Kart

extern "C" {

void fn_1_61024(Kart::KartCollide* self) {
  self->_1c = 0.01f;
  self->kartState()->field(1) |= 0x01000000U;
}

void fn_1_61048(Kart::KartCollide* self) {
  if (self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      (reinterpret_cast<KartActionAccess*>(self->kartAction())->flags & 0x8)) {
    self->_1c = 0.01f;
  } else {
    self->_1c += 0.01f;
    if (0.8f < self->_1c) {
      self->_1c = 0.8f;
    }
  }
}

void fn_1_610D0(Kart::KartCollide* self, u32* mask, bool isSolidOob) {
  u32 val = isSolidOob ? 0x19 : 0x16;
  if (mask != nullptr && fn_1_611BC(self, mask, &val, isSolidOob)) {
    self->kartState()->setCollisionFlag();
  } else if (mask == nullptr && isSolidOob) {
    val = 0x17;
    self->kartState()->setCollisionFlag();
  } else if (!isSolidOob && mask != nullptr) {
    if (KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute) == 7) {
      val = 0x19;
    }
  }
  KartObjectProxy_playCharacterSound(*self, val);
}

bool fn_1_611BC(Kart::KartCollide* self, u32* mask, u32* outVal, bool isSolidOob) {
  (void)self;
  (void)mask;
  bool ret = false;
  if (isSolidOob) {
    if (KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute) == 0) {
      *outVal = 0x17;
      ret = true;
    }
  } else {
    s32 variant = KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute);
    if (variant == 1 || variant == 2 || variant == 3) {
      if (variant == 2) {
        *outVal = 0x18;
      } else {
        *outVal = 0x17;
        ret = true;
      }
    } else if (variant == 4) {
      *outVal = 0x18;
    }
  }
  return ret;
}

} // extern "C"
inline Field::ColInfoPartial::~ColInfoPartial() {}
extern "C" {

void PlayerSub18_checkOob(Kart::KartCollide* self) {
  if (self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    BitFlag32& sf = reinterpret_cast<BitFlag32&>(self->surfaceFlags);
    sf.change(SURF_FLAG_GROUND_OFFROAD, sf.on(SURF_FLAG_OFFROAD));
    sf.change(SURF_FLAG_GROUND_BOOST_PANEL, sf.on(SURF_FLAG_BOOST_PANEL));
  }

  self->surfaceFlags &= ~0x0001FB53U;
  self->suspBottomHeightNonSoftWall = 0.0f;
  self->suspBottomHeightSoftWall = 0.0f;
  self->someNonSoftWallTimer = 0;
  self->someSoftWallTimer = 0;

  u32 mask = 0;
  fn_1_61520(self, &mask, self->kartDynamics()->pos, false);

  if (self->solidOobTimer >= 3 && (self->surfaceFlags & SURF_FLAG_SOLID_OOB) &&
      !(self->surfaceFlags & SURF_FLAG_WALL)) {
    if (mask & 0x400) {
      Field::findClosestCollisionEntry(&mask, 0x400);
    }
    if (!self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
      KartObjectProxy_setCamera(*self);
    }
    PlayerSub18_activateOob(self, true, &mask, false, false);
  }

  u32 maskDir = 0;
  fn_1_61520(self, &maskDir, self->kartDynamics()->pos, true);

  if (self->surfaceFlags & SURF_FLAG_SOLID_OOB) {
    self->solidOobTimer++;
    if (self->solidOobTimer > 3) {
      self->solidOobTimer = 3;
    }
  } else {
    self->solidOobTimer = 0;
  }

  if (!self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    doCheckWallFallBoundary(self);
  }
  doCheckOobArea(self);
}

void fn_1_61520(Kart::KartCollide* self, u32* maskOut, const EGG::Vector3f& pos, bool checkDir) {
  const EGG::Vector3f& prevPos = checkDir ? self->kartPhysics()->pos : VEC_INFINITY;
  f32 radius = 80.0f;
  u32 typeMask;
  if (checkDir) {
    typeMask = 0x05070000U;
  } else {
    radius = 100.0f;
    typeMask = 0xE0F8BDFFU;
  }

  f32 yScaled = -self->bsp()->initialYpos * self->kartMove()->totalScale();
  const EGG::Vector3f& yAxis = KartObjectProxy_getBodyMatCol1_80590CD0(*self);
  f32 scalar = 0.3f * yScaled;
  EGG::Vector3f scaledPos;
  scaledPos.x = pos.x + scalar * yAxis.x;
  scaledPos.y = pos.y + scalar * yAxis.y;
  scaledPos.z = pos.z + scalar * yAxis.z;

  EGG::Vector3f back;
  self->kartDynamics()->mainRot.rotateVector(lbl_802A4148, back);

  f32 dot = back.dot(self->kartMove()->smoothedUp());
  self->_50 += 0.3f * (dot - self->_50);

  f32 totalScale2 = self->kartMove()->totalScale();
  f32 backScalar = 1.8f * (self->_50 * -self->kartPhysics()->_fc);
  backScalar *= totalScale2;
  scaledPos.x += backScalar * back.x;
  scaledPos.y += backScalar * back.y;
  scaledPos.z += backScalar * back.z;

  if (!checkDir) {
    radius *= self->kartMove()->totalScale();
  }

  Field::ColInfoPartial* colInfo = gColInfo;
  if (Field::CourseModel::spInstance->checkSphereCachedPartialPush(
          scaledPos, prevPos, typeMask, colInfo, maskOut, radius, 0)) {
    if (checkDir) {
      PlayerSub18_processTriggers(self, maskOut);
    } else {
      doCheckNonDirSurface(self, maskOut);
    }
  }

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      checkDir) {
    u32 missionMask = 0;
    f32 missionR = 0.7f * self->hitboxGroup()->getBoundingRadius();
    if (Field::CourseModel::spInstance->checkSphereCachedPartialPush(
            pos, prevPos, 0x04000000U, colInfo, &missionMask, missionR, 0)) {
      if (Field::lookupCollisionEntry(&missionMask, 0x04000000U)) {
        if (KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute) == 4) {
          const_cast<Kart::KartHalfPipe*>(self->kartHalfPipe())->end(true);
          self->surfaceFlags |= SURF_FLAG_HALFPIPE_END;
        }
      }
    }
  }
}

void fn_1_618A8(Kart::KartCollide* self) {
  doCheckWallFallBoundary(self);
}

void fn_1_61950(Kart::KartCollide* self) {
  doCheckOobArea(self);
}
#pragma opt_propagation on

void fn_1_619E4(Kart::KartCollide* self, u32* mask, bool shortBoundary) {
  if (!Field::lookupCollisionEntry(mask, 0x00010000U)) {
    return;
  }

  bool skipOob = false;
  if (shortBoundary) {
    if (KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute) == 7) {
      self->surfaceFlags |= SURF_FLAG_FALL_BOUNDARY_SHORT;
    } else {
      skipOob = true;
    }
  }

  if (KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute) == 6) {
    self->kartMove()->setColInvisibility(false);
  }

  if ((*(u32*)((u8*)Kart::KartObjectManager::spInstance + 0x28) & 0x8) &&
      self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      (reinterpret_cast<KartActionAccess*>(self->kartAction())->flags & 0x10)) {
    skipOob = true;
  }

  if (!skipOob) {
    if (!self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN) ||
        self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
      u32 variant = KCL_ATTRIBUTE_VARIANT(Field::closestCollisionEntry->attribute);
      if (variant >= 1 && variant <= 3) {
        KartObjectProxy_stopCameraMovAndRotation(*self);
      } else {
        KartObjectProxy_setCamera(*self);
      }
    }
    PlayerSub18_activateOob(self, false, mask, false, false);
  }
}

static inline s32 getObjReaction(void* col, s32 i) {
  (void)col;
  return MapObjManager::spInstance->mKartReactions[i];
}
static inline const EGG::Vector3f& getObjHitDepth(void* col, s32 i) {
  (void)col;
  return MapObjManager::spInstance->mCollisionSpeeds[i];
}
static inline f32 getVecLenSq(const EGG::Vector3f& v) {
  return v.lenSq();
}
static inline void addAngVel2(Kart::KartDynamics* dyn, const EGG::Vector3f& delta) {
  dyn->angVel2.x += delta.x;
  dyn->angVel2.y += delta.y;
  dyn->angVel2.z += delta.z;
}

void PlayerSub18_checkObjectCollision(Kart::KartCollide* self) {
  lbl_1_bss_41F8 = self;
  self->_20 = lbl_802A4100;
  self->surfaceFlags &= ~(SURF_FLAG_UNK_4 | SURF_FLAG_UNK_8);

  if (self->kartState()->on(Kart::KART_FLAG_COL_INVISIBILITY)) {
    return;
  }

  s32 count = reinterpret_cast<ObjColKartAccess*>(self->kartAccessor_34())
                  ->checkCollision(self->getPose(),
                                   *playerPointers_getSpeed(
                                       &static_cast<Kart::KartObjectProxy&>(*self)));

  s32 reaction;
  for (s32 i = 0; i < count; i++) {
    reaction = getObjReaction(self->kartAccessor_34(), i);
    if (reaction != 0 && reaction != 7) {
      s32 newAction = (self->*lbl_1_data_294C[reaction])(i);
      bool started = false;

      if (reaction == 0x14 && self->someLightningTimer <= 0) {
        self->someLightningTimer = 60;
        started = activateShrink__Q24Kart8KartMoveFv(self->kartMove());
        self->kartMove()->applyForce(30.0f, fn_1_62190(self->kartAccessor_34(), i), false);
      } else if (reaction != 0x12 && reaction != 0x13) {
        (void)self->kartAccessor_34();
        const EGG::Vector3f& hitDepth = MapObjManager::spInstance->mCollisionSpeeds[i];
        Kart::KartCollide* col = self->kartCollide();
        col->tangentOff.x += hitDepth.x;
        col->tangentOff.y += hitDepth.y;
        col->tangentOff.z += hitDepth.z;
        col->movement.x += hitDepth.x;
        col->movement.y += hitDepth.y;
        col->movement.z += hitDepth.z;

        if (newAction != -1) {
          (void)self->kartAccessor_34();
          const EGG::Vector3f& hitDepth2 = MapObjManager::spInstance->mCollisionSpeeds[i];
          KartActionAccess* act = reinterpret_cast<KartActionAccess*>(self->kartAction());
          act->hitDepth = hitDepth2;
          KartActionVtblWrap* actVt = reinterpret_cast<KartActionVtblWrap*>(self->kartAction());
          started = actVt->start(newAction, 0, 0, 0, 0xc, 0);
        }
      }

      if (started) {
        if (isBattleMode()) {
          u8 pIdx = self->getPlayerIdx();
          System::RaceManager* rm = System::RaceManager::spInstance;
          System::RaceConfig::Settings::GameMode gm = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
          if (gm == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
            s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
            if (bt == 0) {
              reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx);
            } else if (bt == 1) {
              reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx);
            }
          } else if (!(gm != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
                       gm != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
            s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
            if (bt == 0) {
              reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx);
            } else if (bt == 1) {
              reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx);
            }
          }
        }
        Kart::GpStats* gpStats = self->accessor()->kartSettings->gpStats;
        if (gpStats != nullptr) {
          (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(gpStats) + 0x10))++;
        }
      }

      (void)self->kartAccessor_34();
      if (MapObjManager::spInstance->_40[i]->getId() == 0x66) {
        f32 dot = self->kartMove()->lastDir().dot(fn_1_62190(self->kartAccessor_34(), i));
        if (dot < -0.707f) {
          f32 sign = 1.0f;
          EGG::Vector3f cross =
              fn_1_62190(self->kartAccessor_34(), i).cross(self->kartMove()->lastDir());
          if (cross.y > 0.0f) {
            sign = -1.0f;
          }
          self->someAngVel3FrameTimer = 3;
          self->someYawAngVel = 0.005f * sign;
        }
      }
    }

    switch (reaction) {
    case 0x12:
    case 0x13:
    case 0x1b: {
      const EGG::Vector3f& hitDepth = getObjHitDepth(self->kartAccessor_34(), i);
      if (!self->kartState()->on(Kart::KART_FLAG_MEGA) &&
          !self->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD) && getVecLenSq(hitDepth) > 0.0f) {
        fn_1_2C35B8(self->kartModel(), VEC3_sub(self->getPos(), hitDepth), 0, 0);
      }
      break;
    }
    default:
      break;
    }
  }

  if (self->someAngVel3FrameTimer > 0 && !self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      (self->kartState()->field(0) & 3)) {
    addAngVel2(self->kartDynamics(), EGG::Vector3f(0.0f, self->someYawAngVel, 0.0f));
  }

  self->someAngVel3FrameTimer--;
  if (self->someAngVel3FrameTimer < 0) {
    self->someAngVel3FrameTimer = 0;
  }
}

EGG::Vector3f fn_1_62190(void* objColKart, s32 idx) {
  (void)objColKart;
  EGG::Vector3f dir = MapObjManager::spInstance->mCollisionSpeeds[idx];
  dir.normalise();
  return dir;
}

} // extern "C"
inline u16 Object::getId() const { return mObjId; }
extern "C" {

static inline Item::ItemObj* getCurrentItemObj(s32 i) {
  return Item::ItemManager::spInstance->mCurrentObjs[i];
}
static inline u8 getItemOwnerIdx(const Item::ItemObj* item) {
  return item->mPlayerIdx;
}
static inline bool isItemHitByOther(const Item::ItemObj* item, u8 ownerIdx, u8 selfIdx) {
  return !(item->mFlags78 & Item::FLAG78_WAS_DROPPED) && ownerIdx != selfIdx;
}

void PlayerSub18_checkItemCollision(Kart::KartCollide* self) {
  Kart::KartObject* kartObj = Kart::KartObjectManager::spInstance->getObject(self->getPlayerIdx());
  s32 count = Item::ItemManager::spInstance->checkKartCollision(kartObj);
  for (s32 i = 0; i < count; i++) {
    Item::ItemObj* item = getCurrentItemObj(i);
    u8 ownerIdx = getItemOwnerIdx(item);
    u8 selfIdx = self->getPlayerIdx();
    bool sameTeam = false;
    if (!(item->mFlags78 & Item::FLAG78_NO_BALLOON)) {
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      if ((rc->mRaceScenario.mSettings.mModeFlags & 2) && isSameTeam(rc, ownerIdx, selfIdx)) {
        sameTeam = true;
      }
    }

    if (self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
      if (!sameTeam) {
        if ((item->mObjId == 9 && *reinterpret_cast<u8*>(reinterpret_cast<u8*>(item) + 0x1d8) == 0) ||
            (item->mObjId == 5 && *reinterpret_cast<u8*>(reinterpret_cast<u8*>(item) + 0x334) == 0)) {
          reinterpret_cast<KartActionVtblWrap*>(self->kartAction())->start(7, 1, 0, 0, 0xc, 0);
        }
      }
    } else {
      doPlayItemBreakSfx(self, item, sameTeam);
      DriverAccess* drv;
      s32 action = (self->*lbl_1_data_2898[item->mObjId])(item);
      if (action != -1 && !sameTeam) {
        if (reinterpret_cast<KartActionVtblWrap*>(self->kartAction())
                ->start(action, 0, 0, 0, 0xc, 1)) {
          if (item->canBounce()) {
            if (ownerIdx != selfIdx && !sameTeam &&
                self->accessor()->kartSettings->raceStats != nullptr) {
              KartObjectProxy_incrementItemsCollisionCount(reinterpret_cast<DriverMgrAccess*>(spInstance__13DriverManager)
                             ->drivers[selfIdx]);
            }

            if (isBattleMode()) {
              if (item->mObjId == 2 || item->mObjId == 7 ||
                  (item->mFlags78 & Item::FLAG78_WAS_DROPPED)) {
                if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
                  notifyBattleSelfHit(System::RaceManager::spInstance, selfIdx);
                } else {
                  notifyBattleHit(System::RaceManager::spInstance, ownerIdx, selfIdx);
                }
              } else {
                notifyBattleHit(System::RaceManager::spInstance, ownerIdx, selfIdx);
              }
            }

            bool hitByOther = isItemHitByOther(item, ownerIdx, selfIdx);
            if (hitByOther) {
              drv = reinterpret_cast<DriverMgrAccess*>(spInstance__13DriverManager)
                        ->drivers[ownerIdx];
              fn_1_2C1614(drv);
              fn_1_355164(drv->_0c, selfIdx);
              fn_1_81474(*self, ownerIdx, 0);
            }

            if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
                    System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
                hitByOther &&
                Kart::KartObjectManager::spInstance->getObject(ownerIdx)->isLocal()) {
              notifyMissionHit(System::RaceManager::spInstance, ownerIdx);
            }
          }
        }
      }
    }
  }
}

void fn_1_627E0(Kart::KartCollide* self, Item::ItemObj* item, bool sameTeam) {
  doPlayItemBreakSfx(self, item, sameTeam);
}

void PlayerSub18_findCollision(Kart::KartCollide* self) {
  Kart::HitboxGroup* hGroup = self->kartPhysics()->mpHitboxGroup;
  (void)self->kartMove();
  (void)self->getScale();
  const EGG::Quatf* rot = &self->kartDynamics()->fullRot;
  if ((self->kartState()->field(3) & 0x880) || self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    rot = &self->kartDynamics()->mainRot;
  }

  calcBodyCol(self, hGroup, *rot);

  Kart::KartCollisionInfo& colInfo = hGroup->getKartCollisionInfo();
  u32 existingWall = colInfo.flags & (COL_FLAG_WALL | COL_FLAG_WALL_3);
  if (existingWall || (self->surfaceFlags & (SURF_FLAG_UNK_4 | SURF_FLAG_UNK_8))) {
    if (existingWall) {
      if (self->surfaceFlags & (SURF_FLAG_UNK_4 | SURF_FLAG_UNK_8)) {
        colInfo.wallNrm.x += self->_20.x;
        colInfo.wallNrm.y += self->_20.y;
        colInfo.wallNrm.z += self->_20.z;
        if (self->surfaceFlags & SURF_FLAG_UNK_4) {
          colInfo.flags |= COL_FLAG_WALL;
        }
        if (self->surfaceFlags & SURF_FLAG_UNK_8) {
          colInfo.flags |= COL_FLAG_WALL_3;
        }
      }
    } else {
      colInfo.wallNrm = self->_20;
      if (self->surfaceFlags & SURF_FLAG_UNK_4) {
        colInfo.flags |= COL_FLAG_WALL;
      }
      if (self->surfaceFlags & SURF_FLAG_UNK_8) {
        colInfo.flags |= COL_FLAG_WALL_3;
      }
    }
    colInfo.wallNrm.normalise();
  }

  doCalcRebound(self);
}

void fn_1_62B98(Kart::KartCollide* self) {
  (void)self->kartPhysics();
  f32 reboundVelAdd =
      (self->inRespawn() || self->kartState()->on(Kart::KART_FLAG_BOOST) ||
       self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) ||
       self->kartState()->on(Kart::KART_FLAG_ZIPPER_INVISIBLE_WALL) ||
       self->kartState()->on(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL) ||
       self->kartState()->on(Kart::KART_FLAG_HALFPIPE_RAMP))
          ? 0.0f
          : 0.05f;

  bool fastFall = reboundVelAdd > 0.0f &&
                  self->kartState()->on(Kart::KART_FLAG_ALL_WHEELS_COLLISION) &&
                  self->kartDynamics()->speed.y < -50.0f;
  Kart::KartState* ks = self->kartState();
  bool disableYSus = (ks->field(2) & 0x00400000U) != 0;
  f32 reboundScalar = ks->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) ? 0.3f : 0.01f;
  Kart::KartPhysics* phys = self->kartPhysics();
  Kart::KartDynamics* dyn = self->kartDynamics();
  fn_1_A6F04(self, dyn, phys->mpHitboxGroup, fastFall, !disableYSus, reboundScalar, reboundVelAdd);
}

static inline void initHitboxesInner(Kart::HitboxGroup* hGroup, const EGG::Vector3f& scale,
                                     const EGG::Matrix34f& pose) {
  for (s16 i = 0; i < hGroup->getHitboxCount(); i++) {
    hGroup->getHitbox(i).setLastPos(scale, pose);
  }
}

void PlayerSub18_initHitboxes(Kart::KartCollide* self) {
  const EGG::Vector3f& scale = self->getScale();
  const EGG::Matrix34f& pose = self->getPose();
  initHitboxesInner(self->kartPhysics()->mpHitboxGroup, scale, pose);
}

s32 PlayerSub18_handleNoopCollision(Kart::KartCollide*, void*) {
  return -1;
}

s32 PlayerSub18_handleBananaCollision(Kart::KartCollide* self, void*) {
  return self->kartState()->on(Kart::KART_FLAG_MEGA) ? -1 : 0;
}

s32 PlayerSub18_handleShellCollision(Kart::KartCollide* self, void*) {
  s32 ret = -1;
  if (!self->kartState()->on(Kart::KART_FLAG_MEGA)) {
    ret = 2;
  }
  return ret;
}

s32 PlayerSub18_handleBlueShellCollision(Kart::KartCollide*, void* item) {
  s32 ret = 7;
  if (*((u8*)item + 0x334) != 0) {
    ret = 0;
  }
  return ret;
}

s32 PlayerSub18_handleBombCollision(Kart::KartCollide*, void* item) {
  s32 ret = 7;
  if (*((u8*)item + 0x1d8) != 0) {
    ret = 0;
  }
  return ret;
}

s32 PlayerSub18_handleMushroomCollision(Kart::KartCollide* self, void*) {
  u8 idx = self->getPlayerIdx();
  Item::ItemManager::spInstance->mPlayers[idx].activateKinoko();
  return -1;
}

s32 PlayerSub18_handleStarCollision(Kart::KartCollide* self, void*) {
  self->kartMove()->activateStar();
  return -1;
}

s32 PlayerSub18_handleFibCollision(Kart::KartCollide* self, void* item) {
  s32 result = -1;
  u8 ownerIdx = *((u8*)item + 0x6c);
  u8 selfIdx = self->getPlayerIdx();
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (!((rc->mRaceScenario.mSettings.mModeFlags & 2) && isSameTeam(rc, ownerIdx, selfIdx)) &&
      !self->kartState()->on(Kart::KART_FLAG_MEGA) &&
      !self->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD) &&
      !self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    result = 2;
    fn_1_19A930(reinterpret_cast<EffectMgrAccess*>(sInstance__Q27Effects3Mgr)->players[self->getPlayerIdx()]);
    reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE0(0x10c, 0.0f);
  } else {
    fn_1_19AE20(reinterpret_cast<EffectMgrAccess*>(sInstance__Q27Effects3Mgr)->players[self->getPlayerIdx()]);
    reinterpret_cast<KartSndAccess*>(self->kartSnd())->playSfxE4(0x10d, 0.0f);
  }
  return result;
}

s32 fn_1_63010(Kart::KartCollide*, s32) {
  return 2;
}

s32 fn_1_63018(Kart::KartCollide*, s32) {
  return 0;
}

s32 fn_1_63020(Kart::KartCollide*, s32) {
  return 1;
}

s32 fn_1_63028(Kart::KartCollide*, s32) {
  return 3;
}

s32 fn_1_63030(Kart::KartCollide*, s32) {
  return 8;
}

s32 fn_1_63038(Kart::KartCollide*, s32) {
  return 4;
}

s32 fn_1_63040(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f vel = fn_1_630B0(self->kartAccessor_34(), idx);
  reinterpret_cast<KartActionAccess*>(self->kartAction())->vel = vel;
  return 5;
}

EGG::Vector3f fn_1_630B0(void* objColKart, s32 idx) {
  (void)objColKart;
  ObjectCollidable* obj = static_cast<ObjectCollidable*>(MapObjManager::spInstance->_40[idx]);
  return (obj->getCollision() != nullptr)
             ? fn_1_6316C(static_cast<ObjectCollidable*>(MapObjManager::spInstance->_40[idx])
                              ->getCollision())
             : lbl_802A4100;
}

inline EGG::Vector3f::~Vector3f() {}

struct ObjColVel {
  u8 _00[0x10];
  EGG::Vector3f vel;
};
EGG::Vector3f fn_1_6316C(const Field::ObjectCollisionBase* col) {
  return reinterpret_cast<const ObjColVel*>(col)->vel;
}

s32 fn_1_63188(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f vel = fn_1_630B0(self->kartAccessor_34(), idx);
  reinterpret_cast<KartActionAccess*>(self->kartAction())->vel = vel;
  return 6;
}

s32 fn_1_631F8(Kart::KartCollide*, s32) {
  return 9;
}

s32 fn_1_63200(Kart::KartCollide*, s32) {
  return 0xc;
}

s32 fn_1_63208(Kart::KartCollide* self, s32) {
  s32 ret = 0xf;
  if (self->someLightningTimer > 0) {
    ret = -1;
  }
  return ret;
}

s32 fn_1_63220(Kart::KartCollide*, s32) {
  return 0xe;
}

s32 fn_1_63228(Kart::KartCollide*, s32) {
  return 0x10;
}

s32 fn_1_63230(Kart::KartCollide*, s32) {
  return 7;
}

s32 fn_1_63238(Kart::KartCollide* self, s32) {
  self->kartMove()->setPadType(Kart::PAD_TYPE_JUMP_PAD);
  self->kartState()->setJumpPadType(0);
  return -1;
}

s32 fn_1_63288(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f hitDir = fn_1_62190(self->kartAccessor_34(), idx);
  self->_20.x += hitDir.x;
  self->_20.y += hitDir.y;
  self->_20.z += hitDir.z;
  self->surfaceFlags |= SURF_FLAG_UNK_4;
  return -1;
}

s32 fn_1_63314(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f hitDir = fn_1_62190(self->kartAccessor_34(), idx);
  self->_20.x += hitDir.x;
  self->_20.y += hitDir.y;
  self->_20.z += hitDir.z;
  self->surfaceFlags |= SURF_FLAG_UNK_8;
  return -1;
}

s32 fn_1_633A0(Kart::KartCollide* self, s32) {
  Kart::KartMove* move = self->kartMove();
  *reinterpret_cast<f32*>(reinterpret_cast<u8*>(move) + 0x20) *= 0.82f;
  return -1;
}

s32 fn_1_633DC(Kart::KartCollide* self, s32) {
  self->kartState()->set(Kart::KART_FLAG_COLLIDING_OFFROAD);
  self->surfaceFlags |= SURF_FLAG_OFFROAD;
  return -1;
}

s32 fn_1_63404(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f hitDir = fn_1_62190(self->kartAccessor_34(), idx);
  self->kartMove()->applyForce(30.0f, hitDir, false);
  return -1;
}

s32 fn_1_63470(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f forceDir;
  EGG::Vector3f rej;
  EGG::Vector3f hitDir = fn_1_62190(self->kartAccessor_34(), idx);
  RKGeom::rejUnit(rej, self->kartMove()->lastDir(), hitDir);

  EGG::Vector3f hitDir2 = fn_1_62190(self->kartAccessor_34(), idx);
  f32 dot = self->kartMove()->lastDir().dot(hitDir2);
  rej.x *= 5.0f;
  rej.y *= 5.0f;
  rej.z *= 5.0f;

  EGG::Vector3f hitDir3 = fn_1_62190(self->kartAccessor_34(), idx);
  f32 factor = 5.0f + (-4.0f * (1.0f - fabsf(dot)));
  forceDir.x += factor * hitDir3.x;
  forceDir.y += factor * hitDir3.y;
  forceDir.z += factor * hitDir3.z;
  forceDir.normalise();

  f32 speed = self->kartMove()->speed();
  f32 newSpeed = 0.0f;
  if (dot < 0.0f) {
    newSpeed = 0.0f;
  } else {
    newSpeed = speed * dot;
  }
  self->kartMove()->setSpeed(newSpeed);

  f32 pushForce = (self->kartState()->on(Kart::KART_FLAG_MUSHROOM_BOOST)) ? 30.0f : 100.0f;
  self->kartMove()->applyForce(pushForce, forceDir, false);
  clearBoost__Q24Kart8KartMoveFv(self->kartMove(), false);
  clearBoost__Q24Kart15KartObjectProxyFv(*self, true);
  return -1;
}

s32 fn_1_63678(Kart::KartCollide* self, s32 idx) {
  EGG::Vector3f hitDir = fn_1_62190(self->kartAccessor_34(), idx);
  const EGG::Vector3f& zAxis = PlayerPointers_getMalCol2(*self);
  f32 force = 0.95f + 0.050000012f * fabsf(hitDir.dot(zAxis));
  self->kartMove()->applyForce(70.0f * force, hitDir, true);
  return -1;
}

void PlayerSub18_activateOob(Kart::KartCollide* self, bool detachCamera, u32* mask,
                             bool somethingCpu, bool somethingBullet) {
  if (!self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    if (!somethingBullet && mask != nullptr) {
      fn_1_19B2FC(reinterpret_cast<EffectMgrAccess*>(sInstance__Q27Effects3Mgr)->players[self->getPlayerIdx()],
                  mask, detachCamera);
    }

    if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
      return;
    }

    self->kartMove()->initOob();
    u8 pIdx = self->getPlayerIdx();
    Item::ItemManager::spInstance->mPlayers[pIdx].cancelRoulette();

    if (!somethingCpu) {
      if (isBattleMode() &&
          System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
        u8 pIdx2 = self->getPlayerIdx();
        System::RaceManager* rm = System::RaceManager::spInstance;
        System::RaceConfig::Settings::GameMode gm = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
        if (gm == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
          s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
          if (bt == 0) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx2);
          } else if (bt == 1) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx2);
          }
        } else if (!(gm != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
                     gm != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
          s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
          if (bt == 0) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx2);
          } else if (bt == 1) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleSelfHit(pIdx2);
          }
        }
      } else {
        u8 idx1 = self->getPlayerIdx();
        u8 idx2 = self->getPlayerIdx();
        System::RaceManager* rm = System::RaceManager::spInstance;
        System::RaceConfig::Settings::GameMode gm = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
        if (gm == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
          s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
          if (bt == 0) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(idx2, idx1);
          } else if (bt == 1) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(idx2, idx1);
          }
        } else if (!(gm != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
                     gm != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
          s32 bt = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
          if (bt == 0) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(idx2, idx1);
          } else if (bt == 1) {
            reinterpret_cast<RaceModeBattleAccess*>(rm->raceMode)->onBattleHit(idx2, idx1);
          }
        }
      }
      fn_1_610D0(self, mask, detachCamera);
    }

    Kart::KartObjectProxy& p = *self;
    s32 snd = 0x11;
    if (detachCamera) {
      snd = 0x10;
    }
    fn_1_80068(p, snd, 1.0f, true);

    if (somethingBullet) {
      self->kartState()->field(3) |= 0x400;
    }
    if (!detachCamera) {
      KartObjectProxy_updateCameraOnOOBHit(*self);
    }

    self->respawnTimer = 130;
    bool inBattle = isBattleModeDirect();
    if (inBattle) {
      self->respawnTimer += 60;
    }
    self->kartState()->set(Kart::KART_FLAG_BEFORE_RESPAWN);
  } else {
    if (!detachCamera) {
      KartObjectProxy_updateCameraOnOOBHit(*self);
    }
    u8* net = reinterpret_cast<u8*>(self->kartNetReceiver());
    net[0x55] = 1;
  }
}

void fn_1_63B10(Kart::KartCollide* self, bool detachCamera, bool somethingCpu,
                bool somethingBullet) {
  PlayerSub18_activateOob(self, detachCamera, nullptr, somethingCpu, somethingBullet);
}

void PlayerSub18_updateRespawn(Kart::KartCollide* self) {
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    return;
  }

  if (self->getPos().y < 0.0f) {
    PlayerSub18_activateOob(self, true, nullptr, false, false);
  }

  if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    self->respawnTimer--;
    if (self->respawnTimer == 90 &&
        getOobWipeState__Q24Kart10KartObjectCFv(*self) == -1 &&
        !(self->kartState()->field(4) & 0x4400)) {
      fn_1_813D0(*self, 0);
    }
    if (self->respawnTimer <= 0) {
      self->kartState()->reset(Kart::KART_FLAG_BEFORE_RESPAWN);
      self->respawnTimer = 0;
      self->kartMove()->triggerRespawn();
    }
  }

  self->someLightningTimer--;
  if (self->someLightningTimer < 0) {
    self->someLightningTimer = 0;
  }
}

} // extern "C"

