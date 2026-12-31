// The pages on which the player chooses, creates, changes and erases a license.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/LicenseSettings.hpp>

#include <stdio.h>
#include <string.h>

#include <host_system/SystemManager.hpp>
#include <sound/SinglePlayer.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/YesNo.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using System::Date;
using System::License;
using System::LICENSE_COUNT;
using System::SaveDataManager;
using System::SystemManager;

extern "C" {
u64 DWC_CreateFriendKey(const void* userData);
s32 fn_1_344BF0(); // the section that shows what the player has unlocked, or -1
void SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer*); // the music goes on in the next section
}

namespace UI {

enum {
    MESSAGE_ID_YES = 0x7d2,
    MESSAGE_ID_NO = 0x7d3,
    MESSAGE_ID_SETTINGS_TITLE = 0x7df,
    MESSAGE_ID_MII_SAVED = 0x813,
    MESSAGE_ID_GUEST_MII_SAVED = 0x814,
    MESSAGE_ID_CANNOT_SAVE = 0x816,
    MESSAGE_ID_CREATE_QUESTION = 0x835,
    MESSAGE_ID_CREATE_TITLE = 0x836,
    MESSAGE_ID_ERASE_TITLE = 0x837,
    MESSAGE_ID_SELECT_TITLE = 0x838,
    MESSAGE_ID_FRIEND_CODE = 0x83e,
    MESSAGE_ID_CREATE_CONFIRM = 0x83f,
    MESSAGE_ID_CHANGE_MII_CONFIRM = 0x840,
    MESSAGE_ID_RECORDS_HELP = 0x849,
    MESSAGE_ID_CHANGE_MII_HELP = 0x84a,
    MESSAGE_ID_ERASE_HELP = 0x850,
    MESSAGE_ID_LICENSE_CREATED = 0x867,
    MESSAGE_ID_ERASE_QUESTION = 0x868,
    MESSAGE_ID_ERASED = 0x869,
    MESSAGE_ID_LICENSE_CHANGED = 0x86b,
    MESSAGE_ID_ERASE_CONFIRM = 0x86e,
    MESSAGE_ID_CHANGE_MII_TITLE = 0x898,
    MESSAGE_ID_MII_IS_GONE = 0x89d,
    MESSAGE_ID_50CC = 0xd53,
    MESSAGE_ID_100CC = 0xd54,
    MESSAGE_ID_150CC = 0xd55,
    MESSAGE_ID_MIRROR = 0xd56,
    MESSAGE_ID_NEW = 0x1781,
    MESSAGE_ID_MII_NAME = 0x251d,
};

enum {
    ENGINE_CLASS_COUNT = 4,
    ENGINE_CLASS_MIRROR = 3,
    CUP_COUNT = 8,
    UNLOCK_FLAG_MIRROR = 0x34,
    //! Of the first engine class, the flags of the others follow.
    UNLOCK_FLAG_STAR_CUP = 0xe,
    UNLOCK_FLAG_SPECIAL_CUP = 0x12,
    UNLOCK_FLAG_LEAF_CUP = 0x16,
    UNLOCK_FLAG_LIGHTNING_CUP = 0x1a,
};

// Structs are copied field by field in this file, except for onInit() of LicenseSelect, whose locals need
// the other setting. A local that is a union with an integer has the alignment of that integer: with this
// setting the compiler would otherwise place it at a lower address than the original.
#pragma legacy_struct_alignment on

NW4R_UT_RTTI_DEF_DERIVED(LicenseControl, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(LicenseButton, PushButton);

namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(LicenseSelect, Page);
NW4R_UT_RTTI_DEF_DERIVED(LicenseChangeMii, Page);
NW4R_UT_RTTI_DEF_DERIVED(LicenseSettings, Page);
NW4R_UT_RTTI_DEF_DERIVED(LicenseErase, Page);
} // namespace Pages

static inline const RFLCreateID* getCreateId(const System::MiiId& id) {
    return reinterpret_cast<const RFLCreateID*>(&id);
}

static inline const System::MiiId& getMiiId(const Mii* mii) {
    return reinterpret_cast<const System::MiiId&>(mii->mInfo.createID);
}

static inline const SaveDataManager* getSaveData() { return SaveDataManager::spInstance; }

static inline nw4r::lyt::Pane* findPane(LayoutUIControl& control, const char* name) {
    return dynamicCast<nw4r::lyt::Pane>(control.getPaneByName(name));
}

void LicenseDisplay::loadMii(u32 licenseId, MiiGroup& miiGroup, u32 miiIdx) {
    if (SaveDataManager::spInstance->isLicenseMagicValid(licenseId)) {
        miiGroup.loadMii(miiIdx, getCreateId(SaveDataManager::spInstance->getLicense(licenseId)->miiId()));
    } else {
        miiGroup.deleteMii(miiIdx);
    }
}

template <typename Control>
void LicenseDisplay::show(Control& control, u8 licenseId, MiiGroup& miiGroup, u32 miiIdx) {
    control.setMiiPane("mii", miiGroup, miiIdx, 0);

    bool hasLicense = getSaveData()->isLicenseMagicValid(licenseId);
    const License* license = nullptr;
    if (getSaveData()->isLicenseMagicValid(licenseId)) {
        license = SaveDataManager::spInstance->getLicense(licenseId);
    }

    control.setPaneVisibility("new", !hasLicense);
    control.setTextBoxMessage("new", MESSAGE_ID_NEW);
    control.setPaneVisibility("mii", hasLicense);
    if (hasLicense && miiGroup.hasMii(miiIdx)) {
        Text::Info info;
        info.mMiis[0] = miiGroup.getMii(miiIdx);
        control.setTextBoxMessage("player", MESSAGE_ID_MII_NAME, &info);
    } else {
        control.resetTextBoxMessage("player");
    }

    const char* classPaneNames[ENGINE_CLASS_COUNT] = {"class_50", "class_100", "class_150", "mirror"};
    const char* cupPanePrefixes[ENGINE_CLASS_COUNT] = {"cc50", "cc100", "cc150", "cc_mirror"};
    union {
        u32 ids[ENGINE_CLASS_COUNT];
        u64 align;
    } classMessages = {{MESSAGE_ID_50CC, MESSAGE_ID_100CC, MESSAGE_ID_150CC, MESSAGE_ID_MIRROR}};
    nw4r::lyt::Pane* colorPanes[3];
    union {
        bool isUnlocked[CUP_COUNT];
        u32 align;
    } cupFlags = {{false, false, false, false, false, false, false, false}};
    colorPanes[0] = findPane(control, "gold_color");
    colorPanes[1] = findPane(control, "silver_color");
    colorPanes[2] = findPane(control, "bronze_color");

    for (s32 engineClass = 0; engineClass < ENGINE_CLASS_COUNT; engineClass++) {
        if (hasLicense &&
            (engineClass != ENGINE_CLASS_MIRROR || license->unlockFlags().get(UNLOCK_FLAG_MIRROR))) {
            control.setTextBoxMessage(classPaneNames[(u32)engineClass], classMessages.ids[(u32)engineClass]);
            for (s32 cup = 0; cup < CUP_COUNT; cup++) {
                char paneName[16];
                snprintf(paneName, 15, "%s_%02d", cupPanePrefixes[(u32)engineClass], cup);
                control.setPaneVisibility(paneName, false);
                bool isUnlocked;
                switch (cup) {
                case 0:
                case 1:
                case 4:
                case 5:
                    isUnlocked = true;
                    break;
                case 2:
                case 3:
                case 6:
                case 7: {
                    s32 flag;
                    switch (cup) {
                    case 2:
                        flag = engineClass + UNLOCK_FLAG_STAR_CUP;
                        break;
                    case 3:
                        flag = engineClass + UNLOCK_FLAG_SPECIAL_CUP;
                        break;
                    case 6:
                        flag = engineClass + UNLOCK_FLAG_LEAF_CUP;
                        break;
                    case 7:
                        flag = engineClass + UNLOCK_FLAG_LIGHTNING_CUP;
                        break;
                    }
                    isUnlocked = license->unlockFlags().get(flag);
                    break;
                }
                }
                if (isUnlocked) {
                    const License::Cup* cups = license->cupsOf(engineClass);
                    if (cups[(u32)cup].mTime.mIsValid) {
                        if ((u32)cups[(u32)cup].mType <= 2) {
                            nw4r::lyt::Pane* pane = findPane(control, paneName);
                            pane->GetMaterial()->SetTevColor(
                                0, colorPanes[cups[(u32)cup].mType]->GetMaterial()->GetTevColor(0));
                            pane->GetMaterial()->SetTevColor(
                                1, colorPanes[cups[(u32)cup].mType]->GetMaterial()->GetTevColor(1));
                            control.setPaneVisibility(paneName, true);
                        } else {
                            control.setPaneVisibility(paneName, false);
                        }
                    } else {
                        control.setPaneVisibility(paneName, false);
                    }
                    cupFlags.isUnlocked[(u32)cup] |= isUnlocked;
                }
            }
        } else {
            control.resetTextBoxMessage(classPaneNames[(u32)engineClass]);
            for (s32 cup = 0; cup < CUP_COUNT; cup++) {
                char paneName[16];
                snprintf(paneName, 15, "%s_%02d", cupPanePrefixes[(u32)engineClass], cup);
                control.setPaneVisibility(paneName, false);
            }
        }
    }

    const char* cupPaneNames[CUP_COUNT] = {"n_0_kinoko", "n_1_flower", "n_2_star",   "n_3_special",
                                           "r_0_koura",  "r_1_banana", "r_2_konoha", "r_3_thunder"};
    const char* lockedPaneNames[CUP_COUNT] = {nullptr, nullptr, "n_2_hatena", "n_3_hatena",
                                              nullptr, nullptr, "r_2_hatena", "r_3_hatena"};
    if (hasLicense) {
        for (s32 cup = 0; cup < CUP_COUNT; cup++) {
            control.setPaneVisibility(cupPaneNames[cup], cupFlags.isUnlocked[cup]);
            if (lockedPaneNames[cup] != nullptr) {
                control.setPaneVisibility(lockedPaneNames[cup], !cupFlags.isUnlocked[cup]);
            }
        }
    } else {
        for (s32 cup = 0; cup < CUP_COUNT; cup++) {
            control.setPaneVisibility(cupPaneNames[cup], false);
            if (lockedPaneNames[cup] != nullptr) {
                control.setPaneVisibility(lockedPaneNames[cup], false);
            }
        }
    }

    if (hasLicense) {
        u64 friendCode = DWC_CreateFriendKey(&license->dwcUserData());
        if (friendCode == 0) {
            control.setTextBoxMessage("l_number", 0);
        } else {
            Text::Info info;
            info.mIntToPass[0] = (friendCode / 10000 / 10000) % 10000;
            info.mIntToPass[1] = (friendCode / 10000) % 10000;
            info.mIntToPass[2] = friendCode % 10000;
            control.setTextBoxMessage("l_number", MESSAGE_ID_FRIEND_CODE, &info);
        }
    } else {
        control.resetTextBoxMessage("l_number");
    }
}

const char* LicenseControl::getTypeName() const { return "LicenseControl"; }

const char* LicenseButton::getTypeName() const { return "LicenseButton"; }

namespace Pages {

LicenseSelect::LicenseSelect()
    : mOnLicenseButtonClickHandler(this, &LicenseSelect::onLicenseButtonClick),
      mOnOptionsButtonClickHandler(this, &LicenseSelect::onOptionsButtonClick),
      mOnBackButtonClickHandler(this, &LicenseSelect::onBackButtonClick),
      mOnBackPressHandler(this, &LicenseSelect::onBackPress),
      mOnNewLicenseApproveHandler(this, &LicenseSelect::onNewLicenseApprove),
      mOnChangeMiiApproveHandler(this, &LicenseSelect::onChangeMiiApprove),
      mOnDisapproveHandler(this, &LicenseSelect::onDisapprove) {}

LicenseSelect::~LicenseSelect() {}

#pragma legacy_struct_alignment reset

void LicenseSelect::onInit() {
    mMiiGroup.init(LICENSE_COUNT, 1, nullptr);

    mControlManipulatorManager.init(1, false);
    setManipulatorManager(&mControlManipulatorManager);
    mControlManipulatorManager.setDistanceFunc(2);
    mControlManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

    initControlGroup(7);

    addControl(0, &mTitleText, 0);
    mTitleText.load(0);
    mTitleText.setMessage(MESSAGE_ID_SELECT_TITLE);

    for (u8 i = 0; i < LICENSE_COUNT; i++) {
        int id = i + 1;
        const char* layout = i < 2 ? "LicenseSelectT" : "LicenseSelectB";
        addControl(id, &mLicenseButtons[i], 0);
        char variant[16];
        snprintf(variant, 15, "License%d", i);
        mLicenseButtons[i].load("button", layout, variant, 1, false, false);
        mLicenseButtons[i].mButtonId = id;
        mLicenseButtons[i].setOnClickHandler(mOnLicenseButtonClickHandler, false);
        LicenseDisplay display;
        display.loadMii(i, mMiiGroup, i);
        display.show(mLicenseButtons[i], i, mMiiGroup, i);
    }

    addControl(5, &mOptionsButton, 0);
    mOptionsButton.load("button", "LicenseSelectS", "Option", 1, false, false);
    mOptionsButton.mButtonId = 5;
    mOptionsButton.setOnClickHandler(mOnOptionsButtonClickHandler, false);

    addControl(6, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = 6;
    mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);

    mLicenseButtons[0].selectInitial(0);
    if (SectionMgr::sInstance->getSectionId() == SECTION_MAIN_MENU_FROM_LICENSE) {
        mOptionsButton.selectInitial(0);
    } else {
        u8 licenseId = SectionMgr::sInstance->mSectionParams->mLicenseNum;
        if (licenseId < LICENSE_COUNT) {
            mLicenseButtons[licenseId].selectInitial(0);
        } else {
            mLicenseButtons[0].selectInitial(0);
        }
    }
}

#pragma legacy_struct_alignment on

void LicenseSelect::onActivate() {
    mNextPageId = PAGE_NONE;
    if (mAnimDirection == ANIM_NEXT) {
        mLicenseButtons[0].selectInitial(0);
    }
}

void LicenseSelect::onResume() {}

void LicenseSelect::afterControlUpdate() {}

void LicenseSelect::onLicenseButtonClick(PushButton& button, u32 hudSlotId) {
    SectionMgr::sInstance->mSectionParams->changeLicense();
    u8 licenseId = button.mButtonId - 1;
    SectionMgr::sInstance->mSectionParams->mLicenseNum = licenseId;
    if (SaveDataManager::spInstance->isLicenseMagicValid(licenseId)) {
        SaveDataManager::spInstance->selectLicense(licenseId);
        const Date& licenseDate = SaveDataManager::spInstance->getCurrentLicense()->date();
        const Date& today =
            reinterpret_cast<const Date&>(SystemManager::sInstance->mDate);
        if (licenseDate.getYear() != today.getYear() || licenseDate.getMonth() != today.getMonth() ||
            licenseDate.getDay() != today.getDay()) {
            SaveDataManager::spInstance->getCurrentLicense()->changeDate(today);
            SaveDataManager::spInstance->getCurrentLicense()->shiftUnk93ea();
        }
        if (mMiiGroup.hasMii(licenseId)) {
            s32 sectionId = fn_1_344BF0();
            if (sectionId == SECTION_NONE) {
                mNextPageId = PAGE_MAIN_MENU;
            } else {
                SectionMgr::sInstance->setNextSection((SectionId)sectionId, 0);
                SectionMgr* sectionMgr = SectionMgr::sInstance;
                sectionMgr->requestSceneChange((s32)button.getAnimationFrameSize(), 0xff);
                mNextPageId = PAGE_NONE;
            }
            SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.copyMiiFrom(mMiiGroup, licenseId, 0);
        } else {
            Approve* page =
                dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
            page->reset();
            page->setTitleMessage(MESSAGE_ID_CHANGE_MII_TITLE);
            page->setMessageWindowMessage(MESSAGE_ID_MII_IS_GONE);
            page->mOnApproveHandler = &mOnChangeMiiApproveHandler;
            page->mOnDisapproveHandler = &mOnDisapproveHandler;
            mNextPageId = PAGE_APPROVE;
        }
    } else {
        Approve* page = dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
        page->reset();
        page->setTitleMessage(MESSAGE_ID_CREATE_TITLE);
        page->setMessageWindowMessage(MESSAGE_ID_CREATE_QUESTION);
        page->mOnApproveHandler = &mOnNewLicenseApproveHandler;
        page->mOnDisapproveHandler = &mOnDisapproveHandler;
        mNextPageId = PAGE_APPROVE;
    }
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
}

void LicenseSelect::onOptionsButtonClick(PushButton& button, u32 hudSlotId) {
    if (SectionMgr::sInstance->mRksysRequester->isDisabled()) {
        MessageBoxTransparent* page = dynamicCast<MessageBoxTransparent>(
            SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT]);
        page->reset();
        page->setMessageWindowText(MESSAGE_ID_CANNOT_SAVE);
        addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
        button.setClickSoundId(0);
    } else {
        f32 delay = button.getAnimationFrameSize();
        changeSectionBySceneChange(SECTION_OPTIONS, ANIM_NEXT, delay);
    }
}

void LicenseSelect::onBackButtonClick(PushButton& button, u32 hudSlotId) {
    mNextPageId = PAGE_TITLE;
    f32 delay = button.getAnimationFrameSize();
    endStateAnimated(ANIM_BACK, delay);
}

void LicenseSelect::onBackPress(u32 hudSlotId) {
    mNextPageId = PAGE_TITLE;
    endStateAnimated(ANIM_BACK, 0.0f);
}

void LicenseSelect::onNewLicenseApprove(Approve& page, f32 delay) {
    SectionMgr::sInstance->setNextSection(SECTION_MII_SELECT_1, 0);
    SectionMgr::sInstance->requestSceneChange((s32)delay, 0xff);
}

void LicenseSelect::onChangeMiiApprove(Approve& page, f32 delay) {
    SectionMgr::sInstance->setNextSection(SECTION_MII_SELECT_2, 0);
    SectionMgr::sInstance->requestSceneChange((s32)delay, 0xff);
}

void LicenseSelect::onDisapprove(Approve& page, f32 delay) { page.mNextPageId = PAGE_LICENSE_SELECT; }

LicenseChangeMii::LicenseChangeMii()
    : mOnClickHandler(this, &LicenseChangeMii::onClick),
      mOnMiiApproveHandler(this, &LicenseChangeMii::onMiiApprove),
      mOnMiiDisapproveHandler(this, &LicenseChangeMii::onMiiDisapprove),
      mOnMessageBoxCloseHandler(this, &LicenseChangeMii::onMessageBoxClose) {}

LicenseChangeMii::~LicenseChangeMii() {}

void LicenseChangeMii::onInit() {
    mMiiGroup.init(1, 1, nullptr);

    mPageManipulatorManager.init(1, false);
    setManipulatorManager(&mPageManipulatorManager);
    mPageManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);

