// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Audio/Actors/ObjectActor.hpp
#pragma once

#include "sound/LinkedRaceActor.hpp"

namespace Audio {

/// Library part of the actor that comes before LinkedRaceActor
class Sound3DActorBase {
public:
  virtual ~Sound3DActorBase();
  virtual void sound3DActorVf0c();
  virtual void sound3DActorVf10();
  virtual void setupSound();
  virtual void setupSoundWithAmbientInfo();
  u8 _04[0x54 - 0x04];
};

class Audio3DActorBase {
public:
  virtual ~Audio3DActorBase();
  virtual void audio3DActorVf0c();
  virtual void audio3DActorVf10();
  virtual void audio3DActorVf14();
  virtual void audio3DActorVf18();
  virtual void audio3DActorVf1c();
  virtual void audio3DActorVf20();
  virtual void audio3DActorVf24();
  virtual void audio3DActorVf28();
  virtual void audio3DActorVf2c();
  virtual void audio3DActorVf30();
  virtual void audio3DActorVf34();
  virtual void audio3DActorVf38();
  virtual void audio3DActorVf3c();
  virtual void audio3DActorVf40();
  virtual void audio3DActorVf44();
  virtual void audio3DActorVf48();
  virtual void audio3DActorVf4c();
  virtual void audio3DActorVf50();
  virtual void audio3DActorVf54();
  virtual void audio3DActorVf58();
  virtual void audio3DActorVf5c();
  u8 _04[0x40 - 0x04];
};

class ActorBase : public Sound3DActorBase, public Audio3DActorBase {};

class RaceActor : public ActorBase, public LinkedRaceActor {
public:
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
  virtual void setupBrasd(void* file);
  virtual void updateBrasdFrame(f32 frame);
  virtual void update();
};

class ObjectActor : public RaceActor {
public:
  ObjectActor();
  virtual ~ObjectActor();
  virtual void link(void* subject, u16 objectId);
  virtual void unlink();
  u8 _b4[0xb8 - 0xb4];
};
static_assert(sizeof(ObjectActor) == 0xb8);

class ObjectActorType2 : public RaceActor {
public:
  ObjectActorType2();
  u8 _b4[0xf8 - 0xb4];
};
static_assert(sizeof(ObjectActorType2) == 0xf8);

class ObjectActorAnim : public RaceActor {
public:
  ObjectActorAnim();
  u8 _b4[0xfc - 0xb4];
};
static_assert(sizeof(ObjectActorAnim) == 0xfc);

} // namespace Audio
