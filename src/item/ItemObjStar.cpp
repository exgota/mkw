#include "item/ItemObjStar.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemNet.hpp"
#include "item/ItemPlayer.hpp"
#include "system/RaceGlobals.hpp"

namespace Item {

extern const ItemBehavior starBehavior = {
    true, true, OBJ_STAR, 1, 2, false, USE_TYPE_USE, ItemPlayer::useStar,
};

ItemObjParam ItemObjStar::sParam = {
    ItemObjStar::create,
    3, 12, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.5f, 0.1f, 0.1f, 0.007f,
    true, false, true, false,
    1, 0, 0, 0x102,
    0.8f, true,
};

ItemObj** ItemObjStar::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjStar;
  }
  return objs;
}

void ItemPlayer::useStar(ItemPlayer* player) {
  player->activateStar();
  player->mInventory.useItem(1);
  if (RaceGlobals::isOnline) {
    ItemNet::sendUse(OBJ_STAR, 12);
  }
}

void ItemObjStar::loadModel() {
  ItemObj::loadModel("star", "koura_s", nullptr, 0, 0);
}

} // namespace Item
