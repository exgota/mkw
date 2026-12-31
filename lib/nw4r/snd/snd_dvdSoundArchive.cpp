#pragma explicit_zero_data on
extern "C" {
void CanAsync__Q34nw4r2ut19DvdLockedFileStreamCFv(...);
void CanCancel__Q34nw4r2ut13DvdFileStreamCFv(...);
void CanRead__Q34nw4r2ut13DvdFileStreamCFv(...);
void CanSeek__Q34nw4r2ut13DvdFileStreamCFv(...);
void CanWrite__Q34nw4r2ut13DvdFileStreamCFv(...);
void CancelAsync__Q34nw4r2ut13DvdFileStreamFPFlPQ34nw4r2ut8IOStreamPv_vPv(...);
void Cancel__Q34nw4r2ut19DvdLockedFileStreamFv(...);
void Close__Q34nw4r2ut19DvdLockedFileStreamFv(...);
void DvdFileStream__ct(...);
void GetBufferAlign__Q34nw4r2ut13DvdFileStreamCFv(...);
void GetOffsetAlign__Q34nw4r2ut13DvdFileStreamCFv(...);
void GetRuntimeTypeInfo__Q34nw4r2ut19DvdLockedFileStreamCFv(...);
void GetSizeAlign__Q34nw4r2ut13DvdFileStreamCFv(...);
void IsBusy__Q34nw4r2ut13DvdFileStreamCFv(...);
void PeekAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv(...);
void Peek__Q34nw4r2ut19DvdLockedFileStreamFPvUl(...);
void ReadAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv(...);
void WriteAsync__Q34nw4r2ut8IOStreamFPCvUlPFlPQ34nw4r2ut8IOStreamPv_vPv(...);
void Write__Q34nw4r2ut8IOStreamFPCvUl(...);
void lbl_800914E0(...);
void lbl_80091620(...);
void lbl_80091630(...);
void lbl_80091660(...);
void* __vt__Q44nw4r3snd15DvdSoundArchive13DvdFileStream[26] __attribute__((aligned(8))) = {0, 0, (void*)GetRuntimeTypeInfo__Q34nw4r2ut19DvdLockedFileStreamCFv, (void*)lbl_80091660, (void*)Close__Q34nw4r2ut19DvdLockedFileStreamFv, (void*)DvdFileStream__ct, (void*)ReadAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv, (void*)Write__Q34nw4r2ut8IOStreamFPCvUl, (void*)WriteAsync__Q34nw4r2ut8IOStreamFPCvUlPFlPQ34nw4r2ut8IOStreamPv_vPv, (void*)IsBusy__Q34nw4r2ut13DvdFileStreamCFv, (void*)CanAsync__Q34nw4r2ut19DvdLockedFileStreamCFv, (void*)CanRead__Q34nw4r2ut13DvdFileStreamCFv, (void*)CanWrite__Q34nw4r2ut13DvdFileStreamCFv, (void*)GetOffsetAlign__Q34nw4r2ut13DvdFileStreamCFv, (void*)GetSizeAlign__Q34nw4r2ut13DvdFileStreamCFv, (void*)GetBufferAlign__Q34nw4r2ut13DvdFileStreamCFv, (void*)lbl_80091620, (void*)lbl_800914E0, (void*)Cancel__Q34nw4r2ut19DvdLockedFileStreamFv, (void*)CancelAsync__Q34nw4r2ut13DvdFileStreamFPFlPQ34nw4r2ut8IOStreamPv_vPv, (void*)CanSeek__Q34nw4r2ut13DvdFileStreamCFv, (void*)CanCancel__Q34nw4r2ut13DvdFileStreamCFv, (void*)lbl_80091630, (void*)Peek__Q34nw4r2ut19DvdLockedFileStreamFPvUl, (void*)PeekAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv, 0};
}
#pragma explicit_zero_data reset

#include <string.h>
#include <rvl/dvd/dvdFs.h>

#include <nw4r/ut/utInlines.hpp>
#include <nw4r/ut/ut_dvdLockedFileStream.hpp>

#include "snd_dvdSoundArchive.hpp"

inline void* operator new(size_t, void* p) { return p; }

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/snd/snd_DvdSoundArchive.cpp
// Credit: kiwi515
// Credit: GibHaltmannKill

namespace nw4r {
namespace snd {

class DvdSoundArchive::DvdFileStream : public ut::DvdLockedFileStream {
public:
  DvdFileStream(const DVDFileInfo* pFileInfo, u32 offset, u32 size);
  DvdFileStream(s32 entrynum, u32 offset, u32 size);

