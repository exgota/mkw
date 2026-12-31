#include <rk_types.h>
#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>

typedef int BOOL;

struct DVDFileInfo {
    u8 pad[0x34];
    u32 size;
    u8 pad2[4];
};
struct OSModuleInfo {
    u32 id;
    u32 linkNext;
    u32 linkPrev;
    u32 numSections;
    u32 sectionInfoOffset;
    u32 nameOffset;
    u32 nameSize;
    u32 version;
};
struct OSModuleHeader {
    OSModuleInfo info;
    u32 bssSize;
    u32 relOffset;
    u32 impOffset;
    u32 impSize;
    u8 prologSection;
    u8 epilogSection;
    u8 unresolvedSection;
    u8 bssSection;
    u32 prolog;
    u32 epilog;
    u32 unresolved;
    u32 align;
    u32 bssAlign;
    u32 fixSize;
};
struct OSSectionInfo { u32 offset; u32 size; };

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

struct ModuleLinkerDisposer : EGG::Disposer {
    ModuleLinkerDisposer() {}
#ifdef __MWERKS__
    ~ModuleLinkerDisposer() override;
#endif
};

extern "C" bool OSLink(OSModuleInfo* module, void* bss);

struct ModuleSlot {
    u8 _00[0x14];
    EGG::Heap* heap;
    u8 _18[4];
    OSModuleHeader* raw;
};

struct ModuleLinker {
    ModuleLinkerDisposer mDisposer; // 0x00..0x0F
    virtual ~ModuleLinker();        // vtable at 0x10
    EGG::Heap* heaps[2];            // 0x14
    OSModuleHeader* raw[2];         // 0x1c
    void* unk24;                    // 0x24
    EGG::Heap* unk28;               // 0x28
};
static_assert(sizeof(ModuleLinker) == 0x2c);

extern "C" {
extern void* lbl_80270CB8[];
extern void* lbl_80270CC4[];
extern ModuleLinker* lbl_80385FF8;

extern const u32 lbl_80387000 = 0;
extern const u32 lbl_80387004 = 0;
extern const char lbl_80245A18[17] __attribute__((aligned(4))) = "/rel/StaticR.rel";
extern const char lbl_80245A2C[18] __attribute__((aligned(4))) = "/rel/StaticR.SMAP";
extern const void* const lbl_80245A40[4] __attribute__((aligned(8))) = {
    (const void*)&lbl_80387000, (const void*)&lbl_80387004, (const void*)lbl_80245A18, (const void*)lbl_80245A2C,
};
extern const char lbl_80245A50[0x308] = "bssSize           %d\012\0relOffset         %08xh\012\0impOffset         %08xh\012\0impSize           %08xh\012\0prolog            %08xh\012\0epilog            %08xh\012\0unresolved        %08xh\012\0align             %08xh\012\0bssAlign          %08xh\012\0fixSize           %08xh\012\0\012\0[Rel] Load Module[%d]: size=%dBytes time=%dmsec\012\0[Rel] Load Module[%d] fail(filename=%s)\012\0id                %d\012\0numSections       %d\012\0sectionInfoOffset %08xh\012\0nameOffset        %08xh [%s]\012\0nameSize          %d\012\0version           %d\012\0\012\0offset%d           0x%08x - 0x%08x\012\0\012\0bssSize           %d\012\0relOffset         %08xh\012\0impOffset         %08xh\012\0impSize           %08xh\012\0prolog            %08xh\012\0epilog            %08xh\012\0unresolved        %08xh\012\0align             %08xh\012\0bssAlign          %08xh\012\0fixSize           %08xh\012\0\012\0\0\0\0\0";

void __dt__Q23EGG8DisposerFv(void* self, int flag);
u32 OSGetTick();
void OSReport(const char* msg, ...);
bool DVDOpen(const char* path, DVDFileInfo* info);
s32 DVDReadPrio(DVDFileInfo* info, void* dst, s32 size, s32 offset, s32 prio);
bool DVDClose(DVDFileInfo* info);
bool OSLink(OSModuleInfo* module, void* bss);

extern void fn_8000A06C();
extern void fn_8000A070();
extern void* ModuleLinker_destroy(ModuleLinker*, int);
}

