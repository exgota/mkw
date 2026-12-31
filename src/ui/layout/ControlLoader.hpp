#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Layout/ControlLoader.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/layout/Layout.hpp>
#include <ui/file/BRCTR.hpp>

namespace UI {

class LayoutUIControl;

class ControlLoader {
public:
    explicit ControlLoader(LayoutUIControl* control); //805c2c18
    ~ControlLoader(); //805c2c20
    //Anims should be formatted the following way: GROUP NAME 1, ANIM NAME1, ANIM NAME 2..., EMPTY STRING, GROUP NAME 2, ANIM NAME 1 etc...
    void load(const char* folderName, const char* ctrName, const char* variant, const char** animNames); //805c2c60
    void loadBRCTR(const char* path); //805c2e80 inlined
    void loadAnimations(const char** animNames, const char* ctrName, const char* variant); //805c2f34
    BRCTRVariant* getVariant(const char* variant); //805c3328 inlined
    void loadVariant(const BRCTRVariant* variants); //805c33a8
    void loadMessages(const BRCTRVariant* variants); //805c2df8
    void loadPictures(const char* folderName, const BRCTRVariant* variants); //805c3550 inlined
    //! @param idx Set to where the name of the group stands in the list.
    //! @return Which group of the list has this name, or -1.
    static s32 findGroup(const char* name, const char** animNames, s32* idx); //805c3218
    //! @return Which animation of the group has this name, or -1.
    static s32 findAnimation(const char* name, const char** animNames); //805c32b0
    LayoutUIControl* mLayoutUIControl;
    BRCTR* mBrctrRawFile; //0x4
    BRCTRAnimSubHeader* mAnimSubHeader; //0x8
    BRCTRAnimGroup* mGroups; //0xC
    BRCTRAnimation* mAnimations; //0x10
    BRCTRLayoutSubHeader* mLayoutSubHeader; //0x14
    BRCTRVariant* mVariants; //0x18
    BRCTRMessage* mMessages; //0x1c
    BRCTRPicture* mPictures; //0x20
    const char* mNameTable; //0x24

private:
    const char* getName(u16 offset) const { return mNameTable + offset; }
} __attribute__((aligned(8)));//Total Size 0x28
static_assert(sizeof(ControlLoader) == 0x28);

} // namespace UI
