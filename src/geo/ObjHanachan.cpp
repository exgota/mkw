// The Wigglers of Maple Treeway and of the tournament boss fight. A head and body segments hang on a simulated chain
// whose first point follows a route.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHanachan.cc
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Hanachan.hpp

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, and those of the first function last, so this one comes before
// the includes.
inline void retainObjHanachanDiagnostics() {
  const char* const resourceFile = "g3d_resfile_ac.h";
  const char* const alignmentError = "NW4R:Failed assertion !((u32)p & 0x1f)";
}

#define VEC3_DTOR_INLINE
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjHanachan.hpp"

#include "field/CourseModel.hpp"
#include "field/ObjectCollisionSphere.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartState.hpp"
#include "model/Light.hpp"

#include <nw4r/g3d/g3d_resmat.hpp>

extern "C" {
Light* ScnMgr_acquireLight();                     // a light for one model
/// Shakes the screens that show the object.
void startShake__13CameraManagerFP8ClipInfolll(void* cameraManager, ClipInfo* clipInfo, u32 strength, u32 type, u32 duration);
extern void* spInstance__13CameraManager;
extern bool lbl_1_bss_4AF8; // true while the effects stand still

/// Turns `v` around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s);
/// EGG::Effect::setMtx, which the header declares with another type.
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect& effect, const EGG::Matrix34f& mtx);

void fn_1_1E2FBC(HanachanChain* chain);                                       // starts the simulation
void fn_1_1E4034(HanachanChain* chain, u8 idx, const EGG::Vector3f& position); // moves a point
void fn_1_1E4168(HanachanChain* chain, u8 idx, const EGG::Vector3f& speed);    // sets the speed of a point
void fn_1_1E41F0(HanachanChain* chain, u8 idx, const EGG::Vector3f& force);    // pushes a point
void fn_1_1E4368(HanachanChain* chain, f32 gravity);
void fn_1_1E43CC(HanachanChain* chain, u8 idx, bool isFixed);
const EGG::Vector3f& fn_1_1E43FC(HanachanChain* chain, u8 idx); // position of a point
const EGG::Vector3f& fn_1_1E4468(HanachanChain* chain, u8 idx); // normal of the ground below a point
u8 fn_1_1E44B0(HanachanChain* chain, u8 idx);                   // shade of the ground below a point
f32 fn_1_1E44D4(HanachanChain* chain, u8 idx);                  // gravity at a point
void fn_1_1E4608(HanachanChain* chain);                         // one frame of the simulation

// Parameters of all simulated chains.
extern f32 lbl_1_data_14BE0;
extern f32 lbl_1_data_14BE8;
extern f32 lbl_1_data_14C04;
extern f32 lbl_1_bss_4BDC;
extern f32 lbl_1_bss_4BE0;
extern f32 lbl_1_bss_4BE4;
extern f32 lbl_1_bss_4BE8;
}

extern "C" {
/// Member function of the course model. The order of its arguments differs from the header.
bool checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
    Field::CourseModel* model, const EGG::Vector3f& position, const EGG::Vector3f& lastPosition, f32 radius,
    u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

/// Mixes two colours.
void fn_1_9E960(GXColor& dst, const GXColor& c1, const GXColor& c2, f32 t);
}


extern EGG::Vector3f VEC_INFINITY;
extern Field::ColInfoPartial* const gColInfo;
extern u32* const lbl_1_rodata_16FAC;

static f32 sShakePeriod = 6.0f;
static f32 sShakeAmplitude = 30.0f;
static f32 sJumpSpeed = 70.0f;
static f32 sGravity = 3.0f;
static f32 sFlashSpeed = 0.02f;
static u8 sRed = 255;
static f32 sHeadCollisionHeight = 330.0f;
static f32 sTailOffset = 80.0f;
f32 ObjHanachan::sScale = 3.0f;
static f32 sWalkAnimationRate = 0.0332f;
f32 sHanachanSwayAmplitude = 15.0f;
static f32 sSwayPeriod = 50.0f;
static f32 sSwayWaveLength = 4000.0f;
f32 sHanachanTurnAmplitude = 25.0f;
static f32 sTurnPeriod = 300.0f;
f32 sHanachanUnusedPeriod = 50.0f;
f32 sHanachanUnusedWaveLength = 4000.0f;
static s16 sTurnDuration = 80;
static u32 sShakeInterval = 15;
static f32 sChainParameterA = 0.15f;
static f32 sChainParameterB = 0.15f;
static f32 sChainParameterC = 2.0f;
static f32 sChainParameterD = 0.9f;
static f32 sChainParameterE = 1.0f;
static s32 sWaveInterval = 4;
static f32 sJumpAnimationRate = 3.0f;
static f32 sJumpAnimationRateStep = 0.03f;
static u8 sFadeStartFrame = 50;
static f32 sItemHitRadius = 380.0f;
static f32 sItemHitHeight = 250.0f;

f32 sHanachanUnused;
static f32 sChainParameterF;
static f32 sChainParameterG;
static f32 sChainGravity;

StatePtmfTrigger<ObjHanachan>::Entry ObjHanachan::sStates[2] = {
    {STATE_WALK, &ObjHanachan::enterWalk, &ObjHanachan::calcWalk},
    {STATE_WAIT, &ObjHanachan::enterWait, &ObjHanachan::calcWait},
};

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

static inline void setChannels(nw4r::ut::Color& color, u8 r, u8 g, u8 b, u8 a) {
  color.mChannels.r = r;
  color.mChannels.g = g;
  color.mChannels.b = b;
  color.mChannels.a = a;
}

