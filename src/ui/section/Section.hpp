#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/Section.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/layout/Layout.hpp>
#include <ui/Movie.hpp>
#include <ui/Page.hpp>
#include <ui/page/System/RecognizePad.hpp>
#include <ui/page/System/DpdPointer.hpp>
#include <ui/FriendList.hpp>

namespace UI {

class Section {
public:
    Section(); //80621d0c
    ~Section(); //80621d84
    void init(SectionId sectionId); //80621e00
    void enter(u32 openingFadeAnimIdx); //806220b0
    void exit(); //806221d8
    void updateSystemPages(); //806223a0
    void update(); //806224f8
    void draw(u32 curZIdx); //80622764
    void pause(); //80622ae0
    void resume(); //80622b4c
    void onTransition(); //80622c08
    void createMoviePlayer(); //80622c68
    void createFriendList(); //80622cb8
    void createAndInitPage(PageId pageId); //80622d08
    void createSystemPage(s32 idx); //80622d54
    void addPageLayer(PageId pageId); //80622da0 animDirection taken from Section directly
    Page* addPageLayerAnimatedReturnTopLayer(PageId pageId, s32 animDirection); //80622e00
    bool isPageTopLayer(const Page* page) const; //80622e6c, returns page == activePages[layerCount - 1] and returns new TopLayer
    Page* getTopLayerPage() const; //80622ea0 returns activePages[layerCount - 1]
    u32 isHomeMenuWorking() const; //80622ec8
    bool isDvdEnabled() const; //80622f88
    void scheduleDisconnection(); //80623054
    void updateLayers(); //80623068
    void addPageLayerAnimated(PageId pageId, s32 animDirection); //80623228
    void removeTopLayerPage(); //80623288
    void removePageLayers(s32 layerCount); //806232e8
    static Page* createPageById(PageId pageId); //80623390
    void createSectionPages(SectionId sectionId); //8062c3a4 idk why the gap in addresses
    void addInitialLayers(SectionId sectionId); //80630094 initial layers for this section
    static SceneId getSceneId(SectionId id); //80631588
    static const char* getArchiveName(SectionId sectionId); //80631734
    static bool hasBackModel(SectionId id); //80631a58
    static bool hasDriverModel(SectionId sectionId); //80631af8
    static const char* getSectionName(SectionId id); //80631c00 same
    static s32 func_80631c10(SectionId sectionId);
    static u32 getSoundId(SectionId sectionId); //80631c68 returns BG sound, intro fanfare etc...
    static u32 getGroupId(SectionId sectionId); //80631ef8 group as in brsar group
    static u32 func_80632080(SectionId sectionId);
    //for example used in 1P where the bg music goes from stream 0 and increases as you go through the pages
    static u32 getAudioStreamIdx(PageId pageId); //806321b4 

    enum {
        PAGE_COUNT = 0xD3,
        MAX_LAYER_COUNT = 10,
        SYSTEM_PAGE_COUNT = 2
    };

    static const f32 sNearZ; // 1001
    static const f32 sFarZ; // -1000
    static const f32 sWideWidth; // 832
    static const f32 sWidth; // 608
    static const f32 sHeight; // 456
    static const f32 sWideScaleX; // 608 / 832
    static const f32 sWideScaleY; // 832 / 608
    static const f32 sLocationAdjustScaleX;
    static const f32 sUnused_8c;

    SectionId getSectionId() const { return mSectionId; }
    Page* getPageAtLayer(s32 layer) const { return mActivePages[layer]; }
    s32 getTopLayer() const { return mLayerCount - 1; }
    void updatePointer(); // inlined
    bool isRaceInputDisabled() const { return !mIsPaused && unk_0x38C == true; }

    SectionId mSectionId;
    s32 mAnimDirection;
    Page* mPages[PAGE_COUNT]; //0x8 https://wiki.tockdom.com/wiki/List_of_Identifiers#PAGE_Identifiers
    Page* mActivePages[MAX_LAYER_COUNT]; //0x354 top layer is [layerCount - 1]
    s32 mLayerCount; //0x37C
    Pages::System* mSystemPages[SYSTEM_PAGE_COUNT]; //0x380 RecognizePad and DpdPointer
    bool mHidepointer;
    bool mPauseGame;
    bool mControllerDcPause;
    bool mIsPaused;
    bool unk_0x38C;
    bool unk_0x38D;
    bool mIsDisconnecting; //0x38e
    bool mIsInitializing; //0x38f
    nw4r::lyt::DrawInfo mDrawInfo; //0x390
    MEMAllocator* mLayoutAllocator; //0x3e4
    LayoutResourceAccessorList* mResourceAccessorList; //0x3E8
    PictureLayoutList* mPictureLayoutList; //0x3EC every time a picturelayout is created, the game checks if the brlyt isn't already loaded
    EGG::Vector2f mPointerTranslationBoxSize; //0x3f0
    EGG::Vector2f mPointerScale; //0x3f8
    MoviePlayer* mMoviePlayer; //0x400
    FriendList* mFriendList; //0x404

    template<class T>
    inline T* get() const {
        return static_cast<T*>(mPages[T::id]);
    }

    template<class T>
    inline T* get(PageId id) const {
        return static_cast<T*>(mPages[id]);
    }
    inline void set(Page* t, PageId id) { mPages[id] = t; }
};//Total Size 0x408
static_assert(sizeof(Section) == 0x408);

} // namespace UI
