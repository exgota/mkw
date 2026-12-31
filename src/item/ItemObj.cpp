#define NW4R_MATH_BROADWAY
#include "item/ItemObj.hpp"
#include "item/ItemObjHolder.hpp"

#include <nw4r/g3d/g3d_calcworld.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/math/mathTypes.hpp>

#include "audio/RaceAmbience.hpp"
#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "field/ObjectCollisionKart.hpp"
#include "geo/BoxColManager.hpp"
#include "geo/ClipInfoManager.hpp"
#include "geo/MapObjManager.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemObjBanana.hpp"
#include "item/ItemObjBomb.hpp"
#include "item/ItemObjFib.hpp"
#include "item/ItemObjKouraGreen.hpp"
#include "item/ItemObjKouraRed.hpp"
#include "item/ItemObjKouraTogezo.hpp"
#include "item/ItemObjKumo.hpp"
#include "item/ItemPlayerObj.hpp"
#include "item/ItemQuat.hpp"
#include "item/ItemRandom.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "model/Light.hpp"
#include "model/ModelCalc.hpp"
#include "model/ScnMgr.hpp"
#include "model/ShadowModelDirector.hpp"
#include "sound/GessoActor.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"

// TODO: rename these once the files they live in are decompiled.
extern "C" {
extern bool lbl_1_bss_61F4;
void fn_1_27799C(ClipInfo* clipInfo);
void fn_1_5528C(Light* light);
void fn_1_2AD504(Field::DrivableColInfo* ride);
s32 fn_1_2C2A28(bool wasDragged);
void fn_1_801BC(Kart::KartObjectProxy* kart);
f32 KartObjectProxy_getTriggersCollisionRadius(const Kart::KartObjectProxy* kart); // radius of the kart
const EGG::Vector3f& PlayerPointers_getPlayerPhysicsHolderPosition(const Kart::KartObjectProxy*);
Light* ScnMgr_acquireLight();                               // a light for one model
void Light_init(Light* light, u8 idx, bool applyNow);
const char* lim_sprintf(const char* format, ...);  // the text is only valid until the next call
void PSMTXRotRad_807DED14(EGG::Matrix34f* mtx, f32 angle);
// Moves an object along with the hand of the driver.
void fn_1_2C1368(Driver* driver, bool isThrown, EGG::Vector3f* pos, EGG::Vector3f* lastPos,
                 f32 radius);
}

// Sound actor for an item object (Audio::ItemActor in Pulsar, 2 handles vs GessoActor's 1).
// Kept in global namespace to match __ct__14ItemSoundActorFv in symbols.txt.
class ItemActor3DBase : public Audio::Actor3DBase {
  u32 _34;
};

class ItemSoundActor : public Audio::SoundActorBase,
                       public ItemActor3DBase,
                       public Audio::LinkedRaceActor {
public:
  ItemSoundActor();
  virtual ~ItemSoundActor();

  // In the order of the functions in the original virtual function table (0xe0..0x128)
  virtual Audio::Handle* startSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* startNewSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* holdSoundLimited(u32 soundId);
  virtual void stopAllSound(s32 fadeOutFrames);
  virtual bool startSound(u32 soundId, Audio::Handle* handle);
  virtual bool startSound(u32 soundId, Audio::Handle* handle, const void* startInfo);
  virtual bool holdSound(u32 soundId, Audio::Handle* handle);
  virtual bool holdSound(u32 soundId, Audio::Handle* handle, const void* startInfo);
  virtual void reset();
  virtual EGG::Vector3f& getPosition() const;
  virtual void updateUserParam(u8 param);
  virtual void updateUserParam2(u8 param);
  virtual void disableConditional();
  virtual void updateUserParam3();
  virtual void link(void* subject, u16 objectId);
  virtual void unlink();
  virtual void update();
  virtual void setupBrasd(void* file);
  virtual void updateBrasdFrame(f32 frame);
};
static_assert(sizeof(ItemSoundActor) == 0xac);

extern "C" Field::ColInfo* const gColInfo;

namespace Item {

// Kart collision types that an object takes part in
const u32 COL_NOT_SAND = 0x20e80bff;
const u32 COL_NOT_DEEP = 0x20e80dff;

inline void setTranslation(EGG::Matrix34f& mtx, const EGG::Vector3f& pos) {
  mtx.mtx[0][3] = pos.x;
  mtx.mtx[1][3] = pos.y;
  mtx.mtx[2][3] = pos.z;
}

inline void moveModel(ModelDirector* model, const EGG::Vector3f& pos) {
  EGG::Matrix34f mtx;
  model->getMtx(mtx);
  setTranslation(mtx, pos);
  model->setMtx(mtx);
}

inline bool isLess(f32 a, f32 b) { return a < b; }

inline bool isNearZero(f32 v) {
  bool ret = false;
  if (-0.01f < v && v < 0.01f) {
    ret = true;
  }
  return ret;
}

inline bool isShorter(const EGG::Vector3f& v, f32 length) {
  return VEC3LenSq(&v) < length * length;
}

// Keeps the root node of a model at a point while the animation of the model moves it.
class ItemModelCallback : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
public:
  ItemModelCallback(ModelDirector* model, const EGG::Vector3f* pos)
      : ModelCalcBase(model, nullptr), mPos(pos) {
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
      nw4r::g3d::ScnMdlSimple* scnMdl = mModel->mScnMdls[i]->getScnMdlSimple();
      scnMdl->SetScnMdlCallback(this);
      scnMdl->SetScnMdlCallbackNodeID(0);
    }
  }
  virtual ~ItemModelCallback() {}
  virtual void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                             nw4r::g3d::FuncObjCalcWorld* function);

private:
#ifndef __MWERKS__
  u32 mVtablePadding; // MWCC gives this class a vtable pointer of its own
#endif
  const EGG::Vector3f* mPos; // 0x10
};
static_assert(sizeof(ItemModelCallback) == 0x14);

// The sphere of an object, tested against the shape of a kart
class ItemObjSphere : public Field::ObjectCollisionBase {
public:
  virtual ~ItemObjSphere() {}
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const { return mPosition; }
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {}
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale,
                         const EGG::Vector3f& speed) {}
  virtual f32 getBoundingRadius() const { return mRadius; }

  void setPosition(const EGG::Vector3f& position) {
    mPosition.x = position.x;
    mPosition.y = position.y;
    mPosition.z = position.z;
  }
  void setRadius(f32 radius) { mRadius = radius; }

private:
  f32 mRadius;             // 0x1c
  EGG::Vector3f mPosition; // 0x20
};

static ItemObjSphere* sSphere;

f32 normalizeXZ(EGG::Vector3f& out, EGG::Vector3f v) NEVER_INLINE;
f32 getLengthXZ(EGG::Vector3f v) NEVER_INLINE;

void ItemObj::loadModel() {
  loadModel(nullptr, "wii_controller", nullptr, 0, nullptr, 0, nullptr, 0);
}

void ItemModelCallback::ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                                      nw4r::g3d::FuncObjCalcWorld* function) {
  EGG::Matrix34f mtx;
  manip->GetMtx(&mtx);
  setTranslation(mtx, *mPos);
  manip->SetMtx(mtx);
}

ItemObj::ItemObj() : mFlags74(0), mFlags78(0), mFlags7c(0) {
  f32 unused = 1.0f; // keeps the constants of this file in their original order
  mGround.mKclFlags = 0;
  mShadow = nullptr;
  mModel = nullptr;
  mLightModel = nullptr;
  clearEventIdx();
}

void ItemObj::setVisible(bool visible, bool changeClip) {
  if (mModel) {
    mModel->setVisible(visible);
  }
  if (mShadow) {
    mShadow->setVisible(visible);
  }
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
  if (visible) {
    fn_1_27799C(mClipInfo);
  } else if (changeClip) {
    mClipInfo->hide();
  }
}

void ItemObj::onSpawn() {
  if (mModel) {
    mModel->setVisible(true);
  }
  if (mShadow) {
    mShadow->setVisible(true);
  }
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
  fn_1_27799C(mClipInfo);
}

void ItemObj::initLight() {
  if (usesTeamBanana()) {
    mLight = nullptr;
    if (mModel) {
      mModel->setLightSetIdx(6);
    }
  } else if (getParam()._70) {
    if (ScnMgr::sInstance[0]->mLightMgrHolder->getFreeLightCount() > 0) {
      setLight(ScnMgr_acquireLight());
      if (hasThrower()) {
        mLight->copyFrom(*(Light*)ItemManager::spInstance->mPlayers[getThrowerIdx()].kartAccessor_48());
      } else {
        Light_init(mLight, 0, true);
      }
    } else {
      mLight = nullptr;
      if (mModel) {
        mModel->setLightSetIdx(
            hasThrower()
                ? ((Light*)ItemManager::spInstance->mPlayers[getThrowerIdx()].kartAccessor_48())->mShade
                : 0);
      }
    }
  }
}

