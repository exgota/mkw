#include <system/ChannelInstaller.hpp>

struct ChannelPackageInfo {
  const char* wad;
  const unsigned short* title;
  unsigned int reserved0;
  unsigned int reserved1;
};

struct SectionMgrStub {
  unsigned char _00[0x94];
  void* mSystemBMG; // 0x94
};

extern "C" {
extern void* sInstance__Q26System13SystemManager;
extern SectionMgrStub* sInstance__Q22UI10SectionMgr;
extern u32 OSLaunchNoReturnFlag;

extern ChannelPackageInfo lbl_1_data_0[];
extern const char* lbl_1_data_20;
extern const char* lbl_1_data_24;

extern const u64 lbl_1_rodata_0[];
extern const u16 lbl_1_rodata_20[];
extern const u16 lbl_1_rodata_28[];
extern const char lbl_1_rodata_A8[];

const char* SystemManager_getRegionCode(void* sysMgr);
void DVDGenerateDiskID(void* outId, const char* game, const char* company, u8 diskNum, u8 version);
unsigned char* ripFromDisc__Q26System13SystemManagerFPCcPQ23EGG4HeapbPUl(const char* path,
                                                                        void* heap,
                                                                        bool allocFromHead,
                                                                        u32* outSize);
void OSReport(const char* fmt, ...);
int OSIsTitleInstalled(u64 titleId);
s32 OSCheckInstall(int, u32 blocks, u32 inodes, u32* outAnswer);
void VISetBlack(int black);
void VIFlush(void);
void VIWaitForRetrace(void);
const u16* getMessage__Q22UI15SystemBMGHolderFUl(void* bmg, unsigned long msgId);
void OSLaunchInstaller(u32 arg, const u16* title, ChannelPackageInfo* info);
unsigned long strlen(const char* str);
u32 NETCalcCRC32(const char* str, unsigned long len);
void OSLaunchTitlel(u64 titleId, u32 arg, ...);
void OSLaunchDiskl(void* diskId, u32 arg, ...);
}

System::ChannelInstaller* System::ChannelInstaller::sInstance;

// 0x805103B4
extern "C" bool fn_1_0(const u32* a, const u32* b) {
  return a[1] != b[1];
}

// 0x805103D0
template <>
EGG::TDisposer<System::ChannelInstaller>::~TDisposer() {
  System::ChannelInstaller::destroyInstance();
}

namespace System {

// 0x80510468
ChannelInstaller* ChannelInstaller::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new ChannelInstaller();
  }
  return sInstance;
}

// 0x805104DC
void ChannelInstaller::destroyInstance() {
  if (sInstance != nullptr) {
    ChannelInstaller* inst = sInstance;
    sInstance = nullptr;
    delete inst;
  }
}

// 0x80510510
void ChannelInstaller::init(EGG::Heap* heap) {
  const char* region = SystemManager_getRegionCode(sInstance__Q26System13SystemManager);
  DVDGenerateDiskID(mDiskId, region, lbl_1_data_20, 0, 0xff);
  u8* buf = ripFromDisc__Q26System13SystemManagerFPCcPQ23EGG4HeapbPUl(lbl_1_data_24, heap, true, 0);
  if (buf != nullptr) {
    mArchive = new ArchiveWrapper(buf);
  } else {
    mArchive = nullptr;
  }
  mStates[0] = STATE_ERROR;
  mStates[1] = STATE_ERROR;
  mStates[2] = STATE_ERROR;
  mStates[3] = STATE_ERROR;
}

// 0x805105D4
ChannelInstaller::~ChannelInstaller() {}

// 0x80510670
bool ChannelInstaller::getRequiredSpace(u16 channel, u16* blocks, u16* inodes) {
  bool ret = false;
  if (mArchive != nullptr) {
    u8* entry = mArchive->data + (channel * 4);
    u16 rawBlocks = *reinterpret_cast<u16*>(entry + 8);
    *inodes = *reinterpret_cast<u16*>(entry + 10);
    *blocks = static_cast<s32>(rawBlocks + 7) / 8;
    ret = true;
  }
  return ret;
}

