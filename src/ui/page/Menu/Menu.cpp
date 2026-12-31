#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct ManipulatorManager {
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x08
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void init(s32 activePlayers, s32 players, bool isMultiplayer); // 0x1c

    s32 activePlayerBitfield; // 0x04
    s32 playerBitfield;       // 0x08
    u8 unk0c;
    u8 isMultiplayer;         // 0x0d
    u8 pad0e[2];
}; // 0x10

struct ControlsManipulatorManager : ManipulatorManager {
    struct Player {
        bool isInactive;
        u8 pad01[0x5b];
    }; // 0x5c
    u8 pad10[0x94];
    Player players[5]; // 0xa4
};

struct UIControl {
    void* vtbl;    // 0x00
    u8 pad04[0x78];
    f32 zIdx;      // 0x7c
    u8 isHidden;   // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    u8 pad98[0x174 - 0x98];
}; // 0x174

struct PushButton : LayoutUIControl {
    u8 pad174[0x240 - 0x174];
    s32 buttonId; // 0x240
    u8 pad244[0x264 - 0x244];
}; // 0x264

struct ModelControl {
    u8 pad[0x180];
};

struct AnimatedControl {
    virtual void v08();
    virtual void animate(s32 group, s32 delay); // 0x0c
};

struct Page {
    virtual void v08(); virtual void v0c();
    virtual s32 getReplacement(); // 0x10
    virtual void v14(); virtual void v18();
    virtual void changeSection(s32 id, s32 direction, f32 delay); // 0x1c
    virtual void v20();
    virtual void addPageLayer(s32 id, s32 direction); // 0x24
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    s32 pageId;   // 0x04
    s32 state;    // 0x08
    s32 unk0c;    // 0x0c
    s32 direction; // 0x10
    u8 pad14[0xc];
    s32 unk20;    // 0x20
    u8 pad24[0x20];
}; // 0x44

struct MenuPage : Page {
    virtual void selectButton(PushButton* button, s32 player); // 0x64
    virtual s32 getActivePlayerBitfield();                     // 0x68
    virtual s32 getPlayerBitfield();                           // 0x6c
    virtual ManipulatorManager* getManipulatorManager();       // 0x70
    virtual void selectButtonById(s32 id);                     // 0x74
    virtual void setSelection(PushButton* button);             // 0x78
    virtual void v7c();
    virtual void reset();                                      // 0x80
    virtual PushButton* createExternalControl(s32 id);         // 0x84
    virtual void createControl(s32 id);                        // 0x88
    virtual void setButtonHandlers(PushButton* button);        // 0x8c
    virtual void* getTitleInfo();                              // 0x90

    s32 unk44;
    PushButton** externControls;   // 0x48
    s32 externControlCount;        // 0x4c
    PushButton* curSelection;      // 0x50
    PushButton backButton;         // 0x54
    LayoutUIControl* titleText;    // 0x2b8
    LayoutUIControl* bottomText;   // 0x2bc
    AnimatedControl* animatedControls[20]; // 0x2c0
    s32 animatedControlCount;      // 0x310
    u8 titleInfo[0xc4];            // 0x314
    s32 internControlCount;        // 0x3d8
    bool hasBackButton;            // 0x3dc
    u8 extraControlType;           // 0x3dd
    u8 pad3de[2];
    ModelControl* models;          // 0x3e0
    u32 titleMessageId;            // 0x3e4
    s32 nextPageId;                // 0x3e8
    s32 prevPageId;                // 0x3ec
    s32 confirmedSection;          // 0x3f0
    s32 pendingSection;            // 0x3f4
    s32 controlSources;            // 0x3f8
    u8 confirmHandler[0x14];       // 0x3fc
    u8 movieHandler[0x14];         // 0x410
    s32 unk424;                    // 0x424
    s32 modelCount;                // 0x428
    bool isLeaving;                // 0x42c
};