    initControlGroup(3);

    addControl(0, &mTitleText, 0);
    mTitleText.load(0);

    addControl(1, &mMessageWindowControl, 0);
    mMessageWindowControl.load("message_window", "MessageWindowLicenseDisplay", "MessageWindowLicenseDisplay");

    addControl(2, &mLicenseControl, 0);
    {
        ControlLoader loader(&mLicenseControl);
        const char* anims[] = {"Loop",     "Loop",       nullptr, "Select", "Select", nullptr,
                               "SelectIn", "SelectStop", nullptr, "OK",     "OKStop", nullptr,
                               nullptr};
        loader.load("control", "LicenseDisplay", "License", anims);
        mLicenseControl.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(3).playAnimationAtFrame(0, 0.0f);
    }

    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_MII_SELECT_1:
        mTitleText.setMessage(MESSAGE_ID_CREATE_TITLE);
        mMessageWindowControl.setMessage(MESSAGE_ID_LICENSE_CREATED);
        break;
    case SECTION_MII_SELECT_2:
    case SECTION_LICENSE_SETTINGS_MENU:
        mTitleText.setMessage(MESSAGE_ID_CHANGE_MII_TITLE);
        mMessageWindowControl.setMessage(MESSAGE_ID_LICENSE_CHANGED);
        break;
    }

    setTransitionSound(5, 0);
}

