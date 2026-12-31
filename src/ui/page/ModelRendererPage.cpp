// ModelRendererPage: page behind the menus that shows the 3D models of characters and vehicles. It remembers which model
// every local player wants and asks for the files.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct Page;
struct SaveRequester;
struct SectionParams;
struct SectionMgr;

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
}

struct ControlGroup {
    u8 data[0x14];
};

// Turns controller input into actions of a page. The first kind only knows the page itself.
struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void init(u32 playerFlags, bool isMultiplayer); // 0x10
    virtual void v14();
    virtual void v18();
    virtual void activate(u32 playerFlags, u32 playerFlags2, bool isMultiplayer); // 0x1c
    virtual void deactivate(bool isMultiplayer);
    virtual void reset(); // 0x24
    u32 mActivePlayerFlags; // 0x4
    u32 mPlayerFlags;       // 0x8
    bool mIsInaccessible;   // 0xc
    bool mIsMultiplayer;    // 0xd
}; // 0x10

// Base class of every menu page.
struct Page {
    virtual void dt();                            // 0x08
    virtual const char* getClassName();
    virtual s32 getNextPage();                    // 0x10
    virtual s32 isHomeMenuWorking();
    virtual bool isDvdEnabled();
    virtual void changeSectionBySceneChange(s32 section, s32 direction, f32 delay); // 0x1c
    virtual void changeSectionByReinit(s32 section, s32 direction, f32 delay);      // 0x20
    virtual Page* addPageLayer(s32 page, u32 direction);                           // 0x24
    virtual void onInit();
    virtual void onDispose();
    virtual void onActivate();                    // 0x30
    virtual void onDeactivate();
    virtual void beforeEntranceAnimations();
    virtual void afterEntranceAnimations();
    virtual void beforeExitAnimations();          // 0x40
    virtual void afterExitAnimations();
    virtual void beforeControlUpdate();
    virtual void afterControlUpdate();
    virtual void onUpdate();                      // 0x50
    virtual void onResume();
    virtual void onSectionChange();
    virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    s32 mPageId;          // 0x04
    s32 mState;           // 0x08
    bool mUpdateState;    // 0x0c
    u32 mAnimDirection;   // 0x10
    f32 mAnimationDelay;  // 0x14
    f32 mExitDelay;       // 0x18
    s32 mStateDuration;   // 0x1c
    s32 mDuration;        // 0x20
    ControlGroup mControlGroup; // 0x24
    void* mManipulatorManager;  // 0x38
    u32 mEntranceSoundId; // 0x3c
    u32 mExitSoundId;     // 0x40
}; // 0x44

enum SectionId {
    SECTION_NONE = -1,
};

struct Section {
    SectionId mId;        // 0x000
    u32 mAnimDirection;   // 0x004
    Page* mPages[0xd2];   // 0x008
    Page* mActivePages[11]; // 0x350
    u32 mLayerCount;      // 0x37c
    u8 pad380[8];
    bool mIsPointerHidden;  // 0x388
    bool mIsPaused;         // 0x389
    bool mIsPausedForPad;   // 0x38a: a controller is missing
    u8 pad38b[0x75];
    void* mMoviePlayer;   // 0x400
    void* mFriendList;    // 0x404
};

struct SectionPad {
    u8 data[0x5c];
};

struct SectionMgr {
    Section* curSection;  // 0x00
    s32 mBootSectionId;   // 0x04
    s32 unk08;
    s32 mNextSectionId;   // 0x0c
    s32 mPrevSectionId;   // 0x10
    u8 pad14[0x1c];
    s32 mFadeSceneAction; // 0x30: 1 restarts the scene after the fade, 2 changes it
    SectionPad mPads;     // 0x34
    SaveRequester* mSaveRequester; // 0x90
    void* mSystemMessages;         // 0x94
    SectionParams* mParams;        // 0x98
};

