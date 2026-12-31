#define NW4R_MATH_BROADWAY
#include "item/ItemObjBomb.hpp"

#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "effect/Items.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "kart/KartObjectManager.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include <nw4r/g3d/g3d_resnode.hpp>

// TODO: rename these once the files they live in are decompiled.
extern "C" {
void fn_1_27799C(ClipInfo* clipInfo);
void fn_1_27D75C(DriverManager* manager, const EGG::Vector3f& pos, const EGG::Vector3f& target,
                 f32 distance, s32 arg0, s32 arg1, s32 arg2, s32 arg3);
bool KartObjectProxy_isRespawning(const Kart::KartObjectProxy* kart);
// Gives the axes the length 1.
void fn_1_2CF1B8(EGG::Matrix34f* mtx);
}

namespace Item {

enum Anm {
  ANM_COLOR,
  ANM_COLOR_TEAM,
  ANM_TEXTURE,
  ANM_HELD,
  ANM_FALL,
  ANM_LAND,
  ANM_WALK,
};

// The constants of this file start with 0 and 1, left over from a header function that the linker
// dropped. This copy does the same: it is weak, so the linker keeps the one in ItemObj.cpp.
__declspec(weak) void ItemObj::setLastPos(const EGG::Vector3f& pos) {
  mLastPos = pos;
  mUp.x = 0.0f;
  mUp.y = 1.0f;
  mUp.z = 0.0f;
  mFlags78 |= FLAG78_THROWN;
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
}

ItemState<ItemObjBomb> ItemObjBomb::sStates[STATE_COUNT] = {
    {STATE_FLY, nullptr, &ItemObjBomb::updateFly},
    {STATE_GROUND, nullptr, &ItemObjBomb::updateGround},
    {STATE_EXPLODE, &ItemObjBomb::enterExplode, &ItemObjBomb::updateExplode},
};

extern const ItemBehavior bombBehavior = {
    true, true, OBJ_BOMB, 1, 1, false, USE_TYPE_THROW, nullptr,
};

const ItemObjParam ItemObjBomb::sParam = {
    ItemObjBomb::create,
    3, 16, -1, -1,
    false, true, true,
    &ItemObj::updateBomb,
    ItemObjBomb::pack, 0, false,
    17000.0f, 2.0f, 41.0f, 60.0f, 29.0f, 1.3f, 2.2f, 0.1f, 0.1f, 0.002f,
    true, true, true, true,
    1, 0, 0, 263,
    1.0f, true,
};

ItemObj** ItemObjBomb::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjBomb;
  }
  return objs;
}

static f32 sMaxScaleFactor;
static f32 sScaleFactorStep;
static f32 sBlastDistance; // squared
static s32 sFuse;          // for a kart nearby

void ItemObjBomb::initConstants() {
  sMaxScaleFactor = 1.2f * 30.0f;
  sScaleFactorStep = 1.2f * 2.6f;
  f32 radius = sMaxScaleFactor * getBigRadius(OBJ_BOMB);
  sBlastDistance = radius * radius;
  switch ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass) {
  default:
    sFuse = 120;
    break;
  case 1:
    sFuse = 150;
    break;
  case 0:
    sFuse = 180;
    break;
  }
}

void ItemObjBomb::updateGround() {
  if (mFlags78 & FLAG78_ON_GROUND) {
    ItemObj::updateSpread();
    if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
      mModel->getAnmDirector()->play(ANM_WALK, 0.0f, 1.0f);
    }
  } else if (mFlags78 & FLAG78_4) {
    ItemObj::updateDrop();
    mFuse = 90;
    mFlashTimer = 0;
    mBounces = 0.0f;
    calcLanding();
  }
  holdSound(264, 0.0f);
}

void ItemObjBomb::calcLanding() {
  if (((mFlags74 & FLAG74_BOUNCED) && 0.0f == mBounces) ||
      ((mFlags74 & FLAG74_HIT_WALL) &&
       mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx == ANM_FALL)) {
    mModel->getAnmDirector()->play(ANM_LAND, 0.0f, 1.0f);
  }
}

