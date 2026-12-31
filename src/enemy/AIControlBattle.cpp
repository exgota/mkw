// Drives the opponents in battles: looks for item boxes and coins, keeps an eye on the other team and decides when to
// use an item, whom to attack and when to run away.
#pragma legacy_struct_alignment off
#define VEC3_DTOR_INLINE
#include "util/State.hpp"
#include "enemy/AI.hpp"
#include "enemy/AIControl.hpp"
#include "enemy/AIEngine.hpp"
#include "enemy/AIItem.hpp"
#include "enemy/AIManager.hpp"
#include "enemy/InfluenceMap.hpp"

#include "battle/CoinManager.hpp"
#include "battle/ObjBattleCoin.hpp"
#include "field/VectorUtil.hpp"
#include "geo/MapObjManager.hpp"
#include "item/ItemId.hpp"
#include "kart/KartDynamics.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartState.hpp"

extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f lbl_802A4148; // ez
void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& rotation, const EGG::Vector3f& v);

/// The part of an item box that the opponents use.
class ObjItemBox : public ObjectCollidable {
public:
  virtual bool isThere() const; // 0xec
};

extern "C" {
void qsort(void* base, size_t count, size_t size, int (*compare)(const void* a, const void* b));
bool isOnline();
s32 AiHolder_getCpuMode(Enemy::AIManager* manager);
EGG::Vector3f fn_1_22C7C8(Enemy::AIPathPoint* point); // where to go

s32 getOpponentCount__Q25Enemy13AIBattleTeamsFl(Enemy::AIBattleTeams* teams, u8 playerIdx);               // number of opponents
Enemy::AI* getOpponent__Q25Enemy13AIBattleTeamsFll(Enemy::AIBattleTeams* teams, u8 playerIdx, s32 i); // one of them
bool isWeaker__Q25Enemy13AIBattleTeamsFPQ25Enemy2AI(Enemy::AIBattleTeams* teams, Enemy::AI* ai);             // is the team weaker?

// The item logic of a player
bool fn_1_2237F0(Enemy::AIItemBase* item); // does nothing
bool fn_1_2237F8(Enemy::AIItemBase* item); // has an item
bool fn_1_223800(Enemy::AIItemBase* item); // has a second item
bool fn_1_223808(Enemy::AIItemBase* item); // uses mushrooms
bool fn_1_223810(Enemy::AIItemBase* item); // holds an item
s32 fn_1_2238AC(Enemy::AIItemBase* item);  // which item?
bool fn_1_223930(Enemy::AIItemBase* item); // can it be used?
}

namespace Enemy {

struct AIControlBattle;
static_assert(sizeof(Util::State<AIControlBattle>) == 0x2c);

/// Where the item boxes and coins of the battle are.
struct AIBattleObjects {
  virtual ~AIBattleObjects();
  virtual void init();
  virtual void update();
  virtual InfluenceMap<u16>* getCoins();
  virtual void vf_0x18();
  virtual void vf_0x1C();
  virtual InfluenceMap<u16>* getItemBoxes();

  u8 _04[0x10 - 4];
  s32 mItemBoxes[1]; // 0x10, index of the object
};

struct AIBattleTeams {
  u8 _00[0xbc];
  AIBattleObjects* mpObjects; // 0xbc
};

static f32 sStartWidth = 500.0f;
static f32 sTurnRate = 0.06f;
static f32 sNearDistance = 6000.0f;
static f32 sMiddleDistance = 7000.0f;
static f32 sInLineAngle = 10.0f;
static f32 sCloseDistance = 4000.0f;
static f32 sSteerFactor = 0.5f;
static f32 sSearchDistanceFactor = 1.5f;
static f32 sSearchFramesFactor = 0.15f;
static f32 sSearchFrames = 60.0f;

// How likely the opponents take each kind of way, in percent.
static s16 sItemWayNormal1 = 60;
static s16 sItemWayNormal2 = 20;
static s16 sItemWayNormal3 = 20;
static s16 sItemWayNormalWeak1 = 50;
static s16 sItemWayNormalWeak2 = 30;
static s16 sItemWayNormalWeak3 = 20;
static s16 sItemWayHard1 = 80;
static s16 sItemWayHard2 = 10;
static s16 sItemWayHard3 = 10;
static s16 sItemWayHardWeak1 = 70;
static s16 sItemWayHardWeak2 = 20;
static s16 sItemWayHardWeak3 = 10;

static s16 sCoinWayNormal1 = 75;
static s16 sCoinWayNormal2 = 25;
static s16 sCoinWayNormalWeak1 = 60;
static s16 sCoinWayNormalWeak2 = 20;
static s16 sCoinWayNormalWeak3 = 20;
static s16 sCoinWayHard1 = 90;
static s16 sCoinWayHard2 = 10;
static s16 sCoinWayHardWeak1 = 80;
static s16 sCoinWayHardWeak2 = 10;
static s16 sCoinWayHardWeak3 = 10;

static s16 sArmedWayNormal1 = 35;
static s16 sArmedWayNormal2 = 40;
static s16 sArmedWayNormal3 = 25;
static s16 sArmedWayNormalWeak1 = 30;
static s16 sArmedWayNormalWeak2 = 35;
static s16 sArmedWayNormalWeak3 = 15;
static s16 sArmedWayNormalWeak4 = 20;
static s16 sArmedWayHard1 = 40;
static s16 sArmedWayHard2 = 50;
static s16 sArmedWayHard3 = 10;
static s16 sArmedWayHardWeak1 = 40;
static s16 sArmedWayHardWeak2 = 40;
static s16 sArmedWayHardWeak3 = 10;
static s16 sArmedWayHardWeak4 = 10;

// How likely an opponent throws an item without waiting for a target, in percent.
static s16 sSimpleThrowChance = 75;

static s16 sPowAvoidChanceEasy = 20;
static s16 sPowAvoidChanceNormal = 30;
static s16 sPowAvoidChanceHard = 40;

// What to do with one item (row) against a player with another one (column): 0 and 1 attack, 2 run away.
static u8 sItemMatchups[17][17] = {
    {1, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2}, {1, 1, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 2, 2},
    {1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 2, 2}, {1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 2},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 2}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2}, {1, 2, 2, 2, 2, 1, 1, 1, 2, 2, 2, 2, 2, 1, 1, 2, 2},
    {1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 2}, {1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 2, 2},
    {1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 2}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 2, 2}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 2, 2},
};

