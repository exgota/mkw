// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/ModelDirector.hpp
#pragma once

#include <egg/gfx/eggScnMdlEx.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/ut/utList.hpp>

enum _GXTevKColorID { GX_KCOLOR0, GX_KCOLOR1, GX_KCOLOR2, GX_KCOLOR3 };

namespace Audio {
class LinkedRaceActor;
}

namespace EGG {
class Heap;
}

namespace System {
class Mii;
}

class AnmDirector;
struct ClipInfo;
class Light;
class ModelCalcCBFaceLinked;
class ScnMgr;

enum AnmType {
  ANM_TYPE_NONE = -1,
  ANM_TYPE_CHR = 0,
  ANM_TYPE_CLR = 1,
  ANM_TYPE_TEX_SRT = 2,
  ANM_TYPE_TEX_PAT = 3,
  ANM_TYPE_SHP = 4,
};

/// How a model is stored in the scene.
enum ModelType { MODEL_TYPE_SIMPLE, MODEL_TYPE_MDL, MODEL_TYPE_1MAT_1SHP, MODEL_TYPE_MII };

/// Hides a model on the screens whose camera is too far away.
struct ClipDistance {
  ClipDistance(int screenCount);

  bool isClipped(u32 screen) const { return mClippedScreens & (u16)(1 << screen); }
  void setClipped(u32 screen) { mClippedScreens |= (u16)(1 << screen); }
  void resetClipped(u32 screen) { resetBits(getBit(screen)); }
  void resetBits(u16 bits) { mClippedScreens &= ~bits; }
  static u16 getBit(u32 screen) { return 1 << screen; }

  f32 mDistanceSquared; // 0x00
  u16 mClippedScreens;  // 0x04, one bit for each screen
};

/// A model from a brres file, together with its animations. It exists once in each of the two scene
/// graphs, which take turns: one is drawn while the other is prepared.
class ModelDirector {
public:
  enum { SCN_MDL_COUNT = 2 };

  enum Flag {
    FLAG_NO_INSERT = 0x1,
    FLAG_NO_PRIORITY = 0x2,
    FLAG_NEVER_DRAWN = 0x4,
    FLAG_SCREEN_SPECIFIC = 0x8,
    FLAG_OWN_MATERIALS = 0x10,
    FLAG_CLIP_DISTANCE = 0x20,
    FLAG_CLIP_NEAR = 0x100,
    FLAG_CLIP_FAR = 0x200,
    FLAG_COLOR_ANM = 0x400,
    FLAG_ADDED_CHRS = 0x800,
    FLAG_NO_CLIP_DISTANCE = 0x1000,
    FLAG_CLIP_BY_SCREEN = 0x2000,
    FLAG_SCREEN_0 = 0x10000,
    FLAG_LOADED = 0x100000,
    FLAG_VISIBLE = 0x200000,
    FLAG_DETACHED = 0x1000000,
    FLAG_CLIP_KEEPS_WORLD = 0x2000000,
    FLAG_DRAWN = 0x4000000,
    FLAG_SCENE_1 = 0x8000000,
  };

  enum ClipFlag { CLIP_FLAG_SCREENS = 0xf, CLIP_FLAG_SCREEN_HIDDEN = 0x4000, CLIP_FLAG_HIDDEN = 0x8000 };

  ModelDirector(u32 drawPriority, ClipInfo* clipInfo, u32 flags);
  ModelDirector(u32 drawPriority, u32 flags);
  ModelDirector(s32 sceneIdx, u32 drawPriority, u32 flags);

  virtual ~ModelDirector();
  virtual void setVisible(bool visible);
  virtual void setDraw(bool draw);
  virtual void setScale(const EGG::Vector3f& scale);
  virtual void setScale(f32 scale);
  virtual void getScale(EGG::Vector3f& scale) const;
  virtual void setScnMdlOptions(nw4r::g3d::ScnObj* scnObj, bool rendered, bool onlyDisableDraw);
  virtual void appendToScene();

