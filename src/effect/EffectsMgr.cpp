// Effects::Mgr: loads the effect archives of a race and draws every effect. Class and function names from Pulsar.
#include <rk_types.h>
#include <effect/WhiteFog.hpp>
#include <nw4r/math/mathTypes.hpp>
#include <system/RaceConfig.hpp>
using nw4r::math::MTX34;
using nw4r::math::VEC3;

struct Position {
    float x, y, z;
    inline Position(float a, float b, float c) { x = a; y = b; z = c; }
    inline Position(const Position& o) { x = o.x; y = o.y; z = o.z; }
};
struct GeoObj {
    u16 id, pad02;
    float x, y, z;
    char pad10[0x1a];
    short settings;
    inline Position position() const { return Position(x, y, z); }
};
struct GeoObjHolder { void* data; u16 count; };
struct CourseMap {
    char pad00[0x28];
    GeoObjHolder* geoObjs;
    inline u16 geoObjCount() const { if (geoObjs) return geoObjs->count; return 0; }
};
struct ObjFlowManager { void* unk00; void* flow; };
struct PlayerEffects {
    char pad00[7];
    u8 active, pad08, hidden;
    char pad0A[0xea];
    u8 unkF4;
    char padF5[0x62f];
    u32 unk724;
};
namespace EGG { class Heap; }
namespace Effects { struct Mgr; }
typedef Effects::Mgr EffectManager;

static const float zeroConstant[] = {0.0f};
static const float oneConstant[] = {1.0f};
#define ZERO zeroConstant[0]
#define ONE oneConstant[0]
namespace nw4r { namespace ef {
struct Color { u8 r, g, b, a; inline Color() {} };
struct DrawInfo {
    MTX34 view, projection;
    bool lightEnable; int lightMask, unk68; bool isSpotLight;
    int fogType; float fogStart, fogEnd, fogNear, fogFar; Color fogColor;
    float unk88; VEC3 unk8C;
    Color colorA, colorB;
    inline DrawInfo() {
        nw4r::math::MTX34Identity(&view);
        nw4r::math::MTX34Identity(&projection);
        lightEnable = false; lightMask = 0; unk68 = 0; isSpotLight = true;
        fogType = 0; fogStart = ZERO; fogEnd = ONE; fogNear = ZERO; fogFar = ONE;
        unk88 = ZERO; unk8C.x = ZERO; unk8C.y = ZERO; unk8C.z = ZERO;
        colorA.r = colorA.g = colorA.b = 255; colorA.a = 255;
        colorB.r = colorB.g = colorB.b = 0; colorB.a = 255;
    }
    inline void SetViewMtx(const MTX34& m) { view = m; }
    inline void SetProjMtx(const MTX34& m) { projection = m; }
};
} }
using nw4r::ef::DrawInfo;