// Row and column of every item in that table.
static s32 sItemMatchupIdx[Item::ITEM_NONE + 1] = {1, 3, 6, 13, 8, 9, 12, 5, 0, 11, 10, 15, 14, 0, 16, 0, 2, 4, 7};

/// The players of the other team.
struct AINearbyPlayers {
  enum { MAX_PLAYERS = 6 };
  enum State {
    STATE_FAR = 0,
    STATE_NEAR = 1,
    STATE_MIDDLE = 2,
    STATE_IN_FRONT = 3,
    STATE_BEHIND = 4,
  };

  AINearbyPlayers(AIInfo* info);
  virtual ~AINearbyPlayers();
  void reset();
  void update();
  AI* find(s32 state);
  void setTarget(AI* target);
  bool calcDirection(AI* player, s32* state);
  void collect();

  AIInfo* mpInfo;   // 0x04
  AI* mpTarget;     // 0x08
  AI* mpPlayers[MAX_PLAYERS]; // 0x0c
  s32 mStates[MAX_PLAYERS];   // 0x24
  s32 field_0x3C;
};

/// Decides when to throw an item.
struct AIItemUser {
  AIItemUser(AIInfo* info);
  virtual ~AIItemUser();
  virtual void reset();
  virtual void update(AINearbyPlayers* players) = 0;
  virtual s32 getMinWait(s32 item);
  virtual s32 getMaxWait(s32 item);
  bool isForBehind(s32 item);
  AIItemBase* getItem() { return mpInfo->mpAI->mpEngine->mpItem; }
  void throwItem(AIItemBase* item, s32 direction) {
    item->mbUseItem = true;
    item->mItemThrowDirection = direction;
    mTimer = 0;
    mPhase = 0;
  }

  AIInfo* mpInfo; // 0x04
  s32 mPhase;     // 0x08
  s32 mTimer;     // 0x0c
};

struct AIItemUserEasy : public AIItemUser {
  AIItemUserEasy(AIInfo* info);
  ~AIItemUserEasy();
  void update(AINearbyPlayers* players);
  s32 getMaxWait(s32 item);
};

struct AIItemUserNormal : public AIItemUser {
  AIItemUserNormal(AIInfo* info);
  ~AIItemUserNormal();
  void update(AINearbyPlayers* players);
};

struct AIItemUserHard : public AIItemUser {
  AIItemUserHard(AIInfo* info);
  ~AIItemUserHard();
  void update(AINearbyPlayers* players);
};

/// Leads to the objects on the way that the player has just taken.
struct AIObjectSearch {
  enum { MAX_OBJECTS = 5 };

  AIObjectSearch(AIInfo* info);
  virtual ~AIObjectSearch();
  void reset();
  void clear();
  virtual bool update();
  virtual bool isReached(const EGG::Vector3f& position);
  virtual bool isThere(s32 idx) = 0;
  void search(u8 fromId, u8 toId, const EGG::Vector3f& position);
  bool selectNext(const EGG::Vector3f& position);
  bool isStuck(const EGG::Vector3f& position);
  AI* getAI() { return mpInfo->mpAI; }
  bool isOver() {
    if (mDistance < 0.0f) {
      return true;
    }
    return false;
  }
  f32 getDistance() const { return mDistance; }
  EGG::Vector3f getTarget() NEVER_INLINE { return mTarget; }

  bool mbIsEnabled;             // 0x04
  AIInfo* mpInfo;               // 0x08
  InfluenceMap<u16>* mpMap;     // 0x0c
  EGG::Vector3f mTarget;        // 0x10
  EGG::Vector3f mLastPosition;  // 0x1c
  f32 mDistance;                // 0x28, left to go
  f32 mTimer;                   // 0x2c
  s32 mCount;                   // 0x30
  s32 mObjects[MAX_OBJECTS];    // 0x34, closest first
  s32 mCurrent;                 // 0x48
  s32 mPhase;                   // 0x4c
  s32 mbTakesAll;               // 0x50
  s32 mStuckFrames;             // 0x54
};

struct AICoinSearch : public AIObjectSearch {
  AICoinSearch(AIInfo* info);
  ~AICoinSearch();
  bool isThere(s32 idx);
};

struct AIItemBoxSearch : public AIObjectSearch {
  AIItemBoxSearch(AIInfo* info);
  ~AIItemBoxSearch();
  bool isThere(s32 idx);
};

struct AIControlBattle : public AIControlBase {
  /// How likely each kind of way is, in percent.
  struct Chances {
    void set(s32 a, s32 b, s32 c, s32 d) {
      values[0] = a;
      values[1] = b;
      values[2] = c;
      values[3] = d;
    }

    /// The sum of the first ways up to this one.
    s32 getLimit(s32 last) const {
      s32 sum = 0;
      for (s32 i = 0; i <= last; i++) {
        sum += values[i];
      }
      return sum;
    }

