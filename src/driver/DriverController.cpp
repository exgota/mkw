#define EGG_VECTOR3F_DESTRUCTOR
#define ANM_HOLDER_FRAME_OUTLINE // the linker kept another file's copies of them
#include <rk_types.h>
#include <stddef.h>
#include <nw4r/math/mathTypes.hpp>
#include "enemy/AI.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartInput.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartSettings.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"
#include "model/ModelDirector.hpp"
#include "system/KPadController.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"
#include <nw4r/g3d/g3d_checks.hpp>
#include <nw4r/g3d/g3d_resanmchr.hpp>
#include <nw4r/g3d/g3d_resmat.hpp>
#include <nw4r/g3d/g3d_resnode.hpp>
#include <rk_types.h>

namespace Item {

// The constants of this file start with 0 and 1, left over from a header function that the linker
// dropped. This copy does the same: it is weak, so the linker keeps the one in ItemObj.cpp.
__declspec(weak) void ItemObj::setLastPos(const EGG::Vector3f& pos) {
  mLastPos = pos;
  mUp.x = 0.0f;
  mUp.y = 1.0f;
  mUp.z = 0.0f;
  mFlags78 |= FLAG78_THROWN;
  if (mLightModel) {
    mLightModel->setVisible(!(mFlags78 & FLAG78_NO_BALLOON));
  }
}

} // namespace Item

extern "C" {
const char* lbl_1_data_1FDB8 = "mii_color";
const char* lbl_1_data_1FDBC = "mii_skin";
}

template <typename T, u32 N>
inline u32 arrayCount(const T (&)[N]) { return N; }

