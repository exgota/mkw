// The controls behind which the menus show 3D models: the background, a character, a vehicle, and the pair of a player
// who plays with others or races a ghost. The page ModelRenderer draws every model into a texture for them.
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW), names informed by mkw-sp (MIT, Copyright
// 2021-2023 Pablo Stebler).

#pragma legacy_struct_alignment off

#include <system/RaceConfig.hpp>
#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/ModelControl.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/ModelRenderer.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/section/SectionParams.hpp>


using nw4r::ut::detail::RuntimeTypeInfo;

// A model of a character that sits on a vehicle.
struct MenuDriverModel {
    enum State {
        STATE_CHARACTER = 0, // stands alone
        STATE_GHOST = 1,
        STATE_VEHICLE = 2,
        STATE_READY = 3,
    };

    void switchState(s32 playerId, State animation);

    u8 _00[8];
    s32 mAnimation; // 0x08
    u8 _0c[8];
    s32 mVehicle; // 0x14
};

struct MenuDriverModelMgr {
    void setGhostDriver(s32 character, System::Mii* mii);

    s32 getAnimation(u8 playerId) const {
        return mPlayers[(s32)playerId].mModel != nullptr ? mPlayers[(s32)playerId].mModel->mAnimation : 0;
    }
    void setAnimation(u8 playerId, MenuDriverModel::State animation) {
        if (mPlayers[playerId].mModel != nullptr) {
            mPlayers[playerId].mModel->switchState(playerId, animation);
        }
    }
    void setVehicle(u8 playerId, s32 vehicle, MenuDriverModel::State animation) {
        if (mPlayers[playerId].mModel != nullptr) {
            if (vehicle != -1) {
                mPlayers[playerId].mModel->mVehicle = vehicle;
            }
            mPlayers[playerId].mModel->switchState(playerId, animation);
        }
    }

    u8 _00[0x18];
    struct {
        MenuDriverModel* mModel;
        u8 _4[8];
    } mPlayers[4]; // 0x18
};

struct MenuModelLoader {
    bool isLoaded(u8 playerId) const { return mPlayers[playerId].mIsLoaded; }

    u8 _00[8];
    struct {
        u8 _0[9];
        bool mIsLoaded; // 0x9
        u8 _a[6];
    } mPlayers[4]; // 0x08
};

struct MenuModelMgr {
    static MenuModelMgr* sInstance;

    u8 _00[0x14];
    MenuDriverModelMgr* mDrivers; // 0x14
    MenuModelLoader* mLoader;     // 0x18
};

namespace UI {
namespace Pages {
// The page that shows the ghost of the ghost race channel.
class GhostRaceMgr : public Page {
public:
    NW4R_UT_RTTI_DECL(GhostRaceMgr);
    const ::System::RawGhostFile* getGhost() const { return &mGhost; }

    u8 _44[0x2c];
    ::System::RawGhostFile mGhost; // 0x70
};
} // namespace Pages
} // namespace UI

extern "C" {
void fn_1_E532C(UI::Pages::ModelRenderer*, u8 playerId, s32 character); // requestCharacterModel
void fn_1_E55A4(UI::Pages::ModelRenderer*, u8 playerId, s32 vehicle);   // requestKartModel
void fn_1_E55D0(UI::Pages::ModelRenderer*, s32 type);                   // requestBackgroundModel
void fn_1_E567C(UI::Pages::ModelRenderer*, bool isVisible);             // setBackgroundModelVisibility
GXTexObj* fn_1_E5698(UI::Pages::ModelRenderer*, u8 playerId);           // getModelTexObj
GXTexObj* ModelRenderer_getBackgroundModelTexObj(UI::Pages::ModelRenderer*);                        // getBackgroundModelTexObj
s32 ModelRenderer_getVariantType(s32 playerId);                                           // getVariantType
UI::ModelRendererValues* ModelValuesHolder_getValues(UI::ModelRendererValuesHolder*, s32 character, s32 variant, s32 type);
}

namespace UI {

enum {
    VARIANT_GHOST = 8,
};

enum {
    PLACE_CHARACTER = 0,
    PLACE_VEHICLE = 1,
    PLACE_BOTH = 2,
};

template <typename T, const RuntimeTypeInfo* TYPE> static inline T* castDerivedPage(Page* page) {
    const RuntimeTypeInfo* type = TYPE;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return static_cast<T*>(page);
    }
    return nullptr;
}

// The page, if it is of this class.
template <typename T, const RuntimeTypeInfo* TYPE> static inline T* castPage(Page* page) {
    if (page == nullptr) {
        return nullptr;
    }
    return castDerivedPage<T, TYPE>(page);
}

static inline Section* getSection() { return SectionMgr::sInstance->mCurSection; }

static inline bool isSection(SectionId sectionId) { return getSection()->getSectionId() == sectionId; }

static inline Page* getAnyPage(Section* section, PageId pageId) { return section->mPages[pageId]; }

static inline Pages::ModelRenderer* getModelRenderer() {
    return castPage<Pages::ModelRenderer, &Pages::ModelRenderer::typeInfo>(getAnyPage(getSection(), PAGE_MODEL_RENDERER));
}

static inline MenuDriverModelMgr* getDrivers() {
    return MenuModelMgr::sInstance != nullptr ? MenuModelMgr::sInstance->mDrivers : nullptr;
}

static inline AnimationGroup& getAnimationGroup(UIAnimator& animator, u32 groupId) {
    return animator.getAnimationGroupById(groupId);
}

const char* BackGroundModelControl::getTypeName() const { return "BackGroundModelControl"; }

BackGroundModelControl::BackGroundModelControl() {}

BackGroundModelControl::~BackGroundModelControl() {}

void BackGroundModelControl::load() {
    static const char sGroup[] = "Loop";
    static const char sLoop[] = "Loop";
    mHasNewType = false;
    mOpacity = 0;
    ControlLoader loader(this);
    const char* animations[] = {sGroup, sLoop, nullptr, nullptr};
    loader.load("model", "BackGroundModel", "BackGroundModel", animations);
    getAnimationGroup(mAnimator, 0).playAnimationAtFrame(0, 0.0f);
    mCurType = static_cast<BackModelType>(-1);
    mNewType = static_cast<BackModelType>(-1);
    mIsHidden = true;
}

void BackGroundModelControl::requestModel(BackModelType type) {
    mNewType = type;
    mHasNewType = type != mCurType;
}

void BackGroundModelControl::initSelf() {}

void BackGroundModelControl::onUpdate() {
    if (mHasNewType) {
        mOpacity -= 50;
        if (mOpacity <= 0) {
            mCurType = mNewType;
            mOpacity = 0;
            if (mCurType != -1) {
                mHasNewType = false;
                Pages::ModelRenderer* renderer = getModelRenderer();
                if (renderer != nullptr) {
                    fn_1_E55D0(renderer, mCurType);
                }
            }
        }
    } else if (mCurType != -1) {
        mOpacity = mOpacity + 50 > 255 ? 255 : mOpacity + 50;
    }
    mIsHidden = mCurType == -1 && mOpacity == 0;
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        fn_1_E567C(renderer, mCurType != -1 || mOpacity != 0);
        GXTexObj* texture = ModelRenderer_getBackgroundModelTexObj(renderer);
        if (texture != nullptr) {
            nw4r::lyt::Picture* picture = dynamicCast<nw4r::lyt::Picture>(getPaneByName("model_set_p"));
            nw4r::lyt::TexMap texMap(*texture);
            picture->GetMaterial()->SetTexMap(0, texMap);
            for (int i = 0; i < 4; i++) {
                nw4r::ut::Color color = picture->GetVtxColor(i);
                color.mChannels.a = mOpacity;
                picture->SetVtxColor(i, color.mChannels);
            }
        }
    }
}

