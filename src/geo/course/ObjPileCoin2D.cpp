#define EGG_VECTOR3F_DESTRUCTOR
#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "geo/course/ObjPileCoin2D.hpp"

#include <stdio.h>

#include "battle/CoinManager.hpp"
#include "camera/CameraManager.hpp"
#include "field/CourseModel.hpp"
#include "field/VectorUtil.hpp"
#include "host_system/SystemManager.hpp"
#include "model/AnmDirector.hpp"

using namespace Field;

extern "C" {
int strcmp(const char*, const char*);
extern const EGG::Vector3f lbl_802A4100; // zero
}

// All tables: by aspect ratio (4:3, 16:9), then by the number of screens
static u8 sCoinsPerStack[2][4] = {{10, 10, 10, 10}, {10, 10, 10, 10}};
static f32 sMaxWidth[2][4] = {{95.0f, 70.0f, 60.0f, 60.0f}, {105.0f, 80.0f, 65.0f, 65.0f}};
static f32 sCoinWidth = 140.0f;
static f32 sCoinHeight = 16.0f;
u8 sPileCoin2DColor[4] = {0xff, 0, 0, 0};

ModelDirector* ObjPileCoin2D::sModels[STACK_COUNT];
s8 ObjPileCoin2D::sOwners[STACK_COUNT];
static EGG::Vector3f sCoinRotation(-0.3f, 0.0f, 0.0f);
static EGG::Vector3f sCoinScale[2][4] = {
    {EGG::Vector3f(0.34f, 0.42f, 0.34f), EGG::Vector3f(0.25f, 0.3f, 0.25f),
     EGG::Vector3f(0.21f, 0.32f, 0.21f), EGG::Vector3f(0.21f, 0.32f, 0.21f)},
    {EGG::Vector3f(0.36f, 0.42f, 0.36f), EGG::Vector3f(0.28f, 0.32f, 0.28f),
     EGG::Vector3f(0.25f, 0.32f, 0.25f), EGG::Vector3f(0.25f, 0.32f, 0.25f)},
};
inline EGG::Vector3f::~Vector3f() {}

static inline void setModelPosition(ModelDirector* model, const EGG::Vector3f& position) {
  EGG::Matrix34f mtx;
  model->getMtx(mtx);
  setColumn(mtx, 3, position);
  model->setMtx(mtx);
}

ObjPileCoin2D::ObjPileCoin2D(u32 screen)
    : ObjectCollidable("coin", lbl_802A4100, sCoinRotation, EGG::Vector3f(1.0f, 1.0f, 1.0f),
                       (u32) "\x90\xcf\x8f\xe3\x82\xb0\x83\x52\x83\x43\x83\x93\x32\x44"), // "coins piled up 2D"
      mScreen((u8)screen) {
  if (mScreen == 0) {
    for (u8 i = 0; i < STACK_COUNT; i++) {
      sModels[i] = nullptr;
      sOwners[i] = SCREEN_COUNT;
    }
  }
  for (u8 i = 0; i < STACK_COUNT; i++) {
    mModels[i] = nullptr;
  }
  mCoinCount = 0;
  mCoinsPerStack = 0;
  for (u8 i = 0; i < STACK_COUNT; i++) {
    mStackCoins[i] = 0;
  }
  setCoinScale(1.0f, 1.0f, 1.0f);
  setCoinRotation(sCoinRotation);
  setScreenPosition(0.0f, 0.0f, 0.0f);
}

ObjPileCoin2D::~ObjPileCoin2D() {}

void ObjPileCoin2D::onStart() {
  s32 aspectRatio = System::SystemManager::sInstance->mAspectRatio;
  u8 screenCount = System::RaceConfig::spInstance->mRaceScenario.getHudCount();
  mCoinCount = 0;
  setCoinsPerStack(sCoinsPerStack[aspectRatio][screenCount - 1]);
  setMaxWidth(sMaxWidth[aspectRatio][screenCount - 1]);
  setCoinScale(sCoinScale[aspectRatio][screenCount - 1]);
  setRotation(sCoinRotation);

  if (screenCount == 1) {
    setScreenPosition(-290.0f, -120.0f, 1000.0f);
  } else if (screenCount == 2) {
    if (mScreen == 0) {
      setScreenPosition(-315.0f, 50.0f, 1000.0f);
    } else {
      setScreenPosition(-315.0f, -175.0f, 1000.0f);
    }
  } else if (screenCount == 3) {
    if (mScreen == 0) {
      setScreenPosition(-335.0f, 50.0f, 1000.0f);
    } else if (mScreen == 1) {
      setScreenPosition(345.0f, 50.0f, 1000.0f);
    } else {
      setScreenPosition(-335.0f, -175.0f, 1000.0f);
    }
  } else if (screenCount == 4) {
    if (mScreen == 0) {
      setScreenPosition(-335.0f, 50.0f, 1000.0f);
    } else if (mScreen == 1) {
      setScreenPosition(345.0f, 50.0f, 1000.0f);
    } else if (mScreen == 2) {
      setScreenPosition(-335.0f, -175.0f, 1000.0f);
    } else {
      setScreenPosition(345.0f, -175.0f, 1000.0f);
    }
  }
  setVisible(false);
}

void ObjPileCoin2D::setVisible(bool visible) {
  Object::setVisible(mStackCoins[0] ? visible : false);
  for (u8 i = 1; i < STACK_COUNT; i++) {
    if (mModels[i]) {
      mModels[i]->setVisible(mStackCoins[i] ? visible : false);
    }
  }
}