struct CameraView { virtual MTX34* getView(); };
struct Projection { float v[4]; inline Projection() {} };
struct ScreenCamera { virtual MTX34* getView(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual Projection getProjection(); };
struct Screen {
    char pad00[8];
    float width, height, fov;
    char pad14[4];
    float near, far;
    char pad20[0x48];
    int index;
    ScreenCamera* camera;
    CameraView view;
};
struct ScreenManager { char pad00[0x10]; Screen* current; };
struct ScreenList { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void init(); int ready; Screen** screens; };
struct RaceCamera { char pad00[0x9c]; s8 player; char pad9D[0x297]; u16 flags; };
struct CameraManagerView { char pad00[0x18]; RaceCamera** cameras; };
struct RKSystemView { char pad00[0x69]; u8 unk69; };

// distances from one screen's camera to every player, nearest first
struct Visibility {
    Visibility();
    u8* ranks;
    s8* players;
    float* distances;
    int* states;
    u16 rankSum;
    const int count;
    virtual ~Visibility();
};
struct KartDistances { char pad00[0xc]; float distances[4]; char pad1C[4]; u8 flags[4]; };
struct PeriodSettings { char pad00[0x20]; u32 flags; };
struct EffectOwner { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual PeriodSettings* v30(); };
struct HandleBase { void* a; u32 b; };
extern "C" void* GetPtr__Q34nw4r2ef10HandleBaseCFv(const void*);
struct Emitter {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void setActive(int);
    char pad04[0x70];
    HandleBase handle;
    inline int getState() const { void* p = GetPtr__Q34nw4r2ef10HandleBaseCFv(&handle); return !p ? 0 : *(int*)((char*)p + 0xc); }
    inline bool active() const { int state = getState(); return state == 1 || state == 2; }
};
struct Deletable { virtual ~Deletable(); };
struct Deletable40 { char pad00[0x40]; virtual ~Deletable40(); };
namespace Effects {
struct Mgr {
    Mgr() {
        unk9E4 = ZERO;
        unk9E8 = ZERO;
    }
    int playerCount, screenCount;
    u16 effectCount;
    int state;
    u8 unk10;
    u16 objectCount;
    u8 hasPocha, hasPochaYogan, hasEntry, hasEpropeller, hasEnvFire, hasKareha, hasCoin;
    float heights[8];
    int limit;
    bool unk40, unk41;
    void* resources[9];
    PlayerEffects** players;
    void* unk6C;
    Effects::WhiteFog* fog;
    void* items;
    EffectOwner* owners[200];
    Emitter* emitters[200];
    u8 active[4][200];
    Visibility** visibility;
    u16* objectIds;
    void* unk9E0;
    float unk9E4, unk9E8;
    u16 unk9EC;
    virtual ~Mgr();
};
} // namespace Effects
struct EffectMemory { void* heap; u32 emitters, groups, particleManagers, particles; };

extern "C" {
extern void* spInstance__Q26System15ResourceManager;
extern CourseMap* spInstance__Q26System9CourseMap;
extern ObjFlowManager* spInstance__13MapObjManager;
extern CameraManagerView* spInstance__13CameraManager;
extern void* spInstance__Q24Kart17KartObjectManager;
extern ScreenManager* lbl_1_bss_4168;
extern ScreenList lbl_1_bss_4188;
EffectManager* sInstance__Q27Effects3Mgr;
void* lbl_1_bss_4AF4;
u8 lbl_1_bss_4AF8;
extern void* lbl_80386E30;
extern DrawInfo lbl_802AB448;
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void* __nw__FUlPQ23EGG4Heapi(u32, void*, int);
void __dl__FPv(void*);
void __dla__FPv(void*);
int strcmp(const char*, const char*);
void EffectManager_create(u32, void*);
void EffectManager_createMemoryManager(void*, void*);
void* EffectCreator_construct(void*, int);
void* EffectResource_construct(void*, void*, void*);
void* __ct__Q27Effects5MenusFv(void*);
void* getFile__Q26System15ResourceManagerFlPCcPUl(void*, int, const char*, u32*);
void* getObject__Q24Kart17KartObjectManagerFl(void*, int);
void* kartAccessor_50__Q24Kart15KartObjectProxyFv(void*);
GeoObj* getGeoObj__Q26System9CourseMapCFUs(CourseMap*, u16);
void* getStaticInstance__Q26System8RKSystemFv();
void* GetInstance__Q34nw4r2ef12EffectSystemFv();
void nw4r_SortEffectOperatorZ();
void EffectSystem_SortEffect(void*, void*, int, const DrawInfo*);
void EffectManager_stopAllEffect(void*);
void EffectManager_resetAllCreator(void*);
void EffectManager_calcEffect(void*, int);
void fn_80225108(void*, void*, void*, int, float, float);
void EffectManager_garbageCollection(void*);
void EffectManager_draw(void*, void*, u32, u32);
u16 getObjectIdByName__Q25Field15ObjectParameterCFPCc(void*, const char*);
void* EffectPlayer_construct(void*, void*);
void* Items_construct(void*);
void Items_init(void*);
void fn_1_17CECC(void*);
void EffectPlayer_init(void*);
void EffectPlayer_toggle(void*, int);
void EffectPlayer_update(void*);
void EffectPlayer_updateFromWheelCollision(void*, u32, u32, u32);
void EffectPlayer_updateFromKartCollision(void*, u32, u32, u32);
void* getEffectByIdx__Q27Effects5MenusFUl(void*, u32);
void TextureHolder_copyFromEFB(void*, int, int, int, int, int);
int KartObjectProxy_areKartModelsVisible(void*);
void EffectMgr_loadObjectEffect(EffectManager*, GeoObj**, const char*, const char*, const char*, int);
void EffectMgr_calcPlayerEffects(EffectManager*);
void EffectMgr_updatePlayersVisibility(EffectManager*);
void EffectSub9d8_update(Visibility*, int);
void fn_1_16DD08(Visibility*, int);
extern float lbl_1_data_E360, lbl_1_data_E364;
}
void* operator new(size_t size, EGG::Heap* heap, int align);
inline void* operator new[](size_t size) { return __nwa__FUl(size); }

inline void* loadFile(int archive, const char* name) { return getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, archive, name, 0); }
inline void* newResource(void* breff, void* breft) {
    void* resource = __nw__FUl(0x20);
    if (resource) resource = EffectResource_construct(resource, breff, breft);
    return resource;
}

/* Effects::Mgr::CreateInstance */
extern "C" void EffectInfo_initStaticInstance(EGG::Heap* heap) {
    if (sInstance__Q27Effects3Mgr == 0) {
        sInstance__Q27Effects3Mgr = new (heap, 4) Effects::Mgr();
    }
    EffectManager_create(0x10, heap);
    void* p = lbl_80386E30;
    lbl_1_bss_4AF4 = p;
    EffectMemory memory;
    memory.emitters = 150;
    memory.groups = 250;
    memory.particleManagers = 250;
    memory.particles = 1500;
    memory.heap = heap;
    EffectManager_createMemoryManager(p, &memory);
}

