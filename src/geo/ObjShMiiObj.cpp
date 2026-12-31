// Shared pool of shuffled Mii faces for course scenery.
// Layouts of MiiRenderParams and SignMiiParams from Pulsar, MIT, Copyright (c) 2023 MelgMKW.

#include "geo/ObjectCollidable.hpp"
#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"

#include <egg/core/eggHeap.hpp>
#include <egg/math/eggVector.hpp>
#include <string.h>

struct GameScene {
  u8 _00[0xc98];
  EGG::Heap* mObjectHeap;
};

struct TextureObject {
  u32 _00[8];
};

struct SignMiiParams;

struct MiiRenderParams {
  MiiRenderParams(TextureObject* texture, SignMiiParams* params, u32 mode, u32 lights, bool flag)
      : mTexture(texture), mParams(params), mMode(mode), mLights(lights), mColumns(4), mRows(4),
        mRotation(0.0f), _1c(flag) {}

  TextureObject* mTexture;
  SignMiiParams* mParams;
  u32 mMode;
  u32 mLights;
  u32 mColumns;
  u32 mRows;
  f32 mRotation;
  bool _1c;
};

class Mii;
class MiiRenderMgr {
public:
  void setMiiSize(u16 width, u16 height);
  void setCamera(const EGG::Vector3f& position, const EGG::Vector3f& target);
  /// Fills the texture with newly picked Miis. False when there are none.
  bool render(MiiRenderParams params, Mii**, u32*);
};

extern MiiRenderMgr* lbl_1_bss_5710;

extern "C" {
GameScene* getGameScene();
void GXInitTexObj(TextureObject* texture, void* image, u16 width, u16 height, int format, int wrapS, int wrapT,
                  u8 mipmap);
void GXInitTexObjLOD(TextureObject* texture, int minFilter, int magFilter, f32 minLod, f32 maxLod, f32 lodBias,
                     u8 biasClamp, u8 edgeLod, int anisotropy);
}

enum { TEXTURE_FORMAT_RGB5A3 = 5 };

inline void initTexture(TextureObject* texture, void* image, int width, int height, bool mipmap) {
  GXInitTexObj(texture, image, width, height, TEXTURE_FORMAT_RGB5A3, 0, 0, mipmap);
  GXInitTexObjLOD(texture, 1, 1, 0.0f, 0.0f, 0.0f, false, false, 0);
}

struct SignMiiParams {
  enum Gender { Male, Female, Any };
  SignMiiParams();
  void** vtable;
  u8 _04[0x5c];
};

extern "C" {
extern void* __vt__Q26System14MiiRandomParam[];
void init__Q26System14MiiRandomParamFUsbbbblb(
    SignMiiParams*, u16, bool, bool, bool, bool, SignMiiParams::Gender, bool);
void reset__Q26System14MiiRandomParamFv(SignMiiParams*);
}

inline SignMiiParams::SignMiiParams() {
  vtable = __vt__Q26System14MiiRandomParam;
  init__Q26System14MiiRandomParamFUsbbbblb(
      this, 100, false, true, false, false, SignMiiParams::Any, false);
  reset__Q26System14MiiRandomParamFv(this);
}

struct SignManagerView {
  u8 _00[0x5c];
  SignMiiParams* mParams;
};

extern "C" SignManagerView* spInstance__13MapObjManager;

static inline SignMiiParams* signParams() {
  SignManagerView* manager = spInstance__13MapObjManager;
  if (!manager->mParams) {
    manager->mParams = new SignMiiParams();
  }
  return manager->mParams;
}


extern "C" {
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const void*, const char*);
extern void* lbl_1_data_1CC30[];

// Objects::MiiObj::__ct
void* __ct__11ObjShMiiObjFRCQ26System13MapdataGeoObj(void* self, const void* gobj) {
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1CC30;
  return self;
}

static SignMiiParams* params;
static u32 unk04;
static Mii** faces;
static u32 faceIndex;
extern void* spInstance__Q26System10MiiManager;
void __dl__FPv(void*);
void set__Q26System14MiiRandomParamFUsbbbblb(
    SignMiiParams*, u16, bool, bool, bool, bool, SignMiiParams::Gender, bool);
Mii* createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
    void*, SignMiiParams*, Util::Random*, EGG::Heap*);

void* ObjMiiObj_destroy(void* self, int release) {

  if (self) {
    if (params) {
      params = nullptr;
      unk04 = 0;
      faces = nullptr;
      faceIndex = 0;
    }
    if (release > 0) __dl__FPv(self);
  }
  return self;
}

struct ObjShMiiObj : ObjectCollidable {
  u32 unkB0;
};

void ObjMiiObj_onStart(ObjShMiiObj* self) { self->unkB0 = 0; }

void ObjMiiObj_loadModels(ObjShMiiObj* self) {

  self->Object::loadModels();
  void* image = new (getGameScene()->mObjectHeap, 32) u8[256 * 256 * 2];
  memset(image, 0, 256 * 256 * 2);
  TextureObject texture;
  initTexture(&texture, image, 256, 256, true);

  if (!params) {
    params = signParams();
    init__Q26System14MiiRandomParamFUsbbbblb(
        params, 100, true, false, true, false, SignMiiParams::Any, false);
    int count;
    if (self->getId() == 0x2e8 || self->getId() == 0x2e9 || self->getId() == 0x2ea ||
        self->getId() == 0x167 || self->getId() == 0x168 || self->getId() == 0x169 ||
        self->getId() == 0x14d || self->getId() == 0x14e || self->getId() == 0x14f) {
      count = 48;
    } else {
      count = 16;
    }
    faces = new Mii*[count];
    int official = count * 0.7f;
    int hidden = count - official;
    for (int i = 0; i < official; i++) {
      faces[i] = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
          spInstance__Q26System10MiiManager, params, nullptr, nullptr);
      if (!faces[i]) {
        official = i;
        hidden = (i / 7.0f) * 3.0f;
        break;
      }
    }
    set__Q26System14MiiRandomParamFUsbbbblb(
        params, 0, true, false, true, false, SignMiiParams::Any, false);
    for (int i = 0; i < hidden; i++) {
      faces[official + i] = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
          spInstance__Q26System10MiiManager, params, nullptr, nullptr);
      if (!faces[official + i]) {
        hidden = i;
        break;
      }
    }
    int remaining = count - official - hidden;
    set__Q26System14MiiRandomParamFUsbbbblb(
        params, 100, true, false, false, false, SignMiiParams::Any, false);
    for (int i = 0; i < remaining; i++) {
      faces[official + hidden + i] = createRandom__Q26System10MiiManagerFPQ26System14MiiRandomParamPQ24Util6RandomPQ23EGG4Heap(
          spInstance__Q26System10MiiManager, params, nullptr, nullptr);
    }
    for (int i = 0; i < count * 4; i++) {
      u32 a = System::RaceManager::spInstance->random2->nextU32(count);
      u32 b = System::RaceManager::spInstance->random2->nextU32(count);
      Mii* tmp = faces[a];
      faces[a] = faces[b];
      faces[b] = tmp;
    }
  }
  lbl_1_bss_5710->setMiiSize(64, 64);
  MiiRenderParams render(&texture, params, 0, 1, false);
  lbl_1_bss_5710->render(render, faces, &faceIndex);
  self->mModel->replaceTexture("Mii_Faces_dummy", (const GXTexObj*)&texture);
}

u32 ObjMiiObj_getPropertiesBitfield() { return 1; }
}