void ItemObj::setLight(Light* light) {
  mLight = light;
  if (mModel) {
    mModel->setLight(light);
  }
}

void ItemObj::setBrightness(s32 brightness) {
  if (usesTeamBanana()) {
    return;
  }
  if (mLight) {
    mLight->mShade = brightness;
  } else if (mModel) {
    mModel->setLightSetIdx(brightness);
  }
}

bool ItemObj::initThrow(ItemPlayerObj* holder) { return true; }

s32 ItemObj::onBreak() {
  if (mModel) {
    mModel->setVisible(false);
  }
  if (mShadow) {
    mShadow->setVisible(false);
  }
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
  mClipInfo->hide();
  return 2;
}

void ItemObj::onRelease() {}

void ItemObj::onRemove() {
  if (mModel) {
    mModel->setVisible(false);
  }
  if (mShadow) {
    mShadow->setVisible(false);
  }
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
  mClipInfo->hide();
  if (mLight) {
    fn_1_5528C(mLight);
    mLight = nullptr;
  }
}

void ItemObj::spawnFromEvent(ItemObjId objId, ItemEvent& event, bool isDragged,
                             bool isDropped, u8 playerIdx) {
  ItemObjPacketFunc packet;
  if (isDragged) {
    packet = ItemNet::packHitDragged;
  } else if (isDropped) {
    packet = packThrow;
  } else {
    packet = ItemObjParamTable::sParams[objId].mPacket;
  }
  mPlayerIdx = playerIdx;
  reset(objId);
  packet((void*)&event, this, false);
  setupBalloonModel();
  mFlags7c |= FLAG7C_HELD;
}

void ItemObj::vf_30() {
  mScaleFactor = min(0.8f, getParam().mScale);
  applyScale(mScaleFactor);
  mUp.set(0.0f, 1.0f, 0.0f);
  mCol.reset();
  mGround.mKclFlags = 0;

  EGG::Vector3f front;
  Kart::KartObjectManager::spInstance->getObject(mPlayerIdx)->getBodyFront(front);
  setAxes(front);
  setQuat(mQuat, mAxes);
  mSquashSpeed = 0.0f;
  if (mGround.mRide) {
    mGround.drivable()->init();
  }
  mAirFrames = 5;
  mWaterTimer = 0;
  mTimer = fn_1_2C2A28((mFlags78 & FLAG78_THROWN) != 0) - 1;
  setUpdate(ItemObjParamTable::sParams[mObjId].mUpdate);
  if (!(mFlags78 &
        (FLAG78_BREAK_DRAGGED | FLAG78_DISAPPEAR_DRAGGED | FLAG78_EXPLODE_DRAGGED)) &&
      !getParam()._2c && !mEntity) {
    f32 baseRadius = getBigRadius();
    f32 scale = getParam().mScale;
    mEntity =
        BoxColManager::spInstance->insertItemObj(&mPos, true, this, scale * baseRadius, 100.0f);
    mFlags7c |= FLAG7C_HAS_ENTITY;
  }
}

void ItemObj::vf_34() {
  ItemObj::vf_30();
  ((ItemObjThrow*)this)->startDrop();
}

void ItemObj::init(s32 idx, s32 effectIdx, ItemObjId objId) {
  mObjId = objId;
  mIdx = idx;
  mEffectIdx = effectIdx;
  loadModel();
  mFlags74 = 0;
  mFlags78 = 0;
  mFlags7c = 0;
  mSound = new ItemSoundActor();
  mSound->link(this, mObjId);
  if (getParam().mIsUpright || objId == OBJ_BANANA || objId == OBJ_FIB || objId == OBJ_BOMB) {
    mCol.mInfo.createDrivableColInfo();
  }
  mGround.mRide = (ItemObjRide*)mCol.mInfo.drivableColInfo;
}

void ItemObj::hide() {
  if (mModel) {
    mModel->setVisible(false);
  }
  if (mShadow) {
    mShadow->setVisible(false);
  }
  if (mLightModel) {
    mLightModel->setVisible(false);
  }
}

inline bool hasScreen(System::RaceConfig::Player::Type type) {
  bool ret = true;
  if ((u32)(type - 1) <= 4 && ((1 << (type - 1)) & 0x19)) {
    ret = false;
  }
  return ret;
}

void ItemObj::setupBalloonModel() {
  if (!mLightModel) {
    return;
  }
  if (!(mFlags78 & FLAG78_NO_BALLOON)) {
    System::RaceConfig* config = System::RaceConfig::spInstance;
    s32 team = config->mRaceScenario.mPlayers[mPlayerIdx].mTeam;
    mLightModel->getAnmDirector()->play(team != 0, 0.0f, 1.0f);
    mLightModel->getAnmDirector()->play(2, 0.0f, 1.0f);
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode != 6) {
      for (int i = 0, screenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount; i < screenCount; i++) {
        u8 playerIdx = CameraManager::spInstance->getCameraOnScreen(i)->mPlayerId;
        if (team == System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mTeam) {
          mLightModel->enableScreen(i);
        } else {
          mLightModel->disableScreen(i);
        }
      }
      // With three local players the fourth screen shows the whole course.
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 4 && hasScreen(System::RaceConfig::spInstance->mRaceScenario.mPlayers[2].mPlayerType) &&
          !hasScreen(System::RaceConfig::spInstance->mRaceScenario.mPlayers[3].mPlayerType)) {
        mLightModel->disableScreen(3);
      }
    }
  } else {
    for (int i = 0, screenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount; i < screenCount; i++) {
      mLightModel->disableScreen(i);
    }
  }
}

void ItemObj::spawn(ItemObjId objId, u8 playerIdx, const EGG::Vector3f& pos, bool arg) {
  mPos = pos;
  mPlayerIdx = playerIdx;
  mHitPlayerIdx = 12;
  reset(objId);
  setupBalloonModel();
  if (mFlags78 & FLAG78_USES_QUAT) {
    calcModelMtxFromQuat(nullptr);
  } else {
    calcModelMtx(nullptr, 0.0f);
  }
  mEventIdx = ItemNet::makeEventIdx(this, arg);
}

void ItemObj::reset(ItemObjId objId) {
  mObjId = objId;
  mFlags74 = 0;
  mFlags78 = 0;
  mFlags7c = 0;
  mDelay = 0;
  mLateFrames = 0;
  setScale(0.0001f);
  mSquashSpeed = 0.0f;
  mHeight = 0.3f;
  mRadius = 0.3f;
  mCol.reset();
  mGround.mKclFlags = 0;
  mWaterTimer = 0;
  mAirFrames = 5;
  mOnHitWall = nullptr;
  mCurPos = &mPos;
  mClipInfo->mPos = &mPos;
  mEntity = nullptr;
  mHitByPlayerIdx = 12;
  clearEventIdx();
  if (mGround.mRide) {
    mGround.drivable()->init();
  }
  mHeldPos = mSpawnPos = mLastPos = mPos;
  mAxes.reset();
  setQuat(mQuat, mAxes);
  if (RaceGlobals::isOnline) {
    mFlags7c |= FLAG7C_ONLINE;
  }
  mFlags78 |= FLAG78_20000;
  mLight = nullptr;
  stopFollowingHand();
  onSpawn();
  _184 = 0;
}

void ItemObj::finishRemove() {
  if (mEntity) {
    BoxColManager::spInstance->remove(mEntity);
    mFlags7c |= FLAG7C_ENTITY_REMOVED;
  }
  mFlags74 |= FLAG74_REMOVED;
  onRemove();
}

