/*!
 * @file
 * @brief System Manager
 */
#pragma once

#include <rk_types.h>
#include <rvl/os/os.h>
#include <rvl/os/osLink.h>

#include <egg/core/eggHeap.hpp>
#include <egg/core/eggTaskThread.hpp>

namespace System {

class SystemManager // sizeof=4352, vt at 0x54
{
public:
  static SystemManager* sInstance;

  struct SystemRipper {
    u8 mPathBuf[64]; //!< [+0x00] Buffer for the ripped path to placed in.
    EGG::Heap* pDvdRipperHeap; //!< [+0x40] Heap to use for DVD ripper methods.
    bool bTopAllocDir; //!< [+0x44] if true? allocDir=1(ALLOC_DIR_TOP)negative :
                       //!< allocDir=2(ALLOC_DIR_BOTTOM)positive
    u32* mRippedFileSizeOutput;  //!< [+0x48] Output filesize pointer for ripped
                                 //!< file.
    u8* pManualRipperDestBuffer; //!< [+0x4C] Used if pDvdRipperHeap is NULL as
                                 //!< the destination buffer.
    u8* mRippedDestBuf; //!< [+0x50] Used as dest buffer in read function.
  } mSystemRipper;

  //! @brief		Initialize the static instance for the system manager.
  //!
  //! @param[in]	pHeap Heap for the new instance to use.
  //!
  //! @return		Pointer to the new system manager.
  //!
  static SystemManager* initStaticInstance(EGG::Heap* PHeap);

  //! @brief [vt(+0x54)+0x08] Destroy the system manager.
  //!
  virtual ~SystemManager();

  SystemManager(EGG::Heap* heap);
  void NDEVArgParse();
  void loadSymbols(EGG::Heap* heap);
  void setupSystem(EGG::Heap* heap);

  //! @brief Properly shutdown the Wii.
  void shutdownSystem();

  //! @brief Properly return to the Wii main menu.
  //!
  void returnToMenu();

  //! @brief Properly restart the Wii.
  //!
  void restart();

  static void powerCallback();
  static void resetCallback();

  void setSystemPowerCallbacks(); // disable doRestart and doShutdown and set
                                  // Power / Reset callbacks

  void handlePowerState();           // handle doShutdown and doRestart
  const char* getRegionCode() const; // For this build, return 'RMCP'
  u32 sanitizeGameIDRegion(u32 gameName) const;

  void ripFromDiscAsync(const char path[64], EGG::Heap* heap, bool allocTop,
                        u32* fsizeOutput, u8* dst);
  u8* ripFromDisc(const char path[64], EGG::Heap* heap, bool allocTop,
                  u32* fsizeOutput, u8* dst);

  static void processRipRequest(void* arg);

  static u8* ripFromDisc(const char path[64], EGG::Heap* heap, bool allocTop,
                         u32* fsizeOutput);
  static u8* ripFromDisc(const char path[64], u8* dst, u32* fsizeOutput);
  static bool isPal50();

  enum TvFormat {
    TV_FORMAT_NTSC = 0,
    TV_FORMAT_PAL = 1,
  };

  enum ProgressiveMode {
    PROGRESSIVE_OFF = 0,
    PROGRESSIVE_ON = 1,
  };

  enum EuRgb60Mode {
    EURGB60_OFF = 0,
    EURGB60_ON = 1,
  };

  TvFormat getTvFormat() const { return static_cast<TvFormat>(mb50Fps); }
  ProgressiveMode getProgressiveMode() const {
    return static_cast<ProgressiveMode>(mProgressiveMode);
  }
  EuRgb60Mode getEuRgb60Mode() const {
    return static_cast<EuRgb60Mode>(mEuRgb60Mode);
  }

  //! @brief Stop the motors of all controllers on all channels.
  //!
  static void stopAllControllerMotors();

  enum Language {
    LANGUAGE_JAPANESE = 0,
    LANGUAGE_ENGLISH = 1,
    LANGUAGE_GERMAN = 2,
    LANGUAGE_FRENCH = 3,
    LANGUAGE_SPANISH = 4,
    LANGUAGE_ITALIAN = 5,
    LANGUAGE_DUTCH = 6,
  };

