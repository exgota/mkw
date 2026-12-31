#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/TabControl.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//! A row of buttons of which one is chosen, for example the tabs of the Mii selection.
class TabControl : public LayoutUIControl {
public:
  class OptionButton : public LayoutUIControl {
  public:
    OptionButton();                                       // 80638048
    ~OptionButton() override;                             // 8063813c
    void init() override;                                 // 80638370
    void update() override;                               // 8063851c
    NW4R_UT_RTTI_DECL(OptionButton);
    const char* getTypeName() const override;             // 80638038

    void load(s32 buttonId, const char* folderName, const char* ctrName, const char* variant,
              bool r8, bool inaccessible);                // 806381a4
    void setEnabledHudSlots(u32 localPlayerBitfield);     // 806386c8
    TabControl* getTabControl();                    // 806386d0
    //! Shows the button as chosen or not, without a transition.
    void setInitialState(bool isChosen);                  // 806387d0
    //! Shows the button as chosen or not.
    void setState(bool isChosen);                         // 80638830

  private:
    void handleSelect(u32 hudSlotId, u32 childId);        // 80638988
    void handleDeselect(u32 hudSlotId, u32 childId);      // 80638a7c
    void handleClick(u32 hudSlotId, u32 childId);         // 80638c64

    ControlManipulator mManipulator;                                    // 0x174
    PtmfHolder_2A<OptionButton, void, u32, u32> mOnSelectHandlerObj;    // 0x1f8
    PtmfHolder_2A<OptionButton, void, u32, u32> mOnDeselectHandlerObj;  // 0x20c
    PtmfHolder_2A<OptionButton, void, u32, u32> mOnClickHandlerObj;     // 0x220
    s32 mButtonId;                                                      // 0x234
    nw4r::lyt::Pane* mFuchiPattern;                                     // 0x238
    nw4r::lyt::Pane* mColorBase;                                        // 0x23c
  };

  //! Called with the player and the button.
  typedef PtmfHolderBase_3A<void, TabControl&, u32, u32> ClickHandler;

  TabControl();                              // 80637ad0
  ~TabControl() override;                    // 80637b2c
  void init() override;                      // 80637ec0
  void update() override;                    // 80637f94
  NW4R_UT_RTTI_DECL(TabControl);
  const char* getTypeName() const override;  // 80637ac4
  virtual void onLoad();                     // 80637d20
  virtual void vf40() {}                     // 80638e20

  void load(s32 buttonCount, s32 initialButtonId, const char* folderName, const char* ctrName,
            const char** variants, u32 localPlayerBitfield, bool r10, bool inaccessible); // 80637ba4
  void setOnClickHandler(const ClickHandler& handler); // 80637d24
  void setEnabledHudSlots(u32 localPlayerBitfield);    // 80637d2c
  void selectInitial(s32 buttonId);                    // 80637da8
  //! Chooses a button without calling the handler.
  void selectButtonSilently(s32 buttonId);             // 80637e48
  void selectButton(u32 hudSlotId, s32 buttonId);      // 80637f98

private:
  void showSelectedButton() {
    for (int i = 0; i < mButtonCount; i++) {
      mButtons[i].setInitialState(i == mSelectedButtonId);
    }
  }

  const ClickHandler* mOnClickHandler; // 0x174
  u32 mLocalPlayerBitfield;            // 0x178
  s32 mButtonCount;                    // 0x17c
  s32 mSelectedButtonId;               // 0x180
  u32 unk_0x184;                       // 0x184
  OptionButton* mButtons;              // 0x188
};
static_assert(sizeof(TabControl) == 0x18c);
static_assert(sizeof(TabControl::OptionButton) == 0x240);

} // namespace UI
