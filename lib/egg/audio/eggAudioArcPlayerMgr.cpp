#include <rk_types.h>

extern "C" {
void DCFlushRange(void* addr, u32 nBytes);
u32 CNTGetLength(void* fileInfo);
bool DvdSoundArchive_LoadLabelStringData(void* dvdArc, void* buf, u32 size);
void* SoundArchivePlayer_GetSoundPlayer(void* player, u32 idx);
void SoundPlayer_StopAllSound(void* soundPlayer, s32 fadeFrames);
s32 SoundStartable_detail_HoldSound(void* startable, void* handle, u32 id, const void* startInfo);
}

namespace nw4r {
namespace snd {

class SoundHandle;

class SoundMemoryAllocatable {
public:
  virtual ~SoundMemoryAllocatable();
  virtual void* Alloc(u32 size) = 0;
};

class SoundHeap : public SoundMemoryAllocatable {
public:
  typedef void (*DisposeCallback)(void* mem, u32 size, void* userArg);
  void* Alloc(u32 size, DisposeCallback callback, void* callbackArg);
};

class SoundArchive {
public:
  static const u32 INVALID_ID = 0xFFFFFFFF;
  virtual ~SoundArchive();
  u32 ConvertLabelStringToSoundId(const char* label) const;

  u8 pad[0x104];
};

class DvdSoundArchive : public SoundArchive {
public:
  DvdSoundArchive();
  virtual ~DvdSoundArchive();
  bool Open(const char* filePath);
  void Close();
  bool LoadHeader(void* buffer, u32 size);

  u32 GetLabelStringDataSize() const { return mLabelStringDataSize; }
  u32 GetHeaderSize() const { return mHeaderSize; }

  u8 pad2[0x14];
  u32 mLabelStringDataSize; // 0x11C (0x128 in ArcPlayer)
  u32 pad3;                 // 0x120
  u32 mHeaderSize;          // 0x124 (0x130 in ArcPlayer)
  u8 pad4[0x64];            // total size 0x18C
};

class NandSoundArchive : public SoundArchive {
public:
  NandSoundArchive();
  virtual ~NandSoundArchive();
  bool Open(const char* filePath);
  void Close();
  bool LoadHeader(void* buffer, u32 size);
  bool LoadLabelStringData(void* buffer, u32 size);

  u32 GetLabelStringDataSize() const { return mLabelStringDataSize; }
  u32 GetHeaderSize() const { return mHeaderSize; }

  u8 pad2[0x14];
  u32 mLabelStringDataSize; // 0x11C (0x2B4 in ArcPlayer)
  u32 pad3;                 // 0x120
  u32 mHeaderSize;          // 0x124 (0x2BC in ArcPlayer)
  u8 pad4[0xB4];            // total size 0x1DC
};

class MemorySoundArchive : public SoundArchive {
public:
  MemorySoundArchive();
  virtual ~MemorySoundArchive();
  bool Setup(const void* buffer);
  void Shutdown();

  u8 pad2[0x48]; // total size 0x150
};

class SoundStartable {
public:
  struct StartInfo;
  enum StartResult { START_SUCCESS = 0 };

  virtual ~SoundStartable();
  StartResult detail_StartSound(SoundHandle* handle, u32 id,
                                const StartInfo* startInfo);
  StartResult detail_PrepareSound(SoundHandle* handle, u32 id,
                                  const StartInfo* startInfo);

  bool StartSound(SoundHandle* handle, u32 id) {
    return detail_StartSound(handle, id, NULL) == START_SUCCESS;
  }
  bool PrepareSound(SoundHandle* handle, u32 id) {
    return detail_PrepareSound(handle, id, NULL) == START_SUCCESS;
  }
  bool HoldSound(SoundHandle* handle, u32 id) {
    return SoundStartable_detail_HoldSound(this, handle, id, NULL) == 0;
  }
};

class SoundArchivePlayer {
public:
  bool Setup(const SoundArchive* arc, void* mramBuffer, u32 mramBufferSize,
             void* strmBuffer, u32 strmBufferSize);
  void Shutdown();
  void Update();
  bool IsAvailable() const;
  u32 GetRequiredMemSize(const SoundArchive* arc);
  u32 GetRequiredStrmBufferSize(const SoundArchive* arc);
  bool LoadGroup(u32 id, SoundMemoryAllocatable* allocater, u32 loadBlockSize);
  bool LoadGroup(const char* label, SoundMemoryAllocatable* allocater,
                 u32 loadBlockSize);

