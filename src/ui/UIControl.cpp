#include <ui/UIControl.hpp>

#include <ui/Page.hpp>
#include <ui/Sound.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

#define SOUND_ID_NONE 0xFFFFFFFF

const f32 UIControl::sDefaultDrawPriority = 0.0f;

UIControl::UIControl()
    : mParentGroup(nullptr), mDrawPriority(0.0f), mIsHidden(false),
      mDrawPass(0), mAnimated(true), mAnimationDelay(0.0f),
      mOnEntranceSoundId(-1), mOnExitSoundId(-1) {}

struct UnkStruct {
  ~UnkStruct();
};

UnkStruct::~UnkStruct() {}

UIControl::~UIControl() {}

void UIControl::debug() { mChildrenGroup.debug(); }

void UIControl::init() {
  initSelf();
  mChildrenGroup.init();
}

void UIControl::update() {
  onUpdate();
  mChildrenGroup.calc();
}

void UIControl::draw(int drawPass) {
  if (getParent() == nullptr && drawPass != mDrawPass) {
    return;
  }
  if (mIsHidden) {
    return;
  }
  mChildrenGroup.draw(drawPass);
}

void UIControl::setPosition(f32 frame) {
  if (!mAnimated) {
    frame = 0.0f;
  }
  setPositionAnim(mAnimPosition, frame);
}

void UIControl::playAnimSound(u32 isActivating, u32 animDirection) {
  if (isActivating == true && mOnEntranceSoundId != SOUND_ID_NONE) {
    playSound(mOnEntranceSoundId, -1);
  } else if (isActivating == false && mOnExitSoundId != SOUND_ID_NONE) {
    playSound(mOnExitSoundId, -1);
  }
  onPlayAnimSound(isActivating, animDirection);
}

void UIControl::setPositionAnim(Element& element, f32 frame) {
  element.trans.x =
      -SectionMgr::sInstance->mCurSection->mPointerTranslationBoxSize.x * frame;
  updateScreenPosition();
}

void UIControl::initControlGroup(u32 controlCount) {
  mChildrenGroup.create(this, controlCount);
}

void UIControl::addControl(u32 childId, UIControl* child) {
  mChildrenGroup.insert(childId, child, mDrawPass);
}

f32 UIControl::getAnimationDelay() const {
  f32 delay = mAnimationDelay;
  UIControl* parent = getParent();
  if (parent != nullptr) {
    delay += parent->getAnimationDelay();
  }
  if (delay < 0.0f) {
    delay = 0.0f;
  }
  return delay;
}

void UIControl::setParentControlGroup(ControlGroup* controlGroup,
                                      u32 drawPass) {
  mParentGroup = controlGroup;
  mDrawPass = drawPass;
}

void UIControl::setSoundIds(u32 onEntranceSoundId, u32 onExitSoundId) {
  mOnEntranceSoundId = onEntranceSoundId;
  mOnExitSoundId = onExitSoundId;
}

const char* UIControl::getTypeName_Public() const { return getTypeName(); }

const char* UIControl::getTypeName() const { return "UIControl"; }

void UIControl::solve_propagate() {
  UIControl* parent = getParent();
  if (parent) {
    mAbsolutePosition.trans.x =
        parent->mAbsolutePosition.trans.x +
        mPosition.trans.x * parent->mAbsolutePosition.scale.x;
    mAbsolutePosition.trans.y =
        parent->mAbsolutePosition.trans.y +
        mPosition.trans.y * parent->mAbsolutePosition.scale.y;

    mAbsolutePosition.trans.z =
        mPosition.trans.z + parent->mAbsolutePosition.trans.z;

    mAbsolutePosition.scale.x =
        mPosition.scale.x * parent->mAbsolutePosition.scale.x;
    mAbsolutePosition.scale.y =
        mPosition.scale.y * parent->mAbsolutePosition.scale.y;

    mAbsolutePosition.opacity = BLEND_COLORS(
        mPosition.opacity, getParent()->mAbsolutePosition.opacity);
  } else {
    mAbsolutePosition.trans.x = mPosition.trans.x;
    mAbsolutePosition.trans.y = mPosition.trans.y;
    mAbsolutePosition.trans.z = mPosition.trans.z;
    mAbsolutePosition.scale.x = mPosition.scale.x;
    mAbsolutePosition.scale.y = mPosition.scale.y;
    mAbsolutePosition.opacity = mPosition.opacity;
  }

  updateScreenPosition();
  mChildrenGroup.solve();
}

