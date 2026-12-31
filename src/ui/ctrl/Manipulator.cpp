// How the menus turn controller input into actions: which buttons a player holds, which control a player has selected, how
// the selection moves from one control to the next, and which colour a selected control gets.
// Class layouts and names adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#pragma legacy_struct_alignment off

#include <egg/math/eggMatrix.hpp>
#include <system/KPadDirector.hpp>
#include <ui/UITypes.hpp>
#include <ui/section/SectionPad.hpp>


extern "C" EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);

namespace EGG {

class ListIterator {
public:
    ListIterator(List& list);
    Link* get() const;

    bool isValid() const { return mCurrent != nullptr; }
    void next() {
        if (mCurrent != nullptr) {
            mCurrent = mCurrent->mNext;
        }
    }

    List* mList;
    Link* mCurrent;
};

} // namespace EGG

namespace UI {

using System::KPadDirector;
using System::KPadPlayer;

class ControlManipulator;
class ControlsManipulatorManager;

class Section {
public:
    u8 unk_0x000[0x3f0];
    EGG::Vector2f mPointerTranslationBoxSize; // 0x3f0
};

class SectionMgr {
public:
    static SectionMgr* sInstance;

    Section* mCurSection;
    u8 unk_0x04[0x34 - 0x4];
    SectionPad mPad; // 0x34
};

// The four players, and the controller that is not assigned to a player yet
enum { PLAYER_COUNT = 5 };

enum Action {
    FORWARD_PRESS,
    BACK_PRESS,
    START_PRESS,
    UP_PRESS,
    DOWN_PRESS,
    LEFT_PRESS,
    RIGHT_PRESS,
    UNK_PRESS,
    SWITCH_PRESS,
    ACTION_COUNT
};

enum {
    DIRECTION_NONE = 0,
    DIRECTION_UP = 1,
    DIRECTION_DOWN = 2,
    DIRECTION_RIGHT = 4,
    DIRECTION_LEFT = 8,
};

// The colours of a selected control
enum {
    HUD_COLOR_DEFAULT,
    HUD_COLOR_PLAYER_1,
    HUD_COLOR_PLAYER_2,
    HUD_COLOR_PLAYER_3,
    HUD_COLOR_PLAYER_4,
    HUD_COLOR_NOT_SELECTED,
    HUD_COLOR_COUNT
};

class ManipulatorManager {
public:
    ManipulatorManager();
    NW4R_UT_RTTI_DECL(ManipulatorManager);
    virtual ~ManipulatorManager();
    virtual void init(u32 players, bool isMultiplayer);
    virtual void visitControls() {}
    virtual void checkActions();
    virtual void activate(u32 activePlayers, u32 players, bool isMultiplayer);
    virtual void onDeactivate(bool isMultiplayer);
    virtual void onReset();
    virtual void onActivate() {}
    virtual void update();
    virtual bool isPointerEnabled() { return false; }
    virtual bool checkPlayerPointer(u32 player);

    void updatePlayerBitfield2(u32 players);
    void load();
    static const KPadPlayer* getPad(s32 player);
    void unk805eee20();

    u32 mActivePlayers; // 0x4: one bit for each player whose input works
    u32 mPlayers;       // 0x8
    bool mInaccessible; // 0xc: no input works
    bool mIsMultiplayer;
    bool unk_0xe;
};
static_assert(sizeof(ManipulatorManager) == 0x10);

// The buttons other than the four directions. While one is locked, it has no effect until it is released.
#define IS_LOCKABLE(action) (static_cast<u32>(action) <= START_PRESS || (action) == SWITCH_PRESS)

// The buttons of one player
class ButtonInfo {
public:
    ButtonInfo();
    virtual ~ButtonInfo();
    virtual void reset();
    virtual void update(const KPadPlayer* pad);
    virtual void init();
    bool isTriggered(u32 action, bool isRepeatable) const;

    void hold(u32 action) { mPressTimes[action]++; }
    void release(u32 action) { mPressTimes[action] = -1; }

    s32 mPressTimes[ACTION_COUNT]; // 0x04: in frames, -1 while the button is not pressed
    bool mLocked[ACTION_COUNT];    // 0x28
};
static_assert(sizeof(ButtonInfo) == 0x34);

// Actions of a page itself, which has no controls that could be selected
class PageManipulatorManager : public ManipulatorManager {
public:
    PageManipulatorManager();
    NW4R_UT_RTTI_DECL(PageManipulatorManager);
    virtual ~PageManipulatorManager();
    virtual void init(u32 players, bool isMultiplayer);
    virtual void checkActions();
    virtual void activate(u32 activePlayers, u32 players, bool isMultiplayer);
    virtual void onReset();

    const PtmfHolderBase_1A<void, u32>* getHandler(u32 action) const { return mHandlers[action]; }
    bool isRepeatable(u32 action) const { return mRepeatable[action]; }

    const PtmfHolderBase_1A<void, u32>* mHandlers[ACTION_COUNT]; // 0x10
    bool mRepeatable[ACTION_COUNT];                              // 0x34
    ButtonInfo mButtons[PLAYER_COUNT];                           // 0x40
};
static_assert(sizeof(PageManipulatorManager) == 0x144);

// The buttons of one player, and how long the player has pushed into the same direction
class ControlButtonInfo : public ButtonInfo {
public:
    ControlButtonInfo();
    virtual ~ControlButtonInfo();
    virtual void reset();
    virtual void update(const KPadPlayer* pad);
    virtual void init();
    void lockNonDirectionalActions();
    bool isDirectionTriggered(bool isRepeatable) const;
    u32 getFramesWithoutDirection() const;

    s32 mDirection;        // 0x34
    u32 mDirectionFrames;  // 0x38
};
static_assert(sizeof(ControlButtonInfo) == 0x3c);

// The area of a control on the screen
class ControlBoundingBox {
public:
    ControlBoundingBox();
    ~ControlBoundingBox();
    void setChildId(s32 childId);
    void unk805f0614();
    void calculateBounds();
    bool triggerOnSelect(u32 player);
    bool triggerOnDeselect(u32 player);
    bool contains(const EGG::Vector2f& position) const;

    nw4r::lyt::Pane* mPane;                                // 0x00
    EGG::Vector3f mCenter;                                 // 0x04
    EGG::Vector2f mSize;                                   // 0x10: from the center to the edges
    const PtmfHolderBase_2A<void, u32, u32>* mOnSelect;    // 0x18
    const PtmfHolderBase_2A<void, u32, u32>* mOnDeselect;  // 0x1c
    s32 mChildId;                                          // 0x20: -1 for the control itself
    bool mHasRumble;                                       // 0x24
};
static_assert(sizeof(ControlBoundingBox) == 0x28);

// What a player has selected
class ControlManipulatorHolder {
public:
    ControlManipulatorHolder();
    ~ControlManipulatorHolder();

