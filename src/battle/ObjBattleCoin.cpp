#define EGG_VECTOR3F_DESTRUCTOR
// MWCC emits strings from inline functions in reverse definition order.
// The checks use shared strings, but this unit retains its own diagnostics.
inline void retainResourceDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h\0\0\0\0"; // includes the final word of padding
  const char* const domainError = "FSqrt: Input is out of the domain.";
}

#include <nw4r/g3d/g3d_checks.hpp>

namespace nw4r {
namespace g3d {
struct ResMatData;

// Keep the function name after the material's format string and file name.
template <> struct FunctionName<ThisFile, ResMatData> {
  static const char* ref() { return "ref"; }
};
} // namespace g3d
} // namespace nw4r

#include "model/MaterialAccess.hpp"
#include "battle/ObjBattleCoin.hpp"

#include <math.h>
#include <nw4r/math/mathArithmetic.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxBump.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <stdio.h>

#include "battle/CoinManager.hpp"
#include "camera/CameraManager.hpp"
#include "effect/Items.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "field/VectorUtil.hpp"

#include "field/VectorDivide.hpp" // its constants come after those of VectorUtil.hpp
#include "geo/obj/ObjectUtil.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/ShadowModelDirector.hpp"
#include "sound/ObjectActor.hpp"
#include "system/KPadController.hpp"
#include "system/RaceManager.hpp"
#include "ui/ctrl/CtrlRace/RaceAccess.hpp"

using namespace Field;

extern "C" {
int strcmp(const char*, const char*);
extern const EGG::Vector3f lbl_802A4148; // ez
void fn_1_1FC9F4(Audio::ObjectActor* actor, const Kart::KartObjectProxy* kart);
void fn_1_19B158(Effects::Player* player);
s32 KartObjectProxy_getScreenIdx(const Kart::KartObjectProxy* kart); // the screen that follows it, negative if there is none
s32 EffectPlayer_getCourseId(const System::RaceConfig* config); // the course
void __as__Q23EGG8Vector3fFRCQ23EGG8Vector3f(EGG::Vector3f& to, const EGG::Vector3f& from); // Vector3f::operator=
void GXBeginDisplayList(void* list, u32 size);
u32 GXEndDisplayList();
void GXCallDisplayList(void* list, u32 size);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, int type);
void GXInitTexObjWrapMode(GXTexObj* texture, int s, int t);
}

typedef System::RaceConfig::Settings Settings;

static f32 sSpinSpeed = 0.07f;
static f32 sStillSpeed = 2.0f;
static f32 sMaxSpeed = 200.0f;
static f32 sSmoothing = 0.99f;
static f32 sPushRate = 1.0f;
static f32 sRadius = 150.0f;
static f32 sRaisedOffset = 50.0f;
static f32 sWallSpeedRate = 0.7f;
static f32 sFloorSpeedRate = 0.7f;
static f32 sOffroadSpeedRate = 0.4f;
static f32 sAirDrag = 0.01f;
static f32 sWaterDrag = 0.15f;
static u32 sBlinkBit = 30;
static f32 sBounceSpeed = 10.0f;
static f32 sShadowScale = 1.0f;
static f32 sShadowScaleY = 4.0f;
static f32 sCatchUpRate = 0.5f;
u32 sUnusedFrames = 30;
static f32 sAppearTurn = 94.24778f;
static f32 sAppearSpinSpeed = 1.5f;
static u32 sAppearFrames = 150;
static f32 sFallHeight = 10000.0f;
static f32 sReleaseSpeed = 80.0f;
static f32 sReleaseAngle = 0.8f;
static u32 sReleaseFrames = 30;
static f32 sReleaseHeight = 100.0f;
static u32 sStillFrames = 2;
static f32 sGroundRadius = 1000.0f;
static u32 sRetireFrames = 180;
static f32 sApproachSpinSpeed = 0.52f;
static f32 sMinApproachHeight = 400.0f;
static f32 sApproachHeight = 50.0f;
static f32 sApproachVelocityRate = 0.95f;
static f32 sApproachPositionRate = 0.95f;
static u32 sApproachFrames = 45;
static u32 sShrinkFrames = 7;
static f32 sApproachScale = 0.42f;
static u32 sHoldFrames = 5;
u32 sUnusedFrames2 = 150;
u32 sUnusedFrames3 = 300;
u32 sUnusedFrames4 = 30;
static u8 sReflectionAlpha = 50;
static bool sHasReflection = true;
static bool sHasShadow = true;
static f32 sClipDistances[] = {30000.0f, 20000.0f, 20000.0f, 20000.0f};
static f32 sShadowClipDistances[] = {8000.0f, 4000.0f, 4000.0f, 4000.0f};
u8 sUnusedAlpha = 0xff;

static EGG::Matrix34f sTextureMtx;
static EGG::Matrix34f sReflectionMtx;
static EGG::Matrix34f sReflectionRotation;
static u8 sCoinCount;
static EGG::Vector3f sScale(1.6f, 1.6f, 1.6f);
static EGG::Vector3f sMissionScale(1.4f, 1.4f, 1.4f);
static EGG::Vector3f sAppearScale(0.01f, 0.01f, 0.01f);
static EGG::Vector3f sGravity(0.0f, -3.4f, 0.0f);
static f32 sHeightOffset = 0.0f;
static u32 sSpinCount;
static EGG::Matrix34f* sSpinMatrices;
static u32 sApproachSpinStep = sApproachSpinSpeed / sSpinSpeed;

static u8 sDisplayList[0x80] ALIGN(32);
static u32 sDisplayListSize;

// A coin is a flat box: front, back, and two crossed strips for the rim.
static const f32 sVertexPositions[][3] ALIGN(32) = {
    {-75.0f, -75.0f, 7.803255f}, {-75.0f, 75.0f, 7.803255f}, {75.0f, 75.0f, 7.803255f},
    {75.0f, -75.0f, 7.803255f}, {-75.0f, -75.0f, -7.803255f}, {75.0f, -75.0f, -7.803255f},
    {75.0f, 75.0f, -7.803255f}, {-75.0f, 75.0f, -7.803255f}, {70.41669f, 0.0f, 7.640758f},
    {-70.41669f, 0.0f, 7.640758f}, {-70.41669f, 0.0f, -7.640758f}, {70.41669f, 0.0f, -7.640758f},
    {0.0f, -70.83333f, 7.640758f}, {0.0f, -70.83333f, -7.640758f}, {0.0f, 70.83333f, -7.640758f},
    {0.0f, 70.83333f, 7.640758f},
    // Not used
    {-75.0f, -75.0f, 0.0f}, {-75.0f, 75.0f, 0.0f}, {75.0f, 75.0f, 0.0f}, {75.0f, -75.0f, 0.0f},
};
static const f32 sVertexNormals[][3] ALIGN(32) = {
    {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f},
};
static const f32 sVertexTexCoords[][2] ALIGN(32) = {
    {-0.890014f, 0.945007f}, {-0.890014f, 0.054993f}, {0.890014f, 0.054993f}, {0.890014f, 0.945007f},
    {-0.14765f, 0.682534f}, {-0.14765f, 0.317466f}, {0.14765f, 0.317466f}, {0.14765f, 0.682534f},
};

