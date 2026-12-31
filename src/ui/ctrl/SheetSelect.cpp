// Two arrows that turn the pages of a list.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/SheetSelect.hpp>

#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/Page.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_SELECT = 1,
  ANIMATION_GROUP_SELECT_IN = 2,
  ANIMATION_GROUP_OK = 3,
  ANIMATION_GROUP_ACTIVE = 4,
};

enum {
  SELECT_ANIMATION_FREE = 0,
  SELECT_ANIMATION_FREE_TO_SELECT = 1,
  SELECT_ANIMATION_SELECT = 2,
  SELECT_ANIMATION_SELECT_TO_FREE = 3,
};

enum {
  ACTIVE_ANIMATION_ON = 0,
  ACTIVE_ANIMATION_OFF = 1,
};

enum {
  SOUND_ID_LEFT = 0x14,
  SOUND_ID_RIGHT = 0x15,
  SOUND_ID_SELECT = 0x16,
};

NW4R_UT_RTTI_DEF_DERIVED(SheetSelectControl, UIControl);
NW4R_UT_RTTI_DEF_DERIVED(SheetSelectControl::SheetSelectButton, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(SheetSelectControlScaleFade, SheetSelectControl);

const char* SheetSelectControl::getTypeName() const { return "SheetSelectControl"; }

SheetSelectControl::SheetSelectControl()
    : mRightArrowHandler(nullptr), mLeftArrowHandler(nullptr), mLocalPlayerBitfield(0),
      unk_0xA4(0) {}

SheetSelectControl::~SheetSelectControl() {}

void SheetSelectControl::load(const char* folderName, const char* rightArrowCtrName,
                              const char* rightArrowVariant, const char* leftArrowCtrName,
                              const char* leftArrowVariant, u32 localPlayerBitfield, bool r10,
                              bool inaccessible) {
  mLocalPlayerBitfield = localPlayerBitfield;
  initControlGroup(2);
  addControl(0, &mRightArrow);
  addControl(1, &mLeftArrow);
  mRightArrow.load(SheetSelectButton::BUTTON_RIGHT, folderName, rightArrowCtrName,
                   rightArrowVariant, r10, inaccessible);
  mLeftArrow.load(SheetSelectButton::BUTTON_LEFT, folderName, leftArrowCtrName, leftArrowVariant,
                  r10, inaccessible);
  onLoad();
}

void SheetSelectControl::onLoad() {}

} // namespace UI

extern "C" void SheetSelectControl_setRightHandler(
    UI::SheetSelectControl* control,
    const UI::PtmfHolderBase_2A<void, UI::SheetSelectControl&, u32>& handler) {
  control->mRightArrowHandler = &handler;
}

extern "C" void SheetSelectControl_setLeftHandler(
    UI::SheetSelectControl* control,
    const UI::PtmfHolderBase_2A<void, UI::SheetSelectControl&, u32>& handler) {
  control->mLeftArrowHandler = &handler;
}

namespace UI {

void SheetSelectControl::setEnabledHudSlots(u32 localPlayerBitfield) {
  mRightArrow.setEnabledHudSlots(localPlayerBitfield);
  mLeftArrow.setEnabledHudSlots(localPlayerBitfield);
  mLocalPlayerBitfield = localPlayerBitfield;
}

void SheetSelectControl::setArrowsEnabled(bool isLeftEnabled, bool isRightEnabled) {
  mRightArrow.setEnabled(isRightEnabled);
  mLeftArrow.setEnabled(isLeftEnabled);
}

void SheetSelectControl::init() {
  UIControl::init();
  mRightArrow.setEnabledHudSlots(mLocalPlayerBitfield);
  mLeftArrow.setEnabledHudSlots(mLocalPlayerBitfield);
}

void SheetSelectControl::update() { UIControl::update(); }

void SheetSelectControl::pressRight(u32 hudSlotId) {
  if (mRightArrowHandler != nullptr) {
    (*mRightArrowHandler)(*this, hudSlotId);
  }
  onRight(hudSlotId);
  playSound(SOUND_ID_RIGHT, hudSlotId);
}

void SheetSelectControl::onRight(u32) {}

void SheetSelectControl::pressLeft(u32 hudSlotId) {
  if (mLeftArrowHandler != nullptr) {
    (*mLeftArrowHandler)(*this, hudSlotId);
  }
  onLeft(hudSlotId);
  playSound(SOUND_ID_LEFT, hudSlotId);
}

void SheetSelectControl::onLeft(u32) {}

// Names of the animation groups, each followed by its animations.
static const char* sAnimations[] = {
    "Loop",     "Loop",     nullptr,
    "Select",   "Free",     "FreeToSelect", "Select", "SelectToFree", nullptr,
    "SelectIn", "SelectIn", "SelectStop",   nullptr,
    "OK",       "OK",       "OKStop",       nullptr,
    "Active",   "Active",   "Inactive",     nullptr,
    nullptr,
};

const char* SheetSelectControl::SheetSelectButton::getTypeName() const {
  return "SheetSelectControl::SheetSelectButton";
}

SheetSelectControl::SheetSelectButton::SheetSelectButton()
    : mOnSelectHandlerObj(this, &SheetSelectButton::handleSelect),
      mOnDeselectHandlerObj(this, &SheetSelectButton::handleDeselect),
      mOnClickHandlerObj(this, &SheetSelectButton::handleClick) {}

SheetSelectControl::SheetSelectButton::~SheetSelectButton() {}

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

__declspec(noinline) void SheetSelectControl::SheetSelectButton::load(
    s32 buttonId, const char* folderName, const char* ctrName, const char* variant, bool r8,
    bool inaccessible) {
  mButtonId = buttonId;
  mLocalPlayerBitfield = 0;
  mIsEnabled = true;
  {
    ControlLoader loader(this);
    loader.load(folderName, ctrName, variant, sAnimations);
  }
  mManipulator.mBoundingBox.mTouchPane = dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
  mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
  mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
  mManipulator.init(0, r8, inaccessible);
  mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
  switch (buttonId) {
  case BUTTON_RIGHT:
    mManipulator.setAction(RIGHT_PRESS, mOnClickHandlerObj, true);
    break;
  case BUTTON_LEFT:
    mManipulator.setAction(LEFT_PRESS, mOnClickHandlerObj, true);
    break;
  }
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
  getControlsManager(getPage()->mManipulatorManager)->addControlManipulator(&mManipulator);
  mFuchiPattern = getPaneByName("fuchi_pattern");
  mColorBase = getPaneByName("color_base");
}

void SheetSelectControl::SheetSelectButton::init() {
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
  if (mIsEnabled) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE)
        .playAnimationAtFrame(ACTIVE_ANIMATION_ON, 0.0f);
  } else {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE)
        .playAnimationAtFrame(ACTIVE_ANIMATION_OFF, 0.0f);
  }
}