    ControlManipulator* mControl;     // 0x00
    s32 mChildId;                     // 0x04
    ControlButtonInfo mButtons;       // 0x08
    bool mIsPointerActive;            // 0x44
    EGG::Vector2f mPointerPosition;   // 0x48
    bool mIsEnabled;                  // 0x50
    ControlManipulator* mNextControl; // 0x54: something else asked to select this
    s32 mNextChildId;                 // 0x58
};
static_assert(sizeof(ControlManipulatorHolder) == 0x5c);

// The part of a control that players can select
class ControlManipulator : public EGG::Link {
public:
    ControlManipulator();
    virtual ~ControlManipulator();
    void setParentManager(ControlsManipulatorManager* manager);
    void init(u32 childCount, bool isExclusive, bool isInaccessible);
    void unk805efd10();
    void setEnabledHudSlots(u32 players);
    bool isSelectableBy(s32 player) const;
    bool hasDirectionalHandler(s32 directions) const;
    bool triggerAction(u32 action, u32 player, u32 childId) const;
    s32 getSelectingPlayers() const;
    void load();
    void update();
    bool isRepeatable(u32 action) const { return mRepeatable[action]; }
    void getHudColor(GXColorS10* primary, GXColorS10* secondary) const;
    void getHudColorSingle(GXColorS10* color) const;
    static u32 calcDistanceBothWrapping(
        const ControlManipulator& from, const ControlManipulator& to, s32 direction);
    static u32 calcDistanceVerticalWrapping(
        const ControlManipulator& from, const ControlManipulator& to, s32 direction);
    static u32 calcDistanceNoWrapping(
        const ControlManipulator& from, const ControlManipulator& to, s32 direction);
    static u32 calcDistance(const ControlManipulator& from, const ControlManipulator& to, s32 direction,
        bool hasHorizontalWrapping, bool hasVerticalWrapping);
    static u32 calcDistanceLinear(const ControlManipulator& from, const ControlManipulator& to, s32 direction);

    ControlBoundingBox mBox;                                          // 0x0c
    ControlBoundingBox* mChildBoxes;                                  // 0x34
    s32 mChildCount;                                                  // 0x38
    ControlsManipulatorManager* mManager;                             // 0x3c
    const PtmfHolderBase_2A<void, u32, u32>* mHandlers[ACTION_COUNT]; // 0x40
    bool mRepeatable[ACTION_COUNT];                                   // 0x64
    s32 mEnabledPlayers;                                              // 0x70
    bool mIsExclusive;                                                // 0x74: only one player can select it
    bool mIsInaccessible;                                             // 0x75
    mutable s32 mHudColor;                                            // 0x78
    s32 mHudColorFrames;                                              // 0x7c
    u32 mDistance;                                                    // 0x80
};
static_assert(sizeof(ControlManipulator) == 0x84);

// Actions of the controls of a page
class ControlsManipulatorManager : public ManipulatorManager {
public:
    typedef u32 (*DistanceFunction)(const ControlManipulator& from, const ControlManipulator& to, s32 direction);

    ControlsManipulatorManager();
    NW4R_UT_RTTI_DECL(ControlsManipulatorManager);
    virtual ~ControlsManipulatorManager();
    virtual void init(u32 players, bool isMultiplayer);
    virtual void visitControls();
    virtual void checkActions();
    virtual void activate(u32 activePlayers, u32 players, bool isMultiplayer);
    virtual void onDeactivate(bool isMultiplayer);
    virtual void onReset();
    virtual void onActivate();
    virtual void update();
    virtual bool isPointerEnabled() { return true; }
    virtual bool checkPlayerPointer(u32 player);

    void addControlManipulator(ControlManipulator* control);
    const ControlManipulator* getControl(u32 player) const { return mHolders[player].mControl; }
    const ControlManipulatorHolder& getHolder(u32 player) const { return mHolders[player]; }
    s32 getActivePlayers() const {
        s32 players = 0;
        players |= mActivePlayers;
        return players;
    }
    // Leaves only the players who take part at the moment
    s32 keepActive(s32 players) const {
        players &= mActivePlayers;
        return players;
    }
    void setGlobalHandler(
        Action action, const PtmfHolderBase_1A<void, u32>& handler, bool isRepeatable, bool needsControl);
    void setControlManipulator(u32 player, ControlManipulator& control, u32 childId);
    void setDistanceFunc(u32 type);
    void setChildControlManipulator(u32 player, ControlManipulator& control, u32 childId);
    void initHolders(int player, bool isEnabled);
    bool isActionAllowed(u32 player);
    bool hasDirectionalHandler(s32 directions) const;
    bool isPointerUsed(u32 player);
    bool isUnselected(const ControlManipulator& control, u32 players) const;

    const PtmfHolderBase_1A<void, u32>* getHandler(u32 action) const { return mHandlers[action]; }
    bool isRepeatable(u32 action) const { return mRepeatable[action]; }

    EGG::List mControls;                                         // 0x010
    const PtmfHolderBase_1A<void, u32>* mHandlers[ACTION_COUNT]; // 0x01c
    bool mRepeatable[ACTION_COUNT];                              // 0x040
    bool mNeedsControl[ACTION_COUNT];                            // 0x049: only works while the player can select controls
    ControlManipulatorHolder mHolders[PLAYER_COUNT];             // 0x054
    DistanceFunction mDistanceFunction;                          // 0x220
};
static_assert(sizeof(ControlsManipulatorManager) == 0x224);

s32 countPlayers(u32 players);
void getHudSlotColor(s32 player, GXColorS10& primary, GXColorS10& secondary);

NW4R_UT_RTTI_DEF_BASE(ManipulatorManager);
NW4R_UT_RTTI_DEF_DERIVED(PageManipulatorManager, ManipulatorManager);
NW4R_UT_RTTI_DEF_DERIVED(ControlsManipulatorManager, ManipulatorManager);

static f32 abs(f32 value) { return value > 0.0f ? value : -value; }
static f32 max(f32 a, f32 b) { return a > b ? a : b; }
static f32 dot(const EGG::Vector2f& a, const EGG::Vector2f& b) { return a.x * b.x + a.y * b.y; }

static void rumble(s32 player) {
    if (player < 4) {
        KPadDirector::requestPlayerRumbleFrames2(static_cast<u8>(player), 3, true, 1.0f);
    }
}

ManipulatorManager::ManipulatorManager()
    : mActivePlayers(0), mInaccessible(false), mIsMultiplayer(false), unk_0xe(false) {}
ManipulatorManager::~ManipulatorManager() {}

void ManipulatorManager::init(u32 players, bool isMultiplayer) {
    if (countPlayers(players) > 1) {
        isMultiplayer = true;
    }
    mActivePlayers = players;
    mPlayers = players;
    mIsMultiplayer = isMultiplayer;
}

void ManipulatorManager::updatePlayerBitfield2(u32 players) { mPlayers = players; }

void ManipulatorManager::checkActions() {}

void ManipulatorManager::activate(u32 activePlayers, u32 players, bool isMultiplayer) {
    if (countPlayers(activePlayers) > 1) {
        isMultiplayer = true;
    }
    mActivePlayers = activePlayers;
    mPlayers = players;
    mInaccessible = false;
    mIsMultiplayer = isMultiplayer;
}

void ManipulatorManager::onDeactivate(bool isMultiplayer) {
    if (countPlayers(mActivePlayers) > 1) {
        isMultiplayer = true;
    }
    mInaccessible = false;
    mIsMultiplayer = isMultiplayer;
}

void ManipulatorManager::load() { onDeactivate(mIsMultiplayer); }

void ManipulatorManager::onReset() { onDeactivate(mIsMultiplayer); }

void ManipulatorManager::update() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        const KPadPlayer* pad = SectionMgr::sInstance->mPad.getControllerHolder(i);
        if (pad != nullptr) {
            pad->getControlSource();
        }
    }
}