namespace {

// Values of the graphics library
enum {
  VERTEX_POSITION = 9,
  VERTEX_NORMAL = 10,
  VERTEX_TEX_COORD = 13,
  VERTEX_INDEXED_8 = 2,
  VERTEX_FLOAT = 4,
  TRIANGLE_STRIP = 0x98,
  CHANNEL_COLOR_ALPHA_0 = 4,
  CHANNEL_COLOR_ALPHA_1 = 5,
  TEX_MATRIX_0 = 30,
  TEX_MATRIX_1 = 33,
  POST_MATRIX_0 = 64,
  POST_MATRIX_IDENTITY = 125,
};

// The screen that is drawn
struct DrawnCamera {
  virtual const EGG::Matrix34f& getViewMatrix();
};
struct DrawnScreen {
  u8 _00[0x68];
  s32 mIdx;             // 0x68
  DrawnCamera* mCamera; // 0x6c
};
struct SceneDrawer {
  u8 _00[0x10];
  DrawnScreen* mScreen; // 0x10
};

} // namespace

extern "C" SceneDrawer* lbl_1_bss_4168;

static inline System::RaceConfig::Settings::GameMode getGameMode(const System::RaceConfig* config) {
  return config->mRaceScenario.mSettings.mGameMode;
}
static inline u8 getScreenCount(const System::RaceConfig* config) { return config->mRaceScenario.mHudCount; }
static inline bool isOnlineRace(const System::RaceConfig* config) {
  return Settings::GAMEMODE_PRIVATE_VS <= config->mRaceScenario.mSettings.mGameMode &&
         config->mRaceScenario.mSettings.mGameMode <= Settings::GAMEMODE_PRIVATE_BATTLE;
}
static inline Field::ObjectParameter* getObjectParameter() { return MapObjManager::spInstance->mObjFlow; }
static inline s32 getClipFar(Field::ObjectParameter* parameter, u32 objId) {
  return parameter->getParameter(objId)->data.ClipFar * 10;
}
static inline u32 roundUp(u32 size, s32 alignment) { return (alignment + size - 1) & ~(alignment - 1); }

static inline void endVertices() {}

static void addVertex(u8 position, u8 normal, u8 texCoord) {
  WGPIPE.c = position;
  WGPIPE.c = normal;
  WGPIPE.c = texCoord;
}

ObjBattleCoin::ObjBattleCoin(u8 idx)
    : ObjectCollidable("coin", lbl_802A4100, lbl_802A4148, EGG::Vector3f(1.0f, 1.0f, 1.0f),
                       (u32) "\x83\x52\x83\x43\x83\x93" /* "coin" in Japanese */),
      mIdx(idx),
      mStates(this, STATE_COUNT, ARGUMENT_COUNT, sCatchUpRate), mEffects(EFFECT_COUNT) {
  if (EffectPlayer_getCourseId(UI::getRaceConfig()) == 0x24) {
    mColInfo.createDrivableColInfo();
    mDrivable = mColInfo.getDrivableColInfo();
  } else {
    mDrivable = nullptr;
  }
  if (EffectPlayer_getCourseId(UI::getRaceConfig()) == 0x22) {
    mHeightOffset = sRaisedOffset;
  } else {
    mHeightOffset = sHeightOffset;
  }
  if (UI::isBattle(UI::getRaceConfig())) {
    __as__Q23EGG8Vector3fFRCQ23EGG8Vector3f(mBaseScale, sScale);
  } else if (getGameMode(UI::getRaceConfig()) == Settings::GAMEMODE_MISSION_TOURNAMENT) {
    __as__Q23EGG8Vector3fFRCQ23EGG8Vector3f(mBaseScale, sMissionScale);
  } else {
    __as__Q23EGG8Vector3fFRCQ23EGG8Vector3f(mBaseScale, sScale);
  }

  if (mIdx == 0) {
    u32 count = fabs(6.2831855f / sSpinSpeed);
    sSpinCount = count;
    sSpinMatrices = new EGG::Matrix34f[count];
    for (u32 i = 0; i < sSpinCount; i++) {
      sSpinMatrices[i].makeIdentity();
      EGG::Matrix34f scale;
      scale.makeST(mBaseScale, lbl_802A4100);
      scale.multiplyTo(sSpinMatrices[i], sSpinMatrices[i]);
      EGG::Vector3f angles(0.0f, 3.1415927f * (2.0f * i) / sSpinCount, 0.0f);
      EGG::Matrix34f rotation;
      rotation.makeRT(angles, lbl_802A4100);
      rotation.multiplyTo(sSpinMatrices[i], sSpinMatrices[i]);
    }
  }
  mIsGameOver = false;

  if (mIdx == 0) {
    sTextureMtx.makeIdentity();
    sReflectionMtx.makeST(EGG::Vector3f(0.5f, -0.5f, 0.0f), EGG::Vector3f(0.5f, 0.5f, 1.0f));
    sReflectionRotation.makeR(EGG::Vector3f(0.0f, 3.1415927f, 0.0f));
    sHasReflection = getScreenCount(UI::getRaceConfig()) <= 1 ? true : false;
    sHasShadow = getScreenCount(UI::getRaceConfig()) <= 1 ? true : false;
    sClipDistances[0] = getClipFar(getObjectParameter(), getId());

    GXBeginDisplayList(sDisplayList, sizeof(sDisplayList));
    GXBegin(TRIANGLE_STRIP, 0, 4);
    addVertex(15, 3, 5);
    addVertex(12, 3, 4);
    addVertex(14, 3, 6);
    addVertex(13, 3, 7);
    endVertices();
    GXBegin(TRIANGLE_STRIP, 0, 4);
    addVertex(11, 2, 7);
    addVertex(8, 2, 4);
    addVertex(10, 2, 6);
    addVertex(9, 2, 5);
    endVertices();
    GXBegin(TRIANGLE_STRIP, 0, 4);
    addVertex(7, 1, 1);
    addVertex(4, 1, 0);
    addVertex(6, 1, 2);
    addVertex(5, 1, 3);
    endVertices();
    GXBegin(TRIANGLE_STRIP, 0, 4);
    addVertex(3, 0, 3);
    addVertex(0, 0, 0);
    addVertex(2, 0, 2);
    addVertex(1, 0, 1);
    endVertices();
    sDisplayListSize = GXEndDisplayList();
    sDisplayListSize = roundUp(sDisplayListSize, 32);
  }

  mStates.setState(STATE_UNKNOWN, &ObjBattleCoin::enterUnknown, &ObjBattleCoin::calcUnknown, "Unknown");
  mStates.setState(STATE_INVALID, &ObjBattleCoin::enterInvalid, &ObjBattleCoin::calcInvalid, "Invalid");
  mStates.setState(STATE_APPEAR, &ObjBattleCoin::enterAppear, &ObjBattleCoin::calcAppear, "Appear");
  mStates.setState(STATE_FREE, &ObjBattleCoin::enterFree, &ObjBattleCoin::calcFree, "Free");
  mStates.setState(STATE_STAY, &ObjBattleCoin::enterStay, &ObjBattleCoin::calcStay, "Stay");
  mStates.setState(STATE_RETIRE, &ObjBattleCoin::enterRetire, &ObjBattleCoin::calcRetire, "Retire");
  mStates.setState(STATE_DEAD, &ObjBattleCoin::enterDead, &ObjBattleCoin::calcDead, "Dead");
  mStates.setState(STATE_APPROACH, &ObjBattleCoin::enterApproach, &ObjBattleCoin::calcApproach, "Approach");
  mStates.setState(STATE_HOLD, &ObjBattleCoin::enterHold, &ObjBattleCoin::calcHold, "Hold");
  mStates.setState(STATE_RELEASE, &ObjBattleCoin::enterRelease, &ObjBattleCoin::calcRelease, "Release");

  mStates.allow(STATE_INVALID, STATE_APPEAR);
  mStates.allow(STATE_APPEAR, STATE_FREE);
  mStates.allow(STATE_APPEAR, STATE_STAY);
  mStates.allow(STATE_FREE, STATE_RETIRE);
  mStates.allow(STATE_FREE, STATE_STAY);
  mStates.allow(STATE_FREE, STATE_DEAD);
  mStates.allow(STATE_FREE, STATE_APPROACH);
  mStates.allow(STATE_STAY, STATE_DEAD);
  mStates.allow(STATE_STAY, STATE_APPROACH);
  mStates.allow(STATE_RETIRE, STATE_DEAD);
  mStates.allow(STATE_RETIRE, STATE_INVALID);
  mStates.allow(STATE_DEAD, STATE_INVALID);
  mStates.allow(STATE_APPROACH, STATE_HOLD);
  mStates.allow(STATE_APPROACH, STATE_APPROACH);
  mStates.allow(STATE_HOLD, STATE_APPROACH);
  mStates.allow(STATE_HOLD, STATE_RELEASE);
  mStates.allow(STATE_RELEASE, STATE_FREE);
  mStates.allow(STATE_RELEASE, STATE_RETIRE);
  if (isOnlineRace(UI::getRaceConfig())) {
    // Another console may already be further
    mStates.allow(STATE_HOLD, STATE_APPROACH);
    mStates.allow(STATE_DEAD, STATE_APPEAR);
    mStates.allow(STATE_RETIRE, STATE_APPEAR);
    mStates.allow(STATE_APPROACH, STATE_RELEASE);
    mStates.allow(STATE_FREE, STATE_APPEAR);
    mStates.allow(STATE_STAY, STATE_APPEAR);
    mStates.allow(STATE_RELEASE, STATE_APPROACH);
    mStates.allow(STATE_RETIRE, STATE_APPROACH);
    mStates.allow(STATE_DEAD, STATE_APPROACH);
    mStates.allow(STATE_APPEAR, STATE_APPEAR);
    for (u32 i = 0; i < STATE_COUNT; i++) {
      mStates.allow(STATE_UNKNOWN, i);
      mStates.allow(i, STATE_UNKNOWN);
    }
  }

  if (getScreenCount(UI::getRaceConfig()) <= 1) {
    mEffects.create(EFFECT_APPEAR, "rk_coinAppear", false);
    mEffects.create(EFFECT_ADD, "rk_coinAdd", true);
    mEffects.create(EFFECT_SHINE, "rk_coinShine", true);
    mEffects.create(EFFECT_GET_PRE, "rk_coinGetPre", false);
    mEffects.create(EFFECT_GET_TAIL, "rk_coinGetCoinTail", false);
    mEffects.create(EFFECT_GET, "rk_coinGet", false);
  }
  sCoinCount++;
}

