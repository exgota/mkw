// The panel that shows the time, the player and the combination of a ghost.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/GhostInfoControl.hpp>

#include <stdio.h>
#include <system/GhostFile.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/text/Text.hpp>

extern "C" const char* getCharacterPane(s32 characterId);

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_SLIDE = 1,
  ANIMATION_GROUP_NEW = 2,
};

enum {
  SLIDE_ANIMATION_IN_FROM_LEFT = 0,
  SLIDE_ANIMATION_IN_FROM_RIGHT = 1,
  SLIDE_ANIMATION_SHOW = 2,
  SLIDE_ANIMATION_OUT_TO_LEFT = 3,
  SLIDE_ANIMATION_OUT_TO_RIGHT = 4,
  SLIDE_ANIMATION_HIDE = 5,
  SLIDE_ANIMATION_DELETE = 6,
  SLIDE_ANIMATION_SEND = 7,
};

enum {
  NEW_ANIMATION_SHOW = 0,
  NEW_ANIMATION_HIDE = 1,
};

enum {
  GHOST_TYPE_FAST_STAFF = 0x25,
  GHOST_TYPE_EXPERT_STAFF = 0x26,
};

enum {
  MESSAGE_ID_TIME = 0x17a4,
  MESSAGE_ID_COURSE_NAME = 0x2454,
  MESSAGE_ID_MII_NAME = 0x251d,
};

NW4R_UT_RTTI_DEF_DERIVED(GhostInfoControl, LayoutUIControl);

const char* GhostInfoControl::getTypeName() const { return "GhostInfoControl"; }

GhostInfoControl::GhostInfoControl() {
  unk_0x248_0 = 0;
  unk_0x248_9 = 1;
  unk_0x230 = 0;
  unk_0x248_12 = 1;
  unk_0x238 = 0;
  unk_0x23A = 0;
  unk_0x23C = 0.0f;
  unk_0x240 = 0.0f;
  unk_0x244 = 0;
  unk_0x234 = 0;
  unk_0x248_13 = 0;
  unk_0x246 = 0;
}

GhostInfoControl::~GhostInfoControl() {}

void GhostInfoControl::load(const char* variantName) {
  {
    ControlLoader loader(this);
    const char* animations[] = {
        "Loop", "Loop", nullptr,
        "Slide", "SlideInFromLeft", "SlideInFromRight", "Show", "SlideOutToLeft", "SlideOutToRight",
        "Hide", "Delete", "Send", nullptr,
        "NewIcon", "NewShow", "NewHide", nullptr,
    };
    loader.load("control", "GhostInfo", variantName, animations);
  }

  mMiiGroup.init(1, 1, nullptr);
  setMiiPane("mii", mMiiGroup, 0, 0);

  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(SLIDE_ANIMATION_SHOW, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_NEW)
      .playAnimationAtFrame(NEW_ANIMATION_HIDE, 0.0f);
}

void GhostInfoControl::initSelf() {}

void GhostInfoControl::onUpdate() {}

void GhostInfoControl::updateInfo(const GhostData& data, bool isNew) {
  if (!data.mHeaderIsValid) {
    resetTextBoxMessage("course_name");
    resetTextBoxMessage("time");
    mMiiGroup.deleteMii(0);
    resetTextBoxMessage("player");
    setPaneVisibility("nationality", false);
    getPaneByName("chara")->SetVisible(false);
    getPaneByName("machine")->SetVisible(false);
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_NEW)
        .playAnimationAtFrame(NEW_ANIMATION_HIDE, 0.0f);
    return;
  }

  setTextBoxMessage("course_name", MESSAGE_ID_COURSE_NAME + data.mCourseId);

  Text::Info timeInfo;
  timeInfo.mIntToPass[0] = (u8)data.mRaceTime.getClampedMinutes();
  timeInfo.mIntToPass[1] = data.mRaceTime.getClampedSeconds();
  timeInfo.mIntToPass[2] = data.mRaceTime.getClampedMilliseconds();
  setTextBoxMessage("time", MESSAGE_ID_TIME, &timeInfo);

  mMiiGroup.loadMii(0, (const RFLStoreData*)&data.mMii);
  Text::Info miiInfo;
  miiInfo.mMiis[0] = mMiiGroup.getMii(0);
  setTextBoxMessage("player", MESSAGE_ID_MII_NAME, &miiInfo);

  if ((s32)data.mType == GHOST_TYPE_FAST_STAFF || (s32)data.mType == GHOST_TYPE_EXPERT_STAFF) {
    setPaneVisibility("nationality", false);
    setPaneVisibility("nintendo", true);
  } else {
    char flag[8];
    snprintf(flag, sizeof(flag) - 1, "%03d", data.mLocation >> 24);
    if (picturePaneExists(flag)) {
      setPaneVisibility("nationality", true);
      setPicturePane("nationality", flag);
    } else {
      setPaneVisibility("nationality", false);
    }
    setPaneVisibility("nintendo", false);
  }

  setPicturePane("chara", getCharacterPane(data.mCharacterId));
  getPaneByName("chara")->SetVisible(true);

  char vehicle[16];
  snprintf(vehicle, sizeof(vehicle) - 1, "Vehicle%02d", data.mVehicleId);
  setPicturePane("machine", vehicle);
  setPaneVisibility("handle", data.mControllerId == 0);

  mAnimator.getAnimationGroupById(ANIMATION_GROUP_NEW)
      .playAnimationAtFrame(isNew ? NEW_ANIMATION_SHOW : NEW_ANIMATION_HIDE, 0.0f);
}

void GhostInfoControl::clearInfo() {
  resetTextBoxMessage("course_name");
  resetTextBoxMessage("time");
  mMiiGroup.deleteMii(0);
  resetTextBoxMessage("player");
  setPaneVisibility("nationality", false);
  getPaneByName("chara")->SetVisible(false);
  getPaneByName("machine")->SetVisible(false);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_NEW)
      .playAnimationAtFrame(NEW_ANIMATION_HIDE, 0.0f);
}

void GhostInfoControl::slideIn(const GhostData& data, bool isNew, bool fromRight) {
  updateInfo(data, isNew);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(
          fromRight ? SLIDE_ANIMATION_IN_FROM_RIGHT : SLIDE_ANIMATION_IN_FROM_LEFT, 0.0f);
}

void GhostInfoControl::slideOut(bool toLeft) {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(toLeft ? SLIDE_ANIMATION_OUT_TO_LEFT : SLIDE_ANIMATION_OUT_TO_RIGHT,
                            0.0f);
}

void GhostInfoControl::playDelete() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(SLIDE_ANIMATION_DELETE, 0.0f);
}

void GhostInfoControl::playSend() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(SLIDE_ANIMATION_SEND, 0.0f);
}

void GhostInfoControl::show() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(SLIDE_ANIMATION_SHOW, 0.0f);
}

void GhostInfoControl::hide() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE)
      .playAnimationAtFrame(SLIDE_ANIMATION_HIDE, 0.0f);
}

bool GhostInfoControl::isShown() const {
  return mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE).mCurAnimation ==
      SLIDE_ANIMATION_SHOW;
}

bool GhostInfoControl::isHidden() const {
  return mAnimator.getAnimationGroupById(ANIMATION_GROUP_SLIDE).mCurAnimation ==
      SLIDE_ANIMATION_HIDE;
}

} // namespace UI