const KPadPlayer* ManipulatorManager::getPad(s32 player) {
    return SectionMgr::sInstance->mPad.getControllerHolder(player);
}

void ManipulatorManager::unk805eee20() {
    // The original function has no code either, but the numbers are in its file.
    f32 low = 0.0f;
    f32 high = 1.0f;
}

ButtonInfo::ButtonInfo() {
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        mPressTimes[i] = -1;
        if (IS_LOCKABLE(i)) {
            mLocked[i] = true;
        }
        mLocked[i] = false;
    }
}

ButtonInfo::~ButtonInfo() {}

void ButtonInfo::reset() { init(); }

// How far the stick has to be moved to start a direction, and how far to keep it
extern const f32 sStickPress;
extern const f32 sStickHold;
const f32 sStickPress = 0.67f;
const f32 sStickHold = 0.33f;

void ButtonInfo::update(const KPadPlayer* pad) {
    if (pad != nullptr) {
        for (s32 i = 0; i < ACTION_COUNT; i++) {
            if (!(i >= UP_PRESS && i <= RIGHT_PRESS)) {
                if (IS_LOCKABLE(i)) {
                    bool isPressed = ((1 << i) & pad->mUIInputState.mButtons) != 0;
                    if (mLocked[i]) {
                        if (!isPressed) {
                            mLocked[i] = false;
                            release(i);
                        }
                    } else if (isPressed) {
                        hold(i);
                    } else {
                        release(i);
                    }
                }
            } else {
                u16 buttons = pad->mUIInputState.mButtons;
                bool isPressed = false;
                if ((buttons & (1 << UP_PRESS)) || (buttons & (1 << DOWN_PRESS)) || (buttons & (1 << LEFT_PRESS)) ||
                    (buttons & (1 << RIGHT_PRESS))) {
                    isPressed = ((1 << i) & buttons) != 0;
                } else {
                    switch (i) {
                    case UP_PRESS:
                        isPressed = pad->mUIInputState.mStick.y > 0.67f ||
                            (pad->mUIInputState.mStick.y > 0.33f && mPressTimes[UP_PRESS] >= 0);
                        break;
                    case DOWN_PRESS:
                        isPressed = pad->mUIInputState.mStick.y < -0.67f ||
                            (pad->mUIInputState.mStick.y < -0.33f && mPressTimes[DOWN_PRESS] >= 0);
                        break;
                    case LEFT_PRESS:
                        isPressed = pad->mUIInputState.mStick.x < -0.67f ||
                            (pad->mUIInputState.mStick.x < -0.33f && mPressTimes[LEFT_PRESS] >= 0);
                        break;
                    case RIGHT_PRESS:
                        isPressed = pad->mUIInputState.mStick.x > 0.67f ||
                            (pad->mUIInputState.mStick.x > 0.33f && mPressTimes[RIGHT_PRESS] >= 0);
                        break;
                    }
                }
                if (isPressed) {
                    hold(i);
                } else {
                    release(i);
                }
            }
        }
    } else {
        init();
    }
}

void ButtonInfo::init() {
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        mPressTimes[i] = -1;
        if (IS_LOCKABLE(i)) {
            mLocked[i] = true;
        }
    }
}

// Whether a button was pressed in this frame. A repeatable action also happens every 15 frames while the button is held.
bool ButtonInfo::isTriggered(u32 action, bool isRepeatable) const {
    if (mLocked[action]) {
        return false;
    }
    s32 time = mPressTimes[action];
    if (time == 0) {
        return true;
    }
    if (isRepeatable) {
        return time >= 15 && (time - 15) % 15 == 0;
    }
    return false;
}

PageManipulatorManager::PageManipulatorManager() {
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        mHandlers[i] = nullptr;
        mRepeatable[i] = false;
    }
}

PageManipulatorManager::~PageManipulatorManager() {}

void PageManipulatorManager::init(u32 players, bool isMultiplayer) {
    ManipulatorManager::init(players, isMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mButtons[i].reset();
    }
}

void PageManipulatorManager::checkActions() {
    if (mInaccessible) {
        return;
    }
    for (s32 player = 0; player < PLAYER_COUNT; player++) {
        if ((1u << player) & mActivePlayers) {
            const KPadPlayer* pad = getPad(player);
            if (pad != nullptr) {
                mButtons[player].update(pad);
                for (s32 i = 0; i < ACTION_COUNT; i++) {
                    const PtmfHolderBase_1A<void, u32>* handler = getHandler(i);
                    if (handler != nullptr && mButtons[player].isTriggered(i, isRepeatable(i))) {
                        (*handler)(player);
                        break;
                    }
                }
            }
        }
    }
}

void PageManipulatorManager::activate(u32 activePlayers, u32 players, bool isMultiplayer) {
    ManipulatorManager::activate(activePlayers, players, isMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mButtons[i].init();
    }
}

void PageManipulatorManager::onReset() {
    ManipulatorManager::onDeactivate(mIsMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mButtons[i].init();
    }
}

// The pages call this method by its plain name.
extern "C" void PageInputManager_setHandler(PageManipulatorManager* manager, s32 action,
    const PtmfHolderBase_1A<void, u32>& handler, bool isRepeatable) {
    manager->mHandlers[action] = &handler;
    manager->mRepeatable[action] = isRepeatable;
}

ControlButtonInfo::ControlButtonInfo() : mDirection(DIRECTION_NONE), mDirectionFrames(0x80000000) {}
ControlButtonInfo::~ControlButtonInfo() {}

void ControlButtonInfo::reset() { init(); }

void ControlButtonInfo::update(const KPadPlayer* pad) {
    ButtonInfo::update(pad);
    s32 direction = DIRECTION_NONE;
    if (mPressTimes[UP_PRESS] >= 0) {
        direction |= DIRECTION_UP;
    } else if (mPressTimes[DOWN_PRESS] >= 0) {
        direction |= DIRECTION_DOWN;
    }
    if (mPressTimes[RIGHT_PRESS] >= 0) {
        direction |= DIRECTION_RIGHT;
    } else if (mPressTimes[LEFT_PRESS] >= 0) {
        direction |= DIRECTION_LEFT;
    }
    if (direction == mDirection) {
        mDirectionFrames++;
        return;
    }
    if (direction == DIRECTION_NONE || mDirection == DIRECTION_NONE) {
        mDirectionFrames = 0;
    } else {
        mDirectionFrames++;
    }
    mDirection = direction;
}

void ControlButtonInfo::init() {
    ButtonInfo::init();
    mDirection = DIRECTION_NONE;
    mDirectionFrames = 0x80000000;
}

void ControlButtonInfo::lockNonDirectionalActions() {
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        if (IS_LOCKABLE(i)) {
            mPressTimes[i] = -1;
            mLocked[i] = true;
        }
    }
}

