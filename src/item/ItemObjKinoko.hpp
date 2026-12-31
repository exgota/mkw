#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjKinoko : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();

  static ItemObjParam sParam;
};
static_assert(sizeof(ItemObjKinoko) == 0x1a0);

} // namespace Item
