// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.

#include "KartMove.hpp"
#include "KartHalfPipe.hpp"
#include "KartJump.hpp"
#include "KartPhysicsEngine.hpp"
#include "KartScale.hpp"

#include <float.h>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <field/CollisionEntries.hpp>
#include <field/CourseModel.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartInput.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartPhysics.hpp>
#include <kart/KartSettings.hpp>
#include <kart/KartState.hpp>
#include <kart/RKGeom.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <system/CourseMap.hpp>

// The checks reference KartHalfPipe's strings, but MWCC retains local copies.
inline void retainAcosDiagnostics() {
  const char* const domainFile = "triangular.h\0\0\0";
  const char* const domainError = "AcosRad: Input is out of the domain.";
  const char* const assertionFile = "triangular.h";
  const char* const assertion = "NW4R:Failed assertion x <= 1.f && x >= -1.f";
}

extern EGG::Vector3f RKSystem_ex;
extern EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f lbl_802A4148;
namespace Kart {

struct KartMoveW1;
struct KartMoveAccess;
} // namespace Kart


extern "C" {


struct EffectMgr {
  u8 _00[0x68];
  void** entries;
};
extern EffectMgr* sInstance__Q27Effects3Mgr;

struct ItemPlayerEntry {
  u8 _00[0x248];
};
struct ItemPlayerMgr {
  u8 _00[0x14];
  ItemPlayerEntry* entries;
};
extern ItemPlayerMgr* spInstance__Q24Item11ItemManager;

struct NetFlagsData {
  u8 _00[0x14];
  u32 _14;
  u32 _18;
  u32 _1c;
};

extern Field::ColInfo* const gColInfo;
extern const EGG::Vector3f lbl_802A4100;
extern s16 lbl_1_bss_4200;
extern void* lbl_1_bss_5110;
struct BalloonEntryStub {
  u8 _00[0x18];
};
struct BalloonMgrStub {
  u8 _00[0x3c4];
  BalloonEntryStub entries[12];
};
struct MapObjManagerStub {
  u8 _00[0x50];
  void* psea;
};
extern MapObjManagerStub* spInstance__13MapObjManager;
extern const char lbl_1_data_2C48[];
extern const char lbl_1_data_2C74[];
extern const char lbl_1_data_2C84[];
extern const char lbl_1_data_2CAC[];
extern const EGG::Vector3f VEC_INFINITY;
extern void* lbl_1_bss_51D8;
extern u8* spInstance__Q26Battle11CoinManager;
extern BalloonMgrStub* lbl_1_bss_7068;
extern void* __vt__Q24Kart12KartMoveBike[];
extern void* __vt__Q24Kart8KartMove[];
extern void* __vt__Q24Kart10KartReject[];
extern void* __vt__Q24Kart9KartBoost[];
extern void* __vt__Q24Kart11KartBurnout[];

void* __ct__Q24Kart15KartObjectProxyFv(void*);
void fn_1_191454(void*, s16);
void fn_1_193594(void*);
void fn_1_193710(void*, u16);
void fn_1_1978D8(void*);
void fn_1_197BEC(void*);
void fn_1_199E14(void*);
void fn_1_19A118(void*);
void fn_1_19A5D4(void*);
void fn_1_19A7F4(void*);
void fn_1_1A25B0(void*);
void fn_1_1A29F8(void*);
void fn_1_19C04C(void*, EGG::Vector3f*);
void fn_1_1F8790(Kart::KartSnd*, s32);
void AudioKartActor_playBoostSound(Kart::KartSnd*);
void AudioKartActor_playRampSound(Kart::KartSnd*);
void fn_1_1F8B30(Kart::KartSnd*, s32);
void fn_1_1F8D9C(Kart::KartSnd*);
void AudioKartActor_playBushCollisionSound(Kart::KartSnd*);
void AudioItemAlterationMgr_resetItemState(void*, s32);
void JugemManager_doEnableRespawnAction(void*, u8, System::MapdataJugemPoint*);
void fn_1_27799C(Kart::KartAccessor_50*);
System::MapdataJugemPoint* Raceinfo_getJGPTHolder(System::RaceManager*, u8);
void Holder_JGPT_getPosition(System::MapdataJugemPoint*, EGG::Vector3f*, u8);
void fn_1_9E400(EGG::Matrix34f*, const EGG::Vector3f*, const EGG::Vector3f*);
void init__Q24Item9ItemPointFUcb(void*, u8, s32);
void onOutOfBounds__Q25Enemy2AIFRCQ26System17MapdataJugemPoint(Kart::KartEnemy*,
                                                              const System::MapdataJugemPoint*);
void tire0_set_initial_physics_values(Kart::KartSus*);
void KartKiller_activate(Kart::KartAccessor_60*, s32);
void KartObjectProxy_toggleKartVisible(Kart::KartObjectProxy*, s32);
void fn_1_813D0(Kart::KartObjectProxy*, s32);
bool fn_1_75D08(Kart::KartReject*);
const EGG::Vector3f* KartObjectProxy_getWheelSpeed(Kart::KartObjectProxy*, u32);
const EGG::Vector3f* KartObjectProxy_getBodyMatCol0(Kart::KartObjectProxy*);
void fn_1_80B84(Kart::KartObjectProxy*);
void KartObjectProxy_updateCameraOnOOBHit(Kart::KartObjectProxy*);
void fn_1_63B10(Kart::KartCollide*, s32, void*, s32);
f32 getHeightAboveWater__13MapObjManagerFf(f32);
f32 getWaterHeight__13MapObjManagerFv();
f32 getWaterKillPlaneHeight__13MapObjManagerFv();
void fn_1_19B768(void*, f32);
void VWarning(const char* file, int line, const char* msg, ...);
void Panic(const char* file, int line, const char* msg, ...);
f64 acos(f64);
void vf_8079870c__Q24Item10ItemPlayerFv(void*);
void clear__Q24Item10ItemPlayerFb(void*, s32);
void loseItems__Q24Item10ItemPlayerFl(void*, s32);
void releaseObjs__Q24Item10ItemPlayerFbl(void*, s32, s32);
void refillBalloons__Q26System21RaceModeBalloonBattleFUc(void*, u8);
void sendRefill__Q26System27RaceModeOnlineBalloonBattleFUc(void*, u8);
void fn_1_2B6660(Kart::KartModel*);
void fn_1_2C35B8(Kart::KartModel*, const EGG::Vector3f&, s32, s32);
void fn_1_2C39A4(Kart::KartModel*);
void fn_1_2C3B5C(Kart::KartModel*, f32);
void CharacterActor_playCharacterSoundConditional(void*, s32);
void CharacterActor_requestWheelieVoice(void*);
void CharacterActor_updateDraft(void*);
bool PlayerSub14_shouldReceivePOWDamage(Kart::KartAction*);
void PlayerSub14_endCurDamage(Kart::KartAction*, s32);
void KartModelsVisibility_setInvisible(Kart::KartBlink*);
void KartModelsVisibility_setModelsVisibility(Kart::KartBlink*, s32);
void KartMatTEVHandler_setTEVSwapModes(Kart::KartAccessor_5c*, s32);
bool fn_1_60E80(EGG::Vector3f*, f32*, const EGG::Vector3f*, const EGG::Vector3f*, f32, f32);
void fn_1_61024(Kart::KartCollide*);
void PlayerSub14_updateCollisionSpeed(void*);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
void fn_1_71034(Kart::KartMove*);
void fn_1_74388(Kart::KartMove*);
void KartMovement_updateFromPseaVenice(Kart::KartMove*);
void fn_1_76ADC(Kart::KartMove*);
void KartMoveBike_updateWheelie(Kart::KartMoveBike*);
void fn_1_80068(Kart::KartObjectProxy*, s32, s32, f32);
void* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy*);
void KartObjectProxy_playCharacterSound(Kart::KartObjectProxy*, s32);
f32 KartObjectProxy_getTriggersCollisionRadius(Kart::KartObjectProxy*);
void KartObjectProxy_toggleVisible(Kart::KartObjectProxy*, bool, s32, s32, s32);
void KartObjectProxy_getBodyMatCol1_80590C6C(Kart::KartObjectProxy*, EGG::Vector3f*);
void KartObjectProxy_setDamageType(Kart::KartObjectProxy*, s32);
s32 KartObjectProxy_getCurDamageType(Kart::KartObjectProxy*);
s32 KartObjectProxy_getScreenIdx(Kart::KartObjectProxy*);
void fn_1_80A74(Kart::KartObjectProxy*);
void fn_1_80A8C(Kart::KartObjectProxy*, f32);
void fn_1_80AA4(Kart::KartObjectProxy*);
void fn_1_80AD8(Kart::KartObjectProxy*);
void fn_1_80AF0(Kart::KartObjectProxy*);
void KartObjectProxy_stopCloseCamera(Kart::KartObjectProxy*);
void KartObjectProxy_activateStarAnm(Kart::KartObjectProxy*);
void KartObjectProxy_updateStarAnm(Kart::KartObjectProxy*);
void KartObjectProxy_stopStarAnm(Kart::KartObjectProxy*);
void fn_1_80C90(Kart::KartObjectProxy*, s32, s32, s32);
void fn_1_80C9C(Kart::KartObjectProxy*, s32, s32, s32);
s32 KartObjectProxy_getBodyKCLIntensity(Kart::KartObjectProxy*);
s32 fn_1_80E0C(Kart::KartObjectProxy*);
NetFlagsData* fn_1_810B4(Kart::KartObjectProxy*);
void fn_1_8140C(Kart::KartObjectProxy*, s32);
void fn_1_81440(Kart::KartObjectProxy*, s32);
void KartObjectProxy_incrementItemsCollisionCount(Kart::KartObjectProxy*);
void KartObjectProxy_initLights(Kart::KartMove*, u8);
void KartObjectProxy_setLightObjIdx(Kart::KartObjectProxy*, s32);
void fn_1_85900(Kart::KartState*);
void KartKiller_update(Kart::KartAccessor_60*);
s32 KartKiller_updateUps(Kart::KartAccessor_60*);
void cancelBullet(Kart::KartAccessor_60*);
void* PlayerSub10_construct(void*);
void setTurnParams__Q24Kart8KartMoveFv(Kart::KartMove*);
void PlayerSub10_tryStartJumpPad(Kart::KartMoveAccess*, s32);
void PlayerSub10_updateTop(Kart::KartMoveW1*);
void PlayerSub10_somethingWheelieBump(Kart::KartMove*);
void PlayerSub10_updateAutoDrift(Kart::KartMove*);
void PlayerSub10_updateDirs(Kart::KartMove*);
void calcTurn__Q24Kart8KartMoveFv(Kart::KartMove*);
void calcVehicleSpeed__Q24Kart8KartMoveFv(Kart::KartMoveW1*);
f32 fn_1_6AC74(Kart::KartMove*);
void fn_1_6AEEC(Kart::KartMoveW1*, f32, f32);
void PlayerSub10_updateAcceleration(Kart::KartMove*);
void PlayerSub10_updateOffroad(Kart::KartMove*);
void PlayerSub10_updateRotation(Kart::KartMoveW1*);
void fn_1_6CA20(Kart::KartMoveW1*, f32*);
void calcVehicleRotation__Q24Kart8KartMoveFf(Kart::KartMove*, f32);
f32 PlayerSub10_updateStandstillBoostRot(Kart::KartMove*);
void PlayerSub10_updateManualDrift(Kart::KartMoveW1*);
void PlayerSub10_startManualDrift(Kart::KartMoveW1*);
void PlayerSub10_updateDiving(Kart::KartMoveW1*);
void PlayerSub10_updateStickyRoad(Kart::KartMoveW1*);
void PlayerSub10_updateCannon(Kart::KartMoveW1*);
void PlayerSub10_releaseMt(Kart::KartMove*, s32, s32);
void calcScale__Q24Kart8KartMoveFv(Kart::KartMove*);
void setScale__Q24Kart8KartMoveFQ23EGG8Vector3f(Kart::KartMove*, const EGG::Vector3f&);
void setRot__Q24Kart15KartObjectProxyFQ23EGG5Quatf(Kart::KartObjectProxy*, const EGG::Quatf&);
void PlayerSub10_setInitialPhysicsValues(Kart::KartMove*, const EGG::Vector3f&, const EGG::Vector3f&);
NetFlagsData* PlayerPointers_getRacedataFactoryFlags(Kart::KartObjectProxy*);
void PlayerPointers_getBodyFront(Kart::KartObjectProxy*, EGG::Vector3f*);
const EGG::Vector3f* PlayerPointers_getMalCol2(Kart::KartObjectProxy*);
void PlayerPointers_getCannonPosAndDir(Kart::KartObjectProxy*, EGG::Vector3f*, EGG::Vector3f*);
void PlayerPointers_resetInertia(Kart::KartObjectProxy*, EGG::Vector3f*);
u32 PlayerPointers_getVehicleType(Kart::KartObjectProxy*);
s32 PlayerPointers_isBike(Kart::KartObjectProxy*);
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager*, s32);

// Exact contiguous .data constant table (0x2D20..0x3148, 0x428 bytes)
struct BikeTurningParamsData {
  f32 _00;
  f32 leanRotIncRace;
  f32 leanRotCapRace;
  f32 _0c;
  f32 _10;
  f32 _14;
  f32 leanRotIncCountdown;
  f32 leanRotCapCountdown;
  f32 _20;
  f32 _24;
  f32 _28;
  u32 _2c;
};

f32 lbl_1_data_2D20 = 0.300000012f;
f32 lbl_1_data_2D24 = 0.800000012f;
f32 lbl_1_data_2D28 = 6.0f;
s16 lbl_1_data_2D2C = 15;
f32 lbl_1_data_2D30 = 0.949999988f;
f32 lbl_1_data_2D34 = 0.899999976f;
f32 lbl_1_data_2D38 = 20.0f;
f32 lbl_1_data_2D3C = 30.0f;
f32 lbl_1_data_2D40 = 0.300000012f;
s16 lbl_1_data_2D44 = 50;
f32 lbl_1_data_2D48 = 20.0f;
f32 lbl_1_data_2D4C = 0.200000003f;
f32 lbl_1_data_2D50 = 0.200000003f;
f32 lbl_1_data_2D54 = 0.100000001f;
f32 lbl_1_data_2D58 = 0.400000006f;
s16 lbl_1_data_2D5C = 3;
f32 lbl_1_data_2D60 = 0.999000013f;
f32 lbl_1_data_2D64 = 0.999000013f;
f32 lbl_1_data_2D68 = 0.99000001f;
f32 lbl_1_data_2D6C = 0.150000006f;
f32 lbl_1_data_2D70 = 0.0799999982f;
f32 lbl_1_data_2D74 = 0.25f;
f32 lbl_1_data_2D78 = 3.0f;
f32 lbl_1_data_2D7C = 0.0149999997f;
f32 lbl_1_data_2D80 = 150.0f;
f32 lbl_1_data_2D84 = 0.5f;
f32 lbl_1_data_2D88 = 0.99000001f;
s16 lbl_1_data_2D8C = 15;
f32 lbl_1_data_2D90 = -1.5f;
f32 lbl_1_data_2D94 = -2.0f;
s16 lbl_1_data_2D98 = 5;
s16 lbl_1_data_2D9A = 5;
f32 lbl_1_data_2D9C = 15.0f;
f32 lbl_1_data_2DA0 = 0.400000006f;
f32 lbl_1_data_2DA4 = 20.0f;
f32 lbl_1_data_2DA8 = 70.0f;
f32 lbl_1_data_2DAC = 0.5f;
f32 lbl_1_data_2DB0 = 1.0f;
f32 lbl_1_data_2DB4 = 0.200000003f;
f32 lbl_1_data_2DB8 = 2.0f;
f32 lbl_1_data_2DBC = 1.39999998f;
f32 lbl_1_data_2DC0 = 0.349999994f;
s16 lbl_1_data_2DC4 = 3;
f32 lbl_1_data_2DC8 = 0.5f;
f32 lbl_1_data_2DCC = 0.200000003f;
f32 lbl_1_data_2DD0 = 4.0f;
f32 lbl_1_data_2DD4 = 0.300000012f;
f32 lbl_1_data_2DD8 = 0.850000024f;
f32 lbl_1_data_2DDC = 0.5f;
f32 lbl_1_data_2DE0 = 0.200000003f;
f32 lbl_1_data_2DE4 = 0.5f;
f32 lbl_1_data_2DE8 = 30.0f;
s16 lbl_1_data_2DEC = 12;
f32 lbl_1_data_2DF0 = 0.699999988f;
s16 lbl_1_data_2DF4 = 450;
f32 lbl_1_data_2DF8 = 1.10000002f;
f32 lbl_1_data_2DFC = 1.25f;
f32 lbl_1_data_2E00 = 7.0f;
s16 lbl_1_data_2E04 = 4;
f32 lbl_1_data_2E08 = 0.699999988f;
f32 lbl_1_data_2E0C = 3.0f;
s16 lbl_1_data_2E10 = 120;
s16 lbl_1_data_2E12 = 800;
f32 lbl_1_data_2E14 = 40.0f;
f32 lbl_1_data_2E18 = 30.0f;
f32 lbl_1_data_2E1C = 0.970000029f;
s16 lbl_1_data_2E20 = 15;
f32 lbl_1_data_2E24 = 120.0f;
f32 lbl_1_data_2E28 = 145.0f;
f32 lbl_1_data_2E2C = 0.100000001f;
f32 lbl_1_data_2E30 = 60.0f;
f32 lbl_1_data_2E34 = 70.0f;
f32 lbl_1_data_2E38 = 1.0f;
f32 lbl_1_data_2E3C = 0.0500000007f;
f32 lbl_1_data_2E40 = 0.075000003f;
s16 lbl_1_data_2E44 = 150;
Kart::DriftingParameters lbl_1_data_2E48[3] = {
    {10.0f, 0.5f, 0.5f, 1.0f},
    {10.0f, 0.5f, 0.5f, 0.200000003f},
    {10.0f, 0.219999999f, 0.5f, 0.200000003f},
};
BikeTurningParamsData lbl_1_data_2E78[2] = {
    {0.800000012f, 0.0799999982f, 1.0f, 0.100000001f, 1.20000005f, 0.800000012f, 0.0799999982f,
     0.600000024f, 0.150000006f, 1.60000002f, 0.899999976f, 0x00B40000u},
    {1.0f, 0.100000001f, 1.0f, 0.0500000007f, 1.5f, 0.699999988f, 0.0799999982f, 0.600000024f,
     0.150000006f, 1.29999995f, 0.899999976f, 0x00B40000u},
};
s16 lbl_1_data_2ED8[2][3] = {{40, 70, 85}, {45, 80, 95}};
f32 lbl_1_data_2EE4 = 0.300000012f;
s16 lbl_1_data_2EE8 = 450;
s16 lbl_1_data_2EEA = 10;
s16 lbl_1_data_2EEC = 8;
f32 lbl_1_data_2EF0 = 0.00999999978f;
f32 lbl_1_data_2EF4 = 0.00200000009f;
f32 lbl_1_data_2EF8 = 0.0700000003f;
f32 lbl_1_data_2EFC = 0.00100000005f;
f32 lbl_1_data_2F00 = 0.0299999993f;
s16 lbl_1_data_2F04 = 30;
f32 lbl_1_data_2F08 = 0.150000006f;
f32 lbl_1_data_2F0C = 0.200000003f;
f32 lbl_1_data_2F10 = 0.300000012f;
s16 lbl_1_data_2F14 = 15;
f32 lbl_1_data_2F18 = 0.5f;
s16 lbl_1_data_2F1C = 20;
f32 lbl_1_data_2F20 = 200.0f;
f32 lbl_1_data_2F24 = 100.0f;
f32 lbl_1_data_2F28 = 3.0f;
f32 lbl_1_data_2F2C = 0.899999976f;
f32 lbl_1_data_2F30 = 0.300000012f;
f32 lbl_1_data_2F34 = 0.899999976f;
f32 lbl_1_data_2F38 = 60.0f;
f32 lbl_1_data_2F3C = 0.400000006f;
f32 lbl_1_data_2F40 = 0.699999988f;
f32 lbl_1_data_2F44 = 3.0f;
f32 lbl_1_data_2F48 = 0.100000001f;
f32 lbl_1_data_2F4C = 0.550000012f;
f32 lbl_1_data_2F50 = 0.980000019f;
f32 lbl_1_data_2F54 = 0.949999988f;
s16 lbl_1_data_2F58 = 90;
s16 lbl_1_data_2F5A = 60;
s16 lbl_1_data_2F5C = 50;
s16 lbl_1_data_2F5E = 100;
s16 lbl_1_data_2F60 = 30;
s16 lbl_1_data_2F62 = 30;
s16 lbl_1_data_2F64 = 1;
s16 lbl_1_data_2F66 = 20;
s16 lbl_1_data_2F68 = 75;
f32 lbl_1_data_2F6C = 90.0f;
f32 lbl_1_data_2F70 = 5.0f;
f32 lbl_1_data_2F74 = 2.0f;
s16 lbl_1_data_2F78 = 4;
f32 lbl_1_data_2F7C = 100.0f;
f32 lbl_1_data_2F80 = 0.00499999989f;
f32 lbl_1_data_2F84 = 0.800000012f;
f32 lbl_1_data_2F88 = 0.959999979f;
f32 lbl_1_data_2F8C = 0.0250000004f;
f32 lbl_1_data_2F90 = 0.0500000007f;
f32 lbl_1_data_2F94 = 60.0f;
f32 lbl_1_data_2F98 = 100.0f;
f32 lbl_1_data_2F9C = 0.0399999991f;
f32 lbl_1_data_2FA0 = 0.5f;
f32 lbl_1_data_2FA4 = 1000.0f;
f32 lbl_1_data_2FA8 = 0.981999993f;
f32 lbl_1_data_2FAC = 0.99000001f;
s16 lbl_1_data_2FB0 = 90;
f32 lbl_1_data_2FB4 = 0.00499999989f;
f32 lbl_1_data_2FB8 = 1.10000002f;
f32 lbl_1_data_2FBC = 1.39999998f;
s16 lbl_1_data_2FC0 = 135;
f32 lbl_1_data_2FC4 = 0.699999988f;
f32 lbl_1_data_2FC8 = 0.400000006f;
u32 lbl_1_data_2FCC = 0x00001388u;
f32 lbl_1_data_2FD0 = 0.100000001f;
s16 lbl_1_data_2FD4 = 25;
f32 lbl_1_data_2FD8 = 0.100000001f;
f32 lbl_1_data_2FDC = 0.0500000007f;
f32 lbl_1_data_2FE0 = 0.100000001f;
s16 lbl_1_data_2FE4 = 450;
f32 lbl_1_data_2FE8 = 700.0f;
f32 lbl_1_data_2FEC = 1.5f;
f32 lbl_1_data_2FF0 = 0.75f;
s16 lbl_1_data_2FF4 = 110;
s16 lbl_1_data_2FF6 = 140;
s16 lbl_1_data_2FF8 = 200;
f32 lbl_1_data_2FFC = 3.0f;
Kart::JumpPadProperties lbl_1_data_3000[8] = {
    {50.0f, 50.0f, 35.0f},
    {50.0f, 50.0f, 47.0f},
    {59.0f, 59.0f, 30.0f},
    {73.0f, 73.0f, 45.0f},
    {73.0f, 73.0f, 53.0f},
    {56.0f, 56.0f, 50.0f},
    {55.0f, 55.0f, 35.0f},
    {56.0f, 56.0f, 50.0f},
};
f32 lbl_1_data_3060 = 1.29999995f;
f32 lbl_1_data_3064 = 110.0f;
Kart::JumpPadProperties lbl_1_data_3068[2] = {
    {100.0f, 100.0f, 70.0f},
    {100.0f, 100.0f, 65.0f},
};
s32 lbl_1_data_3080 = 3;
s32 lbl_1_data_3084 = 4;
f32 lbl_1_data_3088[2] = {20.0f, 0.0f};
f32 lbl_1_data_3090[6] = {0.200000003f, 0.25f, 0.400000006f, 0.699999988f, 0.300000012f, 0.25f};
f32 lbl_1_data_30A8[6] = {3.0f, 5.0f, 7.0f, 10.0f, 6.0f, 3.0f};
f32 lbl_1_data_30C0[6] = {0.5f, 0.75f, 1.0f, 1.0f, 0.850000024f, 0.600000024f};
f32 lbl_1_data_30D8[6] = {-1.0f, 105.0f, 115.0f, 145.0f, -1.0f, 95.0f};
s16 lbl_1_data_30F0 = 2;
s16 lbl_1_data_30F2 = 270;
s16 lbl_1_data_30F4 = 2;
s16 lbl_1_data_30F6 = 300;
s16 lbl_1_data_30F8 = 3;
f32 lbl_1_data_30FC = 0.400000006f;
f32 lbl_1_data_3100 = 3.0f;
f32 lbl_1_data_3104[3] = {0.800000012f, 0.899999976f, 1.0f};
f32 lbl_1_data_3110[2] = {0.699999988f, 0.0f};
f32 lbl_1_data_3118[12] = {500.0f, 0.0f, 6000.0f, -1.0f, 500.0f, 5000.0f,
                           6000.0f, -1.0f, 120.0f, 2000.0f, 1000.0f, 45.0f};
} // extern "C"


namespace Kart {


static inline EGG::Vector3f mulScalarVec(f32 s, const EGG::Vector3f& v) {
  EGG::Vector3f r;
  r.x = s * v.x;
  r.y = s * v.y;
  r.z = s * v.z;
  return r;
}

class KartAction : public KartObjectProxy {
public:
  virtual ~KartAction();
  virtual void vf0c();
  virtual void vf10();
  u8 _10[0xc4 - 0x10];
  u32 _c4;
  u32 _c8;
  u16 mFlags;
};

class KartAccessor_44 {
public:
  u8 _00[0x50];
  f32 _50;
  u8 _54;
};

class KartModel {
public:
  u8 _00[0x0c];
  void* _0c;
};

class KartSnd {
public:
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
  virtual void playSound(s32 id, f32 arg);
  virtual void playSoundE4(s32 id, f32 arg);
  virtual void playSoundE8(s32 id, f32 arg);
  u8 _04[0xe0 - 0x04];
  u8 _e0;
};

static inline bool isBattleGameMode(System::RaceConfig::Settings::GameMode mode) {
  bool ret = false;
  if ((u32)(mode - System::RaceConfig::Settings::GAMEMODE_BATTLE) <= 7u &&
      ((1 << (mode - System::RaceConfig::Settings::GAMEMODE_BATTLE)) & 0xc1)) {
    ret = true;
  }
  return ret;
}

static inline bool isBattleMode(System::RaceConfig::Settings::GameMode mode) {
  return mode == System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}
} // namespace Kart

extern "C" void* PlayerSub10_construct(void* raw) {
  0.0f;
  1.0f;
  FLT_EPSILON;
  -1.0f;
  299.0f;
  1.9f;
  10.0f;
  0.5f;

  u8* self = (u8*)raw;
  __ct__Q24Kart15KartObjectProxyFv(self);
  *(void**)(self + 0x0c) = __vt__Q24Kart8KartMove;

  *(void**)(self + 0x108) = __vt__Q24Kart9KartBoost;
  *(u16*)(self + 0x118) = 0;
  for (int i = 0; i < 6; ++i) {
    ((s16*)(self + 0x10c))[i] = 0;
  }
  *(f32*)(self + 0x11c) = 1.0f;
  *(f32*)(self + 0x120) = 1.0f;
  *(f32*)(self + 0x128) = -1.0f;

  u8* reject = self + 0x130;
  __ct__Q24Kart15KartObjectProxyFv(reject);
  *(void**)(reject + 0x0c) = __vt__Q24Kart10KartReject;
  *(f32*)(reject + 0x10) = 0.0f;

  *(f32*)(self + 0x164) = 1.0f;
  *(f32*)(self + 0x168) = 1.0f;
  *(f32*)(self + 0x16c) = 1.0f;
  *(f32*)(self + 0x170) = 1.0f;
  *(f32*)(self + 0x174) = 1.0f;
  *(f32*)(self + 0x178) = 1.0f;
  *(f32*)(self + 0x184) = 1.0f;
  *(u32*)(self + 0x250) = 0;
  *(u16*)(self + 0x254) = 0;

  u8* burnout = self + 0x264;
  __ct__Q24Kart15KartObjectProxyFv(burnout);
  *(void**)(burnout + 0x0c) = __vt__Q24Kart11KartBurnout;

  *(f32*)(self + 0x10) =
      lbl_1_data_3104[System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass];
  if (Kart::isBattleGameMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    *(f32*)(self + 0x10) = lbl_1_data_3110[0];
  }
  return self;
}

static const s16 sLightningDurations[12] = {690, 645, 600, 555, 510, 450,
                                            390, 330, 270, 210, 150, 90};
namespace Kart {


// === Batch 4 Wave 1: .text-ordered Kinoko KartMove functions ([8]..[32]) ===

struct KartMoveAccess;
} // namespace Kart


extern "C" {

void fn_1_6969C(Kart::KartMoveAccess*);
void fn_1_699F4(Kart::KartMoveAccess*) NEVER_INLINE;
void fn_1_6E704(Kart::KartMoveAccess*);
void fn_1_70CF4(Kart::KartMoveAccess*);
void KartMovement_calcBlink(Kart::KartMoveAccess*);
void fn_1_72518(Kart::KartMoveAccess*);
void PlayerSub10_somethingRespawnBoost(Kart::KartMoveAccess*);
void PlayerSub10_updateSlipstream(Kart::KartMoveAccess*);
void PlayerSub10_updateInk(Kart::KartMoveAccess*);
} // extern "C"

