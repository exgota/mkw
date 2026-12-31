#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/Manipulator.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {
class ControlManipulator;
} // namespace UI

namespace UI {

enum Action { //each value represent an action, itself represented by an actionHandler in PushButton's pageElementActionHolder and a bool in the same struct 
    FORWARD_PRESS = 0, //2 or A
    BACK_PRESS    = 1, //1 or B
    START_PRESS   = 2, //+ or start
    UP_PRESS      = 3, //
    DOWN_PRESS    = 4,
    LEFT_PRESS    = 5,
    RIGHT_PRESS   = 6,
    UNK_PRESS     = 7,
    SWITCH_PRESS  = 8  //minus X and Z
};

enum Directions {
    DIRECTION_NONE,
    DIRECTION_UP = 0x1,
    DIRECTION_DOWN = 0x2,
    DIRECTION_RIGHT = 0x4,
    DIRECTION_LEFT = 0x8
};

class ButtonInfo {
public:
    ButtonInfo(); //805eee24
    virtual ~ButtonInfo(); //805eeed0 vtable 808b9a80
    virtual void reset();  //0xc 805eef10, calls reset
    virtual void update(const System::KPadPlayer* controllerHolder); //0x10 805eef20
    virtual void init(); //0x14 805ef138
    u32 mPressTimes[9]; //0x4 see actions enum
    bool mLockAction[9]; //0x28 set to true if button was held OR manually; this is used to prevent rapidfire non-stick presses
    u8 padding[3];
}; //total size 0x34
static_assert(sizeof(ButtonInfo) == 0x34);

class ControlButtonInfo : public ButtonInfo {
public:
    ControlButtonInfo(); //805ef780 always inlined
    ~ControlButtonInfo() override; //805ef848 vt 808b9a30 at 0x8
    void reset() override;  //0xc 805ef888, calls reset
    void update(const System::KPadPlayer* controllerHolder) override; //0x10 805ef898
    void init() override; //0x14 805ef958
    void lockNonDirectionalActions(); //805ef9ec only for 1 frame
    bool isADirectionHeldForMultipleOf15(bool allowMultiples); //805efa70 otherwise only 0 frames will return true, which is used to know if a direction has JUST been held
    u32 getFramesOnCurControl() const; //805efadc
    Directions mDirection; //0x34, almost certainly wrong
    u32 mFramesOnCurControl; //0x38
    bool mIsPointerActive; //0x3c
    u8 unk_0x3D[3]; //padding?
    EGG::Vector2f mPointerPosition; //0x40
    bool mEnabled; //0x48 if this control button info is taking inputs
    u8 unk_0x49[3]; //padding?
    ControlManipulator* mChildManipulator; //set by controls that have children like RadioControl or TabControl
    u8 unk_0x50[0x54 - 0x50];
};//0x54
static_assert(sizeof(ControlButtonInfo) == 0x54);

class ControlManipulatorHolder { //holds an action holder
public:
    ControlManipulatorHolder(); //805f0a98
    ~ControlManipulatorHolder(); //805f0b94

    ControlManipulator* mCurManipulator;
    u32 mCurChildId; //for controls that have children like RadioControl or TabControl
    ControlButtonInfo mInfo; //0xC
}; //total size 0x5C
static_assert(sizeof(ControlManipulatorHolder) == 0x5C);

class ManipulatorManager { //PARENT
public:
    ManipulatorManager(); //805eeb68  808b9a98
    NW4R_UT_RTTI_DECL(ManipulatorManager);
    virtual ~ManipulatorManager(); //805eeb8c
    virtual void init(u32 localPlayerBitfield, bool isMultiplayer); //0x10 805eebcc r4 related to inputs
    virtual void* getHolderList() const; //805f2cf4, just a blr as no list
    virtual void checkActions(); //0x18 805eec58
    virtual void activate(u32 hudSlotId, u32 localPlayerBitfield2, bool isMultiplayer); //805eec5c
    virtual void onDeactivate(bool isMultiplayer); //0x20 805eece8
    virtual void onReset(); //0x24 805eed84
    virtual void onActivate(); //0x28 805f2cf0
    virtual void update(); //0x2c 805eed98 checks controller type but does nothing with it
    virtual bool isPointerEnabled(); //0x30 805f2ce8 returns false which then disables wii pointer?
    virtual bool checkPlayerPointer(); //805cedc4

    void updatePlayerBitfield2(u32 localPlayerBitfield); //805eec50
    void load(); // 805eed70
    static const System::KPadPlayer* getPad(s32 player); //805eee0c

    u32 mActiveLocalPlayerBitfield; //0x4 if bit i is set then local player i's inputs work    
    u32 mLocalPlayerBitfield; //0x8

