#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjKiller : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();
  virtual void calcModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjKiller) == 0x1a0);

} // namespace Item
