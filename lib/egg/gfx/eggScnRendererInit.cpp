#pragma legacy_struct_alignment on
#include <rk_types.h>

extern "C" {

void* __ct__Q23EGG9ScnRootExFPQ34nw4r3g3d7ScnRoot(void*, void*);
void* __dt__Q23EGG9ScnRootExFv(void*, s32);
void* __dt__Q23EGG8IScnProcFv(void*, s32);
void createScnProc__Q23EGG8IScnProcFUsP12MEMAllocator(void*, u16, void*);
void setPriorityScnProc__Q23EGG8IScnProcFUsUcb(void*, u16, u8, bool);

void disable__Q23EGG9ScnRootExFv(void*);

//! The draw priorities of one timing.
struct TimingPriority {
    u8 prioMin; // 0x0
    u8 prioMax; // 0x1
    bool opa;   // 0x2
};
void detach__Q23EGG9ScnRootExFv();
void reset__Q23EGG9ScnRootExFv();
void replaceScnRoot__Q23EGG11ScnRendererFPQ34nw4r3g3d7ScnRoot();
void doUpdateFrame__Q23EGG11ScnRendererFv();
void calcBeforeWorld__Q23EGG9ScnRootExFv();
void calcAfterWorld__Q23EGG9ScnRootExFv();
void calcCamera__Q23EGG9ScnRootExFUcPv();
void beginDraw__Q23EGG11ScnRendererFv();
void drawAfterOpa__Q23EGG9ScnRootExFv();
void drawAfterXlu__Q23EGG9ScnRootExFv();
void ScnRenderer_draw_thunk();
void ScnRenderer_destroy();
void scnProcDraw__Q23EGG11ScnRendererFUs();
u16 getNumDrawPath__Q23EGG11ScnRendererCFv(const void*);
void getNumTiming__Q23EGG11ScnRendererCFv();

struct DrawPathHeaderLocal {
    u8 mEnable;
    virtual ~DrawPathHeaderLocal();
};

struct ScnRendererVtblView {
    u8 pad[0xb4];
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual u16 getNumDrawPath() const = 0;
    virtual u16 getNumTiming() const = 0;
};

struct ScnRendererLayout {
    u8 pad[0xb4];
    void* vtbl0;                      // 0xb4
    void* mpDataSet;                  // 0xb8
    u16 mNumScnProc;                  // 0xbc
    u16 pad_be;                       // 0xbe
    void* vtbl1;                      // 0xc0
    DrawPathHeaderLocal** mppPathSet; // 0xc4
    TimingPriority* mpTimingPrioritySet; // 0xc8
    u16 mRendererFlags;               // 0xcc
};

void* __dt__Q23EGG11ScnRendererFv(ScnRendererLayout*, s32);
void ScnRenderer_init(ScnRendererLayout*);

extern void* __vt__Q23EGG11ScnRenderer[22];

void* __ct__Q23EGG11ScnRendererFPQ34nw4r3g3d7ScnRoot(void* self, void* pScnRoot) {
    ScnRendererLayout* s = (ScnRendererLayout*)self;
    __ct__Q23EGG9ScnRootExFPQ34nw4r3g3d7ScnRoot(s, pScnRoot);
    s->mpDataSet = 0;
    s->mNumScnProc = 0;
    s->vtbl0 = (void*)__vt__Q23EGG11ScnRenderer;
    s->vtbl1 = (u8*)__vt__Q23EGG11ScnRenderer + 0x38;
    s->mppPathSet = 0;
    s->mpTimingPrioritySet = 0;
    s->mRendererFlags = 1;
    createScnProc__Q23EGG8IScnProcFUsP12MEMAllocator(&s->mpDataSet, 2, 0);
    setPriorityScnProc__Q23EGG8IScnProcFUsUcb(&s->mpDataSet, 0, 0x65, false);
    setPriorityScnProc__Q23EGG8IScnProcFUsUcb(&s->mpDataSet, 1, 0x84, false);
    return s;
}

void* __dt__Q23EGG11ScnRendererFv(ScnRendererLayout* self, s32 flag) {
    if (self != 0) {
        self->vtbl0 = (void*)__vt__Q23EGG11ScnRenderer;
        self->vtbl1 = (u8*)__vt__Q23EGG11ScnRenderer + 0x38;
        for (int i = 0; i < ((ScnRendererVtblView*)self)->getNumDrawPath(); i++) {
            if (self->mppPathSet[i] != 0) {
                delete self->mppPathSet[i];
                self->mppPathSet[i] = 0;
            }
        }
        ::operator delete[](self->mppPathSet);
        self->mppPathSet = 0;
        ::operator delete[](self->mpTimingPrioritySet);
        self->mpTimingPrioritySet = 0;
        __dt__Q23EGG8IScnProcFv(&self->mpDataSet, 0);
        __dt__Q23EGG9ScnRootExFv(self, 0);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

u16 getNumDrawPath__Q23EGG11ScnRendererCFv(const void*) {
    return 6;
}

void ScnRenderer_init(ScnRendererLayout* self) {
    disable__Q23EGG9ScnRootExFv(self);
    self->mppPathSet = new DrawPathHeaderLocal*[((ScnRendererVtblView*)self)->getNumDrawPath()];
    for (int i = 0; i < ((ScnRendererVtblView*)self)->getNumDrawPath(); i++) {
        self->mppPathSet[i] = 0;
    }
    self->mpTimingPrioritySet = new TimingPriority[((ScnRendererVtblView*)self)->getNumTiming()];
    for (u16 i = 0; i < ((ScnRendererVtblView*)self)->getNumTiming(); i++) {
        TimingPriority priority = {0, 0, true};
        TimingPriority& entry = self->mpTimingPrioritySet[i];
        entry = priority;
        switch (i) {
        case 0:
            entry.prioMin = 0x02;
            entry.prioMax = 0x19;
            break;
        case 1:
            entry.prioMin = 0x1b;
            entry.prioMax = 0x32;
            break;
        case 2:
            entry.prioMin = 0x34;
            entry.prioMax = 0x4b;
            break;
        case 3:
            entry.prioMin = 0x4d;
            entry.prioMax = 0x64;
            break;
        case 6:
            entry.prioMin = 0x33;
            entry.prioMax = 0x4a;
            entry.opa = false;
            break;
        case 4:
            entry.prioMin = 0x01;
            entry.prioMax = 0x18;
            entry.opa = false;
            break;
        case 5:
            entry.prioMin = 0x1a;
            entry.prioMax = 0x31;
            entry.opa = false;
            break;
        case 7:
            entry.prioMin = 0x4c;
            entry.prioMax = 0x63;
            entry.opa = false;
            break;
        case 8:
            entry.prioMin = 0x66;
            entry.prioMax = 0x7d;
            entry.opa = false;
            break;
        case 9:
            entry.prioMin = 0x87;
            entry.prioMax = 0x9e;
            entry.opa = false;
            break;
        }
    }
}

void* __vt__Q23EGG11ScnRenderer[22] = {
    0,
    0,
    (void*)__dt__Q23EGG11ScnRendererFv,
    (void*)ScnRenderer_init,
    (void*)detach__Q23EGG9ScnRootExFv,
    (void*)reset__Q23EGG9ScnRootExFv,
    (void*)replaceScnRoot__Q23EGG11ScnRendererFPQ34nw4r3g3d7ScnRoot,
    (void*)doUpdateFrame__Q23EGG11ScnRendererFv,
    (void*)calcBeforeWorld__Q23EGG9ScnRootExFv,
    (void*)calcAfterWorld__Q23EGG9ScnRootExFv,
    (void*)calcCamera__Q23EGG9ScnRootExFUcPv,
    (void*)beginDraw__Q23EGG11ScnRendererFv,
    (void*)drawAfterOpa__Q23EGG9ScnRootExFv,
    (void*)drawAfterXlu__Q23EGG9ScnRootExFv,
    0,
    0,
    (void*)ScnRenderer_draw_thunk,
    (void*)ScnRenderer_destroy,
    (void*)scnProcDraw__Q23EGG11ScnRendererFUs,
    (void*)getNumDrawPath__Q23EGG11ScnRendererCFv,
    (void*)getNumTiming__Q23EGG11ScnRendererCFv,
    0,
};

} // extern "C"

// Scene priority of each draw path step, used by ScnRenderer::calcBeforeWorld.
extern "C" const u8 lbl_8038901C[4] __attribute__((aligned(4))) = {75, 100, 159, 0};
