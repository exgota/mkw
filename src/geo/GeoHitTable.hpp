// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), File/Tables/GeoHitTable.hpp and
// Objects/ObjectsMgr.hpp
#pragma once

#include <rk_types.h>

/// A GeoHitTable*.bin file: what happens to an object, a kart or an item when they touch. It has one row for each kind
/// of course object and one column for each state of the kart or kind of item.
class GeoHitTable {
public:
  explicit GeoHitTable(const char* fileName);
  virtual ~GeoHitTable() {}

  s16 getReaction(s32 objId, s32 column) const { return mRows[mRowIndices[objId]][static_cast<s16>(column)]; }

private:
  const s16* mReadPos;    // 0x04, only used by the constructor
  s16 mRowCount;          // 0x08
  s16 mColumnCount;       // 0x0a
  const s16** mRows;      // 0x0c
  const s16* mRowIndices; // 0x10, by object id
};
static_assert(sizeof(GeoHitTable) == 0x14);

/// What an object does to an item
class GeoHitTableItem : public GeoHitTable {
public:
  GeoHitTableItem() : GeoHitTable("GeoHitTableItem.bin") {}
  virtual ~GeoHitTableItem() {}
};

/// What an item does to an object
class GeoHitTableItemObj : public GeoHitTable {
public:
  GeoHitTableItemObj() : GeoHitTable("GeoHitTableItemObj.bin") {}
  virtual ~GeoHitTableItemObj() {}
};

/// What an object does to a kart
class GeoHitTableKart : public GeoHitTable {
public:
  GeoHitTableKart() : GeoHitTable("GeoHitTableKart.bin") {}
  virtual ~GeoHitTableKart() {}
};

/// What a kart does to an object
class GeoHitTableKartObj : public GeoHitTable {
public:
  GeoHitTableKartObj() : GeoHitTable("GeoHitTableKartObj.bin") {}
  virtual ~GeoHitTableKartObj() {}
};
