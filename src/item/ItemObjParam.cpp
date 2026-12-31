#include "item/ItemObjParam.hpp"

#include "driver/DriverManager.hpp"
#include "geo/obj/SphereTest.hpp"
#include "item/ItemBehavior.hpp"
#include "item/ItemObj.hpp"
#include "item/ItemObjBanana.hpp"
#include "item/ItemObjBomb.hpp"
#include "item/ItemObjFib.hpp"
#include "item/ItemObjGesso.hpp"
#include "item/ItemObjKiller.hpp"
#include "item/ItemObjKinoko.hpp"
#include "item/ItemObjKinokoBig.hpp"
#include "item/ItemObjKinokoPowerful.hpp"
#include "item/ItemObjKouraGreen.hpp"
#include "item/ItemObjKouraRed.hpp"
#include "item/ItemObjKouraTogezo.hpp"
#include "item/ItemObjKumo.hpp"
#include "item/ItemObjPow.hpp"
#include "item/ItemObjStar.hpp"
#include "item/ItemObjThunder.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceGlobals.hpp"

extern "C" bool fn_1_2AD330();

namespace Item {

enum {
  GEO_OBJ_BIG_GREEN_SHELLS = 0x1ab,
};

ItemObjParam ItemObjParamTable::sParams[OBJ_COUNT];

// The original has these in headers. The compiler gave up on inlining them here.
inline bool isTimeTrial() NEVER_INLINE;
inline bool isAwards(const DriverManager* manager) NEVER_INLINE;
inline DriverManager* getDriverManager() NEVER_INLINE;
inline u16 getGeoObjCount() NEVER_INLINE;
inline u16 getGeoObjId(const System::MapdataGeoObj* obj) NEVER_INLINE;
inline const System::MapdataGeoObj* getGeoObj(u16 idx) NEVER_INLINE;

inline bool isTimeTrial() { return RaceGlobals::isTimeTrial; }

inline bool isAwards(const DriverManager* manager) { return manager->mIsAwards; }

inline DriverManager* getDriverManager() { return DriverManager::spInstance; }

inline u16 getGeoObjCount() { return System::CourseMap::instance()->getGeoObjCount(); }

inline u16 getGeoObjId(const System::MapdataGeoObj* obj) { return obj->getId(); }

inline const System::MapdataGeoObj* getGeoObj(u16 idx) {
  return System::CourseMap::instance()->getGeoObj(idx);
}

void ItemObjParam::initAll() {
  load();
  calcCapacities();
}

void ItemObjParam::load() {
  ItemObjParam* params = ItemObjParamTable::sParams;
  params[OBJ_KOURA_GREEN] = ItemObjKouraGreen::sParam;
  params[OBJ_KOURA_RED] = ItemObjKouraRed::sParam;
  params[OBJ_BANANA] = ItemObjBanana::sParam;
  params[OBJ_KINOKO] = ItemObjKinoko::sParam;
  params[OBJ_STAR] = ItemObjStar::sParam;
  params[OBJ_KOURA_TOGEZO] = ItemObjKouraTogezo::sParam;
  params[OBJ_THUNDER] = ItemObjThunder::sParam;
  params[OBJ_FIB] = ItemObjFib::sParam;
  params[OBJ_KINOKO_BIG] = ItemObjKinokoBig::sParam;
  params[OBJ_BOMB] = ItemObjBomb::sParam;
  params[OBJ_GESSO] = ItemObjGesso::sParam;
  params[OBJ_POW] = ItemObjPow::sParam;
  params[OBJ_KINOKO_POWERFUL] = ItemObjKinokoPowerful::sParam;
  params[OBJ_KILLER] = ItemObjKiller::sParam;
  params[OBJ_KUMO] = ItemObjKumo::sParam;

  for (int i = 0; i < OBJ_COUNT; i++) {
    ItemObjParam* param = &ItemObjParamTable::sParams[i];
    param->mPacketSize = param->mPacket ? param->mPacket(nullptr, nullptr, true) : 0;
  }

  if (isTimeTrial()) {
    for (int i = 0; i < OBJ_COUNT; i++) {
      ItemObjParamTable::sParams[i].mIsUpright = false;
    }
  }

  if (isAwards(getDriverManager())) {
    for (int i = 0; i < OBJ_COUNT; i++) {
      ItemObjParamTable::sParams[i].mLimit = 1;
    }
  }

  u16 i = 0;
  u16 count = getGeoObjCount();
  for (; i < count; i++) {
    if (getGeoObjId(getGeoObj(i)) == GEO_OBJ_BIG_GREEN_SHELLS) {
      ItemObjParam& param = ItemObjParamTable::sParams[OBJ_KOURA_GREEN];
      param._44 *= ItemObjKouraGreen::getBounceScaleFactor();
      param.mScale *= ItemObjKouraGreen::getScaleFactor();
      param._4c *= ItemObjKouraGreen::getThrowGrowthFactor();
      param._50 *= ItemObjKouraGreen::getGrowthFactor();
      break;
    }
  }

  if (fn_1_2AD330()) {
    for (int i = 0; i < OBJ_COUNT; i++) {
      ItemObjParamTable::sParams[i].mLimit = ItemObjParamTable::sParams[i].mCompetitionLimit;
    }
  }
}

// How many objects of each kind can exist: one less than the limit on the course and as many as
// a player can hold.
void ItemObjParam::calcCapacities() {
  s32 heldCounts[OBJ_COUNT];
  for (int i = 0; i < OBJ_COUNT; i++) {
    heldCounts[i] = 1;
    ItemObjParamTable::sParams[i].mCapacity2 = ItemObjParamTable::sParams[i].mLimit - 1;
  }

  for (int i = 0; i < ITEM_COUNT; i++) {
    const ItemBehavior& behavior = ItemBehavior::sBehaviors[i];
    if (behavior.mEnabled && heldCounts[behavior.mObjId] < behavior.mCount) {
      heldCounts[behavior.mObjId] = behavior.mCount;
    }
  }

  for (int i = 0; i < OBJ_COUNT; i++) {
    ItemObjParamTable::sParams[i].mCapacity2 += heldCounts[i];
    ItemObjParamTable::sParams[i].mCapacity = ItemObjParamTable::sParams[i].mCapacity2;
  }

  // Leaves room for objects that the other consoles still have.
  if (RaceGlobals::isOnline) {
    for (int i = 0; i < OBJ_COUNT; i++) {
      ItemObjParam& param = ItemObjParamTable::sParams[i];
      if (param.mCapacity == 1) {
        param.mCapacity += i == OBJ_BOMB ? 2 : 1;
      }
    }
  }
}

static inline void normalize(EGG::Vector3f& v) { PSVECNormalize((const Vec*)&v, (Vec*)&v); }

static inline void cross(EGG::Vector3f& out, const EGG::Vector3f& a, const EGG::Vector3f& b) {
  PSVECCrossProduct((const Vec*)&a, (const Vec*)&b, (Vec*)&out);
}

void ItemAxes::fixSideUp() {
  normalize(mSide);
  EGG::Vector3f* up = &mUp;
  EGG::Vector3f* front = &mFront;
  cross(*front, mSide, *up);
  normalize(*front);
  cross(*up, *front, mSide);
}

void ItemAxes::fixUpFront() {
  EGG::Vector3f* up = &mUp;
  normalize(*up);
  EGG::Vector3f* front = &mFront;
  cross(mSide, *up, *front);
  normalize(mSide);
  cross(*front, mSide, *up);
}

void ItemAxes::fixFrontSide() {
  EGG::Vector3f* front = &mFront;
  normalize(*front);
  EGG::Vector3f* up = &mUp;
  cross(*up, *front, mSide);
  normalize(*up);
  cross(mSide, *up, *front);
}

void ItemAxes::fixUpSide() {
  EGG::Vector3f* up = &mUp;
  normalize(*up);
  EGG::Vector3f* front = &mFront;
  cross(*front, mSide, *up);
  normalize(*front);
  cross(mSide, *up, *front);
}

void ItemAxes::fixFrontUp() {
  EGG::Vector3f* front = &mFront;
  normalize(*front);
  EGG::Vector3f* up = &mUp;
  cross(mSide, *up, *front);
  normalize(mSide);
  cross(*up, *front, mSide);
}

void ItemAxes::fixSideFront() {
  normalize(mSide);
  EGG::Vector3f* front = &mFront;
  EGG::Vector3f* up = &mUp;
  cross(*up, *front, mSide);
  normalize(*up);
  cross(*front, mSide, *up);
}

} // namespace Item
