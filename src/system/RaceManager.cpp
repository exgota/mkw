// Portions adapted from Kinoko (MIT License, Copyright (c) 2024 Kinoko contributors)
#pragma legacy_struct_alignment off
#include "RaceManagerPlayer.hpp"
#include "RaceMode.hpp"
#include "PacketField.hpp"

// Uses the template here, because the order of the virtual tables depends on its first use.
static_assert(sizeof(System::PacketField<u16>) == 0x8);

#include "RaceModeOnlineVs.hpp"
#include "RaceManager.hpp"
#include "RaceConfig.hpp"
#include "RaceModeBattle.hpp"
#include "camera/CameraManager.hpp"
#include "geo/MapObjManager.hpp"
#include "host_system/RKSystem.hpp"
#include "host_system/SystemManager.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartSettings.hpp"
#include "net/MiscPacketHandler.hpp"
#include "ui/section/SectionMgr.hpp"

#include <nw4r/math/mathArithmetic.hpp>

namespace nw4r {
namespace math {
u32 CntBit1(u32 x);
}
}

extern "C" u32 OSGetTick();
extern "C" bool isMii(System::CharacterId id);

// .rodata
// Weak, because the original loads every number of this file on its own. The compiler loads them through
// one shared address if the first constant of the file is not weak.
DECL_WEAK extern const f32 unused_80890148;
const f32 unused_80890148 = 5 / 3.0 * 1e-5;
extern const f32 unused_8089014c;
const f32 unused_8089014c = 0.001f;
// After the two numbers above, because its 0.0f follows them in the original.
#include <geo/obj/SphereTest.hpp>

namespace System {
RaceManager* RaceManager::spInstance = nullptr;
}

extern "C" {
void RaceinfoPlayer_init(System::RaceManagerPlayer* self);
void RaceinfoPlayer_update(System::RaceManagerPlayer* self);
void RaceinfoPlayer_endLap(System::RaceManagerPlayer* self) NEVER_INLINE;
System::MapdataCheckPoint* RaceinfoPlayer_updateCheckpoint(System::RaceManagerPlayer* self, s16 cpId, bool isOnlinePlayer, f32 distanceRatio) NEVER_INLINE;
void Raceinfo_computeDelfinoPierTideState(System::RaceManager* self);
void fn_1_23748(System::RaceManager* self);
void fn_1_23838(System::RaceManager* self);
void fn_1_249B8(System::RaceManagerPlayer* self);
void Raceinfo_endPlayerRace(System::RaceManager* self, u8 playerId) NEVER_INLINE;
u8 fn_1_25E94(System::RaceManager* self, u8 playerId);
System::MapdataStartPoint* Raceinfo_getKTPTHolder(System::RaceManager* self, u8 playerId);
void Holder_KTPT_calcCoordinates(const System::MapdataStartPoint* sp, EGG::Vector3f* pos, EGG::Vector3f* rot, u8 placement, u8 playerCount);
void* ElineMgr_construct(void* self);
void ElineMgr_update(void* self);
void BitRotator_construct(void* self, u32 bits);
void BitRotator_update(void* self);
void fn_1_7FD5C(u8 playerId);
bool haveOpeningPansEnded__13CameraManagerCFv(CameraManager* self);
u32 MiscPacketHandler_getMaxRH1Timer(Net::MiscPacketHandler* self);
UI::SectionId fn_1_34FD70();
const EGG::Vector3f* PlayerPointers_getPlayerPhysicsHolderPosition(Kart::KartObjectProxy* self);
System::MapdataCheckPath* CheckpathHolder_findCheckpathForCheckpoint(System::MapdataCheckPathAccessor* self, u16 cpId);
}

struct RaceModeV {
  virtual u32 canEndRace();                 // +0x08
  virtual void vt0c();                      // +0x0c
  virtual void update();                    // +0x10
  virtual void vt14();                      // +0x14
  virtual void* getJugemPoint(u8 playerId); // +0x18
  virtual void init();                      // +0x1c
  virtual void onStartCountdown();          // +0x20
  virtual u32 canEndRaceWithCount(u8 done, u8 total); // +0x24
  virtual void vt28();                      // +0x28

  System::RaceManager* raceManager;
  System::KrtFile* krtFile;
};

struct KPadPlayerV {
  virtual void vt08();
  virtual void vt0c();
  virtual void vt10();
  virtual void setInputState(const System::KPadRaceInputState* input);
};

static inline bool isBattleGameMode(System::RaceConfig::Settings::GameMode mode) {
  bool ret = false;
  if ((u32)(mode - System::RaceConfig::Settings::GAMEMODE_BATTLE) <= 7u &&
      ((1 << (mode - System::RaceConfig::Settings::GAMEMODE_BATTLE)) & 0xc1)) {
    ret = true;
  }
  return ret;
}

static inline bool isBattleMode() {
  bool ret = false;
  System::RaceConfig::Settings::GameMode mode =
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if ((u32)(mode - System::RaceConfig::Settings::GAMEMODE_BATTLE) <= 7u &&
      ((1 << (mode - System::RaceConfig::Settings::GAMEMODE_BATTLE)) & 0xc1)) {
    ret = true;
  }
  return ret;
}

static inline u16 getCourseStartPointCount(System::CourseMap* cm) {
  System::MapdataStartPointAccessor* const* acc =
      reinterpret_cast<System::MapdataStartPointAccessor* const*>(reinterpret_cast<u8*>(cm) + 0x8);
  return *acc != nullptr ? (*acc)->size() : 0;
}

static inline s16 getStartPointPlayerIndex(System::MapdataStartPoint* sp) {
  const System::MapdataStartPoint::SData* data =
      *reinterpret_cast<const System::MapdataStartPoint::SData* const*>(sp);
  return data->playerIndex;
}

static inline u8 countFinishedOrDisconnected() {
  u8 playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  u8 count = 0;
  for (u8 i = 0; i < playerCount; i++) {
    u32 flags = System::RaceManager::spInstance->players[i]->flags;
    if ((flags & System::FINISHED) || (flags & System::DISCONNECTED)) {
      count++;
    }
  }
  return count;
}

extern "C" System::RaceManager* Raceinfo_initStaticInstance() {
  if (System::RaceManager::spInstance == nullptr) {
    System::RaceManager::spInstance = new System::RaceManager();
  }
  return System::RaceManager::spInstance;
}

extern "C" void Raceinfo_destroyStaticInstance() {
  System::RaceManager* rm = System::RaceManager::spInstance;
  if (rm != nullptr) {
    delete rm;
  }
  System::RaceManager::spInstance = nullptr;
}

namespace System {

// What the fields of the packet hold before they are used. The zeros are stored in .data.
#pragma explicit_zero_data on
static u8 INITIAL_PLAYER_ID = 0;
static u8 INITIAL_MINUTES = 0;
static u8 INITIAL_SECONDS = 0;
static u16 INITIAL_MILLISECONDS = 0;
static u16 INITIAL_PLAYER_MASK = 0;
static u8 INITIAL_PLAYER_COUNT = 0;
#pragma explicit_zero_data off

RaceModeGrandPrix::RaceModeGrandPrix(RaceManager* raceManager_) : RaceMode(raceManager_) {
  krtFile[0] = nullptr;
  krtFile[0] = static_cast<KrtFile*>(
      ResourceManager::getInstance()->getFile(0, "/ranktimeGP.krt", nullptr));
}

inline RaceModeOnlineVs::RaceModeOnlineVs(RaceManager* raceManager_)
    : RaceMode(raceManager_), mPlayerId(INITIAL_PLAYER_ID), mMinutes(INITIAL_MINUTES),
      mSeconds(INITIAL_SECONDS), mMilliseconds(INITIAL_MILLISECONDS),
      mFinishedPlayers(INITIAL_PLAYER_MASK), mConfirmedPlayers(INITIAL_PLAYER_MASK),
      mDisconnectedPlayers(INITIAL_PLAYER_MASK), mPlayerCount(INITIAL_PLAYER_COUNT),
      mPlayersAhead(INITIAL_PLAYER_MASK) {}

RaceMode* RaceManager::initGamemode(RaceConfig::Settings::GameMode mode) {
  RaceMode* result;
  switch (mode) {
  case RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
    result = new RaceModeGrandPrix(this);
    break;
  case RaceConfig::Settings::GAMEMODE_VS_RACE:
    result = new RaceModeVs(this);
    break;
  case RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    result = createCompetitionMode();
    break;
  case RaceConfig::Settings::GAMEMODE_BATTLE:
    if (RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      result = new RaceModeBalloonBattle(this);
    } else {
      result = new RaceModeCoinBattle(this);
    }
    break;
  case RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
  case RaceConfig::Settings::GAMEMODE_PUBLIC_VS:
    result = new RaceModeOnlineVs(this);
    break;
  case RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
    if (RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      result = new RaceModeOnlineBalloonBattle(this);
    } else {
      result = new RaceModeOnlineCoinBattle(this);
    }
    break;
  default:
    result = new RaceModeTimeAttack(this);
    break;
  }
  return result;
}

} // namespace System

