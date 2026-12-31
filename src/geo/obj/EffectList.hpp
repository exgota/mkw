// The effects of one course object.
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

#include "camera/CameraManager.hpp"
#include "geo/ClipInfo.hpp"
#include "geo/course/EggEffect.hpp"
#include "system/RaceConfig.hpp"

/// One effect and what it needs to start again after the object was off screen
struct EffectSlot {
  EffectSlot() {}
  ~EffectSlot() {}

  void setPosition(const EGG::Vector3f& position) {
    mPosition.x = position.x;
    mPosition.y = position.y;
    mPosition.z = position.z;
  }
  void setPosition(const EGG::Matrix34f& mtx) {
    mPosition.x = mtx.mtx[0][3];
    mPosition.y = mtx.mtx[1][3];
    mPosition.z = mtx.mtx[2][3];
  }
  void setScale(const EGG::Vector3f& scale) {
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
  }
  void setMtxPosition(const EGG::Vector3f& position) {
    mMtx(0, 3) = position.x;
    mMtx(1, 3) = position.y;
    mMtx(2, 3) = position.z;
  }

  EGG::Effect* mEffect;        // 0x00
  bool mIsLooping;             // 0x04
  u32 mFramesLeft;             // 0x08
  bool mIsUsed;                // 0x0c
  ClipInfo* mClipInfo;         // 0x10, null if the effect runs off screen too
  EGG::Vector3f mPosition;     // 0x14
  EGG::Vector3f mScale;        // 0x20
  EGG::Matrix34f mMtx;         // 0x2c
  EGG::Vector2f mParticleScale; // 0x5c
};
static_assert(sizeof(EffectSlot) == 0x64);

class EffectList {
public:
  enum { FRAMES_ENDLESS = 0xffffffff };

  explicit EffectList(u32 count) : mCount(count) {
    if (count) {
      mItems = new EffectSlot[mCount];
      for (u32 i = 0; i < mCount; i++) {
        set(i, nullptr, false, 0, false, nullptr);
      }
    }
  }
  ~EffectList() {
    if (mCount) {
      delete[] mItems;
    }
    mCount = 0;
  }

  void set(u32 idx, EGG::Effect* effect, bool isLooping, u32 framesLeft, bool isUsed, ClipInfo* clipInfo) {
    mItems[idx].mEffect = effect;
    mItems[idx].mIsLooping = isLooping;
    mItems[idx].mFramesLeft = framesLeft;
    mItems[idx].mIsUsed = isUsed;
    mItems[idx].mClipInfo = clipInfo;
    mItems[idx].mPosition.setZero();
    mItems[idx].mScale.set(1.0f, 1.0f, 1.0f);
    mItems[idx].mMtx.makeIdentity();
    mItems[idx].mParticleScale.set(1.0f, 1.0f);
  }
  void create(u32 idx, const char* name, bool isLooping) {
    set(idx, new EGG::Effect(name, 0), isLooping, 0, true, nullptr);
  }

  void setClipInfo(u32 idx, ClipInfo* clipInfo) { mItems[idx].mClipInfo = clipInfo; }

  void start(u32 idx, u32 frames = FRAMES_ENDLESS) {
    if (frames && mItems[idx].mEffect && mItems[idx].mIsUsed &&
        (mItems[idx].mIsLooping || !mItems[idx].mClipInfo || !mItems[idx].mClipInfo->isClipped())) {
      mItems[idx].mEffect->create();
      mItems[idx].mFramesLeft = frames;
    }
  }

