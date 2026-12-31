#include "item/ItemObjThunder.hpp"

#include "audio/RaceAmbience.hpp"
#include "camera/CameraManager.hpp"
#include "driver/DriverManager.hpp"
#include "geo/obj/SphereTest.hpp"
#include "item/ItemManager.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "item/ItemSlot.hpp"
#include "mapobj/MapObjManager.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"

// Rumble
extern "C" void fn_1_80068(Kart::KartObjectProxy*, s32, s32, f32);

namespace Item {

extern const ItemBehavior thunderBehavior = {
    true, true, OBJ_THUNDER, 1, 2, false, USE_TYPE_USE, ItemPlayer::useThunder,
};

ItemObjParam ItemObjThunder::sParam = {
    ItemObjThunder::create,
    1, 1, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.2f, 0.1f, 0.1f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0x102,
    0.8f, false,
};

ItemObj** ItemObjThunder::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjThunder;
  }
  return objs;
}

void ItemPlayer::useThunder(ItemPlayer* player) {
  u8 playerIdx = player->mPlayerIdx;
  ItemObjThunder::activate(playerIdx);
  fn_1_80068(player, 21, 1, 1.0f);
  ItemSlotTable::spInstance->resetThunderTimer();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_THUNDER, playerIdx);
  }
}

void ItemObjThunder::loadModel() {
  ItemObj::loadModel("thunder", "koura_s", nullptr, 0, 0);
}

void ItemObjThunder::activate(s32 playerIdx) {
  bool hit = false;
  int i = 0;
  int playerCount = RaceGlobals::playerCount;
  for (; i < playerCount; i++) {
    if (i != playerIdx && !RaceGlobals::isSameTeam(playerIdx, i)) {
      if (ItemManager::spInstance->getPlayer(i)->applyThunder()) {
        hit = true;
      }
    }
  }

  MapObjManager::spInstance->onItemUse(OBJ_THUNDER);
  RaceAmbience::spInstance->playSound(276);

  for (int i = 0, count = System::RaceConfig::spInstance->mRaceScenario.mHudCount; i < count; i++) {
    CameraManager::spInstance->mScreenEffects->startFlash(i);
  }

  if (hit) {
    DriverManager::spInstance->getDriver(playerIdx)->incItemHitCount();
  }
}

} // namespace Item