void LicenseChangeMii::onActivate() {
    if (mAnimDirection != ANIM_NEXT) {
        return;
    }
    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_MII_SELECT_1:
        createLicense();
        break;
    case SECTION_MII_SELECT_2:
    case SECTION_LICENSE_SETTINGS_MENU:
        updateLicense();
        break;
    }
    LicenseDisplay display;
    display.show(mLicenseControl, SectionMgr::sInstance->mSectionParams->mLicenseNum, mMiiGroup, 0);
}

void LicenseChangeMii::updateMiiGroup(const RFLCreateID* createId) { mMiiGroup.loadMii(0, createId); }

void LicenseChangeMii::prepareMessageBox() {
    Approve* page = dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
    page->reset();
    Text::Info info;
    info.mMiis[0] = mMiiGroup.getMii(0);
    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_MII_SELECT_1:
        page->setTitleMessage(MESSAGE_ID_CREATE_TITLE);
        page->setMessageWindowMessage(MESSAGE_ID_CREATE_CONFIRM, &info);
        break;
    case SECTION_MII_SELECT_2:
    case SECTION_LICENSE_SETTINGS_MENU:
        page->setTitleMessage(MESSAGE_ID_CHANGE_MII_TITLE);
        page->setMessageWindowMessage(MESSAGE_ID_CHANGE_MII_CONFIRM, &info);
        break;
    }
    page->mOnApproveHandler = &mOnMiiApproveHandler;
    page->mOnDisapproveHandler = &mOnMiiDisapproveHandler;
}