static inline f32 cross(const EGG::Vector2f& p0, const EGG::Vector2f& p1, const EGG::Vector2f& p2) {
  return (p1.x - p0.x) * (p2.y - p0.y) - (p2.x - p0.x) * (p1.y - p0.y);
}

static inline f32 dot(const EGG::Vector2f& a, const EGG::Vector2f& b) { return a.x * b.x + a.y * b.y; }

static inline u32 getNodeId(ModelDirector* model, const char* name) {
  return model->getResMdl().GetResNode(name).GetID();
}

static inline f32 length(const EGG::Vector3f& v) { return EGG::Math<f32>::sqrt(v.squaredLength()); }

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }

void HanachanPart::loadModels() { Object::loadModels(ScnMgr_acquireLight()); }

void HanachanPart::onStart() {
  1.0f; // left over from a header function
  mJumpFrame = JUMP_FRAME_NONE;
  mIsIntangible = false;
  mHasFinishedJump = false;
  mHasFaded = false;
  setHitsBoostingKarts(false);
  mFlashFrame = COLOR_FRAME_NONE;
  setChannels(mColor, 0, 0, 0, 255);
  mFadeFrame = COLOR_FRAME_NONE;
  linkSound(0);
}

void HanachanPart::setHitsBoostingKarts(bool hits) { mHitsBoostingKarts = hits; }

void HanachanPart::update() {
  mHasFinishedJump = false;
  mHasFinishedFlash = false;
  mHasFinishedFade = false;
  if (mJumpFrame != JUMP_FRAME_NONE) {
    calcJump();
  }
  if (mHitFrame <= 60) {
    mHitFrame++;
  }
  if (mFlashFrame != COLOR_FRAME_NONE) {
    calcFlash();
  }
  if (mFadeFrame != COLOR_FRAME_NONE) {
    calcFade();
  }
}

KartReaction HanachanPart::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                       ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (mIsIntangible) {
    return kartReaction;
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      fn_1_800C4(kart, true);
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      fn_1_800C4(kart, true);
      startJump();
    }
    break;
  default:
    if (!kart->isGhost() || System::RaceConfig::spInstance->isTimeAttackReplay()) {
      mIsHit = true;
    }
    if (mHitsBoostingKarts) {
      Kart::KartState* state = kart->kartState();
      if (state->on(Kart::KART_FLAG_STH_64) || state->on(Kart::KART_FLAG_STH_65)) {
        kartReaction = (KartReaction)0x1a;
      }
    }
    if (mHitsAllKarts) {
      kartReaction = (KartReaction)0x1a;
    }
    break;
  }
  return kartReaction;
}

ItemReaction HanachanPart::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                           ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  bool isBomb = false;
  if (item) {
    isBomb = item->mObjId == Item::OBJ_BOMB;
  }
  if (mIsIntangible || isBomb) {
    return itemReaction;
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      startJump();
    }
    break;
  case OBJECT_REACTION_4:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      startJump();
    }
    break;
  case OBJECT_REACTION_5:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      startJump();
    }
    break;
  case OBJECT_REACTION_6:
    if (mJumpFrame == JUMP_FRAME_NONE) {
      startJump();
    }
    break;
  default:
    mIsHit = true;
    break;
  }
  return itemReaction;
}

// Shakes from side to side for a second after a kart touched it.
void HanachanPart::calcHitOffset() {
  if (mHitFrame >= 60) {
    copy(mHitOffset, lbl_802A4100);
    return;
  }
  f32 step = 1.0f / (60.0f / sShakePeriod);
  f32 amplitude = 1.0f - step * (mHitFrame / sShakePeriod);
  f32 offset = amplitude * (sShakeAmplitude * sinRad(6.2831855f * mHitFrame / sShakePeriod));
  copy(mHitOffset, Vec3_scale(getAxis(this, 0), offset));
}

void HanachanPart::applyHitOffset() {
  EGG::Vector3f position = Vec3_add(mHitOffset, mPosition);
  ModelDirector* model = mModel;
  EGG::Matrix34f mtx;
  model->getMtx(mtx);
  setColumn(mtx, 3, position);
  model->setMtx(mtx);
}

void HanachanPart::startJump() {
  disableCollision();
  mJumpFrame = 0;
  mLandFrame = 2.0f * sJumpSpeed / sGravity;
  mGroundY = mPosition.y;
  mHasLanded = false;
}

inline bool HanachanPart::isLanding(const EGG::Vector3f& offset, Field::ColInfo* colInfo) {
  EGG::Vector3f position = Vec3_add(mPosition, offset);
  bool isOnGround;
  bool isLanding;
  isOnGround = isLanding = false;
  if (Field::CourseModel::spInstance->checkSphereFull(position, VEC_INFINITY, 0x64ebdfff, colInfo, lbl_1_rodata_16FAC,
                                                      10.0f, 0) &&
      mJumpFrame > 5) {
    isOnGround = true;
  }
  if (isOnGround && !mHasLanded) {
    isLanding = true;
  }
  return isLanding;
}

inline bool HanachanPart::isLandingAgain(const EGG::Vector3f& offset) {
  EGG::Vector3f position = Vec3_add(mPosition, offset);
  bool isOnGround;
  bool isLanding;
  isOnGround = isLanding = false;
  if (checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
          Field::CourseModel::spInstance, position, VEC_INFINITY, 10.0f, 0x64ebdfff, gColInfo, lbl_1_rodata_16FAC, 0) &&
      mJumpFrame > mLandFrame + 5) {
    isOnGround = true;
  }
  if (isOnGround && mHasLanded) {
    isLanding = true;
  }
  return isLanding;
}

