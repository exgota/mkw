// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu)
// and Kinoko (MIT, game/field/jugem).
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#include <camera/CameraManager.hpp>
#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <field/CollisionEntries.hpp>
#include <field/CourseModel.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartState.hpp>
#include <model/AnmDirector.hpp>
#include <model/Light.hpp>
#include <model/ModelCalc.hpp>
#include <model/ModelDirector.hpp>
#include <model/ShadowModelDirector.hpp>
#include <nw4r/g3d/g3d_rescommon.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <race/LakituActions.hpp>
#include <race/LakituMovement.hpp>
#include <race/LakituPlayer.hpp>
#include <rvl/gx/gx.h>
#include <rvl/mtx/mtx.h>
#include <sound/ObjectActor.hpp>
#include <system/CourseMap.hpp>
#include <system/RaceManager.hpp>

// lib/nw4r/g3d/g3d_resmat.hpp lacks ResMatPix::GXSetZMode and uses a shared weak
// functionName() string that collides with 0x808B4850 instead of this TU's lbl_1_data_16BE8.
enum _GXCompare { GX_NEVER, GX_LESS, GX_EQUAL, GX_LEQUAL, GX_GREATER, GX_NEQUAL, GX_GEQUAL, GX_ALWAYS };
namespace nw4r {
namespace g3d {
struct ResMatData {
  u8 pad_00[0x3c];
  s32 toResMatDLData;
};
struct ResPixDL;
class ResMatPix : public ResCommon<ResPixDL> {
public:
  ResMatPix() : ResCommon<ResPixDL>((void*)nullptr) {}
  explicit ResMatPix(void* data) : ResCommon<ResPixDL>(data) {
    if ((u32)data & 0x1f) {
      Panic("g3d_resmat_ac.h", 0x154, "NW4R:Failed assertion !((u32)p & 0x1f)");
    }
  }
  void GXSetZMode(u8 compareEnable, _GXCompare func, u8 updateEnable);
};
class ResMat : public ResCommon<ResMatData> {
public:
  explicit ResMat(void* data) : ResCommon<ResMatData>(data) {}
  static const char* className() { return "ResMat"; }
  ResMatData& ref() {
    if (!IsValid()) {
      Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), refName());
    }
    return *ptr();
  }
  static const char* refName() { return "ref"; }
  ResMatPix GetResMatPix() {
    s32 offset = ref().toResMatDLData;
    u8* p = (u8*)ptr();
    if (offset) {
      p += offset;
    } else {
      p = nullptr;
    }
    return ResMatPix(p);
  }
};
} // namespace g3d
} // namespace nw4r

namespace Util {
// The vtables of these two belong to enemy/AIControlState.cpp, so only their destructors
// and static table entries are declared here.
template <>
class State<Enemy::AIControlBase> {
public:
  virtual void enter();
  virtual ~State();
};
template <>
class StateSequencer<Enemy::AIControlBase> {
public:
  virtual void enter();
  virtual ~StateSequencer();
  static void calc();
  static void vf_0x10();
  static void vf_0x14();
  void reset();
  void setNextState(State<Enemy::AIControlBase>*);
};
} // namespace Util

using namespace Lakitu;

extern void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                       const EGG::Vector3f& v);

extern "C" {
extern void* lbl_1_data_16AD0[];
extern void* lbl_1_data_16B40[];
extern void* lbl_1_data_16B58[];
extern void* lbl_1_data_16B70[];
extern void* lbl_1_data_16B84[];
extern const char lbl_1_rodata_12A74[];
extern const EGG::Vector3f lbl_802A4148;
extern EGG::Vector3f VEC_INFINITY;

void KartAIBase_construct(void*);
bool AIBase_hasSameActions(void*, void*);
Light* ScnMgr_acquireLight();
void fn_1_1FC9F4(Audio::ObjectActor*, Kart::KartObjectProxy*);
u32 fn_1_78C7C(Kart::KartMove*);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);

void Jugem_destroy_thunk();
}

static inline void setVtable(void* obj, void* vt) {
  *(void**)obj = vt;
}

// Audio::RaceActor::holdSoundLimited at vtable +0xe8 takes (u32, f32) in the binary,
// whereas src/sound/ObjectActor.hpp declares it with only (u32).
class RaceActorHoldSound : public Audio::ActorBase, public Audio::LinkedRaceActor {
public:
  virtual Audio::Handle* startSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* startNewSoundLimited(u32 soundId, f32 volume);
  virtual Audio::Handle* holdSoundLimited(u32 soundId, f32 volume);
};

static inline void holdSoundLimited(Audio::ObjectActor* actor, u32 soundId, f32 volume) {
  reinterpret_cast<RaceActorHoldSound*>(actor)->holdSoundLimited(soundId, volume);
}

static inline Util::StateSequencer<Player>* asPlayerSequencer(Player* self) {
  return &static_cast<Util::StateSequencer<Player>&>(*self);
}

static inline Util::StateSequencer<Enemy::AIControlBase>* asSequencer(Player* self) {
  return reinterpret_cast<Util::StateSequencer<Enemy::AIControlBase>*>(asPlayerSequencer(self));
}

static inline Util::State<Enemy::AIControlBase>* asState(Player* self, Player::ActionIdx idx) {
  return reinterpret_cast<Util::State<Enemy::AIControlBase>*>(&self->actions[idx]);
}

static inline void setAction(Player* self, Player::ActionIdx idx) {
  asSequencer(self)->setNextState(asState(self, idx));
}

static inline void setMovementRiseVel(Movement* move, const EGG::Vector3f& src) {
  move->riseVel.x = src.x;
  move->riseVel.y = src.y;
  move->riseVel.z = src.z;
  move->isRising = true;
}

static inline void copyVec(EGG::Vector3f& dst, const EGG::Vector3f& src) {
  f32 x = src.x;
  f32 y = src.y;
  f32 z = src.z;
  dst.x = x;
  dst.y = y;
  dst.z = z;
}

static inline bool isSmallScalar(const EGG::Vector3f& v) {
  return (v.z * v.z + (v.x * v.x + v.y * v.y)) <= 1.1920929e-07f;
}

static inline bool isCancelled(u32 bits) {
  if ((bits & 0x1000u) || (bits & 0x4000u) || (bits & 0x400u)) {
    return true;
  }
  return false;
}

static inline f32 mix(f32 t, f32 a, f32 b) {
  return a + t * (b - a);
}

static inline void playAnm(ModelDirector* model, u16 index) {
  model->getAnmDirector()->play(index, 0.0f, 1.0f);
}

static inline void loadModel(Player* self, int index, nw4r::g3d::ResFile& file, const char* name) {
  ModelDirector* model = new ModelDirector(10, 8);
  self->models[index] = model;
  model->loadWithOption(name, file, 32, nullptr);
}

static inline ModelCalcCBBoneLinked* attachBone(Player* self, int child, int parent, const char* bone) {
  return new ModelCalcCBBoneLinked(self->models[child], self->models[parent], bone);
}

// Positions relative to the camera or the kart
static EGG::Vector3f sVec00(0.0f, 50.0f, 0.0f);
static EGG::Vector3f sVec01(0.0f, 30.0f, 0.0f);
static EGG::Vector3f sVec02(0.0f, 80.0f, 0.0f);
static EGG::Vector3f sVec03(0.0f, 2000.0f, 10.0f);
static EGG::Vector3f sVec04(0.0f, 250.0f, 320.0f);
static EGG::Vector3f sVec05(240.0f, 130.0f, 320.0f);
static EGG::Vector3f sVec06(370.0f, 130.0f, 320.0f);
static EGG::Vector3f sVec07(0.0f, 2000.0f, 650.0f);
static EGG::Vector3f sVec08(-10.0f, 2000.0f, 0.0f);
static EGG::Vector3f sVec09(-10.0f, 1000.0f, 200.0f);
static EGG::Vector3f sVec10(-350.0f, 240.0f, 400.0f);
static EGG::Vector3f sVec11(-400.0f, 2000.0f, 0.0f);
static EGG::Vector3f sVec12(0.0f, 5.0f, 0.0f);
static EGG::Vector3f sVec13(0.0f, 2.0f, 0.0f);
static EGG::Vector3f sVec14(0.0f, 2000.0f, 0.0f);
static EGG::Vector3f sVec15(0.0f, 500.0f, 0.0f);
static EGG::Vector3f sVec16(0.0f, 250.0f, 350.0f);
static EGG::Vector3f sVec17(0.0f, 2000.0f, 350.0f);
static EGG::Vector3f sVec18(0.0f, 2000.0f, 700.0f);
static EGG::Vector3f sVec19(0.0f, 120.0f, 700.0f);
static EGG::Vector3f sVec20(0.0f, 2000.0f, 600.0f);

