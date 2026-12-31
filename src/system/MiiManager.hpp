#pragma once

#include <egg/core/eggDisposer.hpp>
#include <rk_common.h>
#include <rvl/rfl.h>
#include <util/Random.hpp>

namespace System {

class Mii;

//! @brief Rules for MiiManager::createRandom, and the Miis it already used.
// Field meanings from Pulsar.
class MiiRandomParam {
public:
  enum { MASK_SIZE = 0xd };

  MiiRandomParam() {
    init(100, false, true, false, false, RFLSex_All, false);
    reset();
  }
  virtual ~MiiRandomParam() {}                     // [vt+0x08]

  void init(u16 officialChance, bool isUnique, bool allowPlayerMiis,
            bool allowNone, bool preferFavorites, s32 sex, bool isGame);
  void set(u16 officialChance, bool isUnique, bool allowPlayerMiis,
           bool allowNone, bool preferFavorites, s32 sex, bool isGame);
  void reset();

  void split(u16 index, u8* byte, u8* bit) const;
  bool isUsed(const u8* mask, u16 index) const;
  u16 count(const u8* mask) const;
  void use(u8* mask, u16 index);
  void release(u8* mask, u16 index);

  //! Chance in percent that a Mii of this console is tried first.
  u16 mOfficialChance;                            // [this+0x04]
  bool mIsUnique;                                 // [this+0x06]
  bool mAllowPlayerMiis;                          // [this+0x07]
  bool mAllowNone;                                // [this+0x08]
  bool mPreferFavorites;                          // [this+0x09]
  s32 mSex;                                       // [this+0x0c]
  bool mIsGame;                                   // [this+0x10]
  u8 mOfficialMask[MASK_SIZE];                    // [this+0x11]
  u8 mHiddenMasks[2][MASK_SIZE];                  // [this+0x1e]
  u8 mRandomMasks[3][MASK_SIZE];                  // [this+0x38]
};
static_assert(sizeof(MiiRandomParam) == 0x60);

//! @brief Weights of the three groups of generated Miis, and the used ones.
class MiiGroupParam {
public:
  enum { MASK_SIZE = 0xd };

  MiiGroupParam() {
    init(1, 1, 1, 1);
    reset();
  }
  virtual ~MiiGroupParam() {}                     // [vt+0x08]

  void init(u16 weight0, u16 weight1, u16 weight2, u8 _32);
  void reset();

  void split(u16 index, u8* byte, u8* bit) const;
  bool isUsed(const u8* mask, u16 index) const;
  u16 count(const u8* mask) const;
  void use(u8* mask, u16 index);
  void release(u8* mask, u16 index);

  u8 mMasks[3][MASK_SIZE];                        // [this+0x04]
  u16 mWeights[3];                                // [this+0x2c]
  u8 _32;
};
static_assert(sizeof(MiiGroupParam) == 0x34);

class MiiManager {
private:
  EGG::TDisposer<MiiManager> mDisposer;           // [this+0x000]

  // The vtable pointer is at [this+0x010].
public:
  //! @brief Generated Miis of one sex.
  class RandomDatabase {
  public:
    enum { DATABASE_COUNT = 1 };

    RandomDatabase() : _20(-1) {}
    virtual ~RandomDatabase() {}                  // [vt+0x08]

    void init(EGG::Heap* heap);
    void update(s32 idx);
    void getMii(s32 index, u16* dbIndex, RFLMiddleDB** db);

    void* mBuffers[DATABASE_COUNT];               // [this+0x04]
    RFLMiddleDB mDatabases[DATABASE_COUNT];       // [this+0x08]
    s16 _20;
  };

  enum Status {
    STATUS_OK,
    STATUS_ERROR,
    STATUS_BROKEN,
    STATUS_NO_RESOURCE,
  };

  enum { CONTROLLER_COUNT = 4 };

  static MiiManager* spInstance;

  static MiiManager* createInstance();
  static void destroyInstance();

  MiiManager();
  virtual ~MiiManager();                          // [vt+0x08]