/* init__Q27Effects3MgrFUl, Effects::Mgr::Init */
extern "C" void init__Q27Effects3MgrFUl(EffectManager* self, int state) {
    self->state = state;
    for (int i = 0; i < 16; i++) {
        void* creator = __nw__FUl(0x18);
        if (creator) EffectCreator_construct(creator, i);
    }
    void* menus = __nw__FUl(0x58);
    if (menus) menus = __ct__Q27Effects5MenusFv(menus);
    self->unk6C = menus;
    self->playerCount = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
    self->screenCount = System::RaceConfig::spInstance->mRaceScenario.mHudCount;
    self->unk9EC = 0;
    self->hasPocha = 0;
    self->hasPochaYogan = 0;
    self->hasEntry = 0;
    self->hasEpropeller = 0;
    self->hasEnvFire = 0;
    self->hasKareha = 0;
    self->hasCoin = 0;
    self->unk40 = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 3;
    self->objectCount = 0;
    self->effectCount = 0;
    self->unk41 = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
                  System::RaceConfig::Settings::GAMEMODE_AWARDS;
    self->limit = 3;
    for (int i = 0; i < 8; i++) self->heights[i] = -60000.0f;
    switch (self->state) {
    case 2: {
        self->fog = new Effects::WhiteFog();
        self->players = new PlayerEffects*[self->playerCount];
        self->visibility = new Visibility*[self->screenCount];
        for (int i = 0; i < self->screenCount; i++) {
            self->visibility[i] = new Visibility();
        }
        if (self->screenCount == 2) {
            lbl_1_data_E360 = 2000.0f;
            lbl_1_data_E364 = 4000000.0f;
            self->limit = 2;
        } else if (System::RaceConfig::spInstance->mRaceScenario.mHudCount >= 3) {
            lbl_1_data_E360 = 2000.0f;
            lbl_1_data_E364 = 4000000.0f;
            self->limit = 1;
        } else {
            lbl_1_data_E360 = 3000.0f;
            lbl_1_data_E364 = 9000000.0f;
        }
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL) {
            lbl_1_data_E360 = 10000.0f;
            lbl_1_data_E364 = 100000000.0f;
        } else if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
                   System::RaceConfig::Settings::GAMEMODE_CREDITS) {
            lbl_1_data_E360 = 50000.0f;
            lbl_1_data_E364 = 2500000000.0f;
            self->limit = System::RaceConfig::spInstance->mRaceScenario.mPlayerCount;
        }
        break;
    }
    case 4: {
        void* breff = loadFile(5, "Effect/rk_MiiBody.breff");
        void* breft = loadFile(5, "Effect/rk_MiiBody.breft");
        self->resources[0] = newResource(breff, breft);
        break;
    }
    }
}

/* reset__Q27Effects3MgrFv */
extern "C" void reset__Q27Effects3MgrFv(EffectManager* self) {
    EffectManager_stopAllEffect(lbl_1_bss_4AF4);
    EffectManager_resetAllCreator(lbl_1_bss_4AF4);
    for (int i = 0; i < 9; i++) {
        if (self->resources[i]) delete (Deletable*)self->resources[i];
        self->resources[i] = 0;
    }
    delete (Deletable*)self->unk6C;
    self->unk6C = 0;
    if (self->effectCount != 0) {
        for (int i = 0; i < self->effectCount; i++) {
            self->owners[i] = 0;
            self->emitters[i] = 0;
        }
    }
    if (self->state == 2) {
        for (int i = 0; i < self->playerCount; i++) delete (Deletable*)self->players[i];
        delete[] self->players;
        self->players = 0;
        delete (Deletable*)self->fog;
        self->fog = 0;
        delete (Deletable40*)self->items;
        self->items = 0;
        delete[] self->objectIds;
        self->objectIds = 0;
        for (int i = 0; i < self->screenCount; i++) delete self->visibility[i];
        delete[] self->visibility;
        self->visibility = 0;
    }
}

/* EffectSub9d8_destroy */
Visibility::~Visibility() {}

