// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/AnmHolder.hpp and
// 3D/Model/ModelTransformator.hpp
#pragma once

#include "model/ModelDirector.hpp"
#include "sound/LinkedRaceActor.hpp"

#include <egg/core/eggAllocator.hpp>
#include <egg/core/eggHeap.hpp>
#include <nw4r/g3d/g3d_anmobj.hpp>

enum { ANM_TYPE_COUNT = 5 };

/// One animation that a model can play. This base class stands for "no animation".
class AnmHolder {
public:
  AnmHolder(nw4r::g3d::AnmObj* anmObj, void* soundFile);
  AnmHolder() : mType(ANM_TYPE_CHR), mIdx(0), mAnmObj(nullptr), mSoundFile(nullptr) {}

#ifdef ANM_HOLDER_FRAME_OUTLINE
  virtual f32 getFrameCount() const; // 0x08
  virtual f32 getFrame() const;      // 0x0c
#else
  virtual f32 getFrameCount() const { return 0.0f; }   // 0x08
  virtual f32 getFrame() const { return 0.0f; }        // 0x0c
#endif
  virtual void setFrame(f32 frame) {}                  // 0x10
  virtual void setFrameAndUpdateRate(f32 rate) {}      // 0x14
  virtual f32 getUpdateRate() const { return 0.0f; }   // 0x18
  virtual void setUpdateRate(f32 rate) {}              // 0x1c
  virtual u32 isLooped() const { return true; }        // 0x20

  bool isPlayedOnce() const { return isLooped() == 0; }
  bool isDone() const { return getFrame() >= getFrameCount(); }

  AnmType mType;               // 0x04
  u16 mIdx;                    // 0x08
  nw4r::g3d::AnmObj* mAnmObj;  // 0x0c
  nw4r::ut::Node mNode;        // 0x10
  void* mSoundFile;            // 0x18
};
static_assert(sizeof(AnmHolder) == 0x1c);

class AnmBlendHolder;

/// Holds and plays the animations of one ModelDirector.
class AnmDirector {
public:
  explicit AnmDirector(ModelDirector* parent);
  ~AnmDirector();

  virtual void vf08(u16 idx, f32 frame, f32 updateRate) {} // 0x08
  /// Detaches the animation of this type that is playing.
  virtual void detach(AnmType type); // 0x0c

  void appendAnm(AnmHolder* holder);
  void appendBlend(AnmBlendHolder* blend);
  /// How much further a fade gets every frame, 0 to 1.
  void setBlendStep(AnmType type, f32 step);
  f32 getBlendStep(AnmType type) const;
  void setBlendWeight(AnmType type, f32 weight);
  void detachAllFromBlend(AnmType type);
  void detachAllFromBlend(u16 idx);

  void linkAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator, nw4r::g3d::ResMdl model,
                     nw4r::g3d::ResFile file, const char* name, AnmType type, bool blend,
                     const char* soundFile, s32 soundArchive, u8 playerIdx);
  /// Links an animation by its position in the file, and starts it.
  void linkAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator, nw4r::g3d::ResMdl model,
                     nw4r::g3d::ResFile file, u32 fileIdx, AnmType type);
  /// Links a skeletal animation that moves only one node and what hangs from it, or everything else.
  void linkNodeAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator,
                         nw4r::g3d::ResMdl model, nw4r::g3d::ResFile file, const char* name,
                         AnmType type, const char* nodeName, int excludeNode);
  void linkEmptyAnimation(u16 idx);
  void* getSoundFile(AnmType type, const char* name, const char* soundFile, s32 archive,
                     u8 playerIdx);

  AnmHolder* getAnm(u16 idx);
  u16 getAnmCount() const { return nw4r::ut::List_GetSize(&mAnms); }
  nw4r::g3d::AnmObj* getAnmObj(u16 idx);
  void addToModel(u16 idx);
  void addToModel(nw4r::g3d::AnmObj* anmObj);

  void setActive(AnmType type, AnmHolder* holder);
  void restorePrevious(AnmType type);
  AnmHolder* getActive(AnmType type) const;
  AnmHolder* getPrevious(AnmType type) const;
  bool hasActive(AnmType type) const;
  bool hasPrevious(AnmType type) const;
  nw4r::g3d::AnmObj* getActiveAnmObj(AnmType type) const;

  void play(u16 idx, f32 frame, f32 updateRate);
  void attachToBlendAndPlay(u16 idx, int blendIdx, f32 frame, f32 updateRate);
  void addBlendToModel(AnmType type);
  /// Fades from the current animation.
  void playBlend(u16 idx, bool stopPrevious, f32 frame, f32 updateRate);
  void stop(AnmType type);

  void update();
  void updateBlend();
  void playAlone(u16 idx, f32 frame, f32 updateRate);
  void endBlend(AnmBlendHolder* blend);
  bool isBlending(AnmType type) const { return mFlags & (u16)(1 << type); }
  void createBlends(bool blend);
  void findModel();
  /// Moves everything that is playing to another scene object.
  void setModel(nw4r::g3d::ScnMdlSimple* model);

  nw4r::ut::List mAnms;            // 0x04
  nw4r::ut::List mBlendList;       // 0x10
  ModelDirector* mParent;          // 0x1c
  nw4r::g3d::ScnMdlSimple* mModel; // 0x20
  AnmHolder** mActive;             // 0x24
  AnmHolder** mPrevious;           // 0x28
  AnmBlendHolder** mBlends;        // 0x2c
  Audio::LinkedRaceActor* mSoundActor; // 0x30
  s32 mNextIdx;                    // 0x34, played when the current one ends
  u16 mFlags;                      // 0x38, one bit per type that is fading, and FLAG_HAS_MODEL
};
static_assert(sizeof(AnmDirector) == 0x3c);

inline s32 ModelDirector::getAnmCount() const {
  return mAnmDirector != nullptr ? mAnmDirector->getAnmCount() : 0;
}

/// Plays extra skeletal animations at the same time as the main one.
class AnmDirectorAddedChrs : public AnmDirector {
public:
  AnmDirectorAddedChrs(ModelDirector* parent, u8 count);
  ~AnmDirectorAddedChrs();

  virtual void vf08(u16 idx, f32 frame, f32 updateRate);
  virtual void detach(AnmType type);

  AnmHolder** mAddedChrs; // 0x3c
  u8 mAddedChrCount;      // 0x40
};
static_assert(sizeof(AnmDirectorAddedChrs) == 0x44);

/// Mixes two animations of one type, to fade from one to the other.
class AnmBlendHolder {
public:
  AnmBlendHolder(AnmType type, nw4r::g3d::AnmObj* anmObj) : mType(type), mStep(0.1f), mAnmObj(anmObj) {}

  virtual ~AnmBlendHolder() {}
  virtual void start(AnmHolder* previous, AnmHolder* next, bool stopPrevious) = 0; // 0x0c
  virtual void attach(AnmHolder* holder, int idx) = 0;                             // 0x10
  virtual bool update() = 0;                                                       // 0x14
  virtual void detachAll() = 0;                                                    // 0x18
  virtual void setBlend(f32 weight) = 0;                                           // 0x1c
  virtual void setWeight(int idx, f32 weight) = 0;                                 // 0x20
  virtual f32 getWeight(int idx) = 0;                                              // 0x24

  AnmType mType;              // 0x04
  f32 mStep;                  // 0x08
  nw4r::g3d::AnmObj* mAnmObj; // 0x0c
  nw4r::ut::Node mNode;       // 0x10
};
static_assert(sizeof(AnmBlendHolder) == 0x18);