void LicenseChangeMii::createLicense() {
    const Mii* mii = mMiiGroup.getMii(0);
    u8 licenseId = SectionMgr::sInstance->mSectionParams->mLicenseNum;
    union {
        License::MiiName name;
        u32 nameAlign;
    };
    memset(&name, 0, sizeof(name));
    memcpy(&name, mii->mInfo.name, License::MII_NAME_LENGTH * sizeof(wchar_t));
    name.chars[License::MII_NAME_LENGTH] = 0;
    SaveDataManager::spInstance->createLicense(licenseId, getMiiId(mii), name.chars);
    SaveDataManager::spInstance->selectLicense(licenseId);
    SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.loadMii(0, &mii->mInfo.createID);
    SectionMgr::sInstance->mSectionParams->mHasNewFriendChallenge[licenseId] = false;
    SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
}

void LicenseChangeMii::updateLicense() {
    const Mii* mii = mMiiGroup.getMii(0);
    union {
        License::MiiName name;
        u32 nameAlign;
    };
    memset(&name, 0, sizeof(name));
    memcpy(&name, mii->mInfo.name, License::MII_NAME_LENGTH * sizeof(wchar_t));
    name.chars[License::MII_NAME_LENGTH] = 0;
    SaveDataManager::spInstance->getCurrentLicense()->changeMiiId(getMiiId(mii));
    SaveDataManager::spInstance->getCurrentLicense()->changeMiiName(name);
    SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.loadMii(0, &mii->mInfo.createID);
    SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
}