struct KmgFileHelper : System::KmgFile {
  inline s32 getBalloonTimeLimit(System::CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->balloonBattleTimeLimits[idx][playerCount - 2];
  }
  inline s32 getCoinTimeLimit(System::CourseId courseId, u8 playerCount) {
    s16 idx = getBattleCourseId(courseId);
    return data->coinRunnersTimeLimits[idx][playerCount - 2];
  }
};

u16 System::RaceManager::getBattleTimeLimit() {
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mBattleType == 0) {
    KmgFileHelper* kmg = static_cast<KmgFileHelper*>(kmgFile);
    return static_cast<u16>(kmg->getBalloonTimeLimit(rc->mRaceScenario.mSettings.mCourseId,
                                                     rc->mRaceScenario.mPlayerCount));
  } else {
    KmgFileHelper* kmg = static_cast<KmgFileHelper*>(kmgFile);
    return static_cast<u16>(kmg->getCoinTimeLimit(rc->mRaceScenario.mSettings.mCourseId,
                                                  rc->mRaceScenario.mPlayerCount));
  }
}

namespace System {
RaceManager::RaceManager() {
  BitRotator_construct(&movingMask, 12);

  random1 = new Util::Random(RaceConfig::spInstance->mRaceScenario.mSettings.mSeed1);
  random2 = new Util::Random(RaceConfig::spInstance->mRaceScenario.mSettings.mSeed2);
  players = new RaceManagerPlayer*[RaceConfig::spInstance->mRaceScenario.mPlayerCount];
  player_id_in_each_position = new u8[RaceConfig::spInstance->mRaceScenario.mPlayerCount];
  raceMode = initGamemode(RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode);

  introTimer = 0;
  stage = INTRO_CAMERA;
  dpWaterHeightCheck = -1.0f;
  dpDisableLowerRespawns = true;
  introWasSkipped = false;
  canCountdownStart = false;
  cutSceneMode = false;

  for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    players[i] = new RaceManagerPlayer(i, getLapCount());
    u8 pos;
    if (isBattleMode()) {
      pos = static_cast<u8>(i + 1);
    } else {
      pos = RaceConfig::spInstance->mRaceScenario.mPlayers[i].mPrevFinishPos;
    }
    players[i]->position = pos;
    player_id_in_each_position[pos - 1] = i;
  }

  timerManager = new TimerManager();
  timerManager->reset();

  if (!(RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
        RaceConfig::Settings::MODE_FLAG_COMPETITION) &&
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
          RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    CompetitionSettings comp = RaceConfig::spInstance->mRaceScenario.mCompetitionSettings;
    u16 limit = comp.timeLimit;
    u8 min = static_cast<u8>(limit / 60);
    u8 sec = static_cast<u8>(limit % 60);
    timerManager->setLimit(min, sec);
  }

  if (isBattleGameMode(RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    battleKtptStart = static_cast<s8>(random1->nextU32(6));
    field12_0x25 = static_cast<s8>(random1->nextU32(getCourseStartPointCount(CourseMap::instance())));
    const char* kmgPath = "/minigame.kmg";
    void* file = ResourceManager::getInstance()->getFile(0, kmgPath, nullptr);
    kmgFile = new KmgFile(file);
    u16 limit = getBattleTimeLimit();
    u16 min = limit / 60;
    u8 sec = static_cast<u8>(limit - min * 60);
    timerManager->setLimit(min, sec);
  } else {
    battleKtptStart = 0;
    field12_0x25 = 0;
    kmgFile = nullptr;
  }

  if (!RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
    canCountdownStart = true;
  }
  switch ((RaceConfig::Settings::GameMode)(u32)
              RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case RaceConfig::Settings::GAMEMODE_AWARDS:
  case RaceConfig::Settings::GAMEMODE_CREDITS:
    cutSceneMode = true;
    break;
  }
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW) {
    spectatorMode = true;
  } else {
    spectatorMode = false;
  }

  void* eline = operator new(8);
  if (eline != nullptr) {
    eline = ElineMgr_construct(eline);
  }
  eline_control_manager = static_cast<ElineControlManager*>(eline);
}

void TimerManagerBase::reset() {
  timer2.set(0, 0, 0, true);
  timer1.set(0, 0, 0, true);
  raceHasStarted = false;
  hasOverflowed = false;
  u32 tick = OSGetTick();
  random.setSeed(tick);
  timer3.set(0, 0, 0, true);
  timerIsReversed = false;
  raceDurationMillis = 29999995;
}

TimerManagerBase::~TimerManagerBase() {}

RaceManager::~RaceManager() {
  delete random1;
  delete random2;
  for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    delete players[i];
  }
  delete[] players;
  delete[] player_id_in_each_position;
}

RaceManagerPlayer::~RaceManagerPlayer() {}
} // namespace System

extern "C" void Raceinfo_init(System::RaceManager* self) {
  self->finished_player_count = 0;
  self->disconnectedPlayerCount = 0;
  self->timer = 0;
  self->lapCountingIsEnabled = true;

  if ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
           System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
       System::CourseMap::instance()->getStage()->data()->mLapCount == 0) ||
      ((System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
        System::RaceConfig::Settings::MODE_FLAG_COMPETITION) &&
       System::RaceConfig::spInstance->mRaceScenario.mSettings.mLapCount == 0)) {
    self->lapCountingIsEnabled = false;
  }

  self->movingMask.currentBit = static_cast<int>(0x80000000);
  System::KPadDirector::spInstance->lockGhostProxies();

  for (u8 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    RaceinfoPlayer_init(self->players[i]);
  }

  self->raceMode->init();
}

namespace System {
void RaceMode::init() {}
} // namespace System

extern "C" s32 RaceInfo_getCountdown(void* selfPtr) {
  System::RaceManager* self = static_cast<System::RaceManager*>(selfPtr);
  switch ((System::RaceConfig::Settings::GameMode)(u32)
              System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_AWARDS:
  case System::RaceConfig::Settings::GAMEMODE_CREDITS:
    return 0;
  default:
    return 240 - self->timer;
  }
}

extern "C" void Raceinfo_computeDelfinoPierTideState(System::RaceManager* self) {
  if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(MapObjManager::spInstance) + 0x50) != nullptr &&
      System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x20) {
    f32 waterHeight = -MapObjManager::getHeightAboveWater(0.0f);
    f32 diff = self->dpWaterHeightCheck - waterHeight;
    if ((self->timer & 0xf) == 0xf) {
      if (diff < 1.1f * -MapObjManager::getWaterValue() ||
          diff > 1.1f * MapObjManager::getWaterValue()) {
        if (self->dpWaterHeightCheck < waterHeight) {
          self->dpDisableLowerRespawns = true;
        } else {
          self->dpDisableLowerRespawns = false;
        }
        self->dpWaterHeightCheck = waterHeight;
      }
    }
  }
}

