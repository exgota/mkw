// MoviePaneHandler: draws the current picture of a movie in place of a picture pane. The movie comes in three planes
// (brightness and two colors), which the graphics chip turns into a normal picture.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct GXColor {
    u8 r, g, b, a;
};

struct Color {
    u8 r, g, b, a;
    Color() {}
    Color(const Color& other) { *(u32*)this = *(const u32*)&other; }
    Color(u32 value) { *(u32*)this = value; }
    Color(int red, int green, int blue, int alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
    operator u32() const { return *(const u32*)this; }
} __attribute__((aligned(4)));

struct ColorS10 {
    s16 r, g, b, a;
};

// The same color as an argument: it starts on a multiple of 8.
struct ColorS10Argument : ColorS10 {
    ColorS10Argument(const ColorS10& color) : ColorS10(color) {}
} __attribute__((aligned(8)));

namespace nw4r {
namespace ut {
struct Rect {
    f32 left, top, right, bottom;
    Rect() {}
    ~Rect() {}
};
} // namespace ut
} // namespace nw4r

using nw4r::ut::Rect;

struct TexObj {
    u32 data[8];
};

struct TexSRT {
    f32 mTranslateX, mTranslateY;
    f32 mRotate; // 0x8
    f32 mScaleX, mScaleY;
};

extern "C" {
void Panic(const char* file, int line, const char* format, ...);
extern char lbl_1_data_7490[];
extern char lbl_1_data_74C4[];
}

namespace nw4r {
namespace lyt {

struct DrawInfo;

struct Material {
    void* vtable;
    u8 pad04[0xc];
    ColorS10 mTevColors[3]; // 0x10
    GXColor mTevKColors[4]; // 0x28
    u32 mMaxCounts;         // 0x38
    u32 mTexMapCount : 4;   // 0x3c
    u32 mTexSRTCount : 4;
    u32 mCounts : 24;

    const TexSRT* GetTexSRTAry() const;

    const ColorS10& getTevColor(u32 index) const { return mTevColors[index]; }
    const TexSRT& getTexSRT(u32 index) const {
        if (!(index < mTexSRTCount)) {
            Panic(lbl_1_data_74C4, 156, lbl_1_data_7490);
        }
        return GetTexSRTAry()[index];
    }
};

struct Pane {
    virtual void dt(); // 0x08
    virtual const void* getRuntimeTypeInfo() const;
    virtual void calculateMtx(const void* drawInfo);
    virtual void draw(const void* drawInfo);
    virtual void drawSelf(const void* drawInfo); // 0x18
    virtual void v1c();
    virtual void v20();
    virtual Color getVtxColor(u32 corner) const; // 0x24
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual Material* getMaterial() const; // 0x68

    ut::Rect GetPaneRect(const DrawInfo& drawInfo) const;

    u8 pad04[0x80];
    f32 mGlobalMtx[3][4]; // 0x84
    u8 padb4[5];
    u8 mGlobalAlpha; // 0xb9
};

struct Picture : Pane {};

} // namespace lyt
} // namespace nw4r

using nw4r::lyt::DrawInfo;
using nw4r::lyt::Material;
using nw4r::lyt::Pane;
using nw4r::lyt::Picture;

enum VertexColor {
    LEFT_TOP,
    RIGHT_TOP,
    LEFT_BOTTOM,
    RIGHT_BOTTOM,
};

// The planes of the current picture.
struct MovieTexture {
    const u8* mY;
    const u8* mU;
    const u8* mV;
    u16 mWidth;  // 0xc
    u16 mHeight; // 0xe
}; // 0x10

struct MoviePlayer {
    u8 pad00[0xb4];
    MovieTexture mTexture; // 0xb4
    bool mHasTexture;      // 0xc4
    const MovieTexture* getTexture() const { return mHasTexture ? &mTexture : 0; }
};

namespace System {
struct SystemManager {
    static SystemManager* sInstance;
    u8 pad00[0x58];
    s32 mAspectRatio; // 0x58: 0 for 4:3, 1 for 16:9
};
} // namespace System

namespace UI {

enum SectionId {};

struct PaneManager {
    static bool checkForUserInfo(Pane* pane, char info);
};

struct Section {
    static const f32 sWideScaleX; // 4:3 divided by 16:9
    static s32 getSceneId(SectionId section);

    SectionId mId;
    u8 pad004[0x3fc];
    MoviePlayer* mMoviePlayer; // 0x400
};

struct SectionMgr {
    static SectionMgr* sInstance;
    Section* curSection;
};

struct MoviePaneHandler {
    MoviePaneHandler();
    ~MoviePaneHandler();
    void init(const Picture& pane);
    void crop(const Rect& rect);
    void crop(f32 top, f32 bottom, f32 left, f32 right);
    void draw(const DrawInfo& drawInfo);

