/*!
 * @file eggAsyncDvdStatus.hpp
 * @brief Async DVD drive status monitor and error message renderer.
 */

#pragma once

#include <rk_types.h>
#include <decomp.h>
#include <egg/core/eggThread.hpp>
#include <nw4r/ut/ut_resFont.hpp>

namespace EGG {

class DvdErrorMessage {
public:
  DvdErrorMessage();
  ~DvdErrorMessage();

  void init();
  void halt();
  void printError();

private:
  nw4r::ut::ResFont mFont;      // 0x00
  const wchar_t* mMsgInsert;    // 0x1C
  const wchar_t* mMsgReadError; // 0x20
};

class AsyncDvdStatus : public Thread {
public:
  static AsyncDvdStatus* sInstance;

  explicit AsyncDvdStatus(Heap* heap);
  ~AsyncDvdStatus() override;

  void* run() override;

  void halt();
  void printError();

  s32 mStatus;                   // 0x48
  s32 mDriveStatus;              // 0x4C
  bool mIsEnabled;               // 0x50, whether to show a message if the disc cannot be read
  u8 _51;                        // 0x51
  DvdErrorMessage mErrorMessage; // 0x54
};

} // namespace EGG
