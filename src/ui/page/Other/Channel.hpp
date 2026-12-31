#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Channel.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/mii/MiiGroup.hpp>

namespace UI {

//! The button of the channel menu that shows the news one after the other. It leads to the section
//! that the shown news is about.
class NotifyButton : public PushButton {
public:
  enum Notice {
    NOTICE_NONE = -1,
    NOTICE_DATA_OUTDATED,
    NOTICE_FRIEND_CHALLENGE,
    NOTICE_SPECIAL_GHOST,
    NOTICE_COMPETITION,
    NOTICE_WORLD_RECORDS,
    NOTICE_GHOST_RACE,
    NOTICE_FRIEND_RECORDS,
    NOTICE_ADD_CHANNEL,
    NOTICE_MESSAGE_SERVICE,
    NOTICE_CHOOSE_REGION,
    NOTICE_INVITE_FRIENDS,
    NOTICE_COUNT,
  };

  NotifyButton();                                // 805bf3dc
  ~NotifyButton() override;                      // 805bf418
  void initSelf() override;                      // 805bf52c
  void onUpdate() override;                      // 805bf600
  const char* getTypeName() const override;      // 805bf3d0
  void onClick(u32 hudSlotId, u32 r5) override;  // 805bf998
  NW4R_UT_RTTI_DECL(NotifyButton);

  void load();                                   // 805bf470
  u32 getDescription() const;                    // 805bfb70

private:
  enum { SHOW_DURATION = 180 };

  void checkNotices(); // 805bfbf4
  void updateText();   // 805bfe1c

  AnimationGroup& getAnimationGroup() { return mAnimator.getAnimationGroupById(4); }

  bool mHasNotice[NOTICE_COUNT]; // 0x254
  s32 mNotice;                   // 0x260 one of Notice
  s32 mTimer;                    // 0x264
};
static_assert(sizeof(NotifyButton) == 0x268);

namespace Pages {

//! The main menu of the Mario Kart Channel.
class Channel : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL;

  Channel();                                            // 805bff18
  ~Channel() override;                                  // 805c0118
  NW4R_UT_RTTI_DECL(Channel);
  PageId getNextPage() const override { return mNextPage; } // 805c1b54
  void onInit() override;                               // 805c01fc
  void onDispose() override;                            // 805c0884
  void onActivate() override;                           // 805c0888

private:
  void onButtonClick(PushButton& button, u32 hudSlotId);  // 805c08e0
  void onButtonSelect(PushButton& button, u32 hudSlotId); // 805c0b78
  void onBackPress(u32 hudSlotId);                        // 805c0c90
  void leave(f32 delay);                                  // 805c0cb0

  ControlsManipulatorManager mManipulatorManager;                          // 0x44
  CtrlMenuPageTitleText mTitleText;                                        // 0x268
  PushButton mFriendsButton;                                               // 0x3dc
  PushButton mRankingButton;                                               // 0x630
  PushButton mGhostButton;                                                 // 0x884
  PushButton mCompetitionButton;                                           // 0xad8
  NotifyButton mNotifyButton;                                              // 0xd2c
  CtrlMenuBackButton mBackButton;                                          // 0xf94
  CtrlMenuInstructionText mInstructionText;                                // 0x11f8
  PtmfHolder_2A<Channel, void, PushButton&, u32> mOnButtonClickHandler;    // 0x136c
  PtmfHolder_2A<Channel, void, PushButton&, u32> mOnButtonSelectHandler;   // 0x1380
  PtmfHolder_1A<Channel, void, u32> mOnBackPressHandler;                   // 0x1394
  s32 mLicenseCount;                                                       // 0x13a8
  PageId mNextPage;                                                        // 0x13ac
  MiiGroup mMiiGroup;                                                      // 0x13b0
};
static_assert(sizeof(Channel) == 0x1448);

//! Asks whether to race against a ghost or to see the list of the downloaded ghosts.
class ChannelGhostChoice : public Page {
public:
  static const PageId id = PAGE_CHANNEL_GHOST_CHOICE;

  ChannelGhostChoice();                                 // 805c0cc8
  ~ChannelGhostChoice() override;                       // 805c0e38
  NW4R_UT_RTTI_DECL(ChannelGhostChoice);
  PageId getNextPage() const override { return mNextPage; } // 805c1b40
  void onInit() override;                               // 805c0ee8
  void onActivate() override;                           // 805c1200

  bool hasOpponentGhost() const { return mHasOpponentGhost; }

private:
  void onButtonClick(PushButton& button, u32 hudSlotId);  // 805c1258
  void onButtonSelect(PushButton& button, u32 hudSlotId); // 805c1340
  void onBackPress(u32 hudSlotId);                        // 805c1394

  PtmfHolder_2A<ChannelGhostChoice, void, PushButton&, u32> mOnButtonClickHandler;  // 0x44
  PtmfHolder_2A<ChannelGhostChoice, void, PushButton&, u32> mOnButtonSelectHandler; // 0x58
  PtmfHolder_1A<ChannelGhostChoice, void, u32> mOnBackPressHandler;                 // 0x6c
  ControlsManipulatorManager mManipulatorManager;                                   // 0x80
  CtrlMenuPageTitleText mTitleText;                                                 // 0x2a4
  PushButton mGhostRaceButton;                                                      // 0x418
  PushButton mGhostListButton;                                                      // 0x66c
  CtrlMenuBackButton mBackButton;                                                   // 0x8c0
  CtrlMenuInstructionText mInstructionText;                                         // 0xb24
  bool mHasOpponentGhost;                                                           // 0xc98
  PageId mNextPage;                                                                 // 0xc9c
};
static_assert(sizeof(ChannelGhostChoice) == 0xca0);

//! Asks whether to see the rankings of the time trials or those of the competitions.
class ChannelRankingChoice : public Page {
public:
  static const PageId id = PAGE_CHANNEL_RANKING_CHOICE;

  ChannelRankingChoice();              // 805c13ac
  ~ChannelRankingChoice() override;    // 805c151c
  PageId getNextPage() const override; // 805c188c
  void onInit() override;              // 805c15cc
  void onActivate() override;          // 805c183c
  NW4R_UT_RTTI_DECL(ChannelRankingChoice);

private:
  void onButtonClick(PushButton& button, u32 hudSlotId);  // 805c18a4
  void onButtonSelect(PushButton& button, u32 hudSlotId); // 805c1ad0
  void onBackPress(u32 hudSlotId);                        // 805c1b24

  PtmfHolder_2A<ChannelRankingChoice, void, PushButton&, u32> mOnButtonClickHandler;  // 0x44
  PtmfHolder_2A<ChannelRankingChoice, void, PushButton&, u32> mOnButtonSelectHandler; // 0x58
  PtmfHolder_1A<ChannelRankingChoice, void, u32> mOnBackPressHandler;                 // 0x6c
  ControlsManipulatorManager mManipulatorManager;                                     // 0x80
  CtrlMenuPageTitleText mTitleText;                                                   // 0x2a4
  PushButton mTimeTrialButton;                                                        // 0x418
  PushButton mCompetitionButton;                                                      // 0x66c
  CtrlMenuBackButton mBackButton;                                                     // 0x8c0
  CtrlMenuInstructionText mInstructionText;                                           // 0xb24
};
static_assert(sizeof(ChannelRankingChoice) == 0xc98);

} // namespace Pages
} // namespace UI
