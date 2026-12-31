// The manager of the drivers that are drawn on the karts.

// The ghost file in fn_1_27D268 is only placed correctly on the stack with this. It matches, but there
// is no proof that the original did it this way.
#pragma legacy_struct_alignment off

#define EGG_VECTOR3F_DESTRUCTOR // the array of vectors in the manager needs it

#include "driver/DriverManager.hpp"

#include "geo/BoxColManager.hpp"
#include "kart/KartObjectManager.hpp"
#include "model/AwardsMgr.hpp"
#include "system/HomeMenuMgr.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"
#include "system/SaveDataManager.hpp"

typedef System::RaceConfig::Settings Settings;

// TODO: rename these to class members once the files that use them by address do.
extern "C" {
void RaceGlobals_init();
void DriverMgr_initiateDriverControllerBoneNames();
void fn_1_2BD844(Driver* driver, u32 arg);
void fn_1_2C04E4(Driver* driver, f32 distance);
void fn_1_2C0584(Driver* driver, f32 distance);
void fn_1_2C23D0(Driver* driver);
f32 PSVECSquareDistance(const Vec* a, const Vec* b);

s32 fn_1_27CDEC(u32 playerIdx);
s32 fn_1_27CFC4(u32 playerIdx);
s32 fn_1_27D098(u32 playerIdx);
s32 fn_1_27D118(u32 playerIdx);
bool fn_1_27D634(DriverManager* self, const EGG::Vector3f& pos, s32 playerIdx, s32 frames, s32 minIdle);
}

static const u32 sMiiColors[12] = {
    0xB40000FF, 0xF08228FF, 0xFFD200FF, 0x96CD01FF,
    0x008223FF, 0x053CAAFF, 0x3C96F0FF, 0xFF87A5FF,
    0x5A0569FF, 0x543708FF, 0xE0E0E0FF, 0x2D2D23FF,
};

static s32 sTimeTrialResult[2] = {DriverManager::RESULT_NONE, 0};
// Last position with a good result, for each number of players
static s32 sGoodPositions[12] = {
    1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 5, 5,
};

// Element of one of the arrays per player. With plain indexing the compiler shares the address between
// the arrays, which the original does not do. How it was written there is unknown.
template <class T, class Index> static inline T& element(T* array, Index index) {
  return *(T*)&array[index];
}

DriverManager* DriverManager::spInstance;
extern "C" {
bool lbl_1_bss_585C; // the drivers do not move
}

template <> EGG::TDisposer<DriverManager>::~TDisposer() {
  DriverManager::destroyInstance();
}

// 0x8078c9e8
extern "C" DriverManager* PlayerModels_initStatic() {
  if (DriverManager::spInstance == nullptr) {
    DriverManager::spInstance = new DriverManager();
  }
  return DriverManager::spInstance;
}

// 0x8078ca38
extern "C" void fn_1_27C684() {
  DriverManager::destroyInstance();
}

// 0x8078ca5c
DriverManager::DriverManager() {
  RaceGlobals_init();
  DriverMgr_initiateDriverControllerBoneNames();
  for (s32 i = 0; i < DRIVER_COUNT; i++) {
    mDrivers[i] = nullptr;
    mLookAtTargets[i] = nullptr;
    mIdleTimers[i] = 0;
    mLookAtTimers[i] = 0;
  }
  const Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
  if (settings.mGameMode == Settings::GAMEMODE_AWARDS && settings.mCameraMode != Settings::CAMERA_MODE_UNK_11 &&
      settings.mCameraMode != Settings::CAMERA_MODE_LOSS) {
    mIsAwards = true;
    AwardsMgr::createInstance();
  } else {
    mIsAwards = false;
  }
  u8 count = System::RaceConfig::spInstance->mRaceScenario.getPlayerCount();
  for (u8 i = 0; i < count; i++) {
    mPositions[i] = System::RaceManager::spInstance->getPlayer(i)->position;
  }
  mWinningTeam = TEAM_UNKNOWN;
  for (s32 i = 0; i < RECORD_COUNT; i++) {
    System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
    const System::License::LeaderboardEntry* entry =
        license->getCourseLeaderboardEntry(i, System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId);
    if (entry != nullptr && entry->mTime.isValid()) {
      mHasRecord[i] = true;
      mRecords[i] = entry->mTime;
    } else {
      mHasRecord[i] = false;
    }
  }
  mFocusedPlayer = DRIVER_COUNT;
  for (s32 i = 0; i < DRIVER_COUNT; i++) {
    mResults[i] = RESULT_NONE;
  }
}

