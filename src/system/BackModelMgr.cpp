// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/BackModel.hpp
#include "system/MenuModelMgr.hpp"

#include "system/MenuModelBRRESHandle.hpp"

// By MenuModelBRRESHandle::BackModel
static f32 POSITIONS_X[] = {0.0f, 0.0f, -9.0f, -1.0f};
static f32 POSITIONS_Y[] = {-3.4f, -5.1f, -9.0f, -2.5f};
static f32 POSITIONS_Z[] = {0.0f, 0.0f, 0.0f, 0.0f};
static f32 SCALES[] = {0.1f, 0.14f, 0.19f, 0.11f};
static f32 UPDATE_RATES[] = {0.5f, 0.4f, 0.25f, 0.5f};

BackModelMgr::BackModelMgr() {
  mModels = new ModelDirector*[MODEL_COUNT];
  for (u8 i = 0; i < MODEL_COUNT; i++) {
    mModels[i] = new ModelDirector(3, 0);
    MenuModelBRRESHandle handle;
    if (handle.bindBack(i)) {
      handle.loadBack(mModels[i]);
    }
  }
}

BackModelMgr::~BackModelMgr() {}

void BackModelMgr::init() {
  for (u8 i = 0; i < MODEL_COUNT; i++) {
    mModels[i]->setVisible(false);
  }
  if (mCurModel != nullptr) {
    mCurModel->setVisible(false);
  }
  mCurModel = mModels[0];
  mCurModel->setVisible(true);
  if (mCurModel->getAnmDirector()->getAnm(0)->mType != ANM_TYPE_NONE) {
    mCurModel->getAnmDirector()->play(0, 0.0f, 0.7f);
  }
  mCurType = 0;
}

void BackModelMgr::update() {
  if (mCurModel != nullptr) {
    mCurModel->setScale(SCALES[mCurType]);
    mCurModel->setMtx(EGG::Matrix34f::ident);
    mCurModel->setPosition(EGG::Vector3f(POSITIONS_X[mCurType], POSITIONS_Y[mCurType], POSITIONS_Z[mCurType]));
    f32 updateRate = UPDATE_RATES[mCurType];
    mCurModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(updateRate);
  }
}

void BackModelMgr::setModel(s32 type, bool restart) {
  if (mCurType != type || restart) {
    if (mCurModel != nullptr) {
      mCurModel->setVisible(false);
    }
    mCurModel = mModels[type];
    mCurModel->setVisible(true);
    if (mCurModel->getAnmDirector()->getAnm(0)->mType != ANM_TYPE_NONE) {
      mCurModel->getAnmDirector()->play(0, 0.0f, 0.7f);
    }
    mCurType = type;
  }
}

void BackModelMgr::setVisible(bool isVisible) {
  mCurModel->setVisible(isVisible);
}