namespace Kart {


struct KartMoveOverlay {
  u8 _000[0x0f4];
  f32 mDivingRot;
  f32 mStandStillBoostRot;
  u8 _0fc[0x198 - 0x0fc];
  f32 mBulletUpInterp;
  EGG::Vector3f mBulletUp;
  u8 _1a8[0x1d0 - 0x1a8];
  EGG::Quatf mAutoDriftRot;
  u8 _1e0[0x218 - 0x1e0];
  u32 mLastAirtime;
  s16 mIdleRespawnTimer;
  u8 _21e[0x220 - 0x21e];
  f32 mSpeed220;
  f32 mSpeed224;
  u8 _228[0x288 - 0x228];
  f32 mRawTurn;
  f32 _28c;
  s16 mGhostStopTimer;
};

struct CannonParamsData {
  f32 speed;
  f32 height;
  f32 decelThreshold;
  f32 endSpeed;
};

struct KartBurnoutOverlay {
  u8 _00[0x10];
  u32 mTimer;
  u16 mPhase;
  u16 _16;
  f32 mAmplitude;
  f32 mYaw;
};

struct KartMoveBikeW3 : public KartMoveBike {
  using KartObjectProxy::mAccessor;
  using KartMove::_028;
  using KartMove::mDir;
  using KartMove::mHopStickX;
  using KartMove::mIntVelDir;
  using KartMove::mSpeed;
  using KartMove::mSpeedRatioCapped;
  using KartMove::mUp;
  using KartMoveBike::_2b4;
  using KartMoveBike::mAutoHardStickXFrames;
  using KartMoveBike::mLeanRot;
  using KartMoveBike::mLeanRotCap;
  using KartMoveBike::mLeanRotInc;
  using KartMoveBike::mMaxWheelieRot;
  using KartMoveBike::mTurningParams;
  using KartMoveBike::mWheelieActive;
  using KartMoveBike::mWheelieCooldown;
  using KartMoveBike::mWheelieFrames;
  using KartMoveBike::mWheelieRot;
  using KartMoveBike::mWheelieRotDec;
};

static inline f32 passF(f32 v) {
  return v;
}

static inline void approachF32(f32& cur, f32 target, f32 rate) {
  cur += rate * (target - cur);
}

static inline f32 calcVecAngleRad(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.x * b.x + a.y * b.y + a.z * b.z;
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  f32 len = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
  f32 rad = EGG::Math<f32>::atan2(len, dot);
  return rad > 0.0f ? rad : -rad;
}

struct KartStateBits {
  void* vtbl;
  u32 f[5];
  inline bool on(size_t n) const { return (f[n / 32] & (1u << (n % 32))) != 0; }
  inline u32 bit(size_t n) const { return f[n]; }
  inline bool isBikeBlocked(u32 f0) const {
    bool tbB;
    bool tbC;
    bool tbD;
    bool tbA;
    tbD = true;
    tbC = true;
    tbB = true;
    tbA = true;
    if ((f0 & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0 && (f[1] & 0x1b) == 0) {
      tbA = false;
    }
    if (!tbA && (f[2] & 0x020C0100) == 0) {
      tbB = false;
    }
    if (!tbB && (f[4] & 0x00074E80) == 0) {
      tbC = false;
    }
    if (!tbC && !on(KART_FLAG_OVER_ZIPPER)) {
      tbD = false;
    }
    return tbD;
  }
  inline bool isBikeBlockedA(u32 f0) const {
    bool r = true;
    if ((f0 & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0 && (f[1] & 0x1b) == 0) {
      r = false;
    }
    return r;
  }
  inline bool isBikeBlockedB(u32 f0) const {
    bool r = true;
    if (!isBikeBlockedA(f0) && (f[2] & 0x020C0100) == 0) {
      r = false;
    }
    return r;
  }
  inline bool isBikeBlockedC(u32 f0) const {
    bool r = true;
    if (!isBikeBlockedB(f0) && (f[4] & 0x00074E80) == 0) {
      r = false;
    }
    return r;
  }
  inline bool isBikeBlockedD(u32 f0) const {
    bool r = true;
    if (!isBikeBlockedC(f0) && !on(KART_FLAG_OVER_ZIPPER)) {
      r = false;
    }
    return r;
  }
  inline bool isSlipBlockedA() const {
    bool r = true;
    if ((f[2] & 0x080C0100) == 0 && (f[0] & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
      r = false;
    }
    return r;
  }
  inline bool isSlipBlockedB() const {
    bool r = true;
    if (!isSlipBlockedA() && (f[4] & (1u << (135 - 128))) == 0) {
      r = false;
    }
    return r;
  }
  inline bool isSlipBlockedC() const {
    bool r = true;
    if (!isSlipBlockedB() && (f[1] & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
      r = false;
    }
    return r;
  }
};
static inline const KartStateBits* stBits(const KartState* st) {
  return (const KartStateBits*)st;
}

// Read through a const pointer. The compiler does not merge this load with one through a
// non-const pointer.
static inline const KartAccessor* readOnly(const KartAccessor* accessor) {
  return accessor;
}

static inline const KartObjectProxy* readOnly(const KartObjectProxy* proxy) {
  return proxy;
}

static inline KartState* reloadSt(KartAccessor* acc) {
  return *(KartState* volatile*)&acc->mKartState;
}

static inline bool bitOn32(u32 bits, u32 bit) {
  return (bits & (1u << bit)) != 0;
}

template <typename T>
static inline bool isMidHopBits(const KartStateBits* st, T* self) {
  bool r = false;
  if (st->on(KART_FLAG_AUTO_DRIFT) && self->mHopPosY > 0.0f) {
    r = true;
  }
  return r;
}

static inline System::RaceManager* getRMInline(System::RaceManager* p) {
  return p;
}

static inline bool isBoostBlockedACB(KartMove* self) {
  bool a;
  bool c;
  bool b;
  c = true;
  b = true;
  a = true;
  if ((self->kartState()->field(2) & 0x080C0100) == 0 &&
      (self->kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (a == 0 && (self->kartState()->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (b == 0 && (self->kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

static inline bool isBoostBlockedCBA(KartMove* self) {
  bool c = true;
  bool b = true;
  bool a = true;
  if ((self->kartState()->field(2) & 0x080C0100) == 0 &&
      (self->kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (a == 0 && (self->kartState()->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (b == 0 && (self->kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

static inline bool isBoostBlockedL1St(KartState* st) {
  bool a = true;
  if ((st->field(2) & 0x080C0100) == 0 && (st->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  return a;
}

static inline bool isBoostBlockedL2St(KartState* st) {
  bool b = true;
  if (!isBoostBlockedL1St(st) && (st->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  return b;
}

static inline bool isBoostBlockedL3St(KartState* st) {
  bool c = true;
  if (!isBoostBlockedL2St(st) && (st->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

struct KartMoveW1 : public KartMove {
  using KartObjectProxy::mAccessor;
  using KartMove::_01c;
  using KartMove::_028;
  using KartMove::_0ec;
  using KartMove::_0f0;
  using KartMove::_102;
  using KartMove::_15c;
  using KartMove::_160;
  using KartMove::_17c;
  using KartMove::_180;
  using KartMove::_188;
  using KartMove::_18e;
  using KartMove::_1e4;
  using KartMove::_236;
  using KartMove::_23c;
  using KartMove::_23e;
  using KartMove::_240;
  using KartMove::_someTimer;
  using KartMove::mAcceleration;
  using KartMove::mAutoDriftAngle;
  using KartMove::mAutoDriftStartFrameCounter;
  using KartMove::mBackwardsAllowCounter;
  using KartMove::mBaseSpeed;
  using KartMove::mBoost;
  using KartMove::mBumpTimer;
  using KartMove::mBurnout;
  using KartMove::mCannonDir;
  using KartMove::mCannonEntryPos;
  using KartMove::mCannonLength;
  using KartMove::mCannonOrthog;
  using KartMove::mCannonProgress;
  using KartMove::mCrushTimer;
  using KartMove::mDir;
  using KartMove::mDirDiff;
  using KartMove::mDriftingParams;
  using KartMove::mDriftState;
  using KartMove::mDrivingDirection;
  using KartMove::mFlags;
  using KartMove::mFloorCollisionCount;
  using KartMove::mHalfPipe;
  using KartMove::mHardSpeedLimit;
  using KartMove::mHasLandingDir;
  using KartMove::mHitboxScale;
  using KartMove::mHopDir;
  using KartMove::mHopFrame;
  using KartMove::mHopGravity;
  using KartMove::mHopPosY;
  using KartMove::mHopStickX;
  using KartMove::mHopUp;
  using KartMove::mHopVelY;
  using KartMove::mInkTimer;
  using KartMove::mIntVelDir;
  using KartMove::mInvScale;
  using KartMove::mJump;
  using KartMove::mJumpPadBoostMultiplier;
  using KartMove::mJumpPadProperties;
  using KartMove::mKartScale;
  using KartMove::mKclRotFactor;
  using KartMove::mKclSpeedFactor;
  using KartMove::mKclWheelRotFactor;
  using KartMove::mKclWheelSpeedFactor;
  using KartMove::mLandingAngle;
  using KartMove::mLandingDir;
  using KartMove::mLastDir;
  using KartMove::mLastSpeed;
  using KartMove::mMegaEndScale;
  using KartMove::mMegaTimer;
  using KartMove::mMtCharge;
  using KartMove::mOffroadInvincibilityTimer;
  using KartMove::mOutsideDriftAngle;
  using KartMove::mOutsideDriftBonus;
  using KartMove::mOutsideDriftLastDir;
  using KartMove::mPadType;
  using KartMove::mRampBoostTimer;
  using KartMove::mRealTurn;
  using KartMove::mReject;
  using KartMove::mRespawnTimer;
  using KartMove::mScale;
  using KartMove::mShockSpeedMultiplier;
  using KartMove::mShockTimer;
  using KartMove::mSmoothedForward;
  using KartMove::mSmoothedUp;
  using KartMove::mSmtCharge;
  using KartMove::mSoftSpeedLimit;
  using KartMove::mSpeed;
  using KartMove::mSpeedDragMultiplier;
  using KartMove::mSpeedMult;
  using KartMove::mSpeedRatio;
  using KartMove::mSpeedRatioCapped;
  using KartMove::mSsmtCharge;
  using KartMove::mSsmtDisableAccelTimer;
  using KartMove::mSsmtLeewayTimer;
  using KartMove::mTimeInRespawn;
  using KartMove::mTotalScale;
  using KartMove::mUp;
  using KartMove::mWeightedTurn;
  using KartMove::mZipperBoostDuration;
  using KartMove::mZipperBoostTimer;

  inline bool w1IsBoostBlocked() {
    return isBoostBlockedACB(this);
  }

  inline void w1ClearFlag92() {
    if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
      kartState()->reset(KART_FLAG_STH_92);
      _18e = 0;
      u8 idx = getPlayerIdx();
      ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
    }
  }

  inline void w1UpdateSpecialFloor() {
    if (!isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance,
                                                                    System::RACE)) {
      return;
    }
    if (mPadType & PAD_TYPE_BOOST_PANEL) {
      if (!w1IsBoostBlocked()) {
        s16 dur = lbl_1_data_2F5A;
        fn_1_193594(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()]);
        AudioKartActor_playBoostSound(kartSnd());
        bool activated = false;
        u16& activeFlags = *(u16*)((u8*)this + 0x118);
        s16* timer = &((s16*)((u8*)this + 0x10c))[2];
        if ((activeFlags & 4) == 0 || dur > *timer) {
          *timer = dur;
          activeFlags |= 4;
          *(f32*)((u8*)this + 0x124) = lbl_1_data_30C0[2];
          activated = true;
        }
        if (activated) {
          kartState()->set(KART_FLAG_BOOST);
          fn_1_80A8C(this, *(f32*)((u8*)this + 0x124));
          KartObjectProxy_playCharacterSound(this, 6);
          fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)dur);
          fn_1_2C39A4(kartModel());
          fn_1_80C90(this, 4, 0, 1);
        }
        if (lbl_1_data_2F5A > mOffroadInvincibilityTimer) {
          mOffroadInvincibilityTimer = lbl_1_data_2F5A;
        }
        kartState()->set(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
        w1ClearFlag92();
      }
    }
    if (mPadType & PAD_TYPE_BOOST_RAMP) {
      const KartState* st;
      KartAccessor* acc;
      bool a;
      bool b;
      bool c;
      c = true;
      b = true;
      a = true;
      acc = mAccessor;
      st = readOnly(acc)->mKartState;
      if ((st->field(2) & 0x080C0100) == 0 &&
          (st->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
        a = false;
      }
      if (!a && (st->field(4) & (1u << (135 - 128))) == 0) {
        b = false;
      }
      if (!b && (st->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
        c = false;
      }
      if (!c) {
        acc->mKartState->set(KART_FLAG_RAMP_BOOST);
        s16 dur = lbl_1_data_2F5A;
        mRampBoostTimer = dur;
        setOffroadInvincibility(dur);
        AudioKartActor_playRampSound(kartSnd());
        fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)lbl_1_data_2F5A);
        fn_1_80068(this, 4, 1, 1.0f);
        w1ClearFlag92();
      }
    }
    if (mPadType & PAD_TYPE_JUMP_PAD) {
      PlayerSub10_tryStartJumpPad((KartMoveAccess*)this, *(s32*)((u8*)kartState() + 0x78));
    }
    mPadType = PAD_TYPE_NONE;
  }
};

static inline bool isOffroadInvincibleW1(KartState* st) {
  bool inv = true;
  if (!st->on(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY) && (st->field(2) & 0x28008000) == 0) {
    inv = false;
  }
  return inv;
}

static inline bool isOffroadInvincible58W1(KartState* st) {
  return st->on(58) || (st->field(2) & 0x28008000) != 0;
}

static inline bool isWaterInvincibleW1(KartState* st) {
  return isOffroadInvincible58W1(st) || st->on(63);
}

static inline bool isBoostBlockedF1(KartState* st) {
  return (st->field(2) & 0x080C0100) != 0 || st->on(KART_FLAG_BEFORE_RESPAWN);
}

static inline bool isBoostBlockedF2(KartState* st) {
  return isBoostBlockedF1(st) || st->on(135);
}

static inline bool isBoostBlockedF3(KartState* st) {
  return isBoostBlockedF2(st) || st->on(KART_FLAG_HIT_ITEM_OR_OBJ);
}

static inline bool clampMinBoolF32(f32& val, f32 minVal) {
  if (minVal > val) {
    val = minVal;
    return true;
  }
  return false;
}

static inline void multVector33To(EGG::Vector3f& out, const EGG::Matrix34f& m,
                                  const EGG::Vector3f& v) {
  f32 z = m.mtx[2][0] * v.x + m.mtx[2][1] * v.y + m.mtx[2][2] * v.z;
  f32 y = m.mtx[1][0] * v.x + m.mtx[1][1] * v.y + m.mtx[1][2] * v.z;
  f32 x = m.mtx[0][0] * v.x + m.mtx[0][1] * v.y + m.mtx[0][2] * v.z;
  out.z = z;
  out.y = y;
  out.x = x;
}

static inline void wallContactPosition(EGG::Vector3f& result, const EGG::Vector3f& position,
                                       const EGG::Vector3f& tangent, const EGG::Vector3f& normal,
                                       f32 signedRadius) {
  const f32 x = position.x + tangent.x;
  const f32 y = position.y + tangent.y;
  const f32 z = position.z + tangent.z;
  f32 contactX = x + signedRadius * normal.x;
  f32 contactY = y + signedRadius * normal.y;
  f32 contactZ = z + signedRadius * normal.z;
  result.set(contactX, contactY, contactZ);
}

static inline void blendUp(EGG::Vector3f& up, const EGG::Vector3f& normal, f32 factor) {
  EGG::Vector3f step;
  step.x = normal.x - up.x;
  step.y = normal.y - up.y;
  step.z = normal.z - up.z;
  step.x *= factor;
  step.y *= factor;
  step.z *= factor;
  up.x += step.x;
  up.y += step.y;
  up.z += step.z;
}

static inline void lerpVec3InPlace(EGG::Vector3f& cur, const EGG::Vector3f& target, f32 rate) {
  EGG::Vector3f diff;
  diff.x = target.x - cur.x;
  diff.y = target.y - cur.y;
  diff.z = target.z - cur.z;
  diff.x *= rate;
  diff.y *= rate;
  diff.z *= rate;
  cur.x += diff.x;
  cur.y += diff.y;
  cur.z += diff.z;
}

static inline EGG::Vector3f getPoseCol1Ret(const EGG::Matrix34f& m) {
  EGG::Vector3f out;
  out.x = m.mtx[0][1];
  out.y = m.mtx[1][1];
  out.z = m.mtx[2][1];
  return out;
}

static inline void clampRangeRefF32(f32& val, f32 lo, f32 hi) {
  if (lo > val) {
    val = lo;
  } else if (hi < val) {
    val = hi;
  }
}

static inline void clampMinF32(f32& val, f32 minVal) {
  if (minVal > val) {
    val = minVal;
  }
}
} // namespace Kart

extern "C" void PlayerSub10_update(Kart::KartMove* self_);


extern "C" {


void PlayerSub10_somethingWheelieBump(Kart::KartMove* self_);
} // extern "C"


namespace Kart {

static inline f32 calcAngleRadVec(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.dot(b);
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  f32 len = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
  return EGG::Math<f32>::abs(EGG::Math<f32>::atan2(len, dot));
}

static inline void setCrossVec(EGG::Vector3f& out, const EGG::Vector3f& a,
                               const EGG::Vector3f& b) {
  out.set(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

struct Vec3Words {
  u32 x, y, z;
};

static inline void setAxisRotWithEx(EGG::Matrix34f& m, EGG::Vector3f& axis, EGG::Vector3f& ex,
                                    f32 rad, bool useEx) {
  const Vec3Words* src = (const Vec3Words*)&RKSystem_ex;
  Vec3Words* dst = (Vec3Words*)&ex;
  dst->x = src->x;
  dst->y = src->y;
  dst->z = src->z;
  if (useEx) {
    m.setAxisRotation(ex, rad);
    return;
  }
  m.setAxisRotation(axis, rad);
}
} // namespace Kart


extern "C" {


void PlayerSub10_updateDirs(Kart::KartMove* self_);

static inline bool isTurnBlockedL1(Kart::KartState* st) {
  bool a = true;
  if (!st->on(Kart::KART_FLAG_BEFORE_RESPAWN) && (st->field(1) & 0x1b) == 0) {
    a = false;
  }
  return a;
}

static inline bool isTurnBlockedL2(Kart::KartState* st) {
  bool b = true;
  if (!isTurnBlockedL1(st) && (st->field(2) & 0x020C0100) == 0) {
    b = false;
  }
  return b;
}

static inline bool isTurnBlockedL3(Kart::KartState* st) {
  bool c = true;
  if (!isTurnBlockedL2(st) && (st->field(4) & 0x00074E80) == 0) {
    c = false;
  }
  return c;
}

static inline bool isTurnBlocked(Kart::KartState* st) {
  bool d = true;
  if (!isTurnBlockedL3(st) && !st->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    d = false;
  }
  return d;
}

void calcTurn__Q24Kart8KartMoveFv(Kart::KartMove* self_);

static inline bool isSoftGroundBits(const Kart::KartStateBits* st) {
  bool r = false;
  if ((st->bit(3) & (1u << (99 - 96))) != 0 && st->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    r = true;
  }
  return r;
}

void calcVehicleSpeed__Q24Kart8KartMoveFv(Kart::KartMoveW1* self);

f32 fn_1_6AC74(Kart::KartMove* self_);

static inline EGG::Vector3f mulVecComp(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return EGG::Vector3f(a.x * b.x, a.y * b.y, a.z * b.z);
}

static inline EGG::Vector3f mulScalarVecXYZ(f32 s, const EGG::Vector3f& v) {
  EGG::Vector3f out;
  out.x = s * v.x;
  out.y = s * v.y;
  out.z = s * v.z;
  return out;
}

static inline const EGG::Vector3f& getUpInline(const Kart::KartMoveW1* s) {
  return s->mUp;
}

static inline f32 angleBetweenFromCross(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.dot(b);
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  f32 len = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
  return EGG::Math<f32>::abs(EGG::Math<f32>::atan2(len, dot));
}

void fn_1_6AEEC(Kart::KartMoveW1* self, f32 lastSpeed, f32 wallColSeverity);

void PlayerSub10_updateAcceleration(Kart::KartMove* self_);

void PlayerSub10_updateOffroad(Kart::KartMove* self_);

// === Batch 4 Wave 2: .text-ordered Kinoko KartMove functions ([34]..[46]) ===

static inline bool isMidHopW2(Kart::KartMoveW1* self) {
  return self->kartState()->on(Kart::KART_FLAG_AUTO_DRIFT) && self->mHopPosY > 0.0f;
}

static inline bool isMovingForwards(const Kart::KartStateBits* st, const Kart::KartMoveW1* self) {
  bool fwd = true;
  if (st->on(Kart::KART_FLAG_BRAKE) && !(self->mSpeed > 0.0f)) {
    fwd = false;
  }
  return fwd;
}

void PlayerSub10_updateRotation(Kart::KartMoveW1* self);

void fn_1_6CA20(Kart::KartMoveW1* self, f32* turn);

void calcVehicleRotation__Q24Kart8KartMoveFf(Kart::KartMove* self_, f32 turn);

static inline f32 clampRangeF32(f32 val, f32 lo, f32 hi) {
  if (lo > val) {
    return lo;
  }
  if (hi < val) {
    return hi;
  }
  return val;
}

f32 PlayerSub10_updateStandstillBoostRot(Kart::KartMove* self_);

static inline void stepVecTowards(EGG::Vector3f& cur, const EGG::Vector3f& target, f32 rate) {
  EGG::Vector3f delta;
  delta.x = target.x - cur.x;
  delta.y = target.y - cur.y;
  delta.z = target.z - cur.z;
  delta.x = delta.x * rate;
  delta.y = delta.y * rate;
  delta.z = delta.z * rate;
  cur += delta;
  cur.normalise();
}

void PlayerSub10_updateTop(Kart::KartMoveW1* self);

void PlayerSub10_updateManualDrift(Kart::KartMoveW1* self);

void PlayerSub10_updateAutoDrift(Kart::KartMove* self_);
} // extern "C"



extern "C" {


void PlayerSub10_startManualDrift(Kart::KartMoveW1* self);

// === Batch 4 Wave 3A: .text-ordered zero-atan2 KartMove functions ([84]..[149]) ===

void fn_1_705E4(Kart::KartMove* self_);

void fn_1_70A0C(Kart::KartMove* self_);

void fn_1_71034(Kart::KartMove* self_);

void PlayerSub10_updateStickyRoad(Kart::KartMoveW1* self);

void PlayerSub10_setInitialPhysicsValues(Kart::KartMove* self_, const EGG::Vector3f& position,
                                         const EGG::Vector3f& angles);

static inline void checkMissionFloorVariantW3(Kart::KartMove* move, const EGG::Vector3f& pos) {
  f32 radius = 250.0f;
  u32 typeMask = 0;
  Field::ColInfo* ci = gColInfo;
  EGG::Vector3f prevPos = pos;
  prevPos.y += 300.0f;
  u8 variant = 0;
  if (Field::CourseModel::spInstance->checkSpherePartialPush(
          pos, prevPos, 0x20e80dff, ci, &typeMask, radius, 0)) {
    if (Field::lookupCollisionEntry(&typeMask, 0x20e80fff)) {
      variant = (Field::closestCollisionEntry->attribute >> 8) & 7;
    }
  }
  KartObjectProxy_initLights(move, variant);
}

struct Bss7068Stub {
  u8 _0[0x4ec];
  u8 flags[12];
  inline void setRespawnFlag(u8 idx) { flags[idx] = 1; }
};

static inline void setEffRespawnFlagW10(u8 idx) {
  ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x69] = 1;
}

struct CoinMgrStub {
  u8 _0[0x1f68];
  u8 flags[12];
  inline void setRespawnFlag(u8 idx) { flags[idx] = 1; }
};

static inline void clearItemPlayerW9(u8 idx) {
  clear__Q24Item10ItemPlayerFb(&spInstance__Q24Item11ItemManager->entries[idx], 0);
}

static inline void initItemPointW9(u8 idx, u8 itemPt) {
  init__Q24Item9ItemPointFUcb((u8*)&spInstance__Q24Item11ItemManager->entries[idx] + 0x44, itemPt, 1);
}

void PlayerSub10_doRespawn(Kart::KartMoveW1* self);

void fn_1_74294(Kart::KartMove* self, const EGG::Vector3f& pos);

void fn_1_74388(Kart::KartMove* self_);

void PlayerSub10_updateCannon(Kart::KartMoveW1* self);

void PlayerPointers_getCannonPosAndDir(Kart::KartObjectProxy* self, EGG::Vector3f* posOut,
                                       EGG::Vector3f* dirOut);

void PlayerSub10_activateBullet(Kart::KartMoveW1* self, s32 arg);
} // extern "C"

// === Batch 4 Wave 3B: .text-ordered final 9 KartMove/KartReject/KartMoveBike/KartBurnout fns ([155]..[205]) ===



extern "C" {


bool fn_1_75D08(Kart::KartReject* self);

static inline void copyPoseCol1W4(EGG::Vector3f& out, const EGG::Matrix34f& pose) {
  out.x = pose.mtx[0][1];
  out.y = pose.mtx[1][1];
  out.z = pose.mtx[2][1];
}

void KartMovement_updateFromPseaVenice(Kart::KartMove* self_);

static inline f32 calcAngleRadW5(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.dot(b);
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  f32 len = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
  f32 angle = EGG::Math<f32>::atan2(len, dot);
  return angle > 0.0f ? angle : -angle;
}

void PlayerSub10_updateDiving(Kart::KartMoveW1* self);

void fn_1_76ADC(Kart::KartMove* self_);

f32 fn_1_775F0(void*, const f32* a, const f32* b, f32 maxAngle);

void calcVehicleRotation__Q24Kart12KartMoveBikeFf(Kart::KartMoveBike* self_, f32 turn);

void KartMoveBike_updateWheelie(Kart::KartMoveBike* self_);

void onCalc__Q24Kart11KartBurnoutFv(Kart::KartBurnout* self_);
} // extern "C"


namespace Kart {


enum TriggerRespawnSnd {
  TRIGGER_RESPAWN_SND_NORMAL = 0x1a,
  TRIGGER_RESPAWN_SND_AUTO_DRIFT = 0x1b,
};

static inline f32 lerpAcc(f32 x, f32 x0, f32 x1, f32 y0, f32 y1) {
  return y0 + ((y1 - y0) / (x1 - x0)) * (x - x0);
}

static inline bool isBoostBlocked(KartMove* self) {
  bool a = true;
  bool b = true;
  bool c = true;
  if ((self->kartState()->field(2) & 0x080C0100) == 0 &&
      (self->kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (a == 0 && (self->kartState()->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (b == 0 && (self->kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

inline void KartMove::applyStartBoostImpl(s16 frames) {
  fn_1_193594(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()]);
  AudioKartActor_playBoostSound(kartSnd());
  if (mBoost.activate(0, frames)) {
    kartState()->set(KART_FLAG_BOOST);
    fn_1_80A8C(this, mBoost._1c_val());
    KartObjectProxy_playCharacterSound(this, 6);
    fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)frames);
    fn_1_2C39A4(kartModel());
    fn_1_80C90(this, 4, 0, 1);
  }
  fn_1_191454(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], frames);
  fn_1_80068(this, 3, 1, 1.0f);
}

extern "C" void PlayerSub10_applyStartBoost(KartMove* self, s16 frames);

static inline bool isShrinkBlocked(KartMove* self) {
  bool blocked = true;
  if ((self->kartState()->field(1) & 0x102) == 0 &&
      (self->kartState()->field(2) & 0x020C6000) == 0) {
    blocked = false;
  }
  return blocked;
}

static inline bool clampMaxF(f32& val, f32 maxVal) {
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

static inline EGG::Vector3f subVec(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return EGG::Vector3f(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline EGG::Vector3f lerpDiffRC(const EGG::Vector3f& cur, const EGG::Vector3f& tgt, f32 rate) {
  EGG::Vector3f d;
  f32 cx, cy, cz, dx, dz, dy;
  cx = cur.x;
  dx = tgt.x - cx;
  cy = cur.y;
  dy = tgt.y - cy;
  cz = cur.z;
  dz = tgt.z - cz;
  d.x = dx * rate;
  d.y = dy * rate;
  d.z = dz * rate;
  return d;
}

struct QuatCopyLayout {
  EGG::Vector3f v;
  f32 w;
};

struct QuatRawLayout {
  f32 x, y, z, w;
};

static inline void assignQuatPair(EGG::Quatf& dst1, EGG::Quatf& dst2, const EGG::Quatf& src) {
  *(QuatRawLayout*)&dst2 = *(QuatRawLayout*)&dst1 = *(const QuatRawLayout*)&src;
}

static inline bool isBackwardsSpeed(f32 spd) {
  return spd < 0.0f;
}

// === Pass 2 helpers & pure data-only KartMove functions ===

struct RaceModeVtblEx {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c(u8, u8);
};

struct KartMoveAccess : public KartMove {
  using KartObjectProxy::mAccessor;
  using KartMove::_0ec;
  using KartMove::_0f0;
  using KartMove::_188;
  using KartMove::_18e;
  using KartMove::_236;
  using KartMove::_someTimer;
  using KartMove::_102;
  using KartMove::mBoost;
  using KartMove::mDir;
  using KartMove::mDriftState;
  using KartMove::mDriftingParams;
  using KartMove::mFlags;
  using KartMove::mFloorCollisionCount;
  using KartMove::mHopStickX;
  using KartMove::mInkTimer;
  using KartMove::mIntVelDir;
  using KartMove::mInvincibilityTimer;
  using KartMove::mJump;
  using KartMove::mJumpPadBoostMultiplier;
  using KartMove::mJumpPadProperties;
  using KartMove::mKartScale;
  using KartMove::mKclRotFactor;
  using KartMove::mKclSpeedFactor;
  using KartMove::mKclWheelRotFactor;
  using KartMove::mKclWheelSpeedFactor;
  using KartMove::mLandingDir;
  using KartMove::mLastDir;
  using KartMove::mMegaEndScale;
  using KartMove::mMegaTimer;
  using KartMove::mMtCharge;
  using KartMove::mOffroadInvincibilityTimer;
  using KartMove::mOutsideDriftAngle;
  using KartMove::mOutsideDriftBonus;
  using KartMove::mOutsideDriftLastDir;
  using KartMove::mPadType;
  using KartMove::mRampBoostTimer;
  using KartMove::mRespawnTimer;
  using KartMove::mScale;
  using KartMove::mShockTimer;
  using KartMove::mSmoothedForward;
  using KartMove::mSmoothedUp;
  using KartMove::mSmtCharge;
  using KartMove::mSpeed;
  using KartMove::mSpeedMult;
  using KartMove::mSpeedRatioCapped;
  using KartMove::mSsmtCharge;
  using KartMove::mSsmtDisableAccelTimer;
  using KartMove::mSsmtLeewayTimer;
  using KartMove::mTimeInRespawn;
  using KartMove::mTotalScale;
  using KartMove::mUp;
  using KartMove::mZipperBoostDuration;
  using KartMove::mZipperBoostTimer;
  inline void activateBoostCore(s32 type, s16 frames) {
    fn_1_193594(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()]);
    AudioKartActor_playBoostSound(kartSnd());
    if (mBoost.activate(type, frames)) {
      kartState()->set(KART_FLAG_BOOST);
      fn_1_80A8C(this, mBoost._1c_val());
      KartObjectProxy_playCharacterSound(this, 6);
      fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)frames);
      fn_1_2C39A4(kartModel());
      fn_1_80C90(this, 4, 0, 1);
    }
  }
  inline void clearFlag92Inline() {
    if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
      kartState()->reset(KART_FLAG_STH_92);
      _18e = 0;
      u8 idx = getPlayerIdx();
      ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
    }
  }
  inline void endCrushInline() {
    if (readOnly(accessor())->mKartState->on(KART_FLAG_CRUSHED)) {
      kartState()->field(2) &=
          ~((1u << (KART_FLAG_CRUSHED - 64)) | (1u << (KART_FLAG_CRUSHED_2 - 64)));
      kartSnd()->playSound(0x1a5, 0.0f);
      mKartScale->endCrush();
    }
  }
  inline bool isBoostBlockedImpl() {
    bool a = true;
    bool b = true;
    bool c = true;
    if ((kartState()->field(2) & 0x080C0100) == 0 &&
        (kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
      a = false;
    }
    if (a == 0 && (kartState()->field(4) & (1u << (135 - 128))) == 0) {
      b = false;
    }
    if (b == 0 && (kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
      c = false;
    }
    return c;
  }
  inline bool isBoostBlockedL1() {
    bool a = true;
    if ((kartState()->field(2) & 0x080C0100) == 0 &&
        (kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
      a = false;
    }
    return a;
  }
  inline bool isBoostBlockedL2() {
    bool b = true;
    if (!isBoostBlockedL1() && (kartState()->field(4) & (1u << (135 - 128))) == 0) {
      b = false;
    }
    return b;
  }
  inline bool isShrinkBlockedImpl() {
    KartAccessor* acc = mAccessor;
    bool blocked = true;
    if ((readOnly(acc)->mKartState->field(1) & 0x102) == 0 &&
        (readOnly(acc)->mKartState->field(2) & 0x020C6000) == 0) {
      blocked = false;
    }
    return blocked;
  }
  inline bool isBoostBlocked3Layer() {
    return isBoostBlockedL3St(kartState());
  }
  inline bool isBoostBlockedCBAImpl() {
    return isBoostBlockedCBA(this);
  }
  inline bool isBoostBlockedACBImpl() {
    return isBoostBlockedCBA(this);
  }
  inline bool isBoostBlockedOrImpl() {
    bool blocked = false;
    if ((kartState()->field(2) & 0x080C0100) != 0 || kartState()->on(KART_FLAG_BEFORE_RESPAWN) ||
        kartState()->on(135) || kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ)) {
      blocked = true;
    }
    return blocked;
  }
  inline void applyBoostPanelInline() {
    if (isBoostBlocked(this)) {
      return;
    }
    s16 dur = lbl_1_data_2F5A;
    activateBoostCore(2, dur);
    setOffroadInvincibility(lbl_1_data_2F5A);
    clearFlag92Inline();
  }
  inline void applyBoostRampInline() {
    const KartState* st;
    KartAccessor* acc;
    bool a;
    bool b;
    bool c;
    c = true;
    b = true;
    a = true;
    acc = mAccessor;
    st = readOnly(acc)->mKartState;
    if ((st->field(2) & 0x080C0100) == 0 &&
        (st->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
      a = false;
    }
    if (!a && (st->field(4) & (1u << (135 - 128))) == 0) {
      b = false;
    }
    if (!b && (st->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
      c = false;
    }
    if (c) {
      return;
    }
    acc->mKartState->set(KART_FLAG_RAMP_BOOST);
    s16 dur = lbl_1_data_2F5A;
    mRampBoostTimer = dur;
    setOffroadInvincibility(dur);
    AudioKartActor_playRampSound(kartSnd());
    fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)lbl_1_data_2F5A);
    fn_1_80068(this, 4, 1, 1.0f);
    clearFlag92Inline();
  }
  inline void setStoppedFlagsInline() {
    if ((readOnly(accessor())->mKartState->field(2) & 0x000C0000) == 0) {
      kartState()->set(82);
    }
    kartState()->set(KART_FLAG_HAS_STOPPED);
  }
  inline void setOffroadInvInline(s16 timer) {
    if (timer > mOffroadInvincibilityTimer) {
      mOffroadInvincibilityTimer = timer;
    }
    kartState()->set(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
  }
  inline void calcMtChargeBonusInline(s16& charge, s16 inward, s16 outward, f32 threshold) {
    s16 left = inward;
    s16 right = outward;
    if (mHopStickX == -1) {
      left = outward;
      right = inward;
    }
    f32 stickX = kartState()->stickX();
    if (stickX < -threshold) {
      charge += left;
    } else if (stickX > threshold) {
      charge += right;
    }
  }
};

struct KartMoveBikeAccess : public KartMoveBike {
  inline void initTrickZipperImpl(const KartSettings* settings) {
    mJump = new KartJumpBike(this);
    mHalfPipe = new KartHalfPipe();
    mKartScale = new KartScale(settings);
  }
  inline void setTurnParamsImpl() {
    setTurnParams__Q24Kart8KartMoveFv(this);
    switch (PlayerPointers_getVehicleType(this)) {
    case 1:
      mTurningParams = &lbl_1_data_2E78[0];
      break;
    case 2:
      mTurningParams = &lbl_1_data_2E78[1];
      break;
    }
    const BikeTurningParamsData* tp;
    if (!isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, System::RACE)) {
      tp = (const BikeTurningParamsData*)mTurningParams;
      mLeanRotInc = tp->leanRotIncCountdown;
      mLeanRotCap = tp->leanRotCapCountdown;
    } else {
      tp = (const BikeTurningParamsData*)mTurningParams;
      mLeanRotInc = tp->leanRotIncRace;
      mLeanRotCap = tp->leanRotCapRace;
    }
  }
};

static inline bool isBoostBlockedEndTrick(KartMove* self) {
  bool b = true;
  bool a = true;
  bool c = true;
  if ((self->kartState()->field(2) & 0x080C0100) == 0 &&
      (self->kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (a == 0 && (self->kartState()->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (b == 0 && (self->kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

static inline bool isBoostBlockedBAC(KartMove* self) {
  bool b = true;
  bool a = true;
  bool c = true;
  if ((self->kartState()->field(2) & 0x080C0100) == 0 &&
      (self->kartState()->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (a == 0 && (self->kartState()->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (b == 0 && (self->kartState()->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  return c;
}

static inline bool clampMaxS16(s16& val, s16 maxVal) {
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

static inline bool stepDownToZeroS16(s16& val) {
  val--;
  if (val < 0) {
    val = 0;
    return true;
  }
  return false;
}

template <typename T>
static inline bool isActionAtFrame(T* act, const s16& frame) {
  s16 f = frame;
  return (u32)(s32)f == act->_c4;
}

static inline void notifyBattleCoinLoss(System::RaceManager* rm, u8 p1, u8 p2,
                                        System::RaceConfig::Settings::GameMode& gm) {
  gm = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (gm == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      ((RaceModeVtblEx*)rm->raceMode)->vf2c(p1, p2);
    } else if (battleType == 1) {
      ((RaceModeVtblEx*)rm->raceMode)->vf2c(p1, p2);
    }
  } else if (!(gm != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               gm != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      ((RaceModeVtblEx*)rm->raceMode)->vf2c(p1, p2);
    } else if (battleType == 1) {
      ((RaceModeVtblEx*)rm->raceMode)->vf2c(p1, p2);
    }
  }
}


} // namespace Kart


extern "C" {


s16 getStarDuration();

u16 fn_1_78C7C(Kart::KartMove* self);

s16 fn_1_6ECA8(Kart::KartMoveAccess* self);

Kart::KartMoveBike* PlayerSub10Bike_init(Kart::KartMoveBike* self);

Kart::KartReject* fn_1_756EC(Kart::KartReject* self);

void fn_1_715F4(Kart::KartMoveAccess* self);

void createComponents__Q24Kart12KartMoveBikeFPCQ24Kart12KartSettings(Kart::KartMoveBikeAccess* self,
                                     const Kart::KartSettings* settings);

void setTurnParams__Q24Kart12KartMoveBikeFv(Kart::KartMoveBikeAccess* self);

void fn_1_713C4(Kart::KartMoveAccess* self);

void fn_1_6E284(Kart::KartMoveAccess* self);

void activateGesso__Q24Kart8KartMoveFb(Kart::KartMoveAccess* self, s32 arg);

bool fn_1_6E9D8(Kart::KartMoveAccess* self, s32 expectedState, s16& charge, s16 baseBonus,
                s16 maxCharge);

void fn_1_7710C(Kart::KartMoveAccess* self);

void fn_1_71FF0(Kart::KartMoveAccess* self);

void fn_1_71EC4(Kart::KartMoveAccess* self);

void fn_1_6ECDC(Kart::KartMoveAccess* self, s32 type, s16 frames);

void KartMovement_calcBlink(Kart::KartMoveAccess* self);

void activateStar__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self);

void fn_1_6F7B8(Kart::KartMoveAccess* self);

void PlayerSub10_endTrick(Kart::KartMoveAccess* self);

void activateMega__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self);

void fn_1_6EE1C(Kart::KartMoveAccess* self);

void PlayerSub10_activateMushroom(Kart::KartMoveAccess* self);

void setTurnParams__Q24Kart8KartMoveFv(Kart::KartMove* base);

void fn_1_70CF4(Kart::KartMoveAccess* self);

void PlayerSub10_updateSpecialFloor(Kart::KartMoveAccess* self);

// === Batch 3: 10 db=1, rb=0 KartMove monsters (7,120B) ===

static inline bool isBoostBlockedOr(Kart::KartState* st) {
  bool blocked = false;
  if ((st->field(2) & 0x080C0100) != 0 || st->on(Kart::KART_FLAG_BEFORE_RESPAWN) || st->on(135) ||
      st->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    blocked = true;
  }
  return blocked;
}

static inline void setInkOverlay(Kart::KartAccessor_44* a44, u8 flag, f32 val) {
  a44->_54 = flag;
  a44->_50 = val;
}

static inline void stepMtChargeInline(Kart::KartMoveAccess* self, s32 expectedState, s16& charge,
                                      s16 baseBonus, s16 maxCharge) {
  if (self->mDriftState == expectedState) {
    charge += baseBonus;
    self->calcMtChargeBonusInline(charge, lbl_1_data_30F8, lbl_1_bss_4200, lbl_1_data_30FC);
    if (Kart::clampMaxS16(charge, maxCharge)) {
      self->mDriftState++;
    }
  }
}

void calcMtCharge__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self);

void calcMtCharge__Q24Kart12KartMoveBikeFv(Kart::KartMoveAccess* self);

void fn_1_6E704(Kart::KartMoveAccess* self);

static inline bool clampMaxF1(f32& val, f32 maxVal) {
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

static inline bool incClampMaxS16(s16& val, s16 maxVal) {
  val++;
  if (maxVal < val) {
    val = maxVal;
    return true;
  }
  return false;
}

void PlayerSub10_updateInk(Kart::KartMoveAccess* self);

void PlayerSub10_activateZipperBoost(Kart::KartMoveAccess* self);

static inline bool isBattleMode(s32 mode) {
  bool battle = false;
  s32 index = mode - System::RaceConfig::Settings::GAMEMODE_BATTLE;
  if ((u32)index <= 7 && ((1 << index) & 0xc1))
    battle = true;
  return battle;
}

// The volatile casts are only for the registers: plain reads compile to the same instructions with other register numbers.
static inline void refillPlayerBalloons(System::RaceManager* rm, u8 playerIdx) {
  System::RaceConfig::Settings::GameMode mode;
  System::RaceConfig* config = static_cast<System::RaceConfig* volatile&>(System::RaceConfig::spInstance);
  mode = config->mRaceScenario.mSettings.mGameMode;
  if (mode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    s32 battleType = static_cast<volatile System::RaceConfig*>(config)->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      refillBalloons__Q26System21RaceModeBalloonBattleFUc(rm->raceMode, playerIdx);
    }
  } else if (!(mode != System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE &&
               mode != System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE)) {
    s32 battleType = static_cast<volatile System::RaceConfig*>(config)->mRaceScenario.mSettings.mBattleType;
    if (battleType == 0) {
      sendRefill__Q26System27RaceModeOnlineBalloonBattleFUc(rm->raceMode, playerIdx);
    }
  }
}

void fn_1_6969C(Kart::KartMoveAccess* self);

void PlayerSub10_tryStartJumpPad(Kart::KartMoveAccess* self, s32 type);

static inline void tryStartRespawnBoostInline(Kart::KartMoveAccess* self) {
  if (self->isBoostBlockedOrImpl()) {
    return;
  }
  s16 dur = lbl_1_data_2F60;
  self->activateBoostCore(0, dur);
  self->mRespawnTimer = lbl_1_data_2F60;
  fn_1_80068(self, 3, 1, 1.0f);
}

void PlayerSub10_somethingRespawnBoost(Kart::KartMoveAccess* self);

static inline bool isBoostBlockedOrDirect(Kart::KartState* st) {
  return (st->field(2) & 0x080C0100) != 0 || st->on(Kart::KART_FLAG_BEFORE_RESPAWN) ||
         st->on(135) || st->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ);
}

static inline void activateSsmtBoostInline(Kart::KartMoveAccess* self) {
  if (isBoostBlockedOrDirect(self->kartState())) {
    return;
  }
  s16 dur = lbl_1_data_2F62;
  self->activateBoostCore(0, dur);
  fn_1_80068(self, 3, 1, 1.0f);
  fn_1_8140C(self, 0x1e);
}

void fn_1_72518(Kart::KartMoveAccess* self);

void PlayerSub10_updateSlipstream(Kart::KartMoveAccess* self);

// === Batch 3B: 13 rb=0 KartMove functions (3,860B) ===


f32 fn_1_77584(void*, const f32* a, const f32* b);

void fn_1_76964(Kart::KartMoveAccess* self);

f32 fn_1_6E5E8(void*, const EGG::Vector3f& a, const EGG::Vector3f& b);

static inline bool applyLightningRankInline(Kart::KartMoveAccess* self, u8 rank, bool a, bool b) {
  bool ret = false;
  if (Kart::isBattleGameMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    ret = self->applyShrink(450, a, b);
  } else if (rank != 0 && rank <= 12) {
    s16 dur = (s16)(sLightningDurations[rank + 11 - Kart::KartObjectManager::spInstance->getCount()] + 72);
    ret = self->applyShrink(dur, a, b);
  }
  return ret;
}

static inline bool isBattleRaceConfig(const System::RaceConfig& rc) {
  return rc.mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         rc.mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         rc.mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

bool PlayerSub10_applyLightning(Kart::KartMoveAccess* self);

bool fn_1_70168(Kart::KartMoveAccess* self);

bool fn_1_702F0(Kart::KartMoveAccess* self, bool a, bool b, u8 rank);

void fn_1_699F4(Kart::KartMoveAccess* self);

void PlayerSub10_releaseMt(Kart::KartMove* self, s32 useArg, s32 argDriftState);
} // extern "C"

namespace Kart {


// === KartBoost ===

KartBoost::~KartBoost() {}

KartReject::~KartReject() {}

// === KartBurnoutBase & KartBurnout ===

KartBurnoutBase::~KartBurnoutBase() {}

KartBurnout::~KartBurnout() {}

// === Batch 2A: KartMove / KartMoveBike / Subclasses (zero-rodata & 0.0f/1.0f-only) ===

void KartMove::createComponents(const KartSettings* settings) {
  mJump = new KartJump();
  mHalfPipe = new KartHalfPipe();
  mKartScale = new KartScale(settings);
}
} // namespace Kart

extern "C" {


void setTurnParams__Q24Kart8KartMoveFv(Kart::KartMove* base) {
  Kart::KartMoveAccess* self = (Kart::KartMoveAccess*)base;
  self->init(false, false);
  PlayerPointers_getBodyFront(self, &self->mDir);
  self->mOutsideDriftLastDir = self->mSmoothedForward = self->mLandingDir = self->mIntVelDir =
      self->mLastDir = self->mDir;
  switch (PlayerPointers_getVehicleType(self)) {
  case 0:
    self->mDriftingParams = &lbl_1_data_2E48[0];
    break;
  case 1:
    self->mDriftingParams = &lbl_1_data_2E48[1];
    break;
  case 2:
    self->mDriftingParams = &lbl_1_data_2E48[2];
    break;
  }
  self->kartState()->field(4) &= ~((1u << 16) | (1u << 17));
  KartObjectProxy_toggleVisible(self, !self->kartState()->on(Kart::KART_FLAG_HAS_STOPPED), 0, 1, 0);
  self->mKartScale->reset();
  KartObjectProxy_stopStarAnm(self);
  *(u8*)((u8*)self + 0x190) = 0;
  Kart::KartAccessor_44* a44 = self->kartAccessor_44();
  a44->_54 = 0;
  a44->_50 = 1.0f;
  KartModelsVisibility_setModelsVisibility(self->kartBlink(), 1);
  KartMatTEVHandler_setTEVSwapModes(self->kartAccessor_5c(), 1);
  fn_1_80C9C(self, 9, 1, 0);
  PlayerSub14_endCurDamage(self->kartAction(), 1);
  if (self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    cancelBullet(self->kartAccessor_60());
  }
  if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_COL_INVISIBILITY)) {
    self->kartState()->reset(Kart::KART_FLAG_COL_INVISIBILITY);
    Kart::KartDynamics* dyn = self->kartDynamics();
    dyn->noGravity = false;
  }
  PlayerPointers_resetInertia(self, &self->mScale);
  if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_HAS_STOPPED)) {
    self->kartState()->set(Kart::KART_FLAG_VANISH);
  }
}
} // extern "C"

namespace Kart {


// === KartMove::init ===

void KartMove::init(bool preserveScale, bool preserveFloorCount) {
  f32 baseSpeed = mSpeedMult * kartStats()->baseSpeed;
  mLastSpeed = 0.0f;
  mBaseSpeed = baseSpeed;
  _01c = baseSpeed;
  mSoftSpeedLimit = baseSpeed;
  _028 = 0.0f;
  mSpeed = 0.0f;
  mHardSpeedLimit = lbl_1_data_2E24;
  mAcceleration = 0.0f;
  mSpeedDragMultiplier = 1.0f;
  mUp = RKSystem_ey;
  mSmoothedUp = mUp;
  mLandingDir = mDir = mLastDir = mIntVelDir = mSmoothedForward = lbl_802A4148;
  mDirDiff = lbl_802A4100;
  mHasLandingDir = false;
  mOutsideDriftAngle = 0.0f;
  mLandingAngle = 0.0f;
  mOutsideDriftLastDir = lbl_802A4148;
  mSpeedRatio = 0.0f;
  mSpeedRatioCapped = 0.0f;
  mKclSpeedFactor = 1.0f;
  mKclRotFactor = 1.0f;
  mKclWheelSpeedFactor = 1.0f;
  mKclWheelRotFactor = 1.0f;
  if (!preserveFloorCount) {
    mFloorCollisionCount = 0;
  }
  mHopStickX = 0;
  mHopFrame = 0;
  mHopUp = RKSystem_ey;
  mHopDir = lbl_802A4148;
  _0ec = 0;
  _0f0 = 1.0f;
  *(f32*)((u8*)this + 0xf4) = 0.0f;
  *(f32*)((u8*)this + 0xf8) = 0.0f;
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
  _102 = 0;
  mOutsideDriftBonus = 0.0f;
  for (int i = 0; i < 6; ++i) {
    ((s16*)((u8*)this + 0x10c))[i] = 0;
  }
  *(f32*)((u8*)this + 0x11c) = 1.0f;
  *(f32*)((u8*)this + 0x120) = 1.0f;
  *(f32*)((u8*)this + 0x128) = -1.0f;
  mZipperBoostTimer = 0;
  mZipperBoostDuration = 0;
  *(f32*)((u8*)this + 0x140) = 0.0f;
  mOffroadInvincibilityTimer = 0;
  mSsmtCharge = 0;
  mSsmtLeewayTimer = 0;
  mSsmtDisableAccelTimer = 0;
  *(s16*)((u8*)this + 0x152) = 0;
  mWeightedTurn = 0.0f;
  _15c = 0.0f;
  _160 = 1.0f;
  if (!preserveScale) {
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mTotalScale = 1.0f;
    mHitboxScale = 1.0f;
    mShockSpeedMultiplier = 1.0f;
    _17c = 1.0f;
    _180 = 1.0f;
    mInvScale = 1.0f;
    _188 = 0;
    mInkTimer = 0;
    mShockTimer = 0;
    _18e = 0;
    *(u8*)((u8*)this + 0x190) = 0;
    mCrushTimer = 0;
    mMegaTimer = 0;
    mMegaEndScale = false;
    *(f32*)((u8*)this + 0x198) = 0.3f;
    *(EGG::Vector3f*)((u8*)this + 0x19c) = lbl_802A4100;
  }
  mInvincibilityTimer = 0;
  *(s16*)((u8*)this + 0x1aa) = 0;
  *(s16*)((u8*)this + 0x1ac) = 0;
  mJumpPadBoostMultiplier = 0.0f;
  *(f32*)((u8*)this + 0x1b4) = 0.0f;
  *(f32*)((u8*)this + 0x1b8) = 0.0f;
  *(f32*)((u8*)this + 0x1bc) = mSoftSpeedLimit;
  mJumpPadProperties = nullptr;
  mRampBoostTimer = 0;
  mAutoDriftAngle = 0.0f;
  mAutoDriftStartFrameCounter = 0;
  ((EGG::Quatf*)((u8*)this + 0x1d0))->set(1.0f, 0.0f, 0.0f, 0.0f);
  mCannonLength = 0.0f;
  _1e4 = 0.0f;
  mCannonEntryPos = lbl_802A4100;
  mCannonDir = lbl_802A4100;
  mCannonOrthog = RKSystem_ey;
  mCannonProgress = lbl_802A4100;
  *(u32*)((u8*)this + 0x218) = 0;
  *(s16*)((u8*)this + 0x21c) = 0;
  mWeightedTurn = 0.0f;
  *(f32*)((u8*)this + 0x224) = 0.0f;
  *(f32*)((u8*)this + 0x220) = 0.0f;
  mHopVelY = 0.0f;
  mHopPosY = 0.0f;
  mHopGravity = 0.0f;
  mTimeInRespawn = 0;
  _236 = 0;
  _someTimer = 0;
  mRespawnTimer = 0;
  _23c = 0;
  _23e = 0;
  _240 = 0.0f;
  mBumpTimer = 0;
  mDrivingDirection = (DrivingDirection)0;
  mBackwardsAllowCounter = 0;
  mPadType = 0;
  mFlags = 0;
  mJump->reset();
  mHalfPipe->reset();
  *(f32*)((u8*)this + 0x288) = 0.0f;
  *(f32*)((u8*)this + 0x28c) = 0.0f;
  *(s16*)((u8*)this + 0x290) = 0;
  KartObjectProxy_stopCloseCamera(this);
}
} // namespace Kart



extern "C" void PlayerSub10_update(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  if (self->kartState()->on(77)) {
    fn_1_6969C((Kart::KartMoveAccess*)self);
    u8 pid = self->getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[pid])[0x69] = 1;
    return;
  }
  self->kartDynamics()->internalVel = EGG::Vector3f::zero;
  if (self->isGhost()) {
    u8 pid = self->getPlayerIdx();
    if (System::RaceManager::spInstance->players[pid]->flags & System::FINISHED) {
      if (!self->kartState()->on(Kart::KART_FLAG_HAS_STOPPED)) {
        Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
        self->mSpeed *= lbl_1_data_2D34;
        if (++ov->mGhostStopTimer > 0x46) {
          Kart::KartMove* mv = self->kartMove();
          if ((Kart::readOnly(mv->accessor())->mKartState->field(2) & 0x000C0000) == 0) {
            mv->kartState()->set(82);
          }
          mv->kartState()->set(Kart::KART_FLAG_HAS_STOPPED);
        }
      }
    }
  }
  if (self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    PlayerSub10_updateTop(self);
    self->tryEndJumpPad();
    self->w1UpdateSpecialFloor();
    PlayerSub10_updateDirs(self);
    KartKiller_update(self->kartAccessor_60());
    PlayerSub10_updateStickyRoad(self);
    PlayerSub10_updateOffroad(self);
    if (!self->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT)) {
      PlayerSub10_updateManualDrift(self);
    }
    calcScale__Q24Kart8KartMoveFv(self);
    if (self->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
      PlayerSub10_updateCannon(self);
    }
  } else {
    fn_1_699F4((Kart::KartMoveAccess*)self);
    ((Kart::KartBurnoutBase*)((u8*)self + 0x264))->calc(lbl_1_data_2E10);
    if (__fabsf(self->mSpeed) < 10.0f && !Kart::readOnly(self->accessor())->mKartState->on(20) &&
        !Kart::readOnly(self->accessor())->mKartState->on(31) &&
            Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_ACCELERATE) &&
        Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_BRAKE)) {
      self->kartState()->set(57);
      self->kartState()->reset(7);
      self->kartState()->reset(2);
      *(f32*)((u8*)self + 0x224) = 10.0f;
    } else {
      self->kartState()->reset(57);
    }
    self->mHalfPipe->calc();
    PlayerSub10_updateTop(self);
    self->tryEndJumpPad();
    PlayerSub10_somethingRespawnBoost((Kart::KartMoveAccess*)self);
    self->w1UpdateSpecialFloor();
    self->mJump->calc();
    PlayerSub10_somethingWheelieBump(self);
    self->mBumpTimer--;
    if (self->mBumpTimer < 0) {
      self->mBumpTimer = 0;
    }
    PlayerSub10_updateAutoDrift(self);
    PlayerSub10_updateDirs(self);
    PlayerSub10_updateStickyRoad(self);
    PlayerSub10_updateOffroad(self);
    self->calcTurn();
    if (!self->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT)) {
      PlayerSub10_updateManualDrift(self);
    }
    self->calcWheelie();
    fn_1_72518((Kart::KartMoveAccess*)self);
    self->calcBoost();
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_MUSHROOM_BOOST)) {
      self->_188--;
      if (self->_188 <= 0) {
        self->kartState()->reset(Kart::KART_FLAG_MUSHROOM_BOOST);
      }
    }
    if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_ZIPPER_BOOST)) {
      self->kartState()->set(Kart::KART_FLAG_ACCELERATE);
      if (!Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
        self->mZipperBoostTimer++;
        if (self->mZipperBoostTimer >= self->mZipperBoostDuration) {
          self->mZipperBoostTimer = 0;
          self->kartState()->reset(Kart::KART_FLAG_ZIPPER_BOOST);
        }
      }
      if (!self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
          self->mZipperBoostTimer < 10) {
        EGG::Vector3f angVel = self->kartDynamics()->angVel0;
        angVel.y = 0.0f;
        self->kartDynamics()->angVel0 = angVel;
      }
    }
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_STH_52)) {
      self->_102--;
      if (self->_102 <= 0) {
        self->kartState()->reset(Kart::KART_FLAG_STH_52);
        self->_102 = 0;
      }
    }
    fn_1_70CF4((Kart::KartMoveAccess*)self);
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_MEGA)) {
      self->mMegaTimer--;
      if (self->mMegaTimer <= 0) {
        self->kartState()->reset(Kart::KART_FLAG_MEGA);
        u8 pid = self->getPlayerIdx();
        vf_8079870c__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->entries[pid]);
        self->kartSnd()->playSound(0x113, 0.0f);
        self->mMegaTimer = 0;
        self->kartPhysicsEngine()->resizeAABB(1.0f);
        if (!self->mMegaEndScale) {
          self->mKartScale->endShrink(true);
          self->mMegaEndScale = true;
        }
      } else if (!self->mMegaEndScale && self->mMegaTimer <= 25) {
        self->mMegaEndScale = true;
        self->mKartScale->endShrink(true);
      }
      self->_17c += 0.02f;
      f32 maxScale = self->kartStats()->megaScale;
      if (maxScale < self->_17c) {
        self->_17c = maxScale;
      }
    } else {
      self->_17c -= 0.1f;
      if (1.0f > self->_17c) {
        self->_17c = 1.0f;
      }
    }
    if (Kart::readOnly(self)->kartState()->on(63)) {
      self->mInkTimer--;
      if (self->mInkTimer <= 0) {
        self->kartState()->reset(63);
        KartObjectProxy_stopStarAnm(self);
      } else {
        KartObjectProxy_updateStarAnm(self);
      }
    }
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_SHOCKED)) {
      self->mShockTimer--;
      if (self->mShockTimer <= 0) {
        self->kartState()->reset(Kart::KART_FLAG_SHOCKED);
        self->kartSnd()->playSound(0x116, 0.0f);
        self->mShockTimer = 0;
        self->mKartScale->endShrink(false);
      }
      self->mShockSpeedMultiplier -= 0.03f;
      Kart::clampMinF32(self->mShockSpeedMultiplier, lbl_1_data_2DF0);
    } else {
      self->mShockSpeedMultiplier += 0.05f;
      if (1.0f < self->mShockSpeedMultiplier) {
        self->mShockSpeedMultiplier = 1.0f;
      }
    }
    if (self->kartState()->on(Kart::KART_FLAG_CRUSHED)) {
      self->mCrushTimer--;
      if (self->mCrushTimer <= 0) {
        if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_CRUSHED)) {
          self->kartState()->field(2) &=
              ~((1u << (Kart::KART_FLAG_CRUSHED - 64)) | (1u << (Kart::KART_FLAG_CRUSHED_2 - 64)));
          self->kartSnd()->playSound(0x1a5, 0.0f);
          self->mKartScale->endCrush();
        }
      }
    }
    fn_1_71034(self);
    calcScale__Q24Kart8KartMoveFv(self);
    KartMovement_calcBlink((Kart::KartMoveAccess*)self);
    if (self->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
      PlayerSub10_updateCannon(self);
    } else {
      PlayerSub10_updateSlipstream((Kart::KartMoveAccess*)self);
    }
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_BOOST_OFFROAD_INVINCIBILITY)) {
      self->mOffroadInvincibilityTimer--;
      if (self->mOffroadInvincibilityTimer <= 0) {
        self->kartState()->reset(Kart::KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
      }
    }
    self->calcVehicleSpeed();
  }
  PlayerSub10_updateInk((Kart::KartMoveAccess*)self);
  PlayerSub10_updateAcceleration(self);
  if (!self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    PlayerSub10_updateRotation(self);
  }
  fn_1_76ADC(self);
}
namespace Kart {


// === KartMove ===

void KartMove::calcRejectRoad() {
  mReject.calc();
}

void KartMove::calcHop() {
  mHopVelY *= 0.998f;
  mHopVelY += mHopGravity;
  mHopPosY += mHopVelY;
  if (mHopPosY < 0.0f) {
    mHopPosY = 0.0f;
    mHopVelY = 0.0f;
  }
}

void KartMove::triggerRespawn() {
  if (readOnly(this)->kartState()->on(KART_FLAG_ONLINE_REMOTE)) {
    return;
  }
  mTimeInRespawn = 0;
  kartState()->set(KART_FLAG_TRIGGER_RESPAWN);
  KartObjectProxy_playCharacterSound(this, kartState()->on(KART_FLAG_AUTO_DRIFT_MODE)
                       ? TRIGGER_RESPAWN_SND_AUTO_DRIFT
                       : TRIGGER_RESPAWN_SND_NORMAL);
  fn_1_85900(kartState());
  GpStats* gp = mAccessor->kartSettings->gpStats;
  if (gp != nullptr) {
    gp->oobCount++;
  }
}
} // namespace Kart

extern "C" {


void fn_1_6969C(Kart::KartMoveAccess* self) {
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    return;
  }
  if (!self->kartState()->on(77)) {
    return;
  }
  System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
  bool battle = isBattleMode(raceConfig->mRaceScenario.mSettings.mGameMode);
  if (battle &&
      (s32)raceConfig->mRaceScenario.mSettings.mBattleType == 0) {
    u8 pid = self->getPlayerIdx();
    if (lbl_1_bss_7068->entries[pid]._00[0] == 0 && (u16)self->mTimeInRespawn == 0) {
      self->kartState()->set(135);
      refillPlayerBalloons(System::RaceManager::spInstance, self->getPlayerIdx());
    }
  }
  EGG::Vector3f pos = self->kartDynamics()->pos;
  f32 dy = self->kartState()->on(135) ? lbl_1_data_2FF0 : lbl_1_data_2FEC;
  pos.y -= dy;
  self->kartDynamics()->pos = pos;
  Kart::KartDynamics* dynamics = self->kartDynamics();
  dynamics->noGravity = true;
  s16 maxTime = self->kartState()->on(135) ? lbl_1_data_2FF6 : lbl_1_data_2FF4;
  u16 t = ++(*(u16*)&self->mTimeInRespawn);
  if ((s32)t > maxTime) {
    self->kartState()->reset(77);
    self->kartState()->set(78);
    self->kartState()->reset(135);
    u8 pid = self->getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[pid])[0x6a] = 1;
    self->kartState()->set(49);
    self->mTimeInRespawn = 0;
    self->mFlags |= 1;
    Kart::KartDynamics* dyn = self->kartDynamics();
    dyn->noGravity = false;
  }
}
} // extern "C"

namespace Kart {


void KartMove::setColInvisibility(bool force) {
  const KartState* st = readOnly(accessor())->mKartState;
  if (st->on(KART_FLAG_COL_INVISIBILITY)) {
    return;
  }
  if (!st->on(KART_FLAG_ONLINE_REMOTE) || force) {
    kartState()->set(KART_FLAG_COL_INVISIBILITY);
    kartDynamics()->movingRoadVel = lbl_802A4100;
    kartDynamics()->movingWaterVel = lbl_802A4100;
  }
  fn_1_81440(this, 5);
}
} // namespace Kart

extern "C" {


void fn_1_699F4(Kart::KartMoveAccess* self) {
  if (!self->kartState()->on(89)) {
    return;
  }
  EGG::Vector3f pos = self->kartDynamics()->pos;
  pos.y -= lbl_1_data_2FFC * self->mTotalScale;
  self->kartDynamics()->pos = pos;
  Kart::KartDynamics* dyn = self->kartDynamics();
  dyn->noGravity = true;
  self->mSpeed *= 0.5f;
  EGG::Vector3f extVel = self->kartDynamics()->externalVel;
  extVel *= 0.5f;
  self->kartDynamics()->externalVel = extVel;
  self->kartDynamics()->movingRoadVel = lbl_802A4100;
  self->kartDynamics()->movingWaterVel = lbl_802A4100;
}
} // extern "C"

namespace Kart {


void KartMove::clearColInvisibility() {
  if (readOnly(accessor())->mKartState->on(KART_FLAG_COL_INVISIBILITY)) {
    kartState()->reset(KART_FLAG_COL_INVISIBILITY);
    KartDynamics* dyn = kartDynamics();
    dyn->noGravity = false;
  }
}

void KartMove::setFlag66(s32 arg) {
  kartState()->set(KART_FLAG_STH_66);
  _23c = 0;
  _240 = 0.0f;
  u8 pid = getPlayerIdx();
  releaseObjs__Q24Item10ItemPlayerFbl(&spInstance__Q24Item11ItemManager->entries[pid], 1, arg);
}
} // namespace Kart

extern "C" {


void PlayerSub10_somethingWheelieBump(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  if (!Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_STH_66)) {
    return;
  }
  self->_23c++;
  if (self->_23c > lbl_1_data_2FD4) {
    self->kartState()->reset(Kart::KART_FLAG_STH_66);
    return;
  }
  if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) &&
      !Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    f32 ratio = self->getSpeedRatioCapped() / lbl_1_data_2FC8;
    if (1.0f < ratio) {
      ratio = 1.0f;
    }
    self->_23e = (u16)(self->_23e + lbl_1_data_2FCC);
    f32 s = nw4r::math::SinFIdx((1.0f / 256.0f) * nw4r::math::u16_to_f32(self->_23e));
    self->_240 = ratio * (lbl_1_data_2FD0 * s);
    self->kartDynamics()->angVel2 += EGG::Vector3f(0.0f, self->_240, 0.0f);
  }
}
} // extern "C"

namespace Kart {


void KartMove::tailUpdateOffroad() {
  PlayerSub10_updateOffroad(this);
}
} // namespace Kart

extern "C" {


void PlayerSub10_updateDirs(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  EGG::Vector3f right = RKSystem_ex;
  self->kartDynamics()->mainRot.rotateVector(right, right);
  EGG::Vector3f smoothedUp = self->mSmoothedUp;
  EGG::Vector3f forward = right.cross(smoothedUp);
  forward.normalise();
  self->kartState()->reset(Kart::KART_FLAG_DRIFTING_ON_GROUND);
  self->mFlags |= 0x10;
  Kart::KartAccessor* udAcc = self->accessor();
  const Kart::KartStateBits* udSt = Kart::stBits(Kart::readOnly(udAcc)->mKartState);
  if ((udSt->bit(1) & 0x440) == 0 &&
      ((((udSt->on(Kart::KART_FLAG_TOUCHING_GROUND) ||
          !udSt->on(Kart::KART_FLAG_RAMP_BOOST) ||
          !*(bool*)((u8*)self->mJump + 0x3a)) &&
         !udSt->on(Kart::KART_FLAG_JUMPPAD) &&
         udAcc->mKartState->airtime() <= (u32)(s32)lbl_1_data_2D98) ||
        udSt->on(Kart::KART_FLAG_IN_A_BULLET) ||
        udSt->on(43) ||
        udSt->on(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL)))) {
    EGG::Vector3f baseDir = forward;
    if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_AUTO_DRIFT)) {
      baseDir = self->mHopDir;
    }
    EGG::Vector3f axis = smoothedUp;
    EGG::Vector3f tmp;
    EGG::Matrix34f mat;
    Kart::setAxisRotWithEx(
        mat, axis, tmp,
        0.017453292f * (self->mAutoDriftAngle + (self->mOutsideDriftAngle + self->mLandingAngle)),
        false);
    EGG::Vector3f targetDir;
    Kart::multVector33To(targetDir, mat, baseDir);
    VEC3_perpInPlane(targetDir, targetDir, smoothedUp, true);

    EGG::Vector3f dirDiff = targetDir - self->mDir;
    if (!dirDiff.isSmall() && !self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
      EGG::Vector3f origCross = self->mDir.cross(targetDir);
      self->mDirDiff.x += self->mKclRotFactor * dirDiff.x;
      self->mDirDiff.y += self->mKclRotFactor * dirDiff.y;
      self->mDirDiff.z += self->mKclRotFactor * dirDiff.z;
      self->mDir += self->mDirDiff;
      self->mDir.normalise();
      self->mDirDiff *= lbl_1_data_2F48;
      EGG::Vector3f newCross = self->mDir.cross(targetDir);
      if (origCross.dot(newCross) < 0.0f) {
        self->mDir = targetDir;
        self->mDirDiff.setZero();
      }
    } else {
      self->mDir = targetDir;
      self->mDirDiff.setZero();
    }
    if (!Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_BURNOUT) &&
        !Kart::readOnly(self->accessor())->mKartState->on(72)) {
      self->kartState()->set(Kart::KART_FLAG_DRIFTING_ON_GROUND);
    }
    VEC3_perpInPlane(self->mIntVelDir, self->mDir, smoothedUp, true);
    self->mFlags &= ~0x10;
  } else {
    self->mIntVelDir = self->mDir;
  }

  if (!self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    EGG::Vector3f left = smoothedUp.cross(self->mDir);
    self->mJump->tryStart(left);
  }

  EGG::Vector3f fwdCopy = forward;
  const EGG::Vector3f& up = self->mUp;
  EGG::Vector3f upCross = up.cross(fwdCopy);
  Kart::setCrossVec(self->mSmoothedForward, upCross, up);
  self->mSmoothedForward.normalise();

  if (self->mHasLandingDir) {
    EGG::Vector3f cross2;
    f32 deg = 57.29578f * Kart::calcAngleRadVec(self->mDir, self->mLandingDir);
    Kart::setCrossVec(cross2, self->mDir, self->mLandingDir);
    f32 s = 1.0f;
    if (cross2.dot(self->mSmoothedUp) < 0.0f) {
      s = -1.0f;
    }
    deg *= s;
    self->mLandingAngle += deg;
  }

  if (self->mLandingAngle > 0.0f) {
    self->mLandingAngle -= lbl_1_data_2DB8;
    if (0.0f > self->mLandingAngle) {
      self->mLandingAngle = 0.0f;
    }
  } else if (self->mLandingAngle < 0.0f) {
    self->mLandingAngle += lbl_1_data_2DB8;
    if (0.0f < self->mLandingAngle) {
      self->mLandingAngle = 0.0f;
    }
  }
}

void calcTurn__Q24Kart8KartMoveFv(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  self->mWeightedTurn = 0.0f;
  *(f32*)((u8*)self + 0x288) = 0.0f;

  bool a;
  bool d;
  bool b;
  bool c;
  Kart::KartAccessor* acc;
  Kart::KartState* st;
  u32 f0;
  d = true;
  b = true;
  c = true;
  a = true;
  acc = self->mAccessor;
  st = acc->mKartState;
  f0 = st->field(0);
  if ((f0 & (1u << Kart::KART_FLAG_BEFORE_RESPAWN)) == 0 && (st->field(1) & 0x1b) == 0) {
    a = false;
  }
  if (!a && (st->field(2) & 0x020C0100) == 0) {
    c = false;
  }
  if (!c && (st->field(4) & 0x00074E80) == 0) {
    b = false;
  }
  if (!b && !st->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    d = false;
  }
  if (d) {
    return;
  }

  if ((f0 & (1u << Kart::KART_FLAG_AUTO_DRIFT)) != 0 && self->mHopStickX != 0) {
    *(f32*)((u8*)self + 0x288) = (f32)self->mHopStickX;
  } else {
    *(f32*)((u8*)self + 0x288) = -Kart::readOnly(acc)->mKartState->stickX();
    if (self->kartState()->on(43)) {
      *(f32*)((u8*)self + 0x288) *= lbl_1_data_2DC0;
    } else if (self->kartState()->on(15)) {
      *(f32*)((u8*)self + 0x288) *= 0.01f;
    }
  }

  f32 resp;
  if ((self->kartState()->field(0) &
       ((1u << Kart::KART_FLAG_IN_BULLET) | (1u << Kart::KART_FLAG_HOPPING))) != 0) {
    resp = self->kartStats()->driftingResponsiveness;
  } else {
    resp = self->kartStats()->handlingResponsiveness;
  }

  self->_15c = *(f32*)((u8*)self + 0x288) * resp + self->_15c * (1.0f - resp);
  if (-1.0f > self->_15c) {
    self->_15c = -1.0f;
  } else if (1.0f < self->_15c) {
    self->_15c = 1.0f;
  }

  self->mWeightedTurn = self->_15c;
  if ((self->kartState()->field(0) &
       ((1u << Kart::KART_FLAG_IN_BULLET) | (1u << Kart::KART_FLAG_HOPPING))) != 0) {
    self->mWeightedTurn = 0.5f * (self->mWeightedTurn + (f32)self->mHopStickX);
    f32 bias =
        static_cast<const Kart::KartObjectProxy*>(self)->isCpu() ? 0.0f : lbl_1_data_2DB4;
    self->mWeightedTurn =
        self->mWeightedTurn * (lbl_1_data_2DB0 - bias) + bias * (f32)self->mHopStickX;
    if (-1.0f > self->mWeightedTurn) {
      self->mWeightedTurn = -1.0f;
    } else if (1.0f < self->mWeightedTurn) {
      self->mWeightedTurn = 1.0f;
    }
  }
}

void calcVehicleSpeed__Q24Kart8KartMoveFv(Kart::KartMoveW1* self) {
  if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance,
                                                                 System::RACE)) {
    f32 speedFix = self->kartDynamics()->speedFix;
    if (!isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(
            System::RaceManager::spInstance, System::RACE) ||
        (!Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
         ((!Kart::readOnly(self->accessor())->mKartState->on(14) &&
             *(s16*)((u8*)self->kartState() + 0xa4) > 0 &&
           __fabsf(speedFix) < lbl_1_data_2F44) ||
          Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_HOPPING)))) {
      speedFix = 0.0f;
    }
    self->mSpeed += speedFix;
  }
  if (self->mSpeed < -20.0f) {
    self->mSpeed += 0.5f;
  }
  bool water = false;
  Kart::KartAccessor* vsAcc;
  const Kart::KartStateBits* vsSt;
  u32 vsBit1;
  u32 vsBit3;
  bool airOrBlocked;
  if (self->kartState()->on(105) ||
      (!Kart::isWaterInvincibleW1(self->kartState()) && self->kartState()->on(85) &&
       !self->kartState()->on(Kart::KART_FLAG_MUSHROOM_BOOST) && __fabsf(self->mSpeed) > 5.0f)) {
    self->mSpeed *= *(f32*)((u8*)(*(void**)((u8*)self->kartCollide() + 0x10)) + 0x38);
    water = true;
  }
  self->mAcceleration = 0.0f;
  self->mSpeedDragMultiplier = 1.0f;
  vsAcc = self->mAccessor;
  vsSt = (const Kart::KartStateBits*)vsAcc->mKartState;
  vsBit1 = vsSt->f[1];
  if (Kart::bitOn32(vsBit1, Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32)) {
    PlayerSub14_updateCollisionSpeed(*(void**)((u8*)self->kartPhysicsEngine() + 0x14));
    return;
  }
  airOrBlocked = false;
  vsBit3 = vsSt->f[3] & (1u << (99 - 96));
  if (isSoftGroundBits(vsSt) && !vsSt->on(11)) {
    airOrBlocked = true;
  }
  if (vsSt->on(22)) {
    airOrBlocked = true;
  }
  if (!airOrBlocked && vsSt->on(Kart::KART_FLAG_TOUCHING_GROUND) && !Kart::bitOn32(vsBit1, 57 - 32)) {
    if (vsSt->on(Kart::KART_FLAG_BOOST)) {
      if (water) {
        self->mAcceleration = self->calcVehicleAcceleration();
      } else {
        self->mAcceleration = *(f32*)((u8*)self + 0x120);
      }
      return;
    } else if ((vsSt->bit(0) &
                ((1u << Kart::KART_FLAG_RAMP_BOOST) | (1u << Kart::KART_FLAG_JUMPPAD))) != 0) {
      if (water) {
        self->mAcceleration = self->calcVehicleAcceleration();
      } else {
        self->mAcceleration = lbl_1_data_2E00;
      }
      return;
    } else if (vsSt->on(Kart::KART_FLAG_ACCELERATE)) {
      if (water) {
        self->mAcceleration = self->calcVehicleAcceleration();
      } else if (Kart::bitOn32(vsBit1, 63 - 32) ||
                 (vsSt->bit(2) &
                  ((1u << (93 - 64)) | (1u << (Kart::KART_FLAG_MEGA - 64)))) != 0) {
        self->mAcceleration = lbl_1_data_2E0C;
      } else if (vsSt->on(Kart::KART_FLAG_STH_65)) {
        self->mAcceleration = lbl_1_data_2FC4;
      } else if (vsSt->on(Kart::KART_FLAG_HALFPIPE_RAMP_LOCAL)) {
        self->mAcceleration = lbl_1_data_2F70;
      } else {
        self->mAcceleration = self->calcVehicleAcceleration();
      }
    } else if (vsSt->on(Kart::KART_FLAG_BRAKE) && !Kart::bitOn32(vsBit1, 48 - 32) &&
               vsBit3 == 0) {
      if ((s32)self->mDrivingDirection == 1) {
        self->mAcceleration = lbl_1_data_2D90;
      } else if ((s32)self->mDrivingDirection == 2 &&
                 ++self->mBackwardsAllowCounter > lbl_1_data_2D8C) {
        self->mDrivingDirection = (Kart::KartMove::DrivingDirection)3;
      } else if ((s32)self->mDrivingDirection == 3) {
        self->mAcceleration = lbl_1_data_2D94;
      }
    } else {
      f32 drag = (self->mSpeed > 0.0f) ? lbl_1_data_2F50 : lbl_1_data_2F54;
      self->mSpeed *= drag;
    }

    if ((self->kartState()->field(0) &
         ((1u << Kart::KART_FLAG_BOOST) | (1u << Kart::KART_FLAG_HOPPING))) == 0 &&
        !self->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT)) {
      f32 turn = __fabsf(self->_15c);
      f32 factor = 1.0f - turn * self->getSpeedRatioCapped();
      f32 diff = 1.0f - self->kartStats()->baseHandling;
      f32 mul = diff * factor;
      f32 bh = self->kartStats()->baseHandling;
      self->mSpeed *= (bh + mul);
    }
  } else {
    if (vsSt->on(Kart::KART_FLAG_RAMP_BOOST) &&
        Kart::readOnly(vsAcc)->mKartState->airtime() < (u32)(s32)lbl_1_data_2E04) {
      self->mAcceleration = lbl_1_data_2E00;
    } else {
      if (vsSt->on(Kart::KART_FLAG_JUMPPAD) &&
          !vsSt->on(Kart::KART_FLAG_ACCELERATE)) {
        self->mSpeedDragMultiplier = lbl_1_data_2D68;
      } else if (Kart::bitOn32(vsBit1, Kart::KART_FLAG_OVER_ZIPPER - 32)) {
        self->mSpeedDragMultiplier = lbl_1_data_2D64;
      } else if (Kart::readOnly(vsAcc)->mKartState->airtime() > 5) {
        self->mSpeedDragMultiplier = lbl_1_data_2D60;
      }
      self->mSpeed *= self->mSpeedDragMultiplier;
    }
  }
}

f32 fn_1_6AC74(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  f32 vel = 0.0f;
  if (__fabsf(self->mSpeed) < 30.0f && self->mSmoothedUp.y > 0.0f) {
    f32 diff = 1.0f - self->mSmoothedUp.y;
    if (diff > 0.0f) {
      diff *= 2.0f;
      if (2.0f < diff) {
        diff = 2.0f;
      }
      vel += diff;
      EGG::Vector3f bodyFront;
      PlayerPointers_getBodyFront(self, &bodyFront);
      f32 slope = -bodyFront.y;
      if (-0.5f > slope) {
        slope = -0.5f;
      } else if (0.5f < slope) {
        slope = 0.5f;
      }
      vel *= slope;
    }
  }
  self->mSpeed += vel;
  return vel;
}
} // extern "C"

namespace Kart {


f32 KartMove::calcWallCollisionSpeedFactor(f32& wallColSeverity) {
  f32 factor = 1.0f;
  if ((kartState()->field(0) &
       ((1u << KART_FLAG_WALL_COLLISION) | (1u << KART_FLAG_WALL3_COLLISION))) != 0) {
    vf68();
    bool ok = true;
    if (kartState()->on(KART_FLAG_ZIPPER_INVISIBLE_WALL) ||
        kartState()->on(KART_FLAG_OVER_ZIPPER)) {
      ok = false;
    }
    if (ok) {
      EGG::Vector3f wallNrm = bodyColInfo()->wallNrm;
      if (wallNrm.y > 0.0f) {
        wallNrm.y = 0.0f;
        wallNrm.normalise();
      }

      f32 dot = mLastDir.x * wallNrm.x + mLastDir.y * wallNrm.y + mLastDir.z * wallNrm.z;
      if (mFlags & 8) {
        factor = 1.0f;
      } else if (dot < 0.0f) {
        wallColSeverity = 1.0f + dot;
        if (0.0f > wallColSeverity) {
          wallColSeverity = 0.0f;
        }
        f32 wallFactor =
            !kartState()->on(KART_FLAG_WALL_COLLISION) ? lbl_1_data_2F40 : lbl_1_data_2F3C;
        factor = wallColSeverity * wallFactor;
        if (1.0f < factor) {
          factor = 1.0f;
        }
      }
    }
  }
  return factor;
}

void KartMove::vf68() {}
} // namespace Kart

extern "C" {


void fn_1_6AEEC(Kart::KartMoveW1* self, f32 lastSpeed, f32 wallColSeverity) {
  self->mFlags &= ~0x100;
  if (self->kartState()->on(14) && !self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    bool ok = true;
    if (self->kartState()->on(Kart::KART_FLAG_ZIPPER_INVISIBLE_WALL) ||
        self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
      ok = false;
    }
    self->mOutsideDriftAngle = 0.0f;
    if (!self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      PlayerPointers_getBodyFront(self, &self->mDir);
      self->mIntVelDir = self->mDir;
      self->mLandingDir = self->mDir;
      self->mSmoothedForward = self->mDir;
    }
    if (ok && wallColSeverity < lbl_1_data_2F2C) {
      f32 speedDiff = lastSpeed - self->mSpeed;
      const EGG::Vector3f& wallNrm = self->bodyColInfo()->wallNrm;
      if (speedDiff > 15.0f) {
        const Kart::KartCollisionInfo* ci = self->bodyColInfo();
        const EGG::Vector3f& pos = self->getPos();
        fn_1_2C35B8(self->kartModel(), VEC3_sub(pos, ci->wallNrm), 0, 1);
      }
      if (speedDiff > 30.0f) {
        self->mFlags |= 0x100;
        const Kart::KartCollisionInfo* ci = self->bodyColInfo();
        const EGG::Vector3f& pos = self->getPos();
        EGG::Vector3f newPos;
        newPos.x = ci->relPos.x + pos.x;
        newPos.y = ci->relPos.y + pos.y;
        newPos.z = ci->relPos.z + pos.z;
        EGG::Vector3f bodyFront;
        PlayerPointers_getBodyFront(self, &bodyFront);
        EGG::Vector3f bodyUp;
        KartObjectProxy_getBodyMatCol1_80590C6C(self, &bodyUp);
        f32 d = 0.5f * -bodyUp.dot(ci->relPos);
        EGG::Vector3f scaledUp = mulScalarVecXYZ(d, bodyUp);
        newPos -= scaledUp;
        f32 maxDiff;
        maxDiff = lbl_1_data_2F38;
        if (maxDiff < speedDiff) {
          speedDiff = maxDiff;
        }
        EGG::Vector3f scaledWallNrm;
        scaledWallNrm.x = speedDiff * wallNrm.x;
        scaledWallNrm.y = speedDiff * wallNrm.y;
        scaledWallNrm.z = speedDiff * wallNrm.z;
        EGG::Math<f32>::sqrt(scaledWallNrm.squaredLength());
        EGG::Vector3f proj, rej;
        RKGeom::projAndRej(proj, rej, scaledWallNrm, self->mIntVelDir);
        proj *= lbl_1_data_2F30;
        rej *= lbl_1_data_2F34;
        if (self->kartState()->on(Kart::KART_FLAG_BOOST)) {
          proj.setZero();
          rej.setZero();
        }
        if (bodyFront.dot(wallNrm) > 0.0f) {
          proj.setZero();
        }
        rej *= lbl_1_data_2F34;
        f32 bumpDev = self->kartStats()->yawInertia;
        if (self->mFlags & 2) {
          bumpDev = 0.0f;
        }
        EGG::Vector3f sum;
        sum.x = proj.x + rej.x;
        sum.y = proj.y + rej.y;
        sum.z = proj.z + rej.z;
        if (!self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
          bumpDev = 0.0f;
        }
        self->kartDynamics()->applyWrenchScaled(newPos, sum, bumpDev);
      } else if (KartObjectProxy_getBodyKCLIntensity(self) == 0x1e && fn_1_80E0C(self) == 2) {
        self->kartDynamics()->addForce(Vec3_scale(wallNrm, lbl_1_data_2D9C));
        fn_1_61024(self->kartCollide());
      }
      if (KartObjectProxy_getBodyKCLIntensity(self) == 0x1e && fn_1_80E0C(self) == 0) {
        self->kartDynamics()->addForce(Vec3_scale(wallNrm, lbl_1_data_2D9C));
        fn_1_61024(self->kartCollide());
        AudioKartActor_playBushCollisionSound(self->kartSnd());
      }
    }
  }
  self->mFlags &= ~0x80;
}
} // extern "C"

namespace Kart {


void KartMove::calcWallImpact(const EGG::Vector3f& wallNrm) {
  f32 factor = 1.0f;
  vf68();
  bool ok = true;
  if (kartState()->on(KART_FLAG_ZIPPER_INVISIBLE_WALL) ||
      kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    ok = false;
  }
  if (ok) {
    f32 dot = mIntVelDir.x * wallNrm.x + mIntVelDir.y * wallNrm.y + mIntVelDir.z * wallNrm.z;
    if (dot < 0.0f) {
      f32 d = 1.0f + dot;
      if (0.0f > d) {
        d = 0.0f;
      } else if (1.0f < d) {
        d = 1.0f;
      }
    }
    mSpeed *= factor;
  }
}

f32 KartMove::calcVehicleAcceleration() {
  f32 limit = mSoftSpeedLimit;
  f32 spd = mSpeed;
  f32 ratio = spd / limit;
  if (ratio < 0.0f) {
    return 1.0f;
  }

  f32* as = kartStats()->accAs;
  f32* ts = kartStats()->accTs;
  u32 numA = 4;
  u32 numT = 3;

  if ((kartState()->field(0) & ((1u << KART_FLAG_IN_BULLET) | (1u << KART_FLAG_HOPPING))) != 0) {
    as = kartStats()->driftAccAs;
    ts = kartStats()->driftAccTs;
    numA = 2;
    numT = 1;
  }

  f32 acc = 0.0f;
  f32 t;
  f32 tCurr = 0.0f;
  u8 i = 0;
  for (; i < numT; ++i) {
    t = ts[i];
    f32 a0 = as[i];
    f32 a1 = as[i + 1];
    if (ratio < t) {
      f32 denom = t - tCurr;
      acc = a0 + ((a1 - a0) / denom) * (ratio - tCurr);
      break;
    }
    tCurr = t;
  }

  if (i >= numT) {
    u32 last = numA - 1;
    acc = as[last];
  }
  return acc;
}

void KartMove::setBulletHardSpeedLimit() {
  mHardSpeedLimit = lbl_1_data_2E28;
}

void KartMove::setRegularHardSpeedLimit() {
  mHardSpeedLimit = lbl_1_data_2E24;
}
} // namespace Kart

extern "C" {


void PlayerSub10_updateAcceleration(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  self->mLastSpeed = self->mSpeed;
  if (self->kartState()->on(Kart::KART_FLAG_GROUND_START) &&
      playerPointers_getSpeed(self)->y < -lbl_1_data_2D38 &&
      *(u32*)((u8*)self + 0x218) > 10) {
    EGG::Vector3f* vel = playerPointers_getSpeed(self);
    if (self->mUp.dot(*vel) < -lbl_1_data_2D38) {
      EGG::Vector3f top;
      self->kartDynamics()->mainRot.rotateVector(RKSystem_ey, top);
      f32 angle = angleBetweenFromCross(getUpInline(self), top);
      f32 deg = __fabsf(57.29578f * angle);
      if (deg > lbl_1_data_2D3C) {
        f32 loss = lbl_1_data_2D40 * ((deg - lbl_1_data_2D3C) / (90.0f - lbl_1_data_2D3C));
        if (lbl_1_data_2D40 < loss) {
          loss = lbl_1_data_2D40;
        }
        self->mSpeed *= (1.0f - loss);
      }
    }
  }
  if (!self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    self->kartDynamics()->isHit = self->kartState()->on(49);
  }
  f32 speedLimit;
  if (self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    f32 bBase;
    f32 bAcc;
    f32 bMult;
    bAcc = *(f32*)((u8*)self->kartAccessor_60() + 0x2c);
    bMult = self->mSpeedMult;
    bBase = lbl_1_data_2E28;
    bBase *= bMult;
    f32 bulletSpd = bBase * bAcc;
    speedLimit = bulletSpd;
    self->mSoftSpeedLimit = bulletSpd;
    self->mSpeed = bulletSpd;
  } else {
    if (self->kartState()->on(Kart::KART_FLAG_BURNOUT)) {
      self->mSpeed = 0.0f;
    } else {
      if (self->mAcceleration < 0.0f) {
        if (self->mSpeed < -20.0f) {
          self->mAcceleration = 0.0f;
        } else if (self->mSpeed + self->mAcceleration <= -20.0f) {
          self->mAcceleration = -20.0f - self->mSpeed;
        }
      }
      self->mSpeed += self->mAcceleration;
    }
    if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
      self->mSpeed *= lbl_1_data_2D30;
    } else if (self->kartState()->on(57)) {
      self->mSpeed *= 0.8f;
    } else if ((s32)self->mDrivingDirection == 1) {
      bool hitZero; if (0.0f > self->mSpeed) { self->mSpeed = 0.0f; hitZero = true; } else { hitZero = false; } if (hitZero) {
        self->mDrivingDirection = (Kart::KartMove::DrivingDirection)2;
        self->mBackwardsAllowCounter = 0;
        fn_1_80C9C(self, 8, 0, 1);
      }
    }
    if (self->kartState()->on(Kart::KART_FLAG_JUMPPAD)) {
      speedLimit = *(f32*)((u8*)self + 0x1b4);
    } else if (!static_cast<const Kart::KartObjectProxy*>(self)->isCpu() ||
               !self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
      speedLimit = self->mBaseSpeed;
    } else {
      speedLimit = self->_01c;
    }
    f32 boostMult;
    f32 kclSpd;
    f32 boostLimit;
    f32 scaleMult;
    boostLimit = *(f32*)((u8*)self + 0x128);
    boostMult = *(f32*)((u8*)self + 0x11c);
    f32 extraLimit = 0.0f;
    const Kart::KartStateBits* uaSt = Kart::stBits(self->kartState());
    if ((uaSt->bit(2) &
         ((1u << (93 - 64)) | (1u << (Kart::KART_FLAG_MEGA - 64)))) != 0) {
      f32 v = lbl_1_data_30D8[5];
      extraLimit = (v > boostLimit) ? v : boostLimit;
    }
    if (uaSt->on(63)) {
      f32 v = lbl_1_data_30D8[1];
      extraLimit = (v > boostLimit) ? v : boostLimit;
    }
    if (uaSt->on(Kart::KART_FLAG_STH_65)) {
      f32 v = lbl_1_data_30D8[2];
      extraLimit = (v > boostLimit) ? v : boostLimit;
    }
    if (extraLimit > boostLimit) {
      boostLimit = extraLimit;
    }
    scaleMult = self->mShockSpeedMultiplier;
    if (uaSt->on(Kart::KART_FLAG_CRUSHED)) {
      scaleMult *= lbl_1_data_2E08;
    }
    kclSpd = self->mKclSpeedFactor;
    f32 wheelieBonus = self->getWheelieSoftSpeedLimitBonus();
    *(f32*)((u8*)self + 0x1b8) = boostMult;
    f32 sumBoost = boostMult + wheelieBonus;
    sumBoost *= kclSpd;
    f32 mult = scaleMult * sumBoost;
    if (self->kartState()->on(Kart::KART_FLAG_JUMPPAD_FIXED_SPEED)) {
      mult = 1.0f;
    }
    speedLimit *= mult;
    if (self->kartState()->on(Kart::KART_FLAG_RAMP_BOOST) ||
        (self->kartState()->field(1) & 0x1600) != 0) {
      scaleMult = 1.0f;
    }
    f32 kclM = self->mKclSpeedFactor;
    f32 spdM = self->mSpeedMult;
    kclM = spdM * kclM;
    boostLimit *= (scaleMult * kclM);
    if (!self->kartState()->on(Kart::KART_FLAG_JUMPPAD) && boostLimit > 0.0f &&
        boostLimit > speedLimit) {
      speedLimit = boostLimit;
    }
    *(f32*)((u8*)self + 0x1bc) = boostLimit;
    if (self->kartState()->on(Kart::KART_FLAG_RAMP_BOOST)) {
      if (lbl_1_data_2F7C > speedLimit) {
        speedLimit = lbl_1_data_2F7C;
      }
    }
    if ((*(u32*)((u8*)Kart::KartObjectManager::spInstance + 0x28) & 2) != 0) {
      speedLimit = self->_01c;
    }
  }
  f32 dirSign = (self->mSpeed > 0.0f) ? 1.0f : -1.0f;
  self->mLastDir.x = dirSign * self->mDir.x;
  self->mLastDir.y = dirSign * self->mDir.y;
  self->mLastDir.z = dirSign * self->mDir.z;
  f32 wallColSeverity = 1.0f;
  speedLimit *= self->calcWallCollisionSpeedFactor(wallColSeverity);
  if (self->kartState()->on(Kart::KART_FLAG_STH_66)) {
    speedLimit *= lbl_1_data_2FC8;
  }
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    f32 netSpd = *(f32*)((u8*)self->kartNetReceiver() + 0x84);
    if (netSpd > speedLimit) {
      speedLimit = *(f32*)((u8*)self->kartNetReceiver() + 0x84);
    }
  }
  if (self->mSoftSpeedLimit > speedLimit) {
    if ((self->kartState()->field(0) &
         ((1u << Kart::KART_FLAG_WALL_COLLISION) | (1u << Kart::KART_FLAG_WALL3_COLLISION))) != 0) {
      self->mSoftSpeedLimit = speedLimit;
    } else {
      self->mSoftSpeedLimit -= lbl_1_data_2F28;
      if (speedLimit > self->mSoftSpeedLimit) {
        self->mSoftSpeedLimit = speedLimit;
      }
    }
  } else {
    self->mSoftSpeedLimit = speedLimit;
  }
  if (self->kartState()->on(82)) {
    self->mSpeed *= 0.9f;
  }
  if (self->kartState()->on(Kart::KART_FLAG_SET_SPEED_ZERO)) {
    self->mSpeed = 0.0f;
    self->mSoftSpeedLimit = 0.0f;
  }
  if (self->mHardSpeedLimit < self->mSoftSpeedLimit) {
    self->mSoftSpeedLimit = self->mHardSpeedLimit;
  }
  if (-self->mSoftSpeedLimit > self->mSpeed) {
    self->mSpeed = -self->mSoftSpeedLimit;
  } else if (self->mSoftSpeedLimit < self->mSpeed) {
    self->mSpeed = self->mSoftSpeedLimit;
  }
  if (self->kartState()->on(Kart::KART_FLAG_JUMPPAD)) {
    if (self->mJumpPadBoostMultiplier > self->mSpeed) {
      self->mSpeed = self->mJumpPadBoostMultiplier;
    }
  }
  fn_1_6AEEC(self, self->mLastSpeed, wallColSeverity);
  f32 srSpd;
  f32 srBase;
  srBase = self->mBaseSpeed;
  srSpd = self->mSpeed;
  self->mSpeedRatio = __fabsf(srSpd / srBase);
  self->mSpeedRatioCapped = self->mSpeedRatio;
  if (1.0f < self->mSpeedRatioCapped) {
    self->mSpeedRatioCapped = 1.0f;
  }
  EGG::Vector3f crossVec = self->mSmoothedUp.cross(self->mDir);
  if (self->mSpeed < 0.0f) {
    crossVec.x = -crossVec.x;
    crossVec.y = -crossVec.y;
    crossVec.z = -crossVec.z;
  }
  f32 rotScalar = lbl_1_data_2DC8;
  if ((*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x10) != 0) {
    rotScalar = lbl_1_data_2DD0;
  } else if (!self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    rotScalar = lbl_1_data_2DCC;
  }
  EGG::Matrix34f rotMat;
  rotMat.setAxisRotation(crossVec, 0.017453292f * rotScalar);
  EGG::Vector3f& iv = self->mIntVelDir;
  f32 ivz = rotMat.mtx[2][0] * iv.x + rotMat.mtx[2][1] * iv.y + rotMat.mtx[2][2] * iv.z;
  f32 ivy = rotMat.mtx[1][0] * iv.x + rotMat.mtx[1][1] * iv.y + rotMat.mtx[1][2] * iv.z;
  f32 ivx = rotMat.mtx[0][0] * iv.x + rotMat.mtx[0][1] * iv.y + rotMat.mtx[0][2] * iv.z;
  iv.z = ivz;
  iv.y = ivy;
  iv.x = ivx;