struct SaveRequester {
    u8 pad00[0xc];
    s32 mError;     // 0x0c
    u32 mErrorFlags; // 0x10
    bool mIsDisabled; // 0x14
    u8 pad15[0x37];
};

struct SectionParams {
    u8 pad000[0x3bc];
    s32 mCourseId;         // 0x3bc
    s32 unk3c0;
    s32 mGhostType;        // 0x3c4: which group of ghosts is open, 7 and up are the friends
    s32 mGhostCourseId;    // 0x3c8
    s32 mGhostLicenseId;   // 0x3cc
    u8 pad3d0[0xe8];
    s64 mLastGhostCheck;   // 0x4b8: when the page behind the main menu last looked for new ghosts
    u8 mGhostCheckResult[4]; // 0x4c0
    s32 mConnectionState;  // 0x4c4: 0 unknown, 1 set up, 2 no connection settings
};

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

// The page with this number, when the open section has one of the right class.
template <class T, const RuntimeTypeInfo* Info>
static inline T* derivedCast(Page* page) {
    const RuntimeTypeInfo* info = Info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(info)) {
        return (T*)page;
    }
    return 0;
}

template <class T, const RuntimeTypeInfo* Info>
static inline T* dynamicCast(Page* page) {
    if (page == 0) {
        return 0;
    }
    return derivedCast<T, Info>(page);
}

static inline Page* getAnyPage(Section* section, u32 pageId) {
    return section->mPages[pageId];
}

template <class T, const RuntimeTypeInfo* Info>
static inline T* getPage(u32 pageId) {
    return dynamicCast<T, Info>(getAnyPage(sInstance__Q22UI10SectionMgr->curSection, pageId));
}

extern "C" {
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, int);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void initControlGroup__Q22UI4PageFl(void*, s32);
void endState__Q22UI4PageFv(void*);
void endExitState__Q22UI4PageFv(void*);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, int);
}

#pragma use_simple_stdpnew on
inline void* operator new(unsigned long, void* address) { return address; }

struct ModelParams {
    s32 mCharacter;    // 0x0
    s32 mVehicle;      // 0x4
    bool mIsLoaded;    // 0x8
    bool mIsRequested; // 0x9
}; // 0xc

struct ModelPlace {
    ModelPlace() : mX(0.0f), mY(0.0f), mScale(1.0f) {}
    f32 mX, mY;
    f32 mScale;
}; // 0xc

struct ModelPlaces;
extern "C" void ModelRendererValuesHolder_init(ModelPlaces*); // ModelPlaces::init: fills in the numbers

// Where the models stand in their pictures, for both shapes of the television.
struct ModelPlaces {
    ModelPlace mPlaces[2][10][9][3];
    u8 mKinds[48]; // 0x1950: which of the ten lines a character uses
}; // 0x1980

struct ModelRendererPage : Page {
    u8 mManager[0x10];       // 0x044
    ModelParams mParams[4];  // 0x054
    u8 mModelCount;          // 0x084
    f32 unk88;
    u8 pad8c[4];
    bool mIsDisabled;        // 0x090
    ModelPlaces mPlaces;     // 0x094
};

struct ModelSlots {
    u8 pad00[0x14];
    struct {
        s32 mTeam;
        u8 pad04[0xc];
    } mSlots[4]; // 0x14
};

struct MenuModels {
    u8 pad00[0x18];
    ModelSlots* mSlots; // 0x18
    u8 pad1c[0xc];
    u8* mBackModel; // 0x28
};

struct NetPlayers {
    u8 pad00[0x21];
    u8 mAid; // 0x21
    u8 pad22[0x36];
}; // 0x58

struct NetManager {
    u8 pad0000[0x38];
    NetPlayers mPlayers[2]; // 0x38
    u8 pad00e8[0x2834];
    s32 mCurrent; // 0x291c
};

struct SystemManager {
    u8 pad00[0x58];
    u32 mAspectRatio; // 0x58
};

