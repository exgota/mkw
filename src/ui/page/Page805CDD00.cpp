#pragma legacy_struct_alignment off
#include <rk_types.h>
#include <nw4r/ut/utColor.hpp>
#include <rvl/gx/gx.h>
#include <ui/External.hpp>
#include <ui/Lyt.hpp>

namespace UI {
class MessageGroup {
public:
    void* mBmg;
    s32 getSlot(u32 bmgId) const;
    const wchar_t* getMessage(s32 slot);
    const u8* getAttributes(s32 slot);
};

namespace Text {
struct Info {
    u32 mIntToPass[9];      // 0x00
    u32 mBmgToPass[9];      // 0x24
    void* mMiis[9];         // 0x48
    u8 mLicenseId[9];       // 0x6C
    u8 pad75[3];
    s32 mPlayerId[9];       // 0x78
    wchar_t* mStrings[9];   // 0x9C
    bool mUseColoredBorder; // 0xC0
    u8 padC1[3];
};

enum FontIndex {
    FONT_RODAN = 0,
    FONT_KANJI,
    FONT_EXTENSION,
    FONT_INDICATOR,
    FONT_NUMBER_RED,
    FONT_NUMBER_BLUE
};

struct Texture {
    GXTexObj* mTexture; // 0x00
    u16 mTexLeft;       // 0x04
    u16 mTexRight;      // 0x06
    u16 mTexTop;        // 0x08
    u16 mTexBottom;     // 0x0A
}; // 0x0C

struct GlyphParams {
    s16 mTop;        // 0x00
    s16 mBottom;     // 0x02
    s16 mLeft;       // 0x04
    s16 mRight;      // 0x06
    u16 mImageType;  // 0x08
    u16 mColorIdx;   // 0x0A
    Texture mTexture;// 0x0C
}; // 0x18

struct GlyphUnicodeExternal {
    struct Code {
        u16 mUnicode;
        u16 mDuration;
    };

    s16 mTop;           // 0x00
    s16 mBottom;        // 0x02
    s16 mLeft;          // 0x04
    s16 mRight;         // 0x06
    u16 mImageType;     // 0x08
    u16 mColorIdx;      // 0x0A
    Texture mGlyphs[4]; // 0x0C..0x3B
    u16 mDurations[4];  // 0x3C..0x43
}; // 0x44

struct GameFont : public nw4r::ut::ResFont {
    GXTexObj* mFontTexObjs; // 0x1C
    u32 mImageType;         // 0x20
};

struct FontMgr {
    GameFont* mFonts[6];
};

struct GlyphDrawer {
    nw4r::lyt::TextBox* mPane; // 0x00
    s32 mImageType;            // 0x04
    s32 mColorIdx;             // 0x08
    GXTexObj* mCurTex;         // 0x0C
};

struct PaneHandler {
    nw4r::lyt::TextBox* mPane;                // 0x00
    GlyphParams* mGlyphArray;                 // 0x04
    u32 mStringBufferLength;                  // 0x08
    GlyphUnicodeExternal* mExtraUnicodeGlyphs;// 0x0C
    u32 mExtraUnicodeCharCount;               // 0x10
    s32 mCurGlyphCount;                       // 0x14
    s32 mCurExternalUnicodeGlyphCount;        // 0x18

    void setMessage(const MessageGroup& curFileBmgs, const MessageGroup& commonBmgs, u32 bmgId, const Info* text);
    void resetMessage();
    void draw(const nw4r::lyt::DrawInfo& info);
};

struct MessageParams {
    s32 mStartGlyph;    // 0x00
    s32 mGlyphCount;    // 0x04
    f32 mTopPos;        // 0x08
    f32 mTotalMsgSpace; // 0x0C
    f32 mScale;         // 0x10
    f32 mMaxTopPos;     // 0x14
    f32 mMaxBottomPos;  // 0x18
}; // 0x1C

struct GlobalHandler {
    struct FontParams {
        GameFont* mFont;
        f32 mFontWidthRatio;
        f32 mFontHeightRatio;
        f32 mFontTopMostPos;
        f32 mFontBottomMostPos;
        inline void set(GameFont* font, nw4r::lyt::TextBox* pane) {
            mFont = font;
            mFontWidthRatio = pane->mFontSize.width / (f32)font->GetWidth();
            mFontHeightRatio = pane->mFontSize.height / (f32)font->GetHeight();
            mFontTopMostPos = mFontHeightRatio * (f32)font->GetAscent();
            mFontBottomMostPos = mFontHeightRatio * (f32)font->GetDescent();
        }
    };

    struct CharEntry {
        f32 mX;            // 0x00
        f32 mWidth;        // 0x04
        f32 mScale;        // 0x08
        u16 mCode;         // 0x0C
        GlyphParams* mGlyph;// 0x10
        FontParams mFont;  // 0x14
    }; // 0x28

    PaneHandler* mCurHandler;           // 0x00
    u32 mSetUpGlyphCount;               // 0x04
    u32 mExternalUnicodeGlyphCount;     // 0x08
    FontParams mMainFont;               // 0x0C
    FontParams mExtensionFont;          // 0x20
    FontParams mIndicatorFont;          // 0x34
    f32 mLineSpace;                     // 0x48
    f32 mCharSpace;                     // 0x4C
    f32 mScale;                         // 0x50
    f32 mTotalMsgSpace;                 // 0x54
    f32 mTotalMsgHeight;                // 0x58
    u32 mColor;                         // 0x5C
    CharEntry mChars[512];              // 0x60..0x5060
    MessageParams mMessageParams[16];   // 0x5060..0x5220
    int mGlyphCount2;                   // 0x5220
    int mGlyphCount3;                   // 0x5224
    int mUsedMessageParams;             // 0x5228
    u8 mIsSetUp;                        // 0x522C