    s32 values[4];
  };

  AIControlBattle(const AIInfo& info);
  ~AIControlBattle();
  void init();
  void update();
  void initAfterManager();
  void onOutOfBoundsInner(const System::MapdataJugemPoint& point);
  void onForceRecalculation(const EGG::Vector3f& position);
  EGG::Vector3f vf_0x48();
  void setBattleType(s32 type) { mBattleType = type; }
  void setDoNotSelectBackward(bool isActive) { mbDoNotSelectBackward = isActive; }
  bool isAllStopAfterGoal() { return true; }
  void setBasicDriveInfo_(DriveInfo& driveInfo);
  virtual void stateInitStart();
  virtual void stateStart();
  virtual void stateInitSelect();
  virtual void stateSelect();
  virtual void stateInitItem();
  virtual void stateItem();
  virtual void stateInitCoin();
  virtual void stateCoin();
  virtual void stateInitArmed();
  virtual void stateArmed();
  virtual void stateInitAttack();
  virtual void stateAttack();
  virtual void stateExitAttack();
  virtual void stateInitEscape();
  virtual void stateEscape();

  AIItemBase* getItem() { return mpInfo->mpAI->mpEngine->mpItem; }
  void calcSteering(DriveInfo& driveInfo);
  bool isTeamWeaker();

  void setNextState(Util::State<AIControlBattle>* state) {
    Util::StateSequencer<AIControlBase>::setNextState(reinterpret_cast<Util::State<AIControlBase>*>(state));
  }

  Util::State<AIControlBattle> mStateStart;
  Util::State<AIControlBattle> mStateSelect;
  Util::State<AIControlBattle> mStateItem;
  Util::State<AIControlBattle> mStateCoin;
  Util::State<AIControlBattle> mStateArmed;
  Util::State<AIControlBattle> mStateAttack;
  Util::State<AIControlBattle> mStateEscape;
  AINearbyPlayers* mpPlayers;       // 0x194
  AIItemUser* mpItemUser;           // 0x198
  AICoinSearch* mpCoinSearch;       // 0x19c
  AIItemBoxSearch* mpItemBoxSearch; // 0x1a0
  Chances* mpChances;               // 0x1a4
  s32 field_0x1A8;
  s32 field_0x1AC;
  s32 mBattleType;            // 0x1b0
  bool mbIsTeamWeaker;        // 0x1b4
  bool mbDoNotSelectBackward; // 0x1b5
};
static_assert(sizeof(AIControlBattle) == 0x1b8);

} // namespace Enemy

#include "enemy/AIProbability.hpp"

namespace Enemy {

static f32 sDistances[10];
static u16 sFound[AIObjectSearch::MAX_OBJECTS];
static s32 sOrder[AIObjectSearch::MAX_OBJECTS];

s32 compareDistances(const s32* a, const s32* b) {
  f32 distanceA = sDistances[*a];
  f32 distanceB = sDistances[*b];
  if (distanceA < distanceB) {
    return -1;
  }
  return distanceA > distanceB;
}

AIControlBattle::AIControlBattle(const AIInfo& info)
    : AIControlBase(info), mpPlayers(nullptr), mpItemUser(nullptr), mpCoinSearch(nullptr), mpItemBoxSearch(nullptr),
      mpChances(nullptr), mBattleType(0), mbIsTeamWeaker(false), mbDoNotSelectBackward(true) {
  AIInfo* parts = const_cast<AIInfo*>(&info);
  mpPlayers = new AINearbyPlayers(parts);
  mpCoinSearch = new AICoinSearch(parts);
  mpItemBoxSearch = new AIItemBoxSearch(parts);
  mpChances = new Chances;
  mpProbability = new AIProbabilityBattle;
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    mpItemUser = new AIItemUserEasy(parts);
    break;
  case 1:
    mpItemUser = new AIItemUserNormal(parts);
    break;
  case 2:
    mpItemUser = new AIItemUserHard(parts);
    break;
  }
  mStateStart.setFunctions(this, &AIControlBattle::stateInitStart, &AIControlBattle::stateStart, nullptr);
  mStateSelect.setFunctions(this, &AIControlBattle::stateInitSelect, &AIControlBattle::stateSelect, nullptr);
  mStateItem.setFunctions(this, &AIControlBattle::stateInitItem, &AIControlBattle::stateItem, nullptr);
  mStateCoin.setFunctions(this, &AIControlBattle::stateInitCoin, &AIControlBattle::stateCoin, nullptr);
  mStateArmed.setFunctions(this, &AIControlBattle::stateInitArmed, &AIControlBattle::stateArmed, nullptr);
  mStateAttack.setFunctions(this, &AIControlBattle::stateInitAttack, &AIControlBattle::stateAttack, &AIControlBattle::stateExitAttack);
  mStateEscape.setFunctions(this, &AIControlBattle::stateInitEscape, &AIControlBattle::stateEscape, nullptr);
  reset();
}

AIControlBattle::~AIControlBattle() {
  delete mpPlayers;
  mpPlayers = nullptr;
  delete mpItemUser;
  mpItemUser = nullptr;
  delete mpCoinSearch;
  mpCoinSearch = nullptr;
  delete mpItemBoxSearch;
  mpItemBoxSearch = nullptr;
  delete mpChances;
  mpChances = nullptr;
}