struct SelectPage : Page {
    u8 pad44[0x1b4];
    struct {
        s32 mTeam;
        u8 pad04[8];
    } mVotes[12]; // 0x1f8
    s32 getTeam(s32 player) const { return mVotes[player].mTeam; }
};

struct Combo {
    s32 mCharacter;
    s32 mVehicle;
    s32 unk8;
};

struct MenuParams {
    u8 pad000[0x12c];
    s32 mCharacters[4]; // 0x12c
    s32 mVehicles[4];   // 0x13c
    u8 pad14c[0xd4];
    Combo mCombos[2];   // 0x220
    const s32* getCharacters() const { return mCharacters; }
    const s32* getVehicles() const { return mVehicles; }
};

// The part of the page whose members set themselves up.
struct ModelPlacesMember {
    ModelPlacesMember() {}
    u8 pad00[0x94];
    ModelPlaces mPlaces;
};

extern "C" {
u8* getGameScene();
void setGroupIdAll__14HeapCollectionFl(void*, s32 group);
s32 getSceneId__Q22UI7SectionFQ22UI9SectionId(s32 section);
u8 GetLocalPlayerCount(); // number of local players in an online race
bool IsBattle(); // is it a battle
s32 getPlayerId__Q32UI5Pages14SELECTStageMgrFUcUc(SelectPage*, u8 aid, u8 localPlayer);
void MenuModelMgr_init(MenuModels*, u8 count, void (*onLoaded)(u8));
void fn_1_8E19C(MenuModels*, u8 slot);
void fn_1_8E1B4(MenuModels*, u8 slot, s32 character);
void fn_1_8E1CC(MenuModels*, u8 slot, s32 vehicle);
void MenuModelMgr_requestBackModel(MenuModels*, s32 kind);
void fn_1_8E1F0(MenuModels*, s32 slot, s32);
void fn_1_8E208(MenuModels*, s32 slot, s32);
void MenuModelMgr_toggleBackModel(MenuModels*, bool isVisible);
void* MenuModelMgr_getTexObj(MenuModels*, s32 slot);
extern MenuModels* sInstance__12MenuModelMgr;
extern NetManager* spInstance__Q23Net10NetManager;
extern SystemManager* sInstance__Q26System13SystemManager;
extern void* spInstance__Q26System15ResourceManager;
void createMenuHeaps__Q26System15ResourceManagerFUll(void*, u8 count, s32);
void clear__Q26System15ResourceManagerFv(void*);
void loadKartMenuModelAsync__Q26System15ResourceManagerFlQ26System11CharacterIdQ26System10BattleTeam(void*, u8 slot,
                                                                                                    s32 character, s32 team);
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages13ModelRenderer; // of ModelRenderer
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages14SELECTStageMgr; // of Select
extern void* lbl_1_data_7030[];

static inline ManipulatorManager* getManager(ModelRendererPage* self) {
    return (ManipulatorManager*)self->mManager;
}

static inline void resetParams(ModelParams* self) {
    self->mCharacter = 0;
    self->mVehicle = 4;
    self->mIsLoaded = false;
    self->mIsRequested = false;
}

static inline SectionId getCurrentSection() {
    return sInstance__Q22UI10SectionMgr->curSection->mId;
}

// The number of models in a section.
static inline u8 countModels(SectionId section) {
    switch (section) {
    case 0x3d:
    case 0x3e:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4d:
    case 0x4f:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
        return 1;
    case 0x4e:
    case 0x50:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x7f:
    case 0x80:
    case 0x81:
        return 2;
    case 0x4b:
    case 0x4c:
    case 0x54:
        return GetLocalPlayerCount();
    case 0x5a:
    case 0x82:
        break;
    }
    return 0;
}

// ModelRendererPage::ModelRendererPage
ModelRendererPage* __ct__Q32UI5Pages13ModelRendererFv(ModelRendererPage* self) {
    __ct__Q22UI4PageFv(self);
    setVtable(self, lbl_1_data_7030);
    __ct__Q22UI18ManipulatorManagerFv(self->mManager);
    self->mModelCount = 0;
    new (self) ModelPlacesMember;
    ModelRendererValuesHolder_init(&self->mPlaces);
    return self;
}

// ModelRendererPage::~ModelRendererPage
ModelRendererPage* ModelRenderer_destroy(ModelRendererPage* self, int type) {
    if (self) {
        __dt__Q22UI18ManipulatorManagerFv(self->mManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

void ModelRenderer_prepareParams(u8);

static inline void initControls(ModelRendererPage* self) {
    getManager(self)->init(0, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->mManager);
    initControlGroup__Q22UI4PageFl(self, 0);
}

// ModelRendererPage::onInit
void ModelRenderer_onInit(ModelRendererPage* self) {
    for (s32 i = 0; i < 4; i++) {
        resetParams(&self->mParams[i]);
    }
    self->unk88 = 0.0f;
    self->mIsDisabled = false;
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(getCurrentSection()) != 1 && getSceneId__Q22UI7SectionFQ22UI9SectionId(getCurrentSection()) != 4) {
        self->mIsDisabled = true;
        initControls(self);
        return;
    }
    if (sInstance__12MenuModelMgr) {
        self->mModelCount = countModels(getCurrentSection());
        setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);
        setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 3);
        switch (getCurrentSection()) {
        case 0x7f:
        case 0x80:
        case 0x81:
            createMenuHeaps__Q26System15ResourceManagerFUll(spInstance__Q26System15ResourceManager, self->mModelCount, 0);
            break;
        default:
            createMenuHeaps__Q26System15ResourceManagerFUll(spInstance__Q26System15ResourceManager, self->mModelCount, 1);
            break;
        }
        MenuModelMgr_init(sInstance__12MenuModelMgr, self->mModelCount, ModelRenderer_prepareParams);
        setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 0);
        setGroupIdAll__14HeapCollectionFl(getGameScene() + 0xc94, 6);
    } else {
        self->mIsDisabled = true;
    }
    initControls(self);
}

