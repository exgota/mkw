#pragma once

#include "item/ItemObjSlide.hpp"

namespace Item {

class ItemObjKouraGreen : public ItemObjSlide {
public:
  static ItemObj** create(s32 count);
  // Course object 0x1ab makes all green shells grow by these factors.
  static f32 getBounceScaleFactor();
  static f32 getScaleFactor();
  static f32 getThrowGrowthFactor();
  static f32 getGrowthFactor();
  static u32 pack(void* packet, ItemObj* obj, bool send);

  virtual void loadModel();
  virtual void calcModel();
  virtual void calcModelClipped();
  virtual void onSpawn();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void onRemove();
  virtual void vf_30();

  void update();

  static const ItemObjParam sParam;

  bool mIsReversed;     // 0x1dc, moves against mDir
  EGG::Vector3f mDelta; // 0x1e0, way since the last frame
};
static_assert(sizeof(ItemObjKouraGreen) == 0x1ec);

} // namespace Item
