#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Corrupt.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
namespace Pages {

//! Replaces a save file that is damaged, missing or from another country.
class CorruptSaveMgr : public Page {
public:
  static const PageId id = PAGE_CORRUPT_SAVE_MGR;

  CorruptSaveMgr();                       // 8061f6e8
  ~CorruptSaveMgr() override;             // 8061f764
  int isHomeMenuWorking() const override; // 8061fd84
  void onInit() override;                 // 8061f7cc
  void onActivate() override;             // 8061f828
  void afterControlUpdate() override;     // 8061f9b4
  void onResume() override;               // 8061fbec
  NW4R_UT_RTTI_DECL(CorruptSaveMgr);

private:
  enum State {
    SAVE_STATE_QUESTION,
    SAVE_STATE_DELETE_DOWNLOADS,
    SAVE_STATE_RESET_SAVE,
    SAVE_STATE_INIT_DOWNLOADS,
    SAVE_STATE_DONE,
  };

  void askQuestion();                                             // 8061fd9c
  void createSave();                                              // 8061ff40
  void onReturnToWiiMenuClick(s32 buttonId, PushButton& button); // 8062004c

  PtmfHolder_2A<CorruptSaveMgr, void, s32, PushButton&> mOnReturnToWiiMenuClickHandler; // 0x44
  ManipulatorManager mManipulatorManager;                                               // 0x58
  State mState;                                                                         // 0x68
};
static_assert(sizeof(CorruptSaveMgr) == 0x6c);

//! Asks whether to go on without saving when the Wii has no space left.
class CannotSave : public Page {
public:
  static const PageId id = PAGE_CANNOT_SAVE;

  CannotSave();                                                // 806200bc
  ~CannotSave() override;                                      // 80620138
  NW4R_UT_RTTI_DECL(CannotSave);
  int isHomeMenuWorking() const override { return 2; }         // 80620914
  void onInit() override;                                      // 806201a0
  void onActivate() override;                                  // 806201fc

private:
  void onYesNoClick(s32 buttonId, PushButton& button); // 806203a0

  PtmfHolder_2A<CannotSave, void, s32, PushButton&> mOnYesNoClickHandler; // 0x44
  ManipulatorManager mManipulatorManager;                                 // 0x58
};
static_assert(sizeof(CannotSave) == 0x68);

//! Shown when the memory of the Wii cannot be used. The player cannot leave it.
class CorruptMemory : public Page {
public:
  static const PageId id = PAGE_SYSTEM_MEMORY_CORRUPT;

  CorruptMemory();                                     // 80620440
  ~CorruptMemory() override;                           // 8062048c
  NW4R_UT_RTTI_DECL(CorruptMemory);
  int isHomeMenuWorking() const override { return 7; } // 80620900
  void onInit() override;                              // 80620500
  void onActivate() override;                          // 806205c4

private:
  ManipulatorManager mManipulatorManager; // 0x44
  MessageWindowControl mMessageWindow;    // 0x54
};
static_assert(sizeof(CorruptMemory) == 0x1c8);

//! Shown when the Miis of the console cannot be read.
class CorruptMiiData : public Page {
public:
  static const PageId id = PAGE_MII_DATA_CORRUPT;

  CorruptMiiData();                                    // 80620638
  ~CorruptMiiData() override;                          // 806206c4
  NW4R_UT_RTTI_DECL(CorruptMiiData);
  int isHomeMenuWorking() const override { return 2; } // 806208ec
  void onInit() override;                              // 80620744
  void onActivate() override;                          // 80620848

private:
  void onButtonClick(PushButton& button, u32 hudSlotId); // 806208a0

  PtmfHolder_2A<CorruptMiiData, void, PushButton&, u32> mOnButtonClickHandler; // 0x44
  ControlsManipulatorManager mManipulatorManager;                              // 0x58
  PushButton mPushButton;                                                      // 0x27c
  MessageWindowControl mMessageWindow;                                         // 0x4d0
};
static_assert(sizeof(CorruptMiiData) == 0x644);

} // namespace Pages
} // namespace UI
