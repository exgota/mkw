#pragma once

#include "geo/ObjExternKcl.hpp"
#include "model/AnmDirector.hpp"

/// The big roulette wheel of Chain Chomp Wheel that turns the karts around with it.
class ObjCasinoRoulette : public GeoObj::ObjExternKcl {
public:
  explicit ObjCasinoRoulette(const System::MapdataGeoObj& gobj);
  virtual ~ObjCasinoRoulette() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo) const { colInfo->flags |= 0x10; }
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return -1; }
  virtual bool areItemsAllowed() { return false; }
  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {
    updateCollision();
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
  }
  virtual f32 getMoveRange() { return MOVE_RANGE; }

  virtual void onStart();
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset);
  virtual void update();
  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                       Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                             u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual void loadAnimations() {
    const char* names[] = {"dushBoard"};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    u8 blends[] = {0};
    linkAnimations(names, types, 1, blends);
    mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  }

private:
  enum { RING_COUNT = 256 };

  static const f32 MOVE_RANGE;

  /// How far the wheel moves a point in one frame
  EGG::Vector3f getVelocityAt(const EGG::Vector3f& pos, f32 distance) NEVER_INLINE;
  static bool isAnimatedGround(u32* typeMaskOut);

  EGG::Vector3f mStartRotation;    // 0x104
  f32 mAngularSpeed;               // 0x110, radians per frame
  EGG::Matrix34f mFrameRotation;   // 0x114
  EGG::Matrix34f _144;
  EGG::Matrix34f mTransformAt;     // 0x174
  // The ground normal of the wheel depends only on the distance from its axis. One entry for each ring
  f32 mRingWidth;                  // 0x1a4
  f32 mRingsPerUnit;               // 0x1a8
  f32 mOuterRadius;                // 0x1ac
  f32 mLowY;                       // 0x1b0
  f32 mHighY;                      // 0x1b4
  f32 mNormalY[RING_COUNT];        // 0x1b8
  f32 mNormalSlope[RING_COUNT];    // 0x5b8, horizontal part of the normal divided by the distance
};
static_assert(sizeof(ObjCasinoRoulette) == 0x9b8);