struct AnimationInfo {
    const char* bikeName;
    const char* kartName;
    bool isSkipped;
    s32 type;
    s32 expression;
    u8 flags;
};
static const AnimationInfo sAnimationInfos[41] = {
    {"drive", 0, false, 0, 3, 0x0f},
    {"dash", 0, false, 0, 7, 0x0f},
    {"drift_l", 0, false, 0, 7, 0x53},
    {"drift_r", 0, false, 0, 7, 0x63},
    {"wheelie", 0, false, 0, 7, 0x0f},
    {"wait2", "wait", false, 0, 3, 0x0f},
    {"back", 0, false, 0, 8, 0x40},
    {"wait", 0, false, 0, 3, 0x0f},
    {"1st", 0, false, 0, 1, 0x40},
    {"good", 0, false, 0, 2, 0x40},
    {"bad", 0, true, 0, 4, 0x40},
    {"wink", 0, false, 3, 3, 0x00},
    {"damage", 0, true, 3, 0, 0x00},
    {"bad", 0, true, 3, 4, 0x00},
    {"bad2", 0, false, 3, 5, 0x00},
    {"drift", 0, false, 3, 7, 0x00},
    {"right", 0, false, 3, 8, 0x00},
    {"left", 0, false, 3, 9, 0x00},
    {"right", 0, false, 2, 8, 0x00},
    {"left", 0, false, 2, 9, 0x00},
    {"gut", 0, false, 0, 2, 0x40},
    {"throw_f", 0, false, 0, 10, 0x40},
    {"throw_f_ed", 0, false, 0, 10, 0x40},
    {"throw_b", 0, false, 0, 11, 0x40},
    {"fire_f", 0, false, 0, 3, 0x40},
    {"fire_b", 0, false, 0, 3, 0x40},
    {"damage", 0, true, 0, 0, 0x40},
    {"jump_ed", 0, false, 0, 3, 0x0f},
    {"sjump_ed", 0, false, 0, 3, 0x0f},
    {"jump_st", 0, false, 0, 3, 0x0f},
    {"sjump_st", 0, false, 0, 3, 0x0f},
    {"sjump_sa", 0, false, 0, 3, 0x00},
    {"sjump_sb", 0, false, 0, 3, 0x00},
    {"sjump_sc", 0, false, 0, 3, 0x00},
    {"sjump_ma", 0, false, 0, 3, 0x00},
    {"sjump_mb", 0, false, 0, 3, 0x00},
    {"sjump_mc", 0, false, 0, 3, 0x00},
    {"sjump_la", "sjump_a", false, 0, 3, 0x00},
    {"sjump_lb", "sjump_b", false, 0, 3, 0x00},
    {"sjump_lc", "sjump_c", false, 0, 3, 0x00},
    {"jump", 0, false, 0, 6, 0x43},
};
static const s32 sBlinkIntervals[] = {10, 10, 30, 50, 80, 90, 100, 130, 170, 190, 270};
static const s32 sTable5BC[3] = {5, 25, 35};
static const s32 sTable5C8[3] = {0, 25, 50};
static const f32 sTable5D4[3] = {0.75f, 0.7f, 0.65f};
static const f32 sTable5E0[3] = {0.7f, 0.7f, 0.75f};
static const u8 sTable5EC[4][3] = {{0, 1, 0}, {1, 0, 0}, {1, 0, 0}, {0, 0, 1}};
static const s16 sTable5F8[8][60] = {
    {-23, -66, 29, 63, 45, 8, -40, 14, -9, -3, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {64, 90, 51, -8, -68, -48, -15, 11, 8, -4, -11, -7, -4, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {35, 51, 32, -3, -24, -36, -36, -31, -22, -14, -7, 2, 8, 12, 15, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {22, -3, -25, -40, -42, -36, -25, -14, 1, 16, 20, 17, 13, 5, -4, -8, -5, -2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {14, 28, 29, 16, 1, -16, -24, -29, -27, -21, -16, -10, -6, -2, -2, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {13, -15, -32, -40, -40, -28, -14, 0, 12, 19, 21, 15, 7, -2, -8, -9, -7, -2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {-44, -69, -63, -45, -31, -21, -15, -11, -9, -6, -4, -2, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {19, 16, 15, 13, 10, 7, 2, -3, -7, -10, -11, -12, -12, -13, -13, -13, -13, -12, -12, -11, -11, -10, -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

static u32 sBlinkIntervalCount = arrayCount(sBlinkIntervals);
static EGG::Vector3f sVec10(-0.7f, -0.3f, -1.0f);
static EGG::Vector3f sVec28(-0.3f, -0.1f, -0.01f);
static EGG::Vector3f sVec40(0.01f, 0.01f, 0.01f);
static EGG::Vector3f sVec58(1.0f, 1.0f, 1.0f);
static EGG::Vector3f sVec70(1.0f, 1.0f, 1.0f);
static EGG::Vector3f sVecB0[4] = {
    EGG::Vector3f(0.96f, 0.95f, 0.95f), EGG::Vector3f(0.96f, 0.0f, 0.95f),
    EGG::Vector3f(0.96f, 0.0f, 0.95f), EGG::Vector3f(0.99f, 0.0f, 0.98f)};
static EGG::Vector3f sVec110[4] = {
    EGG::Vector3f(1.0f, 0.6f, 0.1f), EGG::Vector3f(0.15f, 0.15f, 0.5f),
    EGG::Vector3f(1.5f, 1.5f, 1.5f), EGG::Vector3f(6.0f, 6.0f, 1.5f)};
static EGG::Vector3f sVec170[4] = {
    EGG::Vector3f(0.5f, 0.1f, 0.3f), EGG::Vector3f(0.3f, 0.01f, 0.3f),
    EGG::Vector3f(0.1f, 0.01f, 0.15f), EGG::Vector3f(3.0f, 0.01f, 0.1f)};
static const char* sBoneNames[36];
static const int sLastPose = 15;
static const f32 sLookLimit = 70.0f;

// Chooses the animation and the face of a driver, every frame of a race.
// Some names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Driver/DriverController.hpp


struct DriverController;
struct DriverFace;
struct MiiHeadsModel;

extern "C" {
extern bool isBattle__11RaceGlobals;
// The constants of the whole original file

s32 PlayerPointers_isBike(DriverController* self);
s32 PlayerPointers_getVehicle(DriverController* self);
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager* self, s32 stage);
bool PlayerModel_setAnimation(DriverController* self, u32 anm, s32 flag, f32 blendStep);
void MiiHeadsModel_setExpression(MiiHeadsModel* self, s32 expression);
s32 fn_1_27CBF0(u8 playerId);
void fn_1_80C90(DriverController* self, s32 animation, bool force, bool blend);
void fn_1_2B6690(DriverFace* self, s32 expression);
void fn_1_2C16AC(DriverController* self);
}

enum { NO_ANM = 0xff, NO_FACE_ANM = 0xff };

struct AnmParam {
  u8 _00[0x10];
  s32 expression; // 0x10
  u8 _14[4];
};

struct Constants {
  f32 zero;             // 0x000
  f32 one;              // 0x004
  u8 _008[0x1b8 - 0x8];
  AnmParam anmParams[(0x9b8 - 0x1b8) / 0x18]; // 0x1b8
  u8 _9a8[0x9b8 - 0x1b8 - (0x9b8 - 0x1b8) / 0x18 * 0x18];
  f32 _9b8;
  f32 _9bc;
  u8 _9c0[0xa58 - 0x9c0];
  f32 _a58;
  f32 _a5c;
  f32 _a60;
  f32 _a64;
  f32 _a68;
  f32 _a6c;
  f32 _a70;
  f32 _a74;
  f32 _a78;
  f32 _a7c;
};

static inline const Constants* getConstants() {
  const Constants* constants = 0;
  return constants;
}
struct FaceDriver {
  u8 _00[0x6c];
  ModelDirector* model; // 0x6c
};

/// Moves the eyes and the mouth of a driver
struct DriverFace {
  void set(s32 newState, s32 newTimer) {
    timer = newTimer;
    state = newState;
  }
  ModelDirector* getModel() { return driver->model; }
  void startBlink(const Constants* k);

  FaceDriver* driver; // 0x00
  s32 state;          // 0x04
  s32 timer;          // 0x08
};

/// Something that a driver does with the body while driving
struct DriverMotion {
  bool isStarting() const { return state == 6 && timer < 3; }
  void start(s32 newState, s32 _8, f32 newWeight) {
    if (timer >= 60) {
      _11 = false;
    }
    timer = 0;
    state = newState;
    _08 = _8;
    weight = newWeight;
    _10 = false;
  }

  s32 state;  // 0x00
  s32 timer;  // 0x04
  s32 _08;    // 0x08
  f32 weight; // 0x0c
  bool _10;   // 0x10
  bool _11;   // 0x11
};

static inline bool isInRange(u16 anm, u32 first, u32 last) { return anm >= first && anm <= last; }
static inline bool isTrickAnm(u16 anm) {
  return isInRange(anm, 2, 4) || (isInRange(anm, 20, 40) && anm != 22 && anm != 29);
}
static inline bool isBoostAnm(u16 anm) { return isInRange(anm, 1, 4); }
static inline bool isLandAnm(u16 anm) { return anm == 27 || anm == 28; }

/// The turn and the place of a bone
struct BonePose {
  BonePose();
  ~BonePose();

  Quaternion rotation;
  nw4r::math::VEC3 translation;
};

struct DriverController : public Kart::KartObjectProxy {
  DriverController();

  bool isBike() { return PlayerPointers_isBike(this) == 1; }
  bool canWheelie() {
    if (!isBike()) {
      return false;
    }
    s32 vehicle = PlayerPointers_getVehicle(this);
    if (vehicle == 0x1a || vehicle == 0x1d || vehicle == 0x23) {
      return false;
    }
    return true;
  }
  bool isBoosting() {
    return (kartState()->field(0) & (1 << Kart::KART_FLAG_BOOST | 1 << Kart::KART_FLAG_RAMP_BOOST)) ||
           kartState()->on(Kart::KART_FLAG_STH_65);
  }
  bool isWheelieBlocked() {
    bool isBlocked = kartState()->on(Kart::KART_FLAG_IN_CANNON);
    if (isBlocked) {
      isBlocked = !canWheelie();
    }
    return isBlocked;
  }
  bool isWinDemo() { return (ai()->mFlags & 8) != 0; }
  bool isSlow(const Constants* k) { return getVehicleSpeed() < -6.0f; }
  Enemy::AI* ai() { return (Enemy::AI*)kartEnemy(); }
  bool isStickCentered(const Constants* k) {
    f32 x = ai()->getStick().x;
    return x * x < 0.040000003f;
  }
  bool isDrifting() {
    return kartState()->field(0) & (1 << Kart::KART_FLAG_STICK_LEFT | 1 << Kart::KART_FLAG_STICK_RIGHT);
  }
  bool isHopping() { return kartMove()->getAppliedHopStickX() != 0; }
  System::KPadPlayer* getPad() { return System::RaceManager::spInstance->getPlayer(getPlayerIdx())->kpadPlayer; }
  bool isLookingBack(const Constants* k) {
    System::KPadPlayer* pad = getPad();
    bool isBack = (isSlow(k) && kartState()->on(Kart::KART_FLAG_BRAKE) && !kartState()->on(Kart::KART_FLAG_ACCELERATE)) ||
                  (ai()->mFlags & 2) || _6d8 > 0;
    if (pad->mRaceInputState.mButtons & 0x20) {
      _14++;
    } else {
      _14 = 0;
    }
    return isBack && !isBoosting();
  }
  bool isFinished(u8 playerId) {
    if (isBattle__11RaceGlobals) {
      return isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, 4) &&
             kartState()->on(Kart::KART_FLAG_VANISH_TRIGGERED);
    }
    return System::RaceManager::spInstance->getPlayer(playerId)->hasFinished();
  }
  bool isLanded() { return isLandAnm(anm) && isActiveAnmDone(); }
  bool isTurning() { return kartState()->on(57) && isDrifting(); }
  AnmHolder* getActiveAnm() { return model->getAnmDirector()->getActive(ANM_TYPE_CHR); }
  bool isActiveAnmDone() { return getActiveAnm()->isDone(); }

  u8 _0c[0x10 - 0xc];
  bool _10;           // 0x10
  s32 _14;            // 0x14, frames that the player looks back
  s32 _18;            // 0x18
  s32 _1c;            // 0x1c

  virtual ~DriverController(); // vtable at 0x20
  virtual void init();
  virtual void calcAnm();
  virtual void vf14();
  virtual void vf18();
  virtual void startTrick(u32 variant, u32 trick);
  virtual bool vf20();
  virtual u32 vf24();

  u8 _24[0x4d - 0x24];
  bool _4d;             // 0x4d
  bool _4e;             // 0x4e
  bool _4f;             // 0x4f
  u8 _50[0x58 - 0x50];
  f32 _58;              // 0x58
  f32 _5c;              // 0x5c
  f32 _60;              // 0x60
  f32 _64;              // 0x64
  u32 _68;              // 0x68
  ModelDirector* model; // 0x6c
  u8 _70[0xb4 - 0x70];
  bool _b4;             // 0xb4
  u8 _b5[0xf4 - 0xb5];
  u16 _f4;              // 0xf4
  u16 nextAnm;          // 0xf6
  u8 _f8[0xfa - 0xf8];
  u16 anm;              // 0xfa
  u8 _fc[0x100 - 0xfc];
  MiiHeadsModel* volatile mii; // 0x100
  u8 _104[0x144 - 0x104];
  bool _144;            // 0x144
  u8 _145[0x175 - 0x145];
  u8 eyeAnms[0x29];     // 0x175
  u8 mouthAnms[0x29];   // 0x19e
  u8 _1c7[0x1c8 - 0x1c7];
  u16 eyeAnm;           // 0x1c8
  u16 mouthAnm;         // 0x1ca
  u8 _1cc[0x2b4 - 0x1cc];
  bool isLooking;       // 0x2b4
  u8 _2b5[0x2c0 - 0x2b5];
  s32 forcedExpression; // 0x2c0
  DriverFace* face;     // 0x2c4
  u8 _2c8[0x2d8 - 0x2c8];
  s32 _2d8;             // 0x2d8
  s32 _2dc;             // 0x2dc
  s32 _2e0;             // 0x2e0
  u8 _2e4[0x358 - 0x2e4];
  EGG::Vector3f _358[4];
  EGG::Vector3f _388[4];
  u8 _3b8[0x3f4 - 0x3b8];
  EGG::Vector3f _3f4[15];
  u8 _4a8[0x4ac - 0x4a8];
  DriverMotion* motion; // 0x4ac
  f32 motionWeight;     // 0x4b0
  u8 _4b4[0x500 - 0x4b4];
  BonePose _500[2];
  u8 _538[0x6d8 - 0x538];
  s32 _6d8;             // 0x6d8
  s32 _6dc;             // 0x6dc
  s32 _6e0;             // 0x6e0
};
static_assert(sizeof(DriverController) == 0x6e4);

struct DriverControllerBike : public DriverController {
  DriverControllerBike();
  virtual ~DriverControllerBike();
  virtual void init();
  virtual void vf14();
  virtual bool vf20();
  virtual u32 vf24();
};

inline void DriverFace::startBlink(const Constants* k) {
  ModelDirector* model = getModel();
  if (model->getAnmDirector()->hasActive((AnmType)2)) {
    model->getAnmDirector()->stop((AnmType)2);
  }
  FaceDriver* d = driver;
  if (d->model->getAnmDirector()->getAnm(11)->mType != -1) {
    d->model->getAnmDirector()->play(11, 0.0f, 1.0f);
  }
  timer = 0;
  state = 3;
}


static inline f32 clamp(f32 v,f32 a,f32 b) {return v<a?a:v>b?b:v;}
static inline f32 interpolate(f32 x,f32 x0,f32 x1,f32 y0,f32 slope) {
    x1-=x0;
    return 0.0f==x1?y0:y0+slope*(x-x0)/x1;
}
static inline f32 scaled(f32 x,f32 x0,f32 x1,f32 y0,f32 y1) {
    return clamp(interpolate(x,x0,x1,y0,y1-y0),y0,y1);
}
static inline f32 lerp(f32 a,f32 b,f32 t){return a+(b-a)*t;}

// ==== 01
namespace p01 {
// Driver expression / blink / bone controller.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW): Driver/DriverManager.hpp.


struct AnmHolder {
  virtual f32 getFrameCount() const = 0; // +0x08
  virtual f32 getFrame() const = 0;      // +0x0C
  inline bool isFinished() const {
    return getFrame() >= getFrameCount();
  }
};

struct AnmEntry {
  u32 f00;
  s32 mType; // +0x04 (-1 if invalid)
};

struct AnmDirector {
  AnmEntry* getAnm(u16 idx);
  AnmHolder* getActive(u32 type) const;
  bool hasActive(u32 type) const;
  void play(u16 idx, f32 frame, f32 rate);
  void stop(u32 type);
};

struct DriverModel {
  u8 _00[0x28];
  AnmDirector* mAnmDirector; // +0x28
};

struct DriverOwner {
  u8 _00[0x6C];
  DriverModel* mModel; // +0x6C
};

struct KartStateStub {
  u32 f00;
  u32 b0; // +0x04
  u32 b1; // +0x08
  u32 b2; // +0x0C
};

struct KartPointersStub {
  u32 f00;
  KartStateStub* state; // +0x04
};

struct KartEnemyStub {
  u8 _00[0x1C];
  u32 flags1c; // +0x1C
};

struct InputStateStub {
  u8 _00[0x2C];
  u16 buttons2c; // +0x2C
};

struct RaceManagerPlayerStub {
  u8 _00[0x48];
  InputStateStub* inputState; // +0x48
};

struct RaceManagerStub {
  u8 _00[0x08];
  void* random;                    // +0x08
  RaceManagerPlayerStub** players; // +0x0C
};

struct DriverFaceCtrl {
  DriverOwner* mOwner; // +0x00
  s32 mState;          // +0x04
  s32 mBlinkTimer;     // +0x08
};

struct DriverProxyStub {
  KartPointersStub* pointers; // +0x00
  u8 _04[0x10];
  s32 f14;                    // +0x14
  u8 _18[0x6D8 - 0x18];
  s32 f6d8;                   // +0x6D8
};

struct ResNodeData {
  u8 _00[0x10];
  u32 mId; // +0x10
};

struct ResNodeWrap {
  ResNodeData* ptr;
  inline ResNodeWrap() : ptr(0) {}
  inline ResNodeWrap(const ResNodeWrap& o) : ptr(o.ptr) {}
  inline bool IsValid() const { return ptr != 0; }
  inline ResNodeData* get() const { return ptr; }
};

struct BoneCtrl {
  u32 f00;
  u32 f04;
  u32 f08;
  u32 f0C;
  u32 mBoneIdx;          // +0x10
  const char* mBoneName; // +0x14
  ResNodeWrap mNode;     // +0x18
  u32 mNodeId;           // +0x1C
  u8 f20;                // +0x20
};

struct DriverRodata {
  f32 zero;
  f32 one;
  u8 pad[0x590 - 8];
  s32 blinkTable[16];
};

extern "C" {

extern const char lbl_1_data_19CC8[];
extern const char lbl_1_data_19CE8[];
extern RaceManagerStub* spInstance__Q26System11RaceManager;

void Panic(const char* file, int line, const char* msg, ...);
void __dl__FPv(void*);
AnmEntry* getAnm__11AnmDirectorFUs(AnmDirector*, u16);
AnmHolder* getActive__11AnmDirectorCF7AnmType(const AnmDirector*, u32);
bool hasActive__11AnmDirectorCF7AnmType(const AnmDirector*, u32);
void play__11AnmDirectorFUsff(AnmDirector*, u16, f32, f32);
void stop__11AnmDirectorF7AnmType(AnmDirector*, u32);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(const void*);
f32 getVehicleSpeed__Q24Kart15KartObjectProxyFv(void*);
KartEnemyStub* kartEnemy__Q24Kart15KartObjectProxyFv(void*);

} // extern "C"

static inline void playIfValid(DriverOwner* owner, u16 idx, const DriverRodata* ro) {
  if (getAnm__11AnmDirectorFUs(owner->mModel->mAnmDirector, idx)->mType != -1) {
    play__11AnmDirectorFUsff(owner->mModel->mAnmDirector, idx, 0.0f, 1.0f);
  }
}

static inline void stopIfActive(DriverModel* model, u32 type) {
  if (hasActive__11AnmDirectorCF7AnmType(model->mAnmDirector, type)) {
    stop__11AnmDirectorF7AnmType(model->mAnmDirector, type);
  }
}

static inline bool isBelowSpeed(DriverProxyStub* self) {
  return getVehicleSpeed__Q24Kart15KartObjectProxyFv(self) < -6.0f;
}

extern "C" {

// 0x807c6a0c (0x8B)
u8 fn_1_2B6658(u8* self) {
  return *(u8*)(self + 0xD6);
}

// 0x807c6a14 (0xCB)
void fn_1_2B6660(u8* self) {
  *(u8*)(self + 0x4F) = 0;
}

// 0x807c6a20 (0x18B)
void fn_1_2B666C(DriverFaceCtrl* self, DriverOwner* owner) {
  self->mOwner = owner;
  self->mState = 3;
  self->mBlinkTimer = 10;
}

// 0x807c6a38 (0xCB)
void fn_1_2B6684(DriverFaceCtrl* self) {
  self->mState = 12;
}

// 0x807c6a44 (0x2D8B)
void fn_1_2B6690(DriverFaceCtrl* self, s32 state) {
  const DriverRodata* ro = 0;
  if (self->mState == state) {
    return;
  }

  switch (state) {
  case 0:
    playIfValid(self->mOwner, 0xC, ro);
    break;
  case 5:
    if (getAnm__11AnmDirectorFUs(self->mOwner->mModel->mAnmDirector, 0xE)->mType != -1) {
      playIfValid(self->mOwner, 0xE, ro);
      break;
    }
    // fallthrough
  case 4:
    playIfValid(self->mOwner, 0xD, ro);
    break;
  case 1:
  case 2:
  case 3:
  case 6:
  case 7:
  case 10: {
    stopIfActive(self->mOwner->mModel, 3);
    u32 idx = System::RaceManager::spInstance->random2->nextU32(sBlinkIntervalCount);
    self->mBlinkTimer = sBlinkIntervals[idx] + 1;
    break;
  }
  case 8:
  case 11:
    playIfValid(self->mOwner, 0x10, ro);
    break;
  case 9:
    playIfValid(self->mOwner, 0x11, ro);
    break;
  }

  switch (state) {
  case 8:
  case 11:
    playIfValid(self->mOwner, 0x12, ro);
    break;
  case 9:
    playIfValid(self->mOwner, 0x13, ro);
    break;
  default:
    stopIfActive(self->mOwner->mModel, 2);
    break;
  }

  self->mState = state;
}

// 0x807c6d1c (0x148B)
void fn_1_2B6968(DriverFaceCtrl* self) {
  const DriverRodata* ro = 0;
  if (self->mState != 7 && self->mState != 3) {
    return;
  }

  if (self->mBlinkTimer == 0) {
    DriverModel* model = self->mOwner->mModel;
    if (hasActive__11AnmDirectorCF7AnmType(model->mAnmDirector, 3)) {
      AnmHolder* active = getActive__11AnmDirectorCF7AnmType(model->mAnmDirector, 3);
      if (active->isFinished()) {
        u32 idx = System::RaceManager::spInstance->random2->nextU32(sBlinkIntervalCount);
        self->mBlinkTimer = sBlinkIntervals[idx];
      }
    }
  } else {
    if (--self->mBlinkTimer == 0) {
      playIfValid(self->mOwner, 0xB, ro);
    }
  }
}

// 0x807c6e64 (0xA8B)
void fn_1_2B6AB0(DriverFaceCtrl* self) {
  stopIfActive(self->mOwner->mModel, 2);
  DriverOwner* owner = self->mOwner;
  if (getAnm__11AnmDirectorFUs(owner->mModel->mAnmDirector, 0xB)->mType != -1) {
    play__11AnmDirectorFUsff(owner->mModel->mAnmDirector, 0xB,
                             0.0f,
                             1.0f);
  }
  self->mBlinkTimer = 0;
  self->mState = 3;
}

// 0x807c6f0c (0x30B)
bool fn_1_2B6B58(DriverProxyStub* self) {
  bool res = false;
  KartStateStub* st = self->pointers->state;
  if ((st->b1 & 0x02000000) && (st->b0 & 0x01002000)) {
    res = true;
  }
  return res;
}

// 0x807c6f3c (0x150B)
static inline bool isBlockedState(KartStateStub* st) {
  return (st->b0 & 0x80100000) != 0 || (st->b2 & 2) != 0;
}
static inline InputStateStub* getPlayerInput(DriverProxyStub* self) {
  return spInstance__Q26System11RaceManager->players[getPlayerIdx__Q24Kart15KartObjectProxyCFv(self)]->inputState;
}
bool fn_1_2B6B88(DriverProxyStub* self) {
  InputStateStub* inp = getPlayerInput(self);
  bool ok = (((isBelowSpeed(self) && (self->pointers->state->b0 & 2) != 0) && (self->pointers->state->b0 & 1) == 0) ||
             (kartEnemy__Q24Kart15KartObjectProxyFv(self)->flags1c & 2) != 0) ||
            self->f6d8 > 0;
  if ((inp->buttons2c & 0x20) != 0) {
    self->f14++;
  } else {
    self->f14 = 0;
  }
  bool res = false;
  if (ok) {
    KartStateStub* st = self->pointers->state;
    bool blocked = true;
    if ((st->b0 & 0x80100000) == 0 && (st->b2 & 2) == 0) {
      blocked = false;
    }
    if (!blocked) {
      res = true;
    }
  }
  return res;
}

// 0x807c708c (0x28B) | DriverControllerBones::__ct
void DriverControllerBones_construct(u8* self) {
  *(u32*)(self + 0x18) = 0;
  *(u32*)(self + 0xC) = 0;
  *(u32*)(self + 8) = 0;
  *(u32*)(self + 4) = 0;
  *(u32*)self = 0;
  *(u32*)(self + 0x10) = 0x24;
  *(u32*)(self + 0x14) = 0;
}

// 0x807c70b4 (0x40B)
void* fn_1_2B6D00(u8* self, s32 flag) {
  if (self != 0 && flag > 0) {
    __dl__FPv(self);
  }
  return self;
}

// 0x807c70f4 (0x40B) | DriverControllerBones::__dt
void* DriverControllerBones_destroy(u8* self, s32 flag) {
  if (self != 0 && flag > 0) {
    __dl__FPv(self);
  }
  return self;
}

// 0x807c7134 (0x24B) | DriverControllerBones::SetBoneName
void DriverControllerBones_setBoneName(BoneCtrl* self, u32 idx) {
  self->mBoneIdx = idx;
  self->mBoneName = sBoneNames[idx];
  self->f20 = 0;
}

// 0x807c7158 (0x80B) | DriverControllerBones::SetNode
void DriverControllerBones_setNode(BoneCtrl* self, ResNodeWrap node) {
  self->mNode = node;
  if (!node.IsValid()) {
    Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
  }
  self->mNodeId = node.IsValid() ? node.get()->mId : 0;
}

// 0x807c71d8 (0x180B) | DriverMgr::InitiateDriverControllerBoneNames
void DriverMgr_initiateDriverControllerBoneNames() {
  sBoneNames[0] = "skl_root";
  sBoneNames[1] = "leg_l1";
  sBoneNames[2] = "leg_l2";
  sBoneNames[3] = "ankle_l1";
  sBoneNames[4] = "leg_r1";
  sBoneNames[5] = "leg_r2";
  sBoneNames[6] = "ankle_r1";
  sBoneNames[7] = "spin";
  sBoneNames[8] = "arm_l1";
  sBoneNames[9] = "arm_l2";
  sBoneNames[10] = "wrist_l1";
  sBoneNames[11] = "arm_r1";
  sBoneNames[12] = "arm_r2";
  sBoneNames[13] = "wrist_r1";
  sBoneNames[14] = "face_1";
  sBoneNames[15] = "cap1";
  sBoneNames[16] = "mouth_1";
  sBoneNames[17] = "ca_mouth_1";
  sBoneNames[18] = "yo_mouth_1";
  sBoneNames[19] = "tang_1";
  sBoneNames[20] = "tang_2";
  sBoneNames[21] = "tang_3";
  sBoneNames[22] = "tie_1";
  sBoneNames[23] = "wing_l1";
  sBoneNames[24] = "wing_r1";
  sBoneNames[25] = "tail_1";
  sBoneNames[26] = "tail_2";
  sBoneNames[27] = "tail_3";
  sBoneNames[28] = "skirt_1";
  sBoneNames[29] = "d_hair_1";
  sBoneNames[30] = "d_hair_2";
  sBoneNames[31] = "p_hair_1";
  sBoneNames[32] = "p_hair_2";
  sBoneNames[33] = "unknown_1";
  sBoneNames[34] = "unknown_2";
  sBoneNames[35] = "unknown_3";
}

// 0x807c7358 (0xCB)
u32 fn_1_2B6FA4(u32 self) {
  self = *(u32*)((u8*)self + 0x4AC);
  self = *(u8*)((u8*)self + 0x11);
  return (u32)self;
}

} // extern "C"
}

// ==== 02
namespace p02 {
struct Vec3 {
    f32 x,y,z;
    Vec3() {}
    Vec3(f32 a,f32 b,f32 c) { x = a; y = b; z = c; }
    void set(f32 a,f32 b,f32 c) {x=a; y=b; z=c;}
    Vec3& operator=(const Vec3& other) {x=other.x; y=other.y; z=other.z; return *this;}
};
struct Transform {f32 rotation[4];Vec3 translation;};
struct Driver {
    u8 proxy[12]; void* sound;
    bool flag10; u8 pad11[3]; int unk14,unk18,unk1c;
    void* table; void* tico; void* unk28; int timer,timeout,cooldown;
    u8 pad38[8]; u16 animations[3]; u8 pad46[6];
    bool flag4c,left,right,flag4f;
    u32 unk50;
    f32 ratio,frame,unk5c,unk60,unk64;
    void* resource;
    u8 pad6c[0x84];
    u32 count;
    u8 padf4[0x10];
    void* bones;
    u8 pad108[0x3c]; bool enabled[8];
    u8 pad14c[0x15c];
    Vec3 offset;
    bool flag2b4;
    u8 pad2b5[3]; f32 factor;
    int unk2bc,unk2c0;
    void* state;
    int timers[7];
    u8 pad2e4[0x24]; f32 values[14];
    Vec3 direction[2],current[4],previous[4];
    f32 weights[6],angles[6];
    int status[3];
    Vec3 history[15];
    int unk4a8; void* reaction;
    f32 rotation[5];
    u8 pad4c4[0x10]; f32 limits[4];
    u8 pad4e4[0x1c]; Transform transforms[2];
    u8 pad538[0x188]; Vec3 positions[2];
    int timer6d8,duration; void* item;
};
extern "C" {
struct DriverRodata {
    f32 zero;
    f32 one;
    u8 pad[0x9bc - 8];
    f32 c9bc;
    f32 c9c0;
    f32 c9c4;
    f32 c9c8;
    f32 c9cc;
};
extern Vec3 lbl_802A4100;
void __ct__Q24Kart15KartObjectProxyFv(void*);
void __ct__Q23EGG8Vector3fFv();
void __dt__Q23EGG8Vector3fFv();
void __construct_array(void*,void*,void*,u32,u32);
void* __construct_new_array(void*,void*,void*,u32,u32);
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void __dl__FPv(void*);
void* DriverSnd_ct(void*);
void DriverControllerBones_construct();
void DriverControllerBones_destroy();
static inline void initVectors(Vec3* a,int n) {
    __construct_array(a,(void*)__ct__Q23EGG8Vector3fFv,(void*)__dt__Q23EGG8Vector3fFv,12,n);
}
} // extern "C"
} // namespace p02

DriverController::DriverController() : _68(0) {
  using namespace p02;
  Driver* self = (Driver*)this;
    void* snd = __nw__FUl(0x708);
    if (snd) {
        snd = DriverSnd_ct(snd);
    }
    self->sound = snd;
    self->timer = 0;
    self->timeout = 0;
    self->cooldown = 0;
    self->left = false;
    self->right = false;
    self->animations[0] = 0x1d;
    self->animations[1] = 0x29;
    self->animations[2] = 0x1b;
    self->bones = __construct_new_array(__nwa__FUl(0xd90), (void*)DriverControllerBones_construct, (void*)DriverControllerBones_destroy, 0x60, 0x24);


    self->timers[0] = self->timers[1] = 0;
    self->timers[2] = self->timers[3] = 0;
    self->timers[4] = 0;
    self->timers[5] = 0;
    self->timers[6] = 0;
    self->flag10 = false;
    self->unk14 = 0;
    self->frame = 0.0f;
    self->ratio = 1.0f;
    self->unk5c = 0.0f;
    self->unk60 = 0.0f;
    self->unk64 = 0.0f;
    self->timer6d8 = 0;
    self->duration = 0;
    self->item = 0;
    self->offset = lbl_802A4100;
    self->unk2bc = 0;
    self->flag2b4 = false;
    self->factor = 0.7f;
    self->unk2c0 = 12;
    self->unk18 = 0;
    self->unk1c = 0;
    for (int i = 0; i < 8; i++) {
        self->enabled[i] = false;
    }
    self->positions[0] = Vec3(0.0f, 5e+1f, 5e+1f);
    self->positions[1] = Vec3(0.0f, 5e+1f, -5e+1f);
    self->flag4c = false;
    self->flag4f = false;
    self->count = 0;

    self->values[0] = self->values[1] = 0.0f;
    self->values[2] = self->values[3] = 0.0f;
    self->values[4] = self->values[5] = 0.0f;
    self->values[6] = self->values[7] = -9e+1f;
    self->values[8] = self->values[10] = -9e+1f;
    self->values[9] = self->values[11] = 9e+1f;
    self->values[12] = self->values[13] = 0.0f;

    self->direction[0] = lbl_802A4100;
    self->direction[1] = lbl_802A4100;
    for (int i = 0; i < 4; i++) {
        self->current[i] = self->previous[i] = lbl_802A4100;
    }
    self->weights[0] = self->weights[3] = 1.0f;
    self->weights[1] = self->weights[4] = 1.0f;
    self->weights[2] = self->weights[5] = 1.0f;
    self->angles[0] = self->angles[1] = 0.0f;
    self->angles[2] = self->angles[3] = 0.0f;
    self->angles[4] = self->angles[5] = 0.0f;
    self->status[0] = 0;
    self->status[1] = 0;
    self->status[2] = 0;
    for (int i = 0; i < 15; i++) {
        self->history[i].set(0.0f, 0.0f, 0.0f);
    }
    self->unk4a8 = 0;
    self->reaction = 0;
    self->rotation[0] = 0.0f;
    self->rotation[1] = 0.0f;
    self->rotation[2] = 0.0f;
    self->rotation[3] = self->rotation[4] = 0.0f;
    self->limits[0] = self->limits[1] = -9e+1f;
    self->limits[2] = self->limits[3] = 9e+1f;
}

namespace p02 {
extern "C" {
} // extern "C"
} // namespace p02

BonePose::BonePose() {}
BonePose::~BonePose() {}

namespace p02 {
extern "C" {
}
struct BoneResource {
    u32 pad[2];
    int nameOffset;
    u32 id;
    u32 flags;
    u8 pad14[0x48];
    int links[4];
};
struct Bone {
    Bone* parent;
    Bone* child;
    Bone* next;
    Bone* previous;
    u32 unknown;
    const char* name;
    BoneResource* resource;
    u32 flags;
    u8 pad[0x40];
};
extern "C" {
struct Color {
    u8 r,g,b,a;
    Color() {}
    Color(const Color& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};
struct Color4 {u8 r,g,b,a;};
struct Holder { void* obj; int type; };
struct Model { u8 pad[0xc]; void* resource; u32 unk10; Holder* holders[2]; };
struct Material { u8 pad[0xc]; u32 id; };
struct Access { u8 data[0x34]; };
void Panic(const char*, int, const char*, ...);
Material* GetResMat__Q34nw4r3g3d6ResMdlCFPCc(void**, const char*);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(Access*, void*, u32);
void* GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(Access*);
void GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(void**, int, const u32*);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(void**, bool);

static inline u32 materialId(Material* mat) {
    if (!mat) nw4r::g3d::ResMat::failConst(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResMatData>::ref());
    return mat->id;
}
struct ColorArgs { u32 copy; void* resource; void* tev; };
static inline void setModelColor(Model* self, const u32* color, const char* name,
                                 Access& access, ColorArgs& args, int& i, u8*& cursor, bool advance) {
    args.resource = self->resource;
    Material* mat = GetResMat__Q34nw4r3g3d6ResMdlCFPCc(&args.resource,name);
    if (mat) {
        if (advance) cursor = (u8*)self;
        for(i=0; i<2; ++i) {
            u32 id = materialId(mat);
            Holder* holder = advance ? *(Holder**)(cursor + offsetof(Model, holders)) : self->holders[i];
            __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access,holder->type == 1 ? holder->obj : 0,id);
            args.tev = GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
            args.copy = *(u32*)color;
            GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&args.tev,1,&args.copy);
            DCStore__Q34nw4r3g3d14ResMatTevColorFb(&args.tev,false);
            if (advance) cursor += sizeof(Holder*);
        }
    }
}

struct MiiData {u8 pad[0x64]; u32 color; u8 pad68[0x38]; Color second;};
struct Head {u8 pad[0x4c]; MiiData* mii;};
extern void* spInstance__13DriverManager;
Color4 fn_1_27CB84(void*,u32);
}
struct Loader { u64 storage[3]; };
struct Callbacks {
    u8 pad[0xc];
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void reset();
};
struct Blink { Driver* owner; int state,timer; };
struct ModelState {
    int** links;
    u8 pad04[8]; u8* sound;
    u8 pad10[0x5c]; Model* model; Model* second;
    u8 pad74[4]; f32 local[3][4]; bool simple;
    u8 padA9[0xf]; u32 group; Vec3 scale;
    u8 padC8[0x10]; void* models[6]; u32 count;
    u16 idle,next; bool playing; u8 padF9;
    u16 current,previous; bool type; u8 padFF;
    Head* head;
    u8 pad104[0x10]; f32 world[3][4];
    u8 pad144[0x84]; u16 ids[2];
    u8 pad1cc[0xf8]; Blink* blink; u8 pad2C8[0x10];
    int timer; u8 pad2dc[8]; Callbacks* callback;
};
extern "C" {
extern u8* spInstance__Q26System10RaceConfig;
bool isGhost__Q24Kart15KartObjectProxyFv(ModelState*);
void* kartAccessor_44__Q24Kart15KartObjectProxyFv(ModelState*);
void KartBRRESHandle_construct(Loader*,void*,bool,u32);
void KartBRRESHandle_loadDriverBRRES(Loader*,u32,u32);
void KartBRRESHandle_loadDriverModels(Loader*,Model**,Model**,ModelState*);
void KartBRRESHandle_destroy(Loader*,int);
void setSoundActor__13ModelDirectorFPQ25Audio15LinkedRaceActor(Model*,void*);
bool PlayerModel_isMii(ModelState*);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(ModelState*);
Head* MiiHeadsModel___ct_miiIdx_r9_(Head*,u32,Model*,u32,u32,u32,u32);
f32* PlayerPointers_getKartDriverDispParams(ModelState*);
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(void*,Vec3*);
void* getPose__Q24Kart15KartObjectProxyCFv(ModelState*);
void multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(void*,void*,void*);
int PlayerPointers_getVehicleType(ModelState*);
bool isBlendingChr__13ModelDirectorCFv(Model*);
void fn_1_3550F4(void*,int);
int* getAnm__11AnmDirectorFUs(void*,int);
void play__11AnmDirectorFUsff(void*,int,f32,f32);
void fn_1_80C9C(ModelState*,int,int,int);
static inline bool special(u16 id){return id==21||id==23;}
static inline void startIdle(ModelState* s) {
    bool busy=s->playing ? isBlendingChr__13ModelDirectorCFv(s->model) : false;
    if(busy) return;
    fn_1_3550F4(s->sound,0);
    if(getAnm__11AnmDirectorFUs(*(void**)((u8*)s->model+0x28),0)[1]==-1)return;
    s->timer=0;
    s->previous=s->current;
    play__11AnmDirectorFUsff(*(void**)((u8*)s->model+0x28),0,0.0f,1.0f);
    s->ids[0]=255; s->ids[1]=255;
    s->playing=false; s->current=0;
    if(s->callback)s->callback->reset();
    if(special(s->previous) && !special(s->current)) fn_1_80C9C(s,1,0,1);
}
// The colour is stored byte by byte here, which needs the older struct alignment rule.
#pragma push
#pragma legacy_struct_alignment on
void DriverController_loadModels(ModelState* self,u32 player,u32 arg) {
    Access access[2];
    Loader loader;
    Vec3 offset;
    KartBRRESHandle_construct(&loader,kartAccessor_44__Q24Kart15KartObjectProxyFv(self),isGhost__Q24Kart15KartObjectProxyFv(self),player);
    KartBRRESHandle_loadDriverBRRES(&loader,player,arg);
    KartBRRESHandle_loadDriverModels(&loader,&self->model,&self->second,self);
    u8* actor = self->sound;
    if (actor) actor += 0x94;
    setSoundActor__13ModelDirectorFPQ25Audio15LinkedRaceActor(self->model, actor);
    if (self->second) {
        u8* secondActor = self->sound;
        if (secondActor) secondActor += 0x94;
        setSoundActor__13ModelDirectorFPQ25Audio15LinkedRaceActor(self->second, secondActor);
    }
    if(PlayerModel_isMii(self)){
        // Declaration order controls register allocation across the two material loops.
        int character;
        int secondIndex;
        int firstIndex;
        bool type;
        u8* cursor;
        type=*(int*)(spInstance__Q26System10RaceConfig+player*0xf0+0x38)==4;
        Head* head=(Head*)__nw__FUl(0x70);
        if(head) {
            character=self->links[0][2];
            u8 id=getPlayerIdx__Q24Kart15KartObjectProxyCFv(self);
            head=MiiHeadsModel___ct_miiIdx_r9_(head,type,self->model,character-24,getPlayerIdx__Q24Kart15KartObjectProxyCFv(self),self->group,id);
        }
        self->head=head;
        Model* model=self->second;
        if(model){
            ColorArgs secondArgs, firstArgs;
            Color4 first=fn_1_27CB84(spInstance__13DriverManager,head->mii->color);
            setModelColor(model,(u32*)&first,lbl_1_data_1FDB8, access[0], firstArgs, firstIndex, cursor, true);
            Color second=head->mii->second;
            setModelColor(model,(u32*)&second,lbl_1_data_1FDBC, access[1], secondArgs, secondIndex, cursor, false);
        }
        self->models[self->count++]=self->head;
    } else {
        self->head=0;
        Blink* blink=(Blink*)__nw__FUl(12);
        if(blink){blink->owner=(Driver*)self;blink->state=3;blink->timer=10;}
        self->blink=blink;
    }
    f32 z=PlayerPointers_getKartDriverDispParams(self)[1];
    offset.set(0.0f,PlayerPointers_getKartDriverDispParams(self)[0],z);
    makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(self->local,&offset);
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(getPose__Q24Kart15KartObjectProxyCFv(self),self->local,self->world);
    self->idle=0; self->next=0;
    self->type=PlayerPointers_getVehicleType(self)==2;
    if(self->simple) {
        KartBRRESHandle_destroy(&loader,-1);
        return;
    }
    startIdle(self);
    startIdle(self);
    self->previous=0;
    self->scale.x=self->scale.y=self->scale.z=1.0f;
    KartBRRESHandle_destroy(&loader,-1);
}
#pragma pop
}

struct Skeleton {
    u8 pad[0x6c]; Model* model;
    u8 pad70[0x94]; Bone* bones; Bone* root;
    u32 unk10C; u32 count;
    Bone* find(BoneResource* res) {
        if(!res) return 0;
        for(int i=0;i<36;++i) {
            Bone* bone=&bones[i];
            if(bone->resource==res) return bone;
        }
        return 0;
    }
};
extern "C" {
extern const char lbl_1_data_19CE8[],lbl_1_data_19CC8[];
void Panic(const char*,int,const char*,...);
int strcmp(const char*,const char*);
u32 GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(void**);
BoneResource* GetResNode__Q34nw4r3g3d6ResMdlCFi(void**,int);
static inline u32 flags(BoneResource* res) {
    if(!res) Panic(lbl_1_data_19CE8,83,lbl_1_data_19CC8);
    return res?res->flags:0;
}
static inline void getLinked(Bone* bone,int i,BoneResource*& node) {
    ((nw4r::g3d::ResNode*)&bone->resource)->ref();
    BoneResource* res=bone->resource;
    int offset=res->links[i];
    if (offset) {
        node=(BoneResource*)((u8*)res+offset);
        nw4r::g3d::ResNode::checkAlignment(node);
    } else {
        node=0;
    }
}
static inline Bone* getBone(Skeleton* s, int i){return &s->bones[i];}
static inline const char* getName(BoneResource* node){return node->nameOffset?(const char*)node+node->nameOffset:0;}
static inline bool bindNode(Skeleton* self, BoneResource* node,const char* name) {
        bool found=false;
        for(int j=0;j<36;++j) {
            Bone* bone=&self->bones[j];
            if(strcmp(name,bone->name)==0) {
                bone->resource=node;
                bone->flags=flags(node);
                found=true;
                break;
            }
        }
return found;
}
void DriverController_loadBones(Skeleton* self) {
    void* resMdl = self->model->resource;
    u32 numEntries = GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    self->count = 0x21;
    u32 i = 0;
    if (numEntries) for (; i < numEntries; ++i) {
        BoneResource* node = GetResNode__Q34nw4r3g3d6ResMdlCFi(&resMdl, i);
        ((const nw4r::g3d::ResNode*)&node)->ref();
        const char* name = node->nameOffset ? (const char*)node + node->nameOffset : 0;
        bool found = false;
        for (int j = 0; j < 36; ++j) {
            Bone* bone = &self->bones[j];
            if (strcmp(name, bone->name) == 0) {
                bone->resource = node;
                bone->flags = flags(node);
                found = true;
                break;
            }
        }
        if (!found) {
            Bone* bone = &self->bones[self->count++];
            bone->resource = node;
            bone->flags = flags(node);
        }
    }
    // Declared outside the loop: one variable shared by the four links decides the register order.
    BoneResource* node;
    for (int j = 0; j < 36; ++j) {
        Bone* bone = &self->bones[j];
        if (bone->resource) {
            self->root = bone;
            getLinked(bone, 0, node);
            bone->parent = self->find(node);
            getLinked(bone, 1, node);
            bone->child = self->find(node);
            getLinked(bone, 3, node);
            bone->previous = self->find(node);
            getLinked(bone, 2, node);
            bone->next = self->find(node);
        }
    }
    while (self->root->parent) {
        self->root = self->root->parent;
    }
}
}
}

// ==== 03
namespace p03 {
struct NodeData {
    char pad[0x18];
    void* resource;
    char pad1c[0x44];
};
struct Callback {
    u8 pad[12];
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void init();

};
struct TypeObj {
    const void* mName;
    inline explicit TypeObj(const void* n) : mName(n) {}
};
struct Resource {
    virtual bool isType(TypeObj) const;
    u8 pad[0x28];
    void* data;
};
struct TypedResource {
    virtual bool isType(const void**);
};
struct Animation { int unk, id, unk8; Resource* resource; };
struct AnimatedModel { u8 pad[0x28]; void* animations; };
struct Driver { u8 pad[0x6c]; AnimatedModel* model; u8 pad70[0x94]; NodeData* nodes; void* target; u8 pad10c[8]; Mtx world; bool enabled; u8 pad145[0x19f]; Callback* callback; u8 pad2e8[0x258]; Mtx joints[8]; };
extern "C" {
extern const char TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
Animation* getAnm__11AnmDirectorFUs(void*,u16);
void fn_1_2BAAD8(void*,int,int,void**,f32);
static inline bool sample(Driver* self,u32 id) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (((TypedResource*)res)->isType(&type)) valid=true;
    }
    Resource* chr=valid ? res : 0;
    void* data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,15.0f);
    return true;
}

void fn_1_2C0BC4(Driver*,bool);
u8* kartBody__Q24Kart15KartObjectProxyFv(Driver*);
int PlayerPointers_isBike(Driver*);
void fn_1_2BA330(Driver*);
static inline bool bike(Driver* self){return PlayerPointers_isBike(self)==1;}
}

extern "C" NodeData* fn_1_2B8270(Driver* self, void** resource) {
    if (!*resource) return 0;
    for (int i = 0; i < 36; ++i) {
        NodeData* node = &self->nodes[i];
        if (node->resource == *resource) return node;
    }
    return 0;
}
static inline void sampleDefault(Driver* self) {sample(self,0);}
struct Attachment { u8 pad[0x48]; f32* distance; };
struct Reaction {int id,frame; u8 pad[9]; bool enabled;};
struct DriverInit {
    int** links; u8 pad04[0x20]; Attachment** tico; Attachment* hair;
    u8 pad2c[0x40]; AnimatedModel* model; void* second; void* director;
    u8 pad78[0x30]; bool simple; u8 padA9[3]; f32 distance;
    u8 padB0[8]; u32 group; Vec scale; bool detailed; u8 padC9[3]; Vec* positions[2];
    u8 padD4[4]; void* directors[6]; int count;
    u8 padF4[0xc]; Attachment* head; NodeData* nodes; void* target; int type;
    u8 pad110[0x34]; u8 arms,legs; bool move,headActive,bodyActive,react; u8 allowArms; bool allowLegs;
    u8 pad14c[0x80]; Mtx rest[4]; Vec feet[2]; void* params;
    u8 pad2a8[0x3c]; void* callback; f32 offset; Vec center; f32 radius,extent;
    u8 pad300[0x1ac]; Reaction* reaction;
    u8 pad4b0[0x38]; void* tracks[3][2];
    u8 pad500[0x38]; f32 blend; int mode;
    u8 pad540[0x180]; Vec attachment[2];
    int character() {return links[0][2];}
    Vec& position(int node){return *(Vec*)((u8*)&nodes[node]+0x54);}
};
extern "C" {
extern void* spInstance__13DriverManager;
extern u8* spInstance__Q26System10RaceConfig;
extern bool isTimeTrial__11RaceGlobals;
extern u32 characterNames[],lbl_1_bss_4274;
extern f32 lbl_1_bss_61F0;
extern const char lbl_1_data_2B24[],lbl_1_data_2B00[];
void Panic(const char*,int,const char*,...);
void VWarning(const char*,int,const char*,...);
f32 FrSqrt(f32);
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(DriverInit*);
void DriverMgr_setController(void*,u8,DriverInit*);
bool isHuman__11RaceGlobalsFUc(u8);
void DriverController_loadModels(DriverInit*,u8,int);
void fn_1_27CBA8(void*,DriverInit*);
void DriverController_loadBones(DriverInit*);
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void* __construct_new_array(void*,void*,void*,u32,u32);
Attachment** __ct__9TicoModelFPQ24Kart15KartObjectProxy(void*,DriverInit*);
int PlayerPointers_getVehicle(DriverInit*);
Attachment* __ct__12ToadetteHairFPQ24Kart15KartObjectProxyb(void*,DriverInit*,bool);
void fn_1_2CAC54(Attachment*,f32);
void setDistance__17ModelDirectorPairFf(void*,f32);
void* __ct__17DriverCalcWorldCBFPvPv(void*,AnimatedModel*,DriverInit*);
f32* get_kart_driver_disp_params(int,int);
Vec Vec3_add(Vec*,Vec*);
Vec Vec3_div(const Vec*,f32);
void fn_1_2B9490(DriverInit*);
void* __ct__8IKParamsFUc(void*,u8);
void* __ct__11DriverLimbsFPvPv(void*,AnimatedModel*,DriverInit*);
void play__11AnmDirectorFUsff(void*,int,f32,f32);
}
static inline void setDistance(DriverInit* s,f32 distance) {
    if(s->director) {
        setDistance__17ModelDirectorPairFf(s->director,distance);
        if(s->head)*s->head->distance=distance*distance;
        if(s->tico)*(*s->tico)->distance=distance*distance;
        if(s->hair)*s->hair->distance=distance*distance;
    }
    s->distance=distance;
}
static inline void copyVector(Vec& v,const Vec& from){v.x=from.x;v.y=from.y;v.z=from.z;}
static inline void copyBone(DriverInit* self,int slot,int index) {
    const f32* source=(f32*)((u8*)&self->nodes[index]+0x24);
    f32* destination=&self->rest[slot][0][0];
    for(int i=0;i<12;++i) destination[i]=source[i];
}
static inline u8 hasDispOffset(f32* v, f32 epsilon) {
    return (u8)(!(v[2]*v[2]+(v[0]*v[0]+v[1]*v[1])<=epsilon));
}
static inline f32 separation(DriverInit* s,const f32* k) {
    f32 distance=PSVECSquareDistance(&s->position(0),&s->center);
    if(!(distance>=0.0f)) VWarning(lbl_1_data_2B24,627,lbl_1_data_2B00);
    return distance<=0.0f?0.0f:distance*FrSqrt(distance);
}
enum CharacterKind { CHARACTER_MARIO, CHARACTER_TOADETTE = 13, CHARACTER_ROSALINA = 23 };
struct NodeEntry {
    u8 pad[0x10];
    int index;
    const char* name;
    void* resource;
    u8 pad1c[4];
    bool active;
    u8 pad21[0x3f];
};
static inline void initNode(DriverInit* s, int i) {
    NodeEntry& entry=((NodeEntry*)s->nodes)[i];
    NodeEntry* node=&entry;
    node->index=i;
    node->name=sBoneNames[i];
    node->active=false;
}
static inline bool isHumanPlayer(DriverInit* s) {
    return isHuman__11RaceGlobalsFUc(getPlayerIdx__Q24Kart15KartObjectProxyCFv(s));
}
static inline bool isDetailedModel(DriverInit* s) {
    return isHumanPlayer(s) || *(int*)(spInstance__Q26System10RaceConfig+0xb70) == 11 ||
        *(int*)(spInstance__Q26System10RaceConfig+0xb74) == 6 || isTimeTrial__11RaceGlobals;
}
struct ResAnmChrVal {
    void* ptr;
    inline int frames() const {
        if(!ptr) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
        return *(u16*)((u8*)ptr+0x20);
    }
};
static inline Resource* dynamicCastChr(Resource* res) {
    if (res != 0 && res->isType(TypeObj(TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes))) return res;
    return 0;
}
static inline void* chrData(DriverInit* s, int id) {
    Resource* res=getAnm__11AnmDirectorFUs(s->model->animations,id)->resource;
    return dynamicCastChr(res)->data;
}
static inline ResAnmChrVal resChr(DriverInit* s, int id) {
    ResAnmChrVal r;
    void* data=chrData(s,id);
    r.ptr=data;
    return r;
}
static inline f32 frameCount(DriverInit* s,int id) { f32 frames=resChr(s,id).frames(); return frames; }
static inline int anmId(DriverInit* s,int id) {return getAnm__11AnmDirectorFUs(s->model->animations,id)->id;}
static inline bool poseAt(DriverInit* s,u16 id,f32 at) {
    if(anmId(s,id)==-1) return false;
    void* data;
    data=chrData(s,id);
    fn_1_2BAAD8(s->target,0,0,&data,at);
    return true;
}
static inline void poseAtEnd(DriverInit* s,int id) { poseAt(s,id,frameCount(s,id)); }
static inline void initAttachments(DriverInit* s) {
    if(anmId(s,21)!=-1) {
        poseAt(s,21,4.0f);
        copyVector(s->attachment[0],s->position(13));
    }
    if(anmId(s,23)!=-1) {
        poseAt(s,23,4.0f);
        copyVector(s->attachment[1],s->position(13));
    }
}
extern "C" void PlayerModel_init(DriverInit* s) {
    const f32* k= 0;
    u8 player=getPlayerIdx__Q24Kart15KartObjectProxyCFv(s);
    DriverMgr_setController(spInstance__13DriverManager,player,s);
    s->detailed = isDetailedModel(s);
    s->simple=spInstance__Q26System10RaceConfig[0x27]!=1 && !s->detailed;
    s->type=characterNames[s->character()];
    s->group=lbl_1_bss_4274;
    DriverController_loadModels(s,player,PlayerPointers_isBike((Driver*)s));
    fn_1_27CBA8(spInstance__13DriverManager,s);
    for(int i=0;i<36;++i) initNode(s,i);
    DriverController_loadBones(s);
    if(s->character()==23) {
        Attachment** p=(Attachment**)__nw__FUl(0x58);
        if(p) p=__ct__9TicoModelFPQ24Kart15KartObjectProxy(p,s);
        s->tico=p;
    } else s->tico=0;
    if(s->character()==13 && !s->simple) {
        bool small;
        if(PlayerPointers_getVehicle(s)==3 || PlayerPointers_getVehicle(s)==6 ||
            PlayerPointers_getVehicle(s)==9 || PlayerPointers_getVehicle(s)==12 || PlayerPointers_getVehicle(s)==15)
            small=true;
        else small=false;
        Attachment* p=(Attachment*)__nw__FUl(0x58);
        if(p) p=__ct__12ToadetteHairFPQ24Kart15KartObjectProxyb(p,s,small);
        s->hair=p;
        s->directors[s->count++]=s->hair;
        if(s->detailed) {
            if(PlayerPointers_getVehicle(s)==3) fn_1_2CAC54(s->hair,1.0f);
            else if(PlayerPointers_getVehicle(s)==15) fn_1_2CAC54(s->hair,3e+1f);
        }
    } else s->hair=0;
    setDistance(s,s->distance);
    if(spInstance__Q26System10RaceConfig[0x27]==1 && s->detailed) setDistance(s,1e+5f);
    if(s->simple) {s->callback=0;return;}
    s->headActive=s->nodes[14].resource!=0;
    s->bodyActive=s->nodes[0].resource!=0;
    s->positions[0]=s->headActive?(Vec*)__nw__FUl(12):0;
    s->positions[1]=s->bodyActive?(Vec*)__nw__FUl(12):0;
    if(!s->detailed) {
        void* p=__nw__FUl(0x84);
        if(p) p=__ct__17DriverCalcWorldCBFPvPv(p,s->model,s);
        s->callback=p;
    } else {
        s->callback=0;
        CharacterKind ch1=(CharacterKind)s->character();
        int veh1=PlayerPointers_getVehicle(s);
        s->arms=hasDispOffset(get_kart_driver_disp_params(veh1,ch1)+5,1.1920929e-7f);
        CharacterKind ch2=(CharacterKind)s->character();
        int veh2=PlayerPointers_getVehicle(s);
        s->legs=hasDispOffset(get_kart_driver_disp_params(veh2,ch2)+11,1.1920929e-7f);
        s->move=true;
        s->react=true;
        s->allowArms=s->arms;
        NodeData* nodes=s->nodes;
        if(nodes[1].resource && nodes[2].resource && nodes[3].resource &&
            nodes[4].resource && nodes[5].resource && nodes[6].resource)
            s->allowLegs=true;
        else
            s->allowLegs=false;
        Reaction* reaction=(Reaction*)__nw__FUl(20);
        if(reaction){reaction->id=8;reaction->frame=60;reaction->enabled=false;}
        s->reaction=reaction;
    }
    poseAt(s,0,15.0f);
    const Vec& sum=Vec3_add(&s->position(3),&s->position(6));
    copyVector(s->center,Vec3_div(&sum,2.0f));
    s->radius=separation(s,k);
    copyBone(s,0,10); copyBone(s,1,13); copyBone(s,2,3); copyBone(s,3,6);
    if(anmId(s,30)!=-1) poseAtEnd(s,30);
    s->extent=separation(s,k);
    s->extent=separation(s,k);
    copyVector(s->feet[0],s->position(2));
    copyVector(s->feet[1],s->position(5));
    if (!bike((Driver*)s) && s->arms) {
        int i=0;
        for(;i<2;++i) {
            s->tracks[0][i]=new BonePose[16];
            s->tracks[1][i]=new BonePose[16];
            s->tracks[2][i]=new BonePose[16];
        }
        s->blend=1.0f;s->mode=2;
    }
    fn_1_2B9490(s);
    void* params=__nw__FUl(0x11c);
    if(params) params=__ct__8IKParamsFUc(params,getPlayerIdx__Q24Kart15KartObjectProxyCFv(s));
    s->params=params;
    if(s->detailed) {
        void* p=__nw__FUl(0x46c);
        if(p) p=__ct__11DriverLimbsFPvPv(p,s->model,s);
        s->callback=p;
    }
    if(anmId(s,11)!=-1) play__11AnmDirectorFUsff(s->model->animations,11,0.0f,1.0f);
    initAttachments(s);
    
    if(lbl_1_bss_61F0>0.0f) {
        f32 y=s->attachment[0].y;
        s->attachment[0].y=y<lbl_1_bss_61F0?lbl_1_bss_61F0:y;
    }
    s->offset=0.0f;
}

extern "C" void fn_1_2B9278(Driver* self) {
    if(!self->callback) return;
    sampleDefault(self);
    fn_1_2C0BC4(self,true);
    u8* body=kartBody__Q24Kart15KartObjectProxyFv(self);
    PSMTXCopy(*(Mtx*)(body+0x1c8),self->joints[4]);
    PSMTXCopy(*(Mtx*)(body+0x1f8),self->joints[5]);
    Mtx inverse;
    PSMTXConcat(self->world,*(Mtx*)((u8*)self->nodes+996),self->joints[2]);
    PSMTXConcat(self->world,*(Mtx*)((u8*)self->nodes+1284),self->joints[3]);
    PSMTXConcat(self->world,*(Mtx*)((u8*)self->nodes+324),self->joints[6]);
    PSMTXConcat(self->world,*(Mtx*)((u8*)self->nodes+612),self->joints[7]);
    PSMTXInverse(self->joints[0],inverse);
    PSMTXConcat(inverse,self->joints[2],self->joints[2]);
    PSMTXInverse(self->joints[1],inverse);
    PSMTXConcat(inverse,self->joints[3],self->joints[3]);
    PSMTXInverse(self->joints[4],inverse);
    PSMTXConcat(inverse,self->joints[6],self->joints[6]);
    PSMTXInverse(self->joints[5],inverse);
    PSMTXConcat(inverse,self->joints[7],self->joints[7]);
    if(!bike(self) && self->enabled) fn_1_2BA330(self);
    self->callback->init();
}
extern "C" void fn_1_2B948C() {}
}

// ==== 04
namespace p04 {
struct PtrTriple { const char *a, *b, *c; };

extern "C" {
extern int fn_1_2B9D04(u32, u32, void*, u32, f32, f32);
}

struct Resource {
    virtual bool isType(const void**);
    u8 pad[0x28];
    void* data;
};
struct Animation { int unk, id, unk8; Resource* resource; };
struct Model { u8 pad[0x28]; void* animations; };
struct Driver { u8 pad[0x6c]; Model* model; u8 pad70[0x94]; u8* bones; void* target;
    u8 pad10c[0x3e]; bool arms,legs; u8 flags[41]; u8 pad175[0x57];
    Mtx rest[4]; u8 pad28c[0x25c]; void* tracks[6]; u8 pad500[0x40]; Mtx joints[4]; };
extern "C" {
extern const char TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
Animation* getAnm__11AnmDirectorFUs(void*,u16);
void fn_1_2BAAD8(void*,int,int,void**,f32);
struct Track { Quaternion rotation; nw4r::math::VEC3 translation; };
struct Bone { u8 pad[0x24]; Mtx matrix; u8 tail[0xc]; };
struct Result { u8 bytes[0x50]; };
void Panic(const char*,int,const char*,...);
void fn_1_2C2DD4(Driver*,u8*,u32);
float CosFIdx__Q24nw4r4mathFf(float);
void fn_1_2CC514(Track*,Mtx,const Quaternion*);
void fn_1_2CF010(Quaternion*,Quaternion*,f32);
int GetIndex__Q34nw4r3g3d6ResDicCFPCc(void**,const char*);
void GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf(void**,Result*,u32,f32);
void GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(Result*,Mtx);
void* __nwa__FUl(u32);
Track* __construct_new_array(void*,void*,void*,int,int);
static inline void* resource(Driver* self,u16 id) {
    bool valid;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if(res->isType(&type)) valid=true;
    }
    Resource* chr=valid?res:0;
    return chr->data;
}
static inline int frameCount(void* data) {
    if(!data) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
    return *(u16*)((u8*)data+0x20);
}
static inline bool sample(Driver* self,u16 id,f32 frame) {
    if(getAnm__11AnmDirectorFUs(self->model->animations,id)->id==-1) return false;
    void* data=resource(self,id);
    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
}
static inline f32 dot(Mtx a,Mtx b,int i) {
    return a[2][i]*b[2][i]+(a[0][i]*b[0][i]+a[1][i]*b[1][i]);
}
static inline bool aligned(Mtx a,Mtx b,f32 threshold) {
    bool result=false;
    if(dot(a,b,0)>threshold && dot(a,b,1)>threshold && dot(a,b,2)>threshold) result=true;
    return result;
}
static inline f32 square(f32 v) {return v*v;}
static inline f32 squareDistance(Mtx a,Mtx b) {
    return square(a[2][3]-b[2][3])+(square(a[0][3]-b[0][3])+square(a[1][3]-b[1][3]));
}
static inline bool similar(Mtx a,Mtx b,f32 threshold,f32 distance) {
    bool result=false;
    if(aligned(a,b,threshold) && squareDistance(a,b)<distance) result=true;
    return result;
}
static inline bool sampleParts(Driver* self,u16 id,bool keepHead,bool keepArms,f32 frame) {
    if(getAnm__11AnmDirectorFUs(self->model->animations,id)->id==-1) return false;
    void* data;
    bool valid;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if(res->isType(&type)) valid=true;
    }
    Resource* chr=valid?res:0;
    void* raw=chr->data;
    if(!keepHead) self->bones[0x2c0]=1;
    if(!keepArms) {self->bones[0x80]=1;self->bones[0x1a0]=1;}
    data=raw;
    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
}
static inline int animationFrames(Driver* self,u16 id) {
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if(res->isType(&type)) valid=true;
    }
    Resource* chr=valid?res:0;
    void* data=chr->data;
    if(!data) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
    return *(u16*)((u8*)data+0x20);
}
void fn_1_2B9490(Driver* self) {
    f32 threshold=CosFIdx__Q24nw4r4mathFf(21.333334f);
    for(u16 i=0;i<41;++i) {
        if(sAnimationInfos[i].type) continue;
        u8& mask=self->flags[i];
        mask=sAnimationInfos[i].flags;
        if(!self->arms && !self->legs) {mask=0; continue;}
        fn_1_2C2DD4(self,&mask,i);
        if(getAnm__11AnmDirectorFUs(self->model->animations,i)->id==-1 || !(mask&64)) continue;
        bool a=self->arms && !(mask&1);
        bool b=self->arms && !(mask&2);
        bool c=self->legs && !(mask&20);
        bool d=self->legs && !(mask&40);
        for(int frame=0;frame<animationFrames(self,i);++frame) {
            if(!a&&!b&&!c&&!d) break;
            sampleParts(self,i,a||b,c||d,(f32)frame);
            f32 armDistance=4e+2f,legDistance=1e+2f;
            if(a&&!similar(self->rest[0],((Bone*)self->bones)[10].matrix,threshold,armDistance)) a=false;
            if(b&&!similar(self->rest[1],((Bone*)self->bones)[13].matrix,threshold,armDistance)) b=false;
            if(c&&!similar(self->rest[2],((Bone*)self->bones)[3].matrix,threshold,legDistance)) c=false;
            if(d&&!similar(self->rest[3],((Bone*)self->bones)[6].matrix,threshold,legDistance)) d=false;
        }
        if(a) mask|=1;
        if(b) mask|=2;
        if(c) mask|=4;
        if(d) mask|=8;
    }
}
// fn_1_2B9C70
extern "C" int fn_1_2B9C70(u32 self, u32 arg, f32 f1, f32 f2) {
  PtrTriple local = {"tail_1", "tail_2", "tail_3"};
  return fn_1_2B9D04(self, arg, &local, 1, f1, f2);
}

// fn_1_2B9CB4
extern "C" int fn_1_2B9CB4(u32 self, u32 arg, f32 f1, f32 f2) {
  PtrTriple local = {"skl_root", "spin", "face_1"};
  u32 flag = *(u8*)((u8*)self + 0x147) != 0;
  return fn_1_2B9D04(self, arg, &local, flag, f1, f2);
}

struct Dic { void* ptr; Dic(void* p):ptr(p) {} int GetIndex(const char* n) const {return GetIndex__Q34nw4r3g3d6ResDicCFPCc((void**)&ptr,n);} };
struct Chr { void* ptr; Chr(void* p):ptr(p) {}
    void check() const { if(!ptr) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref()); }
    static void* checked(void* p) { if((u32)p&3)nw4r::g3d::failResDicPointer(); return p; }
    void* toPtr(int ofs) const { if(ofs) { u8* p=(u8*)ptr+ofs; if((u32)p&3)nw4r::g3d::failResDicPointer(); return p;} return 0; }
    Dic toDic(int ofs) const { u8* p=(u8*)ptr; if(ofs) { p+=ofs; if((u32)p&3)nw4r::g3d::failResDicPointer(); return Dic(p);} return Dic(0); }
    int frames() const { check(); return *(u16*)((u8*)ptr+0x20); }
    int getIndex(const char* name,u8*& p) const { check();
        int offset=*(int*)((u8*)ptr+16);
        if(offset) {
            p=(u8*)ptr+offset;
            if((u32)p&3)nw4r::g3d::failResDicPointer();
        } else p=0;
        Dic dic(p);
        return GetIndex__Q34nw4r3g3d6ResDicCFPCc(&dic.ptr,name);
    }
    void read(Result& result,u32 id,f32 time,Mtx m) const {
    GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf((void**)&ptr,&result,id,time);
    GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(&result,m);
    }
};
static inline Track* allocate(int count) {
    return (Track*)new BonePose[count];
}
static inline void makeTrack(Track* t,Mtx base,Mtx frame,f32 amount) {
    PSMTXConcat(base,frame,frame);
    t->translation.x=frame[0][3];t->translation.y=frame[1][3];t->translation.z=frame[2][3];
    C_QUATMtx(&t->rotation,frame);
    fn_1_2CF010(&t->rotation,&t->rotation,amount);
}
static inline Chr chrResource(Driver* self,u16 id) {
    bool valid;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if(res->isType(&type)) valid=true;
    }
    Resource* chr=valid?res:0;
    return Chr(chr->data);
}
int fn_1_2B9D04(u32 driver,u32 output,void* slotNames,u32 third,f32 amount,f32 scale) {
    Driver* self=(Driver*)driver;
    Track** tracks=(Track**)output;
    const char** names=(const char**)slotNames;
    if(!self->arms || getAnm__11AnmDirectorFUs(self->model->animations,5)->id==-1) {
        tracks[0]=tracks[1]=tracks[2]=0;
        return 0;
    }
    Chr file=chrResource(self,5);
    int count=file.frames();

    Track *first,*second,*last;
    u8 *p,*q,*r;
    Result result;
    Mtx baseA,baseB,baseC,frame;
    u32 a=file.getIndex(names[0],p);
    if((int)a<0) return 0;
    file.read(result,a,0.0f,baseA);
    PSMTXInverse(baseA,baseA);
    u32 b=file.getIndex(names[1],q);
    if((int)b<0) return 0;
    file.read(result,b,0.0f,baseB);
    PSMTXInverse(baseB,baseB);
    u32 c=file.getIndex(names[2],r);
    if(third) {
        if((int)c<0) return 0;
        file.read(result,c,0.0f,baseC);
        PSMTXInverse(baseC,baseC);
    }
    if(!tracks[0]) tracks[0]=allocate(count);
    if(!tracks[1]) tracks[1]=allocate(count);
    if(!tracks[2]) tracks[2]=allocate(count);
    first=tracks[0],second=tracks[1],last=tracks[2];
    for(int i=0;i<count;++first,++second,++last,++i) {
        file.read(result,a,(f32)i,frame);
        makeTrack(first,baseA,frame,amount);
        // VEC3Scale returns its output pointer. The exact spelling is not proven.
        first->translation=*nw4r::math::VEC3Scale(&first->translation,&first->translation,scale);
        file.read(result,b,(f32)i,frame);
        makeTrack(second,baseB,frame,amount);
        if(third) {
            file.read(result,c,(f32)i,frame);
            makeTrack(last,baseC,frame,amount);
        }
    }
    return count;
}
static inline bool sampleFrame(Driver* self,u16 id,f32 frame) {
    if(getAnm__11AnmDirectorFUs(self->model->animations,id)->id==-1) return false;
    void* data;
    bool valid;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if(res->isType(&type)) valid=true;
    }
    Resource* chr=valid?res:0;
    data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
}
void fn_1_2BA330(Driver* self) {
    Mtx inverseA,inverseB,a,b;
    PSMTXInverse(self->joints[2],inverseA);
    PSMTXInverse(self->joints[3],inverseB);
    Track** tracks=(Track**)self->tracks;
    for(int i=0;i<16;++i) {
        f32 time=0.0f;
        time=3e+1f*i/15.0f;
        sampleFrame(self,0,time);
        PSMTXConcat(((Bone*)self->bones)[10].matrix,inverseA,a);
        PSMTXConcat(((Bone*)self->bones)[13].matrix,inverseB,b);
        fn_1_2CC514(&tracks[0][i],a,i>0?&(tracks[0]+i-1)->rotation:0);
        fn_1_2CC514(&tracks[1][i],b,i>0?&(tracks[1]+i-1)->rotation:0);
        sample(self,2,time);
        PSMTXConcat(((Bone*)self->bones)[10].matrix,inverseA,a);
        PSMTXConcat(((Bone*)self->bones)[13].matrix,inverseB,b);
        fn_1_2CC514(&tracks[2][i],a,&tracks[0][i].rotation);
        fn_1_2CC514(&tracks[3][i],b,&tracks[1][i].rotation);
        sample(self,3,time);
        PSMTXConcat(((Bone*)self->bones)[10].matrix,inverseA,a);
        PSMTXConcat(((Bone*)self->bones)[13].matrix,inverseB,b);
        fn_1_2CC514(&tracks[4][i],a,&tracks[0][i].rotation);
        fn_1_2CC514(&tracks[5][i],b,&tracks[1][i].rotation);
    }
}

