#include <sound/DriverSoundManager.hpp>
#include <system/MenuModelMgr.hpp>
#include <system/RaceConfig.hpp>
#include <system/WeightClass.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/page/Menu/MultiKartSelect.hpp>
#include <ui/page/Other/ModelRenderer.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(MultiKartSelect, Menu);

} // namespace Pages
} // namespace UI

struct PtmfData {
    u32 a, b, c;
};

struct PtmfObj {
    void* vtbl;
    void* obj;
    PtmfData data;

    PtmfObj(void* table, void* subject, PtmfData method) : vtbl(table), obj(subject), data(method) {}
    void* operator new(unsigned long size) { return ::operator new(size); }
};

struct PtmfSubject {
    void f0();
    void f3(u32, u32, u32);
    void f2(u32, u32);
};

struct H3 {
    u32 p0;
    PtmfSubject* subj;
    void (PtmfSubject::*pmf)(u32, u32, u32);
};

struct H2 {
    u32 p0;
    PtmfSubject* subj;
    void (PtmfSubject::*pmf)(u32, u32);
};

extern "C" {
void load__Q22UI19VehicleModelControlFPCcUc(UI::VehicleModelControl*, const char*, s32);
void UpDownControl_load(UI::UpDownControl*, u32, u32, const char*, const char*, const char*, const char*, const char*, const char*, const char*, UI::UpDownDisplayedText*, u32, u8, bool, bool, bool);
void UpDownControl_setOnChangeHandler(UI::UpDownControl*, void*);
void UpDownControl_setOnClickHandler(UI::UpDownControl*, void*);
void fn_1_12EC8C(UI::UpDownControl*, s32);
void UpDownControl_selectInitial_count_initial_(UI::UpDownControl*, s32, s32);
void UpDownControl_setPlayerBitfield(UI::UpDownControl*, u32);
void fn_1_130204(UI::UpDownControl*, s32);
void TextUpDownValueControl_load(UI::TextUpDownValueControl*, const char*, const char*, const char*, const char*, const char*);
void TextUpDownValueControl_setOnTextChangeHandler(UI::TextUpDownValueControl*, void*);
u32 fn_1_32312C(s32);
void fn_1_32A9A0();
s32 IsOnlineSection(UI::SectionId);
u8 GetLocalPlayerCount();
u32 IsBattle();
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI20CtrlMenuMachineGraphFv(void*, s32);
void __dt__Q22UI22TextUpDownValueControlFv(void*, s32);
void __dt__Q22UI13UpDownControlFv(void*, s32);
void __dt__Q22UI12MultiKartBoxFv(void*, s32);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);

void MultiKartSelect_onUpDownClick(UI::Pages::MultiKartSelect* self, UI::UpDownControl* ctrl, u32 player);
void MultiKartSelect_onUpDownChange();
void MultiKartSelect_onTextChange(UI::Pages::MultiKartSelect* self, UI::TextUpDownValueControl::TextControl* arg, u32 selIdx);
void TriggerPtmf_8084A910(H3* h, u32 a, u32 b, u32 c);
void TriggerPtmf_8084A940(H2* h, u32 a, u32 b);
void TriggerPtmf_8084A970(H2* h, u32 a, u32 b);

// Pointers to the three page methods below, then the function tables of the three holder types.
static PtmfData sOnUpDownChange = { 0, 0xFFFFFFFF, (u32)MultiKartSelect_onUpDownChange };
static PtmfData sOnTextChange = { 0, 0xFFFFFFFF, (u32)MultiKartSelect_onTextChange };
static PtmfData sOnUpDownClick = { 0, 0xFFFFFFFF, (u32)MultiKartSelect_onUpDownClick };
__declspec(weak) void* lbl_1_data_26EEC[6] = { 0, 0, (void*)TriggerPtmf_8084A970, 0, 0, 0 };
__declspec(weak) void* lbl_1_data_26F04[6] = { 0, 0, (void*)TriggerPtmf_8084A940, 0, 0, 0 };
__declspec(weak) void* lbl_1_data_26F1C[7] = { 0, 0, (void*)TriggerPtmf_8084A910, 0, 0, 0, 0 };
}

