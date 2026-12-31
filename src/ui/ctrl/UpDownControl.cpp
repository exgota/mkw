// Up-down control: a value that is changed with two arrow buttons, the text that shows it, and the older version of both.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <ui/External.hpp>
#include <ui/Lyt.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/UIControl.hpp>

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

typedef nw4r::ut::detail::RuntimeTypeInfo TypeInfo;

struct ColorS16 : GXColorS10 {
} __attribute__((aligned(4))); // 0x8

struct HandlerTarget {};

struct HandlerFunctionWords {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct Handler {
    void* vtable;
    void* subject;
    HandlerFunctionWords function;
}; // 0x14

typedef void (HandlerTarget::*ButtonFunction)(void*, u32);

struct ButtonHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ButtonFunction function;
};

struct UpDownControl;
struct UpDownControlOld;

struct UpDownChangeHandler {
    virtual void call(UpDownControl* control, u32 player, s32 option);
};

struct UpDownHandler {
    virtual void call(UpDownControl* control, u32 player);
};

struct UpDownOldHandler {
    virtual void call(UpDownControlOld* control, u32 player);
};

struct TextChangeHandler {
    virtual void call(UI::LayoutUIControl* text, s32 option);
};

// What an up-down control needs from the object that shows its value.
struct UpDownDisplayedText {
    virtual UI::LayoutUIControl* getTextControl() const = 0;
    virtual void initText(bool isSelected) = 0;
    virtual void onSelect(bool isSelected) = 0;
    virtual void setMessage(s32 option) = 0;
    virtual void setMessageAnimated(s32 option, bool isNext) = 0;
    virtual void onClick() = 0;
    virtual s32 isStopped() = 0;
    virtual f32 getClickDelay() const = 0;
    virtual void setBorderColors(ColorS16 first, ColorS16 second) = 0;
    virtual void setBaseColor(ColorS16 color) = 0;
};

struct UpDownText : UI::LayoutUIControl {
}; // 0x174

struct TextUpDownValueControl : UI::LayoutUIControl {
    void* displayedTextVtable;    // 0x174
    TextChangeHandler* onChange;  // 0x178
    UpDownText texts[2];          // 0x17c
    UpDownText* activeText;       // 0x464
    UpDownText* otherText;        // 0x468
    nw4r::lyt::Pane* fuchiPane;   // 0x46c
    nw4r::lyt::Pane* colorPane;   // 0x470
}; // 0x474

struct UpDownButton : UI::LayoutUIControl {
    bool isVisibleOnIdle;        // 0x174
    nw4r::lyt::Pane* fuchiPane;  // 0x178
    nw4r::lyt::Pane* colorPane;  // 0x17c
    nw4r::lyt::Pane* arrowPane;  // 0x180
    UI::ControlBoundingBox* box; // 0x184
}; // 0x188

struct UpDownControl : UI::LayoutUIControl {
    virtual void onLoad();
    virtual void vf40();

    Handler onSelect;                    // 0x174
    Handler onDeselect;                  // 0x188
    Handler onButtonSelect;              // 0x19c
    Handler onButtonDeselect;            // 0x1b0
    Handler onClick;                     // 0x1c4
    Handler onRight;                     // 0x1d8
    Handler onLeft;                      // 0x1ec
    u32 players;                         // 0x200
    s32 option;                          // 0x204
    s32 optionCount;                     // 0x208
    s32 id;                              // 0x20c
    bool isLooped;                       // 0x210
    bool isEnabled;                      // 0x211
    bool isClickable;                    // 0x212
    UpDownDisplayedText* text;           // 0x214
    UI::ControlManipulator manipulator;  // 0x218
    UpDownChangeHandler* changeHandler;  // 0x29c
    UpDownHandler* clickHandler;         // 0x2a0
    UpDownHandler* selectHandler;        // 0x2a4
    UpDownHandler* deselectHandler;      // 0x2a8
    nw4r::lyt::Pane* fuchiPane;          // 0x2ac
    nw4r::lyt::Pane* colorPane;          // 0x2b0
    UpDownButton buttons[2];             // 0x2b4
    u32 clickSound;                      // 0x5c4
}; // 0x5c8

struct UpDownControlOld : UI::LayoutUIControl {
    virtual void onLoad();
    virtual void onSelect(u32 player);
    virtual void onDeselect(u32 player);
    virtual void onRight(u32 player);
    virtual void onLeft(u32 player);
    virtual void setOption(s32 option);

    UI::ControlManipulator manipulator;  // 0x174
    Handler selectHandler;               // 0x1f8
    Handler deselectHandler;             // 0x20c
    Handler childSelectHandler;          // 0x220
    Handler childDeselectHandler;        // 0x234
    Handler rightHandler;                // 0x248
    Handler leftHandler;                 // 0x25c
    Handler clickHandler;                // 0x270
    UpDownOldHandler* changeHandler;     // 0x284
    u32 players;                         // 0x288
    s32 option;                          // 0x28c
    s32 optionCount;                     // 0x290
}; // 0x294

struct TextUpDownControlOld : UpDownControlOld {
    u32 firstMessage;            // 0x294
    UI::Text::PaneHandler* textPane; // 0x298
}; // 0x29c

extern "C" {
extern TypeInfo lbl_1_bss_47B0;       // UpDownControl
extern TypeInfo lbl_1_bss_47B4;       // UpDownButton
extern TypeInfo lbl_1_bss_47B8;       // TextUpDownValueControl
extern TypeInfo lbl_1_bss_47BC;       // UpDownText
extern TypeInfo lbl_1_bss_47C0;       // UpDownControlOld
extern TypeInfo lbl_1_bss_47C4;       // TextUpDownControlOld

extern const char* lbl_1_data_C538[];
extern const char* lbl_1_data_C5A8[];
extern const char* lbl_1_data_C658[];
extern void* lbl_1_data_C718[];
extern void* lbl_1_data_C76C[];
extern void* lbl_1_data_C7C0[];
extern void* lbl_1_data_C7CC[];
extern void* lbl_1_data_C860[];
extern void* lbl_1_data_C89C[];
extern void* lbl_1_data_C8E0[];
extern void* lbl_1_data_C91C[];
extern char lbl_1_data_C968[];

void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
void ControlInputManager_setHandler(void*, s32 action, Handler* handler, bool arg);

UpDownButton* UpDownButton_construct(UpDownButton* self);
UpDownButton* UpDownButton_destroy(UpDownButton* self, s32 shouldDelete);
UpDownText* TextControl_construct(UpDownText* self);
UpDownText* TextControl_destroy(UpDownText* self, s32 shouldDelete);
void UpDownControl_handleSelect(UpDownControl* self, u32 player);
void UpDownControl_handleDeselect(UpDownControl* self, u32 player);
void UpDownControl_handleButtonSelect(UpDownControl* self, u32 player, s32 child);
void UpDownControl_handleButtonDeselect(UpDownControl* self, u32 player, s32 child);
void UpDownControl_handleClick(UpDownControl* self, u32 player, s32 child);
void UpDownControl_handleRightPress(UpDownControl* self, u32 player);
void UpDownControl_handleLeftPress(UpDownControl* self, u32 player);
void UpDownButton_toggleSelect(UpDownButton* self, bool isSelected, u32 player);
void TextControl_toggleState(UpDownText* self, bool isSelected);
void UpDownControlOld_9(UpDownControlOld* self, u32 player);
void UpDownControlOld_11(UpDownControlOld* self, s32 player);
void UpDownControlOld_13(UpDownControlOld* self, u32 player, s32 child);
void UpDownControlOld_14(UpDownControlOld* self, s32 player, s32 child);
void UpDownControlOld_15(UpDownControlOld* self, u32 player);
void UpDownControlOld_16(UpDownControlOld* self, u32 player);
void UpDownControlOld_17(UpDownControlOld* self, u32 player, s32 child);
void draw__Q22UI15LayoutUIControlFi();
void initSelf__Q22UI9UIControlFv();
void onUpdate__Q22UI9UIControlFv();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();

void TextUpDownValueControl_getTextControl_80642A98();
void TextUpDownValueControl_initText_80642A90();
void TextUpDownValueControl_onSelect_80642A88();
void TextUpDownValueControl_setMessage();
void TextUpDownValueControl_setMessageAnimated_80642A78();
void TextUpDownValueControl_onClick_80642A70();
void TextUpDownValueControl_animate();
void TextUpDownValueControl_get3rdAnimStartFrame_80642A60();
void TextUpDownValueControl_setBorderColours_80642A58();
void TextUpDownValueControl_setColor_BaseColours_80642A50();
void init__Q22UI15LayoutUIControlFv();
void update__Q22UI15LayoutUIControlFv();
}

