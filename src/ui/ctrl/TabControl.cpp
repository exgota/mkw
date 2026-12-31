// A row of buttons of which one is chosen.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/TabControl.hpp>

#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/Page.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_SELECT = 1,
  ANIMATION_GROUP_SELECT_IN = 2,
  ANIMATION_GROUP_OK = 3,
  ANIMATION_GROUP_CHOICE = 4,
};

enum {
  SELECT_ANIMATION_FREE = 0,
  SELECT_ANIMATION_FREE_TO_SELECT = 1,
  SELECT_ANIMATION_SELECT = 2,
  SELECT_ANIMATION_SELECT_TO_FREE = 3,
};

enum {
  CHOICE_ANIMATION_OFF = 0,
  CHOICE_ANIMATION_OFF_TO_ON = 1,
  CHOICE_ANIMATION_ON = 2,
  CHOICE_ANIMATION_ON_TO_OFF = 3,
};

enum {
  SOUND_ID_SELECT = 0xc,
  SOUND_ID_CLICK = 0xd,
};

NW4R_UT_RTTI_DEF_DERIVED(TabControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(TabControl::OptionButton, LayoutUIControl);

const char* TabControl::getTypeName() const { return "TabControl"; }

TabControl::TabControl()
    : mOnClickHandler(nullptr), mLocalPlayerBitfield(1), mButtonCount(0), mSelectedButtonId(-1),
      unk_0x184(0) {}

TabControl::~TabControl() { delete[] mButtons; }

void TabControl::load(s32 buttonCount, s32 initialButtonId, const char* folderName,
                      const char* ctrName, const char** variants, u32 localPlayerBitfield, bool r10,
                      bool inaccessible) {
  mLocalPlayerBitfield = localPlayerBitfield;
  mButtonCount = buttonCount;
  mSelectedButtonId = initialButtonId;
  mButtons = new OptionButton[buttonCount];
  initControlGroup(mButtonCount);
  for (int i = 0; i < mButtonCount; i++) {
    addControl(i, &mButtons[i]);
    mButtons[i].load(i, folderName, ctrName, variants[i], r10, inaccessible);
    mButtons[i].setInitialState(i == mSelectedButtonId);
  }
  for (int i = 0; i < mButtonCount; i++) {
    mButtons[i].setEnabledHudSlots(mLocalPlayerBitfield);
  }
  onLoad();
}

void TabControl::onLoad() {}

void TabControl::setOnClickHandler(const ClickHandler& handler) { mOnClickHandler = &handler; }

void TabControl::setEnabledHudSlots(u32 localPlayerBitfield) {
  for (int i = 0; i < mButtonCount; i++) {
    mButtons[i].setEnabledHudSlots(localPlayerBitfield);
  }
  mLocalPlayerBitfield = localPlayerBitfield;
}

void TabControl::selectInitial(s32 buttonId) {
  mSelectedButtonId = buttonId;
  for (int i = 0; i < mButtonCount; i++) {
    mButtons[i].setInitialState(i == mSelectedButtonId);
  }
}

void TabControl::selectButtonSilently(s32 buttonId) {
  mSelectedButtonId = buttonId;
  for (int i = 0; i < mButtonCount; i++) {
    mButtons[i].setState(i == mSelectedButtonId);
  }
}

void TabControl::init() {
  UIControl::init();
  showSelectedButton();
  for (int i = 0; i < mButtonCount; i++) {
    mButtons[i].setEnabledHudSlots(mLocalPlayerBitfield);
  }
}

void TabControl::update() { UIControl::update(); }

void TabControl::selectButton(u32 hudSlotId, s32 buttonId) {
  if (buttonId != mSelectedButtonId) {
    mButtons[mSelectedButtonId].setState(false);
    mButtons[buttonId].setState(true);
    mSelectedButtonId = buttonId;
    if (mOnClickHandler != nullptr) {
      (*mOnClickHandler)(*this, hudSlotId, mSelectedButtonId);
    }
  }
}

// Names of the animation groups, each followed by its animations.
static const char* sAnimations[] = {
    "Loop",     "Loop",      nullptr,
    "Select",   "Free",      "FreeToSelect",   "Select",   "SelectToFree",  nullptr,
    "SelectIn", "SelectIn",  "SelectStop",     nullptr,
    "OK",       "OK",        "OKStop",         nullptr,
    "Choice",   "ChoiceOff", "ChoiceOffToOn",  "ChoiceOn", "ChoiceOnToOff", nullptr,
    nullptr,
};

const char* TabControl::OptionButton::getTypeName() const { return "TabControl::OptionButton"; }

TabControl::OptionButton::OptionButton()
    : mOnSelectHandlerObj(this, &OptionButton::handleSelect),
      mOnDeselectHandlerObj(this, &OptionButton::handleDeselect),
      mOnClickHandlerObj(this, &OptionButton::handleClick) {}

TabControl::OptionButton::~OptionButton() {}

//! The page's manager as the kind that drives controls, or null.
static inline ControlsManipulatorManager* getControlsManager(ManipulatorManager* manager) {
  if (manager == nullptr) {
    return nullptr;
  }
  const nw4r::ut::detail::RuntimeTypeInfo* type = &ControlsManipulatorManager::typeInfo;
  if (manager && manager->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
    return static_cast<ControlsManipulatorManager*>(manager);
  }
  return nullptr;
}

__declspec(noinline) void TabControl::OptionButton::load(s32 buttonId, const char* folderName, const char* ctrName,
                                    const char* variant, bool r8, bool inaccessible) {
  mButtonId = buttonId;
  {
    ControlLoader loader(this);
    loader.load(folderName, ctrName, variant, sAnimations);
  }
  mManipulator.mBoundingBox.mTouchPane = dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
  mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
  mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
  mManipulator.init(0, r8, inaccessible);
  mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
  getControlsManager(getPage()->mManipulatorManager)->addControlManipulator(&mManipulator);
  mFuchiPattern = getPaneByName("fuchi_pattern");
  mColorBase = getPaneByName("color_base");
}

void TabControl::OptionButton::init() {
  LayoutUIControl::init();
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 0.0f);
  ControlsManipulatorManager* manager =
      dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager);
  bool isSelected = false;
  for (int i = 0; i < 5; i++) {
    if (manager->mHolders[i].mCurManipulator == &mManipulator) {
      isSelected = true;
      break;
    }
  }
  if (isSelected) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT)
        .playAnimationAtFrame(SELECT_ANIMATION_SELECT, 0.0f);
  } else {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT)
        .playAnimationAtFrame(SELECT_ANIMATION_FREE, 0.0f);
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(1, 0.0f);
}