void SheetSelectControl::SheetSelectButton::update() {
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
  if (mIsEnabled == true && mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE).mCurAnimation !=
                                ACTIVE_ANIMATION_ON) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE)
        .playAnimationAtFrame(ACTIVE_ANIMATION_ON, 0.0f);
  } else if (!mIsEnabled &&
             mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE).mCurAnimation !=
                 ACTIVE_ANIMATION_OFF &&
             mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).mCurAnimation != 0) {
    // The button stays bright until its press animation is over.
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_ACTIVE)
        .playAnimationAtFrame(ACTIVE_ANIMATION_OFF, 0.0f);
  }
}

void SheetSelectControl::SheetSelectButton::setEnabledHudSlots(u32 localPlayerBitfield) {
  mLocalPlayerBitfield = localPlayerBitfield;
  if (mIsEnabled) {
    mManipulator.setEnabledHudSlots(localPlayerBitfield);
  }
}

void SheetSelectControl::SheetSelectButton::setEnabled(bool isEnabled) {
  mIsEnabled = isEnabled;
  if (mIsEnabled) {
    mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
  } else {
    mManipulator.setEnabledHudSlots(0);
  }
}

SheetSelectControl* SheetSelectControl::SheetSelectButton::getSheetSelectControl() {
  return dynamicCast<SheetSelectControl>(getGroup()->getParent());
}

inline void SheetSelectControl::SheetSelectButton::press(u32 hudSlotId) {
  SheetSelectControl* control = getSheetSelectControl();
  switch (mButtonId) {
  case BUTTON_RIGHT:
    control->pressRight(hudSlotId);
    break;
  case BUTTON_LEFT:
    control->pressLeft(hudSlotId);
    break;
  }
}

void SheetSelectControl::SheetSelectButton::handleSelect(u32 hudSlotId, u32 childId) {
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
  ManipulatorManager* manager = getPage()->mManipulatorManager;
  if (dynamicCast<ControlsManipulatorManager>(manager)->isActionAllowed(hudSlotId)) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
    press(hudSlotId);
  }
  playSound(SOUND_ID_SELECT, hudSlotId);
}

void SheetSelectControl::SheetSelectButton::handleDeselect(u32 hudSlotId, u32 childId) {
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

void SheetSelectControl::SheetSelectButton::handleClick(u32 hudSlotId, u32 childId) {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
  press(hudSlotId);
}

void SheetSelectControl::SheetSelectButton::setPositionAnim(Element& element, f32 frame) {
  if (getSheetSelectControl()->getArrowAnimationType() != ARROW_ANIMATION_SLIDE) {
    f32 scale;
    if (frame > 0.0f) {
      scale = 1.0f - frame;
    } else {
      scale = 1.0f + frame;
    }
    element.scale.x = scale;
    element.scale.y = scale;
    solve_screenSpace();
  } else {
    LayoutUIControl::setPositionAnim(element, frame);
  }
}

int SheetSelectControl::getArrowAnimationType() const { return ARROW_ANIMATION_SLIDE; }

const char* SheetSelectControlScaleFade::getTypeName() const {
  return "SheetSelectControlScaleFade";
}

int SheetSelectControlScaleFade::getArrowAnimationType() const { return ARROW_ANIMATION_SCALE; }

} // namespace UI
