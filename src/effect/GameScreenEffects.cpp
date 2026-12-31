#include <nw4r/g3d/g3d_resfile.h>
#include <rvl/gx/gxTexFmt.h>
#include <system/RaceConfig.hpp>

namespace nw4r {
namespace g3d {

struct ResTexData {
    ResBlockHeaderData header; // 0x00
    u32 revision;              // 0x08
    s32 toResFileData;         // 0x0c
    s32 toTexData;             // 0x10
    s32 name;                  // 0x14
    u32 flag;                  // 0x18
    u16 width;                 // 0x1c
    u16 height;                // 0x1e
    GXTexFmt fmt;              // 0x20
    u32 mipmap_level;          // 0x24
    f32 min_lod;               // 0x28
    f32 max_lod;               // 0x2c
    s32 original_path;         // 0x30
    s32 toResUserData;         // 0x34
};

class ResTex : public ResCommon<ResTexData> {
public:
    explicit ResTex(void* data) : ResCommon<ResTexData>(data) {}

    static const char* className() { return "ResTex"; }

    ResTexData& ref() {
        if (!IsValid()) {
            const char* fn = refFuncName();
            Panic("g3d_restex_ac.h", 0x26, "%s::%s: Object not valid.", className(), fn);
        }
        return *ptr();
    }

    static const char* refFuncName() { return "ref"; }

    const ResTexData& ref() const {
        if (!IsValid()) {
            const char* fn = refConstFuncName();
            Panic("g3d_restex_ac.h", 0x26, "%s::%s: Object not valid.", className(), fn);
        }
        return *ptr();
    }

    static const char* refConstFuncName() { return "ref"; }

    bool GetTexObjParam(void** ppTexData, u16* pWidth, u16* pHeight,
                        GXTexFmt* pFormat, f32* pMinLod, f32* pMaxLod,
                        u8* pMipMap) const;

    u16 GetWidth() const { return ref().width; }
    u16 GetHeight() const { return ref().height; }
    void* GetTexData() { return ofs_to_ptr<void>(ref().toTexData); }
};

} // namespace g3d
} // namespace nw4r

#pragma legacy_struct_alignment off
union Mtx34 {
    double _align;
    f32 m[3][4];
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
    Vec3() {}
    Vec3(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3& operator=(const Vec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Vector3f {
    f32 x, y, z;
    Vector3f() {}
    Vector3f(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
};

namespace EGG {
struct Matrix34f {
    f32 m[3][4];
    void makeIdentity();
};

class Heap;

class CpuTexture {
public:
    u8 unk00[0x0C];
    u8* image;
    CpuTexture(u16 width, u16 height, GXTexFmt format);
    void alloc(Heap* heap);
};

class CapTexture : public CpuTexture {
public:
    CapTexture(u16 width, u16 height, GXTexFmt format)
        : CpuTexture(width, height, format) {}
    virtual ~CapTexture();
    virtual void configure();
    u8 flags;
    u8 pad15[0x13];
    void copyFromScreen(u16 x, u16 y, bool mipmap, GXTexFmt format);
};

struct RenderMode {
    u32 unk00;
    u16 fbWidth;
    u16 efbHeight;
};

struct Display {
    RenderMode* mRenderMode;
};

class BaseSystem {
public:
    virtual Display* getDisplay();
    static BaseSystem* sSystem;
};

template <typename T>
class TBuffer {
public:
    void errRangeOver();
};
} // namespace EGG

struct ScreenMode {
    u16 width;
    u16 height;
    u8 pad04[8];
};

struct GameScreen {
    s32 active;
    s32 mode;
    f32 mWidth;
    u8 pad0C[4];
    void* ortho;
    u8 pad14[0x34 - 0x14];
    u16 flags;

    void setMode(s32 m) {
        if (mode != m) {
            flags |= 1;
            mode = m;
        }
    }
};

struct ScreenList {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void errRangeOver();
    s32 count;
    GameScreen** screens;

    bool isValid(s32 i) const {
        return i >= 0 && i < count;
    }
    void check(s32 i) {
        if (!isValid(i)) {
            errRangeOver();
        }
    }
    GameScreen* at(s32 i) {
        if (!isValid(i)) {
            errRangeOver();
        }
        return screens[i];
    }
};

struct GameScreenHolder {
    u8 pad00[0x10];
    void* ortho;
};

extern "C" {
extern Vec3 lbl_802A4148;
extern const ScreenMode sTVModeInfo__Q23EGG6Screen[];
extern u32 sTVMode__Q23EGG6Screen;
extern GameScreenHolder* lbl_1_bss_4168;
extern ScreenList lbl_1_bss_4188;

void __destroy_new_array(void* ptr, void* dtor);
u32 __cvt_fp2unsigned(f32 val);

void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(void* list, u16 offset);
void* List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(const void* list, const void* obj);
void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* list, void* obj);

void GXInitTexObj(GXTexObj* obj, void* imagePtr, u16 width, u16 height, GXTexFmt format, u32 wrapS, u32 wrapT, u8 mipmap);
void GXLoadTexObj(GXTexObj* obj, u32 id);
void GXLoadPosMtxImm(const f32 (*mtx)[4], u32 id);
void GXLoadTexMtxImm(const f32 (*mtx)[4], u32 id, u32 type);
void GXSetCurrentMtx(u32 id);
void PSMTXIdentity(f32 (*mtx)[4]);
void GXSetTevColor(u32 id, GXColor color);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 outReg);
void GXSetTevOp(u32 stage, u32 mode);
void GXSetTevSwapMode(u32 stage, u32 rasSel, u32 texSel);
void GXSetTevSwapModeTable(u32 table, u32 r, u32 g, u32 b, u32 a);
void GXSetNumIndStages(u32 n);
void GXSetZCompLoc(u32 beforeTex);
void GXSetAlphaCompare(u32 comp0, u32 ref0, u32 op, u32 comp1, u32 ref1);
void GXSetZMode(u32 compareEnable, u32 func, u32 updateEnable);
void GXSetDither(u32 enable);
void GXSetBlendMode(u32 type, u32 srcFactor, u32 dstFactor, u32 op);
void GXSetCullMode(u32 mode);
void GXSetNumChans(u32 n);
void GXSetNumTexGens(u32 n);
void GXSetNumTevStages(u32 n);
void GXSetChanCtrl(u32 chan, u32 enable, u32 ambSrc, u32 matSrc, u32 lightMask, u32 diffFn, u32 attnFn);
void GXSetChanAmbColor(u32 chan, const GXColor* color);
void GXSetChanMatColor(u32 chan, const GXColor* color);
void GXSetTexCoordGen2(u32 dstCoord, u32 func, u32 srcParam, u32 mtx, u32 normalize, u32 postMtx);
void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u32 frac);
void GXClearVtxDesc(void);
void GXSetVtxDesc(u32 attr, u32 type);
void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
void GXPixModeSync(void);

void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(void* cap, s32 x, s32 y, s32 mipmap, s32 fmt);
bool worldToScreen__10GameScreenFPQ23EGG8Vector3fRCQ23EGG8Vector3f(GameScreen* screen, Vector3f* out, Vector3f world);
void setupOrtho1__10GameScreenFl(void* ortho, s32 arg);
void fn_1_55138(s32);
void fn_1_552A0(s32);
}

// ============================================================================
// Forward declarations of types & functions in this TU
// ============================================================================
struct QuadDrawer;
struct LensFlareTexture;
struct LensFlare;
struct LensFlareMgr;
struct FilterEffect;
struct FilterEffectMgr;
struct CourseFilterEffect;
struct CourseFilterEffectMgr;
struct CreditsBars;
struct ScreenEffects;

struct FlareDesc {
    s16 type;
    u16 pad;
    f32 scale;
    GXColor color;
};

struct RawPtmf {
    s32 delta;
    s32 voff;
    void* fn;
};

class StateTarget {
public:
    void dummy();
};

typedef void (StateTarget::*StatePtmf)();

struct StateEntry {
    u16 id;
    u16 pad;
    StatePtmf onStart;
    StatePtmf onUpdate;
};

struct RawStateEntry {
    u16 id;
    u16 pad;
    RawPtmf onStart;
    RawPtmf onUpdate;
};

template <typename T>
struct TypedStateEntry {
    u16 id;
    void (T::*onStart)();
    void (T::*onUpdate)();
};

extern "C" {
void* QuadDrawer_construct(QuadDrawer* self, const FlareDesc* desc, LensFlareMgr* mgr);
u16 ScreenEffects_getRootScreenWidth();
u16 ScreenEffects_getRootScreenHeight();
void QuadDrawer_draw(QuadDrawer* self, u8 alpha);
void fn_1_3AC10(QuadDrawer* self, const Vec2* dir, f32 px, f32 py);
LensFlareTexture* Texture_construct(LensFlareTexture* self);
void Texture_setPosition(LensFlareTexture* self, f32 x, f32 y);
void fn_1_3ADF4(LensFlareTexture* self);
void fn_1_3AE20(LensFlareTexture* self);
void LensFlare_onFadeOutPrepareStart(LensFlare* self);
void LensFlare_fadeOutPrepareUpdate(LensFlare* self);
void LensFlare_onFadeOutStart();
void LensFlare_fadeOutUpdate(LensFlare* self);
void LensFlare_onNoTargetStart(LensFlare* self);
void LensFlare_noTargetUpdate(LensFlare* self);
void LensFlare_onNormalStateStart(LensFlare* self);
void LensFlare_onNormalStateUpdate(LensFlare* self);
void LensFlare_update(LensFlare* self);
void Vec2_multiplyByScalar(Vec2* dest, const Vec2* src, f32 scale);
void LensFlare_drawQuads(LensFlare* self);
void fn_1_3BAE0(LensFlare* self);
void fn_1_3BB0C(LensFlare* self);
s32 fn_1_3BB14(LensFlare* self, f32 depth);
u32 LensFlareMgr_getBRRESTexCount(LensFlareMgr* self);
void* LensFlareMgr_getRawTexture(LensFlareMgr* self, int idx);
u16 LensFlareMgr_getTextureWidth(LensFlareMgr* self, int idx);
u16 LensFlareMgr_getTextureHeight(LensFlareMgr* self, int idx);
const char* LensFlareMgr_getTextureName(LensFlareMgr* self, int idx);
u32 LensFlareMgr_getTextureFormat(LensFlareMgr* self, int idx);
void LensFlareMgr_update(LensFlareMgr* self);
void LensFlareMgr_drawTextures(LensFlareMgr* self);
void LensFlareMgr_draw(LensFlareMgr* self);
void LensFlareMgr_copyEFBToTextures(LensFlareMgr* self);
void LensFlareMgr_addLensFX(LensFlareMgr* self, void* fx);
void LensFlareMgr_enableExternalLens(LensFlareMgr* self, const Vec3* pos);
Vec3* LensFlareMgr_getTargetPosition(LensFlareMgr* self, s32 idx, Vec3* out);
u8 LensFlareMgr_getScreenPosition(LensFlareMgr* self, s32 idx, Vec3* out, Vec3* target);
void fn_1_3CA78(LensFlareMgr* self, int idx);
void fn_1_3CAA4(LensFlareMgr* self, s32 index);
void FilterEffectMgr_setColor(u32 color, u8 alpha, u8 extra);
void FilterEffect_update(FilterEffect* self);
void FilterEffect_draw(FilterEffect* self);
void FilterEffectMgr_update(FilterEffectMgr* self);
void FilterEffectMgr_draw(FilterEffectMgr* self);
void fn_1_3D69C(FilterEffectMgr* self, s32 index);
void fn_1_3D6C0(FilterEffectMgr* self, s32 index);
void fn_1_3D6F0(void* self);
void CourseFilterEffect_update(CourseFilterEffect* self);
void CourseFilterEffect_draw(CourseFilterEffect* self);
void CourseFilterEffectMgr_update(CourseFilterEffectMgr* self);
void CourseFilterEffectMgr_Draw(CourseFilterEffectMgr* self, s32 idx);
void fn_1_3E360(CourseFilterEffectMgr* self, s32 idx);
void fn_1_3E378(void* self);
void fn_1_3E5F4();
void CreditsBars_init(CreditsBars* self, s32 flag);
void CreditsBars_draw(CreditsBars* self);
void ScreenEffects_update(ScreenEffects* self);
void fn_1_3F014();
void ScreenEffects_draw(ScreenEffects* self);
void ScreenEffects_drawCourseFilterEffects(ScreenEffects* self, s32 idx);
void ScreenEffects_copyEFBToLensFlareTextures(ScreenEffects* self);
void addLensFlare__13ScreenEffectsFPQ26System13MapdataGeoObj(ScreenEffects* self, void* geo);
void ScreenEffects_enableExternalLensFlare(ScreenEffects* self, const Vec3* pos);
void fn_1_3F684(ScreenEffects* self, s32 idx);
void fn_1_3F6AC(ScreenEffects* self, s32 idx);
void startFlash__13ScreenEffectsFUl(ScreenEffects* self, u32 idx);
}

// ============================================================================
// Top-of-file .rodata and .data
// ============================================================================
static const char* sLensFlareBrres = "lensflare.brres";

static const u32 sTexMapIds[8] = {
    0, 1, 2, 3, 4, 5, 6, 7
};

static const FlareDesc sFlareDescs[21] = {
    {  1, 0, 5.0f,   { 0x23, 0x46, 0xAF, 0x00 } },
    { -1, 0, 0.0f,   { 0x00, 0x00, 0x00, 0x00 } },
    {  3, 0, 0.35f,  { 0x64, 0x64, 0xC8, 0x00 } },
    {  3, 0, 0.5f,   { 0x4B, 0xAA, 0x4B, 0x00 } },
    {  0, 0, 1.0f,   { 0x7D, 0x7D, 0x32, 0x00 } },
    {  0, 0, 0.75f,  { 0x3C, 0x1E, 0x1E, 0x00 } },
    { -1, 0, 0.0f,   { 0x00, 0x00, 0x00, 0x00 } },
    { -1, 0, 0.0f,   { 0x00, 0x00, 0x00, 0x00 } },
    {  1, 0, 0.175f, { 0xF5, 0xA0, 0xFF, 0x00 } },
    {  0, 0, 1.685f, { 0x7D, 0x1E, 0x00, 0x00 } },
    {  3, 0, 0.4f,   { 0x7D, 0x4B, 0x4B, 0x00 } },
    {  3, 0, 0.5f,   { 0xAA, 0x7D, 0x4B, 0x00 } },
    {  3, 0, 0.785f, { 0x64, 0x96, 0xC3, 0x00 } },
    {  0, 0, 1.135f, { 0x00, 0x32, 0x7D, 0x00 } },
    {  1, 0, 0.15f,  { 0xB9, 0xC8, 0xFF, 0x00 } },
    {  1, 0, 1.9f,   { 0x96, 0x28, 0x28, 0x00 } },
    {  0, 0, 2.5f,   { 0x2D, 0x8C, 0x91, 0x00 } },
    {  0, 0, 1.0f,   { 0x1E, 0x64, 0xAF, 0x00 } },
    { -1, 0, 0.0f,   { 0x00, 0x00, 0x00, 0x00 } },
    { -1, 0, 0.0f,   { 0x00, 0x00, 0x00, 0x00 } },
    {  2, 0, 5.0f,   { 0xFF, 0xFF, 0xFF, 0x00 } },
};

template <typename T>
struct StateMachine {
    virtual ~StateMachine() {
        delete[] stateTable;
    }
    u16 state;
    u16 pad06;
    s32 nextState;
    u32 timer;
    u16 stateCount;
    u16 pad12;
    u16* stateTable;
    const StateEntry* states;
    StateTarget* target;

