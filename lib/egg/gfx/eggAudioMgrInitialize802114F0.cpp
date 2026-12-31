typedef unsigned char u8; typedef unsigned int u32; typedef float f32;
extern "C" {
u32 lbl_80386D98, lbl_80386D9C;
void initialize__Q23EGG14SimpleAudioMgrFv(void*);
void Sound3DListener_SetInteriorSize(void*, f32);
void Sound3DListener_SetMaxVolumeDistance(void*, f32);
void Sound3DListener_SetUnitDistance(void*, f32);
void initializeFx__Q23EGG10AudioFxMgrFPQ34nw4r3snd9SoundHeapPQ33EGG10AudioFxMgr13AudioFxMgrArg(void*, void*, void*);
void SaveState__Q34nw4r3snd9SoundHeapFv(void*);
void ExpAudioMgr_initialize(void* self, void* arg) {
  char* s=(char*)self;
  initialize__Q23EGG14SimpleAudioMgrFv(self);
  if (*(u8*)(s+4) != 0) {
    int i;
    char* a=(char*)arg;
    char* p;
    if (arg != 0) a = a + 0x20;
    *(u32*)(s+0x6d8)=*(u32*)(a+0);
    *(f32*)(s+0x6dc)=*(f32*)(a+0x34);
    *(f32*)(s+0x6e0)=*(f32*)(a+0x38);
    p = s + 0x6e4;
    i = 0;
    for (; i<4; i++) {
      Sound3DListener_SetInteriorSize(p, *(f32*)(a+4));
      Sound3DListener_SetMaxVolumeDistance(p, *(f32*)(a+0x14));
      Sound3DListener_SetUnitDistance(p, *(f32*)(a+0x24));
      a += 4;
      p += 0x58;
    }
    lbl_80386D98 = *(u32*)(s+0x5bc);
    lbl_80386D9C = (u32)(s+0x6bc);
    if (*(u32*)(s+0x28) != 0) {
      if (arg != 0) arg = (char*)arg + 0x5c;
      initializeFx__Q23EGG10AudioFxMgrFPQ34nw4r3snd9SoundHeapPQ33EGG10AudioFxMgr13AudioFxMgrArg(s+0x84c, s+0xc, arg);
      SaveState__Q34nw4r3snd9SoundHeapFv(s+0xc);
    }
  }
}
}