inline EGG::Vector3f::~Vector3f() {}

extern "C" {
struct Timing {
  f32 a, b;
  s16 frames[4];
};
struct LapTiming {
  f32 a, b, c, d;
  s16 frames[4];
};
struct EndingTiming {
  f32 distance;
  s16 frames[4];
};

f32 lbl_1_data_16988 = 9.0f;
f32 shadowHeight = 30.0f;
f32 shadowOffset = 100.0f;
f32 lowAltitude = 500.0f;
f32 highAltitude = 1500.0f;
f32 lbl_1_data_1699C = 150.0f;
f32 lbl_1_data_169A0 = 0.05f;
s16 lbl_1_data_169A4 = 50;
Timing lbl_1_data_169A8 = {120.0f, 60.0f, {10, 20, 90, 0}};
LapTiming lbl_1_data_169B8 = {10.0f, 20.0f, 0.2f, 60.0f, {10, 30, 60, 20}};
f32 lbl_1_data_169D0 = 100.0f;
f32 lbl_1_data_169D4[] = {180.0f, 0.1f, 0.04f};
f32 lbl_1_data_169E0[] = {40.0f, 40.0f, 70.0f};
EndingTiming lbl_1_data_169EC = {2000.0f, {204, 196, 10, 40}};
f32 lbl_1_data_169F8 = 60.0f;
s16 lbl_1_data_169FC = 60;
s16 lbl_1_data_169FE = 20;

struct LakituParams {
  f32 shadowMaxScale;            // 0x00
  f32 shadowHeight;              // 0x04
  f32 shadowOffset;              // 0x08
  f32 lowAltitude;               // 0x0c
  f32 highAltitude;              // 0x10
  f32 colRadius;                 // 0x14
  f32 countdownBlendStep;        // 0x18
  s16 countdownArmSwipeDuration; // 0x1c
  s16 pad_1E;
  f32 countdownEnterDur;         // 0x20
  f32 countdownLeaveDur;         // 0x24
  s16 countdownWaitFrames;       // 0x28
  s16 countdownShrinkFrame;      // 0x2a
  s16 lapWaitFrames;             // 0x2c
  s16 unk_2E;
  f32 lapEnterDur;               // 0x30
  f32 lapMoveDur;                // 0x34
  f32 lapMoveSpeed;              // 0x38
  f32 lapLeaveDur;               // 0x3c
  s16 lapRiseFastFrame;          // 0x40
  s16 lapShrinkFrame;            // 0x42
  s16 respawnLeaveFrames;        // 0x44
  s16 respawnShrinkFrame;        // 0x46
  f32 respawnOffsetY;            // 0x48
  f32 respawnOffsetZ;            // 0x4c
  f32 backwardsBlendStep1;       // 0x50
  f32 backwardsBlendStep2;       // 0x54
  f32 backwardsEnterDur;         // 0x58
  f32 backwardsMoveDur;          // 0x5c
  f32 backwardsLeaveDur;         // 0x60
  f32 maxDistance;               // 0x64
  s16 backwardsAnm1Frames;       // 0x68
  s16 backwardsAnm2Frames;       // 0x6a
  s16 backwardsRiseFastFrame;    // 0x6c
  s16 backwardsShrinkFrame;      // 0x6e
  f32 endingEnterDur;            // 0x70
  s16 unknownHoldFrames;         // 0x74
  s16 unknownShrinkFrame;        // 0x76
};

// Forward declarations for intra-TU calls
void fn_1_212BB8(Player* self, const EGG::Matrix34f* matrix) __attribute__((never_inline));
void fn_1_21300C(Player* self);
void Jugem_mapToWorldSpace(EGG::Vector3f* out, Player* self, const EGG::Vector3f* inVec);
void fn_1_213358(JugemInterp* self, u32 ptmfFuncIdx, f32 startRate, f32 endRate, f32 tDelta);
bool fn_1_213744(JugemInterp* self, f32 dt);
bool fn_1_2137E8(JugemInterpBase* self, f32 dt);
void fn_1_213EE8(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b, const EGG::Vector3f* t);
void fn_1_2143C4(EGG::Vector3f* out, Movement* move) __attribute__((never_inline));
void Jugem_onStartIdle(Player* self);
void Jugem_updateIdle(Player* self);
void Jugem_onStartCountdown(Player* self);
void Jugem_updateCountdown(Player* self);
void Jugem_onEndCountdown(Player* self);
void Jugem_onStartLap(Player* self);
void Jugem_updateLap(Player* self);
void Jugem_onStartRespawn(Player* self);
void Jugem_updateRespawn(Player* self);
void Jugem_onStartBackwards(Player* self);
void Jugem_updateBackwards(Player* self);
void Jugem_onEndBackwards(Player* self);
void Jugem_onStartEnding(Player* self);
void Jugem_updateEnding(Player* self);
void Jugem_onEndEnding(Player* self);
void Jugem_onStartUnknown(Player* self);
void Jugem_updateUnknown(Player* self);
void LakituAction_onStart(Player::Action* self);
void LakituAction_update(Player::Action* self);
void LakituAction_onEnd(Player::Action* self);

PlayerBase* LakituPlayerBase_construct(PlayerBase* self) {
  setVtable(self, lbl_1_data_16B70);
  self->unk_5C = true;
  self->screenId = 0;
  for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
    self->models[i] = nullptr;
  }
  return self;
}

PlayerBase* LakituPlayerBase_destroy(PlayerBase* self, int freeMemory) {
  if (self) {
    setVtable(self, lbl_1_data_16B70);
    for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
      delete self->models[i];
      self->models[i] = nullptr;
    }
    if (freeMemory > 0) {
      operator delete(self);
    }
  }
  return self;
}

void LakituPlayerBase_init(PlayerBase* self) {
  self->transformationMtx.makeIdentity();
}

void LakituPlayerBase_update(PlayerBase* self) {
  self->models[PlayerBase::MODEL_LAKITU]->setMtx(self->transformationMtx);
}

void Jugem_setSomething(PlayerBase* self, bool visible) {
  if (!self->unk_5C) return;
  if (visible) {
    for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
      self->models[i]->enableScreen(self->screenId);
    }
  } else {
    for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
      self->models[i]->disableScreen(self->screenId);
    }
  }
}

void LakituPlayerBase_setModelsVisibility(PlayerBase* self, bool visible, int prop, int accessory) {
  for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
    self->models[i]->setVisible(false);
  }
  if (!visible) return;
  self->models[PlayerBase::MODEL_LAKITU]->setVisible(true);
  self->models[PlayerBase::MODEL_SHADOW]->setVisible(true);
  self->models[accessory]->setVisible(true);
  switch (prop) {
  case PlayerBase::MODEL_ROD:
  case PlayerBase::MODEL_FLAG:
    self->models[prop]->setVisible(true);
    break;
  case PlayerBase::MODEL_SIGNAL:
  case PlayerBase::MODEL_LAP:
  case PlayerBase::MODEL_FINAL_LAP:
  case PlayerBase::MODEL_REVERSE:
    self->models[PlayerBase::MODEL_ROD]->setVisible(true);
    self->models[prop]->setVisible(true);
    break;
  }
}

void fn_1_210EA8(PlayerBase*, bool depthTest, ModelDirector* director, int count) {
  int i = 0;
  if (count > 0) for (; i < count; ++i) {
    nw4r::g3d::ResMat material = director->getResMdl().GetResMat(i);
    nw4r::g3d::ResMatPix pixel = material.GetResMatPix();
    if (depthTest) {
      pixel.GXSetZMode(1, GX_LEQUAL, 1);
    } else {
      pixel.GXSetZMode(1, GX_ALWAYS, 1);
    }
  }
}

void fn_1_210FB4(PlayerBase* self) {
  nw4r::g3d::ResFile file(nullptr);
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74);
  self->models[PlayerBase::MODEL_LAKITU] = new ModelDirector(10, 0x800);
  self->models[PlayerBase::MODEL_LAKITU]->loadWithOption(lbl_1_rodata_12A74 + 13, file, 32, nullptr);
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 20);
  self->models[PlayerBase::MODEL_ROD] = new ModelDirector(10, 0);
  self->models[PlayerBase::MODEL_ROD]->loadWithOption(lbl_1_rodata_12A74 + 30, file, 32, nullptr);
}

void fn_1_211088(PlayerBase* self, const EGG::Matrix34f* transform) {
  self->models[PlayerBase::MODEL_LAKITU]->setMtx(*transform);
}

void fn_1_2110F4(PlayerBase* self, const EGG::Matrix34f* transform) {
  self->models[PlayerBase::MODEL_SHADOW]->setMtx(*transform);
}

