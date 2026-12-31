// MiiGroup: the Miis that a page shows, and up to seven pictures of each of them.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <string.h>

#include <egg/core/eggHeap.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/rfl.h>

namespace System {

struct MiiManager;

struct Mii {
    Mii(s32 type) { init(type); }
    virtual ~Mii();
    void init(s32 type);

    s32 mType;               // 0x04
    u8 mIndex;               // 0x08
    s8 mOwner;               // 0x09
    s32 mSource;             // 0x0c
    RFLStoreData mStoreData; // 0x10
    RFLMiddleDB* mDatabase;  // 0x5c
    GXColor mFavoriteColor;  // 0x60
    u32 mFavoriteColorId;    // 0x64
    RFLAdditionalInfo mInfo; // 0x68
    bool mIsLoaded;          // 0xa4
    bool mIsGuest;           // 0xa5
    bool mIsShown;           // 0xa6
    s32 mWeight;             // 0xa8
    u8 unkAC;
    u8 unkAD;
    s8 mReplacementIndex;    // 0xae
    RFLMiddleDB* mReplacementDatabase; // 0xb0
    s32 mReplacementSource;  // 0xb4
}; // 0xb8

} // namespace System

using System::Mii;

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

// Which generated Miis were used already.
struct GeneratedMiis {
    void* vtable;
    u8 pad04[0x30];
}; // 0x34

struct MiiTexture {
    GXTexObj mTexObj;
    bool mIsReady; // 0x20: the picture was drawn
}; // 0x24

// How one of the seven pictures is made.
struct PictureInfo {
    u16 mSize;
    s32 mCamera;     // 0x4
    s32 mExpression; // 0x8
    bool mHasLight;  // 0xc
}; // 0x10

enum { PICTURE_COUNT = 7 };

struct MiiGroup {
    void* vtable;
    Mii** mMiis;                         // 0x04
    MiiTexture* mTextures[PICTURE_COUNT]; // 0x08: null for a picture that the page does not need
    u8* mBuffer;                         // 0x24
    s32 mCount;                          // 0x28
    EGG::Heap* mHeap;                    // 0x2c
    GeneratedMiis mGenerated;            // 0x30
    GeneratedMiis mOtherGenerated;       // 0x64
}; // 0x98

struct Section {
    s32 mId;
    u8 pad004[0x38b];
    bool mIsLoading; // 0x38f
};

struct SectionPad {
    u8 pad00[0x5c];
};

struct SectionMgr {
    Section* mSection;
    u8 pad04[0x30];
    SectionPad mPad; // 0x34
};

struct GameScene {
    u8 pad000[0xc98];
    EGG::Heap* mHeap; // 0xc98
};

// Draws the pictures of the Miis.
struct MiiRenderer;

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern MiiRenderer* lbl_1_bss_5710;
extern System::MiiManager* spInstance__Q26System10MiiManager;
extern void* __vt__Q22UI8MiiGroup[];
extern void* __vt__Q26System13MiiGroupParam[];

void* memset(void*, int, size_t);
void* memcpy(void*, const void*, size_t);
void DCFlushRange(void*, u32);
void* GXGetTexObjData(const GXTexObj*);
void GXInvalidateTexAll();
GameScene* getGameScene();
u32 calcHeapSize__Q23EGG8UnitHeapFUlUll(u32 size, u32 count, s32 align);
EGG::Heap* create__Q23EGG8UnitHeapFUlUlPQ23EGG4HeaplUs(u32 size, u32 unitSize, EGG::Heap* parent, s32 align, u16 flags);
s32 getSceneId__Q22UI7SectionFQ22UI9SectionId(s32 section);
bool hasAController__Q22UI10SectionPadCFUl(const SectionPad*, u32 player);   // SectionPad::hasAController
s32 getCurrentID__Q22UI10SectionPadCFUl(const SectionPad*, u32 player);  // SectionPad::getControllerId
void init__Q26System13MiiGroupParamFUsUsUsUc(GeneratedMiis*, u32, u32, u32, u32); // MiiGroupParam::init
void reset__Q26System13MiiGroupParamFv(GeneratedMiis*);                     // MiiGroupParam::reset
void MiiRenderMgr_addMii(MiiRenderer*, MiiTexture*, Mii*, s32 model, s32 expression, s32 camera, bool hasLight);
void MiiRenderMgr_requestAddMii(MiiRenderer*, MiiTexture*, Mii*, s32 model, bool* isReady, s32 expression, s32 camera, bool hasLight);
void MiiRenderMgr_deleteMii(MiiRenderer*, Mii*);