const char* DriverModelControl::getTypeName() const { return "DriverModelControl"; }

DriverModelControl::DriverModelControl() {}

DriverModelControl::~DriverModelControl() {}

#define ANIMATION_NAMES                                                                                                \
    static const char sGroup[] = "Ghost";                                                                              \
    static const char sPlayer[] = "Player";                                                                            \
    static const char sGhost[] = "Ghost"

#define VARIANT_NAMES                                                                                                  \
    static const char s1P1Div[] = "1P_1Div";                                                                           \
    static const char s1P2Div[] = "1P_2Div";                                                                           \
    static const char s2P2Div[] = "2P_2Div";                                                                           \
    static const char s1P4Div[] = "1P_4Div";                                                                           \
    static const char s2P4Div[] = "2P_4Div";                                                                           \
    static const char s3P4Div[] = "3P_4Div";                                                                           \
    static const char s4P4Div[] = "4P_4Div";                                                                           \
    static const char s1PGhost[] = "1P_Ghost";                                                                         \
    static const char sGhostGhost[] = "Ghost_Ghost"

void DriverModelControl::load(const char* ctrName, s32 playerId) {
    mHudSlotId = playerId;
    mCurCharacter = MARIO;
    mVariantType = ModelRenderer_getVariantType(playerId);
    ControlLoader loader(this);
    ANIMATION_NAMES;
    const char* animations[] = {sGroup, sPlayer, sGhost, nullptr, nullptr};
    VARIANT_NAMES;
    const char* variants[] = {
        s1P1Div, s1P2Div, s2P2Div, s1P4Div, s2P4Div, s3P4Div, s4P4Div, s1PGhost, sGhostGhost,
    };
    loader.load("model", ctrName, variants[mVariantType], animations);
    bool isGhost = mVariantType == VARIANT_GHOST;
    getAnimationGroup(mAnimator, 0).playAnimationAtFrame(isGhost, 0.0f);
    mAnimationType = true;
    unk_0x184 = 0.0f;
    if (!isSection(SECTION_MSG_UNLOCK_YELLOW) && !isSection(SECTION_MSG_UNLOCK_ORANGE2) &&
        !isSection(SECTION_MSG_UNLOCK_ORANGE1) && !isSection(SECTION_MSG_UNLOCK_BLUE) &&
        !isSection(SECTION_CONGRATULATIONS) && !isSection(SECTION_CONGRATULATIONS_COMPLETE)) {
        mDrawPriority = -2.0f;
    }
}