inline EGG::Vector3f::~Vector3f() {}

ObjBattleCoin::~ObjBattleCoin() {
  if (mIdx == 0) {
    delete[] sSpinMatrices;
  }
  sCoinCount--;
}

void ObjBattleCoin::onStart() {
  setScale(mBaseScale);
  EGG::Matrix34f mtx;
  mtx.makeIdentity();
  setTransformAndPosition(mtx);
  mSpin = sSpinCount;
  if (mDrivable) {
    mDrivable->init();
  }
  mIsGameOver = false;
  setVisible(false);
  mEffects.setClipInfo(EFFECT_APPEAR, getClipInfo());
  mEffects.setClipInfo(EFFECT_ADD, getClipInfo());
  mEffects.setClipInfo(EFFECT_SHINE, getClipInfo());
  mEffects.setClipInfo(EFFECT_GET_PRE, getClipInfo());
  mEffects.setClipInfo(EFFECT_GET_TAIL, getClipInfo());
  mEffects.setClipInfo(EFFECT_GET, getClipInfo());
  linkSound(0);
  mArgumentIdx = 0;
  mStates.start(STATE_INVALID);
  mFrames = 0;
  mStillFrames = 0;
}

void ObjBattleCoin::setVisible(bool visible) {
  Object::setVisible(visible && !mIsGameOver);
  if (mIdx == 0) {
    mModel->setVisible(false);
  }
}

void ObjBattleCoin::hide() { mStates.force(STATE_UNKNOWN, nullptr); }

void ObjBattleCoin::idle() { mStates.request(STATE_INVALID, nullptr); }

void ObjBattleCoin::appear(u32 frame, EGG::Vector3f position, bool isBig, bool isRaised, bool isTimed) {
  if (isRaised) {
    position.y += sRadius;
  }
  pushArgument();
  getNextArgument<AppearArgument>().setPosition(position);
  getNextArgument<AppearArgument>().isOnGround = isBig;
  getNextArgument<AppearArgument>().frames = isTimed ? sAppearFrames : 0;
  mStates.request(STATE_APPEAR, &mArguments[mArgumentIdx], frame);
  mStates.request(STATE_STAY, nullptr);
}

void ObjBattleCoin::fall(u32 frame, EGG::Vector3f position, bool isBig, bool isRaised) {
  if (isRaised) {
    position.y += sRadius + (sFallHeight - mHeightOffset);
  }
  pushArgument();
  getNextArgument<AppearArgument>().setPosition(position);
  getNextArgument<AppearArgument>().isOnGround = false;
  getNextArgument<AppearArgument>().frames = 0;
  mStates.request(STATE_APPEAR, &mArguments[mArgumentIdx], frame);
  pushArgument();
  getNextArgument<FreeArgument>().isNew = true;
  getNextArgument<FreeArgument>().isStraight = isBig;
  mStates.request(STATE_FREE, &mArguments[mArgumentIdx]);
}

void ObjBattleCoin::scatter(u32 frame, EGG::Vector3f position, EGG::Vector3f direction) {
  position.y += sRadius + sReleaseHeight;
  direction.y = 0.0f;
  direction.normalise2();
  EGG::Matrix34f mtx;
  mtx.setBase(3, lbl_802A4100);
  mtx.setAxisRotation(VEC3_fromCross(RKSystem_ey, direction), -sReleaseAngle);
  EGG::Vector3f velocity = Vec3_scale(mtx.multVector(direction), sReleaseSpeed);
  pushArgument();
  getNextArgument<ReleaseArgument>().setPosition(position);
  getNextArgument<ReleaseArgument>().setVelocity(velocity);
  mStates.request(STATE_RELEASE, &mArguments[mArgumentIdx], frame);
}

void ObjBattleCoin::collect(u8 playerId, u32 delay) {
  pushArgument();
  getNextArgument<ApproachArgument>().playerId = playerId;
  getNextArgument<ApproachArgument>().delay = delay;
  mStates.force(STATE_APPROACH, &mArguments[mArgumentIdx]);
}

void ObjBattleCoin::steal(u32 frame, u8 playerId, u32 delay) {
  pushArgument();
  getNextArgument<ApproachArgument>().playerId = playerId;
  getNextArgument<ApproachArgument>().delay = delay;
  mStates.force(STATE_APPROACH, &mArguments[mArgumentIdx], frame);
}

void ObjBattleCoin::collectNow(u8 playerId) {
  pushArgument();
  getNextArgument<ApproachArgument>().playerId = playerId;
  mStates.force(STATE_HOLD, &mArguments[mArgumentIdx]);
}

void ObjBattleCoin::vanish(bool isFast) {
  mStates.request(isFast ? STATE_DEAD : STATE_RETIRE, nullptr);
  mStates.request(STATE_INVALID, nullptr);
}

void ObjBattleCoin::leaveDrivable() {
  if (mDrivable) {
    mDrivable->init();
  }
}

