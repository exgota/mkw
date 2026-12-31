// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Audio/Actors/RaceActor.hpp
#pragma once

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

namespace Audio {

class Handle;

/// Sound actor of a kart, item or course object, updated by the race sound manager.
class LinkedRaceActor {
public:
  LinkedRaceActor();
  virtual void link(void* subject, u16 objectId);                             // 0x08
  virtual void unlink();                                                      // 0x0c
  virtual void update() = 0;                                                  // 0x10
  virtual EGG::Vector3f& getPosition() const = 0;                             // 0x14
  virtual void reset();                                                       // 0x18
  virtual void updateUserParam(u8 param) = 0;                                 // 0x1c
  virtual void updateUserParam2(u8 param) = 0;                                // 0x20
  virtual void disableConditional() = 0;                                      // 0x24
  virtual void updateUserParam3() = 0;                                        // 0x28
  virtual void setSoundParams(void* param, void* sound);                      // 0x2c
  virtual Handle* startSoundLimited(u32 soundId, f32 volume) = 0;             // 0x30
  virtual Handle* holdSoundLimited(u32 soundId) = 0;                          // 0x34
  virtual void stopAllSound(s32 fadeOutFrames) = 0;                           // 0x38
  virtual Handle* startNewSoundLimited(u32 soundId, f32 volume) = 0;          // 0x3c
  virtual bool startSound(u32 soundId);                                       // 0x40
  virtual bool holdSound(u32 soundId);                                        // 0x44
  virtual void stopSound(s32 fadeOutFrames);                                  // 0x48
  virtual bool startSound(u32 soundId, Handle* handle);                       // 0x4c
  virtual bool startSound(u32 soundId, Handle* handle, const void* startInfo); // 0x50
  virtual bool holdSound(u32 soundId, Handle* handle);                        // 0x54
  virtual bool holdSound(u32 soundId, Handle* handle, const void* startInfo); // 0x58
  virtual void setupBrasd(void* file);                                        // 0x5c
  virtual void updateBrasdFrame(f32 frame);                                   // 0x60

  void* mSubject;     // 0x04
  u16 mObjectId;      // 0x08
  bool mIsUnlinked;   // 0x0a
  bool mIsLinked;     // 0x0b
  u32 mActorType;     // 0x0c
  u16 mActorIdx;      // 0x10
  void* mNode[2];     // 0x14
  bool _1c;
  bool mIsDisabled;   // 0x1d
  s8 mUserData;       // 0x1e
  s8 mId;             // 0x1f
};
static_assert(sizeof(LinkedRaceActor) == 0x20);

} // namespace Audio
