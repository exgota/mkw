// Piranha plant that turns towards a passing kart and snaps at the place it is heading for.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggMath.hpp>
#include <egg/math/eggVector.hpp>
#include "nw4r/g3d/g3d_calcworld.hpp"

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelCalc.hpp"

extern "C" {
extern const EGG::Vector3f RKSystem_ex;
s32 fn_1_272860(const EGG::Vector3f& position, f32 distance);
f32 crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const EGG::Vector3f&, const EGG::Vector3f&, const EGG::Vector3f&);
int snprintf(char*, unsigned long, const char*, ...);
}

// Inline in the library, so this file gets its own copy of the callback's vtable.
inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackA(nw4r::g3d::ChrAnmResult*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}
inline void nw4r::g3d::ICalcWorldCallback::ExecCallbackC(nw4r::math::MTX34*, nw4r::g3d::ResMdl,
                                                         nw4r::g3d::FuncObjCalcWorld*) {}

class PakkunHeadCallback;

class ObjPakkunF : public ObjectCollidable {
public:
  enum State { STATE_WAIT, STATE_ATTACK, STATE_DAMAGE };

  explicit ObjPakkunF(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  f32 getCollisionDiameter() const override;
  void loadAnimations() override;
  virtual u32 getAnimationCount();
  u32 getPropertiesBitfield() override { return 1; }
  void updateCollision() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  virtual void vff0();

  void updateWait();
  void updateAttack();
  void calcAttack();
  void updateDamage();
  void startWait();
  void startAttack(int playerIdx) NEVER_INLINE;
  void startDamage();

  State mState;            // 0xb0
  s32 mDelay;              // 0xb4
  bool mIsTimed;           // 0xb8
  s32 mTimer;              // 0xbc
  u32 mMouthNodeId;        // 0xc0
  PakkunHeadCallback* mCallback; // 0xc4
  u32 _c8;
  s32 mAttackFrame;       // 0xcc
  EGG::Vector3f mForward; // 0xd0
  f32 mAngle;             // 0xdc
  s32 mCooldown;          // 0xe0
  bool mCanSquash;        // 0xe4
};

/// Turns the head while the scene works out the positions of the bones.
class PakkunHeadCallback : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
public:
  PakkunHeadCallback(ModelDirector* model, ModelDirector* other, u32 nodeId, ObjPakkunF* plant);

  void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                     nw4r::g3d::FuncObjCalcWorld* function) override;

  ObjPakkunF* mPlant; // 0x0c
  f32 mAngle;         // 0x10
};

static f32 sAttackDistance = 2000.0f;
static int sCooldown = 600;
static int sMissionCooldown = 300;
static u32 sLastPlayerIdx = -1;

static EGG::Vector3f sHeadOffset(0.0f, 620.0f, 70.0f);
static EGG::Vector3f sAttackHeadOffset(0.0f, 160.0f, 550.0f);

ObjPakkunF::ObjPakkunF(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
}

static inline void linkAnimations(ObjPakkunF* plant) {
  const char* names[3] = {"attack", "damage", "wait"};
  AnmType types[3] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
  u8 blends[3] = {true, true, true};
  plant->linkAnimations(names, types, 3, blends);
}

static inline void linkAll(ObjPakkunF* plant) { linkAnimations(plant); }

static inline u32 getNodeId(ModelDirector* model, const char* name) {
  return model->getResMdl().GetResNode(name).GetID();
}

static inline void setCallbackNodeId(EGG::ScnMdlEx* scnMdl, u32 nodeId) {
  scnMdl->getScnMdlSimple()->SetScnMdlCallbackNodeID(nodeId);
}

static inline void setCallback(EGG::ScnMdlEx* scnMdl, nw4r::g3d::ICalcWorldCallback* callback) {
  scnMdl->getScnMdlSimple()->SetScnMdlCallback(callback);
}

