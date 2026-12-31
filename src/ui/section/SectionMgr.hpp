#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/SectionMgr.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionPad.hpp>
#include <ui/section/RKSYSRequester.hpp>
#include <ui/section/SystemBMGHolder.hpp>
#include <ui/section/SectionParams.hpp>

namespace UI {

class Page;

class SectionMgr {
public:
    //! What happens to the scene. A new scene is needed if the next section belongs to another one.
    enum SceneAction {
        SCENE_ACTION_NONE,
        SCENE_ACTION_REINIT,
        SCENE_ACTION_CHANGE,
        SCENE_ACTION_REINITIALIZING,
        SCENE_ACTION_CHANGING,
        SCENE_ACTION_CHANGE_AFTER_REINIT
    };

    enum StatusFlag {
        STATUS_HOME_MENU_FORBIDDEN = 0x1,
        STATUS_SAVE_ERROR = 0x2,
        STATUS_4 = 0x4 //the HOME menu does not choose the next section
    };

    static SectionMgr* sInstance; //809c1e38
    static SectionMgr* createInstance(); //80634c90
    static void destroyInstance(); //80634cc8

    static Pages::System* createSystemPages(s32 idx, SectionId id); //80634a64
    static int getSectionPriority(SectionId id); //80634b80
    SectionMgr(); //80634d40
    ~SectionMgr(); //80634dc4
    void init(); //80634e44
    SceneId getBootSectionSceneId(); //80634fa0
    void loadSection(); //80634fbc
    void enterSection(); //80635080
    void exitSection(); //8063519c
    void raceUpdate(); //806354c0, if current Scene = RaceScene
    void update(); //8063550c
    void menuUpdate();  //8063583c if current Scene = MenuScene
    void calcSpectating(); //80635890 while GameScene::isSpectating
    void pause(); //80635a2c for example on Home Menu
    void resume(); //80635a34 for example when Home Menu ends    
    void setNextSection(SectionId id, u32 animDirection);  //80635a3c only if new priority > old priority
    void requestSceneChange(s32 delay, u32 fadeOutColor); //80635ac8
    void requestSceneReinit(s32 delay, u32 fadeOutColor); //80635b2c
    void handleHomeAction(); //80635b70 the player chose to reset the game in the HOME menu
    void requestGoToWiiMenu(); //80635c0c SetNextSection with "ReturnToMenu" section
    void requestPowerOff(); //80635c74  SetNextSection with "PowerOff" section
    const char* getNextSectionArchiveName(); //80635cdc
    bool nextSectionHasBackModel(); //80635ce4
    bool nextSectionHasDriverModel(); //80635cec
    void updateStatusBitfield(); //80635cf4 inlined in update
    void updateDVDStatus(bool forceResume); //80635e08 inlined, forceResume regardless of Pages' isDvdEnabled

    SectionId getSectionId() const { return mCurSection->mSectionId; }
    static SectionParams* getSectionParams() { return sInstance->mSectionParams; }

    Section* mCurSection; 
    SectionId mBootSectionId; //0x4 usually set by SavedGhostHandler::Init, for example Creating new save/Corrupted save etc...
    SectionId mUnknownSectionId;
    SectionId mNextSectionId; //0xc
    SectionId mPrevSectionId;
    u32 mOpeningFadeAnimIdx;
    u32 mFadeAnimIdx; //0x18
    s32 mFadeDelay; //0x1c
    bool mFirstLoad; //0x20
    u8 unk_0x21[3];

    u32 mStatusBitfield; //0x24 flags of StatusFlag
    u32 mFadeOutColor; //0x28 RGBA
    s32 mTransitionFrame; //0x2c -1 while the scene does not change
    s32 mFadeSceneAction; //0x30 one of SceneAction
    SectionPad pad; //0x34
    RKSYSRequester* mRksysRequester; //0x90
    SystemBMGHolder* mSystemBMG; //0x94
    SectionParams* mSectionParams;

}; //Total Size 0x9C
static_assert(sizeof(SectionMgr) == 0x9c);

} // namespace UI