  void fade(u32 idx) {
    mItems[idx].mFramesLeft = 0;
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->fade();
    }
  }
  void fadeAll() {
    for (u32 i = 0; i < mCount; i++) {
      fade(i);
    }
  }
  void kill(u32 idx) {
    mItems[idx].mFramesLeft = 0;
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->kill();
    }
  }

  /// Fades the effect out and keeps it from starting again.
  void stop(u32 idx) {
    mItems[idx].mIsUsed = false;
    if (mItems[idx].mEffect && mItems[idx].mFramesLeft) {
      mItems[idx].mEffect->fade();
      mItems[idx].mFramesLeft = 0;
    }
  }

  void setScale(u32 idx, const EGG::Vector3f& scale) {
    mItems[idx].setScale(scale);
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->setScale(scale);
    }
  }
  void setPosition(u32 idx, const EGG::Vector3f& position) {
    mItems[idx].setPosition(position);
    mItems[idx].setMtxPosition(position);
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->setPos(position);
    }
  }
  /// Takes rotation and position from the matrix.
  void setMtx(u32 idx, const EGG::Matrix34f& mtx) {
    mItems[idx].mMtx.copyFrom(mtx);
    mItems[idx].setPosition(mtx);
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->setMtx(&mtx);
      mItems[idx].mEffect->setPos(mItems[idx].mPosition);
    }
  }
  /// Takes only the rotation.
  void setRotation(u32 idx, const EGG::Matrix34f& mtx) {
    mItems[idx].mMtx.copyFrom(mtx);
    mItems[idx].setMtxPosition(mItems[idx].mPosition);
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->setMtx(&mtx);
    }
  }
  void setVelocity(u32 idx, const EGG::Vector3f& velocity) {
    if (mItems[idx].mEffect) {
      mItems[idx].mEffect->setVelocity(velocity);
    }
  }

  void setParticleScale(u32 idx, EGG::Vector2f scale) NEVER_INLINE;

  static bool isAnyCameraLookingBack() {
    bool isLookingBack = false;
    u8 screenCount = System::RaceConfig::spInstance->mRaceScenario.getHudCount();
    for (u8 i = 0; i < screenCount; i++) {
      isLookingBack |= CameraManager::spInstance->getSortedCamera(i)->isLookingBack();
    }
    return isLookingBack;
  }

  void calc(u32 idx) {
    if (!mItems[idx].mEffect || !mItems[idx].mFramesLeft) {
      return;
    }
    bool isLookingBack = isAnyCameraLookingBack();
    if (mItems[idx].mClipInfo && mItems[idx].mClipInfo->isClipped() && !isLookingBack) {
      if (mItems[idx].mEffect->isAlive()) {
        mItems[idx].mEffect->fade();
        if (!mItems[idx].mIsLooping) {
          mItems[idx].mFramesLeft = 0;
          return;
        }
      }
    } else if (mItems[idx].mEffect->isAlive()) {
      mItems[idx].mEffect->calc();
    } else if (mItems[idx].mIsLooping) {
      mItems[idx].mEffect->create();
      mItems[idx].mEffect->setScale(mItems[idx].mScale);
      mItems[idx].mEffect->setMtx(&mItems[idx].mMtx);
      mItems[idx].mEffect->setPos(mItems[idx].mPosition);
      mItems[idx].mEffect->setParticleScale(&mItems[idx].mParticleScale);
      mItems[idx].mEffect->calc();
    } else {
      mItems[idx].mEffect->fade();
      mItems[idx].mFramesLeft = 0;
      return;
    }
    if (mItems[idx].mFramesLeft != 0 && mItems[idx].mFramesLeft < FRAMES_ENDLESS) {
      mItems[idx].mFramesLeft--;
    }
    if (mItems[idx].mFramesLeft == 0) {
      mItems[idx].mEffect->fade();
      mItems[idx].mFramesLeft = 0;
    }
  }
  void calcAll() {
    for (u32 i = 0; i < mCount; i++) {
      calc(i);
    }
  }

protected:
  u32 mCount;         // 0x0
  EffectSlot* mItems; // 0x4
};

inline void EffectList::setParticleScale(u32 idx, EGG::Vector2f scale) {
  mItems[idx].mParticleScale = scale;
  if (mItems[idx].mEffect) {
    mItems[idx].mEffect->setParticleScale(&scale);
  }
}
