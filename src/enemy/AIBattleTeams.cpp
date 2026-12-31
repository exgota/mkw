// The two teams of a battle: knows who plays in which team, tells the opponents of a coin battle how many of them
// look for coins, and sets what the battle course asks for.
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

#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AIManager.hpp"
#include "enemy/AIProbability.hpp"
#include "field/VectorUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

namespace Enemy {

/// Where the item boxes and coins of the battle are.
struct AIBattleObjects {
  virtual ~AIBattleObjects();
  virtual void init();
  virtual void update();

  u8 _004[0x1a4 - 4];
  f32 mCourseRadius; // 0x1a4
};

struct AIBalloonBattleObjects : public AIBattleObjects {
  AIBalloonBattleObjects();
};
static_assert(sizeof(AIBalloonBattleObjects) == 0x1a8);

struct AICoinBattleObjects : public AIBattleObjects {
  AICoinBattleObjects();
  u8 _1a8[4];
};
static_assert(sizeof(AICoinBattleObjects) == 0x1ac);

} // namespace Enemy

extern "C" {
s32 AiHolder_getCpuMode(Enemy::AIManager* manager);
bool AiHolder_isBallonBattle(); // is this a balloon battle?
bool AiHolder_isCoinRunners(); // is this a coin battle?
s32 fn_1_23B4F0(s32 count);                            // number of orders of `count` things
void fn_1_23B5F4(s32 count, s32 number, s32* order); // one of these orders, starting with 1
}

namespace Enemy {

enum { TEAM_COUNT = 2, TEAM_SIZE = 6 };

struct AIBattleTeam {
  AIBattleTeam(s32 count) : mCount(count) {
    for (s32 i = 0; i < TEAM_SIZE; i++) {
      mpPlayers[i] = nullptr;
    }
  }

  AI* getPlayer(s32 i) { return mpPlayers[i]; }

  AI* mpPlayers[TEAM_SIZE];
  s32 mCount; // 0x18
};

struct AIBattleTeams : public Util::StateSequencer<AIControlBase> {
  AIBattleTeams();
  ~AIBattleTeams();
  virtual void stateInitWait();
  virtual void stateWait();
  virtual void stateInitBalloon();
  virtual void stateBalloon();
  virtual void stateInitCoin();
  virtual void stateCoin();
  void init();
  void update();
  s32 getOpponentCount(s32 playerIdx);
  AIBattleTeam* getTeam(s32 team);
  AI* getOpponent(s32 playerIdx, s32 i);
  bool isWeaker(AI* ai);
  s32 countLocalPlayers(s32 team);
  void countPlayers(s32& red, s32& blue);
  void createTeams(s32 red, s32 blue);
  void applyCourse();
  static void selectBattleTypes(AIBattleTeam* team, f32 ratio) NEVER_INLINE;

  void setNextState(Util::State<AIBattleTeams>* state) {
    Util::StateSequencer<AIControlBase>::setNextState(reinterpret_cast<Util::State<AIControlBase>*>(state));
  }

