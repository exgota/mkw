// Class names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Driver/Toadette.hpp
#include "model/ToadetteHair.hpp"

#include <math.h>

#include <egg/core/eggHeap.hpp>
#include <egg/math/eggMath.hpp>
#include <nw4r/g3d/g3d_calcworld.hpp>

#include "model/ModelCalc.hpp"
#include "model/ScnMgr.hpp"

/// A chain of points that hangs from its first one. The course object Hwanwan has a copy of it.
struct HairChain {
  f32 _00;
  u8 _04[0x24 - 0x04];
  f32 mScale; // 0x24
  u8 _28[0x4c - 0x28];
};
static_assert(sizeof(HairChain) == 0x4c);

/// The parts of the kart that the braids need.
struct ToadetteKartView {
  u8 _00[0x68];
  nw4r::g3d::ResFile mDriverFile; // 0x68
  ModelDirector* mDriverModel;    // 0x6c
  u8 _70[0xb8 - 0x70];
  ClipInfo* mClipInfo; // 0xb8

  ClipInfo* getClipInfo() const { return mClipInfo; }
  const nw4r::g3d::ResFile& getDriverFile() const { return mDriverFile; }
  ModelDirector* getDriverModel() const { return mDriverModel; }
  bool isHairLoose() const { return mIsHairLoose; }
  u8 _bc[0xc8 - 0xbc];
  bool mIsHairLoose; // 0xc8
};

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero

EGG::Vector3f getColumn__5FieldFRCQ23EGG9Matrix34fi(const EGG::Matrix34f& mtx, s32 column);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 scale);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);

bool isGhost__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy* kart);
const EGG::Vector3f* PlayerPointers_getMalCol2(Kart::KartObjectProxy* kart);
u32 fn_1_27DA00();

HairChain* fn_1_273FAC(HairChain* chain, s32 count, const f32* lengths, bool param,
                       ModelDirector* hair, ModelDirector* toadette);
void fn_1_27430C(HairChain* chain);
void fn_1_274BE0(HairChain* chain);
void fn_1_274D70(HairChain* chain, u8 idx, const EGG::Vector3f& position);
void fn_1_274E08(HairChain* chain, u8 idx, const EGG::Vector3f& force);
void fn_1_274EA0(HairChain* chain, s32 idx, s32 isFixed);
const EGG::Vector3f& fn_1_274F24(HairChain* chain, u8 idx);

// Parameters of all chains
extern f32 lbl_1_data_14BE0;
extern f32 lbl_1_data_14C04;
extern f32 lbl_1_bss_4BE0;
extern f32 lbl_1_bss_4BE8;
}

static inline void copyMtx(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  for (int i = 0; i < 12; i++) {
    ((f32*)to.mtx)[i] = ((const f32*)from.mtx)[i];
  }
}

/// Swings the braids. Each of the two has three nodes.
class ToadetteHair::CalcWorldCB : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
public:
  enum { BRAID_NODE_COUNT = 3, NODE_COUNT = 6, POINT_COUNT = 4 };

  CalcWorldCB(ModelDirector* hair, ModelDirector* toadette, bool param);
  virtual void ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model,
                             nw4r::g3d::FuncObjCalcWorld* function);
  virtual ~CalcWorldCB() {}

  inline void applyLeftForce(int i, const EGG::Matrix34f& mtx);
  inline void applyRightForce(int i, const EGG::Matrix34f& mtx);
  inline void calcChains(EGG::Matrix34f* mtxs);

  // The code uses neither s_00 nor the ones after the angles.
  static f32 s_00;
  static f32 sForce;
  static f32 s_08;
  static f32 s_0c;
  static f32 sMaxAngles[BRAID_NODE_COUNT]; // in degrees
  static f32 s_1c;
  static s32 s_20;
  static f32 s_24;
  static f32 s_28;
  static f32 s_2c;

  ModelDirector* mHair;                 // 0x10
  ModelDirector* mToadette;             // 0x14
  f32 mLengths[BRAID_NODE_COUNT];       // 0x18
  EGG::Matrix34f mNodeMtxs[NODE_COUNT]; // 0x24
  EGG::Vector3f _144;
  u8 _150[0x158 - 0x150];
  HairChain* mLeft;  // 0x158
  HairChain* mRight; // 0x15c
  f32 _160;
  bool mIsLocked; // 0x164
};

