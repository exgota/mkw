// Two competition opponents: one throws bone balls, the other throws bananas without end.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AIItem.hpp"
#include "enemy/AIManager.hpp"
#include "field/MatrixUtil.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartModel.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceConfig.hpp"

/// The part of the bone ball object that the opponent uses.
class ObjHoneBall {
public:
  void prepare(int mode, const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames);
  void spread(f32 frames);
  void launch();
  void remove();
  void setOwner(Kart::KartObjectProxy* owner);

  static ObjHoneBall* spInstance;
};

extern "C" {
Enemy::AI* AiHolder_getRealPlayer(Enemy::AIManager* manager, s32 idx);
f32 fn_1_2295B8(Enemy::AIManager* manager, f32 max); // random number
Audio::RaceActor* KartObjectProxy_getCharacterActor(Kart::KartObjectProxy* kart); // sound of the driver
void CharacterActor_playCharacterSoundConditional(Audio::RaceActor* actor, s32 type);

// Arms of the driver
void fn_1_2C258C(Kart::KartModel* model, bool right);             // starts the throw animation
bool fn_1_2C26F4(Kart::KartModel* model, bool right);             // does it run?
void fn_1_2C27B4(Kart::KartModel* model, bool right, f32 rate);   // sets its speed
bool fn_1_2C341C(Kart::KartModel* model, EGG::Matrix34f* matrix); // where the hand is
void fn_1_2C3AB4(Kart::KartModel* model);
}

namespace Enemy {

static f32 sFastRate = 1.5f;
static f32 sFastSpeed = 100.0f;

static s16 sItemWait = 30;
static f32 sIntroFrames = 180.0f;
static f32 sThrowRangeFront = 3500.0f;
static f32 sThrowRangeBehind = 6000.0f;
static f32 sThrowInterval = 90.0f;
static f32 sPauseMin = 20.0f;
static f32 sPauseRange = 30.0f;
static EGG::Vector3f sRightHand(150.0f, 150.0f, 0.0f);
static EGG::Vector3f sLeftHand(170.0f, 170.0f, 0.0f);
static f32 sHandSpeedFactor = 1.5f;
static f32 sSwingFrames = 30.0f;
static f32 sHoldFrames = 100.0f;
static f32 sHoldRate = 0.0f;
static f32 sReleaseRate = 1.0f;
static f32 sPrepareFrames = 60.0f;
static f32 sSpreadFrames = 30.0f;

static f32 sBananaTime = 180.0f;
static f32 sBananaWait = 120.0f;
static f32 sBananaRangeFront = 6000.0f;
static f32 sBananaRangeBehind = 5000.0f;
static f32 sBananaIntervalMin = 15.0f;
static f32 sBananaIntervalRange = 25.0f;

/// Throws bone balls at the first player.
struct AIControlHoneBall : public AIControlRace {
  AIControlHoneBall(const AIInfo& info);
  ~AIControlHoneBall();
  void init();
  void update();
  void onRaceStart();
  void initAfterManager();
  void onCpuGoal();
  bool isAllStopAfterGoal() { return true; }
  void stateInitRun();
  void stateRun();
  virtual void stateInitIntro();
  virtual void stateIntro();
  virtual void stateInitThrow();
  virtual void stateThrow();

  // Throws every item forwards.
  void calcItem();
  // The arm that throws: swings it back, holds it and lets go. Returns true when it is back.
  bool calcArm(s32& phase, f32& timer, bool right);
  // The balls: lets them appear at the hand, spread and fly. Returns true at the end.
  bool calcBall(s32& phase, f32& timer, const EGG::Vector3f& target, s32 right, bool start);