struct RKSceneV {
  virtual void vt08();
  virtual u32 vt0c();
};

extern "C" void RaceInfo_update(System::RaceManager* self) {
  self->timerManager->update();
  for (u8 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    RaceinfoPlayer_update(self->players[i]);
  }
  self->raceMode->calc();
  ElineMgr_update(self->eline_control_manager);
  Raceinfo_computeDelfinoPierTideState(self);

  if (self->stage < System::COUNTDOWN) {
    (*reinterpret_cast<u16*>(&self->introTimer))++;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
      u8* sceneMgr = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(System::RKSystem::spInstance) + 0x54);
      RKSceneV* scene = *reinterpret_cast<RKSceneV**>(sceneMgr + 0x24);
      bool isNotOne = scene->vt0c() != 1;
      if (!isNotOne) {
        if (CameraManager::spInstance->mHasDemoEnded || self->introWasSkipped) {
          System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
              System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
          UI::SectionMgr* sm = UI::SectionMgr::sInstance;
          sm->setNextSection(fn_1_34FD70(), 0);
          UI::SectionMgr::sInstance->requestSceneReinit(0, 0xff);
        } else if (*reinterpret_cast<u16*>(&self->introTimer) > 60) {
          u8 count = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
          u8* kp;
          for (u8 i = 0; i < count; i++) {
            kp = reinterpret_cast<u8*>(self->players[i]->kpadPlayer);
            if (kp != nullptr) {
              u16 cur = *reinterpret_cast<u16*>(kp + 0x5c);
              u16 prev = *reinterpret_cast<u16*>(kp + 0x90);
              if (((cur & 1) & ~prev) != 0) {
                self->introWasSkipped = true;
                break;
              }
            }
          }
        }
      }
    } else if (self->canCountdownStart) {
      if (self->cutSceneMode || haveOpeningPansEnded__13CameraManagerCFv(CameraManager::spInstance)) {
        fn_1_23748(self);
      }
    }
  } else {
    self->timer++;
    BitRotator_update(&self->movingMask);
    if (self->stage < System::RACE && RaceInfo_getCountdown(self) <= 0) {
      fn_1_23838(self);
    }
  }

  if (self->spectatorMode) {
    if (self->stage < System::COUNTDOWN) {
      fn_1_23748(self);
    }
    if (self->timer > MiscPacketHandler_getMaxRH1Timer(Net::MiscPacketHandler::spInstance)) {
      self->spectatorMode = false;
    }
  }

  if (self->stage >= System::FINISHED_RACE) {
    self->stage = static_cast<System::RaceStage>(4);
  }
}

void System::TimerManagerBase::update() {}

namespace System {
u8 RaceManager::getLapCount() {
  u8 laps = 3;
  if (RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
      RaceConfig::Settings::MODE_FLAG_COMPETITION) {
    laps = RaceConfig::spInstance->mRaceScenario.mSettings.mLapCount;
    if (laps < 1 || laps > 9) {
      return 3;
    }
  }
  return laps;
}

static inline u32 timeToMs(const Time* t) {
  Time copy = *t;
  u8 min = copy.mMinutes > 99 ? 99 : copy.mMinutes;
  u8 sec = copy.mMinutes > 99 ? 59 : copy.mSeconds;
  u16 ms = copy.mMinutes > 99 ? 999 : copy.mMilliseconds;
  return (min * 60 + sec) * 1000 + ms;
}

static inline void setPlayerPosition(RaceManagerPlayer* p, u8 pos) {
  p->position = pos;
}

void RaceMode::calcPosition() {
  // A player who has finished always gets a higher score than one who has not.
  const f64 FINISHED_BONUS = 100.0;
  const f64 TIE_BREAKER = 0.01f;
  u8 playerIds[12];
  f64 scores[12];
  s32 playerCount = RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  RaceManager* rm = RaceManager::spInstance;

  for (u8 i = 0; i < playerCount; i++) {
    RaceManagerPlayer* pLocal = raceManager->players[i];
    RaceManagerPlayer* pGlobal = rm->players[i];
    s32 posIdx = pLocal->position - 1;
    if (pGlobal->hasFinished()) {
      u32 totalMs = timeToMs(pGlobal->raceFinishTime);
      scores[posIdx] = TIE_BREAKER * static_cast<f64>(i) +
                       (FINISHED_BONUS + 5999999.0 - static_cast<f64>(totalMs));
    } else {
      scores[posIdx] = pLocal->raceCompletion;
    }
    playerIds[posIdx] = i;
  }

  for (s32 i = 1; i < playerCount; i++) {
    s32 j = i;
    f64 score = scores[i];
    u8 id = playerIds[i];
    while (j > 0 && scores[j - 1] < score) {
      scores[j] = scores[j - 1];
      playerIds[j] = playerIds[j - 1];
      j--;
    }
    scores[j] = score;
    playerIds[j] = id;
  }

  for (u8 i = 0; i < playerCount; i++) {
    setPlayerPosition(raceManager->getPlayer(playerIds[i]), i + 1);
    raceManager->player_id_in_each_position[static_cast<u8>(i + 1) - 1] = playerIds[i];
  }
}
} // namespace System

extern "C" void fn_1_23748(System::RaceManager* self) {
  self->raceMode->vf20();
  System::KPadDirector::spInstance->startGhostProxies();

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
    System::KPadDirector::spInstance->resetPlayersActivityStatus();
    System::KPadDirector::spInstance->mChecksActivity = true;
  } else {
    System::KPadDirector::spInstance->mChecksActivity = false;
  }

  self->stage = System::COUNTDOWN;

  switch ((System::RaceConfig::Settings::CameraMode)(u32)
              System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode) {
  case System::RaceConfig::Settings::CAMERA_MODE_TITLE_ONE_PLAYER:
  case System::RaceConfig::Settings::CAMERA_MODE_TITLE_TWO_PLAYER:
  case System::RaceConfig::Settings::CAMERA_MODE_TITLE_FOUR_PLAYER:
    self->timerManager->raceHasStarted = true;
    System::RaceConfig::spInstance->loadNextCourse();
    self->stage = System::RACE;
    break;
  }

  self->timer = 0;
}

namespace System {
void RaceMode::vf20() {}
} // namespace System

extern "C" void fn_1_23838(System::RaceManager* self) {
  self->timerManager->raceHasStarted = true;
  System::RaceConfig::spInstance->loadNextCourse();
  self->stage = System::RACE;
}

namespace System {
bool RaceMode::tryEndRace(u32 doneCount, u32 playerCount) {
  if (doneCount < playerCount) {
    endRace();
  }
  return true;
}
} // namespace System

extern "C" void Raceinfo_endPlayerRace(System::RaceManager* self, u8 playerId) {
  self->finished_player_count++;
  s32 inputIdx = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerId].mPlayerInputIdx;
  if (inputIdx >= 0) {
    System::KPadDirector::spInstance->endGhostProxy(static_cast<u8>(inputIdx));
  }

  u8 doneCount = countFinishedOrDisconnected();
  if (self->stage < 4) {
    if (self->raceMode->canEndRace()) {
      if (self->raceMode->tryEndRace(
              doneCount, System::RaceConfig::spInstance->mRaceScenario.mPlayerCount)) {
        self->stage = System::FINISHED_RACE;
      }
    }
  }
}

extern "C" void Raceinfo_setPlayerDisconnected(System::RaceManager* self, u8 playerId) {
  System::RaceManagerPlayer* p = self->players[playerId];
  p->flags = static_cast<System::RaceManagerPlayerFlags>(p->flags | 0x20);
  Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(p->idx))->kartMove()->setStoppedFlags(true);
}