void UIControl::solve_screenSpace() { updateScreenPosition(); }

void UIControl::vf30() {
  visitParents();
  vf34();
}

// Leftover of a debug print that showed the path to the control
void UIControl::visitParents() {
  if (mParentGroup == nullptr) {
    return;
  }
  int depth = 1;
  UIControl* control = this;
  while ((control = control->getParent()) != nullptr) {
    depth++;
  }
  int i = depth - 1;
  if (i < 0) {
    return;
  }
  for (; i >= 0; i--) {
    UIControl* control = this;
    for (int j = 0; j < i; j++) {
      control = control->getParent();
    }
  }
}

void UIControl::playSound(u32 soundId, u32 r5) {
  Audio::RSARPlayer::playSoundById(soundId, r5, getPage());
}

void UIControl::stopSound(u32 soundId, int fadeFrames) {
  Audio::RSARPlayer::stopSoundById(soundId, fadeFrames);
}

void UIControl::holdSound(u32 soundId, u32 r5) {
  Audio::RSARPlayer::holdSoundById(soundId, r5, getPage());
}

const char* LayoutUIControl::getTypeName() const { return "LayoutUIControl"; }

LayoutUIControl::LayoutUIControl()
    : mPictureLayout(nullptr), mRootPane(nullptr) {}

LayoutUIControl::~LayoutUIControl() {}

void LayoutUIControl::loadLayout(const char* folderName,
                                 const char* layoutName) {
  mLayout.createResourceAcccessor(folderName);
  mLayout.build(layoutName);
  mAnimator.setLayout(&mLayout, mLayout.getRootPane());
  mLayout.getRootPane()->SetInfluencedAlpha(true);
}

void LayoutUIControl::loadPictureLayout(const char* folderName,
                                        const char* layoutName) {
  mPictureLayout =
      SectionMgr::sInstance->mCurSection->mPictureLayoutList->attach(
          folderName, layoutName);
}

void LayoutUIControl::setRootPane(const char* paneName) {
  LayoutUIControl* parent = dynamicCast<LayoutUIControl>(getParent());
  mRootPane = parent->mLayout.getPaneByName(paneName);
}

void LayoutUIControl::init() {
  initSelf();
  mChildrenGroup.init();
}

void LayoutUIControl::update() {
  onUpdate();
  mChildrenGroup.calc();
  mAnimator.update();
  mLayout.getRootPane()->SetTranslate(mScreenPosition.trans);
  mLayout.getRootPane()->SetScale(mScreenPosition.scale);
  mLayout.getRootPane()->SetAlpha(mScreenPosition.opacity);
}

void LayoutUIControl::draw(int drawPass) {
  if (getParent() == nullptr && drawPass != mDrawPass) {
    return;
  }
  if (mIsHidden) {
    return;
  }
  if (mRootPane != nullptr) {
    mLayout.getRootPane()->SetGlobalMtx(mRootPane->GetGlobalMtx());
    mLayout.getRootPane()->SetGlobalAlpha(mRootPane->GetGlobalAlpha());
  }
  mLayout.animate();
  mLayout.calculateMtx(mRootPane != nullptr);
  mLayout.draw();
  UIControl::draw(drawPass);
}

void LayoutUIControl::setTextBoxMessage(const char* textBoxName, u32 bmgId,
                                        const Text::Info* text) {
  Text::PaneHandler* handler = mLayout.getTextPaneHandlerByName(textBoxName);
  if (handler != nullptr) {
    handler->setMessage(mCurFileBmgs, mCommonBmgs, bmgId, text);
  } else {
    PaneManager::setTextBoxMessage(
        dynamicCast<nw4r::lyt::TextBox>(mLayout.getPaneByName(textBoxName)),
        mCurFileBmgs, mCommonBmgs, bmgId);
  }
}

void LayoutUIControl::setMessage(u32 bmgId, const Text::Info* text) {
  MessageRequester requester(this, bmgId, text);
  PaneManager::doAction(mLayout.getRootPane(), requester);
}

void LayoutUIControl::MessageRequester::operator()(nw4r::lyt::Pane* pane) {
  nw4r::lyt::TextBox* textBox = derivedCast<nw4r::lyt::TextBox>(pane);
  if (textBox == nullptr) {
    return;
  }
  if (!PaneManager::checkForUserInfo(pane, 'L')) {
    Text::PaneHandler* handler =
        mControl->mLayout.getTextPaneHandlerByPane(textBox);
    handler->setMessage(mControl->mCurFileBmgs, mControl->mCommonBmgs, mBmgId,
                        mInfo);
  } else {
    PaneManager::setTextBoxMessage(textBox, mControl->mCurFileBmgs,
                                   mControl->mCommonBmgs, mBmgId);
  }
}

