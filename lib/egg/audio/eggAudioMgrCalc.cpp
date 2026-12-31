extern "C" {
void AudioSystem_calc(void*);
void stopAllSound__Q23EGG9ArcPlayerFv(void*);
void calc__Q23EGG9ArcPlayerFv(void*);
void calc__Q23EGG14SimpleAudioMgrFv(void* self) {
  AudioSystem_calc((char*)self + 0x5d0);
  if (*(int*)((char*)self + 0x5d4) == 2) {
    stopAllSound__Q23EGG9ArcPlayerFv((char*)self + 0xf8);
  }
  calc__Q23EGG9ArcPlayerFv((char*)self + 0xf8);
}
}
