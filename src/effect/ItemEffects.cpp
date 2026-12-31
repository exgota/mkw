// Effects::Items: the shell trails, bomb sparks, thunder clouds and explosions of items. Class layout and names from Pulsar.
#include <rk_types.h>

struct Vec2 { float x, y; };
struct Vec3 {
    float x, y, z;
    inline Vec3() {}
    inline Vec3(float value) { x = value; y = value; z = value; }
    inline float squaredLength() const { return z * z + (x * x + y * y); }
    inline bool isZero() const { return squaredLength() <= 1.1920929e-7f; }
};
struct Words { u32 x, y, z; };
struct Mtx34f { float m[3][4]; };
struct EffectHandle { void* pointer; u32 id; };
extern "C" void* GetPtr__Q34nw4r2ef10HandleBaseCFv(const void*);

struct Effect {
    virtual void v08();
    virtual void create();
    virtual void fade();
    virtual void v14();
    virtual void kill();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void setLife(u16 frames);
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void setVelocity(const Vec3* velocity);
    virtual void setColor(u8 r, u8 g, u8 b, u8 a);
    virtual void v54();
    virtual void setParticleScale(const Vec2* scale);
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void setScale(const Vec3* scale);
    virtual void setTranslation(const Vec3* position);
    virtual void setMatrix(const Mtx34f* matrix);
    virtual void v7c();
    virtual void update();
    char pad04[0x70];
    EffectHandle handle;
    inline int getState() const { void* p = GetPtr__Q34nw4r2ef10HandleBaseCFv(&handle); return !p ? 0 : *(int*)((char*)p + 0xc); }
    inline bool isActive() const { int state = getState(); return state == 1 || state == 2; }
};

struct RaceConfigView {
    char pad00[0x25];
    u8 screenCount;
    char pad26[0xb4a];
    int gameMode;
};

struct Items {
    Effect** kouraTailG;
    Effect** kouraTailR;
    Effect** kouraTailB;
    Effect** bombHeiSpark;
    Effect** kaminariGumoPre;
    Effect** kaminariGumoVan;
    Effect** kaminariGumoVanS;
    int greenShellCount, redShellCount, blueShellCount, bombCount, thunderCloudCount;
    bool isSplit2P, isSplit3P;
    bool unk32, isDisabled;
    float lifeScale, velocityScale;
    u16 unk3C;
    void* vtable;
};

extern "C" {
extern RaceConfigView* spInstance__Q26System10RaceConfig;
extern void* spInstance__Q24Kart17KartObjectManager;
extern int sParams__Q24Item17ItemObjParamTable[];
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void __dl__FPv(void*);
void* __ct__Q23EGG6EffectFPCci(void*, const char*, int);
void __dt__Q23EGG6EffectFv(void*, int);
void create__Q23EGG6EffectFv(void*);
void setScale__Q23EGG6EffectFf(void*, float);
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(void*, const void*);
void calc__Q23EGG6EffectFv(void*);
u16 Effect_getEmitterPtclLife(void*);
void* getObject__Q24Kart17KartObjectManagerFl(void*, int);
int isLocal__Q24Kart15KartObjectProxyFv(void*);
Vec3* playerPointers_getSpeed(void*);
void Vec3_scale(Vec3*, const Vec3*, float);
float normalise__Q23EGG8Vector3fFv(Vec3*);
void makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const Vec3*, Mtx34f*);
void createEffect__7ObjectsFPCcRCQ23EGG8Vector3f(const char*, const void*);
void createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const char*, const void*, const Vec3*);
void* Items_destroy(void*, int);
void Items_createKouraTailEffect(Items*, Effect*, const Vec3*, const Vec3*, int, bool, bool, const Mtx34f*, bool, int, float);
void fn_1_17DBE0(Items*, Effect*, u32, u32, u32, u32, int);
void* lbl_1_data_F2F0[] = {0, 0, (void*)Items_destroy};
}

#pragma force_active on
static const float zeroConstant[] = {0.0f};
static const float oneConstant[] = {1.0f};
#pragma force_active reset