// ModelRendererPage::onDispose
void fn_1_E5150(ModelRendererPage* self) {
    if (!self->mIsDisabled) {
        clear__Q26System15ResourceManagerFv(spInstance__Q26System15ResourceManager);
    }
}

void fn_1_E532C(ModelRendererPage*, s32 slot, s32 character);
void loadKartModelsByCharacter__Q32UI5Pages13ModelRendererFUlQ22UI11CharacterId(ModelRendererPage*, s32 slot, s32 character);
void fn_1_E55A4(ModelRendererPage*, s32 slot, s32 vehicle);

static inline MenuParams* getMenuParams() {
    return (MenuParams*)sInstance__Q22UI10SectionMgr->mParams;
}

// ModelRendererPage::onActivate
void ModelRenderer_onActivate(ModelRendererPage* self) {
    switch (getCurrentSection()) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        for (u8 i = 0; i < GetLocalPlayerCount(); i++) {
            s32 character = getMenuParams()->getCharacters()[i];
            s32 vehicle = getMenuParams()->getVehicles()[i];
            if (IsBattle() && sInstance__12MenuModelMgr && sInstance__12MenuModelMgr->mSlots) {
                sInstance__12MenuModelMgr->mSlots->mSlots[i].mTeam =
                    System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mTeam;
            }
            fn_1_E532C(self, i, character);
            loadKartModelsByCharacter__Q32UI5Pages13ModelRendererFUlQ22UI11CharacterId(self, i, character);
            fn_1_E55A4(self, i, vehicle);
        }
        break;
    case 0x3d:
    case 0x3e:
        fn_1_E532C(self, 0, 0x19);
        break;
    }
}

