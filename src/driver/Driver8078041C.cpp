#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>
#include <rk_types.h>
#include "model/ResourceChecks.hpp"

struct MiiRenderMgr {
    u8 bytes[0x1bc];
};

struct CapBase {
    u32 w[4];
};

struct CapTexture : CapBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct HeapObj {
    virtual void v0();
    virtual void v1();
    virtual void setup(void* heap);
};

extern "C" {
// Mii picture width and height, then the size and colour of the drawn quad
u32 lbl_1_data_1EA10 = 96;
u32 lbl_1_data_1EA14[7] = {96, 96, 96, 64, 64, 64, 64};
extern u8 __vt__Q23EGG10CapTexture[];
extern u8 lbl_1_bss_4168[];

void* __nw__FUlPQ23EGG4Heapi(u32 size, void* heap, u32 align);
void becomeCurrentHeap__Q23EGG4HeapFv(void* heap);
void* __ct__9ScnMgrMiiFb(void* self, u32 arg);
void ScnMgr_register(void* self, u32 arg);
void* __ct__Q23EGG12LightManagerFUlUlUc(void* self, u32 a, u32 b, u32 c);
void ScnRenderer_setLightMgr(void* a, void* b);
void setMaxCounts__Q23EGG12LightManagerFUsUs(void* self, u32 a, u32 b);
void* __ct__10GameScreenFll(void* self, u32 a, u32 b);
void* __ct__10GameCameraFP10GameScreenb(void* self, void* arg, u32 z);
void* __ct__16RendererScreenExFP10GameScreen(void* self, void* arg);
void Renderer_register2ndList(void* self);
u8* getGameScene();
void __ct__Q23EGG10CpuTextureFUsUs9_GXTexFmt(CapTexture* self, u16 width, u16 height, u32 fmt);
void alloc__Q23EGG10CpuTextureFPQ23EGG4Heap(void* self, u32 arg);
void MiiHeadsModel_updateParams(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
void MiiDriverModel_updateParams(u32 self, u32 arg1);
u32 MiiHeadsModel_setExpression(u32 self, u32 arg1);
}

struct Vec3Base {
    f32 x, y, z;
};
struct Vec3 : Vec3Base {
};

struct CamVec {
    Vec3 v;
    u8 pad[0xc];
};

struct MiiBss {
    u8 pad00[0x10];
    CamVec cam[3];
    u8 pad58[0x98];
    u8 flagF0;
    u8 flagF1;
    Vec3* get(int i) { return &cam[i].v; }
};

struct Camera {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void update();
    u8 pad04[0x60];
    Vec3 pos;
    Vec3 up;
    Vec3 target;
};

struct View {
    u32 projType;
    s32 canvasMode;
    f32 sizeX;
    f32 sizeY;
    f32 fov;
    f32 fovTan;
    f32 nearZ;
    f32 farZ;
    f32 offX;
    f32 offY;
    Vec3 scale;
    u16 flags;
    u8 pad36[0x36];
    Camera* camera;
    inline void setSizeX(f32 x) {
        flags |= 1;
        sizeX = x;
    }
    inline void setSizeY(f32 y) {
        flags |= 1;
        sizeY = y;
    }
    inline void setSize(f32 x, f32 y) {
        setSizeX(x);
        setSizeY(y);
    }
};

struct ViewHolder {
    u8 pad00[0x10];
    View* view;
};

struct PoolNode {
    PoolNode* next;
    u8 data[0x20];
};

struct ResFile {
    void* data;
    ResFile() : data(0) {}
    ResFile(const ResFile& o) : data(o.data) {}
};

struct ResNodeData {
    u8 pad00[0xc];
    u32 id;
};

struct ResNode {
    ResNodeData* data;
};

struct ResMdl {
    void* data;
    ResMdl(void* d) : data(d) {}
    ResMdl(const ResMdl& o) : data(o.data) {}
};

struct CallbackBase {
    virtual void cb();
};

struct ScnMdl {
    u8 pad00[0x11c];
    CallbackBase* callback;
    u16 pad120;
    u16 callbackNode;
};

struct MdlEntry {
    ScnMdl* scn;
    s32 type;
    bool isModel() { return type == 0 || type == 1; }
    ScnMdl* get() {
        if (isModel()) return scn;
        return 0;
    }
};

struct ModelDirector {
    virtual void v0();
    virtual void v1(u32 arg);
    u8 pad04[8];
    void* resMdl;
    u32 pad10;
    MdlEntry* entries[2];
    u8 pad1c[0xc];
    void* anm;
    ResMdl getResMdl() { return ResMdl(resMdl); }
};

struct CbBase {
    ModelDirector* model;
    u32 pad04;
};

struct MiiCallback : CbBase, CallbackBase {
    void* vt2;
    u32 pad10;
};

struct SceneObj {
    u8 pad00[0x18];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

struct SceneMgr {
    u8 pad00[0x34];
    SceneObj* obj;
};

struct Bss4170 {
    u32 pad00;
    SceneMgr* mgr;
};

struct MiiMgr {
    u8 pad00[0x10];
    void* heap;
    u8 pad14[0xc4];
    ModelDirector* model;
    ModelDirector* model1;
    ModelDirector* model2;
    ModelDirector* models[6];
    ModelDirector* group;
    u32 count;
    ViewHolder* holder;
    Vec3 pos;
    f32 f114;
    u8 b118;
    PoolNode* pool;
    PoolNode* freeList;
    u8 list[0xc];
    u32 i130;
    u8 pad134[8];
    Vec3 scale;
    u8 pad148[0x10];
    f32 f158;
    MiiCallback* callback;
    u8 pad160[0x1c];
    f32 f17c;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18c;
    u8 color[4];
    u8 pad194[0x24];
    u8 b1b8;
};

extern "C" void* lbl_1_bss_5710;
void* lbl_1_bss_5710;
static EGG::Vector3f sCamPos(0.0f, 120.0f, 100.0f);
static EGG::Vector3f sCamAt(0.0f, 120.0f, 0.0f);
static EGG::Vector3f sCamUp(0.0f, 1.0f, 0.0f);
static EGG::Vector3f sUnkVec(0.0f, 0.0f, 0.0f);
inline EGG::Vector3f::~Vector3f() {}
static f32 sPad64;
static u8 sRandInited;
static u32 sRandVals[0x20] __attribute__((aligned(16)));
extern "C" u8 lbl_1_bss_5800;
u8 lbl_1_bss_5800;
extern "C" u8 lbl_1_bss_5801[7];
u8 lbl_1_bss_5801[7];

extern "C" {
extern Vec3 RKSystem_ex;
extern void* spInstance__Q26System10MiiManager;
extern Bss4170 sInstance__6ScnMgr;
extern void* lbl_1_data_1EA38[];

void SinCosFIdx__Q24nw4r4mathFPfPff(f32* s, f32* c, f32 idx);
void* __nwa__FUlPQ23EGG4Heapi(u32 size, void* heap, s32 align);
void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(void* list, u16 offset);
void bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(ResFile* file, u32 type, const char* name);
ModelDirector* __ct__13ModelDirectorFlUlUl(void* self, u32 a, u32 b, u32 c);
void loadWithOption__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileUlP5Light(ModelDirector* self, const char* name, ResFile& file, u32 opt, void* light);
void load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(ModelDirector* self, const char* name, ResFile& file, void* light);
void linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(ModelDirector* self, u32 idx, ResFile file, const char* name, s32 type, s32 a, const char* b, u32 c, u8 d);
void play__11AnmDirectorFUsff(void* self, u32 idx, f32 a, f32 b);
void* createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(void* self, u32 a, void* heap);
ModelDirector* MiiHeadsModel___ct_Mii_r9_(void* self, u32 count, ModelDirector* model, u32 a, void* res, u32 b, u32 c);
int snprintf(char* buf, u32 n, const char* fmt, ...);
ResNodeData* GetResNode__Q34nw4r3g3d6ResMdlCFPCc(const ResMdl* self, const char* name);
void Panic(const char* file, int line, const char* msg, ...);
void __ct__13ModelCalcBaseFP13ModelDirectorP13ModelDirector(void* self, ModelDirector* model, u32 a);
void EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(ScnMdl* self, s32 timing);
}

static inline void setCamera(Camera* cam, const Vec3* pos, const Vec3* up, const Vec3* target) {
    cam->target = *target;
    cam->up = *up;
    cam->pos = *pos;
    cam->update();
}

static inline void setFov(View* view, f32 fov) {
    if (view->fov != fov) {
        view->fov = fov;
        f32 half = view->fov / 2.0f;
        f32 c, s;
        SinCosFIdx__Q24nw4r4mathFPfPff(&s, &c, 0.7111111f * half);
        view->fovTan = c / s;
    }
}

static inline void setFovSC(View* view, f32 fov) {
    if (view->fov != fov) {
        view->fov = fov;
        f32 half = view->fov / 2.0f;
        f32 s, c;
        SinCosFIdx__Q24nw4r4mathFPfPff(&s, &c, 0.7111111f * half);
        view->fovTan = c / s;
    }
}

struct OneVec {
    f32 x, y, z;
    OneVec(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    EGG::Vector3f operator*(f32 s) const {
        return EGG::Vector3f(x * s, y * s, z * s);
    }
};

static inline EGG::Vector3f scaleOne(f32 s) {
    EGG::Vector3f v(1.0f, 1.0f, 1.0f);
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

static inline void setScreenSize(u8* view, f32 w, f32 h) {
    *(f32*)(view + 0x08) = w;
    *(u16*)(view + 0x34) |= 1;
    *(f32*)(view + 0x0C) = h;
}

static inline u32 nodeId(ResNodeData* node) {
    return nw4r::g3d::ResNode(node).GetID();
}

static inline void setCallback(ScnMdl* scn, CallbackBase* cb) {
    scn->callback = cb;
}

static inline void initCallback(MiiCallback* cb, ModelDirector* model, u16 id) {
    __ct__13ModelCalcBaseFP13ModelDirectorP13ModelDirector(cb, model, 0);
    cb->vt2 = lbl_1_data_1EA38;
    *(void**)((u8*)cb + 8) = &lbl_1_data_1EA38[2];
    for (s32 i = 0; i < 2; i++) {
        cb->model->entries[i]->get()->callbackNode = id;
        CallbackBase* base = cb;
        setCallback(cb->model->entries[i]->get(), base);
        EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(cb->model->entries[i]->get(), 2);
    }
}

static inline void linkPool(u32* pool) {
    for (s32 i = 0; i < 255; i++) {
        *(u32**)&pool[i * 9] = &pool[(i + 1) * 9];
    }
}

struct CallbackSlot {
    void* vt;
};

struct NewCallback : CbBase, CallbackSlot {
    void* vt2;
    u32 pad10;
    NewCallback(ModelDirector* m, u16 id) {
        __ct__13ModelCalcBaseFP13ModelDirectorP13ModelDirector(this, m, 0);
        vt2 = lbl_1_data_1EA38;
        vt = &lbl_1_data_1EA38[2];
        for (s32 i = 0; i < 2; i++) {
            model->entries[i]->get()->callbackNode = id;
            CallbackSlot* base = this;
            model->entries[i]->get()->callback = (CallbackBase*)base;
            EnableScnMdlCallbackTiming__Q34nw4r3g3d12ScnMdlSimpleFQ44nw4r3g3d6ScnObj6Timing(model->entries[i]->get(), 2);
        }
    }
};

static inline u32 findNode(ModelDirector* m, const char* name) {
    ResMdl mdl(m->resMdl);
    return nodeId(GetResNode__Q34nw4r3g3d6ResMdlCFPCc(&mdl, name));
}

static inline u32 findNodeBuf(ModelDirector* m, const char* fmt) {
    char name[16];
    snprintf(name, 16, fmt);
    ResMdl mdl(m->resMdl);
    return nodeId(GetResNode__Q34nw4r3g3d6ResMdlCFPCc(&mdl, name));
}

// In the real TU, including model/AnmDirector.hpp emits weak AnmHolder::getFrame() (0x80557954)
// before MiiRenderMgr_init2, placing 0.0f at .rodata:0x0 before kOutlineColor at .rodata:0x4;
// the linker deduplicates it against model/AnmDirector.o with zero .text impact.
extern "C" __declspec(weak) f32 getFrame__9AnmHolderCFv() { return 0.0f; }

// 0x8077f22c | MiiRenderMgr::Init2
extern "C" void MiiRenderMgr_init2(MiiMgr* self) {
    self->scale.x = 1.0f;
    self->scale.y = 1.0f;
    self->scale.z = 1.0f;
    becomeCurrentHeap__Q23EGG4HeapFv(self->heap);
    View* view = self->holder->view;
    setCamera(view->camera, (const Vec3*)&sCamPos, (const Vec3*)&sCamAt, (const Vec3*)&sCamUp);
    setFov(view, 100.0f);
    view->scale = self->scale;
    self->pos = RKSystem_ex;
    self->f114 = 0.0f;
    self->b118 = 1;
    u32* nodes = (u32*)__nwa__FUlPQ23EGG4Heapi(0x2400, self->heap, 4);
    self->pool = (PoolNode*)nodes;
    for (int i = 0; i < 255; i++) {
        *(u32**)(nodes + i * 9) = nodes + (i + 1) * 9;
    }
    *(u32**)(nodes + 255 * 9) = 0;
    self->freeList = (PoolNode*)nodes;
    List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(self->list, 0x1c);
    self->i130 = 0x100;
    self->f158 = 3.0f;
    self->f17c = 6.4f;
    self->f188 = 0.5f;
    self->f18c = 1.0f;
    static const struct { u8 r, g, b, a; } kOutlineColor = {0, 0, 0, 255};
    self->color[0] = kOutlineColor.r;
    self->color[1] = kOutlineColor.g;
    self->color[2] = kOutlineColor.b;
    self->color[3] = kOutlineColor.a;
    self->f180 = 1.0f;
    self->f184 = 1.2f;
    becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xC94));
    self->b1b8 = 0;
    lbl_1_bss_5801[0] = lbl_1_bss_5800;
}

// 0x8077f570 | MiiRenderMgr::Init
extern "C" void MiiRenderMgr_init(u8* self, u32 arg) {
    becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(self + 0x10));
    HeapObj* obj = (HeapObj*)__nw__FUlPQ23EGG4Heapi(0x9C, *(void**)(self + 0x10), 0x20);
    if (obj != 0) {
        obj = (HeapObj*)__ct__9ScnMgrMiiFb(obj, arg);
    }
    obj->setup(*(void**)(self + 0x10));
    ScnMgr_register(obj, 1);
    if (arg == 0) {
        void* tex = ::operator new(0x2C);
        if (tex != 0) {
            tex = __ct__Q23EGG12LightManagerFUlUlUc(tex, 0x10, 0x10, 1);
        }
        *(void**)(self + 0x148) = tex;
        ScnRenderer_setLightMgr(*(void**)((u8*)obj + 0x30), tex);
        setMaxCounts__Q23EGG12LightManagerFUsUs(*(void**)(self + 0x148), 0x10, 0x10);
    }
    void* scene = __nw__FUlPQ23EGG4Heapi(0x10C, *(void**)(self + 0x10), 0x20);
    if (scene != 0) {
        scene = __ct__10GameScreenFll(scene, 0, 0);
    }
    void* extra = __nw__FUlPQ23EGG4Heapi(0x9C, *(void**)(self + 0x10), 0x20);
    if (extra != 0) {
        __ct__10GameCameraFP10GameScreenb(extra, scene, 0);
    }
    void* holder = __nw__FUlPQ23EGG4Heapi(0x28, *(void**)(self + 0x10), 0x20);
    if (holder != 0) {
        holder = __ct__16RendererScreenExFP10GameScreen(holder, scene);
    }
    *(void**)(self + 0x104) = holder;
    *(void**)((u8*)holder + 0x20) = obj;
    Renderer_register2ndList(*(void**)(self + 0x104));
    *(void**)(lbl_1_bss_4168 + 4) = *(void**)(self + 0x104);
    becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xC94));
}