// target = new EGG::Effect(name, 0); the strings only stay out of the loop setup when this is not a function
#define CREATE_EFFECT(target, name) { \
    void* effect = __nw__FUl(0x7c); \
    if (effect) effect = __ct__Q23EGG6EffectFPCci(effect, name, 0); \
    target = (Effect*)effect; \
}
static inline void* getKart(int player) { return getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, player); }

/* Items_construct, Effects::Items::Items */
extern "C" Items* Items_construct(Items* self) {
    self->vtable = lbl_1_data_F2F0;
    self->greenShellCount = sParams__Q24Item17ItemObjParamTable[0x0c / 4];
    self->redShellCount = sParams__Q24Item17ItemObjParamTable[0x80 / 4];
    self->blueShellCount = spInstance__Q26System10RaceConfig->gameMode >= 7 ? sParams__Q24Item17ItemObjParamTable[0x250 / 4] + 4 : sParams__Q24Item17ItemObjParamTable[0x250 / 4];
    self->bombCount = sParams__Q24Item17ItemObjParamTable[0x420 / 4];
    self->thunderCloudCount = sParams__Q24Item17ItemObjParamTable[0x664 / 4];
    self->isSplit2P = spInstance__Q26System10RaceConfig->screenCount >= 2;
    self->isSplit3P = spInstance__Q26System10RaceConfig->screenCount >= 3;
    self->kouraTailG = (Effect**)__nwa__FUl(self->greenShellCount * 4);
    for (int i = 0; i < self->greenShellCount; i++) CREATE_EFFECT(self->kouraTailG[i], "rk_kouraTailG")
    self->kouraTailR = (Effect**)__nwa__FUl(self->redShellCount * 4);
    for (int i = 0; i < self->redShellCount; i++) CREATE_EFFECT(self->kouraTailR[i], "rk_kouraTailR")
    self->kouraTailB = (Effect**)__nwa__FUl(self->blueShellCount * 4);
    for (int i = 0; i < self->blueShellCount; i++) CREATE_EFFECT(self->kouraTailB[i], "rk_kouraTailB")
    self->bombHeiSpark = (Effect**)__nwa__FUl(self->bombCount * 4);
    for (int i = 0; i < self->bombCount; i++) CREATE_EFFECT(self->bombHeiSpark[i], "rk_bombHeiSpark")
    self->kaminariGumoPre = (Effect**)__nwa__FUl(self->thunderCloudCount * 4);
    self->kaminariGumoVan = (Effect**)__nwa__FUl(self->thunderCloudCount * 4);
    self->kaminariGumoVanS = (Effect**)__nwa__FUl(self->thunderCloudCount * 4);
    for (int i = 0; i < self->thunderCloudCount; i++) {
        CREATE_EFFECT(self->kaminariGumoPre[i], "rk_kaminariGumoPre")
        CREATE_EFFECT(self->kaminariGumoVan[i], "rk_kaminariGumoVan")
        CREATE_EFFECT(self->kaminariGumoVanS[i], "rk_kaminariGumoVanS")
    }
    self->unk32 = false;
    self->lifeScale = 0.5f;
    self->velocityScale = 0.9f;
    self->unk3C = 0;
    return self;
}

/* Items_destroy, the destructor */
extern "C" void* Items_destroy(void* self, int flag) {
    if (self != 0 && flag > 0) __dl__FPv(self);
    return self;
}

/* Items_init, Effects::Items::Init */
extern "C" void Items_init(Items* self) {
    self->isDisabled = false;
}

/* fn_1_17CECC */
extern "C" void fn_1_17CECC() {}

/* updateKouraGreen__Q27Effects5ItemsFlRCQ23EGG8Vector3ffRCQ23EGG8Vector3flb, Effects::Items::CreateKouraTailGEffect */
extern "C" void updateKouraGreen__Q27Effects5ItemsFlRCQ23EGG8Vector3ffRCQ23EGG8Vector3flb(Items* self, u32 index, const Vec3* position, const Vec3* direction, int frames, bool enable, float scale) {
    if (self->isDisabled) return;
    Mtx34f matrix;
    Items_createKouraTailEffect(self, self->kouraTailG[index], position, direction, frames, false, enable, &matrix, false, -1, scale);
}