    inline StateMachine() : state(0), nextState(-1), timer(0) {}
    inline StateMachine(int) : state(0), nextState(-1), timer(0), stateCount(0), states(0), target(0) {}
};

struct QuadDrawer {
    u32 texMap;
    f32 posX;
    f32 posY;
    u8 pad0C[8];
    f32 width;
    f32 height;
    EGG::Matrix34f matrix;
    GXColor color;
    u8 flag50;
};

struct LensFlareTexture {
    EGG::CapTexture* texture;
    u16 x;
    u16 y;
    u16 copyX;
    u16 copyY;
    u8 enabled;
    u8 hasMinMax;
    u16 pad;
    s32 minValue;
    s32 maxValue;
};

struct LensFlare : StateMachine<LensFlare> {
    LensFlareMgr* mgr;
    s16 alpha;
    u16 pad26;
    f32 screenX;
    f32 screenY;
    s32 screenIndex;
    Vec3* targetPos;
    u8 pad38[0x44 - 0x38];
    QuadDrawer* quads[21];
    LensFlareTexture* capture;
    u32 depthBias;
    u8 onScreen;

    LensFlare(LensFlareMgr* arg1, s32 arg2);
    virtual ~LensFlare();
};

struct LensFXSrc {
    u8 pad00[4];
    Vec3 pos;
};

struct LensFX {
    LensFXSrc* src;
};

struct LensFXNode {
    LensFX* fx;
    Vec3 pos;
    u8 pad10[8];
};

struct LensFlareMgr {
    virtual ~LensFlareMgr();
    u8 list[0x0C];
    nw4r::g3d::ResFile resFile;
    GXTexObj* texObjs;
    GXTexFmt* formats;
    LensFlare** flares;
    s32 flareCount;
    ScreenEffects* owner;
    u8 externalEnabled;
    u8 pad29[3];
    Vec3 externalPos;
    f32* invXScales;
    f32* xScales;

    LensFlareMgr(ScreenEffects* owner_, s32 count);
};

struct FilterEffect : StateMachine<FilterEffect> {
    f32 alpha;
    s32 index;
    f32 width;
    f32 height;
    u32 unk30;
    u8 flag34;

    FilterEffect(s32 idx);
    virtual ~FilterEffect() {}
    void onNoFilterStart();
    void onFadeInStart();
    void fadeInUpdate();
    void onFadeOutStart();
    void fadeOutUpdate();
    void onHoldStart();
    void holdUpdate();
    void onWaitStart();
    void waitUpdate();
    void onCooldownStart();
    void cooldownUpdate();
};

struct FilterEffectMgr {
    virtual ~FilterEffectMgr();
    FilterEffect** effects;
    s32 count;