void ObjBattleCoin::landOnDrivable() {
  if (mDrivable && !(mDrivable->flags & DrivableColInfo::FLAG_HAS_DRIVABLE) && mDrivable->flags & 1) {
    s32 areItemsAllowed = mDrivable->areItemsAllowed();
    if (areItemsAllowed == false) {
      mDrivable->setDistanceCalcBit();
    } else if (areItemsAllowed == true) {
      mDrivable->calcDistance(mGroundPosition);
    }
  }
}

inline void ObjBattleCoin::setVelocity(const EGG::Vector3f& velocity) {
  mVelocity.x = velocity.x;
  mVelocity.y = velocity.y;
  mVelocity.z = velocity.z;
}

inline void ObjBattleCoin::setNextPosition(const EGG::Vector3f& position) {
  mGroundPosition.x = position.x;
  mGroundPosition.y = position.y;
  mGroundPosition.z = position.z;
  setPosition(mGroundPosition.x, mGroundPosition.y + mHeightOffset, mGroundPosition.z);
}

static inline bool isAtMost(const EGG::Vector3f& v, f32 limit) { return v.squaredLength() <= limit; }

static inline bool checkCourse(const EGG::Vector3f& position, const EGG::Vector3f& previous, ColInfo& colInfo,
                               u32& typeMask, f32 radius, u32 start) {
  return CourseModel::spInstance->checkSphereFullPush(position, previous, 0x64ebdfff, &colInfo, &typeMask, radius,
                                                      start);
}

static inline void subtract(EGG::Vector3f& v, const EGG::Vector3f& other) {
  v.x -= other.x;
  v.y -= other.y;
  v.z -= other.z;
}

static inline void copyVector(const EGG::Vector3f& from, EGG::Vector3f& to) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

ObjBattleCoin::Ground ObjBattleCoin::calcPhysics() {
  Ground ground = GROUND_NONE;
  EGG::Vector3f acceleration;
  if (MapObjManager::spInstance->mWater && getPositionY() < MapObjManager::getWaterHeight() - sRadius) {
    acceleration = Vec3_add(sGravity, Vec3_scale(VEC3_fromNeg(mVelocity), sWaterDrag));
  } else {
    acceleration = Vec3_add(sGravity, Vec3_scale(VEC3_fromNeg(mVelocity), sAirDrag));
  }
  EGG::Vector3f velocity = interpolate(EGG::Vector3f(mVelocity), Vec3_add(mVelocity, acceleration), sSmoothing);
  f32 speed = EGG::Math<f32>::sqrt(velocity.squaredLength());
  if (sMaxSpeed < speed) {
    velocity *= sMaxSpeed / speed;
  }

  EGG::Vector3f position = Vec3_add(mGroundPosition, velocity);
  if (checkCourse(position, mGroundPosition, mColInfo, mTypeMask.mValue, sRadius, mStates.getDelay())) {
    EGG::Vector3f push = Vec3_scale(mColInfo.tangentOff, sPushRate);
    position += push;
    if (!isAtMost(push, FLT_EPSILON)) {
      EGG::Vector3f normal = push;
      normal.normalise2();
      f32 speedIn = normal.dot(velocity);
      if (speedIn < 0.0f) {
        subtract(velocity, Vec3_scale(normal, speedIn + speedIn));
      }
      if (mTypeMask.mValue & KCL_TYPE_FLOOR) {
        if (mTypeMask.mValue & (KCL_TYPE_OFFROAD_ANY | KCL_TYPE_BIT(COL_TYPE_SLIPPERY_ROAD))) {
          velocity *= sOffroadSpeedRate;
        } else {
          velocity *= sFloorSpeedRate;
        }
      } else if (mTypeMask.mValue & KCL_TYPE_WALL) {
        velocity *= sWallSpeedRate;
      }
    }

    if (mTypeMask.mValue & KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY)) {
      ground = 0.0f < RKSystem_ey.dot(mVelocity) ? GROUND_BAD : GROUND_OUT;
    } else if (lookupCollisionEntry(&mTypeMask.mValue, KCL_TYPE_BIT(COL_TYPE_EFFECT_TRIGGER)) &&
               KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 5) {
      ground = GROUND_OUT;
    } else if (mTypeMask.mValue & KCL_TYPE_FLOOR) {
      if (mTypeMask.mValue & KCL_TYPE_BIT(COL_TYPE_SOLID_OOB)) {
        ground = GROUND_BAD;
      } else if (mTypeMask.mValue & KCL_TYPE_BIT(COL_TYPE_ITEM_ROAD)) {
        ground = GROUND_BAD;
      } else if (lookupCollisionEntry(&mTypeMask.mValue, KCL_TYPE_BIT(COL_TYPE_ROTATING_ROAD)) &&
                 KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 2) {
        ground = GROUND_BAD;
      } else if (lookupCollisionEntry(&mTypeMask.mValue, KCL_TYPE_BIT(COL_TYPE_ROTATING_ROAD)) &&
                 KCL_ATTRIBUTE_VARIANT(closestCollisionEntry->attribute) == 3) {
        ground = GROUND_BAD;
      } else {
        ground = GROUND_FLOOR;
      }
    } else if (mTypeMask.mValue & KCL_TYPE_WALL) {
      ground = GROUND_WALL;
    }
  }

  setVelocity(velocity);
  setNextPosition(position);

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x24) {
    if (checkedSqrt(mPosition.x * mPosition.x + mPosition.z * mPosition.z) < sGroundRadius) {
      ground = GROUND_BAD;
    }
  }
  if (mPosition.y < 0.0f) {
    ground = GROUND_OUT;
  }
  if (MapObjManager::spInstance->mWater && getPositionY() < MapObjManager::getWaterHeight() - sRadius) {
    ground = GROUND_OUT;
  }
  return ground;
}

ObjBattleCoin::Ground ObjBattleCoin::calcOnDrivable() {
  Ground ground = GROUND_FLOOR;
  if (mDrivable && mDrivable->hasDrivable()) {
    EGG::Vector3f position = mGroundPosition;
    EGG::Vector3f up = RKSystem_ey;
    if (mDrivable->flags & DrivableColInfo::FLAG_CARRY) {
      mDrivable->updatePosition(position);
    } else if (mDrivable->flags & DrivableColInfo::FLAG_CARRY_AND_TURN) {
      mDrivable->updatePositionAndDirection(position, up);
    }
    position.set(mGroundPosition.x, position.y + sRadius, mGroundPosition.z);
    copyVector(position, mDrivable->distance);
    setNextPosition(position);
  }
  if (MapObjManager::spInstance->mWater && getPositionY() < MapObjManager::getWaterHeight() - sRadius) {
    ground = GROUND_OUT;
  }
  return ground;
}

void ObjBattleCoin::enterUnknown() {
  setVisible(false);
  mSpin = sSpinCount;
  mEffects.fadeAll();
  mStates.setReady();
}

void ObjBattleCoin::calcUnknown() { mStates.setReady(); }

void ObjBattleCoin::enterInvalid() {
  setVisible(false);
  mSpin = sSpinCount;
  mEffects.fadeAll();
  mStates.setReady();
}

void ObjBattleCoin::calcInvalid() { mStates.setReady(); }

// The same as castSphere, with the collision entries that say more about the ground
inline EGG::Vector3f castSphereFull(EGG::Vector3f pos, EGG::Vector3f dir, u32 typeMask, ColInfo* colInfo,
                                    u32* typeMaskOut, u32 start, f32 radius) NEVER_INLINE;
