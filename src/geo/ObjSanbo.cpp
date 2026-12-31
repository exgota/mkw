// Sanbo (Pokey): a head and three body parts that break apart on contact.
#define VEC3_DTOR_INLINE
#include <stdio.h>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/g3d/g3d_resnode.hpp>
#include <nw4r/g3d/g3d_scnobj.hpp>

#include "field/CourseModel.hpp"
#include "field/MatrixUtil.hpp"
#include "geo/ClipInfoManager.hpp"
#include "geo/MapObjManager.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/course/EggEffect.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" {
extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
void fn_1_27799C(ClipInfo* clip);
Util::Random* Object_getRaceinfoRandom();
}

class ObjSanbo;

namespace {

#pragma force_active on
#pragma explicit_zero_data on
static f32 sAlignRate = 60.0f;
static f32 sData04 = 0.0f;
#pragma explicit_zero_data reset
#pragma force_active reset

/// A matrix that is copied word by word and is 8 byte aligned on the stack.
union MatrixCopy {
  f32 mtx[3][4];
  f64 align;
};

struct Vec3Words {
  u32 w[3];
};

static inline f32 multiply(f32 a, f32 b) { return a * b; }
static inline f32 deg2rad(f32 d) { return multiply(d, 0.017453292f); }
static inline f32 rad2deg(f32 r) { return multiply(r, 57.295776f); }

static inline f32 randomStep() {
  return deg2rad((f32)Object_getRaceinfoRandom()->nextU32(12));
}

static inline f32 vecLength(const EGG::Vector3f& v) {
  return EGG::Math<f32>::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline f32 calcAngle(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 d = a.dot(b);
  f32 c = vecLength(VEC3_fromCross(a, b));
  return EGG::Math<f32>::atan2(c, d);
}

static inline f32 calcAngleAbs(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 ang = calcAngle(a, b);
  return ang > 0.0f ? ang : -ang;
}

static inline u32 getNodeId(ModelDirector* model, const char* name) {
  nw4r::g3d::ResMdl mdl = model->getResMdl();
  return mdl.GetResNode(name).GetID();
}

static inline int getSanboId(ObjSanbo* self);

static inline void countSanboMissionHit(int id) {
  u16 objectId = id;
  MissionRaceView* race = (MissionRaceView*)System::RaceManager::spInstance;
  System::RaceConfig* config = System::RaceConfig::spInstance;
  if (config->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (int)*(const u16*)((const u8*)config + 0xb9e) == 5) {
    MissionModeView* mode = race->mMode;
    if ((int)objectId < 1 || mode->countsHit(objectId)) {
      mode->mHits++;
    }
  }
}

} // namespace

class ObjEggEffect : public EGG::Effect {
public:
  ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override {}
};

// Classes declared in reverse vtable order so MWCC emits exact .data vtable layout:
// ObjSanbo (1DB08), SanboBody (1DBF8), SanboHead (1DCEC), SanboPiece (1DDE0).

class SanboPiece : public ObjectCollidable {
public:
  SanboPiece(const System::MapdataGeoObj& geo, const char* name);
  ~SanboPiece() override;

  void onStart() override;
  void update() override;
  const char* getShadowModelName() const override;
  void loadCollision() override {}
  void updateShadow() override;

  virtual void launch(const EGG::Vector3f* push, const EGG::Vector3f* speed);
  virtual void reset();

  s32 mState;              // 0xB0
  EGG::Vector3f mVel;      // 0xB4
  EGG::Vector3f mOrigPos;  // 0xC0
  EGG::Vector3f mRotVel;   // 0xCC
  EGG::Vector3f mRot;      // 0xD8
  EGG::Matrix34f mBaseMtx; // 0xE4
};
static_assert(sizeof(SanboPiece) == 0x114);

class SanboHead : public SanboPiece {
public:
  explicit SanboHead(const System::MapdataGeoObj& geo);
  ~SanboHead() override;