    FilterEffectMgr(s32 cnt);
};

struct CourseFilterEffect : StateMachine<CourseFilterEffect> {
    u8 r;
    u8 g;
    u8 b;
    u8 pad23;
    f32 alpha;
    s32 index;
    f32 width;
    f32 height;
    u32 pad34;

    CourseFilterEffect(s32 idx);
    virtual ~CourseFilterEffect() {}
    void onNoFilterStart();
    void onWhiteFilterPrepareStart();
    void whiteFilterPrepareUpdate();
    void onWhiteFilterStart();
    void whiteFilterUpdate();
    void onBlackFilterStart();
    void blackFilterUpdate();
    void onAlphaFadeoutStart();
    void alphaFadeoutUpdate();
};

struct CourseFilterEffectMgr {
    virtual ~CourseFilterEffectMgr();
    CourseFilterEffect** effects;
    s32 count;

    CourseFilterEffectMgr(s32 cnt);
};

struct CreditsBars {
    virtual ~CreditsBars() {}
    f32 width;
    f32 height;
    const f32* bar;
    u8 enabled;

    CreditsBars();
};

struct ScreenEffects {
    virtual ~ScreenEffects();
    s32 count;
    LensFlareMgr* lens;
    FilterEffectMgr* filters;
    CourseFilterEffectMgr* flashes;
    CreditsBars* bars;
    u8 lensEnabled;
    u8 filtersEnabled;

    ScreenEffects(s32 cnt);
};

// FilterEffect state table + settings (.data 0x808B3CC8..0x808B3D78)
static const TypedStateEntry<FilterEffect> sFilterStates[6] = {
    { 0, &FilterEffect::onFadeInStart,   &FilterEffect::fadeInUpdate },
    { 1, &FilterEffect::onFadeOutStart,  &FilterEffect::fadeOutUpdate },
    { 2, &FilterEffect::onHoldStart,     &FilterEffect::holdUpdate },
    { 3, &FilterEffect::onWaitStart,     &FilterEffect::waitUpdate },
    { 4, &FilterEffect::onCooldownStart, &FilterEffect::cooldownUpdate },
    { 5, &FilterEffect::onNoFilterStart, 0 },
};

static u8 sFilterR = 0xE6;
static u8 sFilterG = 0xE6;
static u8 sFilterB = 0xE6;
static u8 sFilterEnabled = 1;
static u8 sFilterMaxAlpha = 0x4B;

// CourseFilterEffect state table (.data 0x808B3D78..0x808B3E04)
static const TypedStateEntry<CourseFilterEffect> sCourseFilterStates[5] = {
    { 0, &CourseFilterEffect::onWhiteFilterPrepareStart, &CourseFilterEffect::whiteFilterPrepareUpdate },
    { 1, &CourseFilterEffect::onWhiteFilterStart,        &CourseFilterEffect::whiteFilterUpdate },
    { 2, &CourseFilterEffect::onBlackFilterStart,        &CourseFilterEffect::blackFilterUpdate },
    { 3, &CourseFilterEffect::onAlphaFadeoutStart,       &CourseFilterEffect::alphaFadeoutUpdate },
    { 4, &CourseFilterEffect::onNoFilterStart,           0 },
};

// ============================================================================
// Inline helpers
// ============================================================================
static inline GameScreen* getScreen(s32 idx) {
    GameScreen* screen = lbl_1_bss_4188.at(idx);
    screen->active = 1;
    screen->setMode(1);
    return screen;
}

static inline void checkScreen(s32 idx) {
    lbl_1_bss_4188.check(idx);
}

template <typename T>
static inline void updateStateMachine(StateMachine<T>* effect) {
    const StateEntry* st;
    if (effect->nextState >= 0) {
        effect->state = effect->nextState;
        effect->nextState = -1;
        effect->timer = 0;
        st = &effect->states[effect->stateTable[effect->state]];
        if (st->onStart) {
            (effect->target->*st->onStart)();
        }
    } else {
        effect->timer++;
        st = &effect->states[effect->stateTable[effect->state]];
    }
    if (st->onUpdate) {
        (effect->target->*st->onUpdate)();
    }
}

static inline void DrawQuadsInline(LensFlare* flare) {
    for (s32 j = 0; j < 0x15; j++) {
        if (flare->quads[j]) {
            QuadDrawer_draw(flare->quads[j], (u8)flare->alpha);
        }
    }
}

// ============================================================================
// 1. QuadDrawer_construct .. ScreenEffects_getRootScreenHeight
// ============================================================================
#pragma legacy_struct_alignment on

extern "C" void* QuadDrawer_construct(QuadDrawer* self, const FlareDesc* desc, LensFlareMgr* mgr) {
    self->texMap = sTexMapIds[desc->type];
    GXColor col;
    *(u32*)&col = 0;
    col.r = desc->color.r;
    col.g = desc->color.g;
    col.b = desc->color.b;
    self->color = col;

    checkScreen(0);
    s32 w1 = ScreenEffects_getRootScreenWidth();
    s32 w2 = ScreenEffects_getRootScreenWidth();
    f32 scaleX = (f32)(w2 / w1);

    checkScreen(0);
    s32 h1 = ScreenEffects_getRootScreenHeight();
    s32 h2 = ScreenEffects_getRootScreenHeight();
    f32 scaleY = (f32)(h2 / h1);

    f32 scale = (scaleX < scaleY) ? scaleX : scaleY;

    nw4r::g3d::ResTex texW = mgr->resFile.GetResTex((int)desc->type);
    self->width = scale * (desc->scale * (f32)texW.GetWidth());

    nw4r::g3d::ResTex texH = mgr->resFile.GetResTex((int)desc->type);
    self->height = scale * (desc->scale * (f32)texH.GetHeight());

    if ((s32)LensFlareMgr_getTextureFormat(mgr, desc->type) >= 0 &&
        (s32)LensFlareMgr_getTextureFormat(mgr, desc->type) <= 3) {
        self->flag50 = 1;
    } else {
        self->flag50 = 0;
    }
    self->posY = 0.0f;
    self->posX = 0.0f;
    return self;
}

template <>
void EGG::TBuffer<GameScreen*>::errRangeOver() {
}

#pragma dont_inline on
extern "C" u16 ScreenEffects_getRootScreenWidth() {
    return sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].width;
}

extern "C" u16 ScreenEffects_getRootScreenHeight() {
    return sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].height;
}
#pragma dont_inline reset

// ============================================================================
// 5. QuadDrawer_draw .. LensFlare_destroy
// ============================================================================
extern "C" void QuadDrawer_draw(QuadDrawer* self, u8 alpha) {
    GXLoadPosMtxImm(self->matrix.m, 0);
    self->color.a = 0;
    GXSetTevColor(1, self->color);
    self->color.a = alpha;
    GXSetTevColor(2, self->color);
    GXSetTevOrder(0, 0, self->texMap, 0xFF);
    if (self->flag50 != 0) {
        GXSetTevColorIn(0, 2, 4, 8, 15);
    } else {
        GXSetTevColorIn(0, 8, 8, 9, 15);
    }
    f32 halfW = 0.5f * self->width;
    f32 halfH = 0.5f * self->height;
    f32 center = 0.0f;
    GXBegin(0x80, 0, 4);
    *(volatile f32*)0xCC008000 = center - halfW;
    *(volatile f32*)0xCC008000 = center - halfH;
    *(volatile f32*)0xCC008000 = -1000.0f;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile f32*)0xCC008000 = center + halfW;
    *(volatile f32*)0xCC008000 = center - halfH;
    *(volatile f32*)0xCC008000 = -1000.0f;
    *(volatile u8*)0xCC008000 = 2;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile f32*)0xCC008000 = center + halfW;
    *(volatile f32*)0xCC008000 = center + halfH;
    *(volatile f32*)0xCC008000 = -1000.0f;
    *(volatile u8*)0xCC008000 = 2;
    *(volatile u8*)0xCC008000 = 2;
    *(volatile f32*)0xCC008000 = center - halfW;
    *(volatile f32*)0xCC008000 = center + halfH;
    *(volatile f32*)0xCC008000 = -1000.0f;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile u8*)0xCC008000 = 2;
}

extern "C" void fn_1_3AC10(QuadDrawer* self, const Vec2* dir, f32 px, f32 py) {
    Vec3 right(dir->y, -dir->x, 0.0f);
    Vec3 up(dir->x, dir->y, 0.0f);
    Vec3 pos(px, py, 0.0f);
    self->matrix.makeIdentity();
    self->matrix.m[0][0] = right.x;
    self->matrix.m[1][0] = right.y;
    self->matrix.m[2][0] = right.z;
    self->matrix.m[0][1] = up.x;
    self->matrix.m[1][1] = up.y;
    self->matrix.m[2][1] = up.z;
    self->matrix.m[0][2] = lbl_802A4148.x;
    self->matrix.m[1][2] = lbl_802A4148.y;
    self->matrix.m[2][2] = lbl_802A4148.z;
    self->matrix.m[0][3] = pos.x;
    self->matrix.m[1][3] = pos.y;
    self->matrix.m[2][3] = pos.z;
}

