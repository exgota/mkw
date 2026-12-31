#include <ui/ctrl/Menu/CtrlMenuText.hpp>

#include <ui/Page.hpp>
#include <nw4r/math/mathCast.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/text/Text.hpp>

extern "C" u32 getCurrentID__Q22UI10SectionPadCFUl(void* padManager, u32 hudSlotId);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBackButton, PushButton);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuDummyBack, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuPageTitleText, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuInstructionText, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuObiTop, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuObiBottom, LayoutUIControl);

const char* CtrlMenuBackButton::getTypeName() const {
  return "CtrlMenuBackButton";
}

const char* CtrlMenuDummyBack::getTypeName() const {
  return "CtrlMenuDummyBack";
}

const char* CtrlMenuPageTitleText::getTypeName() const {
  return "CtrlMenuPageTitleText";
}

const char* CtrlMenuInstructionText::getTypeName() const {
  return "CtrlMenuInstructionText";
}

const char* CtrlMenuObiTop::getTypeName() const {
  return "CtrlMenuObiTop";
}

const char* CtrlMenuObiBottom::getTypeName() const {
  return "CtrlMenuObiBottom";
}

void CtrlMenuBackButton::onUpdate() {
  if (mBmgId) {
    enum ActiveMask { ACTIVE_MASK_NONE = 0 };
    ActiveMask activePlayers =
        (ActiveMask)mParentGroup->getPage()->mManipulatorManager->mActiveLocalPlayerBitfield;
    u32 players = mLocalPlayerBitfield & activePlayers;
    Text::Info info;
    if (players & 1) {
      info.mPlayerId[0] = 0;
    } else if (players & 2) {
      info.mPlayerId[0] = 1;
    } else if (players & 4) {
      info.mPlayerId[0] = 2;
    } else if (players & 8) {
      info.mPlayerId[0] = 3;
    } else if (players & 0x10) {
      info.mPlayerId[0] = 4;
    } else {
      info.mPlayerId[0] = 0;
    }
    setMessage(mBmgId, &info);
  }
  if (mIsFading == TRUE) {
    if (mFade <= 1.0f) {
      mPane->SetAlpha(255.0f - nw4r::math::FAbs(255.0f * mFade));
      mFade += 0.1f;
    } else {
      mIsHidden = true;
    }
  }
}

void CtrlMenuBackButton::initSelf() {
  mPane = mLayout.getPaneByName("pause_w_null");
  mFade = 0.0f;
  setClickSoundId(6);
}

void CtrlMenuBackButton::setPositionAnim(Element& element, f32 frame) {
  if (mParentGroup->getPage()->getId() == PAGE_START_RACE) {
    element.trans.y = -100.0f * nw4r::math::FAbs(frame);
  }
  element.opacity = 255.0f - nw4r::math::FAbs(255.0f * frame);
  solve_screenSpace();
}

void CtrlMenuPageTitleText::load(s32 type) {
  ControlLoader loader(this);
  if (type == 1) {
    loader.load("bg", "MenuObiTitleTextOption", "MenuObiTitleTextOption",
                nullptr);
  } else {
    switch (getSectionId()) {
    case SECTION_MSG_UNLOCK_YELLOW:
      loader.load("control", "Course_MenuObiTitleText",
                  "MenuEndConfirmObiTitleText", nullptr);
      break;
    case SECTION_MSG_UNLOCK_ORANGE1:
      loader.load("control", "Driver_MenuObiTitleText",
                  "MenuEndConfirmObiTitleText", nullptr);
      break;
    case SECTION_MSG_UNLOCK_BLUE:
      loader.load("control", "Mii_MenuObiTitleText",
                  "MenuEndConfirmObiTitleText", nullptr);
      break;
    case SECTION_MSG_UNLOCK_ORANGE2:
      loader.load("control", "Vehicle_MenuObiTitleText",
                  "MenuEndConfirmObiTitleText", nullptr);
      break;
    default:
      if (mParentGroup->getPage()->getId() == PAGE_START_RACE) {
        loader.load("bg", "MenuObiTitleText", "MenuEndConfirmObiTitleText",
                    nullptr);
      } else {
        loader.load("bg", "MenuObiTitleText", "MenuObiTitleText", nullptr);
      }
      break;
    }
  }
}

