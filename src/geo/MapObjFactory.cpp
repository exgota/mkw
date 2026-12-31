#include "geo/MapObjManager.hpp"

// Declared here because <string.h> makes the compiler treat strcmp as a builtin
// without side effects, which would keep the parameter table in registers.
extern "C" int strcmp(const char*, const char*);

#include <egg/core/eggExpHeap.hpp>

#include "battle/CoinManager.hpp"
#include "camera/CameraManager.hpp"
#include "field/VectorUtil.hpp"
#include "geo/ObjectClasses.hpp"
#include "geo/ObjectParameter.hpp"
#include "geo2/ObjDrivableManager.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelDirector.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

struct GameScene {
  u8 _00[0xc94];
  EGG::ExpHeap* mHeap;
};
extern "C" GameScene* getGameScene();

/// Looks up the ObjFlow.bin name of a GOBJ entry
struct ObjectNameLookup {
  explicit ObjectNameLookup(const System::MapdataGeoObj& gobj)
      : mParams(MapObjManager::spInstance->mObjFlow), mId(gobj.getId()) {}
  const char* getName() const { return mParams->getParameter(mId)->data.Name; }

  Field::ObjectParameter* mParams;
  u16 mId;
};

class ObjSun : public ObjectCollidable {
public:
  // The unused argument is "sun, moon" in Shift-JIS
  explicit ObjSun(const System::MapdataGeoObj& gobj)
      : ObjectCollidable(gobj, "\x91\xbe\x97\x7a\x81\x45\x8c\x8e") {}
  virtual ~ObjSun() {}
  virtual u32 getDrawPriority() const { return 5; }
};

class ObjPalmTree : public ObjectCollidable {
public:
  explicit ObjPalmTree(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}
  virtual ~ObjPalmTree() {}
  virtual bool hasRandomAnimations() { return false; }
};

class ObjJumpPanel : public GeoObj::ObjExternKcl {
public:
  explicit ObjJumpPanel(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj) {}
  virtual ~ObjJumpPanel() {}
  virtual const char* getLowModelName() const { return getSubFileName(); }
};

class ObjCarB : public ObjectCollidable {
public:
  explicit ObjCarB(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}
  virtual ~ObjCarB() {}
  virtual const char* getSubFileName() const {
    const char* name;
    switch (System::RaceManager::spInstance->random2->nextU32(3)) {
    case 0:
      name = "CarB1";
      break;
    case 1:
      name = "CarB2";
      break;
    default:
      name = "CarB";
      break;
    }
    return name;
  }
  virtual bool isMat1Shp1() { return true; }
};

/// Keeps a value between two limits
static inline f32 clamp(f32 value, f32 low, f32 high) {
  if (value > high) {
    return high;
  }
  if (value < low) {
    return low;
  }
  return value;
}

/// Crowd of characters next to the track
class ObjGroupEnemy : public ObjectCollidable {
public:
  explicit ObjGroupEnemy(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}
  virtual ~ObjGroupEnemy() {}
  virtual void onStart() {
    Object::onStart();
    // Only animated in the intro and with at most one local player
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO ||
        System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount <= 1) {
      f32 rate = clamp(mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getUpdateRate(), 1.0f, 2.0f);
      mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
    } else {
      mModel->getAnmDirector()->stop(ANM_TYPE_CHR);
    }
  }
  virtual const char* getLowModelName() const { return getSubFileName(); }
};

/// The part of a big mushroom that karts and items hit
class ObjKinokoNmCollider : public ObjectCollidable {
public:
  ObjKinokoNmCollider(const System::MapdataGeoObj& gobj, s16 kind) : ObjectCollidable(gobj), mKind(kind) {}
  virtual ~ObjKinokoNmCollider();

  s16 mKind; // 0xb0
};

/// Mushroom that does not move
class ObjKinokoNm : public GeoObj::ObjExternKcl {
public:
  explicit ObjKinokoNm(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj), mKind(gobj.getSetting(0)) {
    mCollider = new ObjKinokoNmCollider(gobj, mKind);
    mCollider->init();
  }
  virtual ~ObjKinokoNm() {}
  virtual u32 getPropertiesBitfield() { return 0; }
  virtual const char* getSubFileName() const { return mKind != 0 ? "kinoko_d_g" : "kinoko_g"; }
  virtual f32 getMoveRange() { return 0.0f; }

  s16 mKind;                      // 0x104
  ObjKinokoNmCollider* mCollider; // 0x108
};

