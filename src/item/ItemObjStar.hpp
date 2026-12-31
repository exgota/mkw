#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjStar : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjStar) == 0x1a0);

} // namespace Item
