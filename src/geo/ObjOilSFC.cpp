// Oil puddle. It only shows the kart effect; the slipping itself comes from the course collision.

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "kart/KartState.hpp"

namespace Audio {
class GroupBankRequester {
public:
  void requestLoad(u16 actorId);
};
} // namespace Audio

extern Audio::GroupBankRequester* lbl_1_bss_4FB0;


class ObjOilSFC : public ObjectCollidable {
public:
  ObjOilSFC(const System::MapdataGeoObj& gobj, const char* debugName);
  ~ObjOilSFC() override;

  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  void onNormalCollision(Kart::KartObjectProxy* kart) override {}
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override {
    if (!item) {
      return itemReaction;
    }
    itemSpeed.setZero();
    return itemReaction;
  }
};

ObjOilSFC::ObjOilSFC(const System::MapdataGeoObj& gobj, const char* debugName) : ObjectCollidable(gobj, debugName) {
  0.0f; // left over from a header function
  1.0f;
  lbl_1_bss_4FB0->requestLoad(getId());
}

ObjOilSFC::~ObjOilSFC() {}

KartReaction ObjOilSFC::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                    ObjectReaction objectReaction, EGG::Vector3f& push) {
  push.setZero();
  if (kart->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND)) {
    fn_1_19AF88(((EffectMgrView*)sInstance__Q27Effects3Mgr)->mPlayers[kart->getPlayerIdx()]);
  } else {
    kartReaction = KART_REACTION_NONE;
  }
  return kartReaction;
}