Player* Jugem_ct(Player* self, Kart::KartObjectProxy* kart) {
  setVtable(self, lbl_1_data_16B70);
  self->unk_5C = true;
  self->screenId = 0;
  for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
    self->models[i] = nullptr;
  }
  KartAIBase_construct(asSequencer(self));
  setVtable(self, lbl_1_data_16AD0);
  setVtable((u8*)self + 0x94, lbl_1_data_16AD0 + 5);
  self->actions[0].init(lbl_1_data_16B58);
  self->actions[1].init(lbl_1_data_16B58);
  self->actions[2].init(lbl_1_data_16B58);
  self->actions[3].init(lbl_1_data_16B58);
  self->actions[4].init(lbl_1_data_16B58);
  self->actions[5].init(lbl_1_data_16B58);
  self->actions[6].init(lbl_1_data_16B58);
  self->kartPlayer = kart;
  self->mode = 0;
  self->hasNonPlayerScreen = false;
  self->movement = nullptr;
  self->light = nullptr;
  self->interp = nullptr;
  self->sound = nullptr;
  for (int i = 0; i < Player::ENABLE_COUNT; ++i) {
    self->enableActions[i] = nullptr;
  }
  self->light = ScnMgr_acquireLight();
  Movement* movement = static_cast<Movement*>(operator new(sizeof(Movement)));
  if (movement) movement = LakituMovement_construct(movement, kart);
  self->movement = movement;
  JugemInterp* interp = static_cast<JugemInterp*>(operator new(sizeof(JugemInterp)));
  if (interp) {
    __ct__8KeyTrackFUl(interp, 2);
    setVtable(interp, lbl_1_data_16B84);
    interp->time = 0.0f;
    interp->rate = 0.0f;
    setVtable(interp, lbl_1_data_16B40);
  }
  self->interp = interp;
  self->actions[0].bind(self, &Player::onStartIdle, &Player::updateIdle, nullptr);
  self->actions[1].bind(self, &Player::onStartCountdown, &Player::updateCountdown, &Player::onEndCountdown);
  self->actions[2].bind(self, &Player::onStartLap, &Player::updateLap, nullptr);
  self->actions[3].bind(self, &Player::onStartRespawn, &Player::updateRespawn, nullptr);
  self->actions[4].bind(self, &Player::onStartBackwards, &Player::updateBackwards, &Player::onEndBackwards);
  self->actions[5].bind(self, &Player::onStartEnding, &Player::updateEnding, &Player::onEndEnding);
  self->actions[6].bind(self, &Player::onStartUnknown, &Player::updateUnknown, nullptr);
  asSequencer(self)->reset();
  self->sound = new Audio::ObjectActor();
  self->hasNonPlayerScreen = CameraManager::spInstance->mHasExtraScreen;
  return self;
}

#pragma push
#pragma section data_type ".data" ".data"
f32 shadowMinScale = 0.0f;
#pragma pop

} // extern "C"

Util::StateSequencer<Enemy::AIControlBase>::~StateSequencer() {}

Util::State<Enemy::AIControlBase>::~State() {}

