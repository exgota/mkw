#pragma once

#include <rk_types.h>

namespace Item {

// Slot items, as shown in the roulette.
enum ItemId {
  ITEM_GREEN_SHELL,
  ITEM_RED_SHELL,
  ITEM_BANANA,
  ITEM_FAKE_ITEM_BOX,
  ITEM_MUSHROOM,
  ITEM_TRIPLE_MUSHROOM,
  ITEM_BOB_OMB,
  ITEM_BLUE_SHELL,
  ITEM_LIGHTNING,
  ITEM_STAR,
  ITEM_GOLDEN_MUSHROOM,
  ITEM_MEGA_MUSHROOM,
  ITEM_BLOOPER,
  ITEM_POW_BLOCK,
  ITEM_THUNDER_CLOUD,
  ITEM_BULLET_BILL,
  ITEM_TRIPLE_GREEN_SHELL,
  ITEM_TRIPLE_RED_SHELL,
  ITEM_TRIPLE_BANANA,
  ITEM_COUNT,
  ITEM_NONE,
};

// True if the item comes in threes.
inline bool isTriple(ItemId itemId) { return itemId >= ITEM_TRIPLE_GREEN_SHELL; }

inline bool isMultiple(ItemId itemId) {
  return itemId >= ITEM_TRIPLE_GREEN_SHELL || itemId == ITEM_TRIPLE_MUSHROOM;
}

// Objects placed on the course.
enum ItemObjId {
  OBJ_KOURA_GREEN,
  OBJ_KOURA_RED,
  OBJ_BANANA,
  OBJ_KINOKO,
  OBJ_STAR,
  OBJ_KOURA_TOGEZO,
  OBJ_THUNDER,
  OBJ_FIB,
  OBJ_KINOKO_BIG,
  OBJ_BOMB,
  OBJ_GESSO,
  OBJ_POW,
  OBJ_KINOKO_POWERFUL,
  OBJ_KILLER,
  OBJ_KUMO,
  OBJ_COUNT,
  OBJ_NONE,
};

} // namespace Item
