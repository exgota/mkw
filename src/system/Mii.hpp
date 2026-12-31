#pragma once

#include <string.h>

#include <egg/core/eggHeap.hpp>
#include <rvl/rfl.h>

#include <rk_types.h>

namespace nw4r {
namespace g3d {
class ScnRfl;
} // namespace g3d
} // namespace nw4r

namespace System {

class RawMii {
public:
  void reset() { memset(mBuffer, 0, sizeof(mBuffer)); }

private:
  u8 mBuffer[0x4c];
};

struct MiiId {
  u8 _00[0x8 - 0x0];
};

//! @brief One Mii and where the face library finds its data.
// Layout and some names from Pulsar and mkw-sp (MIT, Copyright (c) 2021-2023
// Pablo Stebler).
class Mii {
public:
  enum Type {
    TYPE_OFFICIAL,         //!< In the Mii Channel.
    TYPE_PLAYER,           //!< Received from another console.
    TYPE_CONTROLLER,       //!< Saved on a Wii Remote.
    TYPE_DEFAULT,          //!< One of the six guest Miis.
    TYPE_HIDDEN,           //!< Travelled here from another console.
    TYPE_RANDOM,           //!< Generated.
    TYPE_STORE_DATA,       //!< From a save file or a ghost.
  };

  enum Weight { WEIGHT_MIDDLE, WEIGHT_LIGHT, WEIGHT_HEAVY };

  Mii(s32 type) { init(type); }
  virtual ~Mii() {}                               // [vt+0x08]

  void init(s32 type);
  s32 calcWeight(s32 height, s32 build) const;

  //! @brief Look up the Mii at `index` of the database for its type.
  //! @param[in] owner Controller channel or player ID, for the types that have
  //! one.
  void load(u16 index, s32 owner);
  void setStoreData(const RFLStoreData* data);
  bool getStoreData(RFLStoreData* data) const;

  bool getSource(u16 index, s32 owner, s32 type, RFLMiddleDB** db,
                 RFLDataSource* source, u16* dbIndex) const;

  //! @brief Create a head model.
  //! @param[in] other Model to copy the head from, or null to build it.
  nw4r::g3d::ScnRfl* createModel(void* allocator, u32 resolution,
                                 u32 expressionFlags, nw4r::g3d::ScnRfl* other,
                                 u32 userDataSize);
  nw4r::g3d::ScnRfl* setupModel(nw4r::g3d::ScnRfl* model,
                                nw4r::g3d::ScnRfl* other);
  bool makeIcon(void* buffer, u32 expression, const RFLIconSetting* setting);
  static u32 getIconSize(const RFLIconSetting* setting);

  bool isSame(const RFLStoreData* other) const;
  bool isSame(const Mii& other) const;

  bool getCreateId(RFLCreateID* id) const {
    if (mIsLoaded) {
      *id = mInfo.createID;
      return true;
    }
    return false;
  }

  s32 mType;                                      // [this+0x04]
  u8 mIndex;                                      // [this+0x08]
  s8 mOwner;                                      // [this+0x09]
  RFLDataSource mSource;                          // [this+0x0c]
  RFLStoreData mStoreData;                        // [this+0x10]
  RFLMiddleDB* mDatabase;                         // [this+0x5c]
  GXColor mFavoriteColor;                         // [this+0x60]
  u32 mFavoriteColorId;                           // [this+0x64]
  RFLAdditionalInfo mInfo;                        // [this+0x68]
  bool mIsLoaded;                                 // [this+0xa4]
  bool mIsGuest;                                  // [this+0xa5]
  bool mIsShown;                                  // [this+0xa6]
  s32 mWeight;                                    // [this+0xa8]
  u8 _ac;
  u8 _ad;
  // Generated Mii to show instead when the player turned off other Miis.
  s8 mReplacementIndex;                           // [this+0xae]
  RFLMiddleDB* mReplacementDatabase;              // [this+0xb0]
  RFLDataSource mReplacementSource;               // [this+0xb4]
};
static_assert(sizeof(Mii) == 0xb8);

} // namespace System
