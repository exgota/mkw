// Adapted with reference to Pulsar (https://github.com/MelgMKW/Pulsar, MIT License)
// GameSource/MarioKartWii/Kart/KartBRRESHandle.hpp

#include <rk_types.h>
#include <nw4r/g3d/g3d_resanmchr.hpp>
#include <nw4r/g3d/g3d_resfile.h>

#include <model/Light.hpp>
#include <model/ModelDirector.hpp>
#include <model/ShadowModelDirector.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>

namespace Kart {

class KartModel;

class BRRESHandle {
public:
    nw4r::g3d::ResFile mBrres;      // 0x00
    nw4r::g3d::ResFile mBrres2;     // 0x04
    s32 mUnk08;                     // 0x08
    Light* mLight;                  // 0x0c
    bool mIsTransparent;            // 0x10
    bool mIs4thNonPlayerScreen;     // 0x11
    bool mHas2ndKartModel;          // 0x12
    u8 mPlayerId;                   // 0x13
    bool mIsLocal;                  // 0x14
    u8 _15[3];
};
static_assert(sizeof(BRRESHandle) == 0x18);

} // namespace Kart

extern "C" {

extern void DriverController_createModelDirectors(Kart::KartModel* controller, ModelDirector** driver, ModelDirector** driverLod, Kart::BRRESHandle* handle, bool isTransparent);

// Forward declarations for intra-TU calls
Kart::BRRESHandle* KartBRRESHandle_construct(Kart::BRRESHandle* self, Light* light, bool isTransparent, u8 playerId);
void* KartBRRESHandle_destroy(Kart::BRRESHandle* self, s32 flag);
void fn_1_668E0(Kart::BRRESHandle* self, void** fileData, const char* name);
void fn_1_6695C(Kart::BRRESHandle* self, void** fileData, const char* name);
void KartBRRESHandle_loadKartBRRES(Kart::BRRESHandle* self, u8 playerId);
void KartBRRESHandle_loadDriverBRRES(Kart::BRRESHandle* self, u8 playerIdx, s32 arg2);
bool fn_1_66B78(Kart::BRRESHandle* self, const char* name, ModelDirector* dir, bool useBackup);
bool fn_1_66C34(Kart::BRRESHandle* self, const char* name, ModelDirector* dir);
bool KartBRRESHandle_loadBodyModel(Kart::BRRESHandle* self, ModelDirector* dir, bool* outIs4th);
bool fn_1_66E6C(Kart::BRRESHandle* self, ModelDirector* dir);
bool fn_1_66F24(Kart::BRRESHandle* self);
bool KartBRRESHandle_loadLeftBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadLeftFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadRightBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadRightFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool fn_1_6721C(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadArmModel(Kart::BRRESHandle* self, s32 idx, ModelDirector* dir, bool* outFlag);
void KartBRRESHandle_loadDriverModels(Kart::BRRESHandle* self, ModelDirector** driver, ModelDirector** driverLod, Kart::KartModel* controller);
bool KartBRRESHandle_loadBikeHandleModel(Kart::BRRESHandle* self, ModelDirector* dir, u32 unused);
bool KartBRRESHandle_loadBikeSwingArmModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadBikeFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadBikeBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadBikeSuspensionsModel(Kart::BRRESHandle* self, ModelDirector* dir);
bool fn_1_67910(Kart::BRRESHandle* self, ModelDirector* dir);
bool KartBRRESHandle_loadShadowModel(Kart::BRRESHandle* self, ShadowModelDirector* dir);
void KartBRRESHandle_loadKillerModels(Kart::BRRESHandle* self, ModelDirector* model, ShadowModelDirector* shadow);
void fn_1_67B4C(Kart::BRRESHandle* self, ModelDirector* dir);
bool fn_1_67BF0(Kart::BRRESHandle* self, const char* name, bool useBackup);

static inline bool loadModelImpl(Kart::BRRESHandle* self, const char* name, ModelDirector* dir, bool useBackup) {
    bool ret = false;
    if (ModelDirector::hasModel(name, useBackup ? self->mBrres2 : self->mBrres)) {
        if (self->mIsTransparent && !(dir->mFlags & ModelDirector::FLAG_LOADED)) {
            dir->mDrawPriority = 1;
        }
        dir->load(name, useBackup ? self->mBrres2 : self->mBrres, nullptr);
        if (self->mLight != nullptr) {
            dir->setLight(self->mLight);
        }
        ret = true;
    }
    return ret;
}

static inline bool loadMat1Shp1Impl(Kart::BRRESHandle* self, const char* name, ModelDirector* dir) {
    bool ret = false;
    if (ModelDirector::hasModel(name, self->mBrres)) {
        dir->loadMat1Shp1(name, self->mBrres, nullptr);
        ret = true;
    }
    return ret;
}

// 0x80576b3c (0x118B) | Kart::BRRESHandle::__ct
Kart::BRRESHandle* KartBRRESHandle_construct(Kart::BRRESHandle* self, Light* light, bool isTransparent, u8 playerId) {
    0.0f;
    self->mBrres = nw4r::g3d::ResFile();
    self->mBrres2 = nw4r::g3d::ResFile();
    self->mUnk08 = -1;
    self->mLight = light;
    self->mIsTransparent = isTransparent;
    self->mIs4thNonPlayerScreen = false;
    self->mHas2ndKartModel = false;
    self->mPlayerId = playerId;

    System::RaceConfig* rc = System::RaceConfig::spInstance;
    self->mIsLocal = (rc->mRaceScenario.mPlayers[self->mPlayerId].mPlayerType == System::RaceConfig::Player::TYPE_REAL_LOCAL);

    bool is4P = false;
    rc = System::RaceConfig::spInstance;
    if (rc->mRaceScenario.mHudCount2 == 4 && rc->mRaceScenario.mLocalPlayerCount == 3) {
        is4P = true;
    }

    if (is4P && (s8)rc->getLocalPlayerCount(playerId) == 3) {
        self->mIs4thNonPlayerScreen = true;
    } else {
        rc = System::RaceConfig::spInstance;
        if (rc->mRaceScenario.mHudCount2 >= 2) {
            if ((s8)rc->getLocalPlayerCount(playerId) >= 0) {
                if (!is4P) {
                    self->mHas2ndKartModel = true;
                }
            } else {
                self->mIs4thNonPlayerScreen = true;
            }
        }
    }
    return self;
}

// 0x80576c54 (0x40B) | Kart::BRRESHandle::__dt
void* KartBRRESHandle_destroy(Kart::BRRESHandle* self, s32 flag) {
    if (self != nullptr && flag > 0) {
        ::operator delete(self);
    }
    return self;
}

// 0x80576c94 (0x7CB)
void fn_1_668E0(Kart::BRRESHandle* self, void** fileData, const char* name) {
    self->mBrres = nw4r::g3d::ResFile(*fileData);
    ModelDirector::bind(self->mBrres, name, nullptr, 0);
}

// 0x80576d10 (0x7CB)
void fn_1_6695C(Kart::BRRESHandle* self, void** fileData, const char* name) {
    self->mBrres2 = nw4r::g3d::ResFile(*fileData);
    ModelDirector::bind(self->mBrres2, name, nullptr, 0);
}

// 0x80576d8c (0x104B) | Kart::BRRESHandle::LoadKartBRRES
void KartBRRESHandle_loadKartBRRES(Kart::BRRESHandle* self, u8 playerId) {
    const char* name = "kart_model.brres";
    self->mBrres = nw4r::g3d::ResFile(
        System::ResourceManager::getInstance()->getKartArchiveFile(playerId, name, nullptr));
    ModelDirector::bind(self->mBrres, name, nullptr, 0);
    if (self->mHas2ndKartModel) {
        self->mBrres2 = nw4r::g3d::ResFile(
            System::ResourceManager::getInstance()->getBackupKartArchiveFile(playerId, name, nullptr));
        ModelDirector::bind(self->mBrres2, name, nullptr, 0);
    }
}

// 0x80576e90 (0x9CB) | Kart::BRRESHandle::LoadDriverBRRES
void KartBRRESHandle_loadDriverBRRES(Kart::BRRESHandle* self, u8 playerIdx, s32 arg2) {
    const char* name = "driver_model.brres";
    self->mUnk08 = arg2;
    self->mBrres = nw4r::g3d::ResFile(
        System::ResourceManager::getInstance()->getKartArchiveFile(playerIdx, name, nullptr));
    ModelDirector::bind(self->mBrres, name, nullptr, 0);
}

// 0x80576f2c (0xBCB)
bool fn_1_66B78(Kart::BRRESHandle* self, const char* name, ModelDirector* dir, bool useBackup) {
    return loadModelImpl(self, name, dir, useBackup);
}

// 0x80576fe8 (0x7CB)
bool fn_1_66C34(Kart::BRRESHandle* self, const char* name, ModelDirector* dir) {
    return loadMat1Shp1Impl(self, name, dir);
}

static const char* sBodyAnims[10] = {
    "jump2", "throw", "damage", "sjump", "dash",
    "jump", "good", "bad", "brake", "shake",
};

static inline void linkBodyAnimsImpl(Kart::BRRESHandle* self, ModelDirector* dir) {
    for (u32 i = 0; i < 10; i++) {
        const char* name = sBodyAnims[(u16)i];
        if (self->mBrres.GetResAnmChr(name).IsValid()) {
            dir->linkAnimation((u16)i, self->mBrres, name, ANM_TYPE_CHR, true, nullptr, 9, 0);
        } else {
            dir->linkEmptyAnimation((u16)i);
        }
    }
}

// 0x80577064 (0x1BCB) | Kart::BRRESHandle::LoadBodyModel
bool KartBRRESHandle_loadBodyModel(Kart::BRRESHandle* self, ModelDirector* dir, bool* outIs4th) {
    bool loaded = false;
    if (self->mIs4thNonPlayerScreen) {
        loaded = loadModelImpl(self, "model_lod", dir, false);
        if (loaded) {
            *outIs4th = true;
        }
    }
    if (!loaded) {
        loaded = loadModelImpl(self, "body", dir, false);
        if (loaded) {
            linkBodyAnimsImpl(self, dir);
        }
    }
    return loaded;
}

// 0x80577220 (0xB8B)
bool fn_1_66E6C(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "model_lod", dir, true);
}

// 0x805772d8 (0x18B)
bool fn_1_66F24(Kart::BRRESHandle* self) {
    return ModelDirector::hasModel("model_lod", self->mBrres2);
}

// 0x805772f0 (0xB8B) | Kart::BRRESHandle::LoadLeftBackWheelModel
bool KartBRRESHandle_loadLeftBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_fl", dir, false);
}

