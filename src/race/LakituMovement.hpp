// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu/LakituPlayer.hpp)
// and Kinoko (MIT, game/field/jugem/JugemMove.hh, JugemUnit.hh).
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <rk_types.h>

namespace Kart {
class KartObjectProxy;
}

namespace Lakitu {

struct ParamsSubSubSub {
  f32 interpRate; // 0x00
  f32 time;       // 0x04
  u32 ptmf[3];    // 0x08
};
static_assert(sizeof(ParamsSubSubSub) == 0x14);

class ParamsSubSub {
public:
  virtual ~ParamsSubSub();

  ParamsSubSubSub* subsubsubArray; // 0x04
  u32 lastUpdatedSubSubSub;        // 0x08
};
static_assert(sizeof(ParamsSubSub) == 0xc);

class JugemInterpBase : public ParamsSubSub {
public:
  virtual ~JugemInterpBase();
  virtual void initKeyframes(u32 ptmfFuncIdx, f32 startRate, f32 endRate, f32 tDelta);
  virtual bool calc(f32 dt);

  f32 time; // 0x0c
  f32 rate; // 0x10
};
static_assert(sizeof(JugemInterpBase) == 0x14);

class JugemInterp : public JugemInterpBase {
public:
  virtual ~JugemInterp();
  virtual bool calc(f32 dt);

  f32 unk_14; // 0x14
  f32 unk_18; // 0x18
};
static_assert(sizeof(JugemInterp) == 0x1c);

struct ParamsSub {
  ParamsSubSub* sub[3]; // 0x00
  f32 unk_0C;           // 0x0c
  f32 unk_10;           // 0x10
  f32 unk_14;           // 0x14
  f32 unk_18;           // 0x18
  bool unk_1C;          // 0x1c
  u8 pad_1D[3];

  void reset() {
    unk_18 = 0.0f;
    unk_1C = true;
    unk_0C = 0.0f;
    unk_10 = 0.0f;
  }

  void extend(f32 duration) {
    unk_14 = unk_14 > duration ? unk_14 : duration;
  }
};
static_assert(sizeof(ParamsSub) == 0x20);

class Movement {
public:
  Kart::KartObjectProxy* kartPlayer; // 0x00
  EGG::Vector3f position;            // 0x04
  EGG::Vector3f translation;         // 0x10
  EGG::Vector3f basePosition;        // 0x1c
  EGG::Matrix34f matrix[3];          // 0x28
  EGG::Matrix34f transfoMtx;         // 0xb8
  f32 xOscillation;                  // 0xe8
  f32 yOscillation;                  // 0xec
  bool isOscillating;                // 0xf0
  EGG::Vector3f kartPosition;        // 0xf4
  EGG::Vector3f vel;                 // 0x100
  EGG::Vector3f riseVel;             // 0x10c
  EGG::Vector3f smoothedVel;         // 0x118
  EGG::Vector3f currForward;         // 0x124
  EGG::Vector3f targetForward;       // 0x130
  f32 forwardInterpRate;             // 0x13c
  bool isAwayOrDescending;           // 0x140
  f32 velInterpRate;                 // 0x144
  bool unk_148;                      // 0x148
  f32 unk_14C;                       // 0x14c
  bool isRising;                     // 0x150
  bool unk_151;                      // 0x151
  s32 unk_154;                       // 0x154
  s32 unk_158;                       // 0x158
  f32 unk_15C;                       // 0x15c
  f32 unk_160;                       // 0x160
  ParamsSub* sub;                    // 0x164
};
static_assert(sizeof(Movement) == 0x168);

} // namespace Lakitu

extern "C" {
Lakitu::Movement* LakituMovement_construct(Lakitu::Movement* self, Kart::KartObjectProxy* kart);
Lakitu::Movement* fn_1_20E6CC(Lakitu::Movement* self, int freeMemory);
void LakituMovement_reset(Lakitu::Movement* self);
void fn_1_20E910(Lakitu::Movement* self);
void fn_1_20EA6C(Lakitu::Movement* self);
void fn_1_20EBF4(Lakitu::Movement* self, const EGG::Vector3f* target, bool snap);
void LakituMovement_setBasePosition(Lakitu::Movement* self, const EGG::Vector3f* position);
void fn_1_20EC40(Lakitu::Movement* self, const EGG::Vector3f* position, f32 t);
void AI_calcLinearTransfo(EGG::Vector3f* output, const EGG::Vector3f* start, const EGG::Vector3f* end, f32 t) __attribute__((never_inline));
void fn_1_20ED18(Lakitu::Movement* self, bool snap);
void fn_1_20EE50(Lakitu::Movement* self, bool snap);
void fn_1_20EF68(Lakitu::Movement* self, bool snap);
void LakituMovement_update(Lakitu::Movement* self);
Lakitu::ParamsSubSub* __ct__8KeyTrackFUl(Lakitu::ParamsSubSub* self, int capacity);
void fn_1_23BC1C(Lakitu::ParamsSubSub* self, int freeMemory);
void fn_1_23BC94(Lakitu::ParamsSubSub* self, f32 initialValue);
void fn_1_23BD00(Lakitu::ParamsSubSub* self, f32 value, f32 duration, u32 ptmfFuncIdx);
f32 fn_1_23BE2C(Lakitu::ParamsSubSub* self, f32 time);
}
