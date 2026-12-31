// Base class of every course object (GOBJ entry of the course KMP).
// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Object.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <nw4r/g3d/g3d_resfile.h>

#include "field/Rail.hpp"
#include "geo/BoxColUnit.hpp"
#include "geo/ClipInfoManager.hpp"
#include "geo/MapObjManager.hpp"
#include "model/ModelDirector.hpp"
#include "model/ShadowModelDirector.hpp"
#include "sound/LinkedRaceActor.hpp"
#include "system/CourseMap.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

/// Object slots of ObjFlow.bin that the code checks for
enum ObjectId {
  OBJECT_ID_200 = 0x200,
};

EGG::Vector3f getMatrixRotation(const EGG::Matrix34f& mtx);

class Object {
public:
  /// Returned by getPropertiesBitfield()
  enum Property {
    PROPERTY_UPDATE = 1,     ///< update() is called every frame
    PROPERTY_DEBUG_DRAW = 2, ///< drawDebug() is called every frame
    PROPERTY_4 = 4,
    PROPERTY_8 = 8,
  };

  enum DirtyFlag {
    DIRTY_POSITION = 1,
    DIRTY_ROTATION = 2,
    DIRTY_MATRIX = 4,
    DIRTY_SCALE = 8,
  };

  enum { NAME_LENGTH = 0x24 };

  explicit Object(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  Object(u16 objId, const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale);
  Object(const char* name, const EGG::Vector3f& position, const EGG::Vector3f& rotation, const EGG::Vector3f& scale,
         u32 unused);

  virtual ~Object() {}                                                    // 0x08
  virtual void onStart();                                                 // 0x0c
  virtual void drawDebug() {}                                             // 0x10
  virtual void update() {                                                 // 0x14
    if (mRail) {
      mRail->calc();
      setPosition(mRail->getCurPos());
    }
  }
  virtual void vf18() {}                                                  // 0x18
  virtual void updateModel();                                             // 0x1c
  virtual void init() = 0;                                                // 0x20
#ifdef OBJECT_GET_ID_OUTLINE
  virtual u16 getId() const; // 0x24
#else
  virtual u16 getId() const { return mObjId; }                            // 0x24
#endif
  virtual const char* getName() const { return getParameter()->data.Name; } // 0x28
  virtual u32 getPropertiesBitfield() { return mHasLodModel != 0; }       // 0x2c
#ifdef OBJECT_GET_CLIP_INFO_OUTLINE
  virtual ClipInfo* getClipInfo() const; // 0x30
#else
  virtual ClipInfo* getClipInfo() const { return mClipInfo; }             // 0x30
#endif
  virtual const char* getBrresName() const { return getParameter()->data.AssetsListing; }   // 0x34
  virtual const char* getSubFileName() const { return getParameter()->data.AssetsListing; } // 0x38
  virtual const char* getLowModelName() const { return mLowModelName; }   // 0x3c
  virtual const char* getShadowModelName() const { return mShadowModelName; } // 0x40
  virtual void loadModels();                                              // 0x44
  virtual void loadModels(Light* light);                                  // 0x48
  virtual void loadGraphics(Light* light);                                // 0x4c
  virtual void loadShadow();                                              // 0x50
  virtual void loadSound();                                               // 0x54
  virtual void loadClipInfo();                                            // 0x58
  virtual void loadAnimations();                                          // 0x5c
  virtual void loadCollision() = 0;                                       // 0x60
  virtual void loadRoute();                                               // 0x64
  virtual void setVisible(bool visible);                                  // 0x68
  virtual void updateModelMatrix();                                       // 0x6c
  virtual void updateShadow();                                            // 0x70
  virtual void updateCollision() = 0;                                     // 0x74
  virtual void updateModelScale() {                                       // 0x78
    if (mModel) {
      mModel->setScale(mScale);
    }
    if (mHasLodModel) {
      mLodModel->setScale(mScale);
    }
  }
  virtual void updateShadowScale() { // 0x7c
    if (mShadowModel) {
      mShadowModel->setScale(mScale);
    }
  }
  virtual s32 getShadowListIdx() { return 0; }                      // 0x80
  virtual bool vf84() { return false; }                            // 0x84
  virtual void resizeEntity(f32 radius, f32 thickness);            // 0x88
  virtual void removeEntity();                                     // 0x8c
  virtual void disableCollision();                                 // 0x90
  virtual void enableCollision();                                  // 0x94
  virtual BoxColUnit* getEntity() const { return mEntity; }        // 0x98
  virtual EGG::Vector3f& getPosition() { return mPosition; }       // 0x9c
  virtual f32 getCollisionDiameter() const { return 100.0f; }      // 0xa0
  virtual bool hasRandomAnimations() { return true; }              // 0xa4
  virtual bool isMat1Shp1() { return false; }                      // 0xa8
  virtual bool usesShadowMatrix() { return false; }                // 0xac
  virtual u32 getDrawPriority() const = 0;                         // 0xb0

  void linkSound(u16 objId);
  void startSoundLimited(u32 soundId, f32 volume);
  void holdSoundLimited(u32 soundId, f32 volume);
  void startNewSoundLimited(u32 soundId, f32 volume);
  void startSound(u32 soundId);
  void holdSound(u32 soundId);
  void stopAllSound(s32 fadeOutFrames);
  void stopSound(s32 fadeOutFrames);

  bool hasAnimation();
  void loadAnimationByType(u16 idx, AnmType type);
  void linkAnimations(const char* const* names, const AnmType* types, s32 count, const u8* blends);

  void updateMatrix();
  const EGG::Matrix34f& getTransform() {
    updateMatrix();
    return mTransform;
  }
  void setLodVisible(bool visible);
  void set9d(bool value);
  void setUpVector(const EGG::Vector3f& up);
  void setUpAndForward(const EGG::Vector3f& up, const EGG::Vector3f& forward);
  void updateLod();
  void randomizeFrame(AnmType type);

  // Only used by the constructors
  void markDirty(DirtyFlag flag);
  void initPosition(f32 x, f32 y, f32 z);
  void initPosition(const EGG::Vector3f& position);
  void initRotation(f32 x, f32 y, f32 z);
  void initRotation(const EGG::Vector3f& rotation);
  void initScale(f32 x, f32 y, f32 z);
  void initScale(const EGG::Vector3f& scale);

  const Field::ObjectParameter::Parameter* getParameter() const {
    return MapObjManager::spInstance->mObjFlow->getParameter(getId());
  }

  // Collision shape sizes from the object's ObjFlow.bin entry
  s16 getCollisionSizeX() const { return getParameter()->data.P5; }
  s16 getCollisionSizeY() const { return getParameter()->data.P6; }
  s16 getCollisionSizeZ() const { return getParameter()->data.P7; }

  const System::MapdataGeoObj* getGobj() const { return mGobj; }

  f32 getPositionY() const { return mPosition.y; }
  const EGG::Vector3f& getPositionVector() const { return mPosition; }
  const EGG::Vector3f& getScale() const { return mScale; }
  f32 getScaleX() const { return mScale.x; }
  f32 getScaleZ() const { return mScale.z; }

  s16 getSoundType() const {
    if (getId() == 0) {
      return 0;
    }
    return getParameter()->data.P0;
  }

  /// Splitscreen uses the "-low" model.
  const char* getModelNameForHudCount() const {
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      return getSubFileName();
    }
    return getLowModelName();
  }

