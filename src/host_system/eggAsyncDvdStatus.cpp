#include <host_system/eggAsyncDvdStatus.hpp>

#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <rvl/dvd/dvd.h>
#include <rvl/vi.h>

namespace EGG {

AsyncDvdStatus* AsyncDvdStatus::sInstance;

inline AsyncDvdStatus::AsyncDvdStatus(Heap* heap)
    : Thread(0x2800, 1, 6, heap), mStatus(0), mIsEnabled(true), _51(false), mErrorMessage() {
  resume();
  mErrorMessage.init();
}

extern "C" void DiscCheckThread_create(Heap* heap) {
  if (AsyncDvdStatus::sInstance == nullptr) {
    AsyncDvdStatus::sInstance = new AsyncDvdStatus(heap);
  }
}

AsyncDvdStatus::~AsyncDvdStatus() {}

void* AsyncDvdStatus::run() {
  while (true) {
    mDriveStatus = DVDGetDriveStatus();
    switch (mDriveStatus) {
    case 0:
    case 7:
    case 8:
      mStatus = 0;
      break;
    case 1:
      mStatus = 1;
      break;
    case 4:
      mStatus = 2;
      break;
    case 6:
      mStatus = 3;
      break;
    case 11:
      mStatus = 4;
      break;
    default:
      mStatus = 5;
      break;
    }

    if (mIsEnabled) {
      if (!_51) {
        if (mStatus != 0 && mStatus != 1) {
          _51 = true;
        }
      } else {
        if (mStatus == 0) {
          _51 = false;
        }
      }
    }

    if (mStatus == 5) {
      break;
    }
    VIWaitForRetrace();
  }
  return nullptr;
}

void AsyncDvdStatus::halt() {
  System::SystemManager::stopAllControllerMotors();
  mErrorMessage.halt();
  if (System::RKSystem::spInstance->mAudioMgr != nullptr) {
    System::RKSystem::spInstance->mAudioMgr->calc();
  }
}

void AsyncDvdStatus::printError() {
  mErrorMessage.printError();
}

void Thread::onExit() {}
void Thread::onEnter() {}

} // namespace EGG
