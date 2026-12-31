// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Audio/Actors/ItemActor.hpp and
// Audio/Actors/RaceActor.hpp
#pragma once

#include "sound/LinkedRaceActor.hpp"

namespace Audio {

/// Library class nw4r::snd::detail::SoundActor
class SoundActorBase {
public:
  virtual ~SoundActorBase();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();

  u8 _04[0x54 - 0x04];
};

/// Part of the actor that knows where the sound comes from and holds its handle
class Actor3DBase {
public:
  virtual ~Actor3DBase();
  virtual void updateAmbientArg(void* arg, const void* sound); // 0x0c
  virtual void vf10();
  virtual void setPosition(const EGG::Vector3f& position); // 0x14
  // Each of these exists for sound ids of two types and for names.
  virtual Handle* tryStartSound(u32 soundId);
  virtual Handle* tryStopAndStartSound(u32 soundId, u32 handleIdToStop);
  virtual Handle* tryStartSoundByLong(u32 soundId);
  virtual Handle* tryStopAndStartSoundByLong(u32 soundId, u32 handleIdToStop);
  virtual Handle* tryStartSound(const char* soundName);
  virtual Handle* tryStopAndStartSound(const char* soundName, u32 handleIdToStop);
  virtual Handle* tryHoldSound(u32 soundId);
  virtual Handle* tryHoldSound(u32 soundId, u32 handleId);
  virtual Handle* tryHoldSoundByLong(u32 soundId);
  virtual Handle* tryHoldSoundByLong(u32 soundId, u32 handleId);
  virtual Handle* tryHoldSound(const char* soundName);
  virtual Handle* tryHoldSound(const char* soundName, u32 handleId);
  virtual Handle* tryPrepareSound(u32 soundId);
  virtual Handle* tryStopAndPrepareSound(u32 soundId, u32 handleIdToStop);
  virtual Handle* tryPrepareSoundByLong(u32 soundId);
  virtual Handle* tryStopAndPrepareSoundByLong(u32 soundId, u32 handleIdToStop);
  virtual Handle* tryPrepareSound(const char* soundName);
  virtual Handle* tryStopAndPrepareSound(const char* soundName, u32 handleIdToStop);

  u8 _04[0x34 - 0x04];
};

/// Sounds of the Blooper on the screen of one player
class GessoActor : public SoundActorBase, public Actor3DBase, public LinkedRaceActor {
public:
  GessoActor();
  virtual ~GessoActor();

  // In the order of the functions in the original virtual function table
  virtual Handle* startSoundLimited(u32 soundId, f32 volume);
  virtual Handle* startNewSoundLimited(u32 soundId, f32 volume);
  virtual Handle* holdSoundLimited(u32 soundId);
  virtual void stopAllSound(s32 fadeOutFrames);
  virtual bool startSound(u32 soundId, Handle* handle);
  virtual bool startSound(u32 soundId, Handle* handle, const void* startInfo);
  virtual bool holdSound(u32 soundId, Handle* handle);
  virtual bool holdSound(u32 soundId, Handle* handle, const void* startInfo);
  virtual void reset();
  virtual EGG::Vector3f& getPosition() const;
  virtual void updateUserParam(u8 param);
  virtual void updateUserParam2(u8 param);
  virtual void disableConditional();
  virtual void updateUserParam3();
  virtual void link(void* subject, u16 objectId);
  virtual void update();
  virtual void setupBrasd(void* file);
  virtual void updateBrasdFrame(f32 frame);

  // Calls setPosition.
  void moveTo(const EGG::Vector3f& position);
};
static_assert(sizeof(GessoActor) == 0xa8);

} // namespace Audio