// MiiManager
Mii* createGenerated__Q26System10MiiManagerFPQ26System13MiiGroupParamPQ24Util6RandomPQ23EGG4Heap(System::MiiManager*, GeneratedMiis*, void* random, EGG::Heap*);
Mii* create__Q26System10MiiManagerFPC12RFLStoreDataPQ23EGG4Heap(System::MiiManager*, const RFLStoreData*, EGG::Heap*);
Mii* createOfficial__Q26System10MiiManagerFlPQ23EGG4Heap(System::MiiManager*, u32 index, EGG::Heap*);
Mii* create__Q26System10MiiManagerFPC11RFLCreateIDPQ23EGG4Heap(System::MiiManager*, const RFLCreateID*, EGG::Heap*);
Mii* createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(System::MiiManager*, u32 index, EGG::Heap*);
Mii* createController__Q26System10MiiManagerFlUsPQ23EGG4Heap(System::MiiManager*, s32 channel, u32 index, EGG::Heap*);
Mii* createPlayer__Q26System10MiiManagerFlUsPQ23EGG4Heap(System::MiiManager*, u32 player, u32 index, EGG::Heap*);

static const PictureInfo lbl_1_rodata_6BE8[PICTURE_COUNT] = {
    {0x60, 0, 2, false},
    {0x60, 2, 2, false},
    {0x30, 0, 2, false},
    {0x30, 0, 0, false},
    {0x60, 0, 1, false},
    {0x20, 0, 1, true},
    {0x20, 0, 0, false},
};

__declspec(noinline) void deleteMii__Q22UI8MiiGroupFl(MiiGroup*, s32 index);
__declspec(noinline) void copyMii__Q22UI8MiiGroupFll(MiiGroup*, s32 from, s32 to);
__declspec(noinline) void addMii__Q22UI8MiiGroupFlPQ26System3Mii(MiiGroup*, s32 index, Mii*);
s32 getCharacter__Q22UI8MiiGroupFPCQ26System3Miil(const Mii*, s32 kind);
void* getImage__Q22UI8MiiGroupFlUl(const MiiGroup*, s32 index, u32 picture);
void* getImage__Q22UI8MiiGroupCFlUl(MiiGroup*, s32 index, u32 picture);
u32 getImageSize__Q22UI8MiiGroupFUl(u32 picture);
void renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(MiiGroup*, s32 index, u32 picture, Mii*);

static inline void construct(GeneratedMiis* self) {
    setVtable(self, __vt__Q26System13MiiGroupParam);
    init__Q26System13MiiGroupParamFUsUsUsUc(self, 1, 1, 1, 1);
    reset__Q26System13MiiGroupParamFv(self);
}

static inline void reset(GeneratedMiis* self) {
    init__Q26System13MiiGroupParamFUsUsUsUc(self, 1, 1, 1, 1);
    reset__Q26System13MiiGroupParamFv(self);
}

// MiiGroup::MiiGroup
MiiGroup* __ct__Q22UI8MiiGroupFv(MiiGroup* self) {
    setVtable(self, __vt__Q22UI8MiiGroup);
    self->mMiis = 0;
    self->mBuffer = 0;
    self->mCount = 0;
    self->mHeap = 0;
    construct(&self->mGenerated);
    construct(&self->mOtherGenerated);
    return self;
}

