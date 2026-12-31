// The part of a racer that drives it: owns the driving, speed, item and look-at parts and switches
// between ready, race and goal.
#pragma legacy_struct_alignment off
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

#include "enemy/AIEngine.hpp"
static_assert(sizeof(Enemy::AIEngine) == 0x164);

#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIItem.hpp"
#include "enemy/AILookAt.hpp"
#include "enemy/AIManager.hpp"
#include "enemy/AIProbability.hpp"
#include "enemy/AISpeed.hpp"
#include "enemy/AITrickHandler.hpp"
#include "kart/KartMove.hpp"
#include "system/RaceManager.hpp"

extern "C" {
bool isBattle();
bool isMissionTournament();
bool isAwardsOrCredits();
bool isVs();
bool isOnline();
void RaceinfoPlayer_copyCPUInputs(System::RaceManagerPlayer* player, System::KPadRaceInputState* input); // hands the input on
void fn_1_2237AC(Enemy::AIItemBase* item);                                             // forgets the item


extern const f32 lbl_1_rodata_594; // 7, the middle of the raw stick values
}

namespace Enemy {


/// Drives in battles.
struct AIControlBattle : public AIControlBase {
  AIControlBattle(const AIInfo& info);
  u8 _60[0x1b8 - 0x60];
};

/// Throws bone balls, see AIControlSub.cpp.
struct AIControlHoneBall : public AIControlRace {
  AIControlHoneBall(const AIInfo& info);
  u8 _98[0x12c - 0x98];
};

/// Throws bananas, see AIControlSub.cpp.
struct AIControlBanana : public AIControlRace {
  AIControlBanana(const AIInfo& info);
  u8 _98[0xd4 - 0x98];
};

// Frame of the countdown at which the engine starts to rev, by the level of the start boost.
static s16 sStartFrames[] = {130, 999, 156, 150, 144, 138, 134};

static inline void handOver(AI* ai, System::KPadRaceInputState* input) {
  System::RaceManagerPlayer* player = System::RaceManager::spInstance->players[ai->getPlayerIdx()];
  RaceinfoPlayer_copyCPUInputs(player, input);
}

AIInfo::AIInfo() {
  mpAI = nullptr;
  mpInput = nullptr;
  mpPathHandler = nullptr;
  mActions = 0;
  mStickX = 0.0f;
}

void AIInfo::reset() {
  mActions = 0;
  mStickX = 0.0f;
}

void AIInfo::setAction(u16 action) { mActions |= action; }

void AIInfo::resetAction(u16 action) { mActions &= ~action; }

void AIInfo::setStickX(f32 stickX) { mStickX = stickX; }

AIEngine::AIEngine(const AI& ai)
    : mpInfo(nullptr), mpControl(nullptr), mpItem(nullptr), mInput(nullptr), mpTrickHandler(nullptr),
      mpLookAt(nullptr), field_0x15C(0), mbForceRecalculation(false), mbForcingRecalculation(false),
      mbDisableForceRecalculation(false), mbMatchEnded(false) {
  mpInfo = new AIInfo();
  mpInfo->mpAI = const_cast<AI*>(&ai);
  mpInfo->reset();
  mInput = new System::KPadRaceInputState();
  mpInfo->mpInput = mInput;
  if (isBattle()) {
    mpControl = new AIControlBattle(*mpInfo);
    mpSpeed = new AISpeedBattle(*mpInfo);
    mpItem = new AIItemBase(*mpInfo);
    mpLookAt = new AILookAtBattle(*mpInfo);
  } else if (isMissionTournament()) {
    switch (AIManager::getInstance()->getParams()->mOpponentType) {
    case 0:
      mpControl = new AIControlRace(*mpInfo);
      mpSpeed = new AISpeedRace(*mpInfo);
      mpItem = new AIItemRace(*mpInfo);
      break;
    case 1:
      mpControl = new AIControlRace(*mpInfo);
      mpSpeed = new AISpeedBase(*mpInfo);
      mpItem = new AIItemRace(*mpInfo);
      break;
    case 2:
      mpControl = new AIControlHoneBall(*mpInfo);
      mpSpeed = new AISpeedBossRace(*mpInfo);
      mpItem = new AIItemBase(*mpInfo);
      break;
    case 3:
      mpControl = new AIControlBanana(*mpInfo);
      mpSpeed = new AISpeedBossRace(*mpInfo);
      mpItem = new AIItemBase(*mpInfo);
      break;
    default:
      mpControl = new AIControlRace(*mpInfo);
      mpSpeed = new AISpeedRace(*mpInfo);
      mpItem = new AIItemRace(*mpInfo);
      break;
    }
    mpLookAt = new AILookAt(*mpInfo);
  } else if (FUN_80739880() || isAwardsOrCredits()) {
    mpControl = new AIControlDemo(*mpInfo);
    mpSpeed = new AISpeedDemo(*mpInfo);
    mpItem = new AIItemBase(*mpInfo);
    if (isAwardsOrCredits()) {
      mpLookAt = new AILookAtDemo(*mpInfo);
    } else if (FUN_80739880()) {
      mpLookAt = new AILookAtUnused(*mpInfo);
    }
  } else {
    mpControl = new AIControlRace(*mpInfo);
    mpSpeed = new AISpeedRace(*mpInfo);
    mpItem = new AIItemRace(*mpInfo);
    mpLookAt = new AILookAt(*mpInfo);
  }
  mpInfo->mpPathHandler = mpControl->mpPathHandler;

  mStateReady.setFunctions(this, &AIEngine::stateInitReady, &AIEngine::stateReady, nullptr);
  mStateRunCPU.setFunctions(this, &AIEngine::stateInitRunCPU, &AIEngine::stateRunCPU, nullptr);
  mStateRunHuman.setFunctions(this, &AIEngine::stateInitRunHuman, &AIEngine::stateRunHuman, nullptr);
  mStateGhostIdle.setFunctions(this, &AIEngine::stateInitGhostIdle, &AIEngine::stateGhostIdle, nullptr);
  mStateAfterGoal.setFunctions(this, &AIEngine::stateInitAfterGoal, &AIEngine::stateAfterGoal, nullptr);
  mStateStop.setFunctions(this, &AIEngine::stateInitStop, &AIEngine::stateStop, nullptr);
  reset();
}

AIEngine::~AIEngine() {
  delete mInput;
  mInput = nullptr;
  delete mpInfo;
  mpInfo = nullptr;
  delete mpControl;
  mpControl = nullptr;
  delete mpItem;
  mpItem = nullptr;
  delete mpSpeed;
  mpSpeed = nullptr;
  delete mpLookAt;
  mpLookAt = nullptr;
  delete mpTrickHandler;
  mpTrickHandler = nullptr;
}

void AIEngine::init() {
  mpControl->init();
  mpItem->init();
  mpSpeed->init();
  mpTrickHandler->vf_0x0C();
  mpLookAt->init();
  field_0x15C = 0;
  mbForceRecalculation = false;
  mbForcingRecalculation = false;
  mbMatchEnded = false;
  resetInput();
  applyInput();
  if (mpInfo->mpAI->isGhost()) {
    setNextState(&mStateGhostIdle);
  } else {
    setNextState(&mStateReady);
  }
}

void AIEngine::update(const System::MapdataEnemyPathAccessor*) { calc(); }

void AIEngine::forceRecalculation(bool force) { mbForceRecalculation = force; }

void AIEngine::endRace() { mbMatchEnded = true; }

void AIEngine::onOutOfBounds(const System::MapdataJugemPoint& point) {
  if (mpInfo->mpAI->isAICPU()) {
    mpControl->onOutOfBoundsInner(point);
    mpTrickHandler->disableWheelie();
    fn_1_2237AC(mpItem);
  }
  mpLookAt->onOutOfBounds();
}

void AIEngine::resetInput() {
  mpInfo->reset();
  mInput->reset();
}

void AIEngine::applyInput() {
  AIInfo* info = mpInfo;
  AI* ai = info->mpAI;
  mInput->mButtons = info->mActions;
  s32 rawStickX = (s32)lbl_1_rodata_594;
  rawStickX += (s32)(lbl_1_rodata_594 * info->mStickX);
  mInput->setStickXUnmirrored(rawStickX);
  handOver(ai, mInput);
}

void AIEngine::updateForceRecalculation() {
  if (mbForceRecalculation) {
    if (!mbForcingRecalculation && (!mbDisableForceRecalculation || !mpInfo->mpAI->isOnGround())) {
      mpControl->onForceRecalculation(mpInfo->mpAI->getPos());
      mbForcingRecalculation = true;
    }
  } else {
    mbForcingRecalculation = false;
  }
  mbForceRecalculation = false;
}

void AIEngine::stateInitReady() {
  if (mpInfo->mpAI->isCPU()) {
    mpControl->setStartDashTypeToKart();
  }
}

void AIEngine::stateReady() {
  AI* ai = mpInfo->mpAI;
  resetInput();
  if (ai->isCPU()) {
    s32 level = mpControl->getAIProbability()->getStartBoostLevel() + 1;
    if (System::RaceManager::spInstance->timer > sStartFrames[level]) {
      mpInfo->setAction(1);
    }
    mpControl->onRaceStart();
  }
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    if (ai->isCPU()) {
      setNextState(&mStateRunCPU);
    } else {
      setNextState(&mStateRunHuman);
    }
  }
  applyInput();
}