void HanachanPart::calcJump() {
  f32 y;
  mJumpFrame++;
  if (mHasLanded) {
    y = calcParabola__7ObjectsFUlff(0.5f * sJumpSpeed, mJumpFrame - mLandFrame, sGravity);
  } else {
    y = calcParabola__7ObjectsFUlff(sJumpSpeed, mJumpFrame, sGravity);
  }
  EGG::Vector3f offset(0.0f, y, 0.0f);
  Field::ColInfo colInfo;
  if (isLanding(offset, &colInfo)) {
    y = 0.0f;
    mGroundY = mPosition.y + colInfo.tangentOff.y;
    mHasLanded = true;
    mLandFrame = mJumpFrame;
    if (!isHiddenOnAllScreens(this)) {
      startSmoke();
    }
  } else if (isLandingAgain(offset)) {
    mJumpFrame = JUMP_FRAME_NONE;
    enableCollision();
    copy(mHitOffset, lbl_802A4100);
    mHasFinishedJump = true;
    mHasLanded = false;
    return;
  }
  copy(mHitOffset, EGG::Vector3f(0.0f, y, 0.0f));
}

void HanachanPart::startSmoke() {
  if (isHead()) {
    return;
  }
  EGG::Matrix34f mtx;
  u32 nodeId = getNodeId(mModel, "skl_root");
  mModel->mCurScnMdl->getScnMdl()->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, nodeId);
  EGG::Effect effect("rk_hanaSmk", 0);
  effect.create();
  setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(effect, mtx);
  effect.calc();
  startNewSoundLimited(0x26c, 0.0f);
}

void HanachanPart::startFlash() {
  mFlashFrame = 0;
  setChannels(mColor, 0, 0, 0, 255);
}

void HanachanPart::calcFlash() {
  mFlashFrame++;
  f32 t = sFlashSpeed * mFlashFrame;
  if (t >= 1.0f) {
    mFlashFrame = COLOR_FRAME_NONE;
    mHasFinishedFlash = true;
    setChannels(mColor, 255, 0, 0, 255);
    setColor(mColor);
  } else {
    nw4r::ut::Color black;
    nw4r::ut::Color red;
    setChannels(black, 0, 0, 0, 255);
    setChannels(red, 255, 0, 0, 255);
    fn_1_9E960(mColor.mChannels, black.mChannels, red.mChannels, t);
    setColor(mColor);
  }
}

void HanachanPart::startFade() {
  mFadeFrame = 0;
  setChannels(mColor, sRed, 0, 0, 255);
}

void HanachanPart::calcFade() {
  mFadeFrame++;
  f32 t = sFlashSpeed * mFadeFrame;
  if (t >= 1.0f) {
    mFadeFrame = COLOR_FRAME_NONE;
    mHasFinishedFade = true;
    mHasFaded = true;
    setChannels(mColor, 0, 0, 0, 255);
    setColor(mColor);
  } else {
    nw4r::ut::Color black;
    nw4r::ut::Color red;
    setChannels(black, 0, 0, 0, 255);
    setChannels(red, sRed, 0, 0, 255);
    fn_1_9E960(mColor.mChannels, red.mChannels, black.mChannels, t);
    setColor(mColor);
  }
}

#pragma legacy_struct_alignment on
void HanachanPart::setModelColor(const nw4r::ut::Color& color, ModelDirector* model) {
  if (model->mCurScnMdl->getScnRfl()) {
    return;
  }
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    for (u32 j = 0; j < model->getResMdl().GetResMatNumEntries(); j++) {
      nw4r::g3d::ScnMdl::CopiedMatAccess access(model->mScnMdls[i]->getScnMdl(), j);
      nw4r::g3d::ResMatTevColor tevColor = access.GetResMatTevColorEx();
      tevColor.GXSetTevColor(GX_TEVREG1, color);
      tevColor.DCStore(false);
    }
  }
}
#pragma legacy_struct_alignment off

static inline void setCallbackNodeId(EGG::ScnMdlEx* scnMdl, u32 nodeId) {
  scnMdl->getScnMdlSimple()->SetScnMdlCallbackNodeID(nodeId);
}

static inline void setCallback(EGG::ScnMdlEx* scnMdl, nw4r::g3d::ICalcWorldCallback* callback) {
  scnMdl->getScnMdlSimple()->SetScnMdlCallback(callback);
}

HanachanHead::CalcWorldCallback::CalcWorldCallback(ModelDirector* model, ModelDirector* other, u32 nodeId,
                                                   HanachanHead* head)
    : ModelCalcBase(model, other), mHead(head) {
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    setCallbackNodeId(mModel->mScnMdls[i], nodeId);
    setCallback(mModel->mScnMdls[i], this);
    mModel->mScnMdls[i]->getScnMdlSimple()->EnableScnMdlCallbackTiming(nw4r::g3d::ScnObj::CALLBACK_TIMING_B);
  }
}

static bool areEffectsPaused() NEVER_INLINE;

void HanachanHead::CalcWorldCallback::ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                                                    nw4r::g3d::FuncObjCalcWorld* function) {
  EGG::Matrix34f mtx;
  manip->GetMtx(&mtx);
  if (!areEffectsPaused()) {
    mHead->calcBlowEffect(mtx);
    mHead->calcAngryEffect(mtx);
  }
}

static bool areEffectsPaused() { return lbl_1_bss_4AF8; }