  ClipInfo* insertClipInfo(bool isDynamic, ClipInfoManager::AreaClip areaClip) {
    f32 farDistance = getParameter()->data.ClipFar * 10;
    f32 nearDistance = getParameter()->data.ClipNear;
    return ClipInfoManager::spInstance->insert(&mPosition, isDynamic, areaClip, 0, -1, nearDistance, 0.0f,
                                               farDistance);
  }

  static f32 getRandomRate(f32 rate) {
    f32 half = rate / 2.0f;
    Util::Random* random = System::RaceManager::spInstance->random2;
    return half + random->nextF32(half) + random->nextF32(half);
  }

  void setMatrixPosition() {
    mTransform(0, 3) = mPosition.x;
    mTransform(1, 3) = mPosition.y;
    mTransform(2, 3) = mPosition.z;
  }

  void calcMatrix() {
    if (mDirtyFlags & DIRTY_ROTATION) {
      mTransform.makeRT(mRotation, mPosition);
      mDirtyFlags &= ~(DIRTY_POSITION | DIRTY_ROTATION);
      mDirtyFlags |= DIRTY_MATRIX;
    } else if (mDirtyFlags & DIRTY_POSITION) {
      setMatrixPosition();
      mDirtyFlags |= DIRTY_MATRIX;
    }
  }

