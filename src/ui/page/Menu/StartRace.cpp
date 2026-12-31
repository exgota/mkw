#include <ui/page/Menu/StartRace.hpp>

#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(StartRace, Menu);

Page* StartRace::getPageById(PageId id) {
  return dynamicCast<StartRace>(dynamicCast<Menu>(getSection()->mPages[id]));
}

void StartRace::onInit() {
  mActivePlayerBitfield = 1;
  mPlayerBitfield = 1;
  mHasBackButton = false;
  Menu::onInit();
}

UIControl* StartRace::createExternalControl(u32 externControlId) {
  switch (static_cast<s32>(externControlId)) {
  case 0: {
    PushButton* button = new PushButton;
    addControl(mControlCount++, button, 0);
    button->load("button", "MenuEndConfirm", "ButtonOK", mActivePlayerBitfield,
                 false, false);
    return button;
  }
  case 1: {
    CtrlMenuBackButton* button = new CtrlMenuBackButton;
    addControl(mControlCount++, button, 0);
    button->load("button", "Back", "ButtonBackMenuEndConfirm",
                 getActivePlayerBitfield(), false, true);
    setButtonHandlers(*button);
    return button;
  }
  }
  return nullptr;
}

int StartRace::getActivePlayerBitfield() const { return mActivePlayerBitfield; }

void StartRace::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

UIControl* StartRace::createControl(u32 controlId) {
  switch (static_cast<s32>(controlId)) {
  case 0: {
    BlackBackControlForMessage* back = new BlackBackControlForMessage;
    addControl(mControlCount++, back, 0);
    back->load("message_window", "RaceConfirmBack", "BlackBack");
    back->mDrawPriority = -100.0f;
    return back;
  }
  case 1: {
    CtrlMenuObiTop* top = new CtrlMenuObiTop;
    addControl(mControlCount++, top, 0);
    ControlLoader loader(top);
    const char* animations[] = {"Loop", "loop", nullptr, nullptr};
    loader.load("bg", "MenuObiTopRaceConfirm", "MenuEndConfirmObiTop",
                animations);
    top->mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    top->mDrawPriority = -20.0f;
    return top;
  }
  case 2: {
    mCtrlMenuObiBottom = new CtrlMenuObiBottom;
    addControl(mControlCount++, mCtrlMenuObiBottom, 0);
    ControlLoader loader(mCtrlMenuObiBottom);
    const char* animations[] = {"Loop", "loop", nullptr, nullptr};
    loader.load("bg", "MenuObiBottomRaceConfirm", "MenuEndConfirmObiBottom",
                animations);
    mCtrlMenuObiBottom->mAnimator.getAnimationGroupById(0)
        .playAnimationAtFrame(0, 0.0f);
    mCtrlMenuObiBottom->mDrawPriority = -20.0f;
    return mCtrlMenuObiBottom;
  }
  }
  return nullptr;
}

void StartRace::onActivate() {
  if (getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
      ::System::RaceConfig::Settings::MODE_FLAG_COMPETITION) {
    mTitleBmg = 0xde0;
  } else {
    switch (getRaceConfig()->mMenuScenario.mSettings.mGameMode) {
    case ::System::RaceConfig::Settings::GAMEMODE_BATTLE:
      mTitleBmg = 0xddf;
      break;
    case ::System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
      mTitleBmg = 0xde0;
      break;
    default:
      mTitleBmg = 0xdde;
      break;
    }
  }
  mHasButtonBeenPressed = false;
  mCtrlMenuObiBottom->mDrawPriority = -20.0f;
  Menu::onActivate();
}

void StartRace::afterControlUpdate() {
  switch (mHasButtonBeenPressed) {
  case true:
    holdSound(0xd2, -1);
    break;
  case false:
    holdSound(0xd1, -1);
    break;
  }
}

void StartRace::onButtonClick(PushButton& button, u32 hudSlotId) {
  mHasButtonBeenPressed = button.mButtonId == 0;
  s32 animDirection = !mHasButtonBeenPressed;
  f32 delay = button.getAnimationFrameSize();
  endStateAnimated(animDirection, delay);
}

void StartRace::onExternalButtonSelect(PushButton& button, u32 hudSlotId) {}

void StartRace::onButtonDeselect(PushButton& button, u32 hudSlotId) {}

void StartRace::onBackPress(u32 hudSlotId) {
  mHasButtonBeenPressed = false;
  endStateAnimated(!mHasButtonBeenPressed, 0.0f);
}

int StartRace::getPlayerBitfield() const { return mPlayerBitfield; }

ManipulatorManager& StartRace::getManipulatorManager() {
  return mControlsManipulatorManager;
}

StartRace::~StartRace() {}

} // namespace Pages
} // namespace UI
