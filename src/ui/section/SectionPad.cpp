// SectionPad: keeps track of the controller that each player uses, and notices when one is missing.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <host_system/RKSystem.hpp>
#include <system/KPadDirector.hpp>
#include <ui/section/SectionMgr.hpp>

using System::KPad;
using System::KPadController;
using System::KPadDirector;
using System::KPadPlayer;
using System::eControlSource;

// The kind of controller, as the low byte of a controller number. The other bits hold where it is plugged in.
enum {
    KIND_WHEEL = 0x11,
    KIND_NUNCHUK = 0x12,
    KIND_CLASSIC = 0x13,
    KIND_GAMECUBE = 0x24,
};

extern "C" {
extern void* lbl_1_data_8870[];
KPad* SectionPad_getControllerHolderByIdx(s32 player);
s32 SectionPad_calculateID(const KPad* pad) __attribute__((never_inline));
s32 SectionPad_hasControllerChanged(s32 id, s32 id2);
void requestPad__Q22UI10SectionPadFUc(UI::SectionPad* self, s32 player);
void SectionPad_resetPad(UI::SectionPad* self, s32 player) __attribute__((never_inline));
}

static inline bool isPadReady(const UI::SectionPad* self, u32 player) {
    return self->padInfos[player].mStatus == UI::PadInfo::STATUS_CONNECTED &&
           self->padInfos[player].mControllerID != 0;
}

static inline void resetStatus(UI::SectionPad* self) {
    for (s32 i = 0; i < 5; i++) {
        self->padInfos[i].mStatus = UI::PadInfo::STATUS_CONNECTED;
    }
}

static inline bool isFading() {
    return System::RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() != 1;
}

static inline bool initController(s32 player) {
    bool isConnected = false;
    if (!isFading()) {
        switch (player) {
        case 0:
            isConnected = KPadDirector::spInstance->initPlayerController(0, false);
            break;
        case 1:
            isConnected = KPadDirector::spInstance->initPlayerController(1, false);
            break;
        case 2:
            isConnected = KPadDirector::spInstance->initPlayerController(2, false);
            break;
        case 3:
            isConnected = KPadDirector::spInstance->initPlayerController(3, false);
            break;
        case 4:
            isConnected = KPadDirector::spInstance->initMasterController();
            break;
        }
    }
    return isConnected;
}

static inline void resetController(s32 player) {
    switch (player) {
    case 0:
        KPadDirector::spInstance->resetPlayerController(0);
        break;
    case 1:
        KPadDirector::spInstance->resetPlayerController(1);
        break;
    case 2:
        KPadDirector::spInstance->resetPlayerController(2);
        break;
    case 3:
        KPadDirector::spInstance->resetPlayerController(3);
        break;
    case 4:
        KPadDirector::spInstance->resetMasterController();
        break;
    }
}

static inline bool isPressed(const KPad* pad, u16 buttons) {
    return pad->mUIInputState.mButtons & buttons & ~pad->mPrevUIPInputState.mButtons;
}

static inline s32 getWiiKind(eControlSource source) {
    s32 kind = 0;
    switch (source) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    }
    return kind;
}

static inline s32 getWiiSource(s32 slotId) {
    s32 source = -1;
    switch (slotId) {
    case 0x110:
        source = KPadDirector::spInstance->mWiiControllers[0].getControlSource();
        break;
    case 0x210:
        source = KPadDirector::spInstance->mWiiControllers[1].getControlSource();
        break;
    case 0x310:
        source = KPadDirector::spInstance->mWiiControllers[2].getControlSource();
        break;
    case 0x410:
        source = KPadDirector::spInstance->mWiiControllers[3].getControlSource();
        break;
    }
    return source;
}

static inline s32 getGCSource(s32 slotId) {
    s32 source = -1;
    switch (slotId) {
    case 0x120:
        source = KPadDirector::spInstance->mGCControllers[0].getControlSource();
        break;
    case 0x220:
        source = KPadDirector::spInstance->mGCControllers[1].getControlSource();
        break;
    case 0x320:
        source = KPadDirector::spInstance->mGCControllers[2].getControlSource();
        break;
    case 0x420:
        source = KPadDirector::spInstance->mGCControllers[3].getControlSource();
        break;
    }
    return source;
}

