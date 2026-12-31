// A row of buttons of which one is chosen, for example the engine class or yes and no in the settings.
// Class layout adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>

#define ALIGNED __attribute__((aligned(4)))
namespace UI {

// Aligned to a word, so that it is copied in words and not in halfwords.
struct Color : public GXColorS10 {} __attribute__((aligned(4)));

class RadioButtonControl : public LayoutUIControl {
public:
    // Passes what the manipulator reports to a member function of the row.
    struct ManipulatorHandler : public PtmfHolderBase_2A<void, u32, u32> {
        typedef void (RadioButtonControl::*Function)(u32, u32);
        ManipulatorHandler(RadioButtonControl* subject, Function function) : mSubject(subject), mFunction(function) {}
        void operator()(u32 hudSlotId, u32 childId) const override { (mSubject->*mFunction)(hudSlotId, childId); }

        RadioButtonControl* mSubject; // 0x4
        Function mFunction;           // 0x8
    }; // 0x14

    class OptionButton : public LayoutUIControl {
    public:
        OptionButton();
        ~OptionButton() override;
        void init() override;
        void update() override;
        NW4R_UT_RTTI_DECL(OptionButton);
        const char* getTypeName() const override;

        void load(const char* folderName, const char* ctrName, const char* variant);
        RadioButtonControl* getRadioButtonControl();
        void setChosen(bool isChosen);          // at once
        void setChosenAnimated(bool isChosen);
        void setSelected(bool isSelected);      // at once
        void setSelectedAnimated(bool isSelected);
        void setBorderColors(Color primary, Color secondary);
        void setBaseColor(Color color);

        struct AnimationNames {
            const char* names[24];
        } __attribute__((aligned(8)));
        static AnimationNames sAnimations;

        nw4r::lyt::Pane* mFuchiPattern; // 0x174
        nw4r::lyt::Pane* mColorBase;    // 0x178
    }; // 0x17c

    // Called for this row; the second one also gets the number of a button.
    struct Handler {
        virtual void operator()(RadioButtonControl& control, u32 hudSlotId) const = 0;
    };
    struct ButtonHandler {
        virtual void operator()(RadioButtonControl& control, u32 hudSlotId, s32 button) const = 0;
    };

    RadioButtonControl();
    ~RadioButtonControl() override;
    void init() override;
    void update() override;
    NW4R_UT_RTTI_DECL(RadioButtonControl);
    const char* getTypeName() const override;
    virtual void onLoad();
    virtual void vf40() {}

    void load(s32 buttonCount, s32 chosenButton, const char* folderName, const char* ctrName, const char* variant,
        const char* buttonCtrName, const char** buttonVariants, u32 localPlayerBitfield, bool r9, bool inaccessible);
    void setOnClickHandler(const ButtonHandler& handler);
    void setOnSelectHandler(const Handler& handler);
    void setOnDeselectHandler(const Handler& handler);
    void setOnChangeHandler(const ButtonHandler& handler);
    void selectInitial(u32 hudSlotId);
    void select(u32 hudSlotId);
    void setPlayerBitfield(u32 bitField);
    void setChosenButton(s32 button); // at once
    void setChosenButtonAnimated(s32 button);

    void handleSelect(u32 hudSlotId, u32 childId);
    void handleDeselect(u32 hudSlotId, u32 childId);
    void handleButtonSelect(u32 hudSlotId, u32 childId);
    void handleClick(u32 hudSlotId, u32 childId);
    void handleRightPress(u32 hudSlotId, u32 childId);
    void handleLeftPress(u32 hudSlotId, u32 childId);

    static const char* sAnimations[];