void AIControlBattle::init() {
  AIControlBase::init();
  field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
  mpProbability->determineIfCanMiniturbo();
  initAfterManager();
  mpPlayers->reset();
  mpItemUser->reset();
  mpCoinSearch->reset();
  mpItemBoxSearch->reset();
  mpInfo->mpAI->mpEngine->mpItem->mbIsTimeToHold = true;
  field_0x1A8 = 0;
  field_0x1AC = 0;
  mpChances->set(0, 0, 0, 0);
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    mpPowAvoider->mAvoidChance = sPowAvoidChanceEasy;
    break;
  case 1:
    mpPowAvoider->mAvoidChance = sPowAvoidChanceNormal;
    break;
  case 2:
    mpPowAvoider->mAvoidChance = sPowAvoidChanceHard;
    break;
  }
  if (!isOnline()) {
    setNextState(&mStateStart);
  }
}

void AIControlBattle::initAfterManager() {
  AIControlBase::initAfterManager();
  AIPathHandler::InitArg arg;
  arg.field_0x00 = 0.0f;
  arg.field_0x04 = 0.0f;
  arg.field_0x08 = sStartWidth;
  arg.field_0x0C = 0;
  arg.field_0x10 = 0;
  arg.field_0x14 = 0;
  arg.field_0x15 = true;
  mpPathHandler->init(arg);
}

void AIControlBattle::onOutOfBoundsInner(const System::MapdataJugemPoint& point) {
  AIControlBase::onOutOfBoundsInner(point);
  if (!isOnline()) {
    setNextState(&mStateSelect);
  }
}

void AIControlBattle::onForceRecalculation(const EGG::Vector3f& position) {
  if (!isOnline()) {
    AIControlBase::onForceRecalculation(position);
    mpItemBoxSearch->clear();
    mpCoinSearch->clear();
  }
}

void AIControlBattle::update() {
  mpPlayers->update();
  mpItemUser->update(mpPlayers);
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
  driveInfo->field_0x27 = false;
  driveInfo->field_0x28 = false;
  setBasicDriveInfo_(*mpDriveInfo);
  calc();
  calcSteering(*mpDriveInfo);
  doUpdate_(*mpDriveInfo);
  mpPowAvoider->update();
}

EGG::Vector3f AIControlBattle::vf_0x48() { return mpDriveInfo->field_0x00; }

void AIControlBattle::setBasicDriveInfo_(DriveInfo& driveInfo) {
  driveInfo.field_0x00 = fn_1_22C7C8(mpInfo->mpPathHandler->mpPathPoint);
  driveInfo.field_0x0C = sTurnRate;
  driveInfo.field_0x10 = sTurnRate;
}

void AIControlBattle::calcSteering(DriveInfo& driveInfo) {
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f right;
  VEC3_fromQuaternionRotated(right, ai->kartDynamics()->mainRot, RKSystem_ex);
  EGG::Vector3f forward;
  VEC3_fromQuaternionRotated(forward, ai->kartDynamics()->mainRot, lbl_802A4148);
  EGG::Vector3f diff = VEC3_sub(driveInfo.field_0x00, ai->getPos());
  bool isSmall = diff.squaredLength() <= FLT_EPSILON;
  if (isSmall) {
    diff.set(0.0f, 0.0f, 1.0f);
  } else {
    diff.normalise2();
  }
  f32 sign = diff.x * right.x + diff.y * right.y + diff.z * right.z > 0.0f ? -1.0f : 1.0f;
  f32 dot = forward.x * diff.x + forward.y * diff.y + forward.z * diff.z;
  EGG::Vector3f cross = VEC3_fromCross(forward, diff);
  f32 angle = EGG::Mathf::abs(EGG::Mathf::atan2(EGG::Mathf::sqrt(cross.squaredLength()), dot));
  angle *= sign;
  driveInfo.field_0x1C = sSteerFactor * angle;
}

bool AIControlBattle::isTeamWeaker() { return mbIsTeamWeaker; }

void AIControlBattle::stateInitStart() {
  mbIsTeamWeaker = isWeaker__Q25Enemy13AIBattleTeamsFPQ25Enemy2AI(AIManager::getInstance()->getBattleTeams(), mpInfo->mpAI);
  mpPlayers->collect();
  mpItemBoxSearch->mpMap = AIManager::getInstance()->getBattleTeams()->mpObjects->getItemBoxes();
  mpCoinSearch->mpMap = AIManager::getInstance()->getBattleTeams()->mpObjects->getCoins();
}

void AIControlBattle::stateStart() { setNextState(&mStateSelect); }

void AIControlBattle::stateInitSelect() { mpPlayers->setTarget(nullptr); }

void AIControlBattle::stateSelect() {
  if (mBattleType == 0) {
    mpCoinSearch->mbIsEnabled = false;
    setNextState(&mStateItem);
  } else if (mBattleType == 1) {
    setNextState(&mStateItem);
  } else if (mBattleType == 2) {
    setNextState(&mStateCoin);
  }
}

void AIControlBattle::stateInitItem() {
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    mpChances->set(0, 0, 100, 0);
    break;
  case 1:
    if (mbIsTeamWeaker) {
      mpChances->set(sItemWayNormalWeak1, sItemWayNormalWeak2, sItemWayNormalWeak3, 0);
    } else {
      mpChances->set(sItemWayNormal1, sItemWayNormal2, sItemWayNormal3, 0);
    }
    break;
  case 2:
    if (mbIsTeamWeaker) {
      mpChances->set(sItemWayHardWeak1, sItemWayHardWeak2, sItemWayHardWeak3, 0);
    } else {
      mpChances->set(sItemWayHard1, sItemWayHard2, sItemWayHard3, 0);
    }
    break;
  }
  field_0x5C = GoNextInfo::GO_TO_ITEM_POINT_HIGHEST;
  field_0x1A8 = 0;
  field_0x1AC = 0;
  mpItemBoxSearch->clear();
  mpCoinSearch->clear();
}

