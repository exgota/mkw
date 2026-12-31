// Connects the Shy Guy ship on GBA Shy Guy Beach to its cannonballs.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHeyhoShipManager.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/HeyHoGBA.hpp

#include "field/RailManager.hpp"
#include "geo/MapObjSniper.hpp"
#include "geo/obj/HeyhoShip.hpp"
#include "geo/obj/ObjectUtil.hpp"

extern "C" {
int strcmp(const char* a, const char* b);
/// Turns a vector around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& result, f32 angle);
}

/// Only the speed of a cannonball.
struct HeyhoBallView : public Objects::MapObjProjectile {
  u8 _b4[0x110 - 0xb4];
  f32 mSpeedXZ;     // 0x110
  f32 mStartSpeedY; // 0x114
};

class HeyHoShipManager : public Objects::MapObjSniper {
public:
  HeyHoShipManager();
  ~HeyHoShipManager() override;

  void onStart() override;
  void update() override;
  void drawPoints();

  f32* mAngles;            // 0xc0, for each route point: how far the ship leans for the shot
  EGG::Vector3f* mTargets; // 0xc4, for each route point: where the shot lands
  bool mIsAtPoint;         // 0xc8
};
static_assert(sizeof(HeyHoShipManager) == 0xcc);

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

HeyHoShipManager::HeyHoShipManager() {
  s32 objectCount = MapObjManager::spInstance->getManagedObjectCount();
  for (s32 i = 0; i < objectCount; i++) {
    Object* object = MapObjManager::spInstance->getManagedObject(i);
    if (strcmp(object->getName(), "HeyhoBallGBA") == 0) {
      mProjectileCount++;
    }
  }

  s32 ballIdx = 0;
  for (s32 i = 0; i < objectCount; i++) {
    Object* object = MapObjManager::spInstance->getManagedObject(i);
    const char* name = object->getName();
    if (strcmp(name, "HeyhoBallGBA") == 0) {
      if (ballIdx == 0) {
        mProjectiles = new Objects::MapObjProjectile*[mProjectileCount];
        mProjectiles[ballIdx] = (Objects::MapObjProjectile*)object;
      } else {
        mProjectiles[ballIdx] = (Objects::MapObjProjectile*)object;
      }
      ballIdx++;
    } else if (strcmp(name, "HeyhoShipGBA") == 0) {
      mShooter = (Objects::MapObjShooter*)object;
    }
  }

  mPointToProjectile = new s16[mShooter->mRail->mPointCount];
  mAngles = new f32[mShooter->mRail->mPointCount];
  mTargets = new EGG::Vector3f[mShooter->mRail->mPointCount];
}

HeyHoShipManager::~HeyHoShipManager() {
  delete[] mProjectiles;
  mProjectiles = nullptr;
  mShooter = nullptr;
}

void HeyHoShipManager::onStart() {
  int i;
  mIsAtPoint = false;
  for (i = 0; i < mShooter->mRail->mPointCount; i++) {
    mPointToProjectile[i] = -1;
    mAngles[i] = 0.0f;
    copy(mTargets[i], lbl_802A4100);
  }
  for (i = 0; i < mProjectileCount; i++) {
    mPointToProjectile[mProjectiles[i]->mPointIdx] = i;
  }
  for (i = 0; i < mProjectileCount; i++) {
    // The guns are at the side of the ship
    EGG::Vector3f direction = ((ObjHeyhoShipGBA*)mShooter)->goToPoint(mProjectiles[i]->mPointIdx);
    EGG::Vector3f side;
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, side, 1.5707964f);
    EGG::Vector3f offset;
    copy(offset, VEC3_sub(Vec3_add(Vec3_scale(side, 1200.0f), Vec3_scale(RKSystem_ey, 1600.0f)),
                          Vec3_scale(direction, 700.0f)));
    Field::Rail* rail = Field::RailManager::sInstance->getRail(mShooter->mRail->mRailIdx);
    EGG::Vector3f point = rail->getPointPos(mProjectiles[i]->mPointIdx);
    mProjectiles[i]->setStart(Vec3_add(point, offset));

    HeyhoBallView* ball = (HeyhoBallView*)mProjectiles[i];
    f32 speedXZ = ball->mSpeedXZ;
    f32 speedY = ball->mStartSpeedY;
    f32 angle = 1.40625f * nw4r::math::Atan2FIdx(speedY, speedXZ);
    mAngles[mProjectiles[i]->mPointIdx] = angle - 40.0f;
    const EGG::Vector3f& position = mProjectiles[i]->mPosition;
    mTargets[mProjectiles[i]->mPointIdx] = position;
  }
  mShooter->onStart();
  ((ObjHeyhoShipGBA*)mShooter)->mAngles = mAngles;
  ((ObjHeyhoShipGBA*)mShooter)->mTargets = mTargets;
}

void HeyHoShipManager::update() {
  s32 pointIdx = mShooter->getShotPoint();
  mIsAtPoint = pointIdx != -1;
  if (mIsAtPoint) {
    s16 ballIdx = mPointToProjectile[pointIdx];
    if (ballIdx != -1) {
      mProjectiles[ballIdx]->shoot();
    }
  }
}

void HeyHoShipManager::drawPoints() {}
