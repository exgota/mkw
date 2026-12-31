// Prints a message with the name and the friend code of the Mii of the current license. Names from Pulsar.
#include <string.h>

#include <rk_types.h>
#include <system/Mii.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/text/Text.hpp>

using System::License;
using System::Mii;
using System::SaveDataManager;
using UI::MessageGroup;
using UI::MiiGroup;

struct MiiNameMsgPrinter {
    MessageGroup mMessages; // 0x00
    wchar_t mName[11];      // 0x14
    u64 mFriendCode;        // 0x30
    wchar_t mText[0x400];   // 0x38
};

extern "C" {
int swprintf(wchar_t*, u32, const wchar_t*, ...);
void __ct__Q22UI12MessageGroupFv(MessageGroup*);
void __dt__Q22UI12MessageGroupFv(MessageGroup*, s32);
u64 DWC_CreateFriendKey(const void* userData);
extern wchar_t lbl_1_data_6DB0[7]; // the name shown for a Mii without a name of its own

// MiiNameMsgPrinter::MiiNameMsgPrinter
MiiNameMsgPrinter* MiiNameMsgPrinter_construct(MiiNameMsgPrinter* self) {
    __ct__Q22UI12MessageGroupFv(&self->mMessages);
    return self;
}

// MiiNameMsgPrinter::~MiiNameMsgPrinter
MiiNameMsgPrinter* MiiNameMsgPrinter_destroy(MiiNameMsgPrinter* self, s32 del) {
    if (self != 0) {
        __dt__Q22UI12MessageGroupFv(&self->mMessages, -1);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// MiiNameMsgPrinter::load
void MiiNameMsgPrinter_load(MiiNameMsgPrinter* self) {
    self->mMessages.load("Menu");
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    MiiGroup miis;
    miis.init(1, 0, nullptr);
    miis.loadMii(0, reinterpret_cast<const RFLCreateID*>(&license->miiId()));
    memset(self->mName, 0, sizeof(self->mName));
    if (miis.getMii(0)->mIsGuest) {
        swprintf(self->mName, 10, lbl_1_data_6DB0);
    } else {
        memcpy(self->mName, miis.getMii(0)->mInfo.name, 10 * sizeof(wchar_t));
    }
    self->mFriendCode = DWC_CreateFriendKey(&license->dwcUserData());
}

// MiiNameMsgPrinter::printMessage
void MiiNameMsgPrinter_printMessage(MiiNameMsgPrinter* self, u32 messageId) {
    memset(self->mText, 0, sizeof(self->mText));
    const wchar_t* format = self->mMessages.getMessage(self->mMessages.getSlot(messageId));
    u64 code = self->mFriendCode;
    u64 upper = code / 10000;
    u32 part3 = code % 10000;
    u32 part2 = upper % 10000;
    u32 part1 = upper / 10000 % 10000;
    swprintf(self->mText, 0x3ff, format, self->mName, part1, part2, part3);
}

wchar_t lbl_1_data_6DB0[7] = L"Player";
}