bool fn_1_2BA6F0(Driver* self,u32 id) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    Resource* chr=valid ? res : 0;
    void* data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,0.0f);
    return true;
}
}
}

// ==== 05
namespace p05 {
struct Obj {
  virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
  virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
  virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
  virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
  virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
  virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
  virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
  virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
  virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
  virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
  virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
  virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
  virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
  virtual void vd8(); virtual void vdc(); virtual void ve0(); virtual void ve4();
  virtual void ve8(); virtual void vec(); virtual void vf0(); virtual void vf4();
  virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
  virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114();
  virtual void v118(); virtual void v11c(); virtual void v120(); virtual void v124();
  virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
  virtual void v138(void*, u32);
};

struct Self {
  u8 pad0[0xc];
  Obj* obj; // 0xc
  u8 pad1[0x24 - 0x10];
  void* f24;
};

extern "C" {
void fn_1_2B9278(void*);
void update__9TicoModelFv(void*);
}

struct Matrix { float m[3][4]; };
struct Scale { float x, y, z; void set(float a,float b,float c){x=a;y=b;z=c;} };
struct Bone;
struct Resource {
    virtual bool isType(const void**);
    u8 pad[0x28];
    void* data;
};
struct Animation { int unk, id, unk8; Resource* resource; };
struct AnimatedModel { u8 pad[0x28]; void* animations; };
struct Driver { u8 pad[0x6c]; AnimatedModel* model; u8 pad70[0x94]; u8* bones; Bone* target; };
extern "C" {
extern const char TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
Animation* getAnm__11AnmDirectorFUs(void*,u16);
void fn_1_2BAAD8(Bone*,Matrix*,Scale*,void**,f32);
void PSMTXConcat(Matrix*,Matrix*,Matrix*);
void Panic(const char*,int,const char*,...);
bool fn_1_2BA7D8(Driver* self,u32 id) {
    {

    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;

    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    res=valid ? res : 0;
    res=(Resource*)res->data;

    if(!res) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
    f32 frame=(int)*(u16*)((u8*)res+0x20);

    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;

    bool ok;
    Resource* second=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    ok=false;
    if (second) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (second->isType(&type)) ok=true;
    }
    Resource* resource=ok ? second : 0;
    void* data=resource->data;

    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
    }
}
bool fn_1_2BA9B4(Driver* self,u32 id,bool keepHead,bool keepArms,f32 frame) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    void* data;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    Resource* chr=valid ? res : 0;
    void* raw=chr->data;
    if (!keepHead) self->bones[0x2c0]=1;
    if (!keepArms) {
        self->bones[0x80]=1;
        self->bones[0x1a0]=1;
    }
    data=raw;
    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
}
}
// fn_1_2BAACC
extern "C" void fn_1_2BAACC(u8* self) {
  *(u8*)(self + 0x20) = 1;
}

// DriverController::Init
extern "C" {
struct Bone {
    u32 index;
    Bone* child;
    Bone* sibling;
    u8 pad[0xc];
    u8* resource;
    u8 pad1c[4];
    bool skip;
    u8 pad21[3];
    Matrix transform;
    Scale position;
};
struct Result { u8 data[0x50]; };
int GetIndex__Q34nw4r3g3d6ResDicCFPCc(void**,void*);
void GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf(void**,Result*,u32,f32);
void GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(Result*,Matrix*);
void GetScale__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math4VEC3(Result*,Scale*);
static inline void* relative(u8* p, int offset) {return offset ? p+offset : 0;}
static inline int lookup(void* dictionary,void* name) { return GetIndex__Q34nw4r3g3d6ResDicCFPCc(&dictionary,name); }
void fn_1_2BAAD8(Bone* self,Matrix* parent,Scale* scale,void** file,f32 frame) {
    if(self->skip) self->skip=false;
    else {
        Result result;
        Scale size;
        ((const nw4r::g3d::ResNode*)&self->resource)->ref();
        void* name=relative(self->resource,*(int*)(self->resource+8));
        if(!*file) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
        u8* res=(u8*)*file;
        int offset=*(int*)(res+16);
        void* dictionary;
        if(offset) {
            dictionary=res+offset;
            if((u32)dictionary & 3) nw4r::g3d::failResDicPointer();
        } else dictionary=0;
        int index=lookup(dictionary,name);
        if(index<0 && self->index==0) index=0;
        GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf(file,&result,index,frame);
        Matrix* m=&self->transform;
        GetRotTrans__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math5MTX34(&result,m);
        GetScale__Q34nw4r3g3d12ChrAnmResultCFPQ34nw4r4math4VEC3(&result,&size);
        if(parent) {
            const float x=m->m[0][3],y=m->m[1][3],z=m->m[2][3];
            m->m[0][3]=x*scale->x;
            m->m[1][3]=y*scale->y;
            m->m[2][3]=z*scale->z;
            PSMTXConcat(parent,m,m);
        }
        const float x=m->m[0][3],y=m->m[1][3],z=m->m[2][3];
        self->position.set(x,y,z);
        if(self->child) {
            void* childFile=*file;
            fn_1_2BAAD8(self->child,m,&size,&childFile,frame);
        }
    }
    if(self->sibling) {
        void* siblingFile=*file;
        fn_1_2BAAD8(self->sibling,parent,scale,&siblingFile,frame);
    }
}
}
} // namespace p05