static inline bool isManipulatorSelected(const UI::ControlsManipulatorManager* mgr, const UI::ControlManipulator* control) {
    bool result = false;
    for (s32 i = 0; i < 5; i++) {
        if (mgr->mHolders[i].mCurManipulator == control) {
            result = true;
            break;
        }
    }
    return result;
}

static inline bool isManipulatorSelectedByOther(const UI::ControlsManipulatorManager* mgr, const UI::ControlManipulator* control, s32 player) {
    bool result = false;
    for (s32 i = 0; i < 5; i++) {
        if (i != player && mgr->mHolders[i].mCurManipulator == control) {
            result = true;
            break;
        }
    }
    return result;
}

static inline bool isManipulatorChildSelectedByOther(const UI::ControlsManipulatorManager* mgr, const UI::ControlManipulator* control, s32 player, s32 child) {
    bool result = false;
    for (s32 i = 0; i < 5; i++) {
        if (i != player && mgr->mHolders[i].mCurManipulator == control && child == (s32)mgr->mHolders[i].mCurChildId) {
            result = true;
            break;
        }
    }
    return result;
}

template <class T, class B>
static inline T* derivedCast(B* object, const TypeInfo* wanted) {
    const TypeInfo* type = wanted;
    if (object && object->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return (T*)object;
    }
    return 0;
}

template <class T, class B>
static inline T* castTo(B* object, const TypeInfo* wanted) {
    if (object == 0) {
        return 0;
    }
    return derivedCast<T>(object, wanted);
}

template <class T, class B>
static inline T* castLocal(B* object, const TypeInfo* wanted) {
    T* result = castTo<T>(object, wanted);
    return result;
}

static inline nw4r::lyt::Pane* getPane(UI::BaseLayout* layout, const char* name) {
    return layout->getPaneByName(name);
}

template <class T>
static inline nw4r::lyt::Pane* castPane(T* self, const char* name) {
    return castTo<nw4r::lyt::Pane>(self->mLayout.getPaneByName(name), &nw4r::lyt::Bounding::typeInfo);
}

template <class T>
static inline nw4r::lyt::Pane* castPaneLocal(T* self, const char* name) {
    nw4r::lyt::Pane* pane = self->mLayout.getPaneByName(name);
    return castTo<nw4r::lyt::Pane>(pane, &nw4r::lyt::Bounding::typeInfo);
}

template <class T>
static inline UI::AnimationGroup* getAnimationGroup(T* self, u32 id) {
    return &self->mAnimator.getAnimationGroupById(id);
}

template <class T>
static inline const UI::AnimationGroup* findAnimationGroup(const T* self, u32 id) {
    return &self->mAnimator.getAnimationGroupById(id);
}

// How much of the running animation is left, from 1 to 0.
static inline f32 getRemainingPart(UI::AnimationGroup* group) {
    return 1.0f - group->mCurFrame / group->mAnimations[group->mCurAnimation].mTransform->GetFrameSize();
}

static inline void constructHandler(Handler* handler, void* vtable, void* subject, HandlerFunctionWords function) {
    handler->vtable = vtable;
    handler->subject = subject;
    handler->function = function;
}

static inline void setPaneColors(nw4r::lyt::Pane* const& pane, const GXColorS10& first, const GXColorS10& second) {
    if (pane != 0) {
        pane->GetMaterial()->SetTevColor(0, first);
        pane->GetMaterial()->SetTevColor(1, second);
    }
}

static inline void loadButton(UpDownButton* self, const char* folder, const char* file, const char* variant, UI::ControlBoundingBox* box) {
    self->box = box;
    self->isVisibleOnIdle = true;
    UI::ControlLoader loader(self);
    loader.load(folder, file, variant, lbl_1_data_C538);
    self->fuchiPane = getPane(&self->mLayout, "fuchi_pattern");
    self->colorPane = getPane(&self->mLayout, "color_base");
    self->arrowPane = getPane(&self->mLayout, "color_yajirushi");
}

template <class Color>
static inline void setButtonColors(UpDownButton* self, const Color& first, const Color& second) {
    setPaneColors(self->fuchiPane, first, second);
    if (self->arrowPane != 0) {
        Color transparent = first;
        transparent.a = 0;
        self->arrowPane->GetMaterial()->SetTevColor(0, transparent);
        self->arrowPane->GetMaterial()->SetTevColor(1, second);
    }
}

static inline void setButtonBorderColors(UpDownButton* self, ColorS16 first, ColorS16 second) {
    setButtonColors(self, first, second);
}

static inline void setButtonBaseColor(UpDownButton* self, ColorS16 color) {
    setPaneColors(self->colorPane, color, color);
}

static inline void clickButton(UpDownButton* self) {
    getAnimationGroup(self, 2)->playAnimationAtFrame(0, 0.0f);
    getAnimationGroup(self, 3)->playAnimationAtFrame(0, 0.0f);
}

static inline bool isButtonVisible(UpDownButton* self) {
    return self->isVisibleOnIdle || getAnimationGroup(self, 3)->mCurAnimation == 0;
}

static inline bool hasNext(UpDownControl* self) {
    return self->isEnabled && (self->isLooped || self->option + 1 < self->optionCount);
}

static inline bool hasPrevious(UpDownControl* self) {
    return self->isEnabled && (self->isLooped || self->option - 1 >= 0);
}

static inline void selectNext(UpDownControl* self, u32 player) {
    if (self->isEnabled && (self->isLooped || self->option + 1 < self->optionCount)) {
        self->option++;
        if (self->option >= self->optionCount) {
            self->option = 0;
        }
        self->text->setMessageAnimated(self->option, true);
        clickButton(&self->buttons[0]);
        if (self->changeHandler != 0) {
            self->changeHandler->call(self, player, self->option);
        }
        self->playSound(0x12, player);
    }
}

static inline void selectPrevious(UpDownControl* self, u32 player) {
    if (self->isEnabled && (self->isLooped || self->option - 1 >= 0)) {
        self->option--;
        if (self->option < 0) {
            self->option = self->optionCount - 1;
        }
        self->text->setMessageAnimated(self->option, false);
        clickButton(&self->buttons[1]);
        if (self->changeHandler != 0) {
            self->changeHandler->call(self, player, self->option);
        }
        self->playSound(0x11, player);
    }
}

static inline void loadText(UpDownText* self, const char* folder, const char* file, const char* variant) {
    UI::ControlLoader loader(self);
    loader.load(folder, file, variant, lbl_1_data_C5A8);
}

static inline void selectNextOld(UpDownControlOld* self, u32 player) {
    getAnimationGroup(self, 3)->playAnimationAtFrame(0, 0.0f);
    s32 option = self->option + 1;
    if (option >= self->optionCount) {
        option = 0;
    }
    self->setOption(option);
    self->onRight(player);
    if (self->changeHandler != 0) {
        self->changeHandler->call(self, player);
    }
}

static inline void selectPreviousOld(UpDownControlOld* self, u32 player) {
    getAnimationGroup(self, 4)->playAnimationAtFrame(0, 0.0f);
    s32 option = self->option - 1;
    if (option < 0) {
        option = self->optionCount - 1;
    }
    self->setOption(option);
    self->onLeft(player);
    if (self->changeHandler != 0) {
        self->changeHandler->call(self, player);
    }
}

static const char controlSelectGroup[] __attribute__((aligned(4))) = "Select";
static const char controlFree[] __attribute__((aligned(4))) = "Free";
static const char controlFreeToSelect[] __attribute__((aligned(4))) = "FreeToSelect";
static const char controlSelect[] __attribute__((aligned(4))) = "Select";
static const char controlSelectToFree[] __attribute__((aligned(4))) = "SelectToFree";
static const char controlSelectInGroup[] __attribute__((aligned(4))) = "SelectIn";
static const char controlSelectIn[] __attribute__((aligned(4))) = "SelectIn";
static const char controlSelectStop[] __attribute__((aligned(4))) = "SelectStop";