    Pane* mPane;
    f32 mLeft;   // 0x04
    f32 mTop;    // 0x08
    f32 mRight;  // 0x0c
    f32 mBottom; // 0x10
    bool mIsNarrow; // 0x14: shows only the middle of a wide movie
}; // 0x18

} // namespace UI

using UI::MoviePaneHandler;

extern "C" {

void GXSetCullMode(s32);
void GXLoadPosMtxImm(const f32 (*)[4], u32);
void GXSetCurrentMtx(u32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetNumChans(u8);
void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);
void GXSetNumTexGens(u8);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void GXInvalidateTexAll();
void GXInvalidateVtxCache();
void GXClearVtxDesc();
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetNumIndStages(u8);
void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
void GXSetTevColorS10(s32, ColorS10Argument);
void GXSetTevKColor(s32, GXColor);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
void GXSetTevSwapMode(s32, s32, s32);
void GXSetTevKColorSel(s32, s32);
void GXSetTevKAlphaSel(s32, s32);
void GXSetTevDirect(s32);
void GXSetNumTevStages(u8);
void GXInitTexObj(TexObj*, const void* data, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 hasMipmap);
void GXInitTexObjLOD(TexObj*, s32, s32, f32, f32, f32, u8, u8, s32);
void GXLoadTexObj(const TexObj*, s32);
void GXBegin(s32, s32, u16);
void GXDrawDone();
}

#define GX_FIFO_U8 (*(volatile u8*)0xcc008000)
#define GX_FIFO_S16 (*(volatile s16*)0xcc008000)
#define GX_FIFO_F32 (*(volatile f32*)0xcc008000)

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GX_FIFO_S16 = x;
    GX_FIFO_S16 = y;
    GX_FIFO_S16 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GX_FIFO_U8 = r;
    GX_FIFO_U8 = g;
    GX_FIFO_U8 = b;
    GX_FIFO_U8 = a;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GX_FIFO_F32 = s;
    GX_FIFO_F32 = t;
}


