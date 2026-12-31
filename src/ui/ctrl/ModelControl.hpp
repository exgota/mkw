#pragma once

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/ModelControl.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/page/Other/ModelRenderer.hpp>

namespace UI {

//_sinit_ at 805f4fac

class BackGroundModelControl : public LayoutUIControl {
public:
    BackGroundModelControl(); //805f2d30
    ~BackGroundModelControl() override; //805f2d6c vtable 808b9b84
    void initSelf() override; //0x18 805f2ea4
    void onUpdate() override; //0x1c 805f2ea8
    NW4R_UT_RTTI_DECL(BackGroundModelControl);
    const char* getTypeName() const override; //0x2c 805f2d24
    void load(); //805f2dc4
    void requestModel(BackModelType type); //805f2e84
    BackModelType mCurType; //0x174
    BackModelType mNewType; //0x178 if new and cur do not match, request a change
    s16 mOpacity; //decreased as the old model fades, then increased back to 0x00FF
    bool mHasNewType; //0x17e checked by update every frame
    u8 padding;
}; //0x180
static_assert(sizeof(BackGroundModelControl) == 0x180);

class DriverModelControl : public LayoutUIControl {
public:
    DriverModelControl(); //805f3248
    ~DriverModelControl() override; //805f3284 vtable 808b9b48
    void initSelf() override; //0x18 805f3568
    void onUpdate() override; //0x1c 805f356c
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 805f37e4
    NW4R_UT_RTTI_DECL(DriverModelControl);
    const char* getTypeName() const override; //805f3238
    void load(const char* ctrName, s32 hudSlotId); //805f32dc
    void setAnimationType(PageId id); //805f346c sets 0x180
    void requestModel(CharacterId id); //805f3494
    void setModelPositionOnAnim(); //805f3830 called by Initself
    u8 mHudSlotId; //0x174
    u8 unk_0x175[3]; //might be padding
    u32 mVariantType; //0x178 value based on sectionId 805f5a98
    CharacterId mCurCharacter;
    u8 mAnimationType; //0x180 0 = fade in 1 = fade out 
    f32 unk_0x184; //some sort of scale factor for the transition
};//total size 0x188
static_assert(sizeof(DriverModelControl) == 0x188);

class VehicleModelControl : public LayoutUIControl { //this c
public:
    VehicleModelControl(); //805f39bc 
    ~VehicleModelControl() override; //805f39f8 vtable 808B9B0C
    void initSelf() override; //0x18 805f3c8c
    void onUpdate() override; //0x1c 805f3cf8
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //0x20 805f40a4
    NW4R_UT_RTTI_DECL(VehicleModelControl);
    const char* getTypeName() const override; //805f39ac
    void load(const char* ctrName, u8 hudSlotId); //805f3a50
    void requestModel(KartId id); //805f3bc4
    void setModelPositionOnAnim(); //805f4110
    void setAnimationType(PageId id); //805f3b98
    u8 mHudSlotId; //0x174
    u8 unk_0x175[3]; //might be padding
    u32 mMode; //0x178
    u8 mAnimationType; //0 = fade in 1 = fade out 
    u8 unk_0x17D[3]; //might be padding
    f32 unk_0x180;
}; //Total size 0x184
static_assert(sizeof(VehicleModelControl) == 0x184);

class NoteModelControl : public LayoutUIControl {
public:
    NoteModelControl(); //805f42b4 vtable 808b9ad0
    ~NoteModelControl() override; //805f42f0
    void initSelf() override; //805f44c0
    void onUpdate() override; //805f45f8
    void setPositionAnim(Element& positionAndScale, f32 curFrame) override; //805f4cfc
    NW4R_UT_RTTI_DECL(NoteModelControl);
    const char* getTypeName() const override; //805f42a4
    void load(const char* ctrName, u8 hudSlotId); //805f4348
    void setAnimationType(PageId id); //805f44a0
    void setModelPositionOnAnim(); //805f4e4c
    u8 mHudSlotId; //0x174
    u8 unk_0x175[3]; //might be padding
    s32 mVariantType; //0x178, the variant is determined from it "1P_1Div", "2P_4Div" for example
    u8 mAnimationType;
    u8 unk_0x17D[3]; //might be padding
}; //total size 0x180
static_assert(sizeof(NoteModelControl) == 0x180);

} // namespace UI
