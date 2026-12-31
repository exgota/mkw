#include <system/RaceConfig.hpp>

struct PObj {
    void f1(u32);
    void f2(u32, u32);
};

struct PH1 {
    u32 p0;
    PObj* subj;
    void (PObj::*pmf)(u32);
};

struct PH2 {
    u32 p0;
    PObj* subj;
    void (PObj::*pmf)(u32, u32);
};

extern "C" {
extern u8 sInstance__Q22UI10SectionMgr[];
extern u8 lbl_1_bss_6FA8[];
}

extern "C" {

// 0x8085bc10 (0xA8B) | Pages::RaceMenu::IsFinalRace
s32 isFinalRace__Q32UI5Pages8RaceMenuFv() {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    switch (rc->mRaceScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
        return rc->mRaceScenario.mSettings.mRaceNumber == 3;
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE: {
        u32 p = *(u32*)sInstance__Q22UI10SectionMgr;
        u8* q = *(u8**)(p + 0x98);
        return *(u32*)(q + 0x60) == *(u32*)(q + 0x64);
    }
    case System::RaceConfig::Settings::GAMEMODE_BATTLE: {
        u32 p = *(u32*)sInstance__Q22UI10SectionMgr;
        u8* q = *(u8**)(p + 0x98);
        s32* wins = (s32*)(q + 0x68);
        for (s32 i = 0; i < 2; i++) {
            if (*(s32*)(q + 0x64) <= wins[i]) return 1;
        }
        return 0;
    }
    default:
        return 0;
    }
}

// 0x8085bcb8 (0x54B)
u32 fn_1_34B904() {
    s32 state = *(s32*)(*(u32*)(*(u32*)sInstance__Q22UI10SectionMgr));
    switch (state) {
    case 0x1F:
    case 0x2F:
        return 0x1F;
    case 0x1E:
    case 0x2E:
        return 0x1E;
    case 0x30:
        return 0x30;
    default:
        return state;
    }
}

// 0x8085bd0c (0x4CB)
s32 fn_1_34B958() {
    s32 state = *(s32*)(*(u32*)(*(u32*)sInstance__Q22UI10SectionMgr));
    switch (state) {
    case 0x1F:
    case 0x2F:
        return 0x2F;
    case 0x1E:
    case 0x2E:
        return 0x2E;
    default:
        return -1;
    }
}

// 0x8085bd58 (0xCB) | Pages::RaceMenu::GetRuntimeTypeInfo
u32 RaceMenu_GetRuntimeTypeInfo() {
    return (u32)lbl_1_bss_6FA8;
}

// 0x8085bd64 (0x30B) | TriggerPtmf
void TriggerPtmf_8085BD64(PH2* h, u32 a, u32 b) {
    (h->subj->*(h->pmf))(a, b);
}

// 0x8085bd94 (0x30B) | TriggerPtmf
void TriggerPtmf_8085BD94(PH1* h, u32 a) {
    (h->subj->*(h->pmf))(a);
}

}