static inline f32 getMin(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 getMax(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline void setEdges(MoviePaneHandler* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->mLeft = getMin(left, right);
    self->mRight = getMax(left, right);
    self->mTop = getMin(top, bottom);
    self->mBottom = getMax(top, bottom);
}

static inline s32 roundToInt(f32 value) {
    return value >= 0.0f ? value + 0.5f : value - 0.5f;
}

static inline void setGray(s32 id, s32 value) {
    Color gray(0);
    gray.r = value;
    gray.g = value;
    gray.b = value;
    ((void (*)(s32, Color))GXSetTevKColor)(id, gray); // copies the color as one word
}

static inline Color multiply(const Color& color, const Color& other) {
    Color result;
    result.r = color.r * other.r / 255;
    result.g = color.g * other.g / 255;
    result.b = color.b * other.b / 255;
    result.a = color.a * other.a / 255;
    return result;
}

// MoviePaneHandler::MoviePaneHandler
UI::MoviePaneHandler::MoviePaneHandler() {
    mPane = 0;
    f32 start = 0.0f;
    f32 end = 1.0f;
    mLeft = start;
    mRight = end;
    mTop = start;
    mBottom = end;
    mIsNarrow = false;
}

// MoviePaneHandler::~MoviePaneHandler
UI::MoviePaneHandler::~MoviePaneHandler() {}

static inline s32 getSceneId() {
    return UI::Section::getSceneId(UI::SectionMgr::sInstance->curSection->mId);
}

// MoviePaneHandler::init
void UI::MoviePaneHandler::init(const Picture& pane) {
    mPane = const_cast<Picture*>(&pane);
    mIsNarrow = getSceneId() != 2 && System::SystemManager::sInstance->mAspectRatio == 0
                   && UI::PaneManager::checkForUserInfo(mPane, 'S');
    if (mIsNarrow) {
        f32 border = 0.5f * (1.0f - UI::Section::sWideScaleX);
        setEdges(this, border, 0.0f, 1.0f - border, 1.0f);
    }
}

// MoviePaneHandler::crop
void UI::MoviePaneHandler::crop(const Rect& rect) {
    if (mIsNarrow) {
        f32 border = 0.5f * (1.0f - UI::Section::sWideScaleX) * (rect.right - rect.left);
        setEdges(this, border + rect.left, rect.top, rect.right - border, rect.bottom);
    } else {
        mLeft = rect.left;
        mTop = rect.top;
        mRight = rect.right;
        mBottom = rect.bottom;
    }
}

// MoviePaneHandler::crop
void UI::MoviePaneHandler::crop(f32 top, f32 bottom, f32 left, f32 right) {
    if (mIsNarrow) {
        f32 border = 0.5f * (1.0f - UI::Section::sWideScaleX) * (right - left);
        setEdges(this, left + border, top, right - border, bottom);
    } else {
        setEdges(this, left, top, right, bottom);
    }
}

// MoviePaneHandler::draw
void UI::MoviePaneHandler::draw(const DrawInfo& drawInfo) {
    MoviePaneHandler* self = this;
    GXSetCullMode(0);
    const MoviePlayer* player = UI::SectionMgr::sInstance->curSection->mMoviePlayer;
    if (player == 0) {
        self->mPane->drawSelf(&drawInfo);
        return;
    }
    const MovieTexture* texture = player->getTexture();
    if (texture == 0) {
        self->mPane->drawSelf(&drawInfo);
        return;
    }

    // The artists chose the kind of picture with the rotation of the pane's texture.
    s32 kind = roundToInt(self->mPane->getMaterial()->getTexSRT(0).mRotate);

    static const GXColor unused = {0, 0, 0, 0}; // still in the constant data of the game
    Color base(255, 255, 255, self->mPane->mGlobalAlpha);
    Color leftTop = multiply(self->mPane->getVtxColor(LEFT_TOP), base);
    Color rightTop = multiply(self->mPane->getVtxColor(RIGHT_TOP), base);
    Color rightBottom = multiply(self->mPane->getVtxColor(RIGHT_BOTTOM), base);
    Color leftBottom = multiply(self->mPane->getVtxColor(LEFT_BOTTOM), base);
    bool hasVtxColors = leftTop != 0xffffffff || rightTop != 0xffffffff || rightBottom != 0xffffffff
                     || leftBottom != 0xffffffff;

    ColorS10 black = self->mPane->getMaterial()->getTevColor(0);
    ColorS10 white = self->mPane->getMaterial()->getTevColor(1);
    bool hasTevColors = black.r != 0 || black.g != 0 || black.b != 0 || black.a != 0 || white.r != 255 || white.g != 255
                     || white.b != 255 || white.a != 255;

    GXLoadPosMtxImm(self->mPane->mGlobalMtx, 0);
    GXSetCurrentMtx(0);
    GXSetBlendMode(1, 4, 5, 15);
    if (hasVtxColors) {
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    } else {
        GXSetNumChans(0);
    }
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x3c, 0, 0x7d);
    GXInvalidateTexAll();
    GXInvalidateVtxCache();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    if (hasVtxColors) {
        GXSetVtxDesc(11, 1);
    }
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 3, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXSetVtxAttrFmt(7, 13, 1, 4, 0);
    GXSetNumIndStages(0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    if (hasTevColors) {
        GXSetTevColorS10(2, self->mPane->getMaterial()->getTevColor(0));
        GXSetTevColorS10(3, self->mPane->getMaterial()->getTevColor(1));
    }

    s32 stage;
    switch (kind) {
    case 1: // brightness only
        GXSetTevOrder(0, 0, 0, 0xff);
        GXSetTevColorIn(0, 8, 15, 15, 15);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 4, 7, 7, 6);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevKAlphaSel(0, 0);
        GXSetTevDirect(0);
        stage = 1;
        break;
    case 2: { // sepia
        static const ColorS10 offset = {20, -2, -41, 255};
        GXSetTevColorS10(1, offset);
        GXSetTevOrder(0, 0, 0, 0xff);
        GXSetTevColorIn(0, 8, 15, 15, 2);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 4, 7, 7, 6);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevKAlphaSel(0, 0);
        GXSetTevDirect(0);
        stage = 1;
        break;
    }
    default: {
        if (kind == 3) { // half of the colors
            static const ColorS10 offset = {-45, 0, -57, 67};
            GXSetTevColorS10(1, offset);
            static const GXColor color0 = {0, 0, 112, 43};
            GXSetTevKColor(0, color0);
            static const GXColor color1 = {89, 0, 0, 91};
            GXSetTevKColor(1, color1);
        } else {
            static const ColorS10 offset = {-90, 0, -114, 135};
            GXSetTevColorS10(1, offset);
            static const GXColor color0 = {0, 0, 226, 88};
            GXSetTevKColor(0, color0);
            static const GXColor color1 = {179, 0, 0, 182};
            GXSetTevKColor(1, color1);
        }
        static const GXColor color2 = {255, 0, 255, 128};
        GXSetTevKColor(2, color2);

        GXSetTevOrder(0, 1, 1, 0xff);
        GXSetTevColorIn(0, 15, 8, 14, 2);
        GXSetTevColorOp(0, 0, 0, 0, 0, 0);
        GXSetTevAlphaIn(0, 7, 4, 6, 1);
        GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
        GXSetTevKColorSel(0, 12);
        GXSetTevKAlphaSel(0, 28);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevDirect(0);

        GXSetTevOrder(1, 1, 2, 0xff);
        GXSetTevColorIn(1, 15, 8, 14, 0);
        GXSetTevColorOp(1, 0, 0, 1, 0, 0);
        GXSetTevAlphaIn(1, 7, 4, 6, 0);
        GXSetTevAlphaOp(1, 1, 0, 0, 0, 0);
        GXSetTevKColorSel(1, 13);
        GXSetTevKAlphaSel(1, 29);
        GXSetTevSwapMode(1, 0, 0);
        GXSetTevDirect(1);

        GXSetTevOrder(2, 0, 0, 0xff);
        GXSetTevColorIn(2, 15, 8, 12, 0);
        GXSetTevColorOp(2, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(2, 4, 7, 7, 0);
        GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(2, 0, 0);
        GXSetTevDirect(2);

        GXSetTevOrder(3, 0xff, 0xff, 0xff);
        GXSetTevColorIn(3, 1, 0, 14, 15);
        GXSetTevColorOp(3, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(3, 7, 7, 7, 6);
        GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(3, 0, 0);
        GXSetTevKColorSel(3, 14);
        GXSetTevKAlphaSel(3, 0);
        GXSetTevDirect(3);
        stage = 4;

        s32 brightness = 0;
        if (kind == 3) {
            brightness = -128;
        }
        if (brightness != 0) {
            if (brightness > 0) {
                setGray(3, brightness);
                GXSetTevColorIn(4, 14, 12, 0, 15);
            } else {
                setGray(3, brightness + 255);
                GXSetTevColorIn(4, 15, 14, 0, 15);
            }
            GXSetTevOrder(4, 0xff, 0xff, 0xff);
            GXSetTevColorOp(4, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(4, 7, 7, 7, 6);
            GXSetTevAlphaOp(4, 0, 0, 0, 1, 0);
            GXSetTevSwapMode(4, 0, 0);
            GXSetTevKColorSel(4, 15);
            GXSetTevKAlphaSel(4, 0);
            GXSetTevDirect(4);
            stage = 5;
        }
    }
    }
    if (hasTevColors) {
        GXSetTevOrder(stage, 0xff, 0xff, 0xff);
        GXSetTevColorIn(stage, 4, 6, 0, 15);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, 3);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(stage, 0, 0);
        stage++;
    }
    if (hasVtxColors) {
        GXSetTevOrder(stage, 0xff, 0xff, 4);
        GXSetTevColorIn(stage, 15, 0, 10, 15);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 0, 5, 7);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(stage, 0, 0);
        stage++;
    }
    GXSetNumTevStages(stage);

    TexObj planeY;
    GXInitTexObj(&planeY, texture->mY, texture->mWidth, texture->mHeight, 1, 0, 0, 0);
    GXInitTexObjLOD(&planeY, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&planeY, 0);
    TexObj planeU;
    GXInitTexObj(&planeU, texture->mU, texture->mWidth >> 1, texture->mHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&planeU, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&planeU, 1);
    TexObj planeV;
    GXInitTexObj(&planeV, texture->mV, texture->mWidth >> 1, texture->mHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&planeV, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&planeV, 2);

    Rect rect = self->mPane->GetPaneRect(drawInfo);
    GXBegin(0x80, 7, 4);
    GXPosition3s16(rect.left, rect.top, 0);
    if (hasVtxColors) {
        GXColor4u8(leftTop.r, leftTop.g, leftTop.b, leftTop.a);
    }
    GXTexCoord2f32(self->mLeft, self->mTop);
    GXPosition3s16(rect.right, rect.top, 0);
    if (hasVtxColors) {
        GXColor4u8(rightTop.r, rightTop.g, rightTop.b, rightTop.a);
    }
    GXTexCoord2f32(self->mRight, self->mTop);
    GXPosition3s16(rect.right, rect.bottom, 0);
    if (hasVtxColors) {
        GXColor4u8(rightBottom.r, rightBottom.g, rightBottom.b, rightBottom.a);
    }
    GXTexCoord2f32(self->mRight, self->mBottom);
    GXPosition3s16(rect.left, rect.bottom, 0);
    if (hasVtxColors) {
        GXColor4u8(leftBottom.r, leftBottom.g, leftBottom.b, leftBottom.a);
    }
    GXTexCoord2f32(self->mLeft, self->mBottom);
    GXDrawDone();
}

extern "C" {
char lbl_1_data_7490[52] = "NW4R:Failed assertion texSRTIdx < mGXMemNum.texSRT";
char lbl_1_data_74C4[] = "material.h";
}