  void setPosition(f32 x, f32 y, f32 z) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.x = x;
    mPosition.y = y;
    mPosition.z = z;
  }
  void setPositionY(f32 y) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.y = y;
  }
  void addPositionY(f32 offset) { setPositionY(offset + mPosition.y); }
  void setPosition(const EGG::Vector3f& position) { setPosition(position.x, position.y, position.z); }
  void addPosition(const EGG::Vector3f& offset) { setPosition(Vec3_add(mPosition, offset)); }
  void subPosition(const EGG::Vector3f& offset) { setPosition(VEC3_sub(mPosition, offset)); }
  void setRotation(f32 x, f32 y, f32 z) {
    mDirtyFlags |= DIRTY_ROTATION;
    mUsesRotation = true;
    mRotation.set(x, y, z);
  }
  void setRotation(const EGG::Vector3f& rotation) { setRotation(rotation.x, rotation.y, rotation.z); }
  /// Current rotation. Worked out from the matrix if that was set directly.
  const EGG::Vector3f& getRotation() {
    if (*(u8*)&mUsesRotation) { // read as a byte: the original tests it again after the caller did
      return mRotation;
    }
    mUsesRotation = true;
    mRotation = getMatrixRotation(mTransform);
    return mRotation;
  }
  void setRotationX(f32 angle) {
    mDirtyFlags |= DIRTY_ROTATION;
    if (!mUsesRotation) {
      f32 y = getRotation().y;
      f32 z = getRotation().z;
      setRotation(angle, y, z);
    }
    mRotation.x = angle;
  }
  void setRotationY(f32 angle) {
    mDirtyFlags |= DIRTY_ROTATION;
    if (!mUsesRotation) {
      f32 x = getRotation().x;
      f32 z = getRotation().z;
      setRotation(x, angle, z);
    }
    mRotation.y = angle;
  }
  void setRotationZ(f32 angle) {
    mDirtyFlags |= DIRTY_ROTATION;
    if (!mUsesRotation) {
      f32 x = getRotation().x;
      f32 y = getRotation().y;
      setRotation(x, y, angle);
    }
    mRotation.z = angle;
  }
  /// Replaces the rotation and keeps the position.
  void setTransform(const EGG::Matrix34f& mtx) {
    mDirtyFlags |= DIRTY_MATRIX;
    mUsesRotation = false;
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 4; j++) {
        mTransform.mtx[i][j] = mtx.mtx[i][j];
      }
    }
    setMatrixPosition();
  }
  /// Takes both from the matrix.
  void setTransformAndPosition(const EGG::Matrix34f& mtx) {
    mDirtyFlags |= DIRTY_MATRIX;
    mUsesRotation = false;
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 4; j++) {
        mTransform.mtx[i][j] = mtx.mtx[i][j];
      }
    }
    mPosition.x = mtx.mtx[0][3];
    mPosition.y = mtx.mtx[1][3];
    mPosition.z = mtx.mtx[2][3];
  }
  void setScaleY(f32 y) {
    mDirtyFlags |= DIRTY_SCALE;
    mScale.y = y;
  }
  void setScale(f32 x, f32 y, f32 z) {
    mDirtyFlags |= DIRTY_SCALE;
    mScale.set(x, y, z);
  }
  void setScaleX(f32 x) {
    mDirtyFlags |= DIRTY_SCALE;
    mScale.x = x;
  }
  void setScaleZ(f32 z) {
    mDirtyFlags |= DIRTY_SCALE;
    mScale.z = z;
  }
  void setScale(const EGG::Vector3f& scale) { setScale(scale.x, scale.y, scale.z); }
  void setScale(f32 scale) {
    mDirtyFlags |= DIRTY_SCALE;
    mScale.set(scale, scale, scale);
  }


  u32 mType;                         // 0x04
  ModelDirector* mModel;             // 0x08
  ModelDirector* mLodModel;          // 0x0c
  ShadowModelDirector* mShadowModel; // 0x10
  nw4r::g3d::ResFile mResFile;       // 0x14
  Audio::LinkedRaceActor* mSound;    // 0x18
  ClipInfo* mClipInfo;               // 0x1c
  Field::RailInterpolator* mRail;    // 0x20
  BoxColUnit* mEntity;               // 0x24
  char* mShadowModelName;            // 0x28
  u16 mDirtyFlags;                   // 0x2c
  EGG::Vector3f mPosition;           // 0x30
  EGG::Vector3f mScale;              // 0x3c
  EGG::Vector3f mRotation;           // 0x48, radians
  bool mUsesRotation;                // 0x54
  EGG::Matrix34f mTransform;         // 0x58
  u16 mObjId;                        // 0x88
  bool mHasLowModel;                 // 0x8a, used in multiplayer
  char* mLowModelName;               // 0x8c
  bool mHasLodModel;                 // 0x90
  char* mLodModelName;               // 0x94
  bool mIsLodActive;                 // 0x98
  bool _99;
  bool _9a;
  bool mIsVisible;    // 0x9b
  bool mIsLodVisible; // 0x9c
  bool _9d;
  const System::MapdataGeoObj* mGobj; // 0xa0
  s32 managerIdx;                     // 0xa4
  bool _a8;
};
static_assert(sizeof(Object) == 0xac);
