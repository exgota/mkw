// The drawbridge of Delfino Pier (venice_battle), which moves once at a fixed time of the race.
// Class layout worked out from the game.
#pragma legacy_struct_alignment off
#include <nw4r/math/mathTypes.hpp>
#include <stdio.h>

#include "geo/ObjExternKcl.hpp"
#include "geo/course/EggEffect.hpp"
#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"

namespace nw4r {
namespace math {
f32 CosFIdx(f32 index);
}
}

extern "C" void* sInstance__Q27Effects3Mgr;
extern "C" int EffectMgr_isEveryoneLookingForwards(void* effectsMgr);
extern "C" const EGG::Vector3f lbl_802A4100; // zero
extern "C" const EGG::Vector3f RKSystem_ey;

static s16 sBridgeOpenTime = 900;
static f32 sBridgeFrameTime = 1.0f;
static s32 sBridgeFrameCount = 30;
static f32 sBridgeShadowLength = 7.192f;

class ObjHasi : public GeoObj::ObjExternKcl {
public:
  explicit ObjHasi(const System::MapdataGeoObj& gobj);
  virtual ~ObjHasi() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual s32 getShadowListIdx() { return 1; }
  virtual const char* getLowModelName() const { return getSubFileName(); }
  virtual f32 getMoveRange() { return 1000.0f; }
  virtual bool areItemsAllowed() { return true; }
  virtual f32 vf108() { return 100.0f; }
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo) const {}
  virtual void updateOtherEntityPos(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos) {}
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return 0; }

  virtual void onStart();
  virtual void loadCollision();
  virtual void update();
  virtual void updateShadow();
  virtual void updateCollision();
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset);
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos);
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos, EGG::Vector3f& otherDir);

private:
  f32 calcAngle(s32 time);
  f32 getTime() {
    if (System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN)) {
      return System::RaceManager::spInstance->timer;
    }
    return 0.0f;
  }
  f32 calcFrame(s32 time) {
    f32 frame = 0.0f;
    if (System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN)) {
      if (time <= sBridgeOpenTime) {
        return frame;
      }
      if (time < sBridgeOpenTime + sBridgeFrameCount * sBridgeFrameTime) {
        frame = (time - sBridgeOpenTime) / sBridgeFrameTime;
      } else {
        frame = sBridgeFrameCount - 1.0f;
      }
    }
    return frame;
  }
  void setBattleFlag(bool isOpen);

  EGG::Matrix34f mMatrix;              // 0x104
  EGG::Vector3f mStartRotation;        // 0x134
  s32 mSetting2;                       // 0x140
  Field::ObjColManager* mWallColMgr;   // 0x144, before the bridge opens
  Field::ObjColManager* mRoadColMgr;   // 0x148
  bool mIsOpen;                        // 0x14c
  bool mHasPlayedEndSound;             // 0x14d
  EGG::Effect* mEffect;                // 0x150
};

struct BattleModeView {
  u8 _00[8];
  u32 mFlags; // 0x08
};

inline void ObjHasi::setBattleFlag(bool isOpen) {
  System::RaceManager* raceManager = System::RaceManager::spInstance;
#define UPDATE_FLAG()                                       \
  if (isOpen) {                                             \
    ((BattleModeView*)raceManager->raceMode)->mFlags |= 4;  \
  } else {                                                  \
    ((BattleModeView*)raceManager->raceMode)->mFlags &= ~4; \
  }
  if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) {
    if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      UPDATE_FLAG()
    } else if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
      UPDATE_FLAG()
    }
  } else if (!((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode != 9 && (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode != 10)) {
    if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      UPDATE_FLAG()
    } else if ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 1) {
      UPDATE_FLAG()
    }
  }
}

ObjHasi::ObjHasi(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj) {
  0.0f;
  1.0f;
  sBridgeOpenTime = gobj.getSetting(0);
  sBridgeFrameTime = gobj.getSetting(1);
  mSetting2 = gobj.getSetting(2);
  mStartRotation = getRotation();
  mIsOpen = true;
  mHasPlayedEndSound = false;
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mEffect = new EGG::Effect("rk_venice_hasi", 0);
  } else {
    mEffect = nullptr;
  }
  setBattleFlag(false);
}

void ObjHasi::onStart() {
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrame(0.0f);
  setTransformAndPosition(getTransformAt(0));
  updateModel();
}

void ObjHasi::loadCollision() {
  ObjExternKcl::loadCollision();

  char path[0x80];
  snprintf(path, sizeof(path), "%s_wall.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (!file) {
    snprintf(path, sizeof(path), "%s_wall.kcl", getBrresName());
    file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  }
  mWallColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  mRoadColMgr = mColMgr;
}