  Util::State<AIControlHoneBall> mStateThrow;
  Util::State<AIControlHoneBall> mStateIntro;
  ObjHoneBall* mpBall;         // 0xf0
  AI* mpTarget;                // 0xf4
  EGG::Vector3f mBallPosition; // 0xf8
  EGG::Vector3f mBallForward;  // 0x104
  f32 mTimer;                  // 0x110
  f32 mBallTimer;              // 0x114
  s32 mArmPhase;               // 0x118
  s32 mBallPhase;              // 0x11c
  s32 mItemPhase;              // 0x120
  s32 mItemTimer;              // 0x124
  bool mIsTargetInFront;       // 0x128
};
static_assert(sizeof(AIControlHoneBall) == 0x12c);

/// Gets one banana after the other and throws them at the first player.
struct AIControlBanana : public AIControlRace {
  AIControlBanana(const AIInfo& info);
  ~AIControlBanana();
  void init();
  void update();
  void initAfterManager();
  bool isAllStopAfterGoal() { return true; }
  void stateInitRun();
  void stateRun();
  virtual void stateInitThrow();
  virtual void stateThrow();

  // Hands out the next banana as soon as the last one is gone.
  void calcItem() {
    AI* ai = mpInfo->mpAI;
    u8 idx = ai->getPlayerIdx();
    Item::ItemPlayer* player = Item::ItemManager::spInstance->getPlayer(idx);
    if (player->mInventory.mItem == Item::ITEM_NONE && player->mRoulette.mState == 0 && Item::ItemManager::hasCapacity(Item::ITEM_BANANA)) {
      Item::ItemManager::spInstance->getPlayer(idx)->mInventory.setItem(Item::ITEM_BANANA, false);
    }
  }
  bool isTargetInRange();

  Util::State<AIControlBanana> mStateThrow;
  AI* mpTarget;   // 0xc4
  s32 mPhase;     // 0xc8
  f32 mTimer;     // 0xcc
  f32 mItemTimer; // 0xd0
};
static_assert(sizeof(AIControlBanana) == 0xd4);

static inline bool isInFront(const EGG::Vector3f& forward, const EGG::Vector3f& distance) {
  return forward.dot(distance) > 0.0f;
}

AIControlHoneBall::AIControlHoneBall(const AIInfo& info) : AIControlRace(info), mpBall(nullptr), mpTarget(nullptr) {
  mStateThrow.setFunctions(this, &AIControlHoneBall::stateInitThrow, &AIControlHoneBall::stateThrow, nullptr);
  mStateIntro.setFunctions(this, &AIControlHoneBall::stateInitIntro, &AIControlHoneBall::stateIntro, nullptr);
  reset();
}

AIControlHoneBall::~AIControlHoneBall() {}

void AIControlHoneBall::init() {
  AIControlRace::init();
  mTimer = 0.0f;
  mBallTimer = 0.0f;
  mArmPhase = 0;
  mBallPhase = 0;
  mItemPhase = 0;
  mItemTimer = 0;
  mIsTargetInFront = false;
  mpTarget = AiHolder_getRealPlayer(AIManager::getInstance(), 0);
  if (mpInfo->mpAI->isCPU()) {
    if (ObjHoneBall::spInstance) {
      mpBall = ObjHoneBall::spInstance;
      mpBall->setOwner(Kart::KartObjectManager::spInstance->getObject(mpInfo->mpAI->getPlayerIdx()));
    }
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
      stateInitIntro();
    }
    fn_1_2C3AB4(mpInfo->mpAI->kartModel());
  }
  mBallPosition.setZero();
  mBallForward.setZero();
}

void AIControlHoneBall::initAfterManager() {
  AIControlBase::initAfterManager();
  AIPathHandler::InitArg initArg;
  setCpuModeArg(initArg);
  mpPathHandler->init(initArg);
}

void AIControlHoneBall::onRaceStart() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    stateIntro();
  }
}

void AIControlHoneBall::onCpuGoal() {
  AIControlBase::onCpuGoal();
  if (mpBall) {
    mpBall->remove();
  }
  Kart::KartModel* model = mpInfo->mpAI->kartModel();
  if (fn_1_2C26F4(model, true)) {
    fn_1_2C27B4(model, true, 1.0f);
  } else if (fn_1_2C26F4(model, false)) {
    fn_1_2C27B4(model, false, 1.0f);
  }
}