// 0x8078ce24
DriverManager::~DriverManager() {
  for (s32 i = 0; i < DRIVER_COUNT; i++) {
    if (mDrivers[i] != nullptr) {
      fn_1_2C23D0(mDrivers[i]);
    }
  }
  if (mIsAwards) {
    AwardsMgr::destroyInstance();
  }
  lbl_1_bss_585C = false;
}

inline s32 DriverManager::getResult(u32 playerIdx) {
  s32& result = mResults[(u8)playerIdx];
  if (result == RESULT_NONE) {
    result = fn_1_27CDEC(playerIdx);
  }
  return result;
}

extern "C" {

// 0x8078cf38, favourite colour of a Mii
u32 fn_1_27CB84(DriverManager*, u32 color) {
  return sMiiColors[color];
}

// 0x8078cf4c
void DriverMgr_setController(DriverManager* self, u8 playerIdx, Driver* driver) {
  self->mDrivers[playerIdx] = driver;
}

// 0x8078cf5c
void fn_1_27CBA8(DriverManager*, Driver* driver) {
  fn_1_2C04E4(driver, 4000.0f);
  fn_1_2C0584(driver, 40000.0f);
}

// 0x8078cfa4
s32 fn_1_27CBF0(u32 playerIdx) {
  return DriverManager::spInstance->getResult(playerIdx);
}

// 0x8078d1a0
s32 fn_1_27CDEC(u32 playerIdx) {
  const Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
  if (settings.mModeFlags & Settings::MODE_FLAG_COMPETITION) {
    return fn_1_27D098(playerIdx);
  }
  switch (settings.getGameMode()) {
  case Settings::GAMEMODE_MISSION_TOURNAMENT:
    return DriverManager::RESULT_WIN;
  default:
    return fn_1_27D118(playerIdx);
  case Settings::GAMEMODE_GRAND_PRIX:
  case Settings::GAMEMODE_VS_RACE:
  case Settings::GAMEMODE_PRIVATE_VS:
  case Settings::GAMEMODE_PUBLIC_VS:
    return fn_1_27CFC4(playerIdx);
  case Settings::GAMEMODE_TIME_TRIAL:
  case Settings::GAMEMODE_GHOST_RACE:
    return fn_1_27D098(playerIdx);
  }
}

// 0x8078d378, result of a versus race
s32 fn_1_27CFC4(u32 playerIdx) {
  u8 position = System::RaceManager::spInstance->getPlayer(playerIdx)->position;
  int count = Kart::KartObjectManager::spInstance->getCount();
  if (RaceGlobals::isOnline && !System::RaceManager::spInstance->isAtLeastStage((System::RaceStage)4)) {
    u8 saved = DriverManager::spInstance->mPositions[playerIdx];
    if (saved > position) {
      position = saved;
    }
  }
  if (position == 1) {
    return DriverManager::RESULT_WIN;
  }
  return position <= sGoodPositions[count - 1] ? DriverManager::RESULT_GOOD : DriverManager::RESULT_LOSS;
}

// 0x8078d44c, result of a time trial
s32 fn_1_27D098(u32 playerIdx) {
  if (Kart::KartObjectManager::spInstance->getObject(playerIdx)->isGhost()) {
    return DriverManager::RESULT_WIN;
  }
  System::RaceConfig::Player::Type type =
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerType;
  s32 result = sTimeTrialResult[0];
  if (type == System::RaceConfig::Player::TYPE_CPU) {
    result = DriverManager::RESULT_NONE;
  }
  return result;
}

// 0x8078d4c0
void fn_1_27D10C(s32 result) {
  sTimeTrialResult[0] = result;
}

// 0x8078d4cc, result of a battle
s32 fn_1_27D118(u32 playerIdx) {
  DriverManager* manager = DriverManager::spInstance;
  if (manager->mWinningTeam == DriverManager::TEAM_UNKNOWN) {
    s32 redScore = 0;
    s32 blueScore = 0;
    s32 redBest = 0;
    s32 blueBest = 0;
    s32 count = System::RaceConfig::spInstance->mRaceScenario.getPlayerCount();
    for (s32 i = 0; i < count; i++) {
      s32 score = System::RaceManager::spInstance->getPlayer(i)->getBattleScore();
      if (System::RaceConfig::spInstance->mRaceScenario.playerAt(i).mTeam == System::BATTLE_TEAM_RED) {
        redScore += score;
        if (score > redBest) {
          redBest = score;
        }
      }
      if (System::RaceConfig::spInstance->mRaceScenario.playerAt(i).mTeam == System::BATTLE_TEAM_BLUE) {
        blueScore += score;
        if (score > blueBest) {
          blueBest = score;
        }
      }
    }
    if (redScore > blueScore) {
      manager->mWinningTeam = System::BATTLE_TEAM_RED;
      manager->mBestScore = redBest;
    } else if (redScore < blueScore) {
      manager->mWinningTeam = System::BATTLE_TEAM_BLUE;
      manager->mBestScore = blueBest;
    } else {
      manager->mWinningTeam = DriverManager::TEAM_DRAW;
    }
  }
  u32 winner = manager->mWinningTeam;
  if (winner == DriverManager::TEAM_DRAW) {
    return DriverManager::RESULT_DRAW;
  }
  u32 team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mTeam;
  if (winner == team) {
    u16 score = System::RaceManager::spInstance->getPlayer(playerIdx)->getBattleScore();
    u16 best = manager->mBestScore;
    return score < best; // RESULT_WIN for the best player
  }
  return DriverManager::RESULT_LOSS;
}

// 0x8078d614
s32 fn_1_27D260() {
  return DriverManager::RESULT_WIN;
}

static inline void copyFinishTime(System::Time* out, u8 playerIdx) {
  *out = *System::RaceManager::spInstance->getPlayer(playerIdx)->raceFinishTime;
}

// 0x8078d61c, result against the ghost
s32 fn_1_27D268(s32 playerIdx) {
  if (Kart::KartObjectManager::spInstance->getObject(playerIdx)->isGhost()) {
    return DriverManager::RESULT_GOOD;
  }
  System::Time time;
  copyFinishTime(&time, playerIdx);
  System::GhostFile ghost;
  ghost.read(*System::RaceConfig::spInstance->mRaceScenario.mGhost);
  System::Time ghostTime = ghost.mRaceTime;
  bool hasWon = time <= ghostTime;
  s32 result = DriverManager::RESULT_LOSS;
  if (hasWon) {
    result = DriverManager::RESULT_WIN;
  }
  return result;
}

// 0x8078d784
void fn_1_27D3D0(DriverManager* self, u32 arg) {
  for (s32 i = 0; i < DriverManager::DRIVER_COUNT; i++) {
    if (self->mDrivers[i] != nullptr) {
      fn_1_2BD844(self->mDrivers[i], arg);
    }
  }
}

// 0x8078d7e8
void fn_1_27D434(DriverManager* self) {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode != Settings::CAMERA_MODE_REPLAY) {
    sTimeTrialResult[0] = DriverManager::RESULT_NONE;
  }
  if (self->mIsAwards) {
    AwardsMgr::sInstance->init();
  }
}