extern "C" LensFlareTexture* Texture_construct(LensFlareTexture* self) {
    self->texture = new EGG::CapTexture(4, 4, (GXTexFmt)0x16);
    self->texture->configure();
    self->texture->flags |= 0x10;
    self->texture->flags &= ~0x08;
    self->texture->alloc(0);
    self->enabled = 0;
    self->hasMinMax = 0;
    self->minValue = -1;
    self->maxValue = -1;
    self->y = 0;
    self->x = 0;
    self->copyY = 0;
    self->copyX = 0;
    return self;
}

extern "C" void Texture_setPosition(LensFlareTexture* self, f32 x, f32 y) {
    s32 ix = (s32)x;
    s32 iy = (s32)y;
    self->x = ix;
    self->y = iy;
    self->copyX = (ix - 1) & 0xFFFC;
    self->copyY = (iy - 1) & 0xFFFC;
}

extern "C" void fn_1_3ADF4(LensFlareTexture* self) {
    if (self->enabled == 0)
        return;
    self->texture->copyFromScreen(self->copyX, self->copyY, false, (GXTexFmt)-1);
}

static inline void scanTexel(LensFlareTexture* self, u32 dx, u32 dy, u32* minValue, u32* maxValue) {
    u8* image = self->texture->image;
    u16 a = *(u16*)(image + ((dx + dy * 4) << 1));
    u16 b = *(u16*)(image + ((dx + dy * 4) << 1) + 0x20);
    u32 value = ((u32)(a & 0xFF) << 16) | b;
    if (*minValue > value)
        *minValue = value;
    if (*maxValue < value)
        *maxValue = value;
}

extern "C" void fn_1_3AE20(LensFlareTexture* self) {
    if (self->enabled == 0)
        return;
    u32 minValue = 0xFFFFFFFF;
    u32 maxValue = 0;
    for (s32 row = 0; row < 3; row++) {
        s32 py = self->y - 1 + row;
        u32 dy = (u32)(py - self->copyY);
        if (dy <= 3) {
            for (s32 col = 0; col < 3; col++) {
                s32 px = self->x - 1 + col;
                u32 dx = (u32)(px - self->copyX);
                if (dx <= 3)
                    scanTexel(self, dx, dy, &minValue, &maxValue);
            }
        }
    }
    if (minValue == 0xFFFFFFFF)
        return;
    if (maxValue == 0)
        return;
    self->minValue = minValue;
    self->maxValue = maxValue;
    self->hasMinMax = 1;
}

static const RawStateEntry sLensFlareStates[4] = {
    { 0, 0, { 0, -1, (void*)LensFlare_onNoTargetStart },       { 0, -1, (void*)LensFlare_noTargetUpdate } },
    { 1, 0, { 0, -1, (void*)LensFlare_onFadeOutPrepareStart }, { 0, -1, (void*)LensFlare_fadeOutPrepareUpdate } },
    { 2, 0, { 0, -1, (void*)LensFlare_onFadeOutStart },        { 0, -1, (void*)LensFlare_fadeOutUpdate } },
    { 3, 0, { 0, -1, (void*)LensFlare_onNormalStateStart },    { 0, -1, (void*)LensFlare_onNormalStateUpdate } },
};

LensFlare::LensFlare(LensFlareMgr* arg1, s32 arg2) : StateMachine<LensFlare>(0) {
    mgr = arg1;
    screenIndex = arg2;
    for (int i = 0; i < 21; i++) {
        if (sFlareDescs[i].type >= 0) {
            QuadDrawer* obj = (QuadDrawer*)::operator new(0x54);
            if (obj != 0) {
                obj = (QuadDrawer*)QuadDrawer_construct(obj, &sFlareDescs[i], arg1);
            }
            ((QuadDrawer**)((u8*)quads + i * 4))[0] = obj;
        } else {
            ((QuadDrawer**)((u8*)quads + i * 4))[0] = 0;
        }
    }
    target = (StateTarget*)this;
    states = (const StateEntry*)sLensFlareStates;
    stateCount = 4;
    stateTable = new u16[4];
    stateTable[0] = 0xFFFF;
    stateTable[1] = 0xFFFF;
    stateTable[2] = 0xFFFF;
    stateTable[3] = 0xFFFF;
    stateTable[0] = 0;
    stateTable[1] = 1;
    stateTable[2] = 2;
    stateTable[3] = 3;
    alpha = 0;
    LensFlareTexture* tex = (LensFlareTexture*)::operator new(sizeof(LensFlareTexture));
    if (tex != 0) {
        Texture_construct(tex);
    }
    capture = tex;
    depthBias = 0;
}

LensFlare::~LensFlare() {
    LensFlare* walk = this;
    for (s32 i = 0; i < 21; i++) {
        QuadDrawer* p = walk->quads[0];
        if (p != 0) {
            if (p != 0)
                ::operator delete(p);
        }
        walk = (LensFlare*)((u8*)walk + 4);
    }
}

// ============================================================================
// 14. LensFlare_onFadeOutPrepareStart .. LensFlare_noTargetUpdate
// ============================================================================
static inline void setFlarePos(LensFlare* self, f32 x, f32 y) {
    self->screenX = x;
    self->screenY = y;
}

static inline void setXY(Vec3& v, f32 x, f32 y) {
    v.x = x;
    v.y = y;
}

static inline f32 getZ(const Vec3& v) { return v.z; }

static inline FilterEffect* getFilterEntry(LensFlare* self) {
    return self->mgr->owner->filters->effects[self->screenIndex];
}

extern "C" void LensFlare_onFadeOutPrepareStart(LensFlare* self) {
    FilterEffect* entry;
    if (self->onScreen == 0)
        return;
    entry = getFilterEntry(self);
    if (entry->state != 5)
        return;
    entry->nextState = 0;
}

extern "C" void LensFlare_fadeOutPrepareUpdate(LensFlare* self) {
    Vec3 pos;
    u8 blocked;
    s32 found;
    u32 depth;
    LensFlareTexture* capture;
    s32 iy;
    s32 ix;

    if (self->alpha < 0x28)
        self->alpha = self->alpha + 2;
    if (self->alpha > 0x28)
        self->alpha = 0x28;

    found = LensFlareMgr_getScreenPosition(self->mgr, self->screenIndex, &pos, self->targetPos);
    self->onScreen = found;
    if (found) {
        blocked = 0;
        depth = (u32)(16777215.0f * getZ(pos));
        if (depth >= 0xFFFFE0) {
            blocked = 1;
        } else {
            capture = self->capture;
            if (capture->hasMinMax) {
                if ((u32)capture->maxValue < depth - self->depthBias)
                    blocked = 1;
            }
        }
        if (blocked)
            found = 0;
    }

    if (found) {
        setFlarePos(self, pos.x, pos.y);
        self->capture->enabled = 1;
        capture = self->capture;
        f32 x;
        f32 y;
        y = pos.y;
        x = pos.x;
        ix = (s32)x;
        iy = (s32)y;
        capture->x = ix;
        capture->y = iy;
        capture->copyX = (ix - 1) & 0xfffc;
        capture->copyY = (iy - 1) & 0xfffc;
    } else {
        self->nextState = 2;
    }
}

extern "C" void LensFlare_onFadeOutStart() {
}

extern "C" void LensFlare_fadeOutUpdate(LensFlare* self) {
    Vec3 pos;
    if (self->alpha > 0) {
        self->alpha = self->alpha - 4;
        if (self->alpha < 0)
            self->alpha = 0;
    }
    if (self->alpha <= 0) {
        self->nextState = 0;
    } else {
        setXY(pos, self->screenX, self->screenY);
        pos.z = 0.0f;
        self->onScreen = LensFlareMgr_getScreenPosition(self->mgr, self->screenIndex, &pos, self->targetPos);
        setFlarePos(self, pos.x, pos.y);
    }
}

extern "C" void LensFlare_onNoTargetStart(LensFlare* self) {
    FilterEffect* entry;
    self->targetPos = 0;
    self->capture->enabled = 0;
    entry = getFilterEntry(self);
    if (entry->state == 5)
        return;
    if (entry->state == 4)
        return;
    entry->flag34 = 1;
    entry->nextState = 1;
}

extern "C" void LensFlare_noTargetUpdate(LensFlare* self) {
    Vec3 pos;
    Vec3* target = LensFlareMgr_getTargetPosition(self->mgr, self->screenIndex, &pos);
    self->targetPos = target;
    if (target) {
        setFlarePos(self, pos.x, pos.y);
        self->nextState = 3;
    }
}

// ============================================================================
// 20. LensFlare_onNormalStateStart .. LensFlareMgr_construct
// ============================================================================
extern "C" void LensFlare_onNormalStateStart(LensFlare* self) {
    Vec3 hit;
    u8 ok = LensFlareMgr_getScreenPosition(self->mgr, self->screenIndex, &hit, self->targetPos);
    self->onScreen = ok;
    if (ok) {
        self->capture->enabled = 1;
        f32 x = hit.x;
        f32 y = hit.y;
        LensFlareTexture* cap;
        s32 iy;
        s32 ix;
        ix = (s32)x;
        cap = self->capture;
        iy = (s32)y;
        s32 ax = (ix - 1) & 0xFFFC;
        cap->x = ix;
        cap->y = iy;
        s32 ay = (iy - 1) & 0xFFFC;
        cap->copyX = ax;
        cap->copyY = ay;
        self->capture->hasMinMax = 0;
    } else {
        self->nextState = 0;
    }
}