void ItemObjBomb::enterExplode() {
  u16 colorAnm = mColor + 2;
  mFlags78 |= FLAG78_FIXED_SCALE;
  mSquashSpeed = 0.0f;
  mScale.set(1.0f, 1.0f, 1.0f);
  mExplosionModel->setVisible(true);
  fn_1_27799C(mClipInfo);
  ModelDirector* model = mExplosionModel;
  model->setScale(EGG::Vector3f(1.2f, 1.2f, 1.2f));
  mExplosionModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(colorAnm, 0.0f, 1.0f);
  startSound(265, 0.0f);
  playCourseSound(262);
  mEntity->resizeSphere(getMaxScaleFactor() * getBigRadius(OBJ_BOMB), 0.0f);
}

void ItemObjBomb::updateExplode() {
  u32 frames = mStateFrames;
  if (expandScaleFactor(getMaxScaleFactor(), getScaleFactorStep())) {
    fixScale();
  }
  if (frames == 10) {
    alertDrivers(mPos);
  }
  if (frames >= 30) {
    if (frames == 30) {
      mIsHarmless = true;
    } else if (frames == 42) {
      removeBoxCol();
      mFlags7c |= 0x80000;
    }
    if (frames > 85) {
      ItemManager::spInstance->mObjHolders[mObjId].despawn(this);
    }
  }
}

ItemObjBomb::ItemObjBomb() {
  initConstants();
  initStates(this, sStates, STATE_COUNT);
}

static inline f32 getBounce(f32 speed) { return 0.3f + 0.007f * speed; }

// Returns true if the bomb goes forward.
bool ItemObjBomb::initThrow(ItemPlayerObj* holder) {
  mFlags78 |= FLAG78_4000000 | FLAG78_40000;
  mBounce = getBounce(holder->mEngineSpeed);
  if (mBounce > 0.8f) {
    mBounce = 0.8f;
  }
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_DOWN) {
    startThrow(holder, 2, false, 100.0f, 50.0f,
               clamp(lerp(15.0f, 25.0f, holder->mEngineSpeed), 15.0f, 25.0f));
    mFuse = 90;
    return false;
  }
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_UP) {
    startThrow(holder, 3, true, 100.0f, 50.0f, 25.0f);
  } else {
    startThrow(holder, 3, true, 45.0f, 50.0f, 25.0f);
  }
  startSound(256, 0.0f);
  return true;
}

void ItemObjBomb::updateFly() {
  if (isThrown()) {
    updateThrow(2.3f, 0.999f, 0.45f);
  } else {
    updateThrow(2.8f, 0.973f, mBounce);
  }
  if (mFlags74 & FLAG74_BOUNCED) {
    startSound(263, 0.0f);
  }
  f32 t = 0.02f;
  if (mFlags74 & FLAG74_HIT_WALL) {
    mBounce *= 0.8f;
  }
  if ((mFlags74 & FLAG74_HIT_WALL) && !(mFlags74 & 3)) {
    startSpread();
    setUpdate(&ItemObj::updateBomb);
    mNextState = STATE_GROUND;
  }
  calcLanding();
  VEC3Lerp(&mAxes.mUp, &mAxes.mUp, &mUp, t);
  mAxes.fixUpFront();
}

void ItemObjBomb::update() {
  updateState();
  if ((mFlags78 & 0x40) || mFuse < 0) {
    breakSelf(false);
  }
  mFuse--;
  if (mWaitTimer > 0) {
    mWaitTimer--;
    if (mFuse == 0) {
      mFuse = 16;
    }
  }
  if (mBounces >= 3.0f) {
    return;
  }
  u32 flags = mFlags78;
  if (!(flags & FLAG78_THROWN) && mBounces >= 2.0f) {
    return;
  }
  if (!(flags & FLAG78_WAS_DROPPED)) {
    for (u8 i = 0, playerCount = RaceGlobals::playerCount; i < playerCount; i++) {
      if (RaceGlobals::isUpdateFrame(i)) {
        checkPlayer(i);
      }
    }
    if (mWaitTimer == 0) {
      shortenFuse();
    }
  }
  if (mFuse < 210) {
    mFlashTimer--;
    if (mFlashTimer <= 0) {
      mFlashTimer = mFuse >> 2;
      if (mFlashTimer < 8) {
        mFlashTimer = 8;
      }
    }
  }
}