  u32 GetSoundPlayerCount() const { return mSoundPlayerCount; }
  SoundStartable* GetStartable() {
    return reinterpret_cast<SoundStartable*>(reinterpret_cast<u8*>(this) + 0xC);
  }

  u8 pad[0x30];
  u32 mSoundPlayerCount; // 0x30
};

} // namespace snd
} // namespace nw4r

namespace EGG {

class CntFile {
public:
  CntFile();
  virtual ~CntFile();
  void initThreading();
  bool spawnFileHandle(const char* path, void* cnt_handle);
  void close();
  s32 readData(void* buffer, s32 length, s32 offset);
  u32 getFileSize() { return CNTGetLength(mFileHnd); }

  u8 pad[0x38];
  u8 mFileHnd[0x10]; // 0x3C
  u8 pad2[0x64];     // total 0xB0 -> -0xd0 stack frame
};

class ArcPlayer {
public:
  enum SARC_STORAGE {
    SARC_STORAGE_NONE = 0,
    SARC_STORAGE_DVD = 1,
    SARC_STORAGE_NAND = 2,
    SARC_STORAGE_CNT = 3,
    SARC_STORAGE_MEM = 4,
  };

  ArcPlayer(nw4r::snd::SoundArchivePlayer* player, nw4r::snd::SoundHeap* heap);
  virtual ~ArcPlayer();

  virtual nw4r::snd::SoundArchivePlayer* openArchive(
      const char* path, nw4r::snd::SoundHeap* heap, SARC_STORAGE storage,
      void* handle);
  virtual nw4r::snd::SoundArchivePlayer* openDvdArchive(
      const char* path, nw4r::snd::SoundHeap* heap);
  virtual nw4r::snd::SoundArchivePlayer* openNandArchive(
      const char* path, nw4r::snd::SoundHeap* heap);
  virtual nw4r::snd::SoundArchivePlayer* openCntArchive(
      const char* path, void* handle, nw4r::snd::SoundHeap* heap);
  virtual nw4r::snd::SoundArchivePlayer* setupMemoryArchive(
      const void* binary, nw4r::snd::SoundHeap* heap);
  virtual nw4r::snd::SoundArchivePlayer* setupMemoryArchive(
      const void* binary, nw4r::snd::SoundHeap* heap, s32) {
    return setupMemoryArchive(binary, heap);
  }
  virtual void closeArchive();
  virtual bool loadGroup(unsigned int id, nw4r::snd::SoundHeap* heap,
                         u32 blockSize);
  virtual bool loadGroup(int id, nw4r::snd::SoundHeap* heap, u32 blockSize);
  virtual bool loadGroup(const char* name, nw4r::snd::SoundHeap* heap,
                         u32 blockSize);
  virtual void calc();

  virtual bool startSound(nw4r::snd::SoundHandle* handle, u32 id) {
    return mPlayer->GetStartable()->StartSound(handle, id);
  }
  virtual bool startSound(nw4r::snd::SoundHandle* handle, unsigned int id) {
    return mPlayer->GetStartable()->StartSound(handle, id);
  }
  virtual bool startSound(nw4r::snd::SoundHandle* handle, const char* name) {
    u32 id = nw4r::snd::SoundArchive::INVALID_ID;
    if (mArchive != NULL) {
      id = changeNameToId(name);
    }
    return mPlayer->GetStartable()->StartSound(handle, id);
  }

