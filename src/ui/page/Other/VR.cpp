// The page that lists the players of an online room and their ratings.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/VR.hpp>

#include <net/NetManager.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/SELECTStageMgr.hpp>
#include <ui/section/SectionMgr.hpp>

extern "C" int snprintf(char* buffer, size_t size, const char* format, ...);

namespace UI {

enum {
  MESSAGE_ID_TITLE_BATTLE = 0xdaf,
  MESSAGE_ID_TITLE_VERSUS = 0xdb1,
  MESSAGE_ID_RATING = 0x13f1,
  MESSAGE_ID_MII_NAME = 0x251d,
  MESSAGE_ID_VERSUS_POINTS = 0x25e4,
  MESSAGE_ID_BATTLE_POINTS = 0x25e5,
  MESSAGE_ID_NO_RATING = 0x25e7,
};

enum { RATING_UNKNOWN = 0xffff };

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(VR, Page);

static inline SELECTStageMgr* getSelectStageMgr() {
  return castPage<SELECTStageMgr>(SectionMgr::sInstance->mCurSection->mPages[PAGE_SELECT_STAGE_MGR]);
}

VR::VR() : mOnButtonClickHandler(this, &VR::onButtonClick), mCountdown(nullptr) {}

VR::~VR() {}

void VR::onInit() {
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mManipulatorManager.init(1, true);
    break;
  default:
    mManipulatorManager.init(1, false);
    break;
  }
  setManipulatorManager(&mManipulatorManager);

  initControlGroup(3 + MAX_PLAYER_COUNT);
  addControl(0, &mTitleText, 0);
  mTitleText.load(0);
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
    mTitleText.setMessage(MESSAGE_ID_TITLE_VERSUS);
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mTitleText.setMessage(MESSAGE_ID_TITLE_BATTLE);
    break;
  }

  addControl(1, &mInstructionText, 0);
  mInstructionText.load();

  addControl(2, &mOkButton, 0);
  mOkButton.load("button", "WifiMemberConfirmButton", "ButtonOK", 1, false, false);
  mOkButton.setOnClickHandler(mOnButtonClickHandler, false);

  for (int i = 0; i < MAX_PLAYER_COUNT; i++) {
    LayoutUIControl& control = mPlayers[i];
    addControl(3 + i, &control, 0);
    ControlLoader loader(&control);
    const char* animations[] = {"Loop",       "Loop",       nullptr,         "Local",
                                "Local",      "NetOther",   nullptr,         "LocalFlash",
                                "FlashLocal", "FlashNetOther", nullptr,      nullptr};
    char variant[16];
    snprintf(variant, sizeof(variant) - 1, "Member%02d", i);
    loader.load("control", "WifiMemberConfirm", variant, animations);
    control.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    control.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    control.mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
  }

  mOkButton.selectInitial(0);
}

void VR::onActivate() {
  SELECTStageMgr* page = getSelectStageMgr();
  RatingType ratingType = RATING_NONE;
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    ratingType = RATING_VERSUS;
    break;
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    ratingType = RATING_BATTLE;
    break;
  }

  if (page->isTeamMode()) {
    // The red team is on the left and the blue team on the right.
    u32 redIdx = 0;
    u32 blueIdx = 1;
    for (int i = 0; i < MAX_PLAYER_COUNT; i++) {
      mPlayers[i].mIsHidden = true;
    }
    for (int i = 0; i < MAX_PLAYER_COUNT; i++) {
      if (page->hasPlayer(i)) {
        Team team = page->mInfos[i].mTeam;
        u32 idx;
        switch (team) {
        case TEAM_RED:
          idx = redIdx;
          redIdx += 2;
          break;
        case TEAM_BLUE:
          idx = blueIdx;
          blueIdx += 2;
          break;
        }
        setPlayer(idx, i, team, ratingType,
                  Net::NetManager::spInstance->isMyAid(page->mInfos[i].mAid));
      }
    }
  } else {
    for (int i = 0; i < MAX_PLAYER_COUNT; i++) {
      if (page->hasPlayer(i)) {
        setPlayer(i, i, TEAM_NONE, ratingType,
                  Net::NetManager::spInstance->isMyAid(page->mInfos[i].mAid));
      } else {
        mPlayers[i].mIsHidden = true;
      }
    }
  }
  mInstructionText.setMessage(page->getInstructionBmgId());
}