  const char* getSubFileName() const override;
  const char* getName() const override;
};

class SanboBody : public SanboPiece {
public:
  explicit SanboBody(const System::MapdataGeoObj& geo);
  ~SanboBody() override;

  const char* getSubFileName() const override;
  const char* getName() const override;
};

inline const char* SanboBody::getName() const { return "sanbo_body"; }
inline const char* SanboBody::getSubFileName() const { return "sanbo_body"; }
inline const char* SanboHead::getName() const { return "sanbo_head"; }
inline const char* SanboHead::getSubFileName() const { return "sanbo_head"; }
inline const char* SanboPiece::getShadowModelName() const { return "sanbo-shadow"; }

class ObjSanbo : public ObjectCollidable {
public:
  explicit ObjSanbo(const System::MapdataGeoObj& geo);
  ~ObjSanbo() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override;
  void loadAnimations() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                               ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) override;

  virtual s32 vfEC();

  void resetTimers();
  void updateRail();
  void updateState();
  void alignToGround();
  void playMoveAnim();
  void playDamageAnim();
  void breakApart(const EGG::Vector3f* push, const EGG::Vector3f* speed);
  void revive();

  void setPosX(f32 x) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.x = x;
  }
  void setPosZ(f32 z) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.z = z;
  }
  void setPosXZ(const EGG::Vector3f& v) {
    setPosX(v.x);
    setPosZ(v.z);
  }

  SanboPiece* mHead;      // 0xB0
  SanboPiece* mBodies[3]; // 0xB4
  s32 mState;                // 0xC0
  s32 mRailWaitState;        // 0xC4
  s32 mRailWaitTimer;        // 0xC8
  u32 _cc;                   // 0xCC
  f32 mVelY;                 // 0xD0
  u32 _d4;                   // 0xD4
  EGG::Vector3f mUp;         // 0xD8
  EGG::Vector3f mForward;    // 0xE4
  u8 _f0;                    // 0xF0
  s32 mDamageTimer;          // 0xF4
  s32 mReviveWaitTimer;      // 0xF8
  s32 mReviveAnimTimer;      // 0xFC
  ObjEggEffect* mEffect;     // 0x100
  bool mCanRumble;           // 0x104
};
static_assert(sizeof(ObjSanbo) == 0x108);

static const char sAnimMove[] __attribute__((aligned(4))) = "move";
static const char sAnimDamage[] __attribute__((aligned(4))) = "damage";
static const char sAnimRevive[] __attribute__((aligned(4))) = "revive";

static inline void linkSanboAnimations(ObjSanbo* self) {
  AnmType types[3];
  const char* names[3] = {sAnimMove, sAnimDamage, sAnimRevive};
  types[0] = ANM_TYPE_CHR;
  types[1] = ANM_TYPE_CHR;
  types[2] = ANM_TYPE_CHR;
  u8 blends[3] = {1, 1, 1};
  self->linkAnimations(names, types, 3, blends);
}

inline u32 ObjSanbo::getPropertiesBitfield() { return PROPERTY_UPDATE; }
inline s32 ObjSanbo::vfEC() { return 3; }

namespace {
static const f32 kAnimRate[1] = {1.0f};
static inline int getSanboId(ObjSanbo* self) { return self->getId(); }
static inline void resetSanboBodies(ObjSanbo* self) {
  for (int i = 0; i < 3; i++) {
    self->mBodies[i]->reset();
  }
}
} // namespace

