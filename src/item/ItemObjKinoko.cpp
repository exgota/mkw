#include "item/ItemObjKinoko.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

extern const ItemBehavior kinokoBehavior = {
    true, true, OBJ_KINOKO, 1, 0, false, USE_TYPE_USE, ItemPlayer::useKinoko,
};

extern const ItemBehavior tripleKinokoBehavior = {
    true, true, OBJ_KINOKO, 3, 1, false, USE_TYPE_USE, ItemPlayer::useKinoko,
};

ItemObjParam ItemObjKinoko::sParam = {
    ItemObjKinoko::create,
    12, 16, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.2f, 0.1f, 0.1f, 0.01f,
    true, false, true, false,
    1, 0, 0, 0x102,
    0.8f, true,
};

ItemObj** ItemObjKinoko::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKinoko;
  }
  return objs;
}

void ItemPlayer::useKinoko(ItemPlayer* player) {
  player->activateKinoko();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_KINOKO, 12);
  }
}

void ItemObjKinoko::loadModel() {
  ItemObj::loadModel("kinoko", "koura_s", nullptr, 0, 0);
}

} // namespace Item
