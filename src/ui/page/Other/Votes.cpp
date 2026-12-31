// The page that shows the course every online player voted for and picks one of them.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Votes.hpp>

#include <net/NetManager.hpp>
#include <net/packets/SELECT.hpp>
#include <stdio.h>
#include <system/ResourceManager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/SELECTStageMgr.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

typedef System::SaveDataManager SaveDataManager;
typedef System::License License;

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_FADE = 1,
  ANIMATION_GROUP_LOCAL = 2,
  ANIMATION_GROUP_TEAM = 3,
  ANIMATION_GROUP_ROULETTE = 4,
};

enum {
  FADE_ANIMATION_HIDE = 0,
  FADE_ANIMATION_FADE_IN = 1,
  FADE_ANIMATION_SHOW = 2,
  FADE_ANIMATION_FADE_OUT = 3,
};

enum {
  LOCAL_ANIMATION_LOCAL = 0,
  LOCAL_ANIMATION_NETWORK = 1,
};

enum {
  TEAM_ANIMATION_INDIVIDUAL = 0,
  TEAM_ANIMATION_BLUE = 1,
  TEAM_ANIMATION_RED = 2,
};

enum {
  ROULETTE_ANIMATION_UNSELECTED = 0,
  ROULETTE_ANIMATION_SELECTED = 1,
  ROULETTE_ANIMATION_DECIDE = 2,
};

enum {
  SOUND_ID_SHOW_VOTE = 0x44,
  SOUND_ID_ROULETTE = 0x45,
  SOUND_ID_DECIDE = 0x46,
};

enum {
  MESSAGE_ID_VOTES_COUNT = 0x7d9,
  MESSAGE_ID_DISCONNECTED = 0xfb2,
  MESSAGE_ID_RANDOM = 0x1101,
  MESSAGE_ID_VS_TITLE = 0x1102,
  MESSAGE_ID_BATTLE_TITLE = 0x1103,
  MESSAGE_ID_COLLECTING = 0x1108,
  MESSAGE_ID_CHOOSING = 0x1109,
  MESSAGE_ID_VS_DECIDED = 0x110a,
  MESSAGE_ID_BATTLE_DECIDED = 0x110b,
  MESSAGE_ID_RACE_COURSES = 0x2454,
  MESSAGE_ID_BATTLE_COURSES = 0x2498, // minus the 32 race courses
};

NW4R_UT_RTTI_DEF_DERIVED(VoteControl, LayoutUIControl);

const char* VoteControl::getTypeName() const { return "VoteControl"; }

VoteControl::VoteControl() {}

VoteControl::~VoteControl() {}

void VoteControl::load(s32 index) {
  ControlLoader loader(this);
  const char* animations[] = {
      "Loop", "Loop", nullptr,
      "Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr,
      "Local", "Local", "Network", nullptr,
      "Group", "Individual", "Blue", "Red", nullptr,
      "Roulette", "Unselected", "Selected", "Decide", nullptr,
      nullptr,
  };
  char variant[0x10];
  snprintf(variant, sizeof(variant) - 1, "Vote%02d", index);
  loader.load("Control", "Vote", variant, animations);
}

void VoteControl::initSelf() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_HIDE, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOCAL).playAnimationAtFrame(LOCAL_ANIMATION_NETWORK, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_TEAM).playAnimationAtFrame(TEAM_ANIMATION_INDIVIDUAL, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_ROULETTE).playAnimationAtFrame(ROULETTE_ANIMATION_UNSELECTED, 0.0f);
  mIsHidden = true;
}

void VoteControl::onUpdate() {}

void VoteControl::fill(bool isRandom, u32 bmgId, const MiiGroup& miiGroup, u32 playerId,
                       bool isLocalPlayer, s32 team) {
  mIsRandom = isRandom;
  setMessage(bmgId);
  setMiiPane("chara_icon", miiGroup, playerId, 2);
  setMiiPane("chara_icon_sha", miiGroup, playerId, 2);
  if (isLocalPlayer) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOCAL).playAnimationAtFrame(LOCAL_ANIMATION_LOCAL, 0.0f);
  } else {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOCAL).playAnimationAtFrame(LOCAL_ANIMATION_NETWORK, 0.0f);
  }
  switch (team) {
  case TEAM_RED:
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_TEAM).playAnimationAtFrame(TEAM_ANIMATION_RED, 0.0f);
    break;
  case TEAM_BLUE:
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_TEAM).playAnimationAtFrame(TEAM_ANIMATION_BLUE, 0.0f);
    break;
  default:
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_TEAM).playAnimationAtFrame(TEAM_ANIMATION_INDIVIDUAL, 0.0f);
    break;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_FADE_IN, 0.0f);
  mIsHidden = false;
  playSound(SOUND_ID_SHOW_VOTE, -1);
}