  static void* getResFile(u32 archive, const char* name);
  static void bindResFile(nw4r::g3d::ResFile& file, u32 archive, const char* name);
  /// Takes the textures and other shared data from `fallback` if the file has no models.
  static void bindResFile(nw4r::g3d::ResFile& file, u32 archive, const char* name,
                          const nw4r::g3d::ResFile& fallback);
  /// Loads a file from the disc instead of from an archive.
  static void ripResFile(nw4r::g3d::ResFile& file, const char* name, EGG::Heap* heap,
                         bool allocTop);
  static bool bind(nw4r::g3d::ResFile& file, const char* name, const nw4r::g3d::ResFile* fallback,
                   u32 unused) __attribute__((never_inline));
  static bool resFileExists(u32 archive, const char* name);
  static nw4r::g3d::ResMdl getResMdl(const char* name, const nw4r::g3d::ResFile& file);
  static nw4r::g3d::ResMdl getResMdl(int idx, const nw4r::g3d::ResFile& file);
  static bool hasModel(const char* name, const nw4r::g3d::ResFile& file);
  static bool hasModel(const nw4r::g3d::ResFile& file);

  /// Loads a model whose materials can be animated.
  void load(const char* name, nw4r::g3d::ResFile& file, Light* light);
  void load(int idx, nw4r::g3d::ResFile& file, Light* light);
  /// Loads a model that uses its file as it is.
  void loadSimple(const char* name, nw4r::g3d::ResFile& file, Light* light);
  void loadSimple(int idx, nw4r::g3d::ResFile& file, Light* light);
  void loadWithOption(const char* name, nw4r::g3d::ResFile& file, u32 bufferOption, Light* light);
  void loadWithOption(int idx, nw4r::g3d::ResFile& file, u32 bufferOption, Light* light);
  void loadMat1Shp1(const char* name, nw4r::g3d::ResFile& file, Light* light);
  /// Loads the head of a Mii, which follows a node of its driver's model.
  ModelCalcCBFaceLinked* loadMii(System::Mii* mii, ModelDirector* driver, u32 resolution,
                                 u32 expressions, s32 drawKind, s32 userData);
  void setMii(System::Mii* mii);

  void setSceneParameter(u32 value);
  void updateScreen(u32 screen);
  void enableScreen(u32 screen);
  void disableScreen(u32 screen);
  bool isScreenEnabled(u32 screen) const;
  void enablePlayerScreen(u32 screen) __attribute__((never_inline));
  bool isPlayerScreenEnabled(u32 screen) const;
  void detachFromScene();
  void attachToScene();
  void selectScnMdl(u32 idx);

  void updateClipDistance(u32 screen);
  void updateClip();
  void updateClip(u32 screen);

  AnmDirector* replaceAnmDirector();
  void createAnmDirector(bool findModel);
  AnmDirector* newAnmDirector();
  void setSoundActor(Audio::LinkedRaceActor* actor);
  void linkAnimation(u16 idx, nw4r::g3d::ResFile file, const char* name, AnmType type, bool blend,
                     const char* soundFile, s32 soundArchive, u8 playerIdx = 0);
  void linkAnimation(u16 idx, nw4r::g3d::ResFile file, u32 fileIdx, AnmType type);
  void linkNodeAnimation(u16 idx, nw4r::g3d::ResFile file, const char* name, int excludeNode,
                         const char* nodeName);
  void linkEmptyAnimation(u16 idx);
  /// Links the animations of all types that have this name.
  void linkAnimations(nw4r::g3d::ResFile& file, const char* name);
  void linkAllAnimations(nw4r::g3d::ResFile& file);
  void prepareAllAnimations();
  bool isBlendingChr() const;
  f32 getChrBlendWeight() const;
  void setAnmDirector(AnmDirector* anmDirector, bool stopCurrent);

  void func_4EEF8(int mode);
  void setLight(Light* light);
  ScnMgr* getScene();
  void removeFromParents();
  void setTransparent(bool transparent);

  /// Replaces every texture called `name` in the materials of the model.
  void replaceTexture(const char* name, const GXTexObj* texture);
  static bool replaceTexture(nw4r::g3d::ResMdl model, const char* name, const GXTexObj* texture);
  void setDrawPriority(u32 drawPriority);
  void setKColorAlpha(_GXTevKColorID id, u8 alpha);
  void setCurrentKColorAlpha(_GXTevKColorID id, u8 alpha);
  void setKColorAlpha(nw4r::g3d::ScnMdl* model, _GXTevKColorID id, u8 alpha);
  void removeFromScene();

  void getMtx(EGG::Matrix34f& mtx) const { mCurScnMdl->getMtx(mtx); }

