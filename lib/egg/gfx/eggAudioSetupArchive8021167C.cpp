typedef unsigned int u32;
extern "C" {
int SimpleAudioMgr_setupMemoryArchive(void*);
u32 GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(void*, void*);
void* Alloc__Q34nw4r3snd9SoundHeapFUlPFPvUlPv_vPv(void*, u32, void*, void*);
void Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(void*, void*, void*, u32);
int ExpAudioMgr_setupMemoryArchive_8021167C(void* self) {
  char* s=(char*)self;
  void* archive;
  u32 size;
  int res = SimpleAudioMgr_setupMemoryArchive(self);
  if (res != 0) {
    archive = *(void**)(s+0x100);
    *(void**)(s+0x844) = archive;
    if (archive != 0) {
      size = GetRequiredMemSize__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchive(s+0x6bc, archive);
      void* mem = Alloc__Q34nw4r3snd9SoundHeapFUlPFPvUlPv_vPv(s+0xc, size, 0, 0);
      Setup__Q34nw4r3snd14Sound3DManagerFPCQ34nw4r3snd12SoundArchivePvUl(s+0x6bc, archive, mem, size);
    }
  }
  return res;
}
}