void AIControlHoneBall::update() {
  AI* ai = mpInfo->mpAI;
  calc();
  DriveInfo* driveInfo = mpDriveInfo;
  driveInfo->field_0x00.setZero();
  driveInfo->field_0x0C = 0.0f;
  driveInfo->field_0x10 = 0.0f;
  driveInfo->field_0x14 = 1.0f;
  driveInfo->field_0x18 = 0.0f;
  driveInfo->field_0x20 = 0.0f;
  driveInfo->mbShouldStartDrift = false;
  driveInfo->mbShouldEndDrift = false;
  driveInfo->mbShouldReleaseMiniturbo = false;
  driveInfo->field_0x27 = 0;
  driveInfo->field_0x28 = false;
  if (ai->kartMove()->speed() > sFastSpeed) {
    mpDriveInfo->field_0x14 = sFastRate;
  } else {
    mpDriveInfo->field_0x14 = 1.0f;
  }
  setBasicDriveInfo_(*mpDriveInfo);
  doUpdate_(*mpDriveInfo);
}

#pragma push
#pragma inline_max_auto_size(2000)
void AIControlHoneBall::calcItem() {
  AI* ai = mpInfo->mpAI;
  switch (mItemPhase) {
  case 0:
    if (Item::ItemManager::spInstance->getPlayer(ai->getPlayerIdx())->mInventory.mItem != Item::ITEM_NONE && mItemTimer == 0) {
      mItemPhase++;
    }
    break;
  case 1: {
    AIItemBase* item = ai->mpEngine->mpItem;
    item->mbUseItem = true;
    item->mItemThrowDirection = AIItemBase::THROW_FORWARDS;
    mItemTimer = sItemWait;
    mItemPhase = 0;
    break;
  }
  }
  if (--mItemTimer < 0) {
    mItemTimer = 0;
  }
}

#pragma pop

bool AIControlHoneBall::calcArm(s32& phase, f32& timer, bool right) {
  Kart::KartModel* model = mpInfo->mpAI->kartModel();
  bool isReady = false;
  switch (phase) {
  case 0:
    timer -= 1.0f;
    if (timer < 0.0f) {
      fn_1_2C258C(model, right);
      timer = sSwingFrames;
      phase++;
    }
    break;
  case 1:
    timer -= 1.0f;
    if (timer < 0.0f) {
      if (fn_1_2C26F4(model, right)) {
        fn_1_2C27B4(model, right, sHoldRate);
      }
      isReady = true;
      timer = sHoldFrames;
      phase++;
    }
    break;
  case 2:
    timer -= 1.0f;
    if (timer < 0.0f) {
      if (fn_1_2C26F4(model, right)) {
        fn_1_2C27B4(model, right, sReleaseRate);
      }
      phase++;
    }
    break;
  }
  return isReady;
}

bool AIControlHoneBall::calcBall(s32& phase, f32& timer, const EGG::Vector3f& target, s32 right, bool start) {
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f forward = ai->kartMove()->intVelDir();
  Kart::KartModel* model = ai->kartModel();
  bool isDone = false;
  EGG::Matrix34f hand;
  if (fn_1_2C341C(model, &hand)) {
    f32 speed = ai->kartMove()->speed();
    EGG::Vector3f offset;
    if (right) {
      offset.y = sRightHand.y;
      offset.z = sRightHand.z;
      offset.x = sRightHand.x;
      offset.x += speed * sHandSpeedFactor;
      offset.y += speed * sHandSpeedFactor;
    } else {
      offset.y = sLeftHand.y;
      offset.z = sLeftHand.z;
      offset.x = sLeftHand.x;
      offset.x -= speed * sHandSpeedFactor;
      offset.y -= speed * sHandSpeedFactor;
    }
    PSMTXMultVec(hand, offset, mBallPosition);
  } else {
    mBallPosition = ai->getPos();
    mBallPosition.y += 150.0f;
  }
  mBallForward = Vec3_scale(forward, right ? 1.0f : -1.0f);
  switch (phase) {
  case 0:
    if (start) {
      mpBall->prepare(right != 0, &mBallForward, &mBallPosition, sPrepareFrames);
      mBallTimer = sPrepareFrames;
      phase++;
    }
    break;
  case 1:
    timer -= 1.0f;
    if (timer < 0.0f) {
      mpBall->spread(sSpreadFrames);
      timer = sSpreadFrames;
      phase++;
    }
    break;
  case 2:
    timer -= 1.0f;
    if (timer < 0.0f) {
      mpBall->launch();
      KartObjectProxy_getCharacterActor(ai)->startSoundLimited(0x320, 0.0f);
      CharacterActor_playCharacterSoundConditional(KartObjectProxy_getCharacterActor(ai), 6);
      s32 pause = AIManager::getInstance()->getRandU32(sPauseRange);
      timer = sPauseMin + pause;
      phase++;
    }
    break;
  case 3:
    timer -= 1.0f;
    if (timer < 0.0f) {
      phase++;
    }
    break;
  case 4:
    isDone = true;
    break;
  }
  return isDone;
}

