#pragma once

#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggTaskThread.hpp>
#include <rk_common.h>
#include <system/THPPlayer.h>

namespace System {

//! @brief Plays THP movies, for example the ones in the menus.
class MovieManager : public EGG::Disposer {
public:
  enum Status {
    STATUS_CLOSED,
    STATUS_READY,
    STATUS_PLAYING,
    STATUS_PAUSED,
    STATUS_FINISHED,
  };

  static MovieManager* spInstance;

  MovieManager();
  virtual ~MovieManager();                        // [vt+0x08]

  Status getStatus() const { return mStatus; }
  static bool isPlaying();
  static void waitDrawDone();

  void init();
  static void quit();

  //! @brief Set the status once a movie that does not loop reached its end.
  void checkForEnd();
  s32 getFrame() const;

  // The request functions run the async ones on the task thread.
  void prepare();
  static void prepareAsync(void* arg);
  void requestPrepare(const char* path, u32 isLooped);
  void play();
  static void playAsync(void* arg);
  void requestPlay();
  void pause();
  static void pauseAsync(void* arg);
  void requestPause();
  void close();
  static void closeAsync(void* arg);
  void requestClose();

  void setVolume(s32 volume, s32 duration);
  s32 getVolume() const;

  //! @return False if no frame was decoded yet.
  bool getTexture(THPTexture* texture);

  THPVideoInfo mVideoInfo;                        // [this+0x10]
  void* mWorkBuffer;                              // [this+0x1c]
  u32 mNeededSize;                                // [this+0x20]
  u32 mStartFrame;                                // [this+0x24]
  char mPath[0x80];                               // [this+0x28]
  u32 mIsLooped;                                  // [this+0xa8]
  Status mStatus;                                 // [this+0xac]
  EGG::TaskThread* mTaskThread;                   // [this+0xb0]
};
static_assert(sizeof(MovieManager) == 0xb4);

} // namespace System