// MiiGroupParam::~MiiGroupParam
GeneratedMiis* __dt__Q26System13MiiGroupParamFv(GeneratedMiis* self, int type) {
    if (self && type > 0) {
        ::operator delete(self);
    }
    return self;
}

// MiiGroup::~MiiGroup
MiiGroup* __dt__Q22UI8MiiGroupFv(MiiGroup* self, int type) {
    if (self) {
        setVtable(self, __vt__Q22UI8MiiGroup);
        for (s32 i = 0; i < self->mCount; i++) {
            delete self->mMiis[i];
        }
        delete[] self->mMiis;
        for (s32 i = 0; i < PICTURE_COUNT; i++) {
            delete self->mTextures[i];
        }
        delete[] self->mBuffer;
        self->mHeap->destroy();
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// MiiGroup::init
void init__Q22UI8MiiGroupFllPQ23EGG4Heap(MiiGroup* self, s32 count, s32 pictures, EGG::Heap* heap) {
    self->mCount = count;
    self->mMiis = new Mii*[count];
    for (s32 i = 0; i < count; i++) {
        self->mMiis[i] = 0;
    }
    u32 size = 0;
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if ((1 << i) == (pictures & (1 << i))) {
            s32 pictureSize = lbl_1_rodata_6BE8[i].mSize * (lbl_1_rodata_6BE8[i].mSize * 2);
            size += pictureSize * count;
        }
    }
    if (size) {
        if (!heap) {
            heap = getGameScene()->mHeap;
        }
        self->mBuffer = new (heap, 0x20) u8[size];
        memset(self->mBuffer, 0, size);
    } else {
        self->mBuffer = 0;
    }
    u32 offset = 0;
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if ((1 << i) == (pictures & (1 << i))) {
            self->mTextures[i] = new MiiTexture[count];
            u32 step = lbl_1_rodata_6BE8[i].mSize * (lbl_1_rodata_6BE8[i].mSize * 2);
            for (s32 j = 0; j < count; j++) {
                GXInitTexObj(&self->mTextures[i][j].mTexObj, self->mBuffer + offset, lbl_1_rodata_6BE8[i].mSize, lbl_1_rodata_6BE8[i].mSize, 5, 0, 0, 0);
                GXInitTexObjLOD(&self->mTextures[i][j].mTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                offset += step;
                self->mTextures[i][j].mIsReady = false;
            }
        } else {
            self->mTextures[i] = 0;
        }
    }
    self->mHeap = create__Q23EGG8UnitHeapFUlUlPQ23EGG4HeaplUs(calcHeapSize__Q23EGG8UnitHeapFUlUll(sizeof(Mii), count, 4), sizeof(Mii), 0, 4, 0);
    self->mHeap->mName = "MiiIconAdmin";
    reset(&self->mGenerated);
    reset(&self->mOtherGenerated);
}

// MiiGroup::reset
void reset__Q22UI8MiiGroupFv(MiiGroup* self) {
    for (s32 i = 0; i < self->mCount; i++) {
        deleteMii__Q22UI8MiiGroupFl(self, i);
    }
}

// MiiGroup::resetGenerated
void resetCreationParams__Q22UI8MiiGroupFv(MiiGroup* self) {
    reset__Q26System13MiiGroupParamFv(&self->mGenerated);
    reset__Q26System13MiiGroupParamFv(&self->mOtherGenerated);
}

// MiiGroup::addMii
void addMii__Q22UI8MiiGroupFlPQ26System3Mii(MiiGroup* self, s32 index, Mii* mii) {
    if (!mii) {
        deleteMii__Q22UI8MiiGroupFl(self, index);
        return;
    }
    if (self->mMiis[index]) {
        delete self->mMiis[index];
    }
    self->mMiis[index] = mii;
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if (self->mTextures[(u32)i]) {
            renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(self, index, i, mii);
        }
    }
    GXInvalidateTexAll();
}