extern "C" void LensFlare_onNormalStateUpdate(LensFlare* self) {
    Vec3 hit;
    s32 hidden;
    u8 ok = LensFlareMgr_getScreenPosition(self->mgr, self->screenIndex, &hit, self->targetPos);
    self->onScreen = ok;
    LensFlareTexture* cap = self->capture;
    u8 occluded = cap->hasMinMax;
    if (!occluded) {
        if (ok) {
            f32 x;
            f32 y;
            y = hit.y;
            x = hit.x;
            self->screenX = x;
            self->screenY = y;
            f32 tx = hit.x;
            f32 ty = hit.y;
            s32 iy;
            s32 ix;
            ix = (s32)tx;
            iy = (s32)ty;
            cap->x = ix;
            cap->y = iy;
            cap->copyX = (ix - 1) & 0xFFFC;
            cap->copyY = (iy - 1) & 0xFFFC;
        } else {
            self->nextState = 0;
        }
    } else {
        u32 sample;
        hidden = 0;
        f32 d = hit.z;
        sample = __cvt_fp2unsigned(16777215.0f * d);
        if (sample >= 0xFFFFE0) {
            hidden = 1;
        } else if (occluded) {
            if ((u32)cap->maxValue < sample - self->depthBias) {
                hidden = 1;
            }
        }
        if (hidden) {
            self->nextState = 0;
        } else {
            self->nextState = 1;
        }
    }
}

extern "C" void LensFlare_update(LensFlare* self) {
    const StateEntry* state;
    if (self->nextState >= 0) {
        self->state = self->nextState;
        self->nextState = -1;
        self->timer = 0;
        state = &self->states[self->stateTable[self->state]];
        if (state->onStart) {
            (self->target->*state->onStart)();
        }
    } else {
        self->timer++;
        state = &self->states[self->stateTable[self->state]];
    }
    if (state->onUpdate) {
        (self->target->*state->onUpdate)();
    }
    if (self->alpha > 0) {
        Vec2 screen;
        Vec2 pos;
        Vec2 center;
        Vec2 dir;
        checkScreen(self->screenIndex);
        screen.x = ScreenEffects_getRootScreenWidth();
        checkScreen(self->screenIndex);
        f32 sy = ScreenEffects_getRootScreenHeight();
        f32 py = self->screenY;
        f32 xScale = self->mgr->xScales[self->screenIndex];
        f32 px = self->screenX * xScale;
        pos.y = py;
        screen.y = sy;
        pos.x = px;
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
            pos.x = screen.x - pos.x;
        }
        center.y = 0.5f * screen.y;
        center.x = 0.5f * screen.x;
        f32 dy = center.y - pos.y;
        f32 dx = center.x - pos.x;
        dir.x = dx;
        dir.y = dy;
        ((EGG::Vector2f*)&dir)->normalise();
        f32 scale = 1.0f / __fabsf(dir.y);
        for (s32 i = 0; i < 0x15; i++) {
            if (self->quads[i]) {
                Vec2 offset;
                Vec2 step;
                Vec2 scaled;
                Vec2_multiplyByScalar(&step, &dir, 15.0f);
                Vec2_multiplyByScalar(&scaled, &step, i);
                Vec2_multiplyByScalar(&offset, &scaled, scale);
                fn_1_3AC10(self->quads[i], &dir, pos.x + offset.x, pos.y + offset.y);
            }
        }
    }
}

#pragma dont_inline on
extern "C" void Vec2_multiplyByScalar(Vec2* dest, const Vec2* src, f32 scale) {
    dest->y = src->y * scale;
    dest->x = src->x * scale;
}
#pragma dont_inline reset

extern "C" void LensFlare_drawQuads(LensFlare* self) {
    LensFlare* walk;
    s32 j;
    walk = self;
    j = 0;
    for (; j < 0x15; j++) {
        QuadDrawer* quad = walk->quads[0];
        if (quad) {
            QuadDrawer_draw(quad, (u8)self->alpha);
        }
        walk = (LensFlare*)((u8*)walk + 4);
    }
}

extern "C" void fn_1_3BAE0(LensFlare* self) {
    LensFlareTexture* cap = self->capture;
    if (cap->enabled) {
        copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(cap->texture, cap->copyX, cap->copyY, 0, -1);
    }
}

extern "C" void fn_1_3BB0C(LensFlare* self) {
    fn_1_3AE20(self->capture);
}

extern "C" s32 fn_1_3BB14(LensFlare* self, f32 depth) {
    s32 hidden;
    u32 sample;
    hidden = 0;
    sample = __cvt_fp2unsigned(16777215.0f * depth);
    if (sample >= 0xFFFFE0) {
        return 1;
    }
    LensFlareTexture* cap = self->capture;
    if (cap->hasMinMax) {
        if ((u32)cap->maxValue < sample - self->depthBias) {
            hidden = 1;
        }
    }
    return hidden;
}

static inline void initOneTex(LensFlareMgr* self, u32 i) {
    GXTexFmt fmt = self->formats[i];
    u16 h = self->resFile.GetResTex((int)i).GetHeight();
    u16 w = self->resFile.GetResTex((int)i).GetWidth();
    void* raw = self->resFile.GetResTex((int)i).GetTexData();
    GXInitTexObj(&self->texObjs[i], raw, w, h, fmt, 2, 2, 0);
}

LensFlareMgr::LensFlareMgr(ScreenEffects* owner_, s32 count) : flareCount(count), owner(owner_) {
    List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(list, 0x10);
    void* data = System::ResourceManager::getInstance()->getFile(0, sLensFlareBrres, 0);
    resFile = nw4r::g3d::ResFile(data);
    texObjs = (GXTexObj*)::operator new[](resFile.GetResTexNumEntries() * sizeof(GXTexObj));
    formats = (GXTexFmt*)::operator new[](resFile.GetResTexNumEntries() * sizeof(GXTexFmt));
    for (u32 i = 0; i < resFile.GetResTexNumEntries(); i++) {
        nw4r::g3d::ResTex tex = resFile.GetResTex((int)i);
        tex.GetTexObjParam(0, 0, 0, &formats[i], 0, 0, 0);
    }
    for (u32 i = 0; i < resFile.GetResTexNumEntries(); i++) {
        initOneTex(this, i);
    }
    flares = new LensFlare*[count];
    xScales = new f32[count];
    invXScales = new f32[count];
    for (s32 i = 0; i < count; i++) {
        flares[i] = new LensFlare(this, i);
        GameScreen* screen = getScreen(i);
        EGG::RenderMode* rm = EGG::BaseSystem::sSystem->getDisplay()->mRenderMode;
        xScales[i] = (f32)(u16)(s32)screen->mWidth / (f32)rm->fbWidth;
        s32 scrW2 = (s32)screen->mWidth;
        u16 fbW2 = EGG::BaseSystem::sSystem->getDisplay()->mRenderMode->fbWidth;
        invXScales[i] = (f32)fbW2 / (f32)(u16)scrW2;
    }
}