static inline UI::Pages::ModelRenderer* getModelRenderer() {
    return UI::castPage<UI::Pages::ModelRenderer>(
        UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MODEL_RENDERER]);
}

static inline UI::SectionParams* getSectionParamsOf(const UI::SectionMgr* mgr) {
    return mgr->mSectionParams;
}

static inline void setDriverKartAndState(MenuDriverModelMgr* mgr, u8 player, s32 kart) {
    if (mgr->mPlayers[player].mModel != nullptr) {
        if (kart != -1) {
            mgr->mPlayers[player].mModel->mVehicle = kart;
        }
        mgr->mPlayers[player].mModel->switchState(player, MenuDriverModel::STATE_ON_KART);
    }
}

extern "C" {

// 0x80849594 (0x110B) | Pages::MultiKartSelect::GetPageById
UI::Pages::MultiKartSelect* MultiKartSelect_getPageById(UI::PageId id) {
    UI::Page* p = UI::SectionMgr::sInstance->mCurSection->mPages[id];
    UI::Pages::Menu* menu = UI::castPage<UI::Pages::Menu>(p);
    return UI::castPage<UI::Pages::MultiKartSelect>(menu);
}

// 0x808496a4 (0x29CB) | Pages::MultiKartSelect::OnInit
void MultiKartSelect_onInit(UI::Pages::MultiKartSelect* self) {
    self->mTimer = nullptr;
    *reinterpret_cast<u32*>(self->unk_0x798) = 2;
    s32 count = GetLocalPlayerCount();
    self->mVehicleModels = new UI::VehicleModelControl[count];
    self->mActivePlayerBitfield = 0;
    for (s32 i = 0; i < count; i++) {
        self->mActivePlayerBitfield |= (1 << i);
    }
    self->mPlayerBitfield = self->mActivePlayerBitfield;
    self->mUpDownChangeHandler = reinterpret_cast<UI::PtmfHolderBase_3A<void, UI::UpDownControl&, u32, u32>*>(
        new PtmfObj(lbl_1_data_26F1C, self, sOnUpDownChange));
    self->mOnTextChangeHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, UI::TextUpDownValueControl::TextControl&, u32>*>(
        new PtmfObj(lbl_1_data_26F04, self, sOnTextChange));
    self->mUpDownClickHandler = reinterpret_cast<UI::PtmfHolderBase_2A<void, UI::UpDownControl&, u32>*>(
        new PtmfObj(lbl_1_data_26EEC, self, sOnUpDownClick));
    self->mInternControlCount = count * 2;
    self->UI::Pages::Menu::onInit();
    for (s32 i = 0; i < 4; i++) {
        fn_1_130204(&self->mArrows[i], 8);
    }
}

// 0x80849940 (0x8B) | Pages::MultiKartSelect::CreateExternalControl
UI::UIControl* MultiKartSelect_createExternalControl() {
    return nullptr;
}

// 0x80849948 (0x2DCB) | Pages::MultiKartSelect::CreateControl
UI::UIControl* MultiKartSelect_createControl(UI::Pages::MultiKartSelect* self, s32 idx) {
    UI::MultiKartBox* container;
    s32 count = GetLocalPlayerCount();
    if (idx < count) {
        container = &self->mBoundingBoxes[idx];
        self->addControl(self->mControlCount++, container, 0);
        container->load(count, idx);
        container->initControlGroup((count == 2) + 1);
        container->addControl(0, &self->mArrows[idx]);
        const char* left = count == 2 ? "ButtonArrowLeft" : "ButtonArrowLeft4";
        const char* right = count == 2 ? "ButtonArrowRight" : "ButtonArrowRight4";
        const char* base = count == 2 ? "MachineUpDownBase" : "MachineUpDownBase4";
        UpDownControl_load(&self->mArrows[idx], 3, 0, "control", "MachineUpDownBase", base, "MachineArrowRight", right,
            "MachineArrowLeft", left, static_cast<UI::UpDownDisplayedText*>(&self->mText[idx]), 1, 0, false, true, true);
        UpDownControl_setOnChangeHandler(&self->mArrows[idx], self->mUpDownChangeHandler);
        UpDownControl_setOnClickHandler(&self->mArrows[idx], self->mUpDownClickHandler);
        const char* value = count == 2 ? "Value" : "Value4";
        TextUpDownValueControl_load(&self->mText[idx], "control", "MachineUpDownValue", value, "MachineUpDownText", "Text");
        TextUpDownValueControl_setOnTextChangeHandler(&self->mText[idx], self->mOnTextChangeHandler);
        if (count == 2) {
            container->addControl(1, &self->mMachineGraphs[idx]);
            self->mMachineGraphs[idx].load(UI::MachineStats::COUNT, idx, true);
        }
        return container;
    }
    idx -= count;
    self->addControl(self->mControlCount++, &self->mVehicleModels[idx], 0);
    load__Q22UI19VehicleModelControlFPCcUc(&self->mVehicleModels[idx], "MachineSelectModel", idx);
    return &self->mVehicleModels[idx];
}

s32 MultiKartSelect_fillPossibleKarts(UI::Pages::MultiKartSelect* self, s32 player);

// 0x80849c24 (0x15CB) | Pages::MultiKartSelect::OnActivate
void MultiKartSelect_onActivate(UI::Pages::MultiKartSelect* self) {
    self->UI::Pages::Menu::onActivate();
    s32 count = GetLocalPlayerCount();
    for (s32 p = 0; p < count; p++) {
        s32 n = MultiKartSelect_fillPossibleKarts(self, p);
        s32 sel = 0;
        for (s32 i = 0; i < n; i++) {
            if (self->mPossibleKartIds[i][p] == getSectionParamsOf(UI::SectionMgr::sInstance)->mKarts[p]) {
                sel = i;
            }
        }
        UpDownControl_setPlayerBitfield(&self->mArrows[p], 1 << p);
        fn_1_12EC8C(&self->mArrows[p], p);
        UpDownControl_selectInitial_count_initial_(&self->mArrows[p], n, sel);
        self->mArrows[p].mId = p;
        self->mArrows[p].unk_0x210[1] = 1;
    }
    for (s32 p = count; p < 4; p++) {
        self->mBoundingBoxes[p].mIsHidden = true;
        UpDownControl_setPlayerBitfield(&self->mArrows[p], 0);
    }
    if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mKartModels != nullptr) {
        MenuModelMgr::sInstance->mKartModels->reset();
    }
    self->mBackButton.setPlayerBitfield(1);
}

