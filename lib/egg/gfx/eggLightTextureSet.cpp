// EGG::LightTextureManager texture setup & lookup helpers.
#include <rk_types.h>
#include <string.h>

struct _GXTexObj {
    u32 dummy[8];
};
typedef enum _GXTexCoordID { _GX_TEXCOORD0 = 0 } _GXTexCoordID;
typedef enum _GXTexGenType { _GX_TG_MTX3x4 = 0 } _GXTexGenType;
typedef enum _GXTexGenSrc { _GX_TG_NRM = 1 } _GXTexGenSrc;

namespace nw4r {
namespace g3d {

class ResTexSrt {
public:
    void* mpData;
    inline ResTexSrt(void* p) : mpData(p) {}
    bool SetMapMode(u32 id, u32 mode, int camRef, int lightRef);
};

class ResMatTexCoordGen {
public:
    void* mpData;
    inline ResMatTexCoordGen(void* p) : mpData(p) {}
    bool GXGetTexCoordGen2(_GXTexCoordID coord, _GXTexGenType* pFunc,
                           _GXTexGenSrc* pParam, u8* pNormalize,
                           u32* pPostMtx) const;
    void GXSetTexCoordGen2(_GXTexCoordID coord, _GXTexGenType func,
                           _GXTexGenSrc param, u8 normalize, u32 postMtx);
    void DCStore(bool sync);
};

} // namespace g3d
} // namespace nw4r

namespace EGG {

class LightTextureManager;

struct LightTextureBase {
    u8 pad00[0x10];
};

struct LightTexture : public LightTextureBase {
    virtual ~LightTexture();                // 0x08
    virtual void configure();               // 0x0c
    virtual void getTexObj(_GXTexObj* obj); // 0x10

    u8 pad14[0x50 - 0x14];
    char mName[0x30]; // 0x50..0x80
};

struct TextureReplaceResult {
    u16 materialID;
    u8 pad02;
    u8 texCoordID;
};

struct MatSampleSearchResult {
    u32 unk00;
    const char* name;
};

class ScnMdlEx {
public:
    u16 replaceTexture(const char* name, const _GXTexObj* texObj,
                       bool setFilterAndWrap, u32* resultSet, u16 maxResults,
                       bool replaceAll);
};

class LightTextureManager {
public:
    u16 setTexture(const char* name, ScnMdlEx* pMdl);

    inline u16 createTexture(const char* name);

    void** vtable;                   // 0x00
    u8 mFlags;                       // 0x04
    u8 pad05;                        // 0x05
    u16 mTexNum;                     // 0x06
    LightTexture** mppLightTextures; // 0x08
    void* mpLightManager;            // 0x0c
    u32 mDrawFlags;                  // 0x10
    u16 mLightObjNum;                // 0x14
    u8 pad16[2];                     // 0x16
    void** mppLightObjs;             // 0x18
};

} // namespace EGG

extern "C" {
void* ScnMdlEx_getResMat(EGG::ScnMdlEx* mdl, u16 matIdx);
u16 ScnMdlEx_searchNodeMatSample(EGG::ScnMdlEx* mdl, int type, const char* name,
                                 EGG::MatSampleSearchResult* results,
                                 u32 maxResults);
EGG::LightTexture* __ct__Q23EGG12LightTextureFUsPCcPCQ23EGG19LightTextureManager(void* mem, u16 idx, const char* name,
                                          EGG::LightTextureManager* mgr);
u16 LightMap_initTexConfig(const EGG::LightTextureManager* self, int index,
                           EGG::ScnMdlEx* pMdl);
int LightMap_findTextureByname(const EGG::LightTextureManager* self,
                               const char* name);
}

inline u16 EGG::LightTextureManager::createTexture(const char* name) {
    for (int i = 0; i < mTexNum; i++) {
        if (strcmp(name, mppLightTextures[i]->mName) == 0) {
            return i;
        }
    }
    EGG::LightTexture* tex = static_cast<EGG::LightTexture*>(::operator new(0x80));
    if (tex != 0) {
        tex = __ct__Q23EGG12LightTextureFUsPCcPCQ23EGG19LightTextureManager(tex, mTexNum, name, this);
    }
    mppLightTextures[mTexNum] = tex;
    mppLightTextures[mTexNum]->configure();
    return mTexNum++;
}

extern "C" u16 LightMap_initTexConfig(const EGG::LightTextureManager* self,
                                      int index, EGG::ScnMdlEx* pMdl) {
    _GXTexObj tobj;
    self->mppLightTextures[index]->getTexObj(&tobj);

    EGG::TextureReplaceResult resultSet[255];
    u16 resultNum = pMdl->replaceTexture(
        self->mppLightTextures[index]->mName, &tobj, false,
        reinterpret_cast<u32*>(resultSet), 255, false);

    pMdl->replaceTexture(
        self->mppLightTextures[index]->mName, &tobj, false, 0, 0, true);

    for (int i = 0; i < resultNum; i++) {
        u16 matIdx = resultSet[i].materialID;
        _GXTexCoordID coord = static_cast<_GXTexCoordID>(resultSet[i].texCoordID);

        u8* mat = static_cast<u8*>(ScnMdlEx_getResMat(pMdl, matIdx));
        nw4r::g3d::ResTexSrt srt(mat + 0x1a8);
        srt.SetMapMode(coord, 1, -1, -1);

        u8* mat2 = static_cast<u8*>(ScnMdlEx_getResMat(pMdl, matIdx));
        s32 dlOfs = *reinterpret_cast<s32*>(mat2 + 0x3c);
        u8* dl = dlOfs != 0 ? mat2 + dlOfs : 0;
        nw4r::g3d::ResMatTexCoordGen gen(dl + 0xe0);

        _GXTexGenType func;
        _GXTexGenSrc param;
        u8 normalize;
        u32 postMtx;
        gen.GXGetTexCoordGen2(coord, &func, &param, &normalize, &postMtx);
        gen.GXSetTexCoordGen2(coord, _GX_TG_MTX3x4, _GX_TG_NRM, 1, postMtx);
        gen.DCStore(false);
    }

    return resultNum;
}

u16 EGG::LightTextureManager::setTexture(const char* name, EGG::ScnMdlEx* pMdl) {
    EGG::MatSampleSearchResult results[255];
    u16 count = ScnMdlEx_searchNodeMatSample(pMdl, 2, name, results, 255);
    for (int i = 0; i < count; i++) {
        int idx = LightMap_findTextureByname(this, results[i].name);
        if (idx == -1) {
            idx = createTexture(results[i].name);
        }
        LightMap_initTexConfig(this, static_cast<u16>(idx), pMdl);
    }
    return count;
}

extern "C" int LightMap_findTextureByname(const EGG::LightTextureManager* self,
                                          const char* name) {
    for (int i = 0; i < self->mTexNum; i++) {
        if (strcmp(name, self->mppLightTextures[i]->mName) == 0) {
            return i;
        }
    }
    return -1;
}