  void setMtx(const EGG::Matrix34f& mtx) {
    for (int i = 0; i < SCN_MDL_COUNT; i++) {
      mScnMdls[i]->setMtx(mtx);
    }
  }

  u32 isLoaded() const { return mFlags & FLAG_LOADED; }

  void setPosition(const EGG::Vector3f& position) {
    EGG::Matrix34f mtx;
    getMtx(mtx);
    mtx.setBase(3, position);
    setMtx(mtx);
  }

  inline s32 getAnmCount() const;

  void setNoClipDistance(bool noClip) {
    if (noClip) {
      mFlags |= FLAG_NO_CLIP_DISTANCE;
    } else {
      mFlags &= ~FLAG_NO_CLIP_DISTANCE;
    }
  }

  /// World matrix of the first node. The object has to have all features of a model.
  const nw4r::math::MTX34* getNodeMtx() const {
    return mCurScnMdl->getScnMdl()->GetWorldMtxArray();
  }

  AnmDirector* getAnmDirector() const { return mAnmDirector; }
  nw4r::g3d::ResMdl getResMdl() const { return mResMdl; }

private:
  void init(ModelType type, u32 bufferOption, Light* light, System::Mii* mii, u32 resolution,
            s32 userData);
  void createScnMdls(ModelType type, u32 bufferOption, System::Mii* mii, ScnMgr* scene,
                     u32 drawPriority, u32 resolution, s32 userData);
  nw4r::g3d::ScnObj* createScnObj(ModelType type, u32 bufferOption, System::Mii* mii,
                                  ScnMgr* scene, u32 resolution, s32 userData, u8 idx);
  nw4r::g3d::ScnObj* createMat1Shp1(ScnMgr* scene);
  u32 getBufferOption(const nw4r::g3d::ResFile& file);
  bool hasNoAnimation(const nw4r::g3d::ResFile& file);
  bool isMat1Shp1(nw4r::g3d::ResMdl model);
  bool isStaticMat1Shp1(const nw4r::g3d::ResFile& file);
  bool canUseMat1Shp1(const nw4r::g3d::ResFile& file);
  ModelType getModelType(ModelType type, const nw4r::g3d::ResFile& file);
public:
  static void mirror(nw4r::g3d::ResMdl model);
  void enableDstAlpha();
  void setLightSetIdx(int idx);

  nw4r::g3d::ScnObj* getScnObj(int i) { return mScnMdls[i]->mScnObj; }
  bool isShown() { return (mFlags & FLAG_VISIBLE) && (mFlags & FLAG_DRAWN); }
  EGG::ScnMdlEx* getScnMdl(u8 idx) const { return mScnMdls[idx]; }
  void setScnMdl(u8 idx, EGG::ScnMdlEx* scnMdl) { mScnMdls[idx] = scnMdl; }

public:
  u32 mFlags;                                  // 0x04
  u16 mClipFlags;                              // 0x08
  nw4r::g3d::ResMdl mResMdl;                   // 0x0c
  EGG::ScnMdlEx* mCurScnMdl;                   // 0x10
  EGG::ScnMdlEx* mScnMdls[SCN_MDL_COUNT];      // 0x14
  nw4r::g3d::ScnGroup* mScnGroups[SCN_MDL_COUNT]; // 0x1c
  u32 mDrawPriority;                           // 0x24
  AnmDirector* mAnmDirector;                   // 0x28
  nw4r::ut::Node mSceneNode;                   // 0x2c
  nw4r::ut::Node mScreenNode;                  // 0x34
  s32 mSceneIdx;                               // 0x3c
  Light* mLight;                               // 0x40
  ClipInfo* mClipInfo;                         // 0x44
  ClipDistance* mClipDistance;                 // 0x48
};
static_assert(sizeof(ModelDirector) == 0x4c);

/// Two models that are shown at different distances.
class ModelDirectorPair {
public:
  ModelDirectorPair(ModelDirector* model0, ModelDirector* model1, f32 distance);
  virtual ~ModelDirectorPair();

  void setDistance(f32 distance);
  void setScale(const EGG::Vector3f& scale);
  void setMtx(const EGG::Matrix34f& mtx);
  void setVisible(bool visible);
  void setNoClipDistance(bool noClip);
  bool isNoClipDistance() const;
  void enablePlayerScreen(u32 screen);

private:
  ModelDirector* getModel(u8 idx) const { return mModels[idx]; }

  ModelDirector* mModels[2]; // 0x04
};