void LicenseChangeMii::prepareResultMessage() {
    MessageBox* page = dynamicCast<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGEBOX]);
    page->reset();
    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_MII_SELECT_1:
        page->setTitleText(MESSAGE_ID_CREATE_TITLE);
        break;
    case SECTION_MII_SELECT_2:
    case SECTION_LICENSE_SETTINGS_MENU:
        page->setTitleText(MESSAGE_ID_CHANGE_MII_TITLE);
        break;
    }
    if (mMiiGroup.getMii(0)->mIsGuest) {
        page->setMessageWindowText(MESSAGE_ID_GUEST_MII_SAVED);
    } else {
        page->setMessageWindowText(MESSAGE_ID_MII_SAVED);
    }
    page->mOnCloseHandler = &mOnMessageBoxCloseHandler;
}

void LicenseChangeMii::onClick(u32 hudSlotId) {
    prepareResultMessage();
    endStateAnimated(ANIM_NEXT, 0.0f);
}

void LicenseChangeMii::onMiiApprove(Approve& page, f32 delay) { page.mNextPageId = PAGE_LICENSE_CHANGE_MII; }

void LicenseChangeMii::onMiiDisapprove(Approve& page, f32 delay) { page.mNextPageId = PAGE_MII_SELECT; }

void LicenseChangeMii::onMessageBoxClose(Click& page) {
    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_MII_SELECT_1:
    case SECTION_MII_SELECT_2:
        SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_MENU, 0);
        break;
    case SECTION_LICENSE_SETTINGS_MENU:
        SectionMgr::sInstance->setNextSection(SECTION_LICENSE_SETTINGS_MENU, 0);
        SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer::sInstance);
        break;
    }
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