void VoteControl::animateSelect() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_ROULETTE).playAnimationAtFrame(ROULETTE_ANIMATION_SELECTED, 0.0f);
  playSound(SOUND_ID_ROULETTE, -1);
}

void VoteControl::animateDeselect() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_ROULETTE).playAnimationAtFrame(ROULETTE_ANIMATION_UNSELECTED, 0.0f);
}

void VoteControl::animateChosen(u32 bmgId) {
  setMessage(bmgId);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_ROULETTE).playAnimationAtFrame(ROULETTE_ANIMATION_DECIDE, 0.0f);
  playSound(SOUND_ID_DECIDE, -1);
}

void VoteControl::animateFadeOut() {
  if (mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).mCurAnimation != FADE_ANIMATION_HIDE) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_FADE).playAnimationAtFrame(FADE_ANIMATION_FADE_OUT, 0.0f);
  }
}

bool VoteControl::isShown() const {
  return getFadeAnimation() == FADE_ANIMATION_SHOW;
}

namespace Pages {

static inline SELECTStageMgr* getSelectStageMgr() {
  return dynamicCast<SELECTStageMgr>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_SELECT_STAGE_MGR]);
}

static inline bool isRaceCourse(s32 courseId) { return courseId >= 0 && courseId < 0x20; }

static inline bool isBattleCourse(s32 courseId) { return courseId >= 0x20 && courseId < 0x2a; }

NW4R_UT_RTTI_DEF_DERIVED(Vote, Page);

Vote::Vote()
    : mOnMessageBoxClick(this, &Vote::onMessageBoxClick), mVotedCourse((CourseId)-1),
      mVoteCount(0) {
  for (int i = 0; i < 12; i++) {
    mVoteOfPlayer[i] = -1;
  }
}

Vote::~Vote() {}

void Vote::onInit() {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    mLocalPlayerCount = 1;
    break;
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mLocalPlayerCount = 2;
    break;
  }
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    mIsBattle = 0;
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mIsBattle = 1;
    break;
  }
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(15);
  addControl(12, &mTitleText, 0);
  mTitleText.load(0);
  switch (mIsBattle) {
  case 0:
    mTitleText.setMessage(MESSAGE_ID_VS_TITLE);
    break;
  case 1:
    mTitleText.setMessage(MESSAGE_ID_BATTLE_TITLE);
    break;
  }
  addControl(13, &mBottomText, 0);
  mBottomText.load();
  addControl(14, &mVotesCounter, 0);
  {
    ControlLoader loader(&mVotesCounter);
    loader.load("control", "VoteNum", "VoteNum", nullptr);
  }
  for (int i = 0; i < 12; i++) {
    addControl(i, &mVotes[i], 0);
    mVotes[i].load(i);
  }
}

void Vote::onDispose() { Net::SELECTHandler::destroyInstance(); }

// 0 without the wheel, 1 with it, 2 if the player uses it for at least half of 100 or more races.
static inline s32 getWheelType() {
  if ((s32)(SectionMgr::sInstance->pad.getCurrentID(0) & 0xf) == 1) {
    if (SaveDataManager::spInstance->getCurrentLicense()->getWheelPercentage() >= 50.0f) {
      const License* raceLicense = SaveDataManager::spInstance->getCurrentLicense();
      const License* battleLicense = SaveDataManager::spInstance->getCurrentLicense();
      if (raceLicense->raceCount() + battleLicense->battleCount() >= 100) {
        return 2;
      }
    }
    return 1;
  }
  return 0;
}