static inline CapTexture* createCapTexture(void* heap, u16 w, u16 h, u32 fmt) {
    CapTexture* cap = (CapTexture*)__nw__FUlPQ23EGG4Heapi(0x28, heap, 4);
    if (cap != 0) {
        __ct__Q23EGG10CpuTextureFUsUs9_GXTexFmt(cap, w, h, fmt);
        *(void**)((u8*)cap + 0x10) = __vt__Q23EGG10CapTexture;
    }
    return cap;
}

// 0x8077f6e4 | MiiRenderMgr::CreateTextures
extern "C" void MiiRenderMgr_createTextures(u8* self) {
    for (s32 i = 0; i < 16; i++) {
        ((CapTexture**)(self + 0x18))[i] = createCapTexture(*(void**)(self + 0x10), 0x40, 0x40, 5);
        ((CapTexture**)(self + 0x18))[i]->v1();
        alloc__Q23EGG10CpuTextureFPQ23EGG4Heap(((CapTexture**)(self + 0x18))[i], 0);
        ((void**)(self + 0x58))[i] = __nw__FUlPQ23EGG4Heapi(0x20, *(void**)(self + 0x10), 4);
    }
    for (s32 i = 0; i < 4; i++) {
        ((CapTexture**)(self + 0x98))[i] = createCapTexture(*(void**)(self + 0x10), 0x100, 0x100, 5);
        ((CapTexture**)(self + 0x98))[i]->v1();
        alloc__Q23EGG10CpuTextureFPQ23EGG4Heap(((CapTexture**)(self + 0x98))[i], 0);
        ((void**)(self + 0xA8))[i] = __nw__FUlPQ23EGG4Heapi(0x20, *(void**)(self + 0x10), 4);
    }
}

// 0x8077f82c
extern "C" void fn_1_26F478(MiiRenderMgr* self) {
    CapTexture* cap = (CapTexture*)__nw__FUlPQ23EGG4Heapi(0x28, *(void**)(self->bytes + 0x10), 0x20);
    if (cap != 0) {
        __ct__Q23EGG10CpuTextureFUsUs9_GXTexFmt(cap, (u16)lbl_1_data_1EA10, (u16)lbl_1_data_1EA14[0], 6);
        *(void**)((u8*)cap + 0x10) = __vt__Q23EGG10CapTexture;
    }
    *(CapTexture**)(self->bytes + 0x14) = cap;
    cap->v1();
    alloc__Q23EGG10CpuTextureFPQ23EGG4Heap(*(void**)(self->bytes + 0x14), 0);
}

// 0x8077f8c8
extern "C" void setMiiSize__12MiiRenderMgrFUsUs(MiiRenderMgr* self, u16 width, u16 height) {
    *(u16*)(self->bytes + 0x160) = width;
    *(u16*)(self->bytes + 0x162) = height;
}

// 0x8077f8d4 | MiiRenderMgr::InitMenuModels
extern "C" void MiiRenderMgr_initMenuModels(MiiMgr* self) {
    union {
        char name[16];
        f64 _align;
    };
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "ma_mii_f.brres");
    ModelDirector* m = (ModelDirector*)::operator new(0x4c);
    if (m) m = __ct__13ModelDirectorFlUlUl(m, 1, 0, 0);
    self->model1 = m;
    loadWithOption__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileUlP5Light(self->model1, "model", file, 0x100, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->model1, 0, file, "stand", 0, 0, 0, 9, 0);
    self->model1->v1(0);
    play__11AnmDirectorFUsff(self->model1->anm, 0, 0.0f, 1.0f);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "icon_mii.brres");
    m = (ModelDirector*)::operator new(0x4c);
    if (m) m = __ct__13ModelDirectorFlUlUl(m, 1, 0, 0);
    self->model2 = m;
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->model2, "icon_mii", file, 0);
    self->model = self->model1;
    self->count = 4;
    void* res = createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, 0, self->heap);
    ModelDirector* g = (ModelDirector*)::operator new(0x70);
    if (g) g = MiiHeadsModel___ct_Mii_r9_(g, self->count, self->model, 0, res, 1, 0);
    self->group = g;
    self->group->v1(0);
    snprintf(name, 16, "face_1");
    u32 id = findNode(self->model, name);
    self->callback = (MiiCallback*)new NewCallback(self->model, id);
    sInstance__6ScnMgr.mgr->obj->v4();
}