    bool mInaccessible; //0xC if set to true, actions are blocked
    bool mIsMultiplayer;
    bool unk_0xe;
    u8 unk_0xf;
    static const System::KPadPlayer* getControllerHolder(u8 id); //805eee0c
};//total size 0x10
static_assert(sizeof(ManipulatorManager) == 0x10);

class PageManipulatorManager : public ManipulatorManager { //sets actions for page, equivalent to ControlsManipulatorManager but for pages 80601d04 checks actions
public:
    PageManipulatorManager(); //805ef240
    NW4R_UT_RTTI_DECL(PageManipulatorManager);
    ~PageManipulatorManager() override; //0xc 805ef2fc
    void init(u32 localPlayerBitfield, bool isMultiplayer) override; //0x10 805ef364
    void checkActions() override; //0x18 805ef43c
    void activate(u32 hudSlotId, u32 localPlayerBitfield2, bool isMultiplayer) override; //805ef5a8
    void onReset() override; //0x24 805ef688
    void setGlobalHandler(Action input, const PtmfHolderBase_1A<void, u32>& handler, bool isTriggered); //805ef768 see ManipulatorHandlers.hpp
    const PtmfHolderBase_1A<void, u32>* mGlobalHandlers[9]; //0x10 805f15cc, first arg is buttin info id
    bool mIsTriggered[9]; //0x34
    u8 unk_0x3D[3]; //padding
    ButtonInfo mButtoninfoArray[5]; //0x40 5th corresponds to Input::Manager's dummy controller
}; //Total Size 0x144
static_assert(sizeof(PageManipulatorManager) == 0x144);

class ControlsManipulatorManager : public ManipulatorManager { //contains multiple action handlers, tied to a page
public:
    typedef int(*CalcDistanceFunc)(const ControlManipulator& subject, const ControlManipulator& other, Directions direction);
    ControlsManipulatorManager(); //805f09a8
    NW4R_UT_RTTI_DECL(ControlsManipulatorManager);
    ~ControlsManipulatorManager() override; //805f0bd4
    void init(u32 localPlayerBitfield, bool isMultiplayer) override; //0x10 805f0c48
    void* getHolderList() const override; //805f0e30
    void checkActions() override; //0x18 805f0e94
    void activate(u32 activeLocalPlayerBitfield, u32 localPlayerBitfield, bool isMultiplayer) override; //805f1bc0
    void onDeactivate(bool isMultiplayer) override; //805f1cf4 //0x20
    void onReset() override; //0x24 805f1e14
    void onActivate() override; //0x28 805f1f3c
    void update() override; //805f1f40 0x2c y
    bool isPointerEnabled() override; //805f2cd4 returns true, maybe means pointer is enabled?
    bool checkPlayerPointer() override; //805f22d4

    //Most funcs are inlined
    void addControlManipulator(ControlManipulator* manipulator); //805f0d44 adds it to the list
    void setGlobalHandler(Action id, const PtmfHolderBase_1A<void, u32>& handler, bool repeatable, bool isPointerDisabled); //805f0d84
    void setControlManipulator(u32 hudSlotId, ControlManipulator& manipulator, u32 childId); //805f0da0, for initial selected control
    void setChildControlManipulator(u32 hudSlotId, ControlManipulator& child, u32 childId); //805f20ec
    //0 = all wrapping, 1 = vertical only, 2 = no wrapping, 3 = linear
    void setDistanceFunc(u32 type); //805f0db4 
    void initHolders(int hudSlotId, bool enabled); //805f2100
    bool isActionAllowed(u32 hudSlotId); //805f2134
    bool hasDirectionalGlobalHandler(u8 directions); //805f216c 1,2,8,4 for up, down, left, right, can call it with an or of directions
    bool func_805f21e4(u8 holderId); //weird
    bool func_805f226c(u8 hudSlotId, u8 r5);
    bool isPointerUsed(u32 player); //805f2690

    //! @return Whether a player other than this one has selected this control.
    bool isSelectedByOther(int hudSlotId, const ControlManipulator& manipulator) const {
        bool isSelected = false;
        for (int i = 0; i < 5; i++) {
            if (i != hudSlotId && mHolders[i].mCurManipulator == &manipulator) {
                isSelected = true;
                break;
            }
        }
        return isSelected;
    }