// ModelRendererPage::beforeEntranceAnimations
void ModelRenderer_beforeEntranceAnimations(ModelRendererPage* self) {
    endState__Q22UI4PageFv(self);
}

// ModelRendererPage::beforeExitAnimations
void ModelRenderer_beforeExitAnimations(ModelRendererPage* self) {
    endExitState__Q22UI4PageFv(self);
}

// ModelRendererPage::beforeControlUpdate
void ModelRenderer_beforeControlUpdate(ModelRendererPage* self) {}

// ModelRendererPage::requestCharacter
void fn_1_E532C(ModelRendererPage* self, s32 slot, s32 character) {
    self->mParams[slot].mCharacter = character;
    if (!self->mIsDisabled) {
        fn_1_8E1B4(sInstance__12MenuModelMgr, slot, character);
    }
}

// ModelRendererPage::loadVehicles
void loadKartModelsByCharacter__Q32UI5Pages13ModelRendererFUlQ22UI11CharacterId(ModelRendererPage* self, s32 slot, s32 character) {
    if (self->mIsDisabled || self->mParams[slot].mIsRequested) {
        return;
    }
    self->mParams[slot].mIsRequested = true;
    self->mParams[slot].mIsLoaded = false;
    fn_1_8E19C(sInstance__12MenuModelMgr, slot);
    s32 team = 2;
    if (IsBattle()) {
        team = 0;
    }
    loadKartMenuModelAsync__Q26System15ResourceManagerFlQ26System11CharacterIdQ26System10BattleTeam(
        spInstance__Q26System15ResourceManager, slot, character, team);
}

// ModelRendererPage::loadOnlineVehicles
void fn_1_E5404(ModelRendererPage* self) {
    for (u8 i = 0; i < self->mModelCount; i++) {
        if (self->mIsDisabled || self->mParams[i].mIsRequested) {
            return;
        }
        self->mParams[i].mIsRequested = true;
        self->mParams[i].mIsLoaded = false;
        fn_1_8E19C(sInstance__12MenuModelMgr, i);
        s32 team = 2;
        if (IsBattle()) {
            SelectPage* page = getPage<SelectPage, &typeInfo__Q32UI5Pages14SELECTStageMgr>(0x90);
            NetManager* net = spInstance__Q23Net10NetManager;
            team = page->getTeam(getPlayerId__Q32UI5Pages14SELECTStageMgrFUcUc(page, net->mPlayers[net->mCurrent].mAid, i));
            sInstance__12MenuModelMgr->mSlots->mSlots[i].mTeam = team;
        }
        s32 character = getMenuParams()->mCombos[i].mCharacter;
        fn_1_E532C(self, i, character);
        loadKartMenuModelAsync__Q26System15ResourceManagerFlQ26System11CharacterIdQ26System10BattleTeam(
            spInstance__Q26System15ResourceManager, i, character, team);
    }
}

// ModelRendererPage::requestVehicle
void fn_1_E55A4(ModelRendererPage* self, s32 slot, s32 vehicle) {
    self->mParams[slot].mVehicle = vehicle;
    if (!self->mIsDisabled) {
        fn_1_8E1CC(sInstance__12MenuModelMgr, slot, vehicle);
    }
}

// ModelRendererPage::requestBackModel
void fn_1_E55D0(ModelRendererPage* self, s32 kind) {
    if (!self->mIsDisabled && self->mState >= 2) {
        MenuModelMgr_requestBackModel(sInstance__12MenuModelMgr, kind);
    }
}

void setModelVisibility__Q32UI5Pages13ModelRendererFUlbb(ModelRendererPage* self, s32 slot, s32 character, s32 vehicle) {
    if (!self->mIsDisabled) {
        fn_1_8E1F0(sInstance__12MenuModelMgr, slot, character);
        if (self->mParams[slot].mIsLoaded) {
            fn_1_8E208(sInstance__12MenuModelMgr, slot, vehicle);
        }
    }
}