void DriverController::init() {
  using namespace p05;
  u8* self = (u8*)this;
  Self* s = (Self*)self;
  s->obj->v138(s, 0);
  *(u8*)(self + 0xd4) = 0;
  *(u8*)(self + 0xd5) = 0;
  *(u8*)(self + 0xd6) = 0;
  if (*(u8*)(self + 0xa8) == 0)
    fn_1_2B9278(s);
}

namespace p05 {

// DriverControllerBike::Init
} // namespace p05

void DriverControllerBike::init() {
  using namespace p05;
  u8* self = (u8*)this;
  Self* s = (Self*)self;
  s->obj->v138(s, 0);
  *(u8*)(self + 0xd4) = 0;
  *(u8*)(self + 0xd5) = 0;
  *(u8*)(self + 0xd6) = 0;
  if (*(u8*)(self + 0xa8) == 0)
    fn_1_2B9278(s);
}

namespace p05 {

struct KartState {u32 pad, flags, flags2;};
struct KartLinks {void* pad; KartState* state;};
struct Move {u8 pad[0xcc]; int direction;};
struct ControllerState {
    KartLinks* links;
    u8 pad04[0x49];
    bool left,right;
    u8 pad4f[0x5d];
    f32 scale;
    u8 padb0[4]; bool far;
    u8 padb5[3]; u32 id;
    u8 padbc[0x1a]; bool hidden;
    u8 padd7[0x1f1]; int a,oldA,b,oldB;
};
extern "C" {
int PlayerPointers_isBike(ControllerState*);
Move* kartMove__Q24Kart15KartObjectProxyFv(ControllerState*);
int getAppliedHopStickX__Q24Kart8KartMoveFv(Move*);
f32 fn_1_277964(u32);
extern u8* spInstance__13CameraManager;
u8 getPlayerIdx__Q24Kart15KartObjectProxyCFv(ControllerState*);
u8 fn_1_27DA40();
static inline bool isBike(ControllerState* self){return PlayerPointers_isBike(self)==1;}
static inline bool hop(ControllerState* self){return getAppliedHopStickX__Q24Kart8KartMoveFv(kartMove__Q24Kart15KartObjectProxyFv(self))!=0;}
static inline bool drift(ControllerState* self) {
    bool result=true;
    bool hopping;
    if(!(self->links->state->flags&0x10000008)) {
        hopping=false;
        if(!isBike(self) && hop(self)) hopping=true;
        if(!hopping) result=false;
    }
    return result;
}
static inline bool turn(ControllerState* self) {
    return (self->links->state->flags2&0x2000000) && (self->links->state->flags&0x1002000);
}
__declspec(noinline) void fn_1_2BADE4(ControllerState* self) {
    self->oldA=self->a; self->oldB=self->b;
    self->left=self->right=false;
    if (drift(self) || turn(self)) {
        if (kartMove__Q24Kart15KartObjectProxyFv(self)->direction==1) self->left=true;
        else if(kartMove__Q24Kart15KartObjectProxyFv(self)->direction==-1) self->right=true;
        else if(self->links->state->flags&0x2000) self->left=true;
        else self->right=true;
    }
    self->far=fn_1_277964(self->id)>self->scale*self->scale;
    bool hidden=false;
    if(spInstance__13CameraManager[0x25]) {
        u32 player=getPlayerIdx__Q24Kart15KartObjectProxyCFv(self);
        u32 current=fn_1_27DA40();
        if(current!=player) hidden=true;
    }
    self->hidden=hidden;
}
}

// fn_1_2BAF98
extern "C" void fn_1_2BAF98(Self* self) {
  void* p = self->f24;
  if (p)
    update__9TicoModelFv(p);
}

extern "C" {
void setMtx__17ModelDirectorPairFRCQ23EGG9Matrix34f(void*, void*);
void setScale__17ModelDirectorPairFRCQ23EGG8Vector3f(void*, void*);
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, void*);
}
struct Model {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void setScale(Scale*);
    u8 pad[0x10];
    void** holders[2];
};
struct Controller {
    int** links;
    u8 pad04[0x20];
    void* tico;
    u8 pad28[0x44];
    Model* model;
    u32 unk70;
    void* director;
    Matrix local;
    bool simple;
    u8 padA9[0x13];
    Scale scale;
    u8 padC8[0x4c];
    Matrix world;
};
extern "C" {
Matrix* getPose__Q24Kart15KartObjectProxyCFv(Controller*);
Matrix* getBodyRot__Q24Kart15KartObjectProxyCFv(Controller*);
Scale* getScale__Q24Kart15KartObjectProxyFv(Controller*);
void PSMTXConcat(Matrix*,Matrix*,Matrix*);
static inline void applyModelMatrix(Model* model, Matrix* m) {
    for (int i=0;i<2;++i) {
        void* obj = *model->holders[i];
        if (obj) SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj,0,m);
    }
}
// The same loop with its own pointer: only the per-frame update has the registers in this order.
static inline void applyModelMatrixByPointer(Model* model, Matrix* m) {
    u8* p=(u8*)model;
    int i=0;
    while (i<2) {
        void* obj=**(void***)(p+offsetof(Model,holders));
        if (obj) SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj,0,m);
        i++;
        p+=sizeof(void**);
    }
}
static inline void updateTransform(Controller* self, bool byPointer) {
    Matrix* pose = self->links[0][2] == 19 ? getPose__Q24Kart15KartObjectProxyCFv(self) : getBodyRot__Q24Kart15KartObjectProxyCFv(self);

    if (1.0f == self->scale.x && 1.0f == self->scale.y && 1.0f == self->scale.z) {
        PSMTXConcat(pose, &self->local, &self->world);
    } else {
        Scale pos;
        float z, y, x;
        x = ((const Controller*)self)->local.m[0][3];
        y = ((const Controller*)self)->local.m[1][3];
        z = ((const Controller*)self)->local.m[2][3];
        pos.set(x, y, z);
        self->local.m[0][3] *= self->scale.x;
        self->local.m[1][3] *= self->scale.y;
        self->local.m[2][3] *= self->scale.z;
        PSMTXConcat(pose, &self->local, &self->world);
        self->local.m[0][3] = pos.x;
        self->local.m[1][3] = pos.y;
        self->local.m[2][3] = pos.z;
    }
    if (self->director) setMtx__17ModelDirectorPairFRCQ23EGG9Matrix34f(self->director, &self->world);
    else if (byPointer) applyModelMatrixByPointer(self->model, &self->world);
    else applyModelMatrix(self->model, &self->world);
    Scale* scale = getScale__Q24Kart15KartObjectProxyFv(self);
    if (self->director) setScale__17ModelDirectorPairFRCQ23EGG8Vector3f(self->director, scale);
    else self->model->setScale(scale);
}
}


extern "C" void fn_1_2BB17C(Controller*);
extern "C" void PlayerModel_update(Controller* self) {
    Scale* size = getScale__Q24Kart15KartObjectProxyFv(self);
    self->scale.x = size->x;
    self->scale.y = size->y;
    self->scale.z = size->z;
    if (self->simple) {
        updateTransform(self, false);
        if (self->tico) update__9TicoModelFv(self->tico);
    } else {
        fn_1_2BB17C(self);
    }
}


struct Angles {u8 pad[0x250]; float bend[4];};
struct Limits {
    u8 pad[0x2a4];
    float* params;
    u8 pad2A8[0x3c];
    Angles* limbs;
    u8 pad2E8[0x20];
    float x[4];
    u8 pad318[8];
    float bounds[6];
    u8 pad338[0x17c];
    float rotation[2];
    u8 pad4BC[0x18];
    float minAngle[2],maxAngle[2];
};
extern "C" {
void fn_1_2BDB60(Limits*);
void fn_1_2BDEBC(Limits*);
void fn_1_2BE31C(Limits*);
void fn_1_2BE920(Limits*);
inline void fn_1_2BDDDC(Limits*);
static inline void fn_1_2BDA04(Limits* self) {
    if (((u8*)self)[0x144] && !((u8*)self)[0xd6]) {
        fn_1_2BDB60(self);
        fn_1_2BDEBC(self);
        if (((u8*)self)[0x149]) fn_1_2BE31C(self);
        fn_1_2BE920(self);
        fn_1_2BDDDC(self);
    } else if (self->limbs) {
        fn_1_2BE920(self);
    }
}
}
static inline void upper(float& v, float max, float rate) {
    if (v > max) v += rate * (max - v);
}
static inline void lower(float& v, float min, float rate) {
    if (v < min) v += rate * (min - v);
}
extern "C" inline void fn_1_2BDDDC(Limits* self) {
    float* params = self->params;
    upper(self->x[1], self->bounds[3], params[3]);
    upper(self->x[3], self->bounds[5], params[3]);
    lower(self->x[1], self->bounds[2], params[3]);
    lower(self->x[3], self->bounds[4], params[3]);
    lower(self->x[0], self->bounds[0], params[3]);
    lower(self->x[2], self->bounds[1], params[3]);
}
struct AnimationPlayer {
    virtual f32 end();
    virtual f32 current();
    bool finished() { f32 last=end(); return current()>=last; }
};
struct Callbacks {
    u8 pad[0xc];
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void reset(); virtual void v34(); virtual bool enabled(); virtual void update();
};
struct Blink {
    Driver* owner;
    int state,timer;
};
struct Update {
    u8 pad[0x20];
    virtual void v08(); virtual void v0c();
    virtual void step1(); virtual void step2(); virtual void step3();
    void* tico;
    void* hair;
    u8 pad2c[0x21]; bool left,right;
    u8 pad4f[0x1d]; AnimatedModel* model;
    u8 pad70[0x44]; bool far;
    u8 padB5[0x21]; bool hidden;
    u8 padD7[0x1d]; u16 pending, next;
    bool playing; u8 padF9; u16 animation, previous, padFE;
    void* volatile mii;
    u8 pad104[0x40]; bool arms,legs;
    u8 pad146[0x82]; u16 ids[2];
    u8 pad1cc[0xf8]; Blink* blink;
    u8 pad2c8[0x10]; int timer;
    u8 pad2dc[8]; Callbacks* callback;
};
extern "C" {
AnimationPlayer* getActive__11AnmDirectorCF7AnmType(void*,int);
bool hasActive__11AnmDirectorCF7AnmType(void*,int);
void fn_1_3550F4(void*,int);
void play__11AnmDirectorFUsff(void*,int,f32,f32);
void fn_1_80C9C(Update*,int,int,int);
int fn_1_6ECA8(Move*);
void PlayerModel_setAnimation(Update*,u32,int,f32);
void fn_1_2CC314(void*);
void fn_1_2C0BC4(Update*,bool);
void setLocked__12ToadetteHairFb(void*,bool);
extern u8* spInstance__Q26System10RaceConfig;
u8* kartBody__Q24Kart15KartObjectProxyFv(Update*);
void PSMTXCopy(void*,void*);
void setNoClipDistance__17ModelDirectorPairFb(void*,bool);
}
static inline bool special(u16 id) {return id==21 || id==23;}
static inline bool prepare(Update* s, const f32* k) {
    fn_1_3550F4(*(void**)((u8*)s+12),22);
    if (getAnm__11AnmDirectorFUs(s->model->animations,22)->id==-1) return false;
    s->timer=0;
    s->previous=s->animation;
    play__11AnmDirectorFUsff(s->model->animations,22,0.0f,1.0f);
    s->ids[0]=255; s->ids[1]=255;
    s->playing=false; s->animation=22;
    if(s->callback)s->callback->reset();
    if(special(s->previous)&&!special(s->animation)) fn_1_80C9C(s,1,0,1);
    return true;
}
static inline bool action(u32 id){return 20<=id && 25>=id;}
static inline bool normal(u32 id){return !((20<=id && 25>=id)||(31<=id && 40>=id)) || id==40;}
static inline void play(Driver* owner,u16 id) {
    if(getAnm__11AnmDirectorFUs(owner->model->animations,id)->id!=-1) play__11AnmDirectorFUsff(owner->model->animations,id,0.0f,1.0f);
}
static inline void updateBlink(Blink* state) {
    if(state->state!=7 && state->state!=3) return;
    if(!state->timer) {
        AnimatedModel* model=state->owner->model;
        if(hasActive__11AnmDirectorCF7AnmType(model->animations,3) && getActive__11AnmDirectorCF7AnmType(model->animations,3)->finished()) {
            u32 i=System::RaceManager::spInstance->random2->nextU32(sBlinkIntervalCount);
            state->timer=sBlinkIntervals[i];
        }
    } else if(--state->timer==0) {
        play(state->owner,11);
    }
}
static inline bool display(ControllerState* s) {
    return !spInstance__13CameraManager[0x25] || (u32)fn_1_27DA40()!=(u32)getPlayerIdx__Q24Kart15KartObjectProxyCFv(s);
}
extern "C" __declspec(noinline) void fn_1_2BB17C(Controller* controller) {
    Update* self=(Update*)controller;
    const f32* k= 0;
    fn_1_2BADE4((ControllerState*)self);
    if(action(self->animation)&&getActive__11AnmDirectorCF7AnmType(self->model->animations,0)->finished()) {
        if(self->animation==23) *(int*)((u8*)self+0x6d8)=45;
        if(self->animation!=21 || self->left || self->right || !prepare(self,k)) self->pending=41;
    }
    // The value is in the original constant pool; this use is a guess.
    f32 limit = 35.0f;
    s16 frames=fn_1_6ECA8(kartMove__Q24Kart15KartObjectProxyFv((ControllerState*)self));
    int* state=controller->links[1];
    if((state[2]&1)||(state[1]&0x10)||(0<frames&&45>frames)) {
        if (self->animation!=26 && !self->far) PlayerModel_setAnimation(self,26,1,0.07f);
    } else if(self->animation==26) self->pending=41;
    self->step1(); self->step2(); self->step3();
    if(self->mii) fn_1_2CC314(self->mii);
    else updateBlink(self->blink);
    updateTransform(controller, true);
    fn_1_2BDA04((Limits*)self);
    if(self->arms && !self->hidden) fn_1_2C0BC4(self,false);
    if(self->legs && !self->hidden) {
        u8* body=kartBody__Q24Kart15KartObjectProxyFv(self);
        PSMTXCopy(body+0x1c8,(u8*)self+0x600);
        PSMTXCopy(body+0x1f8,(u8*)self+0x630);
    }
    if(self->tico) update__9TicoModelFv(self->tico);
    if(self->hair) setLocked__12ToadetteHairFb(self->hair,(controller->links[1][3]&0x6000) && System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1b);
    if(self->callback->enabled() && !self->hidden) self->callback->update();
    if(controller->director) {
        bool active=false;
        if(!normal(self->animation) && display((ControllerState*)self)) active=true;
        setNoClipDistance__17ModelDirectorPairFb(controller->director,active);
    }
}

// fn_1_2BB964
extern "C" u32 fn_1_2BB964() {
  return 0;
}

// fn_1_2BB96C
extern "C" void fn_1_2BB96C() {
}

extern "C" void fn_1_2BB970(Controller* self) {
    updateTransform(self, false);
    if (self->tico) update__9TicoModelFv(self->tico);
}
}

// ==== 06
namespace p06 {

struct AnimEntry {
    u32 pad;
    s32 id;
};

struct AnimObj {
    virtual f32 v08();
    virtual f32 v0c();
};

struct SubModel {
    u8 p00[0x28];
    void* animMgr;
};

struct PlayerObj {
    u8 p00[0x6c];
    SubModel* sub;
};

struct State2C4 {
    PlayerObj* player;
    s32 state;
    s32 timer;
};

struct PlayerModel {
    u8 p00[0xc];
    void* f0C;
    u8 p10[0x6c - 0x10];
    SubModel* sub;
    u8 p70[0xf8 - 0x70];
    u8 fF8;
    u8 pF9;
    u16 fFA;
    u16 fFC;
    u8 pFE[2];
    void* volatile f100;
    u8 p104[0x2c4 - 0x104];
    State2C4* f2C4;
    u8 p2C8[0x2d8 - 0x2c8];
    u32 f2D8;
};

extern "C" {

void fn_1_2CC314(void*);
int hasActive__11AnmDirectorCF7AnmType(void*, int);
AnimObj* getActive__11AnmDirectorCF7AnmType(void*, int);
AnimEntry* getAnm__11AnmDirectorFUs(void*, u32);
void play__11AnmDirectorFUsff(void*, int, f32, f32);
void fn_1_3550F4(void*);
void setBlendStep__11AnmDirectorF7AnmTypef(void*, int, f32);
void playBlend__11AnmDirectorFUsbff(void*, u32, int, f32, f32);
void fn_1_80C9C(PlayerModel*, int, int, int);
}

static inline bool isSpecialAnim(u16 x) {
    return x == 0x15 || x == 0x17;
}

static inline bool isResetAnim(u32 x) {
    return x <= 7 || (0x14 <= x && x <= 0x28);
}

static inline bool isAnimFinished(AnimObj* a) {
    f32 end = a->v08();
    return a->v0c() >= end;
}

#pragma push
#pragma opt_propagation off
// fn_1_2BBB04
extern "C" void fn_1_2BBB04(PlayerModel* self) {
    const u8* ro;
    PlayerObj* player;
    State2C4* st;
    SubModel* sub;
    AnimObj* anim;

    ro = 0;
    if (self->f100) {
        fn_1_2CC314(self->f100);
        return;
    }
    st = self->f2C4;
    if (st->state != 7 && st->state != 3) {
        return;
    }

    if (st->timer == 0) {
        sub = st->player->sub;
        if (hasActive__11AnmDirectorCF7AnmType(sub->animMgr, 3)) {
            anim = getActive__11AnmDirectorCF7AnmType(sub->animMgr, 3);
            if (isAnimFinished(anim)) {
                u32 idx = System::RaceManager::spInstance->random2->nextU32(sBlinkIntervalCount);
                st->timer = sBlinkIntervals[idx];
            }
        }
    } else {
        if (--st->timer == 0) {
            player = st->player;
            if (getAnm__11AnmDirectorFUs(player->sub->animMgr, 0xb)->id != -1) {
                play__11AnmDirectorFUsff(player->sub->animMgr, 0xb, 0.0f, 1.0f);
            }
        }
    }
}

#pragma pop
// PlayerModel_setAnimation
extern "C" bool PlayerModel_setAnimation(PlayerModel* self, u32 anim, s32 flag, f32 blend) {
    if (flag != 0) {
        fn_1_3550F4(self->f0C);
    }
    if (getAnm__11AnmDirectorFUs(self->sub->animMgr, anim)->id == -1) {
        return false;
    }
    if (isResetAnim(anim)) {
        self->f2D8 = 0;
    }
    setBlendStep__11AnmDirectorF7AnmTypef(self->sub->animMgr, 0, blend);
    self->fFC = self->fFA;
    playBlend__11AnmDirectorFUsbff(self->sub->animMgr, anim, 1, 0.0f, 1.0f);
    self->fF8 = 1;
    self->fFA = (u16)anim;
    if (isSpecialAnim(self->fFC) && !isSpecialAnim(self->fFA)) {
        fn_1_80C9C(self, 1, 0, 1);
    }
    return true;
}

// fn_1_2BBDBC
extern "C" void fn_1_2BBDBC() {}
}

// ==== 07

static inline f32 increase(f32 v, f32 step, f32 max) {
  f32 r = v + step;
  return r > max ? max : r;
}
void DriverController::calcAnm() {
  const Constants* k = getConstants();
  bool isBoost = isBoosting();
  bool isWheelie = isWheelieBlocked();
  bool canLeanBack = isBoost || isWheelie;
  bool isFast = canLeanBack && getSpeedRatioCapped() > 0.3f;
  if (!isFast || kartState()->on(Kart::KART_FLAG_STH_52)) {
    _4f = false;
  }
  if (motion && anm == 0 && motion->isStarting()) {
    isFast = false;
  }
  if (motion && getVehicleSpeed() > 1.7f && !kartState()->on(Kart::KART_FLAG_ACCELERATE) &&
      kartState()->on(Kart::KART_FLAG_BRAKE)) {
    motionWeight = increase(motionWeight, 0.05f, 1.0f);
    motion->start(7, 2, motionWeight);
  } else {
    f32 weight = motionWeight - 0.1f;
    motionWeight = weight < 0.0f ? 0.0f : weight;
  }

  if (anm != 23 && anm != 6) {
    _6d8 = 0;
  } else if (_6d8 > 0) {
    _6d8--;
  }
  if (_6dc > 0) {
    _6dc--;
    if (_6dc == 0) {
      _6e0 = 0;
    }
  }
  if (isDrifting()) {
    _2e0 = 0;
  } else {
    _2e0++;
  }
  if (System::RaceManager::spInstance->getCountdown() > 0 && !isStickCentered(k)) {
    _2e0 = 0;
  }

  if (_b4) {
    nextAnm = 0;
  } else if (kartState()->on(Kart::KART_FLAG_IN_CANNON) && canWheelie()) {
    PlayerModel_setAnimation(this, 40, 1, 0.05f);
  } else if (kartState()->on(Kart::KART_FLAG_WHEELIE)) {
    nextAnm = 4;
  } else if (isLookingBack(k) && !isBoostAnm(anm) && !isHopping()) {
    nextAnm = 6;
  } else {
    u8 playerId = getPlayerIdx();
    bool isWinDemo = this->isWinDemo();
    bool isEnd = isFinished(playerId);
    if ((isEnd && ++_2d8 > (isBattle__11RaceGlobals ? 30 : 60)) || isWinDemo) {
      if (ai()->mFlags & 0x10) {
        nextAnm = 0;
        _2dc = 0;
      } else if (_4d && (_2dc > 30 || _2dc == 0)) {
        nextAnm = 2;
        _2dc = 0;
      } else if (_4e && (_2dc > 30 || _2dc == 0)) {
        nextAnm = 3;
        _2dc = 0;
      } else {
        _2dc++;
        switch (isWinDemo ? playerId != 0 : fn_1_27CBF0(playerId)) {
        case 0:
          nextAnm = 8;
          _10 = false;
          break;
        case 1:
          nextAnm = 9;
          _10 = false;
          break;
        case 2:
          nextAnm = 10;
          _10 = true;
          break;
        default:
          u16 next = 0;
          if (kartState()->field(4) & 0x4400) {
            next = 7;
          }
          nextAnm = next;
          _2dc = 0;
          break;
        }
      }
      if (!isWinDemo) {
        switch (fn_1_27CBF0(playerId)) {
        case 0:
        case 1:
          fn_1_80C90(this, 6, false, true);
          break;
        case 2:
          fn_1_80C90(this, 7, false, true);
          break;
        }
      }
    } else {
      if (!System::RaceManager::spInstance->getPlayer(playerId)->hasFinished()) {
        _10 = false;
      }
      bool isX = _144 && isBike() && kartSettings()->character != 0x13;
      if ((__fabsf(getVehicleSpeed()) < 6.0f &&
           !(kartState()->field(0) & (1 << Kart::KART_FLAG_ACCELERATE | 1 << Kart::KART_FLAG_WHEELIE)) &&
           !isLookingBack(k) &&
           ((_2e0 > 20 && !isDrifting()) || (isX && __fabsf(getVehicleSpeed()) < 1.0f)) &&
           !(((const Kart::KartObjectProxy*)this)->getInput().currentInputState.mButtons & 1)) ||
          (kartState()->field(4) & 0x4400)) {
        nextAnm = 7;
      } else if (_4d) {
        nextAnm = 2;
      } else if (_4e) {
        nextAnm = 3;
      } else if (__fabsf(_5c) < _64 && _2e0 > 20) {
        nextAnm = 5;
      } else {
        nextAnm = 0;
      }
    }

    if (isFast) {
      if (!_4f) {
        bool isDone = isTrickAnm(nextAnm) || (isTrickAnm(anm) && !isLanded() &&
                                              !kartState()->on(Kart::KART_FLAG_STH_52));
        if (isDone && !isWheelie) {
          _4f = true;
        } else {
          nextAnm = 1;
        }
      } else if (isLanded()) {
        _4f = false;
        nextAnm = 1;
      }
    }
  }

  if (anm == 7) {
    f32 rate = (kartState()->field(2) & 0x6000) &&
                       System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1b
                   ? 0.0f
                   : 1.0f;
    model->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
  }
  if (anm != NO_ANM) {
    const AnimationInfo* param = sAnimationInfos;
    param += anm;
    s32 expression = param->expression;
    if ((_10 || kartState()->on(Kart::KART_FLAG_BURNOUT)) && expression != 0 && expression != 4) {
      expression = 5;
    }
    if (mii) {
      switch (expression) {
      case 0: MiiHeadsModel_setExpression(mii, 1); break;
      case 1: MiiHeadsModel_setExpression(mii, 2); break;
      case 2: MiiHeadsModel_setExpression(mii, 2); break;
      case 3: MiiHeadsModel_setExpression(mii, 3); break;
      case 4: MiiHeadsModel_setExpression(mii, 4); break;
      case 5: MiiHeadsModel_setExpression(mii, 4); break;
      case 6: MiiHeadsModel_setExpression(mii, 5); break;
      case 7: MiiHeadsModel_setExpression(mii, 6); break;
      case 8: MiiHeadsModel_setExpression(mii, 3); break;
      case 9: MiiHeadsModel_setExpression(mii, 3); break;
      case 10: MiiHeadsModel_setExpression(mii, 7); break;
      case 11: MiiHeadsModel_setExpression(mii, 7); break;
      }
    } else {
      bool hasOwn = false;
      u16 eye = eyeAnms[anm];
      if (eye != NO_FACE_ANM && !_10) {
        hasOwn = true;
        if (eye != eyeAnm) {
          eyeAnm = eye;
          model->getAnmDirector()->play(eye, 0.0f, 1.0f);
          face->state = 12;
          if (mouthAnms[anm] == NO_FACE_ANM && model->getAnmDirector()->hasActive((AnmType)2)) {
            model->getAnmDirector()->stop((AnmType)2);
          }
        }
      }
      u16 mouth = mouthAnms[anm];
      if (mouth != NO_FACE_ANM && !_10) {
        hasOwn = true;
        if (mouth != mouthAnm) {
          mouthAnm = mouth;
          model->getAnmDirector()->play(mouth, 0.0f, 1.0f);
          face->state = 12;
        }
      }
      if (!hasOwn) {
        if (forcedExpression != 12) {
          expression = forcedExpression;
        }
        if (!mii && (expression == 3 || expression == 7)) {
          bool isTurned = false;
          if (isLooking) {
            isTurned = true;
          } else if (isTurning()) {
            f32 limit = 0.5f;
            if (_58 > limit) {
              expression = 8;
              isTurned = true;
            } else if (_58 < -limit) {
              expression = 9;
              isTurned = true;
            }
          } else if (expression == 7) {
            if (kartMove()->hopStickX() == -1) {
              if (_58 > 0.7f && ai()->getStick().x > 0.9f) {
                if (_18 == 0) {
                  _18 = 30;
                } else if (_18 == 1) {
                  _18 = 2;
                }
              }
              if (_18 < 0) {
                _18++;
              }
            }
            if (_18 > 0) {
              expression = 8;
              if (--_18 == 0) {
                _18 = -120;
              }
            }
            if (kartMove()->hopStickX() == 1) {
              if (_58 < -0.7f && ai()->getStick().x < -0.9f) {
                if (_1c == 0) {
                  _1c = 30;
                } else if (_1c == 1) {
                  _1c = 2;
                }
              }
              if (_1c < 0) {
                _1c++;
              }
            }
            if (_1c > 0) {
              expression = 9;
              if (--_1c == 0) {
                _1c = -120;
              }
            }
          } else {
            if (0 < _14 && 60 > _14) {
              expression = 8;
            } else if (_14 == 60) {
              face->startBlink(k);
            }
          }
          if (isTurned) {
            _14 = 999;
          }
        }
        fn_1_2B6690(face, expression);
        eyeAnm = mouthAnm = NO_FACE_ANM;
      }
    }
  }
  if (_f4 != nextAnm && vf20()) {
    fn_1_2C16AC(this);
  }
}

