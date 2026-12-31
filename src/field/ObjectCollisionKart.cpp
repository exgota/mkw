// Adapted from Kinoko (MIT): source/game/field/ObjectCollisionKart.cc
#pragma legacy_struct_alignment off
#include "ObjectCollisionKart.hpp"

#include <kart/KartObjectProxy.hpp>

extern "C" {
extern void* spInstance__Q24Kart17KartObjectManager;
Kart::KartObjectProxy* getObject__Q24Kart17KartObjectManagerFl(void* holder, u32 idx);
u32 PlayerPointers_getVehicle(Kart::KartObjectProxy* player);

extern void* spInstance__13MapObjManager;
u32 checkKartCollision__13MapObjManagerFPQ24Kart15KartObjectProxyPQ25Field19ObjectCollisionBase(void* objDirector, Kart::KartObjectProxy* player,
                Field::ObjectCollisionConvexHull* hull);
}

namespace Field {

void ObjectCollisionKart::init(u32 idx) {
  if (mKartObject != nullptr) {
    return;
  }

  mKartObject = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, idx);
  mPlayerIdx = idx;

  u32 vehicle = PlayerPointers_getVehicle(mKartObject);
  switch (vehicle) {
  case 1: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 60.0f, 10.0f),
    EGG::Vector3f(10.0f, 35.0f, -50.0f),
    EGG::Vector3f(-10.0f, 35.0f, -50.0f),
    EGG::Vector3f(0.0f, 35.0f, 65.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 0: {
    EGG::Vector3f pts[2] = {
    EGG::Vector3f(0.0f, 35.0f, -40.0f),
    EGG::Vector3f(0.0f, 35.0f, 25.0f),
    };
    mHull = new ObjectCollisionConvexHull(2, pts);
    break;
  }
  case 2: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 135.0f, 30.0f),
    EGG::Vector3f(25.0f, 35.0f, -95.0f),
    EGG::Vector3f(-25.0f, 35.0f, -95.0f),
    EGG::Vector3f(0.0f, 35.0f, 105.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 3: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 120.0f, 0.0f),
    EGG::Vector3f(0.0f, 95.0f, -55.0f),
    EGG::Vector3f(0.0f, 10.0f, -15.0f),
    EGG::Vector3f(0.0f, 10.0f, 20.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 6: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 25.0f, -10.0f),
    EGG::Vector3f(0.0f, 5.0f, -60.0f),
    EGG::Vector3f(0.0f, 5.0f, 40.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 9: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 40.0f, 0.0f),
    EGG::Vector3f(0.0f, 25.0f, -10.0f),
    EGG::Vector3f(0.0f, 25.0f, 10.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 12: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 55.0f, -10.0f),
    EGG::Vector3f(25.0f, -10.0f, -40.0f),
    EGG::Vector3f(-25.0f, -10.0f, -40.0f),
    EGG::Vector3f(-25.0f, -10.0f, 30.0f),
    EGG::Vector3f(25.0f, -10.0f, 30.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 15: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(20.0f, 20.0f, -30.0f),
    EGG::Vector3f(-20.0f, 20.0f, -30.0f),
    EGG::Vector3f(0.0f, 20.0f, 80.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 4: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 55.0f, -25.0f),
    EGG::Vector3f(20.0f, -5.0f, -85.0f),
    EGG::Vector3f(-20.0f, -5.0f, -85.0f),
    EGG::Vector3f(20.0f, -5.0f, 60.0f),
    EGG::Vector3f(-20.0f, -5.0f, 60.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 7: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 60.0f, -10.0f),
    EGG::Vector3f(15.0f, 25.0f, -80.0f),
    EGG::Vector3f(-15.0f, 25.0f, -80.0f),
    EGG::Vector3f(0.0f, 25.0f, 80.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 10: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 50.0f, 0.0f),
    EGG::Vector3f(0.0f, 25.0f, 50.0f),
    EGG::Vector3f(-25.0f, 25.0f, -20.0f),
    EGG::Vector3f(25.0f, 25.0f, -20.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 13: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 60.0f, 0.0f),
    EGG::Vector3f(12.0f, 5.0f, -55.0f),
    EGG::Vector3f(-12.0f, 5.0f, -55.0f),
    EGG::Vector3f(8.0f, 5.0f, 35.0f),
    EGG::Vector3f(-8.0f, 5.0f, 35.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 16: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 60.0f, 0.0f),
    EGG::Vector3f(25.0f, 20.0f, -60.0f),
    EGG::Vector3f(-25.0f, 20.0f, -60.0f),
    EGG::Vector3f(20.0f, 20.0f, 75.0f),
    EGG::Vector3f(-20.0f, 20.0f, 75.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 5: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 85.0f, 30.0f),
    EGG::Vector3f(60.0f, 5.0f, -95.0f),
    EGG::Vector3f(-60.0f, 5.0f, -95.0f),
    EGG::Vector3f(50.0f, 5.0f, 130.0f),
    EGG::Vector3f(-50.0f, 5.0f, 130.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 8: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 80.0f, 0.0f),
    EGG::Vector3f(30.0f, 0.0f, -105.0f),
    EGG::Vector3f(-30.0f, 0.0f, -105.0f),
    EGG::Vector3f(25.0f, 0.0f, 105.0f),
    EGG::Vector3f(-25.0f, 0.0f, 105.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 11: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 95.0f, -10.0f),
    EGG::Vector3f(35.0f, -25.0f, -115.0f),
    EGG::Vector3f(-35.0f, -25.0f, -115.0f),
    EGG::Vector3f(35.0f, -25.0f, 85.0f),
    EGG::Vector3f(-35.0f, -25.0f, 85.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 14: {
    EGG::Vector3f pts[5] = {
    EGG::Vector3f(0.0f, 120.0f, 30.0f),
    EGG::Vector3f(25.0f, 30.0f, -75.0f),
    EGG::Vector3f(-25.0f, 30.0f, -75.0f),
    EGG::Vector3f(20.0f, 30.0f, 115.0f),
    EGG::Vector3f(-20.0f, 30.0f, 115.0f),
    };
    mHull = new ObjectCollisionConvexHull(5, pts);
    break;
  }
  case 17: {
    EGG::Vector3f pts[7] = {
    EGG::Vector3f(0.0f, 100.0f, 50.0f),
    EGG::Vector3f(60.0f, 20.0f, -110.0f),
    EGG::Vector3f(-60.0f, 20.0f, -110.0f),
    EGG::Vector3f(60.0f, -40.0f, -110.0f),
    EGG::Vector3f(-60.0f, -40.0f, -110.0f),
    EGG::Vector3f(50.0f, 0.0f, 130.0f),
    EGG::Vector3f(-50.0f, 0.0f, 130.0f),
    };
    mHull = new ObjectCollisionConvexHull(7, pts);
    break;
  }
  case 18: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 40.0f, 0.0f),
    EGG::Vector3f(0.0f, 5.0f, -15.0f),
    EGG::Vector3f(0.0f, 5.0f, 20.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 19: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 75.0f, 10.0f),
    EGG::Vector3f(0.0f, 10.0f, -20.0f),
    EGG::Vector3f(0.0f, 10.0f, 20.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 20: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 110.0f, -15.0f),
    EGG::Vector3f(0.0f, -5.0f, -35.0f),
    EGG::Vector3f(0.0f, -5.0f, 40.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 21: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 25.0f, 10.0f),
    EGG::Vector3f(0.0f, -10.0f, -45.0f),
    EGG::Vector3f(0.0f, -10.0f, 50.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 24: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 40.0f, -10.0f),
    EGG::Vector3f(0.0f, 15.0f, -15.0f),
    EGG::Vector3f(0.0f, 15.0f, 5.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 27: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 40.0f, 0.0f),
    EGG::Vector3f(0.0f, 10.0f, 20.0f),
    EGG::Vector3f(0.0f, 10.0f, -5.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 30: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 35.0f, -20.0f),
    EGG::Vector3f(0.0f, 0.0f, -70.0f),
    EGG::Vector3f(0.0f, 0.0f, 20.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 33: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 35.0f, 10.0f),
    EGG::Vector3f(0.0f, -5.0f, -45.0f),
    EGG::Vector3f(0.0f, -5.0f, 50.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 22: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 50.0f, 15.0f),
    EGG::Vector3f(0.0f, 5.0f, -30.0f),
    EGG::Vector3f(0.0f, 5.0f, 35.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 25: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 70.0f, 10.0f),
    EGG::Vector3f(0.0f, 10.0f, -40.0f),
    EGG::Vector3f(0.0f, 10.0f, 15.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 28: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 75.0f, 10.0f),
    EGG::Vector3f(0.0f, 10.0f, -25.0f),
    EGG::Vector3f(0.0f, 10.0f, 20.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 31: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 50.0f, 20.0f),
    EGG::Vector3f(0.0f, 15.0f, -50.0f),
    EGG::Vector3f(0.0f, 15.0f, 30.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 34: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 50.0f, 20.0f),
    EGG::Vector3f(0.0f, -5.0f, -35.0f),
    EGG::Vector3f(0.0f, -5.0f, 42.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 23: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 105.0f, -10.0f),
    EGG::Vector3f(0.0f, -5.0f, -50.0f),
    EGG::Vector3f(0.0f, -5.0f, 45.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 26: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 110.0f, 35.0f),
    EGG::Vector3f(0.0f, 70.0f, -65.0f),
    EGG::Vector3f(0.0f, -10.0f, -75.0f),
    EGG::Vector3f(0.0f, -5.0f, 85.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  case 29: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 120.0f, 35.0f),
    EGG::Vector3f(0.0f, -15.0f, -45.0f),
    EGG::Vector3f(0.0f, -15.0f, 100.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 32: {
    EGG::Vector3f pts[3] = {
    EGG::Vector3f(0.0f, 105.0f, -20.0f),
    EGG::Vector3f(0.0f, -15.0f, -60.0f),
    EGG::Vector3f(0.0f, -15.0f, 75.0f),
    };
    mHull = new ObjectCollisionConvexHull(3, pts);
    break;
  }
  case 35: {
    EGG::Vector3f pts[4] = {
    EGG::Vector3f(0.0f, 120.0f, 35.0f),
    EGG::Vector3f(20.0f, -5.0f, -85.0f),
    EGG::Vector3f(-20.0f, -5.0f, -85.0f),
    EGG::Vector3f(0.0f, -5.0f, 100.0f),
    };
    mHull = new ObjectCollisionConvexHull(4, pts);
    break;
  }
  default: {
    EGG::Vector3f pts[7] = {
    EGG::Vector3f(0.0f, 140.0f, 10.0f),
    EGG::Vector3f(-60.0f, 70.0f, 40.0f),
    EGG::Vector3f(60.0f, 70.0f, 40.0f),
    EGG::Vector3f(0.0f, -40.0f, -160.0f),
    EGG::Vector3f(-60.0f, -40.0f, 50.0f),
    EGG::Vector3f(60.0f, -40.0f, 50.0f),
    EGG::Vector3f(0.0f, -40.0f, 160.0f),
    };
    mHull = new ObjectCollisionConvexHull(7, pts);
    break;
  }
  }
}

ObjectCollisionKart::ObjectCollisionKart() : mKartObject(nullptr) {}

ObjectCollisionKart::~ObjectCollisionKart() {
  if (mHull != nullptr) {
    delete mHull;
    mHull = nullptr;
  }
}

u32 ObjectCollisionKart::checkCollision(const EGG::Matrix34f& mat,
                                        const EGG::Vector3f& v) {
  if (mHull == nullptr) {
    return 0;
  }

  EGG::Vector3f scale = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, mPlayerIdx)->getScale();
  mHull->transform(mat, scale, v);
  mHull->setBoundingRadius(scale.x * mHull->getInitRadius());
  return checkKartCollision__13MapObjManagerFPQ24Kart15KartObjectProxyPQ25Field19ObjectCollisionBase(spInstance__13MapObjManager, mKartObject, mHull);
}

bool ObjectCollisionKart::check(ObjectCollisionBase& other) {
  EGG::Vector3f push;
  return mHull->check(other, push);
}

} // namespace Field
