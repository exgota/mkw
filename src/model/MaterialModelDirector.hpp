#pragma once

#include <egg/core/eggDisposer.hpp>

#include "model/ModelDirector.hpp"

//! A model with its own copy of its materials for each screen.
class MaterialModelDirector : public ModelDirector, public EGG::Disposer {
public:
  MaterialModelDirector(u32 drawPriority, u32 flags);
  MaterialModelDirector(s32 sceneIdx, u32 drawPriority, u32 flags);
  MaterialModelDirector(u32 drawPriority, ClipInfo* clipInfo, u32 flags);
  ~MaterialModelDirector() override;
  void appendToScene() override;
  virtual void onDraw(u32 screenIdx) = 0;

  void setMaterials(const char** names, u16 count, bool isCopied);
  void createMaterials();
  void selectMaterials(u32 screenIdx);

  u8 _5c[0x64 - 0x5c];
  void** mMaterials;       // 0x64, for each screen
  const char** mNames;     // 0x68
  u8 _6c[0x70 - 0x6c];
  u16 mCount;              // 0x70
  bool mIsCopied;          // 0x72
};
static_assert(sizeof(MaterialModelDirector) == 0x74);