/// Object without any behavior of its own. The order of the destructors in the game shows that
/// these were instances of a template.
template <int ID>
class PlainObject : public ObjectCollidable {
public:
  explicit PlainObject(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}
  virtual ~PlainObject() {}
};
typedef PlainObject<0> ObjGroupEnemyDemo;
typedef PlainObject<1> ObjGroupMonteDemo;
typedef PlainObject<2> ObjCastleTree;

/// Builds the object for one GOBJ entry. The class comes from the object's name in ObjFlow.bin.
void MapObjManager::createObject(const System::MapdataGeoObj& gobj) {
  Field::ObjectParameter* params = spInstance->mObjFlow;
  // Byte offset into the remap table, shared by all the lookups below
  s32 offset = gobj.getId() * sizeof(s16);

#define OBJECT_CASE(name, type)                                   \
  if (strcmp(params->mpEntries[*(const s16*)((const u8*)params->mpRemapTable + offset)].data.Name, name) == 0) {   \
    (new type(gobj))->init();                                     \
    return;                                                       \
  }

  OBJECT_CASE("kuribo", ObjKuribo)
  OBJECT_CASE("cow", ObjCow)
  OBJECT_CASE("kinoko_ud", ObjKinokoUd)
  OBJECT_CASE("kinoko_bend", ObjKinokoBend)
  OBJECT_CASE("kinoko_nm", ObjKinokoNm)
  OBJECT_CASE("itembox", ObjItembox)
  OBJECT_CASE("wanwan", ObjWanwan)
  OBJECT_CASE("Hwanwan", ObjHwanwan)
  OBJECT_CASE("choropu", ObjChoropu)
  OBJECT_CASE("choropu2", ObjChoropu)
  OBJECT_CASE("poihana", ObjPoihana)
  OBJECT_CASE("Psea", ObjPsea)
  OBJECT_CASE("bulldozer_left", ObjBulldozer)
  OBJECT_CASE("bulldozer_right", ObjBulldozer)
  OBJECT_CASE("TruckWagon", ObjTruckWagon)
  OBJECT_CASE("flag", ObjFlag)
  OBJECT_CASE("flagBlend", ObjFlagBlend)
  OBJECT_CASE("pylon01", ObjPylon01)
  OBJECT_CASE("basabasa", ObjBasabasa)
  OBJECT_CASE("VolcanoPiece", ObjVolcanoPiece)
  OBJECT_CASE("VolcanoRock1", ObjVolcanoRock1)
  OBJECT_CASE("gnd_trapezoid", ObjGndTrapezoid)
  OBJECT_CASE("gnd_sphere", ObjGndSphere)
  OBJECT_CASE("gnd_wave1", ObjGndWave1)
  OBJECT_CASE("gnd_wave2", ObjGndWave2)
  OBJECT_CASE("gnd_wave3", ObjGndWave3)
  OBJECT_CASE("gnd_wave4", ObjGndWave4)
  OBJECT_CASE("heyho2", ObjHeyho2)
  OBJECT_CASE("K_sticklift00", ObjStickLift)
  OBJECT_CASE("Ksticketc", ObjStickLift)
  OBJECT_CASE("heyho", ObjHeyho)
  OBJECT_CASE("truckChimSmk", ObjTruckChimSmk)
  OBJECT_CASE("escalator", ObjEscalator)
  OBJECT_CASE("Crane", ObjCrane)
  OBJECT_CASE("TwistedWay", ObjTwistedWay)
  OBJECT_CASE("kart_truck", ObjHighwayCar)
  OBJECT_CASE("car_body", ObjHighwayCar)
  OBJECT_CASE("K_bomb_car", ObjHighwayCar)
  OBJECT_CASE("K_bomb_car1", ObjHighwayCar)
  OBJECT_CASE("FlamePole", ObjFlamePole)
  OBJECT_CASE("FlamePole_v", ObjFlamePoleV)
  OBJECT_CASE("FlamePole_v_big", ObjFlamePoleV)
  OBJECT_CASE("f_itembox", ObjFItembox)
  OBJECT_CASE("sun", ObjSun)
  OBJECT_CASE("SpaceSun", ObjSun)
  OBJECT_CASE("EarthRing", ObjSun)
  OBJECT_CASE("sanbo", ObjSanbo)
  OBJECT_CASE("MashBalloonGC", ObjBalloon)
  OBJECT_CASE("castleballoon1", ObjBalloon)
  OBJECT_CASE("skyship", ObjBalloon)
  OBJECT_CASE("Piston", ObjPalmTree)
  OBJECT_CASE("PalmTree", ObjPalmTree)
  OBJECT_CASE("WLarrowGC", ObjPalmTree)
  OBJECT_CASE("oilSFC", ObjOilSFC)
  OBJECT_CASE("Press", ObjPress)
  OBJECT_CASE("w_itemboxline", ObjWItemboxline)
  OBJECT_CASE("VolcanoBall1", ObjVolcanoBall)
  OBJECT_CASE("penguin_l", ObjPenguinL)
  OBJECT_CASE("penguin_m", ObjPenguinM)
  OBJECT_CASE("penguin_s", ObjPenguinS)
  OBJECT_CASE("w_woodbox", ObjWWoodbox)
  OBJECT_CASE("w_itembox", ObjWItembox)
  OBJECT_CASE("dossunc", ObjDossunc)
  OBJECT_CASE("BeltCurveA", ObjBeltCurveA)
  OBJECT_CASE("BeltEasy", ObjBeltEasy)
  OBJECT_CASE("BeltCrossing", ObjBeltCrossing)
  OBJECT_CASE("WLfirebarGC", ObjFireBar)
  OBJECT_CASE("WLfireringGC", ObjFireRing)
  OBJECT_CASE("dossun", ObjDossun)
  OBJECT_CASE("pakkun_f", ObjPakkunF)
  OBJECT_CASE("monte_a", ObjMonte)
  OBJECT_CASE("KmoonZ", ObjSun)
  OBJECT_CASE("Hanabi", ObjHanabi)
  OBJECT_CASE("DonkyCannon_wii", ObjDonkyCannon)
  OBJECT_CASE("DonkyCannonGC", ObjDonkyCannon)
  OBJECT_CASE("tree_cannon", ObjDonkyCannon)
  OBJECT_CASE("StarRing", ObjDonkyCannon)
  OBJECT_CASE("boble", ObjBoble)
  OBJECT_CASE("escalator_group", ObjEscalatorGroup)
  OBJECT_CASE("casino_roulette", ObjCasinoRoulette)
  OBJECT_CASE("aurora", ObjAurora)
  OBJECT_CASE("dc_sandcone", ObjSandcone)
  OBJECT_CASE("begoman_spike", ObjBegomanSpike)
  OBJECT_CASE("begoman_manager", ObjBegomanManager)
  OBJECT_CASE("venice_nami", ObjVeniceNami)
  OBJECT_CASE("venice_saku", ObjSaku)
  OBJECT_CASE("venice_hasi", ObjHasi)
  OBJECT_CASE("r_parasol", ObjRParasol)
  OBJECT_CASE("quicksand", ObjQuicksand)
  OBJECT_CASE("koopaBall", ObjKoopaBall)
  OBJECT_CASE("hanachan", ObjHanachan)
  OBJECT_CASE("BossHanachan", ObjBossHanachan)
  OBJECT_CASE("koopaFirebar", ObjFireBar)
  OBJECT_CASE("DKrockGC", ObjDKrockGC)
  OBJECT_CASE("koopaFigure", ObjKoopaFigure)
  OBJECT_CASE("ami", ObjAmi)
  OBJECT_CASE("seagull", ObjSeagull)
  OBJECT_CASE("bblock", ObjBblock)
  OBJECT_CASE("Epropeller", ObjEpropeller)
  OBJECT_CASE("MiiStatueM1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueM2", ObjMiiStatue)
  OBJECT_CASE("MiiStatueL1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueL2", ObjMiiStatue)
  OBJECT_CASE("MiiStatueL3", ObjMiiStatue)
  OBJECT_CASE("MiiStatueP1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueD1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueD2", ObjMiiStatue)
  OBJECT_CASE("MiiStatueDK1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueBL1", ObjMiiStatue)
  OBJECT_CASE("MiiStatueBD1", ObjMiiStatue)
  OBJECT_CASE("woodbox", ObjWoodbox)
  OBJECT_CASE("sound_river", ObjSound)
  OBJECT_CASE("sound_big_river", ObjSound)
  OBJECT_CASE("sound_water_fall", ObjSound)
  OBJECT_CASE("sound_lake", ObjSound)
  OBJECT_CASE("sound_big_fall", ObjSound)
  OBJECT_CASE("sound_sea", ObjSound)
  OBJECT_CASE("sound_fountain", ObjSound)
  OBJECT_CASE("sound_audience", ObjSound)
  OBJECT_CASE("sound_sand_fall", ObjSound)
  OBJECT_CASE("sound_volcano", ObjSound)
  OBJECT_CASE("sound_lift", ObjSound)
  OBJECT_CASE("sound_Mii", ObjSound)
  OBJECT_CASE("MiiSphinxY1", ObjMiiStatue)
  OBJECT_CASE("MiiSphinxY2", ObjMiiStatue)
  OBJECT_CASE("crab", ObjCrab)
  OBJECT_CASE("starGate", ObjStarGate)
  OBJECT_CASE("karehayama", ObjKarehayama)
  OBJECT_CASE("FireSnake", ObjFireSnake)
  OBJECT_CASE("sunDS", ObjSunDS)
  OBJECT_CASE("CarB", ObjCarB)
  OBJECT_CASE("leaf_effect", ObjLeafEffect)
  OBJECT_CASE("Alarm", ObjAlarm)
  OBJECT_CASE("Steam", ObjSteam)
  OBJECT_CASE("WLscreenGC", ObjScreen)
  OBJECT_CASE("fks_screen_wii", ObjScreen)
  OBJECT_CASE("dkmonitor", ObjScreen)
  OBJECT_CASE("RM_ring1", ObjRmRing1)
  OBJECT_CASE("FireSnake_v", ObjFireSnakeV)
  OBJECT_CASE("venice_gondola", ObjVeniceGondola)
  OBJECT_CASE("DKship64", ObjDKship64)
  OBJECT_CASE("pukupuku", ObjPukupuku)
  OBJECT_CASE("moray", ObjMoray)
  OBJECT_CASE("dc_pillar", ObjPillar)
  OBJECT_CASE("b_teresa", ObjBTeresa)
  OBJECT_CASE("KoopaFigure64", ObjKoopaFigure64)
  OBJECT_CASE("HeyhoShipGBA", ObjHeyhoShipGBA)
  OBJECT_CASE("HeyhoBallGBA", ObjHeyhoBallGBA)
  OBJECT_CASE("TownBridgeDSc", ObjTownBridge)
  OBJECT_CASE("BGteresaSFC", ObjBGteresaSFC)
  OBJECT_CASE("s_itembox", ObjSItembox)
  OBJECT_CASE("taimatsu", ObjTaimatsu)
  OBJECT_CASE("InsekiA", ObjInseki)
  OBJECT_CASE("InsekiB", ObjInseki)
  OBJECT_CASE("puchi_pakkun", ObjPuchiPakkun)
  OBJECT_CASE("truckChimSmkW", ObjTruckChimSmkW)
  OBJECT_CASE("cruiser", ObjCruiser)
  OBJECT_CASE("WLwallGC", ObjWLwallGC)
  OBJECT_CASE("group_enemy_a", ObjGroupEnemy)
  OBJECT_CASE("group_enemy_b", ObjGroupEnemy)
  OBJECT_CASE("group_enemy_c", ObjGroupEnemy)
  OBJECT_CASE("group_enemy_d", ObjGroupEnemy)
  OBJECT_CASE("group_enemy_e", ObjGroupEnemy)
  OBJECT_CASE("group_enemy_f", ObjGroupEnemy)
  OBJECT_CASE("group_monte_a", ObjGroupEnemy)
  OBJECT_CASE("airblock", ObjAirblock)
  OBJECT_CASE("DKturibashiGCc", ObjTuribashi)
  OBJECT_CASE("honeBall", ObjHoneBall)
  OBJECT_CASE("sanbo_big", ObjSanboBig)
  OBJECT_CASE("FallBsA", ObjFall)
  OBJECT_CASE("FallBsB", ObjFall)
  OBJECT_CASE("FallBsC", ObjFall)
  OBJECT_CASE("Fall_Y", ObjFall)
  OBJECT_CASE("Fall_MH", ObjFall)
  OBJECT_CASE("DKfalls", ObjFall)
  OBJECT_CASE("volsmk", ObjVolsmk)
  OBJECT_CASE("bird", ObjSeagull)
  OBJECT_CASE("Flash_L", ObjFlash)
  OBJECT_CASE("Flash_B", ObjFlash)
  OBJECT_CASE("Flash_S", ObjFlash)
  OBJECT_CASE("Flash_M", ObjFlash)
  OBJECT_CASE("Flash_W", ObjFlash)
  OBJECT_CASE("cruiserR", ObjCruiserR)
  OBJECT_CASE("M_obj_s_jump", ObjJumpPanel)
  OBJECT_CASE("M_obj_jump", ObjJumpPanel)
  OBJECT_CASE("Mdush", ObjJumpPanel)
  OBJECT_CASE("Twanwan", ObjTwanwan)
  OBJECT_CASE("sin_itembox", ObjSinItembox)
  OBJECT_CASE("DemoJugemu", ObjDemoJugemu)
  OBJECT_CASE("DemoEf", ObjDemoEf)
  OBJECT_CASE("dokan_sfc", ObjPuchiPakkun)
  OBJECT_CASE("Kamifubuki", ObjKamifubuki)
  OBJECT_CASE("group_enemy_a_demo", ObjGroupEnemyDemo)
  OBJECT_CASE("group_monte_a_demo", ObjGroupMonteDemo)
  OBJECT_CASE("castletree1", ObjCastleTree)
  OBJECT_CASE("mare_a", ObjMonte)
  OBJECT_CASE("mare_b", ObjMonte)
  OBJECT_CASE("EnvKarehaUp", ObjEnvKarehaUp)
  OBJECT_CASE("CarA1", ObjCarA)
  OBJECT_CASE("CarA2", ObjCarA)
  OBJECT_CASE("CarA3", ObjCarA)
  OBJECT_CASE("ShMiiObj01", ObjShMiiObj)
  OBJECT_CASE("ShMiiObj02", ObjShMiiObj)
  OBJECT_CASE("ShMiiObj03", ObjShMiiObj)
  OBJECT_CASE("miiposter", ObjMiiposter)
  OBJECT_CASE("MiiObj01", ObjShMiiObj)
  OBJECT_CASE("MiiObj02", ObjShMiiObj)
  OBJECT_CASE("MiiObj03", ObjShMiiObj)
  OBJECT_CASE("MiiKanban", ObjMiiKanban)
  OBJECT_CASE("dk_miiobj00", ObjShMiiObj)
  OBJECT_CASE("ridgemii00", ObjShMiiObj)
  OBJECT_CASE("RhMiiKanban", ObjRhMiiKanban)
  OBJECT_CASE("MiiSignWario", ObjMiiSign)
  OBJECT_CASE("MiiSignNoko", ObjMiiSign)
  OBJECT_CASE("MiiSighKino", ObjMiiSign)
  OBJECT_CASE("MiiObjD01", ObjShMiiObj)
  OBJECT_CASE("MiiObjD02", ObjShMiiObj)
  OBJECT_CASE("MiiObjD03", ObjShMiiObj)

#undef OBJECT_CASE

  if (params->mpEntries[*(const s16*)((const u8*)params->mpRemapTable + offset)].data.P4 == 4) {
    (new GeoObj::ObjExternKcl(gobj))->init();
  } else {
    (new ObjectCollidable(gobj))->init();
  }
}