  if ((self->kartState()->field(1) & 0x00010001) == 0 &&
      self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) &&
      !self->kartState()->on(Kart::KART_FLAG_ACCELERATE) &&
      isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance,
                                                                System::RACE)) {
    fn_1_6AC74(self);
  }
  self->_028 = self->mSpeed;
  EGG::Vector3f vel = mulScalarVecXYZ(self->mSpeed, self->mIntVelDir);
  f32 velY = vel.y;
  f32 maxY = self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)
                 ? Kart::KartHalfPipe::getTerminalVelocity()
                 : lbl_1_data_2F6C;
  if (maxY < velY) {
    velY = maxY;
  }
  vel.y = velY;
  self->kartDynamics()->internalVel += vel;

  Kart::KartMove::DrivingDirection prevDir = self->mDrivingDirection;
  if (self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) &&
      !self->kartState()->on(Kart::KART_FLAG_HOPPING) &&
      !self->kartState()->on(Kart::KART_FLAG_AUTO_DRIFT)) {
    if (self->kartState()->on(Kart::KART_FLAG_BRAKE)) {
      if ((s32)prevDir == 0) {
        if (self->_028 <= 5.0f) {
          self->mDrivingDirection = (Kart::KartMove::DrivingDirection)3;
        } else {
          self->mDrivingDirection = (Kart::KartMove::DrivingDirection)1;
        }
      }
    } else if (self->_028 >= 0.0f) {
      self->mDrivingDirection = (Kart::KartMove::DrivingDirection)0;
    }
  } else {
    self->mDrivingDirection = (Kart::KartMove::DrivingDirection)0;
  }
  if (!self->kartState()->on(Kart::KART_FLAG_ACCELERATE)) {
    if ((s32)self->mDrivingDirection == 1) {
      fn_1_80C90(self, 8, 0, 1);
    } else if ((s32)prevDir == 1) {
      fn_1_80C9C(self, 8, 0, 1);
    }
  } else {
    fn_1_80C9C(self, 8, 0, 1);
  }
}
} // extern "C"