    inline bool isSetUp() const { return mIsSetUp != 0; }
    inline void setFont(FontIndex fontIdx);
    inline void setScale(u16 scale) {
        if (mIsSetUp != 0) {
            mScale = 0.01f * (f32)scale;
        }
    }
    inline void setColor(u16 color) {
        if (mIsSetUp != 0) {
            mColor = color;
        }
    }
    inline void startLine() {
        if (mIsSetUp == 0) {
            return;
        }
        mGlyphCount3 = 0;
        mTotalMsgSpace = 0.0f;
        MessageParams& mp = mMessageParams[mUsedMessageParams];
        mp.mStartGlyph = mGlyphCount2;
        mp.mScale = 0.0f;
        mp.mMaxTopPos = 0.0f;
        mp.mMaxBottomPos = 0.0f;
    }
    inline void newLine();
    inline GlyphParams* allocGlyph() {
        PaneHandler* h = mCurHandler;
        if (mSetUpGlyphCount < h->mStringBufferLength) {
            mSetUpGlyphCount++;
            return &h->mGlyphArray[mSetUpGlyphCount - 1];
        }
        return 0;
    }
    inline GlyphUnicodeExternal* allocUnicodeGlyph() {
        PaneHandler* h = mCurHandler;
        if (mExternalUnicodeGlyphCount < h->mExtraUnicodeCharCount) {
            mExternalUnicodeGlyphCount++;
            return &h->mExtraUnicodeGlyphs[mExternalUnicodeGlyphCount - 1];
        }
        return 0;
    }
};
} // namespace Text

struct MiiGroup {
    void loadMii(s32 idx, const void* createId);
    Mii* getMii(s32 idx);
};

struct ManipulatorManager {
    virtual ~ManipulatorManager();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual bool checkPlayerPointer(u32 playerId) { return false; } // +0x34
};

struct Page {
    u8 pad00[0x38];
    ManipulatorManager* mManipulatorManager; // 0x38
};

struct Section {
    Page* getTopLayerPage() const;
};

struct SectionPad {
    s32 getCurrentID(u32 playerId) const;
};

struct SectionMgr {
    Section* mCurSection; // 0x00
    u8 pad04[0x30];
    SectionPad mPad;      // 0x34
    static SectionMgr* sInstance;
};
} // namespace UI

namespace System {
struct SystemManager {
    u8 pad00[0x5C];
    u32 mLanguage;
    static SystemManager* sInstance;
};
} // namespace System

struct License {
    u32 magic;
    u8 pad04[0x12];
    u8 miiId[8];
    u8 pad1e[0x93f0 - 0x1e];
};
struct RawLicense {
    u32 magic;
    u8 pad04[0x8cc0 - 4];
};
struct RawSave {
    u8 pad00[8];
    RawLicense licenses[4];
};
struct SaveDataManager {
    u8 pad00[0x14];
    RawSave* raw;
    u8 pad18[0x1e];
    s16 curLicenseId;
    License licenses[4];
    inline bool isLicenseValid(u8 id) const { return raw->licenses[id].magic == 0x524B5044; }
    inline License* getLicensePtr(u8 id) { return &licenses[id]; }
};

struct TevColor {
    union {
        GXColor color;
        u32 rgba;
    };
    TevColor(const nw4r::ut::Color& other) { color = other.mChannels; }
    TevColor(const GXColor& other) { color = other; }
    TevColor(u32 value) { rgba = value; }
};

