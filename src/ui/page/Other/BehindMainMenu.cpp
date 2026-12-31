// The page behind the main menu (Pages::BehindMainMenu): fetches messages and ghosts from the online service every ten
// minutes while the menu is open, and saves the ghosts that arrived.
// Class layouts and names from Pulsar and mkw-sp (MIT, Copyright (c) 2021-2023 Pablo Stebler).
#include <ui/RuntimeTypeInfo.hpp>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;
typedef float f32;

struct SaveRequester;
struct SectionParams;

struct ControlGroup {
    u8 data[0x14];
};

// Turns controller input into actions of a page. The first kind only knows the page itself.
struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void init(u32 playerFlags, bool isMultiplayer); // 0x10
    virtual void v14();
    virtual void v18();
    virtual void activate(u32 playerFlags, u32 playerFlags2, bool isMultiplayer); // 0x1c
    u32 mActivePlayerFlags; // 0x4
    u32 mPlayerFlags;       // 0x8
    bool mIsInaccessible;   // 0xc
    bool mIsMultiplayer;    // 0xd
}; // 0x10

// Base class of every menu page.
struct Page {
    virtual void dt();                            // 0x08
    virtual const char* getClassName();
    virtual s32 getNextPage();                    // 0x10
    virtual s32 isHomeMenuWorking();
    virtual bool isDvdEnabled();
    virtual void changeSectionBySceneChange(s32 section, s32 direction, f32 delay); // 0x1c
    virtual void changeSectionByReinit(s32 section, s32 direction, f32 delay);      // 0x20
    virtual void addPageLayer(s32 page, u32 direction);                             // 0x24
    virtual void onInit();
    virtual void onDispose();
    virtual void onActivate();                    // 0x30
    virtual void onDeactivate();
    virtual void beforeEntranceAnimations();
    virtual void afterEntranceAnimations();
    virtual void beforeExitAnimations();          // 0x40
    virtual void afterExitAnimations();
    virtual void beforeControlUpdate();
    virtual void afterControlUpdate();
    virtual void onUpdate();                      // 0x50
    virtual void onResume();
    virtual void onSectionChange();
    virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    s32 mPageId;          // 0x04
    s32 mState;           // 0x08
    bool mUpdateState;    // 0x0c
    u32 mAnimDirection;   // 0x10
    f32 mAnimationDelay;  // 0x14
    f32 mExitDelay;       // 0x18
    s32 mStateDuration;   // 0x1c
    s32 mDuration;        // 0x20
    ControlGroup mControlGroup; // 0x24
    void* mManipulatorManager;  // 0x38
    u32 mEntranceSoundId; // 0x3c
    u32 mExitSoundId;     // 0x40
}; // 0x44

struct Section {
    s32 mId;              // 0x000
    u32 mAnimDirection;   // 0x004
    Page* mPages[0xd2];   // 0x008
    Page* mActivePages[11]; // 0x350
    u32 mLayerCount;      // 0x37c
    u8 pad380[0x80];
    void* mMoviePlayer;   // 0x400
    void* mFriendList;    // 0x404
};

struct SectionPad {
    u8 data[0x5c];
};

struct SectionMgr {
    Section* curSection;  // 0x00
    s32 mBootSectionId;   // 0x04
    s32 unk08;
    s32 mNextSectionId;   // 0x0c
    s32 mPrevSectionId;   // 0x10
    u8 pad14[0x20];
    SectionPad mPads;     // 0x34
    SaveRequester* mSaveRequester; // 0x90
    void* mSystemMessages;         // 0x94
    SectionParams* mParams;        // 0x98
};

struct SaveRequester {
    u8 data[0x4c];
};

struct SectionParams {
    u8 pad000[0x4b8];
    s64 mLastGhostCheck;   // 0x4b8: when the page behind the main menu last looked for new ghosts
    u8 mGhostCheckResult[4]; // 0x4c0
    s32 mConnectionState;  // 0x4c4: 0 unknown, 1 set up, 2 no connection settings
};

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, int);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void initControlGroup__Q22UI4PageFl(void*, s32);
void endState__Q22UI4PageFv(void*);
void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
void setTransitionSound__Q22UI4PageFUlUl(void*, u32, u32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, int);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
}

