// The box that a friend code is typed into, and the letters inside it.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/NumericEditBox.hpp>

#include <stdio.h>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/Page.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/text/Text.hpp>

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_SELECT = 1,
};

enum {
  SELECT_ANIMATION_FREE = 0,
  SELECT_ANIMATION_FREE_TO_SELECT = 1,
  SELECT_ANIMATION_SELECT = 2,
  SELECT_ANIMATION_SELECT_TO_FREE = 3,
};

enum {
  LETTER_ANIMATION_GROUP_INPUT = 0,
  LETTER_ANIMATION_GROUP_SELECT_IN = 1,
  LETTER_ANIMATION_GROUP_CURSOR = 2,
};

enum {
  SOUND_ID_REMOVE_DIGIT = 0x18,
  SOUND_ID_SELECT = 0x19,
  SOUND_ID_CLICK = 0x1a,
};

enum {
  MESSAGE_ID_DIGIT = 0x13f1,
};

// Names of the animation groups, each followed by its animations.
static const char* sAnimations[] = {
    "Loop",   "Loop", nullptr,
    "Select", "Free", "FreeToSelect", "Select", "SelectToFree", nullptr,
    nullptr,
};

const char* NumericEditBox::getTypeName() const { return "NumericEditBox"; }

NumericEditBox::NumericEditBox()
    : mOnSelectHandlerObj(this, &NumericEditBox::handleSelect),
      mOnDeselectHandlerObj(this, &NumericEditBox::handleDeselect),
      mOnClickHandlerObj(this, &NumericEditBox::handleClick),
      mOnRightPressHandlerObj(this, &NumericEditBox::handleRightPress),
      mOnLeftPressHandlerObj(this, &NumericEditBox::handleLeftPress),
      mLocalPlayerBitfield(1), mDigitCount(1), mCursor(0) {}

NumericEditBox::~NumericEditBox() { delete[] mDigits; }

void NumericEditBox::load(s32 digitCount, const char* folderName, const char* boxCtrName,
                          const char* variant, const char* digitCtrName, const char* digitVariant,
                          u32 localPlayerBitfield, bool r5, bool inaccessible) {
  mDigitCount = digitCount;
  mDigits = new EditLetter[mDigitCount + 1];
  mCursor = 0;
  mLocalPlayerBitfield = localPlayerBitfield;
  initControlGroup(mDigitCount + 1);
  for (int i = 0; i < mDigitCount + 1; i++) {
    addControl(i, &mDigits[i]);
    mDigits[i].load(folderName, digitCtrName, digitVariant);
    mDigits[i].toggleCursor(i == mCursor);
  }
  {
    ControlLoader loader(this);
    loader.load(folderName, boxCtrName, variant, sAnimations);
  }
  for (int i = 0; i < mDigitCount + 1; i++) {
    char paneName[32];
    sprintf(paneName, "text_n_%02d", i);
    mDigits[i].setRootPane(paneName);
  }
  mManipulator.init(mDigitCount + 1, r5, inaccessible);
  mManipulator.mBoundingBox.mTouchPane = dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
  mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
  mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
  for (int i = 0; i < mDigitCount + 1; i++) {
    mManipulator.mChildrenControlsBoundingBoxArray[i].mTouchPane =
        getTouchPane(mDigits[i]);
    mManipulator.mChildrenControlsBoundingBoxArray[i].mBool_0x24 = false;
  }
  mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
  mManipulator.setAction(RIGHT_PRESS, mOnRightPressHandlerObj, false);
  mManipulator.setAction(LEFT_PRESS, mOnLeftPressHandlerObj, false);
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
  dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)
      ->addControlManipulator(&mManipulator);
  mFuchiPattern = getPaneByName("fuchi_pattern");
  mColorBase = getPaneByName("color_base");
  onLoad();
}

void NumericEditBox::onLoad() {}

void NumericEditBox::selectInitial(u32 hudSlotId) {
  mManipulator.mParentManager->setControlManipulator(hudSlotId, mManipulator, -1);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT)
      .playAnimationAtFrame(SELECT_ANIMATION_SELECT, 0.0f);
}

void NumericEditBox::select(u32 hudSlotId) {
  mManipulator.mParentManager->setChildControlManipulator(hudSlotId, mManipulator, -1);
}

void NumericEditBox::setPlayerBitfield(u32 bitField) {
  mLocalPlayerBitfield = bitField;
  mManipulator.setEnabledHudSlots(bitField);
}

void NumericEditBox::removeAllDigits() {
  mCursor = 0;
  for (int i = 0; i < mDigitCount + 1; i++) {
    mDigits[i].removeDigit();
    mDigits[i].toggleCursor(i == mCursor);
  }
}

bool NumericEditBox::hasFullDigits() {
  for (int i = 0; i < mDigitCount; i++) {
    if (mDigits[i].mCurDigit < 0) {
      return false;
    }
  }
  return true;
}

bool NumericEditBox::hasNoDigits() {
  for (int i = 0; i < mDigitCount; i++) {
    if (mDigits[i].mCurDigit >= 0) {
      return false;
    }
  }
  return true;
}

u64 NumericEditBox::computeSum() {
  u64 sum = 0;
  for (int i = 0; i < mDigitCount; i++) {
    sum *= 10;
    s32 digit = mDigits[i].mCurDigit;
    if (digit >= 0) {
      sum += digit;
    }
  }
  return sum;
}

