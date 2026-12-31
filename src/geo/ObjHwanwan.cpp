// The giant Chain Chomp on DS Peach Gardens and Rainbow Road (tournament): the ball, its chain and the item boxes
// that follow it.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHwanwan.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/Hwanwan.hpp

#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjHwanwan.hpp"

extern "C" {
// The simulated rope
HwanwanRope* fn_1_1E2A80(HwanwanRope* rope, u8 pointCount, f32 linkLength); // constructor
void fn_1_1E2FBC(HwanwanRope* rope);                                        // starts the simulation
void fn_1_1E4034(HwanwanRope* rope, u8 idx, const EGG::Vector3f& position); // moves a point
void fn_1_1E4168(HwanwanRope* rope, u8 idx, const EGG::Vector3f& speed);
void fn_1_1E41F0(HwanwanRope* rope, u8 idx, const EGG::Vector3f& force);
void fn_1_1E4368(HwanwanRope* rope, f32 gravity);
void fn_1_1E43CC(HwanwanRope* rope, u8 idx, bool isFixed);
const EGG::Vector3f& fn_1_1E43FC(HwanwanRope* rope, u8 idx); // position of a point
bool fn_1_1E448C(HwanwanRope* rope, u8 idx);                 // true if the point touches the ground
f32 fn_1_1E44D4(HwanwanRope* rope, u8 idx);
void fn_1_1E4608(HwanwanRope* rope); // one frame of the simulation

// Parameters of the rope
extern f32 lbl_1_data_14BE0;
extern f32 lbl_1_data_14BE8;
extern f32 lbl_1_data_14C04;
f32 lbl_1_bss_4B70;
f32 lbl_1_bss_4B74;
extern f32 lbl_1_bss_4BDC;
extern f32 lbl_1_bss_4BE0;
extern f32 lbl_1_bss_4BE4;
extern f32 lbl_1_bss_4BE8;
extern f32 lbl_1_bss_4BEC;
}

// Setting of the race: no items
enum { ITEM_MODE_NONE = 3 };

f32 HwanwanChain::sLength = 130.0f;
static f32 sPeriod = 5.0f;
static f32 sAmplitude = 125.0f;
static f32 sHeight = 200.0f;
static f32 sItemboxInterval = 1100.0f;
static f32 sFirstItemboxDistance = 900.0f;
static f32 sRopeParameterC = 3.0f;
static f32 sRopeParameterD = 0.9f;
static f32 sRopeParameterE = 1.1f;
static f32 sRopeParameterF = 2.0f;
static f32 sRopeParameterG = 0.2f;
static f32 sRopeGravity = -20.0f;
static f32 sRopeParameterI = -8.0f;

StatePtmfTrigger<HwanwanBall>::Entry HwanwanBall::sStates[3] = {
    {STATE_WALK, &HwanwanBall::enterWalk, &HwanwanBall::calcWalk},
    {STATE_ROLL, &HwanwanBall::enterRoll, &HwanwanBall::calcRoll},
    {STATE_BREAK_FREE, &HwanwanBall::enterBreakFree, &HwanwanBall::calcBreakFree},
};

__declspec(weak) void ManagedObjects::push(Object* object) {
  mObjects[mCount] = object;
  mCount++;
}

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }

static inline u32 getStartFrame(int place) {
  f32 period = 4.0f * sPeriod;
  return place * (0.5f * period);
}

HwanwanItembox::HwanwanItembox(s16 railIdx, f32 speed) {
  if (railIdx != -1) {
    mRail = new Field::RailSmoothInterpolator(speed, railIdx);
  }
}

void HwanwanItembox::onStart() {
  mRail->init(0, 0.0f);
  mIsBouncing = false;
  mFrame = 0;
  mBounceFrame = 0;
  _d8 = 1000;
  _dc = 0.0f;
  linkSound(0);
}

void HwanwanItembox::update() {
  ObjItembox::update();
  _d8++;
  if (mIsFree) {
    return;
  }
  f32 offset = sAmplitude / 3.0f * sinRad(6.2831855f * mFrame / (4.0f * sPeriod));
  setPositionY(sHeight + (offset + mRail->getCurPos().y));
  if (mIsBouncing && !mIsFree) {
    f32 amplitude = sAmplitude - mBounceFrame;
    if (amplitude < 2.0f) {
      amplitude = 1.5f;
    }
    f32 bounce = amplitude * sinRad(6.2831855f * mBounceFrame / sPeriod);
    setPositionY(sHeight + (offset + (bounce + mRail->getCurPos().y)));
  }
  if (mBounceFrame >= 5.0f * sPeriod) {
    mIsBouncing = false;
  }
  mFrame++;
  mBounceFrame++;
}

void HwanwanItembox::updateShadow() {
  EGG::Matrix34f mtx = getTransform();
  EGG::Vector3f position = mPosition;
  position.y = mRail->getCurPos().y;
  setColumn(mtx, 3, position);
  mShadowModel->setMtx(mtx);
}

