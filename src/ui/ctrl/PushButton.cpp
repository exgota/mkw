// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/PushButton.hpp>

#include <string.h>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/Page.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>

class GameScene;
extern "C" GameScene* getGameScene();

namespace UI {

static inline EGG::Heap* getSceneHeap() {
  return reinterpret_cast<EGG::Heap**>(getGameScene())[0xc94 / 4];
}

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_SELECT = 1,
  ANIMATION_GROUP_SELECT_IN = 2,
  ANIMATION_GROUP_OK = 3,
};

enum {
  SELECT_ANIMATION_FREE = 0,
  SELECT_ANIMATION_FREE_TO_SELECT = 1,
  SELECT_ANIMATION_SELECT = 2,
  SELECT_ANIMATION_SELECT_TO_FREE = 3,
};

enum {
  SOUND_ID_SELECT = 7,
  SOUND_ID_CLICK = 8,
};

// Names of the animation groups, each followed by its animations.
static const char* sAnimations[] = {
    "Loop",     "Loop",         nullptr,
    "Select",   "Free",         "FreeToSelect", "Select", "SelectToFree", nullptr,
    "SelectIn", "SelectIn",     "SelectStop",   nullptr,
    "OK",       "OK",           "OKStop",       nullptr,
    nullptr,
};

const char* PushButton::getTypeName() const { return "PushButton"; }

PushButton::PushButton()
    : mOnSelectHandlerObj(this, &PushButton::handleSelect),
      mOnDeselectHandlerObj(this, &PushButton::handleDeselect),
      mOnClickHandlerObj(this, &PushButton::handleClick),
      mOnClickHandler(nullptr), mOnSelectHandler(nullptr),
      mOnDeselectHandler(nullptr), mButtonId(0), mLocalPlayerBitfield(1),
      mClickSoundId(SOUND_ID_CLICK) {}

PushButton::~PushButton() {}

inline void PushButton::onLoad() {}

// The page's manager as the kind that drives controls, or null.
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

void PushButton::load(const char* folderName, const char* ctrName,
                      const char* variant, u32 localPlayerBitfield, bool r8,
                      bool inaccessible) {
  mLocalPlayerBitfield = localPlayerBitfield;
  {
    ControlLoader loader(this);
    loader.load(folderName, ctrName, variant, sAnimations);
  }
  mManipulator.mBoundingBox.mTouchPane =
      dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
  mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
  mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
  mManipulator.init(0, r8, inaccessible);
  mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
  getControlsManager(getPage()->mManipulatorManager)->addControlManipulator(&mManipulator);
  mFuchiPattern = getPaneByName("fuchi_pattern");
  mColorBase = getPaneByName("color_base");
  onLoad();
}

void PushButton::loadWithAnims(const char** newAnims, const char* folderName,
                               const char* ctrName, const char* variant,
                               u32 localPlayerBitfield, bool r8) {
  mLocalPlayerBitfield = localPlayerBitfield;
  {
    ControlLoader loader(this);
    int count = 0;
    do {
      count++;
    } while (newAnims[count - 1] != nullptr || newAnims[count] != nullptr);
    const char** animations = new (getSceneHeap(), -4) const char*[count + 18];
    for (int i = 0; i < 17; i++) {
      animations[i] = sAnimations[i];
    }
    for (int i = 0; i < count; i++) {
      animations[i + 17] = newAnims[i];
    }
    animations[count + 17] = nullptr;
    loader.load(folderName, ctrName, variant, animations);
    delete[] animations;
  }
  mManipulator.mBoundingBox.mTouchPane =
      dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
  mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
  mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
  mManipulator.init(0, r8, false);
  mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
  dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)
      ->addControlManipulator(&mManipulator);
  mFuchiPattern = getPaneByName("fuchi_pattern");
  mColorBase = getPaneByName("color_base");
  onLoad();
}

extern "C" void PushButton_setFrontHandler(
    PushButton* button, const PtmfHolderBase_2A<void, PushButton&, u32>& handler, bool repeatable) {
  button->mOnClickHandler = &handler;
  button->mManipulator.setAction(FORWARD_PRESS, button->mOnClickHandlerObj, repeatable);
}

extern "C" void PushButton_setSelectHandler(
    PushButton* button, const PtmfHolderBase_2A<void, PushButton&, u32>& handler) {
  button->mOnSelectHandler = &handler;
}

extern "C" void PushButton_setDeselectHandler(
    PushButton* button, const PtmfHolderBase_2A<void, PushButton&, u32>& handler) {
  button->mOnDeselectHandler = &handler;
}