void ItemObj::stopFollowingHand() {
  mFlags7c &= ~FLAG7C_FOLLOWS_HAND;
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    if (mModel) {
      mModel->mScnMdls[i]->getScnMdlSimple()->DisableScnMdlCallbackTiming(
          nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
    }
    if (mLightModel) {
      mLightModel->mScnMdls[i]->getScnMdlSimple()->DisableScnMdlCallbackTiming(
          nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
    }
  }
}

void ItemObj::setLastPos(const EGG::Vector3f& pos) {
  mLastPos = pos;
  mUp.x = 0.0f;
  mUp.y = 1.0f;
  mUp.z = 0.0f;
  mFlags78 |= FLAG78_THROWN;
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
}

void ItemObj::setKart(ItemPlayerObj* holder) {
  _164 = 0;
  mLastPos = mPos;
  mSpeed = holder->mKartSpeed;
  mFlags74 |= FLAG74_SCALED;
  VEC3Scale(&mScale, &holder->mKartScale, mScaleFactor);
  setHitbox(getSmallRadius());
  if (usesTeamBanana()) {
    if (mModel) {
      mModel->setLightSetIdx(6);
    }
  } else if (mModel && getParam()._70) {
    mModel->setLight((Light*)holder->kartAccessor_48());
  }
  mFlags78 |= FLAG78_1;
}

void ItemObj::calcLastPos(ItemPlayerObj& holder) {
  _164++;
  VEC3Sub(&mSpeed, &mPos, &mLastPos);
  mLastPos = mPos;
  if (holder._54 == 0) {
    mUp.x = holder.mKartAxes.mUp.x;
    mUp.y = holder.mKartAxes.mUp.y;
    mUp.z = holder.mKartAxes.mUp.z;
    if (mUp.y < 0.997f) {
      mFlags74 |= FLAG74_HAS_UP;
    }
  }
}

f32 ItemObj::getRadius(bool useSmallRadius) const {
  f32 radius = useSmallRadius ? ItemObjParamTable::sParams[mObjId].mSmallRadius
                              : ItemObjParamTable::sParams[mObjId].mBigRadius;
  f32 scale = ItemObjParamTable::sParams[mObjId].mScale;
  return scale * radius;
}

void ItemObj::scaleHitbox(bool useSmallRadius) {
  setHitbox(useSmallRadius ? getSmallRadius() : getBigRadius());
}

bool ItemObj::expandScaleFactor(f32 limit, f32 step) {
  if (mScaleFactor < limit) {
    mScaleFactor += step;
    if (mScaleFactor > limit) {
      mScaleFactor = limit;
    }
    return true;
  }
  return false;
}

void ItemObj::fixScale() {
  applyScale(mScaleFactor);
}

void ItemObj::setScale(const EGG::Vector3f& scale) {
  VEC3Scale(&mScale, &scale, mScaleFactor);
  mFlags74 |= FLAG74_SCALED;
  setHitbox(getSmallRadius());
}

void ItemObj::initBoxCol(bool useSmallRadius) {
  f32 baseRadius = useSmallRadius ? getSmallRadius() : getBigRadius();
  f32 scale = getParam().mScale;
  f32 radius = scale * baseRadius;
  mEntity = BoxColManager::spInstance->insertItemObj(&mPos, true, this, radius, 100.0f);
}

void ItemObj::removeBoxCol() { BoxColManager::spInstance->remove(mEntity); }

void ItemObj::initThrown() {
  mFlags7c |= FLAG7C_FOLLOWS_HAND;
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    if (mModel) {
      mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
    }
    if (mLightModel) {
      mLightModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(
          nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
    }
  }
  mHeldPos = mPos;
}

bool ItemObj::calc(bool isCatchingUp) {
  // The same check as canSendSpawn
  bool canSend, isFree, isFreeOnline;
  u32 flags;
  isFree = false;
  isFreeOnline = false;
  canSend = false;
  flags = mFlags7c;
  mFlags74 = 0;
  if (flags & FLAG7C_ONLINE) {
    if (!(flags & FLAG7C_HELD) || hasFlag78(FLAG78_WAS_DRAGGED)) {
      isFree = true;
    }
    if (isFree) {
      isFreeOnline = true;
    }
  }
  if (isFreeOnline && !(flags & (FLAG7C_REMOTE | 0x10))) {
    canSend = true;
  }
  if (canSend) {
    if (getSpawnTimer() == 1 || (isHitEarly() && getTimer() == 1)) {
      sendSpawn();
    }
  }
  if (mFlags7c & FLAG7C_HIT_BY_PLAYER) {
    calcHitPlayer();
  }
  if (mAirFrames <= 5) {
    mAirFrames++;
  }
  if (!(mFlags78 & FLAG78_ON_GROUND)) {
    Field::resetCollisionEntries(&mCol.mKclFlags);
  }

  if (!(mFlags78 & FLAG78_FIXED_SCALE)) {
    if (mSquashSpeed != 0.0f && expandScaleFactor(getParam()._44, 0.18f)) {
      fixScale();
    } else if (mFlags78 & (FLAG78_ON_GROUND | FLAG78_4)) {
      bool isGrowing = expandScaleFactor(getParam().mScale, 0.1f);
      if (!calcSquash() && isGrowing) {
        fixScale();
      }
    } else {
      f32 step = (mFlags78 & FLAG78_THROWN) ? getParam()._4c : getParam()._50;
      if (expandScaleFactor(getMaxScale(), step)) {
        fixScale();
      }
    }
  }

  if (!(mFlags7c & FLAG7C_HELD) && (mFlags7c & FLAG7C_FOLLOWS_HAND)) {
    calcFollowHand();
  } else if (mUpdate) {
    (this->*mUpdate)();
  }
  if (mFlags74 & FLAG74_REMOVED) {
    return true;
  }

  if (hasEntity()) {
    if (!(mFlags78 & FLAG78_ON_GROUND)) {
      if (!isCatchingUp) {
        BoxColManager::spInstance->initIterators(mEntity, 0xe);
      }
      calcBoxItems();
      calcBoxObjects();
    } else if (mObjId == OBJ_BOMB) {
      if (!isCatchingUp) {
        BoxColManager::spInstance->initIterators(mEntity, 0xc);
      }
      calcBoxObjects();
    }
  }

  // Objects sink a while after they land in water or sand.
  if ((mFlags78 & FLAG78_ON_GROUND) || (mCol.mKclFlags & COL_ANY)) {
    mAirFrames = 0;
    if ((mGround.mKclFlags & 0x400) || ((mCol.mKclFlags & 0x400) && !(mFlags74 & FLAG74_20))) {
      if (mWaterTimer == 0 && mObjId != OBJ_BOMB) {
        if (mFlags78 & FLAG78_ON_GROUND) {
          mWaterTimer = 180;
        } else {
          mWaterTimer = 60;
        }
      }
    }
    if (!(mGround.mKclFlags & COL_NOT_DEEP) && !(mCol.mKclFlags & COL_NOT_DEEP) && mWaterTimer == 0 &&
        mObjId != OBJ_BOMB && (mFlags78 & FLAG78_ON_GROUND)) {
      mWaterTimer = 180;
    }
  }
  if (mWaterTimer != 0 && !(mFlags78 & FLAG78_DYING) &&
      ((mFlags78 & FLAG78_ON_GROUND) || !(mCol.mKclFlags & COL_NOT_SAND))) {
    if (--mWaterTimer == 0) {
      disappear(true);
    }
  }

  if (Field::typeMaskPtr == &mCol.mKclFlags &&
      Field::lookupCollisionEntry(&mCol.mKclFlags, 0x10000) &&
      (Field::closestCollisionEntry->attribute & 0x1f) == 4) {
    disappear(true);
  }
  if (Field::typeMaskPtr == &mCol.mKclFlags &&
      Field::lookupCollisionEntry(&mCol.mKclFlags, 0x40000000) &&
      (Field::closestCollisionEntry->attribute & 0x1f) == 6) {
    disappear(true);
  }
  if (mPos.y < 0.0f && mObjId != OBJ_KUMO && mObjId != OBJ_GESSO) {
    disappear(false);
  }

  if (mAirFrames < 5) {
    mFlags78 &= ~FLAG78_TOUCHES_GROUND;
  } else {
    mFlags78 |= FLAG78_TOUCHES_GROUND;
    if (mUp.y < 0.98f && !(mFlags74 & FLAG74_HAS_UP)) {
      // Turns upright bit by bit in the air.
      turnUp(0.05f);
      normalize(mUp);
    }
  }

  mLastPos = mPos;
  mTimer++;
  if (hasFlag78(FLAG78_20000)) {
    if (hasFlag78(FLAG78_80000)) {
      if (mTimer > 7) {
        mFlags78 &= ~FLAG78_20000;
      }
    } else if (hasFlag78(FLAG78_40000)) {
      if (mTimer > 15 && !hasFlag78(FLAG78_TOUCHES_GROUND)) {
        mFlags78 &= ~FLAG78_20000;
      }
    } else if (mTimer > 30) {
      mFlags78 &= ~FLAG78_20000;
    }
  }
  return false;
}

void ItemObj::initResources() { sSphere = new ItemObjSphere(); }

inline bool ItemObj::isInKart(Kart::KartObjectProxy* kart) const {
  sSphere->setPosition(mPos);
  sSphere->setRadius(mRadius);
  return ((Field::ObjectCollisionKart*)kart->kartAccessor_34())->check(*sSphere);
}

// A shell or another object that was thrown at a kart reaches it.
void ItemObj::calcHitPlayer() {
  const EGG::Vector3f* speed;
  Kart::KartObjectProxy* kart = Kart::KartObjectManager::spInstance->getObject(mHitByPlayerIdx);
  f32 reach = mRadius + KartObjectProxy_getTriggersCollisionRadius(kart);
  bool isHit = isLess(PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&kart->getPos()), reach * reach);
  if (isHit) {
    isHit = isInKart(kart);
  }
  if (!isHit) {
    const EGG::Vector3f& kartPos = kart->getPos();
    const EGG::Vector3f& lastKartPos = PlayerPointers_getPlayerPhysicsHolderPosition(kart);
    f32 dist = PSVECSquareDistance((const Vec*)&kartPos, (const Vec*)&mPos);
    if (dist < PSVECSquareDistance((const Vec*)&lastKartPos, (const Vec*)&mLastPos)) {
      // Still coming closer: wait as long as the next frame gets nearer.
      EGG::Vector3f nextKartPos, nextPos;
      VEC3Sub(&nextKartPos, &kartPos, &lastKartPos);
      VEC3Sub(&nextPos, &mPos, &mLastPos);
      VEC3Add(&nextKartPos, &kartPos, &nextKartPos);
      VEC3Add(&nextPos, &mPos, &nextPos);
      if (PSVECSquareDistance((const Vec*)&nextKartPos, (const Vec*)&nextPos) < dist) {
        return;
      }
    }
  }
  if (((1 << mObjId) & ((1 << OBJ_KOURA_GREEN) | (1 << OBJ_KOURA_RED) | (1 << OBJ_KOURA_TOGEZO))) &&
      !(mFlags78 & FLAG78_4) && !(mFlags78 & FLAG78_ON_GROUND) && !isHit &&
      !mClipInfo->isClipped()) {
    EGG::Vector3f dir;
    normalize(dir, mSpeed);
    EGG::Vector3f pos;
    VEC3Sub(&pos, &mPos, &kart->getPos());
    fn_1_2CE46C(&pos, &dir, &pos);
    if (!isShorter(pos, 250.0f)) {
      VEC3Sub(&pos, &mPos, &pos);
      if (mObjId == OBJ_KOURA_GREEN) {
        Effects::Mgr::sInstance->mItems->createKouraGreenBreak(pos, mScaleFactor);
      }
      if (mObjId == OBJ_KOURA_RED) {
        Effects::Mgr::sInstance->mItems->createKouraRedBreak(pos, mScaleFactor);
      }
    }
  }
  const Kart::KartMove* move = kart->kartMove();
  speed = playerPointers_getSpeed(kart);
  flyAway(kart->getPos(), *speed, move->intVelDir(), true);
  breakByPlayer(false, mHitByPlayerIdx);
}

