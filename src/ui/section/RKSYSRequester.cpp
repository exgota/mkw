// SaveRequester: collects what the menus want to save, load or erase, and hands it to the save data manager one request
// after the other. It also remembers the first error.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <ui/section/RKSYSRequester.hpp>

#include <host_system/SystemManager.hpp>
#include <rvl/os/os.h>
#include <system/GhostFile.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/section/SectionMgr.hpp>

using System::GhostFile;
using System::GhostFileGroup;
using System::RawGhostFile;
using System::SaveDataManager;
using System::SystemManager;

#define BUS_CLOCK (*(u32*)0x800000f8)
#define MILLISECONDS_TO_TICKS(time) ((time) * ((BUS_CLOCK / 4) / 1000))

struct NandManager {
    u8 pad00[0x18];
    u32 mErrorFlags; // 0x18
};

extern "C" {
void VIWaitForRetrace();
extern NandManager* lbl_1_bss_40;
}

namespace UI {

static inline void goToSection(SectionId section) {
    SectionMgr::sInstance->setNextSection(section, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

static inline s32 waitSaveManager(SaveDataManager* mgr) {
    while (mgr->isBusy()) {
        VIWaitForRetrace();
    }
    return mgr->getResult();
}

inline void RKSYSRequester::clearRequests() {
    for (s32 i = 0; i < REQUEST_COUNT; i++) {
        mHasRequest[i] = false;
    }
}

inline void RKSYSRequester::updateError() {
    mError = SaveDataManager::spInstance->getResult();
    if (mError == SAVE_ERROR_NAND) {
        mNandError = lbl_1_bss_40->mErrorFlags;
    }
}

RKSYSRequester::RKSYSRequester() {}

RKSYSRequester::~RKSYSRequester() {}

void RKSYSRequester::reset() {
    mIsDisabled = false;
    mShouldShowError = false;
    clearRequests();
    mCurRequest = REQUEST_NONE;
    mError = SAVE_ERROR_NONE;
    mNandError = 0;
    mLicenseHasNewContent = false;
}

void RKSYSRequester::update() {
    if (checkRequests()) {
        handleRequest();
    }
    if (mShouldShowError) {
        goToSection((SectionId)0x14);
        mShouldShowError = false;
    }
}

SectionId RKSYSRequester::init() {
    SectionId section = (SectionId)-1;
    updateError();
    switch (mError) {
    case SAVE_ERROR_NONE:
        if (!System::ptr_Nwc24Manager->isReady()) {
            System::ptr_Nwc24Manager->startInit();
            while (System::ptr_Nwc24Manager->getJobState() == System::Nwc24Manager::JOB_STATE_RUNNING) {
                System::ptr_Nwc24Manager->update();
                OSSleepTicks(MILLISECONDS_TO_TICKS(100LL));
            }
        }
        break;
    case SAVE_ERROR_NO_FILE:
        if (SystemManager::isPal50()) {
            section = (SectionId)0x17;
        } else {
            section = (SectionId)0x10;
        }
        break;
    case SAVE_ERROR_CORRUPT:
        section = (SectionId)0x11;
        break;
    case SAVE_ERROR_COUNTRY_CHANGED:
        section = (SectionId)0x12;
        break;
    case SAVE_ERROR_NAND:
        if (SystemManager::isPal50()) {
            section = (SectionId)0x18;
        } else {
            section = (SectionId)0x13;
        }
        break;
    default:
        section = (SectionId)0x14;
        break;
    }
    return section;
}

void RKSYSRequester::close() {
    clearRequests();
    mCurRequest = REQUEST_NONE;
    mError = SAVE_ERROR_NONE;
    mNandError = 0;
    mLicenseHasNewContent = false;
}

__declspec(noinline) void RKSYSRequester::handleRequest() {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    if (mCurRequest != REQUEST_NONE && !SaveDataManager::spInstance->isBusy()) {
        updateError();
        if (mError == SAVE_ERROR_NONE && mCurRequest == REQUEST_GET_GHOST && mCheckValidity) {
            if ((s32)mGetGhost.mType == GhostFileGroup::GHOST_GROUP_TYPE_SAVED) {
                if (!SaveDataManager::spInstance->hasRawGhostFile((u32)mGetGhost.mCourseId)) {
                    mError = SAVE_ERROR_CORRUPT;
                }
            } else {
                if (!SaveDataManager::spInstance->hasRawGhostFile()) {
                    mError = SAVE_ERROR_CORRUPT;
                }
            }
        }
        if (mError == SAVE_ERROR_NONE) {
            mCurRequest = REQUEST_NONE;
        } else {
            SectionId section;
            switch (mError) {
            case SAVE_ERROR_CORRUPT:
                section = (SectionId)0x11;
                break;
            case SAVE_ERROR_COUNTRY_CHANGED:
                section = (SectionId)0x12;
                break;
            case SAVE_ERROR_NAND:
                section = (SectionId)0x13;
                break;
            default:
                section = (SectionId)0x14;
                break;
            }
            goToSection(section);
        }
    }
    if (mCurRequest != REQUEST_NONE) {
        return;
    }
    for (s32 i = 0; i < REQUEST_COUNT; i++) {
        if (!mHasRequest[i]) {
            continue;
        }
        switch (i) {
        case REQUEST_ERASE_RKSYS:
            SaveDataManager::spInstance->resetAsync();
            clearRequests();
            break;
        case REQUEST_SAVE_GHOST:
            if (mSaveGhost.mLicenseId < 0) {
                if (mHasRequest[REQUEST_SAVE_LICENSE]) {
                    SaveDataManager::spInstance->saveGhostAsync(
                        (u8)SaveDataManager::spInstance->getCurrentLicenseId(), mSaveGhost.mType,
                        mSaveGhost.mIndex, &mSaveGhost.mData, true);
                    mHasRequest[REQUEST_SAVE_LICENSE] = false;
                } else {
                    SaveDataManager::spInstance->saveGhostAsync(
                        (u8)SaveDataManager::spInstance->getCurrentLicenseId(), mSaveGhost.mType,
                        mSaveGhost.mIndex, &mSaveGhost.mData, false);
                }
            } else {
                if (mHasRequest[REQUEST_SAVE_LICENSE]) {
                    SaveDataManager::spInstance->saveGhostAsync(
                        (u8)mSaveGhost.mLicenseId, mSaveGhost.mType,
                        mSaveGhost.mIndex, &mSaveGhost.mData, true);
                    mHasRequest[REQUEST_SAVE_LICENSE] = false;
                } else {
                    SaveDataManager::spInstance->saveGhostAsync(
                        (u8)mSaveGhost.mLicenseId, mSaveGhost.mType,
                        mSaveGhost.mIndex, &mSaveGhost.mData, false);
                }
            }
            break;
        case REQUEST_SAVE_LICENSE:
            SaveDataManager::spInstance->saveLicensesAsync();
            break;
        case REQUEST_ERASE_GHOST:
            if (mEraseGhost.mLicenseId < 0) {
                SaveDataManager::spInstance->eraseGhostAsync(
                    (u8)SaveDataManager::spInstance->getCurrentLicenseId(), mEraseGhost.mType,
                    mEraseGhost.mIndex, mEraseGhost.mCourseId);
            } else {
                SaveDataManager::spInstance->eraseGhostAsync(
                    (u8)mEraseGhost.mLicenseId, mEraseGhost.mType,
                    mEraseGhost.mIndex, mEraseGhost.mCourseId);
            }
            break;
        case REQUEST_GET_GHOST:
            if (mGetGhost.mLicenseId < 0) {
                SaveDataManager::spInstance->loadGhostAsync(
                    (u8)SaveDataManager::spInstance->getCurrentLicenseId(), mGetGhost.mType,
                    mGetGhost.mIndex, mGetGhost.mCourseId);
            } else {
                SaveDataManager::spInstance->loadGhostAsync(
                    (u8)mGetGhost.mLicenseId, mGetGhost.mType,
                    mGetGhost.mIndex, mGetGhost.mCourseId);
            }
            break;
        case REQUEST_GET_ALL_GHOSTS:
            if (mGroupLicenseId < 0) {
                SaveDataManager::spInstance->loadAllGhostHeadersAsync(
                    (u8)SaveDataManager::spInstance->getCurrentLicenseId(), mGroup);
            } else {
                SaveDataManager::spInstance->loadAllGhostHeadersAsync(
                    (u8)mGroupLicenseId, mGroup);
            }
            break;
        }
        mCurRequest = (RequestType)i;
        mHasRequest[i] = false;
        return;
    }
}

void RKSYSRequester::handleAllRequests() {
    while (mError == SAVE_ERROR_NONE && checkRequests()) {
        waitSaveManager(SaveDataManager::spInstance);
        handleRequest();
    }
}

bool RKSYSRequester::checkRequests() {
    if (mIsDisabled) {
        return false;
    }
    if (mCurRequest != REQUEST_NONE) {
        return true;
    }
    for (s32 i = 0; i < REQUEST_COUNT; i++) {
        if (mHasRequest[i]) {
            return true;
        }
    }
    return false;
}

bool RKSYSRequester::hasError() {
    return mError != SAVE_ERROR_NONE;
}

void RKSYSRequester::showMemoryError() {
    mError = SAVE_ERROR_SYSTEM_MEMORY;
    mShouldShowError = true;
}

void RKSYSRequester::requestEraseAllGhosts() {
    if (mError == SAVE_ERROR_NONE) {
        mHasRequest[REQUEST_ERASE_RKSYS] = true;
    }
}

void RKSYSRequester::requestSaveLicense() {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_SAVE_LICENSE] = true;
    mLicenseHasNewContent = false;
}

void RKSYSRequester::notifyNewLicenseContent() {
    if (mIsDisabled) {
        return;
    }
    if (mHasRequest[REQUEST_SAVE_LICENSE]) {
        return;
    }
    mLicenseHasNewContent = true;
}

void RKSYSRequester::requestSaveLicenseIfNewContent() {
    if (mIsDisabled) {
        return;
    }
    if (!mLicenseHasNewContent) {
        return;
    }
    if (mCurRequest == REQUEST_SAVE_LICENSE) {
        return;
    }
    if (mCurRequest == REQUEST_SAVE_GHOST) {
        return;
    }
    requestSaveLicense();
}

void RKSYSRequester::requestSaveGhost(GhostGroupType type, u8 ghostIndex, const GhostData* data) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_SAVE_GHOST] = true;
    mSaveGhost.mLicenseId = CURRENT_LICENSE;
    mSaveGhost.mType = type;
    mSaveGhost.mIndex = ghostIndex;
    mSaveGhost.mData = *data;
}