    ManipulatorHandler mOnSelectHandlerObj;       // 0x174
    ManipulatorHandler mOnDeselectHandlerObj;     // 0x188
    ManipulatorHandler mOnButtonSelectHandlerObj; // 0x19c: only possible with the pointer
    ManipulatorHandler mOnClickHandlerObj;        // 0x1b0
    ManipulatorHandler mOnRightPressHandlerObj;   // 0x1c4
    ManipulatorHandler mOnLeftPressHandlerObj;    // 0x1d8
    u32 mLocalPlayerBitfield;                     // 0x1ec
    const ButtonHandler* mOnClickHandler;         // 0x1f0
    const Handler* mOnSelectHandler;              // 0x1f4
    const Handler* mOnDeselectHandler;            // 0x1f8
    const ButtonHandler* mOnChangeHandler;        // 0x1fc
    s32 mButtonCount;                             // 0x200
    s32 mChosenButton;                            // 0x204
    s32 mSelectedButton;                          // 0x208: -1 while nobody is on the row
    s32 mId;                                      // 0x20c
    ControlManipulator mManipulator;              // 0x210
    OptionButton* mButtons;                       // 0x294
}; // 0x298

enum {
    ANIMATION_GROUP_SELECT = 0,
    ANIMATION_GROUP_SELECT_IN = 1,
};

enum {
    BUTTON_ANIMATION_GROUP_LOOP = 0,
    BUTTON_ANIMATION_GROUP_SELECT = 1,
    BUTTON_ANIMATION_GROUP_SELECT_IN = 2,
    BUTTON_ANIMATION_GROUP_OK = 3,
    BUTTON_ANIMATION_GROUP_CHOICE = 4,
};

// The animations of the groups Select and Choice.
enum {
    ANIMATION_OFF = 0,
    ANIMATION_OFF_TO_ON = 1,
    ANIMATION_ON = 2,
    ANIMATION_ON_TO_OFF = 3,
};

enum {
    SOUND_ID_SELECT_ROW = 9,
    SOUND_ID_SELECT_BUTTON = 10,
    SOUND_ID_CLICK = 11,
};

// The names of the animation groups, each followed by its animations.
static const char sSelectGroup[] ALIGNED = "Select";
static const char sFree[] ALIGNED = "Free";
static const char sFreeToSelect[] ALIGNED = "FreeToSelect";
static const char sSelect[] ALIGNED = "Select";
static const char sSelectToFree[] ALIGNED = "SelectToFree";
static const char sSelectInGroup[] ALIGNED = "SelectIn";
static const char sSelectIn[] ALIGNED = "SelectIn";
static const char sSelectStop[] ALIGNED = "SelectStop";
const char* RadioButtonControl::sAnimations[] = {
    sSelectGroup, sFree, sFreeToSelect, sSelect, sSelectToFree, nullptr,
    sSelectInGroup, sSelectIn, sSelectStop, nullptr,
    nullptr,
};

static inline AnimationGroup& getAnimationGroup(UIAnimator& animator, u32 groupId) {
    return animator.getAnimationGroupById(groupId);
}

inline nw4r::lyt::Bounding* getButtonTouchPane(LayoutUIControl& control) {
    return dynamicCast<nw4r::lyt::Bounding>(control.getPaneByName("touch"));
}

const char* RadioButtonControl::getTypeName() const { return "RadioButtonControl"; }

RadioButtonControl::RadioButtonControl()
    : mOnSelectHandlerObj(this, &RadioButtonControl::handleSelect),
      mOnDeselectHandlerObj(this, &RadioButtonControl::handleDeselect),
      mOnButtonSelectHandlerObj(this, &RadioButtonControl::handleButtonSelect),
      mOnClickHandlerObj(this, &RadioButtonControl::handleClick),
      mOnRightPressHandlerObj(this, &RadioButtonControl::handleRightPress),
      mOnLeftPressHandlerObj(this, &RadioButtonControl::handleLeftPress),
      mLocalPlayerBitfield(1), mOnClickHandler(nullptr), mOnSelectHandler(nullptr), mOnDeselectHandler(nullptr),
      mOnChangeHandler(nullptr), mButtonCount(0), mChosenButton(-1), mSelectedButton(-1), mId(0) {}

RadioButtonControl::~RadioButtonControl() { delete[] mButtons; }

void RadioButtonControl::load(s32 buttonCount, s32 chosenButton, const char* folderName, const char* ctrName,
    const char* variant, const char* buttonCtrName, const char** buttonVariants, u32 localPlayerBitfield, bool r9,
    bool inaccessible) {
    mButtonCount = buttonCount;
    mChosenButton = chosenButton;
    mSelectedButton = -1;
    mButtons = new OptionButton[buttonCount];
    mLocalPlayerBitfield = localPlayerBitfield;
    initControlGroup(mButtonCount);
    for (s32 i = 0; i < mButtonCount; i++) {
        addControl(i, &mButtons[i]);
        mButtons[i].load(folderName, buttonCtrName, buttonVariants[i]);
        mButtons[i].setChosen(i == mChosenButton);
    }
    {
        ControlLoader loader(this);
        loader.load(folderName, ctrName, variant, sAnimations);
    }
    mManipulator.init(buttonCount, r9, inaccessible);
    mManipulator.mBoundingBox.mTouchPane = dynamicCast<nw4r::lyt::Bounding>(getPaneByName("touch"));
    mManipulator.mBoundingBox.mOnSelectControlHandler = &mOnSelectHandlerObj;
    mManipulator.mBoundingBox.mOnDeselectControlHandler = &mOnDeselectHandlerObj;
    for (s32 i = 0; i < buttonCount; i++) {
        mManipulator.mChildrenControlsBoundingBoxArray[i].mTouchPane = getButtonTouchPane(mButtons[i]);
        mManipulator.mChildrenControlsBoundingBoxArray[i].mOnSelectControlHandler = &mOnButtonSelectHandlerObj;
    }
    mManipulator.setAction(FORWARD_PRESS, mOnClickHandlerObj, false);
    mManipulator.setAction(RIGHT_PRESS, mOnRightPressHandlerObj, true);
    mManipulator.setAction(LEFT_PRESS, mOnLeftPressHandlerObj, true);
    mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
    dynamicCast<ControlsManipulatorManager>(getPage()->mManipulatorManager)->addControlManipulator(&mManipulator);
    onLoad();
}

void RadioButtonControl::onLoad() {}

void RadioButtonControl::setOnClickHandler(const ButtonHandler& handler) { mOnClickHandler = &handler; }

void RadioButtonControl::setOnSelectHandler(const Handler& handler) { mOnSelectHandler = &handler; }

void RadioButtonControl::setOnDeselectHandler(const Handler& handler) { mOnDeselectHandler = &handler; }

void RadioButtonControl::setOnChangeHandler(const ButtonHandler& handler) { mOnChangeHandler = &handler; }

void RadioButtonControl::selectInitial(u32 hudSlotId) {
    mManipulator.mParentManager->setControlManipulator(hudSlotId, mManipulator, -1);
    getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT).playAnimationAtFrame(ANIMATION_ON, 0.0f);
    mSelectedButton = mChosenButton;
    mButtons[mSelectedButton].setSelected(true);
}