namespace Kart {


f32 KartMove::getWheelieSoftSpeedLimitBonus() {
  return 0.0f;
}
} // namespace Kart

extern "C" {


void PlayerSub10_updateOffroad(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  if (!Kart::isOffroadInvincibleW1(self->kartState())) {
    if (self->kartState()->on(11)) {
      self->mKclSpeedFactor = self->mKclWheelSpeedFactor;
      if (self->mFloorCollisionCount == 0) {
        self->mFloorCollisionCount = 1;
      }
      self->mKclRotFactor = self->mKclWheelRotFactor / (f32)self->mFloorCollisionCount;
    }
    if (self->kartState()->on(10)) {
      if (self->kartState()->on(11)) {
        if (self->bodyColInfo()->speedFactor < self->mKclWheelSpeedFactor) {
          self->mKclSpeedFactor = self->bodyColInfo()->speedFactor;
        }
        self->mKclRotFactor =
            (self->mKclWheelRotFactor + self->bodyColInfo()->handlingFactor) /
            (f32)((s32)self->mFloorCollisionCount + 1);
      } else {
        self->mKclSpeedFactor = self->bodyColInfo()->speedFactor;
        self->mKclRotFactor = self->bodyColInfo()->handlingFactor;
      }
    }
  } else {
    self->mKclSpeedFactor = 1.0f;
    self->mKclRotFactor = self->kartStats()->handlingFactors[0];
  }
  KartMovement_updateFromPseaVenice(self);
  if (*(void**)((u8*)self->mAccessor->kartSettings + 0x34) != 0 && self->kartState()->on(18) &&
      !self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN) &&
      (*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x40) != 0 &&
      !Kart::isOffroadInvincibleW1(self->kartState())) {
    (*(u32*)((u8*)(*(void**)((u8*)self->mAccessor->kartSettings + 0x34)) + 8))++;
  }
}
} // extern "C"

namespace Kart {


void KartMove::calcTurnSpeedDecay() {
  KartState* st = kartState();
  if ((st->field(0) & ((1u << KART_FLAG_BOOST) | (1u << KART_FLAG_HOPPING))) == 0 &&
      !st->on(KART_FLAG_AUTOMATIC_DRIFT)) {
    f32 turn = __fabsf(_15c);
    f32 factor = 1.0f - turn * getSpeedRatioCapped();
    f32 oneMinus = 1.0f - kartStats()->baseHandling;
    factor = oneMinus * factor;
    f32 h = kartStats()->baseHandling;
    h += factor;
    mSpeed *= h;
  }
}
} // namespace Kart

extern "C" {


void PlayerSub10_updateRotation(Kart::KartMoveW1* self) {
  bool drifting = false;
  if ((self->kartState()->field(0) &
       ((1u << Kart::KART_FLAG_IN_BULLET) | (1u << Kart::KART_FLAG_HOPPING))) != 0 &&
      !self->kartState()->on(43)) {
    drifting = true;
  }

  f32 turn;
  if (self->kartState()->on(Kart::KART_FLAG_AUTOMATIC_DRIFT)) {
    if (drifting) {
      turn = self->kartStats()->autoDrifting;
    } else {
      turn = self->kartStats()->autoHandling;
    }
  } else {
    if (drifting) {
      turn = self->kartStats()->manualDrifting;
    } else {
      turn = self->kartStats()->manualHandling;
    }
  }

  if (drifting && PlayerPointers_getVehicleType(self) != 2) {
    self->mOutsideDriftBonus *= lbl_1_data_2D88;
    turn += self->mOutsideDriftBonus;
  }

  f32 scaledTurn = self->mWeightedTurn * turn;
  Kart::KartAccessor* urAcc = self->mAccessor;
  const Kart::KartStateBits* urSt = (const Kart::KartStateBits*)urAcc->mKartState;
  if (urSt->on(57)) {
    scaledTurn = self->mWeightedTurn * lbl_1_data_2F9C;
  } else {
    if (Kart::isMidHopBits(urSt, self)) {
      scaledTurn *= lbl_1_data_2DBC;
    }
    bool forwards = isMovingForwards(urSt, self);
    if (!drifting) {
      if ((urSt->bit(0) &
           ((1u << Kart::KART_FLAG_WALL3_COLLISION) | (1u << Kart::KART_FLAG_WALL_COLLISION))) ==
              0 &&
          __fabsf(self->mSpeed) < 1.0f &&
          !Kart::isMidHopBits(urSt, self)) {
        scaledTurn = 0.0f;
      } else if (forwards) {
        f32 mult = urSt->on(Kart::KART_FLAG_MEGA) ? lbl_1_data_2DFC : 1.0f;
        f32 speed;
        f32 lo = lbl_1_data_2DA4 * mult;
        f32 hi = lbl_1_data_2DA8 * mult;
        speed = self->mSpeed;
        if (speed < lo) {
          f32 t = speed / lo;
          scaledTurn = scaledTurn * lbl_1_data_2DA0 +
                       t * (scaledTurn * (1.0f - lbl_1_data_2DA0));
        } else if (speed < lbl_1_data_2DA8) {
          f32 t = 1.0f - (speed - lo) / (hi - lo);
          scaledTurn =
              scaledTurn * lbl_1_data_2DAC +
              t * (scaledTurn * (1.0f - lbl_1_data_2DAC));
        } else {
          scaledTurn *= lbl_1_data_2DAC;
        }
      }
    }
    if (forwards) {
      scaledTurn = scaledTurn;
    } else {
      scaledTurn = -scaledTurn;
    }
    if ((urSt->on(63) ||
         (urSt->bit(2) &
          ((1u << (93 - 64)) | (1u << (Kart::KART_FLAG_MEGA - 64)))) != 0) &&
        !urSt->on(Kart::KART_FLAG_HOPPING)) {
      scaledTurn *= lbl_1_data_2DF8;
    }
    if (urSt->on(Kart::KART_FLAG_ZIPPER_BOOST) &&
        !urSt->on(Kart::KART_FLAG_HOPPING)) {
      scaledTurn *= lbl_1_data_2F74;
    }
    if (urSt->on(Kart::KART_FLAG_AUTOMATIC_DRIFT)) {
      f32 ax = __fabsf(Kart::readOnly(urAcc)->mKartState->stickX());
      if (ax > lbl_1_data_2DD4) {
        f32 s = 1.0f;
        if (lbl_1_data_2DD4 > 0.0f) {
          s = (ax - lbl_1_data_2DD4) / (1.0f - lbl_1_data_2DD4);
        }
        f32 f = drifting ? lbl_1_data_2DE0 : lbl_1_data_2DDC;
        f = scaledTurn * f;
        f32 ratio = self->mSpeedRatioCapped;
        scaledTurn += s * (f * ratio);
      }
    }
  }

  if (!urSt->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      !urSt->on(Kart::KART_FLAG_ZIPPER_TRICK)) {
    if (!self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
      if (self->kartState()->on(Kart::KART_FLAG_RAMP_BOOST) &&
          *(bool*)((u8*)self->mJump + 0x3a)) {
        scaledTurn = 0.0f;
      } else if (!self->kartState()->on(43)) {
        s32 air = (s32)Kart::readOnly(urAcc)->mKartState->airtime();
        if ((u32)air >= 30 && (u32)air <= 70) {
          scaledTurn *= 1.0f - 0.025f * (f32)((u32)air - 30);
          if (0.0f > scaledTurn) {
            scaledTurn = 0.0f;
          }
        } else if ((u32)air > 70) {
          scaledTurn = 0.0f;
        }
      }
    }
    fn_1_6CA20(self, &scaledTurn);
  }

  self->calcVehicleRotation(scaledTurn);

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x22) {
    if (!self->kartDynamics()->movingRoadVel.isSmall()) {
      EGG::Vector3f mv = self->kartDynamics()->movingRoadVel;
      mv.y = 0.0f;
      EGG::Vector3f halfV;
      halfV.x = 0.5f * mv.x;
      halfV.y = 0.5f * mv.y;
      halfV.z = 0.5f * mv.z;
      EGG::Vector3f p = self->getPos();
      p.y = 0.0f;
      EGG::Vector3f sum;
      sum.x = p.x + halfV.x;
      sum.y = p.y + halfV.y;
      sum.z = p.z + halfV.z;
      EGG::Vector3f halfV2 = halfV;
      f32 sumLen = EGG::Math<f32>::sqrt(sum.squaredLength());
      f32 halfLen = EGG::Math<f32>::sqrt(halfV2.squaredLength());
      if (sumLen > 0.0f) {
        f32 rad = 0.024543693f * nw4r::math::Atan2FIdx(halfLen, sumLen);
        EGG::Quatf q;
        q.setAxisRotation(self->mUp, 2.0f * rad);
        EGG::Quatf& mr = self->kartDynamics()->mainRot;
        EGG::Quatf newRot;
        newRot.set(
            q.w * mr.w - q.x * mr.x - q.y * mr.y - q.z * mr.z,
            q.x * mr.w + q.w * mr.x + q.y * mr.z - q.z * mr.y,
            q.y * mr.w + q.w * mr.y + q.z * mr.x - q.x * mr.z,
            q.z * mr.w + q.w * mr.z + q.x * mr.y - q.y * mr.x);
        self->kartDynamics()->mainRot = newRot;
      }
    }
  }
}

void fn_1_6CA20(Kart::KartMoveW1* self, f32* turn) {
  EGG::Vector3f forward;
  self->kartDynamics()->mainRot.rotateVector(lbl_802A4148, forward);
  f32 dot = forward.dot(self->mDir);
  EGG::Vector3f cross = VEC3_fromCross(forward, self->mDir);
  f32 len = EGG::Math<f32>::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z);
  f32 angle = EGG::Math<f32>::atan2(len, dot);
  angle = angle > 0.0f ? angle : -angle;
  f32 deg = 57.29578f * angle;
  if (deg > lbl_1_data_2F94) {
    f32 factor = 1.0f - (deg - lbl_1_data_2F94) / (lbl_1_data_2F98 - lbl_1_data_2F94);
    if (0.0f > factor) {
      factor = 0.0f;
    }
    *turn *= factor;
  }
}

void calcVehicleRotation__Q24Kart8KartMoveFf(Kart::KartMove* self_, f32 turn) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  f32 tilt = 0.0f;
  EGG::Vector3f angVel2(0.0f, turn, 0.0f);
  if (!self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) && !self->kartState()->on(100) &&
      self->kartState()->on(11)) {
    EGG::Vector3f frontSpeed;
    EGG::Vector3f front;
    VEC3_perpInPlane(front, *PlayerPointers_getMalCol2(self), self->mUp, true);
    RKGeom::rejUnit(frontSpeed, *playerPointers_getSpeed(self), front);
    VEC3_perpInPlane(frontSpeed, frontSpeed, self->mUp, false);
    if (!frontSpeed.isSmall()) {
      f32 len = EGG::Math<f32>::sqrt(frontSpeed.lenSq());
      EGG::Vector3f cross = front.cross(frontSpeed);
      tilt = len;
      if (cross.y > 0.0f) {
        tilt = -tilt;
      }
    }
    if (-1.0f > tilt) {
      tilt = -1.0f;
    } else if (1.0f < tilt) {
      tilt = 1.0f;
    }
  } else if (!isMidHopW2(self)) {
    EGG::Vector3f av0 = self->kartDynamics()->angVel0;
    av0.z *= 0.98f;
    self->kartDynamics()->angVel0 = av0;
  }

  f32 absTurn = __fabsf(self->_15c);
  f32 s = tilt * self->kartStats()->tilt;
  s *= absTurn;
  f32 lean = self->mInvScale * s;
  f32 ss = PlayerSub10_updateStandstillBoostRot(self);
  self->kartDynamics()->angVel0 += EGG::Vector3f(ss, 0.0f, lean);
  self->kartDynamics()->angVel2 += angVel2;
  PlayerSub10_updateDiving(self);
}

