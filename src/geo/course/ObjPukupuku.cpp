#define EGG_VECTOR3F_DESTRUCTOR
#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"

/// A Cheep Cheep that swims in circles around the place where it was put.
class ObjPukupuku : public ObjectCollidable {
public:
  explicit ObjPukupuku(const System::MapdataGeoObj& gobj);
  virtual ~ObjPukupuku();

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual u32 getDrawPriority() const {
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::CHAIN_CHOMP_ROULETTE) {
      return 5;
    }
    return 12;
  }
  virtual bool vfEc() { return true; }
  virtual void loadAnimations() {
    const char* names[] = {"swim"};
    AnmType types[] = {ANM_TYPE_CHR};
    u8 blends[] = {false};
    linkAnimations(names, types, 1, blends);
  }

private:
  enum State { STATE_SWIM, STATE_REST };
  enum Phase { PHASE_ENTER, PHASE_RUN };

  void setState(s32 state);

  static u32 sCount;

  u32 mIndex;              // 0xb0
  EGG::Vector3f mHome;     // 0xb4
  f32 mPitch;              // 0xc0
  f32 mYaw;                // 0xc4
  f32 mYawSpeed;           // 0xc8
  EGG::Vector3f mVelocity; // 0xcc
  bool mTurnsRight;        // 0xd8
  bool mIsReturning;       // 0xd9, too far from its home
  u8 mIsRising;          // 0xda
  s32 mState;              // 0xdc
  u32 mPhase;              // 0xe0
  u32 mTimer;              // 0xe4
};
static_assert(sizeof(ObjPukupuku) == 0xe8);

using namespace Field;

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f lbl_802A4148; // ez
}
extern EGG::Vector3f RKSystem_ey;

static f32 sMaxDistance = 1000.0f;
static f32 sTurnDistance = 500.0f;
static f32 sMaxHeight = 400.0f;
static f32 sPitchRate = 0.008f;
static f32 sYawRate = 0.05f;
static f32 sSpeedRate = 0.005f;
static f32 sPitch = 0.3f;
static f32 sYawSpeed = 0.01f;
static f32 sSpeed = 3.5f;
static u32 sSwimFrames = 800;
static u32 sRestFrames = 120;
static f32 sAnimationRate = 0.6f;

u32 ObjPukupuku::sCount;
static EGG::Vector3f sGravity(0.0f, -2.0f, 0.0f);
static EGG::Vector3f sBuoyancy(0.0f, 2.01f, 0.0f);
inline EGG::Vector3f::~Vector3f() {}

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Mathf::sqrt(v.squaredLength()); }

static inline f32 interpolate(f32 from, f32 to, f32 t) { return from * (1.0f - t) + to * t; }

ObjPukupuku::ObjPukupuku(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x76\x83\x4e\x83\x76\x83\x4e") { // "pukupuku"
  mIndex = sCount;
  sCount++;
}

ObjPukupuku::~ObjPukupuku() { sCount--; }

