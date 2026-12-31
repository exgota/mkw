#pragma once

#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"

static const f32 sObjMonteZero[1] = {0.0f};
static const char sObjMonteWait[] __attribute__((aligned(4))) = "wait";
static const char sObjMonteClapping[12] __attribute__((aligned(4))) = "clapping";

class ObjMonte : public ObjectCollidable {
public:
  explicit ObjMonte(const System::MapdataGeoObj& gobj);
  virtual ~ObjMonte() {}
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual s32 getAnimationCount() { return 2; }
  virtual void loadAnimations() {
    const char* names[] = {sObjMonteWait, sObjMonteClapping};
    AnmType types[] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR};
    u8 blends[] = {1, 1};
    linkAnimations(names, types, 2, blends);
  }

protected:
  enum State { Idle, Watching, Clapping };
  void updateIdle();
  void updateWatching();
  void updateClapping();
  void turnTowardKart();

  State mState;                    // 0xb0
  s32 mMode;                       // 0xb4
  Kart::KartObjectProxy* mKart;    // 0xb8
  f32 mWatchDistance;              // 0xbc
  f32 mClapDistance;               // 0xc0
  EGG::Vector3f mDirection;        // 0xc4
  EGG::Vector3f mInitialDirection; // 0xd0
};
static_assert(sizeof(ObjMonte) == 0xdc);