namespace System {
void RaceManager::disconnectPlayer(u8 playerId) {
  disconnectedPlayerCount++;
  RaceManagerPlayer* p = players[playerId];
  p->flags = static_cast<RaceManagerPlayerFlags>(p->flags | DISCONNECTED);

  u8 doneCount = countFinishedOrDisconnected();
  if (stage < 4) {
    if (raceMode->canEndRace()) {
      if (raceMode->tryEndRace(
              doneCount, RaceConfig::spInstance->mRaceScenario.mPlayerCount)) {
        stage = FINISHED_RACE;
      }
    }
  }
}
} // namespace System

static inline void addTimeMs(const System::Time& src, System::Time& dst, u32 extraMs) {
  u16 minCarry = 0;
  u16 ms = static_cast<u16>(static_cast<f32>(extraMs) + static_cast<f32>(src.mMilliseconds));
  if (ms > 999) {
    ms -= 1000;
    u8 sec = src.mSeconds;
    sec++;
    if (sec > 59) {
      sec -= 60;
      minCarry = 1;
    }
    minCarry += src.mMinutes;
    if (minCarry > 999) {
      minCarry = 999;
      sec = 59;
      ms = 999;
    }
    dst.set(minCarry, sec, ms, true);
  } else {
    dst.set(src.mMinutes, src.mSeconds, ms, true);
  }
}

static inline bool areCheckpointsSubsequent(const System::MapdataCheckPoint* cp, u16 targetId) {
  for (s32 i = 0; i < cp->nextCount(); i++) {
    if (targetId == cp->nextPoint(i)->id()) {
      return true;
    }
  }
  return false;
}

namespace System {
RaceManagerPlayer::RaceManagerPlayer(u8 playerId, u8 lapCount) {
  idx = static_cast<s8>(playerId);
  checkpointId = 0;
  raceCompletion = 0.0f;
  checkpointFactor = -1.0f;
  checkpointStartLapCompletion = 0.0f;
  lapCompletion = 0.999999f;
  position = static_cast<s8>(playerId + 1);

  if (static_cast<s8>(CourseMap::instance()->getLastKcp()) != -1) {
    currentKcp = static_cast<s8>(CourseMap::instance()->getLastKcp());
    maxKcp = static_cast<s8>(CourseMap::instance()->getLastKcp());
  } else {
    currentKcp = -1;
    maxKcp = -1;
  }

  currentLap = 0;
  maxLap = 1;
  flags = static_cast<RaceManagerPlayerFlags>(0);
  lapFinishTimes = new Time[lapCount];
  raceFinishTime = new Time(0, 0, 0);
  somethingRaceEndMessageOnline = 0;

  u8 playerIdx = static_cast<u8>(idx);
  s32 inputIdx = RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerInputIdx;
  if (inputIdx != -1) {
    kpadPlayer = &KPadDirector::spInstance->mPlayers[static_cast<u8>(inputIdx)];
  } else {
    kpadPlayer = reinterpret_cast<KPadPlayer*>(&KPadDirector::spInstance->mAIs[playerIdx]);
  }
}
} // namespace System

extern "C" void RaceinfoPlayer_init(System::RaceManagerPlayer* self) {
  self->battleScore = 0;
  u32 bit = 1U << (System::RaceManager::spInstance->random2->nextU32(10) + 1);
  *reinterpret_cast<u32*>(self->unk_4c_50) = bit;
  self->field_0x4 = bit;

  if (System::CourseMap::instance()->hasCheckPoints()) {
    const EGG::Vector3f& pos =
        Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx))->getPos();
    f32 distanceRatio;
    s16 cp = System::CourseMap::instance()->findSector(static_cast<u8>(self->idx), pos, 0, &distanceRatio, true);
    if (cp >= 0) {
      self->checkpointId = static_cast<u16>(cp);
    } else {
      self->checkpointId = 0;
    }
    self->respawn = System::CourseMap::instance()->getCheckPoint(self->checkpointId)->data()->jugemIndex;
  } else {
    self->respawn = 0;
  }

  self->frameCounter = 0;
  self->framesInFirstPlace = 0;
  self->playersAheadFlags = 0;
  self->field36_0x52 = 13;
  self->unk34 = 7;
  self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | System::IN_RACE);
}

namespace System {
void RaceManagerPlayer::endRaceEarly(u32 onlineMsg, bool estimate) {
  Time finishTime;
  if (estimate) {
    f32 target = 1.0f + static_cast<f32>(RaceManager::spInstance->getLapCount());
    if (raceCompletion > 1.0f) {
      f32 scale = target / raceCompletion;
      finishTime = RaceManager::spInstance->timerManager->timer1 * scale;
    } else {
      Time baseTime;
      if (RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
        baseTime.set(5, 0, 0, true);
      } else {
        baseTime.set(100, 0, 0, true);
      }
      f32 scale = (1.0f + target) - raceCompletion;
      if (scale < 1.0f) {
        scale = 1.0f;
      }
      if (scale > 100.0f) {
        scale = 100.0f;
      }
      finishTime = baseTime * scale;
    }
    addTimeMs(finishTime, finishTime, 17);
  } else {
    u32 r = RaceManager::spInstance->random2->nextU32(16);
    addTimeMs(RaceManager::spInstance->timerManager->timer1,
              finishTime, r);
  }
  endRace(finishTime, true, onlineMsg);
}

void RaceManagerPlayer::endRace(const Time& finishTime, bool comingLast, u32 onlineMsg) {
  playersAheadFlags = 0;
  for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    u32 f = RaceManager::spInstance->players[i]->flags;
    if ((f & FINISHED) || (f & 8)) {
      playersAheadFlags |= 1 << i;
    }
  }

  field36_0x52 = RaceManager::spInstance->finished_player_count;
  flags = static_cast<RaceManagerPlayerFlags>(flags | FINISHED);
  *raceFinishTime = finishTime;
  somethingRaceEndMessageOnline = onlineMsg;
  if (comingLast) {
    flags = static_cast<RaceManagerPlayerFlags>(flags | COMING_LAST_ANIMATION);
  }

  u8 playerIdx = static_cast<u8>(idx);
  if (RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerInputIdx != -1) {
    kpadPlayer = reinterpret_cast<KPadPlayer*>(&KPadDirector::spInstance->mAIs[playerIdx]);
  }
  fn_1_7FD5C(static_cast<u8>(idx));
  Raceinfo_endPlayerRace(RaceManager::spInstance, static_cast<u8>(idx));
}
} // namespace System

static inline u32 countLeadingZeros(u32 x) {
  return __cntlzw(x);
}

extern "C" s16 fn_1_24580(System::RaceManagerPlayer* self) {
  u32 cnt = nw4r::math::CntBit1(*reinterpret_cast<u32*>(self->unk_4c_50));
  s16 ret = 0;
  if (cnt != 0) {
    u32 m = *reinterpret_cast<u32*>(self->unk_4c_50);
    u32 lz = countLeadingZeros(m);
    u32 tz = 32 - __cntlzw((m - 1) & ~m);
    if (tz == 0 || lz == 0) {
      return 0;
    }
    ret = static_cast<s16>(31 - (lz + tz));
    if (ret > 9) {
      ret = 0;
    }
  }
  return ret;
}

extern "C" void RaceinfoPlayer_endLap(System::RaceManagerPlayer* self) {
  self->maxKcp = 0;
  System::TimerManager* tm = System::RaceManager::spInstance->timerManager;
  if (self->flags & System::FINISHED) {
    return;
  }
  if (self->flags & 8) {
    return;
  }
  self->currentLap++;
  if (!System::RaceManager::spInstance->lapCountingIsEnabled) {
    return;
  }
  if (self->currentLap <= self->maxLap) {
    return;
  }

  const EGG::Vector3f* prevPos = PlayerPointers_getPlayerPhysicsHolderPosition(
      Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx)));
  const EGG::Vector3f& pos =
      Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx))->getPos();
  u16 offsetMs = System::CourseMap::instance()->getEntryOffsetMs(self->checkpointId, pos, *prevPos);

  System::Time lapTime;
  addTimeMs(tm->timer1, lapTime, offsetMs);
  System::Time& slot = self->lapFinishTimes[self->maxLap - 1];
  slot = lapTime;
  if (tm->hasOverflowed) {
    slot.mMinutes = 0xffff;
    slot.mSeconds = 0;
    slot.mMilliseconds = 0;
  }

  if (self->maxLap >= System::RaceManager::spInstance->getLapCount()) {
    if (System::RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(self->idx)].mPlayerType ==
        System::RaceConfig::Player::TYPE_REAL_ONLINE) {
      self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | 8);
    } else {
      self->endRace(lapTime, false, 1);
      if (tm->hasOverflowed) {
        self->raceFinishTime->set(99, 59, 999, true);
      }
    }
  } else {
    self->maxLap = static_cast<u8>(self->currentLap);
  }
}