/// True for objects that show a Mii. They are created in a separate pass.
static inline bool isMiiObjectName(const ObjectNameLookup& lookup) {

#define IS_NAMED(objName) (strcmp(lookup.getName(), objName) == 0)
  return IS_NAMED("CarA1") ||
         IS_NAMED("CarA2") ||
         IS_NAMED("CarA3") ||
         IS_NAMED("miiposter") ||
         IS_NAMED("ShMiiObj01") ||
         IS_NAMED("ShMiiObj02") ||
         IS_NAMED("ShMiiObj03") ||
         IS_NAMED("MiiObj01") ||
         IS_NAMED("MiiObj02") ||
         IS_NAMED("MiiObj03") ||
         IS_NAMED("MiiObjD01") ||
         IS_NAMED("MiiObjD02") ||
         IS_NAMED("MiiObjD03") ||
         IS_NAMED("MiiKanban") ||
         IS_NAMED("dk_miiobj00") ||
         IS_NAMED("ridgemii00") ||
         IS_NAMED("MiiSignWario") ||
         IS_NAMED("RhMiiKanban") ||
         IS_NAMED("MiiSighKino") ||
         IS_NAMED("MiiSignNoko");
#undef IS_NAMED
}

bool MapObjManager::isMiiObject(const System::MapdataGeoObj& gobj) {
  ObjectNameLookup lookup(gobj);
  return isMiiObjectName(lookup);
}

