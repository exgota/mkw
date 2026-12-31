#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

extern "C" {

void IBinary_setBinary(void*, const void*);
void fn_8022F3F8(const void*, void*);

struct LightTexture {
    u8 pad00[0x28];
    u8 binary[0x28];
    char name[1];
};

struct LightMap {
    u8 pad00[0x6];
    u16 mTexNum;
    LightTexture** mppLightTextures;
};

struct LightTexBin {
    u32 magic;
    u32 size;
    u8 version;
    u8 pad09[0xB];
    char name[1];
};

struct LightMapBin {
    u32 magic;
    u32 size;
    u8 version;
    u8 pad09[0x7];
    u16 texNum;
    u8 pad12[0xE];
};

static inline bool setBinaryToTexture(LightMap* self, const void* data) {
    const LightTexBin* texBin = (const LightTexBin*)data;
    for (int j = 0; j < self->mTexNum; j++) {
        if (strcmp(texBin->name, self->mppLightTextures[j]->name) == 0) {
            IBinary_setBinary(self->mppLightTextures[j]->binary, texBin);
            return true;
        }
    }
    return false;
}

void LightMap_setBinaryImpl(LightMap* self, const LightMapBin* bin) {
    if (bin->version != 0) {
        return;
    }

    const u8* cur = (const u8*)bin + 0x20;
    for (int i = 0; i < bin->texNum; i++) {
        const LightTexBin* texBin = (const LightTexBin*)cur;
        setBinaryToTexture(self, cur);
        cur += texBin->size;
    }
}

void LightMap_getBinaryImpl(const LightMap* self, LightMapBin* bin) {
    bin->texNum = self->mTexNum;
    u8* cur = (u8*)bin + 0x20;
    for (int i = 0; i < self->mTexNum; i++) {
        fn_8022F3F8(self->mppLightTextures[i]->binary, cur);
        bin->size += ((LightTexBin*)cur)->size;
        cur += ((LightTexBin*)cur)->size;
    }
}

}