/* updateKouraRed__Q27Effects5ItemsFlRCQ23EGG8Vector3ffRCQ23EGG8Vector3flb, Effects::Items::CreateKouraTailREffect */
extern "C" void updateKouraRed__Q27Effects5ItemsFlRCQ23EGG8Vector3ffRCQ23EGG8Vector3flb(Items* self, u32 index, const Vec3* position, const Vec3* direction, int frames, bool enable, float scale) {
    if (self->isDisabled) return;
    Mtx34f matrix;
    Items_createKouraTailEffect(self, self->kouraTailR[index], position, direction, frames, false, enable, &matrix, false, -1, scale);
}

/* updateKouraTogezo__Q27Effects5ItemsFlRCQ23EGG8Vector3fRCQ23EGG8Vector3flbRCQ23EGG9Matrix34fblf, Effects::Items::CreateKouraTailBEffect */
extern "C" void updateKouraTogezo__Q27Effects5ItemsFlRCQ23EGG8Vector3fRCQ23EGG8Vector3flbRCQ23EGG9Matrix34fblf(Items* self, u32 index, const Vec3* position, const Vec3* direction, int frames, u32 enable, const Mtx34f* matrix, u32 followSpeed, int player, float scale) {
    if (self->isDisabled) return;
    typedef void (*Create)(Items*, Effect*, const Vec3*, const Vec3*, int, u32, u32, const Mtx34f*, u32, int, float);
    ((Create)Items_createKouraTailEffect)(self, self->kouraTailB[index], position, direction, frames, 1, enable, matrix, followSpeed, player, scale);
}

/* fn_1_17CFCC */
extern "C" void fn_1_17CFCC(Items* self, u32 index, u32 a, u32 b, u32 c) {
    if (self->isDisabled) return;
    fn_1_17DBE0(self, self->kouraTailG[index], a, b, c, 0, -1);
}

/* fn_1_17CFF4 */
extern "C" void fn_1_17CFF4(Items* self, u32 index, u32 a, u32 b, u32 c) {
    if (self->isDisabled) return;
    fn_1_17DBE0(self, self->kouraTailR[index], a, b, c, 0, -1);
}

/* fn_1_17D01C */
extern "C" void fn_1_17D01C(Items* self, u32 index, u32 a, u32 b, u32 c, u32 d, int player) {
    if (self->isDisabled) return;
    fn_1_17DBE0(self, self->kouraTailB[index], a, b, c, d, player);
}

/* fadeKouraGreen__Q27Effects5ItemsFl, Effects::Items::FadeKouraTailGEffect */
extern "C" void fadeKouraGreen__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailG[index]->fade();
}

/* fadeKouraRed__Q27Effects5ItemsFl, Effects::Items::FadeKouraTailREffect */
extern "C" void fadeKouraRed__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailR[index]->fade();
}

/* fadeKouraTogezo__Q27Effects5ItemsFl, Effects::Items::FadeKouraTailBEffect */
extern "C" void fadeKouraTogezo__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailB[index]->fade();
}

/* killKouraGreen__Q27Effects5ItemsFl, Effects::Items::KillKouraTailGEffect */
extern "C" void killKouraGreen__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailG[index]->kill();
}

/* killKouraRed__Q27Effects5ItemsFl, Effects::Items::KillKouraTailREffect */
extern "C" void killKouraRed__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailR[index]->kill();
}

/* killKouraTogezo__Q27Effects5ItemsFl, Effects::Items::KillKouraTailBEffect */
extern "C" void killKouraTogezo__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->kouraTailB[index]->kill();
}

/* createKouraGreenBreak__Q27Effects5ItemsFRCQ23EGG8Vector3ff, Effects::Items::CreateKouraBrkGEffect */
extern "C" void createKouraGreenBreak__Q27Effects5ItemsFRCQ23EGG8Vector3ff(Items* self, const Vec3* position, float scale) {
    if (self->isDisabled) return;
    if (!self->isSplit2P) createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_kouraBrkG", position, &Vec3(scale));
    else createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_kouraBrkGS", position, &Vec3(scale));
}