u32 ItemObjBomb::pack(void* packet, ItemObj* obj, bool send) {
  u8* end = ItemNet::packObj((u8*)packet, obj, send);
  end = ItemNet::packBounce(end, obj ? &((ItemObjBomb*)obj)->mBounce : nullptr, send);
  if (obj && send) {
    return (u32)ItemNet::sendThrow(OBJ_BOMB);
  }
  return (u32)end;
}

void ItemObjBomb::vf_30() {
  ItemObj::vf_30();
  u16 bounces = isThrown() + 2;
  ItemObjThrow::initThrow(bounces);
  resetState();
  if ((mFlags7c & FLAG7C_HELD) && isThrown()) {
    startSound(256, 0.0f);
  }
}

inline void ItemObjBomb::startFalling() {
  resetState();
  setUpdate(&ItemObj::updateBomb);
  mNextState = STATE_GROUND;
  mWaitTimer = 270;
  mFlags78 &= ~FLAG78_THROWN;
  mBounces = 0.0f;
  mModel->getAnmDirector()->play(ANM_FALL, 0.0f, 1.0f);
}

void ItemObjBomb::vf_34() {
  ItemObj::vf_34();
  startFalling();
}

ItemModelAnim sBombAnims[] = {
    {"bomb", ANM_TYPE_CLR},    {"bomb_r", ANM_TYPE_CLR},    {"bomb", ANM_TYPE_TEX_PAT},
    {"wait_a", ANM_TYPE_CHR},  {"wait_c", ANM_TYPE_CHR},    {"touchdown", ANM_TYPE_CHR},
    {"wait_b", ANM_TYPE_CHR},  {nullptr, ANM_TYPE_CHR},
};

void ItemObjBomb::loadModel() {
  ItemObj::loadModel("bomb", "koura_s", sBombAnims, 267, 0);
  mFuseNode = mModel->getResMdl().GetResNode("body_a").GetID();
  mExplosionModel = new ModelDirector(11, mClipInfo, 0);
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "bombCore.brres");
  mExplosionModel->load("bombCore", file, nullptr);
  mExplosionModel->linkAnimation(0, file, "bombCore", ANM_TYPE_CHR, false, nullptr, 9);
  mExplosionModel->linkAnimation(1, file, "bombCore", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mExplosionModel->linkAnimation(2, file, "bombCoreRed", ANM_TYPE_CLR, false, nullptr, 9);
  mExplosionModel->linkAnimation(3, file, "bombCoreBlue1", ANM_TYPE_CLR, false, nullptr, 9);
  mExplosionModel->linkAnimation(4, file, "bombCoreRed1", ANM_TYPE_CLR, false, nullptr, 9);
}

static inline const AnmHolder* getChrAnm(const ModelDirector* model) {
  return model->getAnmDirector()->getActive(ANM_TYPE_CHR);
}

