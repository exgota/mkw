// Class names adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/Leaderboard.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct Page {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    s32 pageId;     // 0x04
    s32 state;      // 0x08
    u8 pad0c[0x10];
    u32 frameCount; // 0x1c
    u8 pad20[0x24];
}; // 0x44

struct ManipulatorManager {
    virtual void v08(); virtual void v0c();
    virtual void init(s32 playerBitfield, bool isMultiplayer); // 0x10
    u8 pad04[0x140];
};

struct Leaderboard;
typedef void (Leaderboard::*LeaderboardFunction)(s32 player);

struct LeaderboardHandler {
    void* vtable;                 // 0x00
    Leaderboard* subject;         // 0x04
    LeaderboardFunction function; // 0x08
}; // 0x14

struct FunctionWords {
    s32 words[3];
};

struct HandlerWords {
    void* vtable;            // 0x00
    void* subject;           // 0x04
    FunctionWords function;  // 0x08
}; // 0x14

struct Leaderboard : Page {
    virtual s32 hasRunningAnimation(); // 0x64
    virtual void fillRows();           // 0x68

    u32 duration;               // 0x44
    HandlerWords handler;       // 0x48
    ManipulatorManager manager; // 0x5c
};

enum SectionId {
    SECTION_68 = 0x68, // online VS race, one player
    SECTION_69 = 0x69, // online VS race, two players
    SECTION_6C = 0x6c, // online battle, one player
    SECTION_6D = 0x6d, // online battle, two players
};

struct License {
    u8 pad0000[0x9018];
    u16 raceRating;   // 0x9018
    u8 pad901a[6];
    u16 battleRating; // 0x9020
    u8 pad9022[0x3c8];
    u8 disconnects;   // 0x93ea
    u8 pad93eb[5];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38

    License* getCurrentLicense() { return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0; }
};

struct Section {
    s32 id; // 0x00
    u8 pad04[0x387];
    u8 isPaused; // 0x38b
};

struct SectionMgr {
    Section* curSection; // 0x00
    u8 pad04[0x8c];
    void* saveManager;   // 0x90
};

extern "C" {
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo typeInfo__Q32UI5Pages11Leaderboard(&typeInfo__Q22UI4Page);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern void* spInstance__Q24Kart17KartObjectManager;
extern void* lbl_1_data_27DFC[];
extern void* lbl_1_data_27E68[];
void __ct__Q22UI4PageFv(void*);
void __ct__Q22UI22PageManipulatorManagerFv(void*);
void updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(void*, s32);
void PageInputManager_setHandler(void*, s32, void*, s32);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void* getObject__Q24Kart17KartObjectManagerFl(void*, s32);
void* kartPhysicsEngine__Q24Kart15KartObjectProxyFv(void*);
void setFlag147__Q24Kart17KartPhysicsEngineFv(void*);
void setFlag148__Q24Kart17KartPhysicsEngineFv(void*);
void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void fn_1_34BCBC(Leaderboard* self);
void __dt__Q32UI5Pages11LeaderboardFv();
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
}

struct FunctionTable {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

static inline SectionId getSectionId() {
    return (SectionId)sInstance__Q22UI10SectionMgr->curSection->id;
}

static inline void updateDisconnects(License* license) {
    s32 value = (s32)license->disconnects - 1;
    if (value < 31) {
        if (value < 0) {
            value = 0;
        } else if (value > 31) {
            value = 31;
        }
        license->disconnects = value;
    }
}

static inline void subtractRating(System::Rating& rating, s32 change) {
    s32 value = rating.getPoints() - change;
    if (value < 1) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    rating.setPoints(value);
}

static inline void updateRaceRating() {
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    System::Rating rating(license->raceRating);
    s8 player = System::RaceConfig::spInstance->getHudPlayerId(0);
    subtractRating(rating, System::RaceConfig::spInstance->updateRating(player));
    license->raceRating = rating.getPoints();
    updateDisconnects(license);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
}

static inline void updateBattleRating() {
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    System::Rating rating(license->battleRating);
    s8 player = System::RaceConfig::spInstance->getHudPlayerId(0);
    subtractRating(rating, System::RaceConfig::spInstance->updateRating(player));
    license->battleRating = rating.getPoints();
    updateDisconnects(license);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
}

extern "C" {

FunctionTable lbl_1_data_27DF0 = {0, -1, (void*)fn_1_34BCBC};

Leaderboard* __ct__Q32UI5Pages11LeaderboardFv(Leaderboard* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_27DFC;
    FunctionWords function = *(const FunctionWords*)&lbl_1_data_27DF0;
    self->handler.vtable = lbl_1_data_27E68;
    self->handler.subject = self;
    self->handler.function = function;
    __ct__Q22UI22PageManipulatorManagerFv(&self->manager);
    self->manager.init(1, System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount >= 2);
    updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(&self->manager, 0);
    PageInputManager_setHandler(&self->manager, 2, &self->handler, 0);
    PageInputManager_setHandler(&self->manager, 0, &self->handler, 0);
    PageInputManager_setHandler(&self->manager, 1, &self->handler, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->manager);
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
        self->duration = 300;
    } else {
        self->duration = 600;
    }
    return self;
}

void LeaderboardPage_onActivate(Leaderboard* self) {
    self->duration = 600;
    self->fillRows();
    for (s32 i = 0; i < (s32)System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
        void* kart = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, i);
        switch (self->pageId) {
        case 0x33:
            setFlag147__Q24Kart17KartPhysicsEngineFv(kartPhysicsEngine__Q24Kart15KartObjectProxyFv(kart));
            break;
        case 0x35:
            switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
            case System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT:
                setFlag148__Q24Kart17KartPhysicsEngineFv(kartPhysicsEngine__Q24Kart15KartObjectProxyFv(kart));
                break;
            case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
                setFlag148__Q24Kart17KartPhysicsEngineFv(kartPhysicsEngine__Q24Kart15KartObjectProxyFv(kart));
                break;
            }
            break;
        }
    }
}

void fn_1_34BCBC(Leaderboard* self) {
    if (self->hasRunningAnimation() == 0) {
        endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
    }
}

void LeaderboardPage_afterControlUpdate(Leaderboard* self) {
    if (sInstance__Q22UI10SectionMgr->curSection->isPaused) {
        self->duration++;
    }
    if (self->state == 4) {
        if (self->hasRunningAnimation() != 0) {
            self->duration++;
        } else if (self->duration == self->frameCount) {
            endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
        }
    }
}

void fn_1_34BDB8() {
    switch (getSectionId()) {
    case SECTION_68:
    case SECTION_69:
        updateRaceRating();
        break;
    case SECTION_6C:
    case SECTION_6D:
        updateBattleRating();
        break;
    }
}

const RuntimeTypeInfo* LeaderboardPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages11Leaderboard;
}

void TriggerPtmf_8085C39C(LeaderboardHandler* self, s32 player) {
    (self->subject->*(self->function))(player);
}

void* lbl_1_data_27DFC[] = {
    0, 0, (void*)__dt__Q32UI5Pages11LeaderboardFv, (void*)getTypeName__Q22UI4PageCFv,
    0, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, 0, (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)LeaderboardPage_GetRuntimeTypeInfo, 0, 0,
};

void* lbl_1_data_27E68[] = {
    0, 0, (void*)TriggerPtmf_8085C39C, 0,
};
}
