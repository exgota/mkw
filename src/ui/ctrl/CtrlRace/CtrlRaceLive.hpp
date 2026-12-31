#pragma once

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//! The "Live" tag shown while spectating an online race.
class CtrlRaceLive : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRaceLive); // 807efce4
  ~CtrlRaceLive() override {} // 807efc88
  void initSelf() override; // 807efa70
  void onUpdate() override; // 807efa74
  const char* getTypeName() const override; // 807ef9f4

  virtual void load(); // 807efa00
};
static_assert(sizeof(CtrlRaceLive) == 0x198);

//! Tells spectators how many players are waiting for the next race.
class CtrlRaceLiveMessage : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRaceLiveMessage); // 807efc7c
  ~CtrlRaceLiveMessage() override {} // 807efc20
  void initSelf() override; // 807efadc
  void onUpdate() override; // 807efb90
  const char* getTypeName() const override; // 807efa78

  virtual void load(); // 807efa88

  u32 mMessageId; // 0x198
  s32 mPlayerCount; // 0x19c
};
static_assert(sizeof(CtrlRaceLiveMessage) == 0x1a0);

} // namespace UI