extern "C" {
extern UI::Text::GlobalHandler* lbl_1_bss_4500;
extern u32* sSectionDuration__Q32UI4Text3Mgr;
extern UI::MiiGroup* lbl_1_bss_4508;
extern signed char lbl_1_bss_450C;
GXColor lbl_1_bss_4510;
extern UI::Text::FontMgr* lbl_1_bss_4518;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;

void GlobalHandler_setPaneHandler(UI::Text::GlobalHandler*, UI::Text::PaneHandler*);
void GlobalHandler_calc(UI::Text::GlobalHandler*);
void GlobalHandler_calcMessageParams(UI::Text::GlobalHandler*);
void GlobalHandler_setCharacter(UI::Text::GlobalHandler*, u16);
void GlobalHandler_setExternalUnicodeChar(UI::Text::GlobalHandler*, u16*, u32);
void Font_getTextureByCode(const UI::Text::GameFont*, UI::Text::Texture*, u32);
void GlyphUnicodeExternal_setCharacter(UI::Text::GlyphUnicodeExternal*, const u16*, int, const UI::Text::GameFont*, u32);
void GlyphDrawer_init(UI::Text::GlyphDrawer*);
void GlyphDrawer_draw(UI::Text::GlyphDrawer*, const UI::Text::GlyphParams*);
void GlyphDrawer_drawExternalUnicode(UI::Text::GlyphDrawer*, const UI::Text::GlyphUnicodeExternal*);
void GlyphDrawer_setupGXColors(UI::Text::GlyphDrawer*, s32, s32);
int swprintf(wchar_t* buf, u32 maxLen, const wchar_t* fmt, ...);
void loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(UI::MiiGroup*, s32, const void*);
UI::Mii* getMii__Q22UI8MiiGroupFl(UI::MiiGroup*, s32);
int PaneHandler_getBMGInfo(const UI::MessageGroup& primary, const UI::MessageGroup& secondary,
    u32 bmgId, const wchar_t** msgOut, UI::Text::FontIndex* attrOut);
nw4r::ut::Color convertColorS10ToUT__Q22UI11PaneManagerFRQ34nw4r2ut5ColorRC10GXColorS10(GXColorS10);

void GXInvalidateVtxCache();
void GXClearVtxDesc();
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXLoadPosMtxImm(const void*, s32);
void GXSetCurrentMtx(s32);
void GXSetCullMode(s32);
void GXSetNumTexGens(s32);
void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
void GXSetTevSwapMode(s32, s32, s32);
void GXSetTevColor(s32, TevColor);
void GXSetTevDirect(s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
void GXSetNumTevStages(s32);
void GXSetFog(s32, f32, f32, f32, f32, GXColor);
void GXSetZTexture(s32, s32, s32);
void GXSetNumChans(s32);
void GXSetNumIndStages(s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXLoadTexObj(GXTexObj*, s32);
void GXBegin(s32, s32, u16);
}

static const wchar_t* sIntFormats[16] = {
    L"%d", L"%01d", L"%02d", L"%03d",
    L"%04d", L"%05d", L"%06d", L"%07d",
    L"%08d", L"%09d", L"%010d", L"%011d",
    L"%012d", L"%013d", L"%014d", L"%015d",
};

static const wchar_t* sSignedIntFormats[16] = {
    L"%+d", L"%+01d", L"%+02d", L"%+03d",
    L"%+04d", L"%+05d", L"%+06d", L"%+07d",
    L"%+08d", L"%+09d", L"%+010d", L"%+011d",
    L"%+012d", L"%+013d", L"%+014d", L"%+015d",
};

inline void UI::Text::GlobalHandler::setFont(FontIndex fontIdx) {
    mMainFont.set(lbl_1_bss_4518->mFonts[fontIdx], mCurHandler->mPane);
}

inline void UI::Text::GlobalHandler::newLine() {
    if (mIsSetUp == 0) {
        return;
    }
    if ((s32)(mUsedMessageParams + 1) >= 0x10) {
        GlobalHandler_calc(this);
        return;
    }
    GlobalHandler_calcMessageParams(this);
    mUsedMessageParams++;
    startLine();
}

static inline License* getCurLicense() {
    SaveDataManager* mgr = spInstance__Q26System15SaveDataManager;
    s16 idx = mgr->curLicenseId;
    return (idx >= 0) ? &mgr->licenses[(u8)idx] : 0;
}

static inline bool isExtensionGlyph(u16 c) {
    return c >= 0xf000 && c <= 0xf0ff;
}

static inline bool isIndicatorGlyph(u16 c) {
    return c >= 0xf100 && c <= 0xf1ff;
}

#pragma legacy_struct_alignment on // copies the Mii id as four halfwords
void UI::Text::PaneHandler::setMessage(const UI::MessageGroup& curFileBmgs,
    const UI::MessageGroup& commonBmgs, u32 bmgId, const UI::Text::Info* text) {
    const wchar_t* strStack[4];
    FontIndex fontStack[4];
    s32 depth = 0;

    if (!PaneHandler_getBMGInfo(curFileBmgs, commonBmgs, bmgId, &strStack[0], &fontStack[0])) {
        GlobalHandler_setPaneHandler(lbl_1_bss_4500, this);
        GlobalHandler_calc(lbl_1_bss_4500);
        return;
    }

    GlobalHandler_setPaneHandler(lbl_1_bss_4500, this);
    lbl_1_bss_4500->setFont(fontStack[0]);

    for (;;) {
        if (!lbl_1_bss_4500->isSetUp()) {
            break;
        }
        u16 ch = *strStack[depth];
        if (ch == 0) {
            depth--;
            if (depth < 0) {
                break;
            }
            lbl_1_bss_4500->setFont(fontStack[depth]);
        } else if (ch < 0x20) {
            if (ch == 0x1A) {
                const u8* esc = (const u8*)strStack[depth];
                u8 escSize = esc[2];
                u8 escGroup = esc[3];
                strStack[depth] += (escSize >> 1);
                switch (escGroup) {
                case 0: {
                    switch (*(const u16*)(esc + 4)) {
                    case 0:
                        lbl_1_bss_4500->setScale(*(const u16*)(esc + 6));
                        break;
                    case 1:
                        lbl_1_bss_4500->setColor(*(const u16*)(esc + 6));
                        break;
                    }
                    break;
                }
                case 1: {
                    if (*(const u16*)(esc + 4) == 0) {
                        GlobalHandler_setCharacter(lbl_1_bss_4500, *(const u16*)(esc + 6));
                    }
                    break;
                }
                case 2: {
                    u16 sub = *(const u16*)(esc + 4);
                    if (sub == 0x11 || sub == 0x20) {
                        if (depth < 3 && text != 0) {
                            u16 argIdx = *(const u16*)(esc + 6);
                            if (argIdx < 9) {
                                if (sub == 0x11) {
                                    const wchar_t* subMsg;
                                    FontIndex subFont;
                                    u32 subBmg = text->mBmgToPass[argIdx];
                                    if (PaneHandler_getBMGInfo(curFileBmgs, commonBmgs, subBmg, &subMsg, &subFont)) {
                                        depth++;
                                        strStack[depth] = subMsg;
                                        fontStack[depth] = subFont;
                                        lbl_1_bss_4500->setFont(subFont);
                                    }
                                } else {
                                    const wchar_t* subMsg = text->mStrings[argIdx];
                                    if (subMsg != 0) {
                                        depth++;
                                        strStack[depth] = subMsg;
                                        const FontIndex& subFont = fontStack[depth - 1];
                                        fontStack[depth] = subFont;
                                        lbl_1_bss_4500->setFont(fontStack[depth]);
                                    }
                                }
                            }
                        }
                    } else {
                        wchar_t tempBuf[32];
                        const wchar_t* outStr = L"";
                        switch (sub) {
                        case 0x00: {
                            License* lic = getCurLicense();
                            if (lic != 0) {
                                loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(lbl_1_bss_4508, 0, lic->miiId);
                                Mii* mii = getMii__Q22UI8MiiGroupFl(lbl_1_bss_4508, 0);
                                if (mii != 0 && mii->mIsLoaded != 0) {
                                    if (mii->mIsGuest != 0) {
                                        outStr = L"Player";
                                    } else {
                                        outStr = mii->mInfo.name;
                                    }
                                }
                            }
                            break;
                        }
                        case 0x10:
                        case 0x16: {
                            if (text != 0) {
                                u16 argIdx = *(const u16*)(esc + 6);
                                if (argIdx < 9) {
                                    u32 val = text->mIntToPass[argIdx];
                                    const wchar_t** table = (sub == 0x10) ? sIntFormats : sSignedIntFormats;
                                    u16 digits = *(const u16*)(esc + 8);
                                    const wchar_t* fmt = (digits < 16) ? table[digits] : table[0];
                                    swprintf(tempBuf, 31, fmt, val);
                                    outStr = tempBuf;
                                }
                            }
                            break;
                        }
                        case 0x12: {
                            if (text != 0) {
                                u16 argIdx = *(const u16*)(esc + 6);
                                if (argIdx < 9) {
                                    Mii* mii = (Mii*)text->mMiis[argIdx];
                                    if (mii != 0 && mii->mIsLoaded != 0) {
                                        if (mii->mIsGuest != 0) {
                                            outStr = L"Player";
                                        } else {
                                            outStr = mii->mInfo.name;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 0x13: {
                            if (text != 0) {
                                u16 argIdx = *(const u16*)(esc + 6);
                                if (argIdx < 9) {
                                    u8 licId = text->mLicenseId[argIdx];
                                    if (spInstance__Q26System15SaveDataManager->isLicenseValid(licId)) {
                                        License* lic = spInstance__Q26System15SaveDataManager->getLicensePtr(licId);
                                        if (lic != 0) {
                                            loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(lbl_1_bss_4508, 0, lic->miiId);
                                            Mii* mii = getMii__Q22UI8MiiGroupFl(lbl_1_bss_4508, 0);
                                            if (mii != 0 && mii->mIsLoaded != 0) {
                                                if (mii->mIsGuest != 0) {
                                                    outStr = L"Player";
                                                } else {
                                                    outStr = mii->mInfo.name;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 0x14: {
                            if (text != 0) {
                                u16 argIdx = *(const u16*)(esc + 6);
                                if (argIdx < 9) {
                                    s32 playerId = text->mPlayerId[argIdx];
                                    s32 padId = SectionMgr::sInstance->mPad.getCurrentID(playerId);
                                    u16 glyph;
                                    switch (padId & 0xFF0) {
                                    case 0x110: glyph = 0; break;
                                    case 0x210: glyph = 1; break;
                                    case 0x310: glyph = 2; break;
                                    case 0x410: glyph = 3; break;
                                    case 0x120: glyph = 4; break;
                                    case 0x220: glyph = 5; break;
                                    case 0x320: glyph = 6; break;
                                    case 0x420: glyph = 7; break;
                                    default: glyph = 0xF101; break;
                                    }
                                    if (glyph != 0xF101) {
                                        if (text->mUseColoredBorder) {
                                            switch (playerId) {
                                            case 0: glyph |= 0xF108; break;
                                            case 1: glyph |= 0xF110; break;
                                            case 2: glyph |= 0xF118; break;
                                            case 3: glyph |= 0xF120; break;
                                            default: glyph |= 0xF128; break;
                                            }
                                        } else {
                                            glyph |= 0xF128;
                                        }
                                    }
                                    tempBuf[0] = glyph;
                                    tempBuf[1] = 0;
                                    outStr = tempBuf;
                                }
                            }
                            break;
                        }
                        case 0x15:
                        case 0x17: {
                            if (text != 0) {
                                u16 argIdx = *(const u16*)(esc + 6);
                                if (argIdx < 9) {
                                    s32 playerId = text->mPlayerId[argIdx];
                                    s32 padId = SectionMgr::sInstance->mPad.getCurrentID(playerId);
                                    u16 glyph;
                                    switch (*(const u16*)(esc + 4)) {
                                    case 0x15:
                                        switch (padId & 0xF) {
                                        case 1: glyph = 0xF004; break;
                                        case 2: glyph = 0xF008; break;
                                        case 3: glyph = 0xF00A; break;
                                        case 4: glyph = 0xF00C; break;
                                        default: glyph = 0xF00E; break;
                                        }
                                        break;
                                    case 0x17:
                                        switch (padId & 0xF) {
                                        case 1:
                                            if (SectionMgr::sInstance->mCurSection->getTopLayerPage() != 0 &&
                                                SectionMgr::sInstance->mCurSection->getTopLayerPage()->mManipulatorManager->checkPlayerPointer(playerId)) {
                                                glyph = 0xF041;
                                            } else {
                                                glyph = 0xF043;
                                            }
                                            break;
                                        case 2: glyph = 0xF041; break;
                                        case 3: glyph = 0xF050; break;
                                        case 4: glyph = 0xF058; break;
                                        default: glyph = 0xF041; break;
                                        }
                                        break;
                                    }
                                    tempBuf[0] = glyph;
                                    tempBuf[1] = 0;
                                    outStr = tempBuf;
                                }
                            }
                            break;
                        }
                        }
                        while (*outStr != 0) {
                            if (*outStr >= 0x20) {
                                GlobalHandler_setCharacter(lbl_1_bss_4500, *outStr);
                            }
                            outStr++;
                        }
                    }
                    break;
                }
                case 3: {
                    u16 sub = *(const u16*)(esc + 4);
                    switch (sub) {
                    case 0:
                        GlobalHandler_setExternalUnicodeChar(lbl_1_bss_4500, (u16*)(esc + 6), 2);
                        break;
                    case 1:
                        GlobalHandler_setExternalUnicodeChar(lbl_1_bss_4500, (u16*)(esc + 6), 3);
                        break;
                    case 2:
                        GlobalHandler_setExternalUnicodeChar(lbl_1_bss_4500, (u16*)(esc + 6), 4);
                        break;
                    case 0x10:
                        if (text != 0) {
                            u16 argIdx = *(const u16*)(esc + 6);
                            if (argIdx < 9) {
                                s32 playerId = text->mPlayerId[argIdx];
                                s32 padId = SectionMgr::sInstance->mPad.getCurrentID(playerId);
                                GlyphUnicodeExternal::Code codes[2] = { { 0, 30 }, { 0, 30 } };
                                switch (padId & 0xF) {
                                case 1:
                                    if (SectionMgr::sInstance->mCurSection->getTopLayerPage() != 0 &&
                                        SectionMgr::sInstance->mCurSection->getTopLayerPage()->mManipulatorManager->checkPlayerPointer(playerId)) {
                                        codes[0].mUnicode = 0xF034;
                                        codes[1].mUnicode = 0xF035;
                                    } else {
                                        codes[0].mUnicode = 0xF030;
                                        codes[1].mUnicode = 0xF031;
                                    }
                                    break;
                                case 2:
                                    codes[0].mUnicode = 0xF034;
                                    codes[1].mUnicode = 0xF035;
                                    break;
                                case 3:
                                    codes[0].mUnicode = 0xF038;
                                    codes[1].mUnicode = 0xF039;
                                    break;
                                case 4:
                                    codes[0].mUnicode = 0xF03C;
                                    codes[1].mUnicode = 0xF03D;
                                    break;
                                default:
                                    codes[0].mUnicode = 0xF034;
                                    codes[1].mUnicode = 0xF035;
                                    break;
                                }
                                GlobalHandler_setExternalUnicodeChar(lbl_1_bss_4500, &codes[0].mUnicode, 2);
                            }
                        }
                        break;
                    }
                    break;
                }
                case 4: {
                    if (*(const u16*)(esc + 4) == 0 && depth < 3 && text != 0) {
                        u16 argIdx = *(const u16*)(esc + 6);
                        s32 val = text->mIntToPass[argIdx];
                        enum Lang { L0, L1, L2, L3, L4, L5, L6 };
                        s32 isPlural = 0;
                        switch ((Lang)(u32)System::SystemManager::sInstance->mLanguage) {
                        case 0: case 1: case 2: case 4: case 5: case 6:
                            isPlural = 0;
                            if (val != 1 && val != -1) isPlural = 1;
                            break;
                        case 3:
                            isPlural = 1;
                            if (val >= -1 && val <= 1) isPlural = 0;
                            break;
                        }
                        u32 subBmgId = (isPlural == 0) ? *(const u16*)(esc + 8) : *(const u16*)(esc + 10);
                        const wchar_t* subMsg;
                        FontIndex subFont;
                        if (PaneHandler_getBMGInfo(curFileBmgs, commonBmgs, subBmgId, &subMsg, &subFont)) {
                            depth++;
                            strStack[depth] = subMsg;
                            fontStack[depth] = subFont;
                            lbl_1_bss_4500->setFont(subFont);
                        }
                    }
                    break;
                }
                }
            } else if (ch == 0x0A) {
                lbl_1_bss_4500->newLine();
                strStack[depth]++;
            } else {
                strStack[depth]++;
            }
        } else {
            GlobalHandler_setCharacter(lbl_1_bss_4500, ch);
            strStack[depth]++;
        }
    }

    GlobalHandler_calc(lbl_1_bss_4500);
}

void UI::Text::PaneHandler::resetMessage() {
    GlobalHandler_setPaneHandler(lbl_1_bss_4500, this);
    GlobalHandler_calc(lbl_1_bss_4500);
}

void UI::Text::PaneHandler::draw(const nw4r::lyt::DrawInfo& info) {
    if (mCurGlyphCount <= 0 && mCurExternalUnicodeGlyphCount <= 0) {
        return;
    }
    GlyphDrawer drawer;
    drawer.mPane = mPane;
    drawer.mColorIdx = -1;
    drawer.mCurTex = 0;
    GlyphDrawer_init(&drawer);
    for (s32 i = 0; i < mCurGlyphCount; i++) {
        GlyphDrawer_draw(&drawer, &mGlyphArray[i]);
    }
    for (s32 i = 0; i < mCurExternalUnicodeGlyphCount; i++) {
        GlyphDrawer_drawExternalUnicode(&drawer, &mExtraUnicodeGlyphs[i]);
    }
}

static inline void gxPosition2s16(s16 x, s16 y) {
    *(volatile s16*)0xcc008000 = x;
    *(volatile s16*)0xcc008000 = y;
}

static inline void gxTexCoord2u16(u16 s, u16 t) {
    *(volatile u16*)0xcc008000 = s;
    *(volatile u16*)0xcc008000 = t;
}

static inline s32 calcExternalFrameIdx(const UI::Text::GlyphUnicodeExternal* g, u32 t) {
    t %= g->mDurations[3];
    for (s32 i = 0; i < 4; i++) {
        if (t < g->mDurations[i]) {
            return i;
        }
    }
    return 0;
}

extern "C" {

int fn_1_BEB24(u32 arg) {
    u32 t = (u16)(arg + 0x1000);
    s32 result = 0;
    if (t > 0xff) goto end;
    result = 1;
end:
    return result;
}

int fn_1_BEB40(u32 arg) {
    u32 t = (u16)(arg + 0xf00);
    s32 result = 0;
    if (t > 0xff) goto end;
    result = 1;
end:
    return result;
}

int PaneHandler_getBMGInfo(const UI::MessageGroup& primary, const UI::MessageGroup& secondary,
    u32 bmgId, const wchar_t** msgOut, UI::Text::FontIndex* attrOut) {
    const UI::MessageGroup* grp = &primary;
    s32 slot = -1;
    if (primary.mBmg != 0) {
        slot = primary.getSlot(bmgId);
    }
    if (slot < 0) {
        grp = &secondary;
        if (secondary.mBmg != 0) {
            slot = secondary.getSlot(bmgId);
        }
    }
    if (slot < 0) {
        return 0;
    }
    *msgOut = const_cast<UI::MessageGroup*>(grp)->getMessage(slot);
    *attrOut = (UI::Text::FontIndex)*const_cast<UI::MessageGroup*>(grp)->getAttributes(slot);
    return 1;
}

void fn_1_BEC10(s16* out, f32 f1, f32 f2, f32 f3, f32 f4) {
    if (f1 > 511.0f || f2 < -511.0f || f3 < -511.0f || f4 > 511.0f) {
        out[0] = -1;
        out[1] = 1;
    } else {
        f32 k = 64.0f;
        out[0] = (s16)(s32)(k * f1);
        out[1] = (s16)(s32)(k * f2);
        out[2] = (s16)(s32)(k * f3);
        out[3] = (s16)(s32)(k * f4);
    }
}

void GlyphParams_construct(UI::Text::GlyphParams* self) {
}

UI::Text::GlyphParams* GlyphParams_destroy(UI::Text::GlyphParams* self, s32 flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

void GlyphParams_setCharacter(UI::Text::GlyphParams* self, u32 ch, const UI::Text::GameFont* font, u16 colorIdx) {
    Font_getTextureByCode(font, &self->mTexture, ch);
    u32 imageType = font->mImageType;
    self->mImageType = (u16)imageType;
    if ((u16)imageType == 0) {
        self->mColorIdx = colorIdx;
    }
}

void GlyphUnicodeExternal_construct(UI::Text::GlyphUnicodeExternal* self) {
}

UI::Text::GlyphUnicodeExternal* GlyphUnicodeExternal_destroy(UI::Text::GlyphUnicodeExternal* self, s32 flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

void GlyphUnicodeExternal_setCharacter(UI::Text::GlyphUnicodeExternal* self,
    const u16* entries, int count, const UI::Text::GameFont* font, u32 colorIdx) {
    u32 total = 0;
    for (int i = 0; i < 4; i++) {
        if (i < count) {
            Font_getTextureByCode(font, &self->mGlyphs[i], entries[i * 2]);
            total += entries[i * 2 + 1];
            self->mDurations[i] = total;
        } else {
            self->mDurations[i] = total;
        }
    }
    u32 imageType = font->mImageType;
    self->mImageType = (u16)imageType;
    if ((u16)imageType == 0) {
        self->mColorIdx = colorIdx;
    }
}

s32 GlyphUnicodeExternal_calcCharIdxToUse(const UI::Text::GlyphUnicodeExternal* self, u32 time) {
    return calcExternalFrameIdx(self, time);
}

void GlyphDrawer_construct(UI::Text::GlyphDrawer* self, nw4r::lyt::TextBox* pane) {
    self->mPane = pane;
    self->mColorIdx = -1;
    self->mCurTex = 0;
}

UI::Text::GlyphDrawer* GlyphDrawer_destroy(UI::Text::GlyphDrawer* self, s32 flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

void GlyphDrawer_init(UI::Text::GlyphDrawer* self) {
    self->mImageType = -1;
    self->mColorIdx = -1;
    self->mCurTex = 0;
    GXInvalidateVtxCache();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 0, 3, 6);
    GXSetVtxAttrFmt(0, 0xD, 1, 2, 0xF);
    GXLoadPosMtxImm(&self->mPane->mGlbMtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    nw4r::lyt::TextBox* pane = self->mPane;
    GXColor c = *(const GXColor*)&pane->mTextColors[0];
    c.a = (u8)((c.a * pane->mGlbAlpha) / 255);
    GXSetTevColor(1, *(u32*)&c);
    GXSetTevDirect(0);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevDirect(1);
    GXSetTevOrder(1, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(1, 0xF, 0, 2, 0xF);
    GXSetTevAlphaIn(1, 7, 0, 1, 7);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    if (!lbl_1_bss_450C) {
        *(u32*)&lbl_1_bss_4510 = 0;
        lbl_1_bss_450C = 1;
    }
    f32 fog = 0.0f;
    GXSetFog(0, fog, fog, fog, fog, lbl_1_bss_4510);
    GXSetZTexture(0, 0x11, 0);
    GXSetNumChans(0);
    GXSetNumIndStages(0);
    GXSetBlendMode(1, 4, 5, 0xF);
}

void GlyphDrawer_draw(UI::Text::GlyphDrawer* self, const UI::Text::GlyphParams* g) {
    if (g->mColorIdx == 8) return;
    if (g->mTop < g->mBottom) return;
    GlyphDrawer_setupGXColors(self, g->mImageType, g->mColorIdx);
    GXTexObj* tex = g->mTexture.mTexture;
    if (tex != self->mCurTex) {
        self->mCurTex = tex;
        GXLoadTexObj(tex, 0);
    }
    GXBegin(0x80, 0, 4);
    gxPosition2s16(g->mLeft, g->mTop);
    gxTexCoord2u16(g->mTexture.mTexLeft, g->mTexture.mTexTop);
    gxPosition2s16(g->mRight, g->mTop);
    gxTexCoord2u16(g->mTexture.mTexRight, g->mTexture.mTexTop);
    gxPosition2s16(g->mRight, g->mBottom);
    gxTexCoord2u16(g->mTexture.mTexRight, g->mTexture.mTexBottom);
    gxPosition2s16(g->mLeft, g->mBottom);
    gxTexCoord2u16(g->mTexture.mTexLeft, g->mTexture.mTexBottom);
}

void GlyphDrawer_drawExternalUnicode(UI::Text::GlyphDrawer* self, const UI::Text::GlyphUnicodeExternal* g) {
    if (g->mTop < g->mBottom) return;
    GlyphDrawer_setupGXColors(self, g->mImageType, g->mColorIdx);
    s32 idx = calcExternalFrameIdx(g, *sSectionDuration__Q32UI4Text3Mgr);
    GXTexObj* tex = g->mGlyphs[idx].mTexture;
    if (tex != self->mCurTex) {
        self->mCurTex = tex;
        GXLoadTexObj(tex, 0);
    }
    GXBegin(0x80, 0, 4);
    gxPosition2s16(g->mLeft, g->mTop);
    gxTexCoord2u16(g->mGlyphs[idx].mTexLeft, g->mGlyphs[idx].mTexTop);
    gxPosition2s16(g->mRight, g->mTop);
    gxTexCoord2u16(g->mGlyphs[idx].mTexRight, g->mGlyphs[idx].mTexTop);
    gxPosition2s16(g->mRight, g->mBottom);
    gxTexCoord2u16(g->mGlyphs[idx].mTexRight, g->mGlyphs[idx].mTexBottom);
    gxPosition2s16(g->mLeft, g->mBottom);
    gxTexCoord2u16(g->mGlyphs[idx].mTexLeft, g->mGlyphs[idx].mTexBottom);
}

void GlyphDrawer_setupGXColors(UI::Text::GlyphDrawer* self, s32 mode, s32 colorIdx) {
    if (mode == self->mImageType && colorIdx == self->mColorIdx) {
        return;
    }
    if (mode != self->mImageType) {
        switch (mode) {
        case 0:
            GXSetNumTevStages(2);
            GXSetTevColorIn(0, 4, 6, 8, 0xF);
            GXSetTevAlphaIn(0, 2, 3, 4, 7);
            break;
        case 1:
            GXSetNumTevStages(1);
            GXSetTevColorIn(0, 0xF, 8, 2, 0xF);
            GXSetTevAlphaIn(0, 7, 4, 1, 7);
            break;
        }
        self->mImageType = mode;
    }
    if (mode == 0 && colorIdx != self->mColorIdx) {
        GXSetTevColor(2,
            convertColorS10ToUT__Q22UI11PaneManagerFRQ34nw4r2ut5ColorRC10GXColorS10(self->mPane->GetMaterial()->mTevCols[0]));
        if (colorIdx == 0) {
            GXSetTevColor(3,
                convertColorS10ToUT__Q22UI11PaneManagerFRQ34nw4r2ut5ColorRC10GXColorS10(self->mPane->GetMaterial()->mTevCols[1]));
        } else {
            GXColor c = { 0xFF, 0xFF, 0xFF, 0xFF };
            switch (colorIdx) {
            case 0x01: c.r = 0xFF; c.g = 0x00; c.b = 0x00; break;
            case 0x10: c.r = 0xFF; c.g = 0xFF; c.b = 0x00; break;
            case 0x11: c.r = 0xFF; c.g = 0xDA; c.b = 0x00; break;
            case 0x12: c.r = 0xFF; c.g = 0xB6; c.b = 0x00; break;
            case 0x13: c.r = 0xFF; c.g = 0x91; c.b = 0x00; break;
            case 0x14: c.r = 0xFF; c.g = 0x6D; c.b = 0x00; break;
            case 0x15: c.r = 0xFF; c.g = 0x49; c.b = 0x00; break;
            case 0x16: c.r = 0xFF; c.g = 0x24; c.b = 0x00; break;
            case 0x17: c.r = 0xFF; c.g = 0x00; c.b = 0x00; break;
            case 0x20: c.r = 0xFF; c.g = 0x46; c.b = 0x46; break;
            case 0x21: c.r = 0x64; c.g = 0xB4; c.b = 0xFF; break;
            case 0x30: c.r = 0xFF; c.g = 0xFF; c.b = 0x00; break;
            case 0x31: c.r = 0x00; c.g = 0x6F; c.b = 0xFF; break;
            case 0x32: c.r = 0xFF; c.g = 0x00; c.b = 0x00; break;
            case 0x33: c.r = 0x00; c.g = 0xBA; c.b = 0x00; break;
            case 0x40: c.r = 0xEA; c.g = 0x75; c.b = 0x7D; break;
            default:   c.r = 0xFF; c.g = 0xFF; c.b = 0xFF; break;
            }
            GXSetTevColor(3, *(u32*)&c);
        }
        self->mColorIdx = colorIdx;
    }
}

void GlobalHandler_construct(UI::Text::GlobalHandler* self) {
    self->mIsSetUp = 0;
}

UI::Text::GlobalHandler* GlobalHandler_destroy(UI::Text::GlobalHandler* self, s32 flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

void GlobalHandler_setPaneHandler(UI::Text::GlobalHandler* self, UI::Text::PaneHandler* paneHandler) {
    self->mCurHandler = paneHandler;
    self->mSetUpGlyphCount = 0;
    self->mExternalUnicodeGlyphCount = 0;
    nw4r::lyt::TextBox* pane = paneHandler->mPane;
    self->mMainFont.set(lbl_1_bss_4518->mFonts[UI::Text::FONT_KANJI], pane);
    self->mExtensionFont.set(lbl_1_bss_4518->mFonts[UI::Text::FONT_EXTENSION], pane);
    self->mIndicatorFont.set(lbl_1_bss_4518->mFonts[UI::Text::FONT_INDICATOR], pane);
    self->mLineSpace = pane->mLineSpace;
    self->mCharSpace = pane->mCharSpace;
    self->mScale = 1.0f;
    self->mTotalMsgSpace = 0.0f;
    self->mTotalMsgHeight = 0.0f;
    self->mColor = 0;
    self->mGlyphCount2 = 0;
    self->mGlyphCount3 = 0;
    self->mUsedMessageParams = 0;
    self->mIsSetUp = 1;
    self->startLine();
}

void fn_1_BFBC0(UI::Text::GlobalHandler* self, UI::Text::FontIndex fontIdx) {
    self->setFont(fontIdx);
}

void GlobalHandler_setCharacter(UI::Text::GlobalHandler* self, u16 code) {
    if (self->mIsSetUp == 0) return;
    if (self->mGlyphCount2 >= 512) {
        GlobalHandler_calc(self);
        return;
    }
    UI::Text::MessageParams* line = &self->mMessageParams[self->mUsedMessageParams];
    UI::Text::GlobalHandler::CharEntry* ch = &self->mChars[self->mGlyphCount2];
    UI::Text::GlobalHandler::FontParams* slot;
    if (isExtensionGlyph(code)) {
        slot = &self->mExtensionFont;
    } else if (isIndicatorGlyph(code)) {
        slot = &self->mIndicatorFont;
    } else {
        slot = &self->mMainFont;
    }
    UI::Text::GlyphParams* g = self->allocGlyph();
    ch->mGlyph = g;
    if (g == 0) {
        GlobalHandler_calc(self);
        return;
    }
    ch->mCode = code;
    UI::Text::GameFont* font = slot->mFont;
    u32 color = self->mColor;
    Font_getTextureByCode(font, &g->mTexture, code);
    g->mImageType = font->mImageType;
    if (g->mImageType == 0) {
        g->mColorIdx = color;
    }
    ch->mFont = *slot;
    ch->mScale = self->mScale;
    f32 w = (f32)slot->mFont->GetCharWidth(ch->mCode);
    ch->mWidth = self->mScale * (w * slot->mFontWidthRatio);
    f32 asc = slot->mFontTopMostPos * self->mScale;
    if (asc > line->mMaxTopPos) line->mMaxTopPos = asc;
    f32 desc = slot->mFontBottomMostPos * self->mScale;
    if (desc > line->mMaxBottomPos) line->mMaxBottomPos = desc;
    if (self->mScale > line->mScale) line->mScale = self->mScale;
    if (self->mGlyphCount3 > 0) {
        f32 prevScale = self->mChars[self->mGlyphCount2 - 1].mScale;
        f32 curScale = ch->mScale;
        f32 maxS = prevScale > curScale ? prevScale : curScale;
        self->mTotalMsgSpace += self->mCharSpace * maxS;
    }
    ch->mX = self->mTotalMsgSpace;
    self->mTotalMsgSpace += ch->mWidth;
    self->mGlyphCount2++;
    self->mGlyphCount3++;
}

void GlobalHandler_setExternalUnicodeChar(UI::Text::GlobalHandler* self,
    u16* codePtr, u32 count) {
    if (self->mIsSetUp == 0) return;
    if (self->mGlyphCount2 >= 512) {
        GlobalHandler_calc(self);
        return;
    }
    u16 code = *codePtr;
    UI::Text::MessageParams* line = &self->mMessageParams[self->mUsedMessageParams];
    UI::Text::GlobalHandler::CharEntry* ch = &self->mChars[self->mGlyphCount2];
    UI::Text::GlobalHandler::FontParams* slot;
    if (isExtensionGlyph(code)) {
        slot = &self->mExtensionFont;
    } else if (isIndicatorGlyph(code)) {
        slot = &self->mIndicatorFont;
    } else {
        slot = &self->mMainFont;
    }
    UI::Text::GlyphUnicodeExternal* g = self->allocUnicodeGlyph();
    ch->mGlyph = (UI::Text::GlyphParams*)g;
    if (g == 0) return;
    ch->mCode = *codePtr;
    GlyphUnicodeExternal_setCharacter(g, codePtr, count, slot->mFont, self->mColor);
    ch->mFont = *slot;
    ch->mScale = self->mScale;
    f32 w = (f32)slot->mFont->GetCharWidth(ch->mCode);
    ch->mWidth = self->mScale * (w * slot->mFontWidthRatio);
    f32 asc = slot->mFontTopMostPos * self->mScale;
    if (asc > line->mMaxTopPos) line->mMaxTopPos = asc;
    f32 desc = slot->mFontBottomMostPos * self->mScale;
    if (desc > line->mMaxBottomPos) line->mMaxBottomPos = desc;
    if (self->mScale > line->mScale) line->mScale = self->mScale;
    if (self->mGlyphCount3 > 0) {
        f32 prevScale = self->mChars[self->mGlyphCount2 - 1].mScale;
        f32 curScale = ch->mScale;
        f32 maxS = prevScale > curScale ? prevScale : curScale;
        self->mTotalMsgSpace += self->mCharSpace * maxS;
    }
    ch->mX = self->mTotalMsgSpace;
    self->mTotalMsgSpace += ch->mWidth;
    self->mGlyphCount2++;
    self->mGlyphCount3++;
}

void fn_1_C01D0(UI::Text::GlobalHandler* self) {
    self->newLine();
}

void fn_1_C0268(UI::Text::GlobalHandler* self, u32 scale) {
    if (self->mIsSetUp == 0) return;
    self->mScale = 0.01f * (f32)scale;
}

void fn_1_C02AC(UI::Text::GlobalHandler* self, u32 color) {
    if (self->mIsSetUp == 0) return;
    self->mColor = color;
}

void GlobalHandler_calc(UI::Text::GlobalHandler* self) {
    if (self->mIsSetUp == 0) return;
    GlobalHandler_calcMessageParams(self);
    self->mUsedMessageParams++;
    self->mCurHandler->mCurGlyphCount = self->mSetUpGlyphCount;
    self->mCurHandler->mCurExternalUnicodeGlyphCount = self->mExternalUnicodeGlyphCount;
    self->mIsSetUp = 0;
    if (self->mGlyphCount2 <= 0) return;

    nw4r::lyt::TextBox* pane = self->mCurHandler->mPane;
    f32 totalHeight = -self->mTotalMsgHeight;
    s32 lineCount = self->mUsedMessageParams;
    f32 maxLineWidth = 0.0f;
    for (s32 i = 0; i < lineCount; i++) {
        if (self->mMessageParams[i].mTotalMsgSpace > maxLineWidth) {
            maxLineWidth = self->mMessageParams[i].mTotalMsgSpace;
        }
    }
    if (maxLineWidth <= 0.0f || totalHeight <= 0.0f) {
        return;
    }

    f32 scaleX = 1.0f;
    f32 scaleY = 1.0f;
    f32 paneW = pane->mSize.width;
    f32 paneH = pane->mSize.height;
    if (maxLineWidth > paneW) {
        scaleX = paneW / maxLineWidth;
    }
    if (totalHeight > paneH) {
        scaleY = paneH / totalHeight;
    }

    f32 originY = 0.0f;
    switch ((u8)(pane->mBasePosition / 3)) {
    case 1:
        originY += 0.5f * paneH;
        break;
    case 2:
        originY += paneH;
        break;
    }

    switch ((u8)(pane->mTextPosition / 3)) {
    case 1:
        originY -= 0.5f * (paneH - scaleY * totalHeight);
        break;
    case 2:
        originY -= (paneH - scaleY * totalHeight);
        break;
    }

    f32 originX = 0.0f;
    switch ((u8)(pane->mBasePosition % 3)) {
    case 1:
        originX -= 0.5f * paneW;
        break;
    case 2:
        originX -= paneW;
        break;
    }

    if (maxLineWidth < paneW) {
        switch ((u8)(pane->mTextPosition % 3)) {
        case 1:
            originX += 0.5f * (paneW - maxLineWidth);
            break;
        case 2:
            originX += (paneW - maxLineWidth);
            break;
        }
    }

    for (s32 i = 0; i < lineCount; i++) {
        UI::Text::MessageParams* line = &self->mMessageParams[i];
        f32 lineX = originX;
        switch (pane->mBits.textAlignment) {
        case 0:
            switch ((u8)(pane->mTextPosition % 3)) {
            case 1:
                lineX = originX + 0.5f * (scaleX * (maxLineWidth - line->mTotalMsgSpace));
                break;
            case 2:
                lineX = originX + scaleX * (maxLineWidth - line->mTotalMsgSpace);
                break;
            }
            break;
        case 2:
            lineX = originX + 0.5f * (scaleX * (maxLineWidth - line->mTotalMsgSpace));
            break;
        case 3:
            lineX = originX + scaleX * (maxLineWidth - line->mTotalMsgSpace);
            break;
        }

        for (s32 j = 0; j < line->mGlyphCount; j++) {
            UI::Text::GlobalHandler::CharEntry* ch = &self->mChars[line->mStartGlyph + j];
            UI::Text::GameFont* font = ch->mFont.mFont;
            f32 topOff = ch->mFont.mFontHeightRatio * (f32)font->GetBaselinePos();
            f32 botOff = ch->mFont.mFontHeightRatio * ((f32)font->GetBaselinePos() - (f32)font->GetCellHeight());
            f32 topY = originY + scaleY * (line->mTopPos + topOff * ch->mScale);
            f32 botY = originY + scaleY * (line->mTopPos + botOff * ch->mScale);

            nw4r::ut::CharWidths cw = font->GetCharWidths(ch->mCode);
            f32 leftOff = 0.0f;
            f32 rightOff = 0.0f;
            if ((s8)cw.BYTE_0x2 > 0) {
                leftOff = (ch->mWidth * (f32)(s8)cw.BYTE_0x0) / (f32)(s8)cw.BYTE_0x2;
                rightOff = (ch->mWidth * (f32)((s8)cw.BYTE_0x0 + (u8)cw.BYTE_0x1)) / (f32)(s8)cw.BYTE_0x2;
            }

            f32 leftX = lineX + scaleX * (ch->mX + leftOff);
            f32 rightX = lineX + scaleX * (ch->mX + rightOff);

            UI::Text::GlyphParams* g = ch->mGlyph;
            if (topY > 511.0f || botY < -511.0f || leftX < -511.0f || rightX > 511.0f) {
                g->mTop = -1;
                g->mBottom = 1;
            } else {
                g->mTop = (s16)(64.0f * topY);
                g->mBottom = (s16)(64.0f * botY);
                g->mLeft = (s16)(64.0f * leftX);
                g->mRight = (s16)(64.0f * rightX);
            }
        }
    }
}

void fn_1_C08DC(UI::Text::GlobalHandler* self) {
    self->startLine();
}

void GlobalHandler_calcMessageParams(UI::Text::GlobalHandler* self) {
    if (self->mIsSetUp == 0) return;
    UI::Text::MessageParams* e = &self->mMessageParams[self->mUsedMessageParams];
    if ((e->mGlyphCount = self->mGlyphCount3) == 0) {
        f32 s = self->mScale;
        e->mScale = s;
        e->mMaxTopPos = self->mMainFont.mFontTopMostPos * self->mScale;
        e->mMaxBottomPos = self->mMainFont.mFontBottomMostPos * self->mScale;
    }
    e->mTotalMsgSpace = self->mTotalMsgSpace;
    int prevIdx = self->mUsedMessageParams;
    if (prevIdx > 0) {
        f32 cur = e->mScale;
        f32 prev = self->mMessageParams[prevIdx - 1].mScale;
        f32 m;
        if (prev > cur) m = prev;
        else m = cur;
        self->mTotalMsgHeight = self->mTotalMsgHeight - self->mLineSpace * m;
    }
    self->mTotalMsgHeight = self->mTotalMsgHeight - e->mMaxTopPos;
    e->mTopPos = self->mTotalMsgHeight;
    self->mTotalMsgHeight = self->mTotalMsgHeight - e->mMaxBottomPos;
}

UI::Text::GlyphParams* GlobalHandler_getGlyphParamsAndIncrement(UI::Text::GlobalHandler* self) {
    return self->allocGlyph();
}

UI::Text::GlyphUnicodeExternal* GlobalHandler_getUnicodeGlyphParamsAndIncrement(UI::Text::GlobalHandler* self) {
    return self->allocUnicodeGlyph();
}

void GlobalHandler_setPaneHandlerAndPane(UI::Text::GlobalHandler::FontParams* slot, UI::Text::GameFont* font, nw4r::lyt::TextBox* pane) {
    slot->set(font, pane);
}

#pragma legacy_struct_alignment off
} // extern "C"
