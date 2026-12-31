#pragma once

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

namespace UI {

//! A mission's entry in the menu's mission table.
struct MissionEntry {
    s16 _0;
    s16 mMessageId; // 0x2
    u8 _4[0xa - 0x4];
};
static_assert(sizeof(MissionEntry) == 0xa);

//! The mission table is split into its levels.
static const s32 MISSION_LEVEL_COUNT = 8;
static const s32 LEVEL_MISSION_COUNT = 8;

class CtrlMenuMRLevelSelectLevel : public LayoutUIControl {
public:
    CtrlMenuMRLevelSelectLevel()
        : mOnLevelButtonClickHandler(this, &CtrlMenuMRLevelSelectLevel::onLevelButtonClick),
          mOnLevelButtonSelectHandler(this, &CtrlMenuMRLevelSelectLevel::onLevelButtonSelect) {}
    NW4R_UT_RTTI_DECL(CtrlMenuMRLevelSelectLevel); // 807e6d40
    ~CtrlMenuMRLevelSelectLevel() override {} // 8062a2ec vtable 808d32ac
    void initSelf() override; // 807e666c
    const char* getTypeName() const override; // 807e6408

    void load(u32 localPlayerBitfield, bool r8); // 807e6424
    void onLevelButtonClick(PushButton& button, u32 hudSlotId); // 807e693c
    void onLevelButtonSelect(PushButton& button, u32 hudSlotId); // 807e681c

    PushButton mLevelButtons[8]; // 0x174
    PtmfHolder_2A<CtrlMenuMRLevelSelectLevel, void, PushButton&, u32> mOnLevelButtonClickHandler; // 0x1414
    PtmfHolder_2A<CtrlMenuMRLevelSelectLevel, void, PushButton&, u32> mOnLevelButtonSelectHandler; // 0x1428
    s32 mCurrentLevelId; // 0x143c
    CtrlMenuMovieLayout mMovieLayout; // 0x1440
    const MissionEntry** mMissions; // 0x15cc
};
static_assert(sizeof(CtrlMenuMRLevelSelectLevel) == 0x15d0);

class CtrlMenuMRLevelSelectStage : public LayoutUIControl {
public:
    CtrlMenuMRLevelSelectStage() {}
    NW4R_UT_RTTI_DECL(CtrlMenuMRLevelSelectStage); // 807e6d34
    ~CtrlMenuMRLevelSelectStage() override {} // 8062a374 vtable 808d3270
    void initSelf() override; // 807e6c10
    void onUpdate() override; // 807e6d30
    const char* getTypeName() const override; // 807e6414

    void load(); // 807e699c
    void updateStageList(s32 level); // 807e6b24

    LayoutUIControl mStageNames[8]; // 0x174
    const MissionEntry** mMissions; // 0xd14
};
static_assert(sizeof(CtrlMenuMRLevelSelectStage) == 0xd18);

class CtrlMenuMRStageSelectLevelSub : public LayoutUIControl {
public:
    CtrlMenuMRStageSelectLevelSub() {} // 8062a77c
    NW4R_UT_RTTI_DECL(CtrlMenuMRStageSelectLevelSub); // 807e79dc
    ~CtrlMenuMRStageSelectLevelSub() override {} // 8062a7b8 vtable 808d33e0
    void initSelf() override; // 807e70e8
    void onUpdate() override; // 807e7144
    const char* getTypeName() const override; // 807e6d68
    virtual void setRelativePosition(const Element& parentPosition); // 807e7090

    f32 mSelectFrame; // 0x174 how far the icon has moved to its place, 0 to 300
    nw4r::lyt::Pane* mFadePane; // 0x178
    EGG::Vector3f mRelativePosition; // 0x17c relative to the parent
    bool mSelected; // 0x188
    bool mIsLeaving; // 0x189 the icon moves back
};
static_assert(sizeof(CtrlMenuMRStageSelectLevelSub) == 0x18c);

class CtrlMenuMRStageSelectLevel : public LayoutUIControl {
public:
    CtrlMenuMRStageSelectLevel() {}
    NW4R_UT_RTTI_DECL(CtrlMenuMRStageSelectLevel); // 807e79d0
    ~CtrlMenuMRStageSelectLevel() override {} // 8062a810 vtable 808d33a0
    void initSelf() override; // 807e6f70
    const char* getTypeName() const override; // 807e6d74

    void load(); // 807e6da4

    CtrlMenuMRStageSelectLevelSub mLevelIcons[8]; // 0x174
    const MissionEntry** mMissions; // 0xdd4
};
static_assert(sizeof(CtrlMenuMRStageSelectLevel) == 0xdd8);

class MRStageButton : public CtrlMenuMovieButton {
public:
    MRStageButton() {} // 8062a884
    NW4R_UT_RTTI_DECL(MRStageButton);
    ~MRStageButton() override {} // 8062a8e4 vtable 808d3328
    const char* getTypeName() const override; // 807e6d94
};
static_assert(sizeof(MRStageButton) == 0x26c);

class CtrlMenuMRStageSelectStage : public LayoutUIControl {
public:
    CtrlMenuMRStageSelectStage()
        : mOnStageButtonClickHandler(this, &CtrlMenuMRStageSelectStage::onStageButtonClick),
          mOnStageButtonSelectHandler(this, &CtrlMenuMRStageSelectStage::onStageButtonSelect) {}
    NW4R_UT_RTTI_DECL(CtrlMenuMRStageSelectStage); // 807e79b8
    ~CtrlMenuMRStageSelectStage() override {} // 8062a944 vtable 808d32e8
    void initSelf() override; // 807e75dc
    const char* getTypeName() const override; // 807e6d84

    void load(u32 localPlayerBitfield, bool r8); // 807e73a8
    void onStageButtonClick(PushButton& button, u32 hudSlotId); // 807e77b4
    void onStageButtonSelect(PushButton& button, u32 hudSlotId); // 807e780c

    MRStageButton mStageButtons[8]; // 0x174
    LayoutUIControl _14d4; // 0x14d4
    PtmfHolder_2A<CtrlMenuMRStageSelectStage, void, PushButton&, u32> mOnStageButtonClickHandler; // 0x1648
    PtmfHolder_2A<CtrlMenuMRStageSelectStage, void, PushButton&, u32> mOnStageButtonSelectHandler; // 0x165c
    const MissionEntry** mMissions; // 0x1670
};
static_assert(sizeof(CtrlMenuMRStageSelectStage) == 0x1674);

} // namespace UI