inline PakkunHeadCallback::PakkunHeadCallback(ModelDirector* model, ModelDirector* other, u32 nodeId, ObjPakkunF* plant)
    : ModelCalcBase(model, other) {
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    setCallbackNodeId(mModel->mScnMdls[i], nodeId);
    setCallback(mModel->mScnMdls[i], this);
    mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
  }
  mPlant = plant;
  mAngle = 0.0f;
}

void ObjPakkunF::onStart() {
  mState = STATE_WAIT;
  mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
  char name[16];
  snprintf(name, sizeof(name), "mouth_under_end");
  mMouthNodeId = getNodeId(mModel, name);
  snprintf(name, sizeof(name), "skil_root");
  u32 nodeId = getNodeId(mModel, name);
  mCallback = new PakkunHeadCallback(mModel, nullptr, nodeId, this);
  if (MapObjManager::spInstance->mIsTimeTrial || MapObjManager::spInstance->mIsOnline) {
    mIsTimed = true;
    mDelay = mGobj->getSetting(0);
  } else {
    mIsTimed = false;
  }
  EGG::Matrix34f mtx = getTransform();
  mForward = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2);
  linkSound(0);
  mCooldown = 0;
  mCanSquash = true;
  sLastPlayerIdx = -1;
}

void ObjPakkunF::vff0() {}

#pragma push
#pragma opt_common_subs off
inline void ObjPakkunF::calcAttack() {
  --mTimer;
  ++mAttackFrame;
  if (!mTimer) {
    startWait();
  }
  AnmHolder* anm = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR);
  bool isFinished = anm->getFrame() >= anm->getFrameCount();
  if (isFinished) {
    mModel->getAnmDirector()->playBlend(2, true, 0.0f, 1.0f);
  }
  if (mAttackFrame < 5) {
    mCallback->mAngle = mAngle * (mAttackFrame * 0.2f);
  } else if (mAttackFrame > 35) {
    if (mAttackFrame > 40) {
      return;
    }
    mCallback->mAngle = mAngle * (1.0f - (mAttackFrame - 35) * 0.2f);
  }
}

void ObjPakkunF::update() {
  switch (mState) {
  case STATE_WAIT:
    updateWait();
    break;
  case STATE_ATTACK:
    calcAttack();
    break;
  case STATE_DAMAGE:
    updateDamage();
    break;
  }
  updateCollision();
  if (mCooldown > 0 && --mCooldown == 0) {
    sLastPlayerIdx = -1;
  }
}

void ObjPakkunF::updateWait() {
  if (mIsTimed) {
    if (--mDelay == 0) {
      startAttack(-1);
    }
  } else {
    int playerIdx = fn_1_272860(mPosition, sAttackDistance);
    if (playerIdx >= 0 && sLastPlayerIdx != playerIdx) {
      startAttack(playerIdx);
    }
  }
}

void ObjPakkunF::updateAttack() { calcAttack(); }
#pragma pop

void ObjPakkunF::updateDamage() {
  if (--mTimer == 0) {
    startWait();
    mModel->getAnmDirector()->playBlend(2, true, 0.0f, 1.0f);
  }
}

void ObjPakkunF::startWait() {
  mState = STATE_WAIT;
  if (mIsTimed) {
    mDelay = mGobj->getSetting(0);
  }
  mCanSquash = true;
}

static inline f32 crossLength(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  return EGG::Math<f32>::sqrt(cross.squaredLength());
}

