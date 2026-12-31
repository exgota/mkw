#pragma once

// Small accessors shared by the race HUD. The game inlines them nearly
// everywhere; CtrlRaceTime.cpp keeps out-of-line copies (807f7e64-807f842c).

#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/section/SectionParams.hpp>

namespace UI {

inline System::RaceConfig* getRaceConfig() {
  return System::RaceConfig::spInstance;
}

inline bool isBattle(const System::RaceConfig* raceConfig) {
  return raceConfig->mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         raceConfig->mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         raceConfig->mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

inline bool isOnline(const System::RaceConfig* raceConfig) {
  return System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS <=
             raceConfig->mRaceScenario.mSettings.mGameMode &&
         raceConfig->mRaceScenario.mSettings.mGameMode <=
             System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

inline bool isOnlineVersus(const System::RaceConfig* raceConfig) {
  return raceConfig->mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS ||
         raceConfig->mRaceScenario.mSettings.mGameMode ==
             System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS;
}

inline bool isCompetition(const System::RaceConfig* raceConfig) {
  return (raceConfig->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_COMPETITION) != 0;
}

inline Section* getSection() { return SectionMgr::sInstance->mCurSection; }

inline SectionId getSectionId() {
  return SectionMgr::sInstance->mCurSection->mSectionId;
}

inline SectionParams* getSectionParams() {
  return SectionMgr::sInstance->mSectionParams;
}

inline bool isLiveView(SectionId sectionId) {
  return SECTION_P1_WIFI_VS_LIVEVIEW <= sectionId &&
             sectionId <= SECTION_P2_WIFI_VS_LIVEVIEW ||
         SECTION_P1_WIFI_BT_LIVEVIEW <= sectionId &&
             sectionId <= SECTION_P2_WIFI_BT_LIVEVIEW;
}

inline bool isTeamMode(const System::RaceConfig* raceConfig) {
  return (raceConfig->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_TEAMS) != 0;
}

inline bool isPaused(const Section* section) { return section->mIsPaused; }

inline u8 getPlayerMaxLap(u8 playerId) {
  return System::RaceManager::spInstance->players[playerId]->maxLap;
}

inline bool hasPlayerFinished(u8 playerId) {
  return (System::RaceManager::spInstance->players[playerId]->flags &
          System::FINISHED) != 0;
}

inline bool isPlayerComingLast(u8 playerId) {
  return (System::RaceManager::spInstance->players[playerId]->flags &
          System::COMING_LAST_ANIMATION) != 0;
}

inline void getLapSplit(u8 playerId, u8 lap, System::Time* split) {
  System::RaceManager::spInstance->players[playerId]->getLapSplit(lap, split);
}

inline void getRaceTime(System::Time* time) {
  System::RaceManager::spInstance->getTime(time);
}

//! The clock shows at most 99:59.999.
inline void getClampedTime(const System::Time& time, u8* minutes, u8* seconds,
                           u16* milliseconds) {
  if (time.mMinutes > 99) {
    *minutes = 99;
    *seconds = 59;
    *milliseconds = 999;
  } else {
    *minutes = time.mMinutes;
    *seconds = time.mSeconds;
    *milliseconds = time.mMilliseconds;
  }
}

inline bool hasOverflowed(const System::Time& time) {
  return time.mMinutes >= 999;
}

inline void getFinishTime(u8 playerId, System::Time* time) {
  *time = *System::RaceManager::spInstance->players[playerId]->raceFinishTime;
}

inline s32 getBattleWins(s32 team) {
  return getSectionParams()->mBattleWins[team];
}

} // namespace UI