void RKSYSRequester::requestSaveGhostToLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                               const GhostData* data) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_SAVE_GHOST] = true;
    mSaveGhost.mLicenseId = licenseId;
    mSaveGhost.mType = type;
    mSaveGhost.mIndex = ghostIndex;
    mSaveGhost.mData = *data;
}

void RKSYSRequester::requestEraseGhost(GhostGroupType type, u8 ghostIndex, CourseId courseId) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_ERASE_GHOST] = true;
    mEraseGhost.mLicenseId = CURRENT_LICENSE;
    mEraseGhost.mType = type;
    mEraseGhost.mIndex = ghostIndex;
    mEraseGhost.mCourseId = courseId;
}

void RKSYSRequester::requestEraseGhostFromLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                                  CourseId courseId) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_ERASE_GHOST] = true;
    mEraseGhost.mLicenseId = licenseId;
    mEraseGhost.mType = type;
    mEraseGhost.mIndex = ghostIndex;
    mEraseGhost.mCourseId = courseId;
}

void RKSYSRequester::requestGetDLdGhost(GhostGroupType type, u8 ghostIndex, CourseId courseId,
                                        bool checkValidity) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_GET_GHOST] = true;
    mGetGhost.mLicenseId = CURRENT_LICENSE;
    mGetGhost.mType = type;
    mGetGhost.mIndex = ghostIndex;
    mGetGhost.mCourseId = courseId;
    mCheckValidity = checkValidity;
}

void RKSYSRequester::requestGetGhostFromLicense(u8 licenseId, GhostGroupType type, u8 ghostIndex,
                                                CourseId courseId, bool checkValidity) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_GET_GHOST] = true;
    mGetGhost.mLicenseId = licenseId;
    mGetGhost.mType = type;
    mGetGhost.mIndex = ghostIndex;
    mGetGhost.mCourseId = courseId;
    mCheckValidity = checkValidity;
}

void RKSYSRequester::requestGetGroupGhosts(GhostGroup* group) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_GET_ALL_GHOSTS] = true;
    mGroupLicenseId = CURRENT_LICENSE;
    mGroup = group;
}

void RKSYSRequester::requestGetGroupGhostsFromLicense(u8 licenseId, GhostGroup* group) {
    if (mIsDisabled) {
        return;
    }
    if (mError != SAVE_ERROR_NONE) {
        return;
    }
    mHasRequest[REQUEST_GET_ALL_GHOSTS] = true;
    mGroupLicenseId = licenseId;
    mGroup = group;
}

} // namespace UI