// ==== 08
namespace p08 {
#define F(p, o, T) (*(T*)((char*)(p) + (o)))
struct Anm { virtual void v8(); virtual float vc(); virtual void v10(); virtual void v14(float); };
struct AnmC { virtual float v8(); virtual void vc(); };
struct St { u32 w0, f4, f8, fc; };
struct Obj;
extern "C" {
char* kartMove__Q24Kart15KartObjectProxyFv(Obj*);
void* kartEnemy__Q24Kart15KartObjectProxyFv(Obj*); float* getStick__Q25Enemy2AIFv(void*);
int PlayerPointers_isBike(Obj*); int getAppliedHopStickX__Q24Kart8KartMoveFv(void*);
int* getAnm__11AnmDirectorFUs(void*, u32); void* getActive__11AnmDirectorCF7AnmType(void*, int); void* getPrevious__11AnmDirectorCF7AnmType(void*, int);
void KartObjectProxy_setBodyHandleDistance(Obj*, float); void KartObjectProxy_setBody0x94(Obj*, float); int isBlendingChr__13ModelDirectorCFv(void*); void getChrBlendWeight__13ModelDirectorCFv(void*);
}
struct Mdl { char p[0x28]; void* c; };
inline float lim5(float v, float m) { if (v > m) return m; return v; }
inline float sg5(float s, float v, const float* K) { if (s > 0.0f) return v; return -v; }
inline float lim3(float v, float m) { return v > m ? m : v; }
inline float lim4(float m, float v) { return v > m ? m : v; }
struct Obj {
  void add(float w, float a) { f2e8 = a; f58 += w; }
  St** st; char p4[0x48]; char p4c; u8 b4d, b4e; char p4f[5]; float f54, f58, f5c, f60, f64; int i68; Mdl* mdl;
  char p70[0x84]; u16 hf4; u16 hf6; u8 bf8; u8 bf9; u16 hfa; u16 hfc; u8 bfe; char pff[0x45]; u8 b144; char p145[0x1a3]; float f2e8;
  St* s() { return ((St**)st)[1]; }
  bool isBike() { return PlayerPointers_isBike(this) == 1; }
  int idx(u16 id) { return getAnm__11AnmDirectorFUs(mdl->c, id)[1]; }
  float a1() { return idx(hfa) == -1 ? 0.0f : ((Anm*)getActive__11AnmDirectorCF7AnmType(mdl->c, 0))->vc(); }
  float a2() { return idx(hfc) == -1 ? 0.0f : ((Anm*)getPrevious__11AnmDirectorCF7AnmType(mdl->c, 0))->vc(); }
  bool blending() { return bf8 ? isBlendingChr__13ModelDirectorCFv(mdl) : 0; }
  bool stk() { return getAppliedHopStickX__Q24Kart8KartMoveFv(kartMove__Q24Kart15KartObjectProxyFv(this)) != 0; }
  inline bool hop() { return !isBike() && stk(); }
  inline bool drift() { return (s()->f4 & 0x10000008) || hop(); }
};
inline float maxf(float a, float b) { return a > b ? a : b; }
inline float minf(float a, float b) { return a > b ? b : a; }
inline float sgn(float s, float v, const float* K) { return s > 0.0f ? v : -v; }
inline float maxf2(float a, float k, float m) { a = k * a; return a > m ? m : a; }
inline float maxabs(float d, const float* K) { float v = 0.04f * __fabsf(d); return v > 0.2f ? 0.2f : v; }
inline float lim2(float d, const float* K) { float v = maxabs(d, K); return d > 0.0f ? v : -v; }
inline float absf(float a) { return __fabsf(a); }
inline bool idle(u16 a) { return a <= 4 || a == 6; }
inline bool rng(u16 a, u32 lo, u32 hi) { return a >= lo && a <= hi; }
inline float approach(float t, float c, float d) {
  if (t > c) { c += d; return c > t ? t : c; }
  c -= d; return c < t ? t : c;
}
inline void upd(Obj* self, float a, const float* K) { float d = a - self->f2e8; d = a + 75.0f * d; float m = lim5(0.04f * __fabsf(d), 0.2f); m = sg5(d, m, K); self->f2e8 = a; self->f58 += m; }
} // namespace p08

void DriverController::vf18() {
  using namespace p08;
  Obj* self = (Obj*)this;
  const float* K = 0;
  float old, amp, t, t2, stick, sp, lim, rate;
  if (self->s()->f8 & 0x40000) {
    amp = 1.0f; self->f54 = amp;
    upd(self, F(kartMove__Q24Kart15KartObjectProxyFv(self), 0x280, float), K);
  } else {
    self->f2e8 = 0.0f;
    self->f58 *= 0.9f;
  }
  amp = self->f58;
  bool demo = false;
  if ((self->s()->fc & 0x6000) && System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1b) demo = true;
  if (demo) stick = 0.0f;
  else stick = *getStick__Q25Enemy2AIFv(kartEnemy__Q24Kart15KartObjectProxyFv(self));
  bool dr = (self->s()->f8 >> 4) & 1;
  sp = dr ? 0.02f : 0.1f;
  if (stick > 0.2f) self->f58 += sp;
  else if (stick < -0.2f) self->f58 -= sp;
  lim = absf(stick);
  if (dr) lim *= 0.8f;
  rate = dr ? 0.05f : 0.1f;
  self->f54 += rate * (lim - self->f54);
  if (amp >= -self->f54 && amp <= self->f54) {
    if (-self->f54 > self->f58) self->f58 = -self->f54;
    else if (self->f54 < self->f58) self->f58 = self->f54;
  } else {
    if (-self->f54 > self->f58) self->f58 += 0.1f;
    else if (self->f54 < self->f58) self->f58 -= 0.1f;
  }
  if (self->isBike()) {
    if (self->drift()) amp = self->bfe ? 5.0f : 2e+1f;
    else amp = 15.0f;
  } else {
    if (self->drift()) amp = 3e+1f;
    else amp = 2e+1f;
  }
  self->f64 = 0.1f * amp;
  t = 0.0f;
  if (!self->isBike() || idle(self->hfa) || self->hfa == 5 ||
      (self->b144 && (rng(self->hfa, 0x15, 0x17) || rng(self->hfa, 8, 10) || self->hfa == 7))) {
    t = 15.0f + 15.0f * -self->f58;
    if (idle(self->hfa)) {
      if (self->idx(self->hf4) != -1) ((Anm*)getActive__11AnmDirectorCF7AnmType(self->mdl->c, 0))->v14(t);
    }
    if (self->isBike()) {
      t = -self->f58 * amp;
      if (self->b4d) t += self->bfe ? 5.0f : 1e+1f;
      else if (self->b4e) t -= self->bfe ? 5.0f : 1e+1f;
    } else {
      t = -self->f58 * amp;
      if (self->b4d) t += 5.0f;
      else if (self->b4e) t -= 5.0f;
    }
  }
  t = approach(t, self->f5c, self->f64);
  self->f5c = t;
  KartObjectProxy_setBodyHandleDistance(self, (float)(double)t);
  t2 = -self->f58 * amp;
  if (self->isBike()) {
    if (self->b4d) t2 += self->bfe ? 5.0f : 1e+1f;
    else if (self->b4e) t2 -= self->bfe ? 5.0f : 1e+1f;
  } else {
    if (self->b4d) t2 += 5.0f;
    else if (self->b4e) t2 -= 5.0f;
  }
  t2 = approach(t2, self->f60, self->f64);
  self->f60 = t2;
  KartObjectProxy_setBody0x94(self, (float)(double)t2);
  if (self->hfa != 0xff) {
    if (self->blending()) getChrBlendWeight__13ModelDirectorCFv(self->mdl);
    self->a1();
    self->a2();
  }
}

namespace p08 {

struct VObj {
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14(void*);
};

struct Self {
  u8 pad0[0x6c];
  VObj* obj;   // 0x6c
  u8 pad1[4];
  void* f74;   // 0x74
};

extern "C" {
void setVisible__17ModelDirectorPairFb(void*);
void setMtx__17ModelDirectorPairFRCQ23EGG9Matrix34f(void*, void*);
void setScale__17ModelDirectorPairFRCQ23EGG8Vector3f(void*, void*);
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void*, int, void*);
}

struct Matrix { float m[3][4]; };
struct Scale { float x, y, z; void set(float a,float b,float c){x=a;y=b;z=c;} };
struct Model {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void setScale(Scale*);
    u8 pad[0x10];
    void** holders[2];
};
struct Controller {
    int** links;
    u8 pad04[0x68];
    Model* model;
    u32 unk70;
    void* director;
    Matrix local;
    u8 padA8[0x14];
    Scale scale;
    u8 padC8[0x4c];
    Matrix world;
};
extern "C" {
Matrix* getPose__Q24Kart15KartObjectProxyCFv(Controller*);
Matrix* getBodyRot__Q24Kart15KartObjectProxyCFv(Controller*);
Scale* getScale__Q24Kart15KartObjectProxyFv(Controller*);
void PSMTXConcat(Matrix*,Matrix*,Matrix*);
static inline void applyModelMatrix(Model* model, Matrix* m) {
    for (int i=0;i<2;++i) {
        void* obj = *model->holders[i];
        if (obj) SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj,0,m);
    }
}
void fn_1_2BD6C0(Controller* self) {
    Matrix* pose = self->links[0][2] == 19 ? getPose__Q24Kart15KartObjectProxyCFv(self) : getBodyRot__Q24Kart15KartObjectProxyCFv(self);

    if (1.0f == self->scale.x && 1.0f == self->scale.y && 1.0f == self->scale.z) {
        PSMTXConcat(pose, &self->local, &self->world);
    } else {
        Scale pos;
        const float x = ((const Controller*)self)->local.m[0][3];
        const float y = ((const Controller*)self)->local.m[1][3];
        const float z = ((const Controller*)self)->local.m[2][3];
        pos.set(x, y, z);
        self->local.m[0][3] *= self->scale.x;
        self->local.m[1][3] *= self->scale.y;
        self->local.m[2][3] *= self->scale.z;
        PSMTXConcat(pose, &self->local, &self->world);
        self->local.m[0][3] = pos.x;
        self->local.m[1][3] = pos.y;
        self->local.m[2][3] = pos.z;
    }
    if (self->director) setMtx__17ModelDirectorPairFRCQ23EGG9Matrix34f(self->director, &self->world);
    else applyModelMatrix(self->model, &self->world);
    Scale* scale = getScale__Q24Kart15KartObjectProxyFv(self);
    if (self->director) setScale__17ModelDirectorPairFRCQ23EGG8Vector3f(self->director, scale);
    else self->model->setScale(scale);
}
}

// fn_1_2BD844
extern "C" void fn_1_2BD844(Self* self) {
  if (self->f74) {
    setVisible__17ModelDirectorPairFb(self->f74);
    return;
  }
  self->obj->v0c();
}

// fn_1_2BD86C
extern "C" void fn_1_2BD86C(Self* self, void* mtx) {
  if (self->f74) {
    setMtx__17ModelDirectorPairFRCQ23EGG9Matrix34f(self->f74, mtx);
  } else {
    int i = 0;
    u8* p = (u8*)self->obj;
    while (i < 2) {
      void* obj = **(void***)(p + 0x14);
      if (obj)
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(obj, 0, mtx);
      i++;
      p += 4;
    }
  }
}

// fn_1_2BD8F0
extern "C" void fn_1_2BD8F0(Self* self, void* scale) {
  if (self->f74) {
    setScale__17ModelDirectorPairFRCQ23EGG8Vector3f(self->f74, scale);
    return;
  }
  self->obj->v14(scale);
}

// DriverControllerBike::__ct
}

DriverControllerBike::DriverControllerBike() {}

// ==== 09
namespace p09 {
using nw4r::math::VEC3;
extern "C" void __destroy_arr(void*, void*, u32, u32);
extern "C" void __dl__FPv(void*);
extern "C" void* __dt__Q23EGG8Vector3fFv(void*, int);

} // namespace p09

DriverController::~DriverController() {}

namespace p09 {


struct Angles {u8 pad[0x250]; float bend[4];};
struct Limits {
    u8 pad[0x2a4];
    float* params;
    u8 pad2A8[0x3c];
    Angles* limbs;
    u8 pad2E8[0x20];
    float x[4];
    u8 pad318[8];
    float bounds[6];
    u8 pad338[0x17c];
    float rotation[2];
    u8 pad4BC[0x18];
    float minAngle[2],maxAngle[2];
};
extern "C" {
void fn_1_2BDB60(Limits*);
void fn_1_2BDEBC(Limits*);
void fn_1_2BE31C(Limits*);
void fn_1_2BE920(Limits*);
void fn_1_2BDDDC(Limits*);
void fn_1_2BDA04(Limits* self) {
    if (((u8*)self)[0x144] && !((u8*)self)[0xd6]) {
        fn_1_2BDB60(self);
        fn_1_2BDEBC(self);
        if (((u8*)self)[0x149]) fn_1_2BE31C(self);
        fn_1_2BE920(self);
        fn_1_2BDDDC(self);
    } else if (self->limbs) {
        fn_1_2BE920(self);
    }
}
__declspec(noinline) void fn_1_2BDB60(Limits* self) {
    float* params=self->params;
    Angles* limbs=self->limbs;
    if (limbs->bend[0]>params[0] || limbs->bend[2]>params[1]) {
        if (self->x[1] < self->bounds[3]) self->bounds[3]=self->x[1];
        if (self->x[3] < self->bounds[5]) self->bounds[5]=self->x[3];
        if (self->rotation[0] < self->maxAngle[0]) self->maxAngle[0]=self->rotation[0];
        if (self->rotation[1] < self->maxAngle[1]) self->maxAngle[1]=self->rotation[1];
    } else {
        if (self->bounds[3] < 9e+1f) self->bounds[3] += params[2];
        if (self->bounds[5] < 9e+1f) self->bounds[5] += params[2];
        if (self->maxAngle[0] < 9e+1f) self->maxAngle[0] += params[2];
        if (self->maxAngle[1] < 9e+1f) self->maxAngle[1] += params[2];
    }
    if (limbs->bend[1]>params[0] || limbs->bend[3]>params[1]) {
        if (self->x[1] > self->bounds[2]) self->bounds[2]=self->x[1];
        if (self->x[3] > self->bounds[4]) self->bounds[4]=self->x[3];
        if (self->rotation[0] > self->minAngle[0]) self->minAngle[0]=self->rotation[0];
        if (self->rotation[1] > self->minAngle[1]) self->minAngle[1]=self->rotation[1];
    } else {
        if (self->bounds[2] > -9e+1f) self->bounds[2] -= params[2];
        if (self->bounds[4] > -9e+1f) self->bounds[4] -= params[2];
        if (self->minAngle[0] > -9e+1f) self->minAngle[0] -= params[2];
        if (self->minAngle[1] > -9e+1f) self->minAngle[1] -= params[2];
    }
    if (limbs->bend[0]>params[0] || limbs->bend[1]>params[0]) {
        if (self->x[0] > self->bounds[0]) self->bounds[0]=self->x[0];
        if (self->x[2] > self->bounds[1]) self->bounds[1]=self->x[2];
    } else {
        if (self->bounds[0] > -9e+1f) self->bounds[0] -= params[2];
        if (self->bounds[1] > -9e+1f) self->bounds[1] -= params[2];
    }
}
}
static inline void upper(float& v, float max, float rate) {
    if (v > max) v += rate * (max - v);
}
static inline void lower(float& v, float min, float rate) {
    if (v < min) v += rate * (min - v);
}
extern "C" void fn_1_2BDDDC(Limits* self) {
    float* params = self->params;
    upper(self->x[1], self->bounds[3], params[3]);
    upper(self->x[3], self->bounds[5], params[3]);
    lower(self->x[1], self->bounds[2], params[3]);
    lower(self->x[3], self->bounds[4], params[3]);
    lower(self->x[0], self->bounds[0], params[3]);
    lower(self->x[2], self->bounds[1], params[3]);
}
struct Steering {
    u8 pad[0x6c];
    void* model;
    u8 pad70[0x88];
    bool blending;
    u8 padF9;
    u16 animation, previous;
    u8 padFE[0x1a6];
    f32* params;
    u8 pad2A8[0x60];
    f32 angles[6];
    u8 pad320[0x18];
    f32 amount[2];
};
extern "C" {
void getBodyForward__Q24Kart15KartObjectProxyFRQ23EGG8Vector3f(Limits*,VEC3*);
void KartObjectProxy_getBodyMatCol1_80590C6C(Limits*,VEC3*);
void PlayerPointers_getBodyFront(Limits*,VEC3*);
int PlayerPointers_isBike(Limits*);
bool isBlendingChr__13ModelDirectorCFv(void*);
f32 getChrBlendWeight__13ModelDirectorCFv(void*);
static inline bool isBike(Limits* s){return PlayerPointers_isBike(s)==1;}
static inline bool blending(Steering* s){return s->blending?isBlendingChr__13ModelDirectorCFv(s->model):false;}
static inline f32 deg(f32 v){return 57.29578f*v;}
static inline void blendAngle(f32& current,f32 target,f32 ratio){current+=ratio*(target-current);}
static inline f32 increase(f32 a,f32 d,f32 cap){f32 r=a+d;return r>cap?cap:r;}
__declspec(noinline) void fn_1_2BDEBC(Limits* driver) {
    Steering* s=(Steering*)driver;
    const f32* k= 0;
    f32* p=s->params;
    VEC3 forward,up,front;
    getBodyForward__Q24Kart15KartObjectProxyFRQ23EGG8Vector3f(driver,&forward);
    KartObjectProxy_getBodyMatCol1_80590C6C(driver,&up);
    PlayerPointers_getBodyFront(driver,&front);
    // The value is in the original constant pool; this use is a guess.
    f32 tilt=-999.0f;
    tilt=deg(front.y);
    f32 pitch=-deg(forward.y);
    switch(s->animation) {
    default:
        for(int i=0;i<6;++i) s->angles[i]*=p[20];
        s->amount[0]=s->amount[1]=0.0f;
        break;
    case 0: case 1: case 5: case 7: case 21: case 22: case 27: case 29: {
        f32 a=p[8],b=p[11],c=p[14];
        if(isBike(driver)) {
            if(s->animation==7) {
                f32 adjust=p[15]*(blending(s)?getChrBlendWeight__13ModelDirectorCFv(s->model):1.0f);
                a+=adjust; b+=adjust; c+=adjust;
            }
            if(s->previous==7 && blending(s)) {
                f32 adjust=p[15]*(1.0f-getChrBlendWeight__13ModelDirectorCFv(s->model));
                a+=adjust; b+=adjust; c+=adjust;
            }
        }
        if(s->animation==7) {
            s->amount[0]=p[16]; s->amount[1]=p[16];
        } else {
            s->amount[0]=increase(s->amount[0],p[17],1.0f);
            s->amount[1]=increase(s->amount[1],p[17],1.0f);
        }
        f32 ax=tilt>0.0f?p[6]:p[7];
        f32 bx=tilt>0.0f?p[9]:p[10];
        f32 cx=tilt>0.0f?p[12]:p[13];
        blendAngle(s->angles[0],tilt*ax,s->amount[0]);
        blendAngle(s->angles[1],pitch*a,s->amount[0]);
        blendAngle(s->angles[2],tilt*bx,s->amount[1]);
        blendAngle(s->angles[3],pitch*b,s->amount[1]);
        blendAngle(s->angles[4],tilt*cx,s->amount[1]);
        blendAngle(s->angles[5],pitch*c,s->amount[1]);
        break;
    }
    case 2: case 3: {
        s->angles[0]*=p[21]; s->angles[1]*=p[21];
        s->amount[0]=0.0f; s->amount[1]=increase(s->amount[1],p[17],1.0f);
        f32 bx=tilt>0.0f?p[9]:p[10];
        f32 cx=tilt>0.0f?p[12]:p[13];
        blendAngle(s->angles[2],tilt*bx,s->amount[1]);
        blendAngle(s->angles[3],pitch*p[11],s->amount[1]);
        blendAngle(s->angles[4],tilt*cx,s->amount[1]);
        blendAngle(s->angles[5],pitch*p[14],s->amount[1]);
        break;
    }
    }
}
struct Reaction {int id,frame,axis; f32 strength; bool inverted;};
struct Motion {
    u8 pad[0xfa]; u16 animation; u8 padFC[0x25c];
    VEC3 position[4],velocity[4];
    f32 weights[6],angles[6];
    u8 pad3E8[0xc4]; Reaction* reaction;
};
f32 Atan2FIdx__Q24nw4r4mathFff(f32,f32);
static inline void multiplyZYX(VEC3& out, const VEC3& a, const VEC3& b) {
    f32 bx, by, bz;
    bz = b.z;
    by = b.y;
    bx = b.x;
    out.z = a.z * bz;
    out.y = a.y * by;
    out.x = a.x * bx;
}
static inline void addTo(f32& value, f32 delta) {
    f32 result = value + delta;
    value = result;
}
static inline void addMul(VEC3& dst, const VEC3& a, const VEC3& b) {
    addTo(dst.x, a.x * b.x);
    addTo(dst.y, a.y * b.y);
    addTo(dst.z, a.z * b.z);
}
static inline void multiplyXYZ(VEC3& out, const VEC3& a, const VEC3& b) {
    f32 by = b.y;
    f32 bx = b.x;
    f32 bz = b.z;
    f32 z = a.z * bz;
    f32 x = a.x * bx;
    f32 y = a.y * by;
    out.x = x;
    out.y = y;
    out.z = z;
}
static inline void mulAssign(VEC3& a, const VEC3& b) {
    f32 bx, by, bz;
    bz = b.z;
    by = b.y;
    bx = b.x;
    f32 x = a.x * bx;
    f32 y = a.y * by;
    f32 z = a.z * bz;
    a.x = x;
    a.y = y;
    a.z = z;
}
static inline void addScaled(VEC3& dst, const VEC3& v, f32 s) {
    dst.x += v.x * s;
    dst.y += v.y * s;
    dst.z += v.z * s;
}
static inline f32 Atan2DegLocal(f32 y, f32 x) {
    return (360.0f / 256.0f) * Atan2FIdx__Q24nw4r4mathFff(y, x);
}
__declspec(noinline) void fn_1_2BE31C(Limits* driver) {
    Motion* s = (Motion*)driver;
    Reaction* r = s->reaction;
    VEC3 impulse(0.0f, 0.0f, 0.0f);
    int id = r->id;
    if (id < 8 && r->frame < 60) {
        int frame = r->frame++;
        int v = sTable5F8[id][frame];
        if (r->inverted) v = -v;
        f32 amount = 0.01f * (5.0f * v);
        switch (r->axis) {
        case 0: impulse.x = amount * r->strength; break;
        case 1: impulse.y = amount * r->strength; break;
        case 2: impulse.z = amount * r->strength; break;
        }
    }
    if (r->frame >= 60) {
        for (int i = 0; i < 6; ++i) s->angles[i] *= 0.9f;
        return;
    }
    if (s->animation > 7) {
        impulse.x = 0.0f;
        impulse.y = 0.0f;
        impulse.z = 0.0f;
    }
    VEC3 stiffness, delta, accel, step;
    for (int iteration = 0; iteration < 4; ++iteration) {
        for (int i = 0; i < 4; ++i) {
            nw4r::math::VEC3Scale(&stiffness, &sVec170[i], 8.0f);
            if (i == 0) multiplyZYX(delta, s->position[i], sVec10);
            else nw4r::math::VEC3Sub(&delta, s->position + i - 1, &s->position[i]);
            multiplyZYX(accel, delta, stiffness);
            if (i == 3) multiplyZYX(delta, s->position[i], sVec28);
            else nw4r::math::VEC3Sub(&delta, s->position + i + 1, &s->position[i]);
            addMul(accel, delta, stiffness);
            nw4r::math::VEC3Scale(&stiffness, &sVec110[i], 0.2f);
            multiplyXYZ(step, accel, stiffness);
            if (sTable5EC[i][0]) step.x += impulse.x;
            if (sTable5EC[i][1]) step.y += impulse.y;
            if (sTable5EC[i][2]) step.z += impulse.z;
            step *= 0.25f;
            s->velocity[i].x += step.x;
            s->velocity[i].y += step.y;
            s->velocity[i].z += step.z;
            mulAssign(s->velocity[i], sVecB0[i]);
            addScaled(s->position[i], s->velocity[i], 0.25f);
        }
    }
    s->angles[0] = s->weights[0] * Atan2DegLocal(s->position[1].z - s->position[0].z, 40.0f);
    s->angles[1] = s->weights[3] * Atan2DegLocal(-s->position[1].x + s->position[0].x, 40.0f);
    s->angles[2] = s->weights[1] * Atan2DegLocal(s->position[2].z - s->position[1].z, 40.0f);
    s->angles[3] = s->weights[4] * Atan2DegLocal(-s->position[2].x + s->position[1].x, 40.0f);
    s->angles[4] = s->weights[2] * Atan2DegLocal(s->position[3].z - s->position[2].z, 40.0f);
    s->angles[5] = s->weights[5] * Atan2DegLocal(-s->position[3].x + s->position[2].x, 40.0f);
}
}

extern "C" bool fn_1_2BE894(u8* self) {
    u32 id = *(u16*)(self + 0xfa);
    bool valid = !id || (1 <= id && 7 >= id && id != 6);
    if (valid || (*(void**)(self + 0x100) && (u16)(id + 0x10000 - 8) <= 1)) {
        return self[0xd4] && !((*(u32***)self)[1][2] & 0x440);
    }
    return false;
}
}