void RadioButtonControl::select(u32 hudSlotId) {
    mManipulator.mParentManager->setChildControlManipulator(hudSlotId, mManipulator, -1);
}

void RadioButtonControl::setPlayerBitfield(u32 bitField) {
    mLocalPlayerBitfield = bitField;
    mManipulator.setEnabledHudSlots(bitField);
}

void RadioButtonControl::setChosenButton(s32 button) {
    if (button != mChosenButton) {
        mButtons[mChosenButton].setChosen(false);
        mChosenButton = button;
        mButtons[button].setChosen(true);
    }
}

void RadioButtonControl::setChosenButtonAnimated(s32 button) {
    if (button != mChosenButton) {
        mButtons[mChosenButton].setChosenAnimated(false);
        mChosenButton = button;
    }
    mButtons[mChosenButton].setChosenAnimated(true);
}

void RadioButtonControl::init() {
    LayoutUIControl::init();
    ControlsManipulatorManager* manager = mManipulator.mParentManager;
    bool isSelected = false;
    for (int i = 0; i < 5; i++) {
        if (manager->mHolders[i].mCurManipulator == &mManipulator) {
            isSelected = true;
            break;
        }
    }
    if (isSelected) {
        getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT).playAnimationAtFrame(ANIMATION_ON, 0.0f);
    } else {
        getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT).playAnimationAtFrame(ANIMATION_OFF, 0.0f);
    }
    getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(1, 0.0f);
    if (isSelected) {
        mSelectedButton = mChosenButton;
    } else {
        mSelectedButton = -1;
    }
    for (s32 i = 0; i < mButtonCount; i++) {
        mButtons[i].setChosen(i == mChosenButton);
        mButtons[i].setSelected(i == mSelectedButton);
    }
    mManipulator.setEnabledHudSlots(mLocalPlayerBitfield);
}