/* EffectMgr_loadRaceEffects, Effects::Mgr::LoadRaceEffects */
extern "C" void EffectMgr_loadRaceEffects(EffectManager* self) {
    void* breff = loadFile(0, "Effect/RKRace.breff");
    void* breft = loadFile(0, "Effect/RKRace.breft");
    self->resources[0] = newResource(breff, breft);
    u16 count = spInstance__Q26System9CourseMap->geoObjCount();
    self->objectIds = (u16*)__nwa__FUl(count * 2);
    GeoObj** obj;
    for (u16 i = 0; i < count; i++) {
        obj = (GeoObj**)getGeoObj__Q26System9CourseMapCFUs(spInstance__Q26System9CourseMap, i);
        EffectMgr_loadObjectEffect(self, obj, "leaf_effect", "effect/leaf_effect/rk_leaf_effect.breff", "effect/leaf_effect/rk_leaf_effect.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "choropu", "effect/choropu/rk_choropuMoko.breff", "effect/choropu/rk_choropuMoko.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "choropu2", "effect/choropu/rk_choropuMoko.breff", "effect/choropu/rk_choropuMoko.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DonkyCannon_wii", "effect/DonkyCannon_wii/rk_dkCannon.breff", "effect/DonkyCannon_wii/rk_dkCannon.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DonkyCannonGC", "effect/DonkyCannonGC/rk_dkCannon.breff", "effect/DonkyCannonGC/rk_dkCannon.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "tree_cannon", "effect/tree_cannon/rk_dkCannon.breff", "effect/tree_cannon/rk_dkCannon.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "oilSFC", "effect/oilSFC/rk_oil.breff", "effect/oilSFC/rk_oil.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "truckChimSmk", "effect/truckChimSmk/rk_truckChimSmk.breff", "effect/truckChimSmk/rk_truckChimSmk.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "truckChimSmkW", "effect/truckChimSmkW/rk_truckChimSmkW.breff", "effect/truckChimSmkW/rk_truckChimSmkW.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "VolcanoBall1", "effect/VolcanoBall1/rk_volc.breff", "effect/VolcanoBall1/rk_volc.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FlamePole", "effect/FlamePole/rk_flamePole.breff", "effect/FlamePole/rk_flamePole.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FlamePole_v", "effect/FlamePole_v/rk_flamePole.breff", "effect/FlamePole_v/rk_flamePole.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FlamePole_v_big", "effect/FlamePole_v_big/rk_flamePoleL.breff", "effect/FlamePole_v_big/rk_flamePoleL.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "dossunc", "effect/dossun/rk_dossun.breff", "effect/dossun/rk_dossun.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Hanabi", "effect/Hanabi/rk_stHanabi.breff", "effect/Hanabi/rk_stHanabi.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "woodbox", "effect/woodbox/rk_woodbox.breff", "effect/woodbox/rk_woodbox.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "w_woodbox", "effect/woodbox/rk_woodbox.breff", "effect/woodbox/rk_woodbox.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DKrockGC", "effect/DKrockGC/rk_DKrockGC.breff", "effect/DKrockGC/rk_DKrockGC.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Alarm", "effect/Alarm/rk_alarm.breff", "effect/Alarm/rk_alarm.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Press", "effect/Press/rk_press.breff", "effect/Press/rk_press.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Steam", "effect/Steam/rk_steam.breff", "effect/Steam/rk_steam.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "karehayama", "effect/karehayama/rk_karehayama.breff", "effect/karehayama/rk_karehayama.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FireSnake", "effect/FireSnake/rk_fireSnake.breff", "effect/FireSnake/rk_fireSnake.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FireSnake_v", "effect/FireSnake/rk_fireSnake.breff", "effect/FireSnake/rk_fireSnake.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "pocha", "effect/pocha/rk_pocha.breff", "effect/pocha/rk_pocha.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "pochaYogan", "effect/pochaYogan/rk_pochaYogan.breff", "effect/pochaYogan/rk_pochaYogan.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "pochaMori", "effect/pochaMori/rk_pochaLeaf.breff", "effect/pochaMori/rk_pochaLeaf.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Epropeller", "effect/Epropeller/rk_epropeller.breff", "effect/Epropeller/rk_epropeller.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "K_bomb_car", "effect/K_bomb_car/rk_K_bomb_car.breff", "effect/K_bomb_car/rk_K_bomb_car.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "K_bomb_car1", "effect/K_bomb_car1/rk_K_bomb_car.breff", "effect/K_bomb_car1/rk_K_bomb_car.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "sanbo", "effect/sanbo/rk_sanbo.breff", "effect/sanbo/rk_sanbo.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "sanbo_big", "effect/sanbo/rk_sanbo.breff", "effect/sanbo/rk_sanbo.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "entry", "effect/entry/rk_entry.breff", "effect/entry/rk_entry.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "dc_sandcone", "effect/dc_sandcone/rk_dc_sandcone.breff", "effect/dc_sandcone/rk_dc_sandcone.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "wanwan", "effect/wanwan/rk_wanwan.breff", "effect/wanwan/rk_wanwan.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Hwanwan", "effect/wanwan/rk_wanwan.breff", "effect/wanwan/rk_wanwan.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "KoopaFigure64", "effect/KoopaFigure64/rk_koopaFire.breff", "effect/KoopaFigure64/rk_koopaFire.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "HeyhoBallGBA", "effect/HeyhoBallGBA/rk_HeyhoBallGBA.breff", "effect/HeyhoBallGBA/rk_HeyhoBallGBA.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "crab", "effect/crab/rk_crab.breff", "effect/crab/rk_crab.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "taimatsu", "effect/taimatsu/rk_taimatsu.breff", "effect/taimatsu/rk_taimatsu.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "penguin_s", "effect/penguin_s/rk_penguin_s.breff", "effect/penguin_s/rk_penguin_s.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "penguin_m", "effect/penguin_m/rk_penguin_m.breff", "effect/penguin_m/rk_penguin_m.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "penguin_l", "effect/penguin_l/rk_penguin_l.breff", "effect/penguin_l/rk_penguin_l.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "cruiser", "effect/cruiser/rk_cruiser.breff", "effect/cruiser/rk_cruiser.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "cruiserR", "effect/cruiser/rk_cruiser.breff", "effect/cruiser/rk_cruiser.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DKship64", "effect/DKship64/rk_DKship64.breff", "effect/DKship64/rk_DKship64.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "w_itemboxline", "effect/Block/rk_block.breff", "effect/Block/rk_block.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "begoman_spike", "effect/begoman_spike/rk_begoman_spike.breff", "effect/begoman_spike/rk_begoman_spike.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "FallBsA", "effect/FallBsA/rk_fallbasin.breff", "effect/FallBsA/rk_fallbasin.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "dc_pillar", "effect/dc_pillar/rk_dc_pillar.breff", "effect/dc_pillar/rk_dc_pillar.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "volsmk", "effect/volsmk/rk_volsmk.breff", "effect/volsmk/rk_volsmk.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Flash_L", "effect/Flash_L/rk_flashBeginner.breff", "effect/Flash_L/rk_flashBeginner.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Flash_B", "effect/Flash_B/rk_flashBCross.breff", "effect/Flash_B/rk_flashBCross.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Flash_S", "effect/Flash_S/rk_flashSkate.breff", "effect/Flash_S/rk_flashSkate.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Flash_M", "effect/Flash_M/rk_flash64mario.breff", "effect/Flash_M/rk_flash64mario.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Flash_W", "effect/Flash_W/rk_flashWaluigi.breff", "effect/Flash_W/rk_flashWaluigi.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "TruckWagon", "effect/TruckWagon/rk_truck.breff", "effect/TruckWagon/rk_truck.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "hanachan", "effect/hanachan/rk_hana.breff", "effect/hanachan/rk_hana.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "BossHanachan", "effect/hanachan/rk_hana.breff", "effect/hanachan/rk_hana.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "koopaFigure", "effect/koopaBall/rk_koopaBall.breff", "effect/koopaBall/rk_koopaBall.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "quicksand", "effect/quicksand/rk_qsandDossun.breff", "effect/quicksand/rk_qsandDossun.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "w_itemboxline", "effect/Press/rk_pressItemB.breff", "effect/Press/rk_pressItemB.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "coin", "effect/coin/rk_coin.breff", "effect/coin/rk_coin.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "venice_hasi", "effect/venice_hasi/rk_venice.breff", "effect/venice_hasi/rk_venice.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Fall_Y", "effect/Fall_Y/rk_yoshiFalls.breff", "effect/Fall_Y/rk_yoshiFalls.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Fall_MH", "effect/Fall_MH/rk_ridgeFall.breff", "effect/Fall_MH/rk_ridgeFall.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "venice_gondola", "effect/venice_gondola/rk_venice_gondola.breff", "effect/venice_gondola/rk_venice_gondola.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "volfall", "effect/volfall/rk_volfall.breff", "effect/volfall/rk_volfall.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "poihana", "effect/poihana/rk_poihana.breff", "effect/poihana/rk_poihana.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "honeBall", "effect/honeBall/rk_honeBall.breff", "effect/honeBall/rk_honeBall.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "StarRing", "effect/StarRing/rk_StarRing.breff", "effect/StarRing/rk_StarRing.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "starGate", "effect/starGate/rk_starGate.breff", "effect/starGate/rk_starGate.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DemoEf", "effect/DemoEf/rk_demo.breff", "effect/DemoEf/rk_demo.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "Kamifubuki", "effect/Kamifubuki/rk_kamifubuki.breff", "effect/Kamifubuki/rk_kamifubuki.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DemoJugemu", "effect/DemoJugemu/rk_DemoJugemu.breff", "effect/DemoJugemu/rk_DemoJugemu.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DemoJugemu", "effect/DemoJugemu/rk_DemoJugemu.breff", "effect/DemoJugemu/rk_DemoJugemu.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "EnvFire", "effect/EnvFire/rk_EnvFire.breff", "effect/EnvFire/rk_EnvFire.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "EnvKareha", "effect/EnvKareha/rk_EnvKareha.breff", "effect/EnvKareha/rk_EnvKareha.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "EnvKarehaUp", "effect/EnvKarehaUp/rk_EnvKarehaUp.breff", "effect/EnvKarehaUp/rk_EnvKarehaUp.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "boble", "effect/boble/rk_boble.breff", "effect/boble/rk_boble.breft", 1);
        EffectMgr_loadObjectEffect(self, obj, "DKfalls", "effect/DKfalls/rk_64DKfalls.breff", "effect/DKfalls/rk_64DKfalls.breft", 1);
    }
}