void VR::afterControlUpdate() {
  if (getState() == STATE_ACTIVE && mCountdown != nullptr && mCountdown->isFinished()) {
    endStateAnimated(ANIM_NEXT, 0.0f);
  }
}

static inline void setRating(LayoutUIControl& control, u32 ratingMessageId, u32 unitMessageId,
                             const Text::Info& info) {
  control.setTextBoxMessage("point_2", ratingMessageId, &info);
  control.setTextBoxMessage("point_sha_2", ratingMessageId, &info);
  control.setTextBoxMessage("pts_2", unitMessageId);
  control.setTextBoxMessage("pts_sha_2", unitMessageId);
}

static inline void setTeamPanes(LayoutUIControl& control, bool isRed, bool isBlue) {
  control.setPaneVisibility("red_null", isRed);
  control.setPaneVisibility("blue_null", isBlue);
}

//! Players of this console have a flashing name.
static inline void setFlashing(UIAnimator& animator, u32 animationId) {
  animator.getAnimationGroupById(1).playAnimationAtFrame(animationId, 0.0f);
  animator.getAnimationGroupById(2).playAnimationAtFrame(animationId, 0.0f);
}

void VR::setPlayer(u32 idx, u32 playerId, Team team, RatingType ratingType, bool isLocal) {
  SELECTStageMgr* page = getSelectStageMgr();
  LayoutUIControl& control = mPlayers[idx];
  control.resetMsg();
  mPlayers[idx].mIsHidden = false;
  control.setMiiPane("chara_icon", page->mMiiGroup, playerId, 2);
  control.setMiiPane("chara_icon_sha", page->mMiiGroup, playerId, 2);
  Text::Info nameInfo;
  nameInfo.mMiis[0] = page->mMiiGroup.getMii(playerId);
  control.setTextBoxMessage("mii_name", MESSAGE_ID_MII_NAME, &nameInfo);

  u32 ratingMessageId = 0;
  u32 unitMessageId = 0;
  Text::Info ratingInfo;
  switch (ratingType) {
  case RATING_VERSUS: {
    s32 rating = page->mInfos[playerId].mVr;
    ratingInfo.mIntToPass[0] = rating;
    if (rating != RATING_UNKNOWN) {
      ratingMessageId = MESSAGE_ID_RATING;
      unitMessageId = MESSAGE_ID_VERSUS_POINTS;
    } else {
      ratingMessageId = MESSAGE_ID_NO_RATING;
      unitMessageId = 0;
    }
    break;
  }
  case RATING_BATTLE: {
    s32 rating = page->mInfos[playerId].mBr;
    ratingInfo.mIntToPass[0] = rating;
    if (rating != RATING_UNKNOWN) {
      ratingMessageId = MESSAGE_ID_RATING;
      unitMessageId = MESSAGE_ID_BATTLE_POINTS;
    } else {
      ratingMessageId = MESSAGE_ID_NO_RATING;
      unitMessageId = 0;
    }
    break;
  }
  }
  if (ratingMessageId != 0) {
    setRating(mPlayers[idx], ratingMessageId, unitMessageId, ratingInfo);
  }

  switch (team) {
  case TEAM_RED:
    setTeamPanes(mPlayers[idx], true, false);
    break;
  case TEAM_BLUE:
    setTeamPanes(mPlayers[idx], false, true);
    break;
  case TEAM_NONE:
    setTeamPanes(mPlayers[idx], false, false);
    break;
  }

  if (isLocal) {
    setFlashing(mPlayers[idx].mAnimator, 0);
  } else {
    setFlashing(mPlayers[idx].mAnimator, 1);
  }
}

void VR::onButtonClick(PushButton& button, u32 hudSlotId) {
  endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
}

} // namespace Pages
} // namespace UI