struct MessageBoxPage : Page {
    virtual void reset();                             // 0x64
    virtual void setTitle(u32 messageId, void* info); // 0x68

    u8 pad44[0x144];
    void* handler;            // 0x188
    u8 pad18c[0x14];
    s32 activePlayerBitfield; // 0x1a0
    u8 pad1a4[0x460];
    s32 nextPageId;           // 0x604
};

struct StartRacePage {
    u8 pad00[0x6c4];
    bool isConfirmed; // 0x6c4
};

struct Section {
    s32 id; // 0x00
    u8 pad04[4];
    Page* pages[0xfe];  // 0x08
    void* movieManager; // 0x400
};

struct SectionParams {
    u8 pad00[0x14c];
    s32 lastCourse; // 0x14c
    s32 lastStage;  // 0x150
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x94];
    SectionParams* params; // 0x98
};

namespace UI {
template <class R, class A> class PtmfHolderBase_1A;
class MoviePlayer {
public:
    void prepare(const char** thpPaths, unsigned long thpCount, PtmfHolderBase_1A<void, unsigned long>* onMoviePrepared, bool r7);
};
}

extern "C" {
extern RuntimeTypeInfo typeInfo__Q22UI26ControlsManipulatorManager; // ControlsManipulatorManager
extern RuntimeTypeInfo typeInfo__Q32UI5Pages21MessageBoxTransparent; // transparent message box page
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10MessageBox; // message box page
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu(&typeInfo__Q22UI4Page);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern u8 __vt__Q22UI23CtrlMenuInstructionText[];
extern u8 __vt__Q22UI21CtrlMenuPageTitleText[];

u8 GetLocalPlayerCount();
u8 getModelCount__Q32UI5Pages13ModelRendererFQ22UI9SectionId(s32);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void* __construct_new_array(void*, void*, void*, u32, s32);
void __ct__Q22UI15LayoutUIControlFv(void*);
void load__Q22UI21CtrlMenuPageTitleTextFl(void*, s32);
void setMessage__Q22UI21CtrlMenuPageTitleTextFlPCQ32UI4Text4Info(void*, u32, void*);
void load__Q22UI23CtrlMenuInstructionTextFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
void setPlayerBitfield__Q22UI10PushButtonFUl(void*, s32);
void selectInitial__Q22UI10PushButtonFUl(void*, s32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
s32 isSelected__Q22UI10PushButtonCFv(void*);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void __ct__Q22UI16NoteModelControlFv(void*);
void __dt__Q22UI16NoteModelControlFv(void*, s32);
void load__Q22UI16NoteModelControlFPCcUc(void*, const char*, s32);
void setAnimationType__Q22UI16NoteModelControlFQ22UI6PageId(ModelControl*, s32);
void close__Q22UI11MoviePlayerFv(void*);
s32 isMenuScene(s32);
StartRacePage* getPageById__Q32UI5Pages9StartRaceFQ22UI6PageId(s32);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void __dt__Q32UI5Pages4MenuFv();
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void onDispose__Q22UI4PageFv();
void onActivate__Q32UI5Pages4MenuFv(MenuPage* self);
void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void GetRuntimeTypeInfo__Q32UI5Pages4MenuCFv();
void selectExternObject__Q32UI5Pages4MenuFUl(MenuPage* self, s32 id);
void onStartPress__Q32UI5Pages4MenuFUl();
void* addPageLayer__Q22UI4PageFQ22UI6PageIdUl(Page*, s32, u32);
void setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(SectionMgr*, s32, u32);
void requestSceneChange__Q22UI10SectionMgrFlUl(SectionMgr*, s32, u32);
}

struct CtrlMenuPageTitleText : LayoutUIControl {
    CtrlMenuPageTitleText() {
        __ct__Q22UI15LayoutUIControlFv(this);
        vtbl = __vt__Q22UI21CtrlMenuPageTitleText;
    }
};

struct CtrlMenuInstructionText : LayoutUIControl {
    CtrlMenuInstructionText() {
        __ct__Q22UI15LayoutUIControlFv(this);
        vtbl = __vt__Q22UI23CtrlMenuInstructionText;
    }
};

template <class To, const RuntimeTypeInfo* Type, class From>
static inline To* dynamicCast(From* object) {
    if (object == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = Type;
    if (object && object->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return (To*)object;
    }
    return 0;
}

static inline ControlsManipulatorManager* derivedManager(ManipulatorManager* object) {
    const RuntimeTypeInfo* type = &typeInfo__Q22UI26ControlsManipulatorManager;
    if (object && object->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return (ControlsManipulatorManager*)object;
    }
    return 0;
}

static inline ControlsManipulatorManager* controlsManager(ManipulatorManager* object) {
    if (object == 0) {
        return 0;
    }
    return derivedManager(object);
}

template <class To, const RuntimeTypeInfo* Type>
static inline To* getPage(s32 id) {
    return dynamicCast<To, Type>(sInstance__Q22UI10SectionMgr->curSection->pages[id]);
}

template <class To, const RuntimeTypeInfo* Type>
static inline To* getPage2(s32 id) {
    return dynamicCast<To, Type>(sInstance__Q22UI10SectionMgr->curSection->pages[id]);
}

static inline void replaceWithButton(MenuPage* self, s32 id, f32 delay) {
    self->nextPageId = id;
    MenuPage* next = getPage2<MenuPage, &typeInfo__Q32UI5Pages4Menu>(id);
    if (next != 0) {
        next->prevPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        self->isLeaving = true;
    }
}

#define IS_WIFI_SECTION(id) (((id) >= 0x7f && 0x81 >= (id)) || (id) == 0x50 || (id) == 0x4e)

extern "C" {

void onInit__Q32UI5Pages4MenuFv(MenuPage* self) {
    bool isMultiplayer = GetLocalPlayerCount() >= 2;
    self->getManipulatorManager()->init(self->getActivePlayerBitfield(), self->getPlayerBitfield(), isMultiplayer);

    self->modelCount = 0;
    if (self->extraControlType != 0) {
        self->modelCount += getModelCount__Q32UI5Pages13ModelRendererFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->id);
    } else {
        s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
        if (IS_WIFI_SECTION(section)) {
            if (self->pageId >= 0x6b && 0x6d >= self->pageId) {
                self->modelCount += 1;
            }
        }
    }

    s32 totalControls = 0;
    switch (self->controlSources) {
    case 0:
    case 1: {
        totalControls = self->internControlCount + 1 + self->modelCount;
        initControlGroup__Q22UI4PageFl(self, totalControls);
        for (s32 i = 0; i < self->internControlCount; i++) {
            self->createControl(i);
        }
        self->titleText = new CtrlMenuPageTitleText();
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->internControlCount, self->titleText, 0);
        load__Q22UI21CtrlMenuPageTitleTextFl(self->titleText, 0);
        setMessage__Q22UI21CtrlMenuPageTitleTextFlPCQ32UI4Text4Info(self->titleText, 0, 0);
        self->reset();
        break;
    }
    case 2: {
        s32 baseCount = self->externControlCount + self->internControlCount;
        totalControls = self->modelCount + (baseCount + self->hasBackButton + 2);
        initControlGroup__Q22UI4PageFl(self, totalControls);
        self->titleText = new CtrlMenuPageTitleText();
        s32 titleBase = self->externControlCount + self->internControlCount;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, titleBase + self->hasBackButton, self->titleText, 0);
        load__Q22UI21CtrlMenuPageTitleTextFl(self->titleText, 0);
        self->titleText->zIdx = -1.0f;

        self->bottomText = new CtrlMenuInstructionText();
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->externControlCount + self->internControlCount + self->hasBackButton + 1, self->bottomText, 0);
        load__Q22UI23CtrlMenuInstructionTextFv(self->bottomText);
        self->bottomText->isHidden = 1;
        self->bottomText->zIdx = -11.0f;

        self->externControls = (PushButton**)::operator new[](self->externControlCount * 4);
        for (s32 i = 0; i < self->externControlCount; i++) {
            self->externControls[i] = self->createExternalControl(i);
            self->externControls[i]->buttonId = i;
            self->setButtonHandlers(self->externControls[i]);
        }
        if (self->hasBackButton) {
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->externControlCount + self->internControlCount, &self->backButton, 0);
            load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->backButton, "button", "Back", "ButtonBack", self->getActivePlayerBitfield(), 1, 1);
            self->backButton.buttonId = -100;
            self->backButton.zIdx = 400.0f;
            self->setButtonHandlers(&self->backButton);
        }
        self->reset();
        for (s32 i = 0; i < self->internControlCount; i++) {
            self->createControl(i);
        }
        ManipulatorManager* manager = controlsManager(self->getManipulatorManager());
        setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(manager, 2);
        break;
    }
    }

    if (self->modelCount > 0) {
        s32 count = self->modelCount;
        void* memory = ::operator new[](count * sizeof(ModelControl) + 0x10);
        self->models = (ModelControl*)__construct_new_array(memory, (void*)__ct__Q22UI16NoteModelControlFv, (void*)__dt__Q22UI16NoteModelControlFv, sizeof(ModelControl), count);
        for (s32 i = 0; i < self->modelCount; i++) {
            s32 player = i;
            s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
            if (IS_WIFI_SECTION(section)) {
                if (self->pageId >= 0x6b && 0x6d >= self->pageId) {
                    if (i == self->modelCount - 1) {
                        player = 1;
                    }
                }
            }
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, i + (totalControls - self->modelCount), &self->models[i], 0);
            load__Q22UI16NoteModelControlFPCcUc(&self->models[i], "PadEasyModel", player);
        }
    }
}