LicenseSettings::LicenseSettings()
    : mOnRecordsButtonClickHandler(this, &LicenseSettings::onRecordsButtonClick),
      mOnChangeMiiButtonClickHandler(this, &LicenseSettings::onChangeMiiButtonClick),
      mOnEraseLicenseButtonClickHandler(this, &LicenseSettings::onEraseLicenseButtonClick),
      mOnBackButtonClickHandler(this, &LicenseSettings::onBackButtonClick),
      mOnButtonSelectHandler(this, &LicenseSettings::onButtonSelect),
      mOnBackPressHandler(this, &LicenseSettings::onBackPress) {}

LicenseSettings::~LicenseSettings() {}

void LicenseSettings::onInit() {
    mNextPageId = PAGE_NONE;
    mMiiGroup.init(1, 1, nullptr);

    mControlsManipulatorManager.init(1, false);
    setManipulatorManager(&mControlsManipulatorManager);
    mControlsManipulatorManager.setDistanceFunc(1);
    mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

    initControlGroup(7);

    addControl(0, &mTitleText, 0);
    mTitleText.load(0);
    mTitleText.setMessage(MESSAGE_ID_SETTINGS_TITLE);

    addControl(1, &mLicenseControl, 0);
    {
        ControlLoader loader(&mLicenseControl);
        const char* anims[] = {"Loop",     "Loop",       nullptr, "Select", "Select", nullptr,
                               "SelectIn", "SelectStop", nullptr, "OK",     "OKStop", nullptr,
                               nullptr};
        loader.load("control", "LicenseManagement", "License", anims);
        mLicenseControl.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
        mLicenseControl.mAnimator.getAnimationGroupById(3).playAnimationAtFrame(0, 0.0f);

        LicenseDisplay display;
        display.loadMii((u8)SaveDataManager::spInstance->getCurrentLicenseId(), mMiiGroup, 0);
        display.show(mLicenseControl, SaveDataManager::spInstance->getCurrentLicenseId(), mMiiGroup, 0);
    }

    addControl(BUTTON_RECORDS, &mRecordsButton, 0);
    mRecordsButton.load("button", "LicenseManagementButton", "Record", 1, false, false);
    mRecordsButton.mButtonId = BUTTON_RECORDS;
    mRecordsButton.setOnClickHandler(mOnRecordsButtonClickHandler, false);
    mRecordsButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(BUTTON_CHANGE_MII, &mChangeMiiButton, 0);
    mChangeMiiButton.load("button", "LicenseManagementButton", "ChangeMii", 1, false, false);
    mChangeMiiButton.mButtonId = BUTTON_CHANGE_MII;
    mChangeMiiButton.setOnClickHandler(mOnChangeMiiButtonClickHandler, false);
    mChangeMiiButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(BUTTON_ERASE_LICENSE, &mEraseLicenseButton, 0);
    mEraseLicenseButton.load("button", "LicenseManagementButton", "Delete", 1, false, false);
    mEraseLicenseButton.mButtonId = BUTTON_ERASE_LICENSE;
    mEraseLicenseButton.setOnClickHandler(mOnEraseLicenseButtonClickHandler, false);
    mEraseLicenseButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(BUTTON_BACK, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);
    mBackButton.setOnSelectHandler(mOnButtonSelectHandler);

    addControl(6, &mBottomText, 0);
    mBottomText.load();

    mRecordsButton.selectInitial(0);
    mBottomText.setMessage(MESSAGE_ID_RECORDS_HELP);
}