void DriverModelControl::setAnimationType(PageId pageId) {
    if (pageId == PAGE_MULTIPLAYER_TEAM_SELECT || pageId == PAGE_CHARACTER_SELECT) {
        mAnimationType = false;
    } else {
        mAnimationType = true;
    }
}

void DriverModelControl::requestModel(CharacterId character) {
    mCurCharacter = character;
    fn_1_E532C(getModelRenderer(), mHudSlotId, character);
    setModelPositionOnAnim();
}

void DriverModelControl::initSelf() { setModelPositionOnAnim(); }

void DriverModelControl::onUpdate() {
    nw4r::lyt::Material* material;
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        renderer->setModelVisibility(mHudSlotId, true, false);
        GXTexObj* texture = fn_1_E5698(renderer, mHudSlotId);
        if (texture != nullptr) {
            nw4r::lyt::Picture* picture = dynamicCast<nw4r::lyt::Picture>(getPaneByName("model_set_p"));
            nw4r::lyt::TexMap texMap(*texture);
            material = picture->GetMaterial();
            material->SetTexMap(0, texMap);
        }
        MenuDriverModelMgr* drivers;
        if (MenuModelMgr::sInstance != nullptr && (drivers = MenuModelMgr::sInstance->mDrivers) != nullptr) {
            if (drivers->getAnimation(mHudSlotId) != MenuDriverModel::STATE_GHOST) {
                drivers->setAnimation(mHudSlotId, MenuDriverModel::STATE_CHARACTER);
            }
        }
    }
}

