// Field meanings from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemBehaviour.hpp
#pragma once

#include "item/ItemId.hpp"

namespace Item {

class ItemPlayer;

typedef void (*ItemUseFunc)(ItemPlayer* player);

enum ItemUseType {
  USE_TYPE_USE,
  USE_TYPE_THROW,
  USE_TYPE_TRAIL,
  USE_TYPE_CIRCLE,
};

struct ItemBehavior {
  static void initAll();
  static ItemBehavior sBehaviors[ITEM_COUNT];

  bool mEnabled;
  bool mEnabledOnline;
  ItemObjId mObjId;     // 0x04
  s32 mCount;           // 0x08
  s32 _0c;
  bool _10;
  ItemUseType mUseType; // 0x14
  ItemUseFunc mUseFunc; // 0x18, null when the item can be held behind the kart
};

// Defined next to the object that each item creates.
extern const ItemBehavior kouraGreenBehavior;
extern const ItemBehavior kouraRedBehavior;
extern const ItemBehavior bananaBehavior;
extern const ItemBehavior fibBehavior;
extern const ItemBehavior kinokoBehavior;
extern const ItemBehavior tripleKinokoBehavior;
extern const ItemBehavior bombBehavior;
extern const ItemBehavior kouraTogezoBehavior;
extern const ItemBehavior thunderBehavior;
extern const ItemBehavior starBehavior;
extern const ItemBehavior kinokoPowerfulBehavior;
extern const ItemBehavior kinokoBigBehavior;
extern const ItemBehavior gessoBehavior;
extern const ItemBehavior powBehavior;
extern const ItemBehavior kumoBehavior;
extern const ItemBehavior killerBehavior;
extern const ItemBehavior tripleKouraGreenBehavior;
extern const ItemBehavior tripleKouraRedBehavior;
extern const ItemBehavior tripleBananaBehavior;

} // namespace Item