void LicenseSettings::onActivate() {
    mNextPageId = PAGE_NONE;
    if (mAnimDirection == ANIM_NEXT) {
        mRecordsButton.selectInitial(0);
        mBottomText.setMessage(MESSAGE_ID_RECORDS_HELP);
    }
}

void LicenseSettings::onRecordsButtonClick(PushButton& button, u32 hudSlotId) {
    mNextPageId = PAGE_OVERALL_RECORDS;
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
}

void LicenseSettings::onChangeMiiButtonClick(PushButton& button, u32 hudSlotId) {
    mNextPageId = PAGE_MII_SELECT;
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
}

void LicenseSettings::onEraseLicenseButtonClick(PushButton& button, u32 hudSlotId) {
    mNextPageId = PAGE_ERASE_LICENSE;
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
}

void LicenseSettings::onBackButtonClick(PushButton& button, u32 hudSlotId) {
    f32 delay = button.getAnimationFrameSize();
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, ANIM_BACK, delay);
}

void LicenseSettings::onButtonSelect(PushButton& button, u32 hudSlotId) {
    switch (button.mButtonId) {
    case BUTTON_RECORDS:
        mBottomText.setMessage(MESSAGE_ID_RECORDS_HELP);
        break;
    case BUTTON_CHANGE_MII:
        mBottomText.setMessage(MESSAGE_ID_CHANGE_MII_HELP);
        break;
    case BUTTON_ERASE_LICENSE:
        mBottomText.setMessage(MESSAGE_ID_ERASE_HELP);
        break;
    case BUTTON_BACK:
        mBottomText.setMessage(0);
        break;
    }
}

