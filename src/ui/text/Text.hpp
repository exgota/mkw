#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Text/Text.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/text/Glyph.hpp>
#include <ui/text/FontMgr.hpp>
#include <ui/mii/MiiGroup.hpp>

namespace UI {

namespace Text {

class Info {
public:
    Info(); //805cd94c
    //! Clears everything. The game runs the constructor again for this.
#ifdef __MWERKS__
    void reset() { __ct(); }
#else
    void reset() { *this = Info(); }
#endif
    u32 mIntToPass[9]; //0
    u32 mBmgToPass[9]; //24
    Mii* mMiis[9]; //48
    u8 mLicenseId[9]; //6c
    u8 unk_0x75[3];
    u32 mPlayerId[9]; //0x78
    wchar_t* mStrings[9]; //0x9c
    bool mUseColoredBorder; //0xc0
    char unk_0xC1[3];
}; //total size 0xC4

class PaneHandler {
public:
    PaneHandler(); //805cda34
    ~PaneHandler(); //805cda50
    void init(nw4r::lyt::TextBox* pane); //805cdbe4
    void setMessage(const MessageGroup& curFileBmgs, const MessageGroup& commonBmgs, u32 bmgId, const Info* text = nullptr); //805cdd00
    void resetMessage(); //805cedcc
    void draw(const nw4r::lyt::DrawInfo& drawInfo); //805cee08
    static bool getBMGInfo(const MessageGroup& curFileBmgs, const MessageGroup& commonBmgs, u32 bmgId,
        wchar_t* msgDest, Text::FontIndex* fontIdx); //805cef10

    nw4r::lyt::TextBox* mPane; //0
    GlyphParams* mGlyphArray; //0x4 size max glyph count
    u32 mStringBufferLength; //8 maxCharCount
    GlyphUnicodeExternal* mExtraUnicodeGlyphs; //0xc only exists if 0x10 > 0, array size 0x10
    u32 mExtraUnicodeCharCount; //0x10 essentially userInfo 3x's x digit, the 3 probably specifies that unicode char work with this pane
    u32 mCurGlyphCount; //0x14
    u32 mCurExternalUnicodeGlyphCount; //0x18
    class Initializer;
}; //total size 0x1c

class MessageParams {
public:
    u8 _[4]; //0x5060
    u32 mGlyphCount; //0x5064
    f32 mUnknownglobal58MinusMaxTopPos; //0x5068
    f32 mTotalMsgSpace; //0x506c
    f32 mUnknownGlobal0x50; //0x5070
    f32 mMaxTopPos;
    f32 mMaxBottomPos; //0x5078
}; //0x1c

class GlobalHandler { //accessed at 809c1be0
public:
    struct FontParams {
        GameFont* mFont; //0 set to kanjiFont by SetTextHandler, but then set to the actual font used by the bmg
        f32 mFontWidthRatio; //0x4 paneWidth / fontWidth
        f32 mFontHeightRatio; //0x8 paneHeight 51 / fontHeight 51
        f32 mFontTopMostPos; //0xc heightRatio * ascent 40
        f32 mFontBottomMostPos; //0x10 heightRatio * descent
    };
    GlobalHandler(); //805cfbd8
    ~GlobalHandler(); //805cfbe4

    void setPaneHandler(PaneHandler* handler); //805cfc24
    void setPaneHandlerAndPane(PaneHandler* handler, nw4r::lyt::TextBox* pane); //805d0e08 uses the specified pane and not the pane handler's
    void setCharacter(u16 characterCode); //805d00b0
    void operator()(); //805d0674 calculates the coordinates of all the glyph params
    void calcMessageParams(); //805d0cd4
    void setExternalUnicodeChar(GlyphUnicodeExternal::Code* codes, u32 charCount); //805d0324

    GlyphParams* getGlyphParamsAndIncrement(); //805d0d98
    GlyphUnicodeExternal* getUnicodeGlyphParamsAndIncrement(); //805d0dd0

    PaneHandler* mCurHandler;
    u32 mSetUpGlyphCount; //0x4
    u32 mExternalUnicodeGlyphCount; //0x8 as in not part of a BMG but added because of an escape sequence (eg A button that depends on the controller)

    FontParams mMainFont; //0xC
    FontParams mExtensionFont; //0x20
    FontParams mIndicatorFont; //34

    f32 mPaneLineSpace; //0x48
    f32 mPaneCharSpace; //0x4c
    f32 unk_0x50;
    f32 mTotalMsgSpace; //0x54
    f32 mTotalMsgHeight; //0x58 as a negative value

    u8 unk_0x5c[4];

    GlyphHolder mSubs[0x200]; //0x60
    MessageParams mMessageParams[16]; //0x5060
    u32 mGlyphCount2; //0x5220 max 200
    u32 mGlyphCount3; //0x5224 max 200
    u32 mUsedMessageParams; //0x5228
    bool mIsSetUp; //0x522c
    u8 padding[3];
}; //0x5230
static_assert(sizeof(GlobalHandler) == 0x5230);

class Mgr {
public:
    static void createInstance(); //805cdac0
    static void destroyInstance(); //805cdb68
    static GlobalHandler* sGlobalTextHandler; //809c1be0
    static s32* sSectionDuration; //809c1be4 frames since the section started
    static MiiGroup* sGlobalMiiGroup; //809c1be8
};
}//namespace Text

} // namespace UI