extern "C" {
const char* lbl_1_data_C4B8[] = {
    controlSelectGroup, controlFree, controlFreeToSelect, controlSelect, controlSelectToFree, 0,
    controlSelectInGroup, controlSelectIn, controlSelectStop, 0,
    0,
};

HandlerFunctionWords lbl_1_data_C4E4 = {0, -1, (void*)UpDownControl_handleSelect};
HandlerFunctionWords lbl_1_data_C4F0 = {0, -1, (void*)UpDownControl_handleDeselect};
HandlerFunctionWords lbl_1_data_C4FC = {0, -1, (void*)UpDownControl_handleButtonSelect};
HandlerFunctionWords lbl_1_data_C508 = {0, -1, (void*)UpDownControl_handleButtonDeselect};
HandlerFunctionWords lbl_1_data_C514 = {0, -1, (void*)UpDownControl_handleClick};
HandlerFunctionWords lbl_1_data_C520 = {0, -1, (void*)UpDownControl_handleRightPress};
HandlerFunctionWords lbl_1_data_C52C = {0, -1, (void*)UpDownControl_handleLeftPress};

// UpDownControl::getTypeName
const char* UpDownControl_getTypeName() {
    return "UpDownControl";
}

// UpDownControl constructor
UpDownControl* __ct__Q22UI13UpDownControlFv(UpDownControl* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C89C;
    constructHandler(&self->onSelect, lbl_1_data_C91C, self, lbl_1_data_C4E4);
    constructHandler(&self->onDeselect, lbl_1_data_C91C, self, lbl_1_data_C4F0);
    constructHandler(&self->onButtonSelect, lbl_1_data_C91C, self, lbl_1_data_C4FC);
    constructHandler(&self->onButtonDeselect, lbl_1_data_C91C, self, lbl_1_data_C508);
    constructHandler(&self->onClick, lbl_1_data_C91C, self, lbl_1_data_C514);
    constructHandler(&self->onRight, lbl_1_data_C91C, self, lbl_1_data_C520);
    constructHandler(&self->onLeft, lbl_1_data_C91C, self, lbl_1_data_C52C);
    self->option = -1;
    self->optionCount = 0;
    self->id = 0;
    self->isEnabled = true;
    self->text = 0;
    new (&self->manipulator) UI::ControlManipulator();
    self->changeHandler = 0;
    self->clickHandler = 0;
    self->selectHandler = 0;
    self->deselectHandler = 0;
    __construct_array(self->buttons, (void*)UpDownButton_construct, (void*)UpDownButton_destroy, sizeof(UpDownButton), 2);
    self->clickSound = 0x13;
    return self;
}

// UpDownControl destructor
UpDownControl* __dt__Q22UI13UpDownControlFv(UpDownControl* self, s32 shouldDelete) {
    if (self != 0) {
        __destroy_arr(self->buttons, (void*)UpDownButton_destroy, sizeof(UpDownButton), 2);
        self->manipulator.UI::ControlManipulator::~ControlManipulator();
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// UpDownControl::load
void UpDownControl_load(UpDownControl* self, s32 optionCount, s32 option, const char* folder, const char* file, const char* variant,
    const char* rightFile, const char* rightVariant, const char* leftFile, const char* leftVariant,
    UpDownDisplayedText* text, u32 players, bool arg, bool isPointerOnly, bool isLooped, bool isClickable) {
    self->optionCount = optionCount;
    self->option = option;
    self->text = text;
    self->players = players;
    self->isLooped = isLooped;
    self->isClickable = isClickable;
    {
        UI::ControlLoader loader(self);
        loader.load(folder, file, variant, lbl_1_data_C4B8);
        self->manipulator.init(2, arg, isPointerOnly);
    }
    self->initControlGroup(3);
    for (s32 i = 0; i < 2; i++) {
        self->addControl(i, &self->buttons[i]);
    }
    self->addControl(2, self->text->getTextControl());
    loadButton(&self->buttons[0], folder, rightFile, rightVariant, &self->manipulator.mChildrenControlsBoundingBoxArray[0]);
    loadButton(&self->buttons[1], folder, leftFile, leftVariant, &self->manipulator.mChildrenControlsBoundingBoxArray[1]);
    self->manipulator.mBoundingBox.mTouchPane = castPaneLocal(self, "touch");
    self->manipulator.mBoundingBox.mOnSelectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->onSelect);
    self->manipulator.mBoundingBox.mOnDeselectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->onDeselect);
    for (s32 i = 0; i < 2; i++) {
        self->manipulator.mChildrenControlsBoundingBoxArray[i].mTouchPane = castPaneLocal(&self->buttons[i], lbl_1_data_C968);
        self->manipulator.mChildrenControlsBoundingBoxArray[i].mOnSelectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->onButtonSelect);
        self->manipulator.mChildrenControlsBoundingBoxArray[i].mOnDeselectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->onButtonDeselect);
    }
    ControlInputManager_setHandler(&self->manipulator, 0, &self->onClick, false);
    ControlInputManager_setHandler(&self->manipulator, 6, &self->onRight, true);
    ControlInputManager_setHandler(&self->manipulator, 5, &self->onLeft, true);
    self->manipulator.setEnabledHudSlots(self->players);
    castLocal<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo)->addControlManipulator(&self->manipulator);
    self->fuchiPane = getPane(&self->mLayout, "fuchi_pattern");
    self->colorPane = getPane(&self->mLayout, "color_base");
    self->onLoad();
}

// UpDownControl::onLoad
void UpDownControl_onLoadingEnd(UpDownControl* self) {
}

// UpDownControl::setChangeHandler
void UpDownControl_setOnChangeHandler(UpDownControl* self, UpDownChangeHandler* handler) {
    self->changeHandler = handler;
}

// UpDownControl::setClickHandler
void UpDownControl_setOnClickHandler(UpDownControl* self, UpDownHandler* handler) {
    self->clickHandler = handler;
}

// UpDownControl::setSelectHandler
void UpDownControl_setOnElementSelectHandler(UpDownControl* self, UpDownHandler* handler) {
    self->selectHandler = handler;
}

// UpDownControl::setDeselectHandler
void UpDownControl_setOnDeselectHandler(UpDownControl* self, UpDownHandler* handler) {
    self->deselectHandler = handler;
}

// Show the control as already selected by a player.
void fn_1_12EC8C(UpDownControl* self, u32 player) {
    self->manipulator.mParentManager->setControlManipulator(player, self->manipulator, -1);
    getAnimationGroup(self, 0)->playAnimationAtFrame(2, 0.0f);
    self->text->initText(true);
}

// Move a player to the control.
void fn_1_12ECF8(UpDownControl* self, u32 player) {
    self->manipulator.mParentManager->setChildControlManipulator(player, self->manipulator, -1);
}

// UpDownControl::selectInitial
void UpDownControl_selectInitial_count_initial_(UpDownControl* self, s32 optionCount, s32 option) {
    self->optionCount = optionCount;
    self->option = option;
    self->text->setMessage(option);
}

// UpDownControl::selectInitial
void UpDownControl_selectInitial(UpDownControl* self, s32 option) {
    self->option = option;
    self->text->setMessage(option);
}

// Change the option from the program instead of with the buttons.
void fn_1_12ED44(UpDownControl* self, s32 option, bool isNext) {
    self->option = option;
    self->text->setMessageAnimated(option, isNext);
    if (self->changeHandler != 0) {
        self->changeHandler->call(self, -1, self->option);
    }
}

// UpDownControl::setPlayers
void UpDownControl_setPlayerBitfield(UpDownControl* self, u32 players) {
    self->players = players;
    self->manipulator.setEnabledHudSlots(players);
}

// UpDownControl::init
void UpDownControl_init(UpDownControl* self) {
    self->UI::LayoutUIControl::init();
    bool isSelected = isManipulatorSelected(self->manipulator.mParentManager, &self->manipulator);
    if (isSelected) {
        getAnimationGroup(self, 0)->playAnimationAtFrame(2, 0.0f);
    } else {
        getAnimationGroup(self, 0)->playAnimationAtFrame(0, 0.0f);
    }
    getAnimationGroup(self, 1)->playAnimationAtFrame(1, 0.0f);
    self->text->initText(isSelected);
    self->manipulator.setEnabledHudSlots(self->players);
    self->text->setMessage(self->option);
}

// UpDownControl::update
void UpDownControl_calc(UpDownControl* self) {
    self->UI::LayoutUIControl::update();
    if (getAnimationGroup(self, 0)->mCurAnimation != 0) {
        self->mDrawPriority = UI::UIControl::sSelectedDrawPriority;
    } else {
        self->mDrawPriority = UI::UIControl::sDefaultDrawPriority;
    }
    ColorS16 first;
    ColorS16 second;
    self->manipulator.getHudColor(&first, &second);
    for (s32 i = 0; i < 2; i++) {
        setButtonBorderColors(&self->buttons[i], first, second);
    }
    self->text->setBorderColors(first, second);
    setPaneColors(self->fuchiPane, first, second);
    ColorS16 color;
    self->manipulator.getHudColorSingle(&color);
    for (s32 i = 0; i < 2; i++) {
        setButtonBaseColor(&self->buttons[i], color);
    }
    self->text->setBaseColor(color);
    setPaneColors(self->colorPane, color, color);
    self->buttons[0].isVisibleOnIdle = hasNext(self);
    self->buttons[1].isVisibleOnIdle = hasPrevious(self);
}

