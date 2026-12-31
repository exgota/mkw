// Boos that appear in front of the players in a haunted part of the course, a group for each screen.
#pragma legacy_struct_alignment off
#include <egg/core/eggBuffer.hpp>
#include <egg/math/eggMath.hpp>

#include "camera/CameraManager.hpp"
#include "field/CourseModel.hpp"
#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "system/GameScreen.hpp"
#include "util/Random.hpp"

namespace nw4r {
namespace g3d {
struct ResTexSrtData;
class ResTexSrt : public ResCommon<ResTexSrtData> {
public:
  explicit ResTexSrt(void* data) : ResCommon<ResTexSrtData>(data) {}

  bool GetEffectMtx(u32 id, math::MTX34* mtx) const;
  bool SetEffectMtx(u32 id, const math::MTX34* mtx);
};
} // namespace g3d
} // namespace nw4r

extern "C" {
extern const EGG::Vector3f RKSystem_ey;
nw4r::g3d::ResTexSrt GetResTexSrtEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(nw4r::g3d::ScnMdl::CopiedMatAccess* self);
EGG::Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const EGG::Matrix34f& mtx, s32 column);
s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* kart); // the screen that follows it
}

/// A single Boo. It appears next to the camera, sways for a few seconds and fades out again.
class BTeresa : public ObjectCollidable {
public:
  enum State { STATE_FADE_IN, STATE_SHOWN, STATE_FADE_OUT, STATE_HIDDEN };

  BTeresa(const System::MapdataGeoObj& gobj, Kart::KartObjectProxy* kart, s32 screen, s32 variant);
  virtual ~BTeresa();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const;
  virtual void loadModels();

  void calcNothing();
  void calcFadeIn();
  void calcShown();
  void calcFadeOut();
  void move() NEVER_INLINE;
  void appear() NEVER_INLINE;
  void show();
  void fadeOut();
  void hide();
  EGG::Vector3f calcAxes(const EGG::Matrix34f& pose);
  EGG::Vector3f setAxes(const EGG::Matrix34f& pose);
  EGG::Vector3f calcPosition() const {
    return Vec3_add(Vec3_add(lbl_1_bss_4188.getScreen(mScreen)->mCamera->getPosition(), mOffset), mSway);
  }
  void chooseOffsets();
  void setOffsets();
  const char* getVariantName() const;

  static const s32 MIN_HEIGHT;

  s32 mState;                   // 0xb0
  s32 mVariant;                 // 0xb4
  Kart::KartObjectProxy* mKart; // 0xb8
  s32 mCameraIdx;               // 0xbc
  s32 mScreen;                  // 0xc0
  EGG::Vector3f mOffset;        // 0xc4, from the camera
  EGG::Vector3f mRight;         // 0xd0
  EGG::Vector3f mForward;       // 0xdc
  u8 _e8[4];
  EGG::Vector3f mAmplitude;     // 0xec
  EGG::Vector3f _f8;
  EGG::Vector3f mSway;          // 0x104
  f32 mSwayAngle;               // 0x110
  f32 mAlphaAngle;              // 0x114
  f32 mAlphaSpeed;              // 0x118
  s32 mDuration;                // 0x11c
  u8 mAlpha;                    // 0x120
};
static_assert(sizeof(BTeresa) == 0x124);

/// The Boos on one screen.
class BTeresaGroup : public ObjectCollidable {
public:
  BTeresaGroup(const System::MapdataGeoObj& gobj, s32 screen, s32 playerId);
  virtual ~BTeresaGroup();
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels() {}
  virtual void loadAnimations() {}
  virtual void loadCollision() {}
  virtual void loadClipInfo() {}

  void resetTimer();

  EGG::TBuffer<BTeresa*> mBoos; // 0xb0
  s32 mPlayerId;                // 0xbc
  s32 mScreen;                  // 0xc0
  s32 mNextIdx;                 // 0xc4
  s32 mTimer;                   // 0xc8
  Kart::KartObjectProxy* mKart; // 0xcc
};
static_assert(sizeof(BTeresaGroup) == 0xd0);

class ObjBTeresa : public ObjectCollidable {
public:
  explicit ObjBTeresa(const System::MapdataGeoObj& gobj);
  virtual ~ObjBTeresa();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels() {}
  virtual void loadAnimations() {}
  virtual void loadCollision() {}
  virtual void loadClipInfo() {}
  virtual void update() {}
  virtual void onStart() {}

  EGG::TBuffer<BTeresaGroup*> mGroups; // 0xb0
  s32 mGroupCount;                     // 0xbc
};
static_assert(sizeof(ObjBTeresa) == 0xc0);

