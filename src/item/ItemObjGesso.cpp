#define VEC3_DTOR_INLINE
#define NW4R_MATH_BROADWAY
#include "item/ItemObjGesso.hpp"

#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "item/ItemConstants.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemSlot.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"
#include "system/WeightClass.hpp"

extern const EGG::Vector3f RKSystem_ey;

// TODO: rename these once the files they live in name them.
extern "C" {
// Index of the screen that shows a player, -1 if there is none
s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* kart);
bool KartObjectProxy_isRespawning(const Kart::KartObjectProxy* kart);
// Makes the axes perpendicular.
void fn_1_2CCAC4(EGG::Matrix34f* mtx);
// out = inverse of mtx * v
void fn_1_2CE770(EGG::Vector3f* out, const EGG::Matrix34f* mtx, const EGG::Vector3f* v);
}

namespace Item {

GessoManager* GessoManager::spInstance;

ItemObj** ItemObjGesso::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjGesso;
  }
  return objs;
}

// Distance from the camera and size, by the weight class of the target
extern const f32 sGessoDistances[] = {85.0f, 100.0f, 140.0f};
extern const f32 sGessoScales[] = {0.39f, 0.41f, 0.44f};
// When the ink hits after the start of the first attack
static const f32 sGessoHitTime = 148.0f;

void ItemPlayer::useGesso(ItemPlayer* player) {
  u8 playerIdx = player->mPlayerIdx;
  GessoManager::spInstance->start(playerIdx);
  ItemSlotTable::spInstance->resetGessoTimer();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_GESSO, playerIdx);
  }
}

void ItemObjGesso::loadModel() {
  USE_CONSTANT(sGessoHitTime); // gives it its place in front of the next constant
  ItemObj::loadModel("gesso", "koura_s", nullptr, 0, 0);
}

extern const ItemBehavior gessoBehavior = {
    true, true, OBJ_GESSO, 1, 1, false, USE_TYPE_USE, ItemPlayer::useGesso,
};

// The players are not attacked at the same time.
s32 sGessoOrder[12] = {3, 1, 4, 11, 5, 9, 2, 6, 10, 8, 7, 0};

ItemObjParam ItemObjGesso::sParam = {
    ItemObjGesso::create,
    1, 1, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 0.4f, 0.4f, 0.03f, 0.03f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0x102,
    0.8f, false,
};

void GessoManager::removeAll() {
  mTimer = 0;
  for (int i = 0; i < mScreenCount; i++) {
    mScreens[i]->remove();
  }
}

void GessoScreen::remove() {
  mModel->setVisible(false);
  mTargetIdx = 12;
  mState = STATE_NONE;
}

GessoScreen::GessoScreen(s32 screenIdx) {
  mScreenIdx = screenIdx;
  mModel = new ModelDirector(11, 8);
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "gesso.brres");
  mModel->load("gesso", file, nullptr);
  for (int i = 0; i < SCREEN_COUNT; i++) {
    if (i == screenIdx) {
      mModel->enableScreen(i);
    } else {
      mModel->disableScreen(i);
    }
  }
  mModel->linkAnimation(0, file, "start", ANM_TYPE_CHR, false, nullptr, 9);
  mModel->linkAnimation(1, file, "attack", ANM_TYPE_CHR, true, nullptr, 9);
  mModel->linkAnimation(2, file, "attack_end", ANM_TYPE_CHR, true, nullptr, 9);
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId !=
      System::DS_TWILIGHT_HOUSE) {
    mUsesKartLight = false;
  } else {
    mUsesKartLight = true;
  }
}

void GessoManager::reset() {
  mUserIdx = 12;
  mTimer = 0;
  mAttackTime = 0;
  for (int i = 0; i < mScreenCount; i++) {
    mScreens[i]->init();
  }
  clearTargets();
}

void GessoScreen::init() {
  mState = STATE_NONE;
  mModel->disableScreen(mScreenIdx);
  Audio::GessoActor* sound = &mSound;
  sound->link(this, 0x271a);
}

// Moves the matrix along its own axes.
static inline void translateLocal(EGG::Matrix34f& mtx, const EGG::Vector3f& v) {
  EGG::Vector3f move;
  PSMTXMultVecSR(mtx.mtx, (const Vec*)&v, (Vec*)&move);
  mtx(0, 3) += move.x;
  mtx(1, 3) += move.y;
  mtx(2, 3) += move.z;
}

static inline void negate(EGG::Vector3f* out, const EGG::Vector3f* v) {
  f32 scale = -1.0f;
  VEC3Scale(out, v, scale);
}

