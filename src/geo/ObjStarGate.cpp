#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "field/VectorDivide.hpp"
#include "geo/ObjStarGate.hpp"

#include <stdio.h>

#include <nw4r/g3d/g3d_resmat.hpp>
#include <nw4r/math/mathTriangular.hpp>

#include "field/CollisionEntries.hpp"
#include "field/CourseModel.hpp"
#include "field/VectorUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "sound/RaceRSARPlayer.hpp"
#include "system/KPadDirector.hpp"
#include "system/RaceMode.hpp"

using namespace Field;

enum {
  SOUND_GATE_ACTIVE = 0x31a,
  SOUND_GATE_PASSED = 0x31b,
  SOUND_LAST_GATE_PASSED = 0x31c,
  SOUND_WRONG_GATE = 0x31d,
};
enum { RUMBLE_GATE_PASSED = 0x2a };

#define KCL_TYPE_GATE (KCL_TYPE_DIRECTIONAL | KCL_TYPE_BIT(COL_TYPE_ITEM_STATE_MODIFIER))

u16 ObjStarGate::sNextNumber = 1;
static f32 sPassedEffectSpeed = 2.0f; // of the kart's speed
static f32 sShadowHeight = 1.5f;
static f32 sHighShadowHeight = 30.0f;
static f32 sTiltedShadowDepth = 1.6f;
u8 sStarGateColor[4] = {0, 0xff, 0, 0};

u16 ObjStarGate::sCount;
u16 ObjStarGate::sPassedNumber;

ObjStarGate::ObjStarGate(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj, "\x83\x58\x83\x5e\x81\x5b\x83\x51\x81\x5b\x83\x67"), // "star gate"
      EffectList(EFFECT_COUNT) {
  mIndex = sCount;
  mNumber = mGobj->getSetting(0);
  mShownAfter = mGobj->getSetting(1);
  mHasHighShadow = mGobj->getSetting(2) != 0;
  create(EFFECT_GATE, "rk_starGateIn", true);
  create(EFFECT_PASSED, "rk_starGate", false);
  sCount++;
}

ObjStarGate::~ObjStarGate() { sCount--; }

void ObjStarGate::onStart() {
  if (mIndex == 0) {
    sPassedNumber = 0;
    sNextNumber = 1;
  }
  EffectList::fadeAll();
  setState(STATE_WAITING);
  linkSound(0);
}

void ObjStarGate::update() {
  while (true) {
    if (mState == STATE_WAITING) {
      if (mStep == 0) {
        setVisible(false);
        mStep = 1;
      } else {
        if (mShownAfter <= sPassedNumber) {
          setState(STATE_SHOWN);
        }
        return;
      }
    } else if (mState == STATE_SHOWN) {
      setVisible(true);
      setState(STATE_ACTIVE);
    } else if (mState == STATE_ACTIVE) {
      if (mStep == 0) {
        setVisible(true);
        EffectList::start(EFFECT_GATE);
        EffectList::setScale(EFFECT_GATE, getScale());
        EffectList::setMtx(EFFECT_GATE, getTransform());
        mStep = 1;
      } else {
        EffectList::calc(EFFECT_GATE);
        holdSoundLimited(SOUND_GATE_ACTIVE, 0.0f);
        return;
      }
    } else if (mState == STATE_PASSED) {
      if (mStep == 0) {
        setVisible(false);
        EffectList::kill(EFFECT_GATE);
        EffectList::start(EFFECT_PASSED);
        EffectList::setScale(EFFECT_PASSED, getScale());
        EffectList::setPosition(EFFECT_PASSED, Kart::KartObjectManager::spInstance->getObject(0)->getPos());
        EffectList::setRotation(EFFECT_PASSED, getTransform());
        EffectList::setVelocity(EFFECT_PASSED,
                             Vec3_scale(*playerPointers_getSpeed(Kart::KartObjectManager::spInstance->getObject(0)),
                                        sPassedEffectSpeed));
        sPassedNumber = mNumber;
        sNextNumber = mNumber + 1;

        System::RaceManager::spInstance->addMissionScore(System::OBJECTIVE_TOGATE01);
        if (mNumber >= sCount) {
          System::RaceManager::spInstance->endMission(System::OBJECTIVE_TOGATE01, 0);
        }
        mStep = 1;
      } else {
        EffectList::calcAll();
        return;
      }
    }
  }
}

