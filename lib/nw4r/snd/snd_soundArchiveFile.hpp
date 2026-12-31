#pragma once

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/snd/snd_SoundArchiveFile.h
// Credit: GibHaltmannKill

#include <rk_types.h>
#include <decomp.h>

namespace nw4r {
namespace snd {
namespace detail {

class SoundArchiveFileReader {

public:
  SoundArchiveFileReader();

  void Init(const void* pSoundArchiveData);
  void SetInfoChunk(const void* pInfoChunk, u32 size);

  u32 GetInfoChunkOffset() const { return mInfoChunkOffset; }
  u32 GetInfoChunkSize() const { return mInfoChunkSize; }

private:
  char _unk00[0x18];
  u32 mInfoChunkOffset; // 0x18
  u32 mInfoChunkSize;   // 0x1c
  char _unk20[8];
  void* _unk28;
  void* _unk2c;
  void* _unk30;
  void* _unk34;
  void* _unk38;
  void* _unk3c;
  void* _unk40;
};

} // namespace detail
} // namespace snd
} // namespace nw4r