s32 createExternalControl__Q32UI5Pages4MenuFUl() {
    return 0;
}

void setButtonHandlers__Q32UI5Pages4MenuFRQ22UI10PushButton() {
}

void onActivate__Q32UI5Pages4MenuFv(MenuPage* self) {
    self->isLeaving = false;
    if (self->titleText != 0) {
        void* info = self->getTitleInfo();
        setMessage__Q22UI21CtrlMenuPageTitleTextFlPCQ32UI4Text4Info(self->titleText, self->titleMessageId, info);
    }
    if (self->direction == 0 ||
        self->getActivePlayerBitfield() != self->getManipulatorManager()->activePlayerBitfield ||
        self->getPlayerBitfield() != self->getManipulatorManager()->playerBitfield ||
        (GetLocalPlayerCount() >= 2) != self->getManipulatorManager()->isMultiplayer) {
        self->reset();
    }
    for (s32 i = 0; i < self->animatedControlCount; i++) {
        self->animatedControls[i]->animate(0, 0);
    }
}

void* getTextInfo__Q32UI5Pages4MenuFv(MenuPage* self) {
    return self->titleInfo;
}

void onControlsInitialized__Q32UI5Pages4MenuFv(MenuPage* self) {
    self->getManipulatorManager()->init(self->getActivePlayerBitfield(), self->getPlayerBitfield(), GetLocalPlayerCount() >= 2);
    if (self->controlSources == 2) {
        if (self->hasBackButton) {
            setPlayerBitfield__Q22UI10PushButtonFUl(&self->backButton, self->getActivePlayerBitfield());
        }
        if (self->externControlCount > 0 && self->state >= 2 && self->hasBackButton && isSelected__Q22UI10PushButtonCFv(&self->backButton) != 0) {
            for (s32 i = 0; i < self->externControlCount; i++) {
                setPlayerBitfield__Q22UI10PushButtonFUl(self->externControls[i], self->getActivePlayerBitfield());
            }
            self->selectButtonById(0);
        } else if (self->externControlCount > 0) {
            for (s32 i = 0; i < self->externControlCount; i++) {
                setPlayerBitfield__Q22UI10PushButtonFUl(self->externControls[i], self->getActivePlayerBitfield());
            }
            self->selectButtonById(0);
        } else if (self->hasBackButton) {
            if (self->externControlCount == 0) {
                self->selectButtonById(-100);
            }
        } else if (self->curSelection != 0) {
            self->setSelection(self->curSelection);
        }
    }
}

