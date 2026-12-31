// A rope of linked points that hangs, stretches and lies on the ground. The Chain Chomps hang on it, and the Wigglers
// lay their body segments along it.
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Route/Linked3DPoints.hpp

#define VEC3_DTOR_INLINE

#include <rk_types.h>

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <nw4r/ut/utList.hpp>

#include "field/CollisionEntries.hpp"
#include "field/KCollision.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"

extern "C" {
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s);

extern const EGG::Vector3f RKSystem_ey;
}

extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC; // null

enum { CHAIN_COLLISION_MASK = 0x20E80FFF };

/// One point of the rope.
struct ChainLink {
  ChainLink* mPrev;            // 0x00
  ChainLink* mNext;            // 0x04
  f32 mLength;                 // 0x08, to the next point
  f32 mRestLength;             // 0x0c, of the spring to the next point
  EGG::Vector3f mPosition;     // 0x10
  EGG::Vector3f mLastPosition; // 0x1c
  EGG::Vector3f mSpeed;        // 0x28
  EGG::Vector3f mExtraSpeed;   // 0x34
  EGG::Vector3f mForce;        // 0x40
  EGG::Vector3f mNormal;       // 0x4c, of the ground below
  bool mIsOnGround;            // 0x58
  f32 _5c;
  bool mIsFixed;     // 0x60, not moved by forces
  f32 mHeight;       // 0x64, of the collision sphere above the point
  EGG::Vector3f mGravity; // 0x68
  u32 mShade;        // 0x74, of the ground below
  bool mWasPushed;   // 0x78, by a sphere

  ChainLink(f32 length) : mLength(length), mRestLength(0.0f) { reset(); }

  void reset() {
    mPosition.setZero();
    mLastPosition.setZero();
    mSpeed.setZero();
    mExtraSpeed.setZero();
    mForce.setZero();
    mNormal.setUp();
    mIsOnGround = true;
    _5c = 0.0f;
    mIsFixed = false;
    mHeight = 0.0f;
    mGravity.set(0.0f, 2.5f, 0.0f);
    mShade = 0;
  }

  void addSpeed(const EGG::Vector3f& speed) { mSpeed += speed; }
  void move() { mPosition += mSpeed; }
};
static_assert(sizeof(ChainLink) == 0x7c);

class HanachanChain {
public:
  HanachanChain(u8 count, const f32* lengths);
  ~HanachanChain();

  ChainLink* getLink(u16 idx) const { return (ChainLink*)nw4r::ut::List_GetNth(&mList, idx); }

  nw4r::ut::List mList;        // 0x00
  ChainLink** mLinks;          // 0x0c
  u8 mCount;                   // 0x10
  EGG::Vector3f mSphereCenter; // 0x14, of a sphere that keeps the points out
  f32 mSphereRadius;           // 0x20
  EGG::Vector3f* mPoints;      // 0x24, straight line between both ends
  f32 mLinkLength;             // 0x28
  f32 mLength;                 // 0x2c
  bool mIsStretched;           // 0x30
  EGG::Vector3f mDirection;    // 0x34, from the last to the first point
  f32 mExcess;                 // 0x40, distance of both ends beyond the length
  bool mIsElastic;             // 0x44
  f32* mLengths;               // 0x48
  f32 mTotalLength;            // 0x4c
};
static_assert(sizeof(HanachanChain) == 0x50);

