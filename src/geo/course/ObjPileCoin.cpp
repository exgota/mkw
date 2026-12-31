#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "geo/course/ObjPileCoin.hpp"

#include <stdio.h>

#include "battle/CoinManager.hpp"
#include "camera/CameraManager.hpp"
#include "field/CourseModel.hpp"
#include "field/VectorUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartParam.hpp"
#include "kart/KartState.hpp"

using namespace Field;

extern "C" {
int strcmp(const char*, const char*);
const f32* KartObjectProxy_getDriverDispEntry(const Kart::KartObjectProxy* kart); // the driver's place in the vehicle
const f32* PlayerPointers_getKartDriverDispParams(const Kart::KartObjectProxy* kart);
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f lbl_802A4148; // ez
}
extern EGG::Vector3f RKSystem_ey;

static f32 sTurnRate = 1.0f;
static f32 sCoinHeight = 15.91f;
static f32 sRaisedHeight = 350.0f;
static f32 sMegaScale = 1.7f;
static f32 sHeightScale = 1.0f;
u8 sPileCoinColor[4] = {0xff, 0, 0, 0};

ObjPileCoin::ObjPileCoin(u8 playerId)
    : ObjectCollidable("coin", lbl_802A4100, lbl_802A4148, EGG::Vector3f(1.0f, 1.0f, 1.0f),
                       (u32) "\x90\xcf\x8f\xe3\x82\xb0\x83\x52\x83\x43\x83\x93") { // "coins piled up"
  mPlayerId = playerId;
  mScreenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  mKart = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  mIsLocal = System::RaceConfig::spInstance->mRaceScenario.getPlayerType(mPlayerId) ==
             System::RaceConfig::Player::TYPE_REAL_LOCAL;
  mIsHidden = false;
}

ObjPileCoin::~ObjPileCoin() {}

void ObjPileCoin::onStart() {
  Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  f32 z = PlayerPointers_getKartDriverDispParams(kart)[1] + KartObjectProxy_getDriverDispEntry(kart)[3];
  f32 y = PlayerPointers_getKartDriverDispParams(kart)[0] + KartObjectProxy_getDriverDispEntry(kart)[2];
  mOffset.set(0.0f, y, z);
  mIsHidden = false;
  setVisible(false);
}

void ObjPileCoin::vf18() {
  const Battle::CoinManager* coinManager = Battle::CoinManager::spInstance;
  u8 count = coinManager->mCoinCounts[mPlayerId] > 100 ? (u8)100 : coinManager->mCoinCounts[mPlayerId];
  if (count != 0) {
    setScaleY(count * sHeightScale);

    EGG::Vector3f offset = mOffset;
    f32 ratio = sMegaScale / mKart->kartStats()->megaScale;
    EGG::Vector3f scale = Vec3_scale(mKart->getScale(), ratio);
    if (1.0f < scale.x && 1.0f < scale.y && 1.0f < scale.z) {
      offset.set(offset.x * scale.x, offset.y * scale.y, offset.z * scale.z);
    }
    EGG::Vector3f raise = lbl_802A4100;
    const Kart::KartState* state = mKart->kartState();
    if (state->on(Kart::KART_FLAG_STH_93) ||
        (state->on(Kart::KART_FLAG_SHOCKED) && state->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ))) {
      raise.y = sRaisedHeight;
    }
    EGG::Vector3f half(0.0f, sHeightScale * (count * sCoinHeight) / 2.0f, 0.0f);

    EGG::Vector3f front;
    EGG::Matrix34f offsetMtx;
    EGG::Vector3f top = Vec3_add(offset, half);
    EGG::Vector3f position = Vec3_add(top, raise);
    offsetMtx.makeT(position);

    if (!mKart->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
      PlayerPointers_getBodyFront(mKart, &front);
      front.y = 0.0f;
      if (!front.isSmall()) {
        front.normalise2();
        EGG::Vector3f from = mForward;
        EGG::Vector3f to = front;
        mForward = interpolate(from, to, sTurnRate);
      }
    }

    EGG::Matrix34f kartMtx;
    setColumn(kartMtx, 3, mKart->getPos());
    setColumn(kartMtx, 0, VEC3_fromCross(RKSystem_ey, mForward));
    setColumn(kartMtx, 1, RKSystem_ey);
    setColumn(kartMtx, 2, mForward);

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    offsetMtx.multiplyTo(mtx, mtx);
    kartMtx.multiplyTo(mtx, mtx);
    setTransformAndPosition(mtx);

    for (s8 i = 0; i < mScreenCount; i++) {
      // The players see their own coins only from outside
      const RaceCamera* camera = CameraManager::spInstance->mSortedCameras[i];
      if (mPlayerId == camera->getPlayerId() && mIsLocal && !CameraManager::spInstance->isLiveView()) {
        mModel->disableScreen(i);
      } else {
        mModel->enableScreen(i);
      }
    }
    mModel->getAnmDirector()->play(0, count - 1, 0.0f);
    setVisible(true);
  } else {
    setVisible(false);
  }
}

void ObjPileCoin::loadModels() {
  if (strcmp(getBrresName(), "-") == 0) {
    return;
  }

  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  if (!ModelDirector::resFileExists(1, path) && !ModelDirector::resFileExists(1, path)) {
    return;
  }

  ModelDirector::bindResFile(mResFile, 1, path, CourseModel::spInstance->getCourseRes());
  mModel = new ModelDirector(getDrawPriority(), 8);
  mModel->load(getSubFileName(), mResFile, nullptr);
}