/* EffectMgr_createPlayerEffects */
inline PlayerEffects* newPlayerEffects(int player) {
    void* effects = __nw__FUl(0xae8);
    if (effects) effects = EffectPlayer_construct(effects, getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, player));
    return (PlayerEffects*)effects;
}
extern "C" void EffectMgr_createPlayerEffects(EffectManager* self) {
    for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) self->players[i] = newPlayerEffects(i);
}

/* EffectCreateEffects_items */
extern "C" void EffectCreateEffects_items(EffectManager* self) {
    void* items = __nw__FUl(0x44);
    if (items) items = Items_construct(items);
    self->items = items;
}

inline bool same(u16 a, u16 b) { return a == b; }
#define GET(n) getObjectIdByName__Q25Field15ObjectParameterCFPCc(spInstance__13MapObjManager->flow, n)
#define SAME(a, n) same(a, GET(n))
/* EffectMgr_loadObjectEffect, Effects::Mgr::LoadObjectEffect */
extern "C" void EffectMgr_loadObjectEffect(EffectManager* self, GeoObj** object, const char* name, const char* breff, const char* breft, int archive) {
    u16 id = GET(name);
    GeoObj* data = *object;
    if ((u16)id != data->id) return;
    if (strcmp(name, "pocha") == 0 || strcmp(name, "pochaYogan") == 0 || strcmp(name, "pochaMori") == 0) {
        Position pos = data->position();
        self->heights[data->settings] = pos.y;
    }
    if (SAME(id, "FlamePole")) {
        for (u16 i = 0; i < self->objectCount; i++) if (SAME(self->objectIds[i], "FlamePole_v")) return;
    } else if (SAME(id, "FlamePole_v")) {
        for (u16 i = 0; i < self->objectCount; i++) if (SAME(self->objectIds[i], "FlamePole")) return;
    }
    if (SAME(id, "cruiser")) {
        for (u16 i = 0; i < self->objectCount; i++) if (SAME(self->objectIds[i], "cruiserR")) return;
    } else if (SAME(id, "cruiserR")) {
        for (u16 i = 0; i < self->objectCount; i++) if (SAME(self->objectIds[i], "cruiser")) return;
    }
    for (u16 i = 0; i < self->objectCount; i++) if ((u16)id == self->objectIds[i]) return;
    self->objectIds[self->objectCount] = id;
    self->objectCount++;
    void* breffFile = loadFile(archive, breff);
    void* breftFile = loadFile(archive, breft);
    void* r = newResource(breffFile, breftFile);
    self->resources[self->objectCount] = r;
    if (strcmp(name, "pocha") == 0) self->hasPocha = 1;
    else if (strcmp(name, "pochaYogan") == 0) self->hasPochaYogan = 1;
    else if (strcmp(name, "entry") == 0) self->hasEntry = 1;
    else if (strcmp(name, "Epropeller") == 0) self->hasEpropeller = 1;
    else if (strcmp(name, "EnvFire") == 0) self->hasEnvFire = 1;
    else if (strcmp(name, "EnvKareha") == 0) self->hasKareha = 1;
    else if (strcmp(name, "coin") == 0) self->hasCoin = 1;
}

