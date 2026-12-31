#include <ui/ctrl/CtrlRace/CtrlRaceBattleSetPoint.hpp>

#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceBattleSetPoint, LayoutUIControl);

const char* CtrlRaceBattleSetPoint::getTypeName() const {
  return "CtrlRaceBattleSetPoint";
}

void CtrlRaceBattleSetPoint::load(s32 team, s32 idx) {
  mTeam = team;
  mIdx = idx;
  ControlLoader loader(this);
  const char* groups[] = {"OnOff", "Off",  "On",    nullptr, "Loop",
                          "Stop",  "Loop", nullptr, nullptr};
  if (getRaceConfig()->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    loader.load("control",
                team == TEAM_BLUE ? "BattleSetPointBlue" : "BattleSetPointRed",
                "SetPointCourseInDemo", groups);
  } else {
    loader.load("control",
                team == TEAM_BLUE ? "BattleSetPointBlue" : "BattleSetPointRed",
                "SetPointResult", groups);
  }
}

void CtrlRaceBattleSetPoint::initSelf() {
  static const s32 MAX_SINGLE_ROW_COUNT = 5;
  static const f32 CAPSULE_HALF_SIZE = 21.0f;

  s32 raceCount = getSectionParams()->mVsRaceCount;
  s32 columns = raceCount <= MAX_SINGLE_ROW_COUNT ? raceCount : (raceCount + 1) / 2;
  f32 scale = 0.8f + 1.0f / columns;
  f32 x;
  f32 y;
  if (raceCount <= MAX_SINGLE_ROW_COUNT) {
    y = 0.0f;
  } else {
    y = CAPSULE_HALF_SIZE * scale * (mIdx < columns ? 1 : -1);
  }
  x = 2.0f * (CAPSULE_HALF_SIZE * (scale * (mIdx % columns - (columns - 1) / 2.0f)));
  nw4r::lyt::Pane* pane = mLayout.getPaneByName("capsule_null");
  pane->SetTranslate(nw4r::math::VEC3(x, y, 0.0f));
  pane->SetScale(nw4r::math::VEC2(scale, scale));

  s32 wins = getBattleWins(mTeam);
  if (getRaceConfig()->mRaceScenario.mSettings.getCameraMode() ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    playAnimation(0, mIdx < wins ? 1 : 0);
    playAnimation(1, mIdx != wins &&
                         wins == (s32)getSectionParams()->mVsRaceCount - 1);
  } else {
    playAnimation(0, mIdx < wins ? 1 : 0);
    playAnimation(1, mIdx == wins - 1 &&
                         mTeam == getSectionParams()->mLastBattleWinningTeam);
    if (mIdx == wins - 1) {
      switch (getSectionParams()->mLastBattleWinningTeam) {
      case TEAM_RED:
        playSound(0xf1, -1);
        break;
      case TEAM_BLUE:
        playSound(0xf2, -1);
        break;
      }
    }
  }
}

} // namespace UI
