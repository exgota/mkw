#pragma once

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceBattlePoint.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//! The "+1" or "-1" that pops up when the score changes.
class CtrlRaceBattleAddPoint : public CtrlRaceBase {
public:
  ~CtrlRaceBattleAddPoint() override {} // 807edc60
  NW4R_UT_RTTI_DECL(CtrlRaceBattleAddPoint); // 807edc54
  void initSelf() override; // 807ec9ac
  void onUpdate() override; // 807eca8c
  const char* getTypeName() const override; // 807ec90c

  void load(const char* variant, u8 hudSlotId); // 807ec918

  enum { MAX_CHANGES = 100, UPDATE_PERIOD = 5 };

  s32 mScore; // 0x198
  s8 mChanges[MAX_CHANGES]; // 0x19c score changes that wait to be shown
  s32 mChangeCount; // 0x200
  s32 mPhase; // 0x204 frame of the period in which the next change is shown
};
static_assert(sizeof(CtrlRaceBattleAddPoint) == 0x208);

//! The score of one player or team.
class CtrlRaceBattlePoint : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRaceBattlePoint); // 807edc48
  ~CtrlRaceBattlePoint() override {} // 807edbec
  void init() override; // 807ed098
  void onUpdate() override; // 807ed134
  void setPositionAnim(Element& element, f32 frame) override; // 807ecfac
  const char* getTypeName() const override; // 807ecd88
  void setPanePosition(f32 distance) override; // 807ecd98

  void load(const char* variant, u8 hudSlotId); // 807ed1f0

  s32 mScore; // 0x198
};
static_assert(sizeof(CtrlRaceBattlePoint) == 0x19c);

//! The scores of both teams.
class CtrlRaceBattleTotalPoint : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRaceBattleTotalPoint); // 807edbe0
  ~CtrlRaceBattleTotalPoint() override {} // 807edb84
  void init() override; // 807ed268
  void onUpdate() override; // 807ed364
  const char* getTypeName() const override; // 807ed258

  void load(); // 807ed9e8

  s32 mRedScore; // 0x198
  s32 mBlueScore; // 0x19c
  nw4r::lyt::Pane* mRedDigits[3]; // 0x1a0
  nw4r::lyt::Pane* mBlueDigits[3]; // 0x1ac
};
static_assert(sizeof(CtrlRaceBattleTotalPoint) == 0x1b8);

} // namespace UI
