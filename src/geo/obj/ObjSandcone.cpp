#include "geo/obj/SphereTest.hpp"
#include <egg/math/eggVector.hpp>
#include <egg/math/eggMatrix.hpp>
#include "geo/ObjExternKcl.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

using EGG::Vector3f;
using EGG::Matrix34f;

extern "C" {
extern const Vector3f RKSystem_ey;
extern const Vector3f VEC_INFINITY;
Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const Matrix34f&, int);
}

struct AlignedMatrix34 : Matrix34f {
  inline AlignedMatrix34(const Matrix34f& o) {
    for (int i = 0; i < 12; i++) {
      float value = ((const float*)o.mtx)[i];
      ((float*)mtx)[i] = value;
    }
  }
  inline void getTranslation(Vector3f& v) const {
    float z, y, x;
    x = mtx[0][3];
    y = mtx[1][3];
    z = mtx[2][3];
    v.x = x;
    v.y = y;
    v.z = z;
  }
} __attribute__((aligned(8)));

class ObjSandcone : public GeoObj::ObjExternKcl, public StatePtmfTrigger<ObjSandcone> {
public:
  explicit ObjSandcone(const System::MapdataGeoObj& gobj);
  ~ObjSandcone() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return 1; }
  s32 vf11c(Field::DrivableColInfo*) override { return -1; }
  void loadAnimations() override {
    const char* names[] = {"water"};
    AnmType types[1];
    {
      AnmType values[] = {ANM_TYPE_TEX_SRT};
      types[0] = values[0];
    }
    linkAnimations(names, types, 1, 0);
  }
  virtual bool vf15c() { return true; }

  const Matrix34f& getTransformAt(u32 timeOffset) override;
  void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const Vector3f& otherPos) override;
  void updateOtherEntityPos(Field::DrivableColInfo* colInfo, Vector3f& otherPos) override;
  bool checkSphereFullPushImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask,
                               Field::ColInfo* colInfo, u32* typeMaskOut, u32 timeOffset) override;
  bool checkSphereCachedFullPushImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask,
                                     Field::ColInfo* colInfo, u32* typeMaskOut, u32 timeOffset) override;

  void enterIdle();
  void calcIdle();
  void enterRise();
  void calcRise();
  void checkRiseTrigger();

  void copyMatrix(Matrix34f& dst, const Matrix34f& src) {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 4; j++) {
        dst(i, j) = src(i, j);
      }
    }
  }

  void moveUp(const Vector3f& rise) {
    const Vector3f& sum = Vec3_add(getColumn__5FieldFRCQ23EGG9Matrix34fi(mInitial, 3), rise);
    mCurrent(0, 3) = sum.x;
    mCurrent(1, 3) = sum.y;
    mCurrent(2, 3) = sum.z;
  }

  static StatePtmfTrigger<ObjSandcone>::Entry sStates[2];
  static u8 sCount;
  static EGG::Effect* sEffect;

  EGG::EffectCreator* mEffect; // 0x124
  f32 mRise;                   // 0x128
  f32 mHeight;                 // 0x12c
  u16 mStart;                  // 0x130
  u8 mIndex;                   // 0x132
  u16 mDuration;               // 0x134
  Matrix34f mInitial;          // 0x138
  Matrix34f mCurrent;          // 0x168
  Vector3f mSandVelocity;      // 0x198
  u8 mFinished;                // 0x1a4
};

static_assert(sizeof(ObjSandcone) == 0x1a8);

StatePtmfTrigger<ObjSandcone>::Entry ObjSandcone::sStates[2] = {
    {0, &ObjSandcone::enterIdle, &ObjSandcone::calcIdle},
    {1, &ObjSandcone::enterRise, &ObjSandcone::calcRise},
};

u8 ObjSandcone::sCount;
EGG::Effect* ObjSandcone::sEffect;

static const f32 sAnimSpeed[] = {1.0f};

ObjSandcone::ObjSandcone(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj, "\x82\xe0\x82\xc1\x82\xb1\x82\xe8\x8d\xbb\x8b\x75") {
  mRise = (f32)gobj.getSetting(0) / 100.0f;
  mHeight = gobj.getSetting(1);
  mStart = gobj.getSetting(2);
  mSubject = this;
  mEntries = sStates;
  mStateCount = 2;
  mIds = new u16[2];
  for (u16 i = 0; i < 2; i++) mIds[i] = 0xffff;
  for (u16 i = 0; i < 2; i++) mIds[sStates[i].id] = i;
  mIndex = sCount;
  sCount++;
  if (!sEffect) {
    sEffect = new EGG::Effect("rk_dc_sandcone", 0);
  } else {
    mEffect = new EGG::EffectCreator(sEffect);
  }
  mInitial.makeRT(getRotation(), mPosition);
}

ObjSandcone::~ObjSandcone() {
  if (sEffect) {
    delete sEffect;
    sEffect = nullptr;
  }
  sCount = 0;
}

void ObjSandcone::onStart() {
  mNextState = 0;
  mDuration = (int)(mHeight / mRise);
  copyMatrix(mCurrent, mInitial);
  mModel->mAnmDirector->play(0, 0.0f, sAnimSpeed[0]);
  if (mIndex == 0) sEffect->create();
  else mEffect->create();
  linkSound(0);
  mFinished = 0;
}

