// Class layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW),
// MarioKartWii/Scene/GameScene.hpp
#pragma once

#include <egg/core/eggThread.hpp>
#include <egg/gfx/eggTexture.hpp>
#include <host_system/RKScene.hpp>
#include <nw4r/ut/utList.hpp>
#include <system/MultiDvdArchive.hpp>

namespace System {

//! @brief Would run the menus on a thread of its own. Nothing creates it.
class SpectatingThread : public EGG::Thread {
public:
  void* run() override;
};

//! @brief Scene with its own heaps and archives, such as the menus or a race.
class GameScene : public RKScene {
public:
  enum StateFlag {
    STATE_PAUSED = 0x1,
    STATE_SPECTATING = 0x2, //!< The course and karts are not drawn.
    STATE_MIRROR = 0x4,     //!< The course is mirrored.
  };

  static u32 sStateFlags;

  GameScene();
  ~GameScene() override;                          // [vt+0x08]
  void calc() override;                           // [vt+0x0c]
  void draw() override;                           // [vt+0x10]
  void enter() override;                          // [vt+0x14]
  void exit() override;                           // [vt+0x18]
  void reinit() override;                         // [vt+0x1c]

  virtual bool isSpectating() { return false; }   // [vt+0x28]
  //! @brief How often to run onCalc in a frame while spectating.
  virtual s32 getSpectatingCalcCount() { return 1; } // [vt+0x2c]
  virtual void onCalc() = 0;                      // [vt+0x30]
  virtual void onExit() = 0;                      // [vt+0x34]
  virtual void onEnter() = 0;                     // [vt+0x38]
  virtual void onEnterEnd() = 0;                  // [vt+0x3c]
  virtual void onReinit() {}                      // [vt+0x40]
  virtual void createInstances() = 0;             // [vt+0x44]
  virtual void onSpectatingEnd() {}               // [vt+0x48]
  virtual s32 getScreenCount() { return 1; }      // [vt+0x4c]
  //! @brief Whether to skip onCalc while the game is paused.
  virtual bool stopsWhilePaused() { return true; } // [vt+0x50]
  virtual bool isPaused();                        // [vt+0x54]
  virtual void vf58() {}                          // [vt+0x58]
  virtual void vf5c();                            // [vt+0x5c]

  void addArchive(MultiDvdArchive* archive, s32 channel);

  void setFramerate(bool is30Fps);

  //! @brief Fade to another scene, unless a fade is already going on.
  void changeScene(int sceneId);
  void reinitAfterFadeOut();
  void createChildScene(int sceneId);
  static void clearRaceConfig();

  inline EGG::ExpHeap*& getStructHeap(s32 idx) { return mStructHeaps.mpHeaps[idx]; }

  //! @brief Create a heap inside of one of the heaps in mStructHeaps.
  EGG::ExpHeap* createHeap(u32 size, s32 parentIdx);
  void destroyHeap(EGG::Heap* heap);

  //! @brief Prepare to keep the last picture on the screen while the HOME menu is open.
  void createCapTexture();

private:
  struct ArchiveLink {
    nw4r::ut::Node mNode;                         // [this+0x00]
    MultiDvdArchive* mArchive;                    // [this+0x08]
    s32 mChannel;                                 // [this+0x0c]
  };

  void fadeIn();
  void fadeOutToScene(int sceneId);
  void initInstances();
  void unmountArchives();
  void reset();
  void startSpectating();
  void endSpectating();
  void drawCapTexture();

public:
  EGG::ExpHeap* mSoundHeap;                       // [this+0x0c70]
  nw4r::ut::List mArchiveLinks;                   // [this+0x0c74]
  EGG::ExpHeap* mArchiveHeapMem1;                 // [this+0x0c80]
  EGG::ExpHeap* mArchiveHeapMem2;                 // [this+0x0c84]
  EGG::ExpHeap* mStructHeapMem1;                  // [this+0x0c88]
  EGG::ExpHeap* mStructHeapMem2;                  // [this+0x0c8c]
  EGG::ExpHeap* mStructHeapDebug;                 // [this+0x0c90]
  HeapCollection mStructHeaps;                    // [this+0x0c94]
  HeapCollection mArchiveHeaps;                   // [this+0x18d4]
  // Blocks of random sizes, so that addresses differ each time.
  s32 mRandomSizes[2];                            // [this+0x2514]
  void* mRandomBlocks[2];                         // [this+0x251c]
  void* mRandomFillers[2];                        // [this+0x2524]
  EGG::CapTexture* mCapTexture;                   // [this+0x252c]
  bool mIsCapTextureShown;                        // [this+0x2530]
  bool mIsCapRequested;                           // [this+0x2531]
  u32 mFrame;                                     // [this+0x2534]
  bool mIsLate;                                   // [this+0x2538]
  bool mNeedsExtraFrame;                          // [this+0x2539]
  s32 mHeapCount;                                 // [this+0x253c]
  bool mIsPaused;                                 // [this+0x2540]
  bool mWasSpectating;                            // [this+0x2541]
  s32 mNextSceneId;                               // [this+0x2544]
};
static_assert(sizeof(GameScene) == 0x2548);

} // namespace System

//! @return The current scene, or null if it is not a GameScene.
extern "C" System::GameScene* getGameScene();