void AIControlBattle::stateItem() {
  AI* ai = mpInfo->mpAI;
  AIItemBase* item = ai->mpEngine->mpItem;
  EGG::Vector3f position = ai->getPos();
  f32 distance = position.x * position.x; // never used
  if (mpPathHandler->isSwitchingPath()) {
    s32 random = AIManager::getInstance()->getRandU32(100);
    if (random < mpChances->getLimit(0)) {
      field_0x5C = GoNextInfo::GO_TO_ITEM_POINT_HIGHEST;
    } else if (random < mpChances->getLimit(1)) {
      field_0x5C = GoNextInfo::GO_TO_FRIEND_POINT_LOWEST;
    } else {
      field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
    }
  }
  bool hasItemBox = mpItemBoxSearch->update();
  bool hasCoin = mpCoinSearch->update();
  if (hasItemBox && hasCoin) {
    bool isItemBoxCloser = mpItemBoxSearch->getDistance() < mpCoinSearch->getDistance();
    if (isItemBoxCloser) {
      hasCoin = false;
    }
    if (!isItemBoxCloser) {
      hasItemBox = false;
    }
  }
  if (hasItemBox) {
    mpDriveInfo->field_0x00 = mpItemBoxSearch->getTarget();
  }
  if (hasCoin) {
    mpDriveInfo->field_0x00 = mpCoinSearch->getTarget();
  }
  if (fn_1_2237F8(item) || fn_1_223800(item) || fn_1_223808(item) || fn_1_223810(item)) {
    setNextState(&mStateArmed);
  }
}

void AIControlBattle::stateInitCoin() {
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    mpChances->set(50, 50, 0, 0);
    break;
  case 1:
    if (mbIsTeamWeaker) {
      mpChances->set(sCoinWayNormalWeak1, sCoinWayNormalWeak2, sCoinWayNormalWeak3, 0);
    } else {
      mpChances->set(sCoinWayNormal1, sCoinWayNormal2, 0, 0);
    }
    break;
  case 2:
    if (mbIsTeamWeaker) {
      mpChances->set(sCoinWayHardWeak1, sCoinWayHardWeak2, sCoinWayHardWeak3, 0);
    } else {
      mpChances->set(sCoinWayHard1, sCoinWayHard2, 0, 0);
    }
    break;
  }
  field_0x5C = GoNextInfo::GO_TO_COIN_POINT_HIGHEST;
  field_0x1A8 = 0;
  field_0x1AC = 0;
  mpCoinSearch->clear();
}

void AIControlBattle::stateCoin() {
  EGG::Vector3f position = mpInfo->mpAI->getPos();
  f32 distance = position.x * position.x; // never used
  if (mpPathHandler->isSwitchingPath()) {
    s32 random = AIManager::getInstance()->getRandU32(100);
    if (random < mpChances->getLimit(0)) {
      field_0x5C = GoNextInfo::GO_TO_COIN_POINT_HIGHEST;
    } else if (random < mpChances->getLimit(1)) {
      field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
    } else if (random < mpChances->getLimit(2)) {
      field_0x5C = GoNextInfo::GO_TO_FRIEND_POINT_HIGHEST;
    } else {
      field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
    }
  }
  if (mpCoinSearch->update()) {
    mpDriveInfo->field_0x00 = mpCoinSearch->getTarget();
  }
  if (mBattleType != 2) {
    setNextState(&mStateSelect);
  }
}

void AIControlBattle::stateInitArmed() {
  switch (AiHolder_getCpuMode(AIManager::getInstance())) {
  case 0:
    mpChances->set(0, 0, 100, 0);
    break;
  case 1:
    if (mbIsTeamWeaker) {
      mpChances->set(sArmedWayNormalWeak1, sArmedWayNormalWeak2, sArmedWayNormalWeak3,
                     sArmedWayNormalWeak4);
    } else {
      mpChances->set(sArmedWayNormal1, sArmedWayNormal2, sArmedWayNormal3, 0);
    }
    break;
  case 2:
    if (mbIsTeamWeaker) {
      mpChances->set(sArmedWayHardWeak1, sArmedWayHardWeak2, sArmedWayHardWeak3, sArmedWayHardWeak4);
    } else {
      mpChances->set(sArmedWayHard1, sArmedWayHard2, sArmedWayHard3, 0);
    }
    break;
  }
  s32 random = AIManager::getInstance()->getRandU32(100);
  if (random < mpChances->getLimit(0)) {
    field_0x5C = GoNextInfo::GO_TO_RIVAL_POINT_HIGHEST;
  } else if (random < mpChances->getLimit(1)) {
    field_0x5C = GoNextInfo::GO_TO_RIVAL_POINT_HIGHEST;
  } else if (random < mpChances->getLimit(2)) {
    field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
  } else if (random < mpChances->getLimit(3)) {
    field_0x5C = GoNextInfo::GO_TO_FRIEND_POINT_HIGHEST;
  } else {
    field_0x5C = GoNextInfo::GO_TO_RANDOM_POINT_2;
  }
  mpPlayers->setTarget(nullptr);
  mpCoinSearch->clear();
}

