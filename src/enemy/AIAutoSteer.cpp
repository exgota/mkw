// Steers the opponents around obstacles: looks ahead for objects and players, dodges them for a moment, and weaves
// about while the player has a certain effect.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include "util/State.hpp"

namespace Enemy {
struct AIControlBase;
}
extern "C" void KartAIBase_construct(void* self);

namespace Util {
// The constructor of the sequencer lies in another file under this name.
struct SequencerStorage {
  u8 storage[0x34];
  SequencerStorage() { KartAIBase_construct(this); }
};
template <>
class StateSequencer<Enemy::AIControlBase> : public SequencerStorage {
public:
  virtual ~StateSequencer() {}
  virtual void calc();
  virtual void vf_0x10();
  virtual void vf_0x14();
  void reset();
  void setNextState(State<Enemy::AIControlBase>*);
};
} // namespace Util

#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AIManager.hpp"
#include "field/MatrixUtil.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartState.hpp"

namespace Enemy {

/// What is in the way of a player.
struct AIObstacle {
  enum Type {
    TYPE_NONE = 0,
    TYPE_OBJECT = 1,
    TYPE_PLAYER = 2,
    TYPE_WAIT = 3, // drive on for a moment before steering
  };

  AIObstacle() { reset(); }
  void reset() {
    mPosition.setZero();
    mTarget.setZero();
    mObstacle.setZero();
    mWeight = 1.0f;
    field_0x28 = 1.0f;
    mType = TYPE_NONE;
  }

  EGG::Vector3f mPosition; // of the player
  EGG::Vector3f mTarget;   // 0x0c, where the player is heading
  EGG::Vector3f mObstacle; // 0x18
  f32 mWeight;             // 0x24, how strongly to steer
  f32 field_0x28;
  s32 mType;               // 0x2c
};

struct AIObstacleSearch;

} // namespace Enemy

extern "C" {
Enemy::AI* AiHolder_getPlayer(Enemy::AIManager* manager, s32 idx);
// The search of one player.
Enemy::AIObstacleSearch* fn_1_229C40(Enemy::AIObstacleSearches* searches, u8 playerIdx);
// Looks for objects and items on the way from the position to the target of `result`.
void fn_1_229D34(Enemy::AIObstacleSearch* search, Enemy::AIObstacle* result);
bool fn_1_234868(void* stuck); // is the player stuck?
}

namespace Enemy {

struct AIAutoSteer : public Util::StateSequencer<AIControlBase> {
  AIAutoSteer(const AIInfo& info);
  ~AIAutoSteer();
  virtual void init();
  virtual void update(DriveInfo& driveInfo);
  virtual void stateInitSearch();
  virtual void stateSearch();
  virtual void stateInitDodge();
  virtual void stateDodge();
  virtual void stateExitDodge();
  virtual void stateInitWait();
  virtual void stateWait();
  virtual void stateExitWait();
  virtual void stateInitPause();
  virtual void statePause();
  virtual void stateInitWeave();
  virtual void stateWeave();
  virtual void stateExitWeave();
  void restart();
  f32 calcSteering(const EGG::Vector3f& position, const EGG::Vector3f& target, const EGG::Vector3f& obstacle);
  f32 calcDodge(const EGG::Vector3f& position, const EGG::Vector3f& target, const EGG::Vector3f& obstacle);
  bool isWeaving();
  void searchPlayers(AIObstacle* result);
  bool isNear(const EGG::Vector3f& a, const EGG::Vector3f& b);

  void setNextState(Util::State<AIAutoSteer>* state) {
    Util::StateSequencer<AIControlBase>::setNextState(reinterpret_cast<Util::State<AIControlBase>*>(state));
  }