// 0x805773a8 (0xB8B) | Kart::BRRESHandle::LoadLeftFrontWheelModel
bool KartBRRESHandle_loadLeftFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_fr", dir, false);
}

// 0x80577460 (0xB8B) | Kart::BRRESHandle::LoadRightBackWheelModel
bool KartBRRESHandle_loadRightBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_rl", dir, false);
}

// 0x80577518 (0xB8B) | Kart::BRRESHandle::LoadRightFrontWheelModel
bool KartBRRESHandle_loadRightFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_rr", dir, false);
}

// 0x805775d0 (0x104B)
bool fn_1_6721C(Kart::BRRESHandle* self, ModelDirector* dir) {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    if (rc->mRaceScenario.mSettings.isOnline() &&
        rc->mRaceScenario.mPlayers[self->mPlayerId].mPlayerType == System::RaceConfig::Player::TYPE_REAL_ONLINE) {
        return false;
    }
    return loadModelImpl(self, "sus_fr", dir, false);
}

// 0x805776d4 (0x1D8B) | Kart::BRRESHandle::LoadArmModel
bool KartBRRESHandle_loadArmModel(Kart::BRRESHandle* self, s32 idx, ModelDirector* dir, bool* outFlag) {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    if (rc->mRaceScenario.mSettings.isOnline() &&
        rc->mRaceScenario.mPlayers[self->mPlayerId].mPlayerType == System::RaceConfig::Player::TYPE_REAL_ONLINE) {
        return false;
    }

    const char* names[4] = { "arm_fl", "arm_fr", "arm_rl", "arm_rr" };
    const char* name = names[idx];
    *outFlag = false;
    if (idx == 0) {
        if (!ModelDirector::hasModel(name, self->mBrres)) {
            *outFlag = true;
            name = names[1];
        }
    } else if (idx == 2) {
        if (!ModelDirector::hasModel(name, self->mBrres)) {
            name = names[0];
            if (!ModelDirector::hasModel(name, self->mBrres)) {
                *outFlag = true;
                name = names[1];
            }
        }
    } else if (idx == 3) {
        if (!ModelDirector::hasModel(name, self->mBrres)) {
            if (!ModelDirector::hasModel(name, self->mBrres)) {
                name = names[1];
            }
        }
    }

    return loadModelImpl(self, name, dir, false);
}