ObjHwanwan::ObjHwanwan(const System::MapdataGeoObj& gobj, u32 linkCount, const char* debugName)
    : ObjectCollidable(gobj, debugName), mItemboxCount(gobj.getSetting(1)) {
  mBall = new HwanwanBall(gobj);
  mBall->setScale(2.0f);
  mBall->init();
  mFirstLink = new HwanwanChain(gobj);
  mFirstLink->setScale(2.0f);
  mFirstLink->mClipInfo = mBall->getClipInfo();
  mFirstLink->init();
  if (linkCount == 0) {
    mLinkCount = 4;
  } else {
    mLinkCount = linkCount;
  }
  mLinks = new HwanwanChain*[mLinkCount];
  for (int i = 0; i < mLinkCount; i++) {
    mLinks[i] = new HwanwanChain(gobj);
    mLinks[i]->setScale(2.0f);
    mLinks[i]->mClipInfo = mBall->getClipInfo();
    mLinks[i]->init();
  }
  HwanwanRope* rope = (HwanwanRope*)operator new(sizeof(HwanwanRope));
  if (rope) {
    u8 pointCount = mLinkCount + 1;
    f32 linkLength = HwanwanChain::sLength * mLinks[0]->mScale.y;
    rope = fn_1_1E2A80(rope, pointCount, linkLength);
  }
  mRope = rope;
  mHasItemboxes = !MapObjManager::spInstance->mIsTimeTrial &&
                  (s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != ITEM_MODE_NONE;
  if (mHasItemboxes) {
    mItemboxes = new HwanwanItembox*[mItemboxCount];
    _c8 = new u16[mItemboxCount];
    for (int i = 0; i < mItemboxCount; i++) {
      mItemboxes[i] = new HwanwanItembox(gobj.getPathId(), gobj.getSetting(0));
      mItemboxes[i]->init();
      _c8[i] = 0;
    }
  }
}

ObjHwanwan::~ObjHwanwan() {}

void ObjHwanwan::onStart() {
  mObstacleRadius = 700.0f;
  mRail->init(0, 0.0f);
  mBall->setForward(mRail->getCurTangentDir());
  mBall->mPathPosition.x = mRail->getCurPos().x;
  mBall->mPathPosition.z = mRail->getCurPos().z;
  mBall->mPathY = mRail->getCurPos().y;
  mBall->update();
  mBall->update();
  mRail->setSpeed(getGobj()->getSetting(0));
  placeItemboxes();
  fn_1_1E2FBC(mRope);
  for (u8 i = 0; i < mLinkCount + 1; i++) {
    EGG::Vector3f forward = getAxis(mBall, 2);
    EGG::Vector3f start = mBall->mFreeChainStart;
    forward.normalise2();
    EGG::Vector3f position =
        VEC3_sub(start, Vec3_scale(Vec3_scale(Vec3_scale(forward, HwanwanChain::sLength), mLinks[0]->mScale.y), i));
    fn_1_1E4034(mRope, i, position);
  }
  setRopeParameters(lbl_1_bss_4B70, lbl_1_bss_4B74, sRopeParameterC, sRopeParameterD, sRopeParameterE,
                    sRopeParameterF, sRopeParameterG, sRopeGravity, sRopeParameterI);
}

void ObjHwanwan::update() {
  updateChain();
  calcState();
  moveBall();
  if (mHasItemboxes) {
    moveItemboxes();
  }
}

static inline void setRopeParameterG(f32 value) { lbl_1_bss_4BE8 = value; }

void ObjHwanwan::updateChain() {
  EGG::Matrix34f mtx = mBall->mChainMatrix;
  mFirstLink->setTransformAndPosition(mtx);
  if (mBall->getState() != HwanwanBall::STATE_BREAK_FREE) {
    fn_1_1E4034(mRope, 0, mBall->mChainStart);
  } else {
    fn_1_1E4034(mRope, 0, mBall->mFreeChainStart);
  }
  fn_1_1E4168(mRope, 0, lbl_802A4100);
  fn_1_1E41F0(mRope, 0, Vec3_scale(RKSystem_ey, fn_1_1E44D4(mRope, 0)));
  fn_1_1E43CC(mRope, 0, true);
  mRope->setObstacle(mBall->mPosition, mObstacleRadius);
  if (mBall->getState() == HwanwanBall::STATE_ROLL) {
    setRopeParameterG(0.8f);
  } else {
    setRopeParameterG(sRopeParameterG);
  }
  fn_1_1E4608(mRope);
  updateLinks();
}

void ObjHwanwan::calcState() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END && mRail->getCurPoint().settings[1] == 1 &&
      mBall->getState() != HwanwanBall::STATE_BREAK_FREE) {
    mBall->mNextState = HwanwanBall::STATE_ROLL;
  }
  if (mBall->getState() == HwanwanBall::STATE_ROLL && mBall->mStateFrames >= 60) {
    mBall->mNextState = HwanwanBall::STATE_WALK;
  }
  if (!mHasItemboxes) {
    return;
  }
  for (int i = 0; i < mItemboxCount; i++) {
    mItemboxes[i]->mRail->calc();
    if (mBall->getState() == HwanwanBall::STATE_ROLL && mBall->isInFrame(i * 10)) {
      mItemboxes[i]->startBounce();
    }
    if (mBall->hasJustBrokenFree()) {
      mItemboxes[i]->mIsFree = true;
    }
    if (mBall->mIsOnGround) {
      mItemboxes[i]->onBallLanding();
      mItemboxes[i]->mFrame = getStartFrame(mItemboxCount - i - 1);
    }
    if (mBall->getState() == HwanwanBall::STATE_BREAK_FREE) {
      f32 height = mBall->mPosition.y - 600.0f - mItemboxes[i]->mRail->getCurPos().y;
      f32 ratio = 1.0f;
      for (int j = 0; j < i + 1; j++) {
        ratio *= 0.6f;
      }
      f32 offset = height * ratio;
      mItemboxes[i]->setPositionY(200.0f + (offset + mItemboxes[i]->mRail->getCurPos().y));
    } else {
      mItemboxes[i]->mIsFree = false;
    }
  }
}