void AIControlBattle::stateArmed() {
  AIItemBase* item = getItem();
  AI* target = mpPlayers->find(AINearbyPlayers::STATE_NEAR);
  if (mpCoinSearch->update()) {
    mpDriveInfo->field_0x00 = mpCoinSearch->getTarget();
  }
  if (target) {
    mpPlayers->setTarget(target);
    s32 ownItem = fn_1_2238AC(item);
    s32 otherItem = fn_1_2238AC(target->mpEngine->mpItem);
    s32 decision = sItemMatchups[sItemMatchupIdx[ownItem]][sItemMatchupIdx[otherItem]];
    if (decision == 0 || decision == 1) {
      setNextState(&mStateAttack);
    } else if (decision == 2) {
      setNextState(&mStateEscape);
    }
  }
  if (fn_1_2237F0(item)) {
    setNextState(&mStateSelect);
  }
}

void AIControlBattle::stateInitAttack() {
  field_0x5C = GoNextInfo::GO_TO_NEAREST_TARGET;
  if (mbDoNotSelectBackward) {
    mpInfo->mpPathHandler->field_0x21 = false;
  }
}

void AIControlBattle::stateAttack() {
  AIItemBase* item = mpInfo->mpAI->mpEngine->mpItem;
  if (mpCoinSearch->update()) {
    mpDriveInfo->field_0x00 = mpCoinSearch->getTarget();
  }
  mpPathHandler->mpPathPoint->vf_0x14(mpPlayers->mpTarget->getPos());
  if (fn_1_2237F0(item)) {
    setNextState(&mStateSelect);
  }
}

void AIControlBattle::stateExitAttack() { mpInfo->mpPathHandler->field_0x21 = true; }

void AIControlBattle::stateInitEscape() { field_0x5C = GoNextInfo::GO_TO_FARTHEST_TARGET; }

void AIControlBattle::stateEscape() {
  AIItemBase* item = mpInfo->mpAI->mpEngine->mpItem;
  if (mpCoinSearch->update()) {
    mpDriveInfo->field_0x00 = mpCoinSearch->getTarget();
  }
  mpPathHandler->mpPathPoint->vf_0x14(mpPlayers->mpTarget->getPos());
  if (fn_1_2237F0(item)) {
    setNextState(&mStateSelect);
  }
}

AINearbyPlayers::AINearbyPlayers(AIInfo* info) : mpInfo(info), mpTarget(nullptr), field_0x3C(0) {}

AINearbyPlayers::~AINearbyPlayers() {}

void AINearbyPlayers::reset() {
  for (s32 i = 0; i < MAX_PLAYERS; i++) {
    mpPlayers[i] = nullptr;
    mStates[i] = STATE_FAR;
  }
  mpTarget = nullptr;
  field_0x3C = 0;
}

void AINearbyPlayers::update() {
  EGG::Vector3f position = mpInfo->mpAI->getPos();
  f32 closeSq = sCloseDistance * sCloseDistance;
  f32 nearSq = sNearDistance * sNearDistance;
  f32 middleSq = sMiddleDistance * sMiddleDistance;
  for (s32 i = 0; i < MAX_PLAYERS; i++) {
    AI* player = mpPlayers[i];
    if (player) {
      EGG::Vector3f diff = VEC3_sub(player->getPos(), position);
      f32 distanceSq = diff.squaredLength();
      if (distanceSq < closeSq) {
        mStates[i] = STATE_NEAR;
        calcDirection(player, &mStates[i]);
      } else if (distanceSq < nearSq) {
        mStates[i] = STATE_NEAR;
      } else if (distanceSq < middleSq) {
        mStates[i] = STATE_MIDDLE;
      } else {
        mStates[i] = STATE_FAR;
      }
    }
  }
}

AI* AINearbyPlayers::find(s32 state) {
  for (s32 i = 0; i < MAX_PLAYERS; i++) {
    AI* player = mpPlayers[i];
    if (player && state == mStates[i]) {
      return player;
    }
  }
  return nullptr;
}

void AINearbyPlayers::setTarget(AI* target) { mpTarget = target; }

bool AINearbyPlayers::calcDirection(AI* player, s32* state) {
  AI* ai = mpInfo->mpAI;
  EGG::Vector3f direction = ai->kartMove()->intVelDir();
  const EGG::Vector3f& position = ai->getPos();
  EGG::Vector3f diff = VEC3_sub(player->getPos(), position);
  f32 dot = direction.x * diff.x + direction.y * diff.y + direction.z * diff.z;
  EGG::Vector3f cross = VEC3_fromCross(direction, diff);
  f32 angle = EGG::Mathf::abs(EGG::Mathf::atan2(EGG::Mathf::sqrt(cross.squaredLength()), dot));
  angle = 57.29578f * angle;
  bool isInLine = false;
  if (angle < sInLineAngle) {
    *state = STATE_IN_FRONT;
    isInLine = true;
  }
  if (angle > 180.0f - sInLineAngle) {
    *state = STATE_BEHIND;
    isInLine = true;
  }
  return isInLine;
}

void AINearbyPlayers::collect() {
  AIBattleTeams* teams = AIManager::getInstance()->getBattleTeams();
  u32 playerIdx = mpInfo->mpAI->getPlayerIdx();
  s32 count = getOpponentCount__Q25Enemy13AIBattleTeamsFl(teams, playerIdx);
  for (s32 i = 0; i < count; i++) {
    mpPlayers[i] = getOpponent__Q25Enemy13AIBattleTeamsFll(teams, playerIdx, i);
  }
}

AIItemUser::AIItemUser(AIInfo* info) : mpInfo(info) {}

AIItemUser::~AIItemUser() {}

void AIItemUser::reset() {
  mPhase = 0;
  mTimer = 0;
}