inline EGG::Vector3f castSphereFull(EGG::Vector3f pos, EGG::Vector3f dir, u32 typeMask, ColInfo* colInfo,
                                    u32* typeMaskOut, u32 start, f32 radius) {
  dir.normalise2();
  f32 distance = minimum(1.9f * radius, 299.0f);
  EGG::Vector3f step = Vec3_scale(VEC3_fromNeg(dir), distance);
  u32 i = 0;
  for (; i < 1000 && 0.0f <= pos.y; i++) {
    if (!CourseModel::spInstance->checkSphereFullPush(pos, VEC_INFINITY, typeMask, colInfo, typeMaskOut, radius,
                                                      start)) {
      bool isNear = false;
      step = Vec3_scale(dir, distance);
      for (; i < 1000 && 0.0f <= pos.y; i++) {
        if (CourseModel::spInstance->checkSphereFullPush(Vec3_add(pos, step), pos, typeMask, colInfo, typeMaskOut,
                                                         radius, start)) {
          isNear = true;
          if (EGG::Math<f32>::sqrt(step.squaredLength()) < 10.0f) {
            return Vec3_add(Vec3_add(pos, step), colInfo->tangentOff);
          }
        } else {
          pos += step;
        }
        if (isNear) {
          step *= 0.5f;
        }
      }
      break;
    }
    pos += step;
  }
  return pos;
}

void ObjBattleCoin::enterAppear() {
  const AppearArgument* argument = (const AppearArgument*)mStates.getArgument();
  leaveDrivable();
  setScale(sAppearScale);
  mSpin = sSpinCount;
  setVelocity(lbl_802A4100);
  EGG::Vector3f position = argument->getPosition();
  EGG::Vector3f next;
  next = position;
  setNextPosition(next);
  if (argument->isOnGround) {
    f32 y = castSphereFull(mGroundPosition, VEC3_fromNeg(RKSystem_ey), 0x64ebdfff, &mColInfo, &mTypeMask.mValue,
                           mStates.getDelay(), sRadius).y;
    if (0.0f <= y) {
      mGroundPosition.y = y;
      setPositionY(y + mHeightOffset);
      landOnDrivable();
    }
  }
  setVisible(false);
  mEffects.fadeAll();
  if (argument->frames) {
    mEffects.start(EFFECT_APPEAR);
    mEffects.setScale(EFFECT_APPEAR, mBaseScale);
    mEffects.setPosition(EFFECT_APPEAR, getPositionVector());
  }
  mFrames = 0;
}

static inline f32 maximum(f32 a, f32 b) { return a < b ? b : a; }
static inline f32 lerp(f32 from, f32 to, f32 rate) { return from + rate * (to - from); }

void ObjBattleCoin::calcAppear() {
  const AppearArgument* argument = (const AppearArgument*)mStates.getArgument();
  if (argument->frames) {
    if (!getClipInfo()->isClipped()) {
      f32 rate = (f32)mFrames / (f32)argument->frames;
      f32 left = 1.0f - rate;
      f32 easedRate = 1.0f - left * left;
      setScale(interpolate(EGG::Vector3f(sAppearScale), EGG::Vector3f(mBaseScale), rate));
      setRotationX(lerp(sAppearTurn, 0.0f, easedRate));
      f32 y = getRotation().y;
      setRotationY(y + lerp(sAppearSpinSpeed, sSpinSpeed, easedRate));
    }
    calcOnDrivable();
    setVisible(true);
    vfF0(true);
    mEffects.calcAll();
  }
  mFrames++;
  if (argument->frames <= mFrames) {
    mStates.setReady();
    setScale(mBaseScale);
    setRotationX(0.0f);
    mEffects.fade(EFFECT_APPEAR);
    if (mStates.isIdle()) {
      mStates.request(STATE_STAY, nullptr);
    }
  }
}

void ObjBattleCoin::vfF0(bool visible) { set9d(visible && !mIsGameOver); }

/// Leaves the shared turning matrices where the own rotation is.
inline void ObjBattleCoin::syncSpin() {
  if (sSpinCount <= mSpin) {
    f32 turns = getRotation().y / 6.2831855f;
    mSpin = (u32)(turns * sSpinCount) % sSpinCount;
  }
}

inline void ObjBattleCoin::advanceSpin() {
  u32 next = mSpin + 1;
  mSpin = next < sSpinCount ? next : 0;
}

void ObjBattleCoin::enterFree() {
  const FreeArgument* argument = (const FreeArgument*)mStates.getArgument();
  leaveDrivable();
  syncSpin();
  setVisible(true);
  vfF0(true);
  mEffects.fadeAll();
  u32 effect = argument->isNew ? EFFECT_ADD : EFFECT_SHINE;
  mEffects.start(effect);
  mEffects.setScale(effect, getScale());
  mFrames = 0;
  mStates.setReady();
}

void ObjBattleCoin::calcFree() {
  const FreeArgument* argument = (const FreeArgument*)mStates.getArgument();
  advanceSpin();
  EGG::Vector3f previous = mGroundPosition;
  Ground ground = calcPhysics();
  if (argument->isStraight) {
    mVelocity.set(0.0f, mVelocity.y, 0.0f);
    mGroundPosition.set(previous.x, mGroundPosition.y, previous.z);
    setPosition(mGroundPosition.x, mGroundPosition.y + mHeightOffset, mGroundPosition.z);
  }
  setVisible(true);
  vfF0(true);
  u32 effect = argument->isNew ? EFFECT_ADD : EFFECT_SHINE;
  mEffects.setPosition(effect, getPositionVector());
  mEffects.calcAll();
  if (ground >= GROUND_BAD && ground <= GROUND_WALL) {
    if (sBounceSpeed < EGG::Math<f32>::sqrt(mVelocity.squaredLength())) {
      startSound(0x1f3, 0.0f);
    }
  }
  mFrames++;
  if (sStillSpeed <= EGG::Math<f32>::sqrt(mVelocity.squaredLength())) {
    mFrames = 0;
  }
  mStates.setReady();
  if (ground == GROUND_OUT && mStates.isIdle()) {
    mStates.request(STATE_RETIRE, nullptr);
    mStates.request(STATE_INVALID, nullptr);
  }
  if ((ground == GROUND_BAD || ground == GROUND_WALL) && sStillFrames <= mFrames && mStates.isIdle()) {
    landOnDrivable();
    mStates.request(STATE_DEAD, nullptr);
    mStates.request(STATE_INVALID, nullptr);
  }
  if (ground == GROUND_FLOOR && sStillFrames <= mFrames && mStates.isIdle()) {
    landOnDrivable();
    mStates.request(STATE_STAY, nullptr);
  }
}

void ObjBattleCoin::startSound(u32 soundId, f32 volume) {
  if (!mIsGameOver) {
    startNewSoundLimited(soundId, volume);
  }
}

inline bool ObjBattleCoin::isBlinkVisible() {
  return ((0x80000000 >> sBlinkBit) & System::RaceManager::spInstance->timer) == 0;
}

void ObjBattleCoin::enterRetire() {
  leaveDrivable();
  syncSpin();
  setVisible(false);
  mEffects.fadeAll();
  mFrames = 0;
  mStillFrames = 0;
}

void ObjBattleCoin::calcRetire() {
  advanceSpin();
  Ground ground = calcPhysics();
  setVisible(isBlinkVisible());
  if (ground >= GROUND_BAD && ground <= GROUND_WALL) {
    if (sBounceSpeed < EGG::Math<f32>::sqrt(mVelocity.squaredLength())) {
      startSound(0x1f3, 0.0f);
    }
  }
  mFrames++;
  mStillFrames++;
  if (sStillSpeed <= EGG::Math<f32>::sqrt(mVelocity.squaredLength())) {
    mStillFrames = 0;
  }
  if (ground >= GROUND_BAD && ground <= GROUND_WALL && sStillFrames <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      landOnDrivable();
      mStates.request(STATE_DEAD, nullptr);
      mStates.request(STATE_INVALID, nullptr);
    }
  }
  if (sRetireFrames <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      mStates.request(STATE_INVALID, nullptr);
    }
  }
}