void ItemObjBomb::calcModel() {
  if (mState == STATE_EXPLODE) {
    if (getChrAnm(mExplosionModel)->isDone()) {
      mExplosionModel->setVisible(false);
      mClipInfo->hide();
    } else {
      EGG::Matrix34f mtx;
      mtx.makeT(mPos);
      mExplosionModel->setMtx(mtx);
    }
    Effects::Mgr::sInstance->mItems->fadeBombFuse(mEffectIdx);
    return;
  }
  f32 flashFrames = clamp(remap(mFuse, 10.0f, 100.0f, 4.0f, 12.0f), 4.0f, 12.0f);
  if (mFlashTimer != 0 && mFlashTimer < flashFrames) {
    fadeFlashIn();
  } else {
    fadeFlashOut();
  }
  f32 flash = mFlash;
  mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setFrameAndUpdateRate(flash);
  if (mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx == ANM_WALK) {
    f32 rate = 1.0f;
    if (mFuse < 180) {
      if (mFuse < 60) {
        rate = clamp(remap(mFuse, 60.0f, 30.0f, 2.0f, 3.6f), 2.0f, 3.6f);
      } else {
        rate = clamp(remap(mFuse, 180.0f, 120.0f, 1.0f, 2.0f), 1.0f, 2.0f);
      }
    }
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
  }
  if (mFlags78 & FLAG78_1) {
    calcModelMtx(nullptr, -30.0f);
    return;
  }
  EGG::Matrix34f mtx;
  if (mFlags78 & FLAG78_USES_QUAT) {
    calcModelMtxFromQuat(&mtx);
  } else {
    calcModelMtx(&mtx, 0.0f);
  }
  bool hasFuse = !isDying();
  if ((mFlags7c & FLAG7C_HELD) &&
      (DriverManager::isThrowing(mPlayerIdx, this, 1) || (mFlags7c & 0x4))) {
    hasFuse = false;
  }
  if (hasFuse) {
    mModel->getMtx(mtx);
    u16 idx = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx;
    nw4r::g3d::AnmObjChrRes* anm = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::AnmObjChrRes>(
        mModel->getAnmDirector()->getAnm(idx)->mAnmObj);
    nw4r::g3d::ResAnmChr resAnm = anm->GetResAnm();
    nw4r::g3d::ChrAnmResult result;
    resAnm.GetAnmResult(&result, mFuseNode,
                        mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame());
    EGG::Matrix34f fuse;
    result.GetRotTrans(&fuse);
    PSMTXScaleApply(fuse.mtx, fuse.mtx, mScale.x, mScale.y, mScale.z);
    PSMTXConcat(mtx.mtx, fuse.mtx, fuse.mtx);
    fuse.mtx[0][3] += 40.0f * fuse.mtx[0][0];
    fuse.mtx[1][3] += 40.0f * fuse.mtx[1][0];
    fuse.mtx[2][3] += 40.0f * fuse.mtx[2][0];
    fn_1_2CF1B8(&fuse);
    Effects::Mgr::sInstance->mItems->updateBombFuse(mEffectIdx, fuse);
  } else {
    Effects::Mgr::sInstance->mItems->fadeBombFuse(mEffectIdx);
  }
}

void ItemObjBomb::calcModelClipped() {
  ItemObj::calcModelClipped();
  Effects::Mgr::sInstance->mItems->fadeBombFuse(mEffectIdx);
}

void ItemObjBomb::fadeFlashIn() {
  f32 step = clamp(remap(mFuse, 100.0f, 10.0f, 2.0f, 10.0f), 2.0f, 10.0f);
  f32 flash = mFlash + step;
  mFlash = flash > 20.0f ? 20.0f : flash;
}

void ItemObjBomb::fadeFlashOut() {
  f32 step = clamp(remap(mFuse, 100.0f, 10.0f, 2.0f, 10.0f), 2.0f, 10.0f);
  f32 flash = mFlash - step;
  mFlash = flash < 0.0f ? 0.0f : flash;
}

void ItemObjBomb::hide() {
  ItemObj::hide();
  mExplosionModel->setVisible(false);
}

void ItemObjBomb::onSpawn() {
  ItemObj::onSpawn();
  reset();
  u8 playerIdx = getPlayerIdx();
  mColor = COLOR_NORMAL;
  if (RaceGlobals::isTeamMode) {
    System::BattleTeam team = System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mTeam;
    if (team == System::BATTLE_TEAM_RED) {
      mColor = COLOR_RED;
    }
    if (team == System::BATTLE_TEAM_BLUE) {
      mColor = COLOR_BLUE;
    }
  }
  mFlash = 0.0f;
  mModel->getAnmDirector()->play(mColor != COLOR_NORMAL, 0.0f, 1.0f);
  f32 frame = mColor * 2;
  mModel->getAnmDirector()->play(ANM_TEXTURE, frame, 0.0f);
  mModel->getAnmDirector()->play(ANM_HELD, 0.0f, 1.0f);
}

void ItemObjBomb::initLight() {
  ItemObj::initLight();
  mModel->getAnmDirector()->play(ANM_FALL, 0.0f, 1.0f);
}