/* createKouraRedBreak__Q27Effects5ItemsFRCQ23EGG8Vector3ff, Effects::Items::CreateKouraBrkREffect */
extern "C" void createKouraRedBreak__Q27Effects5ItemsFRCQ23EGG8Vector3ff(Items* self, const Vec3* position, float scale) {
    if (self->isDisabled) return;
    if (!self->isSplit2P) createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_kouraBrkR", position, &Vec3(scale));
    else createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_kouraBrkRS", position, &Vec3(scale));
}

/* createDisappear__Q27Effects5ItemsFRCQ23EGG8Vector3f, Effects::Items::CreateItemVanEffect */
extern "C" void createDisappear__Q27Effects5ItemsFRCQ23EGG8Vector3f(Items* self, const Vec3* position) {
    if (self->isDisabled) return;
    createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_itemVan", position);
}

/* createBombExplosion__Q27Effects5ItemsFRCQ23EGG8Vector3ffl, Effects::Items::CreateBombHeiEffect */
extern "C" void createBombExplosion__Q27Effects5ItemsFRCQ23EGG8Vector3ffl(Items* self, const Vec3* position, int type, float scale) {
    if (self->isDisabled) return;
    if (!self->isSplit2P) {
        switch (type) {
        case 0: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombHei", position, &size); break; }
        case 1: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombRed", position, &size); break; }
        case 2: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombBlue", position, &size); break; }
        }
    } else {
        switch (type) {
        case 0: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombHeiS", position, &size); break; }
        case 1: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombRedS", position, &size); break; }
        case 2: { Vec3 size(scale); createEffect__7ObjectsFPCcRCQ23EGG8Vector3fRCQ23EGG8Vector3f("rk_bombBlueS", position, &size); break; }
        }
    }
}

/* createKouraTogezoExplosion__Q27Effects5ItemsFRCQ23EGG8Vector3f, Effects::Items::CreateHaneKouraEffect */
extern "C" void createKouraTogezoExplosion__Q27Effects5ItemsFRCQ23EGG8Vector3f(Items* self, const Vec3* position) {
    if (self->isDisabled) return;
    if (!self->isSplit2P) createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_haneKoura", position);
    else createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_haneKouraS", position);
}

/* updateBombFuse__Q27Effects5ItemsFlRCQ23EGG9Matrix34f, Effects::Items::CreateBombHeiSparkEffect */
extern "C" void updateBombFuse__Q27Effects5ItemsFlRCQ23EGG9Matrix34f(Items* self, u32 index, const Mtx34f* matrix) {
    if (self->isDisabled) return;
    self->bombHeiSpark[index]->create();
    self->bombHeiSpark[index]->setMatrix(matrix);
    self->bombHeiSpark[index]->update();
}

/* fadeBombFuse__Q27Effects5ItemsFl, Effects::Items::KillBombHeiSparkEffect */
extern "C" void fadeBombFuse__Q27Effects5ItemsFl(Items* self, u32 index) {
    if (self->isDisabled) return;
    self->bombHeiSpark[index]->kill();
}

static inline void playBananaEffect(const char* name, const Mtx34f* matrix, float scale) {
    char effect[0x7c];
    __ct__Q23EGG6EffectFPCci(effect, name, 0);
    create__Q23EGG6EffectFv(effect);
    setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(effect, matrix);
    setScale__Q23EGG6EffectFf(effect, scale);
    calc__Q23EGG6EffectFv(effect);
    __dt__Q23EGG6EffectFv(effect, -1);
}
/* createBanana__Q27Effects5ItemsFRCQ23EGG9Matrix34ff, Effects::Items::CreateBananaEffect */
extern "C" void createBanana__Q27Effects5ItemsFRCQ23EGG9Matrix34ff(Items* self, const Mtx34f* matrix, float scale) {
    if (self->isDisabled) return;
    if (self->isSplit3P) return;
    if (scale < 0.1f) return;
    if (!self->isSplit2P) playBananaEffect("rk_bananaSmk", matrix, scale);
    else playBananaEffect("rk_bananaSmkS", matrix, scale);
}