void Vote::beforeEntranceAnimations() {
  mState = STATE_COLLECT;
  for (int i = 0; i < 12; i++) {
    mVoteOfPlayer[i] = -1;
  }
  mVoteCount = 0;
  mSelectedVote = -1;
  mWinningVote = 0;
  mWinningCourseBmgId = 0;
  mRouletteSpeed = 0.2f;
  mRoulettePosition = 0.0f;
  mDecidedTimer = 0;

  // the stars next to the name depend on the worst cup of the license
  s32 worstRank = 0;
  for (int engineClass = 0; engineClass < 4; engineClass++) {
    for (int cupId = 0; cupId < 8; cupId++) {
      const License::Cup& cup =
          SaveDataManager::spInstance->getCurrentLicense()->cupAt(engineClass, cupId);
      if (!cup.mTime.mIsValid) {
        worstRank = 7;
        break;
      }
      if (cup.mRank > worstRank) {
        worstRank = cup.mRank;
      }
    }
  }
  s32 starRank;
  switch (worstRank) {
  case 0:
    starRank = 3;
    break;
  case 1:
    starRank = 2;
    break;
  case 2:
    starRank = 1;
    break;
  default:
    starRank = 0;
    break;
  }
  s32 wheelType = getWheelType();
  SectionMgr::sInstance->mSectionParams->setRank(0, wheelType, starRank);
  if (mLocalPlayerCount > 1) {
    if ((s32)(SectionMgr::sInstance->pad.getCurrentID(1) & 0xf) == 1) {
      SectionMgr::sInstance->mSectionParams->setRank(1, 1, 0);
    } else {
      SectionMgr::sInstance->mSectionParams->setRank(1, 0, 0);
    }
  }

  switch (mIsBattle) {
  case 0:
    for (int i = 0; i < mLocalPlayerCount; i++) {
      const PlayerCombo& combo = SectionMgr::sInstance->mSectionParams->mCombos[i];
      Net::SELECTHandler::getInstance()->setPlayerData(combo.mSelCharacter, combo.mSelKart,
                                                       mVotedCourse, i, combo.mRank);
    }
    break;
  case 1:
    for (int i = 0; i < mLocalPlayerCount; i++) {
      const PlayerCombo& combo = SectionMgr::sInstance->mSectionParams->mCombos[i];
      Net::SELECTHandler::getInstance()->setPlayerData(combo.mSelCharacter, combo.mSelKart,
                                                       mVotedCourse, i, combo.mRank);
    }
    break;
  }
  mBottomText.setMessage(MESSAGE_ID_COLLECTING);
}

static inline f32 maximum(f32 value, f32 low) {
  if (value > low) {
    return value;
  }
  return low;
}

