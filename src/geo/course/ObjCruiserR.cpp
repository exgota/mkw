#define EGG_VECTOR3F_DESTRUCTOR
#include "field/KCollision.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "field/MatrixUtil.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectList.hpp"
#include "model/AnmDirector.hpp"

/// The cruise ship that sails around the course. It floats: gravity, the water and its own engine move it.
class ObjCruiserR : public ObjectCollidable, public EffectList {
public:
  explicit ObjCruiserR(const System::MapdataGeoObj& gobj);
  ~ObjCruiserR() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  virtual bool vfEc() { return true; }
  void loadAnimations() override {
    const char* names[] = {"cruiser"};
    AnmType types[] = {ANM_TYPE_CHR};
    u8 blends[] = {false};
    linkAnimations(names, types, 1, blends);
  }

private:
  const EGG::Vector3f& getPos() const { return mPosition; }
  EGG::Vector3f getRailPosition() NEVER_INLINE;
  /// Height of the water surface, which goes up and down.
  f32 getWaterHeight();
  void move();
  void setState(u32 state);

  static u16 sCount;

  // 0xb0: EffectList
  u16 mIndex;               // 0xb8
  f32 mPitch;               // 0xbc
  f32 mRoll;                // 0xc0
  EGG::Vector3f mVelocity;  // 0xc4
  EGG::Vector3f mDirection; // 0xd0
  f32 mSpeed;               // 0xdc
  u32 mState;               // 0xe0
  u32 mStep;                // 0xe4
  u32 mStateFrame;          // 0xe8
};
static_assert(sizeof(ObjCruiserR) == 0xec);

#include "field/VectorDivide.hpp"
#include "field/VectorUtil.hpp"

using namespace Field;

extern "C" const EGG::Vector3f lbl_802A4100; // zero
extern EGG::Vector3f RKSystem_ey;

static f32 sDirectionRate = 0.1f;
static f32 sPositionRate = 0.99f;
static f32 sPitchRate = 0.7f;
static f32 sPitchPerSpeed = 0.15f;
static f32 sMaxPitch = 3.14f;
static f32 sRollRate = 0.01f;
static f32 sRollPerTurn = 25.0f;
static f32 sMaxRoll = 0.4f;
static f32 sWaveSpeed = 2.0f; // degrees per frame
static f32 sWaveHeight = 50.0f;
static f32 sGravity = 40.0f;
static f32 sBuoyancy = 40.0f;
static f32 sAirDrag = 0.05f;
static f32 sWaterDrag = 0.3f;
static f32 sVelocityRate = 0.1f;
static f32 sSpeedRate = 0.01f;
s16 sCruiserRUnused[4] = {0x7fff, 0, 0, 0};

u16 ObjCruiserR::sCount;
static EGG::Vector3f sBottom(0.0f, -100.0f, 0.0f);
inline EGG::Vector3f::~Vector3f() {}

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Mathf::sqrt(v.squaredLength()); }
static inline f32 sinDeg(f32 degrees) { return nw4r::math::SinFIdx(0.7111111f * degrees); }
static inline f32 approach(f32 from, f32 to, f32 t) { return from + t * (to - from); }
static inline f32 clamp(f32 x, f32 min, f32 max) { return x > max ? max : x < min ? min : x; }

