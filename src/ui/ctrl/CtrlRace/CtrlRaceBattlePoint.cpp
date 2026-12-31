#define EGG_VECTOR3F_DESTRUCTOR
#include <ui/ctrl/CtrlRace/CtrlRaceBattlePoint.hpp>

#include <battle/CoinManager.hpp>
#include <geo/course/ObjPileCoin2D.hpp>
#include <stdio.h>
#include <ui/Page.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/text/Text.hpp>

extern "C" EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& vector, f32 scale);
extern "C" EGG::Vector3f Vec3_add(const EGG::Vector3f& a,
                                  const EGG::Vector3f& b);

namespace UI {

//! Where collected coins fly to, relative to the score, for each screen split.
static EGG::Vector3f sCoinTargetOffset(2.0f, 50.0f, 1100.0f);
static EGG::Vector3f sCoinTargetOffset2(1.0f, 31.0f, 1100.0f);
static EGG::Vector3f sCoinTargetOffset4(1.0f, 30.0f, 1100.0f);

} // namespace UI

inline EGG::Vector3f::~Vector3f() {}

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceBattleAddPoint, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceBattlePoint, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceBattleTotalPoint, LayoutUIControl);

enum {
  MESSAGE_SCORE_RED = 1900,
  MESSAGE_SCORE_BLUE = 1901,
  MESSAGE_CHANGE_RED = 1902,
  MESSAGE_CHANGE_BLUE = 1903
};

enum {
  ANIMATION_RED_DIGITS = 0,
  ANIMATION_BLUE_DIGITS = 3,
  ANIMATION_RED_CHANGE = 6,
  ANIMATION_BLUE_CHANGE = 7
};

static inline EGG::Vector3f getCoinTargetOffset() {
  EGG::Vector3f offset;
  u8 hudCount = getRaceConfig()->mRaceScenario.mHudCount;
  if (hudCount <= 1) {
    offset = sCoinTargetOffset;
  } else if (hudCount == 2) {
    offset = sCoinTargetOffset2;
  } else {
    offset = sCoinTargetOffset4;
  }
  return offset;
}

static inline const EGG::Vector3f& asVector(const nw4r::math::VEC3& vector) {
  return reinterpret_cast<const EGG::Vector3f&>(vector);
}

static inline s32 getMissionScore() {
  System::RaceManager* raceManager = System::RaceManager::spInstance;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
      System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    return static_cast<System::RaceModeMission*>(raceManager->raceMode)
        ->mScore;
  }
  return 0;
}

static inline s32 getBattleScore(u8 playerId) {
  return System::RaceManager::spInstance->players[playerId]->battleScore;
}

static inline System::BattleTeam getTeam(u8 playerId) {
  return getRaceConfig()->mRaceScenario.getPlayerTeam(playerId);
}

//! The blue team's message comes right after the red team's.
static inline u32 getTeamMessage(u8 playerId, u32 redMessageId) {
  return getTeam(playerId) == System::BATTLE_TEAM_RED ? redMessageId
                                                      : redMessageId + 1;
}

const char* CtrlRaceBattleAddPoint::getTypeName() const {
  // These constants head the .rodata of more than twenty files, so they come
  // from an inline function in a shared header that nothing here calls.
  0.0f;
  FLT_EPSILON;
  -1.0f;
  299.0f;
  1.9f;
  10.0f;
  0.5f;

  return "CtrlRaceBattleAddPoint";
}

void CtrlRaceBattleAddPoint::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  const char* groups[] = {"OnOff", "Off", "On", nullptr, nullptr};
  loader.load("game_image", "BattleAddPoint", variant, groups);
}

void CtrlRaceBattleAddPoint::initSelf() {
  playAnimation(0, 0);
  if (isCompetition(getRaceConfig())) {
    mScore = getMissionScore();
  } else if (isBattle(getRaceConfig())) {
    mScore = getBattleScore(getPlayerId());
  }
  CtrlRaceBase::initSelf();
}

