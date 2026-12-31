// Wipe page: the picture that covers a player's part of the screen while a kart is put back on the track.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <system/RaceConfig.hpp>

struct TypeInfo {
    TypeInfo(const TypeInfo* parentType) : parent(parentType) {}

    const TypeInfo* parent;

    bool isDerivedFrom(const TypeInfo* other) const {
        for (const TypeInfo* type = this; type != 0; type = type->parent) {
            if (type == other) {
                return true;
            }
        }
        return false;
    }
};

namespace Kart {

struct KartObject {
    s32 getOobWipeState() const;
};

struct KartObjectManager {
    KartObject* getObject(s32 player);

    static KartObjectManager* spInstance;
};

} // namespace Kart

namespace UI {

struct AnimationGroup {
    void playAnimationAtFrame(u32 animation, f32 frame);
    void playAnimationAtFrameAndDisable(u32 animation, f32 frame);

    u8 pad00[0x38];
    s32 currentAnimation; // 0x38
};

struct UIAnimator {
    AnimationGroup* getAnimationGroupById(u32 id);

    u8 pad00[0x10];
}; // 0x10

struct UIControl {
    void* vtable; // 0x00
    u8 pad04[0x94];
}; // 0x98

struct LayoutUIControl : UIControl {
    void setPaneVisibility(const char* pane, bool isVisible);

    UIAnimator animator; // 0x98
    u8 pada8[0xcc];
}; // 0x174

struct ControlLoader {
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* file, const char* variant, const char** animations);

    double align;
    u8 pad08[0x20];
}; // 0x28

struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void setGlobalHandlers(s32 arg0, s32 arg1);

    u8 pad04[0xc];
}; // 0x10

enum SectionId { SECTION_NONE = -1 };

struct Page {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void changeSectionBySceneChange(s32 section, s32 animation, f32 delay);
    virtual void v20();
    virtual void addPageLayer(s32 page, u32 flags);
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual const TypeInfo* getTypeInfo() const;

    void initControlGroup(s32 count);
    void addControl(s32 index, UIControl* control, u32 flags);
    void setManipulatorManager(ManipulatorManager* manager);
    void setTransitionSound(u32 entrance, u32 exit);
    void playSound(u32 sound, u32 player);
    void endState();
    void endExitState();
    void endStateAnimated(s32 direction, f32 delay);

    s32 pageId;     // 0x04
    s32 state;      // 0x08
    u8 pad0c[4];
    s32 direction;  // 0x10
    u8 pad14[8];
    s32 stateTimer; // 0x1c
    s32 totalTimer; // 0x20
    u8 pad24[0x20];
}; // 0x44

struct Section {
    s32 id; // 0x000
};

struct SectionMgr {
    Section* currentSection; // 0x00

    static SectionMgr* sInstance;
};

} // namespace UI

struct WipeControl : UI::LayoutUIControl {
    u32 hudSlot; // 0x174
}; // 0x178

struct WipePage : UI::Page {
    WipeControl wipes[4];                // 0x044
    UI::LayoutUIControl partitionLine;   // 0x624
    UI::ManipulatorManager inputManager; // 0x798
}; // 0x7a8

extern "C" {
extern const TypeInfo typeInfo__Q22UI15LayoutUIControl;
extern const TypeInfo typeInfo__Q22UI4Page;
extern TypeInfo lbl_1_bss_4848; // WipeControl
extern TypeInfo lbl_1_bss_484C; // WipePage

extern void* lbl_1_data_DB40[];
extern void* lbl_1_data_DBA4[];

int snprintf(char* buffer, u32 size, const char* format, ...);
void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
f32 fn_1_813FC(Kart::KartObject*); // position in the wipe animation
void playAnimationAtPercentAndDisable__Q22UI14AnimationGroupFUlf(UI::AnimationGroup*, u32 animation, f32 frame);

void afterControlUpdate__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void onActivate__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void onDispose__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void draw__Q22UI15LayoutUIControlFi();
void vf5C__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void init__Q22UI15LayoutUIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void update__Q22UI15LayoutUIControlFv();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
}

template <class T>
static inline UI::AnimationGroup* getAnimationGroup(T* self, u32 id) {
    return self->animator.getAnimationGroupById(id);
}