ObjSanbo::ObjSanbo(const System::MapdataGeoObj& geo) : ObjectCollidable(geo, "sanbo") {
  mEffect = new ObjEggEffect("rk_sanbo");

  mHead = new SanboHead(*mGobj);
  f32 farDist = (f32)(getParameter()->data.ClipFar * 10);
  ClipInfo* clip = ClipInfoManager::spInstance->insert(
      &mHead->mPosition, false, ClipInfoManager::AREA_CLIP_DISABLE_AND_RECALCULATE, 0, -1,
      300.0f, 0.0f, farDist);
  mHead->mClipInfo = clip;
  mHead->loadModels();

  for (int i = 0; i < 3; i++) {
    mBodies[i] = new SanboBody(*mGobj);
    farDist = (f32)(getParameter()->data.ClipFar * 10);
    clip = ClipInfoManager::spInstance->insert(
        &mBodies[i]->mPosition, false, ClipInfoManager::AREA_CLIP_DISABLE_AND_RECALCULATE, 0, -1,
        300.0f, 0.0f, farDist);
    mBodies[i]->mClipInfo = clip;
    mBodies[i]->loadModels();
  }
}

ObjSanbo::~ObjSanbo() {}

void ObjSanbo::onStart() {
  mUp = RKSystem_ey;
  _f0 = 0;
  mDamageTimer = 0;
  mReviveAnimTimer = 0;
  const EGG::Vector3f& rot = getRotation();
  EGG::Matrix34f rm;
  rm.makeR(rot);
  mForward = getColumn__5FieldFRCQ23EGG9Matrix34fi(rm, 2);
  mForward.normalise();
  mState = 0;
  mRailWaitState = 0;
  mModel->mAnmDirector->play(0, 0.0f, kAnimRate[0]);
  linkSound(0);
  mCanRumble = true;
  mRail->init(0, 0.0f);
  mHead->onStart();
  for (int i = 0; i < 3; i++) {
    mBodies[i]->onStart();
  }
}

void ObjSanbo::resetTimers() {
  mDamageTimer = 0;
  mReviveAnimTimer = 0;
}

void ObjSanbo::update() {
  if (mRailWaitState == 0) {
    if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
      mRailWaitState = 1;
      mRailWaitTimer = mRail->getCurPoint().settings[0];
    }
    Field::RailInterpolator* rail = mRail;
    f32 two, velY, nextVelY, nextY, px, py, pz;
    velY = mVelY;
    two = 2.0f;
    u16 fl = mDirtyFlags;
    px = rail->getCurPos().x;
    py = mPosition.y;
    nextVelY = velY - two;
    fl = fl | DIRTY_POSITION;
    mDirtyFlags = fl;
    nextY = nextVelY + py;
    mPosition.x = px;
    pz = rail->getCurPos().z;
    mPosition.z = pz;
    mVelY = nextVelY;
    mDirtyFlags = fl;
    mPosition.y = nextY;
    alignToGround();
  } else {
    mRailWaitTimer--;
    if (mRailWaitTimer == 0) {
      mRailWaitState = 0;
    }
  }
  updateState();
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    bool hide = isHiddenOnAllScreens(this);
    bool idle = (mState == 0 || mState == 1);
    bool broken = (mState == 1);
    if (idle && !hide) {
      mEffect->create();
    }
    if (broken || hide) {
      mEffect->fade();
    }
    if (mEffect->isAlive()) {
      mEffect->setPos(mPosition);
      mEffect->calc();
    }
  }
  mHead->update();
  mHead->updateModel();
  for (int i = 0; i < 3; i++) {
    mBodies[i]->update();
    mBodies[i]->updateModel();
  }
}

void ObjSanbo::updateRail() {
  if (mRailWaitState == 0) {
    if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
      mRailWaitState = 1;
      mRailWaitTimer = mRail->getCurPoint().settings[0];
    }
    setPosX(mRail->getCurPos().x);
    setPosZ(mRail->getCurPos().z);
    mVelY -= 2.0f;
    setPositionY(mVelY + getPositionY());
    alignToGround();
  } else {
    mRailWaitTimer--;
    if (mRailWaitTimer == 0) {
      mRailWaitState = 0;
    }
  }
}