LensFlareMgr::~LensFlareMgr() {
    delete[] flares;
    delete[] texObjs;
    delete[] formats;
    LensFXNode* node = (LensFXNode*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(list, 0);
    while (node) {
        LensFXNode* next = (LensFXNode*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(list, node);
        if (node) {
            ::operator delete(node);
        }
        node = next;
    }
}

extern "C" u32 LensFlareMgr_getBRRESTexCount(LensFlareMgr* self) {
    return self->resFile.GetResTexNumEntries();
}

extern "C" void* LensFlareMgr_getRawTexture(LensFlareMgr* self, int idx) {
    nw4r::g3d::ResTex tex = self->resFile.GetResTex(idx);
    nw4r::g3d::ResTexData& d = tex.ref();
    if (d.toTexData) {
        return (u8*)&d + d.toTexData;
    }
    return 0;
}

extern "C" u16 LensFlareMgr_getTextureWidth(LensFlareMgr* self, int idx) {
    nw4r::g3d::ResTex tex = self->resFile.GetResTex(idx);
    return tex.GetWidth();
}

extern "C" u16 LensFlareMgr_getTextureHeight(LensFlareMgr* self, int idx) {
    nw4r::g3d::ResTex tex = self->resFile.GetResTex(idx);
    return tex.GetHeight();
}

extern "C" const char* LensFlareMgr_getTextureName(LensFlareMgr* self, int idx) {
    const nw4r::g3d::ResTex tex = self->resFile.GetResTex(idx);
    const nw4r::g3d::ResTexData& d = tex.ref();
    if (d.name) {
        return (const char*)((const u8*)&d + d.name);
    }
    return 0;
}

extern "C" u32 LensFlareMgr_getTextureFormat(LensFlareMgr* self, int idx) {
    return (u32)self->formats[idx];
}

extern "C" void LensFlareMgr_update(LensFlareMgr* self) {
    s32 i;
    s32 off;
    off = 0;
    i = 0;
    for (; i < self->flareCount; i++) {
        LensFlare_update(self->flares[i]);
        off += 4;
    }
    self->externalEnabled = 0;
}

extern "C" void LensFlareMgr_drawTextures(LensFlareMgr* self) {
    GXSetNumChans(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 1, 0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTevAlphaIn(0, 1, 2, 4, 7);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);

    const u32* mapIds = sTexMapIds;
    u32 off;
    u32 i;
    i = 0;
    off = 0;
    for (; i < self->resFile.GetResTexNumEntries(); i++) {
        GXLoadTexObj((GXTexObj*)((u8*)self->texObjs + off), *mapIds);
        mapIds++;
        off += 0x20;
    }
}

extern "C" void LensFlareMgr_draw(LensFlareMgr* self) {
    LensFlareMgr_drawTextures(self);
    for (s32 i = 0; i < self->flareCount; i++) {
        DrawQuadsInline(self->flares[i]);
    }
}

extern "C" void LensFlareMgr_copyEFBToTextures(LensFlareMgr* self) {
    s32 i;
    s32 off;
    off = 0;
    i = 0;
    for (; i < self->flareCount; i++) {
        LensFlare* flare = *(LensFlare**)((u8*)self->flares + off);
        LensFlareTexture* cap = flare->capture;
        if (cap->enabled) {
            copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(cap->texture, cap->copyX, cap->copyY, 0, -1);
        }
        off += 4;
    }
    GXPixModeSync();
    i = 0;
    off = 0;
    for (; i < self->flareCount; i++) {
        LensFlare* flare = *(LensFlare**)((u8*)self->flares + off);
        fn_1_3AE20(flare->capture);
        off += 4;
    }
}

extern "C" void LensFlareMgr_addLensFX(LensFlareMgr* self, void* fxPtr) {
    LensFX* fx = (LensFX*)fxPtr;
    LensFXNode* node = (LensFXNode*)::operator new(0x18);
    node->fx = fx;
    {
        const Vec3* src = &fx->src->pos;
        f32 z = src->z;
        f32 y = src->y;
        f32 x = src->x;
        node->pos.x = x;
        node->pos.y = y;
        node->pos.z = z;
    }
    List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(self->list, node);
}

extern "C" void LensFlareMgr_enableExternalLens(LensFlareMgr* self, const Vec3* pos) {
    self->externalEnabled = 1;
    self->externalPos.x = pos->x;
    self->externalPos.y = pos->y;
    self->externalPos.z = pos->z;
}

extern "C" Vec3* LensFlareMgr_getTargetPosition(LensFlareMgr* self, s32 idx, Vec3* out) {
    GameScreen* screen = getScreen(idx);
    Vector3f world;
    Vector3f pos;
    LensFXNode* node = (LensFXNode*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self->list, 0);
    while (node) {
        const Vec3& p = node->fx->src->pos;
        f32 z = p.z;
        f32 y = p.y;
        f32 x = p.x;
        world.x = x;
        world.y = y;
        world.z = z;
        if (worldToScreen__10GameScreenFPQ23EGG8Vector3fRCQ23EGG8Vector3f(screen, &pos, world)) {
            *out = *(Vec3*)&pos;
            if (pos.x >= 0.0f && pos.y >= 0.0f) {
                const ScreenMode* mode = &sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen];
                if (pos.x < mode->width && pos.y < mode->height) {
                    return &node->pos;
                }
            }
        }
        node = (LensFXNode*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self->list, node);
    }
    if (self->externalEnabled) {
        if (worldToScreen__10GameScreenFPQ23EGG8Vector3fRCQ23EGG8Vector3f(screen, &pos, *(Vector3f*)&self->externalPos)) {
            *out = *(Vec3*)&pos;
            if (pos.x >= 0.0f && pos.y >= 0.0f &&
                pos.x < sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].width && pos.y < sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].height) {
                return &self->externalPos;
            }
        }
    }
    return 0;
}