extern "C" {
extern const f32 lbl_1_rodata_A7D8[] = {0.0f}; // first frame of an animation

// WipeControl::getTypeName
const char* WipeControl_getTypeName() {
    return "WipeControl";
}

// WipeControl constructor
WipeControl* WipeControl_ct(WipeControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    self->vtable = lbl_1_data_DBA4;
    return self;
}

// WipeControl destructor
WipeControl* WipeControl_destroy(WipeControl* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WipeControl::load
void WipeControl_load(WipeControl* self, u32 hudSlot, u32 playerCount) {
    self->hudSlot = hudSlot;
    char variant[15];
    snprintf(variant, sizeof(variant), "Wipe%dP%dDiv", hudSlot + 1, playerCount);
    static const char group[] __attribute__((aligned(4))) = "Wipe";
    static const char nothing[] __attribute__((aligned(8))) = "Nothing";
    static const char normal[] __attribute__((aligned(4))) = "Normal";
    UI::ControlLoader loader(self);
    const char* animations[] = {group, nothing, normal, 0, 0};
    loader.load("game_image", "Wipe", variant, animations);
}

// WipeControl::initSelf
void WipeControl_initSelf(WipeControl* self) {
    getAnimationGroup(self, 0)->playAnimationAtFrameAndDisable(0, lbl_1_rodata_A7D8[0]);
}

// WipeControl::onUpdate
// The state is kept in two variables: with one, the compiler swaps two registers.
void WipeControl_calcSelf(WipeControl* self) {
    s32 state, fadeState;
    s32 player = System::RaceConfig::spInstance->getHudPlayerId(self->hudSlot);
    state = fadeState = Kart::KartObjectManager::spInstance->getObject(player)->getOobWipeState();
    if (state != -1) {
        f32 frame = fn_1_813FC(Kart::KartObjectManager::spInstance->getObject(player));
        if (fadeState == 0) {
            playAnimationAtPercentAndDisable__Q22UI14AnimationGroupFUlf(getAnimationGroup(self, 0), 1, frame);
        }
    } else if (getAnimationGroup(self, 0)->currentAnimation != 0) {
        getAnimationGroup(self, 0)->playAnimationAtFrame(0, lbl_1_rodata_A7D8[0]);
    }
}

// WipePage constructor
WipePage* __ct__Q32UI5Pages4WipeFv(WipePage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DB40;
    __construct_array(self->wipes, (void*)WipeControl_ct, (void*)WipeControl_destroy, sizeof(WipeControl), 4);
    __ct__Q22UI15LayoutUIControlFv(&self->partitionLine);
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    return self;
}

// WipePage destructor
WipePage* WipePage_destroy(WipePage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI15LayoutUIControlFv(&self->partitionLine, -1);
        __destroy_arr(self->wipes, (void*)WipeControl_destroy, sizeof(WipeControl), 4);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WipePage::onInit
void WipePage_onInit(WipePage* self) {
    self->inputManager.setGlobalHandlers(0, 0);
    self->setManipulatorManager(&self->inputManager);
    s32 playerCount = 1;
    switch (UI::SectionMgr::sInstance->currentSection->id) {
    case 0x1e: case 0x1f: case 0x20: case 0x24: case 0x28: case 0x2c: case 0x2d: case 0x2e:
    case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x68: case 0x6a:
    case 0x6b: case 0x6c: case 0x6e: case 0x6f: case 0x70: case 0x71: case 0x72: case 0x73:
        playerCount = 1;
        break;
    case 0x21: case 0x25: case 0x29: case 0x69: case 0x6d: case 0x74: case 0x75: case 0x76:
    case 0x77:
        playerCount = 2;
        break;
    case 0x22: case 0x26: case 0x2a:
        playerCount = 3;
        break;
    case 0x23: case 0x27: case 0x2b:
        playerCount = 4;
        break;
    case 0x44:
        switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode) {
        case 2:
            playerCount = 1;
            break;
        case 3:
            playerCount = 2;
            break;
        case 4:
            playerCount = 4;
            break;
        }
        break;
    }
    s32 divisions;
    switch (playerCount) {
    case 1:
        divisions = 1;
        break;
    case 2:
        divisions = 2;
        break;
    case 3:
    case 4:
        divisions = 4;
        break;
    }
    self->initControlGroup(playerCount + 1);
    for (s32 i = 0; i < playerCount; i++) {
        self->addControl(i, &self->wipes[i], 0);
        WipeControl_load(&self->wipes[i], i, divisions);
    }
    self->addControl(playerCount, &self->partitionLine, 0);
    {
        UI::ControlLoader loader(&self->partitionLine);
        loader.load("game_image", "partition_line", "partition_line", 0);
    }
    switch (playerCount) {
    case 1:
        self->partitionLine.setPaneVisibility("tate_line", false);
        self->partitionLine.setPaneVisibility("yoko_line", false);
        break;
    case 2:
        self->partitionLine.setPaneVisibility("tate_line", false);
        self->partitionLine.setPaneVisibility("yoko_line", true);
        break;
    case 3:
    case 4:
        self->partitionLine.setPaneVisibility("tate_line", true);
        self->partitionLine.setPaneVisibility("yoko_line", true);
        break;
    }
}

// WipePage::getTypeInfo
const void* WipePage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_484C;
}

// WipeControl::getTypeInfo
const void* WipeControl_getTypeInfo() {
    return &lbl_1_bss_4848;
}

void* lbl_1_data_DB40[] = {
    0, 0, (void*)WipePage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WipePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WipePage_GetRuntimeTypeInfo,
};

void* lbl_1_data_DBA4[] = {
    0, 0, (void*)WipeControl_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)WipeControl_initSelf, (void*)WipeControl_calcSelf,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)WipeControl_getTypeInfo, (void*)WipeControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
};

TypeInfo lbl_1_bss_4848(&typeInfo__Q22UI15LayoutUIControl);
TypeInfo lbl_1_bss_484C(&typeInfo__Q22UI4Page);
}
