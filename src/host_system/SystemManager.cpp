#include <host_system/SystemManager.hpp>

#include <string.h>

#include <rvl/net.h>
#include <rvl/os/__ppc_eabi_init.h>
#include <rvl/os/osReset.h>
#include <rvl/pad/pad.h>
#include <rvl/sc/scapi.h>
#include <rvl/vi.h>
#include <rvl/wpad/wpad.h>

#include <egg/core/eggDvdRipper.hpp>
#include <egg/core/eggProcessMeter.hpp>
#include <host_system/RKSystem.hpp>
#include <host_system/eggAsyncDvdStatus.hpp>

extern "C" {
extern u8 gTRKInterruptVectorTable[];
extern int lbl_80385FE8;
extern char** lbl_80385FEC;

u32 OSGetConsoleType(void);
u32 OSGetReturnCode(void);
u32 OSGetLaunchCode(void);
void OSRestart(u32 resetCode);
typedef void (*OSStateCallback)(void);
OSStateCallback OSSetPowerCallback(OSStateCallback callback);
OSStateCallback OSSetResetCallback(OSStateCallback callback);
void OSReport(const char*, ...);
BOOL SCGetSimpleAddressData(void* data);
void VISetBlack(int black);
void VIFlush(void);
void VIWaitForRetrace(void);
void Exception_setMapFile(void* mapFile, u32 mapSize, void* moduleInfo);
}

