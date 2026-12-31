typedef unsigned int u32;

extern "C" {
void __dt__Q34nw4r3snd18SoundArchivePlayerFv(void*, int);
void AudioSystem_destroy(void*, int);
void __dt__Q23EGG9ArcPlayerFv(void*, int);
void SoundHeapMgr_destroySoundHeap(void*);
void __dt__Q34nw4r3snd9SoundHeapFv(void*, int);
extern char lbl_802A2950[];

void* __dt__Q23EGG14SimpleAudioMgrFv(void* self, int flags) {
  if (self != 0) {
    if ((char*)self + 0x5dc != 0) {
      __dt__Q34nw4r3snd18SoundArchivePlayerFv((char*)self + 0x5dc, 0);
    }
    AudioSystem_destroy((char*)self + 0x5d0, 0);
    __dt__Q23EGG9ArcPlayerFv((char*)self + 0xf8, 0);
    char* p = (char*)self + 8;
    if (p != 0) {
      *(u32*)p = (u32)lbl_802A2950;
      SoundHeapMgr_destroySoundHeap(p);
      __dt__Q34nw4r3snd9SoundHeapFv(p + 4, -1);
    }
    if (flags > 0) {
      ::operator delete(self);
    }
  }
  return self;
}

struct Arg {
  void* heap;
  u32 f4;
  int sndPrio;
  int dvdPrio;
  u32 sndStack;
  u32 dvdStack;
  u32 blocks;
  u32 field1C;
};
struct SoundSystemParam {
  int a, b, c, d;
  SoundSystemParam() : a(4), b(0x4000), c(3), d(0x4000) {}
};

void AIInit(int);
void AXInit();
void __ct__Q23EGG9AllocatorFPQ23EGG4Heapl(void*, void*, int);
void SoundHeapMgr_createSoundHeap(void*, void*, u32);
void __dt__Q23EGG9AllocatorFv(void*, int);
void InitSoundSystem__Q34nw4r3snd11SoundSystemFll(int, int);
u32 GetRequiredMemSize__Q34nw4r3snd11SoundSystemFRCQ44nw4r3snd11SoundSystem16SoundSystemParam(void*);
void* Alloc__Q34nw4r3snd9SoundHeapFUlPFPvUlPv_vPv(void*, u32, void*, void*);
void InitSoundSystem__Q34nw4r3snd11SoundSystemFRCQ44nw4r3snd11SoundSystem16SoundSystemParamPvUl(void*, void*, u32);
void setSteamBlocks__Q23EGG9ArcPlayerFUl(void*, u32);

void initialize__Q23EGG14SimpleAudioMgrFv(void* self, Arg* arg) {
  AIInit(0);
  AXInit();
  if (arg->field1C != 0 && arg->heap != 0) {
    char alloc[0x20];
    __ct__Q23EGG9AllocatorFPQ23EGG4Heapl(alloc, arg->heap, 0x20);
    SoundHeapMgr_createSoundHeap((char*)self + 8, alloc, arg->field1C);
    __dt__Q23EGG9AllocatorFv(alloc, -1);
  }
  if (arg->sndStack == 0 && arg->dvdStack == 0) {
    InitSoundSystem__Q34nw4r3snd11SoundSystemFll(arg->sndPrio, arg->dvdPrio);
  } else {
    if (arg->sndStack == 0) arg->sndStack = 0x4000;
    if (arg->dvdStack == 0) arg->dvdStack = 0x4000;
    SoundSystemParam param;
    param.a = arg->sndPrio;
    param.b = arg->sndStack;
    param.c = arg->dvdPrio;
    param.d = arg->dvdStack;
    u32 size = GetRequiredMemSize__Q34nw4r3snd11SoundSystemFRCQ44nw4r3snd11SoundSystem16SoundSystemParam((void*)&param);
    void* ptr = Alloc__Q34nw4r3snd9SoundHeapFUlPFPvUlPv_vPv((char*)self + 0xc, size, 0, 0);
    InitSoundSystem__Q34nw4r3snd11SoundSystemFRCQ44nw4r3snd11SoundSystem16SoundSystemParamPvUl((void*)&param, ptr, size);
  }
  setSteamBlocks__Q23EGG9ArcPlayerFUl((char*)self + 0xf8, arg->blocks);
  *((unsigned char*)self + 4) = 1;
}
}