void CtrlMenuBackButton::disable() {
  mIsFading = TRUE;
  setPlayerBitfield(0);
}

void CtrlMenuDummyBack::load(const char* folderName, const char* ctrName,
                             const char* variant, u32 localPlayerBitfield) {
  ControlLoader loader(this);
  const char* groups[] = {"Loop", "Loop", nullptr,
                          "Select", "Free", "FreeToSelect", "Select",
                          "SelectToFree", nullptr,
                          "SelectIn", "SelectIn", "SelectStop", nullptr,
                          "OK", "OK", "OKStop", nullptr,
                          nullptr};
  loader.load(folderName, ctrName, variant, groups);
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(3).playAnimationAtFrame(1, 0.0f);
  mLocalPlayerBitfield = localPlayerBitfield;
}

void CtrlMenuDummyBack::onUpdate() {
  s32 hudSlotId = -1;
  if ((mLocalPlayerBitfield & 1) &&
      getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad, 0)) {
    hudSlotId = 0;
  } else if ((mLocalPlayerBitfield & 2) &&
      getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad, 1)) {
    hudSlotId = 1;
  } else if ((mLocalPlayerBitfield & 4) &&
      getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad, 2)) {
    hudSlotId = 2;
  } else if ((mLocalPlayerBitfield & 8) &&
      getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad, 3)) {
    hudSlotId = 3;
  } else if ((mLocalPlayerBitfield & 0x10) &&
      getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad, 4)) {
    hudSlotId = 4;
  }
  if (hudSlotId != -1) {
    Text::Info info;
    info.mPlayerId[0] = hudSlotId;
    setMessage(0x7d1, &info);
    mIsHidden = false;
  } else {
    mIsHidden = true;
  }
}

void CtrlMenuPageTitleText::setMessage(s32 bmgId, const Text::Info* info) {
  if (bmgId == 0) {
    resetMsg();
  } else if (bmgId != -1) {
    LayoutUIControl::setMessage(bmgId, info);
  }
}

void CtrlMenuPageTitleText::setPositionAnim(Element& element, f32 frame) {
  if (mParentGroup->getPage()->getId() == PAGE_START_RACE) {
    element.trans.y = 100.0f * nw4r::math::FAbs(frame);
  }
  element.opacity = 255.0f - 255.0f * frame * frame;
  solve_screenSpace();
}

void CtrlMenuInstructionText::load() {
  ControlLoader loader(this);
  if (SECTION_MSG_UNLOCK_ORANGE1 <= getSectionId() &&
      getSectionId() <= SECTION_MSG_UNLOCK_YELLOW) {
    loader.load("common", "MenuObiInstructionText", "MenuObiInstructionText",
                nullptr);
  } else {
    loader.load("bg", "MenuObiInstructionText", "MenuObiInstructionText",
                nullptr);
  }
}

void CtrlMenuInstructionText::setPositionAnim(Element& element, f32 frame) {
  mDrawPriority = -10.0f;
  u8 alpha = 255.0f - 255.0f * frame * frame;
  getPaneByName("message_nul")->SetAlpha(alpha);
  getPaneByName("text_null")->SetAlpha(alpha);
  getPaneByName("text")->SetAlpha(alpha);
}

void CtrlMenuInstructionText::setMessage(s32 bmgId, const Text::Info* info) {
  if (bmgId == 0) {
    resetMsg();
  } else if (bmgId != -1) {
    mDrawPriority = -10.0f;
    mIsHidden = false;
    LayoutUIControl::setMessage(bmgId, info);
  }
}

void CtrlMenuObiTop::setPositionAnim(Element& element, f32 frame) {
  element.trans.y = 100.0f * nw4r::math::FAbs(frame);
  element.opacity = 255.0f - 255.0f * frame * frame;
  solve_screenSpace();
}

void CtrlMenuObiBottom::setPositionAnim(Element& element, f32 frame) {
  element.trans.y = -100.0f * nw4r::math::FAbs(frame);
  element.opacity = 255.0f - 255.0f * frame * frame;
  solve_screenSpace();
}

} // namespace UI