static inline bool isInRange(const EGG::Vector3f& pos, Kart::KartObjectProxy* kart, f32 squaredRadius) {
  return PSVECSquareDistance((const Vec*)&pos, (const Vec*)&kart->getPos()) < squaredRadius;
}

// 0x8078d824
void PlayerModels_update(DriverManager* self) {
  for (s32 i = 0; i < DriverManager::DRIVER_COUNT; i++) {
    Driver* driver = element(self->mDrivers, (u32)i);
    if (driver != nullptr) {
      if (driver->isLookAtActive()) {
        element(self->mIdleTimers, (u32)i) = 0;
      } else {
        element(self->mIdleTimers, (u32)i)++;
      }
      if (element(self->mLookAtTimers, (u32)i)-- > 0) {
        driver->setLookAtPos((const Vec&)*element(self->mLookAtTargets, (u32)i));
      } else if (element(self->mLookAtTargets, (u32)i) != nullptr) {
        element(self->mLookAtTargets, (u32)i) = nullptr;
        driver->stopLookAt();
      }
    }
  }
  if (self->mIsAwards) {
    AwardsMgr::sInstance->calc();
  }
  u8 count = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
  for (u8 i = 0; i < count; i++) {
    System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer(i);
    if ((player->flags & System::FINISHED) == 0) {
      self->mPositions[i] = player->position;
    }
  }
}

