#include <ui/ctrl/CtrlRace/CtrlRaceScore.hpp>

#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <ui/text/Text.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceScore, CtrlRaceBase);

enum {
  MESSAGE_SCORE_1_DIGIT = 9653,
  MESSAGE_SCORE_2_DIGITS = 9654,
  MESSAGE_SCORE_3_DIGITS = 9655,
  MESSAGE_DIGIT_0 = 9600
};

static inline s32 getMissionScore() {
  System::RaceManager* raceManager = System::RaceManager::spInstance;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    return static_cast<System::RaceModeMission*>(raceManager->raceMode)
        ->mScore;
  }
  return 0;
}

const char* CtrlRaceScore::getTypeName() const { return "CtrlRaceScore"; }

void CtrlRaceScore::initSelf() {
  hudSlotColorEnable("lap_text", true);
  hudSlotColorEnable("TextBox_00", true);

  mMaxScore = System::RaceConfig::spInstance->mRaceScenario
                  .mCompetitionSettings.scoreRequired;
  if (mMaxScore == 0) {
    mMaxScore = 99;
  }
  mMessageId = mMaxScore > 99  ? MESSAGE_SCORE_3_DIGITS
               : mMaxScore > 9 ? MESSAGE_SCORE_2_DIGITS
                               : MESSAGE_SCORE_1_DIGIT;
  mScore = getMissionScore();
  setMessage(mScore);
  CtrlRaceBase::initSelf();

  const f32 labelOffsets[] = {-80.0f, -148.0f, -213.0f};
  s32 digitIndex = mMessageId - MESSAGE_SCORE_1_DIGIT;
  const char* paneName = "lap_text";
  mLayout.getPaneByName(paneName)->SetTranslate(
      nw4r::math::VEC2(labelOffsets[digitIndex], 0.0f));
}

void CtrlRaceScore::onUpdate() {
  updatePausePosition();
  int score = getMissionScore();
  if (mMaxScore < score) {
    score = mMaxScore;
  }
  if (mScore != score) {
    setMessage(score);
    if (score > mScore) {
      playSound(0xe8, -1);
    } else {
      playSound(0xea, -1);
    }
    mScore = score;
  }
}

void CtrlRaceScore::load() {
  mHudSlotId = 0;
  ControlLoader loader(this);
  loader.load("game_image", "score", "score", nullptr);
}

void CtrlRaceScore::setMessage(int score) {
  Text::Info info;
  switch (mMessageId) {
  case MESSAGE_SCORE_1_DIGIT:
    info.mBmgToPass[0] = score + MESSAGE_DIGIT_0;
    info.mBmgToPass[1] = mMaxScore + MESSAGE_DIGIT_0;
    break;
  case MESSAGE_SCORE_2_DIGITS:
    info.mBmgToPass[0] = score / 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[1] = score % 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[2] = mMaxScore / 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[3] = mMaxScore % 10 + MESSAGE_DIGIT_0;
    break;
  case MESSAGE_SCORE_3_DIGITS:
    info.mBmgToPass[0] = score / 100 + MESSAGE_DIGIT_0;
    info.mBmgToPass[1] = score / 10 % 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[2] = score % 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[3] = mMaxScore / 100 + MESSAGE_DIGIT_0;
    info.mBmgToPass[4] = mMaxScore / 10 % 10 + MESSAGE_DIGIT_0;
    info.mBmgToPass[5] = mMaxScore % 10 + MESSAGE_DIGIT_0;
    break;
  }
  LayoutUIControl::setMessage(mMessageId, &info);
}

} // namespace UI
