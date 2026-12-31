// Cannonballs of the Shy Guy ship on GBA Shy Guy Beach.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHeyhoBall.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/HeyHoGBA.hpp

#include "field/Rail.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/MapObjProjectile.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"

class ObjHeyhoBallGBA : public Objects::MapObjProjectile, public StatePtmfTrigger<ObjHeyhoBallGBA> {
public:
  enum State { STATE_HIDDEN, STATE_FALL, STATE_BLINK, STATE_EXPLODE };
  enum Strength { STRENGTH_LAUNCH, STRENGTH_SPIN };

  explicit ObjHeyhoBallGBA(const System::MapdataGeoObj& gobj);
  ~ObjHeyhoBallGBA() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadAnimations() override {
    const char* names[1] = {"HeyhoBallGBA_blink"};
    AnmType types[1] = {ANM_TYPE_CLR};
    linkAnimations(names, types, 1, nullptr);
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  virtual void enterHidden();
  virtual void calcHidden();
  virtual void enterFall();
  virtual void calcFall();
  virtual void enterBlink();
  virtual void calcBlink();
  virtual void enterExplode();
  virtual void calcExplode();
  virtual u32 getAnimationCount() { return 1; }

  void setStart(const EGG::Vector3f& position) override;
  void shoot() override { mNextState = STATE_FALL; }

  void loadExplosionModel();
  void resetExplosionModel();
  void startExplosionModel();
  void calcExplosionScale();
  void resetScale();
  void updateEffects();

  ModelDirector* mExplosionModel; // 0xd4
  EGG::Effect* mExplosionEffect;  // 0xd8
  u16 mShotPoint;                 // 0xdc, point of the ship's route
  f32 mAirtime;                   // 0xe0, frames from the shot to the landing
  EGG::Vector3f mShipPosition;    // 0xe4
  EGG::Vector3f mTarget;          // 0xf0
  EGG::Vector3f mDirection;       // 0xfc, without the height
  f32 mDistance;                  // 0x108
  f32 mHeight;                    // 0x10c
  f32 mSpeedXZ;                   // 0x110
  f32 mStartSpeedY;               // 0x114
  f32 mBlastRatio;                // 0x118, size of the explosion against the size of the ball
  f32 mScaleRate;                 // 0x11c
  EGG::Vector3f mCurPosition;     // 0x120
  s32 mStrength;                  // 0x12c
  bool mIsHidden;                 // 0x130, on all screens

  static f32 sGravity;
  static f32 sUnused;
  static u32 sBlinkDuration;
  static f32 sGroundOffset;
  static f32 sBlastRadius;
  static s32 sLandEffectLead;
  static f32 sBlinkRate;
  static f32 sFastBlinkRate;
  static f32 sScalePeakFrame;
  static StatePtmfTrigger<ObjHeyhoBallGBA>::Entry sStates[4];

  static u16 sExplosionFrames;
  static u16 sSpinStartFrame;
  static u16 sExplodeDuration;
};
static_assert(sizeof(ObjHeyhoBallGBA) == 0x134);

/// Effect of the course objects, the same as EGG::Effect.
class ObjEggEffect : public EGG::Effect {
public:
  ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override {}
};

/// Resource file with the alignment check of the debug library.
class CheckedResFile : public nw4r::g3d::ResFile {
public:
  CheckedResFile(void* data) {
    typedef nw4r::g3d::ResCommon<nw4r::g3d::ResFileData> Base;
    static_cast<Base&>(*this) = Base(data);
    ((u32)data & 0x1f) ? VWarning("g3d_resfile_ac.h", 0x4a, "NW4R:Failed assertion !((u32)p & 0x1f)") : (void)0;
  }
};

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

u16 ObjHeyhoBallGBA::sExplosionFrames;
u16 ObjHeyhoBallGBA::sSpinStartFrame;
u16 ObjHeyhoBallGBA::sExplodeDuration;

f32 ObjHeyhoBallGBA::sGravity = 4.0f;
f32 ObjHeyhoBallGBA::sUnused = 130.0f;
u32 ObjHeyhoBallGBA::sBlinkDuration = 180;
f32 ObjHeyhoBallGBA::sGroundOffset = -50.0f;
f32 ObjHeyhoBallGBA::sBlastRadius = 1500.0f;
s32 ObjHeyhoBallGBA::sLandEffectLead = 5;
f32 ObjHeyhoBallGBA::sBlinkRate = 3.0f;
f32 ObjHeyhoBallGBA::sFastBlinkRate = 20.0f;
f32 ObjHeyhoBallGBA::sScalePeakFrame = 40.0f;

StatePtmfTrigger<ObjHeyhoBallGBA>::Entry ObjHeyhoBallGBA::sStates[4] = {
    {STATE_HIDDEN, &ObjHeyhoBallGBA::enterHidden, &ObjHeyhoBallGBA::calcHidden},
    {STATE_FALL, &ObjHeyhoBallGBA::enterFall, &ObjHeyhoBallGBA::calcFall},
    {STATE_BLINK, &ObjHeyhoBallGBA::enterBlink, &ObjHeyhoBallGBA::calcBlink},
    {STATE_EXPLODE, &ObjHeyhoBallGBA::enterExplode, &ObjHeyhoBallGBA::calcExplode},
};

ObjHeyhoBallGBA::ObjHeyhoBallGBA(const System::MapdataGeoObj& gobj)
    : MapObjProjectile(gobj, "\x92\x65\x8a\xdb"), mShotPoint(gobj.getSetting(0)), mAirtime(gobj.getSetting(1)) {
  1.0f; // left over from a header function
  registerManagedObject();
  initStates(this, sStates);
  const System::MapdataGeoObj::SData* data = gobj.getData();
  f32 z = data->translation.z;
  f32 y = data->translation.y;
  f32 x = data->translation.x;
  mTarget.x = x;
  mTarget.y = y;
  mTarget.z = z;
  loadClipInfo();
  loadExplosionModel();
  mExplosionEffect = new EGG::Effect("rk_bombHei", 0);
}

void ObjHeyhoBallGBA::onStart() {
  mNextState = STATE_HIDDEN;
  mShipPosition = lbl_802A4100;
  mCurPosition = mPosition;
  sSpinStartFrame = 32;
  sExplodeDuration = 46;
  mStrength = STRENGTH_LAUNCH;
  mIsHidden = false;
  resetExplosionModel();
  setVisible(false);
  linkSound(0);
  resizeEntity(sBlastRadius, 0.0f);
  mBlastRatio = sBlastRadius / getCollisionSizeX();
}

void ObjHeyhoBallGBA::update() {
  calcState();
  setPosition(mCurPosition);
  updateEffects();
}

KartReaction ObjHeyhoBallGBA::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                          ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (MapObjManager::spInstance->mIsTimeTrial) {
    if (mCurrentState == STATE_EXPLODE) {
      if (mStrength == STRENGTH_LAUNCH) {
        kartReaction = (KartReaction)0x20;
      } else {
        kartReaction = KART_REACTION_SPIN_SOME_SPEED;
        push.x = push.y = push.z = 0.0f;
      }
    } else {
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
    }
    return kartReaction;
  }