void RadioButtonControl::update() {
    LayoutUIControl::update();
    if (getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT).mCurAnimation != ANIMATION_OFF) {
        mDrawPriority = sSelectedDrawPriority;
    } else {
        mDrawPriority = sDefaultDrawPriority;
    }
    Color primary;
    Color secondary;
    mManipulator.getHudColor(&primary, &secondary);
    for (s32 i = 0; i < mButtonCount; i++) {
        mButtons[i].setBorderColors(primary, secondary);
    }
    Color color;
    mManipulator.getHudColorSingle(&color);
    for (s32 i = 0; i < mButtonCount; i++) {
        mButtons[i].setBaseColor(color);
    }
}

void RadioButtonControl::handleSelect(u32 hudSlotId, u32 childId) {
    AnimationGroup& group = getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT);
    switch (group.mCurAnimation) {
    case ANIMATION_OFF:
        group.playAnimationAtFrame(ANIMATION_OFF_TO_ON, 0.0f);
        break;
    case ANIMATION_ON_TO_OFF:
        group.playAnimationAtPercent(ANIMATION_OFF_TO_ON, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    }
    getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
    mSelectedButton = mChosenButton;
    mButtons[mSelectedButton].setSelectedAnimated(true);
    if (mOnSelectHandler != nullptr) {
        (*mOnSelectHandler)(*this, hudSlotId);
    }
    if (mOnChangeHandler != nullptr) {
        (*mOnChangeHandler)(*this, hudSlotId, mSelectedButton);
    }
    playSound(SOUND_ID_SELECT_ROW, hudSlotId);
}

void RadioButtonControl::handleDeselect(u32 hudSlotId, u32 childId) {
    AnimationGroup& group = getAnimationGroup(mAnimator, ANIMATION_GROUP_SELECT);
    switch (group.mCurAnimation) {
    case ANIMATION_OFF_TO_ON:
        group.playAnimationAtPercent(ANIMATION_ON_TO_OFF, 1.0f - group.getPercent(group.mCurAnimation));
        break;
    case ANIMATION_ON:
        group.playAnimationAtFrame(ANIMATION_ON_TO_OFF, 0.0f);
        break;
    }
    mButtons[mSelectedButton].setSelectedAnimated(false);
    mSelectedButton = -1;
    if (mOnChangeHandler != nullptr) {
        (*mOnChangeHandler)(*this, hudSlotId, -1);
    }
    if (mOnDeselectHandler != nullptr) {
        (*mOnDeselectHandler)(*this, hudSlotId);
    }
}

void RadioButtonControl::handleButtonSelect(u32 hudSlotId, u32 childId) {
    if (mSelectedButton == (s32)childId) {
        return;
    }
    if (mSelectedButton >= 0) {
        mButtons[mSelectedButton].setSelectedAnimated(false);
    }
    mSelectedButton = childId;
    mButtons[childId].setSelectedAnimated(true);
    if (mOnChangeHandler != nullptr) {
        (*mOnChangeHandler)(*this, hudSlotId, mSelectedButton);
    }
    playSound(SOUND_ID_SELECT_BUTTON, hudSlotId);
}

void RadioButtonControl::handleClick(u32 hudSlotId, u32 childId) {
    setChosenButtonAnimated(mSelectedButton);
    if (mOnClickHandler != nullptr) {
        (*mOnClickHandler)(*this, hudSlotId, mSelectedButton);
    }
    playSound(SOUND_ID_CLICK, hudSlotId);
}