void ObjBattleCoin::enterStay() {
  syncSpin();
  setVisible(true);
  vfF0(true);
  mEffects.fadeAll();
  mEffects.start(EFFECT_SHINE);
  mEffects.setScale(EFFECT_SHINE, getScale());
  mEffects.setPosition(EFFECT_SHINE, getPositionVector());
  mStates.setReady();
}

void ObjBattleCoin::calcStay() {
  advanceSpin();
  Ground ground = calcOnDrivable();
  setVisible(true);
  vfF0(true);
  mEffects.calcAll();
  if (ground == GROUND_OUT || ground == GROUND_BAD || ground == GROUND_WALL) {
    mStates.setReady();
    if (mStates.isIdle()) {
      mStates.request(STATE_DEAD, nullptr);
      mStates.request(STATE_INVALID, nullptr);
    }
  }
}

void ObjBattleCoin::enterDead() {
  syncSpin();
  setVisible(false);
  mEffects.fadeAll();
  mFrames = 0;
}

void ObjBattleCoin::calcDead() {
  advanceSpin();
  calcOnDrivable();
  setVisible(isBlinkVisible());
  mFrames++;
  if (sRetireFrames <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      mStates.request(STATE_INVALID, nullptr);
    }
  }
}

static inline bool isOnlineNow() {
  bool isOnline = false;
  const System::RaceConfig* config = UI::getRaceConfig();
  if (config->mRaceScenario.mSettings.mGameMode >= Settings::GAMEMODE_PRIVATE_VS &&
      config->mRaceScenario.mSettings.mGameMode <= Settings::GAMEMODE_PRIVATE_BATTLE) {
    isOnline = true;
  }
  return isOnline;
}
void ObjBattleCoin::enterApproach() {
  const ApproachArgument* argument = (const ApproachArgument*)mStates.getArgument();
  leaveDrivable();
  setScale(mBaseScale);
  setRotation(0.0f, mSpin * sSpinSpeed, 0.0f);
  if (mSpin >= sSpinCount) {
    f32 turns = getRotation().y / 6.2831855f;
    mSpin = (u32)(turns * sSpinCount) % sSpinCount;
  }
  EGG::Vector3f offset =
      VEC3_sub(mPosition, Kart::KartObjectManager::spInstance->getObject(argument->playerId)->getPos());
  copyVector(offset, mCollectOffset);
  setVisible(false);
  mEffects.fadeAll();
  // Online, with one player on this console, only the own coins show how they are taken.
  if (!isOnlineNow() || UI::getRaceConfig()->mRaceScenario.mHudCount != 1 ||
      UI::getRaceConfig()->mRaceScenario.mSettings.mCameraMode == Settings::CAMERA_MODE_LIVE_VIEW ||
      UI::getRaceConfig()->mRaceScenario.mPlayers[argument->playerId].mPlayerType ==
          System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    mEffects.start(EFFECT_GET_PRE);
    mEffects.setScale(EFFECT_GET_PRE, getScale());
    mEffects.start(EFFECT_GET_TAIL);
    mEffects.setScale(EFFECT_GET_TAIL, getScale());
  }
  const Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(argument->playerId);
  fn_1_1FC9F4(static_cast<Audio::ObjectActor*>(mSound), kart);
  startSound(0x1f1, 0.0f);
  mFrames = 0;
  mStates.setReady();
}

inline void ObjBattleCoin::moveTo(const EGG::Vector3f& position) {
  f32 ground, x, y, z;
  z = position.z;
  y = position.y;
  x = position.x;
  ground = y - mHeightOffset;
  setPosition(x, y, z);
  mGroundPosition.x = x;
  mGroundPosition.y = ground;
  mGroundPosition.z = z;
}

inline void ObjBattleCoin::startOwnSound(const Kart::KartObjectProxy* kart) {
  if (KartObjectProxy_getScreenIdx(kart) >= 0) {
    fn_1_1FC9F4(static_cast<Audio::ObjectActor*>(mSound), kart);
    startSound(0x1f2, 0.0f);
  }
}

void ObjBattleCoin::calcApproach() {
  const ApproachArgument* argument = (const ApproachArgument*)mStates.getArgument();
  f32 scale = sApproachScale;
  if (sShrinkFrames && mFrames < sShrinkFrames) {
    scale = lerp(1.0f, scale, (f32)mFrames / (f32)sShrinkFrames);
  }
  setScale(Vec3_scale(mBaseScale, scale));
  mSpin = (mSpin + sApproachSpinStep) % sSpinCount;
  f32 y = getRotation().y;
  setRotationY(sApproachSpinSpeed + y);

  EGG::Vector3f offset = lbl_802A4100;
  if (sApproachFrames && mFrames < sApproachFrames) {
    f32 rate = (f32)mFrames / (f32)sApproachFrames;
    f32 height = maximum(mCollectOffset.y + sApproachHeight, sMinApproachHeight);
    f32 side = nw4r::math::FAbs(2.0f * rate - 1.0f);
    EGG::Vector3f up = Vec3_scale(RKSystem_ey, height - lerp(0.0f, height, side * side));
    copyVector(Vec3_add(interpolate(EGG::Vector3f(mCollectOffset), EGG::Vector3f(lbl_802A4100), rate), up), offset);
  }
  EGG::Vector3f target = Kart::KartObjectManager::spInstance->getObject(argument->playerId)->getPos();
  setVelocity(interpolate(EGG::Vector3f(mVelocity), VEC3_sub(Vec3_add(target, offset), mPosition),
                          sApproachVelocityRate));
  moveTo(interpolate(EGG::Vector3f(mPosition), Vec3_add(mPosition, mVelocity), sApproachPositionRate));

  setVisible(mFrames < sApproachFrames + 1);
  vfF0(false);
  mEffects.setMtx(EFFECT_GET_PRE, getTransform());
  {
    EGG::Vector2f scale;
    if (UI::getRaceConfig()->mRaceScenario.mHudCount == 1 &&
        UI::getRaceConfig()->mRaceScenario.mPlayers[argument->playerId].mPlayerType ==
            System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      f32 y = mScale.y;
      f32 x = mScale.x;
      scale.x = x;
      scale.y = y;
    } else {
      f32 y = mBaseScale.y;
      scale.x = mBaseScale.x;
      scale.y = y;
    }
    mEffects.setParticleScale(EFFECT_GET_TAIL, scale);
  }
  mEffects.setMtx(EFFECT_GET_TAIL, getTransform());
  if (mFrames == sApproachFrames) {
    if (!isOnlineNow() || UI::getRaceConfig()->mRaceScenario.mHudCount != 1 ||
      UI::getRaceConfig()->mRaceScenario.mSettings.mCameraMode == Settings::CAMERA_MODE_LIVE_VIEW ||
      UI::getRaceConfig()->mRaceScenario.mPlayers[argument->playerId].mPlayerType ==
          System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      mEffects.start(EFFECT_GET);
      mEffects.setScale(EFFECT_GET, getScale());
    }
    if (UI::getRaceConfig()->mRaceScenario.mHudCount >= 2) {
      fn_1_19B158(Effects::Mgr::sInstance->mPlayers[argument->playerId]);
    }
  }
  mEffects.setPosition(EFFECT_GET, getPositionVector());
  mEffects.calcAll();
  if (mFrames == sApproachFrames) {
    startOwnSound(Kart::KartObjectManager::spInstance->getObject(argument->playerId));
  }
  mFrames++;
  if ((sApproachFrames + sHoldFrames) + (argument->delay + 1) <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      pushArgument();
      getNextArgument<ApproachArgument>().playerId = argument->playerId;
      mStates.request(STATE_HOLD, &mArguments[mArgumentIdx]);
    }
  }
}

