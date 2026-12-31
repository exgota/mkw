#include "item/ItemObjKiller.hpp"

#include "geo/obj/SphereTest.hpp"
#include "item/ItemPlayer.hpp"
#include "model/ModelDirector.hpp"
#include "util/MtxUtil.hpp"

namespace Item {

extern const ItemBehavior killerBehavior = {
    true, true, OBJ_KILLER, 1, 2, false, USE_TYPE_USE, ItemPlayer::useKiller,
};

ItemObjParam ItemObjKiller::sParam = {
    ItemObjKiller::create,
    1, 1, -1, -1,
    false, false, false,
    nullptr,
    ItemObj::packThrow, 0, false,
    17000.0f, 2.0f, 27.0f, 60.0f, 33.0f, 1.0f, 2.1f, 0.3f, 0.3f, 0.01f,
    false, false, true, false,
    1, 0, 0, 0x102,
    0.8f, false,
};

ItemObj** ItemObjKiller::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjKiller;
  }
  return objs;
}

void ItemPlayer::useKiller(ItemPlayer* player) {
  player->activateKiller();
  player->mInventory.useItem(1);
  player->mRoulette.forceItem(ITEM_BULLET_BILL);
}

void ItemObjKiller::loadModel() {
  ItemObj::loadModel("item_killer", "koura_s", nullptr, 0, 0);
}

void ItemObjKiller::calcModel() {
  ItemObj::calcModel();

  EGG::Matrix34f mtx;
  mModel->mCurScnMdl->getMtx(mtx);

  // The model points along its Z axis: turn it so that it points along X.
  f32 z = mtx(0, 2);
  mtx(0, 2) = mtx(0, 1);
  mtx(0, 1) = mtx(0, 0);
  mtx(0, 0) = z;
  z = mtx(1, 2);
  mtx(1, 2) = mtx(1, 1);
  mtx(1, 1) = mtx(1, 0);
  mtx(1, 0) = z;
  z = mtx(2, 2);
  mtx(2, 2) = mtx(2, 1);
  mtx(2, 1) = mtx(2, 0);
  mtx(2, 0) = z;

  if (isSpinning()) {
    rotateMtxZ(mtx, 0.1f * mTimer);
  }
  mModel->setMtx(mtx);
}

} // namespace Item
