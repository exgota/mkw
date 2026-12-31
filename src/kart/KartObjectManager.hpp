#pragma once

#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>

#include "KartObjectProxy.hpp"

namespace Kart {

//! One racer: the entry point to all of its kart components.
class KartObject : public KartObjectProxy {
public:
  //! -1 unless the racer is out of bounds and the screen is being wiped.
  s32 getOobWipeState() const;
  bool isHitByPow() const { return mSub->mUnk10->mIsHitByPow; }

private:
  // TODO: use the real classes once they have names.
  struct SubUnk10 {
    u8 _000[0x154];
    bool mIsHitByPow; // 0x154
  };
  struct Sub {
    u8 _00[0x10];
    SubUnk10* mUnk10; // 0x10
  };

  u8 _0c[0x10 - 0x0c];
  Sub* mSub; // 0x10
};

//! Owns every racer of the current race.
class KartObjectManager : public EGG::Disposer {
public:
  static KartObjectManager* createInstance();
  static void destroyInstance();

  KartObjectManager();
  virtual ~KartObjectManager();

  void init();
  void update();
  KartObject* getObject(s32 playerId);

  inline u8 getCount() const { return mCount; }
  inline u32 getFlags() const { return mFlags; }
  inline KartObject* getFirstLocal() const { return mFirstLocal; }

  static KartObjectManager* spInstance;

private:
  EGG::TDisposer<KartObjectManager> mDisposer; // 0x10
  KartObject** mObjects;                       // 0x20
  u8 mCount;                                   // 0x24
  u8 _25[3];
  u32 mFlags;                                  // 0x28
  u8* _2c;                                     // 0x2c
  u8* _30;                                     // 0x30
  KartObject* mFirstLocal;                     // 0x34
};
static_assert(sizeof(KartObjectManager) == 0x38);

} // namespace Kart
