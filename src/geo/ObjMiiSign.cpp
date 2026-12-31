// Mii billboards. The three-face sign draws each face into its own texture.
// Layouts of MiiRenderParams and SignMiiParams from Pulsar, MIT, Copyright (c) 2023 MelgMKW.

#include "geo/ObjectCollidable.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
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
      : mTexture(texture), mParams(params), mMode(mode), mLights(lights), mColumns(1), mRows(1),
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

class MiiRenderMgr {
public:
  void setMiiSize(u16 width, u16 height);
  void setCamera(const EGG::Vector3f& position, const EGG::Vector3f& target);
  /// Fills the texture with newly picked Miis. False when there are none.
  bool render(MiiRenderParams params);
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

namespace Kart {
class KartModel {
public:
  u8 _000[0x100];
  void* mMii; // 0x100, null for other characters
};
} // namespace Kart


struct ObjMiiSign : ObjectCollidable {
  bool mHasMii;

  void checkPlayers() {
    mHasMii = false;
    for (int i = 0; i < Kart::KartObjectManager::spInstance->getCount(); i++) {
      if (Kart::KartObjectManager::spInstance->getObject(i)->isLocal() &&
          Kart::KartObjectManager::spInstance->getObject(i)->kartModel()->mMii) {
        mHasMii = true;
        break;
      }
    }
  }
};

extern "C" {
int snprintf(char*, unsigned long, const char*, ...);
nw4r::g3d::ResMdl GetResMdl__Q34nw4r3g3d7ResFileCFPCc(nw4r::g3d::ResFile*, const char*);
extern void* lbl_1_data_1CB44[];
extern void* lbl_1_data_1CA58[];
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(ObjectCollidable*, const System::MapdataGeoObj&, const char*);
void __dl__FPv(void*);

ObjMiiSign* __ct__10ObjMiiSignFRCQ26System13MapdataGeoObj(ObjMiiSign* self, const System::MapdataGeoObj& gobj) {
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1CB44;
  return self;
}

void fn_1_262390(ObjMiiSign* self) {
  if (self->mHasMii) self->mModel->prepareAllAnimations();
}

void fn_1_2623A8(ObjMiiSign* self) {
  self->checkPlayers();
  if (self->mHasMii) {
    int width, height;
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
      width = 128;
      height = 128;
    } else {
      width = 256;
      height = 256;
    }
    u32 size = (u16)width * 2 * height;
    void* image = new (getGameScene()->mObjectHeap, 32) u8[size];
    memset(image, 0, size);
    TextureObject texture;
    initTexture(&texture, image, width, height, false);
    SignMiiParams* params = signParams();
    init__Q26System14MiiRandomParamFUsbbbblb(params, 100, true, true, true, false, SignMiiParams::Any, false);

    MiiRenderParams render(&texture, params, 2, 3, true);
    bool success;
    if (self->getId() == 0x2e7) {
      EGG::Vector3f position(-30.0f, 114.0f, 138.0f);
      EGG::Vector3f target(0.0f, 144.0f, 0.0f);
      lbl_1_bss_5710->setCamera(position, target);
      lbl_1_bss_5710->setMiiSize(width, height);
      render.mLights = 2;
      success = lbl_1_bss_5710->render(render);
    } else {
      lbl_1_bss_5710->setMiiSize(width, height);
      render.mLights = 0;
      success = lbl_1_bss_5710->render(render);
    }
    if (success) {
      char archive[32];
      snprintf(archive, sizeof(archive), "%s.brres", self->getBrresName());
      nw4r::g3d::ResFile file;
      ModelDirector::bindResFile(file, 1, archive);
      nw4r::g3d::ResMdl model = GetResMdl__Q34nw4r3g3d7ResFileCFPCc(&file, self->getSubFileName());
      ModelDirector::replaceTexture(model, "MiiDummy", (const GXTexObj*)&texture);
    }
  }
  self->Object::loadModels();
}

void fn_1_262768(ObjMiiSign* self) {
  switch (self->getId()) {
  case 0x2e0:
    self->mModel->linkAnimation(0, self->mResFile, "RhMiiKanban", ANM_TYPE_TEX_PAT, false, nullptr, 9);
    break;
  case 0x2e2:
    self->mModel->linkAnimation(0, self->mResFile, "MiiSignWario", ANM_TYPE_TEX_PAT, false, nullptr, 9);
    break;
  case 0x2d5:
    self->mModel->linkAnimation(0, self->mResFile, "MiiSignNoko", ANM_TYPE_TEX_PAT, false, nullptr, 9);
    break;
  case 0x2e7:
    self->mModel->linkAnimation(0, self->mResFile, "MiiSighKino", ANM_TYPE_TEX_PAT, false, nullptr, 9);
    break;
  }
}

void fn_1_2628C4() {}

ObjMiiSign* __ct__14ObjRhMiiKanbanFRCQ26System13MapdataGeoObj(ObjMiiSign* self, const System::MapdataGeoObj& gobj) {
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1CA58;
  return self;
}

ObjMiiSign* fn_1_262908(ObjMiiSign* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}

void fn_1_262948(ObjMiiSign* self) {
  self->checkPlayers();
  SignMiiParams* params = signParams();
  if (self->mHasMii) {
    for (int i = 0; i < 3; i++) {
      int width, height;
      if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
        width = 64;
        height = 64;
      } else {
        width = 128;
        height = 128;
      }
      u32 size = (u16)width * 2 * height;
      void* image = new (getGameScene()->mObjectHeap, 32) u8[size];
      memset(image, 0, size);
      TextureObject texture;
      initTexture(&texture, image, width, height, false);
      if (i == 0) {
        init__Q26System14MiiRandomParamFUsbbbblb(params, 100, true, true, true, false, SignMiiParams::Male, false);
      } else if (i == 1) {
        init__Q26System14MiiRandomParamFUsbbbblb(params, 100, true, true, true, false, SignMiiParams::Female, false);
      } else {
        init__Q26System14MiiRandomParamFUsbbbblb(params, 100, true, true, true, false, SignMiiParams::Any, false);
      }
      lbl_1_bss_5710->setMiiSize(width, height);
      MiiRenderParams render(&texture, params, 2, 0, false);
      bool success = lbl_1_bss_5710->render(render);
      if (success) {
        char archive[32];
        snprintf(archive, sizeof(archive), "%s.brres", self->getBrresName());
        nw4r::g3d::ResFile file;
        ModelDirector::bindResFile(file, 1, archive);
        nw4r::g3d::ResMdl model = GetResMdl__Q34nw4r3g3d7ResFileCFPCc(&file, self->getSubFileName());
        char name[32];
        snprintf(name, sizeof(name), "MiiDummy%d", i);
        ModelDirector::replaceTexture(model, name, (const GXTexObj*)&texture);
      }
      if (i == 1 && !success) self->mHasMii = false;
    }
  }
  self->Object::loadModels();
}