void ObjPakkunF::startAttack(int playerIdx) {
  if (playerIdx >= 0) {
    Kart::KartObjectProxy* kart = (Kart::KartObjectProxy*)Kart::KartObjectManager::spInstance->getObject(playerIdx);
    EGG::Vector3f position = kart->getPos();
    EGG::Vector3f speed = *playerPointers_getSpeed(kart);
    EGG::Vector3f target = Vec3_add(position, Vec3_scale(speed, 20.0f));
    EGG::Vector3f dir = VEC3_sub(target, mPosition);
    dir.y = 0.0f;
    dir.normalise();
    f32 dot = dir.dot(mForward);
    f32 angle = EGG::Math<f32>::atan2(crossLength(dir, mForward), dot);
    mAngle = angle > 0.0f ? angle : -angle;
    bool isOtherSide = crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(target, mPosition, Vec3_add(mPosition, mForward)) > 0.0f;
    if (isOtherSide) {
      mAngle *= -1.0f;
    }
  }
  mState = STATE_ATTACK;
  mModel->getAnmDirector()->playBlend(0, true, 0.0f, 1.0f);
  mTimer = (int)mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount() + 60;
  mAttackFrame = 0;
}

void ObjPakkunF::startDamage() {
  if (mState != STATE_DAMAGE) {
    mState = STATE_DAMAGE;
    mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
    mTimer = 180;
  }
}

KartReaction ObjPakkunF::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f&) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    sLastPlayerIdx = kart->getPlayerIdx();
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
        System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
      mCooldown = sMissionCooldown;
    } else {
      mCooldown = sCooldown;
    }
    break;
  case OBJECT_REACTION_3:
  case OBJECT_REACTION_5:
    startDamage();
    if (mCanSquash) {
      fn_1_800C4(kart, false);
      mCanSquash = false;
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjPakkunF::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                         EGG::Vector3f&) {
  if (!item) {
    startDamage();
  }
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    startDamage();
  }
  return itemReaction;
}

void ObjPakkunF::updateCollision() {
  if (!mCollision) {
    return;
  }
  EGG::Matrix34f rotation, turn, combined, translation;
  EGG::Vector3f offset;
  f32 scale = mScale.x;
  EGG::Vector3f home = Vec3_scale(sHeadOffset, scale);
  EGG::Vector3f extended = Vec3_scale(sAttackHeadOffset, mScale.x);
  EGG::Vector3f world;
  if (mState == STATE_ATTACK) {
    if (mAttackFrame <= 10) {
      offset = home;
    } else if (mAttackFrame <= 20) {
      f32 t = (mAttackFrame - 10) * 0.1f;
      EGG::Vector3f a = Vec3_scale(extended, t);
      EGG::Vector3f b = Vec3_scale(home, 1.0f - t);
      EGG::Vector3f sum = Vec3_add(a, b);
      offset = sum;
    } else if (mAttackFrame <= 30) {
      f32 t = (mAttackFrame - 20) * 0.1f;
      EGG::Vector3f a = Vec3_scale(home, t);
      EGG::Vector3f b = Vec3_scale(extended, 1.0f - t);
      EGG::Vector3f sum = Vec3_add(a, b);
      offset = sum;
    } else {
      offset = home;
    }
  } else {
    offset = home;
  }
  rotation.makeR(getRotation());
  turn.makeIdentity();
  turn.setAxisRotation(RKSystem_ey, mAngle);
  rotation.multiplyTo(turn, combined);
  PSMTXMultVec(combined.mtx, (const Vec*)&offset, (Vec*)&world);
  translation.makeT(Vec3_add(mPosition, world));
  mCollision->transform(translation, mScale);
}

void PakkunHeadCallback::ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl,
                                             nw4r::g3d::FuncObjCalcWorld*) {
  EGG::Matrix34f mtx, turn, result;
  manip->GetMtx(&mtx);
  f32 angle = mAngle;
  turn.makeIdentity();
  turn.setAxisRotation(RKSystem_ex, angle);
  mtx.multiplyTo(turn, result);
  manip->SetMtx(&result);
}

f32 ObjPakkunF::getCollisionDiameter() const { return 1000.0f; }

#pragma legacy_struct_alignment on
// Two levels of inline functions decide the order of the arrays on the stack.
void ObjPakkunF::loadAnimations() { linkAll(this); }
#pragma legacy_struct_alignment off

u32 ObjPakkunF::getAnimationCount() { return 3; }

inline EGG::Vector3f::~Vector3f() {}
