#pragma once

#include "item/ItemObjBreak.hpp"

namespace Item {

class ItemObjKinokoPowerful : public ItemObjBreak {
public:
  static ItemObj** create(s32 count);
  virtual void loadModel();

  static ItemObjParam sParam;

  unk32 _1a0;
};
static_assert(sizeof(ItemObjKinokoPowerful) == 0x1a4);

} // namespace Item