  virtual bool prepareSound(nw4r::snd::SoundHandle* handle, u32 id) {
    return mPlayer->GetStartable()->PrepareSound(handle, id);
  }
  virtual bool prepareSound(nw4r::snd::SoundHandle* handle, unsigned int id) {
    return mPlayer->GetStartable()->PrepareSound(handle, id);
  }
  virtual bool prepareSound(nw4r::snd::SoundHandle* handle, const char* name) {
    u32 id = nw4r::snd::SoundArchive::INVALID_ID;
    if (mArchive != NULL) {
      id = changeNameToId(name);
    }
    return mPlayer->GetStartable()->PrepareSound(handle, id);
  }

  virtual bool holdSound(nw4r::snd::SoundHandle* handle, u32 id) {
    return mPlayer->GetStartable()->HoldSound(handle, id);
  }
  virtual bool holdSound(nw4r::snd::SoundHandle* handle, unsigned int id) {
    return mPlayer->GetStartable()->HoldSound(handle, id);
  }
  virtual bool holdSound(nw4r::snd::SoundHandle* handle, const char* name) {
    u32 id = nw4r::snd::SoundArchive::INVALID_ID;
    if (mArchive != NULL) {
      id = changeNameToId(name);
    }
    return mPlayer->GetStartable()->HoldSound(handle, id);
  }

  bool setSteamBlocks(u32 numBlocks);
  void stopAllSound();

  u32 changeNameToId(const char* name) {
    return mArchive->ConvertLabelStringToSoundId(name);
  }

protected:
  bool mIsOpeningArchive;                            // 0x004
  bool mIsLoadingGroup;                              // 0x005
  nw4r::snd::SoundArchive* mArchive;                 // 0x008
  nw4r::snd::DvdSoundArchive mDvdSoundArchive;       // 0x00C
  nw4r::snd::NandSoundArchive mNandSoundArchive;     // 0x198
  nw4r::snd::MemorySoundArchive mMemorySoundArchive; // 0x374
  nw4r::snd::SoundArchivePlayer* mPlayer;            // 0x4C4
  nw4r::snd::SoundHeap* mSoundHeap;                  // 0x4C8
  SARC_STORAGE mStorage;                             // 0x4CC
  u32 mStreamBlocks;                                 // 0x4D0
  void* mpHeaderBuf;                                 // 0x4D4
};

ArcPlayer::ArcPlayer(nw4r::snd::SoundArchivePlayer* player,
                     nw4r::snd::SoundHeap* heap)
    : mIsOpeningArchive(false),
      mIsLoadingGroup(false),
      mArchive(NULL),
      mPlayer(player),
      mSoundHeap(heap),
      mStorage(SARC_STORAGE_NONE),
      mStreamBlocks(1) {}

ArcPlayer::~ArcPlayer() {}

bool ArcPlayer::setSteamBlocks(u32 numBlocks) {
  if (mArchive == NULL) {
    mStreamBlocks = numBlocks;
    return true;
  }
  return false;
}

nw4r::snd::SoundArchivePlayer* ArcPlayer::openArchive(
    const char* path, nw4r::snd::SoundHeap* heap, SARC_STORAGE storage,
    void* handle) {
  nw4r::snd::SoundArchivePlayer* archive = NULL;

  switch (storage) {
  case SARC_STORAGE_DVD:
    archive = openDvdArchive(path, heap);
    break;
  case SARC_STORAGE_NAND:
    archive = openNandArchive(path, heap);
    break;
  case SARC_STORAGE_CNT:
    archive = openCntArchive(path, handle, heap);
    break;
  default:
    break;
  }

  return archive;
}

nw4r::snd::SoundArchivePlayer* ArcPlayer::openDvdArchive(
    const char* path, nw4r::snd::SoundHeap* heap) {
  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mArchive != NULL) {
    return mPlayer;
  }

  mArchive = &mDvdSoundArchive;

