#include "GessoActor.hpp"

extern "C" void at_0x0c__Q34nw4r3snd12Sound3DActorFPvPQ44nw4r3snd6detail10BasicSound(
    void*, void*, void*);

extern "C" void AudioGessoActor_detail_UpdateAmbientArg(Audio::GessoActor* actor, void* param, void* sound) {
  actor->setSoundParams(param, sound);
  at_0x0c__Q34nw4r3snd12Sound3DActorFPvPQ44nw4r3snd6detail10BasicSound(
      actor, param, sound);
}
