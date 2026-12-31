#include "item/ItemBehavior.hpp"

#include "geo/obj/SphereTest.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

ItemBehavior ItemBehavior::sBehaviors[ITEM_COUNT];

void ItemBehavior::initAll() {
  sBehaviors[ITEM_GREEN_SHELL] = kouraGreenBehavior;
  sBehaviors[ITEM_RED_SHELL] = kouraRedBehavior;
  sBehaviors[ITEM_BANANA] = bananaBehavior;
  sBehaviors[ITEM_FAKE_ITEM_BOX] = fibBehavior;
  sBehaviors[ITEM_MUSHROOM] = kinokoBehavior;
  sBehaviors[ITEM_TRIPLE_MUSHROOM] = tripleKinokoBehavior;
  sBehaviors[ITEM_BOB_OMB] = bombBehavior;
  sBehaviors[ITEM_BLUE_SHELL] = kouraTogezoBehavior;
  sBehaviors[ITEM_LIGHTNING] = thunderBehavior;
  sBehaviors[ITEM_STAR] = starBehavior;
  sBehaviors[ITEM_GOLDEN_MUSHROOM] = kinokoPowerfulBehavior;
  sBehaviors[ITEM_MEGA_MUSHROOM] = kinokoBigBehavior;
  sBehaviors[ITEM_BLOOPER] = gessoBehavior;
  sBehaviors[ITEM_POW_BLOCK] = powBehavior;
  sBehaviors[ITEM_THUNDER_CLOUD] = kumoBehavior;
  sBehaviors[ITEM_BULLET_BILL] = killerBehavior;
  sBehaviors[ITEM_TRIPLE_GREEN_SHELL] = tripleKouraGreenBehavior;
  sBehaviors[ITEM_TRIPLE_RED_SHELL] = tripleKouraRedBehavior;
  sBehaviors[ITEM_TRIPLE_BANANA] = tripleBananaBehavior;

  if (RaceGlobals::isOnline) {
    for (int i = 0; i < ITEM_COUNT; i++) {
      if (sBehaviors[i].mEnabled && !sBehaviors[i].mEnabledOnline) {
        sBehaviors[i].mEnabled = false;
      }
    }
  }
}

} // namespace Item