extern "C" {
// Parameters of all ropes. The Chain Chomps and the Wigglers set some of them.
f32 lbl_1_data_14BD8 = 55.0f; // radius of the points
f32 lbl_1_data_14BDC = 0.5f;  // share of the speed into the ground that is kept
f32 lbl_1_data_14BE0 = 0.4f;  // stiffness of the springs
f32 lbl_1_data_14BE4 = 0.7f;
f32 lbl_1_data_14BE8 = 0.85f; // share of the speed that is kept each frame
f32 lbl_1_data_14BEC = 0.9f;  // share of the extra speed that is kept each frame
f32 lbl_1_data_14BF0 = 3.0f;
f32 lbl_1_data_14BF4 = 30.0f; // radius of a sphere that pushes points
f32 lbl_1_data_14BF8 = 50.0f; // its height above the position
f32 lbl_1_data_14BFC = 0.04f;
f32 lbl_1_data_14C00 = 0.9f;
f32 lbl_1_data_14C04 = 1.1f; // allowed stretch

f32 lbl_1_bss_4BD8 = 0.0f; // share of the speed along the ground that is kept
f32 lbl_1_bss_4BDC = 0.0f; // damping of the springs
f32 lbl_1_bss_4BE0 = 0.0f; // force towards the neighbours
f32 lbl_1_bss_4BE4 = 0.0f; // friction
f32 lbl_1_bss_4BE8 = 0.0f;
f32 lbl_1_bss_4BEC = 0.0f; // angle in degrees

void fn_1_1E1108(ChainLink* self);
void fn_1_1E11B4(ChainLink* self, f32 scale);
void fn_1_1E15E4(ChainLink* self);
void fn_1_1E1644(ChainLink* self);
void fn_1_1E16A0(ChainLink* self);
void fn_1_1E1E58(ChainLink* self);
void fn_1_1E1F14(ChainLink* self);
void fn_1_1E25C4(ChainLink* self);
void fn_1_1E3934(HanachanChain* self);
void fn_1_1E39C4(HanachanChain* self);
void fn_1_1E3B78(HanachanChain* self);
bool fn_1_1E3C78(HanachanChain* self);
bool fn_1_1E3D44(HanachanChain* self);
bool fn_1_1E4558(HanachanChain* self);
void fn_1_1E5004(HanachanChain* self);
void fn_1_1E5320(HanachanChain* self);
void fn_1_1E573C(HanachanChain* self);
bool fn_1_1E583C(HanachanChain* self);
void fn_1_1E591C(HanachanChain* self, f32 scale);
bool fn_1_1E5C90(const HanachanChain* self);
bool fn_1_1E5D10(const HanachanChain* self);
void fn_1_1E5D7C(HanachanChain* self);
void fn_1_1E0F88(ChainLink* self) NEVER_INLINE;
void fn_1_1E1048(ChainLink* self) NEVER_INLINE;
void fn_1_1E14C4(ChainLink* self, EGG::Vector3f position) NEVER_INLINE;
void fn_1_1E1FCC(ChainLink* self) NEVER_INLINE;
void fn_1_1E1A04(ChainLink* self);
void fn_1_1E1B60(ChainLink* self);
void fn_1_1E1CC0(ChainLink* self);
void fn_1_1E20DC(ChainLink* self, f32 scale);
void fn_1_1E237C(ChainLink* self, f32 scale);
EGG::Vector3f fn_1_1E29F8(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 t) NEVER_INLINE;
void fn_1_1E3FD0(HanachanChain* self);
void fn_1_1E3DAC(HanachanChain* self);
void fn_1_1E3700(HanachanChain* self);
void fn_1_1E599C(const HanachanChain* self, f32 scale);
void fn_1_1E5DE0(HanachanChain* self);

static inline f32 toRadians(f32 degrees) {
  degrees *= 0.017453292f;
  return degrees;
}

static inline void subtract(EGG::Vector3f& v, const EGG::Vector3f& rhs) {
  v.x -= rhs.x;
  v.y -= rhs.y;
  v.z -= rhs.z;
}

static inline f32 getSquaredDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return z * z + (x * x + y * y);
}

// 0x806f1194
void fn_1_1E0DE0(ChainLink* self, f32 length) {
  self->mLength = length;
  self->mRestLength = 0.0f;
  self->reset();
}

// 0x806f1224
void fn_1_1E0E70(ChainLink* self, f32 restLength) {
  self->mLength = 0.0f;
  self->mRestLength = restLength;
  self->reset();
}

// 0x806f12b4
void fn_1_1E0F00(ChainLink* self) { self->reset(); }

// 0x806f133c
void fn_1_1E0F88(ChainLink* self) {
  EGG::Vector3f target = self->mPrev->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  if (distance >= self->mLength) {
    self->mForce += Vec3_scale(Vec3_scale(direction, distance - self->mLength), lbl_1_data_14BE0);
  }
}

// 0x806f13fc
void fn_1_1E1048(ChainLink* self) {
  EGG::Vector3f target = self->mNext->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  if (distance >= self->mLength) {
    self->mForce += Vec3_scale(Vec3_scale(direction, distance - self->mLength), lbl_1_data_14BE0);
  }
}

// 0x806f14bc
void fn_1_1E1108(ChainLink* self) {
  EGG::Vector3f target = self->mPrev->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  if (distance >= self->mLength) {
    self->mPosition += Vec3_scale(direction, distance - self->mLength);
  }
}

// 0x806f1568
void fn_1_1E11B4(ChainLink* self, f32 scale) {
  EGG::Vector3f target = self->mNext->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  f32 length = self->mLength * scale;
  if (distance >= length) {
    self->mPosition += Vec3_scale(direction, distance - length);
  }
}

// 0x806f162c
void fn_1_1E1278(ChainLink* self) {
  self->mSpeed += VEC3_sub(self->mForce, self->mGravity);
  self->mSpeed *= lbl_1_data_14BE8;
  self->mPosition += self->mSpeed;
  self->mForce.setZero();
}

// 0x806f16ec
void fn_1_1E1338(ChainLink* self) {
  self->mIsOnGround = false;
  Field::ColInfo colInfo;
  f32 radius = lbl_1_data_14BD8;
  if (Field::CourseModel::spInstance->checkSphereFull(self->mPosition, VEC_INFINITY, CHAIN_COLLISION_MASK, &colInfo,
                                                      lbl_1_rodata_16FAC, radius, 0)) {
    self->mIsOnGround = true;
    self->mPosition.y += colInfo.tangentOff.y;
    if (isNonNegative(colInfo.floorDist)) {
      self->mNormal = colInfo.floorNrm;
    }
    self->mForce += Vec3_scale(Vec3_scale(RKSystem_ey, -self->mSpeed.y), lbl_1_data_14BDC);
    self->mSpeed.x *= lbl_1_bss_4BD8;
    self->mSpeed.z *= lbl_1_bss_4BD8;
    if (self->mSpeed.y < 0.0f) {
      self->mSpeed.y = 0.0f;
    }
  } else {
    self->mForce.y = 0.0f;
  }
}