// 0x8077fc3c | MiiRenderMgr::InitAwardModels
extern "C" void fn_1_26F888(MiiMgr* self) {
    char name[16];
    ModelDirector** models = self->models;
    for (s32 i = 0; i < 6; i++) {
        ModelDirector* m = (ModelDirector*)::operator new(0x4c);
        if (m) m = __ct__13ModelDirectorFlUlUl(m, 1, 0, 0);
        models[i] = m;
    }
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "sa_mii_m.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[0], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[0], 0, file, "stand", 0, 0, 0, 9, 0);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "sa_mii_f.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[1], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[1], 0, file, "stand", 0, 0, 0, 9, 0);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "ma_mii_m.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[2], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[2], 0, file, "stand", 0, 0, 0, 9, 0);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "ma_mii_f.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[3], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[3], 0, file, "stand", 0, 0, 0, 9, 0);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "la_mii_m.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[4], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[4], 0, file, "stand", 0, 0, 0, 9, 0);
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 5, "la_mii_f.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->models[5], "model", file, 0);
    linkAnimation__13ModelDirectorFUsQ34nw4r3g3d7ResFilePCc7AnmTypebPCclUc(self->models[5], 0, file, "stand", 0, 0, 0, 9, 0);
    for (s32 i = 0; i < 6; i++) {
        models[i]->v1(0);
    }
    self->model = self->models[3];
    play__11AnmDirectorFUsff(self->model->anm, 0, 0.0f, 1.0f);
    self->count = 4;
    void* res = createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, 0, self->heap);
    ModelDirector* g = (ModelDirector*)::operator new(0x70);
    if (g) g = MiiHeadsModel___ct_Mii_r9_(g, self->count, self->model, 0, res, 1, 0);
    self->group = g;
    self->group->v1(0);
    snprintf(name, 16, "face_1");
    u32 id = findNode(self->model, name);
    self->callback = (MiiCallback*)new NewCallback(self->model, id);
}

// 0x80780100 | MiiRenderMgr::InitRaceModels
extern "C" void MiiRenderMgr_initRaceModels(MiiMgr* self) {
    char name[16];
    becomeCurrentHeap__Q23EGG4HeapFv(self->heap);
    ModelDirector* m = (ModelDirector*)__nw__FUlPQ23EGG4Heapi(0x4c, self->heap, 4);
    if (m) m = __ct__13ModelDirectorFlUlUl(m, 1, 0, 0);
    self->model = m;
    ResFile file;
    bindResFile__13ModelDirectorFRQ34nw4r3g3d7ResFileUlPCc(&file, 0, "icon_mii.brres");
    load__13ModelDirectorFPCcRQ34nw4r3g3d7ResFileP5Light(self->model, "icon_mii", file, 0);
    self->count = 4;
    void* res = createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, 0, self->heap);
    ModelDirector* g = (ModelDirector*)__nw__FUlPQ23EGG4Heapi(0x70, self->heap, 4);
    if (g) g = MiiHeadsModel___ct_Mii_r9_(g, self->count, self->model, 0, res, 1, 0);
    self->group = g;
    self->model->v1(0);
    self->group->v1(0);
    snprintf(name, 16, "face_1");
    ResMdl mdl(self->model->resMdl);
    u32 id = nodeId(GetResNode__Q34nw4r3g3d6ResMdlCFPCc(&mdl, name));
    self->callback = (MiiCallback*)new NewCallback(self->model, id);
    becomeCurrentHeap__Q23EGG4HeapFv(*(void**)(getGameScene() + 0xC94));
}

// 0x807803bc (0x60B)
extern "C" u32 fn_1_270008(u32 self, u32 arg1, u32 arg2, u32 arg3) {
    u32 sv0, sv1;
    u32 v1;
    v1 = arg1;
    sv0 = arg2;
    sv1 = self;
    self = *(u32*)((u8*)self + 0xFC);
    arg1 = *(u32*)((u8*)sv1 + 0x100);
    arg2 = *(u32*)((u8*)sv1 + 0xD8);
    MiiHeadsModel_updateParams(self, arg1, arg2, arg3, v1);
    self = *(u32*)((u8*)sv1 + 0xD8);
    arg1 = *(u32*)((u8*)sv1 + 0xFC);
    MiiDriverModel_updateParams(self, arg1);
    self = *(u32*)((u8*)sv1 + 0xFC);
    arg1 = sv0;
    self = (u32)MiiHeadsModel_setExpression(self, arg1);
    return (u32)self;
}

// ===== MERGED FROM Driver8078041C.cpp =====

struct _VC_0_14_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call(u32) = 0;
};

struct _VC_0_C_2_0_void {
    virtual void _p0() = 0;
    virtual void call(u32) = 0;
};

struct CapBase41C {
    u32 w[4];
};

struct CapTexture41C : CapBase41C {
    virtual void v0();
    virtual void v1();
    virtual void v2(void* dst);
    virtual void v3();
};

struct Pair {
    u32 a;
    u32 b;
};

struct Vec3_41C {
    f32 x;
    f32 y;
    f32 z;
    Vec3_41C() {}
    Vec3_41C(const Vec3_41C& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Vec3_41C& operator=(const Vec3_41C& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct CamObj {
    u8 pad[0x64];
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 atX;
    f32 atY;
    f32 atZ;
    f32 upX;
    f32 upY;
    f32 upZ;
};

struct CamHolder {
    u8 pad[0x6C];
    CamObj* cam;
};

struct LookAt {
    u8 pad0[0x10];
    f32 fov;
    f32 cot;
    u8 pad1[0x28 - 0x18];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
};

struct CtrlState {
    u8 pad[0x2E];
    u16 hold;
    f32 stickZ;
    f32 stickY;
    u8 pad2[0x46 - 0x38];
    u16 prev;
};

struct MiiRenderParams {
    u32 tex;
    u32 unk04;
    s32 unk08;
    u32 unk0C;
    s32 unk10;
    s32 unk14;
    f32 angle;
    u8 unk1C;
    u8 pad1D[3];
};

extern "C" {
extern u8 RKSystem_ey[];
extern u32 sTVMode__Q23EGG6Screen;
extern u8 sTVModeInfo__Q23EGG6Screen[];
extern Vec3_41C lbl_802A4100;
extern CtrlState lbl_1_bss_ctrl;

void fn_1_270360(u8* self);
void MiiRenderMgr_updateScreenFromTexture(u32 self, u32 arg);
void calcAndDrawSecondary__6ScnMgrFv();
void copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(void* self, int x, int y, u8 b, int fmt);
u32 GXGetTexBufferSize(u16 w, u16 h, u8 fmt, u8 mip, u8 n);
void DCFlushRange(void* p, u32 n);
void FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(void* self, u32 a, u32* b, u32 c);
void MiiRenderMgr_initLights(u8* self, u32 arg);
void CpuTexture_construct(void* tex, u32 arg);
void configure__Q23EGG10CapTextureFv(void* tex);
void __dt__Q23EGG10CpuTextureFv(void* tex, int flag);
struct CadMgrI;
struct CapTexV;
u32 MiiRenderMgr_createAndDraw(CadMgrI* self, MiiRenderParams params, const u32* miis, u32* counts);
void fn_1_271814(u8* self, CapTexV* tex, s32 mode, s32 rows, s32 cols) NEVER_INLINE;
void fn_1_2706EC(Pair* out, u8* self);
void VEC3_fromNeg(Vec3_41C* dst, const Vec3_41C* src);
void setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(void* mtx, const Vec3_41C* axis, f32 angle);
void multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(Vec3_41C* dst, const void* mtx, const Vec3_41C* src);
void Reset__Q23EGG12LightManagerFv(void* lights);
void CalcDirDist__Q23EGG11LightObjectFv(void* light);
f32 fn_1_270704(u32 self, u32 arg1);
void GXDrawDone();
void MiiRenderMgr_addMii(u8* self, u32 tex, u32 a, u32 unused, s32 b, u32 c, s32 d);
}

struct CamCall {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call() = 0;
};

struct LinkNode {
    LinkNode* next;
    u32 payload[8];
};

struct GXColor {
    u8 r, g, b, a;
};

struct LightObj {
    u8 pad0[8];
    Vec3_41C dir;
    Vec3_41C pos;
    u8 pad1[0x30 - 0x20];
    f32 unk30;
};

struct Lights {
    u8 pad0[0xC];
    LightObj** list;
    GXColor* ambient;
};

struct Matrix34f {
    f32 m[3][4];
};

static inline Vec3_41C* camPos(u8* cam) { return (Vec3_41C*)(cam + 0x64); }
static inline Vec3_41C* camAt(u8* cam) { return (Vec3_41C*)(cam + 0x70); }
static inline Vec3_41C* camUp(u8* cam) { return (Vec3_41C*)(cam + 0x7C); }

// 0x8078041c
extern "C" void fn_1_270068(u8* self) {
    u32* nodes = (u32*)__nwa__FUlPQ23EGG4Heapi(0x2400, *(void**)(self + 0x10), 4);
    *(u32**)(self + 0x11C) = nodes;
    for (int i = 0; i < 255; i++) {
        *(u32**)(nodes + i * 9) = nodes + (i + 1) * 9;
    }
    *(u32**)(nodes + 255 * 9) = 0;
    *(u32**)(self + 0x120) = nodes;
    List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(self + 0x124, 0x1c);
    *(u32*)(self + 0x130) = 0x100;
}

static inline u32 asA(u32 value) { return value; }


// 0x807805d0
extern "C" void fn_1_27021C(MiiMgr* self) {
    View* view = self->holder->view;
    setCamera(view->camera, (const Vec3*)&sCamPos, (const Vec3*)&sCamAt, (const Vec3*)&sCamUp);
    setFovSC(view, 100.0f);
    view->scale = self->scale;
    self->pos = RKSystem_ex;
    self->f114 = 0.0f;
    self->b118 = 1;
}

// 0x80780714
extern "C" void fn_1_270360(u8* self) {
    Pair a;
    Pair b;
    void (*getPair)(Pair*, u8*) = fn_1_2706EC;
    getPair(&a, 0);
    getPair(&b, 0);
    CtrlState* ctrl = 0;
    u8* model = *(u8**)(*(u8**)(self + 0x104) + 0x10);
    u8* cam = *(u8**)(model + 0x6C);
    f32 stickZ = ctrl->stickZ;
    f32 stickY = ctrl->stickY;
    Vec3_41C at;
    Vec3_41C up;
    Vec3_41C pos;
    up = *camUp(cam);
    at = *camAt(cam);
    pos = *camPos(cam);
    pos.y += stickY;
    *(f32*)(self + 0x114) += stickY;
    pos.z += stickZ;
    at.y += stickY;
    EGG::Vector3f scale = scaleOne(0.01f);
    if (ctrl->hold & 0x100) {
        f32* zoom = (f32*)(self + 0x13C);
        zoom[0] += scale.x;
        zoom[1] += scale.y;
        zoom[2] += scale.z;
    }
    if (ctrl->hold & 0x200) {
        Vec3_41C neg;
        VEC3_fromNeg(&neg, (const Vec3_41C*)&scale);
        f32* zoom = (f32*)(self + 0x13C);
        zoom[0] += neg.x;
        zoom[1] += neg.y;
        zoom[2] += neg.z;
    }
    u16 hold = ctrl->hold;
    u16 bit0 = hold & 1;
    if (bit0 || (hold & 2)) {
        f32 ang = 0.0f;
        if (bit0) {
            ang = 1.0f;
        } else if (hold & 2) {
            ang = -1.0f;
        }
        ang *= 0.017453292f;
        Matrix34f mtx;
        mtx.m[0][3] = lbl_802A4100.x;
        mtx.m[1][3] = lbl_802A4100.y;
        mtx.m[2][3] = lbl_802A4100.z;
        setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&mtx, (const Vec3_41C*)RKSystem_ey, ang);
        {
            Vec3_41C tmp;
            multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&tmp, &mtx, &pos);
            pos = tmp;
        }
        {
            Vec3_41C tmp;
            multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&tmp, &mtx, (Vec3_41C*)(self + 0x108));
            *(Vec3_41C*)(self + 0x108) = tmp;
        }
    } else {
        u16 bit3 = hold & 8;
        if (bit3 || (hold & 4)) {
            f32 ang = 0.0f;
            if (bit3) {
                ang = 1.0f;
            } else if (hold & 4) {
                ang = -1.0f;
            }
            ang *= 0.017453292f;
            Matrix34f mtx;
            mtx.m[0][3] = lbl_802A4100.x;
            mtx.m[1][3] = lbl_802A4100.y;
            mtx.m[2][3] = lbl_802A4100.z;
            setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(&mtx, (const Vec3_41C*)(self + 0x108), ang);
            pos.y -= *(f32*)(self + 0x114);
            {
                Vec3_41C tmp;
                multVector__Q23EGG9Matrix34fCFRCQ23EGG8Vector3f(&tmp, &mtx, &pos);
                pos = tmp;
            }
            pos.y += *(f32*)(self + 0x114);
        }
    }
    u16 pressed = ctrl->hold & ~ctrl->prev;
    if (pressed & 0x10) {
        if (*(u8*)(self + 0x118) != 0) {
            *(u8*)(self + 0x118) = 0;
        } else {
            *(u8*)(self + 0x118) = 1;
        }
    }
    *camUp(cam) = up;
    *camAt(cam) = at;
    *camPos(cam) = pos;
    *(Vec3_41C*)(model + 0x28) = *(Vec3_41C*)(self + 0x13C);
    ((CamCall*)cam)->call();
}