void GessoScreen::updateMtx() {
  Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(
      mState == STATE_START ? mUserIdx : mTargetIdx);
  EGG::Vector3f front;
  negate(&front, &kart->kartMove()->dir());
  if (kart->hasCamera()) {
    s32 screenIdx = KartObjectProxy_getScreenIdx(kart);
    screenIdx = screenIdx < 0 ? 0 : screenIdx;
    const EGG::Matrix34f& view =
        CameraManager::spInstance->mSortedCameras[KartObjectProxy_getScreenIdx(kart)]->getViewMatrix();
    EGG::Vector3f cameraFront(view.mtx[2][0], view.mtx[2][1], view.mtx[2][2]);
    if (CameraManager::spInstance->mSortedCameras[screenIdx]->isLookingBack()) {
      negate(&front, &cameraFront);
    } else {
      front = cameraFront;
    }
  }
  const EGG::Vector3f& kartPos = kart->getPos();
  EGG::Matrix34f mtx;
  mtx(0, 3) = kartPos.x;
  mtx(1, 3) = kartPos.y;
  mtx(2, 3) = kartPos.z;
  mtx(0, 2) = front.x;
  mtx(1, 2) = front.y;
  mtx(2, 2) = front.z;
  mtx(0, 1) = RKSystem_ey.x;
  mtx(1, 1) = RKSystem_ey.y;
  mtx(2, 1) = RKSystem_ey.z;
  fn_1_2CCAC4(&mtx);
  EGG::Vector3f offset = mState == STATE_START ? EGG::Vector3f(0.0f, 150.0f, -100.0f)
                                               : EGG::Vector3f(0.0f, 180.0f, -mDistance);
  translateLocal(mtx, offset);
  if (mState == STATE_ATTACK_END) {
    f32 scale = mModel->isBlendingChr() ? mModel->getChrBlendWeight() : 1.0f;
    EGG::Vector3f bodyOffset;
    VEC3Scale(&bodyOffset, &mOffset.pos, scale);
    translateLocal(mtx, bodyOffset);
  }
  mModel->setMtx(mtx);
  mModel->setScale(mState == STATE_START ? 0.4f : mScale);
  if (mUsesKartLight) {
    mModel->setLight((Light*)kart->kartAccessor_44());
  }
  mSound.moveTo(kart->getPos());
}

s32 GessoScreen::start(u16 userIdx) {
  mUserIdx = userIdx;
  mTargetIdx = 12;
  mState = STATE_START;
  updateMtx();
  mModel->enableScreen(mScreenIdx);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  Audio::GessoActor* sound = &mSound;
  sound->startSoundLimited(0x125, 0.0f);
  nw4r::g3d::AnmObjChrRes* anm = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::AnmObjChrRes>(
      mModel->getAnmDirector()->getAnm(0)->mAnmObj);
  return anm->GetResAnm().GetNumFrame() + 30;
}

void GessoScreen::hide() {
  mModel->disableScreen(mScreenIdx);
  mState = STATE_NONE;
}

void GessoScreen::startAttack() {
  mState = STATE_ATTACK;
  updateMtx();
  mModel->enableScreen(mScreenIdx);
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  Audio::GessoActor* sound = &mSound;
  sound->startSoundLimited(0x126, 0.0f);
}

void GessoScreen::startAttackEnd() {
  mState = STATE_ATTACK_END;
  mModel->getAnmDirector()->playBlend(2, false, 0.0f, 1.0f);
  mModel->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
  EGG::Matrix34f mtx;
  mModel->getMtx(mtx);
  const nw4r::math::MTX34* node = mModel->getNodeMtx();
  mOffset.pos.set((*node).mtx[0][3], (*node).mtx[1][3], (*node).mtx[2][3]);
  fn_1_2CE770(&mOffset.pos, &mtx, &mOffset.pos);
}

void GessoScreen::calc() {
  switch (mState) {
  case STATE_START:
    if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
      mModel->disableScreen(mScreenIdx);
    }
    break;
  case STATE_ATTACK:
    if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
      hide();
    }
    break;
  case STATE_ATTACK_END:
    if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
      hide();
    }
    break;
  }
  updateMtx();
}

void GessoManager::createInstance() { spInstance = new GessoManager; }

void GessoManager::destroyInstance() {
  delete spInstance;
  spInstance = nullptr;
}

void GessoManager::init() { spInstance->reset(); }

GessoManager::GessoManager() {
  mScreenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  for (int i = 0; i < mScreenCount; i++) {
    mScreens[i] = new GessoScreen(i);
  }
}

void GessoManager::start(u8 playerIdx) {
  if (mTimer > 0) {
    return;
  }
  mTimer = 1;
  mIsHitCounted = false;
  mUserIdx = playerIdx;
  for (int i = 0; i < mScreenCount; i++) {
    mAttackTime = mScreens[i]->start(playerIdx);
  }
}

