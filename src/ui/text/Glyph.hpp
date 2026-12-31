#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Text/Glyph.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/text/FontMgr.hpp>
#include <ui/mii/MiiGroup.hpp>

namespace UI {

namespace Text {

class GlyphParams {
public:

    GlyphParams(); //805cf068
    ~GlyphParams(); //805cf06c
    void setCharacter(u16 characterCode, const GameFont& font, u16 _0x5c); //805cf0ac inlined

    u16 mTop;
    u16 mBottom; //0x2
    u16 mLeft; //0x4
    u16 mRight; //0x6

    u16 mImageType; //0x8 0 IA4, 1 RGB5A3
    u16 _0x5cGlobalTexHandler; //0xa

    Texture mTexture; //0xC
}; //0x18

class GlyphUnicodeExternal : public GlyphParams { //supports up to 4 unicode codes
public:
    struct Code {
        u16 mUnicode;
        u16 mDuration;
    };
    GlyphUnicodeExternal(); //805cf110
    ~GlyphUnicodeExternal(); //805cf114
    void setCharacter(const Code* codes, u32 count, const GameFont& font, u32 x5cGlobalHandler); //805cf154
    int calcCharIdxToUse(u16 time) const; //805cf1fc uses duration and time to check which unicode should be displayed (returns the idx)
    Texture mOtherGlyphs[3];
    u16 mDuration[4]; //0x3C of each character, this creates the shrinking A button "animation"
}; //0x44

class GlyphDrawer {
public:
    GlyphDrawer(nw4r::lyt::TextBox* pane); //805cf264
    ~GlyphDrawer(); //805cf27c
    void init(); //805cf2bc
    void draw(const GlyphParams& params); //805cf598
    void drawExternalUnicode(const GlyphUnicodeExternal& externalUnicodes); //805cf680
    void setupGXColors(u16 imageType, u16 r5); //805cf7e4

    nw4r::lyt::TextBox* mPane;
    u32 mImageType;
    u32 mR5;
    GXTexObj* mTexture; //0xC
}; //0x10

struct GlyphHolder {
    u8 mUnknown[4];
    f32 mWidth; //0x4
    f32 mUnknownGlobalText0x50; //0x8
    u16 mCharacterCode; //0xC
    u8 padding[2];
    GlyphParams* mParams; //0x10
    GameFont* mFont; //0x14
    f32 mFontWidthRatio; //0x18 paneWidth / fontWidth
    f32 mFontHeightRatio; //0x1c paneHeight 51 / fontHeight 51
    f32 mFontTopMostPos; //0x20 heightRatio * ascent 40
    f32 mFontBottomMostPos; //0x24 heightRatio * descent
}; //0x28
}//namespace Text

} // namespace UI