void DriverModelControl::setPositionAnim(Element& element, f32 frame) {
    if (mAnimationType) {
        unk_0x184 = 0.0f;
        UIControl::setPositionAnim(element, frame);
        setModelPositionOnAnim();
    }
}

__declspec(noinline) void DriverModelControl::setModelPositionOnAnim() {
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        const ModelRendererValues* from =
            ModelValuesHolder_getValues(&renderer->mModelRendererValuesHolder, mCurCharacter, mVariantType, PLACE_CHARACTER);
        const ModelRendererValues* to =
            ModelValuesHolder_getValues(&renderer->mModelRendererValuesHolder, mCurCharacter, mVariantType, PLACE_BOTH);
        nw4r::lyt::Pane* pane = getPaneByName("model_null");
        f32 rest, progress;
        progress = unk_0x184;
        rest = 1.0f - progress;
        f32 x = from->mTranslation.x * rest + to->mTranslation.x * progress;
        f32 y = from->mTranslation.y * rest + to->mTranslation.y * progress;
        f32 scale = from->mScale * rest + to->mScale * progress;
        pane->SetTranslate(nw4r::math::VEC2(x, y));
        pane->SetScale(nw4r::math::VEC2(scale, scale));
    }
}

const char* VehicleModelControl::getTypeName() const { return "VehicleModelControl"; }

VehicleModelControl::VehicleModelControl() {}

VehicleModelControl::~VehicleModelControl() {}

void VehicleModelControl::load(const char* ctrName, u8 playerId) {
    mHudSlotId = playerId;
    mMode = ModelRenderer_getVariantType(playerId);
    ControlLoader loader(this);
    ANIMATION_NAMES;
    const char* animations[] = {sGroup, sPlayer, sGhost, nullptr, nullptr};
    VARIANT_NAMES;
    const char* variants[] = {
        s1P1Div, s1P2Div, s2P2Div, s1P4Div, s2P4Div, s3P4Div, s4P4Div, s1PGhost, sGhostGhost,
    };
    loader.load("model", ctrName, variants[mMode], animations);
    bool isGhost = mMode == VARIANT_GHOST;
    getAnimationGroup(mAnimator, 0).playAnimationAtFrame(isGhost, 0.0f);
    mAnimationType = false;
    unk_0x180 = 0.0f;
    mDrawPriority = -10.0f;
}

void VehicleModelControl::setAnimationType(PageId pageId) {
    switch (pageId) {
    case PAGE_DRIFT_SELECT:
    case PAGE_CUP_SELECT:
    case PAGE_MULTIPLAYER_DRIFT_SELECT:
        mAnimationType = true;
        break;
    default:
        mAnimationType = false;
        break;
    }
}

void VehicleModelControl::requestModel(KartId vehicle) { fn_1_E55A4(getModelRenderer(), mHudSlotId, vehicle); }

void VehicleModelControl::initSelf() {
    MenuDriverModelMgr* drivers;
    if (MenuModelMgr::sInstance != nullptr && (drivers = MenuModelMgr::sInstance->mDrivers) != nullptr) {
        drivers->setAnimation(mHudSlotId, MenuDriverModel::STATE_VEHICLE);
    }
    setModelPositionOnAnim();
}

static inline GXTexObj* getModelTexture(Pages::ModelRenderer* renderer, u32 playerId) {
    return fn_1_E5698(renderer, playerId);
}

