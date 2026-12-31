// Plays the movies of the game with the THP player of the SDK.
// Class layout from Pulsar, MIT, Copyright (c) 2023 MelgMKW.
#include <system/MovieManager.hpp>
#include <system/GameScene.hpp>

#include <egg/core/eggHeap.hpp>
#include <string.h>

namespace System {

const s32 PLAY_FLAGS[] = {THP_PLAY_ONE_SHOT, THP_PLAY_LOOP};

MovieManager* MovieManager::spInstance;

MovieManager::MovieManager() {
  if (spInstance == nullptr) {
    mWorkBuffer =
        getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]->alloc(0x300000, 0x20);
    mTaskThread =
        EGG::TaskThread::create(8, 18, 0x10000,
                                getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]);
    mStatus = STATUS_CLOSED;
    spInstance = this;
  }
}

MovieManager::~MovieManager() {
  mTaskThread->destroy();
  spInstance = nullptr;
}

bool MovieManager::isPlaying() {
  return spInstance != nullptr &&
         spInstance->getStatus() == STATUS_PLAYING;
}

void MovieManager::waitDrawDone() {
  if (isPlaying()) {
    THPPlayerDrawDone();
  }
}

void MovieManager::init() { THPPlayerInit(1); }

void MovieManager::quit() { THPPlayerQuit(); }

void MovieManager::checkForEnd() {
  if (mStatus == STATUS_PLAYING && mIsLooped == 0 &&
      THPPlayerGetState() == THP_PLAYER_PLAYED) {
    mStatus = STATUS_FINISHED;
  }
}

s32 MovieManager::getFrame() const {
  if (sTHPPlayer.shownTexture != nullptr) {
    return sTHPPlayer.shownTexture->frame + sTHPPlayer.startFrame;
  }
  return sTHPPlayer.startFrame - 1;
}

void MovieManager::prepare() {
  if (mStatus != STATUS_CLOSED) {
    return;
  }
  if (!THPPlayerOpen(mPath, false)) {
    return;
  }

  THPPlayerGetVideoInfo(&mVideoInfo);
  mNeededSize = THPPlayerCalcNeedMemory();
  mStartFrame = 0;
  THPPlayerSetBuffer(mWorkBuffer);
  if (THPPlayerPrepare(mStartFrame, PLAY_FLAGS[mIsLooped], 0)) {
    mStatus = STATUS_READY;
  }
}

void MovieManager::prepareAsync(void* arg) {
  static_cast<MovieManager*>(arg)->prepare();
}

void MovieManager::requestPrepare(const char* path, u32 isLooped) {
  strncpy(mPath, path, sizeof(mPath));
  mIsLooped = isLooped;
  mTaskThread->request(prepareAsync, this, nullptr);
}

void MovieManager::play() {
  if (mStatus == STATUS_READY || mStatus == STATUS_PAUSED) {
    THPPlayerPlay();
    mStatus = STATUS_PLAYING;
  }
}

void MovieManager::playAsync(void* arg) {
  static_cast<MovieManager*>(arg)->play();
}

void MovieManager::requestPlay() {
  mTaskThread->request(playAsync, this, nullptr);
}

void MovieManager::pause() {
  if (mStatus == STATUS_PLAYING) {
    THPPlayerPause();
    mStatus = STATUS_PAUSED;
  }
}

void MovieManager::pauseAsync(void* arg) {
  static_cast<MovieManager*>(arg)->pause();
}

void MovieManager::requestPause() {
  mTaskThread->request(pauseAsync, this, nullptr);
}

void MovieManager::close() {
  if (mStatus != STATUS_CLOSED) {
    THPPlayerStop();
    THPPlayerClose();
    mStatus = STATUS_CLOSED;
  }
}

void MovieManager::closeAsync(void* arg) {
  static_cast<MovieManager*>(arg)->close();
}

void MovieManager::requestClose() {
  mTaskThread->request(closeAsync, this, nullptr);
}

void MovieManager::setVolume(s32 volume, s32 duration) {
  THPPlayerSetVolume(volume, duration);
}

s32 MovieManager::getVolume() const { return THPPlayerGetVolume(); }

bool MovieManager::getTexture(THPTexture* texture) {
  const THPTextureSet* shown = sTHPPlayer.shownTexture;
  if (shown != nullptr) {
    texture->y = shown->y;
    texture->u = shown->u;
    texture->v = shown->v;
    texture->width = mVideoInfo.width;
    texture->height = mVideoInfo.height;
    return true;
  }
  return false;
}

} // namespace System