// 0x806f1878
void fn_1_1E14C4(ChainLink* self, EGG::Vector3f position) {
  position += EGG::Vector3f(0.0f, lbl_1_data_14BF8, 0.0f);
  f32 radius = lbl_1_data_14BF4;
  EGG::Vector3f offset = VEC3_sub(self->mPosition, position);
  f32 distance = EGG::Math<f32>::sqrt(offset.squaredLength());
  if (distance < radius) {
    f32 depth = radius - distance;
    offset.normalise2();
    offset *= depth;
    self->mPosition += offset;
    self->mWasPushed = true;
  }
}

// 0x806f1998
void fn_1_1E15E4(ChainLink* self) {
  self->mPosition += self->mExtraSpeed;
  self->mExtraSpeed *= lbl_1_data_14BEC;
}

// 0x806f19f8
void fn_1_1E1644(ChainLink* self) {
  if (!self->mPrev) {
    fn_1_1E1A04(self);
  } else if (!self->mNext) {
    fn_1_1E1B60(self);
  } else {
    fn_1_1E1B60(self);
    fn_1_1E1A04(self);
  }
}

// 0x806f1a54
void fn_1_1E16A0(ChainLink* self) {
  if (!self->mPrev)
    return;
  if (!self->mNext) {
    fn_1_1E1E58(self);
    fn_1_1E1CC0(self);
  } else {
    fn_1_1E1E58(self);
    fn_1_1E1F14(self);
    fn_1_1E1CC0(self);
  }
}

// 0x806f1c58
void fn_1_1E18A4(ChainLink* self) {
  if (!self->mPrev)
    return;
  if (!self->mNext)
    return;
  fn_1_1E1E58(self);
  fn_1_1E1F14(self);
}

// 0x806f1db8
void fn_1_1E1A04(ChainLink* self) {
  EGG::Vector3f nextPosition = self->mNext->mPosition;
  EGG::Vector3f nextSpeed = self->mNext->mSpeed;
  EGG::Vector3f direction = VEC3_sub(nextPosition, self->mPosition);
  EGG::Vector3f relativeSpeed = VEC3_sub(self->mSpeed, nextSpeed);
  f32 distance = direction.normalise();
  f32 stiffness = lbl_1_data_14BE0;
  f32 damping = lbl_1_bss_4BDC;
  f32 extension = self->mRestLength - distance;
  EGG::Vector3f spring = Vec3_fromScale(direction, -stiffness * extension);
  EGG::Vector3f damper = Vec3_fromScale(relativeSpeed, -damping);
  EGG::Vector3f force = Vec3_add(spring, damper);
  if (!self->mIsFixed) {
    self->mForce += force;
  }
  if (!self->mNext->mIsFixed) {
    subtract(self->mNext->mForce, force);
  }
}

// 0x806f1f14
void fn_1_1E1B60(ChainLink* self) {
  EGG::Vector3f previousPosition = self->mPrev->mPosition;
  EGG::Vector3f previousSpeed = self->mPrev->mSpeed;
  EGG::Vector3f direction = VEC3_sub(self->mPosition, previousPosition);
  EGG::Vector3f relativeSpeed = VEC3_sub(self->mSpeed, previousSpeed);
  f32 distance = direction.normalise();
  f32 stiffness = lbl_1_data_14BE0;
  f32 damping = lbl_1_bss_4BDC;
  f32 extension = distance - self->mPrev->mRestLength;
  EGG::Vector3f spring = Vec3_fromScale(direction, -stiffness * extension);
  EGG::Vector3f damper = Vec3_fromScale(relativeSpeed, -damping);
  EGG::Vector3f force = Vec3_add(spring, damper);
  if (!self->mIsFixed) {
    self->mForce += force;
  }
  if (!self->mPrev->mIsFixed) {
    subtract(self->mPrev->mForce, force);
  }
}

// 0x806f2074
void fn_1_1E1CC0(ChainLink* self) {
  EGG::Vector3f previousPosition = self->mPrev->mPosition;
  EGG::Vector3f previousSpeed = self->mPrev->mSpeed;
  EGG::Vector3f direction = VEC3_sub(previousPosition, self->mPosition);
  f32 distance = direction.normalise();
  EGG::Vector3f relativeSpeed = VEC3_sub(previousSpeed, self->mSpeed);
  f32 stiffness = lbl_1_data_14BE0;
  f32 excess = distance - self->mPrev->mLength;
  if (!(distance < self->mPrev->mLength)) {
    EGG::Vector3f spring = Vec3_fromScale(direction, stiffness * excess);
    EGG::Vector3f damper = Vec3_fromScale(direction, -lbl_1_bss_4BDC * relativeSpeed.dot(direction));
    EGG::Vector3f force = Vec3_add(spring, damper);
    if (!self->mIsFixed) {
      self->mForce += force;
    }
    if (!self->mPrev->mIsFixed) {
      subtract(self->mPrev->mForce, force);
    }
  }
}