// Frames to wait before an item is used
static const s32 sMinWaits[] = {15, 15, 15, 0, 0, 60, 0, 0, 0, 0, 45, 0, 0, 0, 0, 0, 45, 45, 45};
static const s32 sMaxWaits[] = {360, 900, 360, 180, 360, 900, 900, 180, 0, 360, 900, 0, 180, 0, 0, 900, 900, 900, 900};

s32 AIItemUser::getMinWait(s32 item) { return sMinWaits[item]; }

s32 AIItemUser::getMaxWait(s32 item) { return sMaxWaits[item]; }

static const bool sIsForBehind[] = {false, false, true,  true,  false, false, false, false, false, false,
                                    false, false, false, false, false, false, false, false, true};

bool AIItemUser::isForBehind(s32 item) { return sIsForBehind[item]; }

AIItemUserEasy::AIItemUserEasy(AIInfo* info) : AIItemUser(info) {}

AIItemUserEasy::~AIItemUserEasy() {}

void AIItemUserEasy::update(AINearbyPlayers*) {
  AIItemBase* item = mpInfo->mpAI->mpEngine->mpItem;
  switch (mPhase) {
  case 0: {
    s32 id = fn_1_2238AC(item);
    if (id != Item::ITEM_NONE) {
      if (mTimer > getMinWait(id)) {
        mTimer = getMaxWait(id);
        if (isForBehind(id)) {
          mPhase = 1;
        } else {
          mPhase = 2;
        }
      } else {
        mTimer++;
      }
    }
    break;
  }
  case 1:
    mTimer--;
    if (fn_1_223930(item) && mTimer < 0) {
      throwItem(item, AIItemBase::THROW_BACKWARDS);
    }
    break;
  case 2:
    mTimer--;
    if (fn_1_223930(item) && mTimer < 0) {
      throwItem(item, AIItemBase::THROW_FORWARDS);
    }
    break;
  }
}

s32 AIItemUserEasy::getMaxWait(s32) { return 180; }

AIItemUserNormal::AIItemUserNormal(AIInfo* info) : AIItemUser(info) {}

AIItemUserNormal::~AIItemUserNormal() {}

void AIItemUserNormal::update(AINearbyPlayers* players) {
  AIItemBase* item = mpInfo->mpAI->mpEngine->mpItem;
  switch (mPhase) {
  case 0: {
    s32 id = fn_1_2238AC(item);
    if (id != Item::ITEM_NONE) {
      if (mTimer > getMinWait(id)) {
        mTimer = getMaxWait(id);
        if ((s32)AIManager::getInstance()->getRandU32(100) < sSimpleThrowChance) {
          if (isForBehind(id)) {
            mPhase = 1;
          } else {
            mPhase = 2;
          }
        } else {
          mPhase = 3;
        }
      } else {
        mTimer++;
      }
    }
    break;
  }
  case 1: {
    AI* behind = players->find(AINearbyPlayers::STATE_BEHIND);
    mTimer--;
    if (fn_1_223930(item) && (behind || mTimer < 0)) {
      throwItem(item, AIItemBase::THROW_BACKWARDS);
    }
    break;
  }
  case 2: {
    AI* inFront = players->find(AINearbyPlayers::STATE_IN_FRONT);
    mTimer--;
    if (fn_1_223930(item) && (inFront || mTimer < 0)) {
      throwItem(item, AIItemBase::THROW_FORWARDS);
    }
    break;
  }
  case 3: {
    AI* inFront = players->find(AINearbyPlayers::STATE_IN_FRONT);
    AI* behind = players->find(AINearbyPlayers::STATE_BEHIND);
    mTimer--;
    if (fn_1_223930(item)) {
      if (inFront) {
        throwItem(item, AIItemBase::THROW_FORWARDS);
      } else if (behind) {
        throwItem(item, AIItemBase::THROW_BACKWARDS);
      } else if (mTimer < 0) {
        throwItem(item, AIItemBase::THROW_FORWARDS);
      }
    }
    break;
  }
  }
}

AIItemUserHard::AIItemUserHard(AIInfo* info) : AIItemUser(info) {}

AIItemUserHard::~AIItemUserHard() {}

void AIItemUserHard::update(AINearbyPlayers* players) {
  AIItemBase* item = getItem();
  switch (mPhase) {
  case 0: {
    s32 id = fn_1_2238AC(item);
    if (id != Item::ITEM_NONE) {
      if (mTimer > getMinWait(id)) {
        mTimer = getMaxWait(id);
        mPhase++;
      } else {
        mTimer++;
      }
    }
    break;
  }
  case 1: {
    AI* inFront = players->find(AINearbyPlayers::STATE_IN_FRONT);
    AI* behind = players->find(AINearbyPlayers::STATE_BEHIND);
    mTimer--;
    if (fn_1_223930(item)) {
      if (inFront) {
        throwItem(item, AIItemBase::THROW_FORWARDS);
      } else if (behind) {
        throwItem(item, AIItemBase::THROW_BACKWARDS);
      } else if (mTimer < 0) {
        throwItem(item, AIItemBase::THROW_FORWARDS);
      }
    }
    break;
  }
  }
}

AIObjectSearch::AIObjectSearch(AIInfo* info)
    : mbIsEnabled(true), mpInfo(info), mpMap(nullptr), mCount(0), mCurrent(0), mPhase(0), mbTakesAll(false) {}

AIObjectSearch::~AIObjectSearch() {}

void AIObjectSearch::reset() {
  mTarget.setZero();
  mLastPosition.setZero();
  mDistance = 0.0f;
  mTimer = 0.0f;
  mCount = 0;
  for (s32 i = 0; i < MAX_OBJECTS; i++) {
    mObjects[i] = -1;
  }
  mCurrent = 0;
  mPhase = 0;
}

