// Textures with rendered Mii faces, for the signs and posters of the courses.
// Layout of MiiRenderParams from Pulsar, MIT, Copyright (c) 2023 MelgMKW.
#pragma once

#include "geo/MapObjManager.hpp"
#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/ModelDirector.hpp"
#include "system/MiiManager.hpp"
#include "system/RaceConfig.hpp"

#include <egg/core/eggHeap.hpp>
#include <egg/math/eggVector.hpp>
#include <rvl/gx/gx.h>
#include <string.h>

struct GameScene {
  u8 _00[0xc98];
  EGG::Heap* mObjectHeap;
};

struct MiiRenderParams {
  MiiRenderParams(f32 rotation = 0.0f) : mRotation(rotation), _1c(false) {}
  explicit MiiRenderParams(GXTexObj* texture) : mTexture(texture), mRotation(0.0f), _1c(false) {}

  GXTexObj* mTexture;    // 0x00
  System::MiiRandomParam* mParams; // 0x04
  u32 _08;
  u32 mLights;   // 0x0c
  u32 mColumns;  // 0x10
  u32 mRows;     // 0x14
  f32 mRotation; // 0x18
  bool _1c;
};
static_assert(sizeof(MiiRenderParams) == 0x20);

class MiiRenderMgr {
public:
  void setMiiSize(u16 width, u16 height);
  void setCamera(const EGG::Vector3f& position, const EGG::Vector3f& target);
  /// Fills the texture with newly picked Miis. False when there are none.
  bool render(MiiRenderParams params);
  bool render(MiiRenderParams params, System::Mii** miis, u32* miiIdx);
};

extern MiiRenderMgr* lbl_1_bss_5710;

extern "C" {
GameScene* getGameScene();
void GXInitTexObj(GXTexObj* texture, void* image, u16 width, u16 height, int format, int wrapS, int wrapT,
                  u8 mipmap);
void GXInitTexObjLOD(GXTexObj* texture, int minFilter, int magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, int anisotropy);
}

enum { TEXTURE_FORMAT_RGB5A3 = 5 };

inline void initTexture(GXTexObj* texture, void* image, int width, int height, bool mipmap) {
  GXInitTexObj(texture, image, width, height, TEXTURE_FORMAT_RGB5A3, 0, 0, mipmap);
  GXInitTexObjLOD(texture, 1, 1, 0.0f, 0.0f, 0.0f, false, false, 0);
}

/// Shared by all objects that need Miis, created by the first one.
inline System::MiiRandomParam* getMiiRandomParam() {
  MapObjManager* manager = MapObjManager::spInstance;
  if (!manager->mMiiRandomParam) {
    manager->mMiiRandomParam = new System::MiiRandomParam();
  }
  return manager->mMiiRandomParam;
}

namespace Kart {
class KartModel {
public:
  u8 _000[0x100];
  void* mMii; // 0x100, null for other characters
};
} // namespace Kart