void CtrlRaceBattleAddPoint::onUpdate() {
  updatePausePosition();
  s32 score;
  if (isCompetition(getRaceConfig())) {
    score = getMissionScore();
  } else if (isBattle(getRaceConfig())) {
    score = getBattleScore(getPlayerId());
  }
  if (score != mScore) {
    if (mChangeCount >= MAX_CHANGES) {
      mChangeCount = MAX_CHANGES - 1;
    }
    mChanges[mChangeCount++] = score - mScore;
    mScore = score;
    mPhase = (s32)getPage()->mDuration % UPDATE_PERIOD;
    return;
  }
  if (mPhase != (s32)getPage()->mDuration % UPDATE_PERIOD ||
      mAnimator.getAnimationGroupById(0).mCurAnimation != 0) {
    return;
  }
  if (mChangeCount > 0) {
    u32 messageId = MESSAGE_CHANGE_RED;
    if (isBattle(getRaceConfig())) {
      messageId = getTeamMessage(getPlayerId(), MESSAGE_CHANGE_RED);
    }
    Text::Info info;
    info.mIntToPass[0] = mChanges[0];
    setMessage(messageId, &info);
    for (s32 i = 1; i < mChangeCount; i++) {
      mChanges[i - 1] = mChanges[i];
    }
    mChangeCount--;
    playAnimation(0, 1);
  }
  f32 speed = 1.0f + mChangeCount;
  speed = speed > 5.0f ? 5.0f : speed;
  mAnimator.getAnimationGroupById(0).mSpeed = speed;
  mIsHidden = mAnimator.getAnimationGroupById(0).mCurAnimation == 0;
}

const char* CtrlRaceBattlePoint::getTypeName() const {
  return "CtrlRaceBattlePoint";
}

void CtrlRaceBattlePoint::setPanePosition(f32 distance) {
  f32 squared = distance * distance;
  f32 limit = 0.1f;
  EGG::Vector3f slide;
  if (squared >= limit) {
    slide = Vec3_fromScale(mSlideOffset, 1.0005f * (squared - limit));
  } else {
    slide = Vec3_fromScale(mSlideOffset, 1.0005f * -squared);
  }
  if (Battle::CoinManager::spInstance != nullptr) {
    EGG::Vector3f offset = getCoinTargetOffset();
    Battle::CoinManager::spInstance->setHudTarget(
        mHudSlotId,
        Vec3_add(Vec3_add(asVector(mAbsolutePosition.trans), slide), offset));
  }
  if (getPane() != nullptr) {
    getPane()->mTranslate = slide;
  }
}

} // namespace UI

namespace Battle {

void CoinManager::setHudTarget(s8 hudSlotId, const EGG::Vector3f& target) {
  if (hudSlotId >= 0 && hudSlotId < mScreenCount) {
    ObjPileCoin2D* pile = mScreenPiles[hudSlotId];
    if (pile != nullptr) {
      pile->setScreenPosition(target);
    }
  }
}

} // namespace Battle

namespace UI {

void CtrlRaceBattlePoint::setPositionAnim(Element& element, f32 frame) {
  UIControl::setPositionAnim(element, frame);
  if (Battle::CoinManager::spInstance != nullptr) {
    EGG::Vector3f offset = getCoinTargetOffset();
    Battle::CoinManager::spInstance->setHudTarget(
        mHudSlotId, Vec3_add(asVector(mScreenPosition.trans), offset));
  }
}

void CtrlRaceBattlePoint::init() {
  mScore = getBattleScore(getPlayerId());
  Text::Info info;
  info.mIntToPass[0] = mScore;
  setMessage(getTeamMessage(getPlayerId(), MESSAGE_SCORE_RED), &info);
  LayoutUIControl::init();
}

void CtrlRaceBattlePoint::onUpdate() {
  updatePausePosition();
  s32 score = getBattleScore(getPlayerId());
  if (score != mScore) {
    mScore = score;
    Text::Info info;
    info.mIntToPass[0] = score;
    setMessage(getTeamMessage(getPlayerId(), MESSAGE_SCORE_RED), &info);
    mScore = score;
  }
}

void CtrlRaceBattlePoint::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  loader.load("game_image", "point", variant, nullptr);
}

const char* CtrlRaceBattleTotalPoint::getTypeName() const {
  return "CtrlRaceBattleTotalPoint";
}

void CtrlRaceBattleTotalPoint::init() {
  setDigit(0, 0);
  setDigit(1, 0);
  setDigit(2, 0);
  setDigit(3, 0);
  setDigit(4, 0);
  setDigit(5, 0);
  playAnimation(ANIMATION_RED_CHANGE, 1);
  playAnimation(ANIMATION_BLUE_CHANGE, 1);
  LayoutUIControl::init();
}

