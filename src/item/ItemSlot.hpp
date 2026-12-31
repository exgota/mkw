// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/ItemSlot.hpp
#pragma once

#include <egg/core/eggDisposer.hpp>

#include "item/ItemId.hpp"

namespace Item {

class ItemPlayer;

// The item lottery: which item comes out of a box, given the position of the player.
class ItemSlotTable {
public:
  // Chance of each item, in units of 0.5 %.
  struct Column {
    u16 mChances[ITEM_COUNT];
  };

  // One column for each position in the race.
  struct ChanceTable {
    ChanceTable() : mColumns(nullptr) {}

    s32 mColumnCount;
    Column* mColumns;
  };

  // Items that can show up while the roulette spins.
  struct RouletteItems {
    RouletteItems() : mCount(0) {}

    void add(ItemId itemId);
    // Never returns the same item twice in a row.
    ItemId getRandom(ItemId last) const;

    u32 mCount;
    ItemId mItems[ITEM_COUNT];
  };

  class StaticDisposer : public EGG::Disposer {
  public:
    virtual ~StaticDisposer();
  };

  ItemSlotTable();
  ~ItemSlotTable();

  static ItemSlotTable* createInstance();
  static void destroyInstance();

  void init();
  // Each table in the file has a column count, a row count and one byte for each chance.
  // Returns the start of the next table.
  const u8* loadTable(const u8* raw, ChanceTable* table, bool addToRoulette, bool isSpecial);
  const u8* skipTable(const u8* raw);
  // Races with fewer than 12 players use a selection of the 12 columns.
  void scaleForPlayerCount(ChanceTable* table);
  static const u8* getFile();
  void initBattle();
  void initOnlineVersus();
  void initVersus();
  void initGrandPrix();

  bool isTooEarly(ItemObjId objId, bool leaveMargin);
  ItemId decideItem(u16 itemBoxType, u8 position, bool isHuman, bool hasTripleItem,
                    ItemPlayer* player);
  ItemId decideRouletteItem(u16 itemBoxType, u8 position, ItemId last, u8 anyPosition);
  void resetThunderTimer();
  void resetTogezoTimer();
  void resetGessoTimer();
  void resetPowTimer();
  void calcTimers();

  static ItemSlotTable* spInstance;

private:
  StaticDisposer mDisposer;       // 0x00

public:
  ChanceTable mHumanChances;      // 0x10
  ChanceTable mCpuChances;        // 0x18
  ChanceTable mSpecialChances;    // 0x20, one column per setting of a special item box
  RouletteItems* mRouletteItems;  // 0x28
  RouletteItems* mRouletteItemsByPosition; // 0x2c
  RouletteItems* mSpecialRouletteItems;    // 0x30
  s32 mThunderTimer;              // 0x34, frames since the last lightning
  s32 mTogezoTimer;               // 0x38
  s32 mGessoTimer;                // 0x3c
  s32 mPowTimer;                  // 0x40
  s32 mPlayerCount;               // 0x44
};
static_assert(sizeof(ItemSlotTable) == 0x48);

} // namespace Item