bool ControlButtonInfo::isDirectionTriggered(bool isRepeatable) const {
    if (mDirection == DIRECTION_NONE) {
        return false;
    }
    u32 frames = mDirectionFrames;
    if (frames == 0) {
        return true;
    }
    if (isRepeatable) {
        return frames >= 15 && (frames - 15) % 15 == 0;
    }
    return false;
}

u32 ControlButtonInfo::getFramesWithoutDirection() const {
    if (mDirection != DIRECTION_NONE) {
        return 0;
    }
    return mDirectionFrames;
}

ControlManipulator::ControlManipulator()
    : mChildBoxes(nullptr), mChildCount(0), mManager(nullptr), mEnabledPlayers(1), mIsExclusive(false), mHudColor(0),
      mHudColorFrames(0) {
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        mHandlers[i] = nullptr;
        mRepeatable[i] = false;
    }
    mBox.setChildId(-1);
}

ControlManipulator::~ControlManipulator() { delete[] mChildBoxes; }

void ControlManipulator::setParentManager(ControlsManipulatorManager* manager) { mManager = manager; }

void ControlManipulator::init(u32 childCount, bool isExclusive, bool isInaccessible) {
    mChildBoxes = new ControlBoundingBox[childCount];
    mChildCount = childCount;
    for (s32 i = 0; i < mChildCount; i++) {
        mChildBoxes[i].setChildId(i);
    }
    mIsExclusive = isExclusive;
    mIsInaccessible = isInaccessible;
}

// The controls call this method by its plain name.
extern "C" void ControlInputManager_setHandler(ControlManipulator* control, s32 action,
    const PtmfHolderBase_2A<void, u32, u32>& handler, bool isRepeatable) {
    control->mHandlers[action] = &handler;
    control->mRepeatable[action] = isRepeatable;
}

void ControlManipulator::unk805efd10() {}

void ControlManipulator::setEnabledHudSlots(u32 players) { mEnabledPlayers = players; }

bool ControlManipulator::isSelectableBy(s32 player) const {
    s32 playerBit = 1 << player;
    if (mIsExclusive) {
        if (!(mEnabledPlayers & playerBit)) {
            return false;
        }
        s32 selecting = getSelectingPlayers();
        return selecting == 0 || selecting == playerBit;
    }
    return mEnabledPlayers & playerBit;
}

bool ControlManipulator::hasDirectionalHandler(s32 directions) const {
    if ((directions & DIRECTION_UP) && mHandlers[UP_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_DOWN) && mHandlers[DOWN_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_LEFT) && mHandlers[LEFT_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_RIGHT) && mHandlers[RIGHT_PRESS] != nullptr) {
        return true;
    }
    return false;
}

bool ControlManipulator::triggerAction(u32 action, u32 player, u32 childId) const {
    if (mHandlers[action] != nullptr) {
        (*mHandlers[action])(player, childId);
        return true;
    }
    return false;
}

// One bit for each player who has selected this control
s32 ControlManipulator::getSelectingPlayers() const {
    s32 players = 0;
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        s32 player = 1 << i;
        if ((mEnabledPlayers & player) && mManager->keepActive(player) &&
            mManager->getControl(i) == this) {
            players |= player;
        }
    }
    return players;
}

void ControlManipulator::load() {
    if (mManager->mIsMultiplayer) {
        s32 players = mEnabledPlayers & mManager->getActivePlayers();
        switch (players) {
        case 1 << 0:
            mHudColor = HUD_COLOR_PLAYER_1;
            break;
        case 1 << 1:
            mHudColor = HUD_COLOR_PLAYER_2;
            break;
        case 1 << 2:
            mHudColor = HUD_COLOR_PLAYER_3;
            break;
        case 1 << 3:
            mHudColor = HUD_COLOR_PLAYER_4;
            break;
        default:
            s32 selecting = getSelectingPlayers();
            selecting &= players;
            if (selecting & (1 << 0)) {
                mHudColor = HUD_COLOR_PLAYER_1;
            } else if (selecting & (1 << 1)) {
                mHudColor = HUD_COLOR_PLAYER_2;
            } else if (selecting & (1 << 2)) {
                mHudColor = HUD_COLOR_PLAYER_3;
            } else if (selecting & (1 << 3)) {
                mHudColor = HUD_COLOR_PLAYER_4;
            } else if (selecting & (1 << 4)) {
                mHudColor = HUD_COLOR_DEFAULT;
            } else {
                mHudColor = HUD_COLOR_NOT_SELECTED;
            }
            break;
        }
    } else {
        mHudColor = HUD_COLOR_DEFAULT;
    }
    mHudColorFrames = 0;
}

// Shows the colours of all players who have selected this control, one after the other
void ControlManipulator::update() {
    if (!mManager->mIsMultiplayer) {
        return;
    }
    switch (mEnabledPlayers & mManager->getActivePlayers()) {
    case 1 << 0:
        mHudColor = HUD_COLOR_PLAYER_1;
        mHudColorFrames++;
        return;
    case 1 << 1:
        mHudColor = HUD_COLOR_PLAYER_2;
        mHudColorFrames++;
        return;
    case 1 << 2:
        mHudColor = HUD_COLOR_PLAYER_3;
        mHudColorFrames++;
        return;
    case 1 << 3:
        mHudColor = HUD_COLOR_PLAYER_4;
        mHudColorFrames++;
        return;
    case 1 << 4:
        mHudColor = HUD_COLOR_DEFAULT;
        mHudColorFrames++;
        return;
    }

    s32 selecting = getSelectingPlayers();
    if (selecting == 0) {
        mHudColor = HUD_COLOR_NOT_SELECTED;
        mHudColorFrames = 0;
        return;
    }
    if (mHudColor == HUD_COLOR_NOT_SELECTED) {
        if (selecting & (1 << 0)) {
            mHudColor = HUD_COLOR_PLAYER_1;
        } else if (selecting & (1 << 1)) {
            mHudColor = HUD_COLOR_PLAYER_2;
        } else if (selecting & (1 << 2)) {
            mHudColor = HUD_COLOR_PLAYER_3;
        } else if (selecting & (1 << 3)) {
            mHudColor = HUD_COLOR_PLAYER_4;
        } else if (selecting & (1 << 4)) {
            mHudColor = HUD_COLOR_DEFAULT;
        }
        mHudColorFrames = 0;
        return;
    }

    s32 player;
    switch (mHudColor) {
    case HUD_COLOR_PLAYER_1:
        player = 0;
        break;
    case HUD_COLOR_PLAYER_2:
        player = 1;
        break;
    case HUD_COLOR_PLAYER_3:
        player = 2;
        break;
    case HUD_COLOR_PLAYER_4:
        player = 3;
        break;
    case HUD_COLOR_DEFAULT:
        player = 4;
        break;
    }
    bool isNext = false;
    if (selecting & (1 << player)) {
        mHudColorFrames++;
        if (mHudColorFrames > 20) {
            isNext = true;
        }
    } else {
        isNext = true;
    }
    if (isNext) {
        s32 nextPlayer;
        for (s32 i = 1; i <= PLAYER_COUNT; i++) {
            s32 candidate = (player + i) % PLAYER_COUNT;
            if (selecting & (1 << candidate)) {
                nextPlayer = candidate;
                break;
            }
        }
        switch (nextPlayer) {
        case 0:
            mHudColor = HUD_COLOR_PLAYER_1;
            break;
        case 1:
            mHudColor = HUD_COLOR_PLAYER_2;
            break;
        case 2:
            mHudColor = HUD_COLOR_PLAYER_3;
            break;
        case 3:
            mHudColor = HUD_COLOR_PLAYER_4;
            break;
        case 4:
            mHudColor = HUD_COLOR_DEFAULT;
            break;
        }
        mHudColorFrames = 0;
    }
}