void TabControl::OptionButton::update() {
  LayoutUIControl::update();
  if (mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).mCurAnimation !=
      SELECT_ANIMATION_FREE) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).activate();
    mDrawPriority = sSelectedDrawPriority;
  } else {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 30.0f);
    mDrawPriority = sDefaultDrawPriority;
  }
  if (mFuchiPattern != nullptr) {
    GXColorS10 primary;
    GXColorS10 secondary;
    mManipulator.getHudColor(&primary, &secondary);
    mFuchiPattern->GetMaterial()->SetTevColor(0, primary);
    mFuchiPattern->GetMaterial()->SetTevColor(1, secondary);
  }
  if (mColorBase != nullptr) {
    GXColorS10 color;
    mManipulator.getHudColorSingle(&color);
    mColorBase->GetMaterial()->SetTevColor(0, color);
    mColorBase->GetMaterial()->SetTevColor(1, color);
  }
}

void TabControl::OptionButton::setEnabledHudSlots(u32 localPlayerBitfield) {
  mManipulator.setEnabledHudSlots(localPlayerBitfield);
}

TabControl* TabControl::OptionButton::getTabControl() {
  return dynamicCast<TabControl>(dynamicCast<LayoutUIControl>(getGroup()->getParent()));
}

void TabControl::OptionButton::setInitialState(bool isChosen) {
  AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_CHOICE);
  if (isChosen) {
    group.playAnimationAtFrame(CHOICE_ANIMATION_ON, 0.0f);
  } else {
    group.playAnimationAtFrame(CHOICE_ANIMATION_OFF, 0.0f);
  }
}

__declspec(noinline) void TabControl::OptionButton::setState(bool isChosen) {
  AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_CHOICE);
  if (isChosen) {
    switch (group.mCurAnimation) {
    case CHOICE_ANIMATION_OFF:
      group.playAnimationAtFrame(CHOICE_ANIMATION_OFF_TO_ON, 0.0f);
      break;
    case CHOICE_ANIMATION_ON_TO_OFF:
      group.playAnimationAtFrame(CHOICE_ANIMATION_OFF_TO_ON,
                                 1.0f - group.getPercent(group.mCurAnimation));
      break;
    }
  } else {
    switch (group.mCurAnimation) {
    case CHOICE_ANIMATION_OFF_TO_ON:
      group.playAnimationAtFrame(CHOICE_ANIMATION_ON_TO_OFF,
                                 1.0f - group.getPercent(group.mCurAnimation));
      break;
    case CHOICE_ANIMATION_ON:
      group.playAnimationAtFrame(CHOICE_ANIMATION_ON_TO_OFF, 0.0f);
      break;
    }
    playSound(SOUND_ID_CLICK, -1);
  }
}

void TabControl::OptionButton::handleSelect(u32 hudSlotId, u32 childId) {
  AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT);
  switch (group.mCurAnimation) {
  case SELECT_ANIMATION_FREE:
    group.playAnimationAtFrame(SELECT_ANIMATION_FREE_TO_SELECT, 0.0f);
    break;
  case SELECT_ANIMATION_SELECT_TO_FREE:
    group.playAnimationAtPercent(SELECT_ANIMATION_FREE_TO_SELECT,
                                 1.0f - group.getPercent(group.mCurAnimation));
    break;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
  playSound(SOUND_ID_SELECT, hudSlotId);
}

void TabControl::OptionButton::handleDeselect(u32 hudSlotId, u32 childId) {
  if (!dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)
           ->isSelectedByOther(hudSlotId, mManipulator)) {
    AnimationGroup& group = mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT);
    switch (group.mCurAnimation) {
    case SELECT_ANIMATION_FREE_TO_SELECT:
      group.playAnimationAtPercent(SELECT_ANIMATION_SELECT_TO_FREE,
                                   1.0f - group.getPercent(group.mCurAnimation));
      break;
    case SELECT_ANIMATION_SELECT:
      group.playAnimationAtFrame(SELECT_ANIMATION_SELECT_TO_FREE, 0.0f);
      break;
    }
  }
}

void TabControl::OptionButton::handleClick(u32 hudSlotId, u32 childId) {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
  getTabControl()->selectButton(hudSlotId, mButtonId);
  playSound(SOUND_ID_CLICK, hudSlotId);
}

} // namespace UI