f32 PlayerSub10_updateStandstillBoostRot(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  f32 next = 0.0f;
  f32 factor = 1.0f;
  if ((self->kartState()->field(0) & (1u << Kart::KART_FLAG_TOUCHING_GROUND)) != 0) {
    if (System::RaceManager::spInstance->stage == System::COUNTDOWN) {
      next = lbl_1_data_2D7C * -*(f32*)((u8*)Kart::readOnly(self->accessor())->mKartState + 0x9c);
    } else if (self->kartState()->on(57)) {
      next = lbl_1_data_2D7C * (-(f32)self->mSsmtCharge / (f32)lbl_1_data_2F68);
    } else if ((self->kartState()->field(0) &
                ((1u << Kart::KART_FLAG_JUMPPAD) | (1u << Kart::KART_FLAG_RAMP_BOOST))) == 0 &&
               !self->kartState()->on(100)) {
      f32 curSpd;
      f32 lastSpd;
      curSpd = self->mSpeed;
      lastSpd = self->mLastSpeed;
      f32 diff = lastSpd - curSpd;
      if (-lbl_1_data_2D78 > diff) {
        diff = -lbl_1_data_2D78;
      } else if (lbl_1_data_2D78 < diff) {
        diff = lbl_1_data_2D78;
      }
      next = diff * lbl_1_data_2D6C;
      if ((self->kartState()->field(0) & (1u << Kart::KART_FLAG_MUSHROOM_BOOST)) != 0) {
        next *= lbl_1_data_2D74;
        if ((self->kartState()->field(0) & (1u << Kart::KART_FLAG_WHEELIE)) != 0) {
          next *= 0.5f;
        }
      } else {
        next *= lbl_1_data_2D70;
      }
      factor = *(f32*)((u8*)self->mDriftingParams + 0xc);
    }
  }
  if (self->mFlags & 0x100) {
    ov->mStandStillBoostRot = next * (!PlayerPointers_isBike(self) ? 10.0f : 3.0f);
  } else {
    ov->mStandStillBoostRot += factor * (next * self->mInvScale - ov->mStandStillBoostRot);
  }
  return ov->mStandStillBoostRot;
}

void PlayerSub10_updateTop(Kart::KartMoveW1* self) {
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  EGG::Vector3f top = *(EGG::Vector3f*)((u8*)self->kartState() + 0x28);
  self->getWheelCount();
  bool touching = self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND);
  f32 rate = lbl_1_data_2D54;
  self->mHasLandingDir = false;
  s32 bulletUp = 0;
  if (self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    bulletUp = KartKiller_updateUps(self->kartAccessor_60());
  }
  if (bulletUp != 0) {
    stepVecTowards(self->mSmoothedUp, ov->mBulletUp, ov->mBulletUpInterp);
    self->kartDynamics()->stabilizationFactor = ov->mBulletUpInterp;
  } else {
    if (self->kartState()->on(Kart::KART_FLAG_GROUND_START) &&
        ov->mLastAirtime >= (u32)(s32)lbl_1_data_2D5C) {
      self->mUp = self->mSmoothedUp = top;
      VEC3_perpInPlane(self->mLandingDir, self->mDir, self->mSmoothedUp, true);
      RKGeom::projUnit(self->mDirDiff, self->mLandingDir, self->mLandingDir);
      self->mHasLandingDir = true;
    } else if (isMidHopW2(self)) {
      rate = *(f32*)((u8*)self->mDriftingParams + 4);
    } else if (touching) {
      bool keepUp = false;
      if (((self->mFlags & 0x40) != 0 ||
          *(s16*)((u8*)Kart::readOnly(self->accessor())->mKartState + 0xa6) > 0) &&
          top.dot(self->mDir) > 0.0f && self->mSpeed > 50.0f &&
          (*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x1000) != 0) {
        keepUp = true;
      }
      if (!keepUp) {
        self->mUp = top;
      } else {
        top = self->mUp;
      }
      f32 upRate = lbl_1_data_2D24;
      if (self->kartState()->on(41) ||
          (!self->kartState()->on(Kart::KART_FLAG_BOOST) &&
           !self->kartState()->on(Kart::KART_FLAG_RAMP_BOOST) &&
           !self->kartState()->on(Kart::KART_FLAG_WHEELIE) &&
           !self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) &&
           (!self->kartState()->on(Kart::KART_FLAG_ZIPPER_BOOST) ||
            self->mZipperBoostTimer > lbl_1_data_2D2C))) {
        f32 d = __fabsf(top.dot(*PlayerPointers_getMalCol2(self)));
        upRate -= lbl_1_data_2D28 * __fabsf(d);
        const f32 minimum = lbl_1_data_2D20;
        const f32 maximum = lbl_1_data_2D24;
        if (minimum > upRate) {
          upRate = minimum;
        } else if (maximum < upRate) {
          upRate = maximum;
        }
      }
      stepVecTowards(self->mSmoothedUp, top, upRate);
      EGG::Vector3f bodyFront;
      PlayerPointers_getBodyFront(self, &bodyFront);
      f32 absDot, frontDot, bonus;
      frontDot = bodyFront.z * self->mSmoothedUp.z + (bodyFront.x * self->mSmoothedUp.x + bodyFront.y * self->mSmoothedUp.y);
      bonus = 0.0f;
      if (frontDot < -0.1f) {
        absDot = __fabsf(frontDot);
        bonus = 0.5f * (absDot - 0.1f);
        if (frontDot < 0.0f) {
          bonus = 0.5f * absDot;
          if (0.2f < bonus) {
            bonus = 0.2f;
          }
        }
      }
      rate += bonus;
      if ((*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x10) != 0) {
        rate = lbl_1_data_2D58;
      }
    } else {
      self->calcAirtimeTop(top);
    }
    self->kartDynamics()->stabilizationFactor = rate;
  }

  ov->mLastAirtime =
      Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_OVER_ZIPPER) ?
          0 : self->kartState()->airtime();
  if ((*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x800) != 0) {
    self->mFlags |= 0x40;
  } else {
    self->mFlags &= ~0x40;
  }
}
} // extern "C"



void Kart::KartMove::calcAirtimeTop(const EGG::Vector3f&) {
  if (!kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) && kartState()->on(15)) {
    if (static_cast<const KartMove*>(this)->mSmoothedUp.y > 0.99f) {
      mSmoothedUp = RKSystem_ey;
    } else {
      stepVecTowards(mSmoothedUp, RKSystem_ey, 0.03f);
    }
    if (static_cast<const KartMove*>(this)->mUp.y > 0.99f) {
      mUp = RKSystem_ey;
    } else {
      stepVecTowards(mUp, RKSystem_ey, 0.03f);
    }
  }
}
namespace Kart {


bool KartMove::canHop() {
  bool ret = false;
  bool groundHop =
      kartState()->on(KART_FLAG_HOP_START) && kartState()->on(KART_FLAG_TOUCHING_GROUND);
  if (groundHop) {
    if (!kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ)) {
      ret = true;
    }
  }
  return ret;
}

void KartMove::startHop() {
  kartState()->set(KART_FLAG_AUTO_DRIFT);
  kartState()->reset(KART_FLAG_HOPPING);
  onPreDrift();

  kartDynamics()->mainRot.rotateVector(RKSystem_ey, mHopUp);
  kartDynamics()->mainRot.rotateVector(lbl_802A4148, mHopDir);
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
  mHopStickX = 0;
  mHopFrame = 0;
  mHopPosY = 0.0f;
  mHopGravity = kartDynamics()->gravity;
  mHopVelY = mDriftingParams->hopVelY;
  mOutsideDriftBonus = 0.0f;

  EGG::Vector3f ext = kartDynamics()->externalVel;
  ext.y = 0.0f;
  kartDynamics()->externalVel = ext;

  kartDynamics()->externalVel += EGG::Vector3f(0.0f, mHopVelY, 0.0f);

  EGG::Vector3f tf = kartDynamics()->totalForce;
  tf.y = 0.0f;
  kartDynamics()->totalForce = tf;

  kartSnd()->playSound(0x197, 0.0f);
}

void KartMove::onPreDrift() {}
} // namespace Kart

extern "C" {


void PlayerSub10_updateManualDrift(Kart::KartMoveW1* self) {
  bool isHopping = self->calcPreDrift();
  if (!self->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER)) {
    EGG::Vector3f rotZ;
    self->kartDynamics()->mainRot.rotateVector(lbl_802A4148, rotZ);
    if (!self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) &&
        !self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET) &&
        PlayerPointers_getVehicleType(self) != 2 && !self->kartState()->on(43) &&
        (self->kartState()->field(0) &
         ((1u << Kart::KART_FLAG_SLIPDRIFT_BUFFERED) | (1u << Kart::KART_FLAG_HOPPING))) != 0 &&
        (self->mFlags & 0x10) != 0) {
      EGG::Vector3f driftRej;
      EGG::Vector3f up;
      self->kartDynamics()->mainRot.rotateVector(RKSystem_ey, up);
      RKGeom::rejUnit(driftRej, self->mOutsideDriftLastDir, up);
      if (driftRej.normalise() != 0.0) {
        EGG::Vector3f diff, side, cross;
        f32 projectedY, sideY, differenceX, crossZ, rotationY, rotationX;
        rotationX = rotZ.x;
        rotationY = rotZ.y;
        differenceX = rotationX - driftRej.x;
        diff.x = differenceX;
        projectedY = driftRej.y;
        crossZ = driftRej.x * rotationY - projectedY * rotationX;
        cross.z = crossZ;
        diff.y = rotationY - projectedY;
        diff.z = rotZ.z - driftRej.z;
        cross.y = driftRej.z * rotationX - driftRej.x * rotZ.z;
        side.z = rotationX * diff.y - rotationY * differenceX;
        cross.x = projectedY * rotZ.z - driftRej.z * rotationY;
        sideY = rotZ.z * differenceX - rotationX * diff.z;
        side.y = sideY;
        side.x = rotationY * diff.z - rotZ.z * diff.y;
        f32 dot = driftRej.x * rotationX + projectedY * rotationY + driftRej.z * rotZ.z;
        f32 len = EGG::Math<f32>::sqrt(cross.squaredLength());
        f32 angle = 57.29578f * EGG::Math<f32>::atan2(len, dot);
        f32 sign = (side.y > 0.0f) ? -1.0f : 1.0f;
        self->mOutsideDriftAngle += angle * sign;
      }
    }
    self->mOutsideDriftLastDir = rotZ;
  }

  if (self->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    return;
  }

  if (((self->kartState()->on(Kart::KART_FLAG_AUTO_DRIFT) &&
        self->mHopFrame >= (s32)lbl_1_data_2DC4) ||
       self->kartState()->on(Kart::KART_FLAG_SLIPDRIFT_BUFFERED)) &&
      !self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
      self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    PlayerSub10_startManualDrift(self);
    isHopping = false;
  } else if (self->canHop()) {
    self->startHop();
    isHopping = true;
  }

  self->mFlags &= ~2;
  u32 flags2;
  u32 belowSpeed;
  const Kart::KartAccessor* accessor = Kart::readOnly(self)->accessor();
  Kart::KartState* state = accessor->mKartState;
  const u32 flags = state->field(0);
  if (flags & (1u << Kart::KART_FLAG_HOPPING)) {
    f32 ratio;
    f32 baseSpeed;
    f32 speed;
    baseSpeed = self->mBaseSpeed;
    ratio = lbl_1_data_2F4C;
    speed = self->mSpeed;
    ratio *= baseSpeed;
    // Counting leading zeros maps a false comparison to 32 and a true one to 31.
    belowSpeed = __cntlzw(speed > ratio);
    flags2 = state->field(1);
    belowSpeed >>= 5;
    if (!(flags2 & (1u << (Kart::KART_FLAG_OVER_ZIPPER - 32))) &&
        (!(flags & (1u << Kart::KART_FLAG_DRIFT_INPUT)) ||
         !(flags & (1u << Kart::KART_FLAG_ACCELERATE)) ||
         (flags2 & (1u << (Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32))) ||
         (flags2 & (1u << (Kart::KART_FLAG_REJECT_ROAD_TRIGGER - 32))) ||
         state->on(Kart::KART_FLAG_IN_A_BULLET) ||
         (flags &
          ((1u << Kart::KART_FLAG_WALL3_COLLISION) | (1u << Kart::KART_FLAG_WALL_COLLISION))) !=
             0 ||
         belowSpeed)) {
      if (!belowSpeed) {
        PlayerSub10_releaseMt(self, 0, 0);
      }
      self->mHopStickX = 0;
      self->mHopFrame = 0;
      self->kartState()->reset(Kart::KART_FLAG_AUTO_DRIFT);
      self->kartState()->reset(Kart::KART_FLAG_HOPPING);
      self->mDriftState = 0;
      self->mSmtCharge = 0;
      self->mMtCharge = 0;
      self->mFlags |= 2;
    } else {
      fn_1_6E704((Kart::KartMoveAccess*)self);
    }
  } else if (!isHopping && (flags & (1u << Kart::KART_FLAG_TOUCHING_GROUND))) {
    self->resetDriftAndDecayAngle();
  }
}

void PlayerSub10_updateAutoDrift(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_AUTOMATIC_DRIFT) &&
      !Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_IN_A_BULLET)) {
    f32 adRatio;
    f32 adBase;
    f32 adSpd;
    adBase = self->mBaseSpeed;
    adRatio = lbl_1_data_2F4C;
    adSpd = self->mSpeed;
    adRatio *= adBase;
    if (!(adSpd < adRatio) &&
        (Kart::readOnly(self->accessor())->mKartState->field(1) &
         ((1u << (Kart::KART_FLAG_REJECT_ROAD_TRIGGER - 32)) |
          (1u << (Kart::KART_FLAG_OVER_ZIPPER - 32)))) == 0 &&
        !Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_WHEELIE) &&
        __fabsf(self->kartState()->stickX()) > lbl_1_data_2DD8) {
      s16 maxCnt = lbl_1_data_2DEC;
      if (maxCnt < ++self->mAutoDriftStartFrameCounter) {
        self->mAutoDriftStartFrameCounter = maxCnt;
      }
    } else {
      self->mAutoDriftStartFrameCounter = 0;
    }

    if (self->mAutoDriftStartFrameCounter >= lbl_1_data_2DEC) {
      self->onPreDrift();
      self->kartState()->set(Kart::KART_FLAG_IN_BULLET);
      f32 stickX = self->kartState()->stickX();
      if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
        if (stickX < 0.0f) {
          self->mHopStickX = 1;
          self->mAutoDriftAngle -= lbl_1_data_2DE8 * self->kartStats()->autoDrifting;
        } else {
          self->mHopStickX = -1;
          self->mAutoDriftAngle += lbl_1_data_2DE8 * self->kartStats()->autoDrifting;
        }
      }
      f32 limit = lbl_1_data_2DE4 * self->kartStats()->driftAngle;
      if (-limit > self->mAutoDriftAngle) {
        self->mAutoDriftAngle = -limit;
      } else if (limit < self->mAutoDriftAngle) {
        self->mAutoDriftAngle = limit;
      }
    } else {
      self->kartState()->reset(Kart::KART_FLAG_IN_BULLET);
      self->mHopStickX = 0;
      f32 decr = self->kartStats()->driftAngleDecr;
      if (self->mAutoDriftAngle > 0.0f) {
        self->mAutoDriftAngle -= decr;
        if (self->mAutoDriftAngle < 0.0f) {
          self->mAutoDriftAngle = 0.0f;
        }
      }
      if (self->mAutoDriftAngle < 0.0f) {
        self->mAutoDriftAngle += decr;
        if (self->mAutoDriftAngle > 0.0f) {
          self->mAutoDriftAngle = 0.0f;
        }
      }
    }
    ov->mAutoDriftRot.setAxisRotation(self->mUp, 0.017453292f * -self->mAutoDriftAngle);
    self->kartPhysics()->addInstantaneousExtraRot(ov->mAutoDriftRot);
  }
}
} // extern "C"

namespace Kart {


void KartMove::clearDrift() {
  mFlags &= ~2;
  mOutsideDriftAngle = 0.0f;
  mHopStickX = 0;
  mHopFrame = 0;
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
  _102 = 0;
  mOutsideDriftBonus = 0.0f;
  kartState()->reset(KART_FLAG_AUTO_DRIFT);
  kartState()->reset(KART_FLAG_SLIPDRIFT_BUFFERED);
  kartState()->reset(KART_FLAG_STH_52);
  kartState()->reset(KART_FLAG_HOPPING);
  kartState()->reset(KART_FLAG_IN_BULLET);
  mAutoDriftAngle = 0.0f;
  mHopStickX = 0;
  mAutoDriftStartFrameCounter = 0;
}
} // namespace Kart

extern "C" {


void PlayerSub10_startManualDrift(Kart::KartMoveW1* self) {
  if (PlayerPointers_getVehicleType(self) != 2) {
    f32 driftAngle = 0.0f;
    if (self->kartState()->on(Kart::KART_FLAG_AUTO_DRIFT)) {
      EGG::Vector3f rotRej;
      EGG::Vector3f rotZ;
      self->kartDynamics()->mainRot.rotateVector(lbl_802A4148, rotZ);
      RKGeom::rejUnit(rotRej, rotZ, self->mHopUp);
      if (rotRej.normalise() != 0.0f) {
        EGG::Vector3f cross = self->mHopDir.cross(rotRej);
        driftAngle = 57.29578f * EGG::Math<f32>::atan2(
            EGG::Math<f32>::sqrt(cross.squaredLength()), self->mHopDir.dot(rotRej));
      }
    }
    f32 maxAngle = 60.0f;
    self->mOutsideDriftAngle += driftAngle * (f32)(-self->mHopStickX);
    if (self->mOutsideDriftAngle > maxAngle) {
      self->mOutsideDriftAngle = maxAngle;
    } else if (self->mOutsideDriftAngle < -maxAngle) {
      self->mOutsideDriftAngle = -maxAngle;
    }
  }
  self->kartState()->reset(Kart::KART_FLAG_AUTO_DRIFT);
  self->kartState()->reset(Kart::KART_FLAG_SLIPDRIFT_BUFFERED);
  Kart::KartAccessor* sdAcc = self->mAccessor;
  if (Kart::readOnly(sdAcc)->mKartState->on(Kart::KART_FLAG_DRIFT_INPUT)) {
    f32 sdRatio;
    f32 sdBase;
    f32 sdSpd;
    sdBase = self->mBaseSpeed;
    sdRatio = lbl_1_data_2F4C;
    sdSpd = self->mSpeed;
    sdRatio *= sdBase;
    s32 stick = (sdSpd < sdRatio) ? 0 : self->mHopStickX;
    if (stick != 0) {
      sdAcc->mKartState->set(Kart::KART_FLAG_HOPPING);
      self->kartState()->reset(Kart::KART_FLAG_AUTO_DRIFT);
      self->mDriftState = 1;
      f32 ratio = self->mSpeedRatioCapped;
      f32 md = self->kartStats()->manualDrifting;
      self->mOutsideDriftBonus = lbl_1_data_2D84 * (ratio * md);
    }
  }
}

void fn_1_6E284(Kart::KartMoveAccess* self) {
  u32 f0 = self->kartState()->field(0);
  if (f0 & (1u << Kart::KART_FLAG_STICK_RIGHT)) {
    self->mHopStickX = -1;
  } else if (f0 & (1u << Kart::KART_FLAG_STICK_LEFT)) {
    self->mHopStickX = 1;
  }
  self->kartState()->set(Kart::KART_FLAG_HOPPING);
  self->kartState()->reset(Kart::KART_FLAG_AUTO_DRIFT);
  self->mDriftState = 1;
  f32 ratio = self->mSpeedRatioCapped;
  f32 stat = self->kartStats()->manualDrifting;
  self->mOutsideDriftBonus = lbl_1_data_2D84 * (ratio * stat);
}
} // extern "C"

namespace Kart {


void KartMove::activateManualDrift() {
  kartState()->set(KART_FLAG_HOPPING);
  kartState()->reset(KART_FLAG_AUTO_DRIFT);
  mDriftState = 1;
  f32 ratio = mSpeedRatioCapped;
  f32 stat = kartStats()->manualDrifting;
  mOutsideDriftBonus = lbl_1_data_2D84 * (ratio * stat);
}

void KartMove::cancelDrift(bool keepMt) {
  if (!keepMt) {
    PlayerSub10_releaseMt(this, 0, 0);
  }
  mHopStickX = 0;
  mHopFrame = 0;
  kartState()->reset(KART_FLAG_AUTO_DRIFT);
  kartState()->reset(KART_FLAG_HOPPING);
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
  mFlags |= 2;
}

bool KartMove::calcPreDrift() {
  if (!readOnly(accessor())->mKartState->on(KART_FLAG_TOUCHING_GROUND) &&
      !readOnly(accessor())->mKartState->on(KART_FLAG_AUTO_DRIFT) &&
      !readOnly(accessor())->mKartState->on(KART_FLAG_HOPPING) &&
      (readOnly(accessor())->mKartState->on(KART_FLAG_STICK_LEFT) ||
          readOnly(accessor())->mKartState->on(KART_FLAG_STICK_RIGHT))) {
    if (readOnly(accessor())->mKartState->on(KART_FLAG_DRIFT_INPUT)) {
      if (!readOnly(accessor())->mKartState->on(KART_FLAG_SLIPDRIFT_BUFFERED) && mHopStickX == 0) {
        if (readOnly(accessor())->mKartState->on(KART_FLAG_STICK_RIGHT)) {
          mHopStickX = -1;
          kartState()->set(KART_FLAG_SLIPDRIFT_BUFFERED);
          onPreDrift();
        } else if (readOnly(accessor())->mKartState->on(KART_FLAG_STICK_LEFT)) {
          mHopStickX = 1;
          kartState()->set(KART_FLAG_SLIPDRIFT_BUFFERED);
          onPreDrift();
        }
      }
    } else {
      kartState()->reset(KART_FLAG_SLIPDRIFT_BUFFERED);
    }
  }

  u32 f0b = kartState()->field(0);
  if (f0b & (1u << KART_FLAG_AUTO_DRIFT)) {
    if (mHopStickX == 0) {
      if (f0b & (1u << KART_FLAG_STICK_LEFT)) {
        mHopStickX = 1;
      } else if (f0b & (1u << KART_FLAG_STICK_RIGHT)) {
        mHopStickX = -1;
      }
    }
    if (mHopFrame < lbl_1_data_2DC4) {
      mHopFrame++;
    }
  } else if (f0b & (1u << KART_FLAG_SLIPDRIFT_BUFFERED)) {
    mHopFrame = 0;
  }

  u32 f0c = kartState()->field(0);
  bool ret = true;
  if ((f0c & (1u << KART_FLAG_AUTO_DRIFT)) == 0 &&
      (f0c & (1u << KART_FLAG_SLIPDRIFT_BUFFERED)) == 0) {
    ret = false;
  }
  return ret;
}
} // namespace Kart

extern "C" {


f32 fn_1_6E5E8(void*, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  EGG::Vector3f c = a.cross(b);
  return 57.29578f * EGG::Math<f32>::atan2(EGG::Math<f32>::sqrt(c.squaredLength()), a.dot(b));
}
} // extern "C"

namespace Kart {


void KartMove::resetDriftManual() {
  mHopStickX = 0;
  mHopFrame = 0;
  kartState()->reset(KART_FLAG_AUTO_DRIFT);
  kartState()->reset(KART_FLAG_HOPPING);
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
}

bool KartMove::canStartDrift() {
  f32 ratio;
  f32 base;
  f32 spd;
  base = mBaseSpeed;
  ratio = lbl_1_data_2F4C;
  spd = mSpeed;
  ratio *= base;
  return spd > ratio;
}
} // namespace Kart

extern "C" {


void fn_1_6E704(Kart::KartMoveAccess* self) {
  if (*(u32*)((u8*)self->kartState() + 0x1c) > (u32)(s32)lbl_1_data_2D98) {
    return;
  }
  if (PlayerPointers_getVehicleType(self) != 2) {
    f32 driftAng = self->kartStats()->driftAngle;
    if (self->mHopStickX == -1) {
      if (self->mOutsideDriftAngle > driftAng) {
        self->mOutsideDriftAngle -= lbl_1_data_2DB8;
        if (self->mOutsideDriftAngle < driftAng) {
          self->mOutsideDriftAngle = driftAng;
        }
      } else if (self->mOutsideDriftAngle < driftAng) {
        self->mOutsideDriftAngle += lbl_1_data_2D80 * self->kartStats()->manualDrifting;
        if (self->mOutsideDriftAngle > driftAng) {
          self->mOutsideDriftAngle = driftAng;
        }
      }
    } else if (self->mHopStickX == 1) {
      if (self->mOutsideDriftAngle < -driftAng) {
        self->mOutsideDriftAngle += lbl_1_data_2DB8;
        if (self->mOutsideDriftAngle > -driftAng) {
          self->mOutsideDriftAngle = -driftAng;
        }
      } else if (self->mOutsideDriftAngle > -driftAng) {
        self->mOutsideDriftAngle -= lbl_1_data_2D80 * self->kartStats()->manualDrifting;
        if (self->mOutsideDriftAngle < -driftAng) {
          self->mOutsideDriftAngle = -driftAng;
        }
      }
    }
  }
  if ((*(u32*)((u8*)Kart::KartObjectManager::spInstance + 0x28) & 2) == 0) {
    self->calcMtCharge();
  }
}
} // extern "C"

namespace Kart {


void KartMove::resetDriftAndDecayAngle() {
  resetDriftManual();

  f32 decr = kartStats()->driftAngleDecr;
  if ((kartAction()->mFlags & 8) && mSpeed > 20.0f) {
    return;
  }
  if (mOutsideDriftAngle > 0.0f) {
    mOutsideDriftAngle -= decr;
    if (mOutsideDriftAngle < 0.0f) {
      mOutsideDriftAngle = 0.0f;
    }
  }
  if (mOutsideDriftAngle < 0.0f) {
    mOutsideDriftAngle += decr;
    if (mOutsideDriftAngle > 0.0f) {
      mOutsideDriftAngle = 0.0f;
    }
  }
}

void KartMove::clearMtCharge() {
  mDriftState = 0;
  mSmtCharge = 0;
  mMtCharge = 0;
}

void KartMove::calcMtChargeBonus(f32 threshold, s16& charge, s16 inward, s16 outward) {
  s16 left = inward;
  s16 right = outward;
  if (mHopStickX == -1) {
    left = outward;
    right = inward;
  }
  f32 stickX = kartState()->stickX();
  if (stickX < -threshold) {
    charge += left;
  } else if (stickX > threshold) {
    charge += right;
  }
}
} // namespace Kart

extern "C" {


bool fn_1_6E9D8(Kart::KartMoveAccess* self, s32 expectedState, s16& charge, s16 baseBonus,
                s16 maxCharge) {
  bool leveledUp = false;
  if (self->mDriftState == expectedState) {
    charge += baseBonus;
    self->calcMtChargeBonusInline(charge, lbl_1_data_30F8, lbl_1_bss_4200, lbl_1_data_30FC);
    if (Kart::clampMaxS16(charge, maxCharge)) {
      self->mDriftState++;
      leveledUp = true;
    }
  }
  return leveledUp;
}

void calcMtCharge__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self) {
  if (self->mDriftState >= 3) {
    return;
  }
  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    return;
  }
  stepMtChargeInline(self, 1, self->mMtCharge, lbl_1_data_30F0, lbl_1_data_30F2);
  stepMtChargeInline(self, 2, self->mSmtCharge, lbl_1_data_30F4, lbl_1_data_30F6);
}
} // extern "C"

namespace Kart {


s16 KartMove::getMaxMtCharge() {
  return lbl_1_data_30F2;
}

s16 KartMove::getMaxSmtCharge() {
  return lbl_1_data_30F6;
}

s32 KartMove::getAppliedHopStickX() {
  f32 ratio;
  f32 base;
  f32 spd;
  base = mBaseSpeed;
  ratio = lbl_1_data_2F4C;
  spd = mSpeed;
  ratio *= base;
  if (spd < ratio) {
    return 0;
  }
  return mHopStickX;
}

bool KartMove::isMidHop() {
  return kartState()->on(KART_FLAG_AUTO_DRIFT) && mHopPosY > 0.0f;
}
} // namespace Kart

extern "C" {


s16 fn_1_6ECA8(Kart::KartMoveAccess* self) {
  s32 ret;
  if (self->kartState()->on(Kart::KART_FLAG_STH_92)) {
    ret = lbl_1_data_2FE4 - self->_18e;
  } else {
    ret = -1;
  }
  return (s16)ret;
}

void fn_1_6ECDC(Kart::KartMoveAccess* self, s32 type, s16 frames) {
  self->activateBoostCore(type, frames);
}

void fn_1_6EE1C(Kart::KartMoveAccess* self) {
  if (Kart::isBoostBlocked(self)) {
    return;
  }
  s16 dur = lbl_1_data_2F5A;
  self->activateBoostCore(2, dur);
  self->setOffroadInvInline(lbl_1_data_2F5A);
  self->clearFlag92Inline();
}

void PlayerSub10_activateMushroom(Kart::KartMoveAccess* self) {
  if (Kart::isBoostBlocked(self)) {
    return;
  }
  s16 dur = lbl_1_data_2F58;
  self->activateBoostCore(2, dur);
  self->setOffroadInvInline(lbl_1_data_2F58);
  fn_1_2B6660(self->kartModel());
  fn_1_80068(self, 3, 1, 1.0f);
  self->clearFlag92Inline();
  self->_188 = lbl_1_data_2F58;
  self->kartState()->set(Kart::KART_FLAG_MUSHROOM_BOOST);
  fn_1_8140C(self, 0x1a);
}
} // extern "C"

namespace Kart {


void KartMove::tryStartBoostRamp() {
  bool c = true;
  bool b = true;
  bool a = true;
  KartAccessor* acc = mAccessor;
  const KartState* st = readOnly(acc)->mKartState;
  if ((st->field(2) & 0x080C0100) == 0 &&
      (st->field(0) & (1u << KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (!a && (st->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (!b && (st->field(1) & (1u << (KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  if (c) {
    return;
  }
  acc->mKartState->set(KART_FLAG_RAMP_BOOST);
  s16 dur = lbl_1_data_2F5A;
  mRampBoostTimer = dur;
  setOffroadInvincibility(dur);
  AudioKartActor_playRampSound(kartSnd());
  fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)lbl_1_data_2F5A);
  fn_1_80068(this, 4, 1, 1.0f);
  if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
    kartState()->reset(KART_FLAG_STH_92);
    _18e = 0;
    u8 idx = getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
  }
}
} // namespace Kart

extern "C" {


void PlayerSub10_endTrick(Kart::KartMoveAccess* self) {
  if (self->isBoostBlockedCBAImpl()) {
    return;
  }
  s32 trickType = *(s32*)((u8*)self->mJump + 0x14);
  s16 dur = lbl_1_data_2ED8[PlayerPointers_isBike(self)][trickType];
  self->activateBoostCore(4, dur);
  fn_1_80068(self, 3, 1, 1.0f);
}

void PlayerSub10_activateZipperBoost(Kart::KartMoveAccess* self) {
  if (self->isBoostBlockedImpl()) {
    return;
  }
  s16 dur;
  if (self->kartState()->on(47)) {
    dur = lbl_1_data_2F5E;
  } else {
    dur = lbl_1_data_2F5C;
  }
  self->activateBoostCore(4, dur);
  self->setOffroadInvInline(dur);
  self->mZipperBoostTimer = 0;
  self->mZipperBoostDuration = dur;
  self->kartState()->set(Kart::KART_FLAG_ZIPPER_BOOST);
  fn_1_80068(self, 3, 1, 1.0f);
}

void fn_1_6F7B8(Kart::KartMoveAccess* self) {
  if (Kart::isBoostBlocked(self)) {
    return;
  }
  s16 dur = lbl_1_data_2F62;
  self->activateBoostCore(0, dur);
  fn_1_80068(self, 3, 1, 1.0f);
  fn_1_8140C(self, 0x1e);
}

void PlayerSub10_tryStartJumpPad(Kart::KartMoveAccess* self, s32 type) {
  if (!self->isBoostBlockedImpl() && !self->kartState()->on(Kart::KART_FLAG_HALFPIPE_RAMP)) {
    EGG::Vector3f extVel = self->kartDynamics()->externalVel;
    bool isFixedSpeed = false;
    self->kartState()->set(Kart::KART_FLAG_JUMPPAD);
    self->mJumpPadProperties = &lbl_1_data_3000[type];
    if (type >= lbl_1_data_3080 && type <= lbl_1_data_3084) {
      if (*(f32*)((u8*)self + 0x1b8) > lbl_1_data_3060) {
        goto use_alt_jp;
      } else {
        f32 jpRatio;
        f32 jpSpd;
        f32 jpBase;
        jpBase = self->mSpeedMult;
        jpRatio = lbl_1_data_3064;
        jpSpd = *(f32*)((u8*)self + 0x1bc);
        jpRatio *= jpBase;
        if (jpSpd > jpRatio) {
        use_alt_jp:
          self->mJumpPadProperties = &lbl_1_data_3068[type != lbl_1_data_3080];
        }
      }
      self->kartState()->set(Kart::KART_FLAG_JUMPPAD_FIXED_SPEED);
      isFixedSpeed = true;
    }
    if (type == lbl_1_data_3084) {
      self->kartState()->set(Kart::KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER);
      self->kartState()->set(Kart::KART_FLAG_JUMPPAD_VELY_INCREASE);
      self->kartState()->set(43);
      fn_1_1978D8(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
      fn_1_80068(self, 7, 1, 1.0f);
      fn_1_1F8B30(self->kartSnd(), 1);
    } else {
      extVel.y = self->mJumpPadProperties->velY;
      self->kartDynamics()->externalVel = extVel;
      EGG::Vector3f tf = self->kartDynamics()->totalForce;
      tf.y = 0.0f;
      self->kartDynamics()->totalForce = tf;
      if (!isFixedSpeed) {
        EGG::Vector3f dir = self->mDir;
        dir.y = 0.0f;
        dir.normalise();
        self->mSpeed *= self->mDir.x * dir.x + self->mDir.y * dir.y + self->mDir.z * dir.z;
        self->mDir.x = dir.x;
        self->mDir.y = dir.y;
        self->mDir.z = dir.z;
        self->mIntVelDir = self->mDir;
        self->kartState()->set(Kart::KART_FLAG_DISABLE_Y_SUS_FORCE);
      }
      fn_1_80068(self, 3, 1, 1.0f);
      fn_1_1F8B30(self->kartSnd(), 0);
    }
    f32 minSpd = self->mJumpPadProperties->minSpeed;
    self->mJumpPadBoostMultiplier = minSpd;
    *(f32*)((u8*)self + 0x1b4) = self->mJumpPadProperties->maxSpeed;
    if (minSpd > self->mSpeed) {
      self->mSpeed = minSpd;
    }
    fn_1_193710(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()], 0x1e);
  }
}
} // extern "C"

namespace Kart {


void KartMove::tryStartRespawnBoost() {
  if (isBoostBlocked(this)) {
    return;
  }
  s16 dur = lbl_1_data_2F60;
  fn_1_193594(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()]);
  AudioKartActor_playBoostSound(kartSnd());
  if (mBoost.activate(0, dur)) {
    kartState()->set(KART_FLAG_BOOST);
    fn_1_80A8C(this, mBoost._1c_val());
    KartObjectProxy_playCharacterSound(this, 6);
    fn_1_193710(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()], (u16)dur);
    fn_1_2C39A4(kartModel());
    fn_1_80C90(this, 4, 0, 1);
  }
  mRespawnTimer = lbl_1_data_2F60;
  fn_1_80068(this, 3, 1, 1.0f);
}
} // namespace Kart

extern "C" {


void activateStar__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self) {
  bool blocked = true;
  Kart::KartAccessor* acc = self->mAccessor;
  const Kart::KartState* st = Kart::readOnly(acc)->mKartState;
  if ((st->field(2) & 0x080C0100) == 0 && (st->field(1) & 1) == 0) {
    blocked = false;
  }
  if (blocked) {
    return;
  }
  acc->mKartState->set(63);
  self->mInkTimer = lbl_1_data_2EE8;
  self->setOffroadInvInline(lbl_1_data_2EE8);
  self->clearFlag92Inline();
  self->endCrushInline();
  KartObjectProxy_playCharacterSound(self, 2);
  if (self->kartSnd()->_e0 != 0) {
    AudioItemAlterationMgr_resetItemState(lbl_1_bss_5110, 1);
  }
  KartObjectProxy_activateStarAnm(self);
  fn_1_8140C(self, 0x13);
}
} // extern "C"

namespace Kart {


void KartMove::calcInkTimer() {
  if (readOnly(this)->kartState()->on(63)) {
    mInkTimer--;
    if (mInkTimer <= 0) {
      kartState()->reset(63);
      KartObjectProxy_stopStarAnm(this);
    } else {
      KartObjectProxy_updateStarAnm(this);
    }
  }
}
} // namespace Kart

extern "C" {


bool PlayerSub10_applyLightning(Kart::KartMoveAccess* self) {
  u8 pid = self->getPlayerIdx();
  u8 rank = *(u8*)((u8*)System::RaceManager::spInstance->getPlayer(pid) + 0x20);
  bool ret = false;
  if (isBattleRaceConfig(*System::RaceConfig::spInstance)) {
    ret = self->applyShrink(450, false, false);
  } else if (rank != 0 && rank <= 12) {
    s16 dur = (s16)(sLightningDurations[rank + 11 - Kart::KartObjectManager::spInstance->getCount()] + 72);
    ret = self->applyShrink(dur, false, false);
  }
  return ret;
}

bool fn_1_70168(Kart::KartMoveAccess* self) {
  u8 rank = *(u8*)((u8*)self->kartNetReceiver() + 0xa4);
  return applyLightningRankInline(self, rank, false, false);
}
} // extern "C"

namespace Kart {


void KartMove::applyShock1() {
  u8 idx = getPlayerIdx();
  ((u32*)sInstance__Q27Effects3Mgr->entries[idx])[0x50 / 4] = 0;
  applyShrink(0x264, false, true);
}

void KartMove::applyShock2() {
  u8 idx = getPlayerIdx();
  ((u32*)sInstance__Q27Effects3Mgr->entries[idx])[0x50 / 4] = 0;
  applyShrink(0x264, false, true);
}
} // namespace Kart

extern "C" {


bool fn_1_702F0(Kart::KartMoveAccess* self, bool a, bool b, u8 rank) {
  return applyLightningRankInline(self, rank, a, b);
}
} // extern "C"

namespace Kart {


bool KartMove::activateShrink() {
  return applyShrink(300, true, false);
}

bool KartMove::applyShrink(s16 timer, bool playSnd, bool arg) {
  bool blocked = true;
  KartAccessor* acc = mAccessor;
  KartState* st = acc->mKartState;
  u32 f1 = st->field(1);
  if ((f1 & 0x102) == 0 && (st->field(2) & 0x020C6000) == 0) {
    blocked = false;
  }
  if (blocked || (f1 & 0x80000018) != 0 || st->on(KART_FLAG_IN_A_BULLET)) {
    return false;
  }
  if (st->on(79)) {
    reloadSt(acc)->reset(79);
    u8 pid = getPlayerIdx();
    vf_8079870c__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->entries[pid]);
    kartSnd()->playSound(0x113, 0.0f);
    mMegaTimer = 0;
    kartPhysicsEngine()->resizeAABB(1.0f);
    if (!mMegaEndScale) {
      mKartScale->endShrink(true);
      mMegaEndScale = true;
    }
    return true;
  }

  s32 param = 10;
  if (playSnd) {
    param = 15;
  } else if (arg) {
    param = 17;
  }
  KartObjectProxy_setDamageType(this, param);
  {
    u8 pid = getPlayerIdx();
    loseItems__Q24Item10ItemPlayerFl(&spInstance__Q24Item11ItemManager->entries[pid], 12);
  }
  fn_1_80068(this, 15, 1, 1.0f);
  kartState()->set(KART_FLAG_SHOCKED);
  if ((s32)timer > mShockTimer) {
    mShockTimer = timer;
    mKartScale->startShrink(false);
  }
  if (playSnd) {
    fn_1_8140C(this, 0x18);
  } else if (arg) {
    fn_1_8140C(this, 0x17);
  } else {
    fn_1_8140C(this, 0x16);
  }
  return true;
}
} // namespace Kart

extern "C" {


// === Batch 4 Wave 3A: .text-ordered zero-atan2 KartMove functions ([84]..[149]) ===

void fn_1_705E4(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_SHOCKED)) {
    self->mShockTimer--;
    if (self->mShockTimer <= 0) {
      self->kartState()->reset(Kart::KART_FLAG_SHOCKED);
      self->kartSnd()->playSound(0x116, 0.0f);
      self->mShockTimer = 0;
      self->mKartScale->endShrink(false);
    }
    self->mShockSpeedMultiplier -= 0.03f;
    Kart::clampMinF32(self->mShockSpeedMultiplier, lbl_1_data_2DF0);
  } else {
    self->mShockSpeedMultiplier += 0.05f;
    if (1.0f < self->mShockSpeedMultiplier) {
      self->mShockSpeedMultiplier = 1.0f;
    }
  }
}
} // extern "C"