extern "C" {

void* fn_1_2118E0(JugemInterpBase* self, int freeMemory) {
  if (self) {
    fn_1_23BC1C(self, 0);
    if (freeMemory > 0) {
      operator delete(self);
    }
  }
  return self;
}

void* LakituAction_destroy(Player::Action* self, int freeMemory) {
  if (self && freeMemory > 0) {
    operator delete(self);
  }
  return self;
}

#pragma push
#pragma opt_common_subs off
Player* Jugem_destroy(Player* self, int freeMemory) {
  if (self) {
    setVtable(self, lbl_1_data_16AD0);
    setVtable((u8*)self + 0x94, lbl_1_data_16AD0 + 5);
    fn_1_20E6CC(self->movement, 1);
    self->movement = nullptr;
    delete self->interp;
    self->interp = nullptr;
    int i, offset;
    for (i = 0, offset = 0; i < Player::ENABLE_COUNT; ++i, offset += 4) {
      delete ((Player*)((u32)self + (u32)offset))->enableActions[0];
      ((Player*)((u32)self + (u32)offset))->enableActions[0] = nullptr;
    }
    if (self) {
      setVtable(self, lbl_1_data_16B70);
      int offset, i;
      for (i = 0, offset = 0; i < PlayerBase::MODEL_COUNT; ++i, offset += 4) {
        delete ((Player*)((u32)self + (u32)offset))->models[0];
        ((Player*)((u32)self + (u32)offset))->models[0] = nullptr;
      }
    }
    if (freeMemory > 0) {
      operator delete(self);
    }
  }
  return self;
}
#pragma pop

void* fn_1_211AB0(JugemInterp* self, int freeMemory) {
  if (self) {
    if (self) fn_1_23BC1C(self, 0);
    if (freeMemory > 0) {
      operator delete(self);
    }
  }
  return self;
}

void Jugem_createEnableActions(Player* self) {
  u8 id = self->kartPlayer->getPlayerIdx();
  self->enableActions[Player::ENABLE_COUNTDOWN] = new EnableCountdownAction(id);
  self->enableActions[Player::ENABLE_DISPLAY_LAP] = new EnableDisplayLapAction(id);
  self->enableActions[Player::ENABLE_RESPAWN] = new EnableRespawnAction(id);
  self->enableActions[Player::ENABLE_BACKWARDS] = new EnableBackwardsAction(id);
  self->enableActions[Player::ENABLE_ENDING] = new EnableEndingAction(id);
}

void fn_1_211BD4(Player* self) {
  u8 id = self->kartPlayer->getPlayerIdx();
  self->enableActions[Player::ENABLE_COUNTDOWN] = new EnableCountdownAction(id);
  self->enableActions[Player::ENABLE_RESPAWN] = new EnableRespawnAction(id);
}

void fn_1_211C48(Player* self) {
  u8 id = self->kartPlayer->getPlayerIdx();
  self->enableActions[Player::ENABLE_RESPAWN] = new EnableRespawnAction(id);
}

void fn_1_211CA0(Player* self) {
  u8 id = self->kartPlayer->getPlayerIdx();
  self->enableActions[Player::ENABLE_COUNTDOWN] = new EnableCountdownAction(id);
  self->enableActions[Player::ENABLE_DISPLAY_LAP] = new EnableDisplayLapAction(id);
  self->enableActions[Player::ENABLE_RESPAWN] = new EnableRespawnAction(id);
  self->enableActions[Player::ENABLE_BACKWARDS] = new EnableBackwardsAction(id);
}

void Jugem_init(Player* self) {
  self->transformationMtx.makeIdentity();
  for (int i = 0; i < Player::ENABLE_COUNT; ++i) {
    if (self->enableActions[i]) self->enableActions[i]->resetState();
  }
  self->position.setZero();
  LakituMovement_reset(self->movement);
  setAction(self, Player::ACTION_IDLE);
  self->sound->link(self->movement, 0x448);
  fn_1_1FC9F4(self->sound, self->kartPlayer);
}

void Jugem_calc(Player* self) {
  if (self->enableActions[Player::ENABLE_RESPAWN] &&
      self->enableActions[Player::ENABLE_RESPAWN]->hasActionHappened()) {
    self->enableActions[Player::ENABLE_RESPAWN]->isEnabled = false;
    setAction(self, Player::ACTION_RESPAWN);
  }
  if (self->enableActions[Player::ENABLE_BACKWARDS]) {
    self->enableActions[Player::ENABLE_BACKWARDS]->enableAction();
  }
  if (self->enableActions[Player::ENABLE_ENDING]) {
    self->enableActions[Player::ENABLE_ENDING]->enableAction();
  }
  asPlayerSequencer(self)->calc();
  if (!AIBase_hasSameActions(asSequencer(self), &self->actions[Player::ACTION_IDLE])) {
    int i = 0;
    const EGG::Matrix34f* transform = &self->movement->transfoMtx;
    ModelDirector* model = self->models[PlayerBase::MODEL_LAKITU];
    for (; i < ModelDirector::SCN_MDL_COUNT; ++i) {
      model->mScnMdls[0]->setMtx(*transform);
      model = (ModelDirector*)((u8*)model + 4);
    }
    fn_1_212BB8(self, &self->movement->transfoMtx);
    f32 radius = lbl_1_data_1699C;
    Field::ColInfoPartial info;
    info.bboxLow.x = 0.0f;
    info.bboxLow.y = 0.0f;
    info.bboxLow.z = 0.0f;
    info.bboxHigh.x = 0.0f;
    info.bboxHigh.y = 0.0f;
    info.bboxHigh.z = 0.0f;
    u32 flags = 0;
    enum { mask = 0x20e80fff };
    if (Field::CourseModel::spInstance->checkSpherePartialPush(
            self->position, VEC_INFINITY, mask, &info, &flags, radius, 0)) {
      if (Field::lookupCollisionEntry(&flags, mask)) {
        self->light->mShade = (Field::closestCollisionEntry->attribute >> 8) & 7;
      }
    }
    if (self->hasNonPlayerScreen) fn_1_21300C(self);
  }
}

u8 Jugem_getPlayerId(Player* self) {
  return self->kartPlayer->getPlayerIdx();
}

void Jugem_startRespawnAction(Player* self) {
  if (self->enableActions[Player::ENABLE_RESPAWN]) {
    self->enableActions[Player::ENABLE_RESPAWN]->isEnabled = true;
  }
}

void Jugem_startCountdownAction(Player* self) {
  if (AIBase_hasSameActions(asSequencer(self), &self->actions[Player::ACTION_COUNTDOWN]) &&
      !self->curActionAnimationIdx) {
    self->curActionAnimationIdx = 1;
  }
}

s16 Jugem_getCountdownArmSwipeDuration() {
  return lbl_1_data_169A4;
}

void fn_1_212064(Player* self, int frame) {
  if (!AIBase_hasSameActions(asSequencer(self), &self->actions[Player::ACTION_COUNTDOWN])) return;
  ModelDirector* signal = self->models[PlayerBase::MODEL_SIGNAL];
  switch (frame) {
  case 0: playAnm(signal, 0); break;
  case 1: playAnm(signal, 1); break;
  case 2: playAnm(signal, 2); break;
  case 3: playAnm(signal, 3); break;
  }
}

void Jugem_loadGraphics(Player* self, u8 screen) {
  self->screenId = screen;
  nw4r::g3d::ResFile file(nullptr);

  // Body
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x22);
  loadModel(self, PlayerBase::MODEL_LAKITU, file, lbl_1_rodata_12A74 + 0x2f);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x36, ANM_TYPE_CHR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(1, file, lbl_1_rodata_12A74 + 0x3b, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(2, file, lbl_1_rodata_12A74 + 0x41, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(3, file, lbl_1_rodata_12A74 + 0x47, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(4, file, lbl_1_rodata_12A74 + 0x4d, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAKITU]->linkAnimation(5, file, lbl_1_rodata_12A74 + 0x53, ANM_TYPE_CHR, true, nullptr, 9, 0);
  playAnm(self->models[PlayerBase::MODEL_LAKITU], 1);

  // Shadow
  self->models[PlayerBase::MODEL_SHADOW] = new ShadowModelDirector(8);
  self->models[PlayerBase::MODEL_SHADOW]->loadMat1Shp1(lbl_1_rodata_12A74 + 0x59, file, nullptr);
  ShadowModelManager::spInstance->insertModel(static_cast<ShadowModelDirector*>(self->models[PlayerBase::MODEL_SHADOW]));

  // Hair
  loadModel(self, PlayerBase::MODEL_HAIR, file, lbl_1_rodata_12A74 + 0x63);
  attachBone(self, PlayerBase::MODEL_HAIR, PlayerBase::MODEL_LAKITU, lbl_1_rodata_12A74 + 0x6f);

  // Lamp
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x77);
  loadModel(self, PlayerBase::MODEL_LAMP, file, lbl_1_rodata_12A74 + 0x88);
  self->models[PlayerBase::MODEL_LAMP]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x93, ANM_TYPE_CHR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_LAMP]->linkAnimation(1, file, lbl_1_rodata_12A74 + 0x9e, ANM_TYPE_CLR, false, nullptr, 9, 0);
  playAnm(self->models[PlayerBase::MODEL_LAMP], 0);
  playAnm(self->models[PlayerBase::MODEL_LAMP], 1);
  attachBone(self, PlayerBase::MODEL_LAMP, PlayerBase::MODEL_LAKITU, lbl_1_rodata_12A74 + 0xa9);

  // Rod
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0xb1);
  loadModel(self, PlayerBase::MODEL_ROD, file, lbl_1_rodata_12A74 + 0xbb);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0xbf, ANM_TYPE_CHR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(1, file, lbl_1_rodata_12A74 + 0xc4, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(2, file, lbl_1_rodata_12A74 + 0xca, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(3, file, lbl_1_rodata_12A74 + 0xd0, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(4, file, lbl_1_rodata_12A74 + 0xd6, ANM_TYPE_CHR, true, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_ROD]->linkAnimation(5, file, lbl_1_rodata_12A74 + 0xdc, ANM_TYPE_CHR, true, nullptr, 9, 0);
  ModelCalcCBBoneLinked* rodLink = attachBone(self, PlayerBase::MODEL_ROD, PlayerBase::MODEL_LAKITU, lbl_1_rodata_12A74 + 0xe3);
  *(u16*)((u8*)rodLink + 0x18) |= ModelCalcCBBoneLinked::FLAG_IGNORE_SCALE;

  // Signal
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0xeb);
  loadModel(self, PlayerBase::MODEL_SIGNAL, file, lbl_1_rodata_12A74 + 0xff);
  self->models[PlayerBase::MODEL_SIGNAL]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x10d, ANM_TYPE_CLR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_SIGNAL]->linkAnimation(1, file, lbl_1_rodata_12A74 + 0x11e, ANM_TYPE_CLR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_SIGNAL]->linkAnimation(2, file, lbl_1_rodata_12A74 + 0x12f, ANM_TYPE_CLR, false, nullptr, 9, 0);
  self->models[PlayerBase::MODEL_SIGNAL]->linkAnimation(3, file, lbl_1_rodata_12A74 + 0x140, ANM_TYPE_CLR, false, nullptr, 9, 0);
  attachBone(self, PlayerBase::MODEL_SIGNAL, PlayerBase::MODEL_ROD, lbl_1_rodata_12A74 + 0x150);

  // Lap
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x158);
  loadModel(self, PlayerBase::MODEL_LAP, file, lbl_1_rodata_12A74 + 0x169);
  self->models[PlayerBase::MODEL_LAP]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x174, ANM_TYPE_TEX_PAT, false, nullptr, 9, 0);
  playAnm(self->models[PlayerBase::MODEL_LAP], 0);
  attachBone(self, PlayerBase::MODEL_LAP, PlayerBase::MODEL_ROD, lbl_1_rodata_12A74 + 0x17f);

  // FinalLap
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x187);
  loadModel(self, PlayerBase::MODEL_FINAL_LAP, file, lbl_1_rodata_12A74 + 0x199);
  attachBone(self, PlayerBase::MODEL_FINAL_LAP, PlayerBase::MODEL_ROD, lbl_1_rodata_12A74 + 0x1a5);

  // Reverse
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x1ad);
  loadModel(self, PlayerBase::MODEL_REVERSE, file, lbl_1_rodata_12A74 + 0x1c1);
  self->models[PlayerBase::MODEL_REVERSE]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x1cf, ANM_TYPE_CLR, false, nullptr, 9, 0);
  playAnm(self->models[PlayerBase::MODEL_REVERSE], 0);
  attachBone(self, PlayerBase::MODEL_REVERSE, PlayerBase::MODEL_ROD, lbl_1_rodata_12A74 + 0x1dd);

  // Flag
  ModelDirector::bindResFile(file, 0, lbl_1_rodata_12A74 + 0x1e5);
  loadModel(self, PlayerBase::MODEL_FLAG, file, lbl_1_rodata_12A74 + 0x1f6);
  self->models[PlayerBase::MODEL_FLAG]->linkAnimation(0, file, lbl_1_rodata_12A74 + 0x1fe, ANM_TYPE_CHR, false, nullptr, 9, 0);
  attachBone(self, PlayerBase::MODEL_FLAG, PlayerBase::MODEL_LAKITU, lbl_1_rodata_12A74 + 0x204);

  for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
    self->models[i]->enableScreen(screen);
    if (i != PlayerBase::MODEL_SHADOW) {
      self->models[i]->setLight(self->light);
    }
  }
}

bool fn_1_212AA0() {
  System::MapdataStage* stage = System::CourseMap::instance()->getStage();
  if (stage && stage->data()->mPolePosition == 0) return false;
  return true;
}

u32 fn_1_212AEC(Player* self) {
  u32 flags = self->kartPlayer->kartState()->field(4);
  if (flags & 0x1000) goto active;
  if (flags & 0x4000) goto active;
  if (!(flags & 0x400)) goto inactive;
active:
  return 1;
inactive:
  return 0;
}