// 0x806f220c
void fn_1_1E1E58(ChainLink* self) {
  EGG::Vector3f target = self->mPrev->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  if (distance > self->mPrev->mLength && !self->mIsFixed) {
    self->mForce += Vec3_scale(direction, lbl_1_bss_4BE0);
  }
}

// 0x806f22c8
void fn_1_1E1F14(ChainLink* self) {
  EGG::Vector3f target = self->mNext->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  if (distance > self->mLength && !self->mIsFixed) {
    self->mForce += Vec3_scale(direction, lbl_1_bss_4BE0);
  }
}

// 0x806f2380
void fn_1_1E1FCC(ChainLink* self) {
  if (self->mPrev) {
    EGG::Vector3f target = self->mPrev->mPosition;
    EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
    f32 distance = direction.normalise();
    f32 length = self->mPrev->mRestLength;
    if (distance >= self->mRestLength) {
      self->mPosition += Vec3_scale(direction, distance - length);
    }
  }
}

// 0x806f243c
void fn_1_1E2088(ChainLink* self, f32 scale) {
  if (!self->mPrev)
    return;
  fn_1_1E20DC(self, scale);
}

// 0x806f2450
void fn_1_1E209C(ChainLink* self, f32 scale) {
  if (!self->mPrev)
    return;
  if (!self->mNext)
    return;
  fn_1_1E20DC(self, scale);
}

// 0x806f2470
void fn_1_1E20BC(ChainLink* self, f32 scale) {
  if (!self->mPrev)
    return;
  if (!self->mNext)
    return;
  fn_1_1E237C(self, scale);
}

// 0x806f2490
void fn_1_1E20DC(ChainLink* self, f32 scale) {
  EGG::Vector3f target = self->mPrev->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  f32 length = self->mPrev->mLength * scale;
  if (distance > length) {
    EGG::Vector3f back = VEC3_fromNeg(direction);
    if (back.y <= nw4r::math::SinDeg(-75.0f) || self->mIsOnGround) {
      f32 excess = distance - length;
      self->mSpeed = Vec3_scale(Vec3_scale(direction, excess), lbl_1_bss_4BE8);
      self->mPosition += Vec3_scale(direction, excess);
    } else {
      EGG::Vector3f flat = back;
      if (flat.y >= 0.0f) {
        flat *= -1.0f;
      }
      flat.y = 0.0f;
      flat.normalise2();
      EGG::Vector3f axis = VEC3_fromCross(back, flat);
      axis.normalise2();
      EGG::Matrix34f rotation;
      rotation.makeIdentity();
      rotation.setAxisRotation(axis, toRadians(lbl_1_bss_4BEC));
      EGG::Vector3f rotated = rotation.multVector(back);
      rotated.normalise2();
      EGG::Vector3f position = Vec3_add(target, Vec3_scale(rotated, length));
      f32 excess = distance - length;
      EGG::Vector3f step = VEC3_sub(position, self->mPosition);
      step.normalise2();
      self->mSpeed = Vec3_scale(Vec3_scale(step, excess), lbl_1_bss_4BE8);
      self->mPosition = position;
    }
  }
}

// 0x806f2730
void fn_1_1E237C(ChainLink* self, f32 scale) {
  EGG::Vector3f target = self->mPrev->mPosition;
  EGG::Vector3f direction = VEC3_sub(target, self->mPosition);
  f32 distance = direction.normalise();
  f32 length = self->mPrev->mLength * scale;
  if (distance > length) {
    EGG::Vector3f back = VEC3_fromNeg(direction);
    if (back.y >= nw4r::math::SinDeg(-30.0f)) {
      self->mPosition += Vec3_scale(direction, distance - length);
    } else {
      EGG::Vector3f flat = back;
      if (flat.y >= 0.0f) {
        flat *= -1.0f;
      }
      flat.y = 0.0f;
      flat.normalise2();
      EGG::Vector3f axis = VEC3_fromCross(back, flat);
      axis.normalise2();
      EGG::Matrix34f rotation;
      rotation.makeIdentity();
      rotation.setAxisRotation(axis, toRadians(lbl_1_data_14BF0));
      EGG::Vector3f rotated = rotation.multVector(back);
      rotated.normalise2();
      EGG::Vector3f position = Vec3_add(target, Vec3_scale(rotated, length));
      EGG::Vector3f step = VEC3_sub(position, self->mPosition);
      step.normalise2();
      self->mPosition = position;
    }
  }
}

// 0x806f2944
void fn_1_1E2590(ChainLink* self) {
  fn_1_1E1B60(self);
  fn_1_1E1A04(self);
}

// 0x806f2978
void fn_1_1E25C4(ChainLink* self) {
  self->mSpeed += VEC3_sub(self->mForce, self->mGravity);
  self->mSpeed *= lbl_1_data_14BE8;
  self->mPosition += self->mSpeed;
  self->mForce.setZero();
}