extern "C" u8 LensFlareMgr_getScreenPosition(LensFlareMgr* self, s32 idx, Vec3* out, Vec3* target) {
    if (target == &self->externalPos && !self->externalEnabled) {
        return 0;
    }
    GameScreen* screen = getScreen(idx);
    Vector3f world;
    Vector3f pos;
    world.x = target->x;
    world.y = target->y;
    world.z = target->z;
    if (worldToScreen__10GameScreenFPQ23EGG8Vector3fRCQ23EGG8Vector3f(screen, &pos, world)) {
        f32 scale = self->invXScales[idx];
        pos.x = pos.x * scale;
        if (out) {
            *out = *(Vec3*)&pos;
        }
        if (pos.x >= 0.0f && pos.y >= 0.0f &&
            pos.x < sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].width && pos.y < sTVModeInfo__Q23EGG6Screen[sTVMode__Q23EGG6Screen].height) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_1_3CA78(LensFlareMgr* self, int idx) {
    FilterEffect* entry = self->owner->filters->effects[idx];
    if (entry->state == 5) {
        entry->nextState = 0;
    }
}

// ============================================================================
// 45. fn_1_3CAA4 .. fn_1_3CFBC
// ============================================================================
extern "C" void fn_1_3CAA4(LensFlareMgr* self, s32 index) {
    FilterEffect* obj = self->owner->filters->effects[index];
    if (obj->state == 5) {
        return;
    }
    if (obj->state == 4) {
        return;
    }
    obj->flag34 = 1;
    obj->nextState = 1;
}

static inline void initFilterStatesInline(StateMachine<FilterEffect>* self) {
    self->target = (StateTarget*)self;
    self->states = (const StateEntry*)sFilterStates;
    self->stateCount = 6;
    self->stateTable = new u16[6];
    for (s32 i = 0; i < 6; i++) self->stateTable[i] = 0xFFFF;
    for (s32 i = 0; i < 6; i++) self->stateTable[sFilterStates[i].id] = i;
}
static inline void setDefaultFilterColor() {
    sFilterR = 0xE6;
    sFilterG = 0xE6;
    sFilterB = 0xE6;
    sFilterEnabled = 1;
    sFilterMaxAlpha = 0x4B;
}
FilterEffect::FilterEffect(s32 idx) : index(idx) {
    initFilterStatesInline(this);
    checkScreen(idx);
    width = (f32)(u16)ScreenEffects_getRootScreenWidth();
    checkScreen(idx);
    height = (f32)(u16)ScreenEffects_getRootScreenHeight();
    setDefaultFilterColor();
    nextState = 5;
}

extern "C" void FilterEffectMgr_setColor(u32 color, u8 alpha, u8 extra) {
    sFilterR = color >> 16;
    sFilterG = color >> 8;
    sFilterB = color;
    sFilterEnabled = alpha;
    sFilterMaxAlpha = extra;
}

extern "C" void FilterEffect_update(FilterEffect* self) {
    updateStateMachine(self);
}

void FilterEffect::onNoFilterStart() {
    this->alpha = 0.0f;
}

void FilterEffect::onFadeInStart() {
    this->flag34 = 0;
}

void FilterEffect::fadeInUpdate() {
    if (this->alpha < (f32)sFilterMaxAlpha) {
        this->alpha += 8.0f;
        if (this->alpha > (f32)sFilterMaxAlpha) {
            this->alpha = (f32)sFilterMaxAlpha;
        }
        if (this->alpha == (f32)sFilterMaxAlpha) {
            this->nextState = 2;
        }
    }
}

void FilterEffect::onFadeOutStart() {
}

void FilterEffect::fadeOutUpdate() {
    if (this->alpha > 0.0f) {
        goto fadeOut;
    }
    return;
fadeOut:
    this->alpha -= 2.0f;
    if (this->alpha < 0.0f) {
        this->alpha = 0.0f;
    }
    if (this->alpha <= 0.0f) {
        this->nextState = 3;
    }
}

void FilterEffect::onHoldStart() {
}

void FilterEffect::holdUpdate() {
    if (this->timer > 0x1E) {
        this->nextState = 1;
    }
}

void FilterEffect::onWaitStart() {
    this->alpha = 0.0f;
}

void FilterEffect::waitUpdate() {
    if (this->flag34 == 0) {
        return;
    }
    this->nextState = 4;
    this->flag34 = 0;
}

void FilterEffect::onCooldownStart() {
}

void FilterEffect::cooldownUpdate() {
    if (this->timer > 0x78) {
        this->nextState = 5;
    }
}

// ============================================================================
// 61. FilterEffect_draw .. CourseFilterEffect_onWhiteFilterStart
// ============================================================================
static inline void drawFilterQuadInline(FilterEffect* effect) {
    if (effect->alpha > 0.0f) {
        GXColor color;
        GXColor matColor;
        color.r = sFilterR;
        color.g = sFilterG;
        color.b = sFilterB;
        color.a = (u8)(s32)effect->alpha;
        *(u32*)&matColor = *(u32*)&color;
        GXSetChanMatColor(4, &matColor);
        GXBegin(0x80, 0, 4);
        volatile f32* fifo = (volatile f32*)0xCC008000;
        *fifo = 0.0f;
        *fifo = 0.0f;
        *fifo = -999.0f;
        *fifo = effect->width;
        *fifo = 0.0f;
        *fifo = -999.0f;
        {
            f32 height = effect->height;
            f32 width = effect->width;
            *fifo = width;
            *fifo = height;
        }
        *fifo = -999.0f;
        {
            f32 height = effect->height;
            *fifo = 0.0f;
            *fifo = height;
        }
        *fifo = -999.0f;
    }
}

extern "C" void FilterEffect_draw(FilterEffect* effect) {
    drawFilterQuadInline(effect);
}

FilterEffectMgr::FilterEffectMgr(s32 cnt) : count(cnt) {
    effects = new FilterEffect*[cnt];
    for (s32 i = 0; i < cnt; i++) {
        effects[i] = new FilterEffect(i);
    }
}

FilterEffectMgr::~FilterEffectMgr() {
    for (s32 i = 0; i < count; i++) {
        delete effects[i];
    }
    delete[] effects;
}

extern "C" void FilterEffectMgr_update(FilterEffectMgr* mgr) {
    FilterEffect* effect;
    s32 offset;
    s32 i;
    i = 0;
    offset = 0;
    for (; i < mgr->count; i++) {
        effect = *(FilterEffect**)((u8*)mgr->effects + offset);
        updateStateMachine(effect);
        offset += 4;
    }
}

extern "C" void FilterEffectMgr_draw(FilterEffectMgr* mgr) {
    if (sFilterEnabled == 0)
        return;
    fn_1_3D6F0(mgr);
    for (s32 i = 0; i < mgr->count; i++) {
        FilterEffect_draw(mgr->effects[i]);
    }
}

extern "C" void fn_1_3D69C(FilterEffectMgr* mgr, s32 index) {
    FilterEffect* effect = mgr->effects[index];
    if (effect->state != 5)
        return;
    effect->nextState = 0;
}

extern "C" void fn_1_3D6C0(FilterEffectMgr* mgr, s32 index) {
    FilterEffect* effect = mgr->effects[index];
    if (effect->state == 5)
        return;
    if (effect->state == 4)
        return;
    effect->flag34 = 1;
    effect->nextState = 1;
}

extern "C" void fn_1_3D6F0(void*) {
    Mtx34 mtx;
    GXSetNumIndStages(0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetZMode(0, 3, 0);
    GXSetTevOp(0, 4);
    GXSetDither(1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetCullMode(0);
    PSMTXIdentity(mtx.m);
    GXLoadPosMtxImm(mtx.m, 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm(mtx.m, 0x3C, 0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanAmbColor(4, &white);
    GXSetCurrentMtx(0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
}

static inline void initCourseStatesInline(StateMachine<CourseFilterEffect>* self) {
    self->target = (StateTarget*)self;
    self->states = (const StateEntry*)sCourseFilterStates;
    self->stateCount = 5;
    self->stateTable = new u16[5];
    for (s32 i = 0; i < 5; i++) self->stateTable[i] = 0xFFFF;
    for (s32 i = 0; i < 5; i++) self->stateTable[sCourseFilterStates[i].id] = i;
}
CourseFilterEffect::CourseFilterEffect(s32 idx) : index(idx) {
    initCourseStatesInline(this);
    checkScreen(idx);
    width = (f32)(u16)ScreenEffects_getRootScreenWidth();
    checkScreen(idx);
    height = (f32)(u16)ScreenEffects_getRootScreenHeight();
    nextState = 4;
}

extern "C" void CourseFilterEffect_update(CourseFilterEffect* effect) {
    updateStateMachine(effect);
}

void CourseFilterEffect::onNoFilterStart() {
    this->alpha = 0.0f;
}

void CourseFilterEffect::onWhiteFilterPrepareStart() {
    this->r = 0xFF;
    this->g = 0xFF;
    this->b = 0xFF;
    this->alpha = 0.0f;
    fn_1_552A0(1);
}

void CourseFilterEffect::whiteFilterPrepareUpdate() {
    if (this->alpha < 210.0f) {
        this->alpha += 128.0f;
        if (this->alpha > 210.0f)
            this->alpha = 210.0f;
    }
    if (this->alpha >= 210.0f)
        this->nextState = 1;
}

void CourseFilterEffect::onWhiteFilterStart() {
}

// ============================================================================
// 77. CourseFilterEffect_whiteFilterUpdate .. CourseFilterEffect_draw
// ============================================================================
void CourseFilterEffect::whiteFilterUpdate() {
    if (this->timer > 2)
        this->nextState = 2;
}

void CourseFilterEffect::onBlackFilterStart() {
    this->r = 0;
    this->g = 0;
    this->b = 0;
    this->alpha = 150.0f;
}

void CourseFilterEffect::blackFilterUpdate() {
    if (this->timer > 0x32)
        this->nextState = 3;
}

void CourseFilterEffect::onAlphaFadeoutStart() {
}

void CourseFilterEffect::alphaFadeoutUpdate() {
    if (this->alpha > 0.0f) {
        this->alpha = this->alpha - 5.0f;
        if (this->alpha < 0.0f)
            this->alpha = 0.0f;
    }
    if (this->alpha <= 0.0f) {
        this->nextState = 4;
        fn_1_552A0(0);
    }
}

static inline void putPair(f32 x, f32 y) {
    volatile f32* fifo = (volatile f32*)0xCC008000;
    *fifo = x;
    *fifo = y;
}

extern "C" void CourseFilterEffect_draw(CourseFilterEffect* effect) {
    setupOrtho1__10GameScreenFl(lbl_1_bss_4168->ortho, 1);

    GXColor matColor;
    GXColor color;
    color.r = effect->r;
    color.g = effect->g;
    color.b = effect->b;
    color.a = (u8)effect->alpha;
    *(u32*)&matColor = *(u32*)&color;
    GXSetChanMatColor(4, &matColor);
    GXBegin(0x80, 0, 4);
    volatile f32* fifo = (volatile f32*)0xCC008000;
    f32 height;
    *fifo = 0.0f;
    *fifo = 0.0f;
    *fifo = -999.0f;
    *fifo = effect->width;
    *fifo = 0.0f;
    *fifo = -999.0f;
    putPair(effect->width, effect->height);
    *fifo = -999.0f;
    height = effect->height;
    *fifo = 0.0f;
    *fifo = height;
    *fifo = -999.0f;
    fn_1_55138(3);
}

// ============================================================================
// 83. CourseFilterEffectMgr_construct .. CreditsBars_init
// ============================================================================
CourseFilterEffectMgr::CourseFilterEffectMgr(s32 cnt) : count(cnt) {
    effects = new CourseFilterEffect*[cnt];
    for (s32 i = 0; i < cnt; i++) {
        effects[i] = new CourseFilterEffect(i);
    }
}

CourseFilterEffectMgr::~CourseFilterEffectMgr() {
    for (s32 i = 0; i < count; i++) {
        delete effects[i];
    }
    delete[] effects;
}

extern "C" void CourseFilterEffectMgr_update(CourseFilterEffectMgr* self) {
    CourseFilterEffect* fx;
    s32 off;
    s32 i;
    i = 0;
    off = 0;
    for (; i < self->count; i++) {
        fx = *(CourseFilterEffect**)((u8*)self->effects + off);
        updateStateMachine(fx);
        off += 4;
    }
}

extern "C" void CourseFilterEffectMgr_Draw(CourseFilterEffectMgr* self, s32 idx) {
    CourseFilterEffect* fx = self->effects[idx];
    if (fx->alpha > 0.0f) {
        fn_1_3E378(self);
        fx = self->effects[idx];
        setupOrtho1__10GameScreenFl(lbl_1_bss_4168->ortho, 1);
        GXColor tmp;
        GXColor color;
        tmp.r = fx->r;
        tmp.g = fx->g;
        tmp.b = fx->b;
        tmp.a = (u8)(s32)fx->alpha;
        *(u32*)&color = *(u32*)&tmp;
        GXSetChanMatColor(4, &color);
        GXBegin(0x80, 0, 4);
        volatile f32* fifo = (volatile f32*)0xCC008000;
        *fifo = 0.0f;
        *fifo = 0.0f;
        *fifo = -999.0f;
        *fifo = fx->width;
        *fifo = 0.0f;
        *fifo = -999.0f;
        {
            f32 h = fx->height;
            f32 w = fx->width;
            *fifo = w;
            *fifo = h;
        }
        *fifo = -999.0f;
        {
            f32 h = fx->height;
            *fifo = 0.0f;
            *fifo = h;
        }
        *fifo = -999.0f;
        fn_1_55138(3);
    }
}

extern "C" void fn_1_3E360(CourseFilterEffectMgr* self, s32 idx) {
    self->effects[idx]->nextState = 0;
}

extern "C" void fn_1_3E378(void*) {
    Mtx34 mtx;
    GXSetNumIndStages(0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetZMode(0, 3, 0);
    GXSetTevOp(0, 4);
    GXSetDither(0);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetCullMode(0);
    PSMTXIdentity(mtx.m);
    GXLoadPosMtxImm(mtx.m, 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm(mtx.m, 0x3C, 0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanAmbColor(4, &white);
    GXSetCurrentMtx(0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
}

CreditsBars::CreditsBars() {
    checkScreen(0);
    width = (f32)(u16)ScreenEffects_getRootScreenWidth();
    checkScreen(0);
    height = (f32)(u16)ScreenEffects_getRootScreenHeight();
    enabled = 0;
}

extern "C" void fn_1_3E5F4() {
}

static inline void enableBarsInline(CreditsBars* bars, u32 standard) {
    static const f32 sBar43 = 50.0f;
    static const f32 sBar169 = 50.0f;
    const f32* bar = standard ? &sBar43 : &sBar169;
    bars->bar = bar;
    bars->enabled = 1;
}

extern "C" void CreditsBars_init(CreditsBars* self, s32 flag) {
    enableBarsInline(self, flag);
}

// ============================================================================
// 93. CreditsBars_draw .. CreditsBars_destroy
// ============================================================================
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    volatile f32* fifo = (volatile f32*)0xCC008000;
    *fifo = x;
    *fifo = y;
    *fifo = z;
}

extern "C" void CreditsBars_draw(CreditsBars* self) {
    if (self->enabled) {
        GXColor color = { 0x00, 0x00, 0x00, 0xFF };
        GXSetChanMatColor(4, &color);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.0f, 0.0f, -997.0f);
        GXPosition3f32(self->width, 0.0f, -997.0f);
        GXPosition3f32(self->width, *self->bar, -997.0f);
        GXPosition3f32(0.0f, *self->bar, -997.0f);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.0f, self->height - *self->bar, -997.0f);
        GXPosition3f32(self->width, self->height - *self->bar, -997.0f);
        GXPosition3f32(self->width, self->height, -997.0f);
        GXPosition3f32(0.0f, self->height, -997.0f);
    }
}

ScreenEffects::ScreenEffects(s32 cnt) : count(cnt) {
    lens = new LensFlareMgr(this, cnt);
    filters = new FilterEffectMgr(cnt);
    flashes = new CourseFilterEffectMgr(cnt);
    bars = 0;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_CREDITS) {
        bars = new CreditsBars();
        enableBarsInline(bars, (u32)__cntlzw(System::SystemManager::sInstance->mAspectRatio) >> 5);
    }
    lensEnabled = 1;
    filtersEnabled = 1;
    if (cnt > 1) {
        lensEnabled = 0;
        filtersEnabled = 0;
    }
}

ScreenEffects::~ScreenEffects() {
    delete lens;
    delete[] filters;
}

static inline void updateLensInline(LensFlareMgr* mgr) {
    for (s32 i = 0; i < mgr->flareCount; i++) {
        LensFlare_update(mgr->flares[i]);
    }
    mgr->externalEnabled = 0;
}

static inline void updateFiltersInline(FilterEffectMgr* mgr) {
    for (s32 i = 0; i < mgr->count; i++) {
        updateStateMachine(mgr->effects[i]);
    }
}

static inline void updateFlashesInline(CourseFilterEffectMgr* mgr) {
    for (s32 i = 0; i < mgr->count; i++) {
        updateStateMachine(mgr->effects[i]);
    }
}

extern "C" void ScreenEffects_update(ScreenEffects* self) {
    if (self->lensEnabled) {
        updateLensInline(self->lens);
    }
    if (self->filtersEnabled) {
        updateFiltersInline(self->filters);
    }
    updateFlashesInline(self->flashes);
}

extern "C" void fn_1_3F014() {
    Mtx34 mtx;
    GXSetCullMode(0);
    GXSetBlendMode(1, 4, 1, 5);
    PSMTXIdentity(mtx.m);
    GXLoadPosMtxImm(mtx.m, 0);
    GXSetCurrentMtx(0);
}

static inline void drawBarsInlineSE(CreditsBars* self) {
    if (self->enabled) {
        GXColor color = { 0x00, 0x00, 0x00, 0xFF };
        GXSetChanMatColor(4, &color);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.0f, 0.0f, -997.0f);
        GXPosition3f32(self->width, 0.0f, -997.0f);
        GXPosition3f32(self->width, *self->bar, -997.0f);
        GXPosition3f32(0.0f, *self->bar, -997.0f);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(0.0f, self->height - *self->bar, -997.0f);
        GXPosition3f32(self->width, self->height - *self->bar, -997.0f);
        GXPosition3f32(self->width, self->height, -997.0f);
        GXPosition3f32(0.0f, self->height, -997.0f);
    }
}

extern "C" void ScreenEffects_draw(ScreenEffects* self) {
    u8 drawLensOn = self->lensEnabled;
    bool drawFiltersOn = self->filtersEnabled && sFilterEnabled;
    if (drawLensOn || drawFiltersOn || self->bars) {
        fn_1_3F014();
    }
    if (drawLensOn) {
        LensFlareMgr_draw(self->lens);
    }
    if (drawFiltersOn) {
        FilterEffectMgr_draw(self->filters);
    }
    if (self->bars) {
        drawBarsInlineSE(self->bars);
    }
}

extern "C" void ScreenEffects_drawCourseFilterEffects(ScreenEffects* self, s32 idx) {
    CourseFilterEffectMgr* mgr;
    CourseFilterEffect* fx;
    s32 off;
    mgr = self->flashes;
    off = idx << 2;
    fx = *(CourseFilterEffect**)((u8*)mgr->effects + off);
    if (fx->alpha > 0.0f) {
        fn_1_3E378(mgr);
        fx = *(CourseFilterEffect**)((u8*)mgr->effects + off);
        setupOrtho1__10GameScreenFl(lbl_1_bss_4168->ortho, 1);
        GXColor tmp;
        GXColor color;
        color.r = fx->r;
        color.g = fx->g;
        color.b = fx->b;
        color.a = (u8)(s32)fx->alpha;
        *(u32*)&tmp = *(u32*)&color;
        GXSetChanMatColor(4, &tmp);
        GXBegin(0x80, 0, 4);
        volatile f32* fifo = (volatile f32*)0xCC008000;
        *fifo = 0.0f;
        *fifo = 0.0f;
        *fifo = -999.0f;
        *fifo = fx->width;
        *fifo = 0.0f;
        *fifo = -999.0f;
        {
            f32 w = fx->width;
            f32 h = fx->height;
            *fifo = w;
            *fifo = h;
        }
        *fifo = -999.0f;
        {
            f32 h = fx->height;
            *fifo = 0.0f;
            *fifo = h;
        }
        *fifo = -999.0f;
        fn_1_55138(3);
    }
}

static inline void copyLensTexturesInline(LensFlareMgr* mgr) {
    for (s32 i = 0; i < mgr->flareCount; i++) {
        LensFlareTexture* cap = mgr->flares[i]->capture;
        if (cap->enabled) {
            copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(cap->texture, cap->copyX, cap->copyY, 0, -1);
        }
    }
    GXPixModeSync();
    for (s32 i = 0; i < mgr->flareCount; i++) {
        fn_1_3AE20(mgr->flares[i]->capture);
    }
}

extern "C" void ScreenEffects_copyEFBToLensFlareTextures(ScreenEffects* self) {
    if (self->lensEnabled) {
        copyLensTexturesInline(self->lens);
    }
}

struct MapdataGeoData {
    u32 unk0;
    Vec3 pos;
};

struct MapdataGeoObj {
    MapdataGeoData* data;
};

extern "C" void addLensFlare__13ScreenEffectsFPQ26System13MapdataGeoObj(ScreenEffects* self, void* geoPtr) {
    MapdataGeoObj* geo = (MapdataGeoObj*)geoPtr;
    LensFlareMgr* mgr = self->lens;
    LensFXNode* node = (LensFXNode*)::operator new(0x18);
    node->fx = (LensFX*)geo;
    const Vec3& pos = geo->data->pos;
    f32 x, y, z;
    z = pos.z;
    y = pos.y;
    x = pos.x;
    node->pos.x = x;
    node->pos.y = y;
    node->pos.z = z;
    List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(mgr->list, node);
}

extern "C" void ScreenEffects_enableExternalLensFlare(ScreenEffects* self, const Vec3* pos) {
    LensFlareMgr* mgr = self->lens;
    f32 x = pos->x;
    mgr->externalEnabled = 1;
    f32 y = pos->y;
    mgr->externalPos.x = x;
    f32 z = pos->z;
    mgr->externalPos.y = y;
    mgr->externalPos.z = z;
}

extern "C" void fn_1_3F684(ScreenEffects* self, s32 idx) {
    FilterEffect* fx = self->filters->effects[idx];
    if (fx->state == 5) {
        fx->nextState = 0;
    }
}

extern "C" void fn_1_3F6AC(ScreenEffects* self, s32 idx) {
    FilterEffect* fx = self->filters->effects[idx];
    if (fx->state == 5) {
        return;
    }
    if (fx->state == 4) {
        return;
    }
    fx->flag34 = 1;
    fx->nextState = 1;
}

extern "C" void startFlash__13ScreenEffectsFUl(ScreenEffects* self, u32 idx) {
    self->flashes->effects[idx]->nextState = 0;
}

#pragma legacy_struct_alignment off