HanachanHead::HanachanHead(const char* name) : HanachanPart(name, "\x93\xaa") {
  mBlowEffect = new EGG::Effect("rk_hanaBlow", 0xe);
  mAngryEffect = new EGG::Effect("rk_hanaPun", 0xe);
}

void HanachanHead::loadAngryModel() {
  retainObjHanachanDiagnostics();
  mAngryModel = new ModelDirector(12, getClipInfo(), 0);
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 1, "hanachan.brres");
  mAngryModel->load("hanachan_angry", file, ScnMgr_acquireLight());
  mAngryModel->linkAnimation(0, file, "head_walk", ANM_TYPE_CHR, true, nullptr, 9);
  mAngryModel->linkAnimation(1, file, "head_wait", ANM_TYPE_CHR, true, nullptr, 9);
  mAngryModel->linkAnimation(2, file, "head_wait2", ANM_TYPE_CHR, true, nullptr, 9);
  mAngryModel->linkAnimation(3, file, "hanachan_angry", ANM_TYPE_TEX_PAT, false, nullptr, 9);
  u32 nodeId = getNodeId(mModel, "skl_root");
  mCalcCallback = new CalcWorldCallback(mAngryModel, nullptr, nodeId, this);
}

void HanachanHead::loadCollision() { mCollision = new Field::ObjectCollisionSphere(150.0f, getSolidityCenter()); }

void HanachanHead::onStart() {
  HanachanPart::onStart();
  mAngryModel->setVisible(false);
  mIsAngry = false;
}

void HanachanHead::update() {
  HanachanPart::update();
  EGG::Matrix34f mtx;
  mModel->getMtx(mtx);
  EGG::Vector3f scale;
  mModel->getScale(scale);
  mAngryModel->setMtx(mtx);
  mAngryModel->setScale(scale);
  if (isHiddenOnAllScreens(this) || mIsAngry) {
    mBlowEffect->fade();
    mAngryEffect->fade();
  }
}

void HanachanHead::updateCollision() {
  EGG::Matrix34f mtx = getTransform();
  EGG::Vector3f position = Vec3_add(
      Vec3_add(mPosition, Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 1), sHeadCollisionHeight),
                                     mScale.y)),
      Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2), 100.0f), mScale.y));
  setColumn(mtx, 3, position);
  getCollision()->transform(mtx, mScale, VEC3_sub(mPosition, mLastPosition));
  copy(mLastPosition, mPosition);
}

// Steam comes out of the head in three puffs every 400 frames.
void HanachanHead::calcBlowEffect(const EGG::Matrix34f& mtx) {
  s32 frame = System::RaceManager::spInstance->timer % 400;
  bool isFirst = frame < 20;
  bool isSecond = frame >= 40 && frame < 60;
  bool isThird = frame >= 80 && frame < 230;
  if (mIsAngry && (isFirst || isSecond || isThird)) {
    mBlowEffect->create();
    mBlowEffect->setMtx(&mtx);
    mBlowEffect->calc();
    startNewSoundLimited(0x273, 0.0f);
  } else {
    mBlowEffect->followFade();
    mBlowEffect->setMtx(&mtx);
    mBlowEffect->calc();
  }
}

void HanachanHead::calcAngryEffect(const EGG::Matrix34f& mtx) {
  if (mIsAngry) {
    mAngryEffect->create();
    mAngryEffect->setMtx(&mtx);
    mAngryEffect->calc();
  } else {
    mAngryEffect->fade();
  }
}

void HanachanHead::playHitSound() { startSound(0x26e); }

void HanachanHead::playJumpSound() { startSound(0x26f); }

#pragma legacy_struct_alignment on
void HanachanBody::loadAnimations() {
  const char* names[3] = {"walk", "wait", mModelName};
  AnmType types[3] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_TEX_PAT};
  const u8 blends[3] = {true, true, false};
  linkAnimations(names, types, 3, blends);
}
#pragma legacy_struct_alignment off

void HanachanBody::onStart() {
  HanachanPart::onStart();
  mIsLast = false;
}

void HanachanBody::updateCollision() {
  if (!mIsLast) {
    ObjectCollidable::updateCollision();
    return;
  }
  EGG::Matrix34f mtx = getTransform();
  EGG::Vector3f position =
      Vec3_add(mPosition, Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2), sTailOffset), mScale.y));
  setColumn(mtx, 3, position);
  getCollision()->transform(mtx, mScale, VEC3_sub(mPosition, mLastPosition));
  copy(mLastPosition, mPosition);
}