struct HudColor {
    GXColorS10 mPrimary;
    GXColorS10 mSecondary;
    GXColorS10 mSingle;
};

static const HudColor sHudColors[HUD_COLOR_COUNT] = {
    { { 255, 255, 0, 255 }, { 210, 170, 0, 255 }, { 210, 170, 0, 70 } },
    { { 255, 255, 0, 255 }, { 210, 170, 0, 255 }, { 210, 170, 0, 70 } },
    { { 0, 111, 255, 255 }, { 19, 229, 255, 255 }, { 19, 229, 255, 70 } },
    { { 255, 0, 0, 255 }, { 255, 79, 255, 255 }, { 255, 79, 255, 70 } },
    { { 0, 186, 0, 255 }, { 76, 255, 130, 255 }, { 76, 255, 130, 70 } },
    { { 255, 255, 255, 210 }, { 170, 170, 170, 255 }, { 0, 0, 0, 70 } },
};

void ControlManipulator::getHudColor(GXColorS10* primary, GXColorS10* secondary) const {
    *primary = sHudColors[mHudColor].mPrimary;
    *secondary = sHudColors[mHudColor].mSecondary;
}

void getHudSlotColor(s32 player, GXColorS10& primary, GXColorS10& secondary) {
    u32 color = HUD_COLOR_DEFAULT;
    switch (player) {
    case 0:
        color = HUD_COLOR_PLAYER_1;
        break;
    case 1:
        color = HUD_COLOR_PLAYER_2;
        break;
    case 2:
        color = HUD_COLOR_PLAYER_3;
        break;
    case 3:
        color = HUD_COLOR_PLAYER_4;
        break;
    }
    primary = sHudColors[color].mPrimary;
    secondary = sHudColors[color].mSecondary;
}

void ControlManipulator::getHudColorSingle(GXColorS10* color) const {
    if (getSelectingPlayers() == 0) {
        color->r = 0;
        color->g = 0;
        color->b = 0;
        color->a = 70;
        return;
    }
    *color = sHudColors[mHudColor].mSingle;
}

ControlBoundingBox::ControlBoundingBox()
    : mPane(nullptr), mCenter(0.0f, 0.0f, 0.0f), mSize(0.0f, 0.0f), mOnSelect(nullptr), mOnDeselect(nullptr),
      mChildId(-1), mHasRumble(true) {}

ControlBoundingBox::~ControlBoundingBox() {}

void ControlBoundingBox::setChildId(s32 childId) { mChildId = childId; }

void ControlBoundingBox::unk805f0614() {}

static inline u8 getHorizontalPosition(const nw4r::lyt::Pane* pane) { return pane->mBasePosition % 3; }
static inline u8 getVerticalPosition(const nw4r::lyt::Pane* pane) { return pane->mBasePosition / 3; }

void ControlBoundingBox::calculateBounds() {
    EGG::Vector3f center;
    EGG::Vector3f left;
    EGG::Vector3f right;
    switch (getHorizontalPosition(mPane)) {
    case 0:
        center.x = 0.5f * mPane->mSize.width;
        left.x = 0.0f;
        right.x = mPane->mSize.width;
        break;
    case 1:
        center.x = 0.0f;
        left.x = -0.5f * mPane->mSize.width;
        right.x = -left.x;
        break;
    case 2:
        center.x = -0.5f * mPane->mSize.width;
        left.x = -mPane->mSize.width;
        right.x = 0.0f;
        break;
    }
    switch (getVerticalPosition(mPane)) {
    case 0:
        center.y = -0.5f * mPane->mSize.height;
        left.y = 0.0f;
        right.y = 0.0f;
        break;
    case 1:
        center.y = 0.0f;
        left.y = 0.5f * mPane->mSize.height;
        right.y = left.y;
        break;
    case 2:
        center.y = 0.5f * mPane->mSize.height;
        left.y = mPane->mSize.height;
        right.y = left.y;
        break;
    }
    center.z = 0.0f;
    left.z = 0.0f;
    right.z = 0.0f;

    const EGG::Matrix34f& matrix = static_cast<const EGG::Matrix34f&>(mPane->GetGlobalMtx());
    mCenter = matrix.multVector(center);
    EGG::Vector3f globalLeft = matrix.multVector(left);
    EGG::Vector3f globalRight = matrix.multVector(right);
    mSize.x = max(abs(globalLeft.x - mCenter.x), abs(globalRight.x - mCenter.x));
    mSize.y = max(abs(globalLeft.y - mCenter.y), abs(globalRight.y - mCenter.y));
}

bool ControlBoundingBox::triggerOnSelect(u32 player) {
    if (mOnSelect != nullptr) {
        (*mOnSelect)(player, mChildId);
        return true;
    }
    return false;
}

bool ControlBoundingBox::triggerOnDeselect(u32 player) {
    if (mOnDeselect != nullptr) {
        (*mOnDeselect)(player, mChildId);
        return true;
    }
    return false;
}

bool ControlBoundingBox::contains(const EGG::Vector2f& position) const {
    return position.x >= mCenter.x - mSize.x && position.x <= mCenter.x + mSize.x &&
        position.y >= mCenter.y - mSize.y && position.y <= mCenter.y + mSize.y;
}

ControlsManipulatorManager::ControlsManipulatorManager() {
    unk_0xe = true;
    for (s32 i = 0; i < ACTION_COUNT; i++) {
        mHandlers[i] = nullptr;
        mRepeatable[i] = false;
        mNeedsControl[i] = true;
    }
}

ControlManipulatorHolder::ControlManipulatorHolder()
    : mControl(nullptr), mChildId(-1), mIsPointerActive(false), mPointerPosition(0.0f, 0.0f), mIsEnabled(true),
      mNextControl(nullptr), mNextChildId(-1) {}

ControlManipulatorHolder::~ControlManipulatorHolder() {}

ControlsManipulatorManager::~ControlsManipulatorManager() {}

void ControlsManipulatorManager::init(u32 players, bool isMultiplayer) {
    ManipulatorManager::init(players, isMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mHolders[i].mButtons.reset();
    }
    mDistanceFunction = ControlManipulator::calcDistanceBothWrapping;
}

u32 ControlManipulator::calcDistanceBothWrapping(
    const ControlManipulator& from, const ControlManipulator& to, s32 direction) {
    return calcDistance(from, to, direction, true, true);
}

void ControlsManipulatorManager::addControlManipulator(ControlManipulator* control) {
    mControls.add(control);
    control->setParentManager(this);
}

void ControlsManipulatorManager::setGlobalHandler(
    Action action, const PtmfHolderBase_1A<void, u32>& handler, bool isRepeatable, bool needsControl) {
    mHandlers[action] = &handler;
    mRepeatable[action] = isRepeatable;
    mNeedsControl[action] = needsControl;
}