void Vote::beforeControlUpdate() {
  SELECTStageMgr* manager = getSelectStageMgr();
  if (getState() != STATE_ACTIVE) {
    return;
  }

  if (mState != STATE_DISCONNECTED) {
    s32 sectionId = SectionMgr::sInstance->getSectionId();
    bool isConnectionLost = false;
    if (!(sectionId >= SECTION_P1_WIFI_FROOM_VS_VOTING &&
          SECTION_P2_WIFI_FROOM_COIN_VOTING >= sectionId)) {
      if ((sectionId >= SECTION_P1_WIFI_VS_VOTING && SECTION_P1_WIFI_BATTLE_VOTING >= sectionId) ||
          (sectionId >= SECTION_P2_WIFI_VS_VOTING && SECTION_P2_WIFI_BATTLE_VOTING >= sectionId)) {
        isConnectionLost = Net::NetManager::spInstance->isAlone();
      }
    } else {
      isConnectionLost = true;
      bool isHostGone = Net::NetManager::spInstance->isHostGone();
      if (!isHostGone && Net::NetManager::spInstance->getHostAid() == 0) {
        isConnectionLost = false;
      }
    }
    bool isTeamMissing = false;
    if ((sectionId >= SECTION_P1_WIFI_FROOM_TEAMVS_VOTING &&
         SECTION_P1_WIFI_FROOM_COIN_VOTING >= sectionId) ||
        (sectionId >= SECTION_P2_WIFI_FROOM_TEAMVS_VOTING &&
         SECTION_P2_WIFI_FROOM_COIN_VOTING >= sectionId)) {
      bool hasRed = false;
      bool hasBlue = false;
      for (int i = 0; i < 12; i++) {
        if (manager->hasPlayer(i) &&
            Net::NetManager::spInstance->isAidConnected(manager->mInfos[i].mAid)) {
          if (manager->mInfos[i].mTeam == TEAM_RED) {
            hasRed = true;
          } else if (manager->mInfos[i].mTeam == TEAM_BLUE) {
            hasBlue = true;
          }
        }
      }
      isTeamMissing = !(hasRed && hasBlue);
    }
    bool isTimeout = mDuration >= 10800;
    if (isConnectionLost || isTeamMissing || isTimeout) {
      Net::NetManager::spInstance->resetRH1andROOM();
      mState = STATE_DISCONNECTED;
    }
  }

  switch (mState) {
  case STATE_COLLECT:
    if (mCurStateDuration % 5 == 0) {
      for (int i = 0; i < 12; i++) {
        if (fillVoteControl(i)) {
          break;
        }
      }
    }
    startRoulette();
    fillVotesCounter();
    break;
  case STATE_ROULETTE: {
    s32 previousVote = mSelectedVote;
    mRoulettePosition += mRouletteSpeed;
    mSelectedVote = (s32)mRoulettePosition % mVoteCount;
    mRouletteSpeed = maximum(mRouletteSpeed - 0.001f, 0.03f);
    if (previousVote != mSelectedVote) {
      mVotes[previousVote].animateDeselect();
      mVotes[mSelectedVote].animateSelect();
      if (mRouletteSpeed < 0.05f && mSelectedVote == mWinningVote) {
        mVotes[mSelectedVote].animateChosen(mWinningCourseBmgId);
        mDecidedTimer = 180;
        mState = STATE_DECIDED;
        switch (mIsBattle) {
        case 0:
          mBottomText.setMessage(MESSAGE_ID_VS_DECIDED);
          break;
        case 1:
          mBottomText.setMessage(MESSAGE_ID_BATTLE_DECIDED);
          break;
        }
      }
    }
    break;
  }
  case STATE_DECIDED:
    if (--mDecidedTimer < 0) {
      manager->prepareRace();
      manager->updateOnlineParams();
      SectionId nextSectionId;
      switch (SectionMgr::sInstance->getSectionId()) {
      case SECTION_P1_WIFI_VS_VOTING:
        nextSectionId = SECTION_P1_WIFI_VS;
        break;
      case SECTION_P1_WIFI_BATTLE_VOTING:
        nextSectionId = SECTION_P1_WIFI_BT;
        break;
      case SECTION_P2_WIFI_VS_VOTING:
        nextSectionId = SECTION_P2_WIFI_VS;
        break;
      case SECTION_P2_WIFI_BATTLE_VOTING:
        nextSectionId = SECTION_P2_WIFI_BT;
        break;
      case SECTION_P1_WIFI_FROOM_VS_VOTING:
        nextSectionId = SECTION_P1_WIFI_FRIEND_VS;
        break;
      case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
        nextSectionId = SECTION_P1_WIFI_FRIEND_TEAMVS;
        break;
      case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
        nextSectionId = SECTION_P1_WIFI_FRIEND_BALLOON;
        break;
      case SECTION_P1_WIFI_FROOM_COIN_VOTING:
        nextSectionId = SECTION_P1_WIFI_FRIEND_COIN;
        break;
      case SECTION_P2_WIFI_FROOM_VS_VOTING:
        nextSectionId = SECTION_P2_WIFI_FRIEND_VS;
        break;
      case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
        nextSectionId = SECTION_P2_WIFI_FRIEND_TEAMVS;
        break;
      case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
        nextSectionId = SECTION_P2_WIFI_FRIEND_BALLOON;
        break;
      case SECTION_P2_WIFI_FROOM_COIN_VOTING:
        nextSectionId = SECTION_P2_WIFI_FRIEND_COIN;
        break;
      }
      changeSectionBySceneChange(nextSectionId, 0, 0.0f);
    }
    break;
  case STATE_DISCONNECTED:
    if (Net::NetManager::spInstance->isConnectionStateIdle() == true) {
      MessageBox* messageBox = dynamicCast<MessageBox>(
          SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGEBOX]);
      messageBox->reset();
      messageBox->setMessageWindowText(MESSAGE_ID_DISCONNECTED);
      messageBox->mOnCloseHandler = &mOnMessageBoxClick;
      endStateAnimated(0, 0.0f);
    }
    break;
  }
}

void Vote::beforeExitAnimations() {
  for (int i = 0; i < 12; i++) {
    mVotes[i].animateFadeOut();
  }
}

PageId Vote::getNextPage() const {
  switch (mState) {
  case STATE_DECIDED:
    return PAGE_NONE;
  case STATE_DISCONNECTED:
    return PAGE_MESSAGEBOX;
  default:
    return PAGE_NONE;
  }
}

void Vote::setVotedCourseId(CourseId courseId) {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    mVotedCourse = courseId;
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mVotedCourse = courseId;
    break;
  }
}

