#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceItemWindow.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

//! The item box of the HUD, including the roulette.
class CtrlRaceItemWindow : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRaceItemWindow); // 807ef6bc
  ~CtrlRaceItemWindow() override {} // 807ef660
  void init() override; // 807eea40
  void onUpdate() override; // 807eef64
  const char* getTypeName() const override; // 807eea34
  bool isInactive() override; // 807eee0c
  bool hasStarted() override; // 807eeed4

  void load(const char* variant, u8 hudSlotId); // 807ef4c8
  void animateItemIcon(s32 frame); // 807ef530

  s32 mItem; // 0x198 Item::ItemId
  s32 mItemCount; // 0x19c
  nw4r::lyt::Picture* mItemCurr; // 0x1a0 slides out while the roulette spins
  nw4r::lyt::Picture* mItemNext; // 0x1a4
  nw4r::lyt::Picture* mHighlightCurr; // 0x1a8
  nw4r::lyt::Picture* mHighlightNext; // 0x1ac
  nw4r::lyt::Pane* mItemCurrNull; // 0x1b0
  nw4r::lyt::Pane* mItemNextNull; // 0x1b4
  s32 mPopFrame; // 0x1b8 frames since the shown item last changed
};
static_assert(sizeof(CtrlRaceItemWindow) == 0x1bc);

} // namespace UI