ObjCruiserR::ObjCruiserR(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83N\x83\x8b\x81[\x83U\x81[R"), EffectList(1) { // "cruiser R"
  mIndex = sCount;
  if (System::RaceConfig::spInstance->mRaceScenario.getHudCount() <= 1) {
    create(0, "rk_cruiserSail", true);
  }
  sCount++;
}

ObjCruiserR::~ObjCruiserR() { sCount--; }

void ObjCruiserR::onStart() {
  setVisible(true);
  mRail->init(0, 0.0f);
  mRail->enablePerPointVelocities();

  EGG::Matrix34f basis;
  EGG::Matrix34f mtx;
  mDirection = mRail->getCurTangentDir();
  EGG::Vector3f side = VEC3_fromCross(RKSystem_ey, mDirection);
  side.normalise2();
  EGG::Vector3f up = VEC3_fromCross(mDirection, side);
  mPitch = 0.0f;
  mRoll = 0.0f;
  mSpeed = 0.0f;
  mVelocity = lbl_802A4100;
  Object::setPosition(mRail->getCurPos());

  setColumn(basis, 3, lbl_802A4100);
  setColumn(basis, 0, side);
  setColumn(basis, 1, up);
  setColumn(basis, 2, mDirection);
  mtx.makeIdentity();
  basis.multiplyTo(mtx, mtx);
  setTransform(mtx);

  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  setClipInfo(0, getClipInfo());
  setState(0);
}

EGG::Vector3f ObjCruiserR::getRailPosition() { return mRail->getCurPos(); }

f32 ObjCruiserR::getWaterHeight() {
  u32 offset = mIndex * 90;
  f32 wave = sWaveHeight * sinDeg(sWaveSpeed * (offset + System::RaceManager::spInstance->timer));
  return wave + getRailPosition().y;
}

void ObjCruiserR::move() {
  EGG::Vector3f bottom = Vec3_add(mPosition, sBottom);
  f32 depth; // 0 above the water, 1 under it
  if (getWaterHeight() < bottom.y) {
    depth = 0.0f;
  } else if (getWaterHeight() < mPosition.y) {
    depth = (getWaterHeight() - bottom.y) / -sBottom.y;
  } else {
    depth = 1.0f;
  }

  EGG::Vector3f gravity = Vec3_scale(VEC3_fromNeg(RKSystem_ey), sGravity);
  EGG::Vector3f buoyancy = Vec3_scale(RKSystem_ey, approach(0.0f, sBuoyancy, depth));
  EGG::Vector3f waterDrag = Vec3_scale(VEC3_fromNeg(mVelocity), approach(0.0f, sWaterDrag, depth));
  EGG::Vector3f airDrag = Vec3_scale(VEC3_fromNeg(mVelocity), approach(sAirDrag, 0.0f, depth));
  if (bottom.y < getWaterHeight()) {
    mSpeed = mRail->getSpeedPerFrame();
  } else {
    mSpeed = approach(mSpeed, 0.0f, sSpeedRate);
  }
  EGG::Vector3f force = Vec3_add(Vec3_add(Vec3_add(gravity, buoyancy), waterDrag), airDrag);
  EGG::Vector3f velocity = Vec3_add(Vec3_scale(getColumn(getTransform(), 2), mSpeed), force);
  mVelocity = interpolate(EGG::Vector3f(mVelocity), EGG::Vector3f(velocity), sVelocityRate);

  EGG::Vector3f direction(mRail->getCurPos().x - mPosition.x, 0.0f, mRail->getCurPos().z - mPosition.z);
  if (direction.isSmall()) {
    direction = mRail->getCurTangentDir();
  }
  direction.normalise2();
  mDirection =
      interpolate(EGG::Vector3f(mDirection), EGG::Vector3f(direction), approach(0.0f, sDirectionRate, depth));
  direction.normalise2();
  mDirection.normalise2();
  EGG::Vector3f side = VEC3_fromCross(RKSystem_ey, mDirection);
  side.normalise2();
  EGG::Vector3f up = VEC3_fromCross(mDirection, side);

  if (bottom.y < getWaterHeight()) {
    EGG::Vector3f oldSide = VEC3_fromCross(RKSystem_ey, getColumn(getTransform(), 2));
    if (!oldSide.isSmall()) {
      oldSide.normalise2();
      f32 turn = oldSide.dot(mDirection);
      mRoll = approach(mRoll, -sRollPerTurn * turn, sRollRate);
      mRoll = clamp(mRoll, -sMaxRoll, sMaxRoll);
    }
    EGG::Vector3f flatVelocity(mVelocity.x, 0.0f, mVelocity.z);
    mPitch = approach(mPitch, -sPitchPerSpeed * (0.01f * getLength(flatVelocity)), sPitchRate);
    mPitch = clamp(mPitch, -sMaxPitch, sMaxPitch);
  }

  EGG::Matrix34f rollMtx;
  rollMtx.makeR(EGG::Vector3f(0.0f, 0.0f, mRoll));
  EGG::Matrix34f pitchMtx;
  pitchMtx.makeR(EGG::Vector3f(mPitch, 0.0f, 0.0f));
  Object::setPosition(interpolate(EGG::Vector3f(mPosition), Vec3_add(mPosition, mVelocity), sPositionRate));

  EGG::Matrix34f tilt;
  tilt.makeIdentity();
  rollMtx.multiplyTo(tilt, tilt);
  pitchMtx.multiplyTo(tilt, tilt);
  EGG::Matrix34f basis;
  setColumn(basis, 3, lbl_802A4100);
  setColumn(basis, 0, side);
  setColumn(basis, 1, up);
  setColumn(basis, 2, mDirection);
  EGG::Matrix34f mtx;
  mtx.makeIdentity();
  tilt.multiplyTo(mtx, mtx);
  basis.multiplyTo(mtx, mtx);
  setTransform(mtx);
}

void ObjCruiserR::update() {
  mRail->calc();
  while (true) {
    if (mState != 0) {
      break;
    }
    if (mStep == 0) {
      start(0);
      EffectList::setScale(0, getScale());
      mStep = 1;
    } else if (mStep == 1) {
      move();
      EffectList::setPosition(0, getPos());
      EffectList::setRotation(0, getTransform());
      calc(0);
      break;
    }
  }
}

void ObjCruiserR::setState(u32 state) {
  mState = state;
  mStep = 0;
  mStateFrame = 0;
}
