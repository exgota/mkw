typedef unsigned int u32;
extern "C" {
void SimpleAudioMgr_closeArchive(void*);
void ExpAudioMgr_closeArchive(void* self) {
  SimpleAudioMgr_closeArchive(self);
  *(u32*)((char*)self + 0x844) = 0;
}
}