// 0x80849d80 (0xE4B) | Pages::MultiKartSelect::AfterControlUpdate
void MultiKartSelect_afterControlUpdate(UI::Pages::MultiKartSelect* self) {
    if (self->mCurrentState == UI::STATE_ACTIVE && self->mTimer != nullptr && self->mTimer->isFinished()) {
        s32 count = GetLocalPlayerCount();
        for (s32 p = 0; p < count; p++) {
            if (static_cast<UI::ControlsManipulatorManager&>(self->getManipulatorManager()).mHolders[p].mInfo.mEnabled) {
                self->mText[p].onClick();
                MultiKartSelect_onUpDownClick(self, &self->mArrows[p], p);
            }
        }
    }
}

// 0x80849e64 (0x8B) | Pages::MultiKartSelect::GetManipulatorManager
UI::ManipulatorManager* MultiKartSelect_getManipulatorManager(UI::Pages::MultiKartSelect* self) {
    return &self->mControlsManipulatorManager;
}

// 0x80849e6c (0xF4B) | Pages::MultiKartSelect::OnButtonClick
void onButtonClick__Q32UI5Pages15MultiKartSelectFRQ22UI10PushButtonUl(UI::Pages::MultiKartSelect* self, UI::PushButton* btn, u32 flag) {
    if (btn->mButtonId == -100 && flag == 0) {
        s32 count = GetLocalPlayerCount();
        for (s32 i = 0; i < count; i++) {
            UI::Pages::ModelRenderer* p = getModelRenderer();
            if (p->mParams[(u8)i].mIsVisible) {
                self->loadPrevPage(*btn);
            }
        }
    }
}

