extern "C" {
void __dt__Q34nw4r3snd18SoundArchivePlayerFv(void*, int);

void* SoundArchivePlayerMgr_destroy(void* self, int flags) {
  if (self != 0) {
    __dt__Q34nw4r3snd18SoundArchivePlayerFv(self, 0);
    if (flags > 0) {
      ::operator delete(self);
    }
  }
  return self;
}
}
