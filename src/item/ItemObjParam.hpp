// Field meanings from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/Obj/ObjProperties.hpp
#pragma once

#include <rk_types.h>

#include "item/ItemId.hpp"

namespace Item {

class ItemObj;

typedef void (ItemObj::*ItemObjFunc)();
typedef ItemObj** (*ItemObjCreateFunc)(s32 count);
// Fills or reads the network packet of a thrown object. Returns the packet size.
typedef u32 (*ItemObjPacketFunc)(void* packet, ItemObj* obj, bool send);

struct ItemObjParam {
  static void initAll();
  static void load();
  static void calcCapacities();

  ItemObjCreateFunc mCreate;    // 0x00
  s32 mLimit;                   // 0x04
  s32 mCompetitionLimit;        // 0x08
  s32 mCapacity;                // 0x0c
  s32 mCapacity2;               // 0x10
  bool _14;
  bool _15;
  bool _16;
  ItemObjFunc mUpdate;          // 0x18
  ItemObjPacketFunc mPacket;    // 0x24
  u32 mPacketSize;              // 0x28
  bool _2c;
  f32 mClipDistance;            // 0x30
  f32 _34;
  f32 _38;
  f32 mSmallRadius;             // 0x3c
  f32 mBigRadius;               // 0x40
  f32 _44;
  f32 mScale;                   // 0x48
  f32 _4c;
  f32 _50;
  f32 _54;
  bool mIsUpright;              // 0x58, does not tumble when dropped
  bool _59;
  bool mBreakOnCollision;       // 0x5a
  bool _5b;
  s32 _5c;
  s32 _60;
  s32 _64;
  s32 _68;
  f32 _6c;
  bool _70;
};

struct ItemObjParamTable {
  static ItemObjParam sParams[OBJ_COUNT];
};

} // namespace Item
