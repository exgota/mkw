#pragma once

#include <ui/UITypes.hpp>

namespace UI {

// Where something is, and how big and opaque it is
struct Element {
  nw4r::math::VEC3 trans;
  nw4r::math::VEC2 scale;
  u8 opacity;

  Element() {
    trans.x = 0.0f;
    trans.y = 0.0f;
    trans.z = 0.0f;

    scale.x = 1.0f;
    scale.y = 1.0f;

    opacity = 0xFF;
  }
};
static_assert(sizeof(Element) == 0x18);

// Multiplies two opacities
#define BLEND_COLORS(a, b) ((u32)(((a) + 1) * ((b) + 1) - 1) >> 8)

// Base class of everything a page shows. It has a position, children and
// sounds, but no graphics of its own.
class UIControl {
public:
  static const f32 sDefaultDrawPriority;
  static const f32 sSelectedDrawPriority; // in front of the other controls

  UIControl();
  virtual ~UIControl();

  virtual void init();
  virtual void update();
  virtual void draw(int drawPass);

  // Hooks for the control itself, called before its children are handled
  virtual void initSelf() {}
  virtual void onUpdate() {}

  // Moves the control while its page opens or closes
  virtual void setPositionAnim(Element& element, f32 frame);
  virtual void onPlayAnimSound(u32 pageState, u32 animDirection) {}

  NW4R_UT_RTTI_DECL(UIControl);
  virtual const char* getTypeName() const;
  virtual void vf30();
  virtual void vf34() {}

  void debug();
  const char* getTypeName_Public() const;

  void setPosition(f32 frame);
  f32 getAnimationDelay() const;
  void solve_propagate();
  void solve_screenSpace();

  void playSound(u32 soundId, u32 r5);
  void stopSound(u32 soundId, int fadeFrames);
  void holdSound(u32 soundId, u32 r5);
  void playAnimSound(u32 isActivating, u32 animDirection);
  void setSoundIds(u32 onEntranceSoundId, u32 onExitSoundId);

  void initControlGroup(u32 controlCount);
  void addControl(u32 childId, UIControl* child);
  void setParentControlGroup(ControlGroup* controlGroup, u32 drawPass);

  ControlGroup* getGroup() const { return mParentGroup; }
  UIControl* getParent() const { return mParentGroup->getParent(); }
  Page* getPage() const { return mParentGroup->getPage(); }
  ControlGroup* getChildren() { return &mChildrenGroup; }
  f32 getZIndex() const { return mDrawPriority; }

  Element mPosition;         // 0x04, relative to the parent, set by the layout
  Element mAbsolutePosition; // 0x1c, with the parent's position applied
  Element mAnimPosition;     // 0x34, offset while the page opens or closes
  Element mScreenPosition;   // 0x4c, absolute position with that offset
  ControlGroup* mParentGroup; // 0x64
  ControlGroup mChildrenGroup; // 0x68
  f32 mDrawPriority;          // 0x7c
  bool mIsHidden;             // 0x80
  int mDrawPass;              // 0x84
  bool mAnimated;             // 0x88
  f32 mAnimationDelay;        // 0x8c
  u32 mOnEntranceSoundId;     // 0x90
  u32 mOnExitSoundId;         // 0x94

  void visitParents();

  // Combines the control's position with the one the page animation gives it
  void updateScreenPosition() {
    UIControl* parent = getParent();
  
    if (parent) {
      mScreenPosition.trans.x =
          mAbsolutePosition.trans.x +
          mAnimPosition.trans.x * parent->mAbsolutePosition.scale.x;
      mScreenPosition.trans.y =
          mAbsolutePosition.trans.y +
          mAnimPosition.trans.y * parent->mAbsolutePosition.scale.y;
    } else {
      mScreenPosition.trans.x =
          mAbsolutePosition.trans.x + mAnimPosition.trans.x;
      mScreenPosition.trans.y =
          mAbsolutePosition.trans.y + mAnimPosition.trans.y;
    }
  
    mScreenPosition.trans.z =
        mAbsolutePosition.trans.z + mAnimPosition.trans.z;
  
    mScreenPosition.scale.x =
        mAbsolutePosition.scale.x * mAnimPosition.scale.x;
    mScreenPosition.scale.y =
        mAbsolutePosition.scale.y * mAnimPosition.scale.y;
  
    mScreenPosition.opacity =
        BLEND_COLORS(mAbsolutePosition.opacity, mAnimPosition.opacity);
  }
};
static_assert(sizeof(UIControl) == 0x98);

} // namespace UI