bool Vote::fillVoteControl(s32 playerId) {
  SELECTStageMgr* manager = getSelectStageMgr();
  if (!manager->hasPlayer(playerId)) {
    return false;
  }
  if (mVoteOfPlayer[playerId] >= 0) {
    return false;
  }
  u8 hudSlotId = manager->getHudSlotId(playerId);
  u8 aid = manager->getAid(playerId);
  if (Net::SELECTHandler::getInstance()->getCharacterId(aid, hudSlotId) == 0x30) {
    return false;
  }

  s32 courseId = Net::SELECTHandler::getInstance()->getCourseVote(aid, hudSlotId);
  u32 bmgId;
  switch (mIsBattle) {
  case 0: {
    bool isValid = courseId == -1 || isRaceCourse(courseId);
    if (!isValid) {
      courseId = -1;
    }
    if (courseId == -1) {
      bmgId = MESSAGE_ID_RANDOM;
    } else {
      bmgId = courseId + MESSAGE_ID_RACE_COURSES;
    }
    break;
  }
  case 1: {
    s32 arenaId = Net::SELECTHandler::getInstance()->getCourseVote(aid, hudSlotId);
    bool isValid = arenaId == -1 || isBattleCourse(arenaId);
    if (!isValid) {
      arenaId = -1;
    }
    if (arenaId == -1) {
      bmgId = MESSAGE_ID_RANDOM;
    } else {
      bmgId = arenaId + MESSAGE_ID_BATTLE_COURSES;
    }
    break;
  }
  }
  mVotes[mVoteCount].fill(courseId == -1, bmgId, manager->mMiiGroup, playerId,
                          Net::NetManager::spInstance->isMyAid(aid),
                          manager->mInfos[playerId].mTeam);
  mVoteOfPlayer[playerId] = mVoteCount;
  mVoteCount++;
  return true;
}

void Vote::startRoulette() {
  SELECTStageMgr* manager = getSelectStageMgr();
  for (int i = 0; i < 12; i++) {
    if (manager->hasPlayer(i) &&
        Net::NetManager::spInstance->isAidConnected(manager->mInfos[i].mAid)) {
      if (mVoteOfPlayer[i] < 0) {
        return;
      }
      if (mVotes[mVoteOfPlayer[i]].getFadeAnimation() != FADE_ANIMATION_SHOW) {
        return;
      }
    }
  }

  s32 courseId = Net::SELECTHandler::getInstance()->getWinningCourse();
  switch (mIsBattle) {
  case 0:
    if (courseId >= 0 && courseId <= 0x1f) {
      mWinningCourseBmgId = courseId + MESSAGE_ID_RACE_COURSES;
      break;
    }
    return;
  case 1:
    if (courseId >= 0x20 && courseId <= 0x29) {
      mWinningCourseBmgId = courseId + MESSAGE_ID_BATTLE_COURSES;
      break;
    }
    return;
  }
  u32 winner = manager->getPlayerId(Net::SELECTHandler::getInstance()->getWinningVoter(), 0);
  mWinningVote = mVoteOfPlayer[winner];
  mRouletteSpeed = 0.3f;
  mRoulettePosition = 0.0f;
  mSelectedVote = 0;
  mVotes[mSelectedVote].animateSelect();
  mState = STATE_ROULETTE;
  mBottomText.setMessage(MESSAGE_ID_CHOOSING);
  ::System::ResourceManager::getInstance()->preloadCourseAsync((::System::CourseId)courseId);
}

void Vote::fillVotesCounter() {
  SELECTStageMgr* manager = getSelectStageMgr();
  s32 shownCount = 0;
  s32 waitingCount = 0;
  for (int i = 0; i < 12; i++) {
    if (manager->hasPlayer(i)) {
      if (mVoteOfPlayer[i] >= 0) {
        if (mVotes[mVoteOfPlayer[i]].getFadeAnimation() == FADE_ANIMATION_SHOW) {
          shownCount++;
        } else {
          waitingCount++;
        }
      } else if (Net::NetManager::spInstance->isAidConnected(manager->mInfos[i].mAid)) {
        waitingCount++;
      }
    }
  }
  Text::Info info;
  info.mIntToPass[0] = shownCount;
  info.mIntToPass[1] = shownCount + waitingCount;
  mVotesCounter.setMessage(MESSAGE_ID_VOTES_COUNT, &info);
}

void Vote::onMessageBoxClick(Click& messageBox) {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
    SectionMgr::sInstance->setNextSection(SECTION_P1_WIFI, 0);
    break;
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    SectionMgr::sInstance->setNextSection(SECTION_P2_WIFI, 0);
    break;
  }
  SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

} // namespace Pages
} // namespace UI
