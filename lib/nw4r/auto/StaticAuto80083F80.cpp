#include "common.h"
#include "rvl/ARC.h"
#include "string.h"

extern "C" {
extern char lbl_80273820[];
void ResourceAccessor_construct(void* self);

bool ArcResourceAccessor_attach__FPvPvPCc(void* self, void* archive, const char* root) {
    if (!ARCInitHandle(archive, (ARCHandle*)((u8*)self + 4))) return false;
    *(void**)((u8*)self + 0x20) = archive;
    strncpy((char*)self + 0x30, root, 0x7f);
    *((u8*)self + 0xaf) = 0;
    return true;
}

bool ArcResourceLink_set__FPvPvPCc(void* self, void* file, const char* name) {
    if (!ARCInitHandle(file, (ARCHandle*)((u8*)self + 8))) return false;
    strncpy((char*)self + 0x24, name, 0x7f);
    *((u8*)self + 0xa3) = 0;
    return true;
}

struct LinkListNodeMirror {
    void* mNext;
    void* mPrev;
    void InitZeros() {
        *const_cast<void* volatile*>(&mNext) = 0;
        *const_cast<void* volatile*>(&mPrev) = 0;
    }
};
struct LinkListMirror {
    u32 mSize;
    LinkListNodeMirror mNode;
};
struct MultiArcResourceAccessorMirror {
    void* vptr;
    LinkListMirror arcList;
    LinkListMirror fontList;
};
void* __ct__Q34nw4r3lyt24MultiArcResourceAccessorFv(void* raw) {
    ResourceAccessor_construct(raw);
    MultiArcResourceAccessorMirror* self = (MultiArcResourceAccessorMirror*)raw;
    self->arcList.mNode.InitZeros();
    self->fontList.mNode.InitZeros();
    void* arcSentinel = &self->arcList.mNode;
    void* fontSentinel = &self->fontList.mNode;
    self->vptr = lbl_80273820;
    self->arcList.mSize = 0;
    self->arcList.mNode.mNext = arcSentinel;
    self->arcList.mNode.mPrev = arcSentinel;
    self->fontList.mSize = 0;
    self->fontList.mNode.mNext = fontSentinel;
    self->fontList.mNode.mPrev = fontSentinel;
    return self;
}
}