static inline System::MapdataGeoObj* getObjectEntry(u16 i) { return System::CourseMap::instance()->getGeoObj(i); }

struct RaceInfo {
  RaceInfo() : mConfig(System::RaceConfig::spInstance) {}
  u8 getScreenCount() const { return mConfig->mRaceScenario.mHudCount2; }
  s32 getItemMode() const { return mConfig->mRaceScenario.mSettings.mItemMode; }
  s32 getCourseId() const { return mConfig->mRaceScenario.mSettings.mCourseId; }

  System::RaceConfig* const mConfig;
};

/// Builds all objects of the course. Objects that show a Mii are built in a pass of their own.
void MapObjManager::createObjects(bool miiPass) {
  getGameScene()->mHeap->getTotalFreeSize();
  bool hasSunDS;
  mHasHanachan = hasSunDS = false;

  u16 count = System::CourseMap::instance()->getGeoObjCount();
  for (u16 i = 0; i < count; i++) {
    System::MapdataGeoObj* gobj = getObjectEntry(i);

    // Objects can be left out depending on the number of screens
    RaceInfo info;
    u8 screenCount = info.getScreenCount();
    if (screenCount == 1 && !(gobj->getData()->presenceFlag & 1)) {
      continue;
    }
    if (screenCount == 2 && !(gobj->getData()->presenceFlag & 2)) {
      continue;
    }
    if (screenCount == 3 && !(gobj->getData()->presenceFlag & 4)) {
      continue;
    }
    if (screenCount == 4 && !(gobj->getData()->presenceFlag & 4)) {
      continue;
    }

    ObjectNameLookup lookup(*gobj);
#define IS_NAMED(objName) (strcmp(lookup.getName(), objName) == 0)
    if (miiPass != isMiiObjectName(lookup)) {
      continue;
    }

    if (IS_NAMED("lensFX")) {
      CameraManager::spInstance->mScreenEffects->addLensFlare(gobj);
      continue;
    }
    if (IS_NAMED("eline_control")) {
      continue;
    }
    if (info.getItemMode() == 3) {
      if (IS_NAMED("itembox") || IS_NAMED("f_itembox") || IS_NAMED("s_itembox") || IS_NAMED("sin_itembox") ||
          IS_NAMED("w_itembox")) {
        continue;
      }
    }
    if (mIsTimeTrial) {
      if (IS_NAMED("itembox") || IS_NAMED("f_itembox") || IS_NAMED("s_itembox") || IS_NAMED("K_bomb_car") ||
          IS_NAMED("sin_itembox") || IS_NAMED("w_itembox")) {
        continue;
      }
    }

    if (info.getCourseId() == System::SNES_GHOST_VALLEY_2 &&
        (IS_NAMED("obakeblockSFCc") || IS_NAMED("obakeblock2SFCc") || IS_NAMED("obakeblock3SFCc"))) {
      // All blocks of the course share one object
      if (GeoObj::ObjDrivableManager::spInstance->mObakeblock) {
        GeoObj::ObjDrivableManager::spInstance->mObakeblock->addBlock(*gobj);
      } else {
        ObjObakeblock* obakeblock = new ObjObakeblock(*gobj);
        obakeblock->init();
        GeoObj::ObjDrivableManager::spInstance->mObakeblock = obakeblock;
      }
    } else if (IS_NAMED("coin")) {
      if (Battle::CoinManager::spInstance) {
        Battle::CoinManager::spInstance->addCoin(*gobj);
      }
    } else if (IS_NAMED("pocha") || IS_NAMED("pochaYogan") || IS_NAMED("entry") || IS_NAMED("pochaMori") ||
               IS_NAMED("EnvFire") || IS_NAMED("EnvKareha") || IS_NAMED("ice")) {
      // Handled by the effect system
    } else {
      createObject(*gobj);
    }
#undef IS_NAMED

    ObjectNameLookup created(*gobj);
    if (strcmp(created.getName(), "sunDS") == 0) {
      hasSunDS = true;
    }
    if (strcmp(created.getName(), "hanachan") == 0) {
      mHasHanachan = true;
    }
  }

  s32 courseId = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  bool hasHighway = courseId == System::MOONVIEW_HIGHWAY;
  bool hasBegoman = courseId == System::GALAXY_COLOSSEUM || courseId == 0x33;
  bool hasHeyhoShip = courseId == System::GBA_SHY_GUY_BEACH;
  if (!miiPass) {
    if (hasHighway) {
      (new HighwayManager())->init();
    }
    if (hasBegoman) {
      (new BegomanManager())->init();
    }
    if (hasSunDS) {
      (new ObjSunDSManager())->init();
    }
    if (hasHeyhoShip) {
      (new HeyHoShipManager())->init();
    }
  }
}