void NumericEditBox::addDigit(s32 digit) {
  if (mCursor >= mDigitCount) {
    return;
  }
  for (int i = mDigitCount - 2; i >= mCursor; i--) {
    if (mDigits[i].mCurDigit >= 0) {
      mDigits[i + 1].setDigit(mDigits[i].mCurDigit);
    } else {
      mDigits[i + 1].removeDigit();
    }
  }
  mDigits[mCursor].setDigit(digit);
  mDigits[mCursor].animateDigit();
  if (mCursor < mDigitCount) {
    mDigits[mCursor].toggleCursor(false);
    mCursor++;
    mDigits[mCursor].toggleCursor(true);
  }
}

void NumericEditBox::removeDigit() {
  if (mCursor > 0) {
    for (int i = mCursor; i < mDigitCount; i++) {
      if (mDigits[i].mCurDigit >= 0) {
        mDigits[i - 1].setDigit(mDigits[i].mCurDigit);
      } else {
        mDigits[i - 1].removeDigit();
      }
    }
    mDigits[mDigitCount - 1].removeDigit();
    mDigits[mCursor].toggleCursor(false);
    mCursor--;
    mDigits[mCursor].toggleCursor(true);
  } else if (mDigits[0].mCurDigit >= 0) {
    for (int i = 1; i < mDigitCount; i++) {
      if (mDigits[i].mCurDigit >= 0) {
        mDigits[i - 1].setDigit(mDigits[i].mCurDigit);
      } else {
        mDigits[i - 1].removeDigit();
      }
    }
    mDigits[mDigitCount - 1].removeDigit();
  }
  playSound(SOUND_ID_REMOVE_DIGIT, -1);
}

void NumericEditBox::init() {
  LayoutUIControl::init();
  bool isSelected = false;
  for (int i = 0; i < 5; i++) {
    if (mManipulator.mParentManager->mHolders[i].mCurManipulator == &mManipulator) {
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
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 30.0f);
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
}

void NumericEditBox::update() {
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

void NumericEditBox::handleSelect(u32 hudSlotId, u32 childId) {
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
  playSound(SOUND_ID_SELECT, hudSlotId);
}

void NumericEditBox::handleDeselect(u32 hudSlotId, u32 childId) {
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

// Moves the cursor to the letter that was clicked.
void NumericEditBox::handleClick(u32 hudSlotId, u32 childId) {
  int index = childId;
  if (index >= 0 && (index == 0 || mDigits[index - 1].mCurDigit >= 0)) {
    mDigits[mCursor].toggleCursor(false);
    mCursor = index;
    mDigits[mCursor].toggleCursor(true);
  }
  playSound(SOUND_ID_CLICK, hudSlotId);
}

void NumericEditBox::handleRightPress(u32 hudSlotId, u32 childId) {
  mDigits[mCursor].toggleCursor(false);
  if (mCursor < mDigitCount && mDigits[mCursor].mCurDigit >= 0) {
    mCursor++;
  }
  mDigits[mCursor].toggleCursor(true);
  playSound(SOUND_ID_SELECT, hudSlotId);
}

void NumericEditBox::handleLeftPress(u32 hudSlotId, u32 childId) {
  mDigits[mCursor].toggleCursor(false);
  if (mCursor > 0) {
    mCursor--;
  }
  mDigits[mCursor].toggleCursor(true);
  playSound(SOUND_ID_SELECT, hudSlotId);
}

const char* NumericEditBox::EditLetter::getTypeName() const {
  return "NumericEditBox::EditLetter";
}

NumericEditBox::EditLetter::EditLetter() {}

NumericEditBox::EditLetter::~EditLetter() {}

void NumericEditBox::EditLetter::load(const char* folderName, const char* ctrName,
                                      const char* variant) {
  static const char* animations[] = {
      "Input",    "Input",    "InputOff",   nullptr,
      "SelectIn", "SelectIn", "SelectStop", nullptr,
      "Cursor",   "Cursor",   nullptr,
      nullptr,
  };
  ControlLoader loader(this);
  loader.load(folderName, ctrName, variant, animations);
  mCurDigit = -1;
}

void NumericEditBox::EditLetter::init() {
  LayoutUIControl::init();
  mAnimator.getAnimationGroupById(LETTER_ANIMATION_GROUP_INPUT).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(LETTER_ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(LETTER_ANIMATION_GROUP_CURSOR).playAnimationAtFrame(0, 0.0f);
}

void NumericEditBox::EditLetter::update() { LayoutUIControl::update(); }

void NumericEditBox::EditLetter::setDigit(s32 digit) {
  mCurDigit = digit;
  Text::Info info;
  info.mIntToPass[0] = digit;
  setMessage(MESSAGE_ID_DIGIT, &info);
}

void NumericEditBox::EditLetter::removeDigit() {
  mCurDigit = -1;
  resetMsg();
}

void NumericEditBox::EditLetter::toggleCursor(bool isEnabled) {
  getPaneByName("cursor_n")->SetVisible(isEnabled);
}

void NumericEditBox::EditLetter::animateDigit() {
  mAnimator.getAnimationGroupById(LETTER_ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
}

void NumericEditBox::EditLetter::func_805cad74() {}

NW4R_UT_RTTI_DEF_DERIVED(NumericEditBox, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(NumericEditBox::EditLetter, LayoutUIControl);

} // namespace UI