static inline bool checkSphere(const EGG::Vector3f& center, f32 radius, Field::ColInfo* colInfo, u32* typeMask) {
  return Field::CourseModel::spInstance->checkSphereFullPush(center, VEC_INFINITY, CHAIN_COLLISION_MASK, colInfo,
                                                             typeMask, radius, 0);
}

static inline bool hasCollisionType(const u32& typeMask, u32 type) { return (typeMask & type) != 0; }

static inline bool findAnyCollisionEntry(u32* typeMask) {
  return hasCollisionType(*typeMask, 0xFFFFFFFF) ? Field::findClosestCollisionEntry(typeMask, 0xFFFFFFFF) : false;
}

// 0x806f2a38
void fn_1_1E2684(ChainLink* self) {
  self->mIsOnGround = false;
  EGG::Vector3f up = RKSystem_ey;
  Field::ColInfo colInfo;
  u32 typeMask = 0;
  if (checkSphere(Vec3_add(Vec3_add(self->mPosition, Vec3_scale(self->mNormal, lbl_1_data_14BD8)),
                           Vec3_scale(RKSystem_ey, self->mHeight)),
                  lbl_1_data_14BD8, &colInfo, &typeMask)) {
    self->mIsOnGround = true;
    EGG::Vector3f offset = colInfo.tangentOff;
    const nw4r::math::VEC3* source = &offset;
    EGG::Vector3f direction = *(const EGG::Vector3f*)source;
    if (!direction.isSmall()) {
      direction.normalise2();
    }
    if (__fabsf(direction.y) > 0.7f) {
      self->mPosition.y += colInfo.tangentOff.y;
    } else {
      self->mPosition += colInfo.tangentOff;
    }
    if (isNonNegative(colInfo.floorDist)) {
      up = colInfo.floorNrm;
    }
    EGG::Vector3f normalSpeed = Vec3_fromScale(self->mNormal, self->mSpeed.dot(self->mNormal));
    EGG::Vector3f tangentSpeed = VEC3_sub(self->mSpeed, normalSpeed);
    self->mSpeed = Vec3_add(Vec3_scale(normalSpeed, lbl_1_data_14BDC), Vec3_scale(tangentSpeed, lbl_1_bss_4BD8));
    self->mForce = self->mGravity;
    EGG::Vector3f friction = VEC3_fromNeg(tangentSpeed);
    friction.normalise2();
    self->mForce += Vec3_scale(friction, lbl_1_bss_4BE4);
    if (hasCollisionType(typeMask, CHAIN_COLLISION_MASK)) {
      findAnyCollisionEntry(&typeMask);
      self->mShade = (Field::closestCollisionEntry->attribute >> 8) & 7;
    }
  }
  self->mNormal = fn_1_1E29F8(self->mNormal, up, 0.1f);
}

// 0x806f2dac
EGG::Vector3f fn_1_1E29F8(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 t) {
  EGG::Vector3f delta = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(delta, t);
  const EGG::Vector3f& result = Vec3_add(from, offset);
  return result;
}

// 0x806f2e34, constructor for links of one length
HanachanChain* fn_1_1E2A80(HanachanChain* self, u8 count, f32 linkLength) {
  self->mCount = count;
  self->mLinkLength = linkLength;
  self->mLength = linkLength * (count - 1);
  nw4r::ut::List_Init(&self->mList, 0);
  self->mLinks = new ChainLink*[self->mCount];
  self->mPoints = new EGG::Vector3f[self->mCount];
  for (int i = 0; i < self->mCount; i++) {
    self->mLinks[i] = new ChainLink(self->mLinkLength);
    nw4r::ut::List_Append(&self->mList, self->mLinks[i]);
  }
  return self;
}
}

// 0x806f2fe8
HanachanChain::HanachanChain(u8 count, const f32* lengths) {
  mCount = count;
  mLinkLength = 0.0f;
  mLength = 0.0f;
  mLengths = new f32[count];
  mTotalLength = 0.0f;
  for (int i = 0; i < mCount - 1; i++) {
    mLengths[i] = *lengths++;
    mTotalLength += mLengths[i];
  }
  mLengths[mCount - 1] = 0.0f;
  nw4r::ut::List_Init(&mList, 0);
  mLinks = new ChainLink*[mCount];
  mPoints = new EGG::Vector3f[mCount];
  for (int i = 0; i < mCount; i++) {
    mLinks[i] = new ChainLink(mLengths[i]);
    nw4r::ut::List_Append(&mList, mLinks[i]);
  }
}

// 0x806f31f4
HanachanChain::~HanachanChain() {
  for (int i = 0; i < mCount; i++) {
    nw4r::ut::List_Remove(&mList, mLinks[i]);
  }
}

extern "C" {
// 0x806f3284
void fn_1_1E2ED0(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    self->mLinks[i]->reset();
    self->mPoints[i].setZero();
  }
  self->mIsStretched = false;
  self->mDirection.set(0.0f, 0.0f, 1.0f);
  self->mExcess = 0.0f;
}

