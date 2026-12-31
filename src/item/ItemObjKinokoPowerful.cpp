#include "item/ItemObjKinokoPowerful.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemPlayer.hpp"

namespace Item {

extern const ItemBehavior kinokoPowerfulBehavior = {
    true, true, OBJ_KINOKO_POWERFUL, 1, 2, true, USE_TYPE_USE, ItemPlayer::useKinokoPowerful,
};

ItemObjParam ItemObjKinokoPowerful::sParam = {
    ItemObjKinokoPowerful::create,
    2, 6, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.2f, 0.1f, 0.1f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0,
    0.8f, false,
};

ItemObj** ItemObjKinokoPowerful::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKinokoPowerful;
  }
  return objs;
}

void ItemPlayer::useKinokoPowerful(ItemPlayer* player) {
  player->mInventory.startGolden(450);
  player->activateKinoko();
  player->mInventory.setGoldenCooldown(12);
}

void ItemObjKinokoPowerful::loadModel() {
  ItemObj::loadModel("kinoko_p", "koura_s", nullptr, 0, 0);
}

} // namespace Item