void ControlsManipulatorManager::setControlManipulator(u32 player, ControlManipulator& control, u32 childId) {
    mHolders[player].mControl = &control;
    mHolders[player].mChildId = childId;
}

void ControlsManipulatorManager::setDistanceFunc(u32 type) {
    switch (static_cast<s32>(type)) {
    case 0:
        mDistanceFunction = ControlManipulator::calcDistanceBothWrapping;
        break;
    case 1:
        mDistanceFunction = ControlManipulator::calcDistanceVerticalWrapping;
        break;
    case 2:
        mDistanceFunction = ControlManipulator::calcDistanceNoWrapping;
        break;
    case 3:
        mDistanceFunction = ControlManipulator::calcDistanceLinear;
        break;
    }
}

u32 ControlManipulator::calcDistanceVerticalWrapping(
    const ControlManipulator& from, const ControlManipulator& to, s32 direction) {
    return calcDistance(from, to, direction, false, true);
}

u32 ControlManipulator::calcDistanceNoWrapping(
    const ControlManipulator& from, const ControlManipulator& to, s32 direction) {
    return calcDistance(from, to, direction, false, false);
}

// Looks at every control, but does nothing with it.
void ControlsManipulatorManager::visitControls() {
    EGG::ListIterator it(mControls);
    if (it.isValid()) {
        for (; it.isValid(); it.next()) {
            it.get();
        }
    }
}

// Controls whose distance differs by less than this count as equally far. Then the position decides.
extern const u32 sUnlimitedDistance;
extern const u32 sDistanceTolerance;
extern const f32 sPositionTolerance;
const u32 sUnlimitedDistance = 0xffffffff;
const u32 sDistanceTolerance = 3;
const f32 sPositionTolerance = 3.0f;

void ControlsManipulatorManager::checkActions() {
    if (mInaccessible) {
        return;
    }
    for (s32 player = 0; player < PLAYER_COUNT; player++) {
        if (!((1u << player) & mActivePlayers)) {
            continue;
        }
        const KPadPlayer* pad = getPad(player);
        if (pad == nullptr) {
            continue;
        }
        ControlManipulatorHolder& holder = mHolders[player];
        holder.mButtons.update(pad);
        if (holder.mIsEnabled) {
            ControlManipulator* nextControl = holder.mNextControl;
            s32 nextChildId = holder.mNextChildId;
            holder.mNextControl = nullptr;
            holder.mNextChildId = -1;
            ControlManipulator* newControl = nullptr;
            s32 newChildId = -1;

            if (holder.mIsPointerActive && !isActionAllowed(player)) {
                // The control under the pointer. The one in front wins.
                f32 maxZ = -3.4028235e38f; // the smallest number
                for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
                    ControlManipulator* control = static_cast<ControlManipulator*>(it.get());
                    if (control->isSelectableBy(player)) {
                        for (s32 i = 0; i < control->mChildCount; i++) {
                            control->mChildBoxes[i].calculateBounds();
                            const ControlBoundingBox& box = control->mChildBoxes[i];
                            // The original compares the wrong coordinate here.
                            if (box.contains(holder.mPointerPosition) && box.mCenter.x > maxZ) {
                                maxZ = box.mCenter.z;
                                newControl = control;
                                newChildId = i;
                            }
                        }
                        control->mBox.calculateBounds();
                        if (control->mBox.contains(holder.mPointerPosition) && control->mBox.mCenter.z > maxZ) {
                            maxZ = control->mBox.mCenter.z;
                            newControl = control;
                            newChildId = -1;
                        }
                    }
                }
            } else {
                s32 direction = holder.mButtons.mDirection;
                const ControlManipulator* from = nextControl != nullptr ? nextControl : holder.mControl;
                if (direction != DIRECTION_NONE && !holder.mControl->hasDirectionalHandler(direction) &&
                    !hasDirectionalHandler(direction) && holder.mButtons.isDirectionTriggered(true)) {
                    holder.mControl->mBox.calculateBounds();
                    u32 minDistance = sUnlimitedDistance;
                    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
                        ControlManipulator* control = static_cast<ControlManipulator*>(it.get());
                        if (control->isSelectableBy(player) && !control->mIsInaccessible) {
                            control->mBox.calculateBounds();
                            u32 distance = mDistanceFunction(*from, *control, direction);
                            control->mDistance = distance;
                            if (distance < minDistance) {
                                minDistance = distance;
                                newControl = control;
                            }
                        } else {
                            control->mDistance = sUnlimitedDistance;
                        }
                    }
                    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
                        ControlManipulator* control = static_cast<ControlManipulator*>(it.get());
                        if (control->mDistance < minDistance + sDistanceTolerance) {
                            EGG::Vector3f offset = VEC3_sub(control->mBox.mCenter, newControl->mBox.mCenter);
                            if (offset.y > sPositionTolerance) {
                                newControl = control;
                            } else if (offset.y > -sPositionTolerance) {
                                if (offset.x < -sPositionTolerance) {
                                    newControl = control;
                                } else if (offset.x < sPositionTolerance && offset.y > 0.0f) {
                                    newControl = control;
                                }
                            }
                        }
                    }
                }
            }
            if (newControl == nullptr && nextControl != nullptr) {
                newControl = nextControl;
                newChildId = nextChildId;
            }

            bool hasChanged = false;
            if (newControl != nullptr && newControl != holder.mControl) {
                if (holder.mChildId >= 0) {
                    holder.mControl->mChildBoxes[holder.mChildId].triggerOnDeselect(player);
                }
                holder.mControl->mBox.triggerOnDeselect(player);
                holder.mControl = newControl;
                holder.mChildId = newChildId;
                holder.mControl->mBox.triggerOnSelect(player);
                ControlBoundingBox* box;
                bool hasRumble = false;
                hasRumble |= holder.mControl->mBox.mHasRumble;
                if (holder.mChildId >= 0) {
                    box = &holder.mControl->mChildBoxes[holder.mChildId];
                    box->triggerOnSelect(player);
                    hasRumble |= box->mHasRumble;
                }
                if (hasRumble) {
                    rumble(player);
                }
                holder.mButtons.lockNonDirectionalActions();
                hasChanged = true;
            } else if (newControl != nullptr && newControl == holder.mControl && newChildId != holder.mChildId) {
                if (holder.mChildId >= 0) {
                    holder.mControl->mChildBoxes[holder.mChildId].triggerOnDeselect(player);
                }
                holder.mChildId = newChildId;
                if (holder.mChildId >= 0) {
                    ControlBoundingBox& box = holder.mControl->mChildBoxes[holder.mChildId];
                    box.triggerOnSelect(player);
                    if (box.mHasRumble) {
                        rumble(player);
                    }
                }
                holder.mButtons.lockNonDirectionalActions();
            } else if (newControl == nullptr && holder.mChildId >= 0) {
                holder.mControl->mChildBoxes[holder.mChildId].triggerOnDeselect(player);
                holder.mChildId = -1;
                holder.mButtons.lockNonDirectionalActions();
            }

            if (!hasChanged) {
                for (s32 i = 0; i < ACTION_COUNT; i++) {
                    if (holder.mButtons.isTriggered(i, holder.mControl->isRepeatable(i)) &&
                        holder.mControl->triggerAction(i, player, holder.mChildId)) {
                        break;
                    }
                    const PtmfHolderBase_1A<void, u32>* handler = getHandler(i);
                    if (handler != nullptr && holder.mButtons.isTriggered(i, isRepeatable(i))) {
                        (*handler)(player);
                        break;
                    }
                }
            }
        } else {
            for (s32 i = 0; i < ACTION_COUNT; i++) {
                const PtmfHolderBase_1A<void, u32>* handler = getHandler(i);
                if (handler != nullptr && !mNeedsControl[i] &&
                    holder.mButtons.isTriggered(i, isRepeatable(i))) {
                    (*handler)(player);
                    break;
                }
            }
        }
    }
}