// 0x805778ac (0x70B) | Kart::BRRESHandle::LoadDriverModels
void KartBRRESHandle_loadDriverModels(Kart::BRRESHandle* self, ModelDirector** driver, ModelDirector** driverLod, Kart::KartModel* controller) {
    DriverController_createModelDirectors(controller, driver, driverLod, self, self->mIsTransparent);
    (*driver)->setLight(self->mLight);
    if (*driverLod != nullptr) {
        (*driverLod)->setLight(self->mLight);
    }
}

// 0x8057791c (0xC8B) | Kart::BRRESHandle::LoadBikeHandleModel
bool KartBRRESHandle_loadBikeHandleModel(Kart::BRRESHandle* self, ModelDirector* dir, u32 unused) {
    (void)unused;
    bool ret = false;
    if (!self->mIs4thNonPlayerScreen) {
        ret = loadModelImpl(self, "handle", dir, false);
    }
    return ret;
}

// 0x805779e4 (0xB8B) | Kart::BRRESHandle::LoadBikeSwingArmModel
bool KartBRRESHandle_loadBikeSwingArmModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "swingarm", dir, false);
}

// 0x80577a9c (0xB8B) | Kart::BRRESHandle::LoadBikeFrontWheelModel
bool KartBRRESHandle_loadBikeFrontWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_f", dir, false);
}