void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(MenuPage* self, PushButton* button) {
    self->curSelection = button;
    setPlayerBitfield__Q22UI10PushButtonFUl(button, self->getActivePlayerBitfield());
    for (s32 i = 0; i < 5; i++) {
        if (self->getActivePlayerBitfield() & (1u << i)) {
            selectInitial__Q22UI10PushButtonFUl(button, i);
            self->selectButton(button, i);
        }
    }
}

void onExternalButtonSelect__Q32UI5Pages4MenuFRQ22UI10PushButtonUl() {
}

void selectExternObject__Q32UI5Pages4MenuFUl(MenuPage* self, s32 id) {
    PushButton* button;
    if (id == -100) {
        button = &self->backButton;
    } else {
        button = self->externControls[id];
    }
    self->setSelection(button);
}

void loadNextPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(MenuPage* self, s32 id, f32 delay) {
    self->nextPageId = id;
    MenuPage* next = getPage<MenuPage, &typeInfo__Q32UI5Pages4Menu>(id);
    if (next != 0) {
        next->prevPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        self->isLeaving = true;
    }
}

void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage* self, s32 id, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    self->nextPageId = id;
    MenuPage* next = getPage2<MenuPage, &typeInfo__Q32UI5Pages4Menu>(id);
    if (next != 0) {
        next->prevPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        self->isLeaving = true;
    }
}

void loadPrevPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(MenuPage* self, s32 id, f32 delay) {
    self->nextPageId = id;
    MenuPage* next = getPage<MenuPage, &typeInfo__Q32UI5Pages4Menu>(id);
    if (next != 0) {
        next->nextPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 1, delay);
        self->isLeaving = true;
    }
}

void loadPrevPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage* self, s32 id, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    self->nextPageId = id;
    MenuPage* next = getPage2<MenuPage, &typeInfo__Q32UI5Pages4Menu>(id);
    if (next != 0) {
        next->nextPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 1, delay);
        self->isLeaving = true;
    }
}

void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(MenuPage* self, f32 delay) {
    self->nextPageId = self->prevPageId;
    MenuPage* previous = getPage<MenuPage, &typeInfo__Q32UI5Pages4Menu>(self->prevPageId);
    if (previous != 0) {
        previous->nextPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 1, delay);
        self->isLeaving = true;
    }
}

void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(MenuPage* self, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    self->nextPageId = self->prevPageId;
    MenuPage* previous = getPage<MenuPage, &typeInfo__Q32UI5Pages4Menu>(self->prevPageId);
    if (previous != 0) {
        previous->nextPageId = self->pageId;
    }
    if (!self->isLeaving && self->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self, 1, delay);
        self->isLeaving = true;
    }
}

void Menu_changeSectionWithDelayById(MenuPage* self, s32 section, f32 delay) {
    if (self->isLeaving || self->state != 4) {
        return;
    }
    self->nextPageId = -1;
    if (isMenuScene(section)) {
        self->pendingSection = section;
        self->addPageLayer(0x4b, 0);
    } else {
        self->changeSection(section, 0, delay);
    }
    self->isLeaving = true;
}

void* addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl(MenuPage* self, s32 id, u32 direction) {
    if (self->isLeaving || self->state > 4) {
        return 0;
    }
    return addPageLayer__Q22UI4PageFQ22UI6PageIdUl(self, id, direction);
}