extern "C" void RaceinfoPlayer_vanish(System::RaceManagerPlayer* self) {
  self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | 0x20);
  Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx))->kartMove()->setStoppedFlags(true);
}

extern "C" void RaceinfoPlayer_disconnect(System::RaceManagerPlayer* self) {
  self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | System::DISCONNECTED);
}

extern "C" void fn_1_24918(System::RaceManagerPlayer* self, System::Time* finishTime) {
  u8 laps = System::RaceManager::spInstance->getLapCount();
  self->currentLap = laps;
  self->maxLap = laps;
  if (self->flags & 8) {
    self->endRace(*finishTime, false, 5);
  } else {
    self->endRace(*finishTime, true, 5);
    self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | 8);
  }
}

extern "C" void fn_1_249B8(System::RaceManagerPlayer* self) {
  if (self->flags & System::FINISHED) {
    return;
  }
  self->maxKcp = System::CourseMap::instance()->getLastKcp();
  self->currentLap--;
}

extern "C" System::MapdataCheckPoint* RaceinfoPlayer_updateCheckpoint(
    System::RaceManagerPlayer* self, s16 cpId, bool isOnlinePlayer, f32 distanceRatio) {
  s8 newKcp;
  u16 oldCpId = self->checkpointId;
  u16 id = static_cast<u16>(cpId);
  self->checkpointId = id;

  System::MapdataCheckPathAccessor* cpAccessor = System::CourseMap::instance()->getCheckPathAccessor();
  f32 lapProp = cpAccessor->percentIncrease();
  System::MapdataCheckPath* checkPath = CheckpathHolder_findCheckpathForCheckpoint(cpAccessor, id);
  f32 invSize = checkPath->invSize();
  f32 factor = invSize * lapProp;
  self->checkpointFactor = factor;

  f32 depth = static_cast<f32>(checkPath->getDepth());
  f32 startComp = depth * lapProp +
                  factor * static_cast<f32>(static_cast<s32>(id) - static_cast<s32>(checkPath->data()->start));
  self->checkpointStartLapCompletion = startComp;

  f32 newLapComp = startComp + distanceRatio * factor;
  f32 delta = self->lapCompletion - newLapComp;

  System::MapdataCheckPoint* newCp = System::CourseMap::instance()->getCheckPoint(self->checkpointId);
  u8 newJugem = newCp->data()->jugemIndex;
  if (static_cast<s8>(newJugem) >= 0) {
    self->respawn = static_cast<s8>(newJugem);
  }

  newKcp = static_cast<s8>(newCp->data()->lapCheck);
  System::MapdataCheckPoint* oldCp = System::CourseMap::instance()->getCheckPoint(oldCpId);

  if (isOnlinePlayer) {
    if (delta < -0.6f) {
      fn_1_249B8(self);
    } else if (delta > 0.6f) {
      RaceinfoPlayer_endLap(self);
    }
  } else {
    if (newKcp != -1) {
      if (newKcp > self->maxKcp) {
        self->maxKcp = newKcp;
      } else if (self->maxKcp == static_cast<s8>(System::CourseMap::instance()->getLastKcp())) {
        if ((newKcp == 0 && areCheckpointsSubsequent(oldCp, static_cast<u16>(cpId))) || delta > 0.95f) {
          RaceinfoPlayer_endLap(self);
        }
      }
      self->currentKcp = newKcp;
    }

    if ((static_cast<s8>(oldCp->data()->lapCheck) == 0 &&
         areCheckpointsSubsequent(newCp, oldCpId)) ||
        delta < -0.95f) {
      fn_1_249B8(self);
    }
  }

  self->lapCompletion = newLapComp;
  return newCp;
}

static inline s8 getCheckPointLapCheck(const System::MapdataCheckPoint* cp) {
  return static_cast<s8>(cp->data()->lapCheck);
}

extern "C" bool fn_1_24E58(void* self, const System::MapdataCheckPoint* cpA, const System::MapdataCheckPoint* cpB) {
  (void)self;
  u8 lastKcp = static_cast<u8>(System::CourseMap::instance()->getLastKcp());
  u8 kcpA = cpA->lastKcp();
  s8 lapA = getCheckPointLapCheck(cpA);
  u8 kcpB = cpB->lastKcp();
  s8 lapB = getCheckPointLapCheck(cpB);

  if (kcpB == kcpA) {
    return true;
  }
  if (lapA != -1 && kcpB == lapA - 1) {
    return true;
  }
  if (lapB != -1) {
    if (lapB == kcpA + 1) {
      return true;
    }
    if (lapB == 0 && kcpA == lastKcp) {
      return true;
    }
  }
  return false;
}

extern "C" void RaceinfoPlayer_update(System::RaceManagerPlayer* self) {
  bool isOnlinePlayer =
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(self->idx)].mPlayerType ==
      System::RaceConfig::Player::TYPE_REAL_ONLINE;

  if (!(self->flags & System::FINISHED)) {
    if (self->position == 1) {
      self->framesInFirstPlace++;
    }
    self->frameCounter++;
  }

  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return;
  }
  if (!(self->flags & System::IN_RACE)) {
    return;
  }
  Kart::KartObjectProxy* kart = Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx));
  u32 stateFlags = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(kart->accessor()->mKartState) + 4);
  if (stateFlags & 0x10) {
    return;
  }

  bool fullSearch = false;
  if (System::RaceConfig::spInstance->mRaceScenario.isOnline(
          System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) &&
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(self->idx)].mPlayerType ==
          System::RaceConfig::Player::TYPE_REAL_ONLINE) {
    fullSearch = true;
  }

  const EGG::Vector3f& pos =
      Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx))->getPos();
  f32 distRatio;
  s16 cpId = System::CourseMap::instance()->findSector(
      static_cast<u8>(self->idx), pos, self->checkpointId, &distRatio, fullSearch);
  if (cpId == -1) {
    return;
  }

  bool changed = false;
  if (self->checkpointFactor < 0.0f) {
    changed = true;
  } else if (self->checkpointId != cpId) {
    changed = true;
  }

  System::MapdataCheckPoint* cp;
  if (changed) {
    cp = RaceinfoPlayer_updateCheckpoint(self, cpId, isOnlinePlayer, distRatio);
  } else {
    cp = System::CourseMap::instance()->getCheckPoint(self->checkpointId);
  }

  self->raceCompletion = static_cast<f32>(self->currentLap) +
                         (self->checkpointStartLapCompletion + self->checkpointFactor * distRatio);
  const f32 MAX_LAP_COMPLETION = 0.99999f;
  if (self->raceCompletion > static_cast<f32>(self->currentLap) + MAX_LAP_COMPLETION) {
    self->raceCompletion = static_cast<f32>(self->currentLap) + MAX_LAP_COMPLETION;
  }
  if (self->raceCompletion > self->raceCompletionMax) {
    self->raceCompletionMax = self->raceCompletion;
  }

  if (isBattleGameMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
    return;
  }

  EGG::Vector3f bodyFront;
  Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx))->getBodyFront(bodyFront);
  if (bodyFront.x == 0.0f && bodyFront.z == 0.0f) {
    return;
  }

  EGG::Vector2f frontXZ(bodyFront.x, bodyFront.z);
  frontXZ.normalise();
  if (System::CourseMap::instance()->getStage()->data()->mLapCount == 0) {
    return;
  }

  const EGG::Vector2f& dir = cp->dir();
  f32 fy = frontXZ.y;
  f32 fx = frontXZ.x;
  bool isForward = dir.x * fx + dir.y * fy > -0.5f;
  if (isForward) {
    self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags & ~System::DRIVING_WRONG_WAY);
  } else {
    self->flags = static_cast<System::RaceManagerPlayerFlags>(self->flags | System::DRIVING_WRONG_WAY);
  }
}