void AIControlHoneBall::stateInitRun() {
  mTimer = 0.0f;
}

void AIControlHoneBall::stateRun() {
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f forward = ai->kartMove()->intVelDir();
  calcItem();
  if (mpTarget) {
    const EGG::Vector3f& position = ai->getPos();
    EGG::Vector3f distance = VEC3_sub(mpTarget->getPos(), position);
    f32 range;
    if (isInFront(forward, distance)) {
      range = sThrowRangeFront;
    } else {
      range = sThrowRangeBehind;
    }
    f32 length = EGG::Math<f32>::sqrt(distance.squaredLength());
    if (mTimer > sThrowInterval) {
      if (length < range && mpBall) {
        setNextState(reinterpret_cast<Util::State<AIControlBase>*>(&mStateThrow));
      }
    } else {
      mTimer += 1.0f;
    }
  }
}

void AIControlHoneBall::stateInitIntro() {
  mArmPhase = 0;
  mBallPhase = 0;
  mTimer = sIntroFrames;
  mBallTimer = 0.0f;
  mIsTargetInFront = false;
}

void AIControlHoneBall::stateIntro() {
  AI* ai = mpInfo->mpAI;
  ai->kartModel();
  EGG::Vector3f position = ai->getPos();
  EGG::Vector3f forward;
  PlayerPointers_getBodyFront(ai, &forward);
  forward *= 5000.0f;
  EGG::Vector3f target;
  target = VEC3_sub(position, forward);
  bool start = false;
  if (calcArm(mArmPhase, mTimer, mIsTargetInFront)) {
    start = true;
  }
  calcBall(mBallPhase, mBallTimer, target, mIsTargetInFront, start);
}

void AIControlHoneBall::stateInitThrow() {
  mArmPhase = 0;
  mBallPhase = 0;
  mTimer = 0.0f;
  mBallTimer = 0.0f;
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f forward = ai->kartMove()->intVelDir();
  const EGG::Vector3f& position = ai->getPos();
  EGG::Vector3f distance = VEC3_sub(mpTarget->getPos(), position);
  mIsTargetInFront = isInFront(forward, distance);
}

void AIControlHoneBall::stateThrow() {
  AI* ai = mpInfo->mpAI;
  ai->kartModel();
  bool start = false;
  if (calcArm(mArmPhase, mTimer, mIsTargetInFront)) {
    start = true;
  }
  if (calcBall(mBallPhase, mBallTimer, mpTarget->getPos(), mIsTargetInFront, start)) {
    setNextState(reinterpret_cast<Util::State<AIControlBase>*>(&mStateRun));
  }
  if (ai->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    mpBall->remove();
    setNextState(reinterpret_cast<Util::State<AIControlBase>*>(&mStateRun));
  }
}

AIControlBanana::AIControlBanana(const AIInfo& info) : AIControlRace(info), mpTarget(nullptr) {
  mStateThrow.setFunctions(this, &AIControlBanana::stateInitThrow, &AIControlBanana::stateThrow, nullptr);
  reset();
}