ObjHanachan::ObjHanachan(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj), mPartCount(7), mBodyCount(6), mWalkSpeed(gobj.getSetting(0)) {
  initStates(this, sStates);
  mBodies = new HanachanBody*[mBodyCount];
  mParts = new HanachanPart*[mPartCount];
  mLinkLengths = new f32[mBodyCount];
  mDistances = new f32[mPartCount];
  mLastPositions = new EGG::Vector3f[mBodyCount];
  mMovedDistances = new f32[mBodyCount];

  mHead = new HanachanHead("BossHanachanHead");
  for (int i = 0; i < 1; i++) {
    mBodies[0] = new HanachanBody(gobj, "hanachan_body1");
    mBodies[1] = new HanachanBody(gobj, "hanachan_body2");
    mBodies[2] = new HanachanBody(gobj, "hanachan_body3");
    mBodies[3] = new HanachanBody(gobj, "hanachan_body4");
    mBodies[4] = new HanachanBody(gobj, "hanachan_body1");
    mBodies[5] = new HanachanBody(gobj, "hanachan_body2");
  }
  mParts[0] = mHead;
  for (int i = 1; i < mPartCount; i++) {
    mParts[i] = mBodies[i - 1];
  }
  for (int i = 0; i < mPartCount; i++) {
    mParts[i]->setScale(sScale);
  }

  mHead->init();
  mHead->loadAngryModel();
  for (int i = 0; i < mBodyCount; i++) {
    mBodies[i]->init();
    mBodies[i]->resizeEntity(sScale * mBodies[i]->getCollisionSizeX(), 0.0f);
  }

  if (mBodyCount == 4) {
    mLinkLengths[0] = 135.0f * sScale;
    mLinkLengths[1] = 185.0f * sScale;
    mLinkLengths[2] = 185.0f * sScale;
    mLinkLengths[3] = 175.0f * sScale;
  } else if (mBodyCount == 8) {
    mLinkLengths[0] = 135.0f * sScale;
    mLinkLengths[1] = 185.0f * sScale;
    mLinkLengths[2] = 185.0f * sScale;
    mLinkLengths[3] = 175.0f * sScale;
    mLinkLengths[4] = 185.0f * sScale;
    mLinkLengths[5] = 185.0f * sScale;
    mLinkLengths[6] = 185.0f * sScale;
    mLinkLengths[7] = 175.0f * sScale;
  } else if (mBodyCount == 6) {
    mLinkLengths[0] = 120.0f * sScale;
    mLinkLengths[1] = 170.0f * sScale;
    mLinkLengths[2] = 170.0f * sScale;
    mLinkLengths[3] = 160.0f * sScale;
    mLinkLengths[4] = 170.0f * sScale;
    mLinkLengths[5] = 170.0f * sScale;
  }
  mChain = new HanachanChain(mPartCount, mLinkLengths);
  mSpareChain = new HanachanChain(mPartCount, mLinkLengths);

  mDistances[0] = 0.0f;
  for (int i = 1; i < mPartCount; i++) {
    mDistances[i] = mDistances[i - 1] + mLinkLengths[i - 1];
  }
}

ObjHanachan::~ObjHanachan() {
  delete mChain;
  delete mSpareChain;
}

static inline u8 countWaitFrames(HanachanHead* head) {
  head->mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
  return head->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount();
}

void ObjHanachan::onStart() {
  initRail();
  mWaitAnimationFrames = countWaitFrames(mHead);
  initParts();
  mShouldWait = false;
  mSpeed = mWalkSpeed;
  _114 = 0;
  mSwayAmplitude = sHanachanSwayAmplitude;
  mLeftTurnFrame = 0;
  mRightTurnFrame = 0;
  mSavedLeftTurnFrames = 0;
  mSavedRightTurnFrames = 0;
  copy(mLastRailDirection, lbl_802A4148);
  mTurn = TURN_UNKNOWN;
  mLastTurn = TURN_UNKNOWN;
  mWaveFrame = -1;
  mWaveStart = 0;
  mWaveEnd = 0;
  mIsFading = false;
  if (mBodyCount == 4) {
    mTurnWaveLength = 3500.0f;
  } else if (mBodyCount == 8) {
    mTurnWaveLength = 7000.0f;
  } else if (mBodyCount == 6) {
    mTurnWaveLength = 5500.0f;
  }
  s32 last = mBodyCount - 1;
  mBodies[last]->mIsLast = true;
  initChain();
}

void ObjHanachan::update() {
  calcRail();
  calcState();
  calcParts();
  calcHits();
  if (hitsItems()) {
    hitItems();
  }
  calcLight();
}

bool ObjHanachan::hitsItems() { return false; }

void ObjHanachan::enterWalk() {
  startMoving();
  startWalkAnimations();
  mSwayAmplitude = sHanachanSwayAmplitude;
  _114 = 0;
  mShouldWait = false;
  mLeftTurnFrame = 0;
  mRightTurnFrame = 0;
  mSavedLeftTurnFrames = 0;
  mSavedRightTurnFrames = 0;
}

void ObjHanachan::calcWalk() {
  calcStop();
  calcWalkAnimation();
  mLastTurn = mTurn;
  mTurn = calcTurn();
  updateChainHead();
  calcTurnMotion();
  fn_1_1E4608(mChain);
  if (mStateFrames % sShakeInterval == 0) {
    startShake__13CameraManagerFP8ClipInfolll(spInstance__13CameraManager, mBodies[2]->getClipInfo(), 6, 2, 44);
    mBodies[mPartCount / 2]->startSoundLimited(0x26c, 0.0f);
  }
  mSwayAmplitude = sHanachanSwayAmplitude;
}

void ObjHanachan::enterWait() { startWaitAnimations(); }

void ObjHanachan::calcWait() {
  if (shouldStartMoving()) {
    mNextState = STATE_WALK;
  }
  calcWaitAnimations();
  updateChainHead();
  calcWaitMotion();
  fn_1_1E4608(mChain);
}

void ObjHanachan::exitWait() {}

void ObjHanachan::onRailPoint() {
  u16 frames = mRail->getCurPoint().settings[0];
  if (frames != 0) {
    mShouldWait = true;
    mWaitFrames = frames;
  }
}

void ObjHanachan::calcRail() {
  copy(mLastRailDirection, mRail->getCurTangentDir());
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
    onRailPoint();
  }
}

