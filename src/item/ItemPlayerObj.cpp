#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemPlayerObj.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "field/CourseModel.hpp"
#include "geo/BoxColManager.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "net/packets/ITEM.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceGlobals.hpp"

// TODO: rename these once the files they live in are decompiled.
extern "C" {
void setupSingle(Kart::KartObjectProxy*, s32);
const f32* KartObjectProxy_getRotatingItemsParams(Kart::KartObjectProxy*);
void KartObjectProxy_getBodyMatCol1_80590C6C(const Kart::KartObjectProxy*, EGG::Vector3f&);
bool fn_1_2AD3B4(Kart::KartObjectProxy*);
bool fn_1_2AD3D8(Kart::KartObjectProxy*);
void fn_1_2CF2DC(EGG::Vector3f* out, const EGG::Vector3f* v, f32 slope);
extern u32* const lbl_1_rodata_16FAC;
}

namespace Item {

ItemPlayerObj::HoldFunc ItemPlayerObj::sPrepareFuncs[4] = {
    nullptr,
    &ItemPlayerObj::trailPrepare,
    &ItemPlayerObj::tripleTrailPrepare,
    &ItemPlayerObj::spinPrepare,
};

ItemPlayerObj::HoldFunc ItemPlayerObj::sUpdateFuncs[4] = {
    nullptr,
    &ItemPlayerObj::trailUpdate,
    &ItemPlayerObj::tripleTrailUpdate,
    &ItemPlayerObj::spinUpdate,
};

ItemPlayerObj::RemoveFunc ItemPlayerObj::sRemoveFuncs[4] = {
    nullptr,
    &ItemPlayerObj::trailRemove,
    &ItemPlayerObj::tripleTrailRemove,
    &ItemPlayerObj::spinRemove,
};

// Kart state in groups of flags, each with the ones before it. The names are guesses.
inline bool testHit(Kart::KartState* state) {
  bool ret = true;
  if ((state->field(1) & 0x102) == 0 && (state->field(2) & 0x20c6000) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isHit(Kart::KartState* state) { return testHit(state); }

inline bool testRespawning(Kart::KartState* state) {
  bool ret = true;
  if (!isHit(state) && (state->field(0) & 0x10) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isRespawning(Kart::KartState* state) { return testRespawning(state); }

inline bool testStopped(Kart::KartState* state) {
  bool ret = true;
  if (!isRespawning(state) && (state->field(4) & 0x80) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isStopped(Kart::KartState* state) { return testStopped(state); }

inline bool testStunned(Kart::KartState* state) {
  bool ret = true;
  if (!isStopped(state) && (state->field(1) & 0x80000019) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isStunned(Kart::KartState* state) { return testStunned(state); }

inline bool testOutOfControl(Kart::KartState* state) {
  bool ret = true;
  if (!isStunned(state) && (state->field(2) & 0xa008000) == 0) {
    ret = false;
  }
  return ret;
}

inline bool isOutOfControl(Kart::KartState* state) { return testOutOfControl(state); }

inline bool areAllSet(u32 flags, u32 mask) { return (flags & mask) == mask; }

inline void lerp(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b, f32 rate,
                 f32 rateY) {
  out.x = lerp(a.x, b.x, rate);
  out.y = lerp(a.y, b.y, rateY);
  out.z = lerp(a.z, b.z, rate);
}

// One step of a height that goes up with a part of the hop and then falls back.
inline f32 calcBounce(f32 height, f32 hop, f32 rate) {
  height += hop;
  return height * rate;
}

inline void negate(EGG::Vector3f& out, const EGG::Vector3f& v) {
  f32 scale = -1.0f;
  VEC3Scale(&out, &v, scale);
}

inline void lerpTo(EGG::Vector3f& v, const EGG::Vector3f& to, f32 rate) {
  VEC3Lerp(&v, &v, &to, rate);
}

inline f32 getSide(f32 a, f32 b) { return -a * b; }
inline u16 minU16(u16 a, u16 b) { return a > b ? b : a; }
inline void getTrans(const EGG::Matrix34f& m, EGG::Vector3f& v) { v.set(m.mtx[0][3], m.mtx[1][3], m.mtx[2][3]); }
inline Kart::KartObjectProxy* getKart(s32 playerIdx) { return (Kart::KartObjectProxy*)Kart::KartObjectManager::spInstance->getObject(playerIdx); }
inline void rot(EGG::Vector3f& v, f32 s) { fn_1_2CF2DC(&v, &v, s); }
inline f32 length(const EGG::Vector3f& v) { return PSVECMag((const Vec*)&v); }
// Move the radius of the item circle toward the radius of the kart plus a margin.
inline void approachRadius(f32& radius, const f32& kartRadius, const f32& scale, f32 margin) {
  radius += 0.2f * ((kartRadius + margin) * scale - radius);
}

inline void setSum(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b, f32 scale) {
  out.x = a.x + b.x * scale;
  out.y = a.y + b.y * scale;
  out.z = a.z + b.z * scale;
}

// Return true if the value was out of range.
inline bool limitLow(f32& x, f32 low) {
  if (x < low) {
    x = low;
    return true;
  }
  return false;
}

inline bool limitHigh(f32& x, f32 high) {
  if (x > high) {
    x = high;
    return true;
  }
  return false;
}

inline void swapFloats(f32& a, f32& b) {
  f32 old = a;
  a = b;
  b = old;
}

inline void limitLength(EGG::Vector3f& v, f32 max) {
  f32 lenSq = VEC3LenSq(&v);
  if (!(lenSq <= max * max)) {
    VEC3Scale(&v, &v, max * FrSqrt(lenSq));
  }
}

// The sound actor of a kart. Its functions take a volume in the same places as those of other race
// actors.
class KartActor : public Audio::ActorBase, public Audio::LinkedRaceActor {
public:
  virtual Audio::Handle* startSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* startNewSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* holdSoundLimited(u32 soundId, f32 volume);
};

inline KartActor* getActor(Kart::KartObjectProxy* kart) { return (KartActor*)kart->kartSnd(); }

ItemPlayerObj::ItemPlayerObj() {
  0.0f; // the file's constants start with an unused zero
  for (s32 i = 0; i < 2; i++) {
    mBounceHistory[i] = new f32[16];
  }
}

void ItemPlayerObj::init(ItemPlayer* player) {
  mPlayer = player;
  mPlayerIdx = player->mPlayerIdx;
  setupSingle(this, mPlayerIdx);
  const f32* params = KartObjectProxy_getRotatingItemsParams(this);
  mCircleRadiusZ = params[1];
  mCircleRadiusX = params[0];
  mCircleRadiusScaled = mCircleRadiusX * (player->mIsBike ? 0.8f : 0.9f);
  mTrailOffsetY = params[2];
  mTrailOffsetZ = params[3];
  reset();
  mTrailedState = 8;
}

void ItemPlayerObj::use(s32 isRemote) {
  s32 itemId = isRemote ? Net::ITEMHandler::spInstance->getTrailedItem(mPlayerIdx)
                        : mPlayer->mInventory.mItem;
  const ItemBehavior* behaviorp = &ItemBehavior::sBehaviors[itemId];
  ItemUseType useType = behaviorp->mUseType;
  if (!(&ItemBehavior::sBehaviors[0])[itemId].mEnabled) {
    mPlayer->mInventory.clear();
    return;
  }
  ItemUseFunc useFunc = behaviorp->mUseFunc;
  HoldFunc prepare = sPrepareFuncs[useType];
  if (useType == USE_TYPE_USE) {
    if (useFunc) {
      useFunc(mPlayer);
    }
    return;
  }
  mObjId = behaviorp->mObjId;
  mCount = isRemote ? Net::ITEMHandler::spInstance->getTrailedItemCount(mPlayerIdx)
                    : mPlayer->mInventory.mCount;
  mHoldType = (HoldType)useType;
  mItemId = (ItemId)itemId;
  _154 = false;
  ItemManager::spInstance->getObjHolder(mObjId)->spawn(mCount, mObjs, mPlayerIdx, mKartPos, true);
  if (isRemote) {
    for (s32 i = 0; i < mCount; i++) {
      mObjs[i]->mFlags7c |= FLAG7C_HELD;
    }
  }
  mWheelieOffset = 0.0f;
  const EGG::Matrix34f& pose = getPose();
  mKartAxes.setMtx(pose);
  getTrans(pose, mKartPos);
  updateParams();
  mPosDelta.set(0.0f, 0.0f, 0.0f);
  if (prepare) {
    (this->*prepare)();
  }
  if (useFunc) {
    useFunc(mPlayer);
  }
  if (!isRemote) {
    mPlayer->mInventory.clear();
    if (_154) {
      mPlayer->mRoulette.forceItem(mItemId);
    }
  }
  attachObjs();
}

void ItemPlayerObj::attachObjs() {
  for (s32 i = 0; i < mCount; i++) {
    mObjs[i]->setKart(this);
    _2c[i].set(0.0f, 0.0f, 0.0f);
  }
  VEC3Scale(&_2c[0], &mKartAxes.mUp, 15.0f * mKartScale.z);
}

void ItemPlayerObj::calcObjs() {
  for (s32 i = 0; i < mCount; i++) {
    mObjs[i]->calcLastPos(*this);
  }
  for (s32 i = mCount - 1; i >= 0; i--) {
    ItemObj* obj = mObjs[i];
    if (!obj->mEntity) {
      if (obj->isGrown() && obj->getSmallRadius()) {
        obj->initBoxCol(true);
        obj->mFlags7c |= 0x400;
      }
    } else if (!mPlayer->mIsRemote) {
      BoxColManager::spInstance->initIterators(obj->mEntity, 0xe);
      obj->calcBoxItems();
      obj->calcBoxObjects();
    }
  }
}

void ItemPlayerObj::scaleObj(ItemObj* obj) { obj->setScale(mKartScale); }

void ItemPlayerObj::scaleObjs() {
  for (s32 i = 0; i < mCount; i++) {
    scaleObj(mObjs[i]);
  }
}

bool ItemPlayerObj::updateParams() {
  Kart::KartMove* move = kartMove();
  if (fn_1_2AD3D8(this)) {
    EGG::Vector3f up;
    KartObjectProxy_getBodyMatCol1_80590C6C(this, up);
    VEC3Lerp(&mKartAxes.mUp, &mKartAxes.mUp, &up, 0.2f);
  } else {
    VEC3Lerp(&mKartAxes.mUp, &mKartAxes.mUp, &move->smoothedUp(), 0.2f);
  }
  getBodyFront(mKartAxes.mFront);
  mKartAxes.fixUpFront();
  mPosDelta = mKartPos;
  mKartPos = getPos();
  const EGG::Matrix34f& pose = getPose();
  if (kartState()->on(Kart::KART_FLAG_WHEELIE)) {
    f32 pz = pose.mtx[1][2];
    f32 py = pose.mtx[1][1];
    f32 height = mWheelPos.y * py + mWheelPos.z * pz - mRearWheelHeight;
    mWheelieOffset += 0.2f * (height - mWheelieOffset);
  } else {
    mWheelieOffset *= 0.85f;
  }
  mKartPos.y += mWheelieOffset;
  addScaled(mKartPos, mKartAxes.mFront, mTrailOffsetZ * mKartScale.z);
  VEC3Sub(&mPosDelta, &mKartPos, &mPosDelta);
  mKartSpeed = *playerPointers_getSpeed(this);
  mEngineSpeed = getVehicleSpeed();
  mSpeedRatio = getSpeedRatioCapped();
  mHopHeight = move->hopPosY();
  _ac = VEC3Dot(&mKartAxes.mFront, &mKartSpeed) > 0.0f || fn_1_2AD3D8(this);
  const EGG::Vector3f& scale = getScale();
  if (mKartScale != scale) {
    mKartScale = scale;
    return true;
  }
  return false;
}

void ItemPlayerObj::dropObj(ItemObj* obj, s32 idx) {
  detachObj(obj);
  obj->drop(idx + 1, getPos(), *playerPointers_getSpeed(this), kartMove()->smoothedUp());
  obj->onRelease();
}

void ItemPlayerObj::calcDrop() {
  if (_54 > 0) {
    _54--;
    if (_54 == 8 || _54 == 4 || _54 == 0) {
      mCount--;
      dropObj(mObjs[mCount], mCount);
      if (mCount == 0) {
        reset();
      }
    }
  }
}

void ItemPlayerObj::calc() {
  if (updateParams()) {
    scaleObjs();
  }
  HoldFunc update = sUpdateFuncs[mHoldType];
  if (update) {
    (this->*update)();
  }
  calcObjs();
  if (mCount == 0) {
    reset();
  }
  if (!mPlayer->mIsRemote) {
    calcDrop();
  }
}

void ItemPlayerObj::initTrail() {
  mItemPos = mKartAxes.mFront;
  negate(mTrailDir, mItemPos);
  setSum(mTrailPos[0], mKartPos, mTrailDir, (40.0f + mCircleRadiusScaled) * mKartScale.z);
  ItemObj* obj = mObjs[0];
  setSum(obj->mPos, mTrailPos[0], mKartAxes.mUp, obj->mHeight + mTrailOffsetY * mKartScale.y);
  mTurnRateXZ = mTurnRateY = 0.1f;
  mBounceSpeed = 0.0f;
  mBounceHeight = 0.0f;
}

void ItemPlayerObj::calcTrail() {
  ItemObj* obj = mObjs[0];
  EGG::Vector3f dir;
  if (kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
    dir.set(0.0f, 0.0f, 0.0f);
  } else if (kartState()->on(Kart::KART_FLAG_STICKY_ROAD)) {
    removeParallel(mPosDelta, mKartAxes.mFront, dir);
  } else {
    dir = mPosDelta;
  }
  VEC3Scale(&dir, &dir, 0.002f);
  if (!limitLow(dir.y, -0.3f)) {
    limitHigh(dir.y, 0.3f);
  }
  VEC3Add(&dir, &mKartAxes.mFront, &dir);
  if (fn_1_2AD3D8(this)) {
    mTurnRateY = mTurnRateXZ = 0.27f;
  } else {
    mTurnRateY = kartState()->on(Kart::KART_FLAG_GROUND_START) ? 0.27f
                                                              : max(0.1f, mTurnRateY - 0.01f);
    mTurnRateXZ = max(0.1f, mTurnRateXZ - 0.01f);
  }
  lerp(mItemPos, mItemPos, dir, mTurnRateXZ, mTurnRateY);
  normalize(dir, mItemPos);
  negate(mTrailDir, dir);
  setSum(mTrailPos[0], mKartPos, mTrailDir, (40.0f + mCircleRadiusScaled) * mKartScale.z);
  f32 lastHeight = mBounceHeight;
  if (mCount > 1) {
    mBounceHeight = calcBounce(lastHeight, 0.2f * mHopHeight, 0.85f);
  } else {
    mBounceHeight = calcBounce(lastHeight, 0.82f * mHopHeight, 0.59f);
  }
  mBounceSpeed = mBounceHeight - lastHeight;
  f32 height = mBounceHeight - mHopHeight;
  setSum(obj->mPos, mTrailPos[0], mKartAxes.mUp,
         obj->mHeight + (height + mTrailOffsetY * mKartScale.y));
  calcCollision(0);
  ItemAxes& axes = obj->mAxes;
  setSum(axes.mFront, mKartAxes.mFront, mTrailDir, 2.0f);
  axes.mFront.y += -0.0007f * (mBounceHeight * mBounceSpeed);
  EGG::Vector3f& front = axes.mFront;
  normalize(front);
  if (obj->isShell()) {
    VEC3Scale(&front, &front, -1.0f);
  }
  lerpTo(axes.mUp, mKartAxes.mUp, 0.08f);
  normalize(axes.mUp);
  axes.fixFrontUp();
}

void ItemPlayerObj::trailPrepare() {
  initTrail();
  ItemAxes* axes;
  ItemObj* obj = mObjs[0];
  axes = &obj->mAxes;
  axes->mUp = mKartAxes.mUp;
  axes->mFront = mTrailDir;
  if (obj->isShell()) {
    VEC3Scale(&axes->mFront, &axes->mFront, -1.0f);
  }
  axes->fixFrontUp();
}

void ItemPlayerObj::trailUpdate() {
  ItemObj* obj = mObjs[0];
  calcTrail();
  f32 lastScale = obj->mScaleFactor;
  if (obj->_164 > 12) {
    if (obj->expandScaleFactor(ItemObjParamTable::sParams[mObjId]._44, 0.2f)) {
      scaleObj(obj);
    }
  }
  if (lastScale < 0.8f && 0.8f <= obj->mScaleFactor && isLocal()) {
    getActor(this)->startSoundLimited(0xf6, 0.0f);
  }
  if (!mPlayer->mIsRemote) {
    if (areAllSet(mPlayer->mFlags, ItemPlayer::FLAG_CAN_USE | ItemPlayer::FLAG_RELEASE |
                                       ItemPlayer::FLAG_USE_OBJ) &&
        canRelease()) {
      throwObj(true);
    } else if (_154) {
      mPlayer->mRoulette.endItem(mItemId);
      mPlayer->calcStick();
      throwObj(true);
    }
  }
  mPlayer->mFlags |= ItemPlayer::FLAG_WAIT_RELEASE;
}

void ItemPlayerObj::detachObj(ItemObj* obj) {
  ItemManager::spInstance->getObjHolder(obj->mObjId)->release(obj);
  mPlayer->onDrop(obj);
  obj->mFlags78 &= ~FLAG78_1;
}

void ItemPlayerObj::throwObj(bool notify) {
  ItemObj* obj = mObjs[--mCount];
  detachObj(obj);
  bool isForward = obj->initThrow(this);
  if (!isForward) {
    obj->mFlags78 &= ~FLAG78_THROWN;
  }
  if (!isForward && mPlayer->_239) {
    obj->mFlags78 |= 0x100000;
  }
  obj->setUpdate(ItemObjParamTable::sParams[mObjId].mUpdate);
  if (notify) {
    mPlayer->onRemoteThrow(obj);
  }
}

void ItemPlayerObj::trailRemove(s32 idx, ItemObj* obj) {
  mCount--;
  detachObj(obj);
}

void ItemPlayerObj::tripleTrailPrepare() {
  trailPrepare();
  _120[0] = 0.93f;
  for (s32 i = 1; i < mCount; i++) {
    mObjs[i]->mPos = mObjs[0]->mPos;
    mTrailPos[i] = mTrailPos[0];
    _120[i] = _120[0];
  }
  mLastTrailDir = mKartAxes.mFront;
  mHistoryIdx = 0;
  for (s32 i = 0; i < 16; i++) {
    mBounceHistory[0][i] = 0.0f;
    mBounceHistory[1][i] = 0.0f;
  }
  for (s32 i = 1; i < mCount; i++) {
    mObjs[i]->mAxes = mObjs[0]->mAxes;
  }
  if (isLocal()) {
    getActor(this)->startSoundLimited(0xf6, 0.0f);
  }
}

void ItemPlayerObj::tripleTrailUpdate() {
  f32 height;
  f32 maxScale = ItemObjParamTable::sParams[mObjId]._44;
  calcTrail();
  ItemObj* obj = mObjs[0];
  if (obj->expandScaleFactor(maxScale, 0.1f)) {
    scaleObj(obj);
  }
  EGG::Vector3f turn;
  f32 bounceRate;
  s32 historyIdx;
  if (mCount > 1) {
    if (_ac) {
      VEC3Sub(&turn, &mLastTrailDir, &mTrailDir);
      VEC3Scale(&turn, &turn, 110.0f * (mSpeedRatio * mSpeedRatio));
    }
    mLastTrailDir = mTrailDir;
    historyIdx = mHistoryIdx++ & 15;
    mBounceHistory[0][historyIdx] = mBounceHeight;
    if (_ac) {
      f32 rate = 0.125f * mEngineSpeed;
      bounceRate = rate > 1.0f ? 1.0f : rate;
    } else {
      bounceRate = 0.0f;
    }
  }
  const EGG::Vector3f* last;
  last = &mTrailPos[0];
  f32 minDist = (40.0f + mCircleRadiusScaled) * mKartScale.z;
  f32 maxLength = 35.0f * mKartScale.z;
  for (s32 i = 1; i < mCount; i++) {
    EGG::Vector3f& pos = mTrailPos[i];
    obj = mObjs[i];
    if (_54 != 0) {
      VEC3Add(&obj->mSpeed, &mObjs[i - 1]->mSpeed, &obj->mSpeed);
    }
    if (_ac) {
      addScaled(pos, turn, 15.0f * i);
    }
    if (_120[i] > 0.0f) {
      addScaled(pos, mPosDelta, _120[i]);
    }
    EGG::Vector3f delta;
    VEC3Sub(&delta, &pos, &mKartPos);
    if (i > 1) {
      minDist -= 20.0f * (i - 1);
    }
    f32 dist = minDist - VEC3Dot(&delta, &mTrailDir);
    if (dist > 0.0f) {
      addScaled(pos, mTrailDir, dist);
    }
    f32 dy = 0.4f * (last->y - pos.y);
    if (dy < 0.0f) {
      pos.y += dy;
    }
    height = mBounceHistory[i - 1][(historyIdx - 6) & 15];
    if (i == 1) {
      mBounceHistory[1][historyIdx] = height;
    }
    height -= mHopHeight;
    height *= bounceRate;
    VEC3Sub(&delta, &pos, last);
    ItemAxes& axes = obj->mAxes;
    EGG::Vector3f dir;
    f32 length = normalizeLen(dir, delta);
    if (length > maxLength) {
      setSum(pos, *last, dir, maxLength);
      if (_120[i] > 0.0f) {
        _120[i] -= 0.15f;
      }
      if (_ac) {
        lerpTo(dir, mObjs[i - 1]->mAxes.mFront, 0.5f);
        normalize(dir);
        lerpTo(axes.mFront, dir, remap(mSpeedRatio, 0.0f, 0.2f, 0.0f, 0.2f));
        normalize(axes.mFront);
      } else {
        f32 rate = kartState()->field(1) & 0x2000000 ? 0.2f : lerp(0.0f, 0.2f, mSpeedRatio);
        lerpTo(axes.mFront, mObjs[i - 1]->mAxes.mFront, rate);
        normalize(axes.mFront);
      }
    }
    lerpTo(axes.mUp, mObjs[i - 1]->mAxes.mUp, 0.08f);
    normalize(axes.mUp);
    axes.fixUpFront();
    height += obj->mHeight + mTrailOffsetY * mKartScale.y;
    setSum(obj->mPos, pos, mKartAxes.mUp, height);
    calcCollision(i);
    if (obj->expandScaleFactor(maxScale, 0.1f + 0.05f * i)) {
      scaleObj(obj);
    }
    last = &pos;
  }
  if (areAllSet(mPlayer->mFlags, ItemPlayer::FLAG_CAN_USE | ItemPlayer::FLAG_USE |
                                     ItemPlayer::FLAG_USE_OBJ) &&
      canRelease()) {
    throwObj(true);
  }
}

extern "C" f32 fn_1_283B50(EGG::Vector3f* out, EGG::Vector3f v) {
  f32 length = PSVECMag((const Vec*)&v);
  if (length > 0.0f) {
    VEC3Scale(out, &v, 1.0f / length);
  }
  return length;
}

void ItemPlayerObj::tripleTrailRemove(s32 idx, ItemObj* obj) {
  if (obj->isOnline()) {
    s32 last = mCount - 1;
    if (idx != last) {
      ItemObj* lastObj = mObjs[last];
      mObjs[last] = mObjs[idx];
      mObjs[idx] = lastObj;
    }
  } else {
    s32 count = 0;
    while (mCount > idx + 1) {
      ItemObj* thrown = mObjs[mCount - 1];
      throwObj(false);
      if (count++ > 0) {
        addScaled(thrown->mSpeed, thrown->mUp, 3.0f * count);
      }
    }
  }
  removeObj(obj);
}

void ItemPlayerObj::calcSpin() {
  f32 sin;
  f32 cos;
  nw4r::math::SinCosIdx(&sin, &cos, mSpinAngle);
  EGG::Vector3f front;
  EGG::Vector3f side;
  VEC3Scale(&front, &mKartAxes.mFront, mSpinRadiusZ);
  VEC3Scale(&side, &mKartAxes.mSide, mSpinRadiusX);
  f32 cosA = -0.5f * cos;
  f32 sinA = -0.5f * sin;
  f32 cosB = 0.8660254f * cos;
  f32 sinB = 0.8660254f * sin;
  for (s32 i = 0; i < mCount; i++) {
    ItemObj* obj = mObjs[i];
    const u16& idx = mSpawnedIdxs[i];
    if (idx == 0) {
      setSum(obj->mPos, mSpinCenter, front, cos);
      addScaled(obj->mPos, side, sin);
    } else if (idx == 1) {
      setSum(obj->mPos, mSpinCenter, front, cosA - sinB);
      addScaled(obj->mPos, side, sinA + cosB);
    } else {
      setSum(obj->mPos, mSpinCenter, front, cosA + sinB);
      addScaled(obj->mPos, side, sinA - cosB);
    }
    calcCollision(i);
  }
}

void ItemPlayerObj::spinPrepare() {
  mSpinAngle = 0;
  mObjAngle = 0;
  mSpinSpeed = 600;
  mSpinRadiusX = 0.0f;
  mSpinRadiusZ = 0.0f;
  mSpinHeight = 0.0f;
  for (u16 i = 0; i < mCount; i++) {
    mSpawnedIdxs[i] = i;
  }
  setSum(mSpinCenter, mKartPos, mKartAxes.mUp, mTrailOffsetY * mKartScale.y);
  for (s32 i = 0; i < mCount; i++) {
    mObjs[i]->mPos = mKartPos;
  }
  calcSpin();
  if (isLocal()) {
    getActor(this)->startSoundLimited(0xf6, 0.0f);
  }
}

void ItemPlayerObj::spinUpdate() {
  static const u32 sSounds[3] = {253, 254, 255};

  u16 step = (u16)(3.0f * mEngineSpeed);
  if (kartState()->field(1) & 1) {
    mSpinSpeed = 0;
  } else {
    if (fn_1_2AD3B4(this)) {
      mSpinSpeed *= 0.7f;
    }
    if (mSpinSpeed < 1200) {
      mSpinSpeed += 70;
    }
    mSpinAngle += mSpinSpeed;
    mSpinAngle += minU16(step, 300);
  }
  mObjAngle += 2000;
  mSpinHeight += 0.4f * mHopHeight;
  mSpinHeight *= 0.8f;
  f32 height = mSpinHeight - mHopHeight;
  f32 total = mObjs[0]->mHeight + (height + mTrailOffsetY * mKartScale.y);
  setSum(mSpinCenter, mKartPos, mKartAxes.mUp, total);
  f32 margin = 30.0f;
  approachRadius(mSpinRadiusX, mCircleRadiusZ, mKartScale.z, margin);
  approachRadius(mSpinRadiusZ, mCircleRadiusX, mKartScale.x, margin);
  calcSpin();
  f32 maxScale = ItemObjParamTable::sParams[mObjId]._44;
  for (s32 i = 0; i < mCount; i++) {
    ItemObj* obj = mObjs[i];
    if (obj->expandScaleFactor(maxScale, 0.1f)) {
      scaleObj(obj);
    }
    rotateYaw(mKartAxes, obj->mAxes, mObjAngle + mSpawnedIdxs[i] * 0x350b);
  }
  s32 idx = mCount - 1;
  getActor(this)->holdSoundLimited(sSounds[idx], 0.0f);
  if (areAllSet(mPlayer->mFlags, ItemPlayer::FLAG_CAN_USE | ItemPlayer::FLAG_USE |
                                     ItemPlayer::FLAG_USE_OBJ) &&
      canRelease()) {
    throwObj(true);
  }
}

void ItemPlayerObj::swapObjs(s32 idx0, s32 idx1) {
  if (idx0 != idx1) {
    ItemObj* obj = mObjs[idx1];
    u16 spawnedIdx0 = mSpawnedIdxs[idx0];
    u16 spawnedIdx1 = mSpawnedIdxs[idx1];
    mObjs[idx1] = mObjs[idx0];
    mSpawnedIdxs[idx1] = spawnedIdx0;
    mObjs[idx0] = obj;
    mSpawnedIdxs[idx0] = spawnedIdx1;
  }
}

void ItemPlayerObj::spinRemove(s32 idx, ItemObj* obj) {
  swapObjs(idx, mCount - 1);
  removeObj(obj);
}

void ItemPlayerObj::reset() {
  mObjId = OBJ_NONE;
  mItemId = ITEM_NONE;
  mHoldType = HOLD_NONE;
  mObjs[0] = nullptr;
  mObjs[1] = nullptr;
  mObjs[2] = nullptr;
  mCount = 0;
  _54 = 0;
}

void ItemPlayerObj::despawnLast() {
  ItemObj* obj = mObjs[--mCount];
  ItemManager::spInstance->getObjHolder(obj->mObjId)->despawn(obj);
  if (mCount == 0) {
    reset();
  }
}

void ItemPlayerObj::clear() {
  if (_154) {
    mPlayer->mRoulette.endItem(mItemId);
    _154 = false;
  }
  while (mCount > 0) {
    despawnLast();
  }
}

void ItemPlayerObj::calcThrowAxis(bool arg, EGG::Vector3f v, EGG::Vector3f& out) {
  if (v.x * v.x + v.z * v.z < 0.0001f) {
    v = mKartAxes.mUp;
  }
  if (arg || !kartState()->on(Kart::KART_FLAG_STICKY_ROAD)) {
    rot(v, mPlayer->mSlope);
  } else {
    EGG::Vector3f up = kartMove()->smoothedUp();
    addScaled(up, mKartAxes.mFront, 0.2f);
    normalize(up);
    removeParallel(v, up, v);
  }
  ClipInfoMgr_normalizeVector(&out, v);
}

// Sine and cosine of 120 degrees. Nothing uses them, but the original file has them here.
extern const f32 SIN_120 = 0.8660254f;
extern const f32 COS_120 = -0.5f;

f32 ItemPlayerObj::calcThrowDir(bool arg, EGG::Vector3f& dir, f32 power, f32 speedRate,
                                f32 frontRate) {
  f32 speed = PSVECMag((const Vec*)&mPosDelta);
  EGG::Vector3f v;
  f32 ret;
  if (_ac) {
    VEC3Scale(&v, &mKartAxes.mFront, frontRate);
    ret = power + speed * speedRate;
    if (VEC3Dot(&v, &mPosDelta) > 0.0f) {
      VEC3Add(&v, &v, &mPosDelta);
    }
    addScaled(v, mKartAxes.mSide, 20.0f * getSide(mSpeedRatio, mPlayer->mStickX));
  } else {
    ret = power - speed;
    v = mKartAxes.mFront;
  }
  calcThrowAxis(arg, v, dir);
  return ret;
}

f32 ItemPlayerObj::calcBackThrowDir(bool arg, EGG::Vector3f& dir, f32 power, f32 speedRate,
                                    f32 frontRate) {
  f32 speed = length(mPosDelta);
  EGG::Vector3f v;
  if (_ac) {
    f32 baseSpeed = getBaseSpeed();
    speed = power - (speed > baseSpeed ? baseSpeed : speed);
    VEC3Scale(&v, &mKartAxes.mFront, frontRate);
    v.x += mPosDelta.x;
    v.z += mPosDelta.z;
    VEC3Scale(&v, &v, -1.0f);
  } else {
    speed = power + speed * speedRate;
    negate(v, mKartAxes.mFront);
  }
  calcThrowAxis(arg, v, dir);
  return speed;
}

void ItemPlayerObj::remove(ItemObj* obj) {
  for (s32 i = 0; i < mCount; i++) {
    if (mObjs[i] == obj) {
      if (obj->isOnline()) {
        switch (mCount - 1) {
        case 0:
          obj->mFlags78 |= 0x8000000;
          break;
        case 1:
          obj->mFlags78 |= 0x10000000;
          break;
        case 2:
          obj->mFlags78 |= 0x20000000;
          break;
        }
      }
      RemoveFunc func = sRemoveFuncs[mHoldType];
      (this->*func)(i, obj);
      if (mCount == 0) {
        reset();
      }
      return;
    }
  }
}

void ItemPlayerObj::removeObj(ItemObj* obj) {
  mCount--;
  detachObj(obj);
}

void ItemPlayerObj::release(s32 playerIdx) {
  if (RaceGlobals::isOnline && (u32)playerIdx < 12) {
    Kart::KartObjectProxy* kart;
    for (s32 i = mCount - 1; i >= 0; i--) {
      ItemObj* obj = mObjs[i];
      kart =
          getKart(playerIdx);
      if (obj->checkKartCollision(kart, isOutOfControl(kart->kartState()))) {
        ItemManager::spInstance->getPlayer(mPlayerIdx)->mObj.remove(obj);
        obj->onKartCollision(kart, false);
      }
    }
    if (mCount == 0) {
      return;
    }
  }
  _54 = 10;
}

void ItemPlayerObj::calcCollision(s32 idx) {
  ItemObj* obj = mObjs[idx];
  EGG::Vector3f& offset = _2c[idx];
  if (Field::CourseModel::spInstance->checkSphereFull(obj->mPos, obj->mLastPos, COL_ANY,
                                                      &obj->mCol.mInfo, lbl_1_rodata_16FAC,
                                                      obj->mHeight, 0)) {
    VEC3Lerp(&offset, &offset, &obj->mCol.mInfo.tangentOff, 0.2f);
  } else {
    VEC3Scale(&offset, &offset, 0.9f);
  }
  VEC3Add(&obj->mPos, &obj->mPos, &offset);
}

void ItemPlayerObj::startRace() {
  Mtx inverse;
  PSMTXInverse(getPose().mtx, inverse);
  EGG::Vector3f wheel = getWheelPos(getWheelCount() - 1);
  mRearWheelHeight = wheel.y - getPos().y;
  PSMTXMultVec(inverse, (const Vec*)&wheel, (Vec*)&mWheelPos);
  mWheelPos.x = 0.0f;
}

extern "C" void fn_1_2852A8(ItemPlayerObj* holder) { holder->_154 = true; }

void ItemPlayerObj::calcRemote() {
  if (Net::ITEMHandler::spInstance->hasTrailedStateChanged(mPlayerIdx, mTrailedState)) {
    if (mObjId != OBJ_NONE) {
      clear();
      mTrailedState = 8;
    }
    use(true);
  }
  mTrailedState = Net::ITEMHandler::spInstance->getTrailedItemState(mPlayerIdx);
  if (mObjId != OBJ_NONE) {
    u32 count = Net::ITEMHandler::spInstance->hasTrailedItem(mPlayerIdx)
                    ? Net::ITEMHandler::spInstance->getTrailedItemCount(mPlayerIdx)
                    : 0;
    while (mCount > count) {
      despawnLast();
    }
  }
}

void ItemPlayerObj::removeUntil(ItemObj* obj, s32 count) {
  u8 playerIdx = obj->mHitPlayerIdx;
  if (obj->mObjId != mObjId || mCount <= count) {
    return;
  }
  const EGG::Vector3f& pos =
      playerIdx < 12
          ? ((Kart::KartObjectProxy*)Kart::KartObjectManager::spInstance->getObject(playerIdx))
                ->getPos()
          : obj->mPos;
  if (mHoldType == HOLD_CIRCLE) {
    // The nearest object is the one that got hit, so it goes to the front.
    f32 dists[3];
    for (s32 i = 0; i < mCount; i++) {
      dists[i] = PSVECSquareDistance((const Vec*)&pos, (const Vec*)&mObjs[i]->mPos);
    }
    if (mCount == 3) {
      if (dists[1] < dists[0]) {
        if (dists[1] < dists[2]) {
          swapObjs(1, 2);
          swapFloats(dists[1], dists[2]);
        }
      } else if (dists[0] < dists[2]) {
        swapObjs(0, 2);
        swapFloats(dists[0], dists[2]);
      }
    }
    if (mCount >= 2 && dists[0] < dists[1]) {
      swapObjs(0, 1);
    }
  }
  while (mCount > count) {
    if (!mPlayer->mIsRemote) {
      if (mHoldType == HOLD_CIRCLE && mCount == 1) {
        EGG::Vector3f v;
        VEC3Sub(&v, &pos, &mSpinCenter);
        limitLength(v, 0.5f * (mSpinRadiusX + mSpinRadiusZ));
        VEC3Add(&obj->mPos, &v, &mSpinCenter);
      } else {
        obj->mPos = mObjs[mCount - 1]->mPos;
      }
    }
    despawnLast();
  }
}

void ItemPlayerObj::despawnAll() {
  if (_154) {
    ItemPlayer* player = mPlayer;
    player->mRoulette.endItem(mItemId);
    _154 = false;
  }
  while (mCount > 0) {
    despawnLast();
  }
  mTrailedState = 8;
}

} // namespace Item