namespace Kart {


void KartMove::clearShock(bool resetSpeed) {
  kartState()->reset(KART_FLAG_SHOCKED);
  kartSnd()->playSound(0x116, 0.0f);
  mShockTimer = 0;
  mKartScale->endShrink(false);
  if (resetSpeed) {
    mShockSpeedMultiplier = 1.0f;
  }
}
} // namespace Kart

extern "C" {


void activateMega__Q24Kart8KartMoveFv(Kart::KartMoveAccess* self) {
  self->kartState()->set(79);
  self->mMegaTimer = lbl_1_data_2DF4;
  fn_1_19A7F4(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
  KartObjectProxy_playCharacterSound(self, 2);
  f32 scale = self->kartStats()->megaScale;
  self->kartPhysicsEngine()->resizeAABB(scale);
  self->kartSnd()->playSound(0x111, 0.0f);
  if (self->kartSnd()->_e0 != 0) {
    AudioItemAlterationMgr_resetItemState(lbl_1_bss_5110, 0);
  }
  if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_SHOCKED)) {
    self->kartState()->reset(Kart::KART_FLAG_SHOCKED);
    self->kartSnd()->playSound(0x116, 0.0f);
    self->mShockTimer = 0;
    self->mKartScale->endShrink(false);
  }
  self->endCrushInline();
  fn_1_8140C(self, 0x14);
  fn_1_80068(self, 0x1b, 1, 1.0f);
  self->mKartScale->startShrink(true);
  self->mMegaEndScale = false;
}
} // extern "C"

namespace Kart {


void KartMove::endMega(bool resetScale) {
  kartState()->reset(79);
  u8 pid = getPlayerIdx();
  vf_8079870c__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->entries[pid]);
  if (!resetScale) {
    kartSnd()->playSound(0x113, 0.0f);
  }
  mMegaTimer = 0;
  kartPhysicsEngine()->resizeAABB(1.0f);
  if (!mMegaEndScale) {
    mKartScale->endShrink(true);
    mMegaEndScale = true;
  }
  if (resetScale) {
    _17c = 1.0f;
  }
}
} // namespace Kart

extern "C" {


void fn_1_70A0C(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  if (Kart::readOnly(self)->kartState()->on(Kart::KART_FLAG_MEGA)) {
    self->mMegaTimer--;
    if (self->mMegaTimer <= 0) {
      self->kartState()->reset(Kart::KART_FLAG_MEGA);
      u8 pid = self->getPlayerIdx();
      vf_8079870c__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->entries[pid]);
      self->kartSnd()->playSound(0x113, 0.0f);
      self->mMegaTimer = 0;
      self->kartPhysicsEngine()->resizeAABB(1.0f);
      if (!self->mMegaEndScale) {
        self->mKartScale->endShrink(true);
        self->mMegaEndScale = true;
      }
    } else if (!self->mMegaEndScale && self->mMegaTimer <= 25) {
      self->mMegaEndScale = true;
      self->mKartScale->endShrink(true);
    }
    self->_17c += 0.02f;
    f32 maxScale = self->kartStats()->megaScale;
    if (maxScale < self->_17c) {
      self->_17c = maxScale;
    }
  } else {
    self->_17c -= 0.1f;
    if (1.0f > self->_17c) {
      self->_17c = 1.0f;
    }
  }
}
} // extern "C"

namespace Kart {


void KartMove::activateCrush(u16 timer) {
  kartState()->set(KART_FLAG_CRUSHED);
  kartSnd()->playSound(0x1a4, 0.0f);
  mCrushTimer = timer;
  mKartScale->startCrush();
}

void KartMove::calcCrushed() {
  if (!kartState()->on(KART_FLAG_CRUSHED)) {
    return;
  }
  mCrushTimer--;
  if (mCrushTimer > 0) {
    return;
  }
  if (!readOnly(accessor())->mKartState->on(KART_FLAG_CRUSHED)) {
    return;
  }
  kartState()->field(2) &=
      ~((1u << (KART_FLAG_CRUSHED - 64)) | (1u << (KART_FLAG_CRUSHED_2 - 64)));
  kartSnd()->playSound(0x1a5, 0.0f);
  mKartScale->endCrush();
}

void KartMove::endCrush() {
  if (readOnly(accessor())->mKartState->on(KART_FLAG_CRUSHED)) {
    kartState()->field(2) &=
        ~((1u << (KART_FLAG_CRUSHED - 64)) | (1u << (KART_FLAG_CRUSHED_2 - 64)));
    kartSnd()->playSound(0x1a5, 0.0f);
    mKartScale->endCrush();
  }
}
} // namespace Kart

extern "C" {


void fn_1_70CF4(Kart::KartMoveAccess* self) {
  System::RaceConfig::Settings::GameMode gm;
  if (Kart::stepDownToZeroS16(*(s16*)((u8*)self + 0x152))) {
    if ((s32)*(const u8*)((const u8*)&((const Kart::KartObjectProxy*)self)->getInput() + 0x3a) ==
        1) {
      if (KartObjectProxy_getCurDamageType(self) != 0xb) {
        *(s16*)((u8*)self + 0x152) = lbl_1_data_2EEA;
      } else if (self->kartAction()->_c4 < (u32)(s32)lbl_1_data_2EEC) {
        self->kartAction()->vf10();
      }
    }
  }
  if (PlayerSub14_shouldReceivePOWDamage(self->kartAction())) {
    fn_1_199E14(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
    if (self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
      KartObjectProxy_setDamageType(self, 0xb);
    }
  }
  if (KartObjectProxy_getCurDamageType(self) == 0xb &&
      Kart::isActionAtFrame(self->kartAction(), lbl_1_data_2EEC)) {
    if ((self->kartAction()->mFlags & 2) == 0) {
      fn_1_19A118(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      if (Kart::isBattleMode(rc->mRaceScenario.mSettings.mGameMode) &&
          !self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE) &&
          (s32)rc->mRaceScenario.mSettings.mBattleType == 1) {
        u8 p2 = self->getPlayerIdx();
        u8 p1 = self->getPlayerIdx();
        Kart::notifyBattleCoinLoss(System::RaceManager::spInstance, p1, p2, gm);
      }
    } else {
      fn_1_19A5D4(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
    }
    KartObjectProxy_incrementItemsCollisionCount(self);
    *(u8*)((u8*)self + 0x154) = 1;
  } else {
    *(u8*)((u8*)self + 0x154) = 0;
  }
}
} // extern "C"

namespace Kart {


void KartMove::setStoppedFlags(bool stopped) {
  if ((readOnly(accessor())->mKartState->field(2) & 0x000C0000) == 0) {
    kartState()->set(82);
  }
  if (stopped) {
    kartState()->set(KART_FLAG_HAS_STOPPED);
  }
}
} // namespace Kart

extern "C" {


void fn_1_71034(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  if (Kart::readOnly(self)->kartState()->on(82)) {
    if (self->_160 >= 1.0f) {
      self->kartSnd()->playSoundE4(0x1aa, 0.0f);
    }
    self->_160 -= 0.05f;
    if (Kart::clampMinBoolF32(self->_160, 0.001f)) {
      self->kartState()->reset(82);
      KartObjectProxy_toggleKartVisible(self, 0);
      self->kartState()->set(83);
      u8 pid = self->getPlayerIdx();
      clear__Q24Item10ItemPlayerFb(&spInstance__Q24Item11ItemManager->entries[pid], 0);
    }
  }
  Kart::KartState* st = self->kartState();
  if (st->on(145) && !st->on(Kart::KART_FLAG_BEFORE_RESPAWN) &&
      (st->field(2) & ((1u << (78 - 64)) | (1u << (77 - 64)))) == 0 &&
      !st->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    if (ov->mIdleRespawnTimer == lbl_1_data_2FF8 - 90) {
      fn_1_813D0(self, 0);
    }
    if (++ov->mIdleRespawnTimer >= lbl_1_data_2FF8) {
      self->kartState()->field(4) &= ~0x00030200u;
      ov->mIdleRespawnTimer = 0;
      self->triggerRespawn();
    }
  }
}
} // extern "C"

namespace Kart {


void KartMove::calcScale() {
  f32 sz, sy, sx;
  f32 ax, ay, az;
  mKartScale->calc();
  sx = _160 * mKartScale->shrinkScale().x;
  sy = _160 * mKartScale->shrinkScale().y;
  sz = _160 * mKartScale->shrinkScale().z;
  EGG::Vector3f sizeScale(sx, sy, sz);
  EGG::Vector3f pressScale(mKartScale->pressScale().x, mKartScale->pressScale().y,
                           mKartScale->pressScale().z);
  ay = sizeScale.y * pressScale.y;
  az = sizeScale.z * pressScale.z;
  ax = sizeScale.x * pressScale.x;
  setScale__Q24Kart8KartMoveFQ23EGG8Vector3f(this, EGG::Vector3f(ax, ay, az));

  mTotalScale = _160 * (_180 * (mShockSpeedMultiplier * _17c));
  mHitboxScale = sizeScale.z < mTotalScale ? mTotalScale : sizeScale.z;

  if (1.0f != sizeScale.z) {
    PlayerPointers_resetInertia(this, &mScale);
  }

  mInvScale = mScale.z <= 1.0f ? 1.0f : 1.0f / mScale.z;
}

void KartMove::setScale(const EGG::Vector3f scale) {
  mScale = scale;
}

void KartMove::startBlinkInvincibility(s16 timer) {
  kartState()->set(40);
  mInvincibilityTimer = timer;
  KartModelsVisibility_setInvisible(kartBlink());
}
} // namespace Kart

extern "C" {


void fn_1_713C4(Kart::KartMoveAccess* self) {
  if (!Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    self->kartState()->field(4) |= 0x00010080;
    *(s16*)((u8*)self + 0x1ac) = 0;
  }
  if (Kart::isBattleGameMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    self->kartState()->set(40);
    self->mInvincibilityTimer = lbl_1_data_2E44;
    KartModelsVisibility_setInvisible(self->kartBlink());
  }
}

void KartMovement_calcBlink(Kart::KartMoveAccess* self) {
  if (Kart::readOnly(self)->kartState()->on(40)) {
    bool ended = false;
    self->mInvincibilityTimer--;
    if (self->mInvincibilityTimer <= 0) {
      self->kartState()->reset(40);
      ended = true;
    }
    KartModelsVisibility_setModelsVisibility(self->kartBlink(), ended);
  }
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
    Kart::KartState* st = self->kartState();
    if (st->on(144) && !st->on(Kart::KART_FLAG_ONLINE_REMOTE) &&
        !st->on(Kart::KART_FLAG_BEFORE_RESPAWN) && (st->field(2) & 0x00006000) == 0) {
      s16& cnt = *(s16*)((u8*)self + 0x1ac);
      cnt++;
      if (cnt >= lbl_1_data_2E44) {
        if ((Kart::readOnly(self->accessor())->mKartState->field(2) & 0x000C0000) == 0) {
          self->kartState()->set(82);
        }
        fn_1_81440(self, 6);
        cnt = 0;
        self->kartState()->reset(144);
        self->kartState()->set(145);
      }
    }
  }
}
} // extern "C"

namespace Kart {


void KartMove::endBlinkInvincibility() {
  kartState()->reset(40);
  KartModelsVisibility_setModelsVisibility(kartBlink(), 1);
}
} // namespace Kart

extern "C" {


void fn_1_715F4(Kart::KartMoveAccess* self) {
  if (Kart::isBattleGameMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    self->kartState()->set(40);
    self->mInvincibilityTimer = lbl_1_data_2E44;
    KartModelsVisibility_setInvisible(self->kartBlink());
  }
}
} // extern "C"

namespace Kart {


void KartMove::empty(s32) {}

void KartMove::activateTc() {
  kartState()->set(KART_FLAG_STH_93);
}

void KartMove::deactivateTc() {
  kartState()->reset(KART_FLAG_STH_93);
}
} // namespace Kart

extern "C" {


void activateGesso__Q24Kart8KartMoveFb(Kart::KartMoveAccess* self, s32 arg) {
  if (self->isShrinkBlockedImpl()) {
    return;
  }
  self->kartState()->set(Kart::KART_FLAG_STH_92);
  *(u8*)((u8*)self + 0x190) = 1;
  self->_18e = lbl_1_data_2FE4;
  fn_1_80068(self, 0x1f, 1, 1.0f);
  fn_1_8140C(self, 0x15);
  if (arg == 0) {
    KartObjectProxy_incrementItemsCollisionCount(self);
  }
}

void PlayerSub10_updateInk(Kart::KartMoveAccess* self) {
  if (self->kartState()->on(Kart::KART_FLAG_STH_92)) {
    f32 minV;
    f32 cur;
    cur = self->kartAccessor_44()->_50;
    f64 val = (f32)(cur - lbl_1_data_2FD8);
    minV = lbl_1_data_2FE0;
    if (minV > val) {
      val = minV;
    }
    u8 flag = *(u8*)((u8*)self + 0x190);
    setInkOverlay(self->kartAccessor_44(), flag, (f32)val);
    fn_1_2C3B5C(self->kartModel(), (f32)val);
    self->_18e--;
    if (self->_18e < 0) {
      self->kartState()->reset(Kart::KART_FLAG_STH_92);
      self->_18e = 0;
    }
  } else {
    u8 curFlag;
    bool nextFlag = *(bool*)((u8*)self + 0x190);
    f32 val = self->kartAccessor_44()->_50;
    curFlag = *(u8*)((u8*)self + 0x190);
    if (curFlag != 0) {
      val += lbl_1_data_2FDC;
      nextFlag = !clampMaxF1(val, 1.0f);
    }
    Kart::KartAccessor_44* a44 = self->kartAccessor_44();
    a44->_54 = curFlag;
    a44->_50 = val;
    fn_1_2C3B5C(self->kartModel(), val);
    *(u8*)((u8*)self + 0x190) = nextFlag;
  }
}
} // extern "C"

namespace Kart {


void KartMove::clearFlag92() {
  kartState()->reset(KART_FLAG_STH_92);
  _18e = 0;
}
} // namespace Kart

extern "C" {


void PlayerSub10_somethingRespawnBoost(Kart::KartMoveAccess* self) {
  if ((self->kartState()->field(2) & (1u << (78 - 64))) != 0) {
    u8 pid = self->getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[pid])[0x6a] = 1;
    if (self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
      if (self->_236 > 0) {
        tryStartRespawnBoostInline(self);
      } else {
        self->_someTimer = lbl_1_data_2F78;
      }
      self->kartState()->reset(78);
      self->mFlags &= ~1;
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      if ((s32)rc->mRaceScenario.mSettings.mBattleType == 0 &&
          Kart::isBattleGameMode(rc->mRaceScenario.mSettings.mGameMode)) {
        self->kartState()->set(40);
        self->mInvincibilityTimer = lbl_1_data_2E44;
        KartModelsVisibility_setInvisible(self->kartBlink());
      }
      fn_1_1A25B0(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
      fn_1_81440(self, 1);
    }
    self->_236--;
    if (self->_236 < 0) {
      self->_236 = 0;
    }
    if ((static_cast<const Kart::KartMoveAccess*>(self)->mFlags & 1) != 0 &&
        self->kartState()->on(8)) {
      self->_236 = lbl_1_data_2F78;
      self->mFlags &= ~1;
    }
  } else {
    if (self->_someTimer > 0) {
      if (self->kartState()->on(8)) {
        tryStartRespawnBoostInline(self);
        self->_someTimer = 0;
      }
      self->_someTimer--;
      if (self->_someTimer < 0) {
        self->_someTimer = 0;
      }
    } else {
      self->kartStateReload()->reset(49);
    }
  }
  self->mRespawnTimer--;
  if (self->mRespawnTimer < 0) {
    self->mRespawnTimer = 0;
  }
}
} // extern "C"

namespace Kart {


extern "C" void PlayerSub10_applyStartBoost(KartMove* self, s16 frames) {
  self->applyStartBoostImpl(frames);
}
} // namespace Kart

extern "C" {


void fn_1_71EC4(Kart::KartMoveAccess* self) {
  bool c = true;
  bool b = true;
  bool a = true;
  Kart::KartAccessor* acc = self->mAccessor;
  const Kart::KartState* st = Kart::readOnly(acc)->mKartState;
  if ((st->field(2) & 0x080C0100) == 0 &&
      (st->field(0) & (1u << Kart::KART_FLAG_BEFORE_RESPAWN)) == 0) {
    a = false;
  }
  if (!a && (st->field(4) & (1u << (135 - 128))) == 0) {
    b = false;
  }
  if (!b && (st->field(1) & (1u << (Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
    c = false;
  }
  if (c) {
    return;
  }
  acc->mKartState->reset(Kart::KART_FLAG_STH_64);
  self->kartState()->set(Kart::KART_FLAG_STH_65);
  self->_0ec = 0;
  self->_0f0 = lbl_1_data_2FBC;
  fn_1_80068(self, 3, 1, 1.0f);
  KartObjectProxy_playCharacterSound(self, 6);
  System::RaceManager* rm = Kart::getRMInline(System::RaceManager::spInstance);
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)*(u16*)((u8*)rc + 0xb9e) == 0xd) {
    (*(u32*)((u8*)rm->raceMode + 8))++;
  }
}

void fn_1_71FF0(Kart::KartMoveAccess* self) {
  if (self->kartState()->on(Kart::KART_FLAG_STH_65)) {
    self->_0ec++;
    if (self->_0ec > (u32)(s32)lbl_1_data_2FC0) {
      goto clear_65;
    }
  }
  if (self->getSpeedRatioCapped() < lbl_1_data_2FA0 ||
      self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
  clear_65:
    self->_0ec = 0;
    self->_0f0 = 1.0f;
    self->kartState()->reset(Kart::KART_FLAG_STH_65);
  }
  if (self->kartState()->on(Kart::KART_FLAG_STH_65)) {
    self->kartSnd()->playSoundE8(0x1a7, 0.0f);
  }
}
} // extern "C"

namespace Kart {


void KartMove::clearFlag64And65() {
  _0ec = 0;
  _0f0 = 1.0f;
  kartState()->reset(KART_FLAG_STH_65);
  kartState()->reset(KART_FLAG_STH_64);
}

void KartMove::setOffroadInvincibility(s16 timer) {
  if (timer > mOffroadInvincibilityTimer) {
    mOffroadInvincibilityTimer = timer;
  }
  kartState()->set(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
}

void KartMove::calcOffroadInvincibility() {
  if (!readOnly(this)->kartState()->on(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY)) {
    return;
  }
  mOffroadInvincibilityTimer--;
  if (mOffroadInvincibilityTimer <= 0) {
    kartState()->reset(
        KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
  }
}

void KartMove::tryEndJumpPad() {
  if (readOnly(accessor())->mKartState->on(KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER)) {
    if (readOnly(accessor())->mKartState->on(KART_FLAG_GROUND_START)) {
      kartState()->reset(KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER);
      kartState()->reset(KART_FLAG_JUMPPAD_FIXED_SPEED);
      kartState()->reset(KART_FLAG_JUMPPAD_VELY_INCREASE);
    }
    if (kartState()->on(KART_FLAG_JUMPPAD_VELY_INCREASE)) {
      EGG::Vector3f ext = kartDynamics()->externalVel;
      f32 newY;
      f32 maxY;
      newY = ext.y + lbl_1_data_3088[0];
      maxY = mJumpPadProperties->velY;
      if (clampMaxF(newY, maxY)) {
        kartState()->reset(KART_FLAG_JUMPPAD_VELY_INCREASE);
      }
      ext.y = newY;
      kartDynamics()->externalVel = ext;
    }
  }
  const KartState* st = readOnly(this)->kartState();
  if (st->on(KART_FLAG_GROUND_START) && !st->on(KART_FLAG_JUMPPAD_MUSHROOM_TRIGGER)) {
    mJumpPadBoostMultiplier = 0.0f;
    kartState()->reset(KART_FLAG_JUMPPAD);
  }
}

void KartMove::calcBoost() {
  bool boostEnded = false;
  if (mBoost.calc(&boostEnded)) {
    kartState()->set(KART_FLAG_ACCELERATE);
    fn_1_80A8C(this, mBoost._1c_val());
    fn_1_80C90(this, 4, 0, 1);
  } else {
    fn_1_80AA4(this);
    kartState()->reset(KART_FLAG_BOOST);
  }
  bool rampEnded = calcRampBoost();
  if ((!boostEnded && rampEnded) || (boostEnded && !rampEnded)) {
    fn_1_80C9C(this, 4, 0, 1);
  }
}

bool KartMove::calcRampBoost() {
  bool ended = false;
  if (readOnly(accessor())->mKartState->on(KART_FLAG_RAMP_BOOST)) {
    kartState()->set(KART_FLAG_ACCELERATE);
    fn_1_80C90(this, 4, 0, 1);
    fn_1_80A8C(this, mBoost._1c_val());
    mRampBoostTimer--;
    if (mRampBoostTimer <= 0) {
      fn_1_80AA4(this);
      mRampBoostTimer = 0;
      kartState()->reset(KART_FLAG_RAMP_BOOST);
      fn_1_80C9C(this, 4, 0, 1);
      ended = true;
    }
  }
  return ended;
}
} // namespace Kart

extern "C" {


void fn_1_72518(Kart::KartMoveAccess* self) {
  if (self->kartState()->on(48)) {
    self->mSsmtDisableAccelTimer--;
    if (self->mSsmtDisableAccelTimer < 0 ||
        ((self->mFlags & 0x20) == 0 && !self->kartState()->on(Kart::KART_FLAG_BRAKE))) {
      self->kartState()->reset(48);
      self->mSsmtDisableAccelTimer = 0;
    }
  }
  if (self->kartState()->on(57)) {
    if (incClampMaxS16(self->mSsmtCharge, lbl_1_data_2F68)) {
      self->mFlags |= 4;
      fn_1_1A29F8(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
      self->mSsmtLeewayTimer = 0;
    }
    return;
  }
  self->mSsmtCharge = 0;
  if ((self->mFlags & 4) == 0) {
    return;
  }
  if ((self->mFlags & 0x20) != 0) {
    fn_1_1A29F8(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()]);
    self->mSsmtLeewayTimer--;
    if (self->mSsmtLeewayTimer < 0) {
      self->mSsmtLeewayTimer = 0;
      self->mFlags &= ~4;
      self->mFlags &= ~0x20;
      self->mSsmtDisableAccelTimer = lbl_1_data_2F66;
      self->kartState()->set(48);
    } else if (!self->kartState()->on(Kart::KART_FLAG_ACCELERATE) &&
               !self->kartState()->on(Kart::KART_FLAG_BRAKE)) {
      activateSsmtBoostInline(self);
      self->mSsmtLeewayTimer = 0;
      self->mFlags &= ~4;
      self->mFlags &= ~0x20;
    }
  } else if (self->kartState()->on(Kart::KART_FLAG_ACCELERATE) &&
             !self->kartState()->on(Kart::KART_FLAG_BRAKE)) {
    activateSsmtBoostInline(self);
    self->mSsmtLeewayTimer = 0;
    self->mFlags &= ~4;
    self->mFlags &= ~0x20;
  } else {
    self->mSsmtLeewayTimer = lbl_1_data_2F64;
    self->mFlags |= 0x20;
    self->kartState()->set(48);
    self->mSsmtDisableAccelTimer = lbl_1_data_2F64;
  }
}
} // extern "C"

namespace Kart {


void KartMove::clearBoostState() {
  mBoost.resetActive();
  kartState()->reset(KART_FLAG_BOOST);
}

void KartMove::clearJumpPad() {
  mJumpPadBoostMultiplier = 0.0f;
  kartState()->reset(KART_FLAG_JUMPPAD);
}

void KartMove::clearRampBoost() {
  fn_1_80AA4(this);
  mRampBoostTimer = 0;
  kartState()->reset(KART_FLAG_RAMP_BOOST);
  fn_1_80C9C(this, 4, 0, 1);
}

void KartMove::calcZipperBoost() {
  if (!readOnly(accessor())->mKartState->on(KART_FLAG_ZIPPER_BOOST)) {
    return;
  }
  kartState()->set(KART_FLAG_ACCELERATE);
  if (!readOnly(this)->kartState()->on(KART_FLAG_OVER_ZIPPER)) {
    mZipperBoostTimer++;
    if (mZipperBoostTimer >= mZipperBoostDuration) {
      mZipperBoostTimer = 0;
      kartState()->reset(KART_FLAG_ZIPPER_BOOST);
    }
  }
  if (!kartState()->on(KART_FLAG_HIT_ITEM_OR_OBJ) &&
      mZipperBoostTimer < 10) {
    EGG::Vector3f angVel = kartDynamics()->angVel0;
    angVel.y = 0.0f;
    kartDynamics()->angVel0 = angVel;
  }
}

void KartMove::clearZipperBoost() {
  mZipperBoostTimer = 0;
  kartState()->reset(KART_FLAG_ZIPPER_BOOST);
}

void KartMove::clearSsmt() {
  mSsmtCharge = 0;
  mSsmtLeewayTimer = 0;
  mSsmtDisableAccelTimer = 0;
  mFlags &= ~4;
  mFlags &= ~0x20;
}

void KartMove::clearOffroadInvincibility() {
  mOffroadInvincibilityTimer = 0;
  kartState()->reset(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
}
} // namespace Kart

extern "C" {


void PlayerSub10_releaseMt(Kart::KartMove* self, s32 useArg, s32 argDriftState) {
  s32 state = useArg ? argDriftState : (s32)((Kart::KartMoveAccess*)self)->mDriftState;
  if (state >= 2) {
    s16 dur = (s16)*(u32*)&self->kartStats()->mtDuration;
    if (state == 3) {
      dur = (s16)((f32)dur * lbl_1_data_3100);
    }
    if (!Kart::isBoostBlockedACB(self) &&
        (!self->kartState()->on(Kart::KART_FLAG_BRAKE) || useArg)) {
      ((Kart::KartMoveAccess*)self)->activateBoostCore(0, dur);
      self->kartState()->set(52);
      ((Kart::KartMoveAccess*)self)->_102 = dur;
      fn_1_80068(self, 5, 1, 1.0f);
      KartObjectProxy_playCharacterSound(self, 6);
      System::RaceManager* rm = Kart::getRMInline(System::RaceManager::spInstance);
      System::RaceConfig* rc = System::RaceConfig::spInstance;
      if (rc->mRaceScenario.mSettings.mGameMode ==
              System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
          (s32)*(u16*)((u8*)rc + 0xb9e) == 0) {
        (*(u32*)((u8*)rm->raceMode + 8))++;
      }
      void* statObj = *(void**)((u8*)((Kart::KartMoveAccess*)self)->mAccessor->kartSettings + 0x34);
      if (statObj != 0) {
        (*(u32*)((u8*)statObj + 4))++;
      }
      if (self->kartState()->on(130)) {
        *(s8*)((u8*)self->kartNetSender() + 0x58) = (s8)((Kart::KartMoveAccess*)self)->mDriftState;
        fn_1_8140C(self, 0x1d);
      }
    }
  }
  ((Kart::KartMoveAccess*)self)->mDriftState = 0;
}
} // extern "C"

namespace Kart {


void KartMove::calcFlag52Timer() {
  if (!readOnly(this)->kartState()->on(KART_FLAG_STH_52)) {
    return;
  }
  _102--;
  if (_102 > 0) {
    return;
  }
  kartState()->reset(KART_FLAG_STH_52);
  _102 = 0;
}

void KartMove::clearFlag52() {
  kartState()->reset(KART_FLAG_STH_52);
  _102 = 0;
}

void KartMove::clearBoost() {
  clearBoostState();
  kartState()->reset(KART_FLAG_STH_52);
  _102 = 0;
  clearJumpPad();
  clearRampBoost();
  clearZipperBoost();
  clearSsmt();
  _0ec = 0;
  _0f0 = 1.0f;
  kartState()->reset(KART_FLAG_STH_65);
  kartState()->reset(KART_FLAG_STH_64);
  fn_1_80AA4(this);
  clearOffroadInvincibility();
}

void KartMove::clearFlag92WithEffect() {
  if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
    kartState()->reset(KART_FLAG_STH_92);
    _18e = 0;
    u8 idx = getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
  }
}

void KartMove::clear() {
  if (readOnly(accessor())->mKartState->on(KART_FLAG_OVER_ZIPPER)) {
    kartState()->set(KART_FLAG_ACTION_MID_ZIPPER);
  }
  clearBoost();
  kartState()->reset(KART_FLAG_STH_66);
  mHalfPipe->end(false);
  mJump->end();
  kartState()->reset(KART_FLAG_REJECT_ROAD_TRIGGER);
  kartState()->reset(KART_FLAG_NO_SPARK_INVISIBLE_WALL);
  kartState()->reset(KART_FLAG_STH_90);
}

void KartMove::initOob() {
  clearBoost();
  kartState()->reset(KART_FLAG_STH_66);
  if (kartState()->on(KART_FLAG_IN_A_BULLET)) {
    cancelBullet(kartAccessor_60());
  }
}

void KartMove::vf2c() {
  mBoost.resetActive();
  kartState()->reset(KART_FLAG_BOOST);
  kartState()->reset(KART_FLAG_STH_52);
  _102 = 0;
  mJumpPadBoostMultiplier = 0.0f;
  kartState()->reset(KART_FLAG_JUMPPAD);
  fn_1_80AA4(this);
  mRampBoostTimer = 0;
  kartState()->reset(KART_FLAG_RAMP_BOOST);
  fn_1_80C9C(this, 4, 0, 1);
  mZipperBoostTimer = 0;
  kartState()->reset(KART_FLAG_ZIPPER_BOOST);
  mSsmtCharge = 0;
  mSsmtLeewayTimer = 0;
  mSsmtDisableAccelTimer = 0;
  mFlags &= ~4;
  mFlags &= ~0x20;
  _0ec = 0;
  _0f0 = 1.0f;
  kartState()->reset(KART_FLAG_STH_65);
  kartState()->reset(KART_FLAG_STH_64);
  fn_1_80AA4(this);
  mOffroadInvincibilityTimer = 0;
  kartState()->reset(KART_FLAG_BOOST_OFFROAD_INVINCIBILITY);
  kartState()->reset(KART_FLAG_STH_66);
  if (readOnly(accessor())->mKartState->on(KART_FLAG_CRUSHED)) {
    kartState()->field(2) &=
        ~((1u << (KART_FLAG_CRUSHED - 64)) | (1u << (KART_FLAG_CRUSHED_2 - 64)));
    kartSnd()->playSound(0x1a5, 0.0f);
    mKartScale->endCrush();
  }
  kartState()->reset(KART_FLAG_SHOCKED);
  kartSnd()->playSound(0x116, 0.0f);
  mShockTimer = 0;
  mKartScale->endShrink(false);
  mShockSpeedMultiplier = 1.0f;
  kartState()->reset(79);
  {
    u8 pid = getPlayerIdx();
    vf_8079870c__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->entries[pid]);
  }
  mMegaTimer = 0;
  kartPhysicsEngine()->resizeAABB(1.0f);
  if (!mMegaEndScale) {
    mKartScale->endShrink(true);
    mMegaEndScale = true;
  }
  _17c = 1.0f;
  mKartScale->reset();
  if (readOnly(accessor())->mKartState->on(63)) {
    kartState()->reset(63);
    KartObjectProxy_stopStarAnm(this);
  }
  mHalfPipe->end(false);
  kartMove()->clearRejectRoadFlags();
  if (kartState()->on(38)) {
    mJump->end();
  }
  clearDrift();
  if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
    kartState()->reset(KART_FLAG_STH_92);
    _18e = 0;
    u8 idx = getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
  }
  kartState()->reset(57);
  EGG::Vector3f one(1.0f, 1.0f, 1.0f);
  PlayerPointers_resetInertia(this, &one);
  fn_1_80C9C(this, 9, 1, 0);
}

void KartMove::empty737D0() {}
} // namespace Kart

extern "C" {


void PlayerSub10_updateStickyRoad(Kart::KartMoveW1* self) {
  const Kart::KartState* st = Kart::readOnly(self->accessor())->mKartState;
  if (st->field(1) & (1u << (Kart::KART_FLAG_OVER_ZIPPER % 32))) {
    self->kartState()->reset(Kart::KART_FLAG_STICKY_ROAD);
    return;
  }
  if (!(((st->field(0) & (1u << (Kart::KART_FLAG_STICKY_ROAD % 32))) ||
         (*(u32*)((u8*)self->kartCollide() + 0x2c) & 0x800) != 0) &&
        __fabsf(self->mSpeed) > 20.0f) &&
      !(self->kartState()->field(2) & (1u << (Kart::KART_FLAG_IN_A_BULLET % 32)))) {
    return;
  }

  EGG::Vector3f pos = self->kartDynamics()->pos;
  Kart::KartDynamics* dyn = self->kartDynamics();
  EGG::Vector3f vel;
  vel.x = dyn->movingRoadVel.x + self->mSpeed * self->mIntVelDir.x;
  vel.y = dyn->movingRoadVel.y + self->mSpeed * self->mIntVelDir.y;
  vel.z = dyn->movingRoadVel.z + self->mSpeed * self->mIntVelDir.z;
  const EGG::Matrix34f& pose = self->getPose();
  EGG::Vector3f yAxis;
  f32 x, y, z;
  x = pose.mtx[0][1];
  y = pose.mtx[1][1];
  z = pose.mtx[2][1];
  yAxis.x = x;
  yAxis.y = y;
  yAxis.z = z;
  f32 radius = lbl_1_data_2F20;

  Field::ColInfo colInfo;
  u32 kclFlags = 0;
  const EGG::Vector3f* normal;
  bool found = false;
  for (u32 i = 0; i < 3; ++i) {
    EGG::Vector3f newPos;
    newPos.x = pos.x + vel.x;
    newPos.y = pos.y + vel.y;
    newPos.z = pos.z + vel.z;
    if (Field::CourseModel::spInstance->checkSphereFull(newPos, VEC_INFINITY, 0x00400800,
                                                        &colInfo, &kclFlags, radius, 0)) {
      normal = &colInfo.floorNrm;
      VEC3_perpInPlane(self->mIntVelDir, self->mIntVelDir, *normal, true);
      EGG::Vector3f movRoad = self->kartDynamics()->movingRoadVel;
      RKGeom::rejUnit(movRoad, movRoad, *normal);
      self->kartDynamics()->movingRoadVel = movRoad;
      EGG::Vector3f movWater = self->kartDynamics()->movingWaterVel;
      RKGeom::rejUnit(movWater, movWater, *normal);
      self->kartDynamics()->movingWaterVel = movWater;
      if (self->kartState()->field(2) & (1u << (Kart::KART_FLAG_MOVING_WATER_STICKY_ROAD % 32))) {
        self->mSmoothedUp = self->mUp = *normal;
      }
      found = true;
      break;
    }
    vel.x *= 0.5f;
    vel.y *= 0.5f;
    vel.z *= 0.5f;
    pos.x += -radius * yAxis.x;
    pos.y += -radius * yAxis.y;
    pos.z += -radius * yAxis.z;
  }
  if (!found) {
    self->kartState()->reset(Kart::KART_FLAG_STICKY_ROAD);
  }
}

} // extern "C"

namespace Kart {


bool KartMove::calcZipperCollision(f32 radius, f32 scale, EGG::Vector3f& pos,
                                   EGG::Vector3f& upLocal, const EGG::Vector3f& prevPos,
                                   Field::ColInfo* colInfo, u32* maskOut, u32 flags) {
  pos = kartDynamics()->pos;
  kartDynamics()->mainRot.rotateVector(RKSystem_ey, upLocal);
  f32 s = -scale * mScale.y;
  pos.x += s * upLocal.x;
  pos.y += s * upLocal.y;
  pos.z += s * upLocal.z;
  return Field::CourseModel::spInstance->checkSphereFullPush(pos, prevPos, flags, colInfo, maskOut,
                                                             radius, 0);
}
} // namespace Kart

extern "C" {


void PlayerSub10_setInitialPhysicsValues(Kart::KartMove* self_, const EGG::Vector3f& position,
                                         const EGG::Vector3f& angles) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  EGG::Vector3f rad = angles;
  rad.x = 0.017453292f * angles.x;
  rad.y = 0.017453292f * angles.y;
  rad.z = 0.017453292f * angles.z;
  EGG::Quatf rot;
  rot.setRPY(rad);

  f32 radius = 100.0f;
  Field::ColInfo colInfo;
  u32 kclFlags = 0;
  EGG::Vector3f newPos = position;
  if (Field::CourseModel::spInstance->checkSphereFullPush(newPos, VEC_INFINITY, 0xffffffff,
                                                          &colInfo, &kclFlags, radius, 0) &&
      (kclFlags & 0x20e80fff) != 0) {
    f32 ox = newPos.x + colInfo.tangentOff.x;
    f32 oy = newPos.y + colInfo.tangentOff.y;
    f32 oz = newPos.z + colInfo.tangentOff.z;
    newPos.x = ox + (-radius) * colInfo.floorNrm.x;
    newPos.y = oy + (-radius) * colInfo.floorNrm.y;
    newPos.z = oz + (-radius) * colInfo.floorNrm.z;
    f32 yOff = self->bsp()->initialYpos;
    newPos.x += yOff * colInfo.floorNrm.x;
    newPos.y += yOff * colInfo.floorNrm.y;
    newPos.z += yOff * colInfo.floorNrm.z;
  }

  self->setPos(newPos);
  setRot__Q24Kart15KartObjectProxyFQ23EGG5Quatf(self, rot);
  self->kartPhysicsEngine()->initPhysicsValues();

  Kart::KartPhysics* phys = self->kartPhysics();
  phys->pos = phys->mpDynamics->pos;
  phys->speed = phys->mpDynamics->speed;

  EGG::Vector3f bodyUp;
  KartObjectProxy_getBodyMatCol1_80590C6C(self, &bodyUp);
  EGG::Vector3f bodyFront;
  PlayerPointers_getBodyFront(self, &bodyFront);
  self->mSmoothedForward = self->mDir = self->mLandingDir = bodyFront;
  self->mUp = bodyUp;
  self->kartPhysics()->mpDynamics->up = self->mUp;

  for (s32 i = 0; i < (s32)self->getSuspCount(); ++i) {
    tire0_set_initial_physics_values(self->kartSus(i));
  }
  fn_1_27799C(self->kartAccessor_50());
}

void PlayerSub10_doRespawn(Kart::KartMoveW1* self) {
  System::MapdataJugemPoint* jp = Raceinfo_getJGPTHolder(System::RaceManager::spInstance, self->getPlayerIdx());
  EGG::Vector3f pos;
  Holder_JGPT_getPosition(jp, &pos, self->getPlayerIdx());
  const System::MapdataJugemPoint::SData* jd =
      *(const System::MapdataJugemPoint::SData* const*)jp;
  f32 rz = jd->rotation.z;
  f32 ry = jd->rotation.y;
  f32 rx = jd->rotation.x;
  EGG::Vector3f rot;
  rot.x = rx;
  rot.y = ry;
  rot.z = rz;
  EGG::Vector3f origPos = pos;

  fn_1_19C04C(sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()], &pos);
  pos.y += lbl_1_data_2FE8;
  rot.z = 0.0f;
  rot.x = 0.0f;
  PlayerSub10_setInitialPhysicsValues(self, pos, rot);
  fn_1_80A74(self);
  clearItemPlayerW9(self->getPlayerIdx());
  checkMissionFloorVariantW3(self, origPos);
  void* mgr = lbl_1_bss_51D8;
  JugemManager_doEnableRespawnAction(mgr, self->getPlayerIdx(), jp);
  self->kartState()->reset(Kart::KART_FLAG_TRIGGER_RESPAWN);
  self->kartState()->set(77);
  setEffRespawnFlagW10(self->getPlayerIdx());
  if (lbl_1_bss_7068 != 0) {
    ((Bss7068Stub*)lbl_1_bss_7068)->setRespawnFlag(self->getPlayerIdx());
  }
  if (spInstance__Q26Battle11CoinManager != 0) {
    ((CoinMgrStub*)spInstance__Q26Battle11CoinManager)->setRespawnFlag(self->getPlayerIdx());
  }
  onOutOfBounds__Q25Enemy2AIFRCQ26System17MapdataJugemPoint(self->kartEnemy(), jp);
  u8 itemPt = ((const u8*)jp)[0x29];
  if (System::CourseMap::instance()->getItemPoint(itemPt) != 0) {
    initItemPointW9(self->getPlayerIdx(), itemPt);
  }
  s16 snd = *(const s16*)((const u8*)jp + 0x2c);
  if (snd > 0) {
    fn_1_1F8790(self->kartSnd(), snd - 1);
  }
}

void fn_1_74294(Kart::KartMove* self, const EGG::Vector3f& pos) {
  checkMissionFloorVariantW3(self, pos);
}

void fn_1_74388(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  u8 pid = self->getPlayerIdx();
  if (self->isLocal() && self->kartState()->on(130)) {
    pid = (u8)KartObjectProxy_getScreenIdx(self);
  }
  if (self->kartState()->on(131)) {
    pid = 0;
  }
  System::MapdataMissionPoint* mp = System::CourseMap::instance()->getMissionPoint(pid);
  const System::MapdataMissionPoint::SData* dataPos =
      *(const System::MapdataMissionPoint::SData* const*)mp;
  f32 pz = dataPos->position.z;
  f32 py = dataPos->position.y;
  f32 px = dataPos->position.x;
  EGG::Vector3f pos;
  pos.x = px;
  pos.y = py;
  pos.z = pz;
  const System::MapdataMissionPoint::SData* dataRot =
      *(const System::MapdataMissionPoint::SData* const*)mp;
  f32 rz = dataRot->rotation.z;
  f32 ry = dataRot->rotation.y;
  f32 rx = dataRot->rotation.x;
  EGG::Vector3f rot;
  rot.x = rx;
  rot.y = ry;
  rot.z = rz;
  PlayerSub10_setInitialPhysicsValues(self, pos, rot);
  fn_1_80A74(self);
  u8 pid2 = self->getPlayerIdx();
  clear__Q24Item10ItemPlayerFb(&spInstance__Q24Item11ItemManager->entries[pid2], 0);
  const EGG::Vector3f& curPos = self->getPos();
  checkMissionFloorVariantW3(self->kartMove(), curPos);
  self->kartState()->set(137);
}
} // extern "C"