extern "C" void fn_1_252E4() {}

extern "C" void fn_1_252E8(System::RaceManagerPlayer* self) {
  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return;
  }
  if (!(self->flags & System::IN_RACE)) {
    return;
  }
  Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(self->idx));
}

extern "C" void RaceinfoPlayer_copyCPUInputs(System::RaceManagerPlayer* self, const System::KPadRaceInputState* input) {
  reinterpret_cast<KPadPlayerV*>(self->kpadPlayer)->setInputState(input);
}

static inline bool isTimeValid(const System::Time* t) {
  return t->mIsValid;
}

static inline void subtractTime(System::Time* out, const System::Time& cur, const System::Time& prev) {
  s32 minCarry = 0;
  s32 secCarry = 0;
  s32 ms = cur.mMilliseconds - prev.mMilliseconds;
  if (ms < 0) {
    secCarry = -1;
    ms += 1000;
  }
  secCarry += (cur.mSeconds - prev.mSeconds);
  if (secCarry < 0) {
    minCarry = -1;
    secCarry += 60;
  }
  minCarry += (cur.mMinutes - prev.mMinutes);
  if (minCarry < 0) {
    minCarry = 0;
    secCarry = 0;
    ms = 0;
  }
  volatile System::Time* result = out;
  result->mIsValid = true;
  result->mMinutes = minCarry;
  result->mSeconds = secCarry;
  result->mMilliseconds = ms;
}

namespace System {
void RaceManagerPlayer::getLapSplit(u8 lap, Time* split) const {
  if (lap < 2) {
    *split = lapFinishTimes[0];
    return;
  }

  if (RaceManager::spInstance->timerManager->hasOverflowed) {
    split->set(99, 59, 999, true);
    return;
  }

  subtractTime(split, lapFinishTimes[lap - 1], lapFinishTimes[lap - 2]);

  Time* times = static_cast<const volatile RaceManagerPlayer*>(this)->lapFinishTimes;
  if (!isTimeValid(&times[lap - 1]) || !isTimeValid(&times[lap - 2])) {
    split->mMinutes = 0xffff;
    split->mSeconds = 0;
    split->mMilliseconds = 0;
  }
}
} // namespace System

void System::TimerManager::reset() {
  timer2.set(0, 0, 0, true);
  timer1.set(0, 0, 0, true);
  raceHasStarted = false;
  hasOverflowed = false;
  u32 tick = OSGetTick();
  random.setSeed(tick);
  timer3.set(0, 0, 0, true);
  timerIsReversed = false;
  raceDurationMillis = 29999995;
  frameCounter = 0;
}

static inline f32 getFrameSize60() {
  return System::SystemManager::sInstance->mFrameSize60;
}

static inline u32 getRandomFrameOffsetMs(System::TimerManager* self) {
  return self->random.nextU32(static_cast<u32>(getFrameSize60() - 1e-9f));
}

void System::TimerManager::update() {
  if (!raceHasStarted) {
    return;
  }
  u16 min;
  u8 sec;
  u16 ms;
  u32 jitter;
  if (hasOverflowed) {
    jitter = 0;
  } else {
    jitter = getRandomFrameOffsetMs(this);
  }

  f32 frameSize = System::SystemManager::sInstance->mFrameSize60;
  u32 totalMs = static_cast<u32>(static_cast<f32>(frameCounter) * frameSize);
  if (totalMs > raceDurationMillis) {
    hasOverflowed = true;
  }
  if (hasOverflowed) {
    min = 99;
    sec = 59;
    ms = 999;
  } else {
    min = static_cast<u16>((1.0f / 60000.0f) * static_cast<f32>(totalMs));
    u32 rem = static_cast<u32>(static_cast<f32>(totalMs) - 60000.0f * static_cast<f32>(min));
    sec = static_cast<u8>(0.001f * static_cast<f32>(rem));
    ms = static_cast<u16>(static_cast<u32>(static_cast<f32>(rem) - 1000.0f * static_cast<f32>(sec)));
  }

  timer1.set(min, sec, ms, true);

  if (timerIsReversed) {
    System::Time tmp;
    addTimeMs(timer1, tmp, jitter);
    subtractTime(&timer2, timer3, tmp);
  } else {
    addTimeMs(timer1, timer2, jitter);
  }

  if (!hasOverflowed) {
    frameCounter++;
  }
}

namespace System {
void RaceManager::getTime(Time* time) const {
  if (timerManager != nullptr) {
    const Time& current = timerManager->timer2;
    volatile Time* result = time;
    result->mMinutes = current.mMinutes;
    result->mSeconds = current.mSeconds;
    result->mMilliseconds = current.mMilliseconds;
    result->mIsValid = current.mIsValid;
    if (static_cast<const volatile RaceManager*>(this)->timerManager->isTimeUp()) {
      time->mMinutes = 0xffff;
      time->mSeconds = 0;
      time->mMilliseconds = 0;
    }
  } else {
    time->set(0, 0, 0, true);
  }
}
} // namespace System

namespace System {
bool RaceModeTimeAttack::canEndRace() {
  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return 0;
  }
  const System::RaceConfig::Player* players = System::RaceConfig::spInstance->mRaceScenario.mPlayers;
  for (u8 i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (players[i].mPlayerType == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      if (!(System::RaceManager::spInstance->players[i]->flags & System::FINISHED)) {
        return 0;
      }
    }
  }
  return 1;
}
} // namespace System

namespace System {
void RaceMode::endRace() {
  for (u8 i = 0; i < RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    if (!(RaceManager::spInstance->players[i]->flags & FINISHED)) {
      raceManager->players[i]->endRaceEarly(2, true);
    }
  }
}

void RaceMode::calc() {
  if (!CourseMap::instance()->hasCheckPoints()) {
    return;
  }
  calcPosition();
}

MapdataJugemPoint* RaceMode::getJugemPoint(u8 playerId) {
  s8 respawn = raceManager->players[playerId]->respawn;
  if (respawn < 0) {
    respawn = 0;
  }
  return CourseMap::instance()->getJugemPoint(static_cast<u16>(respawn));
}
} // namespace System

namespace System {
bool RaceModeGrandPrix::canEndRace() {
  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return 0;
  }
  s8 hudId = System::RaceConfig::spInstance->getHudPlayerId(0);
  if (hudId < 0) {
    return 0;
  }
  return (System::RaceManager::spInstance->players[static_cast<u8>(hudId)]->flags & System::FINISHED) != 0;
}
} // namespace System

namespace System {
void RaceModeGrandPrix::calc() {
  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return;
  }
  calcPosition();
}
} // namespace System

