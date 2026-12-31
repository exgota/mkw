#pragma once

#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>

namespace EGG {
class Heap;
}

namespace System {

//! Adds the channels that come with the game to the Wii Menu.
class ChannelInstaller {
public:
  enum Channel {
    CHANNEL_MARIO_KART,
    CHANNEL_COUNT = 4,
  };

  enum State {
    STATE_INSTALLED,
    STATE_CAN_INSTALL,
    STATE_NO_FREE_BLOCKS,
    STATE_NO_FREE_INODES,
    STATE_NO_FREE_SYSTEM_BLOCKS,
    STATE_ERROR,
  };

  static ChannelInstaller* createInstance();
  static void destroyInstance();

  void init(EGG::Heap* heap);
  //! Returns false if the installer is not on the disc.
  bool getRequiredSpace(u16 channel, u16* blocks, u16* inodes); // 80510670
  void reportInstallStatus(s32 channel);

  void installChannel(s32 channel, u16 argument); // 805107d0, does not return
  //! Leaves the game for another title of the console. Does not return.
  void launchTitleOrDisk(s32 title, u16 argument, const char* text); // 8051088c

  State getState(s32 channel) const { return mStates[channel]; }

  static ChannelInstaller* sInstance; // 809bd6e0

private:
  EGG::TDisposer<ChannelInstaller> mDisposer; // 0x00

public:
  struct ArchiveWrapper {
    ArchiveWrapper(u8* buf) : data(buf) {}
    virtual ~ArchiveWrapper();
    u8* data;
  };

  virtual ~ChannelInstaller(); // vptr at 0x10

private:
  ArchiveWrapper* mArchive;     // 0x14
  u8 mDiskId[0x50];             // 0x18
  State mStates[CHANNEL_COUNT]; // 0x68
  u32 _78;                      // 0x78
};
static_assert(sizeof(ChannelInstaller) == 0x7c);

} // namespace System