static s32 sBooCount = 6;
static s32 sInterval = 30; // frames from one Boo to the next
static s32 sMinDuration = 180;
static s32 sMaxDuration = 420;
static f32 sMinOffsetX = -1000.0f;
static f32 sMaxOffsetX = 1000.0f;
static f32 sMinOffsetY = 0.0f;
static f32 sMaxOffsetY = 250.0f;
static f32 sMinOffsetZ = 1500.0f;
static f32 sMaxOffsetZ = 3000.0f;
static f32 sMinAmplitudeX = -1500.0f;
static f32 sMaxAmplitudeX = 1500.0f;
static f32 sMinAmplitudeY = -500.0f;
static f32 sMaxAmplitudeY = 500.0f;
static f32 sMinAmplitudeZ = -1000.0f;
static f32 sMaxAmplitudeZ = 1000.0f;
static f32 sSwaySpeed = 1.0f;
static s32 sFadeInStep = 5;
static s32 sFadeOutStep = 5;
static f32 sMinAlphaSpeed = 1.0f;
static f32 sMaxAlphaSpeed = 3.0f;

/// Lets the texture, and so the Boo, look the other way.
inline void flipFirstColumn(EGG::Matrix34f& mtx) {
  EGG::Vector3f column = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0);
  EGG::Vector3f flipped = Vec3_scale(column, -1.0f);
  mtx(0, 0) = flipped.x;
  mtx(1, 0) = flipped.y;
  mtx(2, 0) = flipped.z;
}

inline void mirror(EGG::Matrix34f& mtx) { flipFirstColumn(mtx); }

inline Util::Random* getRandom() { return System::RaceManager::spInstance->random2; }
inline f32 getRandomBetween(const f32& min, const f32& max) { return min + getRandom()->nextF32(max - min); }
inline s32 getRandomBetween(const s32& min, const s32& max) { return min + getRandom()->nextU32(max - min); }
inline f32 toRadians(f32 degrees) {
  degrees *= 0.017453292f;
  return degrees;
}

BTeresa::BTeresa(const System::MapdataGeoObj& gobj, Kart::KartObjectProxy* kart, s32 screen, s32 variant)
    : ObjectCollidable(gobj, "BTeresa"), mVariant(variant), mKart(kart), mCameraIdx(KartObjectProxy_getScreenIdx(kart)),
      mScreen(screen) {}

BTeresa::~BTeresa() {}

void BTeresa::loadModels() {
  ModelDirector::bindResFile(mResFile, 1, "b_teresa.brres", Field::CourseModel::spInstance->getCourseRes());
  mModel = new ModelDirector(6, ModelDirector::FLAG_SCREEN_SPECIFIC);
  mModel->loadWithOption(getSubFileName(), mResFile, 0x107, nullptr);
  loadSound();
}

inline const char* BTeresa::getVariantName() const {
  switch (mVariant) {
  case 0:
    return "b_teresa";
  case 1:
    return "b_teresa2";
  case 2:
    return "b_teresa3";
  default:
    return Object::getSubFileName();
  }
}

const char* BTeresa::getSubFileName() const { return getVariantName(); }

void BTeresa::onStart() {
  mModel->enableScreen(mScreen);
  mModel->prepareAllAnimations();
  mAlpha = 0;
  mModel->setCurrentKColorAlpha(GX_KCOLOR3, 0);
  mState = STATE_HIDDEN;
  mSwayAngle = 0.0f;
  linkSound(0);
}

const s32 BTeresa::MIN_HEIGHT = 3000;

void BTeresa::calcNothing() {}

void BTeresa::update() {
  switch (mState) {
  case STATE_FADE_IN:
    calcFadeIn();
    break;
  case STATE_SHOWN:
    calcShown();
    break;
  case STATE_FADE_OUT:
    calcFadeOut();
    break;
  case STATE_HIDDEN:
    mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
    break;
  }
}

void BTeresa::calcFadeIn() {
  mAlpha += sFadeInStep;
  if (mAlpha > 255 - sFadeInStep) {
    mAlpha = 255;
    show();
  }
  mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
  move();
}

void BTeresa::calcShown() {
  if ((mAlphaAngle += mAlphaSpeed) > 360.0f) {
    mAlphaAngle = 0.0f;
  }
  mAlpha = static_cast<s32>(191.0f + 64.0f * EGG::Mathf::cos(toRadians(mAlphaAngle)));
  mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
  move();
}

void BTeresa::calcFadeOut() {
  mAlpha -= sFadeOutStep;
  if (mAlpha < sFadeInStep) {
    mAlpha = 0;
    hide();
  }
  mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
  move();
}

void BTeresa::move() {
  if ((mSwayAngle += sSwaySpeed) > 360.0f) {
    mSwayAngle = 0.0f;
  }
  mSway = Vec3_scale(mAmplitude, EGG::Mathf::cos(toRadians(mSwayAngle)));
  EGG::Vector3f position = calcPosition();
  s32 minHeight = MIN_HEIGHT;
  if (position.y < minHeight) {
    position.y = minHeight;
  }
  setPosition(position);
  if (--mDuration == 0) {
    fadeOut();
  }
}

/// Takes the directions from the kart. Returns where the camera is.
inline EGG::Vector3f BTeresa::calcAxes(const EGG::Matrix34f& pose) {
  EGG::Vector3f right = getColumn__5FieldFRCQ23EGG9Matrix34fi(pose, 0);
  mRight = right;
  EGG::Vector3f forward = getColumn__5FieldFRCQ23EGG9Matrix34fi(pose, 2);
  mForward = forward;
  mRight.normalise();
  mForward.normalise();
  return lbl_1_bss_4188.getScreen(mScreen)->mCamera->getPosition();
}