void onResume__Q32UI5Pages4MenuFv(MenuPage* self) {
    self->isLeaving = false;
    if (self->pendingSection == -1) {
        return;
    }
    if (getPageById__Q32UI5Pages9StartRaceFQ22UI6PageId(0x4b)->isConfirmed) {
        self->changeSection(self->pendingSection, 0, 0.0f);
    } else {
        self->pendingSection = -1;
    }

    SectionMgr* manager = sInstance__Q22UI10SectionMgr;
    s32 section = manager->curSection->id;
    if (section != 0x85 && section != 0x86) {
        s32 page = self->pageId;
        if (page == 0x6d && section != 0x50 && (section != 0x4e ? 1 : 0) && section != 0x4f) {
            return;
        }
        if (page != 0x82) {
            s32 course = System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId;
            if (course < 0x20) {
                manager->params->lastCourse = course;
            } else if (course < 0x2a) {
                manager->params->lastStage = course;
            }
        }
    }
}

void MenuPage_requestChangeSection(MenuPage* self, s32 section, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    if (!self->isLeaving && self->state == 4) {
        self->nextPageId = -1;
        if (isMenuScene(section)) {
            self->pendingSection = section;
            self->addPageLayer(0x4b, 0);
        } else {
            self->changeSection(section, 0, delay);
        }
        self->isLeaving = true;
    }
}

void forceChangeSectionWithDelayById__Q32UI5Pages4MenuFQ22UI9SectionIdf(MenuPage* self, s32 section, f32 delay) {
    self->nextPageId = -1;
    self->changeSection(section, 1, delay);
}

void forceChangeSectionById__Q32UI5Pages4MenuFQ22UI9SectionIdRQ22UI10PushButton(MenuPage* self, s32 section, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    self->nextPageId = -1;
    self->changeSection(section, 1, delay);
}

void Menu_loadMessageBoxPageWithDelay(MenuPage* self, u32 messageId, void* info, s32 nextPage, f32 delay) {
    MessageBoxPage* box = getPage<MessageBoxPage, &typeInfo__Q32UI5Pages10MessageBox>(0x51);
    box->reset();
    box->activePlayerBitfield = self->getActivePlayerBitfield();
    box->setTitle(messageId, info);
    box->nextPageId = nextPage;

    loadNextPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(self, 0x51, delay);
}

void Menu_loadMessageBoxPage(MenuPage* self, u32 messageId, void* info, s32 nextPage, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    MessageBoxPage* box = getPage2<MessageBoxPage, &typeInfo__Q32UI5Pages10MessageBox>(0x51);
    box->reset();
    box->activePlayerBitfield = self->getActivePlayerBitfield();
    box->setTitle(messageId, info);
    box->nextPageId = nextPage;

    replaceWithButton(self, 0x51, delay);
}

void Menu_loadMessageBoxTransparentPageThenChangeSectionWithDelay(MenuPage* self, u32 messageId, void* info, s32 section, f32 delay) {
    MessageBoxPage* box = getPage<MessageBoxPage, &typeInfo__Q32UI5Pages10MessageBox>(0x51);
    box->reset();
    box->activePlayerBitfield = self->getActivePlayerBitfield();
    box->setTitle(messageId, info);
    box->nextPageId = -1;
    self->confirmedSection = section;
    box->handler = self->confirmHandler;

    loadNextPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(self, 0x51, delay);
}

void Menu_loadMessageBoxTransparentPageThenChangeSection(MenuPage* self, u32 messageId, void* info, s32 section, PushButton* button) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    MessageBoxPage* box = getPage2<MessageBoxPage, &typeInfo__Q32UI5Pages10MessageBox>(0x51);
    box->reset();
    box->activePlayerBitfield = self->getActivePlayerBitfield();
    box->setTitle(messageId, info);
    box->nextPageId = -1;
    self->confirmedSection = section;
    box->handler = self->confirmHandler;

    replaceWithButton(self, 0x51, delay);
}

