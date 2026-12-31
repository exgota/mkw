#define VEC3_DTOR_INLINE
#include "item/ItemObjPow.hpp"

#include "audio/RaceAmbience.hpp"
#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemSlot.hpp"
#include "kart/KartDynamics.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "mapobj/MapObjManager.hpp"
#include "model/AnmDirector.hpp"
#include "model/MaterialAccess.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"

// TODO: rename these once the files they live in name them.
extern "C" {
// Sets how a POW block shakes the karts.
void PlayerSub14_setPOWParams_80567524(u8 shake);
void KartObjectProxy_setAffectedByPOW(Kart::KartObjectProxy* kart, bool isTarget);
// Index of the screen that shows a player, -1 if there is none
s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* kart);
// Shakes the camera.
void fn_1_80BE8(Kart::KartObjectProxy* kart, u8 shake);
void fn_1_19A154(Effects::Player* effects);
}

namespace Item {

PowManager* PowManager::spInstance;

ItemObj** ItemObjPow::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjPow;
  }
  return objs;
}

extern const ItemBehavior powBehavior = {
    true, true, OBJ_POW, 1, 1, false, USE_TYPE_USE, ItemPlayer::usePow,
};

// Where the block floats, seen from the player
extern const s32 sPowFront = -30;
extern const s32 sPowUp = 250;

ItemObjParam ItemObjPow::sParam = {
    ItemObjPow::create,
    1, 1, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 29.0f, 1.0f, 1.0f, 0.07f, 0.07f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0x102,
    0.8f, false,
};

void ItemPlayer::usePow(ItemPlayer* player) {
  u8 playerIdx = player->mPlayerIdx;
  PowManager::spInstance->start(playerIdx);
  ItemSlotTable::spInstance->resetPowTimer();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_POW, playerIdx);
  }
}

void ItemObjPow::loadModel() { ItemObj::loadModel("pow_bloc", "koura_s", nullptr, 0, 0); }

void PowManager::createInstance() { spInstance = new PowManager; }

void PowManager::vf_807b1c74() {}

void PowManager::destroyInstance() {
  delete spInstance;
  spInstance = nullptr;
}

void PowManager::init() { spInstance->reset(); }

PowManager::PowManager() {
  mTimer = 0;
  mPlayerIdx = 12;
  mScreenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  for (int i = 0; i < mScreenCount; i++) {
    mBlocks[i] = new PowBlock(i);
  }
}

void PowManager::vf_807b1db0() {}

// Clears `sameTeam` unless both players are in the same team.
static inline void checkTeam(bool& sameTeam, u8 playerIdx, u8 otherIdx) {
  System::BattleTeam team;
  const System::RaceConfig* config = System::RaceConfig::spInstance;
  team = config->mRaceScenario.mPlayers[playerIdx].mTeam;
  if (team == System::BATTLE_TEAM_NONE) {
    sameTeam = false;
  } else {
    // By byte offset, because the compiler orders the sum differently for an array index.
    const u8* players = (const u8*)config->mRaceScenario.mPlayers;
    const System::RaceConfig::Player* other =
        (const System::RaceConfig::Player*)(players + otherIdx * sizeof(System::RaceConfig::Player));
    sameTeam = other->mTeam == System::BATTLE_TEAM_NONE ? false : team == other->mTeam;
  }
}

void PowManager::start(u8 playerIdx) {
  if (mTimer > 0) {
    return;
  }
  mTimer = 159;
  mPlayerIdx = playerIdx;
  u8 position = System::RaceManager::spInstance->players[playerIdx]->position;
  for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
    mIsTarget[i] = true;
    if (i == mPlayerIdx) {
      mIsTarget[i] = false;
    }
    if (!RaceGlobals::isBattle &&
        (u8)System::RaceManager::spInstance->players[(u8)i]->position > position) {
      mIsTarget[i] = false;
    }
    bool sameTeam = RaceGlobals::isTeamMode;
    if (sameTeam) {
      checkTeam(sameTeam, (u8)i, playerIdx);
      if (sameTeam) {
        mIsTarget[i] = false;
      }
    }
  }
  mIsHitCounted = false;
}

