#include "item/ItemObjKinokoBig.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

extern const ItemBehavior kinokoBigBehavior = {
    true, true, OBJ_KINOKO_BIG, 1, 2, false, USE_TYPE_USE, ItemPlayer::useKinokoBig,
};

ItemObjParam ItemObjKinokoBig::sParam = {
    ItemObjKinokoBig::create,
    2, 2, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.2f, 0.1f, 0.1f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0,
    0.8f, false,
};

ItemObj** ItemObjKinokoBig::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKinokoBig;
  }
  return objs;
}

void ItemPlayer::useKinokoBig(ItemPlayer* player) {
  player->activateKinokoBig();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_KINOKO_BIG, 12);
  }
}

void ItemObjKinokoBig::loadModel() {
  ItemObj::loadModel("big_kinoko", "koura_s", nullptr, 0, 0);
}

} // namespace Item