void fn_1_212B24(Player* self) {
  if (self->enableActions[Player::ENABLE_RESPAWN] &&
      self->enableActions[Player::ENABLE_RESPAWN]->hasActionHappened()) {
    self->enableActions[Player::ENABLE_RESPAWN]->isEnabled = false;
    setAction(self, Player::ACTION_RESPAWN);
  }
  if (self->enableActions[Player::ENABLE_BACKWARDS]) {
    self->enableActions[Player::ENABLE_BACKWARDS]->enableAction();
  }
  if (self->enableActions[Player::ENABLE_ENDING]) {
    self->enableActions[Player::ENABLE_ENDING]->enableAction();
  }
}

void fn_1_212BB8(Player* self, const EGG::Matrix34f* matrix) {
  f32 height = matrix->mtx[1][3];
  f32 y = self->kartPlayer->getPos().y;
  f32 t = (height - y - lowAltitude) / (highAltitude - lowAltitude);
  if (t > 1.0f) t = 1.0f;
  else if (t < 0.0f) t = 0.0f;
  f32 radius = mix(t, lbl_1_data_16988, shadowMinScale);
  f32 vertical = shadowHeight;
  EGG::Vector3f scale(radius, vertical, radius);
  self->models[PlayerBase::MODEL_SHADOW]->setScale(scale);
  EGG::Matrix34f_aligned8 shadow;
  shadow.makeIdentity();
  shadow.mtx[0][3] = matrix->mtx[0][3];
  shadow.mtx[1][3] = y + shadowOffset;
  shadow.mtx[2][3] = matrix->mtx[2][3];
  self->models[PlayerBase::MODEL_SHADOW]->setMtx(shadow);
  f32 z = matrix->mtx[2][3];
  self->position.x = matrix->mtx[0][3];
  self->position.y = y;
  self->position.z = z;
}

#pragma auto_inline off
void Jugem_mapToWorldSpace(EGG::Vector3f* out, Player* self, const EGG::Vector3f* inVec) {
  struct Basis {
    EGG::Matrix34f m;
    EGG::Vector3f right, up, fwd;
  } basis;

  EGG::Vector3f moveDir = self->kartPlayer->kartMove()->intVelDir();

  EGG::Vector3f rotFwd;
  VEC3_fromQuaternionRotated(rotFwd, self->kartPlayer->kartDynamics()->mainRot, lbl_802A4148);

  EGG::Vector3f pos = self->kartPlayer->getPos();

  basis.up.x = 0.0f;
  basis.up.y = 1.0f;
  basis.up.z = 0.0f;

  EGG::Vector3f tmpSum = Vec3_add(moveDir, rotFwd);
  copyVec(basis.fwd, tmpSum);
  basis.fwd.normalise2();

  EGG::Vector3f tmpCross1 = VEC3_fromCross(basis.up, basis.fwd);
  copyVec(basis.right, tmpCross1);
  basis.right.normalise2();

  if (isSmallScalar(basis.right)) {
    basis.right.x = 1.0f;
    basis.right.y = 0.0f;
    basis.right.z = 0.0f;
  }

  EGG::Vector3f tmpCross2 = VEC3_fromCross(basis.right, basis.up);
  copyVec(basis.fwd, tmpCross2);
  basis.fwd.normalise2();

  basis.m.mtx[0][0] = basis.right.x;
  basis.m.mtx[1][0] = basis.right.y;
  basis.m.mtx[2][0] = basis.right.z;
  basis.m.mtx[0][1] = basis.up.x;
  basis.m.mtx[1][1] = basis.up.y;
  basis.m.mtx[2][1] = basis.up.z;
  basis.m.mtx[0][2] = basis.fwd.x;
  basis.m.mtx[1][2] = basis.fwd.y;
  basis.m.mtx[2][2] = basis.fwd.z;
  basis.m.mtx[0][3] = pos.x;
  basis.m.mtx[1][3] = pos.y;
  basis.m.mtx[2][3] = pos.z;

  PSMTXMultVec(basis.m.mtx, (const Vec*)inVec, (Vec*)out);
}
#pragma auto_inline reset

void fn_1_212F30(Player* self) {
  struct {
    u32 colFlags;
    Field::ColInfoPartial colInfo;
  } st;
  f32 zero = 0.0f;
  f32 radius = lbl_1_data_1699C;
  st.colInfo.bboxLow.x = zero;
  st.colInfo.bboxLow.y = zero;
  st.colInfo.bboxLow.z = zero;
  st.colInfo.bboxHigh.x = zero;
  st.colInfo.bboxHigh.y = zero;
  st.colInfo.bboxHigh.z = zero;
  st.colFlags = 0;

  if (Field::CourseModel::spInstance->checkSpherePartialPush(
          self->position, VEC_INFINITY, 0x20E80FFF, &st.colInfo, &st.colFlags, radius, 0)) {
    if (Field::lookupCollisionEntry(&st.colFlags, 0x20E80FFF)) {
      self->light->mShade = (Field::closestCollisionEntry->attribute >> 8) & 7;
    }
  }
}

void fn_1_21300C(Player* self) {
  u8 cameraId = CameraManager::spInstance->mExtraScreenIdx;
  if (cameraId == self->kartPlayer->getPlayerIdx()) {
    for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
      self->models[i]->enableScreen(3);
    }
  } else {
    for (int i = 0; i < PlayerBase::MODEL_COUNT; ++i) {
      self->models[i]->disableScreen(3);
    }
  }
}

void Jugem_onStartIdle(Player* self) {
  LakituPlayerBase_setModelsVisibility(self, false, -1, PlayerBase::MODEL_HAIR);
  self->curActionState = 0;
  self->frames = 0;
  self->curActionAnimationIdx = 0;
  self->curActionAnimationLength = 0;
}

void Jugem_updateIdle(Player* self) {
  EnableLakituAction* trig = self->enableActions[Player::ENABLE_COUNTDOWN];
  if (trig != nullptr) {
    trig->enableAction();
    if (self->enableActions[Player::ENABLE_COUNTDOWN]->hasActionHappened()) {
      self->enableActions[Player::ENABLE_COUNTDOWN]->hasHappened = true;
      setAction(self, Player::ACTION_COUNTDOWN);
      return;
    }
  }
  trig = self->enableActions[Player::ENABLE_BACKWARDS];
  if (trig != nullptr && trig->hasActionHappened()) {
    setAction(self, Player::ACTION_BACKWARDS);
  }
  trig = self->enableActions[Player::ENABLE_DISPLAY_LAP];
  if (trig != nullptr) {
    trig->enableAction();
    if (self->enableActions[Player::ENABLE_DISPLAY_LAP]->hasActionHappened()) {
      setAction(self, Player::ACTION_LAP);
    }
  }
  trig = self->enableActions[Player::ENABLE_ENDING];
  if (trig != nullptr && trig->hasActionHappened()) {
    setAction(self, Player::ACTION_ENDING);
  }
}

void Jugem_onStartCountdown(Player* self) {
  EGG::Vector3f worldPos;
  LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_SIGNAL, PlayerBase::MODEL_HAIR);
  self->curActionState = 0;
  self->frames = 0;
  self->curActionAnimationIdx = 0;
  self->curActionAnimationLength = 0;

  playAnm(self->models[PlayerBase::MODEL_LAKITU], 1);
  playAnm(self->models[PlayerBase::MODEL_ROD], 1);
  self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, lbl_1_data_169A0);
  self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, lbl_1_data_169A0);
  playAnm(self->models[PlayerBase::MODEL_SIGNAL], 0);
  self->models[PlayerBase::MODEL_SIGNAL]->getAnmDirector()->getActive(ANM_TYPE_CLR)->setFrameAndUpdateRate(0.0f);

  JugemInterp* interp = self->interp;
  f32 dur = lbl_1_data_169A8.a;
  interp->initKeyframes(3, 0.0f, 1.0f, dur);
  interp->unk_14 = 0.0f;
  interp->unk_18 = 0.0f;

  Movement* move = self->movement;
  LakituMovement_reset(move);
  fn_1_20E910(move);
  Jugem_mapToWorldSpace(&worldPos, self, &sVec03);
  fn_1_20EBF4(move, &worldPos, true);
  fn_1_20ED18(move, true);
  move->unk_148 = false;
}

void fn_1_213358(JugemInterp* self, u32 ptmfFuncIdx, f32 startRate, f32 endRate, f32 tDelta) {
  self->lastUpdatedSubSubSub = 0;
  fn_1_23BC94(self, startRate);
  fn_1_23BD00(self, endRate, tDelta, ptmfFuncIdx);
  self->rate = startRate;
  self->time = 0.0f;
}