// 0x80780aa0
extern "C" void fn_1_2706EC(Pair* out, u8* self) {
    u8* p = *(u8**)(self + 4);
    u32 a = asA(*(u32*)(p + 0xa0));
    u32 b = *(u32*)(p + 0xa4);
    out->b = b;
    out->a = a;
}
// 0x80780ab8 (0x128B)
#pragma dont_inline on
extern "C" f32 fn_1_270704(u32 self, u32 arg1) {
    u8 stack[0x18];
    u32 sv0, sv1, sv2;
    u32 v0, v1;
    f32 fv1, fv0;
        sv2 = self;
    v1 = *(u32*)((u8*)self + 0x104);
    sv1 = *(u32*)((u8*)v1 + 0x10);
    self = *(u32*)((u8*)sv1 + 0x6C);
    if ((s32)arg1 == 0) goto L_00270750;
    if ((s32)arg1 == (s32)1) goto L_0027076C;
    if ((s32)arg1 == (s32)2) goto L_00270788;
    goto L_002707A0;
L_00270750:
    fv0 = -75.5f;
    *(f32*)((u8*)self + 0x64) = (f32)fv0;
    fv0 = 138.0f;
    *(f32*)((u8*)self + 0x68) = (f32)fv0;
    fv0 = 107.9f;
    *(f32*)((u8*)self + 0x6C) = (f32)fv0;
    goto L_002707A0;
L_0027076C:
    fv0 = 0.0f;
    *(f32*)((u8*)self + 0x64) = (f32)fv0;
    fv0 = 138.0f;
    *(f32*)((u8*)self + 0x68) = (f32)fv0;
    fv0 = 107.9f;
    *(f32*)((u8*)self + 0x6C) = (f32)fv0;
    goto L_002707A0;
L_00270788:
    fv0 = 75.5f;
    *(f32*)((u8*)self + 0x64) = (f32)fv0;
    fv0 = 138.0f;
    *(f32*)((u8*)self + 0x68) = (f32)fv0;
    fv0 = 107.9f;
    *(f32*)((u8*)self + 0x6C) = (f32)fv0;
L_002707A0:
    fv1 = 0.0f;
    *(f32*)((u8*)self + 0x70) = (f32)fv1;
    arg1 = (u32)RKSystem_ey;
    fv0 = 138.0f;
    *(f32*)((u8*)self + 0x74) = (f32)fv0;
    *(f32*)((u8*)self + 0x78) = (f32)fv1;
    fv0 = *(f32*)(RKSystem_ey);
    *(f32*)((u8*)self + 0x7C) = (f32)fv0;
    fv0 = *(f32*)((u8*)arg1 + 4);
    *(f32*)((u8*)self + 0x80) = (f32)fv0;
    fv0 = *(f32*)((u8*)arg1 + 8);
    *(f32*)((u8*)self + 0x84) = (f32)fv0;
    ((_VC_0_14_2_0_void*)self)->call(arg1);
    fv1 = *(f32*)((u8*)sv2 + 0x158);
    v0 = 1;
    fv0 = 1.0f;
    fv0 = (f32)fv0 * (f32)fv1;
    *(f32*)((u8*)sv1 + 0x28) = (f32)fv0;
    *(f32*)((u8*)sv1 + 0x2C) = (f32)fv0;
    *(f32*)((u8*)sv1 + 0x30) = (f32)fv0;
    *(u8*)((u8*)sv2 + 0x118) = (u8)v0;
    *(f32*)stack = (f32)fv0;
    *(f32*)(stack + 4) = (f32)fv0;
    *(f32*)(stack + 8) = (f32)fv0;
    return (f32)fv1;
}
#pragma dont_inline reset

// 0x80780be0
extern "C" void fn_1_27082C(u8* self) {
    u8* saved = self;
    u8* model = *(u8**)(*(u8**)(self + 0x104) + 0x10);
    u8* ey = RKSystem_ey;
    u8* cam = *(u8**)(model + 0x6C);
    *(f32*)(cam + 0x64) = 0.0f;
    *(f32*)(cam + 0x68) = 135.0f;
    *(f32*)(cam + 0x6C) = 99.0f;
    *(f32*)(cam + 0x70) = 0.0f;
    *(f32*)(cam + 0x74) = 135.0f;
    *(f32*)(cam + 0x78) = 0.0f;
    *(f32*)(cam + 0x7C) = *(f32*)ey;
    *(f32*)(cam + 0x80) = *(f32*)(ey + 4);
    *(f32*)(cam + 0x84) = *(f32*)(ey + 8);
    ((_VC_0_14_2_0_void*)cam)->call((u32)ey);
    *(f32*)(saved + 0x158) = 0.6f;
    *(EGG::Vector3f*)(model + 0x28) = scaleOne(*(f32*)(saved + 0x158));
    *(u8*)(saved + 0x118) = 1;
}

// 0x80780cb0
extern "C" void fn_1_2708FC(u8* self) {
    u8* saved = self;
    u8* model = *(u8**)(*(u8**)(self + 0x104) + 0x10);
    u8* ey = RKSystem_ey;
    u8* cam = *(u8**)(model + 0x6C);
    *(f32*)(cam + 0x64) = -2.0f;
    *(f32*)(cam + 0x68) = 146.0f;
    *(f32*)(cam + 0x6C) = 75.0f;
    *(f32*)(cam + 0x70) = -2.0f;
    *(f32*)(cam + 0x74) = 137.0f;
    *(f32*)(cam + 0x78) = 0.0f;
    *(f32*)(cam + 0x7C) = *(f32*)ey;
    *(f32*)(cam + 0x80) = *(f32*)(ey + 4);
    *(f32*)(cam + 0x84) = *(f32*)(ey + 8);
    ((_VC_0_14_2_0_void*)cam)->call((u32)ey);
    *(f32*)(saved + 0x158) = 0.12f;
    *(EGG::Vector3f*)(model + 0x28) = scaleOne(*(f32*)(saved + 0x158));
    *(u8*)(saved + 0x118) = 1;
}