void VehicleModelControl::onUpdate() {
    mIsHidden = true;
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        renderer->setModelVisibility(mHudSlotId, false, false);
        if (renderer->mParams[mHudSlotId].mIsVisible) {
            switch (getSection()->getSectionId()) {
            case SECTION_MSG_UNLOCK_ORANGE1:
            case SECTION_MSG_UNLOCK_BLUE:
            case SECTION_MSG_UNLOCK_YELLOW:
                mIsHidden = true;
                break;
            case SECTION_MSG_UNLOCK_ORANGE2:
                renderer->setModelVisibility(mHudSlotId, false, true);
                mIsHidden = false;
                break;
            default:
                renderer->setModelVisibility(mHudSlotId, true, true);
                mIsHidden = false;
                break;
            }
            Pages::ModelRenderer* current = getModelRenderer();
            s32 vehicle = current->mParams[mHudSlotId].mKart;
            fn_1_E55A4(current, mHudSlotId, vehicle);
            MenuDriverModelMgr* drivers;
            if (MenuModelMgr::sInstance != nullptr && (drivers = MenuModelMgr::sInstance->mDrivers) != nullptr) {
                if (drivers->getAnimation(mHudSlotId) != MenuDriverModel::STATE_READY) {
                    drivers->setVehicle(mHudSlotId, vehicle, MenuDriverModel::STATE_VEHICLE);
                }
            }
        }
        GXTexObj* texture = getModelTexture(renderer, mHudSlotId);
        if (texture != nullptr) {
            nw4r::lyt::Picture* picture = dynamicCast<nw4r::lyt::Picture>(getPaneByName("model_set_p"));
            nw4r::lyt::TexMap texMap(*texture);
            picture->GetMaterial()->SetTexMap(0, texMap);
        }
    }
}

void VehicleModelControl::setPositionAnim(Element& element, f32 frame) {
    if (mAnimationType) {
        unk_0x180 = frame > 0.0f ? frame : -frame;
    } else {
        unk_0x180 = 0.0f;
        UIControl::setPositionAnim(element, frame);
    }
    setModelPositionOnAnim();
}

__declspec(noinline) void VehicleModelControl::setModelPositionOnAnim() {
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        const ModelRendererValues* from = ModelValuesHolder_getValues(&renderer->mModelRendererValuesHolder,
            renderer->mParams[mHudSlotId].mCharacter, mMode, PLACE_VEHICLE);
        const ModelRendererValues* to = ModelValuesHolder_getValues(&renderer->mModelRendererValuesHolder,
            renderer->mParams[mHudSlotId].mCharacter, mMode, PLACE_BOTH);
        nw4r::lyt::Pane* pane = getPaneByName("model_null");
        f32 rest, progress;
        progress = unk_0x180;
        rest = 1.0f - progress;
        f32 x = from->mTranslation.x * rest + to->mTranslation.x * progress;
        f32 y = from->mTranslation.y * rest + to->mTranslation.y * progress;
        f32 scale = from->mScale * rest + to->mScale * progress;
        pane->SetTranslate(nw4r::math::VEC2(x, y));
        pane->SetScale(nw4r::math::VEC2(scale, scale));
    }
}

const char* NoteModelControl::getTypeName() const { return "NoteModelControl"; }

NoteModelControl::NoteModelControl() {}

NoteModelControl::~NoteModelControl() {}

void NoteModelControl::load(const char* ctrName, u8 playerId) {
    mHudSlotId = playerId;
    mVariantType = ModelRenderer_getVariantType(playerId);
    ControlLoader loader(this);
    ANIMATION_NAMES;
    const char* animations[] = {sGroup, sPlayer, sGhost, nullptr, nullptr};
    VARIANT_NAMES;
    const char* variants[] = {
        s1P1Div, s1P2Div, s2P2Div, s1P4Div, s2P4Div, s3P4Div, s4P4Div, s1PGhost, sGhostGhost,
    };
    loader.load("model", ctrName, variants[mVariantType], animations);
    bool isGhost = mVariantType == VARIANT_GHOST;
    getAnimationGroup(mAnimator, 0).playAnimationAtFrame(isGhost, 0.0f);
    if (mVariantType == VARIANT_GHOST) {
        mDrawPriority = -12.0f;
    } else {
        mDrawPriority = -11.0f;
    }
    mIsHidden = true;
}

