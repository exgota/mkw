#include <rk_types.h>

namespace {
struct LightMapState {
    void** vtable;
    u8 flags;
    u8 pad05;
    u16 textureCount;
    void** textures;
    void* manager;
    u32 field10;
    u16 lightCapacity;
    u8 pad16[2];
    void** lights;
};
}

extern "C" {
extern void* lbl_802A3190[8];

LightMapState* __ct__Q23EGG19LightTextureManagerFPCQ23EGG12LightManager(LightMapState* self, void* manager) {
    self->vtable = lbl_802A3190;
    self->flags = 0x78;
    self->textureCount = 0;
    self->textures = 0;
    self->manager = manager;
    self->field10 = 0;
    self->lightCapacity = 32;
    self->lights = 0;

    self->textures = new void*[32];
    for (int i = 0; i < 32; i++) {
        self->textures[i] = 0;
    }
    self->lights = new void*[self->lightCapacity];
    for (int i = 0; i < self->lightCapacity; i++) {
        self->lights[i] = 0;
    }
    return self;
}
}
