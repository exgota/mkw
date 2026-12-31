// System messages: the few texts that are needed before any file is loaded.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef long s32;

namespace UI {
struct MessageGroup {
    void* sections[4];
}; // 0x10

struct BmgHeader {
    u32 magic1;
    u32 magic2;
    u32 fileSize;
    u32 numSections;
    u8 encoding;
    u8 reserved[15];
}; // 0x20

struct BmgInf1Entry {
    u32 offset;
    u32 attributes;
}; // 0x08

struct BmgInf1Section {
    u32 magic;
    u32 size;
    u16 numEntries;
    u16 entrySize;
    u32 reserved;
    BmgInf1Entry entries[4];
    u32 padding[4];
}; // 0x40

struct BmgDat1Section {
    u32 magic;
    u32 size;
    wchar_t text[76];
}; // 0xA0

struct BmgMid1Section {
    u32 magic;
    u32 size;
    u16 numEntries;
    u8 format;
    u8 info;
    u32 reserved;
    u32 ids[4];
}; // 0x20

struct SystemBmgFile {
    BmgHeader header;
    BmgInf1Section inf1;
    BmgDat1Section dat1;
    BmgMid1Section mid1;
    u32 terminator;
}; // 0x124

extern const SystemBmgFile ENGLISH_MESSAGES;
extern const SystemBmgFile FRENCH_MESSAGES;
extern const SystemBmgFile GERMAN_MESSAGES;
extern const SystemBmgFile ITALIAN_MESSAGES;
extern const SystemBmgFile SPANISH_MESSAGES;
} // namespace UI

namespace System {
struct SystemManager {
    static SystemManager* sInstance;

    u8 pad00[0x5c];
    s32 language; // 0x5c
};
} // namespace System

extern "C" {
void __ct__Q22UI12MessageGroupFv(UI::MessageGroup*);
void __dt__Q22UI12MessageGroupFv(UI::MessageGroup*, s32);
void load__Q22UI12MessageGroupFPCv(UI::MessageGroup*, const void* file);
s32 getSlot__Q22UI12MessageGroupCFUl(const UI::MessageGroup*, u32 id);
const wchar_t* getMessage__Q22UI12MessageGroupFl(UI::MessageGroup*, s32 slot);

// SystemMessageGroup constructor
UI::MessageGroup* __ct__Q22UI15SystemBMGHolderFv(UI::MessageGroup* self) {
    __ct__Q22UI12MessageGroupFv(self);
    return self;
}

// SystemMessageGroup destructor
UI::MessageGroup* __dt__Q22UI15SystemBMGHolderFv(UI::MessageGroup* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI12MessageGroupFv(self, -1);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// SystemMessageGroup::load
void init__Q22UI15SystemBMGHolderFv(UI::MessageGroup* self) {
    switch (System::SystemManager::sInstance->language) {
    case 3:
        load__Q22UI12MessageGroupFPCv(self, &UI::FRENCH_MESSAGES);
        break;
    case 2:
        load__Q22UI12MessageGroupFPCv(self, &UI::GERMAN_MESSAGES);
        break;
    case 5:
        load__Q22UI12MessageGroupFPCv(self, &UI::ITALIAN_MESSAGES);
        break;
    case 4:
        load__Q22UI12MessageGroupFPCv(self, &UI::SPANISH_MESSAGES);
        break;
    default:
        load__Q22UI12MessageGroupFPCv(self, &UI::ENGLISH_MESSAGES);
        break;
    }
}

// SystemMessageGroup::getMessage
const wchar_t* getMessage__Q22UI15SystemBMGHolderFUl(UI::MessageGroup* self, u32 id) {
    return getMessage__Q22UI12MessageGroupFl(self, getSlot__Q22UI12MessageGroupCFUl(self, id));
}
}

namespace UI {
#define DEFINE_SYSTEM_BMG(name, off3, textLiteral) \
    extern const SystemBmgFile name = { \
        { 0x4D455347, 0x626D6731, 0x120, 3, 2, { 0 } }, \
        { 0x494E4631, 0x40, 4, 8, 0, { { 0x02, 0 }, { 0x20, 0 }, { 0x3E, 0 }, { off3, 0 } }, { 0 } }, \
        { 0x44415431, 0xA0, textLiteral }, \
        { 0x4D494431, 0x20, 4, 0x10, 0, 0, { 99991, 99992, 99993, 99994 } }, \
        0 \
    }

DEFINE_SYSTEM_BMG(
    ENGLISH_MESSAGES, 0x66,
    L"\0Mario Kart Wii\0Mario Kart Wii\0Race for 1st place!\0Mario Kart Channel"
);

DEFINE_SYSTEM_BMG(
    FRENCH_MESSAGES, 0x68,
    L"\0Mario Kart Wii\0Mario Kart Wii\0A fond les manettes!\0Cha\x00EEne Mario Kart"
);

DEFINE_SYSTEM_BMG(
    GERMAN_MESSAGES, 0x64,
    L"\0Mario Kart Wii\0Mario Kart Wii\0Rennspa\x00DF f\x00FCr alle!\0Mario Kart-Kanal"
);

DEFINE_SYSTEM_BMG(
    ITALIAN_MESSAGES, 0x58,
    L"\0Mario Kart Wii\0Mario Kart Wii\0A tutto gas!\0Canale Mario Kart"
);

DEFINE_SYSTEM_BMG(
    SPANISH_MESSAGES, 0x64,
    L"\0Mario Kart Wii\0Mario Kart Wii\0\x00A1Ponte al volante!\0Canal Mario Kart"
);

#undef DEFINE_SYSTEM_BMG
} // namespace UI