void NoteModelControl::setAnimationType(PageId pageId) {
    mAnimationType = pageId == PAGE_NONE || pageId == PAGE_GHOST_SELECT_SUPPORTING;
}

void NoteModelControl::initSelf() {
    mIsHidden = true;
    setModelPositionOnAnim();
}

static inline s32 getVehicleId(const System::GhostFile& ghost) { return ghost.mVehicleId; }

static inline SectionParams* getSectionParams() { return SectionMgr::sInstance->mSectionParams; }

void NoteModelControl::onUpdate() {
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        SectionParams* params = getSectionParams();
        s32 character = params->mCharacters[mHudSlotId];
        s32 vehicle = params->mKarts[mHudSlotId];
        renderer->setModelVisibility(mHudSlotId, false, false);
        mIsHidden = true;
        if (mVariantType != VARIANT_GHOST) {
            PageId pageId = getPage()->mPageId;
            if (pageId != PAGE_MULTIPLAYER_TEAM_SELECT && renderer->mParams[mHudSlotId].mIsVisible) {
                if (0 <= vehicle && vehicle < 0x24) {
                    renderer->setModelVisibility(mHudSlotId, true, true);
                    if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDrivers != nullptr) {
                        if (MenuModelMgr::sInstance->mDrivers->getAnimation(mHudSlotId) != MenuDriverModel::STATE_READY) {
                            fn_1_E532C(renderer, mHudSlotId, character);
                            fn_1_E55A4(renderer, mHudSlotId, vehicle);
                            if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDrivers != nullptr) {
                                MenuModelMgr::sInstance->mDrivers->setVehicle(mHudSlotId, vehicle, MenuDriverModel::STATE_READY);
                            }
                        }
                    }
                    mIsHidden = false;
                }
            } else if (pageId == PAGE_MULTIPLAYER_TEAM_SELECT) {
                renderer->setModelVisibility(mHudSlotId, true, false);
                mIsHidden = false;
            }
        } else {
            s32 ghostCharacter = -1;
            s32 ghostVehicle = -1;
            const System::RawMii* mii;
            renderer->setModelVisibility(mHudSlotId, true, true);
            Section* section = getSection();
            switch (section->getSectionId()) {
            case SECTION_SINGLE_P_LIST_RACE_GHOST:
            case SECTION_SINGLE_P_CHAN_RACE_GHOST: {
                Page* page = section->mPages[PAGE_GHOST_MANAGER];
                if (page != nullptr) {
                    Pages::GhostManager* ghosts = castPage<Pages::GhostManager, &Pages::GhostManager::typeInfo>(page);
                    if (ghosts->mState == 0) {
                        const SectionParams* params = getSectionParams();
                        const System::GhostFile* ghost =
                            ghosts->getGhostData(params->mGhostType, params->mLicenseId, params->mCourseId);
                        if (ghost != nullptr) {
                            mii = &ghost->mMii;
                            ghostVehicle = ghost->mVehicleId;
                            ghostCharacter = ghost->mCharacterId;
                            System::RaceConfig::spInstance->mMenuScenario.mPlayers[mHudSlotId].mCharacterId =
                                (System::CharacterId)ghostCharacter;
                            System::RaceConfig::spInstance->mMenuScenario.mPlayers[mHudSlotId].mVehicleId =
                                (System::VehicleId)ghostVehicle;
                        }
                    }
                }
                break;
            }
            case SECTION_GHOST_RACE_WITH_DATA:
            case SECTION_GHOST_RACE_WITHOUT_DATA:
            case SECTION_GHOST_RACE_NEXT_RACE: {
                Page* page = section->mPages[PAGE_GHOST_RACE_MGR];
                if (page != nullptr) {
                    const System::RawGhostFile* raw = castPage<Pages::GhostRaceMgr, &Pages::GhostRaceMgr::typeInfo>(page)->getGhost();
                    if (raw != nullptr) {
                        System::GhostFile ghost(*raw);
                        ghostVehicle = getVehicleId(ghost);
                        ghostCharacter = ghost.mCharacterId;
                        System::RaceConfig::spInstance->mMenuScenario.mPlayers[mHudSlotId].mCharacterId =
                            (System::CharacterId)ghost.mCharacterId;
                        System::RaceConfig::spInstance->mMenuScenario.mPlayers[mHudSlotId].mVehicleId =
                            (System::VehicleId)ghostVehicle;
                        mii = &ghost.mMii;
                    }
                }
                break;
            }
            }
            if (ghostCharacter != -1 && ghostVehicle != -1) {
                if (!renderer->mParams[mHudSlotId].mIsVisible && !renderer->mParams[mHudSlotId].unk_0x9) {
                    mIsHidden = true;
                    renderer->setModelVisibility(mHudSlotId, true, false);
                    SectionMgr::sInstance->mSectionParams->mPlayerMiis.loadMii(mHudSlotId, reinterpret_cast<const RFLStoreData*>(mii));
                    MenuDriverModelMgr* drivers;
                    if (MenuModelMgr::sInstance != nullptr && (drivers = MenuModelMgr::sInstance->mDrivers) != nullptr) {
                        drivers->setGhostDriver(ghostCharacter,
                            SectionMgr::sInstance->mSectionParams->mPlayerMiis.getMii(mHudSlotId));
                        MenuModelMgr::sInstance->mDrivers->setVehicle(mHudSlotId, ghostVehicle, MenuDriverModel::STATE_GHOST);
                    }
                    renderer->loadKartModelsByCharacter(mHudSlotId, static_cast<CharacterId>(ghostCharacter));
                } else if (renderer->mParams[mHudSlotId].mIsVisible) {
                    if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mLoader != nullptr &&
                        MenuModelMgr::sInstance->mLoader->isLoaded(mHudSlotId)) {
                        mIsHidden = false;
                        renderer->setModelVisibility(mHudSlotId, true, true);
                        fn_1_E532C(renderer, mHudSlotId, ghostCharacter);
                        fn_1_E55A4(renderer, mHudSlotId, ghostVehicle);
                        if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDrivers != nullptr) {
                            MenuModelMgr::sInstance->mDrivers->setVehicle(mHudSlotId, ghostVehicle, MenuDriverModel::STATE_READY);
                        }
                    }
                }
            }
        }
        GXTexObj* texture = fn_1_E5698(renderer, mHudSlotId);
        if (texture != nullptr) {
            nw4r::lyt::Picture* picture = dynamicCast<nw4r::lyt::Picture>(getPaneByName("model_set_p"));
            nw4r::lyt::TexMap texMap(*texture);
            picture->GetMaterial()->SetTexMap(0, texMap);
        }
    }
}

void NoteModelControl::setPositionAnim(Element& element, f32 frame) {
    if (mAnimationType) {
        UIControl::setPositionAnim(element, frame);
    } else {
        UIControl::setPositionAnim(element, 0.0f);
    }
    setModelPositionOnAnim();
}

void NoteModelControl::setModelPositionOnAnim() {
    Pages::ModelRenderer* renderer = getModelRenderer();
    if (renderer != nullptr) {
        const ModelRendererValues* place = ModelValuesHolder_getValues(&renderer->mModelRendererValuesHolder,
            renderer->mParams[mHudSlotId].mCharacter, mVariantType, PLACE_BOTH);
        nw4r::lyt::Pane* pane = getPaneByName("model_null");
        pane->SetTranslate(nw4r::math::VEC2(place->mTranslation.x, place->mTranslation.y));
        pane->SetScale(nw4r::math::VEC2(place->mScale, place->mScale));
    }
}

NW4R_UT_RTTI_DEF_DERIVED(BackGroundModelControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(DriverModelControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(VehicleModelControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(NoteModelControl, LayoutUIControl);

} // namespace UI