// Bounces the squashed object back into shape. Returns false when it has settled.
bool ItemObj::calcSquash() {
  if (!isNearZero(mSquashSpeed) || !isNearZero(mScale.x - mScale.y)) {
    mFlags74 |= FLAG74_SCALED;
    f32 y = mScale.y + mSquashSpeed;
    mScale.y = y < 0.01f ? 0.01f : y;
    f32 speed = mSquashSpeed + 0.2f * (mScaleFactor - mScale.y);
    mSquashSpeed = speed * 0.75f;
    mScale.x = 2.0f * mScaleFactor - mScale.y;
    mScale.z = mScale.x;
    setHitbox(getBigRadius());
    return true;
  }
  mSquashSpeed = 0.0f;
  return false;
}

bool ItemObj::calcStretch() {
  if (mSquashSpeed != 0.0f) {
    mScale.y += 0.2f * (mSquashSpeed - mScale.y);
    mScale.x = 2.0f * mScaleFactor - mScale.y;
    mScale.z = mScale.x;
    mFlags74 |= FLAG74_SCALED;
    setHitbox(getBigRadius());
    return true;
  }
  return false;
}

void ItemObj::expireIfOld() {
  bool isOld = canExpire();
  if (isOld) {
    disappear(true);
  }
}

void ItemObj::expire() { disappear(true); }

bool ItemObj::canExpire() const {
  bool ret = false;
  if (mTimer > 300 && (mFlags78 & FLAG78_ON_GROUND) && mUpdate == &ItemObj::updateSpread) {
    ret = true;
  }
  return ret;
}

bool ItemObj::isLoose() const {
  bool ret = false;
  if (!(mFlags7c & FLAG7C_DUMMY) && (mFlags78 & FLAG78_4) &&
      !ItemObjParamTable::sParams[mObjId].mIsUpright) {
    ret = true;
  }
  return ret;
}

void ItemObj::loadModel(const char* name, const char* shadowName, const ItemModelAnim* anims,
                        u32 bufferOption, u32 flags) {
  loadModel(nullptr, name, shadowName, 0, anims, bufferOption, nullptr, flags);
}

void ItemObj::loadModel(const char* fileName, const char* name, const char* shadowName,
                        const ItemModelAnim* anims) {
  loadModel(fileName, name, shadowName, 0, anims, 0, nullptr, 0);
}

void ItemObj::loadModel(const char* name, const char* shadowName, u32 shadowGroup,
                        const ItemModelAnim* anims, u32 bufferOption, ItemModelFunc create) {
  loadModel(nullptr, name, shadowName, shadowGroup, anims, bufferOption, create, 0);
}

void ItemObj::loadModel(const char* fileName, const char* name, const char* shadowName,
                        u32 shadowGroup, const ItemModelAnim* anims, u32 bufferOption,
                        ItemModelFunc create, u32 flags) {
  mClipInfo = ClipInfoManager::spInstance->insert(&mPos, false, ClipInfoManager::AREA_CLIP_NONE, 0,
                                                  -1, getClipRadius(), 100.0f,
                                                  getClipDistance());
  mClipInfo->hide();
  mModel = create ? create(mClipInfo) : new ModelDirector(0xb, mClipInfo, flags);
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, fileName ? fileName : lim_sprintf("%s.brres", name));
  mModel->loadWithOption(name, file, bufferOption | 0x20, nullptr);
  if (mModel) {
    new ItemModelCallback(mModel, &mHeldPos);
  }

  if (shadowName) {
    mShadow = new ShadowModelDirector(mClipInfo, 0, 0);
    nw4r::g3d::ResFile shadowFile(nullptr);
    ModelDirector::bindResFile(shadowFile, 0, lim_sprintf("%s.brres", shadowName));
    mShadow->loadMat1Shp1(shadowName, shadowFile, nullptr);
    if (shadowGroup) {
      ShadowModelManager::spInstance->insertModel2(mShadow);
    } else {
      ShadowModelManager::spInstance->insertModel(mShadow);
    }
  } else {
    mShadow = nullptr;
  }

  if (anims) {
    for (int i = 0; anims->mName; anims++, i++) {
      mModel->linkAnimation(i, file, anims->mName, (AnmType)anims->mType, false, nullptr, 9);
    }
  }
}

void ItemObj::loadTeamModel() {
  ModelDirector* model;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == 6) {
    model = new ModelDirector(0xb, mClipInfo, 0);
  } else {
    model = new ModelDirector(0xb, mClipInfo, ModelDirector::FLAG_SCREEN_SPECIFIC);
  }
  mLightModel = model;
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "item_light.brres");
  mLightModel->loadWithOption("item_light", file, 0x108, nullptr);
  if (mLightModel) {
    new ItemModelCallback(mLightModel, &mHeldPos);
  }
  mLightModel->linkAnimation(0, file, "item_light_red", ANM_TYPE_CLR, false, nullptr, 9);
  mLightModel->linkAnimation(1, file, "item_light_blue", ANM_TYPE_CLR, false, nullptr, 9);
  mLightModel->linkAnimation(2, file, "item_light", ANM_TYPE_CHR, false, nullptr, 9);
}

void ItemObj::calcModel() {
  if (mFlags78 & FLAG78_USES_QUAT) {
    calcModelMtxFromQuat(nullptr);
  } else {
    calcModelMtx(nullptr, 0.0f);
  }
}

// Off screen only the position matters.
void ItemObj::calcModelClipped() {
  const EGG::Vector3f* pos = (mFlags7c & FLAG7C_FOLLOWS_HAND) ? &mHeldPos : mCurPos;
  moveModel(mModel, *pos);
  if (mLightModel) {
    moveModel(mLightModel, *pos);
  }
  if (mShadow) {
    moveModel(mShadow, *pos);
  }
}

void ItemObj::calcModelMtx(EGG::Matrix34f* out, f32 angle) {
  EGG::Matrix34f mtx;
  mAxes.toMtx(mtx, getModelPos());
  mModel->setScale(mScale);
  if (mLightModel) {
    mLightModel->setScale(mScale);
  }
  if (0.0f != angle) {
    EGG::Matrix34f turned = mtx;
    PSMTXRotRad_807DED14(&turned, 0.017453292f * angle);
    mModel->setMtx(turned);
    if (mLightModel) {
      mLightModel->setMtx(turned);
    }
    if (out) {
      PSMTXCopy(turned.mtx, out->mtx);
    }
  } else {
    mModel->setMtx(mtx);
    if (mLightModel) {
      mLightModel->setMtx(mtx);
    }
    if (out) {
      PSMTXCopy(mtx.mtx, out->mtx);
    }
  }
  if (mShadow) {
    setModelMtx(mtx);
  }
}