void LicenseSettings::onBackPress(u32 hudSlotId) {
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, ANIM_BACK, 0.0f);
}

LicenseErase::LicenseErase()
    : mOnYesButtonClickHandler(this, &LicenseErase::onYesButtonClick),
      mOnNoButtonClickHandler(this, &LicenseErase::onNoButtonClick),
      mOnBackPressHandler(this, &LicenseErase::onBackPress),
      mOnMessageBoxCloseHandler(this, &LicenseErase::onMessageBoxClose) {}

LicenseErase::~LicenseErase() {}

void LicenseErase::onInit() {
    mControlsManipulatorManager.init(1, false);
    setManipulatorManager(&mControlsManipulatorManager);
    mControlsManipulatorManager.setDistanceFunc(2);
    mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

    initControlGroup(5);

    addControl(0, &mTitleText, 0);
    mTitleText.load(0);
    mTitleText.setMessage(MESSAGE_ID_ERASE_TITLE);

    addControl(1, &mMessageWindow, 0);
    mMessageWindow.load("message_window", "MessageWindowHalf", "MessageWindowHalf");
    mMessageWindow.setMessage(MESSAGE_ID_ERASE_QUESTION);

    addControl(2, &mYesButton, 0);
    mYesButton.load("message_window", "YesNoButton", "Option0", 1, false, false);
    mYesButton.mButtonId = 2;
    mYesButton.setOnClickHandler(mOnYesButtonClickHandler, false);
    mYesButton.setMessage(MESSAGE_ID_YES);

    addControl(3, &mNoButton, 0);
    mNoButton.load("message_window", "YesNoButton", "Option1", 1, false, false);
    mNoButton.mButtonId = 3;
    mNoButton.setOnClickHandler(mOnNoButtonClickHandler, false);
    mNoButton.setMessage(MESSAGE_ID_NO);

    addControl(4, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = 4;
    mBackButton.setOnClickHandler(mOnNoButtonClickHandler, false);

    mNoButton.selectInitial(0);
}

void LicenseErase::onActivate() { mNoButton.selectInitial(0); }

void LicenseErase::onResume() {
    YesNo* question =
        dynamicCast<YesNo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_VOTERANDOM_MESSAGE_BOX]);
    if (question->mClickedButtonId != 0) {
        return;
    }
    MessageBox* page = dynamicCast<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGEBOX]);
    page->reset();
    page->setTitleText(MESSAGE_ID_ERASE_TITLE);
    page->setMessageWindowText(MESSAGE_ID_ERASED);
    page->mOnCloseHandler = &mOnMessageBoxCloseHandler;
    u8 licenseId = SaveDataManager::spInstance->getCurrentLicenseId();
    SectionMgr::sInstance->mRksysRequester->requestEraseGhostFromLicense(licenseId, GROUP_GHOST_RACE, 0,
                                                                         (CourseId)0);
    SaveDataManager::spInstance->eraseLicense(licenseId);
    SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
    endStateAnimated(ANIM_NEXT, 0.0f);
}

PageId LicenseErase::getNextPage() const {
    return mAnimDirection == ANIM_NEXT ? PAGE_MESSAGEBOX : PAGE_LICENSE_SETTINGS;
}

void LicenseErase::onYesButtonClick(PushButton& button, u32 hudSlotId) {
    YesNo* page = dynamicCast<YesNo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_VOTERANDOM_MESSAGE_BOX]);
    page->reset();
    page->setMessageBoxMsg(MESSAGE_ID_ERASE_CONFIRM, nullptr);
    page->prepareButton(0, MESSAGE_ID_YES, nullptr, ANIM_NONE, nullptr);
    page->prepareButton(1, MESSAGE_ID_NO, nullptr, ANIM_NONE, nullptr);
    page->mInitialButtonIdx = 1;
    addPageLayer(PAGE_VOTERANDOM_MESSAGE_BOX, 0);
    button.setClickSoundId(0);
}

void LicenseErase::onNoButtonClick(PushButton& button, u32 hudSlotId) {
    f32 delay = button.getAnimationFrameSize();
    endStateAnimated(ANIM_BACK, delay);
    button.setClickSoundId(6);
}

void LicenseErase::onBackPress(u32 hudSlotId) { endStateAnimated(ANIM_BACK, 0.0f); }

void LicenseErase::onMessageBoxClose(Click& page) {
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_BOOT, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

} // namespace Pages
} // namespace UI

#pragma legacy_struct_alignment reset
