// The game's module has no copy of ut::Color's destructor
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

#include <nw4r/math/mathCast.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/RaceHUD/RaceHUD.hpp>

extern "C" EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& vector, f32 scale);

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceBase, LayoutUIControl);

//! How much of the slide is covered per frame
static f32 sSlideSpeed = 0.05f;

template <typename T> static inline T min(T a, T b) { return a < b ? a : b; }
const char* CtrlRaceBase::getTypeName() const { return "CtrlRaceBase"; }

void CtrlRaceBase::hudSlotColorEnable(const char* paneName, bool enable) {
  GXColor color;
  GXColor* c = &color;
  if (enable && (System::RaceConfig::spInstance->mRaceScenario.mSettings
                     .mModeFlags &
                 System::RaceConfig::Settings::MODE_FLAG_TEAMS)) {
    c->g = 120;
    c->a = 255;
    if (System::RaceConfig::spInstance->mRaceScenario.getPlayerTeam(
            getPlayerId()) == System::BATTLE_TEAM_BLUE) {
      c->r = 0;
      c->b = 220;
    } else {
      c->r = 230;
      c->g = 20;
      c->b = 20;
    }
  } else {
    GXColorS10 first;
    GXColorS10 second;
    getHudSlotColor(mHudSlotId, first, second);
    color.r = (first.r + second.r) * 0.5f;
    color.g = (first.g + second.g) * 0.5f;
    color.b = (first.b + second.b) * 0.5f;
    color.a = 255;
  }

  nw4r::lyt::Pane* pane = mLayout.getPaneByName(paneName);
  for (u32 corner = 0; corner < 4; corner++) {
    if (corner >= 2) {
      color.r = min(color.r + 40, 255);
      color.g = min(color.g + 130, 255);
      color.b = min(color.b + 40, 255);
    }
    pane->SetVtxColor(corner, color);
  }
}

void CtrlRaceBase::setPanePosition(f32 distance) {
  if (getPane() != nullptr) {
    f32 squared = distance * distance;
    f32 limit = 0.1f;
    if (squared >= limit) {
      EGG::Vector3f offset =
          Vec3_fromScale(mSlideOffset, 1.0005f * (squared - limit));
      getPane()->mTranslate = offset;
    } else {
      EGG::Vector3f offset = Vec3_fromScale(mSlideOffset, 1.0005f * -squared);
      getPane()->mTranslate = offset;
    }
  }
}

void CtrlRaceBase::updateSlideState() {
  if (getPane() != nullptr) {
    if (isInactive()) {
      if (mSlideState == SLIDE_STATE_SHOWN) {
        mSlideState = SLIDE_STATE_SLIDING_OUT;
      }
    } else if (hasStarted()) {
      if (mSlideState != SLIDE_STATE_SHOWN) {
        mSlideState = SLIDE_STATE_SLIDING_IN;
      }
    }
  }
}

bool CtrlRaceBase::isInactive() {
  return SectionMgr::sInstance->mCurSection->mIsPaused;
}

bool CtrlRaceBase::hasStarted() {
  return System::RaceManager::spInstance->timer != 0;
}

void CtrlRaceBase::updatePausePosition() {
  for (int i = 0; i < (s32)mAnimator.mAnimationCount; i++) {
    if (SectionMgr::sInstance->mCurSection->mIsPaused) {
      f32 speed = mAnimator.getAnimationGroupById(i).mSpeed;
      if (mAnimator.getAnimationGroupById(i).mIsActive &&
          0.0f == mCurAnimFrame[i] && 0.0f != speed) {
        mAnimator.getAnimationGroupById(i).setActive(false);
        mCurAnimFrame[i] = speed;
      }
    } else if (0.0f != mCurAnimFrame[i]) {
      AnimationGroup& group = mAnimator.getAnimationGroupById(i);
      if (group.mAnimations[group.mCurAnimation].mTransform != nullptr) {
        group.setActive(true);
      }
      mAnimator.getAnimationGroupById(i).mSpeed = mCurAnimFrame[i];
      mCurAnimFrame[i] = 0.0f;
    }
  }

  if (getPane() != nullptr) {
    updateSlideState();
    switch (mSlideState) {
    case SLIDE_STATE_HIDDEN:
      mSlideDistance = -1.0f;
      setPanePosition(mSlideDistance);
      break;
    case SLIDE_STATE_SHOWN:
      mSlideDistance = 0.0f;
      setPanePosition(mSlideDistance);
      break;
    case SLIDE_STATE_SLIDING_OUT:
      mSlideDistance = nw4r::math::FAbs(mSlideDistance);
      mSlideDistance += sSlideSpeed;
      if (1.0f <= mSlideDistance) {
        mSlideDistance = -1.0f;
        mSlideState = SLIDE_STATE_HIDDEN;
      }
      setPanePosition(mSlideDistance);
      break;
    case SLIDE_STATE_SLIDING_IN:
      mSlideDistance = -nw4r::math::FAbs(mSlideDistance);
      mSlideDistance += sSlideSpeed;
      if (0.0f <= mSlideDistance) {
        mSlideDistance = 0.0f;
        mSlideState = SLIDE_STATE_SHOWN;
      }
      setPanePosition(mSlideDistance);
      break;
    }
  }
}

void CtrlRaceBase::initSelf() {
  mPane = mLayout.getPaneByName("race_null");
  mSlideOffset.y = mAbsolutePosition.trans.y;
  mSlideOffset.x = 0.0f;
  mSlideOffset.z = 0.0f;
  mSlideOffset.normalise();
  // The game writes the scaled depth before clearing it. Without volatile the
  // compiler drops the first write.
  volatile f32& depth = mSlideOffset.z;
  mSlideOffset *= 400.0f;
  depth = 0.0f;
  mSlideState = SLIDE_STATE_HIDDEN;
  mSlideDistance = -1.0f;
  setPanePosition(mSlideDistance);
  mDrawPriority = mAbsolutePosition.trans.z;
  if (mCurAnimFrame == nullptr) {
    mCurAnimFrame = new f32[mAnimator.mAnimationCount];
    for (int i = 0; i < (s32)mAnimator.mAnimationCount; i++) {
      mCurAnimFrame[i] = 0.0f;
    }
  }
}

s32 CtrlRaceBase::getPlayerId() const {
  if (0x6a <= SectionMgr::sInstance->mCurSection->mSectionId && SectionMgr::sInstance->mCurSection->mSectionId <= 0x6b || 0x6e <= SectionMgr::sInstance->mCurSection->mSectionId && SectionMgr::sInstance->mCurSection->mSectionId <= 0x6f) {
    Pages::RaceHUD* raceHud = dynamicCast<Pages::RaceHUD>(getPage());
    if (raceHud != nullptr) {
      return raceHud->mFocusedPlayerIdx;
    }
  } else {
    return (u8)System::RaceConfig::spInstance->getHudPlayerId(mHudSlotId);
  }
  return -1;
}

} // namespace UI
