#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Text/FontMgr.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/mii/MiiGroup.hpp>

namespace UI {

namespace Text {

enum FontIndex {
    TT_KART_FONT_RODAN_NTLG_PRO_B,
    KART_KANJI_FONT,
    TT_KART_EXTENSION_FONT,
    INDICATOR_FONT,
    MARIO_FONT_NUMBER_RED,
    MARIO_FONT_NUMBER_BLUE
};

class FontImage {
public:
    u8 _[0x20];
}; //0x20

struct Texture {
    GXTexObj* mTexture; //0 = 0xC

    u16 mTexLeft; //0x4 = 0x10
    u16 mTexRight; //0x6 = 0x12
    u16 mTexTop; //0x8 = 0x14
    u16 mTexBottom; //0xa = 0x16
}; //0xC

class GameFont : public nw4r::ut::ResFont {
public:
    GameFont(); //805d0f34 inlined
    ~GameFont() override; //805d0f80 vtable 808b87c0
    void load(const char* fontName); //805d0ff0 inlined
    void init(); //805d1214
    void getTextureByCode(Texture* textureToFill, u16 characterCode) const; //805d1044
    void getTextureByIdx(Texture* textureToFill, u16 glyphIdx) const; //805d1134
    GXTexObj* mFontTexObjs; //0x1c array of size nw4r::ut::FontTextureGlyph's imageCount
    u32 mImageType; //0x20 0 IA4, 1 RGB5A3
}; //0x24

class FontMgr {
public:
    FontMgr(); //805d130c
    ~FontMgr(); //805d132c
    static FontMgr* sInstance; //809c1bf8
    static FontMgr* createInstance(); //805d13c4
    static void destroyInstance(); //805d1414
    static const char** fontNames; //808b87a8
    void init(); //805d14a4
    void initFont(u32 fontIdx); //805d1758 inlined in init 6 times
    GameFont* getFont(const char* name) const; //805d1804 returns nullptr if not found
    GameFont* mFonts[6];
}; //0x18

}//namespace Text

} // namespace UI