f32 ToadetteHair::CalcWorldCB::s_00 = 0.01f;
f32 ToadetteHair::CalcWorldCB::sForce = 1.5f;
f32 ToadetteHair::CalcWorldCB::s_08 = 1.0f;
f32 ToadetteHair::CalcWorldCB::s_0c = 0.3f;
f32 ToadetteHair::CalcWorldCB::sMaxAngles[BRAID_NODE_COUNT] = {40.0f, 45.0f, 60.0f};
f32 ToadetteHair::CalcWorldCB::s_1c = 100.0f;
s32 ToadetteHair::CalcWorldCB::s_20 = 120;
f32 ToadetteHair::CalcWorldCB::s_24 = 1.0f;
f32 ToadetteHair::CalcWorldCB::s_28 = 0.3f;
f32 ToadetteHair::CalcWorldCB::s_2c = 0.1f;

static inline HairChain* newChain(EGG::Heap* heap, const f32* lengths, bool param,
                                  ModelDirector* hair, ModelDirector* toadette) {
  HairChain* chain = (HairChain*)operator new(sizeof(HairChain), heap, 4);
  if (chain) {
    chain = fn_1_273FAC(chain, 4, lengths, param, hair, toadette);
  }
  return chain;
}

inline ToadetteHair::CalcWorldCB::CalcWorldCB(ModelDirector* hair, ModelDirector* toadette,
                                              bool param)
    : ModelCalcBase(hair, nullptr) {
  mIsLocked = false;
  mHair = hair;
  mToadette = toadette;
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    mModel->mScnMdls[i]->getScnMdlSimple()->SetScnMdlCallbackNodeID(0);
    mModel->mScnMdls[i]->getScnMdlSimple()->SetScnMdlCallback(this);
    mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(
        nw4r::g3d::ScnObj::CALLBACK_TIMING_C);
  }
  mLengths[0] = 13.0f;
  mLengths[1] = 11.0f;
  mLengths[2] = 20.0f;
  EGG::Heap* heap = toadette->getScene()->mHeap;
  mLeft = newChain(heap, mLengths, param, hair, toadette);
  mRight = newChain(heap, mLengths, param, hair, toadette);
  _144 = lbl_802A4100;
  _160 = 0.0f;
}

inline EGG::Vector3f ToadetteHair::getForward() const {
  if (mKart) {
    return *PlayerPointers_getMalCol2(mKart);
  }
  EGG::Matrix34f mtx;
  mToadette->getMtx(mtx);
  EGG::Vector3f forward;
  mtx.getBase(2, forward);
  return forward;
}

inline void ToadetteHair::setChainParameter(f32 value) {
  CalcWorldCB* callback = mCallback;
  if (callback) {
    callback->mLeft->_00 = value;
    callback->mRight->_00 = value;
  }
}

ToadetteHair::ToadetteHair(const nw4r::g3d::ResFile& file, ModelDirector* toadette, bool isLoose)
    : ModelDirector(2, 0), mKart(nullptr), mToadette(toadette) {
  init(file, toadette, isLoose, false);
}

ToadetteHair::ToadetteHair(Kart::KartObjectProxy* kart, bool param)
    : ModelDirector(isGhost__Q24Kart15KartObjectProxyFv(kart) ? 1 : 10,
                    ((ToadetteKartView*)kart)->getClipInfo(), FLAG_CLIP_DISTANCE),
      mKart(kart), mToadette(nullptr) {
  init(((ToadetteKartView*)kart)->getDriverFile(), ((ToadetteKartView*)kart)->getDriverModel(),
       ((ToadetteKartView*)kart)->isHairLoose(), param);
}

// The forward direction of Toadette
extern "C" EGG::Vector3f fn_1_2CA89C(ToadetteHair* self) { return self->getForward(); }

void ToadetteHair::init(nw4r::g3d::ResFile file, ModelDirector* toadette, bool isLoose,
                        bool param) {
  load("hair", file, nullptr);
  EGG::Matrix34f mtx;
  mtx.makeR(EGG::Vector3f(0.0f, -1.5707964f, 3.1415927f));
  setMtx(mtx);
  EGG::Heap* heap = toadette->getScene()->mHeap;
  new (heap, 4) ModelCalcCBBoneLinked(this, toadette, "face_1");
  if (toadette->mLight) {
    setLight(toadette->mLight);
  }
  mCallback = nullptr;
  if (isLoose) {
    mCallback = new (heap, 4) CalcWorldCB(this, toadette, param);
  }
}