namespace System {
bool RaceModeVs::canEndRace() {
  if (!System::CourseMap::instance()->hasCheckPoints()) {
    return 0;
  }
  System::RaceConfig* rc = System::RaceConfig::spInstance;
  if (rc->mRaceScenario.mSettings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_COMPETITION) {
    s8 hudId = rc->getHudPlayerId(0);
    if (hudId < 0) {
      return 0;
    }
    return (System::RaceManager::spInstance->players[static_cast<u8>(hudId)]->flags & System::FINISHED) != 0;
  }

  u8 count = rc->mRaceScenario.mPlayerCount;
  const System::RaceConfig::Player* players;
  System::RaceManager* rm;
  u8 unfinishedCount = 0;
  bool hasUnfinishedLocal = false;
  if (count == 1) {
    return (System::RaceManager::spInstance->players[0]->flags & System::FINISHED) != 0;
  }

  players = rc->mRaceScenario.mPlayers;
  rm = System::RaceManager::spInstance;

  for (s32 i = 0; i < count; i++) {
    u8 playerId = rm->player_id_in_each_position[static_cast<u8>(count - i) - 1];
    bool stillGoing = false;
    if (!(rm->players[playerId]->flags & System::FINISHED)) {
      System::RaceConfig::Settings::CameraMode camMode = rc->mRaceScenario.mSettings.mCameraMode;
      if (camMode >= System::RaceConfig::Settings::CAMERA_MODE_TITLE_ONE_PLAYER &&
          camMode <= System::RaceConfig::Settings::CAMERA_MODE_TITLE_FOUR_PLAYER) {
        stillGoing = true;
      } else {
        unfinishedCount++;
        if (players[playerId].mPlayerType ==
            System::RaceConfig::Player::TYPE_REAL_LOCAL) {
          hasUnfinishedLocal = true;
        }
        stillGoing = hasUnfinishedLocal && unfinishedCount > 1;
      }
    }
    if (stillGoing) {
      return 0;
    }
  }
  return 1;
}
} // namespace System

extern "C" u32 Raceinfo_canRaceEnd(System::RaceManager* self) {
  return self->raceMode->canEndRace();
}

extern "C" void* Raceinfo_getJGPTHolder(System::RaceManager* self, u8 playerId) {
  return self->raceMode->getJugemPoint(playerId);
}

namespace System {
bool RaceManager::isAtLeastStage(RaceStage minimumStage) {
  return stage >= minimumStage;
}
} // namespace System

extern "C" u8 fn_1_25E94(System::RaceManager* self, u8 playerId) {
  const u16 TEAM_START_POINT_COUNT = 6;
  System::RaceConfig::Player* players =
      static_cast<System::RaceConfig* volatile&>(System::RaceConfig::spInstance)->mRaceScenario.mPlayers;
  System::BattleTeam team = players[playerId].mTeam;
  u8 sameTeamBefore = 0;
  for (u8 i = 0; i < playerId; i++) {
    if (team == players[i].mTeam) {
      sameTeamBefore++;
    }
  }
  s32 base = 0;
  if (team == 1) {
    base = TEAM_START_POINT_COUNT;
  }
  return static_cast<u8>(base + (static_cast<u8>(self->battleKtptStart) + sameTeamBefore) %
                                    TEAM_START_POINT_COUNT);
}

extern "C" void Raceinfo_getInitialPosAndRotForPlayer(System::RaceManager* self, EGG::Vector3f* pos,
                                                      EGG::Vector3f* rot, u8 playerId) {
  u8 placement;
  u8 startPointIdx;
  u8 playerCount;

  switch ((System::RaceConfig::Settings::GameMode)(u32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE: {
    placement = 1;
    playerCount = 1;
    if (getCourseStartPointCount(System::CourseMap::instance()) <= 1) {
      startPointIdx = 0;
    } else {
      startPointIdx = 0;
      u8 targetIdx = fn_1_25E94(self, playerId);
      s32 index;
      for (u8 i = 0; (index = i, index < getCourseStartPointCount(System::CourseMap::instance()));
           i++) {
        if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(i)) == targetIdx) {
          startPointIdx = i;
          break;
        }
      }
    }
    break;
  }
  case System::RaceConfig::Settings::GAMEMODE_AWARDS: {
    placement = 1;
    playerCount = 1;
    s32 maxP = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == System::RaceConfig::Settings::CAMERA_MODE_LOSS ? 6 : 3;
    if (playerId < maxP) {
      startPointIdx = playerId;
    } else {
      startPointIdx = 0;
    }
    break;
  }
  case System::RaceConfig::Settings::GAMEMODE_CREDITS:
    startPointIdx = playerId;
    placement = 1;
    playerCount = 1;
    break;
  case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
  case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    placement = 1;
    playerCount = 1;
    startPointIdx = 0;
    break;
  case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(0)) == -1) {
      startPointIdx = 0;
      playerCount = static_cast<s8>(System::RaceConfig::spInstance->mRaceScenario.mPlayerCount);
      placement = static_cast<u8>(playerCount - playerId + 1);
    } else {
      placement = 1;
      playerCount = 1;
      s32 index;
      for (u8 i = 0; (index = i, index < getCourseStartPointCount(System::CourseMap::instance()));
           i++) {
        if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(i)) == playerId) {
          startPointIdx = playerId;
          break;
        }
      }
    }
    break;
  default:
    playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
    startPointIdx = 0;
    placement = static_cast<u8>(self->players[playerId]->position);
    break;
  }

  System::MapdataStartPoint* sp = System::CourseMap::instance()->getStartPoint(startPointIdx);
  if (sp != nullptr) {
    Holder_KTPT_calcCoordinates(sp, pos, rot, placement, playerCount);
  } else {
    pos->z = 0.0f;
    pos->y = 0.0f;
    pos->x = 0.0f;
    rot->x = 1.0f;
    rot->y = 0.0f;
    rot->z = 0.0f;
  }
}

extern "C" System::MapdataStartPoint* Raceinfo_getKTPTHolder(System::RaceManager* self, u8 playerId) {
  u8 startPointIdx = 0;
  switch ((System::RaceConfig::Settings::GameMode)(u32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
    if (getCourseStartPointCount(System::CourseMap::instance()) <= 1) {
      startPointIdx = 0;
    } else {
      startPointIdx = 0;
      u8 targetIdx = fn_1_25E94(self, playerId);
      s32 index;
      for (u8 i = 0; (index = i, index < getCourseStartPointCount(System::CourseMap::instance()));
           i++) {
        if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(i)) == targetIdx) {
          startPointIdx = i;
          break;
        }
      }
    }
    break;
  case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(0)) == -1) {
      startPointIdx = 0;
    } else {
      s32 index;
      for (u8 i = 0; (index = i, index < getCourseStartPointCount(System::CourseMap::instance()));
           i++) {
        if (getStartPointPlayerIndex(System::CourseMap::instance()->getStartPoint(i)) == playerId) {
          startPointIdx = i;
          break;
        }
      }
    }
    break;
  case System::RaceConfig::Settings::GAMEMODE_AWARDS: {
    s32 maxP = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == System::RaceConfig::Settings::CAMERA_MODE_LOSS ? 6 : 3;
    if (playerId < maxP) {
      startPointIdx = playerId;
    } else {
      startPointIdx = 0;
    }
    break;
  }
  case System::RaceConfig::Settings::GAMEMODE_CREDITS:
    startPointIdx = playerId;
    break;
  case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
  case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    startPointIdx = 0;
    break;
  default:
    startPointIdx = 0;
    break;
  }
  return System::CourseMap::instance()->getStartPoint(startPointIdx);
}

extern "C" u8 Raceinfo_getStartENPT(System::RaceManager* self, u8 playerId) {
  u8 result = 0;
  switch ((System::RaceConfig::Settings::GameMode)(u32)
              System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE:
    result = *reinterpret_cast<u8*>(reinterpret_cast<u8*>(Raceinfo_getKTPTHolder(self, playerId)) + 4);
    break;
  case System::RaceConfig::Settings::GAMEMODE_AWARDS:
    result = *reinterpret_cast<u8*>(reinterpret_cast<u8*>(Raceinfo_getKTPTHolder(self, playerId)) + 4);
    break;
  case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
    result = *reinterpret_cast<u8*>(reinterpret_cast<u8*>(Raceinfo_getKTPTHolder(self, playerId)) + 4);
    break;
  case System::RaceConfig::Settings::GAMEMODE_CREDITS:
    result = System::CourseMap::instance()->getEnemyPath(playerId)->data()->start;
    break;
  }
  return result;
}