  void init(EGG::Heap* heap);
  void updateRandomReplacements();
  void getReplacement(u32 sex, u16 index, u16* dbIndex, RFLMiddleDB** db);
  static bool isLicenseMii(const RFLCreateID* id);

  void findOfficialMiis();
  void updateRandomMiis();
  RFLMiddleDB* getStoreDatabase();
  u16 setStoreMii(const RFLStoreData* data);

  static bool getStoreData(RFLStoreData* data, const RFLCreateID* id);
  static bool search(const RFLCreateID* id, RFLDataSource* source, u16* index);
  static s32 getStatus();
  //! @return 0 for a Mii of this console, 1 for a guest, -1 for none.
  static s32 getKind(const RFLCreateID* id);
  static bool areMiisShown();

  // The heap of the current scene is used if `heap` is null.
  Mii* createPlayer(s32 playerId, EGG::Heap* heap);
  Mii* create(const RFLCreateID* id, EGG::Heap* heap);
  Mii* createOfficial(s32 idx, EGG::Heap* heap);
  Mii* createOfficial(const RFLCreateID* id, EGG::Heap* heap);
  Mii* createDefault(u16 index, EGG::Heap* heap);
  Mii* createDefault(const RFLCreateID* id, EGG::Heap* heap);
  Mii* createOfficial(EGG::Heap* heap, MiiRandomParam* param,
                      Util::Random* random, const s16* indices, u32 count);
  Mii* createHidden(EGG::Heap* heap, MiiRandomParam* param,
                    Util::Random* random);
  Mii* createGenerated(EGG::Heap* heap, MiiRandomParam* param,
                       Util::Random* random);
  Mii* createRandom(MiiRandomParam* param, Util::Random* random,
                    EGG::Heap* heap);
  Mii* createGenerated(u32 weight0, u32 weight1, u32 weight2,
                       Util::Random* random, EGG::Heap* heap);
  Mii* createGenerated(MiiGroupParam* param, Util::Random* random,
                       EGG::Heap* heap);
  Mii* create(const RFLStoreData* data, EGG::Heap* heap);
  Mii* createController(s32 chan, u16 index, EGG::Heap* heap);
  Mii* createPlayer(s32 playerId, u16 index, EGG::Heap* heap);

  void loadController(s32 chan);
  s32 calcController();

  static void writePacket(void* packet, const Mii* mii, u16 slot);
  bool readPacket(const void* info, u16 aid, u32 slot);
  bool readPacket(RFLStoreData* data, const void* info, u16 aid, u32 slot);

  void* mWorkBuffer;                              // [this+0x014]
  void* mResource;                                // [this+0x018]
  u32 mResourceSize;                              // [this+0x01c]
  void* mHiddenBuffers[2];                        // [this+0x020]
  void* mRandomBuffers[3];                        // [this+0x028]
  void* mStoreBuffer;                             // [this+0x034]
  void* mPlayerBuffers[MAX_PLAYER_COUNT];         // [this+0x038]
  RFLMiddleDB mHiddenDatabases[2];                // [this+0x068]
  RFLMiddleDB mRandomDatabases[3];                // [this+0x098]
  RFLMiddleDB mStoreDatabase;                     // [this+0x0e0]
  RFLMiddleDB mPlayerDatabases[MAX_PLAYER_COUNT]; // [this+0x0f8]
  RandomDatabase mReplacements[2];                // [this+0x218]
  u8 mHiddenCounts[2];                            // [this+0x260]
  u8 _262;
  bool mIsReady;                                  // [this+0x263]
  bool mAreRandomMiisReady;                       // [this+0x264]
  bool mForceShown;                               // [this+0x265]
  s32 mStatus;                                    // [this+0x268]
  EGG::Heap* mHeap;                               // [this+0x26c]
  s8 mOfficialIndices[RFL_DATABASE_SIZE];         // [this+0x270]
  u8 mOfficialCount;                              // [this+0x2d4]
  s32 mControllerStates[CONTROLLER_COUNT];        // [this+0x2d8]
  u8 _2e8[CONTROLLER_COUNT];
  Util::Random mRandom;                           // [this+0x2f0]
};
static_assert(sizeof(MiiManager) == 0x308);

} // namespace System
