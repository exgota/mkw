// The breaking blocks of Galaxy Colosseum. They fall like the pieces of Grumble Volcano.
// Class layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/ExternalKCL/bblock.hpp
#pragma legacy_struct_alignment off
#include "geo/ObjVolcanoPiece.hpp"

#include <stdio.h>

#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"

class ObjBblock : public ObjVolcanoPiece {
public:
  explicit ObjBblock(const System::MapdataGeoObj& gobj);
  virtual ~ObjBblock() {}

  virtual void updateModelScale() {
    ObjVolcanoPiece::updateModelScale();
    if (mEffectModel) {
      mEffectModel->setScale(mScale);
    }
  }

  virtual void loadModels();
  virtual void onStart();
  virtual void updateModelMatrix();
  virtual void loadAnimations();
  virtual void loadCollision();
  virtual const char* getBrresName() const { return "bblock1"; }
  virtual void setState(s32 state);
  virtual void onCrack();

private:
  Field::ObjColManager* mFallingColMgr; // 0x174
  ModelDirector* mEffectModel;          // 0x178
};

ObjBblock::ObjBblock(const System::MapdataGeoObj& gobj) : ObjVolcanoPiece(gobj) {
  0.0f;
  snprintf(mFileName, sizeof(mFileName), "bblock%d", gobj.getSetting(0));
}

void ObjBblock::loadModels() {
  Object::loadModels();

  char name[0x20];
  snprintf(name, sizeof(name), "%s_e", getSubFileName());
  if (ModelDirector::hasModel(name, mResFile) && System::RaceConfig::spInstance->mRaceScenario.mHudCount2 == 1) {
    if (getClipInfo()) {
      mEffectModel = new ModelDirector(getDrawPriority(), getClipInfo(), 0);
    } else {
      mEffectModel = new ModelDirector(getDrawPriority(), 0);
    }
    if (mEffectModel) {
      mEffectModel->load(name, mResFile, nullptr);
    }
  }
  loadSound();
}

void ObjBblock::onStart() {
  Object::onStart();
  if (mEffectModel) {
    mEffectModel->setVisible(false);
  }
  linkSound(0);
}

void ObjBblock::updateModelMatrix() {
  Object::updateModelMatrix();
  if (mEffectModel) {
    mEffectModel->setMtx(getTransform());
  }
}

void ObjBblock::loadAnimations() {
  Object::loadAnimations();
  if (mEffectModel) {
    mEffectModel->linkAnimation(0, mResFile, "bblock_e", ANM_TYPE_TEX_SRT, FALSE, nullptr, 9);
    mEffectModel->linkAnimation(1, mResFile, "bblock_e", ANM_TYPE_CLR, FALSE, nullptr, 9);
  }
}

void ObjBblock::loadCollision() {
  ObjExternKcl::loadCollision();

  char path[0x80];
  snprintf(path, sizeof(path), "%sb.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (!file) {
    snprintf(path, sizeof(path), "%sb.kcl", getBrresName());
    file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  }
  mFallingColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));

  EGG::Matrix34f mtx;
  mtx.makeRT(mStartRotation, mStartPosition);
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  mFallingColMgr->setMtx(mtx, mtxInv);
  mColMgr->setScale(mScale.y);
  mFallingColMgr->setScale(mScale.y);
}

void ObjBblock::setState(s32 state) {
  switch (state) {
  case STATE_FALL:
    mColMgr = mFallingColMgr;
    enableCollision();
    break;
  case STATE_GONE:
    disableCollision();
    break;
  default:
    enableCollision();
    break;
  }
}

void ObjBblock::onCrack() {
  if (mEffectModel) {
    mEffectModel->setVisible(true);
    mEffectModel->getAnmDirector()->play(0, 0.0f, 1.0f);
    mEffectModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  }
  startSoundLimited(0x300, 0.0f);
}