inline EGG::Vector3f BTeresa::setAxes(const EGG::Matrix34f& pose) { return calcAxes(pose); }

/// Picks where the Boo appears and how far it sways.
inline void BTeresa::chooseOffsets() {
  EGG::Vector3f x1 = Vec3_scale(mRight, getRandomBetween(sMinOffsetX, sMaxOffsetX));
  EGG::Vector3f y1 = Vec3_scale(RKSystem_ey, getRandomBetween(sMinOffsetY, sMaxOffsetY));
  EGG::Vector3f xy1 = Vec3_add(x1, y1);
  EGG::Vector3f z1 = Vec3_scale(mForward, getRandomBetween(sMinOffsetZ, sMaxOffsetZ));
  EGG::Vector3f sum1 = Vec3_add(xy1, z1);
  mOffset = sum1;

  EGG::Vector3f x2 = Vec3_scale(mRight, getRandomBetween(sMinAmplitudeX, sMaxAmplitudeX));
  EGG::Vector3f y2 = Vec3_scale(RKSystem_ey, getRandomBetween(sMinAmplitudeY, sMaxAmplitudeY));
  EGG::Vector3f xy2 = Vec3_add(x2, y2);
  EGG::Vector3f z2 = Vec3_scale(mForward, getRandomBetween(sMinAmplitudeZ, sMaxAmplitudeZ));
  EGG::Vector3f sum2 = Vec3_add(xy2, z2);
  mAmplitude = sum2;
}

inline void BTeresa::setOffsets() { chooseOffsets(); }

void BTeresa::appear() {
  mState = STATE_FADE_IN;
  mSway.setZero();
  EGG::Matrix34f pose;
  pose = mKart->getPose();
  setAxes(pose);
  setOffsets();
  mDuration = getRandomBetween(sMinDuration, sMaxDuration);
  if (getRandom()->nextU32(2) == 0) {
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
      nw4r::g3d::ScnMdl* model = mModel->mScnMdls[i]->getScnMdl();
      for (u32 j = 0; j < mModel->getResMdl().GetResMatNumEntries(); j++) {
        nw4r::g3d::ScnMdl::CopiedMatAccess access(model, j);
        nw4r::g3d::ResTexSrt texture = GetResTexSrtEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
        EGG::Matrix34f mtx;
        texture.GetEffectMtx(0, &mtx);
        mirror(mtx);
        texture.SetEffectMtx(0, &mtx);
      }
    }
  }
  startSoundLimited(0x263, 0.0f);
}

void BTeresa::show() {
  mAlphaAngle = 0.0f;
  mState = STATE_SHOWN;
  mAlphaSpeed = getRandomBetween(sMinAlphaSpeed, sMaxAlphaSpeed);
}

void BTeresa::fadeOut() { mState = STATE_FADE_OUT; }

void BTeresa::hide() { mState = STATE_HIDDEN; }

BTeresaGroup::BTeresaGroup(const System::MapdataGeoObj& gobj, s32 screen, s32 playerId)
    : ObjectCollidable(gobj, "MapObjBTeresas"), mPlayerId(playerId), mScreen(screen) {
  mKart = Kart::KartObjectManager::spInstance->getObject(playerId);
  mBoos.allocate(sBooCount, 0);
  for (s32 i = 0; i < sBooCount; i++) {
    BTeresa* boo = new BTeresa(gobj, mKart, screen, getRandom()->nextU32(3));
    mBoos(i) = boo;
    mBoos(i)->init();
  }
}

namespace EGG {
template <> void TBuffer<BTeresa*>::errRangeOver() {}
} // namespace EGG

BTeresaGroup::~BTeresaGroup() {}

void BTeresaGroup::onStart() {
  resetTimer();
  mNextIdx = 0;
}

void BTeresaGroup::resetTimer() { mTimer = sInterval; }

void BTeresaGroup::update() {
  const EGG::Vector3f& position = mKart->getPos();
  if (System::CourseMap::instance()->findArea(position, -1, 7) < 0) {
    return;
  }
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode != 0) {
    return;
  }
  if (CameraManager::spInstance->getCameraOnScreen(mScreen)->mFlags & 0x20) {
    return;
  }
  if (--mTimer == 0) {
    resetTimer();
    BTeresa* boo = mBoos(mNextIdx);
    if (boo->mState == BTeresa::STATE_HIDDEN) {
      boo->appear();
    }
    if (++mNextIdx == sBooCount) {
      mNextIdx = 0;
    }
  }
}

ObjBTeresa::ObjBTeresa(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Manager") {
  mGroupCount = System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount;
  mGroups.allocate(mGroupCount, 0);
  s32 screen = 0;
  for (s32 i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
    if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal()) {
      BTeresaGroup* group = new BTeresaGroup(gobj, screen, i);
      mGroups(screen) = group;
      mGroups(screen)->init();
      screen++;
    }
  }
}

namespace EGG {
template <> void TBuffer<BTeresaGroup*>::errRangeOver() {}
} // namespace EGG

ObjBTeresa::~ObjBTeresa() {}