// 0x806f3370
void fn_1_1E2FBC(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    self->mLinks[i]->reset();
    self->mPoints[i].setZero();
  }
  self->mSphereCenter.setZero();
  self->mSphereRadius = 0.0f;
}

// 0x806f3450
void fn_1_1E309C(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    self->mLinks[i]->mLastPosition = self->mLinks[i]->mPosition;
  }
  if (!self->mIsElastic) {
    for (int pass = 0; pass < 5; pass++) {
      fn_1_1E3934(self);
      fn_1_1E3B78(self);
    }
    fn_1_1E3700(self);
    if (fn_1_1E3C78(self)) {
      fn_1_1E3DAC(self);
    }
  } else {
    fn_1_1E3700(self);
    fn_1_1E39C4(self);
    f32 squaredDistance = getSquaredDistance(self->mLinks[0]->mPosition, self->mLinks[1]->mPosition);
    f32 limit = 20.0f + self->mLinkLength;
    if (squaredDistance > limit * limit) {
      fn_1_1E3DAC(self);
    }
    fn_1_1E39C4(self);
    fn_1_1E3C78(self);
  }
  fn_1_1E3FD0(self);
}

// 0x806f3ab4
void fn_1_1E3700(HanachanChain* self) {
  EGG::Vector3f direction = VEC3_sub(self->mLinks[0]->mPosition, self->mLinks[self->mCount - 1]->mPosition);
  if (!self->mIsElastic) {
    direction.normalise2();
    for (int i = 0; i < self->mCount; i++) {
      EGG::Vector3f step = Vec3_scale(direction, self->mLinkLength + 50.0f / (self->mCount - 1));
      EGG::Vector3f offset = Vec3_scale(step, self->mCount - 1 - i);
      EGG::Vector3f point = Vec3_add(self->mLinks[self->mCount - 1]->mPosition, offset);
      self->mPoints[i] = point;
    }
  } else {
    f32 length = direction.normalise() / (self->mCount - 1);
    for (int i = 0; i < self->mCount; i++) {
      EGG::Vector3f step = Vec3_scale(direction, length);
      EGG::Vector3f offset = Vec3_scale(step, self->mCount - 1 - i);
      EGG::Vector3f point = Vec3_add(self->mLinks[self->mCount - 1]->mPosition, offset);
      self->mPoints[i] = point;
    }
  }
}

// 0x806f3ce8
void fn_1_1E3934(HanachanChain* self) {
  for (int i = 1; i < self->mCount - 1; i++) {
    fn_1_1E0F88(self->mLinks[i]);
  }
  for (int i = self->mCount - 2; i > -1; i--) {
    fn_1_1E1048(self->mLinks[i]);
  }
}

// 0x806f3d78
void fn_1_1E39C4(HanachanChain* self) {
  for (int i = 1; i < self->mCount - 1; i++) {
    fn_1_1E1108(self->mLinks[i]);
  }
  for (int i = self->mCount - 2; i > 0; i--) {
    fn_1_1E11B4(self->mLinks[i], 1.0f);
  }
}

// 0x806f3f2c
void fn_1_1E3B78(HanachanChain* self) {
  for (int i = 1; i < self->mCount; i++) {
    fn_1_1E25C4(self->mLinks[i]);
  }
}

// 0x806f402c
bool fn_1_1E3C78(HanachanChain* self) {
  if (!fn_1_1E4558(self)) {
    self->mIsStretched = false;
    return false;
  }
  self->mIsStretched = true;
  return true;
}

// 0x806f40f8
bool fn_1_1E3D44(HanachanChain* self) {
  f32 squaredDistance = getSquaredDistance(self->mLinks[0]->mPosition, self->mLinks[1]->mPosition);
  f32 limit = 20.0f + self->mLinkLength;
  return squaredDistance > limit * limit;
}

// 0x806f4160
void fn_1_1E3DAC(HanachanChain* self) {
  if (!self->mIsElastic) {
    for (int i = 1; i < self->mCount - 1; i++) {
      self->mLinks[i]->addSpeed(
          Vec3_scale(VEC3_sub(self->mPoints[i], self->mLinks[i]->mPosition), lbl_1_data_14BFC));
      self->mLinks[i]->move();
    }
    fn_1_1E4558(self);
  } else {
    for (int i = 1; i < self->mCount - 1; i++) {
      self->mLinks[i]->mPosition = Vec3_add(Vec3_scale(self->mPoints[i], 1.0f - lbl_1_data_14C00),
                                            Vec3_scale(self->mLinks[i]->mPosition, lbl_1_data_14C00));
    }
  }
}

// 0x806f4384
void fn_1_1E3FD0(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E1338(self->mLinks[i]);
  }
}

// 0x806f43e8
void fn_1_1E4034(HanachanChain* self, u16 idx, const EGG::Vector3f& position) {
  self->getLink(idx)->mPosition = position;
}