  Util::State<AIAutoSteer> mStateSearch;
  Util::State<AIAutoSteer> mStateDodge; // 0x64
  Util::State<AIAutoSteer> mStateWait;  // 0x90
  Util::State<AIAutoSteer> mStatePause; // 0xbc
  Util::State<AIAutoSteer> mStateWeave; // 0xe8
  AIInfo* mpInfo;                       // 0x114
  AIObstacleSearch* mpSearch;           // 0x118
  AIObstacle mObstacle;                 // 0x11c
  s32 mTimer;                           // 0x14c
  s32 mPhase;                           // 0x150
  s32 mNextPlayer;                      // 0x154
  bool mbIsSteering;                    // 0x158
  f32 mSteering;                        // 0x15c
};
static_assert(sizeof(AIAutoSteer) == 0x160);

static f32 sFarLookAhead = 1800.0f;
static f32 sWaitSteerFactor = 0.5f;
static f32 sSteering = 0.02f;
static f32 sDodgeFactor = 0.00004f;
static f32 sWeaveSteering = 0.015f;
static f32 sNearHorizontal = 800.0f;
static f32 sNearVertical = 300.0f;
static s16 sDodgeFrames = 8;
static s16 sStraightFrames = 8;
static s16 sWaitFrames = 12;
static s16 sWaitSteerFrames = 5;
static s16 sWeavePauseFrames = 20;
static s16 sWeavePauseRandomFrames = 40;
static s16 sWeaveSteerFrames = 10;
static s16 sWeaveSteerRandomFrames = 10;

AIAutoSteer::AIAutoSteer(const AIInfo& info) : mpInfo(const_cast<AIInfo*>(&info)), mpSearch(nullptr) {
  mStateSearch.setFunctions(this, &AIAutoSteer::stateInitSearch, &AIAutoSteer::stateSearch, nullptr);
  mStateDodge.setFunctions(this, &AIAutoSteer::stateInitDodge, &AIAutoSteer::stateDodge, &AIAutoSteer::stateExitDodge);
  mStateWait.setFunctions(this, &AIAutoSteer::stateInitWait, &AIAutoSteer::stateWait, &AIAutoSteer::stateExitWait);
  mStatePause.setFunctions(this, &AIAutoSteer::stateInitPause, &AIAutoSteer::statePause, nullptr);
  mStateWeave.setFunctions(this, &AIAutoSteer::stateInitWeave, &AIAutoSteer::stateWeave, &AIAutoSteer::stateExitWeave);
  reset();
}

AIAutoSteer::~AIAutoSteer() {}

void AIAutoSteer::init() {
  AIObstacleSearches* searches = AIManager::getInstance()->getObstacleSearches();
  u32 playerIdx = mpInfo->mpAI->getPlayerIdx();
  mpSearch = fn_1_229C40(searches, playerIdx);
  mTimer = 0;
  mPhase = 0;
  mNextPlayer = 0;
  mbIsSteering = false;
  mSteering = 0.0f;
  mObstacle.reset();
  setNextState(&mStateSearch);
}

void AIAutoSteer::update(DriveInfo& driveInfo) {
  calc();
  driveInfo.field_0x28 = mbIsSteering;
  driveInfo.field_0x20 = mSteering;
}

void AIAutoSteer::restart() { setNextState(&mStateSearch); }

f32 AIAutoSteer::calcSteering(const EGG::Vector3f& position, const EGG::Vector3f& target,
                              const EGG::Vector3f& obstacle) {
  static EGG::Vector3f up(0.0f, 1.0f, 0.0f);
  EGG::Vector3f direction = VEC3_sub(target, position);
  EGG::Vector3f diff = VEC3_sub(obstacle, target);
  EGG::Vector3f side;
  side = VEC3_fromCross(direction, up);
  if (side.dot(diff) < 0.0f) {
    return -sSteering;
  }
  return sSteering;
}

f32 AIAutoSteer::calcDodge(const EGG::Vector3f& position, const EGG::Vector3f& target,
                           const EGG::Vector3f& obstacle) {
  static EGG::Vector3f up(0.0f, 1.0f, 0.0f);
  EGG::Vector3f direction = VEC3_sub(target, position);
  EGG::Vector3f diff = VEC3_sub(obstacle, target);
  EGG::Vector3f side;
  side = VEC3_fromCross(direction, up);
  side.normalise2();
  f32 dot = side.dot(diff);
  if (dot < 0.0f) {
    return sDodgeFactor * __fabsf(dot);
  }
  f32 distance = __fabsf(dot);
  return -sDodgeFactor * distance;
}

bool AIAutoSteer::isWeaving() { return mpInfo->mpAI->kartState()->on(Kart::KART_FLAG_STH_92); }

void AIAutoSteer::searchPlayers(AIObstacle* result) {
  AI* self = mpInfo->mpAI;
  AIManager* manager = AIManager::getInstance();
  static const s32 sPlayersPerFrame = 2;
  s32 count = manager->getPlayerCount();
  s32 idx = mNextPlayer;
  EGG::Vector3f target = result->mTarget;
  for (s32 i = 0; i < sPlayersPerFrame; i++) {
    AI* ai = AiHolder_getPlayer(manager, idx);
    if (self != ai) {
      EGG::Vector3f position = ai->getPos();
      if (isNear(target, position)) {
        result->mObstacle = position;
        result->mType = AIObstacle::TYPE_PLAYER;
        break;
      }
    }
    idx++;
    idx = idx % count;
  }
  mNextPlayer = (mNextPlayer + sPlayersPerFrame) % count;
}

bool AIAutoSteer::isNear(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = b.x - a.x;
  if (x < -sNearHorizontal || x > sNearHorizontal) {
    return false;
  }
  f32 z = b.z - a.z;
  if (z < -sNearHorizontal || z > sNearHorizontal) {
    return false;
  }
  f32 y = b.y - a.y;
  if (y < -sNearVertical || y > sNearVertical) {
    return false;
  }
  return true;
}

void AIAutoSteer::stateInitSearch() {
  mbIsSteering = false;
  mSteering = 0.0f;
}

static f32 sSlowSpeed = 20.0f;
static f32 sFastSpeed = 60.0f;
static f32 sShortLookAhead = 500.0f;

void AIAutoSteer::stateSearch() {
  AI* ai = mpInfo->mpAI;
  Kart::KartMove* move = ai->kartMove();
  EGG::Vector3f position = ai->getPos();
  EGG::Vector3f direction = move->intVelDir();
  f32 ratio = (move->speed() - sSlowSpeed) / (sFastSpeed - sSlowSpeed);
  if (ratio > 1.0f) {
    ratio = 1.0f;
  } else if (ratio < 0.0f) {
    ratio = 0.0f;
  }
  EGG::Vector3f target = Vec3_add(position, Vec3_scale(direction, sShortLookAhead + ratio * (sFarLookAhead - sShortLookAhead)));
  mObstacle.reset();
  mObstacle.mPosition = position;
  mObstacle.mTarget = target;
  if (!fn_1_234868(ai->mpEngine->mpControl->mpStuck)) {
    if (ai->kartState()->on(Kart::KART_FLAG_MEGA) || ai->kartState()->on(Kart::KART_FLAG_STH_93)) {
      searchPlayers(&mObstacle);
    }
    fn_1_229D34(mpSearch, &mObstacle);
  }
  if (mObstacle.mType == AIObstacle::TYPE_OBJECT || mObstacle.mType == AIObstacle::TYPE_PLAYER) {
    setNextState(&mStateDodge);
  } else if (mObstacle.mType == AIObstacle::TYPE_WAIT) {
    setNextState(&mStateWait);
  } else if (isWeaving()) {
    setNextState(&mStateWeave);
  }
}

void AIAutoSteer::stateInitDodge() {
  mTimer = 0;
  mPhase = 0;
  mbIsSteering = true;
  if (mObstacle.mType == AIObstacle::TYPE_PLAYER) {
    mSteering = calcDodge(mObstacle.mPosition, mObstacle.mTarget, mObstacle.mObstacle);
  } else {
    mSteering = mObstacle.mWeight * calcSteering(mObstacle.mPosition, mObstacle.mTarget, mObstacle.mObstacle);
  }
  f32 steering = mSteering;
  if (steering > 0.1f) {
    steering = 0.1f;
  } else if (steering < -0.1f) {
    steering = -0.1f;
  }
  mSteering = steering;
}

void AIAutoSteer::stateDodge() {
  mTimer++;
  switch (mPhase) {
  case 0:
    if (mTimer > sDodgeFrames) {
      mPhase++;
      mTimer = 0;
    }
    break;
  case 1:
    mSteering = 0.0f;
    if (mTimer > sStraightFrames) {
      setNextState(&mStateSearch);
    }
    break;
  }
}

void AIAutoSteer::stateExitDodge() { mbIsSteering = false; }

void AIAutoSteer::stateInitWait() {
  mTimer = 0;
  mPhase = 0;
}

void AIAutoSteer::stateWait() {
  mTimer++;
  switch (mPhase) {
  case 0:
    mbIsSteering = false;
    if (mTimer > sWaitFrames) {
      mSteering = mObstacle.mWeight * calcSteering(mObstacle.mPosition, mObstacle.mTarget, mObstacle.mObstacle);
      mSteering *= sWaitSteerFactor;
      mTimer = 0;
      mPhase++;
    }
    break;
  case 1:
    mbIsSteering = true;
    if (mTimer > sWaitSteerFrames) {
      setNextState(&mStateSearch);
    }
    break;
  }
}

void AIAutoSteer::stateExitWait() { mbIsSteering = false; }

void AIAutoSteer::stateInitPause() {
  mTimer = 0;
  mbIsSteering = false;
}

void AIAutoSteer::statePause() {
  mTimer++;
  if (mTimer > sDodgeFrames + sStraightFrames) {
    setNextState(&mStateSearch);
  }
}

void AIAutoSteer::stateInitWeave() {
  mTimer = sWeavePauseFrames + AIManager::getInstance()->getRandU32(sWeavePauseRandomFrames);
  mPhase = 0;
  mSteering = sWeaveSteering;
  if (AIManager::getInstance()->getRandU32(2) == 0) {
    mSteering *= -1.0f;
  }
}

void AIAutoSteer::stateWeave() {
  mTimer--;
  switch (mPhase) {
  case 0:
    mbIsSteering = false;
    if (mTimer < 0) {
      mTimer = sWeaveSteerFrames + AIManager::getInstance()->getRandU32(sWeaveSteerRandomFrames);
      mSteering *= -1.0f;
      mPhase++;
    }
    break;
  case 1:
    mbIsSteering = true;
    if (mTimer < 0) {
      mTimer = sWeavePauseFrames + AIManager::getInstance()->getRandU32(sWeavePauseRandomFrames);
      mPhase = 0;
    }
    break;
  }
  if (!isWeaving()) {
    setNextState(&mStateSearch);
  }
}

void AIAutoSteer::stateExitWeave() { mbIsSteering = false; }

} // namespace Enemy

// Defined after the static vectors, so that they are registered.
inline EGG::Vector3f::~Vector3f() {}