extern "C" {

void* ModuleSlots_destroy(ModuleLinkerDisposer* self, int flag) {
    if (self) {
        *(void***)self = lbl_80270CC4;
        ModuleLinker* inst = lbl_80385FF8;
        if (inst) {
            lbl_80385FF8 = 0;
            delete inst;
        }
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}

ModuleLinker* ModuleLinker_initStaticInstance() {
    if (!lbl_80385FF8) {
        ModuleLinker* p = (ModuleLinker*)operator new(sizeof(ModuleLinker));
        if (p) {
            *((void***)p + 4) = lbl_80270CB8;
            new (&p->mDisposer) ModuleLinkerDisposer();
            *(void***)&p->mDisposer = lbl_80270CC4;
            p->unk28 = 0;
            p->raw[0] = 0;
            p->raw[1] = 0;
            p->unk24 = 0;
        }
        lbl_80385FF8 = p;
    }
    return lbl_80385FF8;
}

void fn_8000A06C() {}
void fn_8000A070() {}

void* ModuleLinker_destroy(ModuleLinker* self, int flag) {
    if (self) {
        *((void***)self + 4) = lbl_80270CB8;
        char* base = reinterpret_cast<char*>(self);
        for (int i = 0; i < 2; i++) {
            ModuleSlot* slot = reinterpret_cast<ModuleSlot*>(base + i * sizeof(void*));
            OSModuleHeader* raw = slot->raw;
            if (raw) {
                slot->heap->free(raw);
            }
        }
        if (self->unk24) {
            self->unk28->free(self->unk24);
        }
        if (self) {
            *(void***)self = lbl_80270CC4;
            ModuleLinker* inst = lbl_80385FF8;
            if (inst) {
                lbl_80385FF8 = 0;
                delete inst;
            }
            __dt__Q23EGG8DisposerFv(self, 0);
        }
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}

void ModuleLinker_dumpModuleInfo(OSModuleInfo* module);

static inline void* loadModuleFile(const char* path, EGG::Heap* heap, u32* outSize, u32& size, void*& buf) {
    DVDFileInfo file;
    buf = 0;
    if (DVDOpen(path, &file)) {
        size = file.size;
        u32 aligned = (size + 0x1f) & ~0x1f;
        buf = heap->alloc(aligned, 0x20);
        u32 got = (u32)DVDReadPrio(&file, buf, aligned, 0, 2);
        DVDClose(&file);
        if (got < size) {
            heap->free(buf);
            buf = 0;
        } else if (outSize) {
            *outSize = got;
        }
    }
    return buf;
}

static inline OSModuleHeader* linkModuleSlot(ModuleLinker* self, EGG::Heap* heap, s32 moduleIdx, OSModuleHeader* loaded) {
    ModuleSlot* slot = reinterpret_cast<ModuleSlot*>(reinterpret_cast<void**>(self) + moduleIdx);
    slot->raw = loaded;
    slot->heap = heap;
    void* bss = heap->alloc(loaded->bssSize, 0x20);
    OSLink(&slot->raw->info, bss);
    return slot->raw;
}

int ModuleLinker_linkModule(ModuleLinker* self, EGG::Heap* heap, s32 moduleIdx) {
    u32 size;
    void* buf;
    OSModuleHeader* m;
    const char* path;
    u32 loadedSize;
    u32 start;
    start = OSGetTick();
    path = ((const char**)lbl_80245A40)[moduleIdx * 2];
    loadedSize = 0;
    void* loaded = loadModuleFile(path, heap, &loadedSize, size, buf);
    if (loaded) {
        m = linkModuleSlot(self, heap, moduleIdx, (OSModuleHeader*)loaded);
        ModuleLinker_dumpModuleInfo(&m->info);
        OSReport(lbl_80245A50 + 0x000, m->bssSize);
        OSReport(lbl_80245A50 + 0x016, m->relOffset);
        OSReport(lbl_80245A50 + 0x02f, m->impOffset);
        OSReport(lbl_80245A50 + 0x048, m->impSize);
        OSReport(lbl_80245A50 + 0x061, m->prolog);
        OSReport(lbl_80245A50 + 0x07a, m->epilog);
        OSReport(lbl_80245A50 + 0x093, m->unresolved);
        if (m->info.version >= 2) {
            OSReport(lbl_80245A50 + 0x0ac, m->align);
            OSReport(lbl_80245A50 + 0x0c5, m->bssAlign);
        }
        if (m->info.version >= 3) {
            OSReport(lbl_80245A50 + 0x0de, m->fixSize);
        }
        OSReport(lbl_80245A50 + 0x0f7);
        u32 elapsed = OSGetTick() - start;
        u32 ms = elapsed / (((*(u32*)0x800000f8) >> 2) / 1000);
        OSReport(lbl_80245A50 + 0x0f9, moduleIdx, loadedSize, ms);
    } else {
        OSReport(lbl_80245A50 + 0x12a, moduleIdx, path);
        return 1;
    }
    return 0;
}

int ModuleLinker_callModule(ModuleLinker* self, s32 moduleIdx) {
    OSModuleHeader* raw = self->raw[moduleIdx];
    if (!raw) {
        return 1;
    }
    ((void(*)(void*))raw->prolog)(raw);
    return 0;
}

void ModuleLinker_dumpModuleInfo(OSModuleInfo* module) {
    OSReport(lbl_80245A50 + 0x153, module->id);
    OSReport(lbl_80245A50 + 0x169, module->numSections);
    OSReport(lbl_80245A50 + 0x17f, module->sectionInfoOffset);
    OSReport(lbl_80245A50 + 0x198, module->nameOffset, module->nameOffset);
    OSReport(lbl_80245A50 + 0x1b6, module->nameSize);
    OSReport(lbl_80245A50 + 0x1cc, module->version);
    OSReport(lbl_80245A50 + 0x1e2);
    OSSectionInfo* sec = (OSSectionInfo*)module->sectionInfoOffset;
    for (u32 i = 0; i < module->numSections; i++) {
        if (sec[i].offset) {
            OSReport(lbl_80245A50 + 0x1e4, i, sec[i].offset, sec[i].offset + sec[i].size);
        }
    }
    OSReport(lbl_80245A50 + 0x208);
}

} // extern "C"