void ObjSanbo::updateState() {
  switch (mState) {
  case 0:
    holdSoundLimited(0x247, 0.0f);
    break;
  case 1:
    mReviveWaitTimer--;
    if (mReviveWaitTimer != 0) break;
    mState = 2;
    setVisible(true);
    fn_1_27799C(getClipInfo());
    enableCollision();
    mHead->reset();
    resetSanboBodies(this);
    mModel->mAnmDirector->play(2, 0.0f, kAnimRate[0]);
    {
      f32 frames = mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->getFrameCount();
      mCanRumble = true;
      mReviveAnimTimer = (s32)frames;
    }
    break;
  case 2:
    mReviveAnimTimer--;
    if (mReviveAnimTimer != 0) break;
    mState = 0;
    mModel->mAnmDirector->playBlend(0, true, 0.0f, kAnimRate[0]);
    break;
  case 3:
    mDamageTimer--;
    if (mDamageTimer != 0) break;
    mState = 0;
    mModel->mAnmDirector->playBlend(0, true, 0.0f, kAnimRate[0]);
    break;
  }
}

void ObjSanbo::alignToGround() {
  Field::ColInfo col;
  Vec3Words to;
  Vec3Words from;
  f32 rad = 10.0f;
  to = *(Vec3Words*)&mUp;
  EGG::Vector3f up(0.0f, rad, 0.0f);
  EGG::Vector3f probe = Vec3_add(mPosition, up);
  if (Field::CourseModel::spInstance->checkSphereFull(probe, VEC_INFINITY, 0x20E80FFF, &col,
                                                      lbl_1_rodata_16FAC, rad, 0)) {
    mVelY = 0.0f;
    EGG::Vector3f hitPos = Vec3_add(mPosition, col.tangentOff);
    setPosition(hitPos);
    *(EGG::Vector3f*)&to = col.floorNrm;
  }
  from = *(Vec3Words*)&mUp;
  ((EGG::Vector3f*)&from)->normalise();
  ((EGG::Vector3f*)&to)->normalise();
  EGG::Vector3f diff = VEC3_sub(*(EGG::Vector3f*)&to, *(EGG::Vector3f*)&from);
  EGG::Vector3f step = Vec3_div(diff, sAlignRate);
  mUp = Vec3_add(mUp, step);
  mUp.normalise();
  setUpAndForward(mUp, mForward);
}

KartReaction ObjSanbo::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (kart->isGhost()) {
    if (!System::RaceConfig::spInstance->isTimeAttackReplay()) {
      return kartReaction;
    }
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    breakApart(&push, playerPointers_getSpeed(kart));
    if (mCanRumble) {
      fn_1_800C4(kart, false);
      mCanRumble = false;
    }
    break;
  case OBJECT_REACTION_4:
  case OBJECT_REACTION_6:
    if (mState != 3) {
      mModel->mAnmDirector->playBlend(1, true, 0.0f, kAnimRate[0]);
      mDamageTimer = 0x5A;
      mState = 3;
      startSoundLimited(0x249, 0.0f);
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjSanbo::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                       ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    if (item == nullptr) {
      updateMatrix();
      const EGG::Vector3f& a = getColumn__5FieldFRCQ23EGG9Matrix34fi(mTransform, 2);
      updateMatrix();
      const EGG::Vector3f& b = getColumn__5FieldFRCQ23EGG9Matrix34fi(mTransform, 2);
      EGG::Vector3f n = VEC3_fromNeg(b);
      breakApart(&a, &n);
    } else {
      breakApart(&itemSpeed, &item->mSpeed);
    }
    break;
  case OBJECT_REACTION_4:
  case OBJECT_REACTION_6:
    if (mState != 3) {
      mModel->mAnmDirector->playBlend(1, true, 0.0f, kAnimRate[0]);
      mDamageTimer = 0x5A;
      mState = 3;
      startSoundLimited(0x249, 0.0f);
    }
    break;
  }
  return itemReaction;
}

void ObjSanbo::playMoveAnim() {
  mModel->mAnmDirector->playBlend(0, true, 0.0f, kAnimRate[0]);
}