void ObjHanachan::calcParts() {
  EGG::Vector3f headPosition = fn_1_1E43FC(mChain, 0);
  EGG::Vector3f forward = mRail->getCurTangentDir();
  EGG::Vector3f headForward = getAxis(mParts[0], 2);
  if (followsRoute()) {
    copy(forward, interpolate(0.1f, headForward, forward));
  }
  setPartTransform(mParts[0], headPosition, fn_1_1E4468(mChain, 0), forward, 0);
  for (u8 i = 1; i < mPartCount; i++) {
    copy(mLastPositions[i - 1], mParts[i]->mPosition);
    EGG::Vector3f up = fn_1_1E4468(mChain, i);
    EGG::Vector3f previous = fn_1_1E43FC(mChain, i - 1);
    EGG::Vector3f position = fn_1_1E43FC(mChain, i);
    EGG::Vector3f direction = VEC3_sub(previous, position);
    direction.normalise2();
    setPartTransform(mParts[i], position, up, direction, i);
    mMovedDistances[i - 1] = length(VEC3_sub(mParts[i]->mPosition, mLastPositions[i - 1]));
  }
}

bool ObjHanachan::followsRoute() { return true; }

EGG::Vector3f ObjHanachan::interpolate(f32 t, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  return EGG::Vector3f(Vec3_add(from, Vec3_scale(VEC3_sub(to, from), t)));
}

void ObjHanachan::setPartTransform(HanachanPart* part, const EGG::Vector3f& position, const EGG::Vector3f& up,
                                   const EGG::Vector3f& forward, int idx) {
  EGG::Matrix34f mtx;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(up, forward, mtx);
  setColumn(mtx, 3, position);
  part->setTransformAndPosition(mtx);
}

void ObjHanachan::initRail() {
  mRail->init(0, 0.0f);
  mRail->setSpeed(mWalkSpeed);
}

void ObjHanachan::initParts() {
  mParts[0]->setPosition(mRail->getCurPos());
  EGG::Vector3f direction = mRail->getCurTangentDir();
  for (u8 i = 1; i < mPartCount; i++) {
    mParts[i]->setPosition(VEC3_sub(mParts[i - 1]->mPosition, Vec3_scale(direction, mLinkLengths[i - 1])));
    mParts[i]->setUpAndForward(RKSystem_ey, direction);
  }
  initAnimations();
}

static inline void startAnimation(HanachanHead* head) {
  head->mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  head->mAngryModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

static inline void startAnimation(HanachanBody* body) {
    body->mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
    body->mModel->getAnmDirector()->play(2, 0.0f, 0.0f);
}
void ObjHanachan::initAnimations() {
  for (u8 i = 0; i < mBodyCount; i++) {
    startAnimation(mBodies[i]);
  }
  startAnimation(mHead);
}

void ObjHanachan::initChain() {
  fn_1_1E2FBC(mChain);
  for (int i = 0; i < mPartCount; i++) {
    fn_1_1E4034(mChain, i, mParts[i]->mPosition);
  }
  setChainParameters(sChainParameterA, sChainParameterB, sChainParameterC, sChainParameterD, sChainParameterE,
                     sChainParameterF, sChainParameterG, sChainGravity);
}

void ObjHanachan::setChainParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 gravity) {
  lbl_1_data_14BE0 = a;
  lbl_1_bss_4BDC = b;
  lbl_1_bss_4BE0 = c;
  lbl_1_data_14BE8 = d;
  lbl_1_data_14C04 = e;
  lbl_1_bss_4BE4 = f;
  lbl_1_bss_4BE8 = g;
  fn_1_1E4368(mChain, gravity);
}

void ObjHanachan::updateChainHead() {
  fn_1_1E4034(mChain, 0, mRail->getCurPos());
  fn_1_1E4168(mChain, 0, lbl_802A4100);
  fn_1_1E41F0(mChain, 0, Vec3_scale(RKSystem_ey, fn_1_1E44D4(mChain, 0)));
  fn_1_1E43CC(mChain, 0, true);
}

void ObjHanachan::calcTurnMotion() {
  bool hasChanged = mTurn * mLastTurn < 0 && mTurn != mLastTurn;
  bool startsLeft = hasChanged && mTurn == TURN_LEFT;
  bool startsRight = hasChanged && mTurn == TURN_RIGHT;
  if (startsLeft) {
    mLeftTurnFrame = mStateFrames;
  } else if (startsRight) {
    mRightTurnFrame = mStateFrames;
  }
  if (mLeftTurnFrame != 0 && mStateFrames >= mLeftTurnFrame && mStateFrames < mLeftTurnFrame + sTurnDuration) {
    calcLeftTurnMotion(mStateFrames - mLeftTurnFrame);
  } else if (mRightTurnFrame != 0 && mStateFrames >= mRightTurnFrame &&
             mStateFrames < mRightTurnFrame + sTurnDuration) {
    calcRightTurnMotion(mStateFrames - mRightTurnFrame);
  } else {
    calcDefaultMotion();
  }
}

void ObjHanachan::calcDefaultMotion() { calcSideMotion(mSwayAmplitude, mStateFrames, sSwayPeriod, sSwayWaveLength); }

void ObjHanachan::calcLeftTurnMotion(u32 frame) {
  calcSideMotion(sHanachanTurnAmplitude, frame, sTurnPeriod, mTurnWaveLength);
}

void ObjHanachan::calcRightTurnMotion(u32 frame) {
  calcSideMotion(-sHanachanTurnAmplitude, frame, sTurnPeriod, mTurnWaveLength);
}