void ObjHasi::update() {
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);

  s32 time = getTime();
  if (time < sBridgeOpenTime) {
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrame(0.0f);
    if (time == sBridgeOpenTime - 300) {
      startNewSoundLimited(0x304, 0.0f);
    }
  } else if (time < sBridgeOpenTime + sBridgeFrameCount * sBridgeFrameTime) {
    if (mIsOpen) {
      mIsOpen = false;
    }
    f32 frame = (time - sBridgeOpenTime) / sBridgeFrameTime;
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrame(frame);
    holdSoundLimited(0x305, 0.0f);
  } else {
    if (!mIsOpen) {
      mIsOpen = true;
      bool isHidden = false;
      if (getClipInfo()->isClipped() && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) {
        isHidden = true;
      }
      if (!isHidden && mEffect) {
        mEffect->create();
        mEffect->setPos(mPosition);
        mEffect->calc();
      }
      setBattleFlag(true);
    }
    f32 frame = sBridgeFrameCount - 1.0f;
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrame(frame);
    if (!mHasPlayedEndSound) {
      startNewSoundLimited(0x306, 0.0f);
      mHasPlayedEndSound = true;
    }
  }
  setTransformAndPosition(getTransformAt(0));
}

static inline bool isOnlineMode(const System::RaceConfig::Settings& settings) {
  bool isOnline = false;
  if (settings.mGameMode < System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS || settings.getGameMode() > System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE) {
  } else {
    isOnline = true;
  }
  return isOnline;
}

static inline bool isShadowVisible() {
  bool isVisible = true;
  if (isOnlineMode(System::RaceConfig::spInstance->mRaceScenario.mSettings) && !System::RaceManager::spInstance->isAtLeastStage(System::COUNTDOWN)) {
    isVisible = false;
  }
  return isVisible;
}
void ObjHasi::updateShadow() {
  bool isVisible = isShadowVisible();
  mShadowModel->setVisible(isVisible);

  s32 time = getTime();
  f32 frame = calcFrame(time);
  EGG::Vector3f offset(0.0f, 20.0f, 0.0f);
  EGG::Vector3f position = Vec3_add(mPosition, offset);
  EGG::Matrix34f mtx;
  mtx.makeRT(lbl_802A4100, position);
  mShadowModel->setMtx(mtx);

  f32 length = sBridgeShadowLength * nw4r::math::CosFIdx(0.7111111f * (65.0f - 1.5f * frame));
  ModelDirector* model = mShadowModel;
  EGG::Vector3f scale(1.0f, 1.0f, length);
  model->setScale(scale);
}

void ObjHasi::updateCollision() {
  EGG::Matrix34f mtx;
  mtx.copyFrom(getTransformAt(0));
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
}

f32 ObjHasi::calcAngle(s32 time) {
  f32 duration = sBridgeFrameCount * sBridgeFrameTime;
  if (time <= sBridgeOpenTime) {
    return mStartRotation.x;
  }
  if (sBridgeOpenTime <= time && time < sBridgeOpenTime + duration) {
    return mStartRotation.x * (1.0f - (time - sBridgeOpenTime) / duration);
  }
  return 0.0f;
}

const EGG::Matrix34f& ObjHasi::getTransformAt(u32 timeOffset) {
  s32 time = getTime() - (s32)timeOffset;
  EGG::Vector3f rotation(mStartRotation);
  rotation.x = calcAngle(time);
  mMatrix.makeRT(rotation, mPosition);
  if (time < sBridgeOpenTime) {
    mColMgr = mWallColMgr;
  } else {
    mColMgr = mRoadColMgr;
  }
  return mMatrix;
}

void ObjHasi::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  s32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f rotation(mStartRotation);
  rotation.x = calcAngle(time);
  EGG::Matrix34f mtx;
  mtx.makeRT(rotation, mPosition);
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  colInfo->distance = mtxInv.multVector(otherPos);
  colInfo->flags |= 0x40;
}

void ObjHasi::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos, EGG::Vector3f& otherDir) {
  s32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f rotation(mStartRotation);
  rotation.x = calcAngle(time);
  EGG::Matrix34f mtx;
  mtx.makeRT(rotation, mPosition);
  EGG::Matrix34f mtxR;
  mtxR.makeR(rotation);
  EGG::Vector3f distance(colInfo->distance);
  otherPos = mtx.multVector(distance);
  otherDir = mtxR.multVector(RKSystem_ey);
  otherDir.normalise2();
}