    EGG::List mManipulatorsList; //0x10
    const PtmfHolderBase_2A<void, u32, u32>* mGlobalHandlers[9]; //0x1c 805f15cc, applies to all controls
    bool mRepeatable[9]; //the input triggers the action every 15 frames if this is set to true and the action doesn't change the curManipulator
    bool mIsPointerDisabled[9];
    u8 unk_0x52[2]; //padding?
    ControlManipulatorHolder mHolders[5]; //0x54, 5th corresponds to Input::Manager's dummy controller
    CalcDistanceFunc mDistanceFunc; //0x220
};//total size 0x224
static_assert(sizeof(ControlsManipulatorManager) == 0x224);

class ControlBoundingBox {
public:
    ControlBoundingBox(); //805f058c
    ~ControlBoundingBox(); //805f05cc
    void calculateBounds(); //805f0618
    bool triggerOnSelectHandler(u8 hudSlotId); //805f08a0 inlined, returns false if no handler
    bool triggerOnDeselectHandler(u8 hudSlotId); //805f08f0 inlined, returns false if no handler

    nw4r::lyt::Pane* mTouchPane; //0
    EGG::Vector3f mBoundingBoxOrigin; //0x4
    EGG::Vector2f mBoundingBoxSize; //0x10
    PtmfHolderBase_2A<void, u32, u32>* mOnSelectControlHandler;  //0x18 tied to control's handleSelect
    PtmfHolderBase_2A<void, u32, u32>* mOnDeselectControlHandler; //0x1C
    u32 mChildId; //-1 if not in the array
    u8 mBool_0x24; //0x24, unsure 8063ffd8
    u8 padding[3];
}; //total size 0x28
static_assert(sizeof(ControlBoundingBox) == 0x28);

class ControlManipulator {
public:
    ControlManipulator(); //805efaf8 
    EGG::Link mLink;
    virtual ~ControlManipulator(); //805efbd4 vtable 808b9a20
    void init(u32 childCount, bool r5, bool inaccessible); //805efc48
    inline void setAction(Action id, const PtmfHolderBase_2A<void, u32, u32>& handler, bool repeatable); //805efcf8
    void setEnabledHudSlots(u32 localPlayerBitfield); //805efd14
    bool hasDirectionalHandler(u8 directions); //805efdc8 1,2,8,4 for up, down, left, right, can call it with an or of directions
    bool triggerAction(Action actionId, u8 hudSlotId, u32 childId); //805efe40 (inlined at 805f19ac) childId refers to the childcontrol (like a radio button) whose action is triggered   
    void load(); //805efef4
    void update(); //805f0040
    void getHudColor(GXColorS10* primary, GXColorS10* secondary) const; //805f03dc
    void getHudColorSingle(GXColorS10* out) const; //805f04d8
    int calcDistanceBothWrapping(const ControlManipulator& other,
        Directions direction) const; //805f0d38 calls calcdistance with true, true
    int calcDistanceVerticalWrappingOnly(const ControlManipulator& other,
        Directions direction) const; //805f0e18 calls calcdistance with false, true
    int calcDistanceNoWrapping(const ControlManipulator& other,
        Directions direction) const; //805f0e24 calls calcdistance with false, false
    int calcDistance(const ControlManipulator& other,
        Directions direction, bool hasHorizontalWrapping, bool hasVerticalWrapping) const; //mode: 0 returns 0, 1 only up, 2 both
    int calcDistanceLinear(const ControlManipulator& other, Directions direction) const; //805f2948
    static void getHudSlotIdColor(u8 hudSlotId, GXColorS10* primary, GXColorS10* secondary); //805f0440

    ControlBoundingBox mBoundingBox; //0xC
    ControlBoundingBox* mChildrenControlsBoundingBoxArray; //805efc98 array here 0x34
    u32 mChildrenBoundingBoxCount; //0x38
    ControlsManipulatorManager* mParentManager; //0x3c
    const PtmfHolderBase_2A<void, u32, u32>* mActionHandlers[9]; //each corresponds to an Action, size based on ctor
    bool mRepeatable[9]; //same
    u8 unk_0x6D[3]; //padding?
    u32 mEnabledHudSlotsBitfield; //if bit i is set, listens to player i
    bool unk_0x74; //r5 from init
    bool mInaccessible; //0x75
    u8 unk_0x76[2]; //padding?
    u32 mAllowedPlayerId; //0x78 0 in single, else 1 2 3 4 (5 is everyone is allowed to select the control)
    u32 mActiveFrames; //probably same thing as above
    u32 mDistance; //converted from a float
}; //total size 0x84
static_assert(sizeof(ControlManipulator) == 0x84);

template <typename Control> struct TouchPaneName {
    static char sName[];
};
template <typename Control> char TouchPaneName<Control>::sName[] = "touch";

// The pane that marks where one of the parts of a control can be touched.
template <typename Control> inline nw4r::lyt::Bounding* getTouchPane(Control& control) {
    return dynamicCast<nw4r::lyt::Bounding>(control.getPaneByName(TouchPaneName<Control>::sName));
}

} // namespace UI
