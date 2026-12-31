// Portions adapted from Kinoko (https://github.com/vabold/Kinoko), MIT License.
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

#include "KartObjectProxy.hpp"

namespace Enemy {
class AI;
}

namespace Kart {

class KartObject;
struct KartCollisionInfo;

extern f32 sinkDepthFactor;
extern f32 sAirRate;

class KartPhysicsEngine : public KartObjectProxy {
public:
  virtual ~KartPhysicsEngine();
  virtual void createComponents(KartSettings* settings);
  virtual void copyPointers(KartAccessor& accessor);

  static void initStaticParams();

  void init();
  void resetRespawn();
  void resetPhysics();
  void resetHitboxes();
  void calcPass0();
  void calcPass1();
  void updateTransforms();
  void initPhysicsValues();
  void registerSuspLimits(const EGG::Vector3f& travelVector);
  void updateRaceRank();
  void calcMovingObj();
  void calcMovingWater();
  void addFloor(const KartCollisionInfo& colInfo, bool isWheel);
  void initAABB(KartAccessor& accessor, KartObject* object);
  void resizeAABB(f32 radiusScale);
  void setFlag147();
  void setFlag148();
  void calcRespawnVanish();
  void calcRespawnReset();
  void calcSoftWall();
  void calcRotation();

  inline f32 getYScale() const { return yScale; }
  inline f32 getUnk64() const { return _64; }
  inline const EGG::Matrix34f& getBodyMtx() const { return mBodyMtx; }
  inline KartMove* getMove() const { return mMove; }
  inline KartState* getState() const { return mState; }
  inline Enemy::AI* getEnemyAI() const { return mEnemyAI; }
  inline void zeroSuspOvertravel() {
    mMaxSuspOvertravel.x = 0.0f;
    mMaxSuspOvertravel.y = 0.0f;
    mMaxSuspOvertravel.z = 0.0f;
    mMinSuspOvertravel.x = 0.0f;
    mMinSuspOvertravel.y = 0.0f;
    mMinSuspOvertravel.z = 0.0f;
  }

private:
  KartMove* mMove;                     // 0x10
  KartAction* mAction;                 // 0x14
  KartCollide* mCollide;               // 0x18
  KartState* mState;                   // 0x1C
  Enemy::AI* mEnemyAI;                 // 0x20
  EGG::Vector3f mMaxSuspOvertravel;    // 0x24
  EGG::Vector3f mMinSuspOvertravel;    // 0x30
  u8 mRaceRank;                        // 0x3C
  u8 _3d[3];                           // 0x3D
  u16 mFloorCollisionCount;            // 0x40
  u16 mBodyFloorCollisionCount;        // 0x42
  u16 mMovingObjCollisionCount;        // 0x44
  u16 mMovingWaterCollisionCount;      // 0x46
  EGG::Vector3f mObjVel;               // 0x48
  s16 mSideCollisionTimer;             // 0x54
  f32 mColPerpendicularity;            // 0x58
  f32 _5c;                             // 0x5C
  f32 yScale;                          // 0x60
  f32 _64;                             // 0x64
  EGG::Matrix34f mBodyMtx;             // 0x68
  f32 mWheelieAngle;                   // 0x98
};
static_assert(sizeof(KartPhysicsEngine) == 0x9c);

} // namespace Kart