// UpDownControl::handleSelect
void UpDownControl_handleSelect(UpDownControl* self, u32 player) {
    UI::AnimationGroup* group = getAnimationGroup(self, 0);
    switch (group->mCurAnimation) {
    case 0:
        group->playAnimationAtFrame(1, 0.0f);
        break;
    case 3:
        group->playAnimationAtPercent(1, getRemainingPart(group));
        break;
    }
    getAnimationGroup(self, 1)->playAnimationAtFrame(0, 0.0f);
    self->text->onSelect(true);
    if (self->selectHandler != 0) {
        self->selectHandler->call(self, player);
    }
    self->playSound(0xf, player);
}

// UpDownControl::handleDeselect
void UpDownControl_handleDeselect(UpDownControl* self, u32 player) {
    UI::AnimationGroup* group = getAnimationGroup(self, 0);
    switch (group->mCurAnimation) {
    case 1:
        group->playAnimationAtPercent(3, getRemainingPart(group));
        break;
    case 2:
        group->playAnimationAtFrame(3, 0.0f);
        break;
    }
    if (self->deselectHandler != 0) {
        self->deselectHandler->call(self, player);
    }
    self->text->onSelect(false);
}

// UpDownControl::handleButtonSelect
void UpDownControl_handleButtonSelect(UpDownControl* self, u32 player, s32 child) {
    UpDownButton_toggleSelect(&self->buttons[child], true, player);
}

// UpDownControl::handleButtonDeselect
void UpDownControl_handleButtonDeselect(UpDownControl* self, u32 player, s32 child) {
    UpDownButton_toggleSelect(&self->buttons[child], false, player);
}

// UpDownControl::handleClick
void UpDownControl_handleClick(UpDownControl* self, u32 player, s32 child) {
    if (self->text->isStopped()) {
        if (child >= 0) {
            switch (child) {
            case 0:
                selectNext(self, player);
                break;
            case 1:
                selectPrevious(self, player);
                break;
            }
        } else if (self->isClickable) {
            self->text->onClick();
            if (self->clickHandler != 0) {
                self->clickHandler->call(self, player);
            }
            self->playSound(self->clickSound, player);
        }
    }
}

// UpDownControl::handleRight
void UpDownControl_handleRightPress(UpDownControl* self, u32 player) {
    if (self->text->isStopped()) {
        selectNext(self, player);
    }
}

// UpDownControl::handleLeft
void UpDownControl_handleLeftPress(UpDownControl* self, u32 player) {
    if (self->text->isStopped()) {
        selectPrevious(self, player);
    }
}
}

static const char buttonLoopGroup[] __attribute__((aligned(4))) = "Loop";
static const char buttonLoop[] __attribute__((aligned(4))) = "Loop";
static const char buttonSelectGroup[] __attribute__((aligned(4))) = "Select";
static const char buttonFree[] __attribute__((aligned(4))) = "Free";
static const char buttonFreeToSelect[] __attribute__((aligned(4))) = "FreeToSelect";
static const char buttonSelect[] __attribute__((aligned(4))) = "Select";
static const char buttonSelectToFree[] __attribute__((aligned(4))) = "SelectToFree";
static const char buttonSelectInGroup[] __attribute__((aligned(4))) = "SelectIn";
static const char buttonSelectIn[] __attribute__((aligned(4))) = "SelectIn";
static const char buttonSelectStop[] __attribute__((aligned(4))) = "SelectStop";
static const char buttonOkGroup[] __attribute__((aligned(4))) = "OK";
static const char buttonOk[] __attribute__((aligned(4))) = "OK";
static const char buttonOkStop[] __attribute__((aligned(4))) = "OKStop";

