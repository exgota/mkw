// The base class of all menu pages: its states, the slide animation of its controls and its sounds, and the base class of
// the pages that lie above every menu.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/UIControl.hpp>

namespace UI {

// The functions for all controls of a page. They have to come before the class Page: the compiler writes the virtual
// tables in the reverse order of the classes.

// Slides the controls in or out
struct ControlAnimator : ControlGroup::Functor {
  virtual void operator()(UIControl* control);

  // How long a control takes to slide in or out
  static const f32 sTransitionFrames;

  ControlAnimator(s32 animDirection, s32 pageState, f32 maxDelay, f32 distance, f32 startPosition, f32 frame)
      : mAnimDirection(animDirection), mPageState(pageState), mMaxDelay(maxDelay), mDistance(distance),
        mSpeed(distance / sTransitionFrames), mStartPosition(startPosition), mFrame(frame), mFinished(true) {}

  s32 mAnimDirection;
  s32 mPageState;
  f32 mMaxDelay;
  f32 mDistance;
  f32 mSpeed;
  f32 mStartPosition;
  f32 mFrame;
  bool mFinished;
};

// Finds the longest animation delay of any control
struct MaxAnimDelayGetter : ControlGroup::Functor {
  MaxAnimDelayGetter() : mMaxDelay(0.0f) {}
  virtual void operator()(UIControl* control);

  f32 mMaxDelay;
};

// Puts every control at a fixed place
struct OnStateChangeAnimator : ControlGroup::Functor {
  OnStateChangeAnimator(f32 position) : mPosition(position) {}
  virtual void operator()(UIControl* control);

  f32 mPosition;
};

} // namespace UI

#include <ui/Page.hpp>

#include <ui/Sound.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/section/SectionMgr.hpp>

#include <host_system/RKSystem.hpp>


namespace UI {

namespace Pages {

// A page that lies above every menu, such as the one that asks for a controller. It appears when its condition is true.
// This is Pages::System with the parameters that the functions of Page really have.
class SystemPage : public Page {
public:
  SystemPage();
  virtual ~SystemPage();