// 0x80849f60 (0x4B) | Pages::MultiKartSelect::OnExternalButtonSelect
void MultiKartSelect_onExternalButtonSelect() {
}

// 0x80849f64 (0x4B) | Pages::MultiKartSelect::OnButtonDeselect
void onButtonDeselect__Q32UI5Pages15MultiKartSelectFRQ22UI10PushButtonUl() {
}

// 0x80849f68 (0x198B) | Pages::MultiKartSelect::OnBackPress
void onBackPress__Q32UI5Pages15MultiKartSelectFUl(UI::Pages::MultiKartSelect* self, u32 player) {
    if (!static_cast<UI::ControlsManipulatorManager&>(self->getManipulatorManager()).mHolders[player].mInfo.mEnabled) {
        if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDriverModels != nullptr) {
            MenuDriverModel* p = MenuModelMgr::sInstance->mDriverModels->mPlayers[(u8)player].mModel;
            if (p != nullptr) {
                p->switchState((u8)player, MenuDriverModel::STATE_ON_KART);
            }
        }
        static_cast<UI::ControlsManipulatorManager&>(self->getManipulatorManager()).initHolders(player, true);
        self->mArrows[player].unk_0x210[1] = 1;
        self->playSound(6, -1);
    } else if (player == 0) {
        s32 count = GetLocalPlayerCount();
        for (s32 i = 0; i < count; i++) {
            UI::Pages::ModelRenderer* p = getModelRenderer();
            if (p->mParams[(u8)i].mIsVisible) {
                self->loadPrevPageWithDelay(0.0f);
            }
        }
    }
}

// 0x8084a100 (0x1A4B) | Pages::MultiKartSelect::OnUpDownClick
void MultiKartSelect_onUpDownClick(UI::Pages::MultiKartSelect* self, UI::UpDownControl* ctrl, u32 player) {
    UI::KartId kart = self->mPossibleKartIds[ctrl->mCurSelectedOption][player];
    UI::SectionMgr::sInstance->mSectionParams->mKarts[player] = kart;
    static_cast<UI::ControlsManipulatorManager&>(self->getManipulatorManager()).initHolders(player, false);
    ctrl->unk_0x210[1] = 0;
    if (IsOnlineSection(UI::SectionMgr::sInstance->mCurSection->getSectionId())) {
        UI::SectionMgr::sInstance->mSectionParams->mCombos[player].mSelKart = kart;
    } else {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)player].mVehicleId =
            static_cast<System::VehicleId>(kart);
    }
    Sound::DriverSoundManager::sInstance->playVehicleSound(player);
    if (self->areAllPlayersActive()) {
        f32 delay = self->mText[0].get3rdAnimStartFrame();
        if (IsOnlineSection(UI::SectionMgr::sInstance->mCurSection->getSectionId())) {
            self->loadNextPageWithDelayById(UI::PAGE_MULTIPLAYER_DRIFT_SELECT, delay);
        } else {
            if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode ==
                System::RaceConfig::Settings::GAMEMODE_BATTLE) {
                fn_1_32A9A0();
            } else {
                UI::Pages::KartSelect::randomizeCPUVehicles();
            }
            self->loadNextPageWithDelayById(UI::PAGE_MULTIPLAYER_DRIFT_SELECT, delay);
        }
    }
    if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDriverModels != nullptr) {
        MenuDriverModel* p = MenuModelMgr::sInstance->mDriverModels->mPlayers[(u8)player].mModel;
        if (p != nullptr) {
            p->switchState((u8)player, MenuDriverModel::STATE_ON_KART_CHOSEN);
        }
    }
}