void AIObjectSearch::clear() {
  mPhase = 0;
  mStuckFrames = 0;
}

bool AIObjectSearch::update() {
  if (!mbIsEnabled) {
    return false;
  }
  AI* ai = mpInfo->mpAI;
  AIPathHandler* pathHandler = ai->mpEngine->mpControl->mpPathHandler;
  EGG::Vector3f position = ai->getPos();
  bool isFound = false;
  if (pathHandler->isSwitchingPath()) {
    u8 fromId = pathHandler->mpPathPoint->mPointIdxLog[2];
    u8 toId = pathHandler->mpPathPoint->mPointIdxLog[1];
    if (fromId != toId) {
      search(fromId, toId, position);
      mPhase = 1;
    }
  }
  switch (mPhase) {
  case 1:
    if (selectNext(position)) {
      mPhase++;
    } else {
      mPhase = 0;
      break;
    }
  case 2: {
    if (!ai->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      mTimer -= 1.0f;
    }
    if (mTimer < 0.0f) {
      mPhase = 0;
      break;
    }
    AI* stuckAi = mpInfo->mpAI;
    EGG::Vector3f diff = VEC3_sub(position, mLastPosition);
    if (stuckAi->kartState()->field(0) & (1 << Kart::KART_FLAG_WALL3_COLLISION | 1 << Kart::KART_FLAG_WALL_COLLISION) &&
        EGG::Mathf::sqrt(diff.squaredLength()) < 5.0f) {
      mStuckFrames++;
    } else {
      mStuckFrames = 0;
    }
    if (mStuckFrames > 30) {
      mPhase = 1;
      break;
    }
    if (isReached(position)) {
      if (!mbTakesAll) {
        mPhase = 0;
      } else {
        mPhase = 1;
      }
      break;
    }
    isFound = true;
    break;
  }
  }
  return isFound;
}

void AIObjectSearch::search(u8 fromId, u8 toId, const EGG::Vector3f& position) {
  if (!mbIsEnabled) {
    return;
  }
  if (mpMap) {
    mCount = mpMap->getObjectsOnLink(fromId, toId, sFound, MAX_OBJECTS);
  }
  if (mCount > 0) {
    for (s32 i = 0; i < MAX_OBJECTS; i++) {
      sOrder[i] = i;
      if (i < mCount) {
        EGG::Vector3f object;
        mpMap->getObject(sFound[i], &object, nullptr);
        EGG::Vector3f diff = VEC3_sub(object, position);
        sDistances[i] = EGG::Mathf::sqrt(diff.squaredLength());
      }
    }
    qsort(sOrder, mCount, sizeof(s32), (int (*)(const void*, const void*))compareDistances);
    for (s32 i = 0; i < MAX_OBJECTS; i++) {
      if (i < mCount) {
        mObjects[i] = sFound[sOrder[i]];
      } else {
        mObjects[i] = -1;
      }
    }
    mCurrent = -1;
  }
}

bool AIObjectSearch::selectNext(const EGG::Vector3f& position) {
  s32 next;
  s32 i = mCurrent + 1;
  if (i >= mCount) {
    return false;
  }
  next = -1;
  for (; i < mCount; i++) {
    if (isThere(mObjects[i])) {
      next = i;
      break;
    }
  }
  if (next >= 0) {
    mpMap->getObject(mObjects[next], &mTarget, nullptr);
    mCurrent = next;
    EGG::Vector3f diff = VEC3_sub(mTarget, position);
    mDistance = sSearchDistanceFactor * EGG::Mathf::sqrt(diff.squaredLength());
    mTimer = sSearchFrames + sSearchFramesFactor * EGG::Mathf::sqrt(diff.squaredLength());
    mLastPosition = position;
    return true;
  }
  return false;
}

bool AIObjectSearch::isReached(const EGG::Vector3f& position) {
  if (mCurrent >= 0) {
    if (!isThere(mObjects[mCurrent])) {
      return true;
    }
    EGG::Vector3f diff = VEC3_sub(position, mLastPosition);
    mDistance -= EGG::Mathf::sqrt(diff.squaredLength());
    mLastPosition = position;
    if (isOver()) {
      return true;
    }
    return false;
  }
  return true;
}

bool AIObjectSearch::isStuck(const EGG::Vector3f& position) {
  AI* ai = getAI();
  EGG::Vector3f diff = VEC3_sub(position, mLastPosition);
  if (ai->kartState()->field(0) & (1 << Kart::KART_FLAG_WALL3_COLLISION | 1 << Kart::KART_FLAG_WALL_COLLISION) &&
      EGG::Mathf::sqrt(diff.squaredLength()) < 5.0f) {
    mStuckFrames++;
  } else {
    mStuckFrames = 0;
  }
  return mStuckFrames > 30;
}

AICoinSearch::AICoinSearch(AIInfo* info) : AIObjectSearch(info) { mbTakesAll = true; }

AICoinSearch::~AICoinSearch() {}

bool AICoinSearch::isThere(s32 idx) { return Battle::CoinManager::spInstance->getCoin(idx)->isOnGround(); }

AIItemBoxSearch::AIItemBoxSearch(AIInfo* info) : AIObjectSearch(info) { mbTakesAll = false; }

AIItemBoxSearch::~AIItemBoxSearch() {}

bool AIItemBoxSearch::isThere(s32 idx) {
  AIBattleObjects* objects = AIManager::getInstance()->getBattleTeams()->mpObjects;
  return static_cast<ObjItemBox*>(MapObjManager::spInstance->mAll.mObjects[objects->mItemBoxes[idx]])->isThere();
}

} // namespace Enemy
