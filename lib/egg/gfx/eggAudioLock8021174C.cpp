extern "C" {
void OSLockMutex(void*);
void OSUnlockMutex(void*);
void* GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(void*);
void* SoundHeapMgr_getCurrentLevel_8021174C(void* self) {
  char* s=(char*)self;
  void* lock = s + 8;
  OSLockMutex(lock);
  void* r = GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(s + 0x20);
  OSUnlockMutex(lock);
  return r;
}
}