// 0x805106B0
void ChannelInstaller::reportInstallStatus(s32 channel) {
  u64 titleId = lbl_1_rodata_0[channel];
  OSReport(lbl_1_rodata_A8, titleId);
  mStates[channel] = STATE_ERROR;

  State state;
  if (OSIsTitleInstalled(titleId)) {
    state = STATE_INSTALLED;
  } else if (mArchive != nullptr) {
    u8* entry = mArchive->data + (static_cast<u16>(channel) * 4);
    u32 answer;
    if (OSCheckInstall(1, *reinterpret_cast<u16*>(entry + 8), *reinterpret_cast<u16*>(entry + 10),
                       &answer) == 0) {
      if (answer & 4) {
        state = STATE_NO_FREE_SYSTEM_BLOCKS;
      } else if (answer & 1) {
        state = STATE_NO_FREE_BLOCKS;
      } else if (answer & 2) {
        state = STATE_NO_FREE_INODES;
      } else {
        state = STATE_CAN_INSTALL;
      }
    } else {
      state = STATE_ERROR;
    }
  } else {
    state = STATE_ERROR;
  }

  mStates[channel] = state;
  OSReport(lbl_1_rodata_A8 + 0x2c, titleId, state);
}

// 0x805107D0
void ChannelInstaller::installChannel(s32 channel, u16 argument) {
  u32 launchArg = (static_cast<u32>(lbl_1_rodata_20[channel]) << 16) | argument;
  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  OSReport(lbl_1_rodata_A8 + 0x5d, launchArg, &lbl_1_data_0[channel]);
  lbl_1_data_0[channel].title =
      getMessage__Q22UI15SystemBMGHolderFUl(sInstance__Q22UI10SectionMgr->mSystemBMG, 0x1869a);
  OSLaunchInstaller(
      launchArg,
      getMessage__Q22UI15SystemBMGHolderFUl(sInstance__Q22UI10SectionMgr->mSystemBMG, 0x18697),
      &lbl_1_data_0[channel]);
}

// 0x8051088C
void ChannelInstaller::launchTitleOrDisk(s32 title, u16 argument, const char* text) {
  u32 launchArg = (static_cast<u32>(lbl_1_rodata_28[title]) << 16) | argument;
  unsigned long len = 0;
  if (text != nullptr) {
    len = strlen(text);
  }
  if (len >= 0xc00) {
    text = nullptr;
  }
  u32 crc = 0;
  if (text != nullptr) {
    crc = NETCalcCRC32(text, len);
    OSReport(lbl_1_rodata_A8 + 0x90, text, crc);
  }
  char crcBuf[9];
  *reinterpret_cast<u32*>(crcBuf + 0) = 0;
  *reinterpret_cast<u32*>(crcBuf + 4) = 0;
  crcBuf[0] = static_cast<char>(((crc >> 28) & 0xf) + 1);
  crcBuf[1] = static_cast<char>(((crc >> 24) & 0xf) + 1);
  crcBuf[2] = static_cast<char>(((crc >> 20) & 0xf) + 1);
  crcBuf[3] = static_cast<char>(((crc >> 16) & 0xf) + 1);
  crcBuf[4] = static_cast<char>(((crc >> 12) & 0xf) + 1);
  crcBuf[5] = static_cast<char>(((crc >> 8) & 0xf) + 1);
  crcBuf[6] = static_cast<char>(((crc >> 4) & 0xf) + 1);
  crcBuf[7] = static_cast<char>((crc & 0xf) + 1);
  crcBuf[8] = 0;
  OSReport(lbl_1_rodata_A8 + 0xb0, title, launchArg);
  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  if (title != 2) {
    OSLaunchNoReturnFlag = 1;
    OSLaunchTitlel(lbl_1_rodata_0[title], launchArg, text, crcBuf, static_cast<const char*>(0));
  } else {
    OSLaunchDiskl(mDiskId, launchArg, text, crcBuf, static_cast<const char*>(0));
  }
}

} // namespace System

// 0x80510A30
extern "C" int fn_1_67C(void) {
  return 0;
}

// 0x80510A38
extern "C" int fn_1_684(void) {
  return 0;
}

// 0x80510A40
extern "C" const void* fn_1_68C(void) {
  return reinterpret_cast<const char*>(lbl_1_rodata_0) + 0x10;
}

// 0x80510A50
System::ChannelInstaller::ArchiveWrapper::~ArchiveWrapper() {}

// 0x80510A90
extern "C" void isCompetitionValid(void* self, void* arg) {
  *static_cast<u8*>(self) = 0;
  if (*static_cast<u32*>(arg) == 0x524b4354) {
    *reinterpret_cast<void**>(static_cast<u8*>(self) + 4) = arg;
    *static_cast<u8*>(self) = 1;
  }
}
