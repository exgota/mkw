#pragma once

#include "geo/ObjectCollidable.hpp"

/// A player's coins on the screen in a coin battle: up to ten stacks next to each other.
class ObjPileCoin2D : public ObjectCollidable {
public:
  enum { STACK_COUNT = 10 };

  explicit ObjPileCoin2D(u32 screen);
  virtual ~ObjPileCoin2D();

  virtual void onStart();
  virtual void setVisible(bool visible);
  virtual void update();

  virtual u32 getPropertiesBitfield() { return 0; }
  virtual void vfEc() {}
  virtual void loadCollision() {}
  virtual u16 getId() const { return 0x77; }
  virtual void loadAnimations();
  virtual void loadClipInfo() {}
  virtual const char* getSubFileName() const;
  virtual u32 getDrawPriority() const { return 18; }
  virtual const char* getBrresName() const;
  virtual void loadModels();

  void setScreenPosition(f32 x, f32 y, f32 z) {
    mScreenPosition.set(x, y, z);
    mIsChanged = true;
  }
  void setScreenPosition(const EGG::Vector3f& position) {
    mScreenPosition = position;
    mIsChanged = true;
  }

private:
  enum { SCREEN_COUNT = 4 }; // also the owner of the models that no screen uses

  void shareCoins();
  void setCoinsPerStack(u8 count);
  void setCoinCount(u8 count) {
    if (mCoinCount != count) {
      mCoinCount = count;
      shareCoins();
      mIsChanged = true;
    }
  }
  void setMaxWidth(const f32& width) {
    mIsChanged = true;
    mMaxWidth = width;
  }
  void setCoinScale(const EGG::Vector3f& scale) {
    setCoinScale(scale.x, scale.y, scale.z);
  }
  void setCoinScale(f32 x, f32 y, f32 z) {
    mCoinScale.set(x, y, z);
    mIsChanged = true;
  }
  void setCoinRotation(const EGG::Vector3f& rotation) {
    mCoinRotation.x = rotation.x;
    mCoinRotation.y = rotation.y;
    mCoinRotation.z = rotation.z;
    mIsChanged = true;
  }

  static ModelDirector* sModels[STACK_COUNT]; // for the stacks after the first, shared by all screens
  static s8 sOwners[STACK_COUNT];             // the screen that uses each of them

  s8 mScreen;                          // 0xb0
  ModelDirector* mModels[STACK_COUNT]; // 0xb4
  u8 mCoinCount;                       // 0xdc
  u8 mCoinsPerStack;                   // 0xdd
  u8 mStackCoins[STACK_COUNT];         // 0xde
  f32 mMaxWidth;                       // 0xe8
  EGG::Vector3f mCoinScale;            // 0xec
  EGG::Vector3f mCoinRotation;         // 0xf8
  EGG::Vector3f mScreenPosition;       // 0x104
  bool mIsChanged;                     // 0x110
};
static_assert(sizeof(ObjPileCoin2D) == 0x114);

inline const char* ObjPileCoin2D::getSubFileName() const { return "pile_coin"; }
inline const char* ObjPileCoin2D::getBrresName() const { return "coin"; }
