#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/RegisterFriend.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/NumericEditBox.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/text/Text.hpp>

namespace UI {
namespace Pages {

//! Asks for a friend code and adds the friend. It only opens other pages and waits for them.
class RegisteringFriend : public Page {
public:
  static const PageId id = PAGE_REGISTERING_FRIEND;

  RegisteringFriend();                      // 8061d214
  ~RegisteringFriend() override;            // 8061d288
  PageId getNextPage() const override;      // 8061dc40
  int isHomeMenuWorking() const override;   // 8061dc9c
  void onInit() override;                   // 8061d300
  void onActivate() override;               // 8061d3a8
  void beforeEntranceAnimations() override; // 8061d4c8
  void beforeExitAnimations() override;     // 8061d4cc
  void afterControlUpdate() override;       // 8061d4d0
  void onResume() override;                 // 8061d628
  NW4R_UT_RTTI_DECL(RegisteringFriend);

private:
  enum State {
    REGISTER_STATE_NONE = -1,
    REGISTER_STATE_ENTER_CODE = 0,
    REGISTER_STATE_CONFIRM = 1,
    REGISTER_STATE_UPDATE_LIST = 2,
    REGISTER_STATE_SAVE = 3,
    REGISTER_STATE_SHOW_FRIEND_CODE = 4,
    REGISTER_STATE_SHOW_OWN_CODE = 5,
  };

  CtrlMenuPageTitleText mTitleText;      // 0x44
  State mState;                          // 0x1b8
  ManipulatorManager mManipulatorManager; // 0x1bc
  Text::Info mFriendCodeText;            // 0x1cc
  Text::Info mOwnCodeText;               // 0x290
  u64 mFriendCode;                       // 0x358
  Page* mOpenedPage;                     // 0x360
};
static_assert(sizeof(RegisteringFriend) == 0x368);

//! The number pad for the friend code.
class RegisterFriend : public Page {
public:
  static const PageId id = PAGE_REGISTER_FRIEND;

  enum Result {
    RESULT_NONE = -1,
    RESULT_ENTERED = 0,
    RESULT_CANCELLED = 1,
  };

  RegisterFriend();           // 8061dcb8
  ~RegisterFriend() override; // 8061def0
  void onInit() override;     // 8061dfb4
  void onActivate() override; // 8061e270
  NW4R_UT_RTTI_DECL(RegisterFriend);

  //! Clears the friend code.
  void reset();          // 8061e2e8
  u64 getFriendCode();   // 8061e340
  Result getResult() const { return mResult; }

private:
  enum ButtonId {
    BUTTON_BACKSPACE = 10,
    BUTTON_OK = 11,
    CONTROL_NUMERIC_BOX = 12,
    BUTTON_BACK = 13,
    CONTROL_INSTRUCTION_TEXT = 14,
    CONTROL_COUNT = 15,
  };

  void onDigitClick(PushButton& digit, u32 hudSlotId);              // 8061e348
  void onBackSpaceClick(PushButton& backSpace, u32 hudSlotId);      // 8061e3b4
  void onOkButtonClick(PushButton& okButton, u32 hudSlotId);        // 8061e400
  void onBackButtonClick(PushButton& backButton, u32 hudSlotId);    // 8061e6ec
  void onButtonSelect(PushButton& button, u32 hudSlotId);           // 8061e730
  void onButtonDeselect(PushButton& button, u32 hudSlotId);         // 8061e76c
  void onBackPress(u32 hudSlotId);                                  // 8061e77c

  PushButton mDigitButtons[10];                                               // 0x44
  PushButton mBackSpaceButton;                                                // 0x178c
  PushButton mOkButton;                                                       // 0x19e0
  NumericEditBox mNumericBox;                                                 // 0x1c34
  CtrlMenuBackButton mBackButton;                                             // 0x1ea8
  CtrlMenuInstructionText mInstructionText;                                   // 0x210c
  ControlsManipulatorManager mManipulatorManager;                             // 0x2280
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnDigitClickHandler;      // 0x24a4
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnBackSpaceClickHandler;  // 0x24b8
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnOkButtonClickHandler;   // 0x24cc
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnBackButtonClickHandler; // 0x24e0
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnButtonSelectHandler;    // 0x24f4
  PtmfHolder_2A<RegisterFriend, void, PushButton&, u32> mOnButtonDeselectHandler;  // 0x2508
  PtmfHolder_1A<RegisterFriend, void, u32> mOnBackPressHandler;                    // 0x251c
  Result mResult;                                                                  // 0x2530
};
static_assert(sizeof(RegisterFriend) == 0x2534);

} // namespace Pages
} // namespace UI