void RadioButtonControl::handleRightPress(u32 hudSlotId, u32 childId) {
    mButtons[mSelectedButton].setSelectedAnimated(false);
    mSelectedButton++;
    if (mSelectedButton >= mButtonCount) {
        mSelectedButton = 0;
    }
    mButtons[mSelectedButton].setSelectedAnimated(true);
    if (mOnChangeHandler != nullptr) {
        (*mOnChangeHandler)(*this, hudSlotId, mSelectedButton);
    }
    playSound(SOUND_ID_SELECT_BUTTON, hudSlotId);
}

void RadioButtonControl::handleLeftPress(u32 hudSlotId, u32 childId) {
    mButtons[mSelectedButton].setSelectedAnimated(false);
    mSelectedButton--;
    if (mSelectedButton < 0) {
        mSelectedButton = mButtonCount - 1;
    }
    mButtons[mSelectedButton].setSelectedAnimated(true);
    if (mOnChangeHandler != nullptr) {
        (*mOnChangeHandler)(*this, hudSlotId, mSelectedButton);
    }
    playSound(SOUND_ID_SELECT_BUTTON, hudSlotId);
}

static const char sButtonLoopGroup[] ALIGNED = "Loop";
static const char sButtonLoop[] ALIGNED = "Loop";
static const char sButtonSelectGroup[] ALIGNED = "Select";
static const char sButtonFree[] ALIGNED = "Free";
static const char sButtonFreeToSelect[] ALIGNED = "FreeToSelect";
static const char sButtonSelect[] ALIGNED = "Select";
static const char sButtonSelectToFree[] ALIGNED = "SelectToFree";
static const char sButtonSelectInGroup[] ALIGNED = "SelectIn";
static const char sButtonSelectIn[] ALIGNED = "SelectIn";
static const char sButtonSelectStop[] ALIGNED = "SelectStop";
static const char sButtonOkGroup[] ALIGNED = "OK";
static const char sButtonOk[] ALIGNED = "OK";
static const char sButtonOkStop[] ALIGNED = "OKStop";
static const char sButtonChoiceGroup[] ALIGNED = "Choice";
static const char sButtonChoiceOff[] ALIGNED = "ChoiceOff";
static const char sButtonChoiceOffToOn[] ALIGNED = "ChoiceOffToOn";
static const char sButtonChoiceOn[] ALIGNED = "ChoiceOn";
static const char sButtonChoiceOnToOff[] ALIGNED = "ChoiceOnToOff";
RadioButtonControl::OptionButton::AnimationNames RadioButtonControl::OptionButton::sAnimations = {
    sButtonLoopGroup, sButtonLoop, nullptr,
    sButtonSelectGroup, sButtonFree, sButtonFreeToSelect, sButtonSelect, sButtonSelectToFree, nullptr,
    sButtonSelectInGroup, sButtonSelectIn, sButtonSelectStop, nullptr,
    sButtonOkGroup, sButtonOk, sButtonOkStop, nullptr,
    sButtonChoiceGroup, sButtonChoiceOff, sButtonChoiceOffToOn, sButtonChoiceOn, sButtonChoiceOnToOff, nullptr,
    nullptr,
};

const char* RadioButtonControl::OptionButton::getTypeName() const { return "RadioButtonControl::OptionButton"; }

RadioButtonControl::OptionButton::OptionButton() {}

RadioButtonControl::OptionButton::~OptionButton() {}

void RadioButtonControl::OptionButton::load(const char* folderName, const char* ctrName, const char* variant) {
    ControlLoader loader(this);
    loader.load(folderName, ctrName, variant, sAnimations.names);
    mFuchiPattern = getPaneByName("fuchi_pattern");
    mColorBase = getPaneByName("color_base");
}

void RadioButtonControl::OptionButton::init() {
    LayoutUIControl::init();
    getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 0.0f);
    getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(1, 0.0f);
    getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_OK).playAnimationAtFrame(1, 0.0f);
}

