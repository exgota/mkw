#include "item/ItemSlot.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemRandom.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "net/MiscPacketHandler.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"
#include "system/RaceManager.hpp"
#include "system/ResourceManager.hpp"
#include "util/ScopeTimer.hpp"

namespace Item {

enum {
  ITEM_MODE_BALANCED,
  ITEM_MODE_FREQUENT,
  ITEM_MODE_STRATEGIC,
  ITEM_MODE_NONE,
};

ItemSlotTable* ItemSlotTable::spInstance;

// Upper bound of each item in the range of the random number.
static u16 sUpperBounds[ITEM_COUNT];

ItemSlotTable::StaticDisposer::~StaticDisposer() { ItemSlotTable::destroyInstance(); }

ItemSlotTable* ItemSlotTable::createInstance() {
  if (!spInstance) {
    spInstance = new ItemSlotTable;
  }
  return spInstance;
}

void ItemSlotTable::destroyInstance() {
  if (spInstance) {
    ItemSlotTable* instance = spInstance;
    spInstance = nullptr;
    delete instance;
  }
}

ItemSlotTable::ItemSlotTable() {
  init();
  mThunderTimer = 0;
  mTogezoTimer = 0;
  mGessoTimer = 0;
  mPowTimer = 0;
}

ItemSlotTable::~ItemSlotTable() {}

// Added to the chance of each item, by the group of the item.
struct Offsets {
  u16 mValues[3];
};

struct AlignedOffsets : Offsets {
  AlignedOffsets(const Offsets& offsets) : Offsets(offsets) {}
} __attribute__((aligned(4)));

#pragma legacy_struct_alignment on // copies the offsets one by one
const u8* ItemSlotTable::loadTable(const u8* raw, ChanceTable* table, bool addToRoulette,
                                   bool isSpecial) {
  int columnCount = *raw++;
  int rowCount = *raw++;
  if (!table->mColumns) {
    table->mColumnCount = columnCount;
    table->mColumns = new Column[columnCount];
  }

  bool isOnline;
  bool isBattle;
  int playerCount;
  Column* columns = table->mColumns;
  isOnline = RaceGlobals::isOnline;
  isBattle = RaceGlobals::isBattle;
  playerCount = RaceGlobals::playerCount;
  for (int row = 0; row < rowCount; row++) {
    int group = ItemBehavior::sBehaviors[row]._0c;
    int itemMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode;
    f32 factor = 1.0f;
    int offset = 0;
    if (isOnline && isBattle) {
      if (playerCount <= 4) {
        itemMode = ITEM_MODE_FREQUENT;
      } else if (playerCount <= 8) {
        const f32 factors[3] = {0.5f, 1.0f, 2.0f};
        const Offsets values = {{1, 0, 0}};
        const AlignedOffsets offsets(values);
        factor = factors[group];
        offset = offsets.mValues[group];
      }
    }
    switch (itemMode) {
    case ITEM_MODE_FREQUENT: {
      const f32 factors[3] = {0.25f, 1.0f, 4.0f};
      const Offsets values = {{3, 0, 0}};
      const AlignedOffsets offsets(values);
      factor = factors[group];
      offset = offsets.mValues[group];
      break;
    }
    case ITEM_MODE_STRATEGIC: {
      const f32 factors[3] = {8.0f, 0.25f, 0.0f};
      const Offsets values = {{0, 3, 0}};
      const AlignedOffsets offsets(values);
      factor = factors[group];
      offset = offsets.mValues[group];
      break;
    }
    }

    for (int column = 0; column < columnCount; column++) {
      u16 chance = *raw++;
      if (!isSpecial) {
        chance = factor * (chance + offset);
      }
      columns[column].mChances[row] = chance;
      if (addToRoulette && !isSpecial && chance) {
        mRouletteItems->add((ItemId)row);
        mRouletteItemsByPosition[column].add((ItemId)row);
      }
    }
  }
  return raw;
}
#pragma legacy_struct_alignment off

const u8* ItemSlotTable::skipTable(const u8* raw) {
  int columnCount = *raw++;
  int rowCount = *raw++;
  return raw + rowCount * columnCount;
}

// Column to use for each position, for each player count.
static const u16 sColumnsForPlayerCount[12][12] = {
    {1},
    {1, 4},
    {1, 3, 6},
    {1, 3, 6, 9},
    {1, 3, 5, 7, 10},
    {1, 3, 5, 7, 9, 11},
    {1, 3, 5, 7, 9, 10, 12},
    {1, 2, 4, 6, 7, 9, 10, 12},
    {1, 2, 4, 5, 7, 8, 9, 11, 12},
    {1, 2, 3, 5, 6, 7, 8, 10, 11, 12},
    {1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12},
    {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12},
};

void ItemSlotTable::scaleForPlayerCount(ChanceTable* table) {
  Column* columns = table->mColumns;
  int i;
  for (i = 0; i < mPlayerCount; i++) {
    u16 column = sColumnsForPlayerCount[mPlayerCount - 1][i] - 1;
    for (int j = 0; j < ITEM_COUNT; j++) {
      columns[i].mChances[j] = columns[column].mChances[j];
    }
  }
  for (; i < 12; i++) {
    for (int j = 0; j < ITEM_COUNT; j++) {
      columns[i].mChances[j] = 0;
    }
  }
}

void ItemSlotTable::RouletteItems::add(ItemId itemId) {
  bool found = false;
  for (int i = 0; i < mCount; i++) {
    if (itemId == mItems[i]) {
      found = true;
    }
  }
  if (!found) {
    mItems[mCount++] = itemId;
  }
}

ItemId ItemSlotTable::RouletteItems::getRandom(ItemId last) const {
  u32 i = Item::getRandom()->nextU32(mCount);
  if (last == mItems[i]) {
    i++;
    if (i >= mCount) {
      i = 0;
    }
  }
  return mItems[i];
}

void ItemSlotTable::init() {
  mRouletteItems = new RouletteItems;
  mRouletteItemsByPosition = new RouletteItems[12];
  mPlayerCount = RaceGlobals::playerCount;

  if (RaceGlobals::isBattle) {
    initBattle();
  } else if (RaceGlobals::isOnline) {
    initOnlineVersus();
  } else if (RaceGlobals::isVersus) {
    initVersus();
  } else {
    initGrandPrix();
  }

  mSpecialRouletteItems = new RouletteItems[mSpecialChances.mColumnCount];
  for (int i = 0; i < mSpecialChances.mColumnCount; i++) {
    for (int j = 0; j < ITEM_COUNT; j++) {
      if (mSpecialChances.mColumns[i].mChances[j]) {
        mSpecialRouletteItems[i].add((ItemId)j);
      }
    }
  }
}

bool ItemSlotTable::isTooEarly(ItemObjId objId, bool leaveMargin) {
  s32 margin = leaveMargin ? 300 : 0;
  switch (objId) {
  case OBJ_THUNDER:
    return mThunderTimer > margin;
  case OBJ_KOURA_TOGEZO:
    return mTogezoTimer > margin;
  case OBJ_GESSO:
    return mGessoTimer > margin;
  case OBJ_POW:
    return mPowTimer > margin;
  }
  return false;
}

static inline bool skipsTripleItems(bool hasTripleItem) {
  typedef System::RaceConfig::Settings Settings;
  Settings::GameMode gameMode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  return gameMode != Settings::GAMEMODE_MISSION_TOURNAMENT && hasTripleItem;
}

ItemId ItemSlotTable::decideItem(u16 itemBoxType, u8 position, bool isHuman, bool hasTripleItem,
                                 ItemPlayer* player) {
  ItemObjId objId;
  ItemId result = ITEM_NONE;

  // The lottery online depends on how many players are left.
  if (!RaceGlobals::isBattle && RaceGlobals::isOnline) {
    u8 lastPosition = 1;
    int playerCount = RaceGlobals::playerCount;
    for (int i = 0; i < playerCount; i++) {
      const System::RaceManagerPlayer* racePlayer = System::RaceManager::spInstance->players[(u8)i];
      bool isDisconnected = racePlayer->flags & System::DISCONNECTED;
      if (!isDisconnected) {
        u8 playerPosition = racePlayer->position;
        if (playerPosition > lastPosition) {
          lastPosition = playerPosition;
        }
      }
    }
    if (mPlayerCount != (u8)lastPosition) {
      mPlayerCount = (u8)lastPosition;
      initOnlineVersus();
    }
  }

  ChanceTable* table;
  if (itemBoxType) {
    table = &mSpecialChances;
    position = itemBoxType - 1;
  } else {
    position--;
    table = isHuman ? &mHumanChances : &mCpuChances;
  }
  const u16* chances = table->mColumns[position].mChances;

  if (RaceGlobals::isOnline) {
    u32 space = Net::MiscPacketHandler::getInstance()->getEventSpace();
    u8 size = ItemNet::getThrowEventSize(OBJ_BANANA);
    if (size * 3 > space) {
      hasTripleItem = true;
    }
  }
  if (ItemManager::spInstance->mSpareObjCount > 0) {
    hasTripleItem = true;
  }

  int sum = 0;
  int itemCount = skipsTripleItems(hasTripleItem) ? ITEM_TRIPLE_GREEN_SHELL : ITEM_COUNT;

  for (int i = 0; i < itemCount; i++) {
    const ItemBehavior& behavior = ItemBehavior::sBehaviors[i];
    objId = behavior.mObjId;
    if (!isTooEarly(objId, false) &&
        !((i == ITEM_MEGA_MUSHROOM || i == ITEM_THUNDER_CLOUD) && player &&
          player->kartState()->on(Kart::KART_FLAG_MEGA)) &&
        !(i == ITEM_THUNDER_CLOUD && player && player->kartState()->on(Kart::KART_FLAG_THUNDER_CLOUD)) &&
        behavior.mEnabled) {
      ItemObjHolder* holder = ItemManager::spInstance->getObjHolder(objId);
      if (holder->mLimit - holder->getTotalCount() > 0) {
        if (objId == OBJ_KILLER) {
          // Only one Bullet Bill at a time.
          bool blocked = false;
          int j = 0;
          int playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
          for (; j < playerCount; j++) {
            if (Kart::KartObjectManager::spInstance->getObject(j)->kartState()->on(
                    Kart::KART_FLAG_IN_A_BULLET)) {
              blocked = true;
              break;
            }
          }
          if (blocked) {
            goto next;
          }
        }
        sum += chances[i];
      }
    }
  next:
    sUpperBounds[(u32)i] = sum;
  }

  u16 random = getRandom()->nextU32((u16)sum);
  for (int i = 0; i < itemCount; i++) {
    if (random < sUpperBounds[i]) {
      result = (ItemId)i;
      break;
    }
  }
  if (result == ITEM_NONE && (u16)sum == 0) {
    result = ITEM_MUSHROOM;
  }
  return result;
}

ItemId ItemSlotTable::decideRouletteItem(u16 itemBoxType, u8 position, ItemId last, u8 anyPosition) {
  if (anyPosition) {
    return mRouletteItemsByPosition[position - 1].getRandom(last);
  }
  const RouletteItems* items =
      itemBoxType ? &mSpecialRouletteItems[itemBoxType - 1] : mRouletteItems;
  return items->getRandom(last);
}

void ItemSlotTable::resetThunderTimer() { mThunderTimer = 1800; }

void ItemSlotTable::resetTogezoTimer() { mTogezoTimer = 1800; }

void ItemSlotTable::resetGessoTimer() { mGessoTimer = 900; }

void ItemSlotTable::resetPowTimer() { mPowTimer = 1200; }

void ItemSlotTable::calcTimers() {
  if (System::RaceManager::spInstance->getCountdown() == 0) {
    resetThunderTimer();
    resetTogezoTimer();
    resetGessoTimer();
    resetPowTimer();
  }
  if (mThunderTimer > 0) {
    mThunderTimer--;
  }
  if (mTogezoTimer > 0) {
    mTogezoTimer--;
  }
  if (mGessoTimer > 0) {
    mGessoTimer--;
  }
  if (mPowTimer > 0) {
    mPowTimer--;
  }
}

const u8* ItemSlotTable::getFile() {
  const char* path = "ItemSlotTable/ItemSlotTable.slt";
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (file) {
    return (const u8*)file;
  }
  path = "ItemSlot.bin";
  return (const u8*)System::ResourceManager::getInstance()->getFile(0, path, nullptr);
}

void ItemSlotTable::initBattle() {
  const u8* raw = getFile() + 1;
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = loadTable(raw, &mSpecialChances, true, true);
  int battleType = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
  if (battleType != 1) {
    if (RaceGlobals::isOnline) {
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = skipTable(raw);
      loadTable(raw, &mHumanChances, true, false);
    } else {
      raw = loadTable(raw, &mHumanChances, true, false);
      loadTable(raw, &mCpuChances, false, false);
    }
  } else {
    if (RaceGlobals::isOnline) {
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = skipTable(raw);
      loadTable(raw, &mHumanChances, true, false);
    } else {
      raw = skipTable(raw);
      raw = skipTable(raw);
      raw = loadTable(raw, &mHumanChances, true, false);
      loadTable(raw, &mCpuChances, false, false);
    }
  }
}

void ItemSlotTable::initOnlineVersus() {
  Util::ScopeTimer timer("[Slot] NetMode");
  const u8* raw = getFile() + 1;
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = loadTable(raw, &mCpuChances, false, false);
  raw = loadTable(raw, &mHumanChances, true, false);
  loadTable(raw, &mSpecialChances, true, true);
  scaleForPlayerCount(&mHumanChances);
  scaleForPlayerCount(&mCpuChances);
}

void ItemSlotTable::initVersus() {
  const u8* raw = getFile() + 1;
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = loadTable(raw, &mHumanChances, true, false);
  raw = loadTable(raw, &mCpuChances, false, false);
  raw = skipTable(raw);
  loadTable(raw, &mSpecialChances, true, true);
  scaleForPlayerCount(&mHumanChances);
  scaleForPlayerCount(&mCpuChances);
}

void ItemSlotTable::initGrandPrix() {
  const u8* raw = getFile() + 1;
  raw = loadTable(raw, &mHumanChances, true, false);
  raw = loadTable(raw, &mCpuChances, false, false);
  raw = skipTable(raw);
  raw = skipTable(raw);
  raw = skipTable(raw);
  loadTable(raw, &mSpecialChances, true, true);
}

} // namespace Item
