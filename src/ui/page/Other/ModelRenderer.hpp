#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/ModelRenderer.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>

namespace UI {

struct ModelRendererParams {
    void reset();
    CharacterId mCharacter;
    KartId mKart;
    bool mIsVisible; //0x8
    u8 unk_0x9;
    u8 padding[2];
}; //total size 0xC

class ModelRendererValues {
public:
    void setValues(EGG::Vector2f translation, f32 scale); //805f8b24
    EGG::Vector2f mTranslation;
    f32 mScale;
}; //0xc
//_sinit_ at 805f5fe8

struct ModelRendererValuesVariant { //3types
    ModelRendererValues mValues[3]; //xC to traverse the array
}; //0x24

struct ModelRendererValuesAlignment { //9 variants
    ModelRendererValuesVariant mVariants[9]; //x24 to traverse the array
}; //0x144

struct ModelRendererValuesFormat {
    ModelRendererValuesAlignment mAlignments[10]; //x144 alignment
}; //total size 0xca8

class ModelRendererValuesHolder {
public:
    void init(); //805f5ffc
    ModelRendererValues* getValues(CharacterId id, u32 variantType, u32 type); //805f5fa4 variant type from model control
    ModelRendererValuesFormat mModelRendererValuesFormat[2]; //widePage vs non wide page
    u8 mAlignment[48]; //0x1950 48 for 48 characters, 0 default, 1 centered, idk others
}; //total size 0x1980

namespace Pages {
class ModelRenderer : public Page { //ID 0x7f
public:
    static const PageId id = PAGE_MODEL_RENDERER;
    ModelRenderer(); //805f4fd0
    ~ModelRenderer() override; //805f51c8 vtable 808b9c00
    void onInit() override; //0x28 805f5230
    void onDispose() override; //0x2c 805f5504
    void onActivate() override; //0x30 805f5520   
    void beforeEntranceAnimations() override; //0x38 805f56d4
    void beforeExitAnimations() override; //0x40 805f56d8
    void beforeControlUpdate() override; //0x48 805f56dc
    NW4R_UT_RTTI_DECL(ModelRenderer);
    void requestCharacterModel(u8 hudSlotId, CharacterId id); //805f56e0
    void requestKartModel(u8 hudSlotId, KartId id); //805f5958
    void requestBackgroundModel(BackModelType type); //805f5984
    void setModelVisibility(u32 hudSlotId, bool isDriverVisible, bool isKartVisible); //805f59ac
    void setBackgroundModelVisibility(bool isVisible); //805f5a30
    void loadKartModelsByCharacter(u32 hudSlotId, CharacterId id); //805f570c loads the models for a character, called when a character is selected
    static u32 getVariantType(u8 hudSlotId); //805f5a98 depends on section Id
    static u8 getModelCount(SectionId sectionId); //805f5d58
    static void prepareParams(u8 playerId); //805f5c94 transition from charSelect to kartSelect

    GXTexObj* getModelTexObj(u8 hudSlotId); //805f5a4c for karts and characters
    GXTexObj* getBackgroundModelTexObj() const; //805f5a70
    ManipulatorManager mManipulatorManager; //0x44
    ModelRendererParams mParams[4]; //0x54 one per local player
    u8 mModelCount; //0x84
    u8 padding[3];
    f32 unk_0x88;//0x88
    u8 unk_0x8C[0x94 - 0x8C];
    ModelRendererValuesHolder mModelRendererValuesHolder; //0x94
}; //1a14
static_assert(sizeof(ModelRenderer) == 0x1A14);
}//namespace Pages

} // namespace UI