namespace System {

struct DefaultLocation {
  u32 id;
  u16 latitude;
  u16 longitude;
};

static const DefaultLocation sDefaultLocations[16] = {
    {0x01020000, 0x1960, 0x6363}, {0x31020000, 0x1ba8, 0xc937},
    {0x4e020000, 0x2559, 0x0988}, {0x41020000, 0xe6dc, 0x69fc},
    {0x80020000, 0x11cd, 0x5667}, {0x88020000, 0x1aaa, 0x5a4f},
    {0xa0020000, 0x1c62, 0x52cc}, {0x4e020000, 0x2559, 0x0988},
    {0, 0, 0},                    {0, 0, 0},
    {0, 0, 0},                    {0, 0, 0},
    {0, 0, 0},                    {0, 0, 0},
    {0, 0, 0},                    {0, 0, 0},
};

static const char* sRegionCode = "RMCP";
static const char* MAIN_SMAP = "/rel/RevoKartR.SMAP";

SystemManager* SystemManager::sInstance;

SystemManager* SystemManager::initStaticInstance(EGG::Heap* heap) {
  if (sInstance == nullptr) {
    sInstance = new SystemManager(heap);
  }
  return sInstance;
}

SystemManager::~SystemManager() { delete[] buf_88; }

SystemManager::SystemManager(EGG::Heap* heap)
    : mAspectRatio(1), mLanguage(0), mProgressiveMode(0), mEuRgb60Mode(0),
      mb50Fps(0), mLaunchType(0), mFps60(59.94f), mFpsCurrent(59.94f),
      mFrameSize60(1000.0f / 59.94f), bIsNdev(false), mMatchingArea(15),
      buf_88(nullptr), buf_8C(nullptr), buf_90(nullptr), _94(nullptr),
      mStaticTextStart(0), mStaticTextEnd(0), _A8(0), _B0(nullptr),
      doShutDown(false), doRestart(false), _B6(false), _B7(false),
      pCreatedInThread(nullptr), mDate(), _F4(0) {
  mHeap = heap;
  OSInitMessageQueue(&_B8, _D8, 4);
  mStaticTextStart = (u32)gTRKInterruptVectorTable;
  mStaticTextEnd = (u32)_stack_end;
  mStaticTextSize = mStaticTextEnd - mStaticTextStart;
  mTaskThread = EGG::TaskThread::create(5, 24, 0x2800, mHeap);
  buf_88 = new (mHeap, 0x20) u8[0x20];
  buf_8C = new (mHeap, 0x20) u8[0x20];
  buf_90 = new (mHeap, 0x20) u8[0x20];
  pCreatedInThread = OSGetCurrentThread();

  OSCalendarTime cal;
  OSTicksToCalendarTime(OSGetTime(), &cal);
  if (cal.year < 2000) {
    cal.year = 2000;
  } else {
    cal.year -= 2000;
  }
  if (cal.year > 99) {
    cal.year = 99;
  }
  u8 day = cal.mday;
  u8 month = cal.mon + 1;
  u8 year = cal.year;
  mDate.set(year, month, day);

  setSystemPowerCallbacks();
  _B7 = true;
}

void SystemManager::NDEVArgParse() {
  if ((OSGetConsoleType() & 0xf0000000) == 0x10000000) {
    bIsNdev = true;
  } else {
    bIsNdev = false;
  }

  u32 returnCode = OSGetReturnCode();
  u32 launchCode = OSGetLaunchCode();
  OSReport("[SYS] isNdev: %s returnCode: 0x%08x launchCode: 0x%08x\n",
           bIsNdev ? "TRUE" : "FALSE", returnCode, launchCode);

  mLaunchType = 0;
  u16 launchHigh = launchCode >> 16;
  u16 returnHigh = returnCode >> 16;
  if (returnCode == 0) {
    _82 = launchCode;
    if (launchHigh == 0x101) {
      mLaunchType = 1;
    }
  } else {
    _82 = returnCode;
    if (returnHigh == 0x201) {
      mLaunchType = 2;
    } else if (returnHigh == 0x202) {
      mLaunchType = 3;
    } else if (returnHigh == 0x301) {
      mLaunchType = 4;
    }
  }

  pNdevArgument = nullptr;
  if (lbl_80385FE8 == 3) {
    char* arg1 = lbl_80385FEC[1];
    char* arg2 = lbl_80385FEC[2];
    if (strlen(arg2) == 8) {
      u32 len;
      u32 crc = 0;
      for (int i = 0; i < 8; i++) {
        crc |= (arg2[i] - 1) << ((7 - i) * 4);
      }
      len = strlen(arg1);
      if (len < 0xc00 && crc == NETCalcCRC32(arg1, len)) {
        pNdevArgument = arg1;
      }
      OSReport("[SYS] \"%s\"->0x%08x, 0x%08x\n", arg1, crc,
               NETCalcCRC32(arg1, len));
    }
  } else if (lbl_80385FE8 == 2) {
    if (strlen(lbl_80385FEC[1]) <= 0x30) {
      pNdevArgument = lbl_80385FEC[1];
    } else {
      OSReport("[SYS] illigal length argument for invitation.\n");
    }
  }

  OSReport("[SYS] LaunchType: %d\n", mLaunchType);
  OSReport("[SYS] Argument=\"%s\"\n", pNdevArgument);
}

void SystemManager::loadSymbols(EGG::Heap* heap) {
  if (heap == nullptr) {
    heap = _B0;
  }
  if (heap == nullptr) {
    return;
  }

  if (MAIN_SMAP != nullptr) {
    u32 mapSize;
    _94 = sInstance->ripFromDisc(MAIN_SMAP, heap, false, &mapSize, nullptr);
    if (_94 != nullptr) {
      Exception_setMapFile(_94, mapSize, nullptr);
      OSReport("[SYS] Load MapFile \"%s\" success.\n", MAIN_SMAP);
    } else {
      OSReport("[SYS] Load MapFile \"%s\" fail.\n", MAIN_SMAP);
    }
  }

  buf_88[0] = 0;
  buf_8C[0] = 0;
  buf_90[0] = 0;
}

void SystemManager::setupSystem(EGG::Heap* heap) {
  (void)heap;
  OSReport("[SYS] Static .text: 0x%08x-0x%08x(%dKBytes)\n", mStaticTextStart,
           mStaticTextEnd, (mStaticTextSize + 0x3ff) / 0x400);

  mAspectRatio = 0;
  mProgressiveMode = 0;
  mEuRgb60Mode = 0;
  mLanguage = 1;

  switch (SCGetAspectRatio()) {
  case SC_ASPECT_WIDE:
    mAspectRatio = 1;
    break;
  default:
    mAspectRatio = 0;
    break;
  }

  switch (SCGetProgressiveMode()) {
  case 1:
    mProgressiveMode = 1;
    break;
  default:
    mProgressiveMode = 0;
    break;
  }

  switch (SCGetEuRgb60Mode()) {
  case SC_EURGB_60_HZ:
    mEuRgb60Mode = 1;
    break;
  default:
    mEuRgb60Mode = 0;
    break;
  }

  switch (SCGetLanguage()) {
  case SC_LANG_JP:
    mResourceLanguage = 0;
    mLanguage = 0;
    break;
  case SC_LANG_DE:
    mResourceLanguage = 2;
    mLanguage = 2;
    break;
  case SC_LANG_FR:
    mResourceLanguage = 3;
    mLanguage = 3;
    break;
  case SC_LANG_SP:
    mResourceLanguage = 4;
    mLanguage = 4;
    break;
  case SC_LANG_IT:
    mResourceLanguage = 5;
    mLanguage = 5;
    break;
  case SC_LANG_NL:
    mResourceLanguage = 6;
    mLanguage = 1;
    break;
  default:
    mResourceLanguage = 1;
    mLanguage = 1;
    break;
  }

  if (mLanguage == 0) {
    OSReport("[SYS] Warning! Illegal language type=%d. Change to English.\n",
             mLanguage);
    mResourceLanguage = 1;
    mLanguage = 1;
  }

  int tvType = 1;
  u32 fmt = VIGetTvFormat();
  if (fmt == 1 || fmt == 5) {
    tvType = 1;
  }
  mb50Fps = tvType;

  switch (mb50Fps) {
  case 0:
    mFps60 = 59.94f;
    mFpsCurrent = 59.94f;
    break;
  case 1:
    mFps60 = 59.94f;
    mFpsCurrent = 50.0f;
    break;
  default:
    mFps60 = 59.94f;
    mFpsCurrent = 59.94f;
    break;
  }

  mFrameSize60 = 1000.0f / mFps60;

  if (SCGetSimpleAddressData(&mSimpleAddressData) != 1) {
    OSReport("[SYS] Can't get SimpleAddressData.\n");
    mSimpleAddressData.ID = -1;
  } else {
    OSReport(
        "[SYS] Get SimpleAddressData. ID=0x%x latitude=0x%x, longitude=0x%x\n",
        mSimpleAddressData.ID, mSimpleAddressData.mLatitude,
        mSimpleAddressData.mLongitude);
  }

  mMatchingArea = 2;
  if (mSimpleAddressData.isRegion(65) || mSimpleAddressData.isRegion(95)) {
    mMatchingArea = 3;
  }
  OSReport("[SYS] Matching Area: %d\n", mMatchingArea);

  RKSystem::spInstance->mPerfView->setRegion(5.0f, 2.0f, 90.0f, 1.0f);
  NDEVArgParse();
}

extern "C" bool SystemManager_getCountry(const SystemManager* self, u32* outId, bool allow) {
  u32 id = self->mSimpleAddressData.ID;
  u32 country = id & 0xff000000;
  u32 region = id & 0x00ff0000;
  if (!allow || country == 0 || country == 0xff000000 || region == 0 ||
      region == 0x00ff0000 || id == 0xffffffff) {
    if (outId != nullptr) {
      *outId = 0xffffffff;
    }
    return false;
  }
  if (outId != nullptr) {
    *outId = id;
  }
  return true;
}

extern "C" bool getLatitude(const SystemManager* self, u16* outLat,
                            bool allow) {
  u32 id = self->mSimpleAddressData.ID;
  u32 country = id & 0xff000000;
  if (!allow || country == 0 || country == 0xff000000 || id == 0xffffffff) {
    if (outLat != nullptr) {
      *outLat = sDefaultLocations[self->mMatchingArea].latitude;
    }
    return false;
  }
  u32 region = id & 0x00ff0000;
  if (region == 0 || region == 0x00ff0000) {
    if (outLat != nullptr) {
      *outLat = sDefaultLocations[self->mMatchingArea].latitude;
    }
    return false;
  }
  if (outLat != nullptr) {
    *outLat = self->mSimpleAddressData.mLatitude;
  }
  return true;
}

extern "C" bool SystemManager_getLatitude(const SystemManager* self, u16* outLon,
                            bool allow) {
  u32 id = self->mSimpleAddressData.ID;
  u32 country = id & 0xff000000;
  if (!allow || country == 0 || country == 0xff000000 || id == 0xffffffff) {
    if (outLon != nullptr) {
      *outLon = sDefaultLocations[self->mMatchingArea].longitude;
    }
    return false;
  }
  u32 region = id & 0x00ff0000;
  if (region == 0 || region == 0x00ff0000) {
    if (outLon != nullptr) {
      *outLon = sDefaultLocations[self->mMatchingArea].longitude;
    }
    return false;
  }
  if (outLon != nullptr) {
    *outLon = self->mSimpleAddressData.mLongitude;
  }
  return true;
}

void SystemManager::shutdownSystem() {
  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  OSShutdownSystem();
}

void SystemManager::returnToMenu() {
  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  OSReturnToMenu();
}

void SystemManager::restart() {
  VISetBlack(1);
  VIFlush();
  VIWaitForRetrace();
  VIWaitForRetrace();
  OSRestart(0);
}

void SystemManager::powerCallback() {
  if (sInstance->_B7) {
    sInstance->doShutDown = true;
  }
}

void SystemManager::resetCallback() {
  if (sInstance->_B7) {
    sInstance->doRestart = true;
  }
}

void SystemManager::setSystemPowerCallbacks() {
  doRestart = false;
  doShutDown = false;
  OSSetPowerCallback(powerCallback);
  OSSetResetCallback(resetCallback);
}

void SystemManager::handlePowerState() {
  if (doShutDown) {
    shutdownSystem();
  } else if (doRestart) {
    restart();
  }
}

extern "C" const char* SystemManager_getRegionCode(const SystemManager* self) {
  (void)self;
  return sRegionCode;
}

extern "C" u32 SystemManager_generateGameId(const SystemManager* self, char region) {
  (void)self;
  if (region < 'A' || region > 'Z') {
    return 'RMCP';
  }
  return 'RMC\0' + region;
}

void SystemManager::ripFromDiscAsync(const char path[64], EGG::Heap* heap,
                                     bool allocTop, u32* fsizeOutput, u8* dst) {
  strncpy((char*)mSystemRipper.mPathBuf, path, sizeof(mSystemRipper.mPathBuf));
  mSystemRipper.pDvdRipperHeap = heap;
  mSystemRipper.bTopAllocDir = allocTop;
  mSystemRipper.mRippedFileSizeOutput = fsizeOutput;
  mSystemRipper.pManualRipperDestBuffer = dst;
  mTaskThread->request(processRipRequest, nullptr, nullptr);
}

u8* SystemManager::ripFromDisc(const char path[64], EGG::Heap* heap,
                               bool allocTop, u32* fsizeOutput, u8* dst) {
  ripFromDiscAsync(path, heap, allocTop, fsizeOutput, dst);

  bool halted = false;
  while (mTaskThread->isTaskExist()) {
    RKSystem::spInstance->mDisplay->endFrame();
    RKSystem::spInstance->mDisplay->beginFrame();

    if (EGG::AsyncDvdStatus::sInstance->_51) {
      if (!halted) {
        VISetBlack(0);
        OSSuspendThread(mTaskThread->getOSThread());
      }
      halted = true;
      EGG::AsyncDvdStatus::sInstance->halt();
    } else {
      if (halted) {
        OSResumeThread(mTaskThread->getOSThread());
      }
      halted = false;
      RKSystem::spInstance->mSceneMgr->doCalcFader();
    }

    handlePowerState();

    RKSystem::spInstance->mDisplay->beginRender();
    if (halted) {
      EGG::AsyncDvdStatus::sInstance->printError();
    } else {
      RKSystem::spInstance->mSceneMgr->doDrawFader();
    }
    RKSystem::spInstance->mDisplay->endRender();
  }

  return mSystemRipper.mRippedDestBuf;
}

void SystemManager::processRipRequest(void*) {
  SystemManager* inst = sInstance;
  if (inst->mSystemRipper.pDvdRipperHeap != nullptr) {
    inst->mSystemRipper.mRippedDestBuf = EGG::DvdRipper::loadToMainRAM(
        (const char*)inst->mSystemRipper.mPathBuf, nullptr,
        inst->mSystemRipper.pDvdRipperHeap,
        inst->mSystemRipper.bTopAllocDir ? EGG::DvdRipper::ALLOC_DIR_TOP
                                         : EGG::DvdRipper::ALLOC_DIR_BOTTOM,
        0, nullptr, inst->mSystemRipper.mRippedFileSizeOutput);
  } else {
    inst->mSystemRipper.mRippedDestBuf = EGG::DvdRipper::loadToMainRAM(
        (const char*)inst->mSystemRipper.mPathBuf,
        inst->mSystemRipper.pManualRipperDestBuffer, nullptr,
        EGG::DvdRipper::ALLOC_DIR_TOP, 0, nullptr,
        inst->mSystemRipper.mRippedFileSizeOutput);
  }
}

u8* SystemManager::ripFromDisc(const char path[64], EGG::Heap* heap,
                               bool allocTop, u32* fsizeOutput) {
  return sInstance->ripFromDisc(path, heap, allocTop, fsizeOutput, nullptr);
}

extern "C" u8* SystemManager_ripFromDisc3(const char path[64], u8* dst,
                                          u32* fsizeOutput) {
  return SystemManager::sInstance->ripFromDisc(path, nullptr, true, fsizeOutput,
                                               dst);
}

bool SystemManager::isPal50() {
  return sInstance->getTvFormat() == TV_FORMAT_PAL &&
         sInstance->getProgressiveMode() == PROGRESSIVE_OFF &&
         sInstance->getEuRgb60Mode() == EURGB60_OFF;
}

void SystemManager::stopAllControllerMotors() {
  for (u32 i = 0; i < 4; i++) {
    WPADControlMotor((u8)i, 0);
  }
  for (u32 i = 0; i < 4; i++) {
    PADControlMotor((u8)i, 0);
  }
}

} // namespace System