/* fn_1_16C630 */
extern "C" void fn_1_16C630(EffectManager* self, EffectOwner* owner, Emitter* emitter) {
    for (u16 i = 0; i < self->effectCount; i++) {
        if (self->owners[i] == owner) return;
        if (self->emitters[i] == emitter) return;
    }
    self->owners[self->effectCount] = owner;
    self->emitters[self->effectCount] = emitter;
    self->effectCount++;
}

/* EffectMgr_initRace, Effects::Mgr::InitRace */
extern "C" void EffectMgr_initRace(EffectManager* self) {
    for (int i = 0; i < self->playerCount; i++) EffectPlayer_init(self->players[i]);
    Items_init(self->items);
    for (int i = 0; i < self->playerCount; i++)
        if (static_cast<s8>(System::RaceConfig::spInstance->getLocalPlayerCount(i)) == -1) EffectPlayer_toggle(self->players[i], 1);
    for (int s = 0; s < self->screenCount; s++)
        for (int i = 0; i < self->effectCount; i++) self->active[s][i] = 1;
    for (int i = 0; i < self->effectCount; i++) self->emitters[i]->setActive(1);
}

/* EffectMgr_update */
extern "C" void fn_1_16C870(EffectManager* self);
extern "C" void EffectMgr_update(EffectManager* self) {
    if (self->unk10 == 0) {
        if (self->state == 2) {
            fn_1_16C870(self);
        }
        EffectMgr_calcPlayerEffects(self);
    }
}

/* fn_1_16C870 */
extern "C" void fn_1_16C870(EffectManager* self) {
    self->fog->update();
    fn_1_17CECC(self->items);
    EffectMgr_updatePlayersVisibility(self);
    for (int i = 0; i < self->playerCount; i++) EffectPlayer_update(self->players[i]);
}

/* EffectMgr_calcPlayerEffects, Effects::Mgr::CalcPlayerEffects */
inline ScreenList* screenList() { return &lbl_1_bss_4188; }
extern "C" void EffectMgr_calcPlayerEffects(EffectManager* self) {
    Screen* screen;
    EffectManager_calcEffect(lbl_1_bss_4AF4, 0);
    if (self->state != 2) return;
    for (int i = 0; i < self->playerCount; i++) {
        PlayerEffects* player = self->players[i];
        u8 active = player->active, hidden = player->hidden;
        if (!active || hidden) EffectManager_calcEffect(lbl_1_bss_4AF4, i + 2);
    }
    if (!self->unk41) return;
    ScreenList* list = screenList(); if (list->ready <= 0) list->init();
    screen = screenList()->screens[0];
    if (!screen) return;
    Projection projection = screen->camera->getProjection();
    MTX34 view = *screen->camera->getView();
    fn_80225108(lbl_1_bss_4AF4, &projection, &view, 14, screen->near, screen->far);
    EffectManager_garbageCollection(lbl_1_bss_4AF4);
}

/* EffectMgr_updatePlayersVisibility, Effects::Mgr::UpdatePlayersVisibility */
extern "C" void EffectMgr_updatePlayersVisibility(EffectManager* self) {
    for (int i = 0; i < self->screenCount; i++) EffectSub9d8_update(self->visibility[i], i);
    for (int i = 0; i < self->playerCount; i++)
        if (static_cast<s8>(System::RaceConfig::spInstance->getLocalPlayerCount(i)) == -1) EffectPlayer_toggle(self->players[i], 1);
    if (self->unk9EC) return;
    for (int s = 0; s < self->screenCount; s++)
        for (int i = 0; i < self->playerCount; i++) {
            Visibility* v = self->visibility[s];
            int distance = v->ranks[(s8)i], count = v->states[i];
            if (distance <= self->limit && count <= 1) EffectPlayer_toggle(self->players[i], 0);
        }
}

