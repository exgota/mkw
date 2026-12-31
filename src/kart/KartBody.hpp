#pragma once

// Layout and virtual table order informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/Kart/KartBody.hpp

#include "KartPart.hpp"
#include "KartPhysics.hpp"

namespace Kart {

class KartWheel;

class KartBody : public KartPart {
public:
  virtual void getWheelMatrix(EGG::Matrix34f* out, u32 wheelIdx);    // 0x44
  virtual void updateWheelMatrix(KartWheel* wheel, u32 wheelIdx);    // 0x48
  virtual void reset();                                              // 0x4c
  virtual void setAngle(f32 angle);                                  // 0x50
  virtual void setHandleAngle(f32 angle);                            // 0x54
  virtual void vf_58();                                              // 0x58
  virtual void setDispParams(const void* kartDisp, const void* bikeDisp); // 0x5c
  virtual void vf_60();                                              // 0x60
  virtual void vf_64();                                              // 0x64

  void requireSinkDepth(f32 sinkDepth);

  KartPhysics* getPhysics() { return mpPhysics; }
  const KartPhysics* getPhysics() const { return mpPhysics; }
  f32 getSinkDepth() const { return sinkDepth; }

  KartPhysics* mpPhysics;        // 0x90
  f32 mAngle;                    // 0x94
  f32 mHandleAngle;              // 0x98
  f32 sinkDepth;                 // 0x9c
  f32 mTargetSinkDepth;          // 0xa0
  u16 mEngineVibPhase;           // 0xa4
  u16 _a6;                       // 0xa6
  EGG::Matrix34f mMtxA8[2];      // 0xa8
  EGG::Matrix34f mMtx108[2];     // 0x108
  EGG::Matrix34f mMtx168[2];     // 0x168
  EGG::Matrix34f mMtx1c8[2];     // 0x1c8
  bool mIsLowDetail;             // 0x228
  u8 _229[3];                    // 0x229
  f32 mWheelRotSpeed;            // 0x22c
  const f32* mWheelForwardSpeed; // 0x230
  const f32* mWheelBackSpeed;    // 0x234
};
static_assert(sizeof(KartBody) == 0x238);

class KartBikeSubPart : public KartPart {
public:
  const KartPartDisp* mDisp; // 0x90
};
static_assert(sizeof(KartBikeSubPart) == 0x94);

class KartBodyBike : public KartBody {
public:
  KartBikeSubPart mHandle;   // 0x238
  KartBikeSubPart mSwingArm; // 0x2cc
};
static_assert(sizeof(KartBodyBike) == 0x360);

} // namespace Kart
