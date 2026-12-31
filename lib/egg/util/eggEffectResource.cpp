// EGG's effect resource: one breff/breft pair registered with nw4r::ef and
// linked into a global list.
#include <egg/core/eggDisposer.hpp>
#include <nw4r/ut/utList.hpp>

namespace nw4r {
namespace ef {

class EffectProject;
class TextureProject;

class Resource {
public:
    static Resource* GetInstance();
    EffectProject* Add(u8* data);
    TextureProject* AddTexture(u8* data);
    void RemoveEffectProject(EffectProject* project);
    void RemoveTextureProject(TextureProject* project);
    void RelocateCommand();
};

} // namespace ef
} // namespace nw4r

struct EffectResourceData {
    virtual void destroy(int flag);
    virtual void setResource(u8* effect, u8* texture);
    virtual void resetResource();

    u8 mDisposer[0xC];
    nw4r::ef::EffectProject* mEffectProject;
    nw4r::ef::TextureProject* mTextureProject;

    void setVTable(const void* vtable) {
        *reinterpret_cast<const void**>(this) = vtable;
    }

    bool isSet() const {
        return mEffectProject != NULL && mTextureProject != NULL;
    }
};

#pragma explicit_zero_data on
extern "C" {
EffectResourceData* EffectResource_destroy(EffectResourceData* self, int flag);
void EffectResource_setResource(EffectResourceData* self, u8* effect, u8* texture);
void EffectResource_resetResource(EffectResourceData* self);
void* lbl_802A2F70[6] = {
    0,
    0,
    (void*)EffectResource_destroy,
    (void*)EffectResource_setResource,
    (void*)EffectResource_resetResource,
    0,
};
nw4r::ut::List lbl_803841A0;
void __ct__Q23EGG8DisposerFv(void*);
void __dt__Q23EGG8DisposerFv(void*, int);
}
#pragma explicit_zero_data reset

extern "C" EffectResourceData* EffectResource_construct(EffectResourceData* self, u8* effect, u8* texture) {
    __ct__Q23EGG8DisposerFv(self);
    self->mEffectProject = NULL;
    self->setVTable(lbl_802A2F70);
    self->mTextureProject = NULL;
    if (effect != NULL && texture != NULL) {
        self->setResource(effect, texture);
    }
    nw4r::ut::List_Append(&lbl_803841A0, self);
    return self;
}

extern "C" EffectResourceData* EffectResource_destroy(EffectResourceData* self, int flag) {
    if (self != NULL) {
        self->setVTable(lbl_802A2F70);
        if (self->isSet()) {
            self->resetResource();
        }
        nw4r::ut::List_Remove(&lbl_803841A0, self);
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

extern "C" void EffectResource_setResource(EffectResourceData* self, u8* effect, u8* texture) {
    if (self->mEffectProject == NULL && self->mTextureProject == NULL) {
        nw4r::ef::Resource* resource = nw4r::ef::Resource::GetInstance();
        self->mEffectProject = resource->Add(effect);
        self->mTextureProject = resource->AddTexture(texture);
        resource->RelocateCommand();
    }
}

extern "C" void EffectResource_resetResource(EffectResourceData* self) {
    bool removed = false;
    nw4r::ef::Resource* resource = nw4r::ef::Resource::GetInstance();
    if (self->mEffectProject != NULL) {
        resource->RemoveEffectProject(self->mEffectProject);
        self->mEffectProject = NULL;
        removed = true;
    }
    if (self->mTextureProject != NULL) {
        resource->RemoveTextureProject(self->mTextureProject);
        self->mTextureProject = NULL;
        removed = true;
    }
    if (removed) {
        resource->RelocateCommand();
    }
}

extern "C" void EffectResource_initialize() {
    nw4r::ut::List_Init(&lbl_803841A0, 0x18);
}