/* fn_1_17D5A0 */
extern "C" void fn_1_17D5A0(Items* self, const void* position, int player) {
    if (self->isDisabled) return;
    if (isLocal__Q24Kart15KartObjectProxyFv(getKart(player)) && !self->isSplit2P) createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_kaminariGumoVan", position);
    else createEffect__7ObjectsFPCcRCQ23EGG8Vector3f("rk_kaminariGumoVanS", position);
}

/* Items_createKaminariGumoPreEffect, Effects::Items::CreateKaminariGumoPreEffect */
extern "C" void Items_createKaminariGumoPreEffect(Items* self, u32 index, const Vec3* position, const Vec3* scale) {
    if (scale->isZero()) return;
    self->kaminariGumoPre[index]->create();
    self->kaminariGumoPre[index]->setTranslation(position);
    self->kaminariGumoPre[index]->setScale(scale);
    self->kaminariGumoPre[index]->update();
}

/* Items_killKaminariGumoPreEffect, Effects::Items::KillKaminariGumoPreEffect */
extern "C" void Items_killKaminariGumoPreEffect(Items* self, u32 index) {
    self->kaminariGumoPre[index]->kill();
}

/* Items_createKaminariGumoVanEffect, Effects::Items::CreateKaminariGumoVanEffect */
extern "C" void Items_createKaminariGumoVanEffect(Items* self, u32 index, int player) {
    if (isLocal__Q24Kart15KartObjectProxyFv(getKart(player)) && !self->isSplit2P) self->kaminariGumoVan[index]->create();
    else self->kaminariGumoVanS[index]->create();
}

/* Items_updateKaminariGumoVanEffect, Effects::Items::UpdateKaminariGumoVanEffect */
extern "C" void Items_updateKaminariGumoVanEffect(Items* self, u32 index, const Vec3* position, int player) {
    if (isLocal__Q24Kart15KartObjectProxyFv(getKart(player)) && !self->isSplit2P) {
        if (!self->kaminariGumoVan[index]->isActive()) return;
        self->kaminariGumoVan[index]->setTranslation(position);
        self->kaminariGumoVan[index]->update();
    } else {
        if (!self->kaminariGumoVanS[index]->isActive()) return;
        self->kaminariGumoVanS[index]->create();
        self->kaminariGumoVanS[index]->setTranslation(position);
        self->kaminariGumoVanS[index]->update();
    }
}

/* Items_createKouraTailEffect, Effects::Items::CreateKouraTailEffect */
extern "C" void Items_createKouraTailEffect(Items* self, Effect* effect, const Vec3* position, const Vec3* direction, int frames, bool useMatrix, bool enable, const Mtx34f* matrix, bool followSpeed, int player, float scale) {
    if (!enable) return;
    if (scale < 0.1f) return;
    if (!useMatrix) {
        int fading = frames - 200;
        if (fading >= 0 && fading <= 10) {
            effect->setColor(255, 255, 255, 255 - fading * 255 / 10);
        } else if (fading > 10) {
            effect->kill();
            return;
        }
    }
    Vec2 size;
    size.x = scale;
    size.y = scale;
    effect->create();
    effect->setParticleScale(&size);
    if (!useMatrix) {
        Vec3 normal;
        *(Words*)&normal = *(const Words*)direction;
        if (normalise__Q23EGG8Vector3fFv(&normal) > oneConstant[0]) {
            Mtx34f rotation;
            makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(&normal, &rotation);
            rotation.m[0][3] = position->x;
            rotation.m[1][3] = position->y;
            rotation.m[2][3] = position->z;
            effect->setMatrix(&rotation);
        } else {
            effect->kill();
        }
    } else {
        effect->setMatrix(matrix);
    }
    if (followSpeed) {
        effect->setLife(self->lifeScale * Effect_getEmitterPtclLife(effect));
        if (self->unk3C) {
            Vec3 velocity;
            Vec3_scale(&velocity, playerPointers_getSpeed(getKart(player)), self->velocityScale);
            effect->setVelocity(&velocity);
        }
    }
    effect->update();
}

/* fn_1_17DBE0 */
#pragma dont_inline on
extern "C" void fn_1_17DBE0(Items*, Effect*, u32, u32, u32, u32, int) {}
#pragma dont_inline reset