void ItemObj::setModelMtx(EGG::Matrix34f& mtx) {
  EGG::Vector3f scale;
  f32 shadowScale = getParam()._6c;
  scale.x = mScale.x * shadowScale;
  scale.z = mScale.z * shadowScale;
  scale.y = mScale.y;
  if ((mFlags7c & FLAG7C_FOLLOWS_HAND) && DriverManager::isThrowing(getThrowerIdx(), this)) {
    scale.set(0.0f, 0.0f, 0.0f);
  }
  mShadow->setScale(scale);
  if (mFlags78 & 0x4000) {
    mtx.mtx[1][3] = mPos.y;
  }
  if (isLoose()) {
    PSMTXIdentity(mtx.mtx);
    const EGG::Vector3f& pos = getModelPos();
    PSMTXTransApply(mtx.mtx, mtx.mtx, pos.x, pos.y, pos.z);
  } else if ((mFlags78 & FLAG78_4000000) && !(mFlags78 & FLAG78_ON_GROUND)) {
    if (mtx.mtx[2][1] < 0.99f) {
      f32 z = mtx.mtx[2][2] * mtx.mtx[2][2], x = mtx.mtx[2][0] * mtx.mtx[2][0];
      f32 lenSq = x + z;
      if (lenSq > 0.0f) {
        f32 inv = FrSqrt(lenSq);
        f32 x = mtx.mtx[2][0] * inv;
        f32 z = mtx.mtx[2][2] * inv;
        mtx.mtx[2][0] = x;
        mtx.mtx[2][1] = 0.0f;
        mtx.mtx[2][2] = z;
        mtx.mtx[1][0] = 0.0f;
        mtx.mtx[1][1] = 1.0f;
        mtx.mtx[1][2] = 0.0f;
        mtx.mtx[0][0] = z;
        mtx.mtx[0][1] = 0.0f;
        mtx.mtx[0][2] = -x;
      } else {
        orthonormalize(mtx);
      }
    }
  }
  mShadow->setMtx(mtx);
}

void ItemObj::calcModelMtxFromQuat(EGG::Matrix34f* out) {
  EGG::Matrix34f mtx;
  PSMTXQuat(mtx.mtx, (const Quaternion*)&mQuat);
  setTranslation(mtx, getModelPos());
  mModel->setScale(mScale);
  if (mLightModel) {
    mLightModel->setScale(mScale);
  }
  mModel->setMtx(mtx);
  if (mLightModel) {
    mLightModel->setMtx(mtx);
  }
  if (out) {
    PSMTXCopy(mtx.mtx, out->mtx);
  }
  if (mShadow) {
    setModelMtx(mtx);
  }
}

// Two free objects
void ItemObj::hitItem(ItemObj* other) {
  if (!other->mEntity) {
    return;
  }
  if (other->mFlags78 & FLAG78_1) {
    return;
  }
  if (!(other->mFlags78 & FLAG78_ON_GROUND) && (u16)mIdx > (u16)other->mIdx) {
    return;
  }
  if (!((mFlags7c & FLAG7C_HELD) && (other->mFlags7c & FLAG7C_HELD) &&
        getHitReaction(other) != HIT_REACTION_BOUNCE && other->getHitReaction(this) != HIT_REACTION_BOUNCE) &&
      isTouching(other)) {
    EGG::Vector3f speed = mSpeed;
    s32 reaction = getHitReaction(other);
    s32 otherReaction = other->getHitReaction(this);
    onHit(reaction, other->mPos, other->mSpeed);
    other->onHit(otherReaction, mPos, speed);
    if (mObjId == OBJ_KOURA_RED) {
      ((ItemObjKouraRed*)this)->updateHeld(reaction, other);
    }
    if (other->mObjId == OBJ_KOURA_RED) {
      ((ItemObjKouraRed*)other)->updateHeld(reaction, this);
    }
  }
}

// This object is in the hands of a player.
inline void ItemObj::applyHits(ItemObj* other, s32 reaction, const EGG::Vector3f& speed) {
    s32 otherReaction = other->getHitReaction(this);
    onHit(reaction, other->mPos, other->mSpeed);
    other->onHit(otherReaction, mPos, speed);
    if (other->mObjId == OBJ_KOURA_RED) {
      ((ItemObjKouraRed*)other)->updateHeld(otherReaction, this);
    }
}

void ItemObj::hitItemHeld(ItemObj* other) {
  if ((other->mFlags78 & FLAG78_1) && (u16)mIdx > (u16)other->mIdx &&
      !(other->mFlags7c & FLAG7C_HELD)) {
    return;
  }
  if (isTouching(other)) {
    EGG::Vector3f speed = mSpeed;
    applyHits(other, getHitReaction(other), speed);
  }
}

// Objects that pass each other between two frames count too.
bool ItemObj::touches(const ItemObj* other) const {
  if (isHit(other->mPos, other->mRadius)) {
    return true;
  }
  return wasTouching(other);
}

inline const System::RaceConfig::Scenario& getScenario(const System::RaceConfig* config) {
  return config->mRaceScenario;
}

inline const System::RaceConfig::Player& getPlayer(const System::RaceConfig::Scenario& scenario, u32 idx) {
  return scenario.mPlayers[idx];
}

// False for players without a team
inline bool areInSameTeam(s32 playerIdx, s32 otherIdx) {
  const System::RaceConfig* config = System::RaceConfig::spInstance;
  if (getPlayer(getScenario(config), playerIdx).mTeam == System::BATTLE_TEAM_NONE) {
    return false;
  }
  if (getPlayer(getScenario(config), otherIdx).mTeam == System::BATTLE_TEAM_NONE) {
    return false;
  }
  return getPlayer(getScenario(config), playerIdx).mTeam == getPlayer(getScenario(config), otherIdx).mTeam;
}

// What happens to this object when the other one hits it
s32 ItemObj::getHitReaction(const ItemObj* other) const {
  s32 reaction = sHitReactions[mObjId][other->mObjId];
  bool isExploding = false;
  bool isHarmless = false;
  if (other->mObjId == OBJ_BOMB) {
    isHarmless = ((const ItemObjBomb*)other)->isHarmless();
    isExploding = ((const ItemObjBomb*)other)->isExploding();
  }
  if (other->mObjId == OBJ_KOURA_TOGEZO) {
    isHarmless = ((const ItemObjKouraTogezo*)other)->isHarmless();
    isExploding = ((const ItemObjKouraTogezo*)other)->isExploding();
  }
  if (isExploding) {
    if (isHarmless || (mFlags78 & FLAG78_4)) {
      reaction = HIT_REACTION_NONE;
    } else {
      reaction = HIT_REACTION_BREAK;
    }
    if (RaceGlobals::isTeamMode && hasThrower() && other->hasThrower() &&
        areInSameTeam(getThrowerIdx(), other->getThrowerIdx())) {
      reaction = HIT_REACTION_NONE;
    }
  }
  return reaction;
}

bool ItemObj::checkKartCollision(Kart::KartObjectProxy* kart, s32 onlySphere) {
  if (!mEntity) {
    return false;
  }
  if ((mFlags78 & FLAG78_1) && (kart->accessor()->mKartState->field(1) & 1)) {
    return false;
  }
  if ((mFlags78 & FLAG78_20000) && getPlayerIdx() == kart->getPlayerIdx()) {
    return false;
  }
  const EGG::Vector3f& pos = kart->getPos();
  bool ret = isHit(pos, KartObjectProxy_getTriggersCollisionRadius(kart));
  if (onlySphere) {
    return ret;
  }
  if (ret) {
    if (isHit(pos, 0.0f)) {
      return true;
    }
    ret = isInKart(kart);
  }
  return ret;
}

// Something touched the object on the ground. It starts to slide.
void ItemObj::slideAway(const EGG::Vector3f& pos, EGG::Vector3f& dir) {
  if (mFlags78 & FLAG78_SLIDES) {
    normalize(dir);
    if (VEC3Dot(&dir, &mSlideDir) > 0.5f) {
      mSpeed.z = 13.0f * dir.z;
      mSpeed.x = 13.0f * dir.x;
    }
  }
  if (isHit(pos, 0.0f)) {
    mFlags78 |= FLAG78_2000;
    if (!(mFlags78 & FLAG78_SLIDES) &&
        VEC3Dot(&mSpeed, &dir) < 0.0f) {
      u16 angle = getRandom()->nextU32(0x10000);
      nw4r::math::SinCosIdx(&mSlideDir.x, &mSlideDir.z, angle);
      mSpeed.z = 13.0f * mSlideDir.z;
      mSpeed.x = 13.0f * mSlideDir.x;
      mFlags78 |= FLAG78_SLIDES;
    }
  }
  if ((mFlags78 & FLAG78_SLIDES) && isNonNegative(mCol.mInfo._50)) {
    normalizeXZ(mSlideDir, mCol.mInfo._3c);
  }
}

