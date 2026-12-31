// The game's bitmap fonts and the manager that loads them.
// Class layouts adapted from Pulsar (MIT)
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct GXTexObj {
    u8 data[0x20];
};

struct FontTextureGlyph {
    u8 cellWidth;    // 0x00
    u8 cellHeight;   // 0x01
    s8 baselinePos;  // 0x02
    u8 maxCharWidth; // 0x03
    u32 sheetSize;   // 0x04
    u16 sheetNum;    // 0x08
    u16 sheetFormat; // 0x0a
    u16 sheetRow;    // 0x0c
    u16 sheetLine;   // 0x0e
    u16 sheetWidth;  // 0x10
    u16 sheetHeight; // 0x12
    u8* sheetImage;  // 0x14
};

struct FontInformation {
    u8 pad00[8];
    FontTextureGlyph* pGlyph; // 0x08
};

struct CharWidths {
    u8 left;
    u8 glyphWidth;
    u8 charWidth;
};

// one glyph on a font sheet
struct Texture {
    GXTexObj* texObj; // 0x00
    u16 left;         // 0x04
    u16 right;        // 0x06
    u16 top;          // 0x08
    u16 bottom;       // 0x0a
};

struct GameFont {
    void* vtable;              // 0x00
    u8 pad04[0x10];
    FontInformation* fontInfo; // 0x14
    u8 pad18[4];
    GXTexObj* texObjs;         // 0x1c
    u32 imageType;             // 0x20, 0 IA4, 1 RGB5A3
};

struct Font {
    virtual void destroy(int);
};