// MiiGroup::loadGeneratedMii
void loadGeneratedMii__Q22UI8MiiGroupFlb(MiiGroup* self, s32 index, bool isFirst) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    Mii* mii;
    if (isFirst) {
        mii = createGenerated__Q26System10MiiManagerFPQ26System13MiiGroupParamPQ24Util6RandomPQ23EGG4Heap(spInstance__Q26System10MiiManager, &self->mGenerated, 0, self->mHeap);
    } else {
        mii = createGenerated__Q26System10MiiManagerFPQ26System13MiiGroupParamPQ24Util6RandomPQ23EGG4Heap(spInstance__Q26System10MiiManager, &self->mOtherGenerated, 0, self->mHeap);
    }
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, mii);
}

// MiiGroup::loadMii
void loadMii__Q22UI8MiiGroupFlPC12RFLStoreData(MiiGroup* self, s32 index, const RFLStoreData* data) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, create__Q26System10MiiManagerFPC12RFLStoreDataPQ23EGG4Heap(spInstance__Q26System10MiiManager, data, self->mHeap));
}

// MiiGroup::loadOfficialMii
void loadOfficialMii__Q22UI8MiiGroupFll(MiiGroup* self, s32 index, u32 officialIndex) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, createOfficial__Q26System10MiiManagerFlPQ23EGG4Heap(spInstance__Q26System10MiiManager, officialIndex, self->mHeap));
}

// MiiGroup::loadStoreMii
void loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(MiiGroup* self, s32 index, const RFLCreateID* id) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, create__Q26System10MiiManagerFPC11RFLCreateIDPQ23EGG4Heap(spInstance__Q26System10MiiManager, id, self->mHeap));
}

// MiiGroup::loadDefaultMii
void loadDefaultMii__Q22UI8MiiGroupFlUs(MiiGroup* self, s32 index, u32 defaultIndex) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, createDefault__Q26System10MiiManagerFUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, defaultIndex, self->mHeap));
}

// MiiGroup::loadControllerMii: a Mii that is saved on the Wii Remote of a player
void loadControllerMii__Q22UI8MiiGroupFlUlUs(MiiGroup* self, s32 index, u32 player, u32 controllerIndex) {
    if (self->mMiis[index]) {
        delete self->mMiis[index];
        self->mMiis[index] = 0;
    }
    if (hasAController__Q22UI10SectionPadCFUl(&sInstance__Q22UI10SectionMgr->mPad, player)) {
        s32 channel;
        switch (getCurrentID__Q22UI10SectionPadCFUl(&sInstance__Q22UI10SectionMgr->mPad, player) & 0xff0) {
        case 0x110:
            channel = 0;
            break;
        case 0x210:
            channel = 1;
            break;
        case 0x310:
            channel = 2;
            break;
        case 0x410:
            channel = 3;
            break;
        default:
            return;
        }
        addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, createController__Q26System10MiiManagerFlUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, channel, controllerIndex, self->mHeap));
    }
}

// MiiGroup::replaceMiiByPlayerMii
void loadPlayerMii__Q22UI8MiiGroupFllUs(MiiGroup* self, s32 index, u32 player, u32 playerIndex) {
    deleteMii__Q22UI8MiiGroupFl(self, index);
    addMii__Q22UI8MiiGroupFlPQ26System3Mii(self, index, createPlayer__Q26System10MiiManagerFlUsPQ23EGG4Heap(spInstance__Q26System10MiiManager, player, playerIndex, self->mHeap));
}

// MiiGroup::getMii
Mii* getMii__Q22UI8MiiGroupFl(MiiGroup* self, s32 index) {
    return self->mMiis[index];
}

static inline bool hasMii(const MiiGroup* self, s32 index) {
    return self->mMiis[index] != 0;
}

