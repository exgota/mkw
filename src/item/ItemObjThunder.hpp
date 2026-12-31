#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjThunder : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  static void activate(s32 playerIdx);
  virtual void loadModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjThunder) == 0x1a0);

} // namespace Item
