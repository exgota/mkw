typedef unsigned int u32;

struct IAudioMgrArg {
  void* heap;
  u32 field4;
  u32 sndThreadPriority;
  u32 dvdThreadPriority;
  u32 sndThreadStackSize;
  u32 dvdThreadStackSize;
  u32 blocks;
  u32 field1C;
};

extern "C" void SimpleAudioMgrArg_construct(IAudioMgrArg* arg) {
  arg->heap = 0;
  arg->sndThreadPriority = 4;
  arg->dvdThreadPriority = 3;
  arg->field4 = 0;
  arg->sndThreadStackSize = 0;
  arg->dvdThreadStackSize = 0;
  arg->blocks = 1;
  arg->field1C = 0x8CA000;
}
