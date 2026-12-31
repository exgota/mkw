// Class layouts and names adapted from Pulsar (MIT, MarioKartWii/Lakitu/LakituActions.hpp)
// and Kinoko (MIT, game/field/jugem/JugemSwitch.hh).
#pragma once

#include <rk_types.h>

namespace Lakitu {

class EnableLakituAction {
public:
  explicit EnableLakituAction(u32 playerId);
  virtual ~EnableLakituAction();
  virtual void resetState();
  virtual void enableAction() = 0;

  bool hasActionHappened();

  u8 playerId;      // 0x04
  bool isEnabled;   // 0x05
  bool hasHappened; // 0x06
  u8 maxLap;        // 0x07 (used by EnableDisplayLapAction)
};
static_assert(sizeof(EnableLakituAction) == 0x8);

class EnableCountdownAction : public EnableLakituAction {
public:
  explicit EnableCountdownAction(u32 playerId);
  virtual ~EnableCountdownAction();
  virtual void resetState();
  virtual void enableAction();
};
static_assert(sizeof(EnableCountdownAction) == 0x8);

class EnableDisplayLapAction : public EnableLakituAction {
public:
  explicit EnableDisplayLapAction(u32 playerId);
  virtual ~EnableDisplayLapAction();
  virtual void resetState();
  virtual void enableAction();
};
static_assert(sizeof(EnableDisplayLapAction) == 0x8);

class EnableBackwardsAction : public EnableLakituAction {
public:
  explicit EnableBackwardsAction(u32 playerId);
  virtual ~EnableBackwardsAction();
  virtual void resetState();
  virtual void enableAction();

  f32 activationPercent; // 0x08
};
static_assert(sizeof(EnableBackwardsAction) == 0xc);

class EnableRespawnAction : public EnableLakituAction {
public:
  explicit EnableRespawnAction(u32 playerId);
  virtual ~EnableRespawnAction();
  virtual void resetState();
  virtual void enableAction();
};
static_assert(sizeof(EnableRespawnAction) == 0x8);

class EnableEndingAction : public EnableLakituAction {
public:
  explicit EnableEndingAction(u32 playerId);
  virtual ~EnableEndingAction();
  virtual void resetState();
  virtual void enableAction();
};
static_assert(sizeof(EnableEndingAction) == 0x8);

class EnableActionUnk : public EnableLakituAction {
public:
  explicit EnableActionUnk(u32 playerId);
  virtual ~EnableActionUnk();
  virtual void resetState();
  virtual void enableAction();
};
static_assert(sizeof(EnableActionUnk) == 0x8);

} // namespace Lakitu