void Jugem_updateCountdown(Player* self) {
  EGG::Vector3f curPos;
  EGG::Vector3f targetPos;

  LakituParams* param = (LakituParams*)&lbl_1_data_16988;
  Movement* move = self->movement;
  JugemInterp* interp = self->interp;

  EGG::Vector3f endPos = sVec07;
  EGG::Vector3f tmpLerp1;
  EGG::Vector3f tmpLerp2;
  EGG::Vector3f worldPos;

  switch (self->mode) {
  case 0:
    copyVec(targetPos, sVec04);
    break;
  case 1:
    copyVec(targetPos, sVec06);
    break;
  case 2:
    copyVec(targetPos, sVec05);
    break;
  }

  switch (self->curActionState) {
  case 0: {
    bool done = interp->calc(1.0f);
    AI_calcLinearTransfo(&tmpLerp1, &sVec03, &targetPos, interp->rate);
    copyVec(curPos, tmpLerp1);
    if (done) {
      self->curActionState += 1;
    }
    break;
  }
  case 1:
    copyVec(curPos, targetPos);
    if (System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  case 2:
    copyVec(curPos, targetPos);
    self->frames += 1;
    if (self->frames > param->countdownWaitFrames) {
      f32 dur = param->countdownLeaveDur;
      interp->initKeyframes(3, 0.0f, 1.0f, dur);
      interp->unk_14 = 0.0f;
      interp->unk_18 = 0.0f;
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  case 3: {
    bool done = interp->calc(1.0f);
    endPos.x = targetPos.x;
    AI_calcLinearTransfo(&tmpLerp2, &targetPos, &endPos, interp->rate);
    copyVec(curPos, tmpLerp2);
    s32 prev = self->frames;
    self->frames = prev + 1;
    if (prev == param->countdownShrinkFrame) {
      fn_1_20EA6C(move);
    }
    if (done) {
      setAction(self, Player::ACTION_IDLE);
    }
    break;
  }
  }

  if (self->curActionAnimationIdx == 1) {
    self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->playBlend(2, true, 0.0f, 1.0f);
    self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->playBlend(2, true, 0.0f, 1.0f);
    self->curActionAnimationIdx += 1;
  }

  move->isAwayOrDescending = true;
  Jugem_mapToWorldSpace(&worldPos, self, &curPos);
  LakituMovement_setBasePosition(move, &worldPos);
  fn_1_20ED18(move, false);
  LakituMovement_update(move);
}

bool fn_1_213744(JugemInterp* self, f32 dt) {
  ParamsSubSubSub* data = self->subsubsubArray;
  f32 step = self->unk_18 * dt;
  f32 target = data[1].interpRate;
  self->unk_14 += step * (target - self->unk_14);
  f32 maxT = data[1].time;
  self->rate = fn_1_23BE2C(self, self->time);
  self->time += dt;
  if (self->time > maxT) {
    self->time = maxT;
    return true;
  }
  return false;
}

bool fn_1_2137E8(JugemInterpBase* self, f32 dt) {
  f32 maxT = self->subsubsubArray[1].time;
  self->rate = fn_1_23BE2C(self, self->time);
  self->time += dt;
  if (self->time > maxT) {
    self->time = maxT;
    return true;
  }
  return false;
}

void Jugem_onEndCountdown(Player* self) {
  self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
  self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
}

void Jugem_onStartLap(Player* self) {
  u8 idx = self->kartPlayer->getPlayerIdx();
  u8 lap = System::RaceManager::spInstance->getPlayer(idx)->maxLap;
  if (lap == System::RaceManager::spInstance->getLapCount()) {
    LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_FINAL_LAP, PlayerBase::MODEL_HAIR);
  } else {
    LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_LAP, PlayerBase::MODEL_HAIR);
    f32 lapTable[] = {0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f};
    if (lap > 5) {
      lap = 5;
    }
    f32 frame = lapTable[lap];
    self->models[PlayerBase::MODEL_LAP]->getAnmDirector()->getActive(ANM_TYPE_TEX_PAT)->setFrameAndUpdateRate(frame);
  }

  self->curActionState = 0;
  self->frames = 0;
  playAnm(self->models[PlayerBase::MODEL_LAKITU], 0);
  playAnm(self->models[PlayerBase::MODEL_ROD], 0);

  JugemInterp* interp = self->interp;
  f32 dur = lbl_1_data_169B8.a;
  interp->initKeyframes(3, 0.0f, 1.0f, dur);
  interp->unk_14 = 0.0f;
  interp->unk_18 = 0.0f;

  EGG::Vector3f startOff = sVec08;
  System::MapdataStage* stage = System::CourseMap::instance()->getStage();
  bool mirrored;
  if (stage && !stage->data()->mPolePosition) mirrored = false;
  else mirrored = true;
  if (mirrored) {
    startOff.x *= -1.0f;
  }

  Movement* move = self->movement;
  LakituMovement_reset(move);
  fn_1_20E910(move);
  EGG::Vector3f worldPos;
  Jugem_mapToWorldSpace(&worldPos, self, &startOff);
  fn_1_20EBF4(move, &worldPos, true);
  fn_1_20ED18(move, true);
  move->unk_148 = false;
  move->unk_14C = 1.0f;
}

struct ParamRef {
  LakituParams* data;
  ParamRef() : data((LakituParams*)&lbl_1_data_16988) {}
};
static inline ParamRef makeParams() { return ParamRef(); }