void AIEngine::stateInitRunCPU() {}

void AIEngine::stateRunCPU() {
  resetInput();
  updateForceRecalculation();
  mpTrickHandler->calc();
  mpSpeed->update();
  mpControl->update();
  mpItem->update();
  mpLookAt->update();
  if (mbMatchEnded) {
    mpControl->onCpuGoal();
    if (mpControl->isAllStopAfterGoal()) {
      setNextState(&mStateStop);
    } else {
      setNextState(&mStateAfterGoal);
    }
  }
  applyInput();
}

void AIEngine::stateInitRunHuman() {}

void AIEngine::stateRunHuman() {
  mpLookAt->update();
  if (mbMatchEnded) {
    mpControl->onPlayerGoal();
    bool isVersus = false;
    if (isVs() || isOnline()) {
      isVersus = true;
    }
    bool isLast = false;
    if (isVersus && (System::RaceManager::spInstance->players[mpInfo->mpAI->getPlayerIdx()]->isComingLast())) {
      isLast = true;
    }
    bool isStopping = true;
    if (!isBattle() && !isMissionTournament()) {
      isStopping = false;
    }
    if (isLast || isStopping) {
      setNextState(&mStateStop);
    } else {
      setNextState(&mStateAfterGoal);
    }
  }
}

void AIEngine::stateInitGhostIdle() {}

void AIEngine::stateGhostIdle() {}

void AIEngine::stateInitAfterGoal() {
  mpItem->onGoal();
  mpLookAt->onGoal();
}

void AIEngine::stateExitAfterGoal() {}

void AIEngine::stateAfterGoal() {
  resetInput();
  updateForceRecalculation();
  mpTrickHandler->calc();
  mpSpeed->updateAfterGoal();
  mpControl->update();
  mpItem->update();
  mpLookAt->update();
  applyInput();
}

void AIEngine::stateInitStop() {
  mpItem->onGoal();
  mpLookAt->onGoal();
}

void AIEngine::stateStop() {
  resetInput();
  mpInfo->mpAI->kartMove()->setAutoAcceleration(0.0f);
  mpLookAt->update();
  applyInput();
}

} // namespace Enemy