void ObjSanbo::playDamageAnim() {
  if (mState != 3) {
    mModel->mAnmDirector->playBlend(1, true, 0.0f, kAnimRate[0]);
    mDamageTimer = 0x5A;
    mState = 3;
    startSoundLimited(0x249, 0.0f);
  }
}

void ObjSanbo::breakApart(const EGG::Vector3f* push, const EGG::Vector3f* speed) {
  if (mState == 1) return;
  mState = 1;
  mDamageTimer = 0;
  mReviveAnimTimer = 0;
  mReviveWaitTimer = 0x12C;
  setVisible(false);
  getClipInfo()->hide();
  disableCollision();

  {
    u32 nodeId = getNodeId(mModel, "joint4");
    MatrixCopy mtxPos;
    mModel->mCurScnMdl->getScnMdl()->GetScnMtxPos(
        (nw4r::math::MTX34*)&mtxPos, nw4r::g3d::ScnObj::MTX_WORLD, nodeId);
    const EGG::Vector3f& col = getColumn__5FieldFRCQ23EGG9Matrix34fi(*(EGG::Matrix34f*)&mtxPos, 3);
    updateMatrix();
    MatrixCopy m;
    m = *(MatrixCopy*)&mTransform;
    m.mtx[0][3] = col.x;
    m.mtx[1][3] = col.y;
    m.mtx[2][3] = col.z;
    mHead->setTransformAndPosition(*(EGG::Matrix34f*)&m);
    mHead->launch(push, speed);
  }

  for (int i = 0; i < 3; i++) {
    union {
      char buf[16];
      f64 _align_buf;
    };
    snprintf(buf, 0x10, "joint%d", i + 1);
    u32 nodeId = getNodeId(mModel, buf);
    MatrixCopy mtxPos;
    mModel->mCurScnMdl->getScnMdl()->GetScnMtxPos(
        (nw4r::math::MTX34*)&mtxPos, nw4r::g3d::ScnObj::MTX_WORLD, nodeId);
    const EGG::Vector3f& col = getColumn__5FieldFRCQ23EGG9Matrix34fi(*(EGG::Matrix34f*)&mtxPos, 3);
    updateMatrix();
    MatrixCopy m;
    m = *(MatrixCopy*)&mTransform;
    m.mtx[0][3] = col.x;
    m.mtx[1][3] = col.y;
    m.mtx[2][3] = col.z;
    mBodies[i]->setTransformAndPosition(*(EGG::Matrix34f*)&m);
    mBodies[i]->launch(push, speed);
  }

  startSoundLimited(0x24A, 0.0f);
  countSanboMissionHit(getSanboId(this));
}

void ObjSanbo::revive() {
  setVisible(true);
  fn_1_27799C(getClipInfo());
  enableCollision();
  mHead->reset();
  for (int i = 0; i < 3; i++) {
    mBodies[i]->reset();
  }
  mModel->mAnmDirector->play(2, 0.0f, kAnimRate[0]);
  f32 frame = mModel->mAnmDirector->getActive(ANM_TYPE_CHR)->getFrameCount();
  mCanRumble = true;
  mReviveAnimTimer = (s32)frame;
}

SanboPiece::SanboPiece(const System::MapdataGeoObj& geo, const char* name)
    : ObjectCollidable(geo, name) {}

SanboPiece::~SanboPiece() {}

void SanboPiece::onStart() {
  setVisible(false);
  getClipInfo()->hide();
  mState = 0;
  mVel.x = 0.0f;
  mVel.y = 0.0f;
  mVel.z = 0.0f;
}