namespace Kart {


void KartMove::tail74388A() {
  fn_1_74388(this);
}

void KartMove::tail74388B() {
  fn_1_74388(this);
}

void KartMove::resetInitialPhysics(const EGG::Vector3f& pos, const EGG::Vector3f& rot) {
  PlayerSub10_setInitialPhysicsValues(this, pos, rot);
  fn_1_80A74(this);
  u8 pid = getPlayerIdx();
  clear__Q24Item10ItemPlayerFb(&spInstance__Q24Item11ItemManager->entries[pid], 0);
}

void KartMove::enterCannon() {
  init(true, true);
  PlayerSub14_endCurDamage(kartAction(), 1);
  kartPhysics()->resetPendingOrientations();
  clearBoost();
  fn_1_80AD8(this);
  fn_1_80AF0(this);
  kartDynamics()->reset();
  if (readOnly(accessor())->mKartState->on(KART_FLAG_STH_92)) {
    kartState()->reset(KART_FLAG_STH_92);
    _18e = 0;
    u8 idx = getPlayerIdx();
    ((u8*)sInstance__Q27Effects3Mgr->entries[idx])[0x10d] = 1;
  }
  clearDrift();
  kartState()->reset(KART_FLAG_STH_93);
  KartObjectProxy_setLightObjIdx(this, 0);
  kartState()->reset(KART_FLAG_AUTO_DRIFT);
  kartState()->set(KART_FLAG_IN_CANNON);
  kartState()->set(KART_FLAG_SKIP_WHEEL_CALC);
  kartState()->reset(KART_FLAG_CANNON_START);
  mCannonLength = 0.0f;

  EGG::Vector3f cannonPos;
  EGG::Vector3f cannonDir;
  PlayerPointers_getCannonPosAndDir(this, &cannonPos, &cannonDir);
  _1e4 = 0.0f;
  mCannonEntryPos = getPos();
  mCannonDir.x = cannonPos.x - mCannonEntryPos.x;
  mCannonDir.y = cannonPos.y - mCannonEntryPos.y;
  mCannonDir.z = cannonPos.z - mCannonEntryPos.z;
  mCannonLength = mCannonDir.normalise();
  mCannonDir.normalise();
  mDir = mCannonDir;
  mIntVelDir = mCannonDir;
  VEC3_perpInPlane(mCannonOrthog, RKSystem_ey, mCannonDir, true);
  mCannonProgress.setZero();

  fn_1_1F8D9C(kartSnd());
  CharacterActor_playCharacterSoundConditional(kartModel()->_0c, 0xc);
  fn_1_80068(this, 0x20, 1, 1.0f);
  fn_1_80C90(this, 0, 0, 1);
  if (readOnly(accessor())->mKartState->on(KART_FLAG_ONLINE_LOCAL)) {
    s32 sendId = 0xd;
    switch (kartState()->cannonPointId()) {
    case 0:
      sendId = 2;
      break;
    case 1:
      sendId = 3;
      break;
    case 2:
      sendId = 4;
      break;
    }
    if (sendId != 0xd) {
      fn_1_81440(this, sendId);
    }
  }
}
} // namespace Kart

extern "C" {


void PlayerSub10_updateCannon(Kart::KartMoveW1* self) {
  retainAcosDiagnostics();
  EGG::Vector3f cannonPos;
  EGG::Vector3f cannonDir;
  PlayerPointers_getCannonPosAndDir(self, &cannonPos, &cannonDir);

  EGG::Vector3f forward = cannonPos;
  forward.x -= self->mCannonEntryPos.x;
  forward.y -= self->mCannonEntryPos.y;
  forward.z -= self->mCannonEntryPos.z;
  forward.x -= self->mCannonProgress.x;
  forward.y -= self->mCannonProgress.y;
  forward.z -= self->mCannonProgress.z;
  EGG::Vector3f forwardXZ = forward;
  f32 forwardLen = forward.normalise();
  forwardXZ.y = 0.0f;
  forwardXZ.normalise();

  EGG::Vector3f dirXZ = self->mCannonDir;
  dirXZ.y = 0.0f;
  dirXZ.normalise();

  self->mSpeedRatioCapped = 1.0f;
  self->mSpeedRatio = 1.5f;

  EGG::Matrix34f cannonMat;
  fn_1_9E400(&cannonMat, &forward, &EGG::Vector3f::ey);
  {
    f32 z = cannonMat.mtx[2][0] * RKSystem_ey.x + cannonMat.mtx[2][1] * RKSystem_ey.y +
            cannonMat.mtx[2][2] * RKSystem_ey.z;
    f32 y = cannonMat.mtx[1][0] * RKSystem_ey.x + cannonMat.mtx[1][1] * RKSystem_ey.y +
            cannonMat.mtx[1][2] * RKSystem_ey.z;
    f32 x = cannonMat.mtx[0][0] * RKSystem_ey.x + cannonMat.mtx[0][1] * RKSystem_ey.y +
            cannonMat.mtx[0][2] * RKSystem_ey.z;
    self->mSmoothedUp.z = z;
    self->mSmoothedUp.y = y;
    self->mUp.y = y;
    self->mSmoothedUp.x = x;
    self->mUp.x = x;
    self->mUp.z = z;
  }

  if (forwardLen < 30.0f || forwardXZ.dot(dirXZ) <= 0.0f) {
    self->exitCannon();
    return;
  }

  Kart::multVector33To(self->mSmoothedForward, cannonMat, lbl_802A4148);
  const System::MapdataCannonPoint* cp =
      System::CourseMap::instance()->getCannonPoint(self->kartState()->cannonPointId());
  const System::MapdataCannonPoint::SData* data = *(const System::MapdataCannonPoint::SData* const*)cp;
  s16 idx = (s16)data->shootEffect;
  const Kart::CannonParamsData* params = &reinterpret_cast<const Kart::CannonParamsData*>(lbl_1_data_3118)[idx];
  if (idx <= 0) {
    params = reinterpret_cast<const Kart::CannonParamsData*>(lbl_1_data_3118);
  }

  self->mSpeed = self->mBaseSpeed;
  f32 newSpeed = params->speed;
  if (forwardLen < params->decelThreshold) {
    f32 factor = forwardLen / params->decelThreshold;
    if (0.0f > factor) {
      factor = 0.0f;
    }
    f32 endSpd = params->endSpeed > 0.0f ? params->endSpeed : self->mBaseSpeed;
    newSpeed = endSpd + factor * (params->speed - endSpd);
    if (params->endSpeed > 0.0f && newSpeed < self->mSpeed) {
      self->mSpeed = newSpeed;
    }
  }

  self->mCannonProgress.x += newSpeed * self->mCannonDir.x;
  self->mCannonProgress.y += newSpeed * self->mCannonDir.y;
  self->mCannonProgress.z += newSpeed * self->mCannonDir.z;

  EGG::Vector3f arcOffset;
  arcOffset.z = 0.0f;
  arcOffset.y = 0.0f;
  arcOffset.x = 0.0f;
  if (params->height > 0.0f) {
    f32 deg = 180.0f * (1.0f - forwardLen / self->mCannonLength);
    f32 s = nw4r::math::SinFIdx((256.0f / 360.0f) * deg);
    f32 h = params->height * s;
    arcOffset.x = h * self->mCannonOrthog.x;
    arcOffset.y = h * self->mCannonOrthog.y;
    arcOffset.z = h * self->mCannonOrthog.z;
  }

  EGG::Vector3f finalPos;
  finalPos.x = self->mCannonEntryPos.x + self->mCannonProgress.x;
  finalPos.y = self->mCannonEntryPos.y + self->mCannonProgress.y;
  finalPos.z = self->mCannonEntryPos.z + self->mCannonProgress.z;
  finalPos.x += arcOffset.x;
  finalPos.y += arcOffset.y;
  finalPos.z += arcOffset.z;
  self->kartDynamics()->pos = finalPos;
  self->mDir = self->mCannonDir;
  self->mIntVelDir = self->mCannonDir;
  self->calcRotCannon(forward, 0.3f);
  self->kartDynamics()->externalVel = lbl_802A4100;
}
} // extern "C"

namespace Kart {


void KartMove::exitCannon() {
  if (!readOnly(accessor())->mKartState->on(KART_FLAG_IN_CANNON)) {
    return;
  }
  kartState()->reset(KART_FLAG_IN_CANNON);
  kartState()->reset(KART_FLAG_SKIP_WHEEL_CALC);
  kartState()->set(KART_FLAG_AFTER_CANNON);
  EGG::Vector3f vel = mulScalarVec(mSpeed, mCannonDir);
  kartDynamics()->internalVel = vel;
  fn_1_80C9C(this, 0, 0, 1);
  KartObjectProxy_stopCloseCamera(this);
}
} // namespace Kart

extern "C" {


void PlayerPointers_getCannonPosAndDir(Kart::KartObjectProxy* self, EGG::Vector3f* posOut,
                                       EGG::Vector3f* dirOut) {
  const System::MapdataCannonPoint* cp =
      System::CourseMap::instance()->getCannonPoint(self->kartState()->cannonPointId());
  const System::MapdataCannonPoint::SData* cd =
      *(const System::MapdataCannonPoint::SData* const*)cp;
  f32 pz = cd->position.z;
  f32 py = cd->position.y;
  f32 px = cd->position.x;
  posOut->x = px;
  posOut->y = py;
  posOut->z = pz;
  const System::MapdataCannonPoint::SData* cd2 =
      *(const System::MapdataCannonPoint::SData* const*)cp;
  f32 rz = cd2->rotation.z;
  f32 ry = cd2->rotation.y;
  f32 rx = cd2->rotation.x;
  dirOut->x = rx;
  dirOut->y = ry;
  dirOut->z = rz;

  EGG::Vector3f rad;
  rad.x = 0.017453292f * rx;
  rad.y = 0.017453292f * ry;
  rad.z = 0.017453292f * rz;
  EGG::Matrix34f mat;
  mat.makeR(rad);
  *dirOut = lbl_802A4148;
  f32 vx = dirOut->x;
  f32 vy = dirOut->y;
  f32 vz = dirOut->z;
  f32 dz = mat.mtx[2][0] * vx + mat.mtx[2][1] * vy + mat.mtx[2][2] * vz;
  f32 dy = mat.mtx[1][0] * vx + mat.mtx[1][1] * vy + mat.mtx[1][2] * vz;
  f32 dx = mat.mtx[0][0] * vx + mat.mtx[0][1] * vy + mat.mtx[0][2] * vz;
  dirOut->z = dz;
  dirOut->y = dy;
  dirOut->x = dx;

  EGG::Vector3f right = RKSystem_ey.cross(*dirOut);

  const EGG::Vector3f& curPos = self->getPos();
  EGG::Vector3f diff = curPos - *posOut;
  diff.y = 0.0f;
  f32 dot = right.dot(diff);
  EGG::Vector3f scaled = Vec3_fromScale(right, dot);
  posOut->x += scaled.x;
  posOut->y += scaled.y;
  posOut->z += scaled.z;
}
} // extern "C"

namespace Kart {


void KartMove::calcRotCannon(const EGG::Vector3f& forward, f32 rate) {
  KartDynamics* dyn = kartDynamics();
  EGG::Vector3f targetDir = forward;
  targetDir.normalise();
  EGG::Vector3f currForward;
  PlayerPointers_getBodyFront(this, &currForward);
  EGG::Vector3f smoothForward = currForward + lerpDiffRC(currForward, targetDir, rate);
  currForward.normalise();
  smoothForward.normalise();

  EGG::Quatf q2;
  EGG::Quatf q1;
  q1.makeVectorRotation(currForward, smoothForward);
  EGG::Quatf::quatMul(q2, q1, dyn->fullRot);
  q2.normalise();

  EGG::Vector3f sUp = mSmoothedUp;
  EGG::Vector3f upVec;
  q2.rotateVector(RKSystem_ey, upVec);

  EGG::Quatf q2Copy;
  *(QuatCopyLayout*)&q2Copy = *(const QuatCopyLayout*)&q2;
  EGG::Quatf q3;
  q3.makeVectorRotation(upVec, sUp);
  EGG::Quatf q4;
  EGG::Quatf::quatMul(q4, q3, q2Copy);
  q2Copy.slerpTo(q4, rate, q2);

  assignQuatPair(dyn->fullRot, dyn->mainRot, q2);
}
} // namespace Kart

extern "C" {


void PlayerSub10_activateBullet(Kart::KartMoveW1* self, s32 arg) {
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  self->mHardSpeedLimit = lbl_1_data_2E28;
  self->mHitboxScale = self->kartStats()->megaScale;
  self->vf2c();
  Kart::KartDynamics* dyn = self->kartDynamics();
  Kart::KartMoveW1* mv = (Kart::KartMoveW1*)self->kartMove();
  dyn->mainRot.rotateVector(lbl_802A4148, mv->mDir);
  self->kartDynamics()->externalVel = lbl_802A4100;
  self->kartDynamics()->movingRoadVel = lbl_802A4100;
  self->kartDynamics()->movingWaterVel = lbl_802A4100;
  self->kartPhysics()->resetPendingOrientations();
  self->mOutsideDriftBonus = 0.0f;
  self->_15c = 0.0f;
  self->mWeightedTurn = 0.0f;
  ov->mRawTurn = 0.0f;
  ov->mDivingRot = 0.0f;
  ov->mBulletUpInterp = 0.3f;
  ov->mBulletUp = self->mSmoothedUp;
  KartKiller_activate(self->kartAccessor_60(), arg);
  self->_180 = 1.5f;
}
} // extern "C"

namespace Kart {


void KartMove::callAccessor60_8B890() {
  KartKiller_update(kartAccessor_60());
}

void KartMove::tryCancelBullet() {
  if (kartState()->on(KART_FLAG_IN_A_BULLET)) {
    cancelBullet(kartAccessor_60());
  }
}

void KartMove::clearRejectRoadFlags() {
  kartState()->reset(KART_FLAG_REJECT_ROAD_TRIGGER);
  kartState()->reset(KART_FLAG_NO_SPARK_INVISIBLE_WALL);
  kartState()->reset(KART_FLAG_STH_90);
}
} // namespace Kart

extern "C" {


Kart::KartReject* fn_1_756EC(Kart::KartReject* self) {
  __ct__Q24Kart15KartObjectProxyFv(self);
  *(void**)((u8*)self + 0xc) = __vt__Q24Kart10KartReject;
  *(f32*)((u8*)self + 0x10) = 0.0f;
  return self;
}
} // extern "C"

namespace Kart {


// === KartReject ===

void KartReject::reset() {
  mRejectSign = 0.0f;
}

void KartReject::calc() {
  const KartStateBits* st = stBits(kartState());
  if (st->on(KART_FLAG_HIT_ITEM_OR_OBJ)) {
    return;
  }
  if (st->on(91)) {
    return;
  }
  if (st->on(KART_FLAG_REJECT_ROAD_TRIGGER)) {
    EGG::Vector3f down = VEC3_fromNeg(RKSystem_ey);
    VEC3_perpInPlane(down, down, ((KartMoveW1*)kartMove())->mUp, true);
    f32 rad = calcVecAngleRad(down, ((KartMoveW1*)kartMove())->mLastDir);
    f32 deg = 57.29578f * rad;
    f32 minAngle = lbl_1_data_2E30;
    f32 factor = 1.0f;
    if (((KartMoveW1*)kartMove())->mUp.dot(RKSystem_ey) < -0.7f) {
      minAngle *= 0.5f;
      factor *= 2.0f;
    }
    if (deg > minAngle) {
      f32 curDeg = deg;
      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0xf) {
        curDeg = deg;
      }
      const f32* rp = &lbl_1_data_2E30;
      f32 d = rp[3] * (curDeg - lbl_1_data_2E30);
      f32 v = rp[2] + d * ((KartMoveW1*)kartMove())->mSpeedRatio;
      v *= factor;
      f32 yRot = 0.017453292f * v;
      yRot *= mRejectSign;
      EGG::Quatf q;
      q.setRPY(0.0f, yRot, 0.0f);
      const EGG::Quatf& mr = kartDynamics()->mainRot;
      EGG::Quatf newRot;
      newRot.set(
          mr.w * q.w - mr.x * q.x - mr.y * q.y - mr.z * q.z,
          mr.x * q.w + mr.w * q.x + mr.y * q.z - mr.z * q.y,
          mr.y * q.w + mr.w * q.y + mr.z * q.x - mr.x * q.z,
          mr.z * q.w + mr.w * q.z + mr.x * q.y - mr.y * q.x);
      newRot.normalise();
      kartDynamics()->angVel0 = lbl_802A4100;
      KartDynamics* dyn = kartDynamics();
      dyn->mainRot = dyn->fullRot = newRot;
    }
    kartState()->reset(KART_FLAG_AUTO_DRIFT);
    bool didReject = fn_1_75D08(this);
    if (!kartState()->on(KART_FLAG_NO_SPARK_INVISIBLE_WALL) && !didReject) {
      KartMove* mv = kartMove();
      mv->kartState()->reset(KART_FLAG_REJECT_ROAD_TRIGGER);
      mv->kartState()->reset(KART_FLAG_NO_SPARK_INVISIBLE_WALL);
      mv->kartState()->reset(KART_FLAG_STH_90);
    }
    return;
  }

  if (st->on(59) && (st->f[1] & 0x1600) == 0) {
    EGG::Vector3f lastDir = ((KartMoveW1*)kartMove())->mLastDir;
    EGG::Vector3f upXZ = ((KartMoveW1*)kartMove())->mUp;
    upXZ.y = 0.0f;
    if (EGG::Math<f32>::sqrt(upXZ.x * upXZ.x + upXZ.y * upXZ.y + upXZ.z * upXZ.z) > 0.0f &&
        getVehicleSpeed() > 0.0f) {
      upXZ.normalise();
      VEC3_perpInPlane(lastDir, lastDir, upXZ, true);
      if (lastDir.y > 0.0f) {
        calcVecAngleRad(RKSystem_ey, lastDir);
        EGG::Vector3f upCross = RKSystem_ey.cross(lastDir);
        mRejectSign = upCross.dot(((KartMoveW1*)kartMove())->mUp) > 0.0f ? 1.0f : -1.0f;
        kartState()->reset(KART_FLAG_AUTO_DRIFT);
        kartState()->set(KART_FLAG_REJECT_ROAD_TRIGGER);
        _14 = 0;
      }
    }
  }
}
} // namespace Kart