// MiiGroup::setShown
void setMiiShown__Q22UI8MiiGroupFlb(MiiGroup* self, s32 index, bool isShown) {
    if (hasMii(self, index)) {
        getMii__Q22UI8MiiGroupFl(self, index)->mIsShown = isShown;
    }
}

// MiiGroup::getMiiTexObj
MiiTexture* getMiiTexObj__Q22UI8MiiGroupCFUlUl(const MiiGroup* self, s32 index, u32 picture) {
    return &self->mTextures[picture][index];
}

// MiiGroup::hasMiiTexObjs
bool hasMiiTexObjs__Q22UI8MiiGroupCFl(const MiiGroup* self, s32 index) {
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if (self->mTextures[(u32)i] && !self->mTextures[(u32)i][index].mIsReady) {
            return false;
        }
    }
    return true;
}

// MiiGroup::deleteMii
void deleteMii__Q22UI8MiiGroupFl(MiiGroup* self, s32 index) {
    if (self->mMiis[index]) {
        if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->mSection->mId) != 2) {
            MiiRenderMgr_deleteMii(lbl_1_bss_5710, self->mMiis[index]);
        }
        for (s32 i = 0; i < PICTURE_COUNT; i++) {
            if (self->mTextures[(u32)i]) {
                void* image = getImage__Q22UI8MiiGroupCFlUl(self, index, i);
                u32 size = getImageSize__Q22UI8MiiGroupFUl(i);
                memset(image, 0, size);
                DCFlushRange(image, size);
                self->mTextures[(u32)i][index].mIsReady = false;
            }
        }
        GXInvalidateTexAll();
        delete self->mMiis[index];
        self->mMiis[index] = 0;
    }
}

// MiiGroup::moveMii
void moveMii__Q22UI8MiiGroupFll(MiiGroup* self, s32 from, s32 to) {
    if (from != to) {
        copyMii__Q22UI8MiiGroupFll(self, from, to);
        deleteMii__Q22UI8MiiGroupFl(self, from);
    }
}

// MiiGroup::copyMii
void copyMii__Q22UI8MiiGroupFll(MiiGroup* self, s32 from, s32 to) {
    if (from == to) {
        return;
    }
    deleteMii__Q22UI8MiiGroupFl(self, to);
    if (!self->mMiis[from]) {
        return;
    }
    Mii* mii = new (self->mHeap, 4) Mii(7);
    *mii = *self->mMiis[from];
    self->mMiis[to] = mii;
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if (self->mTextures[(u32)i]) {
            if (self->mTextures[(u32)i][from].mIsReady) {
                void* source = GXGetTexObjData(&self->mTextures[(u32)i][from].mTexObj);
                void* image = getImage__Q22UI8MiiGroupCFlUl(self, to, i);
                u32 size = getImageSize__Q22UI8MiiGroupFUl(i);
                memcpy(image, (u8*)source + 0x80000000, size);
                DCFlushRange(image, size);
                self->mTextures[(u32)i][to].mIsReady = true;
            } else {
                renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(self, to, i, mii);
            }
        }
    }
    GXInvalidateTexAll();
}

// MiiGroup::copyMiiToOtherGroup, called on the group that gets the Mii
void copyMiiFrom__Q22UI8MiiGroupFRCQ22UI8MiiGroupll(MiiGroup* self, const MiiGroup* other, s32 from, s32 to) {
    if (other == self) {
        copyMii__Q22UI8MiiGroupFll(self, from, to);
        return;
    }
    deleteMii__Q22UI8MiiGroupFl(self, to);
    if (!other->mMiis[from]) {
        return;
    }
    delete self->mMiis[to];
    Mii* mii = new (self->mHeap, 4) Mii(7);
    *mii = *other->mMiis[from];
    self->mMiis[to] = mii;
    for (s32 i = 0; i < PICTURE_COUNT; i++) {
        if (self->mTextures[(u32)i]) {
            if (other->mTextures[(u32)i]) {
                if (other->mTextures[(u32)i][from].mIsReady) {
                    void* source = GXGetTexObjData(&other->mTextures[(u32)i][from].mTexObj);
                    void* image = getImage__Q22UI8MiiGroupCFlUl(self, to, i);
                    u32 size = getImageSize__Q22UI8MiiGroupFUl(i);
                    memcpy(image, (u8*)source + 0x80000000, size);
                    DCFlushRange(image, size);
                    self->mTextures[(u32)i][to].mIsReady = true;
                } else {
                    renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(self, to, i, mii);
                }
            } else {
                renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(self, to, i, mii);
            }
        }
    }
}