// 0x8084a2a4 (0x4B) | Pages::MultiKartSelect::OnUpDownChange
void MultiKartSelect_onUpDownChange() {
    // Never read; the original file has this one zero word between its numbers and its strings.
    static const s32 unused = 0;
}

// 0x8084a2a8 (0x150B) | Pages::MultiKartSelect::OnTextChange
void MultiKartSelect_onTextChange(UI::Pages::MultiKartSelect* self, UI::TextUpDownValueControl::TextControl* arg, u32 selIdx) {
    s32 kart = -1;
    s32 player = -1;
    for (s32 i = 0; i < 4; i++) {
        if (&self->mText[i] == arg->getParent()) {
            player = i;
            kart = self->mPossibleKartIds[selIdx][i];
            break;
        }
    }
    if (getCharacterWeightClass(self->mSelCharacters[player]) == getVehicleWeightClass(kart)) {
        arg->setMessage(fn_1_32312C(kart), nullptr);
        self->mVehicleModels[player].requestModel(static_cast<UI::KartId>(kart));
        if (MenuModelMgr::sInstance != nullptr && MenuModelMgr::sInstance->mDriverModels != nullptr) {
            setDriverKartAndState(MenuModelMgr::sInstance->mDriverModels, player, kart);
        }
        if (GetLocalPlayerCount() == 2) {
            self->mMachineGraphs[player].showStats(UI::SectionMgr::sInstance->mSectionParams->mCharacters[player], kart);
        }
    }
}

// 0x8084a3f8 (0x1CCB) | Pages::MultiKartSelect::FillPossibleKarts
s32 MultiKartSelect_fillPossibleKarts(UI::Pages::MultiKartSelect* self, s32 player) {
    self->mSelCharacters[player] = UI::SectionMgr::sInstance->mSectionParams->mCharacters[player];
    s32 wc = getCharacterWeightClass(self->mSelCharacters[player]);
    s32 count = 0;
    for (s32 i = 0; i < 0x24; i++) {
        if (getVehicleWeightClass(i) == wc && isVehicleAvailable(i, *reinterpret_cast<u32*>(self->unk_0x798))) {
            if (IsBattle() == 0 || (u32)(i - 0x12) <= 2 || (u32)i <= 2) {
                *((UI::KartId*)&self->mPossibleKartIds[count++] + player) = static_cast<UI::KartId>(i);
            }
        }
    }
    for (s32 i = count; i < 12; i++) {
        self->mPossibleKartIds[i][(u32)player] = static_cast<UI::KartId>(-1);
    }
    return count;
}

// 0x8084a5c4 (0xA4B)
s32 fn_1_33A210(u32 self, s32 arg1, s32 arg2) {
    s32 count = 0;
    s32 i = 0;
    for (; i < 0x24; i++) {
        if (getVehicleWeightClass(i) == arg1) {
            if (isVehicleAvailable(i, (u32)arg2)) {
                if (IsBattle() == 0 || (u32)(i - 0x12) <= 2 || (u32)i <= 2)
                    count++;
            }
        }
    }
    return count;
}

/* MultiKartSelect_beforeEntranceAnimations */
void MultiKartSelect_beforeEntranceAnimations(UI::Pages::MultiKartSelect* self) {
    s32 count = GetLocalPlayerCount();
    for (s32 i = 0; i < count; i++) {
        if (self->mAnimDirection == UI::ANIM_NEXT) {
            self->mVehicleModels[i].setAnimationType(self->mPrevPageId);
        } else {
            self->mVehicleModels[i].setAnimationType(self->getNextPage());
        }
    }
}

