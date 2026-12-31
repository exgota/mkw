#pragma once

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/page/Other/Message.hpp>

namespace UI {
namespace Pages {

//! Sends the ghost of the last race to a friend as a challenge.
class SendGhost : public Page {
public:
  static const PageId id = PAGE_B6;

  SendGhost();                              // 8061e898
  ~SendGhost() override;                    // 8061e91c
  void onInit() override;                   // 8061e990
  void onActivate() override;               // 8061ea10
  void beforeEntranceAnimations() override; // 8061eba8
  void beforeExitAnimations() override;     // 8061ebac
  void afterControlUpdate() override;       // 8061ebb0
  void onResume() override;                 // 8061f1cc
  NW4R_UT_RTTI_DECL(SendGhost);

private:
  enum State {
    SEND_STATE_LOAD,
    SEND_STATE_START,
    SEND_STATE_SEND,
    SEND_STATE_ERASE,
    SEND_STATE_NO_GHOST,
    SEND_STATE_FAILED,
    SEND_STATE_SHOW_SUCCESS,
    SEND_STATE_SHOW_NO_GHOST,
    SEND_STATE_SHOW_ERROR,
  };

  void onMessageClose(Click& page); // 8061f5f0

  PtmfHolder_1A<SendGhost, void, Click&> mOnMessageCloseHandler; // 0x44
  ManipulatorManager mManipulatorManager;                        // 0x58
  State mState;                                                  // 0x68
  GhostType mGhostType;                                          // 0x6c
  u64 mFriendCode;                                               // 0x70
  MiiGroup mMiis;                                                // 0x78
};
static_assert(sizeof(SendGhost) == 0x110);

} // namespace Pages
} // namespace UI
