#pragma once

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/snd/snd_SoundArchive.h
// Credit: GibHaltmannKill

#include <rk_types.h>
#include <decomp.h>

namespace nw4r {
namespace snd {

namespace detail {
class SoundArchiveFileReader;
}

class SoundArchive {
public:
  struct SoundInfo {
    u32 fileId;
    u8 pad[0x1C];
  };

  struct SeqSoundInfo {
    u32 dataOffset;
    u32 bankId;
    u8 pad[0xC];
  };

  struct BankInfo {
    u32 fileId;
  };

  virtual ~SoundArchive();                                          // 0x8
  virtual const void* detail_GetFileAddress(u32) const = 0;         // 0xc
  virtual const void* detail_GetWaveDataFileAddress(u32) const = 0; // 0x10
  virtual int detail_GetRequiredStreamBufferSize() const = 0;       // 0x14
  virtual void* OpenStream(void*, int, u32, u32) const = 0;         // 0x18
  virtual void* OpenExtStream(void*, int, const char*, u32,
                              u32) const = 0; // 0x1c

  void* mFileReader;             // 0x4
  char mExternalFileRoot[0x100]; // 0x8

public:
  SoundArchive();

  // PAL: 0x8009dea0
  void Shutdown();
  void Setup(detail::SoundArchiveFileReader* pFileReader);
  void SetExternalFileRoot(const char* pExtFileRoot);

  s32 GetSoundType(u32 soundId) const;
  bool ReadSoundInfo(u32 soundId, SoundInfo* info) const;
  bool ReadSeqSoundInfo(u32 soundId, SeqSoundInfo* info) const;
  bool ReadBankInfo(u32 bankId, BankInfo* info) const;
  u32 detail_GetFileCount() const;
};

} // namespace snd
} // namespace nw4r