void ObjBattleCoin::enterHold() {
  leaveDrivable();
  setScale(mBaseScale);
  setVisible(false);
  mFrames = 0;
  mStates.setReady();
}

void ObjBattleCoin::calcHold() {
  const ApproachArgument* argument = (const ApproachArgument*)mStates.getArgument();
  const EGG::Vector3f& kartPosition =
      Kart::KartObjectManager::spInstance->getObject(argument->playerId)->getPos();
  mGroundPosition.set(kartPosition.x, kartPosition.y + sRadius, kartPosition.z);
  setPosition(mGroundPosition);
  setVisible(false);
  mEffects.setPosition(EFFECT_GET, getPositionVector());
  mEffects.calcAll();
}

void ObjBattleCoin::enterRelease() {
  const ReleaseArgument* argument = (const ReleaseArgument*)mStates.getArgument();
  leaveDrivable();
  mSpin = mIdx % sSpinCount;
  applyVelocity(argument);
  applyPosition(argument);
  setVisible(true);
  vfF0(true);
  mEffects.fadeAll();
  mFrames = 0;
}

void ObjBattleCoin::calcRelease() {
  advanceSpin();
  Ground ground = calcPhysics();
  setVisible(isBlinkVisible());
  if (ground >= GROUND_BAD && ground <= GROUND_WALL) {
    if (sBounceSpeed < EGG::Math<f32>::sqrt(mVelocity.squaredLength())) {
      startSound(0x1f3, 0.0f);
    }
  }
  mFrames++;
  if (ground == GROUND_OUT) {
    mStates.setReady();
    if (mStates.isIdle()) {
      mStates.request(STATE_RETIRE, nullptr);
      mStates.request(STATE_INVALID, nullptr);
    }
  }
  if (sReleaseFrames <= mFrames) {
    mStates.setReady();
    if (mStates.isIdle()) {
      pushArgument();
      getNextArgument<FreeArgument>().isNew = false;
      getNextArgument<FreeArgument>().isStraight = false;
      mStates.request(STATE_FREE, &mArguments[mArgumentIdx]);
    }
  }
}

void ObjBattleCoin::update() { mStates.calc(); }

void ObjBattleCoin::loadClipInfo() {
  u8 screenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
  f32 nearDistance = getParameter()->data.ClipNear;
  f32 farDistance = sClipDistances[screenCount - 1];
  mClipInfo = ClipInfoManager::spInstance->insert(&mPosition, false, ClipInfoManager::AREA_CLIP_NONE, 0, -1,
                                                  nearDistance, 0.0f, farDistance);
  mShadowClipInfo = nullptr;
  if (sHasShadow) {
    f32 farDistance = sShadowClipDistances[screenCount - 1];
    mShadowClipInfo = ClipInfoManager::spInstance->insert(&mPosition, false, ClipInfoManager::AREA_CLIP_NONE, 0, -1,
                                                          nearDistance, 0.0f, farDistance);
  }
}

void ObjBattleCoin::loadModels() {
  if (strcmp(getBrresName(), "-") == 0) {
    return;
  }

  char path[0x20];
  snprintf(path, sizeof(path), "%s.brres", getBrresName());
  if (!ModelDirector::resFileExists(1, path) && !ModelDirector::resFileExists(1, path)) {
    return;
  }
  ModelDirector::bindResFile(mResFile, 1, path, CourseModel::spInstance->getCourseRes());

  // Only the first coin has a model. It draws all of them.
  if (mIdx == 0) {
    mModel = new ModelDirector(getDrawPriority(), getClipInfo(), 0);
    mModel->load(getSubFileName(), mResFile, nullptr);
  }

  if (sHasShadow && ModelDirector::hasModel(getShadowModelName(), mResFile)) {
    if (mShadowClipInfo) {
      mShadowModel = new ShadowModelDirector(mShadowClipInfo, 0, 0);
    } else {
      mShadowModel = new ShadowModelDirector(0);
    }
    mShadowModel->loadMat1Shp1(getShadowModelName(), mResFile, nullptr);
    ShadowModelManager::spInstance->insertModel(mShadowModel);
  }
  loadSound();
}

static const GXColor sMaterialColor = {0xff, 0xff, 0xff, 0xff};
static const GXColor sAmbientColor = {0xff, 0xff, 0xff, 0xff};
static const GXColor sSecondMaterialColor = {0x00, 0x00, 0x00, 0xff};

static inline Battle::CoinManager* getCoinManager() { return Battle::CoinManager::spInstance; }

// The inline channel and spin conversions preserve MWCC's temporary registers.
static inline u8 toColorChannel(u8 value) { return value; }
static inline GXColor toColor(const GXColor& rgba) {
  u8 r = toColorChannel(rgba.r);
  u8 g = rgba.g;
  GXColor color;
  color.r = r;
  color.g = toColorChannel(g);
  color.b = rgba.b;
  color.a = rgba.a;
  return color;
}

static inline u32 asSpin(u32 value) { return value; }