// Only sets x and z.
f32 normalizeXZ(EGG::Vector3f& out, EGG::Vector3f v) {
  f32 length = getLengthXZ(v);
  if (length > 0.0f) {
    f32 inv = 1.0f / length;
    out.x = v.x * inv;
    out.z = v.z * inv;
  }
  return length;
}

f32 getLengthXZ(EGG::Vector3f v) {
  v.y = 0.0f;
  return PSVECMag((const Vec*)&v);
}

inline void ItemObj::moveOut(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  f32 radius = mRadius;
  mPos.x = pos.x + dir.x * radius;
  mPos.z = pos.z + dir.z * radius;
}

inline bool ItemObj::contains(const EGG::Vector3f& pos) const {
  f32 radius = mRadius;
  return isLess(PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&pos), radius * radius);
}

void ItemObj::onHit(s32 reaction, const EGG::Vector3f& pos, const EGG::Vector3f& speed) {
  if (hasFlag78(0x40)) {
    return;
  }
  if (isLoose()) {
    disappear(false);
    return;
  }
  switch (reaction) {
  case HIT_REACTION_BOUNCE: {
    if (hasFlag78(FLAG78_1)) {
      break;
    }
    EGG::Vector3f dir;
    VEC3Sub(&dir, &mLastPos, &pos);
    if (!hasFlag78(FLAG78_ON_GROUND) && isSlowing()) {
      slideAway(pos, dir);
      break;
    }
    mFlags78 |= FLAG78_2000;
    if (VEC3Dot(&mSpeed, &dir) <= 0.0f) {
      normalize(dir);
      (this->*mOnHitWall)(speed, dir);
      if (!(mFlags78 & FLAG78_ON_GROUND) && contains(pos)) {
        moveOut(pos, dir);
      }
    } else if (!(mFlags78 & FLAG78_ON_GROUND) && contains(pos)) {
      normalize(dir);
      moveOut(pos, dir);
    }
    break;
  }
  case HIT_REACTION_BREAK: {
    if (hasFlag78(FLAG78_1)) {
      ItemManager::spInstance->mPlayers[mPlayerIdx].mObj.remove(this);
    }
    EGG::Vector3f dir;
    bool isStill = 0.0f == fn_1_283B50(&dir, speed);
    if (isStill) {
      flyAway(pos, speed, dir, false);
    } else {
      VEC3Sub(&dir, &mPos, &pos);
      if (dir.y < 0.0f) {
        dir.y = 0.0f;
      }
      normalize(dir);
      EGG::Vector3f flySpeed;
      VEC3Scale(&flySpeed, &dir, 15.0f);
      flyAway(pos, flySpeed, dir, false);
    }
    breakByObject(true);
    break;
  }
  }
}

inline void ItemObj::hitBoxItemHeld(ItemObj* other) {
  if ((other->mFlags78 & FLAG78_1) && (u16)mIdx > (u16)other->mIdx &&
      !(other->mFlags7c & FLAG7C_HELD)) {
    return;
  }
  if (isTouchingBoxItem(other)) {
    EGG::Vector3f speed = mSpeed;
    applyHits(other, getHitReaction(other), speed);
  }
}

void ItemObj::calcBoxItems() {
  ItemObj* obj;
  while ((obj = (ItemObj*)BoxColManager::spInstance->nextItem()) != nullptr) {
    if (mFlags78 & FLAG78_1) {
      if (!obj->mEntity) {
        continue;
      }
      if ((obj->mFlags78 & FLAG78_20000) && mPlayerIdx == obj->mPlayerIdx) {
        continue;
      }
      hitBoxItemHeld(obj);
    } else {
      if (this == obj) {
        continue;
      }
      hitItem(obj);
    }
    if (!mEntity) {
      break;
    }
  }
}

// The same for the objects of the course
void ItemObj::calcBoxObjects() {
  if (!mEntity) {
    return;
  }
  EGG::Vector3f high, low;
  low.set(0.0f, 0.0f, 0.0f);
  high.set(0.0f, 0.0f, 0.0f);
  f32 radius = mRadius;
  s32 count = MapObjManager::spInstance->checkItemCollision(this, mPos, radius);
  if (count && isLoose()) {
    disappear(false);
    return;
  }
  for (int i = 0; i < count; i++) {
    const EGG::Vector3f& offset = MapObjManager::getCollisionSpeed(i);
    s32 reaction = MapObjManager::getReaction(i);
    if (!(mFlags78 & 0x40) && reaction != HIT_REACTION_NONE) {
      nw4r::math::VEC3Minimize(&low, &low, &offset);
      nw4r::math::VEC3Maximize(&high, &high, &offset);
    }
    switch (reaction) {
    case HIT_REACTION_BOUNCE: {
      EGG::Vector3f pos;
      pos.set(mLastPos.x - offset.x, mLastPos.y, mLastPos.z - offset.z);
      onHit(HIT_REACTION_BOUNCE, pos, MapObjManager::getHitSpeed(i));
      mFlags78 &= ~FLAG78_20000;
      break;
    }
    case HIT_REACTION_BREAK: {
      // Flies off to the side.
      EGG::Vector3f pos;
      pos.set(mSpeed.z, 0.0f, -mSpeed.x);
      if (VEC3Dot(&offset, &pos) > 0.0f) {
        VEC3Scale(&pos, &pos, -1.0f);
      }
      pos.y = 0.0f;
      normalize(pos);
      VEC3Scale(&pos, &pos, 200.0f);
      VEC3Add(&pos, &pos, &mPos);
      mSpeed.y = mSpeed.y > 0.0f ? 0.0f : mSpeed.y;
      mSpeed.x *= -0.25f;
      mSpeed.z *= -0.25f;
      onHit(HIT_REACTION_BREAK, pos, VEC3_fromNeg(mSpeed));
      break;
    }
    }
    if (!mEntity) {
      break;
    }
  }
  EGG::Vector3f offset;
  add(offset, low, high);
  add(mPos, mPos, offset);
}

bool ItemObj::canBounce() const { return ItemObjParamTable::sParams[mObjId]._59; }

bool ItemObj::isGrown() const { return mScaleFactor >= 0.8f; }

void ItemObj::slowDownAtWall(const EGG::Vector3f& nrm) {
  f32 power;
  if (mSpeed.x * nrm.x + mSpeed.z * nrm.z > 0.0f) {
    power = clamp(remap(nrm.y, 0.0f, 0.7f, 6.75f, 30.0f), 6.75f, 30.0f);
  } else {
    power = 6.75f;
  }
  fn_1_2CE580(&mSpeed, &mSpeed, nrm, 0.7f, 0.45f, power);
}

// Returns true if the value was above the limit.
inline bool limit(f32& value, f32 max) {
  bool ret;
  if (value > max) {
    value = max;
    ret = true;
  } else {
    ret = false;
  }
  return ret;
}

void ItemObj::land(const EGG::Vector3f& nrm, f32 gravity) {
  EGG::Vector3f pos = mPos;
  addScaled(pos, nrm, -mHeight);
  u32 flags = 0;
  if (Field::CourseModel::spInstance->checkSpherePartial(pos, mPos, COL_ANY, gColInfo, &flags,
                                                         0.01f * mHeight, mDelay)) {
    if (!(mFlags78 & FLAG78_2000)) {
      mFlags74 |= FLAG74_HIT_WALL;
      mUp = nrm;
    }
  } else {
    f32 sin, cos;
    nw4r::math::SinCosIdx(&sin, &cos, mTimer * 50);
    f32 speed = 0.5f;
    mSpeed.x = sin * speed;
    mSpeed.z = cos * speed;
    if (!limit(mSpeed.y, 0.0f) && mSpeed.y > -gravity) {
      mSpeed.y = -gravity;
    }
  }
}

// mtx is the matrix of the hand that holds the object.
// Moves a point along one axis of a matrix
inline void addColumn(EGG::Vector3f& pos, f32 distance, const EGG::Matrix34f& mtx, int column) {
  f32 x, y, z;
  z = mtx.mtx[2][column];
  y = mtx.mtx[1][column];
  x = mtx.mtx[0][column];
  pos.set(pos.x + distance * x, pos.y + distance * y, pos.z + distance * z);
}