// The player is out of the race for a moment or cannot be hit.
static inline bool isOut(ItemPlayer* player) {
  return KartObjectProxy_isRespawning(player) || player->mUseTimer > 0 ||
         (player->kartState()->field(1) & 0x80000010) || (player->kartState()->field(2) & 0x8008000);
}

void GessoManager::calc() {
  bool isDone = true;
  if (mTimer <= 0) {
    return;
  }
  if (mTimer == mAttackTime) {
    selectTargets();
  }
  bool isHit = false;
  for (int i = 0; i < 12; i++) {
    if (mTargets[i] == 0) {
      continue;
    }
    isDone = false;
    if ((f32)mTimer == sGessoHitTime + (f32)(mAttackTime + sGessoOrder[(u16)i] * 3)) {
      ItemPlayer* player = ItemManager::spInstance->getPlayer((u8)i);
      if (!isOut(player)) {
        if (mUserIdx != player->getPlayerIdx()) {
          isHit = true;
          player->kartMove()->activateGesso(false);
        } else {
          player->kartMove()->activateGesso(true);
        }
      }
      mTargets[i] = 0;
    }
  }
  if (isHit && !mIsHitCounted) {
    DriverManager::spInstance->getDriver(mUserIdx)->incItemHitCount();
    mIsHitCounted = true;
  }
  for (int i = 0; i < mScreenCount; i++) {
    GessoScreen* screen = mScreens[i];
    if (screen->mTargetIdx != 12) {
      u16 targetIdx = screen->mTargetIdx;
      if (screen->mState == GessoScreen::STATE_START &&
          mTimer == mAttackTime + sGessoOrder[targetIdx] * 3) {
        screen->startAttack();
      }
      if (screen->mState == GessoScreen::STATE_ATTACK &&
          isOut(ItemManager::spInstance->getPlayer((u8)targetIdx)) &&
          (f32)mTimer < sGessoHitTime + (f32)(mAttackTime + sGessoOrder[targetIdx] * 3)) {
        screen->startAttackEnd();
        mTargets[targetIdx] = 0;
      }
    }
    if (screen->mState != GessoScreen::STATE_NONE) {
      screen->calc();
      isDone = false;
    }
  }
  mTimer++;
  if (isDone) {
    mTimer = 0;
  }
}

static inline bool isSameTeam(u8 playerIdx, u8 otherIdx) {
  System::BattleTeam team;
  const System::RaceConfig* config = System::RaceConfig::spInstance;
  team = config->mRaceScenario.mPlayers[playerIdx].mTeam;
  if (team == System::BATTLE_TEAM_NONE) {
    return false;
  }
  System::BattleTeam other = config->mRaceScenario.mPlayers[otherIdx].mTeam;
  return other == System::BATTLE_TEAM_NONE ? false : team == other;
}

static inline Kart::KartObject* getKart(s32 i) {
  return Kart::KartObjectManager::spInstance->getObject(i);
}

// Shows the Blooper of player i, if they are a target and play on this console.
inline void GessoManager::showTarget(int i) {
  Kart::KartObject* kart = getKart(i);
  if (kart->hasCamera() && mTargets[i] != 0) {
    GessoScreen* screen = mScreens[KartObjectProxy_getScreenIdx(kart)];
    screen->mTargetIdx = i;
    s32 weightClass = getCharacterWeightClass(
        System::RaceConfig::spInstance->mRaceScenario.mPlayers[(u8)i].mCharacterId);
    screen->mDistance = sGessoDistances[weightClass];
    screen->mScale = sGessoScales[weightClass];
  }
}

// Hides the Bloopers of screens without a target.
inline void GessoManager::hideOthers() {
  for (int i = 0; i < mScreenCount; i++) {
    GessoScreen* screen = mScreens[i];
    if (screen->mTargetIdx == 12) {
      screen->hide();
    }
  }
}

void GessoManager::selectTargets() {
  clearTargets();
  if (RaceGlobals::isBattle) {
    for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
      if (!isSameTeam(mUserIdx, i)) {
        mTargets[i] = 2;
      }
    }
  } else {
    // Players further ahead get more ink.
    u32 position = (u8)System::RaceManager::spInstance->players[(u8)mUserIdx]->position;
    u16 i = 1;
    do {
      u32 playerIdx = System::RaceManager::spInstance->player_id_in_each_position[(u8)i - 1];
      if (!(RaceGlobals::isTeamMode && isSameTeam(mUserIdx, playerIdx)) &&
          !isOut(ItemManager::spInstance->getPlayer(playerIdx))) {
        mTargets[playerIdx] = 3 - (i - 1) / 4;
      }
      i++;
    } while (i < position);
  }
  for (int i = 0, count = RaceGlobals::playerCount; i < count; i++) {
    showTarget(i);
  }
  hideOthers();
}

} // namespace Item