void ObjPileCoin2D::update() {
  if (mScreen == 0) {
    for (u8 i = 0; i < STACK_COUNT; i++) {
      if (sOwners[i] == SCREEN_COUNT) {
        sModels[i]->setVisible(false);
      }
    }
  }

  u8 coinCount = 0;
  if (!CameraManager::spInstance->isLiveView() &&
      (mScreen != 3 || System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount != 3)) {
    u8 playerId = CameraManager::spInstance->mSortedCameras[mScreen]->getPlayerId();
    if (System::RaceConfig::spInstance->mRaceScenario.getPlayerType(playerId) ==
        System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      coinCount = Battle::CoinManager::spInstance->mCoinCounts[playerId];
      u8 maxCount = mCoinsPerStack * STACK_COUNT < 100u ? mCoinsPerStack * STACK_COUNT : 100;
      if (coinCount > maxCount) {
        coinCount = maxCount;
      }
    }
  }
  setCoinCount(coinCount);

  if (mIsChanged) {
    if (mCoinCount != 0) {
      // The stacks go from the edge of the screen to its middle
      f32 direction = 0.0f <= mScreenPosition.x ? -1.0f : 1.0f;
      f32 firstStack = 0.5f * (-direction * ((mCoinCount - 1) / mCoinsPerStack));
      updateMatrix();
      EGG::Vector3f up = getColumn(mTransform, 1);

      u32 stackCount = (mCoinCount - 1) / mCoinsPerStack + 1;
      f32 scaleX = mCoinScale.x;
      f32 stackWidth = scaleX * sCoinWidth;
      EGG::Vector3f rotation = mCoinRotation;
      if (mMaxWidth < stackCount * stackWidth) {
        f32 ratio = mMaxWidth / (stackCount * stackWidth);
        rotation *= ratio;
        stackWidth *= ratio;
        scaleX *= ratio;
      }

      for (u8 i = 0; i < STACK_COUNT; i++) {
        if (mModels[i] && mStackCoins[i] != 0) {
          EGG::Vector3f scale = mCoinScale;
          scale.x = scaleX;
          scale.y *= mStackCoins[i];
          if (i == 0) {
            setScale(scale);
          } else {
            mModels[i]->setScale(scale);
          }

          if (i == 0) {
            setRotation(rotation);
          } else {
            mModels[i]->setMtx(getTransform());
          }
          f32 frame = mStackCoins[i] - 1;
          mModels[i]->getAnmDirector()->play(0, frame, 0.0f);

          EGG::Vector3f position = mScreenPosition;
          f32 height = mCoinsPerStack * (sCoinHeight * mCoinScale.y);
          f32 empty = 0.5f * (1.0f - (f32)mStackCoins[i] / mCoinsPerStack);
          position.x += stackWidth * (firstStack + i * direction);
          position.y += height * (0.5f - up.y * empty);
          position.z += height * (-up.z * empty);
          if (i == 0) {
            setPosition(position);
          } else {
            setModelPosition(mModels[i], position);
          }
        }
      }
      setVisible(true);
    } else {
      setVisible(false);
    }
    mIsChanged = false;
  }
}

/// Fills the stacks, takes models for those that have coins now and gives back those of the empty ones.
void ObjPileCoin2D::shareCoins() {
  u8 remaining = mCoinCount;
  for (u8 i = 0; i < STACK_COUNT; i++) {
    if (mCoinsPerStack <= remaining) {
      mStackCoins[i] = mCoinsPerStack;
      remaining -= mCoinsPerStack;
    } else {
      mStackCoins[i] = remaining;
      remaining = 0;
    }

    if (i >= 1) {
      if (mStackCoins[i] != 0 && mModels[i] == nullptr) {
        for (u8 j = 0; j < STACK_COUNT; j++) {
          if (sOwners[j] >= SCREEN_COUNT) {
            mModels[i] = sModels[j];
            sOwners[j] = mScreen;
            break;
          }
        }
      } else if (mStackCoins[i] == 0 && mModels[i] != nullptr) {
        for (u8 j = 0; j < STACK_COUNT; j++) {
          if (mModels[i] == sModels[j]) {
            sOwners[j] = SCREEN_COUNT;
            mModels[i] = nullptr;
            break;
          }
        }
      }
    }
  }
}

void ObjPileCoin2D::setCoinsPerStack(u8 count) {
  if (mCoinsPerStack != count) {
    mCoinsPerStack = count;
    shareCoins();
    mIsChanged = true;
  }
}

void ObjPileCoin2D::loadModels() {
  if (strcmp(getBrresName(), "-") == 0) {
    return;
  }

  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  if (!ModelDirector::resFileExists(1, path) && !ModelDirector::resFileExists(1, path)) {
    return;
  }

  ModelDirector::bindResFile(mResFile, 1, path, CourseModel::spInstance->getCourseRes());
  mModel = new ModelDirector(getDrawPriority(), 0);
  mModel->load(getSubFileName(), mResFile, nullptr);
  if (mScreen == 0) {
    for (u8 i = 0; i < STACK_COUNT; i++) {
      sModels[i] = new ModelDirector(getDrawPriority(), 0);
      sModels[i]->load(getSubFileName(), mResFile, nullptr);
    }
  }
  mModels[0] = mModel;
}

inline void ObjPileCoin2D::loadAnimations() {
  const char* name = "pile_coin";
  static const AnmType types[] = {ANM_TYPE_TEX_SRT};
  mModel->linkAnimation(0, mResFile, name, types[0], false, nullptr, 9);
  if (mScreen == 0) {
    for (u8 i = 0; i < STACK_COUNT; i++) {
      sModels[i]->linkAnimation(0, mResFile, name, types[0], false, nullptr, 9);
    }
  }
}