// MiiGroup::drawPicture
void renderMii__Q22UI8MiiGroupFlUlPQ26System3Mii(MiiGroup* self, s32 index, u32 picture, Mii* mii) {
    s32 model = getCharacter__Q22UI8MiiGroupFPCQ26System3Miil(mii, 0);
    if (sInstance__Q22UI10SectionMgr->mSection->mIsLoading) {
        MiiRenderMgr_addMii(lbl_1_bss_5710, &self->mTextures[picture][index], mii, model, lbl_1_rodata_6BE8[picture].mExpression,
            lbl_1_rodata_6BE8[picture].mCamera, lbl_1_rodata_6BE8[picture].mHasLight);
        self->mTextures[picture][index].mIsReady = true;
    } else {
        self->mTextures[picture][index].mIsReady = false;
        MiiRenderMgr_requestAddMii(lbl_1_bss_5710, &self->mTextures[picture][index], mii, model, &self->mTextures[picture][index].mIsReady,
            lbl_1_rodata_6BE8[picture].mExpression, lbl_1_rodata_6BE8[picture].mCamera, lbl_1_rodata_6BE8[picture].mHasLight);
    }
}

// MiiGroup::getImage, for a group that is not changed
void* getImage__Q22UI8MiiGroupFlUl(const MiiGroup* self, s32 index, u32 picture) {
    return (u8*)GXGetTexObjData(&self->mTextures[picture][index].mTexObj) + 0x80000000;
}

// MiiGroup::getImage
void* getImage__Q22UI8MiiGroupCFlUl(MiiGroup* self, s32 index, u32 picture) {
    return (u8*)GXGetTexObjData(&self->mTextures[picture][index].mTexObj) + 0x80000000;
}

// MiiGroup::getImageSize
u32 getImageSize__Q22UI8MiiGroupFUl(u32 picture) {
    return lbl_1_rodata_6BE8[picture].mSize * (lbl_1_rodata_6BE8[picture].mSize * 2);
}

// MiiGroup::getModel: the driver model that fits a Mii
s32 getCharacter__Q22UI8MiiGroupFPCQ26System3Miil(const Mii* mii, s32 kind) {
    s32 traits[2]; // the weight and the sex
    s32 sexTrait = 1;
    s32 models[2][3][3] = {
        {{0x18, 0x1a, 0x1c}, {0x1e, 0x20, 0x22}, {0x24, 0x26, 0x28}},
        {{0x19, 0x1b, 0x1d}, {0x1f, 0x21, 0x23}, {0x25, 0x27, 0x29}},
    };
    traits[1] = mii->mInfo.sex;
    traits[0] = mii->mWeight;
    return models[traits[sexTrait]][traits[0]][kind];
}

void emptyMethod__Q22UI8MiiGroupFv() {}
}

extern "C" {


// MiiGroup
void* __vt__Q22UI8MiiGroup[] = {
    0, 0,
    (void*)__dt__Q22UI8MiiGroupFv,
};

// MiiGroupParam
void* __vt__Q26System13MiiGroupParam[] = {
    0, 0,
    (void*)__dt__Q26System13MiiGroupParamFv,
};
}
