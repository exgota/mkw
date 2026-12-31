typedef unsigned int u32;

extern "C" {
extern u32* lbl_80386DB0;
void openDvdArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeap(void*, const void*, void*);
void openNandArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeap(void*, const void*, void*);
void openCntArchive__Q23EGG9ArcPlayerFPCcPvPQ34nw4r3snd9SoundHeap(void*, const void*, void*, void*);
void setupMemoryArchive__Q23EGG9ArcPlayerFPCvPQ34nw4r3snd9SoundHeap(void*, const void*, void*);
void closeArchive__Q23EGG9ArcPlayerFv(void*);
void loadGroup__Q23EGG9ArcPlayerFUiPQ34nw4r3snd9SoundHeapUl(void*, u32, void*, u32);
void loadGroup__Q23EGG9ArcPlayerFiPQ34nw4r3snd9SoundHeapUl(void*, int, void*, u32);
void loadGroup__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeapUl(void*, const void*, void*, u32);
void* detail_SetupSound__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerbPCQ44nw4r3snd14SoundStartable9StartInfo(void*, void*, u32, void*, void*, void*, void*);
void SoundArchivePlayerMgr_destroy(void*, int);
void __dt__Q23EGG14SimpleAudioMgrFv(void*, int);

void SimpleAudioMgr_openDVDArchive(void* s, const void* a, void* b) {
  openDvdArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeap((char*)s + 0xf8, a, b);
}
void SimpleAudioMgr_openNANDArchive(void* s, const void* a, void* b) {
  openNandArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeap((char*)s + 0xf8, a, b);
}
void SimpleAudioMgr_openMemoryArchive(void* s, const void* a, void* b, void* c) {
  openCntArchive__Q23EGG9ArcPlayerFPCcPvPQ34nw4r3snd9SoundHeap((char*)s + 0xf8, a, b, c);
}
void SimpleAudioMgr_setupMemoryArchive(void* s, const void* a, void* b) {
  setupMemoryArchive__Q23EGG9ArcPlayerFPCvPQ34nw4r3snd9SoundHeap((char*)s + 0xf8, a, b);
}
void SimpleAudioMgr_closeArchive(void* s) { closeArchive__Q23EGG9ArcPlayerFv((char*)s + 0xf8); }
void SimpleAudioMgr_loadGroup_80213644(void* s, u32 a, void* b, u32 c) {
  loadGroup__Q23EGG9ArcPlayerFUiPQ34nw4r3snd9SoundHeapUl((char*)s + 0xf8, a, b, c);
}
void SimpleAudioMgr_loadGroup_8021364C(void* s, int a, void* b, u32 c) {
  loadGroup__Q23EGG9ArcPlayerFiPQ34nw4r3snd9SoundHeapUl((char*)s + 0xf8, a, b, c);
}
void SimpleAudioMgr_loadGroup_80213654(void* s, const void* a, void* b, u32 c) {
  loadGroup__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeapUl((char*)s + 0xf8, a, b, c);
}
__declspec(noinline) void* SoundArchivePlayerMgr_setupSound(void* s, void* a, u32 b, void* c,
                                        void* d, int e, void* f) {
  u32* g = lbl_80386DB0;
  if (g != 0 && (g[2] != 0 || g[1] != 0)) {
    return (void*)0x80;
  }
  return detail_SetupSound__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound14AmbientArgInfoPQ44nw4r3snd6detail19ExternalSoundPlayerbPCQ44nw4r3snd14SoundStartable9StartInfo(s, a, b, c, d, (void*)g, f);
}
void IAudioMgr_initialize() {}
void SoundArchivePlayerMgr_setupSound_thunk(void* s, void* a, u32 b, void* c, void* d, int e, void* f) {
  SoundArchivePlayerMgr_setupSound((char*)s - 0xc, a, b, c, d, e, f);
}
void SoundArchivePlayerMgr_destroy_thunk(void* s, int flags) { SoundArchivePlayerMgr_destroy((char*)s - 0xc, flags); }
void SimpleAudioMgr_destroy(void* s, int flags) {
  __dt__Q23EGG14SimpleAudioMgrFv((char*)s - 0xf8, flags);
}
}