// ==== 10
namespace p10 {

struct Vec3 {
    f32 x, y, z;
};

struct Vec3Words {
    u32 w[3];
};

extern "C" {
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
extern const Vec3* playerPointers_getSpeed(void*);
extern void fn_1_2CE770(Vec3*, const void*, const void*);
extern void ClipInfoMgr_normalizeVector(Vec3*, Vec3);

struct DriverSub04 {
    u8 pad00[0x8];
    u32 m08;
};

struct DriverSub00 {
    u8 pad00[0x4];
    DriverSub04* m04;
};

struct DriverParams {
    u8 pad00[0x58];
    f32 m58;
    f32 m5c;
    f32 m60;
    f32 m64;
    f32 m68;
    f32 m6c;
    f32 m70;
    f32 m74;
    f32 m78;
    f32 m7c;
    u8 pad80[0x10];
    f32 m90;
};

struct Driver2E4 {
    u8 pad00[0x18];
    u8 m18[0xc];
    f32 m24;
    u8 pad28[0xc];
    f32 m34;
    u8 pad38[0xc];
    f32 m44;
    u8 pad48[0xc];
    f32 m54;
    u8 pad58[0xc];
    f32 m64;
    u8 pad68[0xc];
    f32 m74;
    u8 m78;
    u8 m79;
};

struct Mtx34 {
    f32 m[3][4];
};

struct DriverObj {
    DriverSub00* m00; // 0x00
    u8 pad04[0xc4];
    u8 mC8;           // 0xc8
    u8 padC9[0x3];
    Vec3* mCC;        // 0xcc
    Vec3* mD0;        // 0xd0
    u8 mD4;           // 0xd4
    u8 mD5;           // 0xd5
    u8 padD6[0x24];
    u16 mFA;          // 0xfa
    u8 padFC[0x4];
    u32 m100;         // 0x100
    u8 pad104[0x10];
    Mtx34 m114;       // 0x114
    u8 pad144[0x3];
    u8 m147;          // 0x147
    u8 pad148[0x15c];
    DriverParams* m2a4; // 0x2a4
    Vec3 m2a8;        // 0x2a8
    u8 m2b4;          // 0x2b4
    u8 pad2b5[0x3];
    f32 m2b8;         // 0x2b8
    u32 m2bc;         // 0x2bc
    u32 m2c0;         // 0x2c0
    u8 pad2c4[0x20];
    Driver2E4* m2e4;  // 0x2e4
    u8 pad2e8[0x20];
    f32 m308;         // 0x308
    f32 m30c;
    f32 m310;         // 0x310
    f32 m314;
    f32 m318;         // 0x318
    u8 pad31c[0x198];
    f32 m4b4;         // 0x4b4
    f32 m4b8;         // 0x4b8
    f32 m4bc;         // 0x4bc
    f32 m4c0;         // 0x4c0
    f32 m4c4;         // 0x4c4
    f32 m4c8;         // 0x4c8
    f32 m4cc;         // 0x4cc
    f32 m4d0;         // 0x4d0
};

static inline f32 absf(f32 x) {
    return __fabsf(x);
}

static inline f32 clampRef(f32 val, f32 lo, f32 hi) {
    return (val < lo) ? lo : ((val > hi) ? hi : val);
}

static inline f32 clampVal(f32 val, f32 lo, f32 hi) {
    f32 v = (val < lo) ? lo : val;
    return (v > hi) ? hi : v;
}

static inline f32 minVal(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline f32 clampStep(f32 v, f32 lo, f32 hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
static inline f32 clampValue(f32 v, f32 lo, f32 hi) { return clampRef(v, lo, hi); }
static inline f32 remapFrom(f32 v, f32 a, f32 b, f32 c, f32 d) { f32 n = b - a; f32 r = c; if (c == n) { r = c; } else { f32 q = v - a; r = c + (d * q) / n; } return r; }
static inline f32 remapRange(f32 v, f32 a, f32 b, f32 c, f32 d) { f32 n = b - a; return (c == n) ? c : (c + (d - c) * (v - a) / n); }
static inline f32 minValue(f32 a, f32 b) { f32 r = (a < b) ? a : b; return r; }
static inline f32 absValue(f32 v) { return __fabsf(v); }
static inline f32 complement(f32 v) { f32 r = 1.0f; r -= v; return r; }

static inline f32 atan2Deg(f32 y, f32 x) {
    return 1.40625f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

static inline f32 dotProduct(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    return ax * bx + ay * by + az * bz;
}

static inline f32 getRelYaw(const Mtx34& m, const Vec3& v) {
    f32 m00, m02, m10, m12, m20, m22;
    m22 = m.m[2][2];
    m20 = m.m[2][0];
    m02 = m.m[0][2];
    m12 = m.m[1][2];
    m00 = m.m[0][0];
    m10 = m.m[1][0];
    f32 dx, dz, dy;
    dx = v.x - m.m[0][3];
    dy = v.y - m.m[1][3];
    dz = v.z - m.m[2][3];
    f32 z, x;
    z = dotProduct(dx, dy, dz, m02, m12, m22);
    x = dotProduct(dx, dy, dz, m00, m10, m20);
    return atan2Deg(x, z);
}

static inline f32 lerpParam(f32 base, f32 slope, f32 k) {
    return base + k * slope;
}

static inline bool checkLookCond(DriverObj* self) {
    u32 id = self->mFA;
    bool valid = !id || (1 <= id && 7 >= id && id != 6);
    if (valid || (self->m100 && (u16)(id + 0x10000 - 8) <= 1)) {
        return self->mD4 && !(self->m00->m04->m08 & 0x440);
    }
    return false;
}

void fn_1_2BE920(DriverObj* self) {
    if (self->m147 == 0) {
        return;
    }
    Driver2E4* p2e4 = self->m2e4;
    const DriverParams* p2a4 = self->m2a4;
    if (p2e4->m78 != 0) {
        p2e4->m78 = 0;
        self->mD4 = 1;
        Driver2E4* d = self->m2e4;
        const Vec3* spd = playerPointers_getSpeed(self);
        d->m24 += spd->x;
        d->m34 += spd->y;
        d->m44 += spd->z;
        Driver2E4* src = self->m2e4;
        Vec3* dst = self->mCC;
        dst->x = src->m24;
        dst->y = src->m34;
        dst->z = src->m44;
    } else {
        self->mD4 = 0;
    }
    if (self->m2e4->m79 != 0) {
        self->m2e4->m79 = 0;
        self->mD5 = 1;
        Driver2E4* d = self->m2e4;
        const Vec3* spd = playerPointers_getSpeed(self);
        d->m54 += spd->x;
        d->m64 += spd->y;
        d->m74 += spd->z;
        Driver2E4* src = self->m2e4;
        Vec3* dst = self->mD0;
        dst->x = src->m54;
        dst->y = src->m64;
        dst->z = src->m74;
    } else {
        self->mD5 = 0;
    }

    f32 absY, absX, limY, limX;
    f32 t0, t1, t2, t3;
    f32 sumY = self->m4bc + (self->m4b4 + self->m4b8);
    f32 sumX = self->m4c0 + (self->m318 + (self->m308 + self->m310));

    if (self->m2bc != 0 && checkLookCond(self)) {
        self->m2b4 = 1;
        absY = __fabsf(sumY);
        absX = __fabsf(sumX);
        if (self->mC8 != 0) {
            limY = p2a4->m6c;
        } else {
            limY = p2a4->m90;
        }
        f32 limY2 = 0.7f * limY;
        if (sumX > 0.0f) {
            limX = p2a4->m68;
        } else {
            limX = p2a4->m64;
        }
        f32 limX2 = 0.7f * limX;
        Vec3 dir;
        fn_1_2CE770(&dir, self->m2e4->m18, &self->m2a8);
        ClipInfoMgr_normalizeVector(&dir, dir);
        f32 yaw = atan2Deg(dir.z, dir.x);
        f32 pitch = atan2Deg(dir.y, dir.x);
        f32 relYaw = getRelYaw(self->m114, self->m2a8);
        f32 diff = absf(relYaw - sumY);
        f32 thresh = 15.0f + (1.8e+2f - limY);
        if (1.5e+2f < diff && diff < 3.6e+2f - thresh) {
            yaw = (relYaw > 0.0f) ? 3.6e+2f : -3.6e+2f;
        }
        f32 clampedYaw = clampRef(yaw, -7e+1f, 7e+1f);
        f32 scale = absValue(clampedYaw);
        // The value is in the original constant pool; this use is a guess.
        const f32& limit = sLookLimit;
        f32 limited = clampRef(pitch, -7e+1f, 7e+1f);
        f32 wY, wX;
        wY = 1.0f;
        wX = 1.0f;
        limited *= complement(scale / 85.0f);
        if (sumY * clampedYaw > 0.0f) {
            f32 span = limY2;
            wY = clampStep(remapRange(absY, limY, span, 0.0f, 1.0f), 0.0f, 1.0f);
        }
        if (sumX * limited > 0.0f) {
            f32 outX = remapFrom(absX, limX, limX2, 0.0f, 1.0f);
            wX = minValue(clampValue(outX, 0.0f, 1.0f), wY);
        }
        f32 lookYaw = clampedYaw;
        if (wY < 0.6f) {
            if (lookYaw > 0.0f) {
                if (lookYaw > 35.0f) {
                    self->m2c0 = 9;
                } else if (lookYaw < 2e+1f) {
                    self->m2c0 = 0xc;
                }
            } else {
                if (lookYaw < -35.0f) {
                    self->m2c0 = 8;
                } else if (lookYaw > -2e+1f) {
                    self->m2c0 = 0xc;
                }
            }
        } else {
            if (self->m4cc > 5.0f) {
                self->m2c0 = 9;
            } else if (self->m4cc < -5.0f) {
                self->m2c0 = 8;
            } else {
                self->m2c0 = 0xc;
            }
        }
        t2 = clampedYaw * wY;
        limited *= wX;
        if (self->mC8 != 0) {
            t0 = t2 * p2a4->m7c;
            t1 = t2 * p2a4->m78;
            t2 *= p2a4->m70;
        }
        t3 = limited * p2a4->m74;
    } else {
        self->m2b4 = 0;
        self->m2c0 = 0xc;
        t0 = -clampRef(self->m4b4, -2e+1f, 2e+1f);
        t1 = -clampRef(self->m4b8, -2e+1f, 2e+1f);
        t2 = -clampRef(self->m4bc, -2e+1f, 2e+1f);
        t3 = -clampRef(self->m4c0, -2e+1f, 2e+1f);
    }

    f32 k = clampVal(self->m2b8, p2a4->m58, p2a4->m5c);
    f32 c0 = lerpParam(0.015f, 0.165f, k);
    f32 c1 = lerpParam(0.3f, 0.099999994f, k);
    f32 c2 = lerpParam(0.003f, 0.012f, k);

    if (self->mC8 != 0) {
        self->m4c4 += (t0 * c0 - self->m4c4 * c1) - self->m4b4 * c2;
        self->m4b4 += self->m4c4;
        self->m4c8 += (t1 * c0 - self->m4c8 * c1) - self->m4b8 * c2;
        self->m4b8 += self->m4c8;
    }
    self->m4cc += (t2 * c0 - self->m4cc * c1) - self->m4bc * c2;
    self->m4bc += self->m4cc;
    self->m4d0 += (t3 * c0 - self->m4d0 * c1) - self->m4c0 * c2;
    self->m4c0 += self->m4d0;
}

// fn_1_2BF56C
struct S1 { u8 pad[0x3c]; int f3c; };
} // extern "C"
} // namespace p10

// ==== 11
namespace p11 {

struct Anm { virtual float v8(); virtual float vc(); virtual void v10(); virtual void v14(float); virtual void v18(); virtual void v1c(float); };
struct St { u32 w0, f4, f8, fc; };
struct Obj;
struct Cnt { int f0, f4, f8; float fc; u8 b10, b11;
  void start(float v) { if (f4 >= 6) { if (f4 >= 0x3c) b11 = 0; f4 = 0; f0 = 0; f8 = 1; fc = v; b10 = 0; } } };
struct Sub { char p[0xc]; virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18();
  virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); };
struct Mdl { char p[0x28]; void* c; };
extern "C" {
int* getAnm__11AnmDirectorFUs(void*, u32); Anm* getActive__11AnmDirectorCF7AnmType(void*, int); void play__11AnmDirectorFUsff(void*, u32, float, float);
int isBlendingChr__13ModelDirectorCFv(void*); int PlayerModel_setAnimation(Obj*, u32, int, float); void fn_1_3550F4(void*, u32);
int getPlayerIdx__Q24Kart15KartObjectProxyCFv(Obj*); void fn_1_18BE08(void*);
void fn_1_80C9C(Obj*, int, int, int); void fn_1_80C90(Obj*, int, int, int); void fn_1_2C16AC(Obj*);
struct G { char p[0x68]; void** a; }; extern G* sInstance__Q27Effects3Mgr;
}
inline bool rng(u16 a, u32 lo, u32 hi) { return a >= lo && a <= hi; }
inline bool k15(u16 a) { return a == 0x15 || a == 0x17; }
inline bool k1b(u16 a) { return a == 0x1b || a == 0x1c; }
inline bool k7(u16 a, u32 x, u32 lo, u32 hi) { return a <= x || (a >= lo && a <= hi); }
inline bool done(Anm* a) { float f = a->v8(); return a->vc() >= f; }
inline bool rng16(u16 a, u16 lo, u16 hi) { return a >= lo && a <= hi; }
struct Obj {
  St** st; char p4[8]; void* fc; char p10[0x10];
  virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual u16 v24();
  char p24[8]; int f2c, f30, f34; char p38[8]; u16 h40, h42, h44, h46; float f48; bool b4c; bool left,right; char p4f[0x1d]; Mdl* mdl;
  Mdl* other; char p74[0x40]; u8 bb4; char pb5[0x43]; u8 bf8; u8 bf9; u16 hfa; u16 hfc; u16 padFE; void* mii; char p104[0xc4]; u16 h1c8, h1ca; char p1cc[0xfc];
  int f2c8, f2cc, f2d0, f2d4, f2d8; char p2dc[8]; Sub* f2e4; char p2e8[0x1c4]; Cnt* f4ac;
  St* s() { return ((St**)st)[1]; }
  int idx(u16 id) { return getAnm__11AnmDirectorFUs(mdl->c, id)[1]; }
  bool ended() { bool r = false; if (k1b(hfa) && done(anm())) r = true; return r; }
  int lim() { if (s()->f4 & 0x80000) return 0x14; return hfa == 4 ? 0x14 : 3; }
  Anm* anm() { return getActive__11AnmDirectorCF7AnmType(mdl->c, 0); }
  int blending() { return bf8 ? isBlendingChr__13ModelDirectorCFv(mdl) : 0; }
  bool boosting() { return (s()->f4 & 0x80100000) || (s()->fc & 2); }
  int setA(u16 id, f32 blend) { if (blending()) return 0; return PlayerModel_setAnimation(this, id, 1, blend); }
  bool playNext(u16 id) {
    fn_1_3550F4(fc, id);
    if (idx(id) == -1) return false;
    if (k7(id, 7, 0x14, 0x28)) f2d8 = 0;
    hfc = hfa;
    play__11AnmDirectorFUsff(mdl->c, id, 0.0f, 1.0f);
    h1c8 = 0xff; h1ca = 0xff; bf8 = 0; hfa = id;
    if (f2e4) f2e4->v30();
    if (k15(hfc) && !k15(hfa)) fn_1_80C9C(this, 1, 0, 1);
    return true;
  }
  void force(u16 id, const float* K) {
    fn_1_3550F4(fc, id);
    if (idx(id) == -1) return;
    if (k7(id, 7, 0x14, 0x28)) f2d8 = 0;
    hfc = hfa;
    play__11AnmDirectorFUsff(mdl->c, id, 0.0f, 1.0f);
    h1c8 = 0xff; h1ca = 0xff; bf8 = 0; hfa = id;
    if (f2e4) f2e4->v30();
    if (k15(hfc) && !k15(hfa)) fn_1_80C9C(this, 1, 0, 1);
  }
  void force2(u16 id, const float* K) { if (!blending()) force(id, K); }
  void tog(u16 id) { h42 = id; if (h42 >= 0x1f && h42 <= 0x21) b4c = 0; else b4c = !b4c; }
};
} // namespace p11

void DriverController::vf14() {
  using namespace p11;
  Obj* self = (Obj*)this;
  if (self->idx(0) == -1) return;
  if (self->s()->f4 & 0x40000) {
    if (self->f4ac && self->f2c8 > 0 && self->f34 < 0 && isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, 2)) {
      self->f4ac->start(scaled(self->f2c8, 0.0f, 90.0f, 0.8f, 1.8f));
    }
    if (self->f2c8 > 0x3c) self->f34 = 0x28;
    self->f2c8 = 0;
  } else self->f2c8++;
  self->f34--;
  self->f2c--;
  if (self->f2c > 0) {
    self->f2c = 0;
    self->h40 = 0x29; self->h42 = self->v24(); self->h44 = 0x29;
  }
  bool fl = false;
  if (self->h42 != 0x29) {
    if (!(self->s()->f8 & 0x440)) self->f30 = 0x34bc0;
    if (self->f2cc > self->f30) {
      fn_1_18BE08(sInstance__Q27Effects3Mgr->a[(u8)getPlayerIdx__Q24Kart15KartObjectProxyCFv(self)]);
      fl = true;
    }
  }
  if (self->h42 != 0x29 && self->idx(self->h42) == -1) { if (fl) self->h42 = 0x29; return; }
  if (fl) {
    PlayerModel_setAnimation(self, self->h42, 1, 0.15f);
    fn_1_80C90(self, 3, 1, 1);
    self->h42 = 0x29;
  }
  if (rng(self->hfa, 0x1f, 0x27)) { float f = self->f48; self->anm()->v1c(f); }
  if (self->s()->f4 & 0x800) self->f2d0++; else self->f2d0 = 0;
  if (((self->s()->f4 & 0x800) && (self->f2cc > 10 || (self->f2d4 > 10 && rng(self->hfa, 0x1b, 0x28)))) || (self->s()->f4 & 0x1000)) {
    self->h42 = 0x29;
    fn_1_80C9C(self, 3, 0, 1);
    if (rng(self->hfa, 0x1f, 0x28)) {
      if (self->boosting()) {
        _4f = false;
        nextAnm = 1;
      }
      fn_1_2C16AC(self);
    }
  }
}

u32 DriverController::vf24() {
  using namespace p10;
  S1* s = (S1*)this;
    int r = 0x25;
    switch (s->f3c) {
    case 1: r = 0x25; break;
    case 3: case 4: r = 0x26; break;
    case 2: r = 0x27; break;
    }
    return r;
}

namespace p10 {
extern "C" {

// fn_1_2BF5AC
} // extern "C"
} // namespace p10

u32 DriverControllerBike::vf24() {
  using namespace p10;
  u32 self = (u32)this;
    u32 v0, v1;
    v0 = *(u32*)((u8*)self + 0x38);
    v1 = 1;
    if ((s32)v0 == 0) goto L_002BF5CC;
    v0 = *(u8*)((u8*)self + 0x4C);
    if ((s32)v0 != 0) goto L_002BF5CC;
    v1 = 0;
L_002BF5CC:
    u32 r = 0x1f;
    switch (*(s32*)((u8*)self + 0x3C)) {
    case 1: r = v1 ? 0x1f : 0x22; break;
    case 3: r = v1 ? 0x20 : 0x23; break;
    case 4: r = 0x23; break;
    case 2: r = v1 ? 0x21 : 0x24; break;
    }
    return r;
}

namespace p10 {
extern "C" {

}
}


void DriverControllerBike::vf14() {
  using namespace p11;
  Obj* self = (Obj*)this;
  const float* K = 0;
  if (self->idx(0) == -1) return;
  if (self->s()->f4 & 0x40000) {
    Cnt* c = self->f4ac;
    if (c && self->f2c8 > 0 && self->f34 < 0) {
      c->start(scaled(self->f2c8, 0.0f, 90.0f, 0.8f, 1.8f));
    }
    if (self->f2c8 > 0x3c) self->f34 = 0x28;
    self->f2c8 = 0;
  } else self->f2c8++;
  self->f34--;
  self->f2c--;
  if (self->hfa == 0x28 && !(self->s()->f8 & 0x10)) {
    self->h40 = 0x1d; self->h42 = 0x29; self->h44 = 0x1b;
    if (self->setA(0x1d, 0.05f)) self->f2c = 0;
  } else if (self->h42 == 0x29 && (self->hfa <= 6 || rng(self->hfa, 8, 10) || rng(self->hfa, 0x1b, 0x1c))) {
    bool ch = false;
    if (self->f2c > 0) {
      self->h40 = 0x1e; self->h42 = self->v24(); self->h44 = 0x1c; ch = true;
    } else {
      if (self->f2c8 > self->lim() && self->f34 < 0 && !self->bb4 && !(self->s()->f8 & 0x10)) {
        self->h40 = 0x1d; self->h42 = 0x29; self->h44 = 0x1b; ch = true;
      }
    }
    if (ch) { if (self->setA(self->h40, 0.1f)) self->f2c = 0; }
  }
  bool fl = false;
  if (self->h42 != 0x29) {
    if (!(self->s()->f8 & 0x440)) self->f30 = 0x34bc0;
    if (self->f2cc > self->f30) {
      fn_1_18BE08(sInstance__Q27Effects3Mgr->a[(u8)getPlayerIdx__Q24Kart15KartObjectProxyCFv(self)]);
      fl = true;
    }
  }
  if (self->idx(self->h40) == -1) return;
  if (self->h42 != 0x29 && self->idx(self->h42) == -1) { if (fl) self->h42 = 0x29; return; }
  if (self->idx(self->h44) == -1) return;
  if (self->h42 == 0x29 && self->f2c > 0) { self->f2c = 0; self->h42 = self->v24(); }
  if (fl) {
    if (done(self->anm())) self->force(self->h42, K);
    else PlayerModel_setAnimation(self, self->h42, 1, 0.15f);
    fn_1_80C90(self, 3, 1, 1);
    self->tog(0x29);
  }
  if (rng(self->hfa, 0x1f, 0x27)) { float f = self->f48; self->anm()->v1c(f); }
  if (self->s()->f4 & 0x800) self->f2d0++; else self->f2d0 = 0;
  if (((self->s()->f4 & 0x800) && (self->f2cc > 10 || (self->f2d4 > 10 && rng(self->hfa, 0x1b, 0x28)))) || (*(int*)&self->s()->f4 & 0x1000)) {
    self->h42 = 0x29;
    fn_1_80C9C(self, 3, 0, 1);
    if (rng(self->hfa, 0x1f, 0x28)) {
      if (done(self->anm())) self->force2(self->h44, K);
      else self->setA(self->h44, 0.1f);
    } else if (self->h42 == 0x29 && self->hfa == self->h40) {
      if (done(self->anm())) self->force2(self->h44, K);
      else fn_1_2C16AC(self);
    }
  }
  if (self->ended()) fn_1_2C16AC(self);
}

namespace p11 {

extern "C" {

extern u32 PlayerPointers_isBike(u32);
extern u32 setDistance__17ModelDirectorPairFf(u32, f32);
extern u32 fn_1_6ECA8(u32);
extern u32 kartMove__Q24Kart15KartObjectProxyFv(u32);
}

extern "C" {

static inline bool inRange(u32 id){return 20<=id && 25>=id;}
void fn_1_2C01A0(Obj* self) {
    if (inRange(self->hfa) && done(self->anm())) {
        if(self->hfa==23) *(int*)((u8*)self+0x6d8)=45;
        if(self->hfa!=21 || self->left || self->right || !self->playNext(22))
            *(u16*)((u8*)self+0xf4)=41;
    }
}
// 0x807d0744 (0xACB)
void fn_1_2C0390(u32 self) {
    u32* state;
    const s16 frames = fn_1_6ECA8(kartMove__Q24Kart15KartObjectProxyFv(self));
    state = (*(u32***)self)[1];

    if ((state[2] & 1) || (state[1] & 0x10) || (0 < frames && 45 > frames)) {
        if (*(u16*)(self+0xfa) != 26 && !*(u8*)(self+0xb4))
            PlayerModel_setAnimation((Obj*)self, 26, 1, 0.07f);
    } else if (*(u16*)(self+0xfa) == 26) {
        *(u16*)(self+0xf4) = 41;
    }
}

// 0x807d07f0 (0xA8B)
static inline bool isBike(u32 self) { return PlayerPointers_isBike(self) == 1; }
const char* fn_1_2C043C(u32 self, u32 id) {
    if (id < 41) {
bool bike=isBike(self); bool isKart=false; if(!bike&&sAnimationInfos[id].kartName) isKart=true; return isKart ? sAnimationInfos[id].kartName : sAnimationInfos[id].bikeName;
    }
    return "EXTRA";
}

// from race/MiiDriverModel.cpp

// 0x807d0898 (0xA0B)
void fn_1_2C04E4(u32 self, f32 farg0) {
    u32 v0 = *(u32*)((u8*)self + 0x74);
    if (v0 != 0) {
        setDistance__17ModelDirectorPairFf(v0, farg0);
        u32 p = *(u32*)((u8*)self + 0x100);
        if (p != 0)
            *(f32*)(*(u32*)((u8*)p + 0x48)) = farg0 * farg0;
        u32 p2 = *(u32*)((u8*)self + 0x24);
        if (p2 != 0) {
            p2 = *(u32*)p2;
            *(f32*)(*(u32*)((u8*)p2 + 0x48)) = farg0 * farg0;
        }
        u32 p3 = *(u32*)((u8*)self + 0x28);
        if (p3 != 0)
            *(f32*)(*(u32*)((u8*)p3 + 0x48)) = farg0 * farg0;
    }
    *(f32*)((u8*)self + 0xAC) = farg0;
}

// 0x807d0938 (0x14B)
void fn_1_2C0584(u32 self, f32 farg0) {
    u32 v1;
    f32 fv0;
    fv0 = (f32)farg0 * (f32)farg0;
    v1 = *(u32*)((u8*)self + 0xB8);
    *(f32*)((u8*)v1 + 8) = (f32)fv0;
    *(f32*)((u8*)self + 0xB0) = (f32)farg0;
    return;
}


struct Color {
    u8 r,g,b,a;
    Color() {}
    Color(const Color& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};
struct Color4 {u8 r,g,b,a;};
struct Holder { void* obj; int type; };
struct Model { u8 pad[0xc]; void* resource; u32 unk10; Holder* holders[2]; };
struct Material { u8 pad[0xc]; u32 id; };
struct Access { u8 data[0x34]; };
void Panic(const char*, int, const char*, ...);
Material* GetResMat__Q34nw4r3g3d6ResMdlCFPCc(void**, const char*);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(Access*, void*, u32);
void* GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(Access*);
void GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(void**, int, const u32*);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(void**, bool);

static inline u32 materialId(Material* mat) {
    if (!mat) nw4r::g3d::ResMat::failConst(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResMatData>::ref());
    return mat->id;
}
static inline void setModelColor(Model* self, const u32* color, const char* name) {
    void* tev;
    void* resource = self->resource;
    Material* mat = GetResMat__Q34nw4r3g3d6ResMdlCFPCc(&resource,name);
    if (mat) {
        for(int i=0; i<2; ++i) {
            Access access;
            u32 id = materialId(mat);
            Holder* holder = self->holders[i];
            __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access,holder->type == 1 ? holder->obj : 0,id);
            u32 copy;
            tev = GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
            copy = *color;
            GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tev,1,&copy);
            DCStore__Q34nw4r3g3d14ResMatTevColorFb(&tev,false);
        }
    }
}

struct MiiData {u8 pad[0x64]; u32 color; u8 pad68[0x38]; Color second;};
struct Head {u8 pad[0x4c]; MiiData* mii;};
extern void* spInstance__13DriverManager;
Color4 fn_1_27CB84(void*,u32);
void fn_1_2C0598(Obj* self,const Color* color) {
    if(self->mii) {
        Model* first=(Model*)self->mdl;
        Color a=*color;
        setModelColor(first,(u32*)&a,lbl_1_data_1FDB8);
        Model* second=(Model*)self->other;
        if(second) {
            Color b=*color;
            setModelColor(second,(u32*)&b,lbl_1_data_1FDB8);
        }
    }
}
static inline void setSecond(Model* self, Head* head) {
    Color second=head->mii->second;
    void* tev;
    void* resource = self->resource;
    Material* mat = GetResMat__Q34nw4r3g3d6ResMdlCFPCc(&resource,lbl_1_data_1FDBC);
    if (mat) {
        for(int i=0; i<2; ++i) {
            Access access;
            u32 id = materialId(mat);
            Holder* holder = self->holders[i];
            __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access,holder->type == 1 ? holder->obj : 0,id);
            u32 copy;
            tev = GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
            copy = *(u32*)&second;
            GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tev,1,&copy);
            DCStore__Q34nw4r3g3d14ResMatTevColorFb(&tev,false);
        }
    }

}
// The colour is stored byte by byte here, which needs the older struct alignment rule.
#pragma push
#pragma legacy_struct_alignment on
void MiiDriverModel_updateParams(Model* self,Head* head) {
    Color4 first=fn_1_27CB84(spInstance__13DriverManager,head->mii->color);
    setModelColor(self,(u32*)&first,lbl_1_data_1FDB8);
    setSecond(self,head);
}
#pragma pop
}
}