extern "C" {
const char* lbl_1_data_C538[] = {
    buttonLoopGroup, buttonLoop, 0,
    buttonSelectGroup, buttonFree, buttonFreeToSelect, buttonSelect, buttonSelectToFree, 0,
    buttonSelectInGroup, buttonSelectIn, buttonSelectStop, 0,
    buttonOkGroup, buttonOk, buttonOkStop, 0,
    0,
};

// UpDownButton::getTypeName
const char* UpDownButton_getTypeName() {
    return "UpDownControl::UpDownButton";
}

// UpDownButton constructor
UpDownButton* UpDownButton_construct(UpDownButton* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C8E0;
    return self;
}

// UpDownButton destructor
UpDownButton* UpDownButton_destroy(UpDownButton* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// UpDownButton::load
void UpDownButton_load(UpDownButton* self, const char* folder, const char* file, const char* variant, UI::ControlBoundingBox* box) {
    loadButton(self, folder, file, variant, box);
}

// UpDownButton::init
void UpDownButton_init(UpDownButton* self) {
    self->UI::LayoutUIControl::init();
    getAnimationGroup(self, 0)->playAnimationAtFrameAndDisable(0, 0.0f);
    getAnimationGroup(self, 1)->playAnimationAtFrameAndDisable(0, 0.0f);
    getAnimationGroup(self, 2)->playAnimationAtFrame(1, 0.0f);
    getAnimationGroup(self, 3)->playAnimationAtFrame(1, 0.0f);
}

// UpDownButton::update
void UpDownButton_calc(UpDownButton* self) {
    self->UI::LayoutUIControl::update();
    if (getAnimationGroup(self, 1)->mCurAnimation != 0) {
        getAnimationGroup(self, 0)->activate();
    } else {
        getAnimationGroup(self, 0)->mIsActive = false;
        getAnimationGroup(self, 0)->playAnimationAtFrameAndDisable(0, 30.0f);
    }
    bool isVisible = isButtonVisible(self);
    self->mIsHidden = !isVisible;
    self->box->mBool_0x24 = isVisible;
}

// UpDownButton::getParentControl
UpDownControl* UpDownButton_getParentControl(UpDownButton* self) {
    return castTo<UpDownControl>(castTo<UI::LayoutUIControl>(self->mParentGroup->getParent(), &UI::LayoutUIControl::typeInfo), &lbl_1_bss_47B0);
}

// UpDownButton::setSelected
void UpDownButton_toggleSelect(UpDownButton* self, bool isSelected, u32 player) {
    UI::AnimationGroup* group = &self->mAnimator.getAnimationGroupById(1);
    if (isSelected) {
        switch (group->mCurAnimation) {
        case 0:
            group->playAnimationAtFrame(1, 0.0f);
            break;
        case 3:
            group->playAnimationAtFrame(1, getRemainingPart(group));
            break;
        }
        getAnimationGroup(self, 2)->playAnimationAtFrame(0, 0.0f);
    } else {
        switch (group->mCurAnimation) {
        case 1:
            group->playAnimationAtFrame(3, getRemainingPart(group));
            break;
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            break;
        }
    }
    if (isSelected && isButtonVisible(self) != false) {
        self->playSound(0x10, player);
    }
}

// UpDownButton::handleClick
void fn_1_12FFAC(UpDownButton* self) {
    clickButton(self);
}

// UpDownButton::setBorderColors
void fn_1_130010(UpDownButton* self, GXColorS10 first, GXColorS10 second) {
    setButtonColors(self, first, second);
}

// UpDownButton::setBaseColor
void fn_1_130154(UpDownButton* self, ColorS16 color) {
    setPaneColors(self->colorPane, color, color);
}

// UpDownButton::setVisibleOnIdle
void fn_1_1301FC(UpDownButton* self, bool isVisibleOnIdle) {
    self->isVisibleOnIdle = isVisibleOnIdle;
}

// UpDownControl::setClickSound
void fn_1_130204(UpDownControl* self, u32 sound) {
    self->clickSound = sound;
}
}

static const char valueLoopGroup[] __attribute__((aligned(4))) = "Loop";
static const char valueLoop[] __attribute__((aligned(4))) = "Loop";
static const char valueSelectGroup[] __attribute__((aligned(4))) = "Select";
static const char valueFree[] __attribute__((aligned(4))) = "Free";
static const char valueFreeToSelect[] __attribute__((aligned(4))) = "FreeToSelect";
static const char valueSelect[] __attribute__((aligned(4))) = "Select";
static const char valueSelectToFree[] __attribute__((aligned(4))) = "SelectToFree";

extern "C" {
const char* lbl_1_data_C580[] = {
    valueLoopGroup, valueLoop, 0,
    valueSelectGroup, valueFree, valueFreeToSelect, valueSelect, valueSelectToFree, 0,
    0,
};

// TextUpDownValueControl::getTypeName
const char* TextUpDownValueControl_getTypeName() {
    return "TextUpDownValueControl";
}

// TextUpDownValueControl constructor
TextUpDownValueControl* __ct__Q22UI22TextUpDownValueControlFv(TextUpDownValueControl* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C7CC;
    self->displayedTextVtable = lbl_1_data_C7CC + 15;
    self->onChange = 0;
    __construct_array(self->texts, (void*)TextControl_construct, (void*)TextControl_destroy, sizeof(UpDownText), 2);
    return self;
}

// TextUpDownValueControl destructor
TextUpDownValueControl* __dt__Q22UI22TextUpDownValueControlFv(TextUpDownValueControl* self, s32 shouldDelete) {
    if (self != 0) {
        __destroy_arr(self->texts, (void*)TextControl_destroy, sizeof(UpDownText), 2);
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// TextUpDownValueControl::load
void TextUpDownValueControl_load(TextUpDownValueControl* self, const char* folder, const char* file, const char* variant, const char* textFile, const char* textVariant) {
    UI::ControlLoader loader(self);
    loader.load(folder, file, variant, lbl_1_data_C580);
    self->initControlGroup(2);
    for (s32 i = 0; i < 2; i++) {
        self->addControl(i, &self->texts[i]);
        loadText(&self->texts[i], folder, textFile, textVariant);
        self->texts[i].setRootPane("text_null");
    }
    self->activeText = &self->texts[0];
    self->otherText = &self->texts[1];
    self->fuchiPane = getPane(&self->mLayout, "fuchi_pattern");
    self->colorPane = getPane(&self->mLayout, "color_base");
}

// TextUpDownValueControl::setChangeHandler
void TextUpDownValueControl_setOnTextChangeHandler(TextUpDownValueControl* self, TextChangeHandler* handler) {
    self->onChange = handler;
}

// TextUpDownValueControl::init
void TextUpDownValueControl_init(TextUpDownValueControl* self) {
    self->UI::LayoutUIControl::init();
    getAnimationGroup(self, 0)->playAnimationAtFrameAndDisable(0, 0.0f);
    getAnimationGroup(self, 1)->playAnimationAtFrameAndDisable(0, 0.0f);
    self->activeText = &self->texts[0];
    self->otherText = &self->texts[1];
    for (s32 i = 0; i < 2; i++) {
        getAnimationGroup(&self->texts[i], 0)->playAnimationAtFrameAndDisable(0, 0.0f);
        getAnimationGroup(&self->texts[i], 1)->playAnimationAtFrameAndDisable(1, 0.0f);
        getAnimationGroup(&self->texts[i], 2)->playAnimationAtFrameAndDisable(1, 0.0f);
    }
    getAnimationGroup(self->activeText, 3)->playAnimationAtFrameAndDisable(3, 0.0f);
    getAnimationGroup(self->otherText, 3)->playAnimationAtFrameAndDisable(0, 0.0f);
}

// TextUpDownValueControl::update
void TextUpDownValueControl_update(TextUpDownValueControl* self) {
    self->UI::LayoutUIControl::update();
    if (getAnimationGroup(self, 1)->mCurAnimation != 0) {
        getAnimationGroup(self, 0)->activate();
    } else {
        getAnimationGroup(self, 0)->mIsActive = false;
        getAnimationGroup(self, 0)->playAnimationAtFrameAndDisable(0, 30.0f);
    }
}

// TextUpDownValueControl::getParentControl
UpDownControl* fn_1_1305EC(TextUpDownValueControl* self) {
    return castTo<UpDownControl>(castTo<UI::LayoutUIControl>(self->mParentGroup->getParent(), &UI::LayoutUIControl::typeInfo), &lbl_1_bss_47B0);
}

// TextUpDownValueControl::initText
void TextUpDownValueControl_initText_80640AA0(TextUpDownValueControl* self, bool isSelected) {
    UI::AnimationGroup* group = getAnimationGroup(self, 1);
    if (isSelected) {
        group->playAnimationAtFrame(2, 0.0f);
    } else {
        group->playAnimationAtFrame(0, 0.0f);
    }
    for (s32 i = 0; i < 2; i++) {
        UI::AnimationGroup* textGroup = getAnimationGroup(&self->texts[i], 0);
        if (isSelected) {
            textGroup->playAnimationAtFrame(2, 0.0f);
        } else {
            textGroup->playAnimationAtFrame(0, 0.0f);
        }
    }
}

// TextUpDownValueControl::onSelect
void TextUpDownValueControl_onSelect_80640B68(TextUpDownValueControl* self, bool isSelected) {
    UI::AnimationGroup* group = getAnimationGroup(self, 1);
    if (isSelected != false) {
        switch (group->mCurAnimation) {
        case 0:
            group->playAnimationAtFrame(1, 0.0f);
            break;
        case 3:
            group->playAnimationAtFrame(1, getRemainingPart(group));
            break;
        }
    } else {
        switch (group->mCurAnimation) {
        case 1:
            group->playAnimationAtFrame(3, getRemainingPart(group));
            break;
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            break;
        }
    }
    s32 i;
    UpDownText* text;
    for (text = self->texts, i = 0; i < 2; i++, text++) {
        TextControl_toggleState(text, isSelected);
    }
}

// TextUpDownValueControl::setMessage
void fn_1_130928(TextUpDownValueControl* self, s32 option) {
    if (self->onChange != 0) {
        self->onChange->call(self->activeText, option);
    }
}

// TextUpDownValueControl::setMessageAnimated
void TextUpDownValueControl_setMessageAnimated_80640D0C(TextUpDownValueControl* self, s32 option, bool isNext) {
    UpDownText* text = self->activeText;
    self->activeText = self->otherText;
    self->otherText = text;
    if (self->onChange != 0) {
        self->onChange->call(self->activeText, option);
    }
    if (isNext) {
        getAnimationGroup(self->activeText, 3)->playAnimationAtFrame(1, 0.0f);
        getAnimationGroup(self->otherText, 3)->playAnimationAtFrame(5, 0.0f);
    } else {
        getAnimationGroup(self->activeText, 3)->playAnimationAtFrame(2, 0.0f);
        getAnimationGroup(self->otherText, 3)->playAnimationAtFrame(4, 0.0f);
    }
}

// TextUpDownValueControl::onClick
void TextUpDownValueControl_onClick_80640DFC(TextUpDownValueControl* self) {
    getAnimationGroup(self->activeText, 1)->playAnimationAtFrame(0, 0.0f);
    getAnimationGroup(self->activeText, 2)->playAnimationAtFrame(0, 0.0f);
}

// TextUpDownValueControl::isStopped
s32 TextUpDownValueControl_isOKStop(TextUpDownValueControl* self) {
    for (s32 i = 0; i < 2; i++) {
        s32 slide = findAnimationGroup(&self->texts[i], 3)->mCurAnimation;
        if ((u32)(slide - 1) <= 1 || (u32)(slide - 4) <= 1) {
            return 0;
        }
        if (findAnimationGroup(&self->texts[i], 2)->mCurAnimation == 0) {
            return 0;
        }
    }
    return 1;
}

// TextUpDownValueControl::getClickDelay
f32 TextUpDownValueControl_get3rdAnimStartFrame_80640F00(TextUpDownValueControl* self) {
    const UI::AnimationGroup* group = findAnimationGroup(&self->texts[0], 2);
    u32 frames = group->mAnimations[0].mTransform->GetFrameSize();
    f32 speed = group->mSpeed;
    return frames / group->mAnimations[0].mSpeed / speed;
}

// TextUpDownValueControl::setBorderColors
void TextUpDownValueControl_setBorderColours_80640F74(TextUpDownValueControl* self, ColorS16 first, ColorS16 second) {
    setPaneColors(self->fuchiPane, first, second);
}

// TextUpDownValueControl::setBaseColor
void TextUpDownValueControl_setColor_BaseColours_80641028(TextUpDownValueControl* self, ColorS16 color) {
    setPaneColors(self->colorPane, color, color);
}
}

static const char textSelectGroup[] __attribute__((aligned(4))) = "Select";
static const char textFree[] __attribute__((aligned(4))) = "Free";
static const char textFreeToSelect[] __attribute__((aligned(4))) = "FreeToSelect";
static const char textSelect[] __attribute__((aligned(4))) = "Select";
static const char textSelectToFree[] __attribute__((aligned(4))) = "SelectToFree";
static const char textSelectInGroup[] __attribute__((aligned(4))) = "SelectIn";
static const char textSelectIn[] __attribute__((aligned(4))) = "SelectIn";
static const char textSelectStop[] __attribute__((aligned(4))) = "SelectStop";
static const char textOkGroup[] __attribute__((aligned(4))) = "OK";
static const char textOk[] __attribute__((aligned(4))) = "OK";
static const char textOkStop[] __attribute__((aligned(4))) = "OKStop";
static const char textSlideGroup[] __attribute__((aligned(4))) = "Slide";
static const char textHide[] __attribute__((aligned(4))) = "Hide";
static const char textSlideInFromRight[] __attribute__((aligned(4))) = "SlideInFromRight";
static const char textSlideInFromLeft[] __attribute__((aligned(4))) = "SlideInFromLeft";
static const char textShow[] __attribute__((aligned(4))) = "Show";
static const char textSlideOutToRight[] __attribute__((aligned(4))) = "SlideOutToRight";
static const char textSlideOutToLeft[] __attribute__((aligned(4))) = "SlideOutToLeft";

extern "C" {
const char* lbl_1_data_C5A8[] = {
    textSelectGroup, textFree, textFreeToSelect, textSelect, textSelectToFree, 0,
    textSelectInGroup, textSelectIn, textSelectStop, 0,
    textOkGroup, textOk, textOkStop, 0,
    textSlideGroup, textHide, textSlideInFromRight, textSlideInFromLeft, textShow, textSlideOutToRight, textSlideOutToLeft, 0,
    0,
};

HandlerFunctionWords lbl_1_data_C604 = {0, -1, (void*)UpDownControlOld_9};
HandlerFunctionWords lbl_1_data_C610 = {0, -1, (void*)UpDownControlOld_11};
HandlerFunctionWords lbl_1_data_C61C = {0, -1, (void*)UpDownControlOld_13};
HandlerFunctionWords lbl_1_data_C628 = {0, -1, (void*)UpDownControlOld_14};
HandlerFunctionWords lbl_1_data_C634 = {0, -1, (void*)UpDownControlOld_15};
HandlerFunctionWords lbl_1_data_C640 = {0, -1, (void*)UpDownControlOld_16};
HandlerFunctionWords lbl_1_data_C64C = {0, -1, (void*)UpDownControlOld_17};

// UpDownText::getTypeName
const char* TextControl_getTypeName() {
    return "TextUpDownValueControl::TextControl";
}

// UpDownText constructor
UpDownText* TextControl_construct(UpDownText* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C860;
    return self;
}

// UpDownText destructor
UpDownText* TextControl_destroy(UpDownText* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// UpDownText::load
void TextControl_load(UpDownText* self, const char* folder, const char* file, const char* variant) {
    loadText(self, folder, file, variant);
}

// UpDownText::onUpdate
void TextControl_initSelf(UpDownText* self) {
    UI::AnimationGroup* group = getAnimationGroup(self, 3);
    if (!group->mIsActive) {
        switch (group->mCurAnimation) {
        case 1:
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            getAnimationGroup(self, 1)->playAnimationAtFrame(0, 0.0f);
            break;
        case 4:
        case 5:
            group->playAnimationAtFrame(0, 0.0f);
            self->resetMsg();
            break;
        }
    }
}

// UpDownText::initSelected
void fn_1_130EE4(UpDownText* self, bool isSelected) {
    UI::AnimationGroup* group = getAnimationGroup(self, 0);
    if (isSelected) {
        group->playAnimationAtFrame(2, 0.0f);
    } else {
        group->playAnimationAtFrame(0, 0.0f);
    }
}

// UpDownText::setSelected
__declspec(noinline) void TextControl_toggleState(UpDownText* self, bool isSelected) {
    UI::AnimationGroup* group = getAnimationGroup(self, 0);
    if (isSelected) {
        switch (group->mCurAnimation) {
        case 0:
            group->playAnimationAtFrame(1, 0.0f);
            break;
        case 3:
            group->playAnimationAtFrame(1, getRemainingPart(group));
            break;
        }
        getAnimationGroup(self, 1)->playAnimationAtFrame(0, 0.0f);
    } else {
        switch (group->mCurAnimation) {
        case 1:
            group->playAnimationAtFrame(3, getRemainingPart(group));
            break;
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            break;
        }
    }
}
}

static const char oldSelectGroup[] __attribute__((aligned(4))) = "Select";
static const char oldFree[] __attribute__((aligned(4))) = "Free";
static const char oldFreeToSelect[] __attribute__((aligned(4))) = "FreeToSelect";
static const char oldSelect[] __attribute__((aligned(4))) = "Select";
static const char oldSelectToFree[] __attribute__((aligned(4))) = "SelectToFree";
static const char oldNextFocusGroup[] __attribute__((aligned(4))) = "NextButtonFocus";
static const char oldNextFocusNo[] __attribute__((aligned(4))) = "NextButtonFocusNo";
static const char oldNextFocusIn[] __attribute__((aligned(4))) = "NextButtonFocusIn";
static const char oldNextFocusExist[] __attribute__((aligned(4))) = "NextButtonFocusExist";
static const char oldNextFocusOut[24] __attribute__((aligned(4))) = "NextButtonFocusOut";
static const char oldPrevFocusGroup[] __attribute__((aligned(4))) = "PrevButtonFocus";
static const char oldPrevFocusNo[] __attribute__((aligned(4))) = "PrevButtonFocusNo";
static const char oldPrevFocusIn[] __attribute__((aligned(4))) = "PrevButtonFocusIn";
static const char oldPrevFocusExist[] __attribute__((aligned(4))) = "PrevButtonFocusExist";
static const char oldPrevFocusOut[] __attribute__((aligned(4))) = "PrevButtonFocusOut";
static const char oldNextOkGroup[] __attribute__((aligned(4))) = "NextButtonOK";
static const char oldNextOk[] __attribute__((aligned(4))) = "NextButtonOK";
static const char oldNextOkStop[] __attribute__((aligned(4))) = "NextButtonOKStop";
static const char oldPrevOkGroup[] __attribute__((aligned(4))) = "PrevButtonOK";
static const char oldPrevOk[] __attribute__((aligned(4))) = "PrevButtonOK";
static const char oldPrevOkStop[20] __attribute__((aligned(4))) = "PrevButtonOKStop";

extern "C" {
const char* lbl_1_data_C658[] = {
    oldSelectGroup, oldFree, oldFreeToSelect, oldSelect, oldSelectToFree, 0,
    oldNextFocusGroup, oldNextFocusNo, oldNextFocusIn, oldNextFocusExist, oldNextFocusOut, 0,
    oldPrevFocusGroup, oldPrevFocusNo, oldPrevFocusIn, oldPrevFocusExist, oldPrevFocusOut, 0,
    oldNextOkGroup, oldNextOk, oldNextOkStop, 0,
    oldPrevOkGroup, oldPrevOk, oldPrevOkStop, 0,
    0,
};

HandlerFunctionWords lbl_1_data_C6C4 = {0, -1, (void*)UpDownControlOld_9};
HandlerFunctionWords lbl_1_data_C6D0 = {0, -1, (void*)UpDownControlOld_11};
HandlerFunctionWords lbl_1_data_C6DC = {0, -1, (void*)UpDownControlOld_13};
HandlerFunctionWords lbl_1_data_C6E8 = {0, -1, (void*)UpDownControlOld_14};
HandlerFunctionWords lbl_1_data_C6F4 = {0, -1, (void*)UpDownControlOld_15};
HandlerFunctionWords lbl_1_data_C700 = {0, -1, (void*)UpDownControlOld_16};
HandlerFunctionWords lbl_1_data_C70C = {0, -1, (void*)UpDownControlOld_17};
}

// The constructor of the older control again, as it is built into the one of its text version.
static inline void constructOldControl(UpDownControlOld* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C76C;
    new (&self->manipulator) UI::ControlManipulator();
    constructHandler(&self->selectHandler, lbl_1_data_C7C0, self, lbl_1_data_C6C4);
    constructHandler(&self->deselectHandler, lbl_1_data_C7C0, self, lbl_1_data_C6D0);
    constructHandler(&self->childSelectHandler, lbl_1_data_C7C0, self, lbl_1_data_C6DC);
    constructHandler(&self->childDeselectHandler, lbl_1_data_C7C0, self, lbl_1_data_C6E8);
    constructHandler(&self->rightHandler, lbl_1_data_C7C0, self, lbl_1_data_C6F4);
    constructHandler(&self->leftHandler, lbl_1_data_C7C0, self, lbl_1_data_C700);
    constructHandler(&self->clickHandler, lbl_1_data_C7C0, self, lbl_1_data_C70C);
    self->players = 1;
    self->option = 0;
    self->optionCount = 1;
}

extern "C" {
// UpDownControlOld::getTypeName
const char* UpDownControlOld_getTypeName() {
    return "UpDownControlOld";
}

// UpDownControlOld constructor
UpDownControlOld* UpDownControlOld_ct(UpDownControlOld* self) {
    new (static_cast<UI::LayoutUIControl*>(self)) UI::LayoutUIControl();
    *(void**)self = lbl_1_data_C76C;
    new (&self->manipulator) UI::ControlManipulator();
    constructHandler(&self->selectHandler, lbl_1_data_C7C0, self, lbl_1_data_C604);
    constructHandler(&self->deselectHandler, lbl_1_data_C7C0, self, lbl_1_data_C610);
    constructHandler(&self->childSelectHandler, lbl_1_data_C7C0, self, lbl_1_data_C61C);
    constructHandler(&self->childDeselectHandler, lbl_1_data_C7C0, self, lbl_1_data_C628);
    constructHandler(&self->rightHandler, lbl_1_data_C7C0, self, lbl_1_data_C634);
    constructHandler(&self->leftHandler, lbl_1_data_C7C0, self, lbl_1_data_C640);
    constructHandler(&self->clickHandler, lbl_1_data_C7C0, self, lbl_1_data_C64C);
    self->players = 1;
    self->option = 0;
    self->optionCount = 1;
    return self;
}

// UpDownControlOld destructor
UpDownControlOld* UpDownControlOld_3(UpDownControlOld* self, s32 shouldDelete) {
    if (self != 0) {
        self->manipulator.UI::ControlManipulator::~ControlManipulator();
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
}

static inline void loadOldLayout(UpDownControlOld* self, const char* folder, const char* file, const char* variant) {
    UI::ControlLoader loader(self);
    loader.load(folder, file, variant, lbl_1_data_C658);
}

extern "C" {
// UpDownControlOld::load
void UpDownControlOld_4(UpDownControlOld* self, s32 direction, s32 optionCount, const char* folder, const char* file, const char* variant, u32 players, bool arg) {
    self->optionCount = optionCount;
    self->option = 0;
    self->players = players;
    loadOldLayout(self, folder, file, variant);
    self->manipulator.mBoundingBox.mTouchPane = castPaneLocal(self, "BaseBounding");
    self->manipulator.mBoundingBox.mOnSelectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->selectHandler);
    self->manipulator.mBoundingBox.mOnDeselectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->deselectHandler);
    self->manipulator.init(2, arg, false);
    self->manipulator.mChildrenControlsBoundingBoxArray[0].mTouchPane = castPane(self, "NextBounding");
    self->manipulator.mChildrenControlsBoundingBoxArray[0].mOnSelectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->childSelectHandler);
    self->manipulator.mChildrenControlsBoundingBoxArray[0].mOnDeselectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->childDeselectHandler);
    self->manipulator.mChildrenControlsBoundingBoxArray[1].mTouchPane = castTo<nw4r::lyt::Pane>(getPane(&self->mLayout, "PrevBounding"), &nw4r::lyt::Bounding::typeInfo);
    self->manipulator.mChildrenControlsBoundingBoxArray[1].mOnSelectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->childSelectHandler);
    self->manipulator.mChildrenControlsBoundingBoxArray[1].mOnDeselectControlHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, u32, u32>*>(&self->childDeselectHandler);
    if (direction == 0) {
        ControlInputManager_setHandler(&self->manipulator, 3, &self->rightHandler, true);
        ControlInputManager_setHandler(&self->manipulator, 4, &self->leftHandler, true);
    } else {
        ControlInputManager_setHandler(&self->manipulator, 6, &self->rightHandler, true);
        ControlInputManager_setHandler(&self->manipulator, 5, &self->leftHandler, true);
    }
    ControlInputManager_setHandler(&self->manipulator, 0, &self->clickHandler, true);
    self->manipulator.setEnabledHudSlots(self->players);
    castTo<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo)->addControlManipulator(&self->manipulator);
}

// UpDownControlOld::setChangeHandler
void UpDownControlOld_5(UpDownControlOld* self, UpDownOldHandler* handler) {
    self->changeHandler = handler;
}

// Show the control as already selected by a player.
void UpDownControlOld_6(UpDownControlOld* self, u32 player) {
    castTo<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo)->setControlManipulator(player, self->manipulator, -1);
    getAnimationGroup(self, 0)->playAnimationAtFrame(2, 0.0f);
}