void ObjPukupuku::onStart() {
  setVisible(true);
  mPitch = 0.0f;
  mYaw = 0.0f;
  mTurnsRight = true;
  mIsReturning = false;
  mIsRising = (mIndex & 1) ^ 1;
  mVelocity = lbl_802A4100;

  EGG::Vector3f offset = Vec3_scale(lbl_802A4148, sTurnDistance);
  EGG::Matrix34f mtx;
  mtx.makeR(EGG::Vector3f(mIndex, mIndex + 1, mIndex + 2));
  f32 z = mGobj->getData()->translation.z;
  f32 y = mGobj->getData()->translation.y;
  f32 x = mGobj->getData()->translation.x;
  mHome.set(x, y, z);
  offset = mtx.multVector(offset);
  setPosition(Vec3_add(mHome, offset));
  setState(STATE_SWIM);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

void ObjPukupuku::update() {
  while (true) {
    if (mState == STATE_SWIM) {
      if (mPhase == PHASE_ENTER) {
        mTimer = 0;
        if (sSwimFrames <= mTimer) {
          setState(STATE_REST);
        }
        mPhase = PHASE_RUN;
      } else if (mPhase == PHASE_RUN) {
        // Goes up and down
        f32 pitch;
        if (mIsRising) {
          if (mHome.y + sMaxHeight < mPosition.y) {
            pitch = sPitch;
            mIsRising = false;
          } else {
            pitch = -sPitch;
          }
        } else {
          if (mPosition.y < mHome.y - sMaxHeight) {
            pitch = -sPitch;
            mIsRising = true;
          } else {
            pitch = sPitch;
          }
        }

        // Turns back when it is far from its home
        if (sTurnDistance <= getLength(VEC3_sub(mHome, mPosition))) {
          if (!mIsReturning) {
            EGG::Vector3f toHome = VEC3_sub(mHome, mPosition);
            EGG::Vector3f side = VEC3_fromCross(RKSystem_ey, toHome);
            updateMatrix();
            mTurnsRight = 0.0f <= side.dot(getColumn(mTransform, 2));
            mIsReturning = true;
          }
        } else {
          mIsReturning = false;
        }
        if (mIsReturning) {
          if (mTurnsRight) {
            mYawSpeed = interpolate(mYawSpeed, -sYawSpeed, sYawRate);
          } else {
            mYawSpeed = interpolate(mYawSpeed, sYawSpeed, sYawRate);
          }
        } else {
          mYawSpeed = interpolate(mYawSpeed, 0.0f, sYawRate);
        }
        mPitch = interpolate(mPitch, pitch, sPitchRate);
        mYaw += mYawSpeed;

        EGG::Matrix34f mtx;
        mtx.makeR(EGG::Vector3f(mPitch, mYaw, 0.0f));
        setTransform(mtx);
        EGG::Vector3f forward = getColumn(mtx, 2);
        f32 speed = interpolate(getLength(mVelocity), sSpeed, sSpeedRate);
        mVelocity = Vec3_add(Vec3_add(Vec3_scale(forward, speed), sGravity), sBuoyancy);
        setPosition(Vec3_add(mPosition, mVelocity));

        EGG::Vector3f toHome = VEC3_sub(mHome, mPosition);
        if (sMaxDistance < getLength(toHome) && !toHome.isSmall()) {
          toHome.normalise2();
          toHome *= sMaxDistance;
          setPosition(VEC3_sub(mHome, toHome));
        }

        f32 rate = sAnimationRate * getLength(mVelocity) / sSpeed;
        mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
        mTimer++;
        if (sSwimFrames <= mTimer && !mIsReturning) {
          setState(STATE_REST);
        }
        return;
      }
    } else if (mState == STATE_REST) {
      if (mPhase == PHASE_ENTER) {
        mTimer = 0;
        if (sRestFrames <= mTimer) {
          setState(STATE_SWIM);
        }
        mPhase = PHASE_RUN;
      } else if (mPhase == PHASE_RUN) {
        mYawSpeed = interpolate(mYawSpeed, 0.0f, sYawRate);
        mYaw += mYawSpeed;

        EGG::Matrix34f mtx;
        mtx.makeR(EGG::Vector3f(mPitch, mYaw, 0.0f));
        setTransform(mtx);
        EGG::Vector3f forward = getColumn(mtx, 2);
        f32 speed = interpolate(getLength(mVelocity), 0.0f, sSpeedRate);
        mVelocity = Vec3_add(Vec3_add(Vec3_scale(forward, speed), sGravity), sBuoyancy);
        setPosition(Vec3_add(mPosition, mVelocity));

        EGG::Vector3f toHome = VEC3_sub(mHome, mPosition);
        if (sMaxDistance < getLength(toHome) && !toHome.isSmall()) {
          toHome.normalise2();
          toHome *= sMaxDistance;
          setPosition(VEC3_sub(mHome, toHome));
        }

        f32 rate = sAnimationRate * getLength(mVelocity) / sSpeed;
        mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
        mTimer++;
        if (sRestFrames <= mTimer) {
          setState(STATE_SWIM);
        }
        return;
      }
    } else {
      return;
    }
  }
}

void ObjPukupuku::setState(s32 state) {
  mState = state;
  mPhase = PHASE_ENTER;
  mTimer = 0;
}
