#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/SectionPad.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>


namespace UI {

struct PadInfo {
    enum Status {
        STATUS_CONNECTED,
        STATUS_WAITING_FOR_INPUT,
        STATUS_DISCONNECTED,
        STATUS_UNKNOWN_3
    };
    struct ControllerID { //don't use, bad codegen
        u32 mChannel : 24;
        u32 mKind : 8; //0x11, 12, 13, 24 for wheel, nunchuck, classic, gcn
    };
    u32 mControllerID; //0x0, new pads will be there, so this is kind of an "old ID" variable
    u32 mControllerIDActive; //0x4
    Status mStatus; //0x8 if it's 1, controllerHolder will be held at 0 until input is pressed
    System::KPadPlayer* mControllerHolder; //0xc
}; //0x10

class SectionPad {
public:
    SectionPad(); //8061ae6c
    virtual ~SectionPad(); //8061ae7c vtable 808bb440
    void resetPad(u32 hudSlotId); //8061b7c4 calls Input::Manager's reset Pads
    void requestPad(u8 id); //8061b6ec resets Pad and sets status to 1
    void resetAllPads(); //8061bcc8
    void init(); //8061aebc
    void update(); //8061af20
    u32 getCurrentID(u32 hudSlotId) const; //8061b358
    u32 getNewID(u32 hudSlotId) const; //8061b378
    bool hasAController(u32 hudSlotId) const; //8061b3cc
    void resetPadsStatus(); //8061b9a0
    void resetPadsStatusAndSet0x54(bool value); //8061b338
    s32 getFirstDeactivatedPad(); //8061b9bc returns hudslotId of 1st player with no active pad, -1 if every local player has a pad
    System::KPadPlayer* getControllerHolder(u32 hudSlotId) const; //8061b398 returns 0 if active type != stored type
    System::KPadPlayer* getControllerHolderByIdx(u32 idx); //8061bdbc doesn't care if not active

    void setDriftType(u32 hudSlotId, u16 isDriftAuto) const; //8061b420
    bool isDriftAuto(u32 hudSlotId) const; //8061b440
    void setID(u32 hudSlotId, u32 ID); //8061b490

    void enablePointer(bool isPointerEnabled); //8061bd14
    void assignConnectedPad(); //8061b4a8 gives the first connected controller to player 1
    void applyPads(); //8061b5a4 passes the controllers of all players on to the KPadDirector
    void setPadDisconnected(u32 hudSlotId); //8061b89c notifies a pad has been disconnected
    void disconnectPad(u32 hudSlotId); //8061b8b0 will only work if status is to connected
    bool has4WiimotePads(); //8061bc54
    static bool hasControllerChanged(u32 newID, u32 oldID); //8061ba48

    static ControllerType getType(u32 ID); //8061bfac
    static u32 calculateID(); //8061be40

    PadInfo padInfos[5]; //0x4 5th seems to correspond to the dummy in input data
    u8 unk_0x54; //set to 1 by reset and init but never read
    u8 unk_0x55[3]; //padding?
    u32 mLocalPlayerBitfield; //0x58 if bit i is set, local player i is active
}; //Total size 0x5C
static_assert(sizeof(SectionPad) == 0x5c);

} // namespace UI