  Util::State<AIBattleTeams> mStateWait;
  Util::State<AIBattleTeams> mStateBalloon; // 0x64
  Util::State<AIBattleTeams> mStateCoin;    // 0x90
  AIBattleObjects* mpObjects;               // 0xbc
  AIBattleTeam* mpTeams[TEAM_COUNT];        // 0xc0
  s32 mPhase;                               // 0xc8
  s32 mTimer;                               // 0xcc
};
static_assert(sizeof(AIBattleTeams) == 0xd0);

// Which part of a team looks for items instead of coins
static f32 sItemRatioNormal = 0.5f;
static f32 sItemRatioNormalLate = 0.67f;
static f32 sItemRatioHard = 0.34f;
static f32 sItemRatioHardLate = 0.834f;
static s16 sPhaseSeconds = 30;

struct BattleCourse {
  s32 mCourseId;
  const char* mName;
  f32 mRadius;
  bool mbDoNotSelectBackward;
  bool mbDoTrick;
  bool mbDisableForceRecalculation;
};

static BattleCourse sBattleCourses[] = {
    {0x20, "VENICE BATTLE", 24000.0f, false, true, false}, {0x21, "BLOCK BATTLE", 15000.0f, true, true, true},
    {0x22, "CASINO BATTLE", 15000.0f, false, true, false}, {0x23, "SKATE BATTLE", 30000.0f, false, true, false},
    {0x24, "SAND BATTLE", 12000.0f, true, false, false},   {0x25, "COOKIELAND", 10000.0f, true, true, false},
    {0x26, "HOUSE DS", 12000.0f, true, true, false},       {0x27, "BATTLE 4 SFC", 20000.0f, false, true, false},
    {0x28, "BATTLE 3 GBA", 20000.0f, true, true, false},   {0x29, "MATENRO 64", 20000.0f, true, true, false},
    {-1, "???", 20000.0f, true, true, false},
};

inline BattleCourse* getBattleCourse() {
  s32 courseId = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId;
  for (s32 i = 0; sBattleCourses[i].mCourseId != -1; i++) {
    if (courseId == sBattleCourses[i].mCourseId) {
      return &sBattleCourses[i];
    }
  }
  return nullptr;
}

inline s32 getTeamOf(u8 playerIdx) {
  return System::RaceConfig::spInstance->mRaceScenario.playerAt(playerIdx).mTeam;
}

AIBattleTeams::AIBattleTeams() : mpObjects(nullptr) {
  mStateWait.setFunctions(this, &AIBattleTeams::stateInitWait, &AIBattleTeams::stateWait, nullptr);
  mStateBalloon.setFunctions(this, &AIBattleTeams::stateInitBalloon, &AIBattleTeams::stateBalloon, nullptr);
  mStateCoin.setFunctions(this, &AIBattleTeams::stateInitCoin, &AIBattleTeams::stateCoin, nullptr);
  if (AiHolder_isBallonBattle()) {
    mpObjects = new AIBalloonBattleObjects();
  } else if (AiHolder_isCoinRunners()) {
    mpObjects = new AICoinBattleObjects();
  }
  mpObjects->mCourseRadius = getBattleCourse()->mRadius;
  for (s32 i = 0; i < TEAM_COUNT; i++) {
    mpTeams[i] = nullptr;
  }
}

AIBattleTeams::~AIBattleTeams() {
  if (mpObjects != nullptr) {
    delete mpObjects;
    mpObjects = nullptr;
  }
  for (s32 i = 0; i < TEAM_COUNT; i++) {
    delete mpTeams[i];
    mpTeams[i] = nullptr;
  }
}

void AIBattleTeams::init() {
  mPhase = 0;
  s32 red = 0;
  s32 blue = 0;
  countPlayers(red, blue);
  createTeams(red, blue);
  applyCourse();
  if (mpObjects != nullptr) {
    mpObjects->init();
  }
  setNextState(&mStateWait);
}

void AIBattleTeams::update() {
  calc();
  if (mpObjects != nullptr) {
    mpObjects->update();
  }
}

s32 AIBattleTeams::getOpponentCount(s32 playerIdx) {
  s32 count = 0;
  s32 team = getTeamOf(playerIdx);
  if (team == 0) {
    count = mpTeams[1]->mCount;
  } else if (team == 1) {
    count = mpTeams[0]->mCount;
  }
  return count;
}

AIBattleTeam* AIBattleTeams::getTeam(s32 team) { return mpTeams[team]; }

AI* AIBattleTeams::getOpponent(s32 playerIdx, s32 i) {
  AI* opponent = nullptr;
  s32 team = getTeamOf(playerIdx);
  if (team == 0) {
    opponent = mpTeams[1]->mpPlayers[i];
  } else if (team == 1) {
    opponent = mpTeams[0]->mpPlayers[i];
  }
  return opponent;
}

bool AIBattleTeams::isWeaker(AI* ai) {
  s32 red = countLocalPlayers(0);
  s32 blue = countLocalPlayers(1);
  if (red > blue) {
    return mpTeams[0]->mpPlayers[0]->isSameTeam(ai);
  } else if (red < blue) {
    return mpTeams[1]->mpPlayers[0]->isSameTeam(ai);
  }
  return false;
}

s32 AIBattleTeams::countLocalPlayers(s32 team) {
  s32 count = mpTeams[team]->mCount;
  s32 result = 0;
  for (s32 i = 0; i < count; i++) {
    if (mpTeams[team]->mpPlayers[i]->isRealLocal()) {
      result++;
    }
  }
  return result;
}

void AIBattleTeams::countPlayers(s32& red, s32& blue) {
  s32 count = AIManager::getInstance()->getPlayerCount();
  for (s32 i = 0; i < count; i++) {
    s32 team = getTeamOf(i);
    if (team == 0) {
      red++;
    } else if (team == 1) {
      blue++;
    }
  }
}

void AIBattleTeams::createTeams(s32 red, s32 blue) {
  s32 count = AIManager::getInstance()->getPlayerCount();
  mpTeams[0] = new AIBattleTeam(red);
  mpTeams[1] = new AIBattleTeam(blue);
  s32 redIdx = 0;
  s32 blueIdx = 0;
  for (s32 i = 0; i < count; i++) {
    s32 team = getTeamOf(i);
    if (team == 0) {
      AI* ai = reinterpret_cast<AI*>(Kart::KartObjectManager::spInstance->getObject(i)->kartEnemy());
      mpTeams[0]->mpPlayers[redIdx] = ai;
      redIdx++;
    } else if (team == 1) {
      AI* ai = reinterpret_cast<AI*>(Kart::KartObjectManager::spInstance->getObject(i)->kartEnemy());
      mpTeams[1]->mpPlayers[blueIdx] = ai;
      blueIdx++;
    }
  }
}

void AIBattleTeams::applyCourse() {
  for (s32 i = 0; i < TEAM_COUNT; i++) {
    AIBattleTeam* team = mpTeams[i];
    for (s32 j = 0; j < team->mCount; j++) {
      AI* ai = team->getPlayer(j);
      ai->mpEngine->mpControl->setDoNotSelectBackward(getBattleCourse()->mbDoNotSelectBackward);
      bool doTrick = getBattleCourse()->mbDoTrick;
      ai->mpEngine->mpControl->getAIProbability()->setDoTrick(doTrick);
      ai->mpEngine->mbDisableForceRecalculation = getBattleCourse()->mbDisableForceRecalculation;
    }
  }
}

void AIBattleTeams::stateInitWait() {}

void AIBattleTeams::stateWait() {
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    if (AiHolder_isBallonBattle()) {
      setNextState(&mStateBalloon);
    } else if (AiHolder_isCoinRunners()) {
      setNextState(&mStateCoin);
    }
  }
}

