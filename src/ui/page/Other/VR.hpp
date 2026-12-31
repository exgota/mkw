#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/VR.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
namespace Pages {

//! Lists the players of an online room with their rating, before the course vote.
class VR : public Page {
public:
  static const PageId id = PAGE_VR;

  VR();                               // 8064a3f4
  ~VR() override;                     // 8064a4e0
  void onInit() override;             // 8064a58c
  void onActivate() override;         // 8064a84c
  void afterControlUpdate() override; // 8064aac4
  NW4R_UT_RTTI_DECL(VR);

private:
  enum RatingType {
    RATING_NONE,
    RATING_VERSUS,
    RATING_BATTLE,
  };

  //! Shows one player at the given place of the list.
  void setPlayer(u32 idx, u32 playerId, Team team, RatingType ratingType,
                 bool isLocal);                          // 8064ab08
  void onButtonClick(PushButton& button, u32 hudSlotId); // 8064ae6c

  PtmfHolder_2A<VR, void, PushButton&, u32> mOnButtonClickHandler; // 0x44
  ControlsManipulatorManager mManipulatorManager;                  // 0x58
  CtrlMenuPageTitleText mTitleText;                                // 0x27c
  CtrlMenuInstructionText mInstructionText;                        // 0x3f0
  PushButton mOkButton;                                            // 0x564
  LayoutUIControl mPlayers[MAX_PLAYER_COUNT];                      // 0x7b8

public:
  CountDown* mCountdown; // 0x1928 owned by the page that manages the vote
};
static_assert(sizeof(VR) == 0x192c);

} // namespace Pages
} // namespace UI