AIControlBanana::~AIControlBanana() {}

void AIControlBanana::init() {
  AIControlRace::init();
  mpTarget = AiHolder_getRealPlayer(AIManager::getInstance(), 0);
}

void AIControlBanana::initAfterManager() {
  AIControlBase::initAfterManager();
  AIPathHandler::InitArg initArg;
  setCpuModeArg(initArg);
  mpPathHandler->init(initArg);
}

void AIControlBanana::update() {
  AI* ai = mpInfo->mpAI;
  calc();
  DriveInfo* driveInfo = mpDriveInfo;
  driveInfo->field_0x00.setZero();
  driveInfo->field_0x0C = 0.0f;
  driveInfo->field_0x10 = 0.0f;
  driveInfo->field_0x14 = 1.0f;
  driveInfo->field_0x18 = 0.0f;
  driveInfo->field_0x20 = 0.0f;
  driveInfo->mbShouldStartDrift = false;
  driveInfo->mbShouldEndDrift = false;
  driveInfo->mbShouldReleaseMiniturbo = false;
  driveInfo->field_0x27 = 0;
  driveInfo->field_0x28 = false;
  if (ai->kartMove()->speed() > sFastSpeed) {
    mpDriveInfo->field_0x14 = sFastRate;
  } else {
    mpDriveInfo->field_0x14 = 1.0f;
  }
  setBasicDriveInfo_(*mpDriveInfo);
  doUpdate_(*mpDriveInfo);
}

bool AIControlBanana::isTargetInRange() {
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f forward = ai->kartMove()->intVelDir();
  const EGG::Vector3f& position = ai->getPos();
  EGG::Vector3f distance = VEC3_sub(mpTarget->getPos(), position);
  f32 range;
  if (isInFront(forward, distance)) {
    range = sBananaRangeFront;
  } else {
    range = sBananaRangeBehind;
  }
  if (EGG::Math<f32>::sqrt(distance.squaredLength()) < range) {
    return true;
  }
  return false;
}

void AIControlBanana::stateInitRun() {
  mTimer = 0.0f;
}

void AIControlBanana::stateRun() {
  if (mpTarget) {
    if (mTimer > sBananaWait) {
      if (isTargetInRange()) {
        setNextState(reinterpret_cast<Util::State<AIControlBase>*>(&mStateThrow));
      }
    } else {
      mTimer += 1.0f;
    }
  }
}

void AIControlBanana::stateInitThrow() {
  mPhase = 0;
  mTimer = 0.0f;
  mItemTimer = 0.0f;
}

void AIControlBanana::stateThrow() {
  AI* ai = mpInfo->mpAI;
  calcItem();
  switch (mPhase) {
  case 0: {
    EGG::Vector3f forward = ai->kartMove()->intVelDir();
    EGG::Vector3f distance = VEC3_sub(mpTarget->getPos(), ai->getPos());
    bool isFront = forward.dot(distance) > 0.0f;
    if (isFront) {
      AIItemBase* item = ai->mpEngine->mpItem;
      item->mbUseItem = true;
      item->mItemThrowDirection = AIItemBase::THROW_FORWARDS;
    } else {
      AIItemBase* item = ai->mpEngine->mpItem;
      item->mbUseItem = true;
      item->mItemThrowDirection = AIItemBase::THROW_BACKWARDS;
    }
    mItemTimer = sBananaIntervalMin + (u32)fn_1_2295B8(AIManager::getInstance(), sBananaIntervalRange);
    mPhase++;
    break;
  }
  case 1:
    mItemTimer -= 1.0f;
    if (mItemTimer < 0.0f) {
      mPhase = 0;
    }
    break;
  }
  mTimer += 1.0f;
  if (mTimer > 60.0f) {
    if (mTimer > sBananaTime || isTargetInRange()) {
      setNextState(reinterpret_cast<Util::State<AIControlBase>*>(&mStateRun));
    }
  }
}

} // namespace Enemy

inline EGG::Vector3f::~Vector3f() {}