void AIBattleTeams::stateInitBalloon() {}

void AIBattleTeams::stateBalloon() {}

void AIBattleTeams::stateInitCoin() {
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    selectBattleTypes(mpTeams[0], 1.0f);
    selectBattleTypes(mpTeams[1], 1.0f);
    break;
  case 1:
    selectBattleTypes(mpTeams[0], sItemRatioNormal);
    selectBattleTypes(mpTeams[1], sItemRatioNormal);
    break;
  case 2:
    selectBattleTypes(mpTeams[0], sItemRatioHard);
    selectBattleTypes(mpTeams[1], sItemRatioHard);
    break;
  }
  mPhase = 0;
  mTimer = 0;
}

void AIBattleTeams::stateCoin() {
  bool isOver = false;
  mTimer++;
  if (mTimer == sPhaseSeconds * 60) {
    mTimer = 0;
    isOver = true;
  }
  switch (mPhase) {
  case 0:
    if (isOver) {
      mPhase++;
    }
    break;
  case 1:
    switch (AiHolder_getCpuMode(AIManager::getInstance())) {
    case 1:
      selectBattleTypes(mpTeams[0], sItemRatioNormalLate);
      selectBattleTypes(mpTeams[1], sItemRatioNormalLate);
      break;
    case 2:
      selectBattleTypes(mpTeams[0], sItemRatioHardLate);
      selectBattleTypes(mpTeams[1], sItemRatioHardLate);
      break;
    }
    mPhase++;
    break;
  case 2:
    if (isOver) {
      mPhase++;
    }
    break;
  case 3:
    switch (AiHolder_getCpuMode(AIManager::getInstance())) {
    case 1:
      selectBattleTypes(mpTeams[0], sItemRatioNormal);
      selectBattleTypes(mpTeams[1], sItemRatioNormal);
      break;
    case 2:
      selectBattleTypes(mpTeams[0], sItemRatioHard);
      selectBattleTypes(mpTeams[1], sItemRatioHard);
      break;
    }
    mPhase = 0;
    break;
  }
}

void AIBattleTeams::selectBattleTypes(AIBattleTeam* team, f32 ratio) {
  static s32 sOrder[TEAM_SIZE];
  s32 count = team->mCount;
  s32 itemCount = count * ratio;
  s32 orders = fn_1_23B4F0(count);
  s32 number = AIManager::getInstance()->getRandU32(orders);
  fn_1_23B5F4(count, number, sOrder);
  for (s32 i = 0; i < count; i++) {
    AIControlBase* control = team->mpPlayers[sOrder[i] - 1]->mpEngine->mpControl;
    if (i < itemCount) {
      control->setBattleType(1);
    } else {
      control->setBattleType(2);
    }
  }
}

} // namespace Enemy
