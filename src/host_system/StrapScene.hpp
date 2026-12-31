#pragma once

#include <egg/core/eggTaskThread.hpp>
#include <host_system/RKScene.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <rvl/gx/gx.h>

namespace System {

class BootStrapScene : public RKScene {
public:
  BootStrapScene();
  ~BootStrapScene() override;

  void calc() override;
  void draw() override;
  void enter() override;
  void exit() override;

  bool getUserInput();
  static void linkModule(void* arg);

private:
  void* mDecompBuffer;           // 0xC70
  nw4r::g3d::ResFile mResFile;   // 0xC74
  EGG::TaskThread* mTaskThread;  // 0xC78
  u8 _c7c;                       // 0xC7C
  bool mShowStrap;               // 0xC7D
  GXTexObj mTexObj[2];           // 0xC80
  u32 mTotalFrameCount;          // 0xCC0
  u32 mSwitchFrameCount;         // 0xCC4
  u32 mCurTexIdx;                // 0xCC8
  bool mInputPressed;            // 0xCCC
  u16 mPrevPadButtons[4];        // 0xCCE
};

} // namespace System
