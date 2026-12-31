#include "common.h"
#include "nw4r/lyt/lyt_arcResourceAccessor.h"
#include "nw4r/ut/ut_LinkList.h"

extern "C" {
extern char lbl_80273820[];
void Clear__Q44nw4r2ut6detail12LinkListImplFv(void*);
void __dt__Q44nw4r2ut6detail12LinkListImplFv(void*, int);
void* ResourceAccessor_destroy(void*, int);
void* GetResourceSub(ARCHandle*, const char*, u32, const char*, u32*);
}

using nw4r::lyt::MultiArcResourceAccessor;

extern "C" void* __dt__Q34nw4r3lyt24MultiArcResourceAccessorFv(void* raw, int flags) {
    MultiArcResourceAccessor* self = (MultiArcResourceAccessor*)raw;
    if (raw != 0) {
        *(void**)raw = lbl_80273820;
        Clear__Q44nw4r2ut6detail12LinkListImplFv(&self->mArcList);
        if (&self->mFontList != 0) __dt__Q44nw4r2ut6detail12LinkListImplFv(&self->mFontList, 0);
        if (&self->mArcList != 0) __dt__Q44nw4r2ut6detail12LinkListImplFv(&self->mArcList, 0);
        ResourceAccessor_destroy(self, 0);
        if (flags > 0) ::operator delete(self);
    }
    return raw;
}

extern "C" void MultiArcResourceAccessor_attach__FPvPv(MultiArcResourceAccessor* self, nw4r::lyt::ArcResourceLink* link) {
    self->mArcList.PushBack(link);
}

extern "C" void* MultiArcResourceAccessor_GetResource(MultiArcResourceAccessor* self, u32 resType, const char* name, u32* pSize) {
    nw4r::ut::LinkList<nw4r::lyt::ArcResourceLink, 0>* list = &self->mArcList;
    void* pResource;
    nw4r::ut::LinkList<nw4r::lyt::ArcResourceLink, 0>::Iterator it = list->GetBeginIter();
    for (; it != list->GetEndIter(); it++) {
        pResource = GetResourceSub(it->GetArcHandle(), it->GetResRootDir(), resType, name, pSize);
        if (pResource != 0) return pResource;
    }
    return 0;
}

extern "C" void AttachFont__Q34nw4r3lyt24MultiArcResourceAccessorFPQ34nw4r3lyt11FontRefLink(MultiArcResourceAccessor* self, nw4r::lyt::FontRefLink* link) {
    self->mFontList.PushBack(link);
}

extern "C" nw4r::ut::Font* MultiArcResourceAccessor_GetFont(
    nw4r::lyt::MultiArcResourceAccessor* self, const char* name) {
    return nw4r::lyt::detail::FindFont(&self->mFontList, name);
}