// 0x80780d88
extern "C" void fn_1_2709D4(u8* self) {
    u8* saved = self;
    u8* model = *(u8**)(*(u8**)(self + 0x104) + 0x10);
    u8* cam = *(u8**)(model + 0x6C);
    if (*(u8*)(self + 0x1B8) != 0) {
        *(f32*)(cam + 0x64) = *(f32*)(self + 0x1A0);
        u8* ey = RKSystem_ey;
        *(f32*)(cam + 0x68) = *(f32*)(self + 0x1A4);
        *(f32*)(cam + 0x6C) = *(f32*)(self + 0x1A8);
        *(f32*)(cam + 0x70) = *(f32*)(self + 0x1AC);
        *(f32*)(cam + 0x74) = *(f32*)(self + 0x1B0);
        *(f32*)(cam + 0x78) = *(f32*)(self + 0x1B4);
        *(f32*)(cam + 0x7C) = *(f32*)ey;
        *(f32*)(cam + 0x80) = *(f32*)(ey + 4);
        *(f32*)(cam + 0x84) = *(f32*)(ey + 8);
        ((_VC_0_14_2_0_void*)cam)->call((u32)ey);
    } else {
        u8* ey = RKSystem_ey;
        *(f32*)(cam + 0x64) = 0.0f;
        *(f32*)(cam + 0x68) = 133.0f;
        *(f32*)(cam + 0x6C) = 99.5f;
        *(f32*)(cam + 0x70) = 0.0f;
        *(f32*)(cam + 0x74) = 133.0f;
        *(f32*)(cam + 0x78) = 0.0f;
        *(f32*)(cam + 0x7C) = *(f32*)ey;
        *(f32*)(cam + 0x80) = *(f32*)(ey + 4);
        *(f32*)(cam + 0x84) = *(f32*)(ey + 8);
        ((_VC_0_14_2_0_void*)cam)->call((u32)ey);
    }
    *(f32*)(saved + 0x158) = 0.16f;
    *(EGG::Vector3f*)(model + 0x28) = scaleOne(*(f32*)(saved + 0x158));
    *(u8*)(saved + 0x118) = 1;
}

// 0x80780ed0 (0x3CB)
extern "C" void setCamera__12MiiRenderMgrFRCQ23EGG8Vector3fRCQ23EGG8Vector3f(u8* self, u32 arg1, u32 arg2) {
    *(f32*)(self + 0x1A0) = *(f32*)((u8*)arg1);
    *(f32*)(self + 0x1A4) = *(f32*)((u8*)arg1 + 4);
    *(f32*)(self + 0x1A8) = *(f32*)((u8*)arg1 + 8);
    *(f32*)(self + 0x1AC) = *(f32*)((u8*)arg2);
    *(f32*)(self + 0x1B0) = *(f32*)((u8*)arg2 + 4);
    *(f32*)(self + 0x1B4) = *(f32*)((u8*)arg2 + 8);
    *(u8*)(self + 0x1B8) = 1;
}

// 0x80780f0c
extern "C" void MiiRenderMgr_initLights(u8* self, u32 arg) {
    Reset__Q23EGG12LightManagerFv(*(void**)(self + 0x148));
    if ((s32)arg == 0) {
        LightObj* light = (*(Lights**)(self + 0x148))->list[0];
        f32 f0 = 1000.0f;
        f32 f1 = 0.0f;
        f32 unk = 0.4f;
        Vec3_41C pos;
        pos.x = f1;
        pos.y = f1;
        pos.z = f0;
        light->pos.x = pos.x;
        light->pos.y = pos.y;
        light->pos.z = pos.z;
        Vec3_41C dir;
        dir.x = f1;
        dir.y = f1;
        dir.z = f1;
        light->dir.x = dir.x;
        light->dir.y = dir.y;
        light->dir.z = dir.z;
        CalcDirDist__Q23EGG11LightObjectFv(light);
        light->unk30 = unk;
        GXColor c = {0xD2, 0xBE, 0xB4, 0xFF};
        *(*(Lights**)(self + 0x148))->ambient = c;
    } else if ((s32)arg == 1) {
        GXColor c = {0xD2, 0xBE, 0xB4, 0xFF};
        *(*(Lights**)(self + 0x148))->ambient = c;
    } else if ((s32)arg == 2) {
        LightObj* light = (*(Lights**)(self + 0x148))->list[0];
        Vec3_41C pos;
        pos.x = 200.0f;
        pos.y = 750.0f;
        pos.z = 1000.0f;
        light->pos = pos;
        Vec3_41C dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        light->dir = dir;
        CalcDirDist__Q23EGG11LightObjectFv(light);
        GXColor c = {0x73, 0x69, 0x64, 0xFF};
        *(*(Lights**)(self + 0x148))->ambient = c;
    } else if ((s32)arg == 3) {
        GXColor c = {0x73, 0x69, 0x64, 0xFF};
        *(*(Lights**)(self + 0x148))->ambient = c;
    }
}

// 0x80781128
extern "C" void fn_1_270D74(u8* self) {
    void* cap;
    u8* look = *(u8**)(*(u8**)(self + 0x104) + 0x10);
    *(f32*)(*(u8**)(self + 0x15C) + 0x10) = sPad64;
    fn_1_270360(self);
    cap = *(void**)(self + 0x14);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xD8))->call(1);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xFC))->call(1);
    MiiRenderMgr_updateScreenFromTexture((u32)self, (u32)cap);
    calcAndDrawSecondary__6ScnMgrFv();
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xD8))->call(0);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xFC))->call(0);
    u16 h = *(u16*)(sTVModeInfo__Q23EGG6Screen + sTVMode__Q23EGG6Screen * 0xC + 2);
    f32 hf = h;
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(*(void**)(self + 0x14), 0, 0, 1, -1);
    u8* tex = *(u8**)(self + 0x14);
    u32 size = GXGetTexBufferSize(*(u16*)(tex + 0), *(u16*)(tex + 2), *(u8*)(tex + 5), 0, 1);
    tex = *(u8**)(self + 0x14);
    DCFlushRange(*(void**)(tex + 0xC), size);
    ((CapTexture41C*)*(void**)(self + 0x14))->v2(self + 0xB8);
    u32 zero = 0;
    FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(look, 7, &zero, 0);
    (void)hf;
}

// 0x80781290
extern "C" void MiiRenderMgr_addMii(u8* self, u32 texId, u32 a, u32 unused, s32 b, u32 c, s32 d) {
    u32 zero;
    struct { u64 a[5]; } tex;
    CpuTexture_construct(&tex, texId);
    *(void**)((u8*)&tex + 0x10) = __vt__Q23EGG10CapTexture;
    configure__Q23EGG10CapTextureFv(&tex);
    switch ((s32)*(u16*)&tex) {
    case 0x60:
        if (b == 1) {
            *(f32*)(self + 0x158) = 0.4f;
        } else {
            *(f32*)(self + 0x158) = 0.36f;
        }
        break;
    case 0x30:
        *(f32*)(self + 0x158) = 0.85f;
        break;
    case 0x20:
        if (d != 0) {
            *(f32*)(self + 0x158) = 1.15f;
        } else {
            *(f32*)(self + 0x158) = 1.4f;
        }
        break;
    }
    MiiHeadsModel_updateParams(*(u32*)(self + 0xFC), *(u32*)(self + 0x100), *(u32*)(self + 0xD8), 0, a);
    MiiDriverModel_updateParams(*(u32*)(self + 0xD8), *(u32*)(self + 0xFC));
    MiiHeadsModel_setExpression(*(u32*)(self + 0xFC), c);
    fn_1_270704((u32)self, (u32)b);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xD8))->call(1);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xFC))->call(1);
    MiiRenderMgr_updateScreenFromTexture((u32)self, (u32)&tex);
    calcAndDrawSecondary__6ScnMgrFv();
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xD8))->call(0);
    ((_VC_0_C_2_0_void*)*(void**)(self + 0xFC))->call(0);
    u32 size = GXGetTexBufferSize(*(u16*)((u8*)&tex + 0), *(u16*)((u8*)&tex + 2), *(u8*)((u8*)&tex + 5), 0, 1);
    DCFlushRange(*(void**)((u8*)&tex + 0xC), size);
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(&tex, 0, 0, 1, -1);
    GXDrawDone();
    zero = 0;
    FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(*(u8**)(*(u8**)(self + 0x104) + 0x10), 7, &zero, 0);
    __dt__Q23EGG10CpuTextureFv(&tex, 0);
}

// 0x80781474
extern "C" u32 render__12MiiRenderMgrF15MiiRenderParams(u8* self, MiiRenderParams params) {
    *(f32*)(*(u8**)(self + 0x15C) + 0x10) = params.angle;
    MiiRenderMgr_initLights(self, params.unk0C);
    u8 tex[0x28];
    CpuTexture_construct(tex, params.tex);
    *(void**)(tex + 0x10) = __vt__Q23EGG10CapTexture;
    configure__Q23EGG10CapTextureFv(tex);
    if (MiiRenderMgr_createAndDraw((CadMgrI*)self, params, 0, 0) == 0) {
        __dt__Q23EGG10CpuTextureFv(tex, 0);
        return 0;
    }
    fn_1_271814(self, (CapTexV*)tex, params.unk08, params.unk10, params.unk14);
    *(u8*)(self + 0x1B8) = 0;
    __dt__Q23EGG10CpuTextureFv(tex, 0);
    return 1;
}