#pragma push
#pragma opt_common_subs off
void Jugem_updateLap(Player* self) {
  const ParamRef& ref = makeParams();
  LakituParams* param = ref.data;
  struct {
    EGG::Vector3f worldPos;
    EGG::Vector3f tmpLerp2;
    EGG::Vector3f tmpLerp1;
    EGG::Vector3f tVec;
    EGG::Vector3f curPos;
  } st;

  Movement* move = self->movement;
  JugemInterp* interp = self->interp;

  f32 z = 0.0f;
  st.curPos.x = z;
  st.curPos.y = z;
  st.curPos.z = z;
  st.tVec.x = z;
  st.tVec.y = z;
  st.tVec.z = z;

  switch (self->curActionState) {
  case 0: {
    bool done = interp->calc(1.0f);
    move->isAwayOrDescending = true;
    AI_calcLinearTransfo(&st.tmpLerp1, &sVec08, &sVec09, interp->rate);
    copyVec(st.curPos, st.tmpLerp1);
    if (done) {
      move->unk_148 = true;
      f32 dur = param->lapMoveDur;
      f32 spd = param->lapMoveSpeed;
      interp->initKeyframes(3, 0.0f, 1.0f, dur);
      interp->unk_14 = 0.0f;
      interp->unk_18 = spd;
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  }
  case 1: {
    bool done = interp->calc(1.0f);
    move->isAwayOrDescending = true;
    f32 tz = interp->rate;
    f32 txy = interp->unk_14;
    st.tVec.x = txy;
    st.tVec.y = txy;
    st.tVec.z = tz;
    fn_1_213EE8(&st.tmpLerp2, &sVec09, &sVec10, &st.tVec);
    copyVec(st.curPos, st.tmpLerp2);
    if (done) {
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  }
  case 2:
    move->isAwayOrDescending = false;
    copyVec(st.curPos, sVec10);
    self->frames += 1;
    if (self->frames > param->lapWaitFrames) {
      f32 dur = param->lapLeaveDur;
      interp->initKeyframes(3, 0.0f, 1.0f, dur);
      interp->unk_14 = 0.0f;
      interp->unk_18 = 0.0f;
      move->unk_148 = false;
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  case 3: {
    bool done = interp->calc(1.0f);
    move->isAwayOrDescending = true;
    s32 prev = self->frames;
    self->frames = prev + 1;
    if (prev == param->lapShrinkFrame) {
      fn_1_20EA6C(move);
    }
    if (self->frames < param->lapRiseFastFrame) {
      setMovementRiseVel(move, sVec01);
    } else {
      setMovementRiseVel(move, sVec02);
    }
    if (done) {
      setAction(self, Player::ACTION_IDLE);
    }
    break;
  }
  }

  System::MapdataStage* stage = System::CourseMap::instance()->getStage();
  bool mirrored;
  if (stage && !stage->data()->mPolePosition) mirrored = false;
  else mirrored = true;
  if (mirrored) {
    st.curPos.x *= -1.0f;
  }

  Jugem_mapToWorldSpace(&st.worldPos, self, &st.curPos);
  LakituMovement_setBasePosition(move, &st.worldPos);
  fn_1_20ED18(move, false);

  if (self->kartPlayer->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    setMovementRiseVel(move, sVec00);
  }

  LakituMovement_update(move);
  EnableLakituAction* trig = self->enableActions[Player::ENABLE_ENDING];
  if (trig != nullptr && trig->hasActionHappened()) {
    setAction(self, Player::ACTION_UNKNOWN);
  }
}
#pragma pop

#pragma dont_inline on
void fn_1_213EE8(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b, const EGG::Vector3f* t) {
  f32 x = a->x + t->x * (b->x - a->x);
  f32 y = a->y + t->y * (b->y - a->y);
  f32 z = a->z + t->z * (b->z - a->z);
  out->x = x;
  out->y = y;
  out->z = z;
}
#pragma dont_inline reset

void Jugem_onStartRespawn(Player* self) {
  LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_ROD, PlayerBase::MODEL_HAIR);
  self->curActionState = 0;
  self->frames = 0;

  playAnm(self->models[PlayerBase::MODEL_LAKITU], 0);
  playAnm(self->models[PlayerBase::MODEL_ROD], 5);

  EGG::Vector3f fwd;
  VEC3_fromQuaternionRotated(fwd, self->kartPlayer->kartDynamics()->mainRot, lbl_802A4148);
  fwd.x *= lbl_1_data_169D4[0];
  fwd.y *= lbl_1_data_169D4[0];
  fwd.z *= lbl_1_data_169D4[0];
  fwd.y += lbl_1_data_169D0;

  EGG::Vector3f worldPos = Vec3_add(self->kartPlayer->getPos(), fwd);

  Movement* move = self->movement;
  LakituMovement_reset(move);
  fn_1_20EBF4(move, &worldPos, true);
  move->isAwayOrDescending = true;
  move->isOscillating = false;
  fn_1_20EE50(move, true);
  move->unk_148 = false;
}

} // extern "C"

namespace ParamAccess {
#ifdef __MWERKS__
extern "C" extern LakituParams lbl_1_data_16988;
#else
static inline LakituParams* getParams() {
  return reinterpret_cast<LakituParams*>(&::lbl_1_data_16988);
}
#endif
}

extern "C" {

void Jugem_updateRespawn(Player* self) {
  Field::ColInfoPartial colInfo;
  EGG::Vector3f fwd;
  u32 colFlags;

#ifdef __MWERKS__
  LakituParams* param = &ParamAccess::lbl_1_data_16988;
#else
  LakituParams* param = ParamAccess::getParams();
#endif
  Movement* move = self->movement;

  VEC3_fromQuaternionRotated(fwd, self->kartPlayer->kartDynamics()->mainRot, lbl_802A4148);
  fwd.x *= param->respawnOffsetZ;
  fwd.y *= param->respawnOffsetZ;
  fwd.z *= param->respawnOffsetZ;
  fwd.y += param->respawnOffsetY;

  EGG::Vector3f worldPos = Vec3_add(self->kartPlayer->getPos(), fwd);

  s32 step = self->curActionState;
  self->frames += 1;

  switch (step) {
  case 0: {
    f32 zero = 0.0f;
    colInfo.bboxLow.x = zero;
    colInfo.bboxLow.y = zero;
    colInfo.bboxLow.z = zero;
    colInfo.bboxHigh.x = zero;
    colInfo.bboxHigh.y = zero;
    colInfo.bboxHigh.z = zero;
    colFlags = 0;
    EGG::Vector3f probePos = self->kartPlayer->getPos();

    for (s32 i = 0; i < 8; i++) {
      f32 radius = param->colRadius;
      if (Field::CourseModel::spInstance->checkSpherePartialPush(
              probePos, VEC_INFINITY, 0x20E80FFF, &colInfo, &colFlags, radius, 0)) {
        if (Field::lookupCollisionEntry(&colFlags, 0x20E80FFF)) {
          self->light->mShade = (Field::closestCollisionEntry->attribute >> 8) & 7;
          break;
        }
      }
      probePos.y -= 1.9f * param->colRadius;
    }
    self->curActionState += 1;
    // fallthrough
  }
  case 1: {
    LakituMovement_setBasePosition(move, &worldPos);
    u16 limit = (u16)fn_1_78C7C(self->kartPlayer->kartMove());
    if (self->frames > (s32)limit) {
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  }
  case 2: {
    EGG::Vector3f movePos;
    fn_1_2143C4(&movePos, move);
    EGG::Vector3f tmpAdd1 = Vec3_add(movePos, sVec12);
    f32 t = (f32)(self->frames);
    EGG::Vector3f tmpScale = Vec3_scale(sVec13, t);
    EGG::Vector3f tmpAdd2 = Vec3_add(tmpAdd1, tmpScale);
    copyVec(worldPos, tmpAdd2);
    LakituMovement_setBasePosition(move, &worldPos);
    if (self->frames == param->respawnShrinkFrame) {
      fn_1_20EA6C(move);
    }
    if (self->frames > param->respawnLeaveFrames) {
      setAction(self, Player::ACTION_IDLE);
    }
    break;
  }
  }

  u32 bits = self->kartPlayer->kartState()->field(4);
  if (isCancelled(bits)) {
    setAction(self, Player::ACTION_UNKNOWN);
  }
  LakituMovement_update(move);
  holdSoundLimited(self->sound, 0x1A0, 0.0f);
}

void fn_1_2143C4(EGG::Vector3f* out, Movement* move) {
  u32 v1 = *(u32*)&move->basePosition.x;
  u32 v0 = *(u32*)&move->basePosition.y;
  *(u32*)&out->y = v0;
  *(u32*)&out->x = v1;
  v0 = *(u32*)&move->basePosition.z;
  *(u32*)&out->z = v0;
}

void Jugem_onStartBackwards(Player* self) {
  EGG::Vector3f worldPos;
  LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_REVERSE, PlayerBase::MODEL_LAMP);
  JugemInterp* interp = self->interp;
  self->curActionState = 0;
  self->frames = 0;
  self->curActionAnimationIdx = 0;
  self->curActionAnimationLength = 0;

  f32 dur = lbl_1_data_169E0[0];
  interp->initKeyframes(3, 0.0f, 1.0f, dur);
  interp->unk_14 = 0.0f;
  interp->unk_18 = 0.0f;

  Movement* move = self->movement;
  LakituMovement_reset(move);
  fn_1_20E910(move);
  Jugem_mapToWorldSpace(&worldPos, self, &sVec14);
  fn_1_20EBF4(move, &worldPos, true);
  fn_1_20ED18(move, true);
  move->unk_148 = false;
}

void Jugem_updateBackwards(Player* self) {
  const ParamRef& ref = makeParams();
  LakituParams* param = ref.data;
  Movement* move = self->movement;
  JugemInterp* interp = self->interp;
  EGG::Vector3f diffPos = VEC3_sub(self->kartPlayer->getPos(), move->translation);
  EGG::Vector3f curPos;

  switch (self->curActionState) {
  case 0: {
    bool done = interp->calc(1.0f);
    EGG::Vector3f tmpLerp0;
    AI_calcLinearTransfo(&tmpLerp0, &sVec14, &sVec15, interp->rate);
    copyVec(curPos, tmpLerp0);
    move->isAwayOrDescending = true;
    EGG::Vector3f worldPos0;
    Jugem_mapToWorldSpace(&worldPos0, self, &curPos);
    LakituMovement_setBasePosition(move, &worldPos0);
    fn_1_20EE50(move, true);
    if (done) {
      move->unk_148 = true;
      f32 dur = param->backwardsMoveDur;
      interp->initKeyframes(3, 0.0f, 1.0f, dur);
      interp->unk_14 = 0.0f;
      interp->unk_18 = 0.0f;
      self->curActionState += 1;
    }
    break;
  }
  case 1: {
    bool done = interp->calc(1.0f);
    EGG::Vector3f tmpLerp1;
    AI_calcLinearTransfo(&tmpLerp1, &sVec15, &sVec16, interp->rate);
    copyVec(curPos, tmpLerp1);
    move->isAwayOrDescending = true;
    EGG::Vector3f worldPos1;
    Jugem_mapToWorldSpace(&worldPos1, self, &curPos);
    LakituMovement_setBasePosition(move, &worldPos1);
    fn_1_20EE50(move, true);
    if (done) {
      self->curActionState += 1;
    }
    break;
  }
  case 2: {
    move->isAwayOrDescending = false;
    EGG::Vector3f worldPos2;
    Jugem_mapToWorldSpace(&worldPos2, self, &sVec16);
    LakituMovement_setBasePosition(move, &worldPos2);
    fn_1_20ED18(move, false);
    f32 dist = EGG::Math<f32>::sqrt(diffPos.z * diffPos.z + (diffPos.x * diffPos.x + diffPos.y * diffPos.y));
    if (!self->enableActions[Player::ENABLE_BACKWARDS]->hasActionHappened() ||
        dist > param->maxDistance) {
      f32 dur = param->backwardsLeaveDur;
      interp->initKeyframes(3, 0.0f, 1.0f, dur);
      interp->unk_14 = 0.0f;
      interp->unk_18 = 0.0f;
      move->unk_148 = false;
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  }
  case 3: {
    bool done = interp->calc(1.0f);
    s32 prev = self->frames;
    self->frames = prev + 1;
    if (prev == param->backwardsShrinkFrame) {
      fn_1_20EA6C(move);
    }
    if (self->frames < param->backwardsRiseFastFrame) {
      setMovementRiseVel(move, sVec01);
    } else {
      setMovementRiseVel(move, sVec02);
    }
    if (done) {
      setAction(self, Player::ACTION_IDLE);
    }
    break;
  }
  }

  if (!move->unk_151) {
    switch (self->curActionAnimationIdx) {
    case 0:
      self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->playBlend(3, true, 0.0f, 1.0f);
      self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->playBlend(3, true, 0.0f, 1.0f);
      self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, param->backwardsBlendStep1);
      self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, param->backwardsBlendStep1);
      self->curActionAnimationLength = 0;
      self->curActionAnimationIdx += 1;
      break;
    case 1:
      self->curActionAnimationLength += 1;
      if (self->curActionAnimationLength > param->backwardsAnm1Frames) {
        self->curActionAnimationIdx += 1;
      }
      break;
    case 2:
      self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->playBlend(4, true, 0.0f, 1.0f);
      self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->playBlend(4, true, 0.0f, 1.0f);
      self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, param->backwardsBlendStep2);
      self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, param->backwardsBlendStep2);
      self->curActionAnimationLength = 0;
      self->curActionAnimationIdx += 1;
      break;
    case 3:
      self->curActionAnimationLength += 1;
      if (self->curActionAnimationLength > param->backwardsAnm2Frames) {
        self->curActionAnimationIdx = 0;
      }
      break;
    }
  }

  if (self->kartPlayer->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    setMovementRiseVel(move, sVec00);
  }

  if (move->unk_151) {
    self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
    self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
    self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
    self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(0.0f);
    self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CLR)->setFrame(0.0f);
  } else {
    self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
    self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
    self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
    self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(1.0f);
    holdSoundLimited(self->sound, 0x19F, 0.0f);
  }

  u32 bits = self->kartPlayer->kartState()->field(4);
  if (isCancelled(bits)) {
    setAction(self, Player::ACTION_UNKNOWN);
  }
  LakituMovement_update(move);
}

