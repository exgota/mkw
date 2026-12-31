#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/Menu.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/ModelControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>
#include <ui/page/Other/Message.hpp>

namespace UI {

//_sinit_ at 80838b18
namespace Pages {

class Menu : public Page {
public:
    Menu(u32 externControlCount, u32 internControlCount, u32 titleBmg, u32 controlSources)
        : mExternControlCount(externControlCount), mCurMovieCount(0),
          mInternControlCount(internControlCount), mHasBackButton(true), mExtraControlype(0),
          mTitleBmg(titleBmg), mNextPageId(PAGE_NONE), mPrevPageId(PAGE_NONE),
          mNextSection(SECTION_NONE), mControlSources(controlSources),
          mOnMessageBoxClickHandler(this, &Menu::changeToPrevSection),
          mOnMoviePrepared(this, &Menu::onMoviesActivate), mMovieStartFrame(-1),
          mExtraControlNumber(0), mIsLocked(false) {}
    ~Menu() override {} //80625d30 vtable 808d8d78
    PageId getNextPage() const override; //0x10 80838a70
    Page* addPageLayer(PageId id, u32 r5) override; //0x24 80837d1c
    void onInit() override; //0x28 80836b9c
    void onActivate() override; //0x30 80837170
    void beforeEntranceAnimations() override; //0x38 808389d4
    void beforeExitAnimations() override; //0x40 80838a78
    void onResume() override; //0x54 80837d44
    NW4R_UT_RTTI_DECL(Menu);
    virtual void onExternalButtonSelect(PushButton& button, u32 hudSlotId); //0x64 808375ec
    virtual int getActivePlayerBitfield() const = 0; //0x68
    virtual int getPlayerBitfield() const = 0; //0x6C;
    virtual ManipulatorManager& getManipulatorManager() = 0; //0x70
    virtual void selectExternObject(u32 externObjectIndex); //0x74 call with -100 to default to back button 808375f0
    virtual void selectButton(PushButton& button); //0x78 8083752c
    virtual void onStartPress(u32 hudSlotId) { handleStartPress(hudSlotId); } //0x7C just a blr 80625d9c
    virtual void onControlsInitialized(); //0x80 808372e8
    virtual UIControl* createExternalControl(u32 externControlId); //0x84 80837164
    virtual UIControl* createControl(u32 controlId) = 0; //0x88
    virtual void setButtonHandlers(PushButton& button); //0x8C 8083716C
    virtual Text::Info& getTextInfo(); //0x90 808372e0
    virtual void onMoviesActivate(u32 r4); //0x94 808387f8

    void changeSectionById(SectionId id, PushButton& button); //80837e40
    void changeSectionWithDelayById(SectionId id, f32 delay); //80837c5c
    void forceChangeSectionWithDelayById(SectionId id, f32 delay); //80837f04, ignores isLocked
    void forceChangeSectionById(SectionId id, PushButton& button); //80837f20 ignores isLocked
    void loadPrevPageWithDelayById(PageId id, f32 delay); //80837830
    void loadPrevPageById(PageId id, PushButton& button); //80837934 sets id as prev page
    void loadNextPageById(PageId id, PushButton& button); //80837720 gets delay from PushButton
    void loadNextPageWithDelayById(PageId id, f32 delay); //8083761c
    void loadPrevPage(PushButton& button); //80837b4c gets delay from PushButton
    void loadPrevPageWithDelay(f32 delay); //80837a44
    void handleStartPress(u32 hudSlotId); //80838b14
    void loadMessageBoxPageWithDelay(u32 bmgId, const Text::Info* text, u32 hudSlotId, f32 delay); //80837f80
    void loadMessageBoxPage(u32 bmgId, const Text::Info* text, u32 hudSlotId, PushButton& button); //8083813c
    void loadMessageBoxTransparentPage(u32 bmgId, const Text::Info* text = nullptr); //808386a0
    void loadMessageBoxTransparentPageThenChangeSectionWithDelay(u32 bmgId, const Text::Info* text, SectionId id, f32 delay); //80838300
    void loadMessageBoxTransparentPageThenChangeSection(u32 bmgId, const Text::Info* text, SectionId id, f32 delay); //808384cc
    void changeToPrevSection(Pages::Click* clickPage); //808387ac
    bool isMultiplayer(); //808388b4
    void loadMovies(char** thpNames, bool isVisible); //80838884
    void unloadMovies(); //808388a0
    bool areAllPlayersActive(); //808388f0 checks buttoninfo enabled for all local players

    //! Frames since the movie started, or -1 without one
    s32 getMovieDuration() const {
        return mMovieStartFrame == -1 ? -1 : mDuration - mMovieStartFrame;
    }

    MiiGroup* mPlayerMiis; //from SectionParams //0x44
    PushButton** mExternControls; //0x48 array to the PushButtons

    u32 mExternControlCount; //0x4c
    PushButton* mCurSelect; //0x50
    CtrlMenuBackButton mBackButton; //0x54
    CtrlMenuPageTitleText* mTitleText; //0x2B8
    CtrlMenuInstructionText* mBottomText; //0x2bc
    CtrlMenuMovieHandler* mMovies[20]; //0x2C0
    u32 mCurMovieCount; //0x310
    Text::Info mText; //0x314
    u32 mInternControlCount; //3D8
    bool mHasBackButton; //0x3DC, calls 0x68 and 0x8C virtual
    u8 mExtraControlype; //affects controlCount
    u8 unk_0x3DE[0x3E0 - 0x3dE];
    NoteModelControl* mModelPosition; //0x3e0 array [extraControlNumber] elements
    u32 mTitleBmg; //0x3e4
    PageId mNextPageId;//0x3e8
    PageId mPrevPageId;//0x3ec
    SectionId mPrevSection; //0x3f0
    SectionId mNextSection; //0x3f4
    u32 mControlSources; //80836cc8 3f8
    PtmfHolder_1A<Menu, void, Pages::Click*> mOnMessageBoxClickHandler; //0x3fc
    PtmfHolder_1A<Menu, void, u32> mOnMoviePrepared; //0x410
    s32 mMovieStartFrame; //0x424, -1 before the movie starts
    u32 mExtraControlNumber; //depends on the amount of local players and the page
    bool mIsLocked; //0x42c
    u8 unk_0x42D[0x430 - 0x42D];
}; //total size 0x430
static_assert(sizeof(Menu) == 0x430);

}//namespace Pages

} // namespace UI
