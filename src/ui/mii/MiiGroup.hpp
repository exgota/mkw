#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/Mii/MiiGroup.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/MiiManager.hpp>
#include <ui/UITypes.hpp>

namespace UI {

//! One rendered icon.
class MiiTexObj {
public:
    GXTexObj mTexObj;
    bool mHasMiiObj; //0x20 set once the icon is rendered
    u8 padding[3];
}; //0x24
static_assert(sizeof(MiiTexObj) == 0x24);

//! Some Miis and their icons, in up to seven sizes and poses.
class MiiGroup {
public:
    enum { TEXTURE_COUNT = 7 };

    MiiGroup(); //805f9e78
    virtual ~MiiGroup(); //805f9f58 vtable 808b9f68
    //! @param[in] usedTextures One bit for each kind of icon that is needed.
    void init(s32 miiCount, s32 usedTextures, EGG::Heap* heap); //805fa04c
    void reset(); //805fa370
    void resetCreationParams(); //805fa3c4

    void addMii(s32 idx, Mii* mii); //805fa3fc
    void loadGeneratedMii(s32 idx, bool useFirstParam); //805fa580
    void loadMii(s32 idx, const RFLStoreData* data); //805fa610
    void loadOfficialMii(s32 idx, s32 officialIdx); //805fa678
    void loadMii(s32 idx, const RFLCreateID* id); //805fa6e0
    void loadDefaultMii(s32 idx, u16 defaultIdx); //805fa748
    void loadControllerMii(s32 idx, u32 hudSlotId, u16 controllerIdx); //805fa7b0
    void loadPlayerMii(s32 idx, s32 playerId, u16 playerIdx); //805fa8b8

    Mii* getMii(s32 idx); //805fa930
    bool hasMii(s32 idx) { return getMii(idx) != nullptr; }
    void setMiiShown(s32 idx, bool isShown); //805fa940
    const GXTexObj* getMiiTexObj(u32 idx, u32 textureIdx) const; //805fa964
    bool hasMiiTexObjs(s32 idx) const; //805fa97c tests all textures
    void deleteMii(s32 idx); //805faa84
    void moveMii(s32 srcIdx, s32 dstIdx); //805faba8
    void copyMii(s32 srcIdx, s32 dstIdx); //805fabf4
    void copyMiiFrom(const MiiGroup& other, s32 srcIdx, s32 dstIdx); //805faf34

private:
    void renderMii(s32 idx, u32 textureIdx, Mii* mii); //805fb38c
    void* getImage(s32 idx, u32 textureIdx); //805fb4cc
    const void* getImage(s32 idx, u32 textureIdx) const; //805fb504
    static u32 getImageSize(u32 textureIdx); //805fb53c
    //! The character whose body the Mii gets.
    static CharacterId getCharacter(const Mii* mii, s32 outfit); //805fb558
    void emptyMethod(); //805fb5b8 not called, original name unknown

public:
    Mii** mMii; //0x4 pointer to the array of the miis loaded
    //Array of pointers to MiiTexObj arrays, each of size MiiCount
    MiiTexObj* mTexObj[TEXTURE_COUNT]; //0x8
    u8* mBuffer; //0x24 the images of all icons
    s32 mMiiCount; //0x28
    EGG::UnitHeap* mUnitHeap; //0x2c
    System::MiiGroupParam mCreationParams; //0x30
    System::MiiGroupParam mCreationParams2; //0x64
}; //Total Size 0x98
static_assert(sizeof(MiiGroup) == 0x98);

} // namespace UI