  virtual int Read(void* pDst, u32 size);
  virtual void Seek(s32 offset, u32 origin);
  virtual u32 Tell() const;
  virtual u32 GetSize() const;

private:
  s32 mOffset; // 0x70
  s32 mSize;   // 0x74
};

// Symbol: __ct__Q34nw4r3snd15DvdSoundArchiveFv
// PAL: 0x80090fc0..0x80091010
DvdSoundArchive::DvdSoundArchive() : mOpenFlag(false) {}

// Symbol: __dt__Q34nw4r3snd15DvdSoundArchiveFv
// PAL: 0x80091010..0x80091090
DvdSoundArchive::~DvdSoundArchive() { Close(); }

inline bool DvdSoundArchive::Open(s32 entrynum) {
  if (!DVDFastOpen(entrynum, &mFileInfo)) {
    return false;
  }

  mOpenFlag = true;

  if (!LoadFileHeader()) {
    return false;
  }

  return true;
}

// Symbol: Open__Q34nw4r3snd15DvdSoundArchiveFPCc
// PAL: 0x80091090..0x800911d0
bool DvdSoundArchive::Open(const char* path) {
  s32 entrynum = DVDConvertPathToEntrynum(path);
  if (entrynum < 0) {
    return false;
  }

  if (!Open(entrynum)) {
    return false;
  }

  char extRoot[0x100];
  for (int i = strlen(path) - 1; i >= 0; i--) {
    if (path[i] == '/' || path[i] == '\\') {
      strncpy(extRoot, path, i);
      extRoot[i] = '\0';
      SetExternalFileRoot(extRoot);
      break;
    }
  }

  return true;
}

// Symbol: Close__Q34nw4r3snd15DvdSoundArchiveFv
// PAL: 0x800911d0..0x80091210
void DvdSoundArchive::Close() {
  DVDClose(&mFileInfo);
  mOpenFlag = false;
  SoundArchive::Shutdown();
}

// Symbol: OpenStream__Q34nw4r3snd15DvdSoundArchiveCFPviUlUl
// PAL: 0x80091210..0x800912c0
void* DvdSoundArchive::OpenStream(void* buf, int size, u32 offset,
                                  u32 limit) const {
  if (!mOpenFlag) {
    return NULL;
  }

  if (size < sizeof(DvdFileStream)) {
    return NULL;
  }

  return new (buf) DvdFileStream(&mFileInfo, offset, limit);
}

// Symbol: OpenExtStream__Q34nw4r3snd15DvdSoundArchiveCFPviPCcUlUl
// PAL: 0x800912c0..0x80091380
void* DvdSoundArchive::OpenExtStream(void* buf, int size, const char* path,
                                     u32 offset, u32 limit) const {
  if (!mOpenFlag) {
    return NULL;
  }

  if (size < sizeof(DvdFileStream)) {
    return NULL;
  }

  s32 entrynum = DVDConvertPathToEntrynum(path);
  if (entrynum < 0) {
    return NULL;
  }

  return new (buf) DvdFileStream(entrynum, offset, limit);
}

// Symbol: detail_GetRequiredStreamBufferSize__Q34nw4r3snd15DvdSoundArchiveCFv
// PAL: 0x80091380..0x80091390
int DvdSoundArchive::detail_GetRequiredStreamBufferSize() const {
  return sizeof(DvdFileStream);
}

inline bool DvdSoundArchive::LoadFileHeader() {
  u8 headerArea[0x68];

  static const u32 headerAlignSize = 0x40;
  void* pFile = reinterpret_cast<void*>(
      ut::RoundUp(reinterpret_cast<u32>(headerArea), 32));

  s32 bytesRead = DVDReadPrio(&mFileInfo, pFile, headerAlignSize, 0, 2);
  if (bytesRead != headerAlignSize) {
    return false;
  }

  mFileReader.Init(pFile);
  Setup(&mFileReader);

  return true;
}

// Symbol: LoadHeader__Q34nw4r3snd15DvdSoundArchiveFPvUl
// PAL: 0x80091390..0x80091420
bool DvdSoundArchive::LoadHeader(void* buf, u32 size) {
  u32 infoSize = mFileReader.GetInfoChunkSize();
  s32 infoOffset = mFileReader.GetInfoChunkOffset();

  if (size < infoSize) {
    return false;
  }

  s32 bytesRead = DVDReadPrio(&mFileInfo, buf, infoSize, infoOffset, 2);
  if (bytesRead != infoSize) {
    return false;
  }

  mFileReader.SetInfoChunk(buf, infoSize);
  return true;
}

inline DvdSoundArchive::DvdFileStream::DvdFileStream(
    const DVDFileInfo* pFileInfo, u32 offset, u32 size)
    : ut::DvdLockedFileStream(pFileInfo, false),
      mOffset(offset),
      mSize(size) {
  ut::DvdFileStream::Seek(mOffset, 0);
}

inline DvdSoundArchive::DvdFileStream::DvdFileStream(s32 entrynum, u32 offset,
                                                     u32 size)
    : ut::DvdLockedFileStream(entrynum),
      mOffset(offset),
      mSize(size) {
  ut::DvdFileStream::Seek(mOffset, 0);
}

} // namespace snd
} // namespace nw4r