inline RKSystemView* rkSystem() { return (RKSystemView*)getStaticInstance__Q26System8RKSystemFv(); }
inline void beginGroup(int group) {
    EffectManager_calcEffect(lbl_1_bss_4AF4, group);
    if (rkSystem()->unk69) EffectManager_calcEffect(lbl_1_bss_4AF4, group);
}
inline int isPlayerDriven(int i) { return KartObjectProxy_areKartModelsVisible(getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, i)); }
/* EffectMgr_draw, Effects::Mgr::Draw */
extern "C" void EffectMgr_draw(EffectManager* self) {
    s8 screen = lbl_1_bss_4168->current->index;
    if (screen == 0 && !self->unk41) {
        if (!lbl_1_bss_4AF8) {
            beginGroup(14);
            beginGroup(15);
        }
        EffectManager_garbageCollection(lbl_1_bss_4AF4);
    }
    if (self->unk10) return;
    MTX34 view = *lbl_1_bss_4168->current->camera->getView();
    MTX34 view2 = *lbl_1_bss_4168->current->camera->getView();
    DrawInfo info;
    DrawInfo info2;
    info.SetViewMtx(view);
    info2.SetViewMtx(view2);
    Screen* current = lbl_1_bss_4168->current;
    MTX34 projection;
    C_MTXLightPerspective(projection, current->fov, current->width / current->height, 0.5f, -0.5f, 0.5f, 0.5f);
    info2.SetProjMtx(projection);
    if (self->unk40) {
        void* system = GetInstance__Q34nw4r2ef12EffectSystemFv();
        lbl_802AB448 = info;
        EffectSystem_SortEffect(system, (void*)nw4r_SortEffectOperatorZ, 0, &lbl_802AB448);
    }
    switch (self->state) {
    case 2:
        EffectManager_draw(lbl_1_bss_4AF4, &info, 0, 0);
        EffectManager_draw(lbl_1_bss_4AF4, &info, 14, 0);
        for (int i = 0; i < self->playerCount; i++) {
            if (i == spInstance__13CameraManager->cameras[screen]->player) {
                if (isPlayerDriven(i)) EffectManager_draw(lbl_1_bss_4AF4, &info, i + 2, 0);
            } else {
                Visibility* v = self->visibility[screen];
                int c = v->states[i];
                u8 hidden = self->players[i]->hidden;
                bool near = v->ranks[(s8)i] <= self->limit;
                bool alone = false;
                bool& ra = alone;
                if (c == 1 && near) ra = true;
                if (alone || hidden) {
                    if (isPlayerDriven(i)) EffectManager_draw(lbl_1_bss_4AF4, &info, i + 2, 0);
                }
            }
        }
        break;
    case 4:
        EffectManager_draw(lbl_1_bss_4AF4, &info, 0, 0);
        break;
    }
}

/* fn_1_16D340 */
extern "C" void fn_1_16D340(EffectManager* self) {
    s8 screen = lbl_1_bss_4168->current->index;
    MTX34 view = *lbl_1_bss_4168->current->view.getView();
    DrawInfo info;
    info.SetViewMtx(view);
    for (int i = 0; i < self->playerCount; i++)
        if (i == spInstance__13CameraManager->cameras[screen]->player) EffectManager_draw(lbl_1_bss_4AF4, &info, i + 2, 2);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) EffectManager_draw(lbl_1_bss_4AF4, &info, 0, 2);
}

/* fn_1_16D558 */
extern "C" void fn_1_16D558(EffectManager* self) {
    if (self->screenCount == 1) return;
    int screen = lbl_1_bss_4168->current->index;
    for (int i = 0; i < self->effectCount; i++) {
        PeriodSettings* settings = self->owners[i]->v30();
        if (!settings) return;
        if (settings->flags & 0x20202020) return;
        u8 visible = ((u8*)self->owners[i]->v30())[screen + 0x20] & 1;
        int previous = screen - 1;
        if (previous == -1) previous = self->screenCount - 1;
        u8 before = self->active[previous][i];
        if (self->emitters[i]->active() && visible != before) self->emitters[i]->setActive(visible);
        self->active[screen][i] = visible;
    }
}

/* getClipInfo__6ObjectCFv */
extern "C" u32 getClipInfo__6ObjectCFv(const u32* self) {
    return self[7];
}

/* EffectMgr_updatePlayerFromWheelCollision */
extern "C" void EffectMgr_updatePlayerFromWheelCollision(EffectManager* self, int index, u32 a, u32 b, u32 c) {
    EffectPlayer_updateFromWheelCollision(self->players[index], a, b, c);
}

/* EffectMgr_updatePlayerFromKartCollision */
extern "C" void EffectMgr_updatePlayerFromKartCollision(EffectManager* self, int index, u32 a, u32 b, u32 c) {
    EffectPlayer_updateFromKartCollision(self->players[index], a, b, c);
}

/* fn_1_16D6E0 */
extern "C" void fn_1_16D6E0(EffectManager* self, u8 index, u32 value) {
    self->players[index]->unk724 = value;
}

/* EffectMgr_getMenuEffectByIdx */
extern "C" void* EffectMgr_getMenuEffectByIdx(EffectManager* self, u32 index) {
    return getEffectByIdx__Q27Effects5MenusFUl(self->unk6C, index);
}