extern "C" {

extern void* spInstance__Q26System15ResourceManager;
struct FontManager* lbl_1_bss_4518;

void __ct__Q34nw4r2ut7ResFontFv(void*);
void __dt__Q34nw4r2ut7ResFontFv(void*, int);
void __dl__FPv(void*);
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void __dla__FPv(void*);
int strcmp(const char*, const char*);
void* getFile__Q26System15ResourceManagerFlPCcPUl(void*, s32, const char*, void*);
void SetResource__Q34nw4r2ut7ResFontFPv(void*, void*);
u16 GetGlyphIndex__Q44nw4r2ut6detail11ResFontBaseCFUs(const void*, u16);
const CharWidths* GetCharWidthsFromIndex__Q44nw4r2ut6detail11ResFontBaseCFUs(const void*, u16);
void GXInitTexObj(GXTexObj*, void*, u16, u16, u32, u32, u32, u8);
void GXInitTexObjLOD(GXTexObj*, u32, u32, f32, f32, f32, u8, u8, u32);
void Font_getTextureByIdx(GameFont*, Texture*, u16);
void Font_init(GameFont*);
GameFont* Font_destroy(GameFont* self, int flag);
extern const char* lbl_1_data_5BD8[6];
extern void* lbl_1_data_5BF0[];

/* Font_ct */
GameFont* Font_ct(GameFont* self) {
    __ct__Q34nw4r2ut7ResFontFv(self);
    self->vtable = lbl_1_data_5BF0;
    self->texObjs = 0;
    self->imageType = 1;
    return self;
}

/* Font_destroy */
GameFont* Font_destroy(GameFont* self, int flag) {
    if (self != 0) {
        self->vtable = lbl_1_data_5BF0;
        __dla__FPv(self->texObjs);
        __dt__Q34nw4r2ut7ResFontFv(self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

/* Font_load */
void Font_load(GameFont* self, const char* name) {
    void* res = getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, 3, name, 0);
    SetResource__Q34nw4r2ut7ResFontFPv(self, res);
    Font_init(self);
}

/* Font_getTextureByCode */
void Font_getTextureByCode(const GameFont* self, Texture* out, u16 code) {
    u16 idx = GetGlyphIndex__Q44nw4r2ut6detail11ResFontBaseCFUs(self, code);
    Font_getTextureByIdx((GameFont*)self, out, idx);
}

/* Font_getTextureByIdx */
void Font_getTextureByIdx(GameFont* self, Texture* out, u16 idx) {
    FontTextureGlyph* tg = self->fontInfo->pGlyph;
    u32 cellsPerSheet = tg->sheetRow * tg->sheetLine;
    u32 idxInSheet = idx % cellsPerSheet;
    u32 row = idxInSheet / tg->sheetRow;
    u32 col = idxInSheet % tg->sheetRow;
    u32 x = col * (tg->cellWidth + 1);
    u32 y = row * (tg->cellHeight + 1);
    const CharWidths* cw = GetCharWidthsFromIndex__Q44nw4r2ut6detail11ResFontBaseCFUs(self, idx);
    out->texObj = &self->texObjs[idx / cellsPerSheet];
    out->left = (x << 15) / tg->sheetWidth;
    out->top = (y << 15) / tg->sheetHeight;
    out->right = ((x + cw->glyphWidth) << 15) / tg->sheetWidth;
    out->bottom = ((y + tg->cellHeight) << 15) / tg->sheetHeight;
}

#pragma dont_inline on
/* Font_init */
void Font_init(GameFont* self) {
    FontTextureGlyph* tg = self->fontInfo->pGlyph;
    self->texObjs = (GXTexObj*)__nwa__FUl(tg->sheetNum * 0x20);
    switch (tg->sheetFormat) {
    case 2:
        self->imageType = 0;
        break;
    case 5:
        self->imageType = 1;
        break;
    }
    for (s32 i = 0; i < tg->sheetNum; i++) {
        GXInitTexObj(&self->texObjs[i], tg->sheetImage + i * tg->sheetSize,
                     tg->sheetWidth, tg->sheetHeight, tg->sheetFormat, 0, 0, 0);
        GXInitTexObjLOD(&self->texObjs[i], 1, 1,
                        0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}
#pragma dont_inline reset


static const char rodanFont[] __attribute__((aligned(4))) = "tt_kart_font_rodan_ntlg_pro_b.brfnt";
static const char kanjiFont[] __attribute__((aligned(4))) = "kart_kanji_font.brfnt";
static const char extensionFont[] __attribute__((aligned(4))) = "tt_kart_extension_font.brfnt";
static const char indicatorFont[] __attribute__((aligned(4))) = "indicator_font.brfnt";
static const char redNumberFont[] __attribute__((aligned(4))) = "mario_font_number_red.brfnt";
static const char blueNumberFont[36] __attribute__((aligned(4))) = "mario_font_number_blue.brfnt";

const char* lbl_1_data_5BD8[6] = {
    rodanFont, kanjiFont, extensionFont, indicatorFont, redNumberFont, blueNumberFont
};

struct FontManager {
    Font* fonts[6];
    ~FontManager() {
        for (int i = 0; i < 6; i++) {
            Font* font = fonts[i];
            if (font != 0) font->destroy(1);
        }
    }
    static void operator delete(void* p) { __dl__FPv(p); }
};

void FontManager_initFont(FontManager* self, u32 index);

/* FontManager_construct */
void FontManager_construct(FontManager* self) {
    self->fonts[0] = 0;
    self->fonts[1] = 0;
    self->fonts[2] = 0;
    self->fonts[3] = 0;
    self->fonts[4] = 0;
    self->fonts[5] = 0;
}

/* FontManager_destroy */
FontManager* FontManager_destroy(FontManager* self, int flag) {
    if (self != 0) {
        Font** font = self->fonts;
        for (int i = 0; i < 6; i++, font++) {
            Font* f = *font;
            if (f != 0) f->destroy(1);
        }
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

/* FontManager_initStaticInstance */
void FontManager_initStaticInstance() {
    FontManager* manager = (FontManager*)__nw__FUl(sizeof(FontManager));
    if (manager != 0) {
        manager->fonts[0] = 0;
        manager->fonts[1] = 0;
        manager->fonts[2] = 0;
        manager->fonts[3] = 0;
        manager->fonts[4] = 0;
        manager->fonts[5] = 0;
    }
    lbl_1_bss_4518 = manager;
}

/* FontManager_destroyStaticInstance */
void FontManager_destroyStaticInstance() {
    delete lbl_1_bss_4518;
    lbl_1_bss_4518 = 0;
}

static inline GameFont* createFont(u32 index) {
    GameFont* font = (GameFont*)__nw__FUl(sizeof(GameFont));
    if (font != 0) Font_ct(font);
    Font_load(font, lbl_1_data_5BD8[index]);
    return font;
}

/* FontManager_init */
void FontManager_init(FontManager* self) {
    FontManager_initFont(self, 0);
    FontManager_initFont(self, 1);
    FontManager_initFont(self, 2);
    FontManager_initFont(self, 3);
    FontManager_initFont(self, 4);
    FontManager_initFont(self, 5);
}

/* FontManager_initFont: loads one font */
void FontManager_initFont(FontManager* self, u32 index) {
    self->fonts[index] = (Font*)createFont(index);
}

/* FontManager_getFont: the font with this file name */
Font* FontManager_getFont(FontManager* self, const char* name) {
    for (int i = 0; i < 6; i++) {
        if (strcmp(name, lbl_1_data_5BD8[i]) == 0) return self->fonts[i];
    }
    return 0;
}

// functions of the base classes that the tables point to
void GetWidth__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetHeight__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetAscent__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetDescent__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetBaselinePos__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetCellHeight__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetCellWidth__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetMaxCharWidth__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetType__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetTextureFormat__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetLineFeed__Q44nw4r2ut6detail11ResFontBaseCFv();
void GetDefaultCharWidths__Q44nw4r2ut6detail11ResFontBaseCFv();
void SetDefaultCharWidths__Q44nw4r2ut6detail11ResFontBaseFRCQ34nw4r2ut10CharWidths();
void SetAlternateChar__Q44nw4r2ut6detail11ResFontBaseFUs();
void SetLineFeed__Q44nw4r2ut6detail11ResFontBaseFi();
void GetCharWidth__Q44nw4r2ut6detail11ResFontBaseCFUs();
void GetCharWidths__Q44nw4r2ut6detail11ResFontBaseCFUs();
void GetGlyph__Q44nw4r2ut6detail11ResFontBaseCFPQ34nw4r2ut5GlyphUs();
void HasGlyph__Q44nw4r2ut6detail11ResFontBaseCFUs();
void GetEncoding__Q44nw4r2ut6detail11ResFontBaseCFv();

void* lbl_1_data_5BF0[] = {
    0, 0, (void*)Font_destroy, (void*)GetWidth__Q44nw4r2ut6detail11ResFontBaseCFv,
    (void*)GetHeight__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetAscent__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetDescent__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetBaselinePos__Q44nw4r2ut6detail11ResFontBaseCFv,
    (void*)GetCellHeight__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetCellWidth__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetMaxCharWidth__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetType__Q44nw4r2ut6detail11ResFontBaseCFv,
    (void*)GetTextureFormat__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetLineFeed__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)GetDefaultCharWidths__Q44nw4r2ut6detail11ResFontBaseCFv, (void*)SetDefaultCharWidths__Q44nw4r2ut6detail11ResFontBaseFRCQ34nw4r2ut10CharWidths,
    (void*)SetAlternateChar__Q44nw4r2ut6detail11ResFontBaseFUs, (void*)SetLineFeed__Q44nw4r2ut6detail11ResFontBaseFi, (void*)GetCharWidth__Q44nw4r2ut6detail11ResFontBaseCFUs, (void*)GetCharWidths__Q44nw4r2ut6detail11ResFontBaseCFUs,
    (void*)GetGlyph__Q44nw4r2ut6detail11ResFontBaseCFPQ34nw4r2ut5GlyphUs, (void*)HasGlyph__Q44nw4r2ut6detail11ResFontBaseCFUs, (void*)GetEncoding__Q44nw4r2ut6detail11ResFontBaseCFv, 0
};

}