namespace System {
struct Time {
#pragma warn_unusedvar off
    virtual ~Time() { u8 unused; }
#pragma warn_unusedvar on
    virtual void notHere(); // keeps the function table out of this file, it belongs to another one
    u16 mMinutes;      // 0x4
    u8 mSeconds;       // 0x6
    u16 mMilliseconds; // 0x8
    bool mIsValid;     // 0xa

    Time();
    Time(const Time& other);
    void copyFrom(const Time& other) {
        mMinutes = other.mMinutes;
        mSeconds = other.mSeconds;
        mMilliseconds = other.mMilliseconds;
        mIsValid = other.mIsValid;
    }
    Time& operator=(const Time& other) {
        copyFrom(other);
        return *this;
    }
    bool operator==(const Time& other) const {
        if (!other.mIsValid || !mIsValid) {
            return false;
        }
        return mMilliseconds == other.mMilliseconds && mSeconds == other.mSeconds && mMinutes == other.mMinutes;
    }
};

struct RawGhostFile {
    u8 data[0x2800];
};

struct GhostFile {
    GhostFile(const RawGhostFile& raw);
    ~GhostFile();

    u8 pad00[0x68];
    u8 mLapTimes[5][0xc]; // 0x68
    Time mRaceTime;       // 0xa4
    u8 padB0[8];
    s32 mCourseId;        // 0xb8
    u8 padBC[0x1c];
}; // 0xd8
}
using System::Time;
using System::RawGhostFile;
using System::GhostFile;

struct License {
    u8 pad0000[0x9250];
    Time mLastGhostTime;  // 0x9250
    s32 mLastGhostCourse; // 0x925c
    u8 pad9260[0x190];

    void getLastGhost(Time* time, s32* course) const {
        if (mLastGhostTime.mIsValid) {
            time->copyFrom(mLastGhostTime);
            *course = mLastGhostCourse;
        }
    }
    void setLastGhost(const Time& time, s32 course) {
        mLastGhostTime.copyFrom(time);
        mLastGhostCourse = course;
    }
}; // 0x93f0

struct RawLicense {
    u32 mMagic; // "RKPD" when the license is in use
    u8 data[0x8cbc];
    bool isValid() const { return mMagic == 'RKPD'; }
}; // 0x8cc0

struct RawSave {
    u32 mMagic;
    u32 unk4;
    RawLicense mLicenses[4]; // 0x8
};

struct SaveDataManager {
    u8 pad00[0x14];
    RawSave* mRawSave;    // 0x14
    u8 pad18[0x20];
    License mLicenses[4]; // 0x38
};

struct MessageInfo {
    u32 mCount;
    u8 data[0x190];
};

struct BehindMainMenu : Page {
    ManipulatorManager mManipulator; // 0x044
    s32 mStep;                       // 0x054: 0 to 4 talk to the service, 5 to 8 read the ghost of each license, 9 done
    bool mSaveChanged;               // 0x058
    MessageInfo mMessageInfo;        // 0x05c
    u8 mResult[4];                   // 0x1f0
    RawGhostFile mGhost;             // 0x1f4
    u8 mIsUpdated;                   // 0x29f4
};

extern "C" {
s64 OSGetTime();
void OSSleepTicks(s64);
s32 NCDiGetEnabledConfigList(u32*, u32*, u32*);
void __destroy_arr(void*, void*, u32, u32);
void __dt__Q26System4TimeFv();
void reset__Q26System12RawGhostFileFv(void*);
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern void* ptr_Nwc24Manager__6System;
s32 ServerMgr_getServerState(void*);  // Nwc24Manager: state of the current job, 1 while it runs
s32 ServerMgr_getState(void*);  // Nwc24Manager: result of the last job, 1 when it went well
void ServerMgr_update(void*); // Nwc24Manager: step
void fn_1_15B064(void*); // Nwc24Manager: cancel
bool ServerMgr_getRKG(void*, RawGhostFile*, u32);
void fn_1_15E6CC(void*, u8*);
void fn_1_15E7A8(void*, MessageInfo*, u8*);
void fn_1_15EB00(void*, MessageInfo*);
void fn_1_15ED18(void*);
void showMemoryError__Q22UI14RKSYSRequesterFv(void*);
void requestSaveGhostToLicense__Q22UI14RKSYSRequesterFUcQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(void*, u32, u32, u32, GhostFile*); // SaveGhostManager: saves a ghost
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
bool checkRequests__Q22UI14RKSYSRequesterFv(void*);
void fn_1_D6E6C(BehindMainMenu* self);
extern void* lbl_1_data_6880[];
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo typeInfo__Q32UI5Pages14BehindMainMenu(&typeInfo__Q22UI4Page);
}