// Moves the segments from side to side in a wave that runs along the body.
void ObjHanachan::calcSideMotion(f32 amplitude, u16 frame, f32 period, f32 waveLength) {
  for (int i = 1; i < mPartCount; i++) {
    f32 angle = 6.2831855f * (frame / period - mDistances[i] / waveLength);
    f32 offset = amplitude * sinRad(angle);
    EGG::Vector3f sideOffset;
    EGG::Vector3f side;
    1.1920929e-07f; // left over from a header function
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(getAxis(mParts[i], 2), side, 1.5707964f);
    sideOffset.x = side.x * offset;
    sideOffset.y = side.y * offset;
    sideOffset.z = side.z * offset;
    if (followsRoute()) {
      fn_1_1E4034(mChain, i, Vec3_add(mParts[i]->mPosition, sideOffset));
    }
    EGG::Vector3f speed = Vec3_fromScale(side, 6.2831855f * amplitude / period * cosRad(angle));
    fn_1_1E4168(mChain, i, speed);
  }
}

void ObjHanachan::calcStop() {
  if (mShouldWait) {
    saveTurnFrame();
    setSpeed(0.0f);
    mNextState = STATE_WAIT;
  }
}

bool ObjHanachan::shouldStartMoving() { return mStateFrames > mWaitFrames; }

int ObjHanachan::calcTurn() {
  int turn = TURN_NONE;
  EGG::Vector2f current(mRail->getCurTangentDir().x, mRail->getCurTangentDir().z);
  EGG::Vector2f last(mLastRailDirection.x, mLastRailDirection.z);
  EGG::Vector2f origin(0.0f, 0.0f);
  current.normalise2();
  last.normalise2();
  if (dot(current, last) < 0.9995f) {
    if ((last.x - origin.x) * (current.y - origin.y) - (current.x - origin.x) * (last.y - origin.y) < 0.0f) {
      turn = TURN_LEFT;
    } else {
      turn = TURN_RIGHT;
    }
  }
  return turn;
}

void ObjHanachan::startWalkAnimations() {
  for (int i = 0; i < mBodyCount; i++) {
    mBodies[i]->playAnimation(0);
    f32 rate = (80 + i * 6) / 80.0f;
    mBodies[i]->setAnimationRate(rate);
  }
  mHead->playAnimation(0);
}

void ObjHanachan::calcWalkAnimation() {
  for (int i = 0; i < mBodyCount; i++) {
    if (mStateFrames == 80) {
      mBodies[i]->setAnimationRate(1.0f);
    } else if (mStateFrames > 80) {
      mBodies[i]->setAnimationRate(sWalkAnimationRate * mMovedDistances[i]);
    }
  }
  mHead->setAnimationRate(mMovedDistances[0] * sWalkAnimationRate);
}

void ObjHanachan::startWaitAnimations() {
  mHead->playAnimation(1);
  mHead->setAnimationRate(1.0f);
}

void ObjHanachan::calcWaitAnimations() {
  u32 frame;
  u32 lastFrame;
  for (int i = 0; i < mBodyCount; i++) {
    if (isInFrame(i * 4)) {
      mBodies[i]->playAnimation(1);
      mBodies[i]->setAnimationRate(1.0f);
    }
  }
  frame = mStateFrames;
  if (frame == getWaitAnimationFrame()) {
    mHead->playAnimation(2);
  }
  lastFrame = mStateFrames;
  if (lastFrame == getWaitAnimationFrame() + mWaitAnimationFrames) {
    mHead->playAnimation(1);
  }
}

u16 ObjHanachan::getWaitAnimationFrame() { return 60; }

void ObjHanachan::calcWaitMotion() {
  if (mSavedLeftTurnFrames != 0 && mStateFrames <= sTurnDuration - mSavedLeftTurnFrames) {
    calcLeftTurnMotion(mSavedLeftTurnFrames + mStateFrames);
  } else if (mSavedRightTurnFrames != 0 && mStateFrames <= sTurnDuration - mSavedRightTurnFrames) {
    calcRightTurnMotion(mSavedRightTurnFrames + mStateFrames);
  } else {
    calcSway();
  }
}

void ObjHanachan::calcSway() {
  if (mSwayAmplitude >= 0.0f) {
    mSwayAmplitude -= 0.25f;
  } else {
    mSwayAmplitude += 0.25f;
  }
  if (fabsf(mSwayAmplitude) <= 1.0f) {
    mSwayAmplitude = 0.0f;
  }
  calcDefaultMotion();
}

void ObjHanachan::saveTurnFrame() {
  if (mLeftTurnFrame != 0 && mStateFrames >= mLeftTurnFrame && mStateFrames < mLeftTurnFrame + sTurnDuration) {
    mSavedLeftTurnFrames = mStateFrames - mLeftTurnFrame;
  } else if (mRightTurnFrame != 0 && mStateFrames >= mRightTurnFrame &&
             mStateFrames < mRightTurnFrame + sTurnDuration) {
    mSavedRightTurnFrames = mStateFrames - mRightTurnFrame;
  }
}

void ObjHanachan::calcHits() {
  calcPartHits();
  calcWave();
}

void ObjHanachan::calcLight() {
  for (int i = 0; i < mPartCount; i++) {
    u8 shade = fn_1_1E44B0(mChain, i);
    mParts[i]->getVisibleModel()->mLight->mShade = shade;
  }
}

void ObjHanachan::calcPartHits() {
  for (int i = 0; i < mBodyCount; i++) {
    if (mBodies[i]->mJumpFrame < 0) {
      if (mBodies[i]->mIsHit) {
        mBodies[i]->mHitFrame = 0;
        mHead->playHitSound();
      }
      mBodies[i]->calcHitOffset();
      mBodies[i]->mIsHit = false;
    }
  }
}