  // Do nothing, such a page cannot leave the section
  virtual void changeSectionBySceneChange(SectionId sectionId, s32 animDirection, f32 delay);
  virtual void changeSectionByReinit(SectionId sectionId, s32 animDirection, f32 delay);
  virtual Page* addPageLayer(PageId pageId, u32 animDirection);
  virtual bool checkForConditions();
  virtual bool isVisible();
};

} // namespace Pages

Page::Page()
    : mPageId(PAGE_NONE), mCurrentState(STATE_UNLOADED), mUpdateState(false),
      mAnimDirection(ANIM_NEXT), mAnimationDelay(0.0f), mExitDelay(0.0f),
      mCurStateDuration(-1), mDuration(-1), mManipulatorManager(nullptr),
      mNextSoundId(0), mPrevSoundId(6) {}

Page::~Page() {}

void Page::init(PageId pageId) {
  mPageId = pageId;
  onInit();
  mControlGroup.init();
  updateAnimDelay();
  mCurrentState = STATE_DEACTIVATED;
}

void Page::onInit() {}

void Page::dispose() { onDispose(); }

void Page::activate() {
  mCurrentState = STATE_ACTIVATING;
  mUpdateState = true;
  mCurStateDuration = -1;
  mDuration = -1;
  mManipulatorManager->load();
  onActivate();
  mManipulatorManager->onActivate();
  ControlsManipulatorManager* controls =
      dynamicCast<ControlsManipulatorManager>(mManipulatorManager);
  if (controls != nullptr) {
    for (int i = 0; i < 5; i++) {
      controls->initHolders(i, false);
    }
  }
  mControlGroup.init();
}

void Page::deactivate() {
  onDeactivate();
  mCurrentState = STATE_DEACTIVATED;
}

void Page::incrementDuration() {
  mCurStateDuration++;
  mDuration++;
}

static inline bool isFading(EGG::Fader* fader) {
  return fader->getStatus() != EGG::Fader::ESTATUS_HIDDEN;
}

void Page::checkActions() {
  switch (mCurrentState) {
  case STATE_ACTIVATING:
  case STATE_ENTERING:
  case STATE_EXITING:
    mManipulatorManager->update();
    break;
  case STATE_ACTIVE:
    mManipulatorManager->update();
    if (!isFading(System::RKSystem::spInstance->mSceneMgr->getCurrentFader())) {
      mManipulatorManager->checkActions();
    }
    break;
  }
}

bool Page::updateState() {
  bool changed = false;
  while (mUpdateState == true) {
    changed = true;
    mUpdateState = false;
    switch (mCurrentState) {
    case STATE_ACTIVATING:
      startEntrance();
      break;
    case STATE_ENTERING:
      endEntrance();
      break;
    case STATE_ACTIVE:
      startExit();
      break;
    case STATE_EXITING:
      endExit();
      break;
    }
  }
  return changed;
}

void Page::exit() {
  switch (mCurrentState) {
  case STATE_ACTIVATING:
    startEntrance();
  case STATE_ENTERING:
    endEntrance();
  case STATE_ACTIVE:
    startExit();
  case STATE_EXITING:
    endExit();
    mUpdateState = false;
    break;
  }
}

void Page::enter() {
  switch (mCurrentState) {
  case STATE_ACTIVATING:
    startEntrance();
  case STATE_ENTERING:
    endEntrance();
    mUpdateState = false;
    break;
  }
}

void Page::updateControls() {
  switch (mCurrentState) {
  case STATE_ENTERING:
  case STATE_ACTIVE:
  case STATE_EXITING:
    beforeControlUpdate();
    mControlGroup.calc();
    afterControlUpdate();
    animateControls();
    break;
  }
}

void Page::update() {
  if (mCurrentState >= STATE_ENTERING && mCurrentState <= STATE_EXITING) {
    onUpdate();
  }
}

void Page::draw(u32 drawPass) {
  switch (mCurrentState) {
  case STATE_ENTERING:
  case STATE_ACTIVE:
  case STATE_EXITING:
    mControlGroup.draw(drawPass);
    break;
  }
}

void Page::resetManipulatorManager() { mManipulatorManager->onReset(); }

void Page::unk8060238C() {}

void Page::resume() {
  mManipulatorManager->onReset();
  dynamicCast<ControlsManipulatorManager>(mManipulatorManager);
  onResume();
}

void Page::handleSectionChange() {
  if (mCurrentState >= STATE_ENTERING && mCurrentState <= STATE_EXITING) {
    onSectionChange();
  }
}

void Page::setAnimDirection(s32 animDirection) {
  if (animDirection != ANIM_NONE) {
    mAnimDirection = animDirection;
  }
}

void Page::initControlGroup(s32 controlCount) {
  mControlGroup.create(this, controlCount);
}

void Page::addControl(s32 controlIdx, UIControl* control, u32 drawPass) {
  mControlGroup.insert(controlIdx, control, drawPass);
}

void Page::setManipulatorManager(ManipulatorManager* manipulatorManager) {
  mManipulatorManager = manipulatorManager;
}

void Page::endState() { mUpdateState = true; }

void Page::endStateAnimated(s32 animDirection, f32 delay) {
  setAnimDirection(animDirection);
  mExitDelay = delay;
  mUpdateState = true;
}

void Page::endExitState() { mUpdateState = true; }

void Page::changeSectionBySceneChange(SectionId sectionId, s32 animDirection,
                                      f32 delay) {
  SectionMgr::sInstance->setNextSection(sectionId, animDirection);
  endStateAnimated(animDirection, delay);
  SectionMgr::sInstance->requestSceneChange(delay, 0xFF);
}

void Page::changeSectionByReinit(SectionId sectionId, s32 animDirection,
                                 f32 delay) {
  SectionMgr::sInstance->setNextSection(sectionId, animDirection);
  endStateAnimated(animDirection, delay);
  SectionMgr::sInstance->requestSceneReinit(delay, 0xFF);
}

Page* Page::addPageLayer(PageId pageId, u32 animDirection) {
  mManipulatorManager->onReset();
  dynamicCast<ControlsManipulatorManager>(mManipulatorManager);
  return SectionMgr::sInstance->mCurSection->addPageLayerAnimatedReturnTopLayer(
      pageId, animDirection);
}

void Page::animateControls() {
  f32 startPosition;
  f32 distance;
  switch (mCurrentState) {
  case STATE_ENTERING:
    switch (mAnimDirection) {
    case ANIM_NEXT:
      distance = 1.0f;
      startPosition = -1.0f;
      break;
    case ANIM_BACK:
      distance = -1.0f;
      startPosition = 1.0f;
      break;
    }
    break;
  case STATE_EXITING:
    switch (mAnimDirection) {
    case ANIM_NEXT:
      distance = 1.0f;
      startPosition = 0.0f;
      break;
    case ANIM_BACK:
      distance = -1.0f;
      startPosition = 0.0f;
      break;
    }
    break;
  default:
    return;
  }

  const Page& page = *this;
  s32 duration = mCurStateDuration;
  f32 delay = mCurrentState == STATE_EXITING ? mExitDelay : 0.0f;
  f32 frame = duration - delay;
  ControlAnimator animator(page.mAnimDirection, page.mCurrentState, page.mAnimationDelay, distance, startPosition, frame);
  mControlGroup.transform(animator);
  if (animator.mFinished) {
    mUpdateState = true;
  }
}

void ControlAnimator::operator()(UIControl* control) {
  f32 startFrame;
  if (mAnimDirection == ANIM_NEXT) {
    startFrame = control->getAnimationDelay();
  } else {
    startFrame = mMaxDelay - control->getAnimationDelay();
  }

  if (mFrame <= startFrame) {
    control->setPosition(mStartPosition);
    mFinished = false;
  } else if (mFrame < startFrame + sTransitionFrames) {
    control->setPosition(mStartPosition + mSpeed * (mFrame - startFrame));
    mFinished = false;
    if (mFrame - 1.0f <= startFrame) {
      control->playAnimSound(mPageState == STATE_ENTERING,
                             mAnimDirection);
    }
  } else {
    control->setPosition(mStartPosition + mDistance);
  }
}

void Page::updateAnimDelay() {
  MaxAnimDelayGetter getter;
  mControlGroup.transform(getter);
  mAnimationDelay = getter.mMaxDelay;
}

void MaxAnimDelayGetter::operator()(UIControl* control) {
  f32 delay = control->getAnimationDelay();
  if (delay > mMaxDelay) {
    mMaxDelay = delay;
  }
}

void OnStateChangeAnimator::operator()(UIControl* control) {
  control->setPosition(mPosition);
}

void Page::startEntrance() {
  mCurrentState = STATE_ENTERING;
  mCurStateDuration = -1;
  beforeEntranceAnimations();
  OnStateChangeAnimator animator(mAnimDirection == ANIM_NEXT ? -1.0f : 1.0f);
  mControlGroup.transform(animator);
}

void Page::endEntrance() {
  OnStateChangeAnimator animator(0.0f);
  mControlGroup.transform(animator);
  mCurrentState = STATE_ACTIVE;
  mCurStateDuration = -1;
  ControlsManipulatorManager* controls =
      dynamicCast<ControlsManipulatorManager>(mManipulatorManager);
  if (controls != nullptr) {
    for (int i = 0; i < 5; i++) {
      controls->initHolders(i, true);
    }
  }
  afterEntranceAnimations();
}

void Page::startExit() {
  ControlsManipulatorManager* controls =
      dynamicCast<ControlsManipulatorManager>(mManipulatorManager);
  if (controls != nullptr) {
    for (int i = 0; i < 5; i++) {
      controls->initHolders(i, false);
    }
  }
  mCurrentState = STATE_EXITING;
  mCurStateDuration = -1;
  beforeExitAnimations();
  OnStateChangeAnimator animator(0.0f);
  mControlGroup.transform(animator);
  switch (mAnimDirection) {
  case ANIM_NEXT:
    if (mNextSoundId != 0) {
      playSound(mNextSoundId, -1);
    }
    break;
  case ANIM_BACK:
    if (mPrevSoundId != 0) {
      playSound(mPrevSoundId, -1);
    }
    break;
  }
}

void Page::endExit() {
  OnStateChangeAnimator animator(mAnimDirection == ANIM_NEXT ? 1.0f : -1.0f);
  mControlGroup.transform(animator);
  mCurrentState = STATE_EXITED;
  mCurStateDuration = -1;
  afterExitAnimations();
}

void Page::callVf5C() { vf5C(); }

void Page::playSound(u32 soundId, u32 r5) {
  Audio::RSARPlayer::playSoundById(soundId, r5, this);
}

void Page::holdSound(u32 soundId, u32 r5) {
  Audio::RSARPlayer::holdSoundById(soundId, r5, this);
}

void Page::setTransitionSound(u32 nextSoundId, u32 prevSoundId) {
  mNextSoundId = nextSoundId;
  mPrevSoundId = prevSoundId;
}

const f32 ControlAnimator::sTransitionFrames = 10.0f;

// The names of the values of PageState
static const char sInitialize[] __attribute__((aligned(4))) = "Initialize";
static const char sDisable[] __attribute__((aligned(4))) = "Disable";
static const char sReady[] __attribute__((aligned(4))) = "Ready";
static const char sFadein[] __attribute__((aligned(4))) = "Fadein";
static const char sMain[] __attribute__((aligned(4))) = "Main";
static const char sFadeout[] __attribute__((aligned(4))) = "Fadeout";
static const char sTerminal[] __attribute__((aligned(4))) = "Terminal";
const char* sStateNames[] = {sInitialize, sDisable, sReady, sFadein, sMain, sFadeout, sTerminal};

// Not used, but the original file has this number a second time.
extern const f32 sUnusedFrames;
const f32 sUnusedFrames = 10.0f;

NW4R_UT_RTTI_DEF_BASE(Page);

namespace Pages {

SystemPage::SystemPage() {}

SystemPage::~SystemPage() { delete mManipulatorManager; }

void System::setup() {
  mPageId = PAGE_NONE;
  mManipulatorManager = new ManipulatorManager;
  onInit();
  mControlGroup.init();
  updateAnimDelay();
  mCurrentState = STATE_DEACTIVATED;
}

bool SystemPage::checkForConditions() { return false; }

} // namespace Pages

} // namespace UI