void ItemObj::calcHandPos(const EGG::Matrix34f& mtx) {
  mHeldPos.x = mtx.mtx[0][3];
  mHeldPos.y = mtx.mtx[1][3];
  mHeldPos.z = mtx.mtx[2][3];
  addColumn(mHeldPos, mRadius, mtx, 0);
  f32 radius = mRadius;
  addColumn(mHeldPos, 1.3f * -radius, mtx, 2);
}

s32 ItemObj::getSpawnTimer() {
  s32 delay = fn_1_2C2A28(hasFlag78(FLAG78_TOUCHES_GROUND));
  return mTimer - delay + 2;
}

// The model leaves the hand and gets closer to the object frame by frame.
inline void ItemObj::moveFromHandNow(const EGG::Vector3f& lastPos, bool isThrown, s32 timer) {
  EGG::Vector3f dir;
  VEC3Sub(&dir, &mPos, &lastPos);
  VEC3Add(&mHeldPos, &mHeldPos, &dir);
  removeParallel(mSpeed, mUp, dir);
  normalize(dir);
  EGG::Vector3f up, along, offset;
  VEC3Sub(&offset, mCurPos, &mHeldPos);
  split(offset, mUp, up, offset);
  split(offset, dir, along, offset);
  VEC3Add(&mHeldPos, &mHeldPos, &along);
  f32 rate = clamp(remap(timer, 0.0f, 9.0f, 0.2f, 1.0f), 0.2f, 1.0f);
  addScaled(mHeldPos, up, rate);
  mHeldPos.x += offset.x * (isThrown ? 0.07f : 0.11f);
  mHeldPos.y += offset.y * (isThrown ? 0.07f : 0.11f);
  mHeldPos.z += offset.z * (isThrown ? 0.07f : 0.11f);
  if (timer >= 44) {
    stopFollowingHand();
  }
}
inline void ItemObj::moveFromHand(const EGG::Vector3f& lastPos, bool isThrown, s32 timer) {
  moveFromHandNow(lastPos, isThrown, timer);
}

inline s32 ItemObj::toSpawnTimer(s32 age) const {
  return age - fn_1_2C2A28(hasFlag78(FLAG78_TOUCHES_GROUND)) + 2;
}

inline f32 clampTop(f32 x, f32 high) { return x > high ? high : x; }

void ItemObj::calcFollowHand() {
  Driver* driver = DriverManager::spInstance->getDriver(getThrowerIdx());
  bool isThrown = this->isThrown();
  s32 age = mTimer;
  s32 timer = toSpawnTimer(age);
  if (timer < 0) {
    // Still in the hand
    f32 rate = age / 3.0f;
    startThrown(clampTop(rate, 1.0f));
    if (isThrown) {
      fn_1_2C1368(driver, true, &mPos, &mLastPos, getMaxScale() * getBigRadius());
    } else {
      VEC3Add(&mPos, &mPos,
              &ItemManager::spInstance->mPlayers[mPlayerIdx].mPosDelta);
    }
    mHeldPos = mPos;
  } else {
    if (!isThrown && timer == 0) {
      fn_1_2C1368(driver, false, &mPos, &mLastPos, getMaxScale() * getBigRadius());
    }
    if (mUpdate) {
      (this->*mUpdate)();
    }
    moveFromHand(mLastPos, isThrown, timer);
  }
}

void ItemObj::calcHeldPos(const EGG::Vector3f* lastPos) {
  bool isThrown = this->isThrown();
  s32 timer = getSpawnTimer();
  moveFromHand(lastPos ? *lastPos : mLastPos, isThrown, timer);
}

void ItemObj::startThrown(f32 arg) {
  mScaleFactor = getParam()._44;
  mScaleFactor *= lerp(0.5f, 1.0f, arg);
  applyScale(mScaleFactor);
}

bool ItemObj::breakIfFacing(const EGG::Vector3f& dir) {
  if ((mFlags78 & FLAG78_SLIDES) &&
      VEC3Dot(&dir, &mSlideDir) < 0.0f &&
      !(mFlags74 & FLAG74_HIT_WALL)) {
    breakByObject(true);
    return true;
  }
  return false;
}

f32 ItemObj::getClipRadius() const {
  f32 scale = getParam()._34;
  return mRadius * scale;
}

void ItemObj::playCourseSound(u32 soundId) {
  if (soundId) {
    RaceAmbience::spInstance->playSound(soundId);
  }
}

void ItemObj::startSound(u32 soundId, f32 volume) {
  if (soundId) {
    mSound->startSoundLimited(soundId, volume);
  }
}

void ItemObj::holdSound(u32 soundId, f32 volume) {
  if (soundId) {
    mSound->holdSoundLimited(soundId);
  }
}

void ItemObj::startNewSound(u32 soundId, f32 volume) {
  if (soundId) {
    mSound->startNewSoundLimited(soundId, volume);
  }
}

void ItemObj::flyAway(const EGG::Vector3f& pos, const EGG::Vector3f& speed, const EGG::Vector3f& dir,
                      bool arg) {
  ((ItemObjBreak*)this)->ItemObjBreak::flyAway(pos, speed, dir, arg);
}

void ItemObj::useSpawnPos() { mCurPos = &mSpawnPos; }

void ItemObj::leaveSpawnPos() {
  if (mCurPos == &mSpawnPos) {
    mPos = mSpawnPos;
    mCurPos = &mPos;
  }
}

// Turns the object without tilting it. Shells look the other way.
void ItemObj::setAxes(const EGG::Vector3f& front) {
  mAxes.mFront = front;
  mAxes.mUp.set(0.0f, 1.0f, 0.0f);
  if (!isShell()) {
    VEC3Scale(&mAxes.mFront, &mAxes.mFront, -1.0f);
  }
  bool isFlat = isLess(mAxes.mFront.y * mAxes.mFront.y, 0.999f * 0.999f);
  if (isFlat) {
    mAxes.mFront.y = 0.0f;
    normalize(mAxes.mFront);
    PSVECCrossProduct((const Vec*)&mAxes.mUp, (const Vec*)&mAxes.mFront, (Vec*)&mAxes.mSide);
  } else {
    mAxes.mFront.set(0.0f, 0.0f, 1.0f);
    mAxes.mSide.set(1.0f, 0.0f, 0.0f);
  }
}

void ItemObj::startRiding() {
  mGround.drivable()->setDistanceCalcBit();
  mFlags78 |= FLAG78_10;
}

void ItemObj::startRiding(const EGG::Vector3f& pos) {
  mGround.drivable()->calcDistance(pos);
  mFlags78 |= FLAG78_10;
}

void ItemObj::stopRiding() {
  fn_1_2AD504(mGround.drivable());
  mFlags78 &= ~FLAG78_10;
}

void ItemObj::releaseFromTrail() {
  s32 type = 0;
  if (mFlags78 & 0x10000000) {
    type = 1;
  } else if (mFlags78 & 0x20000000) {
    type = 2;
  }
  ItemManager::spInstance->mPlayers[mPlayerIdx].mObj.removeUntil(this, type);
}

// Tells the other consoles about the object.
void ItemObj::sendSpawn() {
  if (mFlags78 & (FLAG78_BREAK_DRAGGED | FLAG78_DISAPPEAR_DRAGGED | FLAG78_EXPLODE_DRAGGED)) {
    void* packet = (void*)ItemNet::packHitDragged(nullptr, this, true);
    ItemNet::packHitDragged(packet, this, false);
    mFlags7c |= FLAG7C_SENT;
    ItemNet::startDragged(this);
    if (mFlags78 & FLAG78_BREAK_DRAGGED) {
      breakDragged();
    }
    if (mFlags78 & FLAG78_DISAPPEAR_DRAGGED) {
      disappearDragged();
    }
    if (mFlags78 & FLAG78_EXPLODE_DRAGGED) {
      explodeDragged();
    }
  } else if (mFlags78 & FLAG78_WAS_DROPPED) {
    packThrow((void*)packThrow(nullptr, this, true), this, false);
    mFlags7c |= FLAG7C_SENT;
    vf_34();
  } else {
    ItemObjPacketFunc packetFunc = ItemObjParamTable::sParams[mObjId].mPacket;
    void* packet = (void*)packetFunc(nullptr, this, true);
    fn_1_2C2A28((mFlags78 & FLAG78_THROWN) != 0);
    packetFunc(packet, this, false);
    mFlags7c |= FLAG7C_SENT;
    vf_30();
  }
  mFlags7c |= FLAG7C_REMOTE;
}

// For objects that are thrown or dropped
u32 ItemObj::packThrow(void* packet, ItemObj* obj, bool send) {
  u8* end = ItemNet::packObj((u8*)packet, obj, send);
  if (obj && send) {
    ItemObjId objId = obj->mObjId;
    ItemEvent* (*sendEvent)(ItemObjId) = ItemNet::sendThrow;
    if (obj->mFlags78 & FLAG78_WAS_DROPPED) {
      sendEvent = ItemNet::sendDrop;
    }
    return (u32)sendEvent(objId);
  }
  return (u32)end;
}