void Jugem_onEndBackwards(Player* self) {
  self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
  self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
  self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  self->models[PlayerBase::MODEL_ROD]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  self->models[PlayerBase::MODEL_LAMP]->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(1.0f);
}

void Jugem_onStartEnding(Player* self) {
  EGG::Vector3f worldPos;
  LakituPlayerBase_setModelsVisibility(self, true, PlayerBase::MODEL_FLAG, PlayerBase::MODEL_HAIR);
  self->curActionState = 0;
  self->frames = 0;

  playAnm(self->models[PlayerBase::MODEL_LAKITU], 5);
  playAnm(self->models[PlayerBase::MODEL_FLAG], 0);

  JugemInterp* interp = self->interp;
  f32 dur = lbl_1_data_169F8;
  interp->initKeyframes(3, 0.0f, 1.0f, dur);
  interp->unk_14 = 0.0f;
  interp->unk_18 = 0.0f;

  Movement* move = self->movement;
  LakituMovement_reset(move);
  fn_1_20E910(move);
  Jugem_mapToWorldSpace(&worldPos, self, &sVec18);
  fn_1_20EBF4(move, &worldPos, true);
  fn_1_20ED18(move, true);
}

void Jugem_updateEnding(Player* self) {
  Movement* move = self->movement;
  JugemInterp* interp = self->interp;
  EGG::Vector3f diffPos = VEC3_sub(self->kartPlayer->getPos(), move->translation);
  EGG::Vector3f curPos;

  switch (self->curActionState) {
  case 0: {
    bool done = interp->calc(1.0f);
    EGG::Vector3f tmpLerp;
    AI_calcLinearTransfo(&tmpLerp, &sVec18, &sVec19, interp->rate);
    copyVec(curPos, tmpLerp);
    move->isAwayOrDescending = true;
    EGG::Vector3f worldPos0;
    Jugem_mapToWorldSpace(&worldPos0, self, &curPos);
    LakituMovement_setBasePosition(move, &worldPos0);
    if (done) {
      s32 prev = self->curActionState;
      self->frames = 0;
      self->curActionState = prev + 1;
    }
    break;
  }
  case 1: {
    f32 dist = EGG::Math<f32>::sqrt(diffPos.z * diffPos.z + (diffPos.x * diffPos.x + diffPos.y * diffPos.y));
    move->isAwayOrDescending = false;
    EGG::Vector3f worldPos1;
    Jugem_mapToWorldSpace(&worldPos1, self, &sVec19);
    LakituMovement_setBasePosition(move, &worldPos1);
    if (dist > lbl_1_data_169EC.distance) {
      setAction(self, Player::ACTION_IDLE);
    }
    break;
  }
  }

  if (self->kartPlayer->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
    move->isAwayOrDescending = true;
    move->unk_148 = false;
  } else {
    move->unk_148 = true;
  }

  fn_1_20ED18(move, false);

  if (self->kartPlayer->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    setMovementRiseVel(move, sVec00);
  }

  if (move->unk_151) {
    self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
    self->models[PlayerBase::MODEL_FLAG]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(0.0f);
  } else {
    self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
    self->models[PlayerBase::MODEL_FLAG]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  }

  LakituMovement_update(move);
}

void Jugem_onEndEnding(Player* self) {
  self->models[PlayerBase::MODEL_LAKITU]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
  self->models[PlayerBase::MODEL_FLAG]->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(1.0f);
}

void Jugem_onStartUnknown(Player* self) {
  self->curActionState = 0;
  self->frames = 0;
  Movement* move = self->movement;
  move->isAwayOrDescending = true;
  move->unk_148 = false;
}

void Jugem_updateUnknown(Player* self) {
  Movement* move = self->movement;
  setMovementRiseVel(move, sVec02);
  if (self->frames == lbl_1_data_169FE) fn_1_20EA6C(move);
  if (self->frames > lbl_1_data_169FC) {
    u32 flags = self->kartPlayer->kartState()->field(4);
    if (isCancelled(flags)) return;
    setAction(self, Player::ACTION_IDLE);
    return;
  }
  ++self->frames;
  LakituMovement_update(move);
}

} // extern "C"

void Util::StateSequencer<Enemy::AIControlBase>::vf_0x14() {}

void Util::StateSequencer<Enemy::AIControlBase>::vf_0x10() {}

extern "C" {

void LakituAction_onStart(Player::Action* self) {
  if (self->onStart) {
    (self->owner->*self->onStart)();
  }
}

void LakituAction_update(Player::Action* self) {
  (self->owner->*self->update)();
}

void LakituAction_onEnd(Player::Action* self) {
  if (self->onEnd) {
    (self->owner->*self->onEnd)();
  }
}

// The method tables, in the order of the original.
void* lbl_1_data_16AD0[28] = {
    0, 0, (void*)Jugem_destroy, (void*)Jugem_init,
    (void*)Jugem_calc, 0, 0, (void*)Jugem_destroy_thunk,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::calc,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x10,
    (void*)Util::StateSequencer<Enemy::AIControlBase>::vf_0x14,
    (void*)Jugem_onStartIdle, (void*)Jugem_updateIdle,
    (void*)Jugem_onStartCountdown, (void*)Jugem_updateCountdown, (void*)Jugem_onEndCountdown,
    (void*)Jugem_onStartLap, (void*)Jugem_updateLap,
    (void*)Jugem_onStartRespawn, (void*)Jugem_updateRespawn,
    (void*)Jugem_onStartBackwards, (void*)Jugem_updateBackwards, (void*)Jugem_onEndBackwards,
    (void*)Jugem_onStartEnding, (void*)Jugem_updateEnding, (void*)Jugem_onEndEnding,
    (void*)Jugem_onStartUnknown, (void*)Jugem_updateUnknown,
};

void* lbl_1_data_16B40[6] = {
    0, 0, (void*)fn_1_211AB0, (void*)fn_1_213358,
    (void*)fn_1_213744, 0,
};

void* lbl_1_data_16B58[6] = {
    0, 0, (void*)LakituAction_destroy, (void*)LakituAction_onStart,
    (void*)LakituAction_update, (void*)LakituAction_onEnd,
};

void* lbl_1_data_16B70[5] = {
    0, 0, (void*)LakituPlayerBase_destroy, (void*)LakituPlayerBase_init,
    (void*)LakituPlayerBase_update,
};

void* lbl_1_data_16B84[11] = {
    0, 0, (void*)fn_1_2118E0, (void*)fn_1_213358,
    (void*)fn_1_2137E8, 0, 0, 0,
    0, 0, 0,
};
}