u32 fn_1_262CD8() {
  4503601774854144.0; // Integer conversion bias in the constant pool.
  return 3;
}

ObjMiiSign* fn_1_262CE0(ObjMiiSign* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}
}

extern "C" {
void drawDebug__6ObjectFv();
void vf18__6ObjectFv();
void updateModel__6ObjectFv();
void init__16ObjectCollidableFv();
void getId__6ObjectCFv();
void getName__6ObjectCFv();
void getClipInfo__6ObjectCFv();
void getBrresName__6ObjectCFv();
void getSubFileName__6ObjectCFv();
void getLowModelName__6ObjectCFv();
void getShadowModelName__6ObjectCFv();
void loadModels__6ObjectFv();
void loadModels__6ObjectFP5Light();
void loadGraphics__6ObjectFP5Light();
void loadShadow__6ObjectFv();
void loadSound__6ObjectFv();
void loadClipInfo__6ObjectFv();
void loadAnimations__6ObjectFv();
void loadCollision__16ObjectCollidableFv();
void loadRoute__6ObjectFv();
void setVisible__6ObjectFb();
void updateModelMatrix__6ObjectFv();
void updateCollision__16ObjectCollidableFv();
void updateModelScale__6ObjectFv();
void updateShadowScale__6ObjectFv();
void vf84__6ObjectFv();
void resizeEntity__6ObjectFff();
void removeEntity__6ObjectFv();
void disableCollision__6ObjectFv();
void enableCollision__6ObjectFv();
void getEntity__6ObjectCFv();
void getPosition__6ObjectFv();
void getCollisionDiameter__16ObjectCollidableCFv();
void hasRandomAnimations__6ObjectFv();
void isMat1Shp1__6ObjectFv();
void usesShadowMatrix__6ObjectFv();
void getDrawPriority__16ObjectCollidableCFv();
void getCollision__16ObjectCollidableCFv();
void beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction();
void beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction();
void onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy();
void onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f();
void checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f();
void isSolid__16ObjectCollidableCFv();
void registerManagedObject__16ObjectCollidableFv();
void initEntity__16ObjectCollidableFf();
void registerEntity__16ObjectCollidableFff();
void getSolidityCenter__16ObjectCollidableCFv();
void getShadowListIdx__6ObjectFv();
void onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f();
void fn_1_262310();
void fn_1_261CA0();
void fn_1_261D88();
void fn_1_262308();
void fn_1_26229C();
void updateShadow__6ObjectFv();
void onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f();
void getCollisionTranslation__16ObjectCollidableCFv();
void fn_1_262300();
void update__6ObjectFv();
void ObjMiiObj_destroy();
void ObjMiiObj_onStart();
void ObjMiiObj_getPropertiesBitfield();
void ObjMiiObj_loadModels();
void* lbl_1_data_1C968[60] = {0, 0, (void*)fn_1_262310, (void*)fn_1_261CA0, (void*)drawDebug__6ObjectFv, (void*)fn_1_261D88, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_262308, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)loadModels__6ObjectFv, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_26229C, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, (void*)fn_1_262300};
void* lbl_1_data_1CA58[59] = {0, 0, (void*)fn_1_262CE0, (void*)fn_1_262390, (void*)fn_1_2628C4, (void*)update__6ObjectFv, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_262CD8, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)fn_1_262948, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_262768, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv};
void* lbl_1_data_1CB44[59] = {0, 0, (void*)fn_1_262908, (void*)fn_1_262390, (void*)fn_1_2628C4, (void*)update__6ObjectFv, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)fn_1_262CD8, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)fn_1_2623A8, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)fn_1_262768, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv};
void* lbl_1_data_1CC30[60] = {0, 0, (void*)ObjMiiObj_destroy, (void*)ObjMiiObj_onStart, (void*)drawDebug__6ObjectFv, (void*)update__6ObjectFv, (void*)vf18__6ObjectFv, (void*)updateModel__6ObjectFv, (void*)init__16ObjectCollidableFv, (void*)getId__6ObjectCFv, (void*)getName__6ObjectCFv, (void*)ObjMiiObj_getPropertiesBitfield, (void*)getClipInfo__6ObjectCFv, (void*)getBrresName__6ObjectCFv, (void*)getSubFileName__6ObjectCFv, (void*)getLowModelName__6ObjectCFv, (void*)getShadowModelName__6ObjectCFv, (void*)ObjMiiObj_loadModels, (void*)loadModels__6ObjectFP5Light, (void*)loadGraphics__6ObjectFP5Light, (void*)loadShadow__6ObjectFv, (void*)loadSound__6ObjectFv, (void*)loadClipInfo__6ObjectFv, (void*)loadAnimations__6ObjectFv, (void*)loadCollision__16ObjectCollidableFv, (void*)loadRoute__6ObjectFv, (void*)setVisible__6ObjectFb, (void*)updateModelMatrix__6ObjectFv, (void*)updateShadow__6ObjectFv, (void*)updateCollision__16ObjectCollidableFv, (void*)updateModelScale__6ObjectFv, (void*)updateShadowScale__6ObjectFv, (void*)getShadowListIdx__6ObjectFv, (void*)vf84__6ObjectFv, (void*)resizeEntity__6ObjectFff, (void*)removeEntity__6ObjectFv, (void*)disableCollision__6ObjectFv, (void*)enableCollision__6ObjectFv, (void*)getEntity__6ObjectCFv, (void*)getPosition__6ObjectFv, (void*)getCollisionDiameter__16ObjectCollidableCFv, (void*)hasRandomAnimations__6ObjectFv, (void*)isMat1Shp1__6ObjectFv, (void*)usesShadowMatrix__6ObjectFv, (void*)getDrawPriority__16ObjectCollidableCFv, (void*)getCollision__16ObjectCollidableCFv, (void*)beforeKartCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyR12KartReactionR14ObjectReaction, (void*)beforeItemCollision__16ObjectCollidableFPQ24Item7ItemObjR12ItemReactionR14ObjectReaction, (void*)onCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy12KartReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onItemCollision__16ObjectCollidableFPQ24Item7ItemObj12ItemReaction14ObjectReactionRQ23EGG8Vector3f, (void*)onNormalCollision__16ObjectCollidableFPQ24Kart15KartObjectProxy, (void*)onWallCollision__16ObjectCollidableFPQ24Kart15KartObjectProxyRCQ23EGG8Vector3f, (void*)checkCollision__16ObjectCollidableFPQ25Field19ObjectCollisionBaseRQ23EGG8Vector3f, (void*)getCollisionTranslation__16ObjectCollidableCFv, (void*)isSolid__16ObjectCollidableCFv, (void*)registerManagedObject__16ObjectCollidableFv, (void*)initEntity__16ObjectCollidableFf, (void*)registerEntity__16ObjectCollidableFff, (void*)getSolidityCenter__16ObjectCollidableCFv, 0};
}