extern "C" u32 fn_1_2CAC50() { return fn_1_27DA00(); }

extern "C" void fn_1_2CAC54(ToadetteHair* self, f32 value) { self->setChainParameter(value); }

void ToadetteHair::setLocked(bool isLocked) {
  if (mCallback) {
    mCallback->mIsLocked = isLocked;
  }
}

static inline void setParameter4BE0(f32 value) { lbl_1_bss_4BE0 = value; }
static inline void setParameter14BE0(f32 value) { lbl_1_data_14BE0 = value; }
static inline void setParameter14C04(f32 value) { lbl_1_data_14C04 = value; }
static inline void setParameter4BE8(f32 value) { lbl_1_bss_4BE8 = value; }

static inline bool isNan(f32 x) { return __fpclassifyf(x) == 1; }

static inline bool isNan(const EGG::Vector3f& v) { return isNan(v.x) || isNan(v.y) || isNan(v.z); }

static inline f32 toRadians(f32 degrees) { return degrees * 0.017453292f; }

static inline f32 abs(f32 x) { return x > 0.0f ? x : -x; }

static inline f32 getAngle(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.dot(b);
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  return EGG::Math<f32>::atan2(EGG::Math<f32>::sqrt(cross.squaredLength()), dot);
}

// Push a point along the x axis of a node.
inline void ToadetteHair::CalcWorldCB::applyLeftForce(int i, const EGG::Matrix34f& mtx) {
  fn_1_274E08(mLeft, i, Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0), sForce));
}
inline void ToadetteHair::CalcWorldCB::applyRightForce(int i, const EGG::Matrix34f& mtx) {
  fn_1_274E08(mRight, i, Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0), sForce));
}

inline void ToadetteHair::CalcWorldCB::calcChains(EGG::Matrix34f* mtxs) {
  for (int i = 0; i < POINT_COUNT; i++) {
    applyLeftForce(i, mtxs[i - 1]); // the original also reads before the array
    applyRightForce(i, mtxs[i + 2]);
  }

  EGG::Vector3f scale;
  mToadette->getScale(scale);
  mLeft->mScale = scale.x;
  mRight->mScale = scale.x;

  EGG::Vector3f leftStart;
  mtxs[0].getBase(3, leftStart);
  fn_1_274D70(mLeft, 0, leftStart);
  fn_1_274EA0(mLeft, 0, 1);

  EGG::Vector3f rightStart;
  mtxs[BRAID_NODE_COUNT].getBase(3, rightStart);
  fn_1_274D70(mRight, 0, rightStart);
  fn_1_274EA0(mRight, 0, 1);

  fn_1_27430C(mLeft);
  fn_1_27430C(mRight);
}