// ModelRendererPage::setBackModelVisible
void fn_1_E567C(ModelRendererPage* self, bool isVisible) {
    if (!self->mIsDisabled) {
        MenuModelMgr_toggleBackModel(sInstance__12MenuModelMgr, isVisible);
    }
}

// ModelRendererPage::getModelTexture
void* fn_1_E5698(ModelRendererPage* self, s32 slot) {
    if (self->mIsDisabled) {
        return 0;
    }
    return MenuModelMgr_getTexObj(sInstance__12MenuModelMgr, slot);
}

// ModelRendererPage::getBackModelTexture
void* ModelRenderer_getBackgroundModelTexObj(ModelRendererPage* self) {
    if (self->mIsDisabled) {
        return 0;
    }
    return sInstance__12MenuModelMgr->mBackModel + 8;
}

// ModelRendererPage::getPlaceKind: which of the nine places a model takes
s32 ModelRenderer_getVariantType(s32 slot) {
    switch (getCurrentSection()) {
    case 0x3d:
    case 0x3e:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4d:
    case 0x4f:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
        switch (slot) {
        case 0:
            return 0;
        }
        break;
    case 0x4e:
    case 0x50:
    case 0x7f:
    case 0x80:
    case 0x81:
        switch (slot) {
        case 0:
            return 7;
        case 1:
            return 8;
        }
        break;
    case 0x4b:
    case 0x4c:
    case 0x54:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
        switch (GetLocalPlayerCount()) {
        case 1:
            switch (slot) {
            case 0:
                return 0;
            }
            break;
        case 2:
            switch (slot) {
            case 0:
                return 1;
            case 1:
                return 2;
            }
            break;
        case 3:
            switch (slot) {
            case 0:
                return 3;
            case 1:
                return 4;
            case 2:
                return 5;
            }
        case 4:
            switch (slot) {
            case 0:
                return 3;
            case 1:
                return 4;
            case 2:
                return 5;
            case 3:
                return 6;
            }
            break;
        }
        break;
    case 0x5a:
    case 0x82:
        break;
    }
    return -1;
}

// ModelRendererPage::onVehiclesLoaded
void ModelRenderer_prepareParams(u8 slot) {
    ModelRendererPage* page = getPage<ModelRendererPage, &typeInfo__Q32UI5Pages13ModelRenderer>(0x7f);
    page->mParams[slot].mIsLoaded = true;
    page->mParams[slot].mIsRequested = false;
}

// ModelRendererPage::countModels
u8 getModelCount__Q32UI5Pages13ModelRendererFQ22UI9SectionId(SectionId section) {
    return countModels(section);
}

// ModelParams::reset
void ModelRendererParams_reset(ModelParams* self) {
    resetParams(self);
}

// ModelPlaces::ModelPlaces
ModelPlaces* fn_1_E5A90(ModelPlaces* self) {
    new (self) ModelPlaces;
    ModelRendererValuesHolder_init(self);
    return self;
}

// ModelPlaces::get
ModelPlace* ModelValuesHolder_getValues(ModelPlaces* self, s32 character, s32 placeKind, s32 modelKind) {
    return &self->mPlaces[sInstance__Q26System13SystemManager->mAspectRatio][self->mKinds[character]][placeKind][modelKind];
}

const RuntimeTypeInfo* ModelRenderer_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages13ModelRenderer;
}

}

extern "C" {
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();

// ModelRendererPage
void* lbl_1_data_7030[] = {
    0, 0,
    (void*)ModelRenderer_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)ModelRenderer_onInit,
    (void*)fn_1_E5150,
    (void*)ModelRenderer_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)ModelRenderer_beforeEntranceAnimations,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)ModelRenderer_beforeExitAnimations,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)ModelRenderer_beforeControlUpdate,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)ModelRenderer_GetRuntimeTypeInfo,
};
}