  if (mStrength == STRENGTH_SPIN) {
    if (kartReaction == 0x20) {
      kartReaction = KART_REACTION_SPIN_SOME_SPEED;
    }
    push.x = push.y = push.z = 0.0f;
  }
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState != STATE_EXPLODE && !MapObjManager::spInstance->mIsTimeTrial) {
      mNextState = STATE_EXPLODE;
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState != STATE_EXPLODE && !MapObjManager::spInstance->mIsTimeTrial) {
      mNextState = STATE_EXPLODE;
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjHeyhoBallGBA::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                              ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState != STATE_EXPLODE) {
      mNextState = STATE_EXPLODE;
    }
    break;
  case OBJECT_REACTION_4:
    if (mCurrentState != STATE_EXPLODE) {
      mNextState = STATE_EXPLODE;
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState != STATE_EXPLODE) {
      mNextState = STATE_EXPLODE;
    }
    break;
  case OBJECT_REACTION_6:
    if (mCurrentState != STATE_EXPLODE) {
      mNextState = STATE_EXPLODE;
    }
    break;
  }
  return itemReaction;
}

void ObjHeyhoBallGBA::enterHidden() { setVisible(false); }

void ObjHeyhoBallGBA::calcHidden() {
  if (mStateFrames == 100) {
    mCurPosition = mShipPosition;
  }
}

void ObjHeyhoBallGBA::enterFall() {
  setVisible(true);
  if (!getEntity()) {
    initEntity(0.0f);
    resizeEntity(sBlastRadius, 0.0f);
  }
}

void ObjHeyhoBallGBA::calcFall() {
  startNewSoundLimited(0x333, 0.0f);
  f32 y = mCurPosition.y + (mStartSpeedY - sGravity * mStateFrames);
  if (y <= mTarget.y + sGroundOffset) {
    mNextState = STATE_BLINK;
    copy(mCurPosition,
         Vec3_scale(Vec3_add(Vec3_add(mCurPosition, mTarget), Vec3_scale(RKSystem_ey, sGroundOffset)), 0.5f));
  } else {
    mCurPosition.y = y;
    mCurPosition.x += mDirection.x * mSpeedXZ;
    mCurPosition.z += mDirection.z * mSpeedXZ;
  }
}

void ObjHeyhoBallGBA::enterBlink() {
  copy(mCurPosition, Vec3_add(mTarget, Vec3_scale(RKSystem_ey, sGroundOffset)));
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(1.0f);
  startSoundLimited(0x334, 0.0f);
}

void ObjHeyhoBallGBA::calcBlink() {
  if (mStateFrames >= sBlinkDuration) {
    mNextState = STATE_EXPLODE;
  }
  f32 rate = sBlinkRate;
  if (mStateFrames > sBlinkDuration - 60) {
    rate = sFastBlinkRate;
  }
  mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(rate);
  holdSoundLimited(0x335, 0.0f);
}