// ==== 12
namespace p12 {
extern "C" {

extern u32 kartBody__Q24Kart15KartObjectProxyFv(u32);
extern u32 incItemHitCount__Q24Kart15KartObjectProxyFv(u32);
extern u32 PlayerModel_setAnimation(u32, u32, u32, f32);
}

extern "C" {

struct Color {
    u8 r,g,b,a;
    Color() {}
    Color(const Color& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
    Color(u32 v) : r(v>>24), g(v>>16), b(v>>8), a(v) {}
};
struct Holder { void* obj; int type; };
struct Model { u8 pad[0xc]; void* resource; u32 unk10; Holder* holders[2]; };
struct Material { u8 pad[0xc]; u32 id; };
struct Access { u8 data[0x3c]; };
void Panic(const char*, int, const char*, ...);
Material* GetResMat__Q34nw4r3g3d6ResMdlCFPCc(void**, const char*);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(Access*, void*, u32);
void* GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(Access*);
void GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(void**, int, const u32*);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(void**, bool);

static inline u32 materialId(Material* mat) {
    if (!mat) nw4r::g3d::ResMat::failConst(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResMatData>::ref());
    return mat->id;
}
static inline void setModelColor(Model* self, const Color* color, const char* name) {
    Color copy;
    void* resource = self->resource;
    Material* mat = GetResMat__Q34nw4r3g3d6ResMdlCFPCc(&resource,name);
    if (mat) {
        for(int i=0; i<2; ++i) {
            Access access;
            u32 id = materialId(mat);
            Holder* holder = self->holders[i];
            __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access,holder->type == 1 ? holder->obj : 0,id);
            void* tev = GetResMatTevColorEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
            copy.r=color->r; copy.g=color->g; copy.b=color->b; copy.a=color->a;
            GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(&tev,1,(u32*)&copy);
            DCStore__Q34nw4r3g3d14ResMatTevColorFb(&tev,false);
        }
    }
}
void fn_1_2C09B4(Model* self, const Color* color) { setModelColor(self,color,lbl_1_data_1FDB8); }
void fn_1_2C0ABC(Model* self, const Color* color) { setModelColor(self,color,lbl_1_data_1FDBC); }

// 0x807d14b4 (0x50B)
struct Resource {
    virtual bool isType(const void**);
    u8 pad[0x28];
    void* data;
};
struct Animation { int unk, id, unk8; Resource* resource; };
struct AnimatedModel { u8 pad[0x28]; void* animations; };
struct Position {f32 x,y,z;};
struct Driver {
    u8 pad[0x6c]; AnimatedModel* model;
    u8 pad70[0x38]; bool locked;
    u8 padA9[11]; bool disabled;
    u8 padB5[0x3f]; u16 current, next; bool playing;
    u8 padF9[11]; u8* bones; void* target;
    u8 pad10C[8]; f32 matrix[3][4];
    u8 pad144[0x57c]; Position positions[2];
};
extern const char TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
extern f32 lbl_1_bss_61F0;
Animation* getAnm__11AnmDirectorFUs(void*,u16);
void fn_1_2BAAD8(void*,int,int,void**,f32);
Position* getScale__Q24Kart15KartObjectProxyFv(Driver*);
int PlayerPointers_isBike(Driver*);
static inline bool isBike(Driver* self) {return PlayerPointers_isBike(self)==1;}
struct Pose {
    Quaternion rotation;
    nw4r::math::VEC3 translation;
    void interpolate(const Pose& a, const Pose& b, f32 t) {
        C_QUATLerp(&a.rotation,&b.rotation,&rotation,t);
        PSQUATNormalize(&rotation,&rotation);
        nw4r::math::VEC3Lerp(&translation,&a.translation,&b.translation,t);
    }
};
struct ArmController {
    u8 pad[0x4d]; bool first,second;
    u8 pad4f[9]; f32 frame;
    u8 pad5c[0x9e]; u16 animation;
    u8 padfc[0x18]; Mtx world;
    u8 pad144[0x3a4]; Pose* tracks[3][2];
    Pose pose[2]; f32 blend; int mode; Mtx matrices[2];
};
struct Column {
    f32 x, y, z;
    Column() {}
    Column(f32 x0, f32 y0, f32 z0) { x = x0; y = y0; z = z0; }
};
static inline Column getCol3(const Mtx m) {
    return Column(m[0][3], m[1][3], m[2][3]);
}
static inline void transformArm(ArmController* self,Mtx local,int index,const f32* k) {
    PSMTXQuat(local,&self->pose[index].rotation);
    local[0][3]=self->pose[index].translation.x;
    local[1][3]=self->pose[index].translation.y;
    local[2][3]=self->pose[index].translation.z;
    Position* scale=getScale__Q24Kart15KartObjectProxyFv((Driver*)self);
    if(1.0f==scale->x && 1.0f==scale->y && 1.0f==scale->z) {
        PSMTXConcat(self->world,local,self->matrices[index]);
    } else {
        Column old = getCol3(local);
        local[0][3]*=scale->x;
        local[1][3]*=scale->y;
        local[2][3]*=scale->z;
        PSMTXConcat(self->world,local,self->matrices[index]);
        local[0][3]=old.x; local[1][3]=old.y; local[2][3]=old.z;
    }
}
f32 fn_1_2CEEAC(int,int,int*,int*,f32,f32,f32);
static inline bool isMoving(u32 id) {
    bool result = true;
    if (id > 7) result = false;
    return result;
}
static inline void slerp(Quaternion& out, const Quaternion& a, const Quaternion& b, f32 t) {
    C_QUATLerp(&a, &b, &out, t);
    PSQUATNormalize(&out, &out);
}
static inline void lerp(nw4r::math::VEC3* out, const nw4r::math::VEC3* a, const nw4r::math::VEC3* b, f32 t) {
    nw4r::math::VEC3Lerp(out, a, b, t);
}
static inline void interpolatePose(Pose* out, const Pose* b, const Pose* a, f32 t) {
    const Pose* to = b;
    const Pose* from = a;
    slerp(out->rotation, from->rotation, to->rotation, t);
    lerp(&out->translation, &from->translation, &to->translation, t);
}
// Interpolates both arms and moves the current poses towards the result.
static inline void blendArms(ArmController* self, const Pose* left, const Pose* right, const int& from, const int& to, f32 t) {
    Pose pose;
    Pose* rightPose;
    const Pose* rightFrom;
    Pose* leftPose;
    f32 blend;
    nw4r::math::VEC3* translation;
    const Pose* next;
    const Pose* leftFrom;

    next = &left[to];
    leftFrom = &left[from];
    slerp(pose.rotation, leftFrom->rotation, next->rotation, t);
    translation = &pose.translation;
    lerp(translation, &leftFrom->translation, &next->translation, t);
    leftPose = &self->pose[0];
    blend = self->blend;
    C_QUATLerp(&leftPose->rotation, &pose.rotation, &leftPose->rotation, blend);
    PSQUATNormalize(&leftPose->rotation, &leftPose->rotation);
    lerp(&leftPose->translation, &leftPose->translation, translation, blend);

    next = &right[to];
    rightFrom = &right[from];
    slerp(pose.rotation, rightFrom->rotation, next->rotation, t);
    translation = &pose.translation;
    lerp(translation, &rightFrom->translation, &next->translation, t);
    rightPose = &self->pose[1];
    blend = self->blend;
    C_QUATLerp(&rightPose->rotation, &pose.rotation, &rightPose->rotation, blend);
    PSQUATNormalize(&rightPose->rotation, &rightPose->rotation);
    lerp(&rightPose->translation, &rightPose->translation, translation, blend);
}
void fn_1_2C0BC4(ArmController* self, bool useBody) {
    const f32* k= 0;
    if (isBike((Driver*)self) || useBody) {
        u32 body=kartBody__Q24Kart15KartObjectProxyFv((u32)self);
        PSMTXCopy(*(Mtx*)(body+0x108),self->matrices[0]);
        PSMTXCopy(*(Mtx*)(body+0x138),self->matrices[1]);
        return;
    }
    int mode;
    Pose *left, *right;
    if (self->first) {left=self->tracks[1][0]; right=self->tracks[1][1]; mode=0;}
    else if (self->second) {left=self->tracks[2][0]; right=self->tracks[2][1]; mode=1;}
    else {left=self->tracks[0][0]; right=self->tracks[0][1]; mode=2;}
    if (mode!=self->mode) {
        self->blend=0.07f;
        self->mode=mode;
    }
    Mtx local __attribute__((aligned(8)));
    int a, b;
    u16 id = self->animation;
    bool moving = isMoving(id);
    // The value is in the original constant pool; this use is a guess.
    const int& last=sLastPose;
    f32 t = fn_1_2CEEAC(0, 15, &a, &b, 1.0f, -1.0f, moving ? self->frame : 0.0f);
    if (self->blend < 1.0f) {
        blendArms(self, left, right, a, b, t);
        self->blend += 0.07f;
    } else {
        { const Pose& next = left[b]; const Pose& from = left[a]; interpolatePose(&self->pose[0], &next, &from, t); }
        { const Pose& next = right[b]; const Pose& from = right[a]; interpolatePose(&self->pose[1], &next, &from, t); }
    }
    transformArm(self,local,0,k);
    transformArm(self,local,1,k);
}
void fn_1_2C1100(u32 self) {
    u32 sv0, sv1;
    u32 v1;
    sv1 = self;
    self = (u32)kartBody__Q24Kart15KartObjectProxyFv(self);
    sv0 = self;
    self = self + 0x1C8;
    v1 = sv1 + 0x600;
    PSMTXCopy(*(Mtx*)self, *(Mtx*)v1);
    self = sv0 + 0x1F8;
    v1 = sv1 + 0x630;
    PSMTXCopy(*(Mtx*)self, *(Mtx*)v1);
    return;
}

static inline bool loadAnimation(Driver* self,u32 id) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    bool valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    Resource* chr=valid ? res : 0;
    void* data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,4.0f);
    return true;
}
static inline bool loadAlternate(Driver* self,u32 id) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    bool valid;
    Resource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    Resource* chr=valid ? res : 0;
    void* data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,4.0f);
    return true;
}
static inline void readPosition(Driver* self,int id,int i) {
    if(getAnm__11AnmDirectorFUs(self->model->animations,id)->id != -1) {
        loadAnimation(self,id);
        Position* src=(Position*)(self->bones+0x534);
        self->positions[i].x=src->x;
        self->positions[i].y=src->y;
        self->positions[i].z=src->z;
    }
}
static inline void readAlternate(Driver* self,int id,int i) {
    if(getAnm__11AnmDirectorFUs(self->model->animations,id)->id != -1) {
        loadAlternate(self,id);
        Position* src=(Position*)(self->bones+0x534);
        self->positions[i].x=src->x;
        self->positions[i].y=src->y;
        self->positions[i].z=src->z;
    }
}
void fn_1_2C1150(Driver* self) {
    readPosition(self,21,0);
    readAlternate(self,23,1);
    if (lbl_1_bss_61F0>0.0f) {
        f32 y=self->positions[0].y;
        self->positions[0].y=y<lbl_1_bss_61F0?lbl_1_bss_61F0:y;
    }
}
f32 getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(Driver*);
Position* PlayerPointers_getMalCol2(Driver*);
f32 KartObjectProxy_getTriggersCollisionRadius(Driver*);
Position* getScale__Q24Kart15KartObjectProxyFv(Driver*);
Position* getPos__Q24Kart15KartObjectProxyCFv(Driver*);

static inline f32 mixRange(f32 a,f32 b,f32 t){return a+t*(b-a);}
void fn_1_2C1368(Driver* self,bool side,Position* world,Position* pos,f32 height) {
    const f32* k= 0;
    Position local;
    local.x=0.0f;
    local.y=side?self->positions[0].y:self->positions[1].y;
    local.z=side?self->positions[0].z:self->positions[1].z;
    if (!side) {
        f32 speed=getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self);
        f32 scale=5.0f*(1.0f+PlayerPointers_getMalCol2(self)->y);
        scale=scale < 1.0f ? 1.0f : scale;
        f32 hi=(height+KartObjectProxy_getTriggersCollisionRadius(self))/scale;
        f32 amount=mixRange(0.0f,hi,1.0f-speed);
        local.y+=amount;
        local.z-=amount;
    }
    Position size=*getScale__Q24Kart15KartObjectProxyFv(self);
    if (size.y<1.0f) size.y=1.0f;
    f32 sz=size.z,sy=size.y,sx=size.x;
    local.z=local.z*sz;
    local.y=local.y*sy;
    local.x=local.x*sx;
    PSMTXMultVec(self->matrix,(Vec*)&local,(Vec*)world);
    Position* source=getPos__Q24Kart15KartObjectProxyCFv(self);
    pos->x=source->x; pos->y=source->y; pos->z=source->z;
}
int PlayerPointers_isBike(Driver*);
static inline bool bike(Driver* self) {return PlayerPointers_isBike(self)==1;}
} // extern "C"
} // namespace p12

void DriverController::startTrick(u32 slot, u32 param) {
  using namespace p12;
  Driver* self = (Driver*)this;
    const f32* k= 0;
    if(self->locked) return;
    if(self->disabled) return;
    u32* data=(u32*)self;
    data[11]=30;
    data[14]=slot;
    data[15]=param;
    *(f32*)(data+18)=bike(self) ? sTable5D4[data[14]] : sTable5E0[data[14]];
    data[12]=bike(self) ? sTable5BC[data[14]] : sTable5C8[data[14]];
}

namespace p12 {
extern "C" {

// 0x807d19c8 (0x98B)
void fn_1_2C1614(u32 self) {
    incItemHitCount__Q24Kart15KartObjectProxyFv(self);
    if (*(u8*)(self+0xa8)) return;
    if (*(u8*)(self+0xb4)) return;
    u32 id = *(u16*)(self+0xfa);
    bool busy = (8 <= id && 10 >= id) || (21 <= id && 40 >= id && id != 22);
    if (!busy) PlayerModel_setAnimation(self, 20, 1, 0.1f);
}

bool isBlendingChr__13ModelDirectorCFv(AnimatedModel*);
static inline bool inRange(u32 id,u32 lo,u32 hi){return lo<=id && hi>=id;}
void fn_1_2C16AC(Driver* self) {
    const f32* k= 0;
    f32 blend=0.1f;
    if(inRange(self->next,8,10) || (!bike(self) && inRange(self->next,2,3))) blend=0.05f;
    else if(self->next==1) blend=bike(self)?0.1f:0.07f;
    else if(self->current==1 && (!self->next || self->next==5)) blend=0.05f;
    u16 id=self->next;
    if((u16)(id+0x10000-6)<=1) blend=0.07f;
    bool busy=self->playing ? isBlendingChr__13ModelDirectorCFv(self->model) : false;
    bool changed=busy ? false : PlayerModel_setAnimation((u32)self,id,1,blend);
    if(changed) self->current=self->next;
}

// 0x807d1bdc (0x1CB)
bool fn_1_2C1828(void*, u32 id) { return id <= 4 || id == 6; }

// 0x807d1bf8 (0x1CB)
bool fn_1_2C1844(u32 self, u32 arg1) {
    u32 v0;
    u32 ca;
    ca = ((u32)6 >= arg1) ? 1u : 0u;
    v0 = (u32)6 - arg1;
    self = 6;
    self = self | ~arg1;
    v0 = v0 >> 1;
    v0 = self - v0;
    self = v0 >> 31;
    return (bool)self;
}
// 0x807d1c14 (0x2CB)
bool fn_1_2C1860(void*, u32 id) { return !id || (1 <= id && 7 >= id && id != 6); }

// 0x807d1c40 (0x1CB)
bool fn_1_2C188C(void*, u32 id) { return 2 <= id && 3 >= id; }

// 0x807d1c5c (0x1CB)
bool fn_1_2C18A8(void*, u32 id) { return 8 <= id && 10 >= id; }

// 0x807d1c78 (0x1CB)
bool fn_1_2C18C4(void*, u32 id) { return 31 <= id && 39 >= id; }

// 0x807d1c94 (0x1CB)
bool fn_1_2C18E0(void*, u32 id) { return 31 <= id && 40 >= id; }

}
}

// ==== 13
namespace p13 {

struct KartState {
    u8 pad00[0x4];
    u32 f04;
    u32 f08;
};

struct KartPointers {
    u8 pad00[0x4];
    KartState* state;
};

struct AnimObj {
    virtual float v08(); // 0x08
    virtual float v0c(); // 0x0c
};

struct Sub6C {
    u8 pad00[0x28];
    void* f28;
};

struct DriverModel {
    KartPointers* ptrs; // 0x00
    u8 pad04[0x28];
    s32 f2C;            // 0x2c
    u8 pad30[0x3c];
    Sub6C* f6C;         // 0x6c
    u8 pad70[0x8a];
    u16 fFA;            // 0xfa
};

extern "C" AnimObj* getActive__11AnmDirectorCF7AnmType(void*, int);
extern "C" u32 PlayerPointers_isBike(DriverModel*);
extern "C" void* kartMove__Q24Kart15KartObjectProxyFv(DriverModel*);
extern "C" s32 getAppliedHopStickX__Q24Kart8KartMoveFv(void*);

static inline bool isAnimFinished(DriverModel* self, u32 id) {
    bool ok = true;
    bool skip = (id < 0x14 || id > 0x19 || id == 0x16) ? true : false;
    if (!skip) {
        AnimObj* anim = getActive__11AnmDirectorCF7AnmType(self->f6C->f28, 0);
        float endFrame = anim->v08();
        if (!((anim->v0c() >= endFrame) ? true : false)) {
            ok = false;
        }
    }
    return ok;
}

/* fn_1_2C18FC */
extern "C" bool fn_1_2C18FC(DriverModel*, u32 id) {
    return !(id < 0x1b) && !(id > 0x1c);
}

/* fn_1_2C1918 */
extern "C" bool fn_1_2C1918(DriverModel*, u32 id) {
    return !(id < 0x1b) && !(id > 0x28);
}

/* fn_1_2C1934 */
extern "C" bool fn_1_2C1934(DriverModel*, u32 id) {
    return !(id < 0x1) && !(id > 0x4);
}

/* fn_1_2C1950 */
} // namespace p13

bool DriverController::vf20() {
  using namespace p13;
  DriverModel* self = (DriverModel*)this;
    bool r31 = false;
    bool r30 = false;
    bool r29 = false;
    u32 id = self->fFA;
    bool not1B = !(id >= 0x1b) || !(id <= 0x28);
    if (not1B) {
        bool ok = true;
        bool skip = !(id >= 0x14) || !(id <= 0x19) || id == 0x16;
        if (!skip) {
            AnimObj* anim = getActive__11AnmDirectorCF7AnmType(self->f6C->f28, 0);
            float endFrame = anim->v08();
            if (!((anim->v0c() >= endFrame) ? true : false)) {
                ok = false;
            }
        }
        if (ok) {
            r29 = true;
        }
    }
    if (r29) {
        if (!(self->ptrs->state->f08 & 1)) {
            r30 = true;
        }
    }
    if (r30) {
        if (!(self->ptrs->state->f04 & 0x10)) {
            r31 = true;
        }
    }
    return r31;
}

namespace p13 {

/* fn_1_2C1A80 */
} // namespace p13

bool DriverControllerBike::vf20() {
  using namespace p13;
  DriverModel* self = (DriverModel*)this;
    bool r30 = false;
    bool r29 = false;
    bool r28 = false;
    bool r27 = false;
    u32 id = self->fFA;
    bool not1B = !(id >= 0x1b) || !(id <= 0x28);
    if (not1B) {
        bool ok = true;
        bool skip = !(id >= 0x14) || !(id <= 0x19) || id == 0x16;
        if (!skip) {
            AnimObj* anim = getActive__11AnmDirectorCF7AnmType(self->f6C->f28, 0);
            float endFrame = anim->v08();
            if (!((anim->v0c() >= endFrame) ? true : false)) {
                ok = false;
            }
        }
        if (ok) {
            r27 = true;
        }
    }
    if (r27) {
        if (!(self->ptrs->state->f08 & 1)) {
            r28 = true;
        }
    }
    if (r28) {
        if (!(self->ptrs->state->f04 & 0x10)) {
            r29 = true;
        }
    }
    if (r29) {
        if (self->f2C <= 0) {
            r30 = true;
        }
    }
    return r30;
}

namespace p13 {

/* fn_1_2C1BCC */
extern "C" bool fn_1_2C1BCC(DriverModel* self) {
    bool ok = true;
    if ((self->ptrs->state->f04 & 0x10000008) == 0) {
        bool c = false;
        bool isBike = (PlayerPointers_isBike(self) == 1);
        if (!isBike) {
            bool hasHop = (getAppliedHopStickX__Q24Kart8KartMoveFv(kartMove__Q24Kart15KartObjectProxyFv(self)) != 0);
            if (hasHop) {
                c = true;
            }
        }
        if (!c) {
            ok = false;
        }
    }
    return ok;
}

/* fn_1_2C1C68 */
extern "C" bool fn_1_2C1C68(DriverModel*, u32 id) {
    return !(id < 0x2) && !(id > 0x4);
}

/* fn_1_2C1C84 */
extern "C" bool fn_1_2C1C84(DriverModel*, u32 id) {
    return !(id < 0x14) && !(id > 0x28) && id != 0x16 && id != 0x1d;
}

/* fn_1_2C1CB0 */
extern "C" bool fn_1_2C1CB0(DriverModel* self, u32 id) {
    return fn_1_2C1C68(self, id) || fn_1_2C1C84(self, id);
}

/* fn_1_2C1CEC */
extern "C" bool fn_1_2C1CEC(DriverModel*, u32 id) {
    return !(id < 0x8) && !(id > 0xa);
}

/* fn_1_2C1D08 */
extern "C" bool fn_1_2C1D08(DriverModel*, u32 id) {
    return !(id < 0x15) && !(id > 0x28) && id != 0x16;
}

/* fn_1_2C1D2C */
extern "C" bool fn_1_2C1D2C(DriverModel* self, u32 id) {
    return fn_1_2C1CEC(self, id) || fn_1_2C1D08(self, id);
}

/* fn_1_2C1D60 */
extern "C" bool fn_1_2C1D60(DriverModel*, u32 id) {
    return !(id < 0x14) && !(id > 0x19);
}

/* fn_1_2C1D7C */
extern "C" bool fn_1_2C1D7C(DriverModel*, u32 id) {
    return id <= 7u;
}

/* fn_1_2C1D98 */
extern "C" bool fn_1_2C1D98(DriverModel*, u32 id) {
    return !(id < 0x14) && !(id > 0x28);
}

/* fn_1_2C1DB4 */
extern "C" bool fn_1_2C1DB4(DriverModel* self, u32 id) {
    return fn_1_2C1D7C(self, id) || fn_1_2C1D98(self, id);
}
}

// ==== 14
namespace p14 {
using nw4r::math::VEC3;
struct _VC_0_C_1_0_void {
    virtual void _p0() = 0;
    virtual void call() = 0;
};
struct _VC_0_1C_1_1_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void call(f32) = 0;
};
struct VObj {
  virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
  virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
  virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
  virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
  virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
  virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
  virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
  virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
  virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
  virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
  virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
  virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
  virtual void vc8(); virtual void vcc(); virtual void vd0(); virtual void vd4();
  virtual void vd8(); virtual void vdc(); virtual void ve0(); virtual void ve4();
  virtual void ve8(); virtual void vec(); virtual void vf0(); virtual void vf4();
  virtual void vf8(); virtual void vfc(); virtual void v100(); virtual void v104();
  virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114();
  virtual void v118(); virtual void v11c(); virtual void v120(); virtual void v124();
  virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
  virtual void v138(); virtual void v13c();
};

extern "C" {
extern u32 getActive__11AnmDirectorCF7AnmType(u32, u32);
extern u32 isBlendingChr__13ModelDirectorCFv(u32);
}
extern "C" {

bool fn_1_2C1DD8(void*, u32 id) { return 0x15 <= id && 0x17 >= id; }
bool fn_1_2C1DF4(void*, u32 id) { return id == 0x15 || id == 0x17; }
bool fn_1_2C1E10(void*, u32 id) {
    return !((0x14 <= id && 0x19 >= id) || (0x1f <= id && 0x28 >= id)) || id == 0x28;
}

struct File {void* data;};
struct DirectorSet {
    u8 pad[0x68];
    File file;
    void* primary;
    void* secondary;
    void* pair;
    u8 pad78[0x30];
    bool simple;
    u8 padA9[0xf];
    u32 group;
    u8 padBC[0x1c];
    void* directors[6];
    u32 count;
    u8 padF4[0x81];
    u8 pattern[41], transform[41], pad1C7;
    u16 current[2];
};
void* __nw__FUl(u32);
void* __ct__13ModelDirectorFUlP8ClipInfoUl(void*, int, u32, int);
void* __ct__17ModelDirectorPairFP13ModelDirectorP13ModelDirectorf(void*,void*,void*,f32);
bool hasModel__13ModelDirectorFPCcRCQ34nw4r3g3d7ResFile(const char*,File*);
void load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(void*,const char*,File*,int);
int PlayerPointers_isBike(DirectorSet*);
bool GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc(File*,const char*);
bool GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc(File*,const char*);
bool GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(File*,const char*);
void linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(void*,u16,File,const char*,int,int,const char*,int,int);
void linkEmptyAnimation__13ModelDirectorFUs(void*,u16);
static inline void* createDirector(DirectorSet* self,bool ghost,int flags) {
    void* mem=__nw__FUl(0x4c);
    if (mem) mem=__ct__13ModelDirectorFUlP8ClipInfoUl(mem,ghost?1:10,self->group,flags);
    return mem;
}
static inline bool bike(DirectorSet* self) {return PlayerPointers_isBike(self)==1;}
static inline const char* animationNameEntry(DirectorSet* self, const AnimationInfo& entry) {
    bool isBike=bike(self);
    bool alternate=false;
    if (!isBike && entry.kartName) alternate=true;
    return alternate ? entry.kartName : entry.bikeName;
}
static inline const char* animationName(DirectorSet* self,u16 i) {
    return animationNameEntry(self, sAnimationInfos[i]);
}
void DriverController_createModelDirectors(DirectorSet* self,void** first,void** second,File* file,bool ghost) {
    self->file=*file;
    if (self->simple) {
        const char* name="model_cpu";
        if (!hasModel__13ModelDirectorFPCcRCQ34nw4r3g3d7ResFile(name,file)) name="model";
        else if (!hasModel__13ModelDirectorFPCcRCQ34nw4r3g3d7ResFile(name,file)) name="model_lod";
        *first=createDirector(self,ghost,0);
        *second=0;
        load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(*first,name,file,0);
        self->pair=0;
        self->directors[self->count++]=*first;
    } else if (hasModel__13ModelDirectorFPCcRCQ34nw4r3g3d7ResFile("model_lod",file)) {
        *first=createDirector(self,ghost,0x100);
        *second=createDirector(self,ghost,0x200);
        load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(*first,"model",file,0);
        load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(*second,"model_lod",file,0);
        void* pair=__nw__FUl(12);
        if(pair) pair=__ct__17ModelDirectorPairFP13ModelDirectorP13ModelDirectorf(pair,self->primary,self->secondary,0.0f);
        self->pair=pair;
        self->directors[self->count++]=*first;
        self->directors[self->count++]=*second;
    } else {
        *first=createDirector(self,ghost,0);
        *second=0;
        load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(*first,"model",file,0);
        self->pair=0;
        self->directors[self->count++]=*first;
    }
    if(self->simple) return;
    const AnimationInfo* table;
    u16 id;
    u16 i;
    for(id=0;id<41;++id) {
        const char* name=animationName(self,id);
        bool found=false;
        int type=sAnimationInfos[id].type;
        switch (type) {
        case 0:
            if (GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc(file,name)) {
                linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(*first,id,*file,name,0,1,"brasd/driver_model",9,0);
                found=true;
            }
            break;
        case 3:
            if(GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc(file,name)) {
                linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(*first,id,*file,name,3,0,0,9,0);
                found=true;
            }
            break;
        case 2:
            if(GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(file,name)) {
                linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(*first,id,*file,name,2,0,0,9,0);
                found=true;
            }
        }
        if(!found) linkEmptyAnimation__13ModelDirectorFUs(*first,id);
    }
    table = sAnimationInfos;
    for(i=0;i<41;++i) {
        if(table[i].type!=0 || table[i].isSkipped) {
            self->pattern[i]=255;
            self->transform[i]=255;
            continue;
        }
        const char* name = animationNameEntry(self, table[i]);
        if(GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc(file,name)) {
            linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->primary,id,*file,name,3,0,0,9,0);
            self->pattern[i]=id++;
        } else self->pattern[i]=255;
        if(GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc(file,name)) {
            linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->primary,id,*file,name,2,0,0,9,0);
            self->transform[i]=id++;
        } else self->transform[i]=255;
    }
    self->current[0]=self->current[1]=255;
}