void PowManager::showBlocks(s32 shake) {
  u8 userIdx = mPlayerIdx;
  for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
    if (i != userIdx && !mIsTarget[i]) {
      continue;
    }
    s32 screenIdx = KartObjectProxy_getScreenIdx(ItemManager::spInstance->getPlayer(i));
    if (screenIdx < 0 || screenIdx >= mScreenCount) {
      continue;
    }
    switch (shake) {
    case SHAKE_FIRST:
      mBlocks[screenIdx]->playFirst(i, i == userIdx);
      break;
    case SHAKE_SECOND:
      mBlocks[screenIdx]->playSecond(i, i == userIdx);
      break;
    case SHAKE_THIRD:
      mBlocks[screenIdx]->playThird(i, i == userIdx);
      break;
    }
  }
}

void PowManager::shakePlayers(s32 shake) {
  u8 userIdx = mPlayerIdx;
  PlayerSub14_setPOWParams_80567524(shake - 1);
  for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
    ItemPlayer* player = ItemManager::spInstance->getPlayer(i);
    Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(i);
    KartObjectProxy_setAffectedByPOW(kart, mIsTarget[i] != 0);
    if (i != userIdx && !mIsTarget[i]) {
      continue;
    }
    fn_1_80BE8(player, shake - 1);
    if (mIsTarget[i] && shake < SHAKE_THIRD) {
      fn_1_19A154(Effects::Mgr::sInstance->mPlayers[(u8)i]);
      if (!(player->kartState()->field(0) & 0x8000)) {
        switch (shake) {
        case SHAKE_FIRST:
          player->kartDynamics()->externalVel += EGG::Vector3f(0.0f, 6.0f, 0.0f);
          break;
        case SHAKE_SECOND:
          player->kartDynamics()->externalVel += EGG::Vector3f(0.0f, 10.0f, 0.0f);
          break;
        }
      }
    }
  }
  switch (shake) {
  case SHAKE_FIRST:
    RaceAmbience::spInstance->playSound(285);
    break;
  case SHAKE_SECOND:
    RaceAmbience::spInstance->playSound(286);
    break;
  case SHAKE_THIRD:
    RaceAmbience::spInstance->playSound(287);
    break;
  }
}

void PowManager::calc() {
  if (mTimer <= 0) {
    return;
  }
  mTimer--;
  if (mTimer == 158) {
    showBlocks(SHAKE_FIRST);
  }
  if (mTimer == 143) {
    shakePlayers(SHAKE_FIRST);
  }
  if (mTimer == 110) {
    showBlocks(SHAKE_SECOND);
  }
  if (mTimer == 95) {
    shakePlayers(SHAKE_SECOND);
  }
  if (mTimer == 60) {
    showBlocks(SHAKE_THIRD);
  }
  if (mTimer == 45) {
    shakePlayers(SHAKE_THIRD);
    MapObjManager::spInstance->onItemUse(OBJ_POW);
  }
  for (int i = 0; i < mScreenCount; i++) {
    mBlocks[i]->calc();
  }

  if (!mIsHitCounted) {
    bool hit = false;
    for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
      if (Kart::KartObjectManager::spInstance->getObject(i)->isHitByPow()) {
        hit = true;
      }
    }
    if (hit) {
      DriverManager::spInstance->getDriver(mPlayerIdx)->incItemHitCount();
      mIsHitCounted = true;
    }
  }
}

void PowManager::removeAll() {
  mTimer = 0;
  mPlayerIdx = 12;
  for (int i = 0; i < mScreenCount; i++) {
    mBlocks[i]->remove();
  }
}

void PowBlock::remove() {
  mModel->setVisible(false);
  reset();
}

PowBlock::PowBlock(s32 screenIdx) : mScreenIdx(screenIdx) {
  mModel = new ModelDirector(11, 8);
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "pow_bloc_plane.brres");
  mModel->load("pow_bloc_plane", file, nullptr);
  for (int i = 0; i < SCREEN_COUNT; i++) {
    if (i == screenIdx) {
      mModel->enableScreen(i);
    } else {
      mModel->disableScreen(i);
    }
  }
  mModel->linkAnimation(0, file, "pow_bloc_plane", ANM_TYPE_CLR, false, nullptr, 9);
  mModel->linkAnimation(1, file, "pow_bloc_plane", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mModel->linkAnimation(2, file, "attack1", ANM_TYPE_CHR, false, nullptr, 9);
  mModel->linkAnimation(3, file, "attack2", ANM_TYPE_CHR, false, nullptr, 9);
  mModel->linkAnimation(4, file, "attack3", ANM_TYPE_CHR, false, nullptr, 9);
  initColor();
}

