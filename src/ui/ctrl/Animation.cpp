// The animations of a layout. They are kept in groups; one animation of each group plays at a time.

#include <ui/ctrl/Animation.hpp>

#include <stdio.h>
#include <ui/layout/Layout.hpp>
#include <ui/section/SectionMgr.hpp>

//! Whether a pane is the given one or lies below it.
extern "C" bool searchPane__Q22UI11PaneManagerFPQ34nw4r3lyt4PanePQ34nw4r3lyt4Pane(const nw4r::lyt::Pane* pane, const nw4r::lyt::Pane* parent);

namespace UI {

UIAnimator::UIAnimator() : mAnimationGroups(nullptr), mAnimationCount(0), mRootPane(nullptr), mLayout(nullptr) {}

UIAnimator::~UIAnimator() { delete[] mAnimationGroups; }

void UIAnimator::setLayout(MainLayout* layout, nw4r::lyt::Pane* rootPane) {
  mLayout = layout;
  mRootPane = rootPane;
}

void UIAnimator::init(u32 groupCount) {
  mAnimationCount = groupCount;
  mAnimationGroups = new AnimationGroup[groupCount];
}

void UIAnimator::initAnimationGroup(u32 groupId, u32 animationCount) {
  AnimationGroup& group = mAnimationGroups[groupId];
  group.mAnimationsCount = animationCount;
  group.mAnimations = new Animation[animationCount];
}

Animation::Animation() : mTransform(nullptr), mOnEndAnimationId(-1), mSpeed(1.0f), mIsReversed(false) {}

void UIAnimator::appendGroup(u32 groupId, const char* groupName, UIControl* control) {
  AnimationGroup& group = mAnimationGroups[groupId];
  if (groupName != nullptr && groupName[0] != '\0') {
    nw4r::lyt::Group* source = mLayout->mLayout.GetGroupContainer()->FindGroupByName(groupName);
    nw4r::lyt::PaneLinkList& list = source->GetPaneList();
    for (nw4r::lyt::PaneLinkList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); ++it) {
      if (searchPane__Q22UI11PaneManagerFPQ34nw4r3lyt4PanePQ34nw4r3lyt4Pane(it->mTarget, mRootPane)) {
        group.mGroup.AppendPane(it->mTarget);
      }
    }
    group.mIsRecursive = false;
  } else {
    group.mGroup.AppendPane(mRootPane);
    group.mIsRecursive = true;
  }
}

void UIAnimator::loadNewAnimation(u32 groupId, u32 animationId, const char* name, u32 onEndAnimationId,
                                  bool isReversed, f32 speed) {
  AnimationGroup& group = mAnimationGroups[groupId];
  char fileName[0x80];
  sprintf(fileName, "%s_%s.brlan", mLayout->mLytName, name);
  void* file = mLayout->mResources->mMultiArcResourceAccessor.GetResource(0, fileName, nullptr);
  Animation& animation = group.mAnimations[animationId];
  animation.mTransform = mLayout->mLayout.CreateAnimTransform(file, &mLayout->mResources->mMultiArcResourceAccessor);
  animation.mOnEndAnimationId = onEndAnimationId;
  animation.mIsReversed = isReversed;
  animation.mSpeed = speed;
}

void UIAnimator::loadAnimation(u32 groupId, u32 animationId, const char* fileName, u32 onEndAnimationId,
                               bool isReversed, f32 speed) {
  AnimationGroup& group = mAnimationGroups[groupId];
  void* file = mLayout->mResources->mMultiArcResourceAccessor.GetResource(0, fileName, nullptr);
  Animation& animation = group.mAnimations[animationId];
  animation.mTransform = mLayout->mLayout.CreateAnimTransform(file, &mLayout->mResources->mMultiArcResourceAccessor);
  animation.mOnEndAnimationId = onEndAnimationId;
  animation.mIsReversed = isReversed;
  animation.mSpeed = speed;
}

void UIAnimator::update() {
  for (s32 i = 0; i < (s32)mAnimationCount; i++) {
    mAnimationGroups[i].update();
  }
}

AnimationGroup& UIAnimator::getAnimationGroupById(u32 groupId) { return mAnimationGroups[groupId]; }

const AnimationGroup& UIAnimator::getAnimationGroupById(u32 groupId) const { return mAnimationGroups[groupId]; }

void UIAnimator::debug() {}

AnimationGroup::AnimationGroup()
    : mAnimations(nullptr), mAnimationsCount(0), mIsRecursive(false), mIsActive(true), mCurAnimation(-1), mSpeed(1.0f) {}

AnimationGroup::~AnimationGroup() { delete[] mAnimations; }

void AnimationGroup::playAnimationAtFrame(u32 id, f32 frame) {
  if (mCurAnimation != (s32)id) {
    for (nw4r::lyt::PaneLinkList::Iterator it = mGroup.GetPaneList().GetBeginIter();
         it != mGroup.GetPaneList().GetEndIter(); ++it) {
      if (mCurAnimation >= 0) {
        it->mTarget->UnbindAnimation(mAnimations[mCurAnimation].mTransform, mIsRecursive);
      }
      it->mTarget->BindAnimation(mAnimations[id].mTransform, mIsRecursive, false);
    }
  }
  mCurAnimation = id;
  mCurFrame = frame;
  mIsActive = true;
  f32 shownFrame;
  if (mAnimations[mCurAnimation].mIsReversed) {
    shownFrame = mAnimations[mCurAnimation].mTransform->GetFrameSize() - mCurFrame;
  } else {
    shownFrame = mCurFrame;
  }
  mAnimations[mCurAnimation].mTransform->SetFrame(shownFrame);
}

void AnimationGroup::playAnimationAtPercent(u32 id, f32 percent) {
  f32 frameSize = mAnimations[id].mTransform->GetFrameSize();
  playAnimationAtFrame(id, frameSize * percent);
}

void AnimationGroup::playAnimationAtFrameAndDisable(u32 id, f32 frame) {
  playAnimationAtFrame(id, frame);
  mIsActive = false;
}

void AnimationGroup::playAnimationAtPercentAndDisable(u32 id, f32 percent) {
  playAnimationAtPercent(id, percent);
  mIsActive = false;
}

void AnimationGroup::update() {
  if (!mIsActive) {
    return;
  }
  Animation* animation = mAnimations;
  animation += mCurAnimation;
  mCurFrame += mSpeed * animation->mSpeed;
  if (mCurFrame >= mAnimations[mCurAnimation].mTransform->GetFrameSize()) {
    if (mAnimations[mCurAnimation].mTransform->IsLoopData()) {
      while (mCurFrame >= mAnimations[mCurAnimation].mTransform->GetFrameSize()) {
        mCurFrame -= mAnimations[mCurAnimation].mTransform->GetFrameSize();
      }
    } else if (mAnimations[mCurAnimation].mOnEndAnimationId >= 0) {
      playAnimationAtFrame(mAnimations[mCurAnimation].mOnEndAnimationId, 0.0f);
    } else {
      mCurFrame = mAnimations[mCurAnimation].mTransform->GetFrameSize();
      mIsActive = false;
    }
  }
  applyFrame();
}

void AnimationGroup::applyFrame() {
  f32 frame;
  if (mAnimations[mCurAnimation].mIsReversed) {
    frame = mAnimations[mCurAnimation].mTransform->GetFrameSize() - mCurFrame;
  } else {
    frame = mCurFrame;
  }
  mAnimations[mCurAnimation].mTransform->SetFrame(frame);
}

} // namespace UI
