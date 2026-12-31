#pragma once

// Interim layout of the course object base classes, used by the objects-1 units
// until they move to geo/Object.hpp and geo/ObjectCollidable.hpp.
// Field offsets and virtual order follow Pulsar's Objects/Object.hpp and
// Objects/Collidable/ObjectCollidable.hpp.
// Pulsar: MIT License, Copyright (c) 2023 MelgMKW.

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

#include "model/ModelDirector.hpp"

struct GOBJ {
  u16 objectId;      // 0x00
  u16 _02;           // 0x02
  EGG::Vector3f position; // 0x04
  EGG::Vector3f rotation; // 0x10
  EGG::Vector3f scale;    // 0x1c
  s16 routeId;       // 0x28
  s16 settings[8];   // 0x2a
  u16 presenceFlags; // 0x3a
};

namespace KMP {
template <typename T>
struct Holder {
  T* raw;
};
} // namespace KMP

class ObjectCollision;
class ClipInfo;
class RouteController;

class Object {
public:
  explicit Object(const KMP::Holder<GOBJ>& gobj);

  virtual ~Object() {}
  virtual void OnStart();                     // 0x0c
  virtual void vf_0x10();                     // 0x10
  virtual void Update();                      // 0x14
  virtual void vf_0x18();                     // 0x18
  virtual void UpdateModel();                 // 0x1c
  virtual void Init() = 0;                    // 0x20
  virtual u16 GetID() const;                  // 0x24
  virtual const char* GetName() const;        // 0x28
  virtual u32 GetPropertiesBitfield();        // 0x2c
  virtual ClipInfo* GetClipInfo() const;      // 0x30
  virtual const char* GetBRRESName() const;   // 0x34
  virtual const char* GetSubFileName() const; // 0x38
  virtual void* vf_0x3c();                    // 0x3c
  virtual const char* GetShadowResName() const; // 0x40
  virtual void LoadModels();                  // 0x44
  virtual void LoadModels(void* light);       // 0x48
  virtual void LoadGraphics(void* light);     // 0x4c
  virtual void LoadShadow();                  // 0x50
  virtual void LoadSound();                   // 0x54
  virtual void LoadClipInfo();                // 0x58
  virtual void LoadAnimations();              // 0x5c
  virtual void LoadCollision() = 0;           // 0x60
  virtual void LoadRoute();                   // 0x64
  virtual void ToggleVisible(bool isVisible); // 0x68
  virtual void UpdateModelMatrix();           // 0x6c
  virtual void UpdateShadow();                // 0x70
  virtual void UpdateCollision() = 0;         // 0x74
  virtual void UpdateModelScale();            // 0x78
  virtual void UpdateShadowScale();           // 0x7c
  virtual u8 GetShadowListIdx();              // 0x80
  virtual bool vf_0x84();                     // 0x84
  virtual void vf_0x88();                     // 0x88
  virtual void vf_0x8c();                     // 0x8c
  virtual void DisableCollision();            // 0x90
  virtual void EnableCollision();             // 0x94
  virtual const void* GetEntity() const;      // 0x98
  virtual EGG::Vector3f& GetPosition();       // 0x9c
  virtual f32 GetCollisionDiameter() const;   // 0xa0
  virtual bool IsLodDisabled();               // 0xa4
  virtual bool IsMat1Shp1();                  // 0xa8
  virtual bool DoCalcShadowMtx();             // 0xac
  virtual u32 GetScnObjDrawOptionsIdx() const = 0; // 0xb0

  void loadAnimationByType(u16 idx, AnmType type);
  void linkAnimations(const char** names, const AnmType* types, s32 count,
                      const u8* blends);
  void startSoundLimited(u32 soundId, f32 volume);
  /// Builds the transform from the position, an up vector and a forward vector.
  void setUpAndForward(const EGG::Vector3f& up, const EGG::Vector3f& forward);

  u32 mType;                     // 0x04
  void* mModelDirector;          // 0x08
  void* mLodModelDirector;       // 0x0c
  void* mShadowDirector;         // 0x10
  void* mResFile;                // 0x14
  void* mSoundActor;             // 0x18
  ClipInfo* mClipInfo;           // 0x1c
  RouteController* mRoute;       // 0x20
  void* mEntity;                 // 0x24
  const char* mShadowResName;    // 0x28
  u16 mFlags;                    // 0x2c
  EGG::Vector3f mPosition;       // 0x30
  EGG::Vector3f mScale;          // 0x3c
  EGG::Vector3f mRotation;       // 0x48
  u8 _54[0x58 - 0x54];
  f32 mTransform[3][4];          // 0x58
  u16 mObjId;                    // 0x88
  const char* mResName;          // 0x8c
  u8 mLodFlags;                  // 0x90
  const char* mLodResName;       // 0x94
  u8 _98[3];
  bool mIsVisible;               // 0x9b
  u8 _9c[0xa0 - 0x9c];
  const KMP::Holder<GOBJ>& mGobj; // 0xa0
  u32 mHolderIdx;                // 0xa4
  bool _a8;
};

class ObjectCollidable : public Object {
public:
  explicit ObjectCollidable(const KMP::Holder<GOBJ>& gobj);
  ~ObjectCollidable() override {}

  void Init() override;
  void LoadCollision() override;
  void UpdateCollision() override;
  f32 GetCollisionDiameter() const override;
  u32 GetScnObjDrawOptionsIdx() const override;
  virtual ObjectCollision* GetCollision() const;    // 0xb4
  virtual void BeforeKartCollision();               // 0xb8
  virtual void BeforeItemCollision();               // 0xbc
  virtual u32 OnCollision(const void* kartPlayer, u32 reaction, u32 kartToObj); // 0xc0
  virtual u32 OnItemCollision(const void* kartPlayer, u32 reaction, u32 itemToObj,
                              const EGG::Vector3f& itemSpeed); // 0xc4
  virtual void OnWallCollision();                   // 0xc8
  virtual void OnNormalCollision();                 // 0xcc
  virtual void ProcessCollision();                  // 0xd0
  virtual const EGG::Vector3f& GetCollisionTranslation() const; // 0xd4
  virtual bool IsSolid() const;                     // 0xd8
  virtual void RegisterManagedObject();             // 0xdc
  virtual void InitEntity(f32 maxSpeed);            // 0xe0
  virtual void RegisterEntity(f32 radius, f32 maxSpeed); // 0xe4
  virtual const EGG::Vector3f& GetSolidityCenter() const; // 0xe8

  ObjectCollision* mCollision; // 0xac
};

/// Runs one pointer-to-member "enter" and "update" function per state.
template <typename T>
class StatePtmfTrigger {
public:
  struct Entry {
    u16 id;
    void (T::*onEnter)();
    void (T::*onUpdate)();
  };

  virtual ~StatePtmfTrigger() { delete[] mIds; }

  void calcState() {
    Entry* entry;
    if (mNextState >= 0) {
      mCurrentState = mNextState;
      mNextState = -1;
      mStateFrames = 0;
      entry = &mEntries[mIds[mCurrentState]];
      if (entry->onEnter) {
        (mSubject->*entry->onEnter)();
      }
    } else {
      mStateFrames++;
      entry = &mEntries[mIds[mCurrentState]];
    }
    if (entry->onUpdate) {
      (mSubject->*entry->onUpdate)();
    }
  }

  u16 mCurrentState; // 0x04
  s32 mNextState;    // 0x08
  u32 mStateFrames;  // 0x0c
  u16 mStateCount;   // 0x10
  u16* mIds;         // 0x14
  Entry* mEntries;   // 0x18
  T* mSubject;       // 0x1c
};