void RadioButtonControl::OptionButton::update() {
    LayoutUIControl::update();
    if (getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT).mCurAnimation != ANIMATION_OFF) {
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_LOOP).activate();
        mDrawPriority = sSelectedDrawPriority;
    } else {
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_LOOP).setActive(false);
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_LOOP).playAnimationAtFrameAndDisable(0, 30.0f);
        mDrawPriority = sDefaultDrawPriority;
    }
}

RadioButtonControl* RadioButtonControl::OptionButton::getRadioButtonControl() {
    LayoutUIControl* control = dynamicCast<LayoutUIControl>(mParentGroup->getParent());
    return dynamicCast<RadioButtonControl>(control);
}

void RadioButtonControl::OptionButton::setChosen(bool isChosen) {
    AnimationGroup& group = getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_CHOICE);
    if (isChosen) {
        group.playAnimationAtFrame(ANIMATION_ON, 0.0f);
    } else {
        group.playAnimationAtFrame(ANIMATION_OFF, 0.0f);
    }
}

void RadioButtonControl::OptionButton::setChosenAnimated(bool isChosen) {
    AnimationGroup& group = getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_CHOICE);
    if (isChosen) {
        switch (group.mCurAnimation) {
        case ANIMATION_OFF:
            group.playAnimationAtFrame(ANIMATION_OFF_TO_ON, 0.0f);
            break;
        case ANIMATION_ON_TO_OFF:
            group.playAnimationAtFrame(ANIMATION_OFF_TO_ON, 1.0f - group.getPercent(group.mCurAnimation));
            break;
        }
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
    } else {
        switch (group.mCurAnimation) {
        case ANIMATION_OFF_TO_ON:
            group.playAnimationAtFrame(ANIMATION_ON_TO_OFF, 1.0f - group.getPercent(group.mCurAnimation));
            break;
        case ANIMATION_ON:
            group.playAnimationAtFrame(ANIMATION_ON_TO_OFF, 0.0f);
            break;
        }
    }
}

void RadioButtonControl::OptionButton::setSelected(bool isSelected) {
    AnimationGroup& group = getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT);
    if (isSelected) {
        group.playAnimationAtFrame(ANIMATION_ON, 0.0f);
    } else {
        group.playAnimationAtFrame(ANIMATION_OFF, 0.0f);
    }
}

__declspec(noinline) void RadioButtonControl::OptionButton::setSelectedAnimated(bool isSelected) {
    AnimationGroup& group = getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT);
    if (isSelected) {
        switch (group.mCurAnimation) {
        case ANIMATION_OFF:
            group.playAnimationAtFrame(ANIMATION_OFF_TO_ON, 0.0f);
            break;
        case ANIMATION_ON_TO_OFF:
            group.playAnimationAtFrame(ANIMATION_OFF_TO_ON, 1.0f - group.getPercent(group.mCurAnimation));
            break;
        }
        getAnimationGroup(mAnimator, BUTTON_ANIMATION_GROUP_SELECT_IN).playAnimationAtFrame(0, 0.0f);
    } else {
        switch (group.mCurAnimation) {
        case ANIMATION_OFF_TO_ON:
            group.playAnimationAtFrame(ANIMATION_ON_TO_OFF, 1.0f - group.getPercent(group.mCurAnimation));
            break;
        case ANIMATION_ON:
            group.playAnimationAtFrame(ANIMATION_ON_TO_OFF, 0.0f);
            break;
        }
    }
}

void RadioButtonControl::OptionButton::setBorderColors(Color primary, Color secondary) {
    if (mFuchiPattern != nullptr) {
        mFuchiPattern->GetMaterial()->SetTevColor(0, primary);
        mFuchiPattern->GetMaterial()->SetTevColor(1, secondary);
    }
}

void RadioButtonControl::OptionButton::setBaseColor(Color color) {
    if (mColorBase != nullptr) {
        mColorBase->GetMaterial()->SetTevColor(0, color);
        mColorBase->GetMaterial()->SetTevColor(1, color);
    }
}

NW4R_UT_RTTI_DEF_DERIVED(RadioButtonControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RadioButtonControl::OptionButton, LayoutUIControl);

} // namespace UI