void ControlsManipulatorManager::activate(u32 activePlayers, u32 players, bool isMultiplayer) {
    ManipulatorManager::activate(activePlayers, players, isMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mHolders[i].mButtons.init();
        mHolders[i].mIsEnabled = false;
        mHolders[i].mIsPointerActive = false;
        mHolders[i].mControl = nullptr;
        mHolders[i].mChildId = -1;
    }
    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
        static_cast<ControlManipulator*>(it.get())->load();
    }
}

void ControlsManipulatorManager::onDeactivate(bool isMultiplayer) {
    ManipulatorManager::onDeactivate(isMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mHolders[i].mButtons.init();
        mHolders[i].mIsEnabled = false;
    }
    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
        static_cast<ControlManipulator*>(it.get())->load();
    }
}

void ControlsManipulatorManager::onReset() {
    ManipulatorManager::onDeactivate(mIsMultiplayer);
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        mHolders[i].mButtons.init();
    }
    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
        static_cast<ControlManipulator*>(it.get())->load();
    }
}

void ControlsManipulatorManager::onActivate() {}

void ControlsManipulatorManager::update() {
    ManipulatorManager::update();
    const EGG::Vector2f& size = SectionMgr::sInstance->mCurSection->mPointerTranslationBoxSize;
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        const KPadPlayer* pad = getPad(i);
        ControlManipulatorHolder& holder = mHolders[i];
        if (pad == nullptr) {
            holder.mIsPointerActive = false;
        } else if (pad->mUIInputState.mFlags_1 &&
            (pad->mController2->getControlSource() == System::CONTROL_SOURCE_CORE ||
                pad->mController2->getControlSource() == System::CONTROL_SOURCE_FREESTYLE)) {
            holder.mIsPointerActive = true;
            holder.mPointerPosition.x =
                0.5f * size.x * pad->mUIInputState.mPointerPos.x;
            holder.mPointerPosition.y =
                -0.5f * size.y * pad->mUIInputState.mPointerPos.y;
        } else {
            holder.mIsPointerActive = false;
        }
    }
    for (EGG::ListIterator it(mControls); it.isValid(); it.next()) {
        static_cast<ControlManipulator*>(it.get())->update();
    }
}

void ControlsManipulatorManager::setChildControlManipulator(u32 player, ControlManipulator& control, u32 childId) {
    mHolders[player].mNextControl = &control;
    mHolders[player].mNextChildId = childId;
}

void ControlsManipulatorManager::initHolders(int player, bool isEnabled) {
    if ((1 << player) & mActivePlayers) {
        mHolders[player].mIsEnabled = isEnabled;
        mHolders[player].mButtons.init();
    }
}

// The pointer has no effect until the player has not pushed into any direction for a second.
bool ControlsManipulatorManager::isActionAllowed(u32 player) {
    return mHolders[player].mButtons.getFramesWithoutDirection() < 60;
}

bool ControlsManipulatorManager::hasDirectionalHandler(s32 directions) const {
    if ((directions & DIRECTION_UP) && mHandlers[UP_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_DOWN) && mHandlers[DOWN_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_LEFT) && mHandlers[LEFT_PRESS] != nullptr) {
        return true;
    }
    if ((directions & DIRECTION_RIGHT) && mHandlers[RIGHT_PRESS] != nullptr) {
        return true;
    }
    return false;
}

bool ControlsManipulatorManager::isPointerUsed(u32 player) {
    return !mInaccessible && mHolders[player].mIsEnabled &&
        mHolders[player].mButtons.getFramesWithoutDirection() >= 60 && ((1 << player) & mActivePlayers);
}

bool ControlsManipulatorManager::isUnselected(const ControlManipulator& control, u32 players) const {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        if ((1 << i) & players) {
            const ControlManipulatorHolder& holder = getHolder(i);
            if (holder.mNextControl != nullptr) {
                if (holder.mNextControl == &control) {
                    return false;
                }
            } else if (holder.mControl == &control) {
                return false;
            }
        }
    }
    return true;
}

// Whether the pointer of a player is on the screen or close to it
bool ControlsManipulatorManager::checkPlayerPointer(u32 player) {
    if (player > 4) {
        goto outside;
    }
    {
        const ControlManipulatorHolder& holder = mHolders[player];
        if (!holder.mIsPointerActive) {
            return false;
        }
        const Section* section = SectionMgr::sInstance->mCurSection;
        if (holder.mPointerPosition.x > 0.6f * section->mPointerTranslationBoxSize.x) {
            return false;
        }
        if (holder.mPointerPosition.x < -0.6f * section->mPointerTranslationBoxSize.x) {
            return false;
        }
        if (holder.mPointerPosition.y > 0.6f * section->mPointerTranslationBoxSize.y) {
            return false;
        }
        return !(holder.mPointerPosition.y < -0.6f * section->mPointerTranslationBoxSize.y);
    }
outside:
    return false;
}