// 0x806f442c
void fn_1_1E4078(HanachanChain* self, u16 idx, const EGG::Vector3f& position) {
  EGG::Vector3f end = ((ChainLink*)nw4r::ut::List_GetPrev(&self->mList, nullptr))->mPosition;
  EGG::Vector3f direction = VEC3_sub(position, end);
  if (direction.normalise() > self->mLength) {
    self->getLink(idx)->mPosition = Vec3_add(end, Vec3_scale(direction, self->mLength));
  } else {
    self->getLink(idx)->mPosition = position;
  }
}

// 0x806f451c
void fn_1_1E4168(HanachanChain* self, u16 idx, const EGG::Vector3f& speed) { self->getLink(idx)->mSpeed = speed; }

// 0x806f4560
void fn_1_1E41AC(HanachanChain* self, u16 idx, const EGG::Vector3f& speed) {
  self->getLink(idx)->mExtraSpeed = speed;
}

// 0x806f45a4
void fn_1_1E41F0(HanachanChain* self, u16 idx, const EGG::Vector3f& force) { self->getLink(idx)->mForce += force; }

// 0x806f4600
void fn_1_1E424C(HanachanChain* self, u16 idx, f32 length) { self->getLink(idx)->mLength = length; }

// 0x806f4630
void fn_1_1E427C(HanachanChain* self, const EGG::Vector3f& gravity) {
  for (int i = 0; i < self->mCount; i++) {
    self->getLink(i)->mGravity = gravity;
  }
}

// 0x806f46a8
void fn_1_1E42F4(HanachanChain* self, u16 idx, const EGG::Vector3f& gravity) {
  self->getLink(idx)->mGravity = gravity;
}

// 0x806f46ec
void fn_1_1E4338(HanachanChain* self, u16 idx, f32 height) { self->getLink(idx)->mHeight = height; }

// 0x806f471c
void fn_1_1E4368(HanachanChain* self, f32 height) {
  for (int i = 0; i < self->mCount; i++) {
    self->getLink((u8)i)->mHeight = height;
  }
}

// 0x806f4780
void fn_1_1E43CC(HanachanChain* self, u16 idx, bool isFixed) { self->getLink(idx)->mIsFixed = isFixed; }

// 0x806f47b0
const EGG::Vector3f& fn_1_1E43FC(HanachanChain* self, u16 idx) { return self->getLink(idx)->mPosition; }

// 0x806f47d4
const EGG::Vector3f& fn_1_1E4420(HanachanChain* self, u16 idx) { return self->getLink(idx)->mSpeed; }

// 0x806f47f8
const EGG::Vector3f& fn_1_1E4444(HanachanChain* self, u16 idx) { return self->getLink(idx)->mExtraSpeed; }

// 0x806f481c
const EGG::Vector3f& fn_1_1E4468(HanachanChain* self, u16 idx) { return self->getLink(idx)->mNormal; }

// 0x806f4840
bool fn_1_1E448C(HanachanChain* self, u16 idx) { return self->getLink(idx)->mIsOnGround; }

// 0x806f4864
u32 fn_1_1E44B0(HanachanChain* self, u16 idx) { return self->getLink(idx)->mShade; }

// 0x806f4888
f32 fn_1_1E44D4(HanachanChain* self, u16 idx) { return self->getLink(idx)->mGravity.y; }

// 0x806f48ac
const EGG::Vector3f& fn_1_1E44F8(HanachanChain* self, u16 idx) { return self->getLink(idx)->mGravity; }

// 0x806f48d0
bool fn_1_1E451C(const HanachanChain* self, f32& excess, EGG::Vector3f& direction) {
  excess = self->mExcess;
  direction = self->mDirection;
  return excess > 0.0f;
}

// 0x806f490c
bool fn_1_1E4558(HanachanChain* self) {
  self->mDirection = VEC3_sub(self->mLinks[0]->mPosition, self->mLinks[self->mCount - 1]->mPosition);
  self->mExcess = self->mDirection.normalise() - self->mLength;
  if (self->mExcess > 0.0f) {
    self->mIsStretched = true;
    return true;
  }
  self->mIsStretched = false;
  return false;
}

// 0x806f49b4
void fn_1_1E4600() {}

// 0x806f49b8
void fn_1_1E4604() {}

// 0x806f49bc
void fn_1_1E4608(HanachanChain* self) {
  for (int pass = 0; pass < 2; pass++) {
    fn_1_1E5320(self);
    fn_1_1E573C(self);
    if (pass == 1) {
      if (fn_1_1E583C(self)) {
        fn_1_1E591C(self, lbl_1_data_14C04);
      }
    }
  }
  fn_1_1E5DE0(self);
  fn_1_1E5D7C(self);
}

// 0x806f4de8
void fn_1_1E4A34(HanachanChain* self) {
  for (int pass = 0; pass < 2; pass++) {
    fn_1_1E5320(self);
    fn_1_1E573C(self);
  }
  if (fn_1_1E583C(self)) {
    fn_1_1E591C(self, lbl_1_data_14C04);
  }
  fn_1_1E5004(self);
  fn_1_1E591C(self, lbl_1_data_14C04);
}

// 0x806f5290
void fn_1_1E4EDC(HanachanChain* self) { fn_1_1E591C(self, lbl_1_data_14C04); }