void ObjBattleCoin::drawDebug() {
  f32* matrixElements;
  Battle::CoinManager* manager;
  u8 count;
  SceneDrawer** drawer = &lbl_1_bss_4168;
  const EGG::Matrix34f& view = (*drawer)->mScreen->mCamera->getViewMatrix();

  GXClearVtxDesc();
  GXSetVtxDesc((GXAttr)VERTEX_POSITION, VERTEX_INDEXED_8);
  GXSetVtxAttrFmt(0, (GXAttr)VERTEX_POSITION, 1, VERTEX_FLOAT, 0);
  GXSetArray((GXAttr)VERTEX_POSITION, sVertexPositions, sizeof(sVertexPositions[0]));
  GXSetVtxDesc((GXAttr)VERTEX_NORMAL, VERTEX_INDEXED_8);
  GXSetVtxAttrFmt(0, (GXAttr)VERTEX_NORMAL, 0, VERTEX_FLOAT, 0);
  GXSetArray((GXAttr)VERTEX_NORMAL, sVertexNormals, sizeof(sVertexNormals[0]));
  GXSetVtxDesc((GXAttr)VERTEX_TEX_COORD, VERTEX_INDEXED_8);
  GXSetVtxAttrFmt(0, (GXAttr)VERTEX_TEX_COORD, 1, VERTEX_FLOAT, 0);
  GXSetArray((GXAttr)VERTEX_TEX_COORD, sVertexTexCoords, sizeof(sVertexTexCoords[0]));

  GXSetChanMatColor(CHANNEL_COLOR_ALPHA_0, toColor(sMaterialColor));
  GXSetChanAmbColor(CHANNEL_COLOR_ALPHA_0, toColor(sAmbientColor));
  GXSetChanMatColor(CHANNEL_COLOR_ALPHA_1, toColor(sSecondMaterialColor));
  GXSetChanAmbColor(CHANNEL_COLOR_ALPHA_1, (GXColor){0x00, 0x00, 0x00, 0x00});
  GXSetTevKColor(GX_TEV_REG_ID_0, (GXColor){0x00, 0x00, 0x00, sReflectionAlpha});
  GXSetTevKColor(GX_TEV_REG_ID_1, (GXColor){0x00, 0x00, 0x00, 0x00});
  GXSetTevKColor(GX_TEV_REG_ID_2, (GXColor){0x00, 0x00, 0x00, 0x00});
  GXSetTevKColor(GX_TEV_REG_ID_3, (GXColor){0x00, 0x00, 0x00, 0x00});

  GXSetCullMode(0);
  GXSetNumChans(1);
  GXSetChanCtrl(CHANNEL_COLOR_ALPHA_0, 0, 0, 0, 1, 2, 1);

  nw4r::g3d::ResMdl model = mModel->getResMdl();
  retainResourceDiagnostics();
  model.GetResMatNumEntries();
  nw4r::g3d::ResTexObj textures = model.GetResMat(0).GetResTexObj();
  GXTexObj* texture = textures.GetTexObj((GXTexMapID)0);
  GXInitTexObjWrapMode(texture, 2, 2);
  GXInitTexObjLOD(texture, 1, 1, 0.0f, 10.0f, 0.0f, 0, 0, 0);
  GXLoadTexObj(texture, 0);
  if (sHasReflection) {
    texture = textures.GetTexObj((GXTexMapID)1);
    GXInitTexObjWrapMode(texture, 1, 1);
    GXInitTexObjLOD(texture, 1, 1, 0.0f, 10.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(texture, 1);
  }

  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, TEX_MATRIX_0, 0, POST_MATRIX_IDENTITY);
  GXLoadTexMtxImm(sTextureMtx.mtx, TEX_MATRIX_0, 1);
  if (sHasReflection) {
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(1, 0, 1, TEX_MATRIX_1, 1, POST_MATRIX_0);
    GXLoadTexMtxImm(sReflectionMtx.mtx, POST_MATRIX_0, 0);
  }

  GXSetNumTevStages(1);
  GXSetNumIndStages(0);
  GXSetTevDirect(0);
  GXSetTevSwapMode(0, 0, 0);
  GXSetTevOrder(0, 0, 0, CHANNEL_COLOR_ALPHA_0);
  GXSetTevKColorSel(GX_TEV_STAGE_ID_0, 12);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 12, 8, 10, 15);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  GXSetTevKAlphaSel(GX_TEV_STAGE_ID_0, 28);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 4, 5, 7);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  if (sHasReflection) {
    GXSetNumTevStages(2);
    GXSetTevDirect(1);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevOrder(1, 1, 1, CHANNEL_COLOR_ALPHA_0);
    GXSetTevKColorSel(GX_TEV_STAGE_ID_1, 28);
    GXSetTevColorIn(GX_TEV_STAGE_ID_1, 15, 8, 14, 0);
    GXSetTevColorOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
    GXSetTevKAlphaSel(GX_TEV_STAGE_ID_1, 28);
    GXSetTevAlphaIn(GX_TEV_STAGE_ID_1, 0, 7, 7, 7);
    GXSetTevAlphaOp(GX_TEV_STAGE_ID_1, 0, 0, 0, 1, 0);
  }

  GXSetAlphaCompare(6, 0x80, 0, 3, 0xff);
  GXSetDstAlpha(1, 0);
  GXSetZMode(1, 3, 1);
  GXSetZCompLoc(0);
  GXSetBlendMode(0, 4, 5, 3);

  SceneDrawer** scene = &lbl_1_bss_4168;
  s8 screen = (*scene)->mScreen->mIdx;
  manager = getCoinManager();
  CameraManager* cameras = CameraManager::spInstance;
  u8 playerId = cameras->mSortedCameras[screen]->getPlayerId();
  bool isLocal = UI::getRaceConfig()->mRaceScenario.mPlayers[playerId].mPlayerType ==
                 System::RaceConfig::Player::TYPE_REAL_LOCAL;
  count = manager->getCoinCount();
  for (u8 i = 0; i < count; i++) {
    bool visible;
    ObjBattleCoin* coin = manager->getCoin(i);
    visible = coin->mIsVisible;
    if (coin->getClipInfo()) {
      visible = visible && !coin->getClipInfo()->isClipped(screen);
    }
    if (!visible) {
      continue;
    }
    EGG::Matrix34f viewMtx;
    EGG::Matrix34f mtx;
    matrixElements = &mtx.mtx[0][0];
    u32 spin = asSpin(coin->mSpin);
    if (spin < sSpinCount && !(isLocal && coin->isBeingCollectedBy(playerId))) {
      const f32* from = &sSpinMatrices[spin].mtx[0][0];
      for (int j = 0; j < 12; ++j) {
        matrixElements[j] = from[j];
      }
      mtx.setBase(3, coin->mPosition);
    } else {
      const EGG::Vector3f& rotation = coin->getRotation();
      const EGG::Vector3f& position = coin->mPosition;
      const EGG::Vector3f& scale = coin->mScale;
      EGG::Matrix34f& transform = mtx;
      transform.makeSRT(scale, rotation, position);
    }
    view.multiplyTo(mtx, viewMtx);
    GXLoadPosMtxImm(viewMtx.mtx, 0);
    EGG::Matrix34f normalMtx;
    viewMtx.inverseTransposeTo(normalMtx);
    GXLoadNrmMtxImm(normalMtx.mtx, 0);
    if (sHasReflection) {
      EGG::Matrix34f reflectionMtx = normalMtx;
      reflectionMtx.mtx[0][3] = reflectionMtx.mtx[1][3] = reflectionMtx.mtx[2][3] = 0.0f;
      reflectionMtx.multiplyTo(sReflectionRotation, reflectionMtx);
      GXLoadTexMtxImm(reflectionMtx.mtx, TEX_MATRIX_1, 0);
    }
    GXCallDisplayList(sDisplayList, sDisplayListSize);
  }
}

void ObjBattleCoin::doNothing() {}

void ObjBattleCoin::updateShadow() {
  if (!mShadowModel) {
    return;
  }
  f32 angle = mSpin < sSpinCount ? 3.1415927f * (2.0f * mSpin) / sSpinCount : getRotation().y;
  f32 sin = nw4r::math::SinFIdx(40.743664f * angle);
  f32 cos = nw4r::math::CosFIdx(40.743664f * angle);
  EGG::Matrix34f mtx;
  mtx(0, 0) = cos;
  mtx(0, 1) = 0.0f;
  mtx(0, 2) = sin;
  f32 x = mPosition.x;
  mtx(0, 3) = x;
  mtx(1, 0) = 0.0f;
  mtx(1, 1) = 1.0f;
  mtx(1, 2) = 0.0f;
  mtx(1, 3) = mPosition.y;
  mtx(2, 0) = -sin;
  mtx(2, 1) = 0.0f;
  mtx(2, 2) = cos;
  mtx(2, 3) = mPosition.z;
  mShadowModel->setMtx(mtx);
}

void ObjBattleCoin::updateShadowScale() {
  if (mShadowModel) {
    f32 z = mScale.z;
    f32 y = mScale.y;
    f32 x = mScale.x;
    mShadowModel->setScale(EGG::Vector3f(sShadowScale * x, sShadowScaleY * y, sShadowScale * z));
  }
}

u32 ObjBattleCoin::getPropertiesBitfield() {
  return mIdx == 0 ? PROPERTY_DEBUG_DRAW | PROPERTY_4 : PROPERTY_4;
}

void ObjBattleCoin::onNormalCollision(Kart::KartObjectProxy* kart) {}

KartReaction ObjBattleCoin::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                        ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (isOnGround() && kart) {
    u8 idx = mIdx;
    u8 playerId = kart->getPlayerIdx();
    Battle::CoinManager::spInstance->touchCoin(playerId, idx);
    System::RaceManager::spInstance->players[playerId]->kpadPlayer->requestRumble(0x29, true, 1.0f);
  }
  return kartReaction;
}

ItemReaction ObjBattleCoin::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                            ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  return itemReaction;
}