namespace System {
KrtFile** RaceManager::getKrtFile() {
  KrtFile** files;

  if (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode !=
      RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
    return nullptr;
  } else {
    RaceModeGrandPrix* raceModeGP = static_cast<RaceModeGrandPrix*>(raceMode);
    files = raceModeGP->krtFile;
    return (files[0] != nullptr) ? files : nullptr;
  }
}

static inline s8 getPlayerInputIdx(u8 idx) {
  return System::RaceConfig::spInstance->mRaceScenario.mPlayers[idx].mPlayerInputIdx;
}

void RaceManagerPlayer::updateGpRankScore() {
  s32 raceStarRankScore = 0;
  KrtFile** krtFile = RaceManager::spInstance->getKrtFile();

  if (krtFile == nullptr ||
      RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(idx)].mPlayerType !=
          RaceConfig::Player::TYPE_REAL_LOCAL) {
    unk34 = 7;
    return;
  }

  s32 courseId;
  s32 engineClass = RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass;
  courseId = RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  KrtFile* f = krtFile[0];
  s32 krtTime = (f != nullptr) ? f->entries[courseId][engineClass] : 0;

  raceStarRankScore += 1000.0f * static_cast<f32>(static_cast<s32>(krtTime - frameCounter)) / static_cast<f32>(krtTime);
  raceStarRankScore += static_cast<u32>(framesInFirstPlace * 150) / static_cast<u32>(krtTime);

  u8* gp0 = reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats);
  if (gp0[0] != 0) {
    raceStarRankScore += 25;
  }

  u16 miniturbos = static_cast<u16>(*reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats) + 4));
  raceStarRankScore += miniturbos * 2;

  u16 hitOthers = static_cast<u16>(*reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->raceStats) + 8));
  raceStarRankScore += hitOthers * 5;

  u32 offroad = *reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats) + 8);
  raceStarRankScore -= offroad / 3;

  u16 wallCol = static_cast<u16>(*reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats) + 0x0c));
  raceStarRankScore -= wallCol * 20;

  u16 objCol = static_cast<u16>(*reinterpret_cast<u32*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats) + 0x10));
  raceStarRankScore -= objCol * 30;

  u16 oob = static_cast<u16>(
      Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats->oobCount);
  raceStarRankScore -= oob * 70;

  u8 rawInputIdx = static_cast<u8>(
      RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(idx)].mPlayerInputIdx);
  s32 playerInputIdx = static_cast<s8>(rawInputIdx);
  if (playerInputIdx != -1) {
    if (KPadDirector::spInstance->mPlayers[static_cast<u8>(playerInputIdx)].getControlSource() ==
        CONTROL_SOURCE_CORE) {
      raceStarRankScore += 10;
    }
  }
  if (playerInputIdx != -1) {
    if (KPadDirector::spInstance->mPlayers[static_cast<u8>(playerInputIdx)].getDriftIsAuto()) {
      raceStarRankScore += 25;
    }
  }

  u16 aiBonus = *reinterpret_cast<u16*>(
      reinterpret_cast<u8*>(Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(idx))->kartSettings()->gpStats) + 0x18);
  raceStarRankScore += aiBonus;

  if (raceStarRankScore < -50) {
    raceStarRankScore = -50;
  }
  if (raceStarRankScore > 250) {
    raceStarRankScore = 250;
  }

  RaceConfig::spInstance->mMenuScenario.mPlayers[static_cast<u8>(idx)].mGpRankScore +=
      static_cast<s16>(raceStarRankScore);
}
} // namespace System

static inline void addCappedU32(u32& dst, u32 delta) {
  if (dst >= 99999) {
    return;
  }
  u64 v = dst + delta;
  if (v > 99999) {
    v = 99999;
  }
  dst = v;
}

static inline void incrementVehicleCount(u8* license, u8 playerIdx) {
  System::VehicleId vehicleId =
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mVehicleId;
  u16& count = reinterpret_cast<u16*>(license + 0x92fc)[vehicleId];
  if (count < 0xffff) {
    count++;
  }
}

static inline void incrementCourseCount(u8* license) {
  System::CourseId courseId = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  u16& count = reinterpret_cast<u16*>(license + 0x9344)[courseId];
  if (count < 0xffff) {
    count++;
  }
}

static inline void addCappedF32(f32& dst, u32 delta) {
  if (dst < 1000000000.0f) {
    f32 v = dst + static_cast<f32>(delta);
    if (v > 1000000000.0f) {
      v = 1000000000.0f;
    }
    dst = v;
  }
}

extern "C" void fn_1_268D0(System::RaceManagerPlayer* self, u8* license) {
  u8 playerIdx = static_cast<u8>(self->idx);
  s8 inputIdx = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerInputIdx;
  System::KPadPlayer* kpad = nullptr;
  if (inputIdx >= 0) {
    kpad = &System::KPadDirector::spInstance->mPlayers[static_cast<u8>(inputIdx)];
  }

  Kart::RaceStats stats =
      *Kart::KartObjectManager::spInstance->getObject(playerIdx)->kartSettings()->raceStats;
  const f32 UNITS_TO_KILOMETERS = 1e-5f;
  u32 dist = static_cast<u32>(stats.distanceTraveled * UNITS_TO_KILOMETERS + 0.5f);
  u32 distFirst = static_cast<u32>(stats.distanceInFirst * UNITS_TO_KILOMETERS + 0.5f);

  switch ((System::RaceConfig::Settings::GameMode)(u32)
              System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
  case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
  case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS: {
    u32& raceCount = *reinterpret_cast<u32*>(license + 0x9294);
    if (raceCount < 99999) {
      raceCount++;
    }
    if (kpad != nullptr && kpad->getControlSource() == System::CONTROL_SOURCE_CORE) {
      u32& wheelRaceCount = *reinterpret_cast<u32*>(license + 0x929c);
      if (wheelRaceCount < 99999) {
        wheelRaceCount++;
      }
    }
    if (self->position == 1) {
      u32& firstCount = *reinterpret_cast<u32*>(license + 0x92b8);
      if (firstCount < 99999) {
        firstCount++;
      }
    }
    incrementCourseCount(license);
    addCappedF32(*reinterpret_cast<f32*>(license + 0x92c0), distFirst);
    addCappedF32(*reinterpret_cast<f32*>(license + 0x92c4), dist);
    break;
  }
  case System::RaceConfig::Settings::GAMEMODE_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE:
  case System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE: {
    u32& battleCount = *reinterpret_cast<u32*>(license + 0x9298);
    if (battleCount < 99999) {
      battleCount++;
    }
    if (kpad != nullptr && kpad->getControlSource() == System::CONTROL_SOURCE_CORE) {
      u32& wheelBattleCount = *reinterpret_cast<u32*>(license + 0x92a0);
      if (wheelBattleCount < 99999) {
        wheelBattleCount++;
      }
    }
    incrementCourseCount(license);
    break;
  }
  }

  addCappedF32(*reinterpret_cast<f32*>(license + 0x92bc), dist);
  addCappedF32(*reinterpret_cast<f32*>(license + 0x92c4), dist);

  addCappedU32(*reinterpret_cast<u32*>(license + 0x92ac), 0);
  addCappedU32(*reinterpret_cast<u32*>(license + 0x92b0), *reinterpret_cast<u32*>(stats._08 + 4));
  addCappedU32(*reinterpret_cast<u32*>(license + 0x92b4), stats.trickCount);

  System::CharacterId charId =
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[static_cast<u8>(self->idx)].mCharacterId;
  s32 charSlot = charId;
  if (isMii(charId)) {
    charSlot = 24;
  }
  u16& charCount = reinterpret_cast<u16*>(license + 0x92ca)[charSlot];
  if (charCount < 0xffff) {
    charCount++;
  }

  incrementVehicleCount(license, static_cast<u8>(self->idx));
}

extern "C" void fn_1_26DDC(System::RaceManager* self) {
  self->raceMode->vf28();
}

namespace System {
void RaceMode::vf28() {}

KmgFile::~KmgFile() {}
} // namespace System
