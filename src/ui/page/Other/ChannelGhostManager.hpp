#pragma once

#include <system/GhostFile.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/GhostInfoControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {

namespace Pages {

class Approve;

// Page 0xAB. Shows the details of a Mario Kart Channel ghost and lets the
// player race against it or watch it.
class ChannelGhostMenu : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL_GHOST_CHALLENGEWATCH;

  enum Result {
    RESULT_NONE = -1,
    RESULT_RACE = 0,
    RESULT_WATCH = 1,
    RESULT_BACK = 2,
  };

  ChannelGhostMenu(); // 8060d294
  ~ChannelGhostMenu() override; // 8060d40c vtable 808bae2c
  void onInit() override; // 0x28 8060d4b4
  void onActivate() override; // 0x30 8060d694
  void beforeExitAnimations() override; // 0x40 8060d6a8
  NW4R_UT_RTTI_DECL(ChannelGhostMenu); // 806117b4

  void setGhost(GhostData* ghost, u8 licenseId); // 8060d6ac
  void onRaceButtonClick(PushButton& button, u32 hudSlotId); // 8060d7ac
  void onWatchButtonClick(PushButton& button, u32 hudSlotId); // 8060d800
  void onBackButtonClick(PushButton& button, u32 hudSlotId); // 8060d9f4
  void onBackPress(u32 hudSlotId); // 8060da38
  void prepareReplay(); // 8060da50

  LayoutUIControl mTitle; // 0x44
  GhostInfoControl mGhostInfo; // 0x1b8
  PushButton mRaceButton; // 0x404
  PushButton mWatchButton; // 0x658
  CtrlMenuBackButton mBackButton; // 0x8ac
  ControlsManipulatorManager mManipulatorManager; // 0xb10
  PtmfHolder_2A<ChannelGhostMenu, void, PushButton&, u32> mOnRaceButtonClickHandler; // 0xd34
  PtmfHolder_2A<ChannelGhostMenu, void, PushButton&, u32> mOnWatchButtonClickHandler; // 0xd48
  PtmfHolder_2A<ChannelGhostMenu, void, PushButton&, u32> mOnBackButtonClickHandler; // 0xd5c
  PtmfHolder_1A<ChannelGhostMenu, void, u32> mOnBackPressHandler; // 0xd70
  s32 mResult; // 0xd84
};
static_assert(sizeof(ChannelGhostMenu) == 0xd88);

// Page 0xAC. It has no layout of its own: it opens the pages that download a
// Mario Kart Channel ghost one after the other and reacts to their results.
class ChannelGhostManager : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL_BEHIND_0xAD;

  enum State {
    STATE_START = 0,
    STATE_CONFIRM_CONNECTION = 1,
    STATE_CONFIRM_LICENSE = 2,
    STATE_CONNECT = 3,
    STATE_RESTART = 4,
    STATE_DOWNLOAD_FAILED = 5,
    STATE_SHOW_GHOST = 6,
    STATE_GHOST_MENU = 7,
    STATE_CONFIRM_FRIEND_GHOST = 8,
    STATE_WAIT_REQUEST = 9,
    STATE_WAIT_DOWNLOAD = 10,
    STATE_REQUEST_SENT = 11,
    STATE_REQUEST_FAILED = 12,
    STATE_CONFIRM_LEAVE = 13,
    STATE_NO_GHOST = 14,
    STATE_STORAGE_FULL = 15,
    STATE_SHOW_DOWNLOAD_ERROR = 16,
    STATE_SHOW_REQUEST_SENT = 17,
    STATE_SHOW_REQUEST_ERROR = 18,
  };

  ChannelGhostManager(); // 8060dc20
  ~ChannelGhostManager() override; // 8060dca4 vtable 808badb0
  PageId getNextPage() const override; // 0x10 806117a0
  void onInit() override; // 0x28 8060dd0c
  void onDispose() override; // 0x2c 8060dd78
  void onActivate() override; // 0x30 8060dd88
  void afterControlUpdate() override; // 0x4c 8060dd9c
  void onResume() override; // 0x54 8060e564
  NW4R_UT_RTTI_DECL(ChannelGhostManager);

  void onApprove(Approve& approve, f32 delay); // 80611734
  void start(); // 8060ef5c
  void setFriendMii(Mii* friendMii); // 8060dd94
  void openGhostMenu(GhostData* ghost, u8 licenseId, u32 animDirection); // 80610480
  void askForConnection(); // 8061055c
  void connect(); // 80610668
  void download(); // 80610794
  void saveRecord(); // 80610d68
  void saveGhost(); // 806111a0
  void showStorageFull(); // inlined
  void showDownloadError(); // 806112a4
  void showRequestSent(); // 806113bc
  void showRequestError(); // 8061157c

  // Leaves this page and tells the page below which page comes next.
  inline void leave(PageId nextPageId, s32 animDirection) {
    mNextPageId = nextPageId;
    endStateAnimated(animDirection, 0.0f);
  }

  PtmfHolder_2A<ChannelGhostManager, void, Approve&, f32> mOnApproveHandler; // 0x44
  ManipulatorManager mManipulatorManager; // 0x58
  ::System::RawGhostFile mRawGhostFile; // 0x68
  u8 mFriendCode[8];  // 0x2868
  Mii* mFriendMii;    // 0x2870
  State mState;       // 0x2874
  PageId mNextPageId; // 0x2878
};
static_assert(sizeof(ChannelGhostManager) == 0x287c);

} // namespace Pages

} // namespace UI