void PushButton::selectInitial(u32 hudSlotId) {
  mManipulator.mParentManager->setControlManipulator(hudSlotId, mManipulator, -1);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT)
      .playAnimationAtFrame(SELECT_ANIMATION_SELECT, 0.0f);
}

void PushButton::select(u32 hudSlotId) {
  mManipulator.mParentManager->setChildControlManipulator(hudSlotId,
                                                          mManipulator, -1);
}

void PushButton::selectFocus() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN)
      .playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK)
      .playAnimationAtFrame(0, 0.0f);
  playSound(mClickSoundId, -1);
  mClickSoundId = SOUND_ID_CLICK;
}

void PushButton::setPlayerBitfield(u32 bitField) {
  mLocalPlayerBitfield = bitField;
  mManipulator.setEnabledHudSlots(bitField);
}

void PushButton::init() {
  LayoutUIControl::init();
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP)
      .playAnimationAtFrameAndDisable(0, 0.0f);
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
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN)
      .playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK)
      .playAnimationAtFrame(1, 0.0f);
  mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
}

void PushButton::update() {
  LayoutUIControl::update();
  if (mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).mCurAnimation !=
      SELECT_ANIMATION_FREE) {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).activate();
    mDrawPriority = sSelectedDrawPriority;
  } else {
    mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP)
        .playAnimationAtFrameAndDisable(0, 30.0f);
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

bool PushButton::isSelected() const {
  s32 animation =
      mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT).mCurAnimation;
  return animation == SELECT_ANIMATION_SELECT ||
         animation == SELECT_ANIMATION_FREE_TO_SELECT;
}

f32 PushButton::getAnimationFrameSize() const {
  const AnimationGroup& group =
      mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK);
  f32 frameCount = group.mAnimations[0].mTransform->GetFrameSize();
  f32 rate = group.mSpeed;
  return frameCount / group.mAnimations[0].mSpeed / rate;
}

void PushButton::handleSelect(u32 hudSlotId, u32 r5) {
  AnimationGroup& group =
      mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT);
  switch (group.mCurAnimation) {
  case SELECT_ANIMATION_FREE:
    group.playAnimationAtFrame(SELECT_ANIMATION_FREE_TO_SELECT, 0.0f);
    break;
  case SELECT_ANIMATION_SELECT_TO_FREE:
    group.playAnimationAtPercent(SELECT_ANIMATION_FREE_TO_SELECT,
                                 1.0f - group.getPercent(group.mCurAnimation));
    break;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN)
      .playAnimationAtFrame(0, 0.0f);
  onSelect(hudSlotId);
  if (mOnSelectHandler != nullptr) {
    (*mOnSelectHandler)(*this, hudSlotId);
  }
  playSound(SOUND_ID_SELECT, hudSlotId);
}

void PushButton::onSelect(u32 hudSlotId) {}

void PushButton::handleDeselect(u32 hudSlotId, u32 r5) {
  if (!dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)
           ->isSelectedByOther(hudSlotId, mManipulator)) {
    AnimationGroup& group =
        mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT);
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
  onDeselect(hudSlotId);
  if (mOnDeselectHandler != nullptr) {
    (*mOnDeselectHandler)(*this, hudSlotId);
  }
}

void PushButton::onDeselect(u32 hudSlotId) {}

void PushButton::handleClick(u32 hudSlotId, u32 r5) {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_SELECT_IN)
      .playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK)
      .playAnimationAtFrame(0, 0.0f);
  onClick(hudSlotId, r5);
  if (mOnClickHandler != nullptr) {
    (*mOnClickHandler)(*this, hudSlotId);
  }
  playSound(mClickSoundId, hudSlotId);
  mClickSoundId = SOUND_ID_CLICK;
}

void PushButton::onClick(u32 hudSlotId, u32 r5) {}

void PushButton::setClickSoundId(u32 soundId) { mClickSoundId = soundId; }

const char* PushButtonScaleFade::getTypeName() const {
  return "PushButtonScaleFade";
}

PushButtonScaleFade::PushButtonScaleFade() {}

PushButtonScaleFade::~PushButtonScaleFade() {}

void PushButtonScaleFade::setPositionAnim(Element& element, f32 frame) {
  f32 scale;
  if (frame > 0.0f) {
    scale = 1.0f - frame;
  } else {
    scale = 1.0f + frame;
  }
  element.scale.x = scale;
  element.scale.y = scale;
  solve_screenSpace();
}

NW4R_UT_RTTI_DEF_DERIVED(PushButton, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(PushButtonScaleFade, PushButton);

} // namespace UI
