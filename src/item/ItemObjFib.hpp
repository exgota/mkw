// Function names partly from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/Obj/Fib.hpp
#pragma once

#include "item/ItemObjThrow.hpp"
#include "model/MaterialAccess.hpp"

namespace Item {

// Fake Item Box
class ItemObjFib : public ItemObjThrow {
public:
  static ItemObj** create(s32 count);

  virtual void loadModel();
  virtual void calcModel();
  virtual void onSpawn();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void vf_30();

  // Sets how sharp the texture is that split screen modes use.
  static void setLodBias();

  void update();
  // Fades the box with the distance to the camera of one screen.
  void calcColor(s32 screenIdx);

  static const ItemObjParam sParam;
  static ItemModelAnim sAnims[];
  static ItemModelAnim sMipmapAnims[];

  s32 mTurnTimer;                               // 0x1a4
  bool mUsesMipmaps;                            // 0x1a8, in split screen modes
  nw4r::g3d::ResMatTevColor mTevColors[8];      // 0x1ac, one for each scene object
};
static_assert(sizeof(ItemObjFib) == 0x1cc);

} // namespace Item
