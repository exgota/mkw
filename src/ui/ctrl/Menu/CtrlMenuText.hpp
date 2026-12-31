#pragma once

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Menu/CtrlMenuText.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

class CtrlMenuBackButton : public PushButton {
public:
  CtrlMenuBackButton() {
    mBmgId = 0x7d1;
    mIsFading = false;
    mFade = 0.0f;
  }
  NW4R_UT_RTTI_DECL(CtrlMenuBackButton); // 807e9c04
  ~CtrlMenuBackButton() override {} // 805be7f4
  void initSelf() override; // 807e93b8
  void onUpdate() override; // 807e9270
  void setPositionAnim(Element& element, f32 frame) override; // 807e9410
  const char* getTypeName() const override; // 807e9214
  //! Takes the button away from every player and fades it out.
  void disable(); // 807e9610

  u32 mBmgId; // 0x254
  BOOL mIsFading; // 0x258
  f32 mFade; // 0x25c goes from 0 to 1
  nw4r::lyt::Pane* mPane; // 0x260
};
static_assert(sizeof(CtrlMenuBackButton) == 0x264);

//! Looks like a back button, for pages that handle the input themselves.
class CtrlMenuDummyBack : public LayoutUIControl {
public:
  NW4R_UT_RTTI_DECL(CtrlMenuDummyBack); // 807e9bf8
  ~CtrlMenuDummyBack() override {} // 80603890
  void onUpdate() override; // 807e9724
  const char* getTypeName() const override; // 807e9220
  void load(const char* folderName, const char* ctrName, const char* variant,
            u32 localPlayerBitfield); // 807e9620

  u32 mLocalPlayerBitfield; // 0x174
};
static_assert(sizeof(CtrlMenuDummyBack) == 0x178);

class CtrlMenuPageTitleText : public LayoutUIControl {
public:
  NW4R_UT_RTTI_DECL(CtrlMenuPageTitleText); // 807e9bec
  ~CtrlMenuPageTitleText() override {} // 805baf10
  void setPositionAnim(Element& element, f32 frame) override; // 807e9898
  const char* getTypeName() const override; // 807e9230
  //! Type 1 is the title of the options pages.
  void load(s32 type); // 807e947c
  void setMessage(s32 bmgId, const Text::Info* info = nullptr); // 807e987c
};
static_assert(sizeof(CtrlMenuPageTitleText) == 0x174);

class CtrlMenuInstructionText : public LayoutUIControl {
public:
  NW4R_UT_RTTI_DECL(CtrlMenuInstructionText); // 807e9be0
  ~CtrlMenuInstructionText() override {} // 805c00c0
  void setPositionAnim(Element& element, f32 frame) override; // 807e999c
  const char* getTypeName() const override; // 807e9240
  void load(); // 807e9904
  void setMessage(s32 bmgId, const Text::Info* info = nullptr); // 807e9a38
};
static_assert(sizeof(CtrlMenuInstructionText) == 0x174);

//! The band at the top of the menus.
class CtrlMenuObiTop : public LayoutUIControl {
public:
  NW4R_UT_RTTI_DECL(CtrlMenuObiTop); // 807e9bd4
  ~CtrlMenuObiTop() override {} // 807e9b7c
  void setPositionAnim(Element& element, f32 frame) override; // 807e9a68
  const char* getTypeName() const override; // 807e9250
};
static_assert(sizeof(CtrlMenuObiTop) == 0x174);

//! The band at the bottom of the menus.
class CtrlMenuObiBottom : public LayoutUIControl {
public:
  NW4R_UT_RTTI_DECL(CtrlMenuObiBottom); // 807e9b70
  ~CtrlMenuObiBottom() override {} // 807e9b18
  void setPositionAnim(Element& element, f32 frame) override; // 807e9ac0
  const char* getTypeName() const override; // 807e9260
};
static_assert(sizeof(CtrlMenuObiBottom) == 0x174);

} // namespace UI