// UpDownControlOld::init
void UpDownControlOld_7(UpDownControlOld* self) {
    self->UI::LayoutUIControl::init();
    UI::ControlsManipulatorManager* manager = castTo<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo);
    bool isSelected = false;
    for (s32 i = 0; i < 5; i++) {
        if (manager->mHolders[i].mCurManipulator == &self->manipulator) {
            isSelected = true;
            break;
        }
    }
    if (isSelected) {
        getAnimationGroup(self, 0)->playAnimationAtFrame(2, 0.0f);
    } else {
        getAnimationGroup(self, 0)->playAnimationAtFrame(0, 0.0f);
    }
    getAnimationGroup(self, 1)->playAnimationAtFrame(0, 0.0f);
    getAnimationGroup(self, 2)->playAnimationAtFrame(0, 0.0f);
    getAnimationGroup(self, 3)->playAnimationAtFrame(1, 0.0f);
    getAnimationGroup(self, 4)->playAnimationAtFrame(1, 0.0f);
    self->manipulator.setEnabledHudSlots(self->players);
}

// UpDownControlOld::update
void UpDownControlOld_8(UpDownControlOld* self) {
    self->UI::LayoutUIControl::update();
}

// UpDownControlOld::selectInitial
void fn_1_1318DC(UpDownControlOld* self, s32 option) {
    self->setOption(option);
}