inline System::Time::Time() {
    mIsValid = false;
    mMinutes = 0;
    mSeconds = 0;
    mMilliseconds = 0;
}

inline System::Time::Time(const Time& other) {
    copyFrom(other);
}

inline System::GhostFile::~GhostFile() {
    __destroy_arr(mLapTimes, (void*)__dt__Q26System4TimeFv, sizeof(mLapTimes[0]), 5);
}

#define TICKS_PER_SECOND (*(u32*)0x800000f8 >> 2)

extern "C" {
// BehindMainMenu::BehindMainMenu
BehindMainMenu* __ct__Q32UI5Pages14BehindMainMenuFv(BehindMainMenu* self) {
    __ct__Q22UI4PageFv(self);
    setVtable(self, lbl_1_data_6880);
    __ct__Q22UI18ManipulatorManagerFv(&self->mManipulator);
    reset__Q26System12RawGhostFileFv(&self->mGhost);
    return self;
}

// BehindMainMenu::~BehindMainMenu
BehindMainMenu* fn_1_D67E8(BehindMainMenu* self, int del) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(&self->mManipulator, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// BehindMainMenu::onInit
void fn_1_D6850(BehindMainMenu* self) {
    self->mManipulator.init(0, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->mManipulator);
    initControlGroup__Q22UI4PageFl(self, 0);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

// BehindMainMenu::onActivate
void fn_1_D68BC(BehindMainMenu* self) {
    self->mSaveChanged = false;
    self->mIsUpdated = 0;
    self->mResult[0] = 0;
    self->mResult[1] = 0;
    self->mResult[2] = 0;
    self->mResult[3] = 0;
    SectionParams* params = sInstance__Q22UI10SectionMgr->mParams;
    if ((OSGetTime() - params->mLastGhostCheck) / TICKS_PER_SECOND > 600) {
        self->mStep = 0;
    } else {
        self->mStep = 9;
    }
}

// BehindMainMenu::beforeEntranceAnimations
void Page_endActivationState(BehindMainMenu* self) {
    endState__Q22UI4PageFv(self);
}

// BehindMainMenu::beforeExitAnimations
void fn_1_D6978(BehindMainMenu* self) {
    switch (self->mStep) {
    case 1:
        fn_1_15B064(ptr_Nwc24Manager__6System);
        break;
    case 2:
        fn_1_15B064(ptr_Nwc24Manager__6System);
        break;
    case 3:
        fn_1_15B064(ptr_Nwc24Manager__6System);
        break;
    case 4:
        fn_1_15B064(ptr_Nwc24Manager__6System);
        break;
    }
    if (self->mSaveChanged) {
        notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester);
        self->mSaveChanged = false;
    }
}

// BehindMainMenu::onDeactivate: waits for the service to finish
void fn_1_D6A28(BehindMainMenu* self) {
    while (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) {
        ServerMgr_update(ptr_Nwc24Manager__6System);
        OSSleepTicks((s64)(TICKS_PER_SECOND / 1000) * 10);
    }
}

// BehindMainMenu::afterControlUpdate
void fn_1_D6AA4(BehindMainMenu* self) {
    if (self->mState == 4) {
        switch (self->mStep) {
        case 0:
            if (sInstance__Q22UI10SectionMgr->mParams->mConnectionState == 0) {
                u32 wired = 0;
                u32 wireless = 0;
                u32 other = 0;
                s32 result = NCDiGetEnabledConfigList(&wired, &wireless, &other);
                if (result == 0) {
                    if (wired == 0 && wireless == 0 && other == 0) {
                        sInstance__Q22UI10SectionMgr->mParams->mConnectionState = 2;
                    } else {
                        sInstance__Q22UI10SectionMgr->mParams->mConnectionState = 1;
                    }
                } else if (result == -4 || result == -8) {
                    break;
                } else {
                    sInstance__Q22UI10SectionMgr->mParams->mConnectionState = 1;
                }
            }
            if (sInstance__Q22UI10SectionMgr->mParams->mConnectionState != 0) {
                fn_1_15ED18(ptr_Nwc24Manager__6System);
                self->mStep = 1;
            }
            break;
        case 1:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 1) {
                if (ServerMgr_getState(ptr_Nwc24Manager__6System) != 1 && ServerMgr_getState(ptr_Nwc24Manager__6System) == 7) {
                    showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester);
                }
                fn_1_15E7A8(ptr_Nwc24Manager__6System, &self->mMessageInfo, &self->mIsUpdated);
                self->mStep = 2;
            }
            break;
        case 2:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 1) {
                bool isOk = ServerMgr_getState(ptr_Nwc24Manager__6System) == 1;
                if (!isOk && ServerMgr_getState(ptr_Nwc24Manager__6System) == 7) {
                    showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester);
                }
                if (isOk && self->mMessageInfo.mCount != 0) {
                    self->mSaveChanged = true;
                    fn_1_15EB00(ptr_Nwc24Manager__6System, &self->mMessageInfo);
                    self->mStep = 3;
                } else {
                    if (isOk && self->mIsUpdated) {
                        self->mSaveChanged = true;
                    }
                    fn_1_15E6CC(ptr_Nwc24Manager__6System, self->mResult);
                    self->mStep = 4;
                }
            }
            break;
        case 3:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 1) {
                if (ServerMgr_getState(ptr_Nwc24Manager__6System) != 1 && ServerMgr_getState(ptr_Nwc24Manager__6System) == 7) {
                    showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester);
                }
                fn_1_15E6CC(ptr_Nwc24Manager__6System, self->mResult);
                self->mStep = 4;
            }
            break;
        case 4:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 1) {
                if (ServerMgr_getState(ptr_Nwc24Manager__6System) != 1 && ServerMgr_getState(ptr_Nwc24Manager__6System) == 7) {
                    showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester);
                }
                sInstance__Q22UI10SectionMgr->mParams->mGhostCheckResult[0] = self->mResult[0];
                sInstance__Q22UI10SectionMgr->mParams->mGhostCheckResult[1] = self->mResult[1];
                sInstance__Q22UI10SectionMgr->mParams->mGhostCheckResult[2] = self->mResult[2];
                sInstance__Q22UI10SectionMgr->mParams->mGhostCheckResult[3] = self->mResult[3];
                fn_1_D6E6C(self);
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            if (!checkRequests__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->mSaveRequester)) {
                fn_1_D6E6C(self);
            }
            break;
        }
    }
    if (self->mState == 4 && *(s32*)&sInstance__Q22UI10SectionMgr->pad14[0x1c] != 0) {
        endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
    }
}