// 0x80577b54 (0xB8B) | Kart::BRRESHandle::LoadBikeBackWheelModel
bool KartBRRESHandle_loadBikeBackWheelModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "tire_r", dir, false);
}

// 0x80577c0c (0xB8B) | Kart::BRRESHandle::LoadBikeSuspensionsModel
bool KartBRRESHandle_loadBikeSuspensionsModel(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "f_sus", dir, false);
}

// 0x80577cc4 (0xB8B)
bool fn_1_67910(Kart::BRRESHandle* self, ModelDirector* dir) {
    return loadModelImpl(self, "r_sus", dir, false);
}

// 0x80577d7c (0x84B) | Kart::BRRESHandle::LoadShadowModel
bool KartBRRESHandle_loadShadowModel(Kart::BRRESHandle* self, ShadowModelDirector* dir) {
    return loadMat1Shp1Impl(self, "shadow", dir);
}

// 0x80577e00 (0x100B) | Kart::BRRESHandle::LoadKillerModels
void KartBRRESHandle_loadKillerModels(Kart::BRRESHandle* self, ModelDirector* model, ShadowModelDirector* shadow) {
    (void)self;
    const char* name = "kart_killer.brres";
    nw4r::g3d::ResFile file(
        System::ResourceManager::getInstance()->getFile(0, name, nullptr));
    ModelDirector::bind(file, name, nullptr, 0);
    model->load("kart_killer", file, nullptr);
    model->linkAnimation(0, file, "wait", ANM_TYPE_CHR, false, nullptr, 9, 0);
    shadow->loadMat1Shp1("kart_killer_s", file, nullptr);
}

// 0x80577f00 (0xA4B)
void fn_1_67B4C(Kart::BRRESHandle* self, ModelDirector* dir) {
    u8 playerIdx = 0;
    for (u16 i = 0; i < 10; i++) {
        const char* name = sBodyAnims[i];
        if (self->mBrres.GetResAnmChr(name).IsValid()) {
            dir->linkAnimation(i, self->mBrres, name, ANM_TYPE_CHR, true, nullptr, 9, playerIdx);
        } else {
            dir->linkEmptyAnimation(i);
        }
    }
}

// 0x80577fa4 (0x20B)
bool fn_1_67BF0(Kart::BRRESHandle* self, const char* name, bool useBackup) {
    return ModelDirector::hasModel(name, useBackup ? self->mBrres2 : self->mBrres);
}

} // extern "C"