void CtrlRaceBattleTotalPoint::onUpdate() {
  updatePausePosition();
  s32 redScore = 0;
  s32 blueScore = 0;
  const System::RaceConfig::Player* players =
      getRaceConfig()->mRaceScenario.mPlayers;
  for (s32 i = 0; i < getRaceConfig()->mRaceScenario.mPlayerCount; i++) {
    switch (players[(u8)i].mTeam) {
    case System::BATTLE_TEAM_RED:
      redScore += getBattleScore(i);
      break;
    case System::BATTLE_TEAM_BLUE:
      blueScore += getBattleScore(i);
      break;
    }
  }
  if (redScore > 999) {
    redScore = 999;
  }
  if (blueScore > 999) {
    blueScore = 999;
  }
  if (redScore != mRedScore) {
    playAnimation(ANIMATION_RED_CHANGE, 0);
    if (redScore < 10) {
      mRedDigits[2]->SetVisible(true);
      setDigit(ANIMATION_RED_DIGITS + 2, redScore);
      mRedDigits[0]->SetVisible(false);
      mRedDigits[1]->SetVisible(false);
    } else if (redScore < 100) {
      mRedDigits[1]->SetVisible(true);
      mRedDigits[2]->SetVisible(true);
      setDigit(ANIMATION_RED_DIGITS + 2, redScore % 10);
      setDigit(ANIMATION_RED_DIGITS + 1, redScore / 10);
      mRedDigits[0]->SetVisible(false);
    } else {
      mRedDigits[0]->SetVisible(true);
      mRedDigits[1]->SetVisible(true);
      mRedDigits[2]->SetVisible(true);
      setDigit(ANIMATION_RED_DIGITS + 2, redScore % 10);
      setDigit(ANIMATION_RED_DIGITS + 1, redScore / 10 % 10);
      setDigit(ANIMATION_RED_DIGITS, redScore / 100 % 10);
    }
    if (redScore > mRedScore) {
      playSound(0xe7, -1);
    } else {
      playSound(0xe9, -1);
    }
    mRedScore = redScore;
  }
  if (blueScore != mBlueScore) {
    playAnimation(ANIMATION_BLUE_CHANGE, 0);
    if (blueScore < 10) {
      mBlueDigits[0]->SetVisible(true);
      setDigit(ANIMATION_BLUE_DIGITS, blueScore);
      mBlueDigits[1]->SetVisible(false);
      mBlueDigits[2]->SetVisible(false);
    } else if (blueScore < 100) {
      mBlueDigits[0]->SetVisible(true);
      mBlueDigits[1]->SetVisible(true);
      setDigit(ANIMATION_BLUE_DIGITS + 1, blueScore % 10);
      setDigit(ANIMATION_BLUE_DIGITS, blueScore / 10);
      mBlueDigits[2]->SetVisible(false);
    } else {
      mBlueDigits[0]->SetVisible(true);
      mBlueDigits[1]->SetVisible(true);
      mBlueDigits[2]->SetVisible(true);
      setDigit(ANIMATION_BLUE_DIGITS + 2, blueScore % 10);
      setDigit(ANIMATION_BLUE_DIGITS + 1, blueScore / 10 % 10);
      setDigit(ANIMATION_BLUE_DIGITS, blueScore / 100 % 10);
    }
    if (blueScore > mBlueScore) {
      playSound(0xe8, -1);
    } else {
      playSound(0xea, -1);
    }
    mBlueScore = blueScore;
  }
}

void CtrlRaceBattleTotalPoint::load() {
  ControlLoader loader(this);
  const char* groups[] = {
      "red_a",        "texture_red_a",  nullptr,         "red_b",
      "texture_red_b", nullptr,         "red_c",         "texture_red_c",
      nullptr,        "blue_a",         "texture_blue_a", nullptr,
      "blue_b",       "texture_blue_b", nullptr,         "blue_c",
      "texture_blue_c", nullptr,        "srt_mat_red",   "off_red",
      "on_red",       "victory_red",    "stop_red",      nullptr,
      "srt_mat_blue", "off_blue",       "on_blue",       "victory_blue",
      "stop_blue",    nullptr,          nullptr};
  char variant[16];
  s32 screenCount = getRaceConfig()->mRaceScenario.mHudCount2;
  snprintf(variant, sizeof(variant), "total_point_%d",
           screenCount == 3 ? 4 : screenCount);
  loader.load("game_image", "battle_total_point", variant, groups);
  mRedDigits[0] = getPaneByName("red_a");
  mRedDigits[1] = getPaneByName("red_b");
  mRedDigits[2] = getPaneByName("red_c");
  mBlueDigits[0] = getPaneByName("blue_a");
  mBlueDigits[1] = getPaneByName("blue_b");
  mBlueDigits[2] = getPaneByName("blue_c");
  mRedDigits[2]->SetVisible(true);
  mRedDigits[0]->SetVisible(false);
  mRedDigits[1]->SetVisible(false);
  mBlueDigits[0]->SetVisible(true);
  mBlueDigits[1]->SetVisible(false);
  mBlueDigits[2]->SetVisible(false);
}

} // namespace UI