void PowManager::reset() {
  mPlayerIdx = 12;
  for (int i = 0; i < mScreenCount; i++) {
    mBlocks[i]->init();
  }
}

void PowBlock::init() {
  reset();
  mModel->disableScreen(mScreenIdx);
}

void PowBlock::playFirst(s32 playerIdx, bool isUser) {
  mPlayerIdx = playerIdx;
  mIsUser = isUser;
  mModel->enableScreen(mScreenIdx);
  mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(2.0f);
}

void PowBlock::playSecond(s32 playerIdx, bool isUser) {
  mPlayerIdx = playerIdx;
  mIsUser = isUser;
  mModel->enableScreen(mScreenIdx);
  mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
}

void PowBlock::playThird(s32 playerIdx, bool isUser) {
  mPlayerIdx = playerIdx;
  mIsUser = isUser;
  mModel->enableScreen(mScreenIdx);
  mModel->getAnmDirector()->play(4, 0.0f, 1.0f);
}

static inline Kart::KartObject* getKart(s32 playerIdx) {
  Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(playerIdx);
  return kart;
}

void PowBlock::calc() {
  if (mPlayerIdx == 12) {
    return;
  }
  Kart::KartObject* kart = getKart(mPlayerIdx);
  s32 screenIdx = KartObjectProxy_getScreenIdx(kart);
  EGG::Matrix34f mtx;
  PSMTXInverse(CameraManager::spInstance->mSortedCameras[screenIdx < 0 ? 0 : screenIdx]
                   ->getViewMatrix().mtx,
               mtx.mtx);
  const EGG::Vector3f& kartPos = kart->getPos();
  s32 up = sPowUp;
  s32 front = sPowFront;
  EGG::Vector3f pos;
  f32 upZ = mtx(2, 1);
  f32 upY = mtx(1, 1);
  f32 upX = mtx(0, 1);
  pos.set(kartPos.x + (f32)up * upX, kartPos.y + (f32)up * upY, kartPos.z + (f32)up * upZ);
  f32 frontZ = mtx(2, 2);
  f32 frontY = mtx(1, 2);
  f32 frontX = mtx(0, 2);
  pos.set(pos.x + (f32)front * frontX, pos.y + (f32)front * frontY, pos.z + (f32)front * frontZ);
  mtx(0, 3) = pos.x;
  mtx(1, 3) = pos.y;
  mtx(2, 3) = pos.z;
  mModel->setMtx(mtx);
  mModel->setScale(1.3f);
  if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
    mModel->disableScreen(mScreenIdx);
    reset();
  }
}

void PowManager::initColors() {
  for (int i = 0; i < mScreenCount; i++) {
    mBlocks[i]->initColor();
  }
}

// Makes the whole block slightly transparent.
void PowBlock::initColor() {
  u32 count = mModel->getResMdl().GetResMatNumEntries();
  for (u32 i = 0; i < count; i++) {
    nw4r::g3d::ResMatTevColor tevColor = mModel->getResMdl().GetResMat(i).GetResMatTevColor();
    GXColor color;
    tevColor.GXGetTevKColor(GX_KCOLOR2, &color);
    color.a = 200;
    tevColor.GXSetTevKColor(GX_KCOLOR2, color);
    tevColor.DCStore(false);
  }
}

bool PowManager::isActive() { return spInstance->mTimer > 0; }

s32 PowManager::getTimeLeft() { return spInstance->mTimer - 45; }

u8 PowManager::getPlayerIdx() { return spInstance->mPlayerIdx; }

// Timer values. The compiler puts the numbers straight into the code above, so nothing refers to
// these; they are only here because the original file has them.
extern const s32 sPowEndTime = 45;
extern const s32 sPowShakeTimes[3] = {143, 95, 45};

} // namespace Item
