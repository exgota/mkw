#pragma once

#include "item/ItemObjThrow.hpp"

namespace Item {

class ItemObjBanana : public ItemObjThrow {
public:
  static ItemObj** create(s32 count);

  virtual void loadModel();
  virtual void onSpawn();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void vf_30();

  void updateBroken();
  void update();

  static const ItemObjParam sParam;
};
static_assert(sizeof(ItemObjBanana) == 0x1a4);

} // namespace Item