/* MultiKartSelect_beforeExitAnimations */
void MultiKartSelect_beforeExitAnimations(UI::Pages::MultiKartSelect* self) {
    s32 count = GetLocalPlayerCount();
    for (s32 i = 0; i < count; i++) {
        if (self->mAnimDirection == UI::ANIM_NEXT) {
            self->mVehicleModels[i].setAnimationType(self->getNextPage());
        } else {
            self->mVehicleModels[i].setAnimationType(self->mPrevPageId);
        }
    }
}

/* MultiKartSelect_getPlayerBitfield */
u32 MultiKartSelect_getPlayerBitfield(UI::Pages::MultiKartSelect* self) {
    return self->mPlayerBitfield;
}

/* MultiKartSelect_getActivePlayerBitfield */
u32 MultiKartSelect_getActivePlayerBitfield(UI::Pages::MultiKartSelect* self) {
    return self->mActivePlayerBitfield;
}

/* MultiKartSelect_setButtonHandlers */
void MultiKartSelect_setButtonHandlers(UI::Pages::MultiKartSelect* self, UI::PushButton* button) {
    button->setOnClickHandler(self->mOnButtonClickHandler, false);
    button->setOnSelectHandler(self->mOnButtonSelectHandler);
    button->setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

/* MultiKartSelect_destroy */
UI::Pages::MultiKartSelect* MultiKartSelect_destroy(UI::Pages::MultiKartSelect* self, s32 flag) {
    if (self != nullptr) {
        __destroy_arr(self->mMachineGraphs, __dt__Q22UI20CtrlMenuMachineGraphFv, sizeof(UI::CtrlMenuMachineGraph), 2);
        __destroy_arr(self->mText, __dt__Q22UI22TextUpDownValueControlFv, sizeof(UI::TextUpDownValueControl), 6);
        __destroy_arr(self->mArrows, __dt__Q22UI13UpDownControlFv, sizeof(UI::UpDownControl), 4);
        __destroy_arr(self->mBoundingBoxes, __dt__Q22UI12MultiKartBoxFv, sizeof(UI::MultiKartBox), 4);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        if (self != nullptr) {
            if (&self->mBackButton != nullptr) {
                __dt__Q22UI10PushButtonFv(&self->mBackButton, 0);
            }
            __dt__Q22UI4PageFv(self, 0);
        }
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// 0x8084a904 (0xCB) | Pages::MultiKartSelect::GetRuntimeTypeInfo
const nw4r::ut::detail::RuntimeTypeInfo* MultiKartSelect_GetRuntimeTypeInfo() {
    return &UI::Pages::MultiKartSelect::typeInfo;
}

// 0x8084a910 (0x30B) | TriggerPtmf
void TriggerPtmf_8084A910(H3* h, u32 a, u32 b, u32 c) {
    (h->subj->*(h->pmf))(a, b, c);
}

// 0x8084a940 (0x30B) | TriggerPtmf
void TriggerPtmf_8084A940(H2* h, u32 a, u32 b) {
    (h->subj->*(h->pmf))(a, b);
}

// 0x8084a970 (0x30B) | TriggerPtmf
void TriggerPtmf_8084A970(H2* h, u32 a, u32 b) {
    (h->subj->*(h->pmf))(a, b);
}

void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv(); void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void onUpdate__Q22UI4PageFv(); void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv();
void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void onControlsInitialized__Q32UI5Pages4MenuFv();
void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages15MultiKartSelect[] = {
    0, 0, (void*)MultiKartSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)MultiKartSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)MultiKartSelect_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)MultiKartSelect_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)MultiKartSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)MultiKartSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)MultiKartSelect_GetRuntimeTypeInfo, (void*)MultiKartSelect_onExternalButtonSelect, (void*)MultiKartSelect_getActivePlayerBitfield, (void*)MultiKartSelect_getPlayerBitfield,
    (void*)MultiKartSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)MultiKartSelect_createExternalControl, (void*)MultiKartSelect_createControl, (void*)MultiKartSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
