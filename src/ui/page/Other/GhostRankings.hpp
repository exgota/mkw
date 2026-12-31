#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostRankings.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/RankingGraphControl.hpp>
#include <ui/ctrl/UpDown.hpp>

namespace UI {

namespace Pages {

class RankingGraph : public Page { //ID 0xA8, also 0xA9
public:

    static const PageId pageId = PAGE_COURSE_RANKING_GRAPH;
    RankingGraph(); //806153b4
    ~RankingGraph() override; //80615650 vtable 808bb034
    PageId getNextPage() const override; //0x10 80616700
    void onInit() override; //0x28 80615738
    void onDispose() override; //0x2c 80615bd8
    void onActivate() override; //0x30 80615c8c
    NW4R_UT_RTTI_DECL(RankingGraph);
    void onButtonClick(PushButton& button, u32 hudSlotId); //805c18a4
    void onButtonSelect(PushButton& button, u32 hudSlotId); //805c1ad0
    void onBackButtonPress(u32 hudSlotId); //805c1b24

    void onTAUpDownChange(UpDownControl* control, u32 hudSlotId, u32 optionId); //80615f4c
    void onTAUpDownClick(UpDownControl* control, u32 hudSlotId); //80615f68
    void onTATextChange(TextUpDownValueControl::TextControl* control, u32 hudSlotId); //80615fb4
    void onCompetitionUpDownChange(UpDownControl* control, u32 hudSlotId, u32 optionId); //80616038
    void onCompetitionTextChange(TextUpDownValueControl::TextControl* control, u32 hudSlotId); //80616054
    void onRankingTypeUpDownChange(UpDownControl* control, u32 hudSlotId, u32 optionId); //80616180
    void onRankingTypeTextChange(TextUpDownValueControl::TextControl* control, u32 hudSlotId); //806162a4
    void onBackButtonClick(u32 hudSlotId); //806162b4
    void onBackPress(u32 hudSlotId); //80616300
    void setInstruction(s32 bmgId, const Text::Info* info); //80616320
    //! Opens the page of a ghost. miiIndex is the Mii of its owner on this page, or -1.
    void openGhost(s32 ghostType, s32 licenseId, s32 miiIndex, f32 delay); //80616328
    //! Opens the page with the ten best players.
    void openDetail(f32 delay); //80616458
    RankingArea getArea() const { return mArea; }

    PtmfHolder_3A<RankingGraph, void, UpDownControl&, u32, u32> mOnTAUpDownChangeHandler; //0x44 80615f4c
    PtmfHolder_2A<RankingGraph, void, UpDownControl&, u32> mOnTAUpDownClickHandler; //0x58 80615f68
    PtmfHolder_2A<RankingGraph, void, TextUpDownValueControl::TextControl&, u32> mOnTATextChangeHandler; //0x6c 80615fb4
    PtmfHolder_3A<RankingGraph, void, UpDownControl&, u32, u32> mOnCompetitionUpDownChangeHandler; //0x80 80616038
    PtmfHolder_2A<RankingGraph, void, TextUpDownValueControl::TextControl&, u32> mOnCompetitionTextChangeHandler; //0x94 80616054

    PtmfHolder_3A<RankingGraph, void, UpDownControl&, u32, u32> mOnRankingTypeUpDownChangeHandler; //0xa8 80616180
    PtmfHolder_2A<RankingGraph, void, TextUpDownValueControl::TextControl&, u32> mOnRankingTypeTextChangeHandler; //0xbc 806162a4

    PtmfHolder_2A<RankingGraph, void, PushButton&, u32> mOnBackButtonClickHandler; //0xd0 806162b4
    PtmfHolder_1A<RankingGraph, void, u32> mOnBackPressHandler;  //0xe4 80616300
    ControlsManipulatorManager mControlsManipulatorManager; //0xf8
    UpDownControl mTAOrCompetitionArrows; //0x31c
    TextUpDownValueControl mCourseText; //0x8e4
    UpDownControl mRankingTypeArrows; //0xd58
    TextUpDownValueControl mRankingTypeText; //0x1320
    RankingGraphControl* mGraph; //0x1794
    CtrlMenuBackButton mBackButton; //0x1798
    CtrlMenuInstructionText mBottomText; //0x19fc
    PageId mNextPage; //0x1b70
    RankingArea mArea; //0x1b74
    s32 mCourseId; //0x1b78 or the competition
    CourseId mTAupDownCourseIds[32]; //0x1b7c
    u32 mUpDownCompetitionIds[10]; ///0x1bfc
    bool mIsListOutdated; //0x1c24
    bool mHasSomebodyEntered; //0x1c25 the first Mii has its own sound
};
static_assert(sizeof(RankingGraph) == 0x1c28);

}//namespace Pages

} // namespace UI
