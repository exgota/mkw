#include "model/ShadowModelDirector.hpp"
#include "system/GameScene.hpp"

ShadowModelManager* ShadowModelManager::spInstance = nullptr;

ShadowModelDirector::ShadowModelDirector(ClipInfo* clipInfo, u32 unused, u32 flags)
    : ModelDirector(0, clipInfo, flags | ((unused != 0 ? 0x20 : 0) | 4)) {}

ShadowModelDirector::ShadowModelDirector(u32 flags) : ModelDirector(0, flags | 4) {}

ShadowModelDirector::~ShadowModelDirector() {}

void ShadowModelDirector::setScnMdlOptions(nw4r::g3d::ScnObj* scnObj, bool rendered,
                                           bool onlyDisableDraw) {
  u32 inv = !rendered;
  if (!onlyDisableDraw) {
    scnObj->SetScnObjOption(2, inv);
    scnObj->SetScnObjOption(3, inv);
    scnObj->SetScnObjOption(4, inv);
    scnObj->SetScnObjOption(8, inv);
  }
  scnObj->SetScnObjOption(5, inv);
  scnObj->SetScnObjOption(6, inv);
  scnObj->SetScnObjOption(7, inv);
}

template <>
EGG::TDisposer<ShadowModelManager>::~TDisposer() {
  ShadowModelManager::destroyInstance();
}

ShadowModelManager* ShadowModelManager::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new ShadowModelManager();
  }
  return spInstance;
}

void ShadowModelManager::destroyInstance() {
  if (spInstance != nullptr) {
    ShadowModelManager* inst = spInstance;
    spInstance = nullptr;
    delete inst;
  }
}

ShadowModelManager::ShadowModelManager() {
  nw4r::ut::List_Init(&mList1, 0x4c);
  nw4r::ut::List_Init(&mList2, 0x4c);
  nw4r::ut::List_Init(&mList3, 0x4c);
  nw4r::ut::List_Init(&mList4, 0x4c);
  u32 mode = 1;
  if (System::GameScene::sStateFlags & System::GameScene::STATE_MIRROR) {
    mode = 3;
  }
  mDrawMode = mode;
}

ShadowModelManager::~ShadowModelManager() {}