// 0x807d2784 (0x14B)
void fn_1_2C23D0(u32 self) {
    VObj* p = *(VObj**)((u8*)self + 0xC);
    p->v13c();
}


struct AnimManager {
    u8 pad[0x28];
    AnmDirector* animations;
    bool hasActive(AnmType t) { return animations->hasActive(t); }
    AnmHolder* getActive(AnmType t) { return animations->getActive(t); }
};
struct Callback {
    u8 padding[12];
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void reset();
};
struct DriverAnimation {
    u8 pad[0xc]; void* sound;
    u8 pad10[0x5c]; AnimManager* model;
    u8 pad70[0x38]; bool locked;
    u8 padA9[11]; bool disabled;
    u8 padB5[0x43]; bool playing;
    u8 padF9; u16 current, previous;
    u8 padFE[0xca]; u16 next[2];
    u8 pad1cc[0x10c]; int timer;
    u8 pad2dc[8]; Callback* callback;
    u8 pad2e8[0x3f4]; int duration; void* item;
    bool isSideAnim(bool side) {
        u32 id;
        if (model->hasActive(ANM_TYPE_CHR)) {
            id = model->getActive(ANM_TYPE_CHR)->mIdx;
        } else {
            id = 255;
        }
        u32 expected = 25;
        if (side) expected = 24;
        return expected == id;
    }
};
void CharacterActor_playCharacterSoundConditional(void*,int);
void fn_1_3550F4(void*,u32);
int* getAnm__11AnmDirectorFUs(u32,u32);
void play__11AnmDirectorFUsff(u32,u32,f32,f32);
void fn_1_80C9C(DriverAnimation*,int,int,int);
void fn_1_80C90(DriverAnimation*,int,int,int);
static inline bool special(u16 id) { return id==21 || id==23; }
static inline bool resets(u32 id) {return id<=7 || (20<=id && 40>=id);}
static inline void startAnimation(DriverAnimation* self,u32 id) {
    fn_1_3550F4(self->sound,id);
    if (getAnm__11AnmDirectorFUs((u32)self->model->animations,id)[1]==-1) return;
    if (resets(id)) self->timer=0;
    self->previous=self->current;
    play__11AnmDirectorFUsff((u32)self->model->animations,id,0.0f,1.0f);
    self->next[0]=255; self->next[1]=255;
    self->playing=false;
    self->current=id;
    if (self->callback) self->callback->reset();
    if (special(self->previous) && !special(self->current)) fn_1_80C9C(self,1,0,1);
}
void throwObj__6DriverFPQ24Item7ItemObj(DriverAnimation* self,u32* item) {
    bool side=(item[30]>>25)&1;
    CharacterActor_playCharacterSoundConditional(self->sound,side);
    if (self->locked) return;
    if (self->disabled) return;
    u32 id=23;
    if (side) id=21;
    startAnimation(self,id);
    fn_1_80C90(self,1,1,1);
    self->duration=4;
    self->item=item;
}
void fn_1_2C258C(DriverAnimation* self,bool side) {
    if (self->locked) return;
    if (self->disabled) return;
    u32 id=25;
    if (side) id=24;
    startAnimation(self,id);
}
bool fn_1_2C26F4(DriverAnimation* self, bool side) {
    return self->isSideAnim(side);
}

// 0x807d2b2c (0x3CB)
void fn_1_2C2778(u32 self) {
    u32 v1;
    v1 = 0;
    self = *(u32*)((u8*)self + 0x6C);
    self = *(u32*)((u8*)self + 0x28);
    self = (u32)getActive__11AnmDirectorCF7AnmType(self, v1);
    ((_VC_0_C_1_0_void*)self)->call();
    return;
}

// 0x807d2b68 (0x4CB)
void fn_1_2C27B4(u32 self, f32 farg0) {
    u32 v1;
    f32 fs0;
    self = *(u32*)((u8*)self + 0x6C);
    fs0 = farg0;
    v1 = 0;
    self = *(u32*)((u8*)self + 0x28);
    self = (u32)getActive__11AnmDirectorCF7AnmType(self, v1);
    farg0 = fs0;
    ((_VC_0_1C_1_1_void*)self)->call(farg0);
    return;
}
}
}

// ==== 15
namespace p15 {
using nw4r::math::VEC3;

extern "C" {
struct WheelContact { u32 flags; u8 pad[12]; VEC3 normal; };
u16 getWheelCount__Q24Kart15KartObjectProxyFv(void*);
WheelContact* wheelColInfo__Q24Kart15KartObjectProxyCFl(void*,int);
VEC3* KartObjectProxy_getWheelSpeed(void*,int);
void ClipInfoMgr_normalizeVector(VEC3*,VEC3);
static inline void subtract(VEC3* out,VEC3* a,VEC3* b) { nw4r::math::VEC3Sub(out,a,b); }
static inline f32 dot(VEC3* a,VEC3* b) { return nw4r::math::VEC3Dot(a,b); }
bool fn_1_2C2800(void* self, const VEC3* pos, VEC3* normal, VEC3* offset, f32 height) {
    normal->z=normal->y=normal->x= 0;
    offset->z=offset->y=offset->x= 0;
    int count=0;
    int i=0;
    int wheels=getWheelCount__Q24Kart15KartObjectProxyFv(self);
    for(;i<wheels;++i) {
        WheelContact* wheel=wheelColInfo__Q24Kart15KartObjectProxyCFl(self,i);
        if(wheel->flags & 1) {
            nw4r::math::VEC3Add(normal,normal,&wheel->normal);
            nw4r::math::VEC3Add(offset,offset,KartObjectProxy_getWheelSpeed(self,i));
            ++count;
        }
    }
    if(!count) return false;
    if(count>=2) {
        ClipInfoMgr_normalizeVector(normal,*normal);
        *offset*=1.0f/count;
    }
    nw4r::math::VEC3Sub(offset,pos,offset);
    f32 depth=nw4r::math::VEC3Dot(offset,normal)-height;
    if(depth>=0.0f) return false;
    nw4r::math::VEC3Scale(offset,normal,-depth);
    return true;
}
}
}

// ==== 16
namespace p16 {
struct ModelHolder {
    u8 unk_00[0x4C];
    void* unk_4C;
};
struct AnimationState : public Kart::KartObjectProxy {
    u8 unk_0C[0x60];
    void* model;
    u8 unk_70[0x88];
    u8 playing;
    u8 unk_F9;
    u16 current;
    u16 previous;
    u8 unk_FE;
    u8 unk_FF;
    ModelHolder* unk_100;
    u8 unk_104[0x40];
    u8 enabled[3];
    u8 unk_147[3];
    u8 arms;
    u8 legs;
    u8 flags[128];
};

extern "C" {
extern u32 PlayerPointers_isBike(const AnimationState*);
extern u32 isBlendingChr__13ModelDirectorCFv(void*);
extern int getCharacterWeightClass(int);
extern int PlayerPointers_getVehicle(const AnimationState*);

u32 fn_1_2C29F4(u32* models, int index) {
    bool alternate = false;
    if (index == 0 && models[1]) alternate = true;
    return alternate ? models[1] : models[0];
}

// 0x807d2ddc (0x8B)
s32 fn_1_2C2A28() {
    return 4;
}

// 0x807d2de4 (0x8B)
u8 fn_1_2C2A30(const AnimationState* self) {
    return self->unk_FE;
}

// 0x807d2dec (0x8CB)
static inline bool blending(const AnimationState* s) {
    return s->playing ? isBlendingChr__13ModelDirectorCFv(s->model) : false;
}

bool fn_1_2C2A38(AnimationState* self) {
    if (!self->arms || !self->enabled[0]) return false;
    bool enabled = (self->flags[self->current] >> 0) & 1;
    if (enabled) {
        enabled = (self->flags[self->previous] >> 0) & 1;
        if (!enabled) enabled = !blending(self);
    }
    return enabled;
}

// 0x807d2e78 (0x8CB)
bool fn_1_2C2AC4(AnimationState* self) {
    if (!self->arms || !self->enabled[0]) return false;
    bool enabled = (self->flags[self->current] >> 1) & 1;
    if (enabled) {
        enabled = (self->flags[self->previous] >> 1) & 1;
        if (!enabled) enabled = !blending(self);
    }
    return enabled;
}

// 0x807d2f04 (0xA8B)
bool fn_1_2C2B50(AnimationState* self) {
    if (!self->legs || !self->enabled[1]) return false;
    if (self->kartState()->on(Kart::KART_FLAG_CRUSHED)) return false;
    bool enabled = (self->flags[self->current] >> 2) & 1;
    if (enabled) {
        enabled = (self->flags[self->previous] >> 2) & 1;
        if (!enabled) enabled = !blending(self);
    }
    return enabled;
}

// 0x807d2fac (0xA8B)
bool fn_1_2C2BF8(AnimationState* self) {
    if (!self->legs || !self->enabled[1]) return false;
    if (self->kartState()->on(Kart::KART_FLAG_CRUSHED)) return false;
    bool enabled = (self->flags[self->current] >> 3) & 1;
    if (enabled) {
        enabled = (self->flags[self->previous] >> 3) & 1;
        if (!enabled) enabled = !blending(self);
    }
    return enabled;
}

// 0x807d3054 (0x50B)
bool fn_1_2C2CA0(AnimationState* self) {
    if (!self->legs || !self->enabled[2]) return false;
    if (self->kartState()->on(Kart::KART_FLAG_CRUSHED)) return false;
    return (self->flags[self->current] >> 4) & 1;
}

// 0x807d30a4 (0x50B)
bool fn_1_2C2CF0(AnimationState* self) {
    if (!self->legs || !self->enabled[2]) return false;
    if (self->kartState()->on(Kart::KART_FLAG_CRUSHED)) return false;
    return (self->flags[self->current] >> 5) & 1;
}

// 0x807d30f4 (0xCB)
void* fn_1_2C2D40(AnimationState* self) {
    return self->unk_100->unk_4C;
}

// 0x807d3100 (0x88B)
static inline bool isBike(const AnimationState* self) { return PlayerPointers_isBike(self) == 1; }
static inline int character(const AnimationState* self) { return self->kartSettings()->character; }
static inline bool isTurn(u32 id) { return 2 <= id && 3 >= id; }

bool fn_1_2C2D4C(AnimationState* self) {
    bool ret = false;
    bool isBikeState5 = false;
    if (isBike(self) && self->current == 5) {
        isBikeState5 = true;
    }
    if (isBikeState5 && character(self) != 0x13) {
        ret = true;
    }
    return ret;
}

// 0x807d37b4 (0x1CB)
void fn_1_2C2DD4(AnimationState* self, u8* flags, u32 id) {
    int driver = character(self);
    if (isBike(self) && getCharacterWeightClass(character(self)) == 0) *flags &= ~12;
    if (self->unk_FE) {
        bool special = driver == 0 || driver == 7;
        if (*flags & 16) {
            *flags &= ~16;
            if (!special) *flags |= 4;
        }
        if (*flags & 32) {
            *flags &= ~32;
            if (!special) *flags |= 8;
        }
        if (special) *flags &= ~64;
    }
    if (driver == 19 && (isTurn(id) || id == 7 || id == 40)) *flags &= ~3;
    if ((u16)(id + 0x10000 - 21) <= 1) {
        bool mark = false;
        switch (PlayerPointers_getVehicle(self)) {
        case 26: case 29: case 35: mark = driver == 2; break;
        case 19: case 25: case 28: mark = driver == 20 || driver == 18; break;
        case 22: case 31: case 34:
            mark = driver == 0 || driver == 7 || driver == 18;
            break;
        }
        if (mark) *flags |= 1;
    }
}


void fn_1_2C2FD8(EGG::Matrix34f* pose, EGG::Matrix34f* local, const EGG::Vector3f* scale, EGG::Matrix34f* world) {
    if (1.0f == scale->x && 1.0f == scale->y && 1.0f == scale->z) {
        PSMTXConcat(pose->mtx, local->mtx, world->mtx);
    } else {
        nw4r::math::VEC3 pos;
        const float x = ((const EGG::Matrix34f*)local)->mtx[0][3];
        const float y = ((const EGG::Matrix34f*)local)->mtx[1][3];
        const float z = ((const EGG::Matrix34f*)local)->mtx[2][3];
        pos.x = x;
        pos.y = y;
        pos.z = z;
        local->mtx[0][3] *= scale->x;
        local->mtx[1][3] *= scale->y;
        local->mtx[2][3] *= scale->z;
        PSMTXConcat(pose->mtx, local->mtx, world->mtx);
        local->mtx[0][3] = pos.x;
        local->mtx[1][3] = pos.y;
        local->mtx[2][3] = pos.z;
    }
}
}
}

// ==== 17
namespace p17 {
using nw4r::math::VEC3;

extern "C" {
struct AnimationResource {
    virtual bool isType(const void**);
    u8 pad[0x28];
    void* data;
};
struct Animation { int unk, id, unk8; AnimationResource* resource; };
struct AnimatedModel { u8 pad[0x28]; void* animations; };
struct Matrix34f {
    Mtx mtx;
    void inverseTo(Matrix34f& dst) const {PSMTXInverse(mtx,dst.mtx);}
    void multiplyTo(const Matrix34f& rhs,Matrix34f& dst) const {PSMTXConcat(mtx,rhs.mtx,dst.mtx);}
};
struct Bone { u8 pad[0x24]; Matrix34f matrix; u8 tail[0xc]; };
struct Skeleton {
    u8 pad[0x68];
    void* file;
    AnimatedModel* model;
    u8 pad70[0x94];
    Bone* bones;
    void* target;
    const Matrix34f& boneMatrix(int i) const {return bones[i].matrix;}
};
extern const char TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes[];
Animation* getAnm__11AnmDirectorFUs(void*,u32);
void fn_1_2BAAD8(void*,int,int,void**,f32);
static inline bool sampleAnimation(Skeleton* self,u32 id,f32 frame) {
    if (getAnm__11AnmDirectorFUs(self->model->animations,id)->id == -1) return false;
    void* data;
    bool valid;
    AnimationResource* res=getAnm__11AnmDirectorFUs(self->model->animations,id)->resource;
    valid=false;
    if (res) {
        const void* type=TYPE_NAME__Q34nw4r3g3d12AnmObjChrRes;
        if (res->isType(&type)) valid=true;
    }
    AnimationResource* chr=valid ? res : 0;
    data=chr->data;
    fn_1_2BAAD8(self->target,0,0,&data,frame);
    return true;
}
void* GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc(void**,const char*);
static inline int frameCount(void* res) {
    if (!res) nw4r::g3d::ResAnmChr::fail(nw4r::g3d::FunctionName<nw4r::g3d::ThisFile, nw4r::g3d::ResAnmChrData>::ref());
    return *(u16*)((u8*)res+0x20);
}
static inline void storeTrack(BonePose* dst,const Matrix34f& m) {
    dst->translation.x=m.mtx[0][3]; dst->translation.y=m.mtx[1][3]; dst->translation.z=m.mtx[2][3];
    C_QUATMtx(&dst->rotation,(MtxPtr)m.mtx);
}
int fn_1_2C30A4(Skeleton* self,BonePose** tracks,const char* name,u32 id,int a,int b) {
    f32 firstFrame=id==0?15.0f:0.0f;
    if (!sampleAnimation(self,id,firstFrame)) return 0;
    Matrix34f baseA, baseB, world;
    self->boneMatrix(14).inverseTo(baseA);
    baseA.multiplyTo(self->boneMatrix(a),baseA);
    baseA.inverseTo(baseA);
    self->boneMatrix(a).inverseTo(baseB);
    baseB.multiplyTo(self->boneMatrix(b),baseB);
    baseB.inverseTo(baseB);
    void* res=GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc(&self->file,name);
    if (!res) return 0;
    int count=frameCount(res);
    tracks[0]=new BonePose[count];
    tracks[1]=new BonePose[count];
    for(int i=0;i<count;++i) {
        Matrix34f localA, localB;
        void* data=res;
        fn_1_2BAAD8(self->target,0,0,&data,(f32)i);
        self->boneMatrix(14).inverseTo(localA);
        localA.multiplyTo(self->boneMatrix(a),localA);
        baseA.multiplyTo(localA,world);
        storeTrack(&tracks[0][i],world);
        self->boneMatrix(a).inverseTo(localB);
        localB.multiplyTo(self->boneMatrix(b),localB);
        baseB.multiplyTo(localB,world);
        storeTrack(&tracks[1][i],world);
    }
    return count;
}
}
}

// ==== 18
namespace p18 {
using nw4r::math::VEC3;

struct Reaction {
    int id, timer, kind;
    f32 intensity;
    bool left, special;
    void start(int action, int type, f32 amount, bool side) {
        if (timer >= 6 || action == 7) {
            if (timer >= 60) special = action == 4 || action == 5;
            timer = 0; id = action; kind = type; intensity = amount; left = side;
        }
    }
};

struct ModelLodTarget {
    u8 unk_00[0x48];
    f32* distancePtr;
};

struct ModelLodHolder {
    ModelLodTarget* target;
};

struct MtxHolder {
    u8 unk_00[0x18];
    Mtx mtx18;
    Mtx mtx48;
};

struct DriverModelView : public Kart::KartObjectProxy {
    u8 unk_0C[0x18];
    ModelLodHolder* unk_24;   // 0x24
    ModelLodTarget* unk_28;   // 0x28
    u8 unk_2C[0x48];
    void* unk_74;             // 0x74
    u8 unk_78[0x34];
    f32 unk_AC;               // 0xAC
    u8 unk_B0[0x24];
    u8 unk_D4;                // 0xD4
    u8 unk_D5;                // 0xD5
    u8 unk_D6[2];
    void* unk_D8[6];          // 0xD8..0xEF
    u32 unk_F0;               // 0xF0
    u16 unk_F4;               // 0xF4
    u8 unk_F6[0xA];
    ModelLodTarget* unk_100;  // 0x100
    u8 unk_104[0x43];
    u8 unk_147;               // 0x147
    u8 unk_148;               // 0x148
    u8 unk_149[0x19B];
    MtxHolder* unk_2E4;       // 0x2E4
    u8 unk_2E8[0x1C4];
    Reaction* reaction;       // 0x4AC
};

extern "C" {

extern u32 PlayerPointers_isBike(const DriverModelView*);
extern u32 setDistance__17ModelDirectorPairFf(void*, f32);
VEC3* PlayerPointers_getPlayerPhysicsHolderPosition(const DriverModelView*);
void fn_1_2CE770(VEC3*, const EGG::Matrix34f*, VEC3*);
bool ClipInfoMgr_normalizeVector(VEC3*, VEC3);

static inline bool isBike(const DriverModelView* self) { return PlayerPointers_isBike(self) == 1; }
static inline f32 absf(f32 x) { return __fabsf(x); }
static inline int selectAction(bool bike, int kartAction, int bikeAction) {
    int action = kartAction;
    if (bike) action = bikeAction;
    return action;
}

void fn_1_2C3400(DriverModelView* self, void* item) {
    self->unk_D8[self->unk_F0++] = item;
}

// from race/MiiDriverModel.cpp

// 0x807d37d0 (0x4CB)
bool fn_1_2C341C(DriverModelView* self, Mtx out) {
    if (self->unk_147 && self->unk_D4) {
        PSMTXCopy(self->unk_2E4->mtx18, out);
        return true;
    }
    return false;
}

// from race/MiiDriverModel.cpp

// 0x807d381c (0x4CB)
bool fn_1_2C3468(DriverModelView* self, Mtx out) {
    if (self->unk_148 && self->unk_D5) {
        PSMTXCopy(self->unk_2E4->mtx48, out);
        return true;
    }
    return false;
}

// 0x807d3e68 (0xA8B)
bool fn_1_2C34B4(DriverModelView* self, Mtx out) {
    if (self->unk_148 && self->unk_D5) {
        PSMTXCopy(self->unk_2E4->mtx48, out);
        VEC3 delta;
        nw4r::math::VEC3Sub(&delta, &self->getPos(), PlayerPointers_getPlayerPhysicsHolderPosition(self));
        nw4r::math::VEC3Sub(&delta, &delta, playerPointers_getSpeed(self));
        out[0][3] += delta.x;
        out[1][3] += delta.y;
        out[2][3] += delta.z;
        return true;
    }
    return false;
}

void fn_1_2C35B8(DriverModelView* self, VEC3* position, bool impact, bool force) {
    const f32* k = 0;
    VEC3* dir;
    u32 modified;
    if (!self->reaction) return;
    modified = (self->kartState()->field(2) >> 15) & 1;
    if (modified && !force) return;
    VEC3 direction;
    fn_1_2CE770(&direction, &self->getPose(), position);
    bool side = direction.x > 0.0f;
    if (impact) {
        f32 speed = self->getSpeedRatioCapped();
        f32 strength = scaled(speed, 0.5f, 1.0f, 0.3f, 0.8f);
        if (modified) strength *= 0.4f;
        int action = selectAction(isBike(self), 4, 5);
        Reaction* r = self->reaction;
        r->start(action, 0, strength, side);
    } else if (direction.z > 1.2f * absf(direction.x)) {
        f32 speed = self->getSpeedRatioCapped();
        f32 strength = scaled(speed, 0.5f, 1.0f, 0.5f, 0.92f);
        if (modified) strength *= 0.7f;
        self->reaction->start(1, 2, strength, false);
    } else {
        f32 speed = self->getSpeedRatioCapped();
        f32 strength = scaled(speed, 0.35f, 1.0f, 0.35f, 0.8f);
        const EGG::Vector3f* pos = &self->getPos();
        dir = &direction;
        nw4r::math::VEC3Sub(dir, position, pos);
        ClipInfoMgr_normalizeVector(dir, direction);
        const EGG::Vector3f* forward = &self->kartMove()->lastDir();
        f32 dot = nw4r::math::VEC3Dot(dir, forward);
        strength *= clamp(lerp(0.8f, 1.0f, dot), 0.8f, 1.0f);
        if (modified) strength *= 0.4f;
        int action = selectAction(isBike(self), 2, 3);
        Reaction* r = self->reaction;
        r->start(action, 0, strength, !side);
    }
}

static inline bool isZero(f32 value) { f32 zero = 0.0f; if (zero == value) return true; return false; }
static inline f32 remapStrength(f32 value, f32 inLo, f32 inHi, f32 outLo, f32 outHi) {
    f32 range; range = inHi; range -= inLo;
    if (isZero(range)) return outLo;
    return outLo + ((outHi - outLo) * (value - inLo)) / range;
}
static inline f32 clampStrength(f32 value, f32 lo, f32 hi) { return (value < lo) ? lo : ((value > hi) ? hi : value); }
void fn_1_2C39A4(DriverModelView* self) {
    const f32* k = 0;
    if (!self->reaction) return;
    if (self->getSpeedRatioCapped() > 0.1f) {
        u16 id = self->unk_F4;
        if (id <= 1 || id == 7 || id == 5) {
            f32 speed = self->getSpeedRatioCapped();
            f32 strength = clampStrength(remapStrength(speed, 1.0f, 0.3f, 0.5f, 1.0f), 0.5f, 1.0f);
            self->reaction->start(6, 2, strength, false);
        }
    }
}

void fn_1_2C3AB4(DriverModelView* self) {
    if (self->unk_74 != 0) {
        setDistance__17ModelDirectorPairFf(self->unk_74, 1e+5f);
        if (self->unk_100 != 0) {
            *self->unk_100->distancePtr = 1e+10f;
        }
        if (self->unk_24 != 0) {
            *self->unk_24->target->distancePtr = 1e+10f;
        }
        if (self->unk_28 != 0) {
            *self->unk_28->distancePtr = 1e+10f;
        }
    }
    self->unk_AC = 1e+5f;
}

}
}

// ==== 19
namespace p19 {

extern "C" {
void setBrightness__9TicoModelFf(void*);
void __dt__Q23EGG8Vector3fFv(void*, s32);
void __destroy_arr(void* ptr, void (*dtor)(void*, s32), u32 size, u32 count);
void __dl__FPv(void*);

}

struct ObjB5C {
    u8 pad00[0x24];
    void* p24;
};

struct InnerC {
    u8 pad00[0xc];
    u32 flags0c;
};

struct Inner4 {
    u8 pad00[4];
    InnerC* p04;
};

struct ObjB70 {
    Inner4* p00;
};

struct Vec3Dtor {
    u8 data[0xc];
};


extern "C" {

// fn_1_2C3B5C
void fn_1_2C3B5C(ObjB5C* self) {
    if (self->p24 != 0) {
        setBrightness__9TicoModelFf(self->p24);
    }
}

// fn_1_2C3B6C

// fn_1_2C3B70
bool fn_1_2C3B70(ObjB70* self) {
    bool ret = false;
    if ((self->p00->p04->flags0c & 0x6000) != 0) {
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0x1b) {
            ret = true;
        }
    }
    return ret;
}

} // extern "C"
} // namespace p19

DriverControllerBike::~DriverControllerBike() {}

namespace p19 {
extern "C" {

}
}