// 0x80781584
extern "C" u32 render__12MiiRenderMgrF15MiiRenderParamsPP3MiiPUl(u8* self, MiiRenderParams params, void* miis, u32* counts) {
    *(f32*)(*(u8**)(self + 0x15C) + 0x10) = params.angle;
    MiiRenderMgr_initLights(self, params.unk0C);
    u8 tex[0x28];
    CpuTexture_construct(tex, params.tex);
    *(void**)(tex + 0x10) = __vt__Q23EGG10CapTexture;
    configure__Q23EGG10CapTextureFv(tex);
    if (MiiRenderMgr_createAndDraw((CadMgrI*)self, params, (const u32*)miis, counts) == 0) {
        __dt__Q23EGG10CpuTextureFv(tex, 0);
        return 0;
    }
    fn_1_271814(self, (CapTexV*)tex, params.unk08, params.unk10, params.unk14);
    *(u8*)(self + 0x1B8) = 0;
    __dt__Q23EGG10CpuTextureFv(tex, 0);
    return 1;
}

// ===== MERGED FROM Driver80781694.cpp =====

struct _VC_0_C_2_0_void_694 {
    virtual void _p0() = 0;
    virtual void call(u32) = 0;
};

struct _VC_0_14_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void call() = 0;
};

struct CapTexV {
    u16 w;
    u16 h;
    u8 unk4;
    u8 fmt;
    u16 unk6;
    u32 unk8;
    u32 dataPtr;
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call(u32) = 0;
};

struct Vec3f {
    f32 x, y, z;
    Vec3f() {}
    Vec3f(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
};

typedef float Mtx[3][4];
typedef float (*MtxPtr)[4];

struct Bss5710 {
    u8 pad0[0x68];
    u8 inited;
    u8 pad1[7];
    s32 vals[0x20];
    u8 idx;
};

extern "C" {
extern void* spInstance__Q26System11RaceManager;
s32 lbl_1_data_1EA30[2] = {80, 0};
extern u8 lbl_80384418[];

u32 nextU32__Q24Util6RandomFUl(u32 rng, u32 max);
void CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(void* a, u32 b);
void setupDraw__Q23EGG13OutlineEffectFv(u32 a);
void draw__Q23EGG13OutlineEffectFv(u32 a);
void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(u32 list, u32 node);
void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(u32 list, u32 node);
u32 List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32 list, u32 prev);
u32 createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(u32 mgr, u32 params, u32 random, u32 heap);
void reset__Q26System14MiiRandomParamFv(u32 params);
void MiiRenderMgr_setMiiForModel(u32 self, u32 mii);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXIdentity(Mtx dst);
f32 makeIdentity__Q23EGG9Matrix34fFv(u32 m);
void multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(u32 self, u32 a, u32 out);
}

namespace nw4r {
namespace ut {
struct List {
    void* head;
    void* tail;
    u16 count;
    u16 offset;
};
inline u16 List_GetSize(const List* list) {
    if (list == nullptr) {
        Panic("list.h", 0xcf, "NW4R:Pointer must not be NULL (list)");
    }
    return list->count;
}
}
}

static inline u32 setRandomMii(u32 self, u32 param, bool retry) {
    u32 mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    if (mii != 0) goto success;
    if (!retry) goto fail;
    reset__Q26System14MiiRandomParamFv(param);
    mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    goto success;
fail:
    return 0;
success:
    MiiRenderMgr_setMiiForModel(self, mii);
    return 1;
}

static inline void drawMiiToCapTex(u32 self, u32 capTex) {
    ((_VC_0_C_2_0_void_694*)*(u32*)(self + 0xd8))->call(1);
    ((_VC_0_C_2_0_void_694*)*(u32*)(self + 0xfc))->call(1);
    MiiRenderMgr_updateScreenFromTexture(self, capTex);
    calcAndDrawSecondary__6ScnMgrFv();
    ((_VC_0_C_2_0_void_694*)*(u32*)(self + 0xd8))->call(0);
    ((_VC_0_C_2_0_void_694*)*(u32*)(self + 0xfc))->call(0);
}

// 0x80781694

extern "C" {
extern GXColor lbl_80388B44;
void GXLoadTexObj(void* obj, u32 id);
void setupOrtho1__10GameScreenFl(void* screen, s32 arg);
void CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(void* screen, f32 mtx[3][4], f32 x, f32 y, f32 w, f32 h);
void DrawGX_setMatChannels(u32 a);
void DrawGX_setMatTexGen(u32 a);
void DrawGX_setMatIndirect();
void GXSetNumTevStages(u8 n);
void GXSetTevSwapModeTable(u32 table, u32 r, u32 g, u32 b, u32 a);
void DrawGX_setMatTev(u32 a, u32 b);
void DrawGX_setMatPE(u32 a, u32 b);
void DrawGX_setVtxState(u32 a);
void DrawGX_drawDL_8021C058(u32 dl, f32 mtx[3][4], const GXColor& color);
void DrawGX_beginDrawScreen(u32 a, u32 b, u32 c);
}
struct Color41C : GXColor {
    inline Color41C() {}
    inline Color41C(int _r, int _g, int _b, int _a) { r = _r; g = _g; b = _b; a = _a; }
    inline Color41C(const GXColor& c) { *(u32*)this = *(const u32*)&c; }
    inline Color41C(const Color41C& c) { *(u32*)this = *(const u32*)&c; }
};
static inline f32 fabs_f(f32 x) { return __fabsf(x); }
static inline void DrawGX_DrawScreen(f32 mtx[3][4], Color41C color) {
    DrawGX_drawDL_8021C058(0x11, mtx, color);
}
static inline void DrawGX_DrawScreenTexture(f32 mtx[3][4], Color41C color) {
    DrawGX_drawDL_8021C058(0x10, mtx, color);
}
enum ScreenVtxType { VT_TEX = 10, VT_TEX_LU = 11, VT_SCR = 12, VT_SCR_LU = 13 };
static const ScreenVtxType SCREEN_VTX[2][2] = {{VT_TEX, VT_SCR}, {VT_TEX_LU, VT_SCR_LU}};

// vtxTypes: the row of SCREEN_VTX for the wanted screen origin
static inline void DrawGX_BeginDrawScreenCustom(bool texture, const ScreenVtxType* vtxTypes) {
    DrawGX_setMatChannels(1);
    DrawGX_setMatTexGen(texture ? 1 : 0);
    DrawGX_setMatIndirect();
    GXSetNumTevStages(1);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    DrawGX_setMatTev(0, texture ? 1 : 0);
    DrawGX_setMatPE(0, 9);
    DrawGX_setVtxState(vtxTypes[texture ? 0 : 1]);
}

struct CadMgrI {
    u8 pad0[0x18];
    CapTexV* capTex0[16];
    void* texObj0[16];
    CapTexV* capTex1[4];
    void* texObj1[4];
    u8 padB8[0x20];
    u32 driverModel;
    u8 padDC[0x20];
    u32 headsModel;
    u32 unk100;
    ViewHolder* holder;
    u8 pad108[0x10];
    u8 flag118;
    u8 pad119[0x3f];
    f32 scale158;
    u8 pad15C[0x8];
    u8 outlineEffect[0x3c];
};

static inline void drawCapI(CadMgrI* m, CapTexV* ct) {
    ((_VC_0_C_2_0_void_694*)m->driverModel)->call(1);
    ((_VC_0_C_2_0_void_694*)m->headsModel)->call(1);
    MiiRenderMgr_updateScreenFromTexture((u32)m, (u32)ct);
    calcAndDrawSecondary__6ScnMgrFv();
    ((_VC_0_C_2_0_void_694*)m->driverModel)->call(0);
    ((_VC_0_C_2_0_void_694*)m->headsModel)->call(0);
}

static inline void flushCopyPtrI(CapTexV* const* capArr, void* const* objArr, s32 idx) {
    CapTexV* ct = capArr[idx];
    u32 sz = GXGetTexBufferSize(ct->w, ct->h, ct->fmt, 0, 1);
    DCFlushRange((void*)capArr[idx]->dataPtr, sz);
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt((void*)capArr[idx], 0, 0, 1, -1);
    GXDrawDone();
    capArr[idx]->call((u32)objArr[idx]);
}

static inline void capture0_I(CadMgrI* self, s32 idx) {
    CapTexV** arr0 = &self->capTex0[idx];
    drawCapI(self, *arr0);
    CapTexV* ct = *arr0;
    u32 sz = GXGetTexBufferSize(ct->w, ct->h, ct->fmt, 0, 1);
    DCFlushRange((void*)(*arr0)->dataPtr, sz);
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt((void*)*arr0, 0, 0, 1, -1);
    GXDrawDone();
    (*arr0)->call((u32)self->texObj0[idx]);
}

static inline void copyEyI(u32 lookAt) {
    const u8* ey = RKSystem_ey;
    *(f32*)(lookAt + 0x7c) = *(const f32*)ey;
    *(f32*)(lookAt + 0x80) = *(const f32*)(ey + 4);
    *(f32*)(lookAt + 0x84) = *(const f32*)(ey + 8);
}

static inline void setupCam0_I(CadMgrI* self) {
    u32 c = (u32)self->holder->view;
    u32 lookAt = *(u32*)(c + 0x6c);
    *(f32*)(lookAt + 0x64) = 0.0f;
    *(f32*)(lookAt + 0x68) = 135.0f;
    *(f32*)(lookAt + 0x6c) = 99.0f;
    *(f32*)(lookAt + 0x70) = 0.0f;
    *(f32*)(lookAt + 0x74) = 135.0f;
    *(f32*)(lookAt + 0x78) = 0.0f;
    copyEyI(lookAt);
    ((_VC_0_14_void*)lookAt)->call();
    *(f32*)((u8*)self + 0x158) = 0.6f;
    *(EGG::Vector3f*)(c + 0x28) = scaleOne(*(f32*)((u8*)self + 0x158));
    *(u8*)((u8*)self + 0x118) = 1;
}

