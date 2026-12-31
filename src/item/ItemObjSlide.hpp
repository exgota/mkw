#pragma once

#include "item/ItemObjThrow.hpp"

namespace Item {

// Shells that slide over the ground
class ItemObjSlide : public ItemObjDrop {
public:
  // Shells of battles last for fewer bounces. A negative count means no limit.
  void startSlide(ItemPlayerObj* holder, s32 bounces, bool isForward, bool arg, f32 speed);
  // Goes on in the direction it is moving in.
  void startSlide();
  // Slides along ground that faces nrm, in the direction of its speed or in its old one.
  void slideAlongSpeed(const EGG::Vector3f& nrm);
  void slideAlong(const EGG::Vector3f& nrm);
  void updateSlide(f32 speed);
  void calcSlideAngle();
  void fall();
  // Presses the shell to the ground, or lets it fall.
  void calcGravity();
  void onHitWallSlide(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void bounce(const EGG::Vector3f& nrm);
  // Slides towards dir.
  void setSlideDir(const EGG::Vector3f& dir);
  void initSlide(s32 bounces, bool isReversed, bool arg);
  // False for held, broken and lying shells and in some frames
  bool isTrailVisible(bool arg);

  void initSlideDir() {
    f32 side = -mDir.z;
    mGroundDir.set(mDir.x, mDir.y, mDir.z);
    mSideDir.set(side, 0.0f, mDir.x);
  }

  void setBounces(s32 bounces) {
    if (bounces < 0) {
      mBouncesLeft = 0;
      mCountsBounces = false;
    } else {
      mBouncesLeft = bounces;
      mCountsBounces = true;
    }
  }

  void countBounce() {
    mFlags78 &= ~FLAG78_20000;
    if (mCountsBounces) {
      mFlags74 |= FLAG74_20;
      mBouncesLeft--;
    }
  }

  f32 mSlideSpeed;          // 0x1a0
  EGG::Vector3f mDir;       // 0x1a4
  EGG::Vector3f mGroundDir; // 0x1b0, mDir along the ground
  EGG::Vector3f mSideDir;   // 0x1bc
  s32 mBouncesLeft;         // 0x1c8
  bool _1cc;                // stays on its path when it touches something
  bool mCountsBounces;      // 0x1cd
  bool mReflects;           // 0x1ce
  bool _1cf;
  f32 mSpin;                // 0x1d0, turn of the model in one frame
  f32 mAngle;               // 0x1d4
  s32 mSteepTimer;          // 0x1d8, frames since it was on steep ground, counted down
};
static_assert(sizeof(ItemObjSlide) == 0x1dc);

} // namespace Item