void SanboPiece::update() {
  if (mState == 1) {
    mVel.y -= 2.0f;
    EGG::Matrix34f rm __attribute__((aligned(8)));
    EGG::Matrix34f out __attribute__((aligned(8)));
    EGG::Vector3f sum = Vec3_add(mPosition, mVel);
    f32 rx = mRot.x + mRotVel.x;
    f32 ry = mRot.y + mRotVel.y;
    u16 fl = mDirtyFlags;
    f32 rz = mRot.z + mRotVel.z;
    f32 sz = sum.z;
    f32 sy = sum.y;
    f32 sx = sum.x;
    fl |= DIRTY_POSITION;
    mPosition.x = sx;
    mDirtyFlags = fl;
    mPosition.y = sy;
    mPosition.z = sz;
    mRot.x = rx;
    mRot.y = ry;
    mRot.z = rz;
    rm.makeR(mRot);
    mBaseMtx.multiplyTo(rm, out);
    out(0, 3) = mPosition.x;
    out(1, 3) = mPosition.y;
    out(2, 3) = mPosition.z;
    setTransformAndPosition(out);
  }
}

void SanboPiece::launch(const EGG::Vector3f* push, const EGG::Vector3f* speedVec) {
  mState = 1;
  setVisible(true);
  fn_1_27799C(getClipInfo());
  updateModel();

  EGG::Vector3f axis(0.0f, 0.0f, kAnimRate[0]);
  EGG::Vector3f dir = Vec3_add(VEC3_fromNeg(*push), *speedVec);
  EGG::Vector3f rotVec;
  dir.y = 0.0f;
  dir.normalise();

  EGG::Matrix34f ryMtx;
  EGG::Matrix34f rxMtx;
  EGG::Matrix34f rotMtx;
  f32 speed;

  f32 deg = rad2deg(calcAngleAbs(dir, axis));
  f32 sdeg = (push->x >= 0.0f) ? -deg : deg;

  rotVec.set(0.0f, deg2rad((-90.0f + sdeg) + Object_getRaceinfoRandom()->nextF32(180.0f)), 0.0f);
  ryMtx.makeR(rotVec);

  rotVec.set(deg2rad(-(30.0f + Object_getRaceinfoRandom()->nextF32(30.0f))), 0.0f, 0.0f);
  rxMtx.makeR(rotVec);

  ryMtx.multiplyTo(rxMtx, rotMtx);

  f32 incoming = vecLength(*speedVec);
  f32 total = vecLength(*push);
  total += incoming;
  if (total < 30.0f) {
    speed = 30.0f;
  } else if (total < 100.0f) {
    speed = 50.0f;
  } else {
    speed = 100.0f;
  }

  mVel = Vec3_scale(rotMtx.multVector(axis), speed);
  mRotVel = Vec3_add(EGG::Vector3f(-0.10471976f, -0.10471976f, -0.10471976f),
                     EGG::Vector3f(randomStep(), randomStep(), randomStep()));

  switch (Object_getRaceinfoRandom()->nextU32(3)) {
  case 0: mRotVel.x = 0.0f; break;
  case 1: mRotVel.y = 0.0f; break;
  case 2: mRotVel.z = 0.0f; break;
  }

  mRot.set(0.0f, 0.0f, 0.0f);
  updateMatrix();
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 4; c++) {
      mBaseMtx(r, c) = mTransform(r, c);
    }
  }
  mOrigPos = mPosition;
}

void SanboPiece::reset() {
  mState = 0;
  setVisible(false);
  getClipInfo()->hide();
}

void SanboPiece::updateShadow() {
  ShadowModelDirector* model = mShadowModel;
  if (model && mState == 1) {
    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx(0, 3) = mPosition.x;
    mtx(1, 3) = mPosition.y;
    mtx(2, 3) = mPosition.z;
    mShadowModel->setMtx(mtx);
  } else {
    model->setPosition(mPosition);
  }
}

SanboHead::SanboHead(const System::MapdataGeoObj& geo) : SanboPiece(geo, "sanbo_head") {}

SanboHead::~SanboHead() {}

SanboBody::SanboBody(const System::MapdataGeoObj& geo) : SanboPiece(geo, "sanbo_body") {}

SanboBody::~SanboBody() {}

void ObjSanbo::loadAnimations() {
  linkSanboAnimations(this);
}

#pragma legacy_struct_alignment off