  s32 mAspectRatio;      //!< [+0x58] 1 - 16x9
  u32 mLanguage;         //!< [+0x5C] True language?
  u32 mResourceLanguage; //!< [+0x60] Same as above, but Dutch -> English
  u32 mProgressiveMode;  //!< [+0x64] 1 - on
  u32 mEuRgb60Mode;      //!< [+0x68] 1 - EURGB60
  int mb50Fps; //!< [+0x6C] Name is really a GUESS. An int. Possible some vi
               //!< type? PAL and EURGB set it to true but it's already true. So
               //!< possibly isEuro too?
  u32 mLaunchType; //!< [+0x70] Determiined by launch/return code

  f32 mFps60;       // 74 set 59.94f in CT
  f32 mFpsCurrent;  // 78 set 59.94f in CT, though always to 50 here?
  f32 mFrameSize60; // 0x7C for 60fps: 16.68335f (1000/59.94)

  bool bIsNdev; //!< [+0x80]
  // 81 unseen. pad?
  u16 _82;           // determined by return/launchcode
  volatile u32 mMatchingArea; //!< [+0x84] set 15 in ct. everywhere: 2; australia/new
                     //!< zealand: 3
  u8* buf_88;        //!< [+0x88] 32 bytes
  u8* buf_8C;        //!< [+0x8C] 32 bytes
  u8* buf_90;        //!< [+0x90] 32 bytes

  u8* _94;
  char* pNdevArgument;  //!< [+0x98] first argument when loaded from ndev @see
                        //!< NDEVArgParse max size 48
  u32 mStaticTextStart; // 9C
  u32 mStaticTextEnd;   // A0 8038917C
  u32 mStaticTextSize;  // A4 8038917C - 0x80004000
  u32 _A8;
  EGG::Heap* mHeap; //!< [+0xAC] arg of ct. maybe another so name for now
  EGG::Heap* _B0;
  bool doShutDown; //!< [+0xB4] If true, system will shut down in next
                   //!< handlePowerState()
  bool doRestart;  //!< [+0xB5] If true, system will restart in next
                   //!< handlePowerState()
  bool _B6;        // 0 in ct
  bool _B7; // if it's not enabled, power/reset callbacks won't shut down system

  OSMessageQueue _B8;           //!< [+0xB8] sizeof=0x20
  OSMessage _D8[4];             //!< [+0xD8]
  EGG::TaskThread* mTaskThread; //!< [+0xE8]
  OSThread* pCreatedInThread;   //!< [+0xEC] zeroed then OSGetThread() in ct

  struct Date {
    u8 mYear;
    u8 mMonth;
    u8 mDay;
    bool mIsValid;

    inline Date() {
      mIsValid = false;
      clamp();
      mYear = 0;
      mMonth = 0;
      mDay = 0;
    }

    inline void set(u8 year, u8 month, u8 day) {
      mIsValid = true;
      clamp();
      mYear = year;
      mMonth = month;
      mDay = day;
    }

    inline void clamp() {
      if (mYear > 99) {
        mYear = 99;
      }
      if (mMonth > 12) {
        mMonth = 12;
      }
      if (mDay > 31) {
        mDay = 31;
      }
    }
  } mDate;        //!< [+0xF0]
  u8 _F4;         // 0 in ct
  struct {
    u32 ID; // F8
    u8 unk[0x10fc - 0xf8 - 4];
    u16 mLatitude;  // 10FC
    u16 mLongitude; // 10FE

    //! @brief	The check for region has to be in this function, as codwarrior
    //! doesn't optimize this as much as it would had
    //!			the comparison been outside.
    inline bool isRegion(u32 region) const {
#ifdef NTSCJ
      if (ID != 0xffffffff)
        return ID >> 24 == region;
      return -1;
#else
      return ID == 0xffffffff ? 0 : ID >> 24 == region;
#endif
    }
  } mSimpleAddressData; // F8 -> 1100
};

} // namespace System