// BehindMainMenu: goes on to the next license and saves the ghost that arrived for it
void fn_1_D6E6C(BehindMainMenu* self) {
    self->mStep++;
    if (self->mStep > 8) {
        self->mStep = 9;
        SectionParams* params = sInstance__Q22UI10SectionMgr->mParams;
        params->mLastGhostCheck = OSGetTime();
        return;
    }
    License* license;
    s32 course;
    u8 licenseId = self->mStep - 5;
    if (!spInstance__Q26System15SaveDataManager->mRawSave->mLicenses[licenseId].isValid()) {
        return;
    }
    if (!ServerMgr_getRKG(ptr_Nwc24Manager__6System, &self->mGhost, licenseId)) {
        return;
    }
    license = &spInstance__Q26System15SaveDataManager->mLicenses[licenseId];
    Time lastTime;
    s32 lastCourse;
    license->getLastGhost(&lastTime, &lastCourse);
    GhostFile ghost(self->mGhost);
    Time time = ghost.mRaceTime;
    course = ghost.mCourseId;
    if (!(lastTime == time) || lastCourse != course) {
        requestSaveGhostToLicense__Q22UI14RKSYSRequesterFUcQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(sInstance__Q22UI10SectionMgr->mSaveRequester, licenseId, 4, 0, &ghost);
        license->setLastGhost(time, course);
    }
}

// BehindMainMenu::getRuntimeTypeInfo
const RuntimeTypeInfo* fn_1_D708C() {
    return &typeInfo__Q32UI5Pages14BehindMainMenu;
}

}

extern "C" {
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();

// BehindMainMenu
void* lbl_1_data_6880[] = {
    0, 0,
    (void*)fn_1_D67E8,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_D6850,
    (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_D68BC,
    (void*)fn_1_D6A28,
    (void*)Page_endActivationState,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)fn_1_D6978,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)fn_1_D6AA4,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_D708C,
};
}