// 0x806f531c
void fn_1_1E4F68(const HanachanChain* self, const EGG::Vector3f& position) {
  for (int i = 0; i < self->mCount; i++) {
    if (i != 0 && i != 4) {
      fn_1_1E14C4(self->mLinks[i], position);
    }
  }
}

// 0x806f53b8
void fn_1_1E5004(HanachanChain* self) {
  for (int i = 1; i < self->mCount; i++) {
    fn_1_1E15E4(self->mLinks[i]);
  }
}

// 0x806f5440
void fn_1_1E508C(HanachanChain* self) {
  for (int pass = 0; pass < 2; pass++) {
    fn_1_1E573C(self);
    if (pass == 1) {
      if (fn_1_1E583C(self)) {
        fn_1_1E599C(self, lbl_1_data_14C04);
      }
    }
  }
  fn_1_1E5DE0(self);
  fn_1_1E5D7C(self);
}

// 0x806f562c
void fn_1_1E5278(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E1644(self->mLinks[i]);
  }
}

// 0x806f56d4
void fn_1_1E5320(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E16A0(self->mLinks[i]);
  }
}

// 0x806f5900
void fn_1_1E554C(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E18A4(self->mLinks[i]);
  }
}

// 0x806f5a8c
void fn_1_1E56D8(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E1FCC(self->mLinks[i]);
  }
}

// 0x806f5af0
void fn_1_1E573C(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E25C4(self->mLinks[i]);
  }
}

// 0x806f5bf0
bool fn_1_1E583C(HanachanChain* self) {
  bool isStretched = false;
  for (int i = 0; i < self->mCount - 1; i++) {
    f32 squaredDistance = getSquaredDistance(self->mLinks[i]->mPosition, self->mLinks[i + 1]->mPosition);
    f32 squaredLimit = (lbl_1_data_14C04 * self->mLinks[i]->mLength) * (lbl_1_data_14C04 * self->mLinks[i]->mLength);
    if (squaredDistance - squaredLimit > 0.0f) {
      isStretched = true;
      break;
    }
  }
  return isStretched;
}

// 0x806f5c90
bool fn_1_1E58DC(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    if (self->mLinks[i]->mWasPushed) {
      return true;
    }
  }
  return false;
}

// 0x806f5cd0
void fn_1_1E591C(HanachanChain* self, f32 scale) {
  for (int i = 0; i < self->mCount; i++) {
    if (self->mLinks[i]->mPrev) {
      fn_1_1E20DC(self->mLinks[i], scale);
    }
  }
}

// 0x806f5d50
void fn_1_1E599C(const HanachanChain* self, f32 scale) {
  if (fn_1_1E5C90(self)) {
    for (int i = 0; i < self->mCount; i++) {
      fn_1_1E209C(self->mLinks[i], scale);
    }
    return;
  }
  for (int pass = 0; pass < 5; pass++) {
    for (int i = self->mCount - 2; i >= 1; i--) {
      fn_1_1E11B4(self->mLinks[i], scale);
    }
    if (fn_1_1E5D10(self)) {
      break;
    }
    for (int i = 1; i < self->mCount - 1; i++) {
      fn_1_1E20BC(self->mLinks[i], scale);
    }
    if (fn_1_1E5C90(self)) {
      break;
    }
  }
}

// 0x806f6044
bool fn_1_1E5C90(const HanachanChain* self) {
  f32 squaredDistance =
      getSquaredDistance(self->mLinks[self->mCount - 2]->mPosition, self->mLinks[self->mCount - 1]->mPosition);
  f32 squaredLimit = (lbl_1_data_14C04 * self->mLinks[self->mCount - 2]->mLength) *
                     (lbl_1_data_14C04 * self->mLinks[self->mCount - 2]->mLength);
  return squaredDistance <= squaredLimit;
}

// 0x806f60c4
bool fn_1_1E5D10(const HanachanChain* self) {
  f32 squaredDistance = getSquaredDistance(self->mLinks[0]->mPosition, self->mLinks[1]->mPosition);
  f32 squaredLimit =
      (self->mLinks[0]->mLength * lbl_1_data_14C04) * (self->mLinks[0]->mLength * lbl_1_data_14C04);
  return squaredDistance <= squaredLimit;
}

// 0x806f6130
void fn_1_1E5D7C(HanachanChain* self) {
  for (int i = 0; i < self->mCount; i++) {
    fn_1_1E2684(self->mLinks[i]);
  }
}

// 0x806f6194
void fn_1_1E5DE0(HanachanChain* self) {
  if (0.0f == self->mSphereRadius)
    return;
  for (int i = 0; i < self->mCount; i++) {
    EGG::Vector3f direction = VEC3_sub(self->mLinks[i]->mPosition, self->mSphereCenter);
    f32 depth = self->mSphereRadius - direction.normalise();
    if (depth > 0.0f) {
      self->mLinks[i]->mPosition += Vec3_scale(direction, depth);
      self->mLinks[i]->mSpeed += Vec3_scale(Vec3_scale(direction, depth), lbl_1_bss_4BE8);
    }
  }
}
}