// How far another control is in a direction. A control on the other side can be reached by leaving the screen, if that is
// allowed. Returns 0xffffffff if the control cannot be reached.
u32 ControlManipulator::calcDistance(const ControlManipulator& from, const ControlManipulator& to, s32 direction,
    bool hasHorizontalWrapping, bool hasVerticalWrapping) {
    if (&from == &to) {
        return -1;
    }
    EGG::Vector2f forward;
    if (direction & DIRECTION_UP) {
        forward.y = from.mBox.mSize.y;
    } else if (direction & DIRECTION_DOWN) {
        forward.y = -from.mBox.mSize.y;
    } else {
        forward.y = 0.0f;
    }
    if (direction & DIRECTION_RIGHT) {
        forward.x = from.mBox.mSize.x;
    } else if (direction & DIRECTION_LEFT) {
        forward.x = -from.mBox.mSize.x;
    } else {
        forward.x = 0.0f;
    }
    forward.normalise();

    const ControlBoundingBox& a = from.mBox;
    const ControlBoundingBox& b = to.mBox;
    switch (direction) {
    case DIRECTION_UP:
    case DIRECTION_DOWN:
    case DIRECTION_RIGHT:
    case DIRECTION_LEFT: {
        s32 wrapX;
        s32 wrapY;
        switch (direction) {
        case DIRECTION_UP:
            wrapX = 0;
            wrapY = !(b.mCenter.y - b.mSize.y > a.mCenter.y && b.mCenter.y > a.mCenter.y + a.mSize.y);
            break;
        case DIRECTION_DOWN:
            wrapX = 0;
            wrapY = -!(b.mCenter.y + b.mSize.y < a.mCenter.y && b.mCenter.y < a.mCenter.y - a.mSize.y);
            break;
        case DIRECTION_RIGHT:
            wrapX = !(b.mCenter.x - b.mSize.x > a.mCenter.x && b.mCenter.x > a.mCenter.x + a.mSize.x);
            wrapY = 0;
            break;
        case DIRECTION_LEFT:
            wrapX = -!(b.mCenter.x + b.mSize.x < a.mCenter.x && b.mCenter.x < a.mCenter.x - a.mSize.x);
            wrapY = 0;
            break;
        }
        const Section* section = SectionMgr::sInstance->mCurSection;
        EGG::Vector2f offset;
        if (wrapX == 0) {
            offset.x = b.mCenter.x - a.mCenter.x;
        } else if (hasHorizontalWrapping) {
            offset.x = wrapX * section->mPointerTranslationBoxSize.x + (b.mCenter.x - a.mCenter.x);
        } else {
            return -1;
        }
        if (wrapY == 0) {
            offset.y = b.mCenter.y - a.mCenter.y;
        } else if (hasVerticalWrapping) {
            offset.y = wrapY * section->mPointerTranslationBoxSize.y + (b.mCenter.y - a.mCenter.y);
        } else {
            return -1;
        }
        f32 distance = dot(offset, forward);
        if (distance > 0.0f) {
            EGG::Vector2f sideways(forward.y, -forward.x);
            f32 sidewaysDistance = dot(offset, sideways);
            return distance + sidewaysDistance * sidewaysDistance;
        }
        return -1;
    }
    case DIRECTION_UP | DIRECTION_RIGHT:
    case DIRECTION_UP | DIRECTION_LEFT:
    case DIRECTION_DOWN | DIRECTION_RIGHT:
    case DIRECTION_DOWN | DIRECTION_LEFT: {
        s32 wrapX;
        s32 wrapY;
        switch (direction) {
        case DIRECTION_UP | DIRECTION_RIGHT:
            wrapX = !(b.mCenter.x + b.mSize.x > a.mCenter.x && b.mCenter.x > a.mCenter.x - a.mSize.x);
            wrapY = !(b.mCenter.y + b.mSize.y > a.mCenter.y && b.mCenter.y > a.mCenter.y - a.mSize.y);
            break;
        case DIRECTION_UP | DIRECTION_LEFT:
            wrapX = -!(b.mCenter.x - b.mSize.x < a.mCenter.x && b.mCenter.x < a.mCenter.x + a.mSize.x);
            wrapY = !(b.mCenter.y + b.mSize.y > a.mCenter.y && b.mCenter.y > a.mCenter.y - a.mSize.y);
            break;
        case DIRECTION_DOWN | DIRECTION_RIGHT:
            wrapX = !(b.mCenter.x + b.mSize.x > a.mCenter.x && b.mCenter.x > a.mCenter.x - a.mSize.x);
            wrapY = -!(b.mCenter.y - b.mSize.y < a.mCenter.y && b.mCenter.y < a.mCenter.y + a.mSize.y);
            break;
        case DIRECTION_DOWN | DIRECTION_LEFT:
            wrapX = -!(b.mCenter.x - b.mSize.x < a.mCenter.x && b.mCenter.x < a.mCenter.x + a.mSize.x);
            wrapY = -!(b.mCenter.y - b.mSize.y < a.mCenter.y && b.mCenter.y < a.mCenter.y + a.mSize.y);
            break;
        }
        EGG::Vector2f offset;
        offset.x = b.mCenter.x - a.mCenter.x;
        offset.y = b.mCenter.y - a.mCenter.y;
        f32 distance = dot(offset, forward);
        if (wrapX == 0 && wrapY == 0) {
            if (distance > 0.0f) {
                EGG::Vector2f sideways(forward.y, -forward.x);
                f32 sidewaysDistance = dot(offset, sideways);
                return distance + sidewaysDistance * sidewaysDistance;
            }
            return static_cast<s32>(distance) + 0x80000000;
        }
        if (hasHorizontalWrapping || hasVerticalWrapping) {
            return static_cast<s32>(distance) + 0x80000000;
        }
        return -1;
    }
    }
    return -1;
}

// Like calcDistance without leaving the screen, but the distance to the side counts twice.
u32 ControlManipulator::calcDistanceLinear(
    const ControlManipulator& from, const ControlManipulator& to, s32 direction) {
    if (&from == &to) {
        return -1;
    }
    const ControlBoundingBox& a = from.mBox;
    const ControlBoundingBox& b = to.mBox;
    if (direction & DIRECTION_UP) {
        if (b.mCenter.y <= a.mCenter.y || b.mCenter.y + a.mSize.y <= a.mCenter.y + a.mSize.y ||
            b.mCenter.y - a.mSize.y <= a.mCenter.y - a.mSize.y) {
            return -1;
        }
    } else if (direction & DIRECTION_DOWN) {
        if (b.mCenter.y >= a.mCenter.y || b.mCenter.y - b.mSize.y >= a.mCenter.y - a.mSize.y ||
            b.mCenter.y + b.mSize.y >= a.mCenter.y + a.mSize.y) {
            return -1;
        }
    }
    if (direction & DIRECTION_RIGHT) {
        if (b.mCenter.x <= a.mCenter.x || b.mCenter.x + b.mSize.x <= a.mCenter.x + a.mSize.x ||
            b.mCenter.x - b.mSize.x <= a.mCenter.x - a.mSize.x) {
            return -1;
        }
    } else if (direction & DIRECTION_LEFT) {
        if (b.mCenter.x >= a.mCenter.x || b.mCenter.x - b.mSize.x >= a.mCenter.x - a.mSize.x ||
            b.mCenter.x + b.mSize.x >= a.mCenter.x + a.mSize.x) {
            return -1;
        }
    }
    EGG::Vector3f offset = VEC3_sub(b.mCenter, a.mCenter);
    f32 distance;
    f32 sidewaysDistance;
    switch (direction) {
    case DIRECTION_UP:
    case DIRECTION_DOWN:
        distance = abs(offset.y);
        sidewaysDistance = abs(offset.x);
        return 2.0f * sidewaysDistance + distance;
    case DIRECTION_RIGHT:
    case DIRECTION_LEFT:
        distance = abs(offset.x);
        sidewaysDistance = abs(offset.y);
        return distance + 2.0f * sidewaysDistance;
    case DIRECTION_UP | DIRECTION_RIGHT:
    case DIRECTION_DOWN | DIRECTION_LEFT:
        distance = abs(offset.x + offset.y);
        sidewaysDistance = abs(offset.x - offset.y);
        return distance + 2.0f * sidewaysDistance;
    case DIRECTION_UP | DIRECTION_LEFT:
    case DIRECTION_DOWN | DIRECTION_RIGHT:
        distance = abs(offset.x - offset.y);
        sidewaysDistance = abs(offset.x + offset.y);
        return 2.0f * sidewaysDistance + distance;
    }
    return -1;
}

s32 countPlayers(u32 players) {
    s32 count = 0;
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        if (players & (1 << i)) {
            count++;
        }
    }
    return count;
}

} // namespace UI