static inline s32 getKind(KPadController* controller) {
    s32 kind = 0;
    switch (controller->getControlSource()) {
    case 0:
        kind = KIND_WHEEL;
        break;
    case 1:
        kind = KIND_NUNCHUK;
        break;
    case 2:
        kind = KIND_CLASSIC;
        break;
    case 3:
        kind = KIND_GAMECUBE;
        break;
    }
    return kind;
}

static inline s32 getSlotId(const KPad* pad, KPadController* controller) {
    s32 slotId = 0;
    switch (controller->getControlSource()) {
    case 0:
    case 1:
    case 2: {
        s32 slot = pad->getChan();
        if (slot >= 0) {
            slotId = (slot + 1) << 8;
        }
        break;
    }
    case 3:
        if (pad->mController2->mIsConnected) {
            s32 slot = pad->getChan();
            if (slot >= 0) {
                slotId = (slot + 1) << 8;
            }
        }
        break;
    }
    return slotId;
}

static inline s32 getId(const KPad* pad) {
    KPadController* controller = pad->mController2;
    s32 kind = getKind(controller);
    s32 slotId = getSlotId(pad, controller);
    return slotId | kind;
}

extern "C" {
// SectionPad::SectionPad
UI::SectionPad* __ct__Q22UI10SectionPadFv(UI::SectionPad* self) {
    *(void**)self = lbl_1_data_8870;
    return self;
}

// SectionPad::~SectionPad
UI::SectionPad* __dt__Q22UI10SectionPadFv(UI::SectionPad* self, int del) {
    if (self != 0) {
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}
}

namespace UI {

void SectionPad::init() {
    unk_0x54 = true;
    mLocalPlayerBitfield = 0;
    for (s32 i = 0; i < 5; i++) {
        padInfos[i].mControllerID = 0;
        padInfos[i].mControllerIDActive = 0;
        padInfos[i].mStatus = PadInfo::STATUS_CONNECTED;
        padInfos[i].mControllerHolder = 0;
    }
}

void SectionPad::update() {
    Page* page = SectionMgr::sInstance->mCurSection->getTopLayerPage();
    if (page != 0) {
        if (page->mCurrentState == STATE_ACTIVE) {
            mLocalPlayerBitfield = page->mManipulatorManager->mLocalPlayerBitfield;
        } else {
            mLocalPlayerBitfield = 0;
        }
    } else {
        mLocalPlayerBitfield = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        PadInfo& info = padInfos[i];
        switch (info.mStatus) {
        case PadInfo::STATUS_CONNECTED:
            info.mControllerHolder = static_cast<KPadPlayer*>(SectionPad_getControllerHolderByIdx(i));
            info.mControllerIDActive = SectionPad_calculateID(info.mControllerHolder);
            break;
        case PadInfo::STATUS_WAITING_FOR_INPUT:
            if (initController(i)) {
                info.mControllerHolder = static_cast<KPadPlayer*>(SectionPad_getControllerHolderByIdx(i));
                if ((info.mControllerIDActive = SectionPad_calculateID(info.mControllerHolder)) != 0) {
                    info.mControllerID = info.mControllerIDActive;
                    info.mStatus = PadInfo::STATUS_CONNECTED;
                }
            }
            break;
        case PadInfo::STATUS_DISCONNECTED:
            info.mControllerHolder = static_cast<KPadPlayer*>(SectionPad_getControllerHolderByIdx(i));
            info.mControllerIDActive = SectionPad_calculateID(info.mControllerHolder);
            if (SectionPad_hasControllerChanged(info.mControllerIDActive, info.mControllerID) &&
                isPressed(info.mControllerHolder, 1)) {
                info.mControllerID = info.mControllerIDActive;
                info.mStatus = PadInfo::STATUS_CONNECTED;
            }
            break;
        case PadInfo::STATUS_UNKNOWN_3:
            info.mControllerHolder = static_cast<KPadPlayer*>(SectionPad_getControllerHolderByIdx(i));
            info.mControllerIDActive = SectionPad_calculateID(info.mControllerHolder);
            if ((s32)info.mControllerIDActive == (s32)info.mControllerID && isPressed(info.mControllerHolder, 1)) {
                info.mStatus = PadInfo::STATUS_CONNECTED;
            }
            break;
        }
    }
}

void SectionPad::resetPadsStatusAndSet0x54(bool value) {
    unk_0x54 = value;
    resetStatus(this);
}

u32 SectionPad::getCurrentID(u32 hudSlotId) const {
    if ((s32)hudSlotId == -1) {
        return 0;
    }
    return padInfos[hudSlotId].mControllerID;
}

u32 SectionPad::getNewID(u32 hudSlotId) const {
    if ((s32)hudSlotId == -1) {
        return 0;
    }
    return padInfos[hudSlotId].mControllerIDActive;
}

KPadPlayer* SectionPad::getControllerHolder(u32 hudSlotId) const {
    if (padInfos[hudSlotId].mStatus == PadInfo::STATUS_CONNECTED &&
        (s32)padInfos[hudSlotId].mControllerID == (s32)padInfos[hudSlotId].mControllerIDActive) {
        return padInfos[hudSlotId].mControllerHolder;
    }
    return 0;
}

bool SectionPad::hasAController(u32 hudSlotId) const {
    return isPadReady(this, hudSlotId) &&
           (s32)padInfos[hudSlotId].mControllerID == (s32)padInfos[hudSlotId].mControllerIDActive;
}

} // namespace UI

extern "C" {
// SectionPad::setDriftType
void SectionPad_setDriftType(const UI::SectionPad* self, u32 player, u16 isAuto) {
    KPadDirector::spInstance->mPlayers[(u8)player].setDriftIsAuto(isAuto);
}

// SectionPad::isDriftAuto
bool SectionPad_isDriftAuto(const UI::SectionPad* self, u32 player) {
    return KPadDirector::spInstance->mPlayers[(u8)player].getDriftIsAuto();
}

// SectionPad::restoreController
void fn_1_10B0BC(const UI::SectionPad* self, u32 player) {
    KPadDirector::spInstance->restorePlayerController(player);
}

// SectionPad::setID
void SectionPad_setID(UI::SectionPad* self, s32 player, s32 id) {
    self->padInfos[player].mControllerID = id;
    self->padInfos[player].mStatus = UI::PadInfo::STATUS_CONNECTED;
}
}

namespace UI {

void SectionPad::assignConnectedPad() {
    for (u32 i = 0; i < 4; i++) {
        eControlSource source = KPadDirector::spInstance->mWiiControllers[(u8)i].getControlSource();
        s32 slotId;
        switch ((u8)i) {
        case 0:
            slotId = 0x110;
            break;
        case 1:
            slotId = 0x210;
            break;
        case 2:
            slotId = 0x310;
            break;
        case 3:
            slotId = 0x410;
            break;
        }
        s32 kind = getWiiKind(source);
        if (kind != 0) {
            padInfos[0].mControllerID = kind | slotId;
            break;
        }
    }
}

void SectionPad::applyPads() {
    for (s32 i = 0; i < 5; i++) {
        s32 id = padInfos[i].mControllerID;
        bool isValid = true;
        s32 source = 0;
        s32 slot = 0;
        switch (id & 0xff0) {
        case 0x110:
        case 0x120:
            slot = 0;
            break;
        case 0x210:
        case 0x220:
            slot = 1;
            break;
        case 0x310:
        case 0x320:
            slot = 2;
            break;
        case 0x410:
        case 0x420:
            slot = 3;
            break;
        default:
            isValid = false;
            break;
        }
        switch (id & 0xff) {
        case KIND_WHEEL:
            source = 0;
            break;
        case KIND_NUNCHUK:
            source = 1;
            break;
        case KIND_CLASSIC:
            source = 2;
            break;
        case KIND_GAMECUBE:
            source = 3;
            break;
        default:
            isValid = false;
            break;
        }
        if (isValid) {
            KPadDirector::spInstance->setPlayerController(i, (eControlSource)source, slot);
        }
    }
}

} // namespace UI

extern "C" {
// SectionPad::requestPad
void requestPad__Q22UI10SectionPadFUc(UI::SectionPad* self, s32 player) {
    resetController(player);
    self->padInfos[player].mControllerIDActive = 0;
    self->padInfos[player].mStatus = UI::PadInfo::STATUS_WAITING_FOR_INPUT;
    self->padInfos[player].mControllerHolder = 0;
}

// SectionPad::resetPad
void SectionPad_resetPad(UI::SectionPad* self, s32 player) {
    resetController(player);
    self->padInfos[player].mControllerID = 0;
    self->padInfos[player].mControllerIDActive = 0;
    self->padInfos[player].mStatus = UI::PadInfo::STATUS_CONNECTED;
    self->padInfos[player].mControllerHolder = 0;
}

// SectionPad::setPadDisconnected
void SectionPad_setPadDisconnected(UI::SectionPad* self, s32 player) {
    self->padInfos[player].mStatus = UI::PadInfo::STATUS_DISCONNECTED;
}

// SectionPad::disconnectPad
void SectionPad_disconnectPad(UI::SectionPad* self, s32 player) {
    if (self->padInfos[player].mControllerID == 0) {
        requestPad__Q22UI10SectionPadFUc(self, player);
    } else {
        self->padInfos[player].mStatus = UI::PadInfo::STATUS_UNKNOWN_3;
    }
}

// SectionPad::resetPadsStatus
void SectionPad_resetPadsStatus(UI::SectionPad* self) {
    resetStatus(self);
}

// SectionPad::getFirstDeactivatedPad
s32 SectionPad_getFirstDeactivatedPad(const UI::SectionPad* self) {
    for (s32 i = 0; i < 5; i++) {
        s32 mask = 1 << i;
        mask = self->mLocalPlayerBitfield & mask;
        if (mask && !self->hasAController(i)) {
            return i;
        }
    }
    return -1;
}

// SectionPad::isSameSlot
s32 SectionPad_hasControllerChanged(s32 id, s32 id2) {
    if (id == 0) {
        return false;
    }
    if (id2 == 0) {
        return false;
    }
    return (id & 0xff0) == (id2 & 0xff0);
}

// SectionPad::isSlotUsed
bool fn_1_10B6CC(const UI::SectionPad* self, s32 slotId) {
    switch (slotId) {
    case 0x110:
    case 0x210:
    case 0x310:
    case 0x410:
        return (u32)getWiiSource(slotId) <= 2;
    case 0x120:
    case 0x220:
    case 0x320:
    case 0x420:
        return getGCSource(slotId) == 3;
    }
    return false;
}

// SectionPad::has4WiimotePads
bool SectionPad_has4WiimotePads() {
    for (u32 i = 0; i < 4; i++) {
        if ((u32)KPadDirector::spInstance->mWiiControllers[(u8)i].getControlSource() > 2) {
            return false;
        }
    }
    return true;
}
}

namespace UI {

void SectionPad::resetAllPads() {
    for (s32 i = 0; i < 5; i++) {
        SectionPad_resetPad(this, i);
    }
}

void SectionPad::enablePointer(bool isEnabled) {
    for (u32 i = 0; i < 4; i++) {
        KPadController* controller = &KPadDirector::spInstance->mWiiControllers[(u8)i];
        bool isPointerOn = isEnabled;
        if ((u32)controller->getControlSource() > 1) {
            isPointerOn = false;
        }
        if (isPointerOn != controller->isDpdEnabled()) {
            controller->setDpdEnabled(isPointerOn);
        }
    }
}

} // namespace UI

extern "C" {
// SectionPad::getControllerHolderByIdx
KPad* SectionPad_getControllerHolderByIdx(s32 player) {
    switch (player) {
    case 0:
        return &KPadDirector::spInstance->mPlayers[0];
    case 1:
        return &KPadDirector::spInstance->mPlayers[1];
    case 2:
        return &KPadDirector::spInstance->mPlayers[2];
    case 3:
        return &KPadDirector::spInstance->mPlayers[3];
    case 4:
        return &KPadDirector::spInstance->mMaster;
    }
    return 0;
}

// SectionPad::calculateID
s32 SectionPad_calculateID(const KPad* pad) {
    if (pad == 0) {
        return 0;
    }
    s32 id = getId(pad);
    switch (id & 0xff) {
    case KIND_WHEEL:
    case KIND_NUNCHUK:
    case KIND_CLASSIC:
    case KIND_GAMECUBE:
        return id;
    }
    return 0;
}
}

namespace UI {

ControllerType SectionPad::getType(u32 id) {
    switch ((s32)(id & 0xf)) {
    case 1:
        return (ControllerType)0;
    case 2:
        return (ControllerType)1;
    case 3:
        return (ControllerType)2;
    case 4:
        return (ControllerType)3;
    }
    return (ControllerType)-1;
}

} // namespace UI

extern "C" {
// SectionPad
void* lbl_1_data_8870[] = {
    0, 0,
    (void*)__dt__Q22UI10SectionPadFv,
};
}