void ObjHeyhoBallGBA::enterExplode() {
  setVisible(false);
  mScaleRate = (1.2f * mBlastRatio - 1.0f) / sScalePeakFrame / sScalePeakFrame;
  startExplosionModel();
  startSoundLimited(0x336, 0.0f);
}

void ObjHeyhoBallGBA::calcExplode() {
  if (mStateFrames >= sExplodeDuration) {
    resetScale();
    if (getEntity()) {
      removeEntity();
    }
    mNextState = STATE_HIDDEN;
    mStrength = STRENGTH_LAUNCH;
  } else {
    calcExplosionScale();
    if (mStateFrames >= sSpinStartFrame) {
      mStrength = STRENGTH_SPIN;
    } else {
      mStrength = STRENGTH_LAUNCH;
    }
    f32 radius = sBlastRadius;
    Item::ItemManager::spInstance->hitObjs(mPosition, Item::OBJ_BOMB, radius);
  }
}

void ObjHeyhoBallGBA::setStart(const EGG::Vector3f& position) {
  mShipPosition = position;
  copy(mDirection, VEC3_sub(Vec3_add(mTarget, Vec3_scale(RKSystem_ey, sGroundOffset)), mShipPosition));
  mDirection.y = 0.0f;
  mDirection.normalise2();
  f32 x = mShipPosition.x - mTarget.x;
  f32 z = mShipPosition.z - mTarget.z;
  mDistance = EGG::Mathf::sqrt(x * x + z * z);
  f32 height = mTarget.y + sGroundOffset - mShipPosition.y;
  mSpeedXZ = mDistance / mAirtime;
  mHeight = height;
  mStartSpeedY = mHeight / mAirtime + 0.5f * sGravity * mAirtime;
}

void ObjHeyhoBallGBA::loadExplosionModel() {
  mExplosionModel = new ModelDirector(11, getClipInfo(), 0);
  CheckedResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, "bombCore.brres");
  mExplosionModel->load("bombCore", file, nullptr);
  mExplosionModel->linkAnimation(0, file, "bombCore", ANM_TYPE_CHR, false, nullptr, 9);
  mExplosionModel->linkAnimation(1, file, "bombCore", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mExplosionModel->linkAnimation(2, file, "bombCoreRed", ANM_TYPE_CLR, false, nullptr, 9);
}

void ObjHeyhoBallGBA::resetExplosionModel() {
  mExplosionModel->prepareAllAnimations();
  mExplosionModel->setVisible(false);
  sExplosionFrames = mExplosionModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount();
}

void ObjHeyhoBallGBA::startExplosionModel() {
  f32 scale = sBlastRadius / 900.0f;
  mExplosionModel->setVisible(true);
  EGG::Matrix34f mtx;
  ModelDirector* model = mExplosionModel;
  model->getMtx(mtx);
  setColumn(mtx, 3, mTarget);
  model->setMtx(mtx);
  mExplosionModel->setScale(scale);
  mExplosionModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mExplosionModel->getAnmDirector()->play(2, 0.0f, 1.0f);
}

void ObjHeyhoBallGBA::calcExplosionScale() {
  f32 scale = 1.2f * mBlastRatio + -mScaleRate * (mStateFrames - sScalePeakFrame) * (mStateFrames - sScalePeakFrame);
  if (scale >= mBlastRatio) {
    scale = mBlastRatio;
  }
  setScale(scale);
}

void ObjHeyhoBallGBA::resetScale() {
  setScale(1.001f);
  mExplosionModel->setVisible(false);
}

void ObjHeyhoBallGBA::updateEffects() {
  bool isHidden = isHiddenOnAllScreens(this);
  bool isAboutToLand = false;
  if (mCurrentState == STATE_FALL) {
    f32 landFrame = mAirtime - (f32)sLandEffectLead;
    if (landFrame == mStateFrames) {
      isAboutToLand = true;
    }
  }
  if (isAboutToLand && !isHidden) {
    ObjEggEffect effect("rk_HeyhoBallGBA");
    effect.create();
    effect.setPos(mTarget);
    effect.calc();
  }
  bool isExplosionStart = mCurrentState == STATE_EXPLODE && mStateFrames == 0;
  if (isExplosionStart) {
    f32 scale = sBlastRadius / 900.0f;
    mExplosionEffect->create();
    mExplosionEffect->setPos(mTarget);
    mExplosionEffect->setScale(scale);
  }
  bool isNowHidden = isHidden && !mIsHidden;
  bool isNowVisible = !isHidden && mIsHidden;
  if (isNowVisible) {
    mExplosionEffect->setDisableDraw(false);
  } else if (isNowHidden) {
    mExplosionEffect->setDisableDraw(true);
  }
  mExplosionEffect->calc();
  mIsHidden = isHidden;
}

ObjHeyhoBallGBA::~ObjHeyhoBallGBA() {}