// UpDownControlOld::setOption
void fn_1_1318EC(UpDownControlOld* self, s32 option) {
    self->option = option;
}

// UpDownControlOld::handleSelect
void UpDownControlOld_9(UpDownControlOld* self, u32 player) {
    UI::AnimationGroup* group = getAnimationGroup(self, 0);
    switch (group->mCurAnimation) {
    case 0:
        group->playAnimationAtFrame(1, 0.0f);
        break;
    case 3:
        group->playAnimationAtPercent(1, getRemainingPart(group));
        break;
    }
    self->onSelect(player);
}

// UpDownControlOld::onSelect
void UpDownControlOld_10(UpDownControlOld* self, u32 player) {
}

// UpDownControlOld::handleDeselect
void UpDownControlOld_11(UpDownControlOld* self, s32 player) {
    if (!isManipulatorSelectedByOther(castTo<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo), &self->manipulator, player)) {
        UI::AnimationGroup* group = getAnimationGroup(self, 0);
        switch (group->mCurAnimation) {
        case 1:
            group->playAnimationAtPercent(3, getRemainingPart(group));
            break;
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            break;
        }
    }
    self->onDeselect(player);
}

// UpDownControlOld::onDeselect
void UpDownControlOld_12(UpDownControlOld* self, u32 player) {
}

// UpDownControlOld::handleChildSelect
void UpDownControlOld_13(UpDownControlOld* self, u32 player, s32 child) {
    UI::AnimationGroup* group = 0;
    switch (child) {
    case 0:
        group = getAnimationGroup(self, 1);
        break;
    case 1:
        group = getAnimationGroup(self, 2);
        break;
    }
    switch (group->mCurAnimation) {
    case 0:
        group->playAnimationAtFrame(1, 0.0f);
        break;
    case 3:
        group->playAnimationAtPercent(1, getRemainingPart(group));
        break;
    }
}