void ObjSandcone::update() {
  const Matrix34f& matrix = getTransformAt(0);
  setTransformAndPosition(matrix);
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount < 2) {
    bool hidden = isHiddenOnAllScreens(this);
    Vector3f offset = Vec3_scale(Vec3_scale(RKSystem_ey, 600.0f), mScale.y);
    if (mIndex == 0) {
      sEffect->setPos(Vec3_add(mPosition, offset));
      sEffect->calc();
    } else {
      if (!hidden) mEffect->create();
      else mEffect->fade();
      mEffect->setPos(Vec3_add(mPosition, offset));
      mEffect->calc();
    }
  } else if (mIndex == 0) {
    sEffect->fade();
  } else {
    mEffect->fade();
  }
  AlignedMatrix34 next = getTransformAt(1);
  AlignedMatrix34 now = getTransformAt(0);
  Vector3f nextPosition;
  next.getTranslation(nextPosition);
  Vector3f position(now(0, 3), now(1, 3), now(2, 3));
  mSandVelocity = VEC3_sub(position, nextPosition);
  holdSoundLimited(0x2cc, 0.0f);
}

void ObjSandcone::enterIdle() {}
void ObjSandcone::calcIdle() {}
void ObjSandcone::enterRise() {}

void ObjSandcone::calcRise() {
  if (mRise * (f32)mStateFrames >= mHeight) mNextState = 0;
}

void ObjSandcone::checkRiseTrigger() {
  u32 time = System::RaceManager::spInstance->timer;
  if (time < mStart) return;
  if (time > mStart + mDuration) return;
  if (mCurrentState == 1) return;
  mNextState = 1;
}

const Matrix34f& ObjSandcone::getTransformAt(u32 timeOffset) {
  copyMatrix(mCurrent, mInitial);
  int diff = System::RaceManager::spInstance->timer - timeOffset;
  if (diff > (int)(mStart + mDuration)) {
    Vector3f rise = Vec3_fromScale(RKSystem_ey, (f32)(u32)mDuration * mRise);
    moveUp(rise);
    mFinished = 1;
  } else if (diff > (int)mStart) {
    f32 frames = diff - mStart;
    Vector3f rise = Vec3_fromScale(RKSystem_ey, frames * mRise);
    moveUp(rise);
  }
  return mCurrent;
}

void ObjSandcone::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const Vector3f& otherPos) {
  colInfo->distance.x = otherPos.x;
  colInfo->distance.y = otherPos.y;
  colInfo->distance.z = otherPos.z;
  colInfo->flags |= 0x20;
}

void ObjSandcone::updateOtherEntityPos(Field::DrivableColInfo* colInfo, Vector3f& otherPos) {
  if (colInfo->getHitTime() != 0) return;
  otherPos.x = colInfo->distance.x;
  otherPos.y = colInfo->distance.y;
  otherPos.z = colInfo->distance.z;
  otherPos.x += mSandVelocity.x;
  otherPos.y += mSandVelocity.y;
  otherPos.z += mSandVelocity.z;
  colInfo->distance.x = otherPos.x;
  colInfo->distance.y = otherPos.y;
  colInfo->distance.z = otherPos.z;
}

bool ObjSandcone::checkSphereFullPushImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 accepted,
                                          Field::ColInfo* info, u32* ret, u32 timeOffset) {
  Field::DrivableColInfo* fobj = info->drivableColInfo;
  updateCollisionMatrix(timeOffset);
  updateCollisionScale(timeOffset);
  if (fobj != nullptr) {
    if (fobj->isDrivable(this)) {
      u32 hi = fobj->getHitTime();
      if ((hi & 0x8000) == 0) {
        return false;
      }
      if ((u8)hi == (u8)(System::RaceManager::spInstance->timer - timeOffset)) {
        if (mColMgr->checkSphereFullPush(pos, VEC_INFINITY, accepted, info, ret, radius)) {
          fobj->flags |= 2;
          return true;
        }
      }
      if (mFinished != 0) {
        fobj->flags |= 8;
      }
      return false;
    }
    if (!fobj->hasDrivable()) {
      if (mColMgr->checkSphereFullPush(pos, prevPos, accepted, info, ret, radius)) {
        if (*ret & 0x20e80fff) {
          if (*ret != 0) {
            Field::findClosestCollisionEntry(ret, (u32)-1);
          }
          fobj->set(this, 0, Field::closestCollisionEntry->dist);
        }
        return true;
      }
      if (*ret & 0x20e80fff) {
        u16 arg = (u16)((u8)(System::RaceManager::spInstance->timer - timeOffset) + 0x8000);
        if (*ret & 0x20e80fff) {
          Field::findClosestCollisionEntry(ret, 0x20e80fff);
        }
        fobj->set(this, arg, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    if (mColMgr->checkSphereFullPush(pos, prevPos, accepted, info, ret, radius)) {
      fobj->flags |= 2;
      return true;
    }
  }
  return mColMgr->checkSphereFullPush(pos, prevPos, accepted, info, ret, radius);
}

bool ObjSandcone::checkSphereCachedFullPushImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 accepted,
                                                Field::ColInfo* info, u32* ret, u32 timeOffset) {
  updateCollisionMatrix(timeOffset);
  updateCollisionScale(timeOffset);
  return mColMgr->checkSphereCachedFullPush(pos, prevPos, accepted, info, ret, radius);
}