static inline void setupCam1_I(CadMgrI* self) {
    u32 c = (u32)self->holder->view;
    u32 lookAt = *(u32*)(c + 0x6c);
    *(f32*)(lookAt + 0x64) = -2.0f;
    *(f32*)(lookAt + 0x68) = 146.0f;
    *(f32*)(lookAt + 0x6c) = 75.0f;
    *(f32*)(lookAt + 0x70) = -2.0f;
    *(f32*)(lookAt + 0x74) = 137.0f;
    *(f32*)(lookAt + 0x78) = 0.0f;
    copyEyI(lookAt);
    ((_VC_0_14_void*)lookAt)->call();
    *(f32*)((u8*)self + 0x158) = 0.12f;
    *(EGG::Vector3f*)(c + 0x28) = scaleOne(*(f32*)((u8*)self + 0x158));
    *(u8*)((u8*)self + 0x118) = 1;
}

static inline u32 srI(u32 self, u32 param, u32 retry) {
    u32 mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    if (mii != 0) goto success;
    if (retry == 0) goto fail;
    reset__Q26System14MiiRandomParamFv(param);
    mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    goto success;
fail:
    return 0;
success:
    MiiRenderMgr_setMiiForModel(self, mii);
    return 1;
}

struct ViewRef {
    const View* view;
};

extern "C" u32 MiiRenderMgr_createAndDraw(CadMgrI* self, MiiRenderParams params, const u32* miis, u32* miiIdxPtr) {
    ViewRef cam;
    cam.view = self->holder->view;
    bool hasAny = false;
    s32 idx;
    s32 y;
    s32 x;
    for (y = 0; y < params.unk10; y++) {
        for (x = 0; x < params.unk14; x++) {
            if (miis == 0) {
                bool retry = params.unk08 == 1 && hasAny;
                u32 randomParam = params.unk04;
                if (!srI((u32)self, randomParam, retry)) {
                    return 0;
                }
            } else {
                MiiRenderMgr_setMiiForModel((u32)self, miis[*miiIdxPtr]);
                (*miiIdxPtr)++;
            }

            idx = y * params.unk14 + x;
            s32 type = params.unk08;
            if (type == 0) {
                setupCam0_I(self);
            } else if (type == 1) {
                setupCam1_I(self);
            } else if (type == 2) {
                fn_1_2709D4((u8*)self);
            }

            s32 type2 = params.unk08;
            if (type2 == 0) {
                capture0_I(self, idx);
            } else if ((u32)(type2 - 1) <= 1) {
                drawCapI(self, self->capTex1[idx]);
                if (params.unk1C != 0) {
                    CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen(lbl_80384418, (u32)cam.view);
                    setupDraw__Q23EGG13OutlineEffectFv((u32)self->outlineEffect);
                    draw__Q23EGG13OutlineEffectFv((u32)self->outlineEffect);
                }
                flushCopyPtrI(self->capTex1, self->texObj1, idx);
            }
            hasAny = true;
        }
    }
    return 1;
}

// 0x80781f6c

static inline void resetView41C(MiiMgr* mgr, View* view) {
    setCamera(view->camera, (const Vec3*)&sCamPos, (const Vec3*)&sCamAt, (const Vec3*)&sCamUp);
    setFov(view, 100.0f);
    view->scale = mgr->scale;
    mgr->pos = RKSystem_ex;
    mgr->f114 = 0.0f;
    mgr->b118 = 1;
}

static inline void loadMiiTexture(u8* self, s32 mode, s32 idx) {
    if (mode == 0) {
        GXLoadTexObj(*(void**)(self + idx * 4 + 0x58), 0);
    } else if ((u32)(mode - 1) <= 1) {
        GXLoadTexObj(*(void**)(self + idx * 4 + 0xA8), 0);
    }
}

static inline void clearScreen(View* view) {
    u32 clearColor = 0;
    FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(view, 7, &clearColor, 0);
}

// Draws the captured Miis as a grid of tiles and copies the result to tex
static inline void drawMiiTiles(u8* self, CapTexV* tex, s32 mode, s32 rows, s32 cols) {
    s32 x;
    s32 y;
    View* view = ((MiiMgr*)self)->holder->view;
    const ScreenVtxType* vtxTypes;
    s32 rowBase;

    resetView41C((MiiMgr*)self, view);
    MiiRenderMgr_updateScreenFromTexture((u32)self, (u32)tex);

    GXColor white = lbl_80388B44;
    vtxTypes = SCREEN_VTX[0];
    rowBase = 0;
    for (y = 0; y < rows; y++) {
        x = 0;
        if (cols > 0) {
            for (; x < cols; x++) {
                s32 idx = x + rowBase;
                loadMiiTexture(self, mode, idx);
                setupOrtho1__10GameScreenFl(view, 0);

                f32 mtx[3][4] __attribute__((aligned(8)));
                u16 tileW = *(u16*)(self + 0x160);
                f32 left = (f32)(s32)(tileW * x - tex->w);
                f32 top = (f32)(s32)(tex->h - tileW * y);
                f32 height = (f32)*(u16*)(self + 0x160);
                f32 width = (height * (f32)*(u16*)(self + 0x160)) / (f32)*(u16*)(self + 0x162);
                f32 rect[4] __attribute__((aligned(8)));
                rect[2] = left;
                rect[1] = top - height;
                rect[3] = top;
                rect[0] = left + width;
                CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(view, mtx, rect[2], rect[3], fabs_f(rect[0] - rect[2]), fabs_f(rect[1] - rect[3]));

                DrawGX_BeginDrawScreenCustom(true, vtxTypes);
                DrawGX_DrawScreenTexture(mtx, white);
            }
        }
        rowBase += cols;
    }

    u32 sz = GXGetTexBufferSize(tex->w, tex->h, tex->fmt, 0, 1);
    DCFlushRange((void*)tex->dataPtr, sz);
    copyFromScreen__Q23EGG10CapTextureFUsUsb9_GXTexFmt(tex, 0, 0, 0, -1);
    GXDrawDone();
    clearScreen(view);
}

// 0x80781814
extern "C" void fn_1_271814(u8* self, CapTexV* tex, s32 mode, s32 rows, s32 cols) {
    drawMiiTiles(self, tex, mode, rows, cols);
}

extern "C" u32 fn_1_271BB8(u32 self, u32 param, u32 retry) {
    u32 mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    if (mii != 0) goto success;
    if (retry == 0) goto fail;
    reset__Q26System14MiiRandomParamFv(param);
    mii = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
        *(u32*)&spInstance__Q26System10MiiManager, param, 0, 0);
    goto success;
fail:
    return 0;
success:
    MiiRenderMgr_setMiiForModel(self, mii);
    return 1;
}

struct MiiExpression {
    u32 value;
};

static inline u8* getBss5710() { return (u8*)&lbl_1_bss_5710; }

// 0x80782014
extern "C" void MiiRenderMgr_setMiiForModel(u32 self, u32 mii) {
    MiiExpression expr;
    if (sRandInited == 0) {
        u32* p = sRandVals;
        for (s32 i = 0; i < 0x20; i++, p++) {
            u32 rm = *(u32*)&spInstance__Q26System11RaceManager;
            *p = nextU32__Q24Util6RandomFUl(*(u32*)(rm + 8), 0x64);
        }
        sRandInited = 1;
    }
    s32 val = (s32)sRandVals[lbl_1_bss_5800++];
    if (lbl_1_bss_5800 == 0x20) {
        lbl_1_bss_5800 = 0;
    }
    expr.value = 2;
    if (val < lbl_1_data_1EA30[0]) {
        expr.value = 0;
    }
    MiiHeadsModel_updateParams(*(u32*)(self + 0xfc), *(u32*)(self + 0x100), *(u32*)(self + 0xd8), 0, mii);
    MiiDriverModel_updateParams(*(u32*)(self + 0xd8), *(u32*)(self + 0xfc));
    MiiHeadsModel_setExpression(*(u32*)(self + 0xfc), expr.value);
}

// 0x807822b8 (0xA4B)

// 0x80782100
extern "C" void MiiRenderMgr_updateScreenFromTexture(u32 self, u32 tex_u) {
    View* view = *(View**)(*(u8**)(self + 0x104) + 0x10);
    CapTexV* tex = (CapTexV*)tex_u;
    view->setSize((f32)*(u16*)(sTVModeInfo__Q23EGG6Screen + sTVMode__Q23EGG6Screen * 0xC), 527.0f);
    u32 clearColor = 0;
    FillBufferGX__Q23EGG6ScreenCFUlQ34nw4r2ut5ColorUl(view, 7, &clearColor, 0);

    if (!(view->flags & 8)) {
        view->flags |= 1;
    }
    view->flags |= 8;

    if (view->canvasMode != 0) {
        view->flags |= 1;
        view->canvasMode = 0;
    }

    if (*(u8*)(self + 0x118) != 0) {
        view->projType = 0;
    } else {
        view->projType = 1;
    }

    view->nearZ = 1.0f;
    view->farZ = 10000.0f;
    view->setSize((u16)(2.0f * (f32)tex->w), (u16)(2.0f * (f32)tex->h));
    *(u8*)(tex_u + 0x14) = (*(u8*)(tex_u + 0x14) | 0x10) & 0xF0;
}

extern "C" void fn_1_271F04(u32 self, u32 arg1) {
    u32 sv0, sv1;
    sv0 = arg1;
    arg1 = 1;
    sv1 = self;
    self = *(u32*)((u8*)self + 0xD8);
    ((_VC_0_C_2_0_void_694*)self)->call(arg1);
    self = *(u32*)((u8*)sv1 + 0xFC);
    arg1 = 1;
    ((_VC_0_C_2_0_void_694*)self)->call(arg1);
    self = sv1;
    arg1 = sv0;
    MiiRenderMgr_updateScreenFromTexture(self, arg1);
    calcAndDrawSecondary__6ScnMgrFv();
    self = *(u32*)((u8*)sv1 + 0xD8);
    arg1 = 0;
    ((_VC_0_C_2_0_void_694*)self)->call(arg1);
    self = *(u32*)((u8*)sv1 + 0xFC);
    arg1 = 0;
    ((_VC_0_C_2_0_void_694*)self)->call(arg1);
    return;
}