bool ItemObj::isSameTeam(u32 playerIdx) const {
  bool ret = RaceGlobals::isTeamMode;
  if (RaceGlobals::isTeamMode) {
    ret = !(mFlags78 & FLAG78_WAS_DROPPED);
  }
  if (ret) {
    System::RaceConfig* config = System::RaceConfig::spInstance;
    u32 owner = !(mFlags78 & FLAG78_WAS_DROPPED) ? mPlayerIdx : 12;
    s32 team = config->mRaceScenario.mPlayers[owner].mTeam;
    if (team == 2) {
      ret = false;
    } else if (config->mRaceScenario.mPlayers[playerIdx].mTeam == 2) {
      ret = false;
    } else {
      ret = team == config->mRaceScenario.mPlayers[playerIdx].mTeam;
    }
  }
  return ret;
}

void ItemObj::setMtx(const EGG::Matrix34f& mtx) {
  mFlags78 &= ~FLAG78_USES_QUAT;
  mAxes.setMtx(mtx);
}

const char* ItemObj::getPosText() const {
  const EGG::Vector3f* pos = &getModelPos();
  return lim_sprintf("%s = (%.1f, %.1f, %.1f)",
                     pos == &mPos        ? "pos "
                     : pos == &mSpawnPos ? "posD"
                     : pos == &mHeldPos  ? "posS"
                                         : "????",
                     pos->x, pos->y, pos->z);
}

const char* ItemObj::getCourseText() const {
  return lim_sprintf("%d, %d, %d #%d", (s32)mPos.x, (s32)mPos.y, (s32)mPos.z,
                     System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId);
}

bool ItemObj::canHitOwner() const {
  if (mFlags78 & FLAG78_WAS_DROPPED) {
    return false;
  }
  if (isShell()) {
    bool ret = false;
    if ((mFlags78 & FLAG78_1) || mTimer < 120) {
      ret = true;
    }
    return ret;
  }
  return !(mFlags78 & FLAG78_ON_GROUND) && !(mFlags78 & FLAG78_4);
}

void ItemObj::initDummy() {
  mFlags74 = 0;
  mFlags78 = 0;
  mFlags7c = 0;
  mEntity = nullptr;
  mFlags7c |= FLAG7C_DUMMY;
  mSpeed.set(0.0f, 0.0f, 0.0f);
}

// Which of the rows applies depends on what a held or thrown object ran into.
inline bool isExplosion(ItemObjId objId) {
  bool ret = true;
  if (objId != OBJ_BOMB && objId != OBJ_KOURA_TOGEZO) {
    ret = false;
  }
  return ret;
}

void ItemObj::hitObjs(const EGG::Vector3f& pos, ItemObjId objId, f32 radius) {
  mObjId = objId;
  mPos = pos;
  mRadius = radius;
  BoxColManager::spInstance->initIterators(pos, radius, 0xe);
  ItemObj* obj;
  while ((obj = (ItemObj*)BoxColManager::spInstance->nextItem()) != nullptr) {
    f32 reach = mRadius + obj->mRadius;
    if (isLess(PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&obj->mPos), reach * reach)) {
      ItemObjId id = mObjId;
      s32 reaction = isExplosion(id) ? HIT_REACTION_BREAK : sHitReactions[obj->mObjId][id];
      obj->onHit(reaction, mPos, mSpeed);
    }
  }
  MapObjManager::spInstance->checkItemCollision(this, mPos, mRadius);
}

void ItemObj::onHitByPlayer(u8 playerIdx) {
  mHitByPlayerIdx = playerIdx;
  mFlags7c |= FLAG7C_HIT_BY_PLAYER;
}

void ItemObj::onKartCollision(Kart::KartObjectProxy* kart, bool isStar) {
  if (getParam().mBreakOnCollision && !isStar) {
    if (getParam()._59) {
      const Kart::KartMove* move = kart->kartMove();
      const EGG::Vector3f* speed = playerPointers_getSpeed(kart);
      ((ItemObjBreak*)this)->flyAway(kart->getPos(), *speed, move->intVelDir(), true);
      ((ItemObjBreak*)this)->ItemObjBreak::breakByPlayer(true, kart->getPlayerIdx());
      fn_1_801BC(kart);
    } else {
      explode(true);
    }
  }
}

bool ItemObj::isHit(const EGG::Vector3f& pos, f32 radius) const {
  bool ret = false;
  if (!(mFlags7c & 4)) {
    f32 reach = radius + mRadius;
    if (isLess(PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&pos), reach * reach)) {
      ret = true;
    }
  }
  return ret;
}

// The functions below only pass the call on to the file that has the code.
void ItemObj::updateDisappear() { ((ItemObjBreak*)this)->ItemObjDisappear::updateDisappear(); }
void ItemObj::updateBreak() { ((ItemObjBreak*)this)->ItemObjBreak::updateBreak(); }
void ItemObj::updateSpread() { ((ItemObjThrow*)this)->ItemObjSpread::updateSpread(); }
void ItemObj::updateDrop() { ((ItemObjThrow*)this)->ItemObjDrop::updateDrop(); }
void ItemObj::updateKouraGreen() { ((ItemObjKouraGreen*)this)->update(); }
void ItemObj::updateKouraRed() { ((ItemObjKouraRed*)this)->update(); }
void ItemObj::updateKouraTogezo() { ((ItemObjKouraTogezo*)this)->update(); }
void ItemObj::updateBanana() { ((ItemObjBanana*)this)->update(); }
void ItemObj::updateBomb() { ((ItemObjBomb*)this)->update(); }
void ItemObj::updateFib() { ((ItemObjFib*)this)->update(); }
void ItemObj::updateKumo() { ((ItemObjKumo*)this)->update(); }
// Calls itself forever. Nothing uses it.
void ItemObj::updateNothing() { updateNothing(); }
void ItemObj::updateExplode() { ((ItemObjBreak*)this)->ItemObjDisappear::updateExplode(); }
void ItemObj::onHitWallBreak(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjBreak*)this)->onHitWallBreak();
}
void ItemObj::onHitWallSpread(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjThrow*)this)->ItemObjSpread::onHitWallSpread(pos, dir);
}
void ItemObj::onHitWallDrop(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjThrow*)this)->ItemObjDrop::onHitWallDrop(pos, dir);
}
void ItemObj::onHitWallSlide(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjKouraGreen*)this)->ItemObjSlide::onHitWallSlide(pos, dir);
}
void ItemObj::onHitWallThrow(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjThrow*)this)->ItemObjThrow::onHitWallThrow(pos, dir);
}
void ItemObj::onHitWallKouraRed(const EGG::Vector3f& pos, const EGG::Vector3f& dir) {
  ((ItemObjKouraRed*)this)->onHitWallKouraRed(pos, dir);
}
void ItemObj::breakSelf(bool sendEvent) { ((ItemObjBreak*)this)->ItemObjBreak::breakSelf(sendEvent); }
void ItemObj::startSpread() { ((ItemObjThrow*)this)->ItemObjSpread::startSpread(); }
void ItemObj::drop(s32 arg, const EGG::Vector3f& pos, const EGG::Vector3f& speed,
                   const EGG::Vector3f& dir) {
  ((ItemObjThrow*)this)->startDrop(arg, pos, speed, dir);
}
void ItemObj::breakByObject(bool sendEvent) { ((ItemObjBreak*)this)->ItemObjBreak::breakByObject(sendEvent); }
void ItemObj::breakByPlayer(bool sendEvent, u8 playerIdx) {
  ((ItemObjBreak*)this)->ItemObjBreak::breakByPlayer(sendEvent, playerIdx);
}
void ItemObj::disappear(bool sendEvent) { ((ItemObjBreak*)this)->ItemObjDisappear::disappear(sendEvent); }
void ItemObj::explode(bool sendEvent) { ((ItemObjBreak*)this)->ItemObjDisappear::explode(sendEvent); }
void ItemObj::breakDragged() { ((ItemObjBreak*)this)->ItemObjBreak::breakDragged(); }
void ItemObj::disappearDragged() { ((ItemObjBreak*)this)->ItemObjDisappear::disappearDragged(); }
void ItemObj::explodeDragged() { ((ItemObjBreak*)this)->ItemObjDisappear::explodeDragged(); }

// A race-wide flag gives bananas a fixed brightness. What sets it is not known yet.
bool ItemObj::usesTeamBanana() {
  bool ret = false;
  if (mObjId == OBJ_BANANA && lbl_1_bss_61F4) {
    ret = true;
  }
  return ret;
}

// The speed that slideAway gives to an object
extern const f32 slideSpeed = 13.0f;

} // namespace Item