MessageBoxPage* Menu_loadMessageBoxTransparentPage(MenuPage* self, u32 messageId, void* info) {
    MessageBoxPage* box = getPage<MessageBoxPage, &typeInfo__Q32UI5Pages21MessageBoxTransparent>(0x4d);
    box->reset();
    box->activePlayerBitfield = self->getActivePlayerBitfield();
    box->setTitle(messageId, info);
    self->addPageLayer(0x4d, 0);
    return box;
}

void changeToPrevSection__Q32UI5Pages4MenuFPQ32UI5Pages5Click(MenuPage* self) {
    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, self->confirmedSection, 0);
    requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
}

void onMoviesActivate__Q32UI5Pages4MenuFUl(MenuPage* self) {
    for (s32 i = 0; i < self->animatedControlCount; i++) {
        self->animatedControls[i]->animate(1, i * 7);
    }
    self->unk424 = self->unk20;
}

void Menu_loadMovies(MenuPage* self, const char** names, s32 count) {
    ((UI::MoviePlayer*)sInstance__Q22UI10SectionMgr->curSection->movieManager)->prepare(names, count, (UI::PtmfHolderBase_1A<void, unsigned long>*)(self->movieHandler), false);
}

void Menu_unloadMovies() {
    close__Q22UI11MoviePlayerFv(sInstance__Q22UI10SectionMgr->curSection->movieManager);
}

s32 isMultiplayer__Q32UI5Pages4MenuFv() {
    return GetLocalPlayerCount() >= 2;
}

s32 areAllPlayersActive__Q32UI5Pages4MenuFv(MenuPage* self) {
    s32 count = GetLocalPlayerCount();
    ControlsManipulatorManager* manager = dynamicCast<ControlsManipulatorManager, &typeInfo__Q22UI26ControlsManipulatorManager>(self->getManipulatorManager());
    for (s32 i = 0; i < count; i++) {
        if (manager->players[i].isInactive) {
            return 0;
        }
    }
    return 1;
}

void beforeEntranceAnimations__Q32UI5Pages4MenuFv(MenuPage* self) {
    for (s32 i = 0; i < self->modelCount; i++) {
        if (self->direction == 0) {
            setAnimationType__Q22UI16NoteModelControlFQ22UI6PageId(&self->models[i], self->prevPageId);
        } else {
            setAnimationType__Q22UI16NoteModelControlFQ22UI6PageId(&self->models[i], self->getReplacement());
        }
    }
}

s32 getNextPage__Q32UI5Pages4MenuCFv(MenuPage* self) {
    return self->nextPageId;
}

void beforeExitAnimations__Q32UI5Pages4MenuFv(MenuPage* self) {
    for (s32 i = 0; i < self->modelCount; i++) {
        if (self->direction == 0) {
            setAnimationType__Q22UI16NoteModelControlFQ22UI6PageId(&self->models[i], self->getReplacement());
        } else {
            setAnimationType__Q22UI16NoteModelControlFQ22UI6PageId(&self->models[i], self->prevPageId);
        }
    }
}

void handleStartPress__Q32UI5Pages4MenuFUl() {
}

void* __vt__Q32UI5Pages4Menu[] = {
    0, 0, (void*)__dt__Q32UI5Pages4MenuFv, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages4MenuFv, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q32UI5Pages4MenuFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)GetRuntimeTypeInfo__Q32UI5Pages4MenuCFv, (void*)onExternalButtonSelect__Q32UI5Pages4MenuFRQ22UI10PushButtonUl, 0, 0,
    0, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)createExternalControl__Q32UI5Pages4MenuFUl, 0, (void*)setButtonHandlers__Q32UI5Pages4MenuFRQ22UI10PushButton,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