void ItemObjBomb::reset() {
  resetState();
  mFuse = 300;
  mFlashTimer = 0;
  mClosestPlayer = 12;
  mClosestDistance = 3.4028235e38f;
  mWaitTimer = 0;
  mIsHarmless = false;
}

// Keeps the player if they are closer than the last one.
void ItemObjBomb::checkPlayer(u32 playerIdx) {
  if (playerIdx >= RaceGlobals::playerCount) {
    return;
  }
  if (playerIdx == getThrowerIdx()) {
    return;
  }
  if (isSameTeam(playerIdx)) {
    return;
  }
  bool isOut = false;
  ItemPlayer* player = &ItemManager::spInstance->mPlayers[playerIdx];
  if (KartObjectProxy_isRespawning(player) || player->mUseTimer > 0) {
    isOut = true;
  }
  if (isOut) {
    return;
  }
  if (mClosestPlayer < 12) {
    mClosestDistance = PSVECSquareDistance(
        (const Vec*)&mPos,
        (const Vec*)&Kart::KartObjectManager::spInstance->getObject(mClosestPlayer)->getPos());
  }
  f32 distance = PSVECSquareDistance((const Vec*)&mPos, (const Vec*)&player->getPos());
  if (distance < mClosestDistance) {
    mClosestPlayer = playerIdx;
    mClosestDistance = distance;
  }
}

static inline f32 square(f32 x) { return x * x; }

// The closer the player, the sooner the bomb goes off.
void ItemObjBomb::shortenFuse() {
  if (mClosestDistance > sBlastDistance * square(8.0f)) {
    return;
  }
  if (mClosestDistance > sBlastDistance * square(4.0f)) {
    limitFuse(sFuse);
  } else if (mClosestDistance > sBlastDistance * square(2.0f)) {
    limitFuse(sFuse >> 1);
  } else if (mClosestDistance > sBlastDistance) {
    limitFuse(sFuse >> 2);
  } else if (mFuse > 4) {
    mFuse = 4;
    mFlashTimer = 3;
  }
}

s32 ItemObjBomb::onBreak() {
  if (mState != STATE_EXPLODE) {
    resetState();
    mNextState = STATE_EXPLODE;
    setUpdate(&ItemObj::updateBomb);
    setVisible(false, false);
    f32 height = mHeight;
    mPos.x -= mAxes.mUp.x * height;
    mPos.y -= mAxes.mUp.y * height;
    mPos.z -= mAxes.mUp.z * height;
    mFlags78 &= ~FLAG78_ON_GROUND;
    mFlags78 |= 0x40;
    if ((mFlags78 & FLAG78_BREAK_DRAGGED) && (mFlags7c & FLAG7C_SENT)) {
      initBoxCol(false);
      mFlags7c |= 0x8000;
    }
    mFlags78 &= ~FLAG78_20000;
    if (!mClipInfo->isClipped()) {
      s32 color = 0;
      if (mColor == COLOR_RED) {
        color = 1;
      } else if (mColor == COLOR_BLUE) {
        color = 2;
      }
      Effects::Mgr::sInstance->mItems->createBombExplosion(mPos, 1.2f, color);
    }
    CameraManager::spInstance->startShake(mClipInfo, 1, 0, 23);
  }
  return BREAK_LATER;
}

void ItemObjBomb::onRelease() { startFalling(); }

void ItemObjBomb::onRemove() {
  Effects::Mgr::sInstance->mItems->fadeBombFuse(mEffectIdx);
  mExplosionModel->setVisible(false);
  ItemObj::onRemove();
}

void ItemObjBomb::alertDrivers(const EGG::Vector3f& pos) {
  fn_1_27D75C(DriverManager::spInstance, pos, pos, 5000.0f, 40, 10, 0, 30);
}

f32 ItemObjBomb::getMaxScaleFactor() const {
  return (mFlags7c & FLAG7C_DUMMY) ? 30.0f : sMaxScaleFactor;
}

f32 ItemObjBomb::getScaleFactorStep() const {
  return (mFlags7c & FLAG7C_DUMMY) ? 2.6f : sScaleFactorStep;
}

} // namespace Item