// UpDownControlOld::handleChildDeselect
void UpDownControlOld_14(UpDownControlOld* self, s32 player, s32 child) {
    if (!isManipulatorChildSelectedByOther(castTo<UI::ControlsManipulatorManager>(self->mParentGroup->getPage()->mManipulatorManager, &UI::ControlsManipulatorManager::typeInfo), &self->manipulator, player, child)) {
        UI::AnimationGroup* group = 0;
        switch (child) {
        case 0:
            group = getAnimationGroup(self, 1);
            break;
        case 1:
            group = getAnimationGroup(self, 2);
            break;
        }
        switch (group->mCurAnimation) {
        case 1:
            group->playAnimationAtPercent(3, getRemainingPart(group));
            break;
        case 2:
            group->playAnimationAtFrame(3, 0.0f);
            break;
        }
    }
}

// UpDownControlOld::handleRight
void UpDownControlOld_15(UpDownControlOld* self, u32 player) {
    selectNextOld(self, player);
}

// UpDownControlOld::handleLeft
void UpDownControlOld_16(UpDownControlOld* self, u32 player) {
    selectPreviousOld(self, player);
}

// UpDownControlOld::handleClick
void UpDownControlOld_17(UpDownControlOld* self, u32 player, s32 child) {
    switch (child) {
    case 0:
        selectNextOld(self, player);
        break;
    case 1:
        selectPreviousOld(self, player);
        break;
    }
}

// UpDownControlOld::selectNext
void UpDownControlOld_18(UpDownControlOld* self, u32 player) {
    selectNextOld(self, player);
}

// UpDownControlOld::onRight
void UpDownControlOld_19(UpDownControlOld* self, u32 player) {
}

// UpDownControlOld::selectPrevious
void UpDownControlOld_20(UpDownControlOld* self, u32 player) {
    selectPreviousOld(self, player);
}

// UpDownControlOld::onLeft
void UpDownControlOld_21(UpDownControlOld* self, u32 player) {
}

// TextUpDownControlOld::getTypeName
const char* TextUpDownControlOld_getTypeName() {
    return "TextUpDownControlOld";
}

// TextUpDownControlOld constructor
TextUpDownControlOld* TextUpDownControlOld_ct(TextUpDownControlOld* self) {
    constructOldControl(self);
    *(void**)self = lbl_1_data_C718;
    return self;
}

// TextUpDownControlOld destructor
TextUpDownControlOld* TextUpDownControlOld_3(TextUpDownControlOld* self, s32 shouldDelete) {
    if (self != 0) {
        if (self != 0) {
            self->manipulator.UI::ControlManipulator::~ControlManipulator();
            __dt__Q22UI15LayoutUIControlFv(self, 0);
        }
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// TextUpDownControlOld::setTextPane
void TextUpDownControlOld_4(TextUpDownControlOld* self, const char* name) {
    self->textPane = self->mLayout.getTextPaneHandlerByName(name);
}

// TextUpDownControlOld::setOption
void fn_1_1325A8(TextUpDownControlOld* self, s32 option) {
    self->option = option;
}

// TextUpDownControlOld::setFirstMessage
void fn_1_1325B0(TextUpDownControlOld* self, u32 message) {
    self->firstMessage = message;
}

// UpDownControlOld::onLoad
void fn_1_1325B8(UpDownControlOld* self) {
}

// TextUpDownControlOld::getTypeInfo
const void* fn_1_1325BC() {
    return &lbl_1_bss_47C4;
}

// UpDownControlOld::getTypeInfo
const void* fn_1_1325C8() {
    return &lbl_1_bss_47C0;
}

// TextUpDownValueControl::getTextControl
TextUpDownValueControl* TextUpDownValueControl_getTextControl_80642988(TextUpDownValueControl* self) {
    return self;
}

// TextUpDownValueControl::getTypeInfo
const void* TextUpDownValueControl_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47B8;
}

// UpDownText::getTypeInfo
const void* TextControl_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47BC;
}

// UpDownControl::vf40
void UpDownControl_func_0x40(UpDownControl* self) {
}

// UpDownControl::getTypeInfo
const void* UpDownControl_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47B0;
}

// UpDownButton::getTypeInfo
const void* UpDownButton_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47B4;
}

void TriggerPtmf_806429C0(ButtonHandlerCall* self, void* player, u32 child) {
    (self->subject->*(self->function))(player, child);
}

void TriggerPtmf_806429F0(ButtonHandlerCall* self, void* player, u32 child) {
    (self->subject->*(self->function))(player, child);
}

void* lbl_1_data_C718[] = {
    0, 0, (void*)TextUpDownControlOld_3, (void*)UpDownControlOld_7,
    (void*)UpDownControlOld_8, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)fn_1_1325BC, (void*)TextUpDownControlOld_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, (void*)fn_1_1325B8,
    (void*)UpDownControlOld_10, (void*)UpDownControlOld_12, (void*)UpDownControlOld_19, (void*)UpDownControlOld_21,
    (void*)fn_1_1325A8,
};

void* lbl_1_data_C76C[] = {
    0, 0, (void*)UpDownControlOld_3, (void*)UpDownControlOld_7,
    (void*)UpDownControlOld_8, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)fn_1_1325C8, (void*)UpDownControlOld_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, (void*)fn_1_1325B8,
    (void*)UpDownControlOld_10, (void*)UpDownControlOld_12, (void*)UpDownControlOld_19, (void*)UpDownControlOld_21,
    (void*)fn_1_1318EC,
};

void* lbl_1_data_C7C0[] = {
    0, 0, (void*)TriggerPtmf_806429C0,
};

void* lbl_1_data_C7CC[] = {
    0, 0, (void*)__dt__Q22UI22TextUpDownValueControlFv, (void*)TextUpDownValueControl_init,
    (void*)TextUpDownValueControl_update, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)TextUpDownValueControl_GetRuntimeTypeInfo, (void*)TextUpDownValueControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, 0,
    0, (void*)TextUpDownValueControl_getTextControl_80642A98, (void*)TextUpDownValueControl_initText_80642A90, (void*)TextUpDownValueControl_onSelect_80642A88,
    (void*)TextUpDownValueControl_setMessage, (void*)TextUpDownValueControl_setMessageAnimated_80642A78, (void*)TextUpDownValueControl_onClick_80642A70, (void*)TextUpDownValueControl_animate,
    (void*)TextUpDownValueControl_get3rdAnimStartFrame_80642A60, (void*)TextUpDownValueControl_setBorderColours_80642A58, (void*)TextUpDownValueControl_setColor_BaseColours_80642A50, (void*)TextUpDownValueControl_getTextControl_80642988,
    (void*)TextUpDownValueControl_initText_80640AA0, (void*)TextUpDownValueControl_onSelect_80640B68, (void*)fn_1_130928, (void*)TextUpDownValueControl_setMessageAnimated_80640D0C,
    (void*)TextUpDownValueControl_onClick_80640DFC, (void*)TextUpDownValueControl_isOKStop, (void*)TextUpDownValueControl_get3rdAnimStartFrame_80640F00, (void*)TextUpDownValueControl_setBorderColours_80640F74,
    (void*)TextUpDownValueControl_setColor_BaseColours_80641028,
};

void* lbl_1_data_C860[] = {
    0, 0, (void*)TextControl_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)TextControl_initSelf,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)TextControl_GetRuntimeTypeInfo, (void*)TextControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
};

void* lbl_1_data_C89C[] = {
    0, 0, (void*)__dt__Q22UI13UpDownControlFv, (void*)UpDownControl_init,
    (void*)UpDownControl_calc, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)UpDownControl_GetRuntimeTypeInfo, (void*)UpDownControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, (void*)UpDownControl_onLoadingEnd,
    (void*)UpDownControl_func_0x40,
};

void* lbl_1_data_C8E0[] = {
    0, 0, (void*)UpDownButton_destroy, (void*)UpDownButton_init,
    (void*)UpDownButton_calc, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)UpDownButton_GetRuntimeTypeInfo, (void*)UpDownButton_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
};

void* lbl_1_data_C91C[] = {
    0, 0, (void*)TriggerPtmf_806429F0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0,
};

char lbl_1_data_C968[] = "touch";

TypeInfo lbl_1_bss_47B0(&UI::LayoutUIControl::typeInfo);
TypeInfo lbl_1_bss_47B4(&UI::LayoutUIControl::typeInfo);
TypeInfo lbl_1_bss_47B8(&UI::LayoutUIControl::typeInfo);
TypeInfo lbl_1_bss_47BC(&UI::LayoutUIControl::typeInfo);
TypeInfo lbl_1_bss_47C0(&UI::LayoutUIControl::typeInfo);
TypeInfo lbl_1_bss_47C4(&lbl_1_bss_47C0);
}