void ObjHwanwan::moveBall() {
  mBall->mPathPosition.x = mRail->getCurPos().x;
  mBall->mPathPosition.z = mRail->getCurPos().z;
  mBall->mPathY = mRail->getCurPos().y;
  mBall->setForward(mRail->getCurTangentDir());
}

void ObjHwanwan::moveItemboxes() {
  for (int i = 0; i < mItemboxCount; i++) {
    EGG::Vector3f position;
    copy(position, mItemboxes[i]->mRail->getCurPos());
    mItemboxes[i]->setPositionX(position.x);
    mItemboxes[i]->setPositionZ(position.z);
  }
}

void ObjHwanwan::placeItemboxes() {
  if (!mHasItemboxes) {
    return;
  }
  for (int i = 0; i < mItemboxCount; i++) {
    u16 idx = 0;
    f32 t = 0.0f;
    mRail->getPathLocation(sFirstItemboxDistance + sItemboxInterval * (i + 1), idx, t);
    mItemboxes[i]->initRail(idx);
    mItemboxes[i]->mRail->setT(t);
    mItemboxes[i]->mFrame = getStartFrame(mItemboxCount - i - 1);
  }
}

static inline f32 interpolate(f32 from, f32 to, f32 ratio) {
  f32 offset = ratio * (to - from);
  return from + offset;
}

static EGG::Vector3f interpolateVector(const EGG::Vector3f& from, const EGG::Vector3f& to,
                                          f32 ratio) NEVER_INLINE;

void ObjHwanwan::updateLinks() {
  for (u8 i = 0; i < mLinkCount; i++) {
    EGG::Vector3f position = fn_1_1E43FC(mRope, i);
    EGG::Vector3f next = fn_1_1E43FC(mRope, i + 1);
    EGG::Vector3f direction = VEC3_sub(position, next);
    direction.normalise2();
    f32 angle;
    if (!fn_1_1E448C(mRope, i)) {
      angle = i % 2 == 0 ? 1.5707964f : 0.0f;
    } else {
      angle = i % 2 == 0 ? 0.44879895f : -0.44879895f;
    }
    mLinks[i]->mAngle = interpolate(mLinks[i]->mAngle, angle, 0.2f);
    mLinks[i]->setForward(interpolateVector(mLinks[i]->getForward(), direction, 1.0f));
    setLinkTransform(mLinks[i], position, mLinks[i]->getForward(), mLinks[i]->mAngle);
  }
}

EGG::Vector3f HwanwanChain::getForward() { return mForward; }

EGG::Vector3f interpolateVector(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 ratio) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(difference, ratio);
  const EGG::Vector3f& result = Vec3_add(from, offset);
  return result;
}

void ObjHwanwan::setLinkTransform(HwanwanChain* link, const EGG::Vector3f& position, const EGG::Vector3f& forward,
                                  f32 angle) {
  EGG::Matrix34f mtx;
  EGG::Matrix34f result;
  EGG::Matrix34f rotation;
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(forward, mtx);
  setColumn(mtx, 3, position);
  rotation.makeR(EGG::Vector3f(0.0f, 0.0f, angle));
  setColumn(rotation, 3, lbl_802A4100);
  mtx.multiplyTo(rotation, result);
  EGG::Matrix34f copy = result;
  link->setTransformAndPosition(copy);
}

void ObjHwanwan::setRopeParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) {
  lbl_1_data_14BE0 = a;
  lbl_1_bss_4BDC = b;
  lbl_1_bss_4BE0 = c;
  lbl_1_data_14BE8 = d;
  lbl_1_data_14C04 = e;
  lbl_1_bss_4BE4 = f;
  lbl_1_bss_4BE8 = g;
  fn_1_1E4368(mRope, h);
  lbl_1_bss_4BEC = i;
}
