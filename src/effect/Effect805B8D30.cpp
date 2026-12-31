#include "model/ShadowModelDirector.hpp"

extern "C" {
extern u8 lbl_1_bss_4168[];
}

namespace {
struct DrawScene {
  u8 pad[0x68];
  u32 screen;
};
} // namespace

void ShadowModelManager::insertModel(ShadowModelDirector* model) {
  nw4r::ut::List_Append(&mList1, model);
}

void ShadowModelManager::insertModel2(ShadowModelDirector* model) {
  nw4r::ut::List_Append(&mList3, model);
}

void ShadowModelManager::draw() {
  ShadowModelDirector* model = nullptr;
  DrawScene* scene = *reinterpret_cast<DrawScene**>(*reinterpret_cast<u8**>(lbl_1_bss_4168) + 0x10);
  while ((model = static_cast<ShadowModelDirector*>(nw4r::ut::List_GetNext(&mList1, model))) !=
         nullptr) {
    bool enabled = true;
    if (model->mFlags & ModelDirector::FLAG_SCREEN_SPECIFIC) {
      if (!model->isScreenEnabled(scene->screen)) {
        enabled = false;
      }
    }
    if (!model->isShown()) {
      continue;
    }
    if (model->mClipFlags & static_cast<u16>(1 << scene->screen)) {
      continue;
    }
    if (!enabled) {
      continue;
    }
    model->func_4EEF8(mDrawMode);
  }
}

void ShadowModelManager::draw2() {
  ShadowModelDirector* model = nullptr;
  DrawScene* scene = *reinterpret_cast<DrawScene**>(*reinterpret_cast<u8**>(lbl_1_bss_4168) + 0x10);
  while ((model = static_cast<ShadowModelDirector*>(nw4r::ut::List_GetNext(&mList3, model))) !=
         nullptr) {
    bool enabled = true;
    if (model->mFlags & ModelDirector::FLAG_SCREEN_SPECIFIC) {
      if (!model->isScreenEnabled(scene->screen)) {
        enabled = false;
      }
    }
    if (!model->isShown()) {
      continue;
    }
    if (model->mClipFlags & static_cast<u16>(1 << scene->screen)) {
      continue;
    }
    if (!enabled) {
      continue;
    }
    model->func_4EEF8(mDrawMode);
  }
}