// 0x8078235c (0x88B) | MiiRenderMgr::RequestAddMii
extern "C" void MiiRenderMgr_requestAddMii(u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    u8 stack[0x28];
    u32 v0, v1;
    v1 = *(u32*)((u8*)self + 0x11C);
    *(u32*)(stack + 8) = (u32)arg3;
    *(u32*)(stack + 0xC) = (u32)arg5;
    *(u32*)(stack + 0x18) = (u32)arg4;
    *(u32*)(stack + 0x10) = (u32)arg6;
    *(u8*)(stack + 0x14) = (u8)arg7;
    if ((s32)v1 == 0) {
        v1 = 0;
    } else {
        v0 = *(u32*)(u8*)v1;
        *(u32*)((u8*)self + 0x11C) = (u32)v0;
    }
    *(u32*)(u8*)v1 = (u32)arg1;
    arg1 = v1;
    v0 = *(u32*)(stack + 8);
    self = self + 0x124;
    *(u32*)((u8*)v1 + 4) = (u32)arg2;
    arg2 = *(u32*)(stack + 0xC);
    *(u32*)((u8*)v1 + 8) = (u32)v0;
    v0 = *(u32*)(stack + 0x10);
    *(u32*)((u8*)v1 + 0xC) = (u32)arg2;
    arg2 = *(u8*)(stack + 0x14);
    *(u32*)((u8*)v1 + 0x10) = (u32)v0;
    v0 = *(u32*)(stack + 0x18);
    *(u8*)((u8*)v1 + 0x14) = (u8)arg2;
    *(u32*)((u8*)v1 + 0x18) = (u32)v0;
    List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(self, arg1);
    return;
}

// 0x807823e4
extern "C" void MiiRenderMgr_processTopAddRequest(u32 self) {
    if ((s32)nw4r::ut::List_GetSize((nw4r::ut::List*)(self + 0x124)) > 0) {
        u32 req = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x124, 0);
        MiiRenderMgr_addMii((u8*)self, *(u32*)(req + 0), *(u32*)(req + 4), *(u32*)(req + 8),
                    *(u32*)(req + 0xc), *(u32*)(req + 0x10), *(u8*)(req + 0x14));
        **(u8**)(req + 0x18) = 1;
        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(self + 0x124, req);
        *(u32*)(req + 0) = *(u32*)(self + 0x11c);
        *(u32*)(self + 0x11c) = req;
    }
}

static inline u32 findReq(u32 self, u32 mii) {
    u32 prev = 0;
    u32 req;
    while ((req = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x124, prev)), prev = req, req != 0) {
        if (*(u32*)(req + 4) == mii) {
            return req;
        }
    }
    return 0;
}

// 0x80782498
extern "C" void MiiRenderMgr_deleteMii(u32 self, u32 mii) {
    u32 req = findReq(self, mii);
    if (req != 0) {
        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(self + 0x124, req);
        *(u32*)(req + 0) = *(u32*)(self + 0x11c);
        *(u32*)(self + 0x11c) = req;
    }
}

// 0x80782528
extern "C" void MiiRenderMgr_processAllAddRequests(u32 self) {
    while ((s32)nw4r::ut::List_GetSize((nw4r::ut::List*)(self + 0x124)) > 0) {
        u32 req = List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(self + 0x124, 0);
        MiiRenderMgr_addMii((u8*)self, *(u32*)(req + 0), *(u32*)(req + 4), *(u32*)(req + 8),
                    *(u32*)(req + 0xc), *(u32*)(req + 0x10), 0);
        **(u8**)(req + 0x18) = 1;
        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(self + 0x124, req);
        *(u32*)(req + 0) = *(u32*)(self + 0x11c);
        *(u32*)(self + 0x11c) = req;
    }
}

// 0x807825dc (0x8CB)
extern "C" void fn_1_272228(u32 self) {
    u32 sv0;
    u32 v0, v1, v2, v3, v4;
    sv0 = self;
    v0 = *(u8*)((u8*)self + 0x14D);
    if ((s32)v0 != 0) {
        v0 = *(u8*)((u8*)self + 0x14C);
        if ((s32)v0 != 0) {
            self = *(u32*)((u8*)self + 0xFC);
            v3 = 0;
            v1 = *(u32*)((u8*)sv0 + 0x100);
            v2 = *(u32*)((u8*)sv0 + 0xD8);
            v4 = *(u32*)((u8*)sv0 + 0x150);
            MiiHeadsModel_updateParams(self, v1, v2, v3, v4);
            v0 = 0;
            *(u8*)((u8*)sv0 + 0x14C) = (u8)v0;
        } else {
            self = *(u32*)((u8*)self + 0xFC);
            v3 = 0;
            v1 = *(u32*)((u8*)sv0 + 0x100);
            v2 = *(u32*)((u8*)sv0 + 0xD8);
            v4 = *(u32*)((u8*)sv0 + 0x154);
            MiiHeadsModel_updateParams(self, v1, v2, v3, v4);
            v0 = 1;
            *(u8*)((u8*)sv0 + 0x14C) = (u8)v0;
        }
        v0 = 0;
        *(u8*)((u8*)sv0 + 0x14D) = (u8)v0;
    }
    return;
}

// 0x80782804 (0xACB) | MiiRenderMgr::CalcWorldCB::ExecCallbackB

static inline void DrawGX_DrawScreenTextureGX(f32 mtx[3][4], GXColor color) {
    DrawGX_drawDL_8021C058(0x10, mtx, color);
}

// 0x80782668
extern "C" void fn_1_2722B4(u8* self, void* view) {
    s32* d = (s32*)&lbl_1_data_1EA10;
    GXLoadTexObj(self + 0xB8, 0);
    setupOrtho1__10GameScreenFl(view, 0);
    s32 w = d[2];
    s32 h = d[3];
    f32 mtx[3][4] __attribute__((aligned(8)));
    f32 rect[4] __attribute__((aligned(8)));
    f32 x = (f32)(-w / 2);
    f32 y = (f32)(h / 2);
    f32 sh = (f32)h;
    f32 sx = (sh * (f32)w) / (f32)h;
    rect[2] = x;
    rect[1] = y - sh;
    rect[3] = y;
    rect[0] = x + sx;
    CalcMatrixForDrawQuad__Q23EGG6ScreenCFPQ34nw4r4math5MTX34ffff(view, mtx, rect[2], rect[3], fabs_f(rect[0] - rect[2]), fabs_f(rect[1] - rect[3]));

    DrawGX_beginDrawScreen(0, 0, 0);
    Color41C c1;
    c1.r = d[4]; c1.g = d[5]; c1.b = d[6]; c1.a = d[7];
    DrawGX_DrawScreen(mtx, c1);

    DrawGX_beginDrawScreen(0, 1, 0);
    DrawGX_DrawScreenTextureGX(mtx, lbl_80388B44);
}

static inline f32 toRadians(f32 degrees) {
    f32 r = degrees;
    r *= 0.017453292f;
    return r;
}

extern "C" __declspec(noinline) void CalcWorldCB_execCallbackB(u32 self, u32 manip) {
    Mtx mat __attribute__((aligned(8)));
    Mtx rotation __attribute__((aligned(8)));
    Mtx result __attribute__((aligned(8)));
    if ((u32)mat != 0) {
        PSMTXCopy(*(MtxPtr*)manip, mat);
    }
    f32 angle = *(f32*)(self + 0x10);
    makeIdentity__Q23EGG9Matrix34fFv((u32)rotation);
    setAxisRotation__Q23EGG9Matrix34fFRCQ23EGG8Vector3ff(
        (void*)rotation, (const Vec3_41C*)RKSystem_ey, toRadians(angle));
    multiplyTo__Q23EGG9Matrix34fCFRCQ23EGG9Matrix34fRQ23EGG9Matrix34f(
        (u32)mat, (u32)rotation, (u32)result);
    if ((u32)result != 0) {
        PSMTXCopy(result, *(MtxPtr*)manip);
    } else {
        PSMTXIdentity(*(MtxPtr*)manip);
    }
}

// ===== MERGED FROM Driver807828B0.cpp =====

extern "C" {
extern u32 lbl_1_data_1EB28[];
void __register_global_object(u32 self, u32 dtor, u32 obj);
void __dt__Q23EGG8Vector3fFv(void* self);
}

// 0x807828b0 (0x40B) | MiiRenderMgr::CalcWorldCB::__dt
extern "C" __declspec(noinline) u32 CalcWorldCB_destroy_807828B0(u32 self, s32 flag) {
    if (self != 0 && flag > 0) {
        ::operator delete((void*)self);
    }
    return self;
}

// 0x807828f0 (__sinit auto-generated by EGG::Vector3f globals)

// Virtual tables of MiiRenderMgr::CalcWorldCB and MiiRenderMgr
extern "C" {
void CalcWorldCB_destroy_807829D0();
void ExecCallbackA__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld();
void CalcWorldCB_execCallbackB_thunk();
void ExecCallbackC__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r4math5MTX34Q34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld();
void MiiRenderMgr_disposer__dt();

void* lbl_1_data_1EA38[] = {
    0,
    0,
    0,
    0,
    (void*)CalcWorldCB_destroy_807829D0,
    (void*)ExecCallbackA__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r3g3d12ChrAnmResultQ34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld,
    (void*)CalcWorldCB_execCallbackB_thunk,
    (void*)ExecCallbackC__Q34nw4r3g3d18ICalcWorldCallbackFPQ34nw4r4math5MTX34Q34nw4r3g3d6ResMdlPQ34nw4r3g3d16FuncObjCalcWorld,
    (void*)CalcWorldCB_execCallbackB,
    (void*)CalcWorldCB_destroy_807828B0,
};

void* lbl_1_data_1EA60[] = {
    0,
    0,
    (void*)MiiRenderMgr_disposer__dt,
};
}