void ToadetteHair::CalcWorldCB::ExecCallbackC(nw4r::math::MTX34* nodeMtxs, nw4r::g3d::ResMdl,
                                              nw4r::g3d::FuncObjCalcWorld*) {
  EGG::Matrix34f* mtxs = (EGG::Matrix34f*)nodeMtxs;
  if (fn_1_27DA00() || mIsLocked) {
    for (int i = 0; i < NODE_COUNT; i++) {
      copyMtx(mtxs[i], mNodeMtxs[i]);
    }
    return;
  }

  calcChains(mtxs);

  EGG::Vector3f leftPoints[POINT_COUNT];
  EGG::Vector3f rightPoints[POINT_COUNT];
  for (int i = 0; i < POINT_COUNT; i++) {
    leftPoints[i] = fn_1_274F24(mLeft, i);
    rightPoints[i] = fn_1_274F24(mRight, i);
  }

  EGG::Vector3f leftDirs[BRAID_NODE_COUNT];
  EGG::Vector3f rightDirs[BRAID_NODE_COUNT];
  for (int i = 0; i < BRAID_NODE_COUNT; i++) {
    leftDirs[i] = VEC3_sub(leftPoints[i + 1], leftPoints[i]);
    rightDirs[i] = VEC3_sub(rightPoints[i + 1], rightPoints[i]);
  }

  for (int i = 0; i < NODE_COUNT; i++) {
    EGG::Vector3f* dir;
    if (i < BRAID_NODE_COUNT) {
      dir = &leftDirs[i];
    } else {
      dir = &rightDirs[i - BRAID_NODE_COUNT];
    }
    EGG::Vector3f x = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtxs[i], 0);
    x.normalise();
    EGG::Vector3f axis;
    axis = VEC3_fromCross(*dir, x);
    if (axis.normalise() == 0.0f) {
      continue;
    }
    f32 angle = abs(getAngle(x, *dir));
    f32 maxAngle = sMaxAngles[i % BRAID_NODE_COUNT];
    maxAngle *= 0.017453292f;
    if (angle > maxAngle) {
      angle = maxAngle;
    }
    EGG::Matrix34f rotation;
    rotation.makeIdentity();
    rotation.setAxisRotation(axis, -angle);
    EGG::Vector3f newX;
    PSMTXMultVec(rotation.mtx, x, newX);
    if (newX.normalise() == 0.0f) {
      continue;
    }
    EGG::Vector3f y = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtxs[i], 1);
    EGG::Vector3f z = VEC3_fromCross(newX, y);
    if (z.normalise() == 0.0f) {
      continue;
    }
    y = VEC3_fromCross(z, newX);
    EGG::Matrix34f mtx = mtxs[i];
    if (!isNan(newX) && !isNan(y) && !isNan(z)) {
      mtx.setBase(0, newX);
      mtx.setBase(1, y);
      mtx.setBase(2, z);
    }
    copyMtx(mtxs[i], mtx);
    *dir = newX;
  }

  EGG::Vector3f scale;
  mToadette->getScale(scale);
  if (!isNan(scale)) {
    EGG::Matrix34f scaleMtx;
    scaleMtx.makeS(scale);
    EGG::Matrix34f modelMtx;
    mToadette->getMtx(modelMtx);
    EGG::Matrix34f invModelMtx;
    modelMtx.inverseTo(invModelMtx);
    for (int i = 0; i < NODE_COUNT; i++) {
      EGG::Matrix34f localMtx;
      invModelMtx.multiplyTo(mtxs[i], localMtx);
      EGG::Matrix34f invLocalMtx;
      localMtx.inverseTo(invLocalMtx);
      EGG::Matrix34f mtx;
      mtxs[i].multiplyTo(invLocalMtx, mtx);
      mtx.multiplyTo(scaleMtx, mtx);
      mtx.multiplyTo(localMtx, mtxs[i]);
    }
  }

  for (int i = 0; i < NODE_COUNT; i++) {
    EGG::Vector3f dir;
    if (i < BRAID_NODE_COUNT) {
      dir = leftDirs[i];
    } else {
      dir = rightDirs[i - BRAID_NODE_COUNT];
    }
    EGG::Vector3f scale;
    mToadette->getScale(scale);
    EGG::Vector3f step = Vec3_scale(dir, mLengths[i % BRAID_NODE_COUNT]);
    step.x = scale.x * step.x;
    step.y = scale.y * step.y;
    step.z = scale.z * step.z;
    if (i < BRAID_NODE_COUNT) {
      leftPoints[i + 1] = Vec3_add(leftPoints[i], step);
    } else {
      rightPoints[i - BRAID_NODE_COUNT + 1] = Vec3_add(rightPoints[i - BRAID_NODE_COUNT], step);
    }
    if (i < BRAID_NODE_COUNT) {
      mtxs[i].setBase(3, leftPoints[i]);
    } else {
      mtxs[i].setBase(3, rightPoints[i - BRAID_NODE_COUNT]);
    }
  }

  for (int i = 0; i < NODE_COUNT; i++) {
    copyMtx(mNodeMtxs[i], mtxs[i]);
  }
  for (int i = 0; i < POINT_COUNT; i++) {
    fn_1_274D70(mLeft, i, leftPoints[i]);
    fn_1_274D70(mRight, i, rightPoints[i]);
    fn_1_274BE0(mLeft);
    fn_1_274BE0(mRight);
  }

  setParameter4BE0(2.0f);
  setParameter14BE0(0.15f);
  setParameter14C04(s_08);
  setParameter4BE8(s_0c);
  // No code uses this, but the constant is in the original file, right after 0.15.
  f32 unused = 1.0f;
}

ToadetteHair::~ToadetteHair() {}