void LayoutUIControl::resetTextBoxMessage(const char* textBoxName) {
  Text::PaneHandler* handler = mLayout.getTextPaneHandlerByName(textBoxName);
  if (handler != nullptr) {
    handler->resetMessage();
  } else {
    dynamicCast<nw4r::lyt::TextBox>(mLayout.getPaneByName(textBoxName))
        ->SetString(L"");
  }
}

void LayoutUIControl::resetMsg() {
  MessageResetter resetter(this);
  PaneManager::doAction(mLayout.getRootPane(), resetter);
}

void LayoutUIControl::MessageResetter::operator()(nw4r::lyt::Pane* pane) {
  nw4r::lyt::TextBox* textBox = derivedCast<nw4r::lyt::TextBox>(pane);
  if (textBox == nullptr) {
    return;
  }
  if (!PaneManager::checkForUserInfo(pane, 'L')) {
    mControl->mLayout.getTextPaneHandlerByPane(textBox)->resetMessage();
  } else {
    textBox->SetString(L"");
  }
}

void LayoutUIControl::setPicturePane(const char* mainPane,
                                     const char* picturePane) {
  nw4r::lyt::Picture* target =
      dynamicCast<nw4r::lyt::Picture>(mLayout.getPaneByName(mainPane));
  nw4r::lyt::Picture* source =
      dynamicCast<nw4r::lyt::Picture>(mPictureLayout->getPaneByName(picturePane));
  for (u8 i = 0; i < target->GetMaterial()->GetTextureNum(); i++) {
    const nw4r::lyt::TexMap& texMap = source->GetMaterial()->GetTexMap(i);
    target->GetMaterial()->SetTexMap(i, texMap);
  }
}

bool LayoutUIControl::picturePaneExists(const char* paneName) {
  if (mPictureLayout == nullptr) {
    return false;
  }
  return dynamicCast<nw4r::lyt::Picture>(
             mPictureLayout->getPaneByName(paneName)) != nullptr;
}

void LayoutUIControl::setMiiPane(const char* paneName, const MiiGroup& miiGroup,
                                 u32 miiIdx, u32 textureIdx) {
  nw4r::lyt::Picture* pane =
      dynamicCast<nw4r::lyt::Picture>(mLayout.getPaneByName(paneName));
  const GXTexObj* texObj = miiGroup.getMiiTexObj(miiIdx, textureIdx);
  if (texObj != nullptr) {
    nw4r::lyt::TexMap texMap;
    texMap.Set(*texObj);
    texMap.SetPalette(nullptr);
    pane->GetMaterial()->SetTexMap(0, texMap);
  }
}

void LayoutUIControl::setPaneVisibility(const char* paneName, bool isVisible) {
  nw4r::lyt::Pane* pane = mLayout.getPaneByName(paneName);
  pane->mFlag = (pane->mFlag & 0xFE) | (isVisible ? 1 : 0);
}

void LayoutUIControl::cropMovie(const char* paneName,
                                const nw4r::ut::Rect& rect) {
  mLayout.getMoviePaneHandlerByName(paneName)->crop(rect);
}

void LayoutUIControl::cropMovie(const char* paneName, f32 left, f32 top,
                                f32 right, f32 bottom) {
  mLayout.getMoviePaneHandlerByName(paneName)->crop(left, top, right, bottom);
}

void LayoutUIControl::vf30() {
  visitParents();
  mAnimator.debug();
  vf34();
}

const char* LayoutUIControlScaleFade::getTypeName() const {
  return "LayoutUIControlScaleFade";
}

LayoutUIControlScaleFade::LayoutUIControlScaleFade() {}

LayoutUIControlScaleFade::~LayoutUIControlScaleFade() {}

void LayoutUIControlScaleFade::setPositionAnim(Element& element, f32 frame) {
  f32 scale = 1.0f - (frame > 0.0f ? frame : -frame);
  element.scale.x = scale;
  element.scale.y = scale;
  updateScreenPosition();
}

const f32 UIControl::sSelectedDrawPriority = 10.0f;

NW4R_UT_RTTI_DEF_BASE(UIControl);
NW4R_UT_RTTI_DEF_DERIVED(LayoutUIControl, UIControl);
NW4R_UT_RTTI_DEF_DERIVED(LayoutUIControlScaleFade, LayoutUIControl);

} // namespace UI
