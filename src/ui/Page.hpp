#pragma once

#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>

namespace UI {

enum PageState {
  STATE_UNLOADED = 0,
  STATE_DEACTIVATED = 1,
  STATE_ACTIVATING = 2,
  STATE_ENTERING = 3,
  STATE_ACTIVE = 4,
  STATE_EXITING = 5,
  STATE_EXITED = 6
};

enum AnimDirection {
  ANIM_NONE = -1,
  ANIM_NEXT = 0,
  ANIM_BACK = 1,
};

const char* getPageName(PageId id);

// A screen, or a layer on top of one. A section owns its pages and moves each
// of them through the states above.
class Page {
public:
  Page();
  virtual ~Page();

  virtual const char* getTypeName() const { return getPageName(mPageId); }
  virtual PageId getNextPage() const { return PAGE_NONE; }
  // 3 means that the HOME button does nothing
  virtual int isHomeMenuWorking() const { return 0; }
  virtual bool isDVDEnabled() { return true; }
  virtual void changeSectionBySceneChange(SectionId sectionId,
                                          s32 animDirection, f32 delay);
  virtual void changeSectionByReinit(SectionId sectionId, s32 animDirection,
                                     f32 delay);
  //! Opens a page on top of this one and returns it.
  virtual Page* addPageLayer(PageId pageId, u32 animDirection);
  virtual void onInit();
  virtual void onDispose() {}
  virtual void onActivate() {}
  virtual void onDeactivate() {}
  virtual void beforeEntranceAnimations() {}
  virtual void afterEntranceAnimations() {}
  virtual void beforeExitAnimations() {}
  virtual void afterExitAnimations() {}
  virtual void beforeControlUpdate() {}
  virtual void afterControlUpdate() {}
  virtual void onUpdate() {}
  // Called when the page layer above this one is gone
  virtual void onResume() {}
  virtual void onSectionChange() {}
  virtual void vf5C() {}
  NW4R_UT_RTTI_DECL(Page);

  void init(PageId pageId);
  void dispose();
  void activate();
  void deactivate();
  void incrementDuration();
  void checkActions();
  bool updateState();
  void exit();
  void enter();
  void updateControls();
  void update();
  void draw(u32 drawPass);
  void resetManipulatorManager();
  void unk8060238C();
  void resume();
  void handleSectionChange();
  void setAnimDirection(s32 animDirection);
  void initControlGroup(s32 controlCount);
  void addControl(s32 controlIdx, UIControl* control, u32 drawPass);
  void setManipulatorManager(ManipulatorManager* manipulatorManager);
  void endState();
  void endStateAnimated(s32 animDirection, f32 delay);
  void endExitState();
  void animateControls();
  void updateAnimDelay();
  void startEntrance();
  void endEntrance();
  void startExit();
  void endExit();
  void callVf5C();
  void playSound(u32 soundId, u32 r5);
  void holdSound(u32 soundId, u32 r5);
  void setTransitionSound(u32 nextSoundId, u32 prevSoundId);

  PageState getState() const { return mCurrentState; }
  bool isActive() const {
    return getState() >= STATE_ACTIVATING && getState() <= STATE_EXITING;
  }
  PageId getId() const { return mPageId; }
  template <typename T> T* getControl(s32 idx) {
    return static_cast<T*>(mControlGroup.at(idx));
  }

  PageId mPageId;          // 0x04
  PageState mCurrentState; // 0x08
  bool mUpdateState;       // 0x0c
  s32 mAnimDirection;      // 0x10
  f32 mAnimationDelay;     // 0x14
  f32 mExitDelay;          // 0x18
  s32 mCurStateDuration;   // 0x1c
  s32 mDuration;           // 0x20
  ControlGroup mControlGroup;              // 0x24
  ManipulatorManager* mManipulatorManager; // 0x38
  u32 mNextSoundId;                        // 0x3c
  u32 mPrevSoundId;                        // 0x40

};
static_assert(sizeof(Page) == 0x44);

//! Returns the page as T if its runtime type is T or derives from it. Does the same as
//! dynamicCast(), but in one step, which some pages need to get the registers right.
template <typename T, typename Base> inline T* castPage(Base* page) {
  if (page == nullptr) {
    return nullptr;
  }
  const nw4r::ut::detail::RuntimeTypeInfo* type = &T::typeInfo;
  if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
    return (T*)page;
  }
  return nullptr;
}

} // namespace UI