// When a segment is knocked up, the others follow one after the other.
void ObjHanachan::calcWave() {
  for (int i = 0; i < mPartCount; i++) {
    if (mParts[i]->mJumpFrame == 1 && mWaveFrame == -1) {
      mWaveFrame = 0;
      mWaveStart = i;
      if (mWaveStart <= mPartCount / 2) {
        mWaveEnd = mPartCount - 1;
      } else {
        mWaveEnd = 0;
      }
      mHead->playJumpSound();
      break;
    }
  }
  if (mWaveFrame == 0) {
    for (int i = 0; i < mPartCount; i++) {
      mParts[i]->mIsIntangible = true;
    }
  }
  if (mWaveFrame >= 0) {
    int step = mWaveFrame / sWaveInterval;
    if (mWaveFrame % sWaveInterval == 0) {
      int front = mWaveStart - step;
      if (front >= 0) {
        HanachanPart* part = mParts[front];
        if (part->mJumpFrame < 0) {
          part->startJump();
        }
      }
      int back = mWaveStart + step;
      if (back < mPartCount) {
        HanachanPart* part = mParts[back];
        if (part->mJumpFrame < 0) {
          part->startJump();
        }
      }
    }
    if (mParts[mWaveEnd]->mHasFinishedJump) {
      mWaveFrame = -1;
      mWaveStart = 0;
      mWaveEnd = 0;
      for (int i = 0; i < mPartCount; i++) {
        mParts[i]->mIsIntangible = false;
      }
    }
    if (mWaveFrame != -1) {
      mWaveFrame++;
    }
  }
}

void ObjHanachan::startMoving() { setSpeed(mWalkSpeed); }

void ObjHanachan::setSpeed(f32 speed) {
  mSpeed = speed;
  mRail->setSpeed(speed);
}

void ObjHanachan::startFlash() {
  for (int i = 0; i < mPartCount; i++) {
    mParts[i]->startFlash();
  }
}

void ObjHanachan::startFade() {
  for (int i = 0; i < mPartCount; i++) {
    if (sFadeStartFrame == mParts[i]->mJumpFrame && mIsFading) {
      mParts[i]->startFade();
    }
  }
}

void ObjHanachan::becomeAngry() {
  for (int i = 0; i < mPartCount; i++) {
    mParts[i]->becomeAngry();
  }
}

void ObjHanachan::becomeCalm() {
  for (int i = 0; i < mPartCount; i++) {
    mParts[i]->becomeCalm();
  }
}

void ObjHanachan::startJump() {
  if (!mParts[0]->mIsIntangible) {
    mParts[0]->startJump();
  }
  startJumpAnimations();
}

void ObjHanachan::startJumpAnimations() {
  for (int i = 0; i < mBodyCount; i++) {
    mBodies[i]->playAnimation(0);
    mBodies[i]->setAnimationRate(sJumpAnimationRate - sJumpAnimationRateStep * i);
  }
}

void ObjHanachan::calcJumpAnimations() {
  if (mCurrentState == STATE_WAIT) {
    for (int i = 0; i < mBodyCount; i++) {
      if (mBodies[i]->mHasLanded) {
        mBodies[i]->playAnimation(1);
        mBodies[i]->setAnimationRate(1.0f);
      }
    }
    if (mHead->mHasLanded) {
      mHead->playAnimation(1);
    }
  } else if (mCurrentState == STATE_WALK) {
    for (int i = 0; i < mBodyCount; i++) {
      if (mBodies[i]->mHasLanded) {
        mBodies[i]->playAnimation(0);
        mBodies[i]->setAnimationRate(1.0f);
      }
    }
    if (mHead->mHasLanded) {
      mHead->playAnimation(0);
    }
  }
}

void ObjHanachan::startColorChange() {
  mIsFading = true;
  startFlash();
}

bool ObjHanachan::calcBecomeAngry() {
  if (mHead->mHasFinishedFlash) {
    startJump();
    becomeAngry();
  }
  startFade();
  calcJumpAnimations();
  s32 last = mBodyCount - 1;
  bool isInProgress = !mBodies[last]->mHasFinishedFade;
  if (!isInProgress) {
    mIsFading = false;
  }
  return isInProgress;
}

bool ObjHanachan::calcBecomeCalm() {
  if (mHead->mHasFinishedFlash) {
    startJump();
    becomeCalm();
  }
  startFade();
  calcJumpAnimations();
  s32 last = mBodyCount - 1;
  return !mBodies[last]->mHasFinishedFade;
}

void ObjHanachan::hitItems() {
  for (int i = 1; i < mPartCount; i++) {
    EGG::Vector3f up = getAxis(mParts[i], 1);
    EGG::Vector3f position = Vec3_add(mParts[i]->mPosition, Vec3_scale(up, sItemHitHeight));
    if (i != mPartCount - 1) {
      f32 radius = sItemHitRadius;
      Item::ItemManager::spInstance->hitObjs(position, Item::OBJ_BOMB, radius);
    } else {
      f32 radius = 0.3f * sItemHitRadius;
      Item::ItemManager::spInstance->hitObjs(position, Item::OBJ_BOMB, radius);
    }
  }
}

// The linker kept the copies of this file.
__declspec(weak) void nw4r::g3d::ICalcWorldCallback::ExecCallbackC(nw4r::math::MTX34* mtxs, nw4r::g3d::ResMdl model,
                                                                   nw4r::g3d::FuncObjCalcWorld* function) {}

__declspec(weak) void nw4r::g3d::ICalcWorldCallback::ExecCallbackA(nw4r::g3d::ChrAnmResult* result,
                                                                   nw4r::g3d::ResMdl model,
                                                                   nw4r::g3d::FuncObjCalcWorld* function) {}
