#define NW4R_MATH_BROADWAY
#include "model/TicoModel.hpp"

#include <egg/core/eggHeap.hpp>
#include <nw4r/math/mathTypes.hpp>

#include "item/ItemMath.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "model/MaterialAccess.hpp"
#include "system/RaceManager.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
extern ClipInfo* lbl_1_bss_4274;

bool fn_1_2C3B70(Kart::KartObjectProxy* kart);
void fn_1_2C3400(Kart::KartObjectProxy* kart, ModelDirector* model);
void KartObjectProxy_getBodyMatCol1_80590C6C(Kart::KartObjectProxy* kart, EGG::Vector3f* up);
const EGG::Vector3f& PlayerPointers_getMalCol2(const Kart::KartObjectProxy* kart);
const EGG::Vector3f* PlayerPointers_getPlayerPhysicsHolderPosition(Kart::KartObjectProxy* kart);
}

/// The part of the kart that this file needs besides the class.
struct TicoKartView {
  u8 _00[0x6c];
  ModelDirector* mDriverModel; // 0x6c
};

static inline ModelDirector* getDriverModel(Kart::KartObjectProxy* kart) {
  return ((TicoKartView*)kart)->mDriverModel;
}

static inline ClipInfo* getClipInfo() { return lbl_1_bss_4274; }

static inline void turnTowards(EGG::Vector3f& dir, const EGG::Vector3f& to, f32 t) {
  VEC3Lerp(&dir, &dir, &to, t);
  Item::normalize(dir);
}

// Moves x towards a value, at most by step.
static inline f32 approach(f32 x, f32 to, f32 step) {
  if (to > x) {
    f32 next = x + step;
    return next > to ? to : next;
  } else {
    f32 next = x - step;
    return next < to ? to : next;
  }
}

static inline void follow(EGG::Vector3f& v, const EGG::Vector3f& to, f32 x, f32 y, f32 z) {
  v.x = Item::lerp(v.x, to.x, x);
  v.y = Item::lerp(v.y, to.y, y);
  v.z = Item::lerp(v.z, to.z, z);
}

TicoModel::TicoModel(Kart::KartObjectProxy* kart) {
  mKart = kart;
  mOffsetDir.set(0.0f, 1.0f, 0.0f);
  const EGG::Vector3f& pos = kart->getPos();
  mPosition.x = pos.x;
  mPosition.y = pos.y;
  mPosition.z = pos.z;
  mAxes.reset();
  mModel = new ModelDirector(kart->isGhost() ? 1 : 10, getClipInfo(), ModelDirector::FLAG_CLIP_DISTANCE);
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 0, "tico.brres");
  mModel->loadWithOption("tico", file, 0x120, nullptr);
  mModel->linkAnimation(0, file, "wait", ANM_TYPE_CHR, false, nullptr, 9);
  mModel->prepareAllAnimations();
  fn_1_2C3400(mKart, mModel);
  Light* light = getDriverModel(kart)->mLight;
  if (light) {
    mModel->setLight(light);
  }
  mBrightness = 1.0f;
  mSpeed = lbl_802A4100;
  mTurn = 0.0f;
}

// True while the Luma stays at a fixed place above the kart.
inline bool TicoModel::isAttached() const {
  return (mKart->kartState()->field(2) & 0x6000) ||
         !System::RaceManager::spInstance->isAtLeastStage(System::RACE);
}

void TicoModel::update() {
  Kart::KartMove* move = mKart->kartMove();
  if (fn_1_2C3B70(mKart)) {
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
  } else {
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  }

  bool attached = isAttached();

  EGG::Vector3f up;
  if (attached) {
    mAxes.setMtx(mKart->getPose());
  } else {
    KartObjectProxy_getBodyMatCol1_80590C6C(mKart, &up);
    EGG::Vector3f moveUp;
    moveUp.x = move->smoothedUp().x;
    moveUp.y = move->smoothedUp().y;
    moveUp.z = move->smoothedUp().z;
    VEC3Lerp(&mAxes.mUp, &mAxes.mUp, up.y > moveUp.y ? &up : &moveUp, 0.05f);

    mTurn = approach(mTurn, mKart->kartState()->on(Kart::KART_FLAG_OVER_ZIPPER) ? 1.0f : 0.0f, 0.05f);
    f32 turn = mTurn;
    mAxes.mFront.x = move->intVelDir().x;
    mAxes.mFront.y = move->intVelDir().y;
    mAxes.mFront.z = move->intVelDir().z;
    if (turn > 0.0f) {
      turnTowards(mAxes.mFront, PlayerPointers_getMalCol2(mKart), turn);
    }
    mAxes.fixUpFront();
  }

  EGG::Vector3f scale;
  getDriverModel(mKart)->getScale(scale);
  mModel->setScale(scale);

  if (attached) {
    f32 distance = 90.0f * scale.y;
    const EGG::Vector3f& pos = mKart->getPos();
    mPosition.x = pos.x + RKSystem_ey.x * distance;
    mPosition.y = pos.y + RKSystem_ey.y * distance;
    mPosition.z = pos.z + RKSystem_ey.z * distance;
    mOffsetDir.set(0.0f, 1.0f, 0.0f);
  } else {
    EGG::Vector3f target = mKart->getPos();
    target.y -= move->hopPosY();
    if (up.y < 0.0f) {
      up.y = -up.y;
    }
    VEC3Lerp(&mOffsetDir, &mOffsetDir, &up, 0.05f);
    Item::addScaled(target, mOffsetDir, 90.0f * scale.y);
    VEC3Add(&target, &target, playerPointers_getSpeed(mKart));

    EGG::Vector3f speed = lbl_802A4100;
    if (mKart->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
      VEC3Sub(&speed, &mKart->getPos(),
                          PlayerPointers_getPlayerPhysicsHolderPosition(mKart));
      VEC3Sub(&speed, &speed, playerPointers_getSpeed(mKart));
    }
    if (VEC3LenSq(&speed) > VEC3LenSq(&mSpeed)) {
      follow(mSpeed, speed, 1.0f, 1.0f, 1.0f);
    } else {
      follow(mSpeed, speed, 0.4f, 0.2f, 0.4f);
    }
    VEC3Add(&mPosition, &mPosition, &mSpeed);
    follow(mPosition, target, 0.4f, 0.2f, 0.4f);
  }

  EGG::Matrix34f mtx;
  mAxes.toMtx(mtx, mPosition);
  mModel->setMtx(mtx);
}

void TicoModel::setBrightness(f32 brightness) {
  if (mBrightness == brightness) {
    return;
  }
  GXColor color = {0, 0, 0, 0};
  color.r = Item::clamp(Item::lerp(0.0f, 189.0f, brightness), 0.0f, 189.0f);
  color.g = Item::clamp(Item::lerp(0.0f, 92.0f, brightness), 0.0f, 92.0f);
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    nw4r::g3d::ScnMdl::CopiedMatAccess access(mModel->mScnMdls[i]->getScnMdl(), 0);
    nw4r::g3d::ResMatTevColor tev = access.GetResMatTevColorEx();
    GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tev, (GXTevRegID)3, color);
    tev.DCStore(false);
  }
  mBrightness = brightness;
}

void TicoModel::resetPosition() {
  const EGG::Vector3f& pos = mKart->getPos();
  mPosition.x = pos.x;
  mPosition.y = pos.y;
  mPosition.z = pos.z;
}