void ObjStarGate::loadModels() {
  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  path[sizeof(path) - 1] = '\0';
  if (!ModelDirector::resFileExists(1, path) && !ModelDirector::resFileExists(1, path)) {
    return;
  }

  ModelDirector::bindResFile(mResFile, 1, path, CourseModel::spInstance->getCourseRes());
  nw4r::g3d::ResMdl model = ModelDirector::getResMdl(getSubFileName(), mResFile);
  u32 textureCount = mResFile.GetResTexNumEntries();

  // Which texture shows which digit
  u32 digitTextures[10];
  for (u32 i = 0; i < 10; i++) {
    char name[0x20];
    snprintf(name, sizeof(name), "starG.%1d", i);
    name[sizeof(name) - 1] = '\0';
    for (digitTextures[i] = 0; digitTextures[i] < textureCount; digitTextures[i]++) {
      if (strcmp(mResFile.GetResTex(digitTextures[i]).GetName(), name) == 0) {
        break;
      }
    }
  }
  u32 emptyTexture;
  for (emptyTexture = 0; emptyTexture < textureCount; emptyTexture++) {
    if (strcmp(mResFile.GetResTex(emptyTexture).GetName(), "starG._") == 0) {
      break;
    }
  }

  // One digit goes in the center, two go left and right
  if (mNumber < 10) {
    nw4r::g3d::ResMat material(nullptr);
    material = model.GetResMat("ef_starG_numCenter");
    material.Release("starG.0");
    material.Bind(mResFile.GetResTex(digitTextures[mNumber]), "starG.0");
    material = model.GetResMat("ef_starG_numLeft");
    material.Release("starG.1");
    material.Bind(mResFile.GetResTex(emptyTexture), "starG.1");
    material = model.GetResMat("ef_starG_numRight");
    material.Release("starG.2");
    material.Bind(mResFile.GetResTex(emptyTexture), "starG.2");
  } else if (10 <= mNumber) {
    if (mNumber < 100) {
      nw4r::g3d::ResMat material(nullptr);
      material = model.GetResMat("ef_starG_numCenter");
      material.Release("starG.0");
      material.Bind(mResFile.GetResTex(emptyTexture), "starG.0");
      material = model.GetResMat("ef_starG_numLeft");
      material.Release("starG.1");
      material.Bind(mResFile.GetResTex(digitTextures[mNumber / 10]), "starG.1");
      material = model.GetResMat("ef_starG_numRight");
      material.Release("starG.2");
      material.Bind(mResFile.GetResTex(digitTextures[mNumber % 10]), "starG.2");
    }
  }

  mModel = new ModelDirector(getDrawPriority(), 0);
  mModel->loadWithOption(getSubFileName(), mResFile, 3, nullptr);
  loadSound();
  loadShadow();
}

void ObjStarGate::setState(s32 state) {
  mState = state;
  mStep = 0;
  mStateFrame = 0;
}

bool ObjStarGate::isEnabled(u32 typeMask, u32* typeMaskOut) {
  return mState == STATE_ACTIVE && (typeMask & KCL_TYPE_GATE);
}

bool ObjStarGate::isEnabledPush(u32 typeMask, u32* typeMaskOut) {
  return mState == STATE_ACTIVE && (typeMask & KCL_TYPE_GATE);
}

bool ObjStarGate::onHit(u32 typeMask, u32* typeMaskOut) { return true; }

bool ObjStarGate::onHitPush(u32 typeMask, u32* typeMaskOut) {
  if (typeMask == KCL_TYPE_BIT(COL_TYPE_EFFECT_TRIGGER)) {
    bool isHit = *typeMaskOut & KCL_TYPE_BIT(COL_TYPE_EFFECT_TRIGGER)
                     ? findClosestCollisionEntry(typeMaskOut, KCL_TYPE_BIT(COL_TYPE_EFFECT_TRIGGER))
                     : false;
    if (isHit && KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 3 && mState == STATE_ACTIVE) {
      if (mNumber == sNextNumber) {
        System::RaceManager::spInstance->players[0]->kpadPlayer->requestRumble(RUMBLE_GATE_PASSED, true, 1.0f);
        s32 gatesLeft = sCount - mNumber;
        if (gatesLeft == 0) {
          if (Audio::RaceRSARPlayer::sInstance) {
            Audio::RaceRSARPlayer::sInstance->playSound(SOUND_LAST_GATE_PASSED, 0);
          }
        } else {
          startNewSoundLimited(SOUND_GATE_PASSED, nw4r::math::u16_to_f32(gatesLeft));
        }
        setState(STATE_PASSED);
      } else {
        startNewSoundLimited(SOUND_WRONG_GATE, 0.0f);
      }
    }
  }
  return true;
}

void ObjStarGate::updateShadow() {
  if (mShadowModel) {
    EGG::Vector3f rotation(0.0f, getRotation().y, 0.0f);
    EGG::Matrix34f mtx;
    mtx.makeRT(rotation, mPosition);
    mShadowModel->setMtx(mtx);
  }
}

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }

static inline f32 getShadowHeight(bool isHigh, f32 scale) {
  f32 height;
  if (isHigh) {
    height = sHighShadowHeight;
  } else {
    height = sShadowHeight;
  }
  return height * scale;
}

static inline f32 getShadowDepth(f32 tilt, f32 scale) { return scale * (1.0f + tilt * (sTiltedShadowDepth - 1.0f)); }

inline void ObjStarGate::updateShadowScale() {
  if (mShadowModel) {
    f32 tilt = sinRad(getRotation().x);
    tilt = nw4r::math::FAbs(tilt);
    f32 depth = getShadowDepth(tilt, mScale.z);
    f32 height = getShadowHeight(mHasHighShadow, mScale.y);
    mShadowModel->setScale(EGG::Vector3f(getScaleX(), height, depth));
  }
}