extern "C" {


bool fn_1_75D08(Kart::KartReject* self) {
  Field::ColInfo colInfo;
  u32 mask = 0;
  f32 radius = lbl_1_data_2F24;
  f32 posOffset = radius;
  bool result = false;

  self->kartState()->reset(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL);
  self->kartState()->reset(Kart::KART_FLAG_STH_90);

  EGG::Vector3f lowerPos;
  EGG::Vector3f upVec;
  EGG::Vector3f bodyUp;
  KartObjectProxy_getBodyMatCol1_80590C6C(self, &bodyUp);
  const EGG::Vector3f& curP = self->getPos();
  EGG::Vector3f upperPos;
  upperPos.x = curP.x + 100.0f * bodyUp.x;
  upperPos.y = curP.y + 100.0f * bodyUp.y;
  upperPos.z = curP.z + 100.0f * bodyUp.z;

  for (u32 i = 0; i < 2; ++i) {
    Kart::KartMoveW1* mv = (Kart::KartMoveW1*)self->kartMove();
    const EGG::Vector3f& dynPos = mv->kartDynamics()->pos;
    lowerPos.x = dynPos.x;
    lowerPos.y = dynPos.y;
    lowerPos.z = dynPos.z;
    mv->kartDynamics()->mainRot.rotateVector(RKSystem_ey, upVec);
    f32 s = (-posOffset) * mv->mScale.y;
    lowerPos.x += s * upVec.x;
    lowerPos.y += s * upVec.y;
    lowerPos.z += s * upVec.z;

    if (Field::CourseModel::spInstance->checkSphereFullPush(lowerPos, upperPos, 0xb0e82dff,
                                                            &colInfo, &mask, radius, 0)) {
      EGG::Vector3f tangentOff = lbl_802A4100;
      bool hit = false;
      if ((Field::lookupCollisionEntry(&mask, 0x80002000) &&
           ((Field::closestCollisionEntry->attribute >> 5) & 7) <= 1) ||
          Field::lookupCollisionEntry(&mask, 0x10000000)) {
        tangentOff = colInfo.wallNrm;
        self->kartState()->set(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL);
        hit = true;
      } else if (Field::lookupCollisionEntry(&mask, 0x20e80dff) &&
                 (Field::closestCollisionEntry->attribute & 0x4000) != 0) {
        tangentOff = colInfo.floorNrm;
        hit = true;
      }

      if (hit) {
        Kart::KartMoveW1* mv2 = (Kart::KartMoveW1*)self->kartMove();
        Kart::blendUp(mv2->mUp, tangentOff, 1.0f);
        Kart::KartMoveW1* mv2a = (Kart::KartMoveW1*)self->kartMove();
        Kart::KartMoveW1* mv2b = (Kart::KartMoveW1*)self->kartMove();
        mv2b->mSmoothedUp = mv2a->mUp;

        EGG::Vector3f extVel = self->kartDynamics()->externalVel;
        bool isSteep = tangentOff.dot(RKSystem_ey) < -0.17f;
        if (isSteep || extVel.y < 0.0f ||
            self->kartState()->on(Kart::KART_FLAG_NO_SPARK_INVISIBLE_WALL)) {
          EGG::Vector3f tOff = colInfo.tangentOff;
          EGG::Vector3f targetPos;
          Kart::wallContactPosition(targetPos, lowerPos, tOff, tangentOff, -radius);

          EGG::Vector3f newPos = self->kartDynamics()->pos;
          newPos = targetPos;
          f32 scaleY = self->getScale().y;
          f32 initY = self->bsp()->initialYpos;
          f32 yOff = initY * scaleY;
          newPos.x += yOff * tangentOff.x;
          newPos.y += yOff * tangentOff.y;
          newPos.z += yOff * tangentOff.z;
          newPos.y += ((Kart::KartMoveW1*)self->kartMove())->mHopPosY;

          EGG::Vector3f curPos = self->kartDynamics()->pos;
          f32 spdScalar = (f32)((f64)(0.01f * __fabsf(self->getVehicleSpeed())) - 0.3);
          if (isSteep) {
            spdScalar = 1.0f;
          }
          if (0.0f > spdScalar) {
            spdScalar = 0.0f;
          } else if (1.0f < spdScalar) {
            spdScalar = 1.0f;
          }
          Kart::lerpVec3InPlace(curPos, newPos, spdScalar);
          self->kartDynamics()->pos = curPos;
        }

        EGG::Vector3f newDir;
        Kart::KartMoveW1* mv3a = (Kart::KartMoveW1*)self->kartMove();
        Kart::KartMoveW1* mv3b = (Kart::KartMoveW1*)self->kartMove();
        VEC3_perpInPlane(newDir, mv3a->mLastDir, mv3b->mSmoothedUp, true);
        Kart::KartMoveW1* mv3c = (Kart::KartMoveW1*)self->kartMove();
        mv3c->mDir = newDir;
        ((Kart::KartMoveW1*)self->kartMove())->mIntVelDir = mv3c->mDir;
        result = true;
        self->kartState()->set(Kart::KART_FLAG_STH_90);
        break;
      }
    } else {
      if ((u8)i == 0) {
        posOffset = 0.0f;
      }
    }
  }
  return result;
}

void KartMovement_updateFromPseaVenice(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  self->kartState()->reset(53);
  if (spInstance__13MapObjManager->psea == nullptr) {
    return;
  }
  const EGG::Matrix34f& pose = self->getPose();
  f32 x = pose.mtx[0][1];
  f32 y = pose.mtx[1][1];
  f32 z = pose.mtx[2][1];
  EGG::Vector3f yAxis(x, y, z);
  yAxis.lenSq(); // the original computes this vector and never uses the result

  EGG::Vector3f minPos = self->getWheelPos(0);
  for (u8 i = 0; i < self->getWheelCount(); ++i) {
    EGG::Vector3f wp = *KartObjectProxy_getWheelSpeed(self, i);
    if (i == 0 || wp.y < minPos.y) {
      minPos = wp;
    }
  }

  f32 distBelow = -getHeightAboveWater__13MapObjManagerFf(minPos.y);
  if (getWaterKillPlaneHeight__13MapObjManagerFv() > minPos.y) {
    fn_1_63B10(self->kartCollide(), 1, nullptr, 0);
    fn_1_80B84(self);
    void* eff = sInstance__Q27Effects3Mgr->entries[self->getPlayerIdx()];
    fn_1_19B768(eff, getWaterHeight__13MapObjManagerFv());
    KartObjectProxy_updateCameraOnOOBHit(self);
  }
  if (distBelow > 0.0f) {
    f32 ratio = distBelow / 100.0f;
    self->kartState()->set(53);
    if (1.0f < ratio) {
      ratio = 1.0f;
    }
    if (!Kart::isOffroadInvincibleW1(self->kartState())) {
      f32 kclDiff = 1.0f - self->kartStats()->speedFactors[3];
      self->mKclSpeedFactor = 1.0f - kclDiff * ratio;
      if (ratio >= lbl_1_data_2E2C) {
        void* statObj = *(void**)((u8*)self->mAccessor->kartSettings + 0x34);
        if (statObj != nullptr) {
          (*(u32*)((u8*)statObj + 8))++;
        }
      }
    }
  }
}

void PlayerSub10_updateDiving(Kart::KartMoveW1* self) {
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  ov->mDivingRot *= lbl_1_data_2F88;
  Kart::KartState* st = self->kartState();
  if (!st->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    u32 f1 = st->field(1);
    if ((f1 & 0x18) == 0 && (f1 & (1u << (Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0 &&
        (f1 & (1u << (Kart::KART_FLAG_OVER_ZIPPER - 32))) == 0) {
      if (&static_cast<const Kart::KartObjectProxy*>(self)->getInput() == nullptr) {
        return;
      }

      const Kart::KartState* st2 = self->kartState();
      const Kart::KartState* st3 = Kart::readOnly(self->accessor())->mKartState;
      f32 stickY = *(f32*)((u8*)st3 + 0x8c);
      if (st2->on(38) && *(s32*)((u8*)self->mJump + 0x10) == 6) {
        stickY += 0.4f;
        if (1.0f < stickY) {
          stickY = 1.0f;
        }
      }

      u32 air = st3->airtime();
      if (air <= (u32)(s32)lbl_1_data_2D44) {
        stickY *= (f32)air / 50.0f;
      } else if (__fabsf(stickY) < 0.1f) {
        f32 target = -lbl_1_data_2F8C;
        f32 rate = lbl_1_data_2F90;
        f32 diff = target - ov->mDivingRot;
        ov->mDivingRot += rate * diff;
      }

      ov->mDivingRot += stickY * lbl_1_data_2F80;
      f32 curDiv = ov->mDivingRot;
      f32 negLimit;
      f32 limit;
      limit = lbl_1_data_2F84;
      negLimit = -limit;
      if (negLimit > curDiv) {
        ov->mDivingRot = negLimit;
      } else if (limit < curDiv) {
        ov->mDivingRot = limit;
      }

      self->kartDynamics()->angVel2 += EGG::Vector3f(ov->mDivingRot, 0.0f, 0.0f);

      if (self->kartState()->airtime() >= (u32)(s32)lbl_1_data_2D44) {
        EGG::Vector3f topRot;
        self->kartDynamics()->mainRot.rotateVector(RKSystem_ey, topRot);
        EGG::Vector3f fwdRot;
        self->kartDynamics()->mainRot.rotateVector(lbl_802A4148, fwdRot);
        f32 angle = calcAngleRadW5(getUpInline(self), topRot);
        f32 excess = 57.29578f * angle - lbl_1_data_2D48;
        if (excess > 0.0f) {
          f32 mult = excess / lbl_1_data_2D48;
          if (1.0f < mult) {
            mult = 1.0f;
          }
          if (fwdRot.y > 0.0f) {
            f32 g = (1.0f - lbl_1_data_2D50 * mult) * self->kartDynamics()->gravity;
            self->kartDynamics()->gravity = g;
          } else {
            f32 g = (1.0f + lbl_1_data_2D4C * mult) * self->kartDynamics()->gravity;
            self->kartDynamics()->gravity = g;
          }
        }
      }
    }
  }
}

void fn_1_76964(Kart::KartMoveAccess* self) {
  if (__fabsf(self->mSpeed) < 10.0f &&
      !Kart::readOnly(self->accessor())->mKartState->on(20) &&
      !Kart::readOnly(self->accessor())->mKartState->on(31) &&
      Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_ACCELERATE) &&
      Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_BRAKE)) {
    self->kartState()->set(57);
    self->kartState()->reset(7);
    self->kartState()->reset(2);
    *(f32*)((u8*)self + 0x224) = 10.0f;
  } else {
    self->kartState()->reset(57);
  }
}
} // extern "C"

namespace Kart {


void KartMove::applyForce(f32 force, const EGG::Vector3f& hitDir, bool stop) {
  if (mBumpTimer > 0) {
    return;
  }
  EGG::Vector3f dir;
  VEC3_perpInPlane(dir, hitDir, kartMove()->mUp, true);
  EGG::Vector3f f = mulScalarVec(force, dir);
  kartDynamics()->addForce(f);
  fn_1_61024(kartCollide());
  mBumpTimer = lbl_1_data_2D9A;
  if (stop) {
    mSpeed = 0.0f;
  }
}
} // namespace Kart

extern "C" {


void fn_1_76ADC(Kart::KartMove* self_) {
  Kart::KartMoveW1* self = (Kart::KartMoveW1*)self_;
  Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
  f32 rate = 0.3f;
  if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance,
                                                                 System::RACE)) {
    Kart::KartState* st = self->kartState();
    u32 f1 = st->field(1);
    if ((f1 & 0x02040000) == 0) {
      if (__fabsf(self->_028) < 5.0f &&
          (st->field(0) & (1u << Kart::KART_FLAG_TOUCHING_GROUND)) != 0 &&
          (st->field(0) & 3) != 0 &&
          (f1 & (1u << (Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0 &&
          (st->field(0) & 0x60) != 0) {
        ov->mSpeed224 = 5.0f * ((st->field(0) & 1) ? 1.0f : -1.0f);
      } else {
        ov->mSpeed224 = self->_028;
      }
    }
  } else {
    if (!self->kartState()->on(104)) {
      ov->mSpeed224 = 0.0f;
      rate = 0.7f;
    }
  }
  ov->mSpeed220 += rate * (ov->mSpeed224 - ov->mSpeed220);
}

void PlayerSub10_updateSlipstream(Kart::KartMoveAccess* self) {
  u32 bitIdx = __cntlzw((u32)System::RaceManager::spInstance->movingMask.currentBit);
  u32 myId0 = self->getPlayerIdx();
  if (myId0 == bitIdx && !self->isGhost() &&
      (*(u32*)((u8*)Kart::KartObjectManager::spInstance + 0x28) & 2) == 0 &&
      (self->kartState()->field(2) &
       ((1u << (Kart::KART_FLAG_IN_A_BULLET - 64)) | (1u << (Kart::KART_FLAG_STH_65 - 64)))) == 0) {
    Kart::KartObjectProxy* other;
    bool found = false;
    if (!self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ) &&
        self->getSpeedRatioCapped() >= lbl_1_data_2FA0) {
      for (u8 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); ++i) {
        other = Kart::KartObjectManager::spInstance->getObject(i);
        if (other->getPlayerIdx() == self->getPlayerIdx()) {
          continue;
        }
        if (other->isGhost()) {
          continue;
        }
        if (!(other->getSpeedRatioCapped() >= lbl_1_data_2FA0)) {
          continue;
        }
        const EGG::Vector3f& otherPos = other->getPos();
        const EGG::Vector3f& otherDir = other->kartMove()->dir();
        f32 negDist = -lbl_1_data_2FA4;
        EGG::Vector3f hitPos;
        EGG::Vector3f backPos;
        backPos.x = otherPos.x + negDist * otherDir.x;
        backPos.y = otherPos.y + negDist * otherDir.y;
        backPos.z = otherPos.z + negDist * otherDir.z;
        const EGG::Vector3f& myPos = self->getPos();
        f32 radius = KartObjectProxy_getTriggersCollisionRadius(self);
        f32 hitT;
        if (fn_1_60E80(&hitPos, &hitT, &myPos, &backPos, radius, lbl_1_data_2FA4)) {
          const EGG::Vector3f& myP = self->getPos();
          const EGG::Vector3f& othP = other->getPos();
          EGG::Vector3f diff;
          diff.x = othP.x - myP.x;
          diff.y = othP.y - myP.y;
          diff.z = othP.z - myP.z;
          f32 dist = EGG::Math<f32>::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
          f32 cosThresh = !PlayerPointers_isBike(other) ? lbl_1_data_2FA8 : lbl_1_data_2FAC;
          const EGG::Vector3f& oDir = other->kartMove()->dir();
          f32 dot = oDir.x * diff.x + oDir.y * diff.y + oDir.z * diff.z;
          if (dot > dist * cosThresh) {
            found = true;
            break;
          }
        }
      }
    }
    if (found) {
      self->kartState()->set(Kart::KART_FLAG_STH_64);
    } else {
      self->_0ec = 0;
      self->kartState()->reset(Kart::KART_FLAG_STH_64);
      self->_0f0 = 1.0f;
    }
  } else if (self->kartState()->on(Kart::KART_FLAG_STH_64)) {
    self->_0f0 += lbl_1_data_2FB4;
    clampMaxF1(self->_0f0, lbl_1_data_2FB8);
    CharacterActor_updateDraft(KartObjectProxy_getCharacterActor(self));
    self->kartSnd()->playSoundE8(0x1a6, 0.0f);
    self->_0ec++;
    if (self->_0ec >= (u32)(s32)lbl_1_data_2FB0) {
      bool c = true;
      bool b = true;
      bool a = true;
      Kart::KartAccessor* acc = self->mAccessor;
      const Kart::KartState* st = Kart::readOnly(acc)->mKartState;
      if ((st->field(2) & 0x080C0100) == 0 &&
          (st->field(0) & (1u << Kart::KART_FLAG_BEFORE_RESPAWN)) == 0) {
        a = false;
      }
      if (!a && (st->field(4) & (1u << (135 - 128))) == 0) {
        b = false;
      }
      if (!b && (st->field(1) & (1u << (Kart::KART_FLAG_HIT_ITEM_OR_OBJ - 32))) == 0) {
        c = false;
      }
      if (!c) {
        acc->mKartState->reset(Kart::KART_FLAG_STH_64);
        self->kartState()->set(Kart::KART_FLAG_STH_65);
        self->_0ec = 0;
        self->_0f0 = lbl_1_data_2FBC;
        fn_1_80068(self, 3, 1, 1.0f);
        KartObjectProxy_playCharacterSound(self, 6);
        System::RaceManager* rm = Kart::getRMInline(System::RaceManager::spInstance);
        System::RaceConfig* rc = System::RaceConfig::spInstance;
        if (rc->mRaceScenario.mSettings.mGameMode ==
                System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
            (s32)*(u16*)((u8*)rc + 0xb9e) == 0xd) {
          (*(u32*)((u8*)rm->raceMode + 8))++;
        }
      }
    }
  } else {
    if (self->kartState()->on(Kart::KART_FLAG_STH_65)) {
      self->_0ec++;
      if (self->_0ec > (u32)(s32)lbl_1_data_2FC0) {
        goto clear_slip_65;
      }
    }
    if (self->getSpeedRatioCapped() < lbl_1_data_2FA0 ||
        self->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    clear_slip_65:
      self->_0ec = 0;
      self->_0f0 = 1.0f;
      self->kartState()->reset(Kart::KART_FLAG_STH_65);
    }
    if (self->kartState()->on(Kart::KART_FLAG_STH_65)) {
      self->kartSnd()->playSoundE8(0x1a7, 0.0f);
    }
  }
}

void fn_1_7710C(Kart::KartMoveAccess* self) {
  u8 pid = self->getPlayerIdx();
  if (System::RaceManager::spInstance->players[pid]->flags & System::FINISHED) {
    if (!self->kartState()->on(Kart::KART_FLAG_HAS_STOPPED)) {
      Kart::KartMoveOverlay* ov = (Kart::KartMoveOverlay*)self;
      self->mSpeed *= lbl_1_data_2D34;
      if (++ov->mGhostStopTimer > 0x46) {
        ((Kart::KartMoveAccess*)self->kartMove())->setStoppedFlagsInline();
      }
    }
  }
}
} // extern "C"

namespace Kart {


void KartMove::calcWheelie() {}
} // namespace Kart

extern "C" {


void PlayerSub10_updateSpecialFloor(Kart::KartMoveAccess* self) {
  if (!isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, System::RACE)) {
    return;
  }
  if (self->mPadType & Kart::PAD_TYPE_BOOST_PANEL) {
    if (!self->isBoostBlockedACBImpl()) {
      s16 dur = lbl_1_data_2F5A;
      self->activateBoostCore(2, dur);
      self->setOffroadInvInline(lbl_1_data_2F5A);
      self->clearFlag92Inline();
    }
  }
  if (self->mPadType & Kart::PAD_TYPE_BOOST_RAMP) {
    self->applyBoostRampInline();
  }
  if (self->mPadType & Kart::PAD_TYPE_JUMP_PAD) {
    PlayerSub10_tryStartJumpPad(self, *(s32*)((u8*)self->kartState() + 0x78));
  }
  self->mPadType = Kart::PAD_TYPE_NONE;
}

// === Batch 3B: 13 rb=0 KartMove functions (3,860B) ===


f32 fn_1_77584(void*, const f32* a, const f32* b) {
  f32 dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2] + a[3] * b[3];
  if (-1.0f > dot) {
    dot = -1.0f;
  } else if (1.0f < dot) {
    dot = 1.0f;
  }
  return dot;
}

f32 fn_1_775F0(void*, const f32* a, const f32* b, f32 maxAngle) {
  f32 dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2] + a[3] * b[3];
  f32 result = 0.1f;
  if (-1.0f > dot) {
    dot = -1.0f;
  } else if (1.0f < dot) {
    dot = 1.0f;
  }
  bool ok = (dot <= 1.0f && dot >= -1.0f);
  if (!ok) {
    VWarning(lbl_1_data_2CAC, 0xf2, lbl_1_data_2C84);
  }
  bool ok2 = (dot <= 1.0f && dot >= -1.0f);
  if (!ok2) {
    Panic(lbl_1_data_2C74, 0xf3, lbl_1_data_2C48);
  }
  f32 angle = (f32)acos(dot);
  if (angle > 0.0f) {
    result = maxAngle / angle;
  }
  if (result > 0.1f) {
    result = 0.1f;
  }
  return result;
}

Kart::KartMoveBike* PlayerSub10Bike_init(Kart::KartMoveBike* self) {
  PlayerSub10_construct(self);
  *(void**)((u8*)self + 0xc) = __vt__Q24Kart12KartMoveBike;
  *(f32*)((u8*)self + 0x294) = 0.0f;
  return self;
}
} // extern "C"

namespace Kart {


KartMove::~KartMove() {}
} // namespace Kart

extern "C" {


void createComponents__Q24Kart12KartMoveBikeFPCQ24Kart12KartSettings(Kart::KartMoveBikeAccess* self,
                                     const Kart::KartSettings* settings) {
  self->initTrickZipperImpl(settings);
}

void setTurnParams__Q24Kart12KartMoveBikeFv(Kart::KartMoveBikeAccess* self) {
  self->setTurnParamsImpl();
}
} // extern "C"

namespace Kart {


// === KartMoveBike ===

void KartMoveBike::init(bool preserveScale, bool preserveFloorCount) {
  KartMove::init(preserveScale, preserveFloorCount);
  mLeanRot = 0.0f;
  mLeanRotCap = 0.0f;
  mLeanRotInc = 0.0f;
  mWheelieRot = 0.0f;
  mMaxWheelieRot = 0.0f;
  mWheelieFrames = 0;
  mWheelieActive = false;
  _2b0 = 0;
  _2b4 = 0;
  mWheelieCooldown = 0;
  mAutoHardStickXFrames = 0;
}

void KartMoveBike::calcWheelie() {
  KartMoveBike_updateWheelie(this);
}
} // namespace Kart

extern "C" {


void calcVehicleRotation__Q24Kart12KartMoveBikeFf(Kart::KartMoveBike* self_, f32 turn) {
  Kart::KartMoveBikeW3* self = (Kart::KartMoveBikeW3*)self_;
  const BikeTurningParamsData* tp = (const BikeTurningParamsData*)self->mTurningParams;
  f32 leanRotInc = tp->leanRotIncRace;
  f32 leanRotCap = tp->leanRotCapRace;
  if (self->kartState()->on(57)) {
    leanRotInc = tp->_20;
    leanRotCap = tp->_24;
  } else if (!isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(
                 System::RaceManager::spInstance, System::RACE) ||
             __fabsf(self->mSpeed) < 5.0f) {
    const BikeTurningParamsData* tp2 = (const BikeTurningParamsData*)self->mTurningParams;
    leanRotInc = tp2->leanRotIncCountdown;
    leanRotCap = tp2->leanRotCapCountdown;
  }

  Kart::approachF32(self->mLeanRotCap, leanRotCap, lbl_1_data_2EE4);
  f32 leanRotMax = self->mLeanRotCap;
  f32 leanRotMin = -self->mLeanRotCap;
  Kart::approachF32(self->mLeanRotInc, leanRotInc, lbl_1_data_2EE4);
  f32 leanInc = self->mLeanRotInc;
  f32 extVelXFactor = 0.0f;

  f32 stickX;
  if (static_cast<const Kart::KartObjectProxy*>(self)->isCpu()) {
    stickX = ((Kart::KartMoveOverlay*)self)->_28c;
  } else {
    stickX = self->kartState()->stickX();
  }

  const Kart::KartStateBits* bs = Kart::stBits(self->kartState());
  u32 stF0 = bs->f[0];
  if (bs->isBikeBlocked(stF0) ||
      (stF0 & ((1u << Kart::KART_FLAG_WHEELIE) | (1u << 15))) != 0 ||
      (bs->f[1] & ((1u << (60 - 32)) | (1u << (Kart::KART_FLAG_OVER_ZIPPER - 32)))) != 0 ||
      bs->on(91) || (bs->f[3] & 0x38) != 0) {
    self->mLeanRot *= ((const BikeTurningParamsData*)self->mTurningParams)->_28;
  } else if ((stF0 & ((1u << Kart::KART_FLAG_IN_BULLET) | (1u << Kart::KART_FLAG_HOPPING))) != 0) {
    const BikeTurningParamsData* tpd = (const BikeTurningParamsData*)self->mTurningParams;
    leanRotMin = tpd->_14;
    leanRotMax = tpd->_10;
    f32 stickFactor = tpd->_0c;
    if (self->mHopStickX == 1) {
      f32 tmp = leanRotMin;
      leanRotMin = -leanRotMax;
      leanRotMax = -tmp;
    }
    if (self->mHopStickX == -1) {
      if (0.0f == stickX) {
        self->mLeanRot += 0.05f * (0.5f - self->mLeanRot);
      } else {
        self->mLeanRot += stickFactor * stickX;
        extVelXFactor = -((const BikeTurningParamsData*)self->mTurningParams)->_00 * stickX;
      }
    } else {
      if (0.0f == stickX) {
        self->mLeanRot += 0.05f * (-0.5f - self->mLeanRot);
      } else {
        self->mLeanRot += stickFactor * stickX;
        extVelXFactor = -((const BikeTurningParamsData*)self->mTurningParams)->_00 * stickX;
      }
    }
  } else {
    if (stickX > 0.2f) {
      self->mLeanRot += leanInc;
      extVelXFactor = -((const BikeTurningParamsData*)self->mTurningParams)->_00;
    } else if (stickX < -0.2f) {
      self->mLeanRot -= leanInc;
      extVelXFactor = ((const BikeTurningParamsData*)self->mTurningParams)->_00;
    } else {
      self->mLeanRot *= ((const BikeTurningParamsData*)self->mTurningParams)->_28;
    }
  }

  bool capped = false;
  if (leanRotMin > self->mLeanRot) {
    self->mLeanRot = leanRotMin;
    capped = true;
  } else if (leanRotMax < self->mLeanRot) {
    self->mLeanRot = leanRotMax;
    capped = true;
  }
  if (!capped) {
    self->kartDynamics()->externalVel += Vec3_scale(*KartObjectProxy_getBodyMatCol0(self), extVelXFactor);
  }

  f32 yawFactor;
  f32 leanScalar = 0.05f;
  u32 f0 = self->kartState()->field(0);
  if ((f0 & ((1u << Kart::KART_FLAG_IN_BULLET) | (1u << Kart::KART_FLAG_HOPPING))) != 0) {
    leanScalar *= 1.3f;
  }
  yawFactor = 1.0f;
  if ((f0 & (1u << Kart::KART_FLAG_WHEELIE)) != 0) {
    yawFactor = lbl_1_data_2F0C;
  }
  f32 yawVal = turn * yawFactor;
  f32 leanVal = self->mLeanRot * leanScalar;
  EGG::Vector3f angVel2;
  angVel2.x = PlayerSub10_updateStandstillBoostRot(self);
  angVel2.y = yawVal;
  angVel2.z = leanVal;
  self->kartDynamics()->angVel2 += angVel2;
  PlayerSub10_updateDiving((Kart::KartMoveW1*)self);

  EGG::Vector3f top = self->mUp;
  if ((self->kartState()->field(1) & 0x08000600) == 0) {
    f32 inv;
    f32 ratio = self->mSpeedRatioCapped;
    f32 speed = self->mSpeed;
    f32 scalar = 2.0f * ratio;
    if (speed < 0.0f) { scalar = 0.0f; }
    if (1.0f < scalar) { scalar = 1.0f; }
    inv = 1.0f - scalar;
    EGG::Vector3f a = mulScalarVecXYZ(scalar, self->mUp);
    EGG::Vector3f b = mulScalarVecXYZ(inv, RKSystem_ey);
    top.x = a.x + b.x;
    top.y = a.y + b.y;
    top.z = a.z + b.z;
    if (!top.isSmall()) {
      top.normalise();
    } else {
      top = self->mUp;
    }
  }
  self->kartDynamics()->upInterpolated = top;
}
} // extern "C"

namespace Kart {


f32 KartMoveBike::getWheelieSoftSpeedLimitBonus() {
  if (kartState()->on(KART_FLAG_WHEELIE)) {
    return lbl_1_data_2F08;
  }
  return 0.0f;
}

void KartMoveBike::startWheelie() {
  kartState()->set(KART_FLAG_WHEELIE);
  mWheelieFrames = 0;
  mWheelieActive = true;
  mMaxWheelieRot = lbl_1_data_2EF8;
  _2b4 = 0;
  mWheelieCooldown = lbl_1_data_2F1C;
  mWheelieRotDec = 0.0f;
  mAutoHardStickXFrames = 0;
  CharacterActor_requestWheelieVoice(KartObjectProxy_getCharacterActor(this));
}

void KartMoveBike::cancelWheelie() {
  kartState()->reset(KART_FLAG_WHEELIE);
  mWheelieActive = false;
  mWheelieRotDec = 0.0f;
  mAutoHardStickXFrames = 0;
}
} // namespace Kart

extern "C" {


void KartMoveBike_updateWheelie(Kart::KartMoveBike* self_) {
  Kart::KartMoveBikeW3* self = (Kart::KartMoveBikeW3*)self_;
  self->calcWheelieInput();
  self->mWheelieCooldown--;
  if (self->mWheelieCooldown < 0) {
    self->mWheelieCooldown = 0;
  }

  Kart::KartState* st = self->kartState();
  if (st->on(Kart::KART_FLAG_WHEELIE)) {
    if ((st->field(1) & 0x18) == 0) {
      fn_1_80068(self, 6, 1, 1.0f);
    }
    bool cancelAuto = false;
    if (Kart::readOnly(self->accessor())->mKartState->on(Kart::KART_FLAG_AUTOMATIC_DRIFT) &&
        __fabsf(self->kartState()->stickX()) > lbl_1_data_2DD8) {
      if (++self->mAutoHardStickXFrames > lbl_1_data_2E20) {
        cancelAuto = true;
      }
    } else {
      self->mAutoHardStickXFrames = 0;
    }

    self->mWheelieFrames++;
    s16 maxFrames = *(const s16*)((const u8*)self->mTurningParams + 0x2c);
    if (self->mWheelieFrames > (u32)(s32)maxFrames || cancelAuto ||
        (!self->canWheelie() && self->mWheelieFrames >= (u32)(s32)lbl_1_data_2F14)) {
      self->cancelWheelie();
    } else {
      self->mWheelieRot += lbl_1_data_2EF0;
      EGG::Vector3f av0 = self->kartDynamics()->angVel0;
      av0.x *= 0.9f;
      self->kartDynamics()->angVel0 = av0;
    }
  } else if (st->on(66)) {
    self->mWheelieRot -= lbl_1_data_2EF4;
  } else if (self->mWheelieRot > 0.0f) {
    self->mWheelieRotDec -= lbl_1_data_2EFC;
    if (-lbl_1_data_2F00 > self->mWheelieRotDec) {
      self->mWheelieRotDec = -lbl_1_data_2F00;
    }
    self->mWheelieRot += self->mWheelieRotDec;
  }

  Kart::clampRangeRefF32(self->mWheelieRot, 0.0f, self->mMaxWheelieRot);

  if (self->mWheelieRot > 0.0f) {
    EGG::Vector3f velDir = self->mIntVelDir;
    f32 dot = velDir.x * RKSystem_ey.x + velDir.y * RKSystem_ey.y + velDir.z * RKSystem_ey.z;
    if (dot > lbl_1_data_2F18 && self->mWheelieFrames >= (u32)(s32)lbl_1_data_2F14) {
      self->cancelWheelie();
    } else {
      f32 pitch = -(self->mWheelieRot * (1.0f - __fabsf(dot)));
      self->kartDynamics()->angVel2 += EGG::Vector3f(pitch, 0.0f, 0.0f);
      if (self->mWheelieActive) {
        if ((*(u16*)&self->_2b4)++ > lbl_1_data_2F04) {
          self->mWheelieActive = false;
        }
      }
    }
    self->kartState()->set(68);
  } else {
    self->kartState()->reset(68);
  }
}
} // extern "C"

namespace Kart {


void KartMoveBike::calcWheelieInput() {
  s32 trick = static_cast<const KartObjectProxy*>(this)->getInput().currentInputState.mTrick;
  KartState* state = kartState();
  u32 flags0 = state->field(0);
  if (!(flags0 & (1u << KART_FLAG_WHEELIE))) {
    if (trick == System::KPadRaceInputState::UP_TRICK &&
        (flags0 & (1u << KART_FLAG_TOUCHING_GROUND))) {
      if ((flags0 & 0x30080068) == 0 && !state->on(KART_FLAG_HIT_ITEM_OR_OBJ) &&
          mWheelieCooldown <= 0) {
        startWheelie();
      }
    }
  } else {
    if (trick == System::KPadRaceInputState::DOWN_TRICK && mWheelieCooldown <= 0) {
      cancelWheelie();
      mWheelieCooldown = lbl_1_data_2F1C;
    }
  }
}

f32 KartMoveBike::wheelieRotFactor() {
  f32 factor = 1.0f;
  if (kartState()->on(KART_FLAG_WHEELIE)) {
    factor = lbl_1_data_2F0C;
  }
  return factor;
}
} // namespace Kart

extern "C" {


void calcMtCharge__Q24Kart12KartMoveBikeFv(Kart::KartMoveAccess* self) {
  if (self->mDriftState >= 2) {
    return;
  }
  stepMtChargeInline(self, 1, self->mMtCharge, lbl_1_data_30F0, lbl_1_data_30F2);
}
} // extern "C"

namespace Kart {


void KartMoveBike::clear() {
  KartMove::clear();
  cancelWheelie();
}

void KartMoveBike::onPreDrift() {
  if (!kartState()->on(KART_FLAG_AUTOMATIC_DRIFT)) {
    cancelWheelie();
  }
}

void KartMoveBike::initOob() {
  clearBoost();
  cancelWheelie();
}

void KartMoveBike::vf2c() {
  KartMove::vf2c();
  cancelWheelie();
  mLeanRot = 0.0f;
  mLeanRotCap = 0.0f;
  mLeanRotInc = 0.0f;
  mWheelieRot = 0.0f;
  mMaxWheelieRot = 0.0f;
  mWheelieFrames = 0;
  mWheelieActive = false;
  _2b0 = 0;
  _2b4 = 0;
  mWheelieCooldown = 0;
  mWheelieRotDec = 0.0f;
  mAutoHardStickXFrames = 0;
}

KartBoost::KartBoost() {
  mActiveFlags = 0;
  for (int i = 0; i < 6; ++i) {
    mTimers[i] = 0;
  }
  mMultiplier = 1.0f;
  mAcceleration = 1.0f;
  mSpeedLimit = -1.0f;
}

void KartBoost::init() {
  for (int i = 0; i < 6; ++i) {
    mTimers[i] = 0;
  }
  mMultiplier = 1.0f;
  mAcceleration = 1.0f;
  mSpeedLimit = -1.0f;
}

bool KartBoost::activate(s32 type, s16 frames) {
  u32 bit = 1u << (u8)type;
  bool activated = false;
  s16* timer = &mTimers[type];
  if ((mActiveFlags & (u16)bit) == 0 || frames > *timer) {
    *timer = frames;
    mActiveFlags |= (u16)bit;
    _1c = lbl_1_data_30C0[type];
    activated = true;
  }
  return activated;
}

void KartBoost::resetActive() {
  mActiveFlags = 0;
}

bool KartBoost::calc(bool* ended) {
  bool active = false;
  bool anyEnded = false;
  bool anyRemaining = false;
  mMultiplier = 1.0f;
  mAcceleration = 1.0f;
  mSpeedLimit = -1.0f;
  for (u8 i = 0; i < 6; ++i) {
    s16* timer = &mTimers[i];
    if ((mActiveFlags & (u16)(1 << i)) != 0) {
      mMultiplier = 1.0f + lbl_1_data_3090[i];
      mAcceleration = lbl_1_data_30A8[i];
      mSpeedLimit = lbl_1_data_30D8[i];
      if (--(*timer) <= 0) {
        mActiveFlags &= ~(u16)(1 << i);
        anyEnded = true;
      } else {
        anyRemaining = true;
      }
    }
  }
  if (mMultiplier > 1.0f || mSpeedLimit > 0.0f) {
    active = true;
  }
  if (anyEnded && !anyRemaining) {
    *ended = true;
  }
  return active;
}

void KartMoveBike::onWallCollision() {
  cancelWheelie();
}

void KartMoveBike::vf68() {
  cancelWheelie();
}

bool KartMoveBike::canWheelie() {
  bool fail = true;
  if (!(mSpeedRatioCapped < lbl_1_data_2F10) && !isBackwardsSpeed(mSpeed)) {
    fail = false;
  }
  return !fail;
}
} // namespace Kart

extern "C" {


s16 getStarDuration() {
  return lbl_1_data_2EE8;
}

u16 fn_1_78C7C(Kart::KartMove* self) {
  return self->kartState()->on(135) ? lbl_1_data_2FF6 : lbl_1_data_2FF4;
}
} // extern "C"

namespace Kart {


void KartBurnoutBase::startNoEffect() {
  activate();
  mTimer = 0;
  onStart();
}

void KartBurnoutBase::start() {
  activate();
  mTimer = 0;
  onStart();
  onStartEffect();
}

void KartBurnoutBase::calc(u32 duration) {
  if (isActive()) {
    onCalc();
    if (calcEnd(duration)) {
      onEnd();
      deactivate();
    }
  }
}

void KartBurnoutBase::end() {
  onEnd();
  deactivate();
}

bool KartBurnoutBase::calcEnd(u32 duration) {
  mTimer++;
  return mTimer >= duration;
}

bool KartBurnoutBase::stepTimer(u32 duration) {
  mTimer++;
  return mTimer >= duration;
}

void KartBurnout::onStart() {
  mPhase = 0;
  mAmplitude = 1.0f;
}

void KartBurnout::onStartEffect() {
  fn_1_197BEC(sInstance__Q27Effects3Mgr->entries[getPlayerIdx()]);
  KartObjectProxy_playCharacterSound(this, 7);
  kartSnd()->playSound(0x1a8, 0.0f);
  kartSnd()->playSound(0x1a9, 0.0f);
}
} // namespace Kart

extern "C" {


void onCalc__Q24Kart11KartBurnoutFv(Kart::KartBurnout* self_) {
  EGG::Quatf q;
  Kart::KartBurnoutOverlay* ov = (Kart::KartBurnoutOverlay*)self_;
  ov->mPhase = (u16)(ov->mPhase + lbl_1_data_2E12);
  f32 s = nw4r::math::SinFIdx((1.0f / 256.0f) * nw4r::math::u16_to_f32(ov->mPhase));
  f32 deg = lbl_1_data_2E14 * s;
  if ((f32)ov->mTimer > lbl_1_data_2E18) {
    ov->mAmplitude *= lbl_1_data_2E1C;
  }
  ov->mYaw = (0.017453292f * deg) * ov->mAmplitude;
  q.setRPY(0.0f, ov->mYaw, 0.0f);
  self_->kartPhysics()->addInstantaneousSpecialRot(q);
  Kart::KartMoveOverlay* mv = (Kart::KartMoveOverlay*)self_->kartMove();
  mv->mSpeed224 = 10.0f;
}
} // extern "C"

namespace Kart {


void KartBurnout::onEnd() {}

void KartMoveRealLocal::startHop() {
  KartMove::startHop();
  PlayerPointers_getRacedataFactoryFlags(this)->_14 ^= 0x80;
}

void KartMoveBikeRealLocal::startHop() {
  KartMove::startHop();
  PlayerPointers_getRacedataFactoryFlags(this)->_14 ^= 0x80;
}
} // namespace Kart



void Kart::KartMoveBikeRealLocal::startWheelie() {
  kartState()->set(KART_FLAG_WHEELIE);
  mWheelieFrames = 0;
  mWheelieActive = true;
  mMaxWheelieRot = lbl_1_data_2EF8;
  _2b4 = 0;
  mWheelieCooldown = lbl_1_data_2F1C;
  mWheelieRotDec = 0.0f;
  mAutoHardStickXFrames = 0;
  CharacterActor_requestWheelieVoice(KartObjectProxy_getCharacterActor(this));
  PlayerPointers_getRacedataFactoryFlags(this)->_14 ^= 0x800;
}
namespace Kart {


void KartMoveBikeRealLocal::cancelWheelie() {
  KartMoveBike::cancelWheelie();
  PlayerPointers_getRacedataFactoryFlags(this)->_14 ^= 0x1000;
}

bool KartMoveRemote::canHop() {
  bool ok = false;
  if (!kartState()->on(KART_FLAG_AUTO_DRIFT)) {
    NetFlagsData* flags = fn_1_810B4(this);
    if (((flags->_18 >> 7) & 1) != ((flags->_1c >> 7) & 1)) {
      ok = true;
    }
  }
  return ok;
}

bool KartMoveBikeRemote::canHop() {
  bool ok = false;
  if (!kartState()->on(KART_FLAG_AUTO_DRIFT)) {
    NetFlagsData* flags = fn_1_810B4(this);
    if (((flags->_18 >> 7) & 1) != ((flags->_1c >> 7) & 1)) {
      ok = true;
    }
  }
  return ok;
}

void KartMoveBikeRemote::calcWheelieInput() {
  NetFlagsData* flags = fn_1_810B4(this);
  if (((flags->_18 >> 11) & 1) != ((flags->_1c >> 11) & 1)) {
    startWheelie();
  }
  flags = fn_1_810B4(this);
  if (((flags->_18 >> 12) & 1) != ((flags->_1c >> 12) & 1)) {
    cancelWheelie();
  }
}

void KartMove::vf58() {}

f32 KartMoveBike::getLeanRot() {
  return mLeanRot;
}

KartMoveBikeRemote::~KartMoveBikeRemote() {}

KartMoveBike::~KartMoveBike() {}

bool KartMove::canWheelie() {
  return false;
}

f32 KartMove::getLeanRot() {
  return 0.0f;
}

KartMoveRemote::~KartMoveRemote() {}

KartMoveBikeRealLocal::~KartMoveBikeRealLocal() {}

KartMoveRealLocal::~KartMoveRealLocal() {}

void KartBurnout::deactivate() {
  kartState()->reset(KART_FLAG_BURNOUT);
}

bool KartBurnout::isActive() const {
  return kartState()->on(KART_FLAG_BURNOUT);
}

void KartBurnout::activate() {
  kartState()->set(KART_FLAG_BURNOUT);
}
} // namespace Kart