/* calcEffect1__Q27Effects3MgrFv */
extern "C" void calcEffect1__Q27Effects3MgrFv(EffectManager* self) {
    if (self->unk10) return;
    EffectManager_calcEffect(lbl_1_bss_4AF4, 1);
}

/* drawEffect1__Q27Effects3MgrFRCQ34nw4r2ef8DrawInfo */
extern "C" void drawEffect1__Q27Effects3MgrFRCQ34nw4r2ef8DrawInfo(EffectManager* self, void* info) {
    if (self->unk10) return;
    EffectManager_draw(lbl_1_bss_4AF4, info, 1, 2);
}

/* EffectMgr_drawSelfItem, Effects::Mgr::DrawSelfItem */
extern "C" void EffectMgr_drawSelfItem(EffectManager* self) {
    if (self->unk10) return;
    MTX34 view = *lbl_1_bss_4168->current->camera->getView();
    DrawInfo info;
    info.SetViewMtx(view);
    EffectManager_draw(lbl_1_bss_4AF4, &info, 15, 0);
}

/* fn_1_16D8F0 */
extern "C" void fn_1_16D8F0(EffectManager* self) {
    TextureHolder_copyFromEFB(self->unk9E0, 0, 0, 1, 0, 0);
}

/* EffectMgr_isEveryoneLookingForwards */
extern "C" bool EffectMgr_isEveryoneLookingForwards(EffectManager* self) {
    bool result = true;
    int count = self->screenCount;
    for (u16 i = 0; i < count; i++) {
        result &= !(spInstance__13CameraManager->cameras[i]->flags & 0x20);
        if (!result) return result;
    }
    return result;
}

/* EffectMgr_isMTOrPlayer0xF4 */
extern "C" u32 EffectMgr_isMTOrPlayer0xF4(EffectManager* self, s8 id) {
    if (self->unk41) return 1;
    if (id == -1) return 0;
    return self->players[id]->unkF4;
}

/* fn_1_16D9A4, the Visibility constructor */
Visibility::Visibility()
    : count(System::RaceConfig::spInstance->mRaceScenario.mPlayerCount) {
    players = new s8[count];
    ranks = new u8[count];
    distances = new float[count];
    states = new int[count];
    rankSum = 0;
    for (int i = 0; i < count; i++) {
        ranks[i] = i;
        players[i] = i;
        rankSum += i;
    }
}

/* EffectSub9d8_update */
extern "C" void EffectSub9d8_update(Visibility* self, int screen) {
    for (int i = 0; i < self->count; i++) {
        if (i == spInstance__13CameraManager->cameras[screen]->player) {
            self->distances[i] = -1.0f;
            self->states[i] = 0;
            self->ranks[i] = 0;
            self->players[0] = i;
        } else {
            KartDistances* kart = (KartDistances*)kartAccessor_50__Q24Kart15KartObjectProxyFv(getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, i));
            if (kart->flags[screen] & 1) {
                self->distances[i] = -2.0f;
                self->states[i] = 3;
            } else {
                KartDistances* other = (KartDistances*)kartAccessor_50__Q24Kart15KartObjectProxyFv(getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, i));
                self->distances[i] = other->distances[screen];
                if (self->distances[i] >= lbl_1_data_E364) {
                    self->states[i] = 2;
                    self->distances[i] = -3.0f;
                } else {
                    self->states[i] = 1;
                }
            }
        }
    }
    fn_1_16DD08(self, screen);
    for (int i = 0; i < self->count; i++) {
        if (self->states[i] == 1) {
            s8 previous = self->ranks[i] - 1;
            if (previous == -1) {
                self->ranks[i] = System::RaceConfig::spInstance->getHudPlayerId(screen);
                previous = self->ranks[i] - 1;
                self->players[screen] = i;
            }
            if (previous != 0) {
                s8 other = self->players[previous];
                int state = self->states[other];
                bool gone = state == 3 || state == 2;
                bool nearer = state == 1 && self->distances[i] < self->distances[other];
                if (gone || nearer) {
                    self->ranks[i]--;
                    self->ranks[other]++;
                    self->players[previous] = i;
                    self->players[previous + 1] = other;
                }
            }
        }
    }
}

/* fn_1_16DD08 */
#pragma dont_inline on
extern "C" void fn_1_16DD08(Visibility* self, int) {
    int count = 0;
    int last = -1;
    for (int i = 0; i < self->count; i++) {
        if ((s8)self->ranks[i] == 0) {
            count++;
            if (self->states[i] != 0) last = i;
        }
    }
    if (count == 1) return;
    int sum = 0;
    for (int i = 0; i < self->count; i++) sum += (s8)self->ranks[i];
    int rank = self->rankSum - sum;
    self->ranks[last] = rank;
    self->players[rank] = last;
}
#pragma dont_inline reset

/* fn_1_16DE7C, the Effects::Mgr destructor */
Effects::Mgr::~Mgr() {}

/* fn_1_16DEBC */
extern "C" void fn_1_16DEBC(u32* self) {
    *self |= 0x400;
}

extern "C" {
float lbl_1_data_E360 = 3000.0f;
float lbl_1_data_E364 = 9000000.0f;
}