// 0x8078d980, a driver looks at the target from now on
void fn_1_27D5CC(DriverManager* self, s32 playerIdx, const EGG::Vector3f* target, s32 frames) {
  Driver* driver = self->mDrivers[playerIdx];
  self->mLookAtTargets[playerIdx] = target;
  driver->startLookAt((const Vec&)*target);
  element(self->mLookAtTimers, playerIdx) = frames;
}

// 0x8078d9e8, like lookAt() with a copy of the point
bool fn_1_27D634(DriverManager* self, const EGG::Vector3f& pos, s32 playerIdx, s32 frames, s32 minIdle) {
  if (self->mIdleTimers[playerIdx] >= minIdle) {
    self->mLookAtPositions[playerIdx] = pos;
    fn_1_27D5CC(self, playerIdx, &self->mLookAtPositions[playerIdx], frames);
    return true;
  }
  return false;
}
}

// 0x8078da90
bool DriverManager::lookAt(const EGG::Vector3f& pos, s32 playerIdx, s32 frames, s32 minIdle) {
  if (mIdleTimers[playerIdx] >= minIdle) {
    fn_1_27D5CC(this, playerIdx, &pos, frames);
    return true;
  }
  return false;
}

extern "C" {

// 0x8078db10, the first player near a point looks at pos
void fn_1_27D75C(DriverManager* self, const EGG::Vector3f& pos, const EGG::Vector3f& center, s32 frames, s32 minIdle,
                 u32, s32 skippedPlayer, f32 radius) {
  BoxColManager::spInstance->initIterators(center, radius, 1);
  Kart::KartObjectProxy* kart = (Kart::KartObjectProxy*)BoxColManager::spInstance->nextPlayer();
  if (kart == nullptr) {
    return;
  }
  if (!isInRange(center, kart, radius * radius)) {
    return;
  }
  if (kart->getPlayerIdx() == skippedPlayer) {
    return;
  }
  fn_1_27D634(self, pos, kart->getPlayerIdx(), frames, minIdle);
}

// 0x8078dc6c, all players near a point look at pos
void fn_1_27D8B8(DriverManager* self, const EGG::Vector3f& pos, const EGG::Vector3f& center, s32 frames, s32 minIdle,
                 u32, s32 skippedPlayer, f32 radius) {
  BoxColManager::spInstance->initIterators(center, radius, 1);
  f32 squaredRadius = radius * radius;
  Kart::KartObjectProxy* kart;
  while ((kart = (Kart::KartObjectProxy*)BoxColManager::spInstance->nextPlayer()) != nullptr) {
    if (!isInRange(center, kart, squaredRadius)) {
      continue;
    }
    if (kart->getPlayerIdx() == skippedPlayer) {
      continue;
    }
    self->lookAt(pos, kart->getPlayerIdx(), frames, minIdle);
  }
}

// 0x8078ddb4
bool fn_1_27DA00() {
  return lbl_1_bss_585C || System::HomeMenuMgr::sInstance->mIsActive;
}

// 0x8078dde4
void DriverMgr_changeFocusedPlayer(u8 playerIdx) {
  DriverManager::spInstance->mFocusedPlayer = playerIdx;
}

// 0x8078ddf4
u8 fn_1_27DA40() {
  return DriverManager::spInstance->mFocusedPlayer;
}
}