  if (mDvdSoundArchive.Open(path)) {
    mIsOpeningArchive = true;

    u32 headerSize = mDvdSoundArchive.GetHeaderSize();
    mpHeaderBuf = heap->Alloc(headerSize, NULL, NULL);

    if (!mDvdSoundArchive.LoadHeader(mpHeaderBuf, headerSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    u32 setupSize = mPlayer->GetRequiredMemSize(mArchive);
    void* setupBuffer = heap->Alloc(setupSize, NULL, NULL);

    u32 strmSize = mStreamBlocks * mPlayer->GetRequiredStrmBufferSize(mArchive);
    void* strmBuffer = heap->Alloc(strmSize, NULL, NULL);

    if (!mPlayer->Setup(mArchive, setupBuffer, setupSize, strmBuffer,
                        strmSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    u32 stringSize = mDvdSoundArchive.GetLabelStringDataSize();
    void* stringBuffer = heap->Alloc(stringSize, NULL, NULL);
    DvdSoundArchive_LoadLabelStringData(&mDvdSoundArchive, stringBuffer, stringSize);

    mStorage = SARC_STORAGE_DVD;
    mIsOpeningArchive = false;
    return mPlayer;
  }

  return NULL;
}

nw4r::snd::SoundArchivePlayer* ArcPlayer::openNandArchive(
    const char* path, nw4r::snd::SoundHeap* heap) {
  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mArchive != NULL) {
    return mPlayer;
  }

  mArchive = &mNandSoundArchive;

  if (mNandSoundArchive.Open(path)) {
    mIsOpeningArchive = true;

    u32 headerSize = mNandSoundArchive.GetHeaderSize();
    void* headerBuffer = heap->Alloc(headerSize, NULL, NULL);

    if (!mNandSoundArchive.LoadHeader(headerBuffer, headerSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    u32 setupSize = mPlayer->GetRequiredMemSize(&mNandSoundArchive);
    void* setupBuffer = heap->Alloc(setupSize, NULL, NULL);

    u32 strmSize =
        mStreamBlocks * mPlayer->GetRequiredStrmBufferSize(&mNandSoundArchive);
    void* strmBuffer = heap->Alloc(strmSize, NULL, NULL);

    if (!mPlayer->Setup(&mNandSoundArchive, setupBuffer, setupSize, strmBuffer,
                        strmSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    u32 stringSize = mNandSoundArchive.GetLabelStringDataSize();
    void* stringBuffer = heap->Alloc(stringSize, NULL, NULL);
    mNandSoundArchive.LoadLabelStringData(stringBuffer, stringSize);

    mStorage = SARC_STORAGE_NAND;
    mIsOpeningArchive = false;
    return mPlayer;
  }

  return NULL;
}

nw4r::snd::SoundArchivePlayer* ArcPlayer::openCntArchive(
    const char* path, void* handle, nw4r::snd::SoundHeap* heap) {
  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mArchive != NULL) {
    return mPlayer;
  }

  CntFile f;
  f.initThreading();
  f.spawnFileHandle(path, handle);

  u32 fileSize = f.getFileSize();
  void* buffer = heap->Alloc(fileSize, NULL, NULL);

  f.readData(buffer, fileSize, 0);
  DCFlushRange(buffer, fileSize);
  f.close();

  mArchive = &mMemorySoundArchive;

  if (mMemorySoundArchive.Setup(buffer)) {
    mIsOpeningArchive = true;

    u32 mramSize = mPlayer->GetRequiredMemSize(&mMemorySoundArchive);
    void* mramBuffer = heap->Alloc(mramSize, NULL, NULL);

    u32 strmSize =
        mStreamBlocks * mPlayer->GetRequiredStrmBufferSize(&mMemorySoundArchive);
    void* strmBuffer = heap->Alloc(strmSize, NULL, NULL);

    if (!mPlayer->Setup(&mMemorySoundArchive, mramBuffer, mramSize, strmBuffer,
                        strmSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    mStorage = SARC_STORAGE_CNT;
    mIsOpeningArchive = false;
    return mPlayer;
  }

  return NULL;
}

nw4r::snd::SoundArchivePlayer* ArcPlayer::setupMemoryArchive(
    const void* binary, nw4r::snd::SoundHeap* heap) {
  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mArchive != NULL) {
    return mPlayer;
  }

  mArchive = &mMemorySoundArchive;

  if (mMemorySoundArchive.Setup(binary)) {
    mIsOpeningArchive = true;

    u32 mramSize = mPlayer->GetRequiredMemSize(&mMemorySoundArchive);
    void* mramBuffer = heap->Alloc(mramSize, NULL, NULL);

    u32 strmSize =
        mStreamBlocks * mPlayer->GetRequiredStrmBufferSize(&mMemorySoundArchive);
    void* strmBuffer = heap->Alloc(strmSize, NULL, NULL);

    if (!mPlayer->Setup(&mMemorySoundArchive, mramBuffer, mramSize, strmBuffer,
                        strmSize)) {
      mIsOpeningArchive = false;
      return NULL;
    }

    mStorage = SARC_STORAGE_MEM;
    mIsOpeningArchive = false;
    return mPlayer;
  }

  return NULL;
}

void ArcPlayer::closeArchive() {
  if (mArchive == NULL) {
    return;
  }

  switch (mStorage) {
  case SARC_STORAGE_DVD:
    mDvdSoundArchive.Close();
    break;
  case SARC_STORAGE_NAND:
    mNandSoundArchive.Close();
    break;
  case SARC_STORAGE_CNT:
  case SARC_STORAGE_MEM:
    mMemorySoundArchive.Shutdown();
    break;
  default:
    break;
  }

  mPlayer->Shutdown();
  mStorage = SARC_STORAGE_NONE;
  mArchive = NULL;
}

bool ArcPlayer::loadGroup(unsigned int id, nw4r::snd::SoundHeap* heap,
                          u32 blockSize) {
  if (mStorage == SARC_STORAGE_NAND || mStorage == SARC_STORAGE_CNT) {
    return true;
  }

  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mIsOpeningArchive) {
    return false;
  }

  if (!mPlayer->IsAvailable()) {
    return false;
  }

  mIsLoadingGroup = true;
  u32 result = mPlayer->LoadGroup(static_cast<u32>(id), heap, blockSize);
  mIsLoadingGroup = false;

  return result != 0;
}

bool ArcPlayer::loadGroup(int id, nw4r::snd::SoundHeap* heap, u32 blockSize) {
  if (mStorage == SARC_STORAGE_NAND || mStorage == SARC_STORAGE_CNT) {
    return true;
  }

  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mIsOpeningArchive) {
    return false;
  }

  if (!mPlayer->IsAvailable()) {
    return false;
  }

  mIsLoadingGroup = true;
  u32 result = mPlayer->LoadGroup(static_cast<u32>(id), heap, blockSize);
  mIsLoadingGroup = false;

  return result != 0;
}

bool ArcPlayer::loadGroup(const char* name, nw4r::snd::SoundHeap* heap,
                          u32 blockSize) {
  if (mStorage == SARC_STORAGE_NAND || mStorage == SARC_STORAGE_CNT) {
    return true;
  }

  if (heap == NULL) {
    heap = mSoundHeap;
  }

  if (mIsOpeningArchive) {
    return false;
  }

  if (!mPlayer->IsAvailable()) {
    return false;
  }

  mIsLoadingGroup = true;
  bool success = mPlayer->LoadGroup(name, heap, blockSize) != 0;
  mIsLoadingGroup = false;

  return success;
}

void ArcPlayer::calc() {
  if (mIsOpeningArchive) {
    return;
  }
  mPlayer->Update();
}

void ArcPlayer::stopAllSound() {
  for (u32 i = 0; i < mPlayer->GetSoundPlayerCount(); i++) {
    SoundPlayer_StopAllSound(SoundArchivePlayer_GetSoundPlayer(mPlayer, i), 0);
  }
}

} // namespace EGG
