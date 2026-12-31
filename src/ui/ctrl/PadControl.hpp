#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/System/RecognizePad.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>

namespace UI {

//_sinit_ at 80601958
class PadControl : public LayoutUIControl {
public:
    PadControl(); //806012bc
    ~PadControl() override; //806012f8 808ba4f8
    void initSelf() override; //80601410 0x18
    void onUpdate() override; //8060147c 0x1c
    NW4R_UT_RTTI_DECL(PadControl);
    const char* getTypeName() const override; //0x2c 806012b0
    void load(const char* folderName, const char* ctrName, const char* variant, s32 hudSlotId, bool isMultiplayer, s32 padSource, u32 padId); //80601350
    void setParams(s32 hudSlotId, bool isMultiplayer, s32 padSource); //80601554
    void setPadID(u32 padId); //80601564
    void updateFromParams(); //806015a4 update displayed image and msg based on params (0x174/0x180)
    void registerPad(); //8060156c

    //! Which pad the control shows.
    enum PadSource {
        PAD_FIXED, //the pad that was given
        PAD_CURRENT, //the pad the player holds now
        PAD_NEW, //the pad the player is switching to
    };

    s32 mHudSlotId; //0x174
    u32 mPadId; //0x178 player slot and controller type
    bool mIsMultiplayer; //0x17c show the number and colour of the player
    u8 padding[3];
    s32 mPadSource; //0x180
}; //total size 0x184
static_assert(sizeof(PadControl) == 0x184);

class PadControlScaleFade : public PadControl {
public:
    PadControlScaleFade(); //8060170c
    ~PadControlScaleFade() override; //80601748 vtable 808ba4bc
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //806017a4 0x20
    NW4R_UT_RTTI_DECL(PadControlScaleFade);
    const char* getTypeName() const override; //0x2c
}; //total size 0x184

class RecognizePadWindow : public LayoutUIControl {
public:
    RecognizePadWindow(); //806017e4
    ~RecognizePadWindow() override; //80601820
    void initSelf() override; //806018f4 0x18
    void onUpdate() override; //806018f8 0x1c
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //806018fc 0x20
    NW4R_UT_RTTI_DECL(RecognizePadWindow);
    const char* getTypeName() const override; //0x2c 806017d4
    void load(const char* folderName, const char* ctrName, const char* variant); //80601878
};
static_assert(sizeof(RecognizePadWindow) == 0x174);

} // namespace UI
