typedef unsigned int u32;
struct VBase { virtual u32 f1(u32); virtual u32 f2(); };
extern "C" {
int OSReceiveMessage(void*, void*, int);
int OSSendMessage(void*, u32, int);
u32 SaveState__Q34nw4r3snd9SoundHeapFv(void*);
void SoundHeapMgr_saveState_802117A0(void* self) {
  char* s=(char*)self;
  u32 msg;
  if (OSReceiveMessage(s + 0x60, &msg, 0) != 0) {
    u32 r = ((VBase*)self)->f1(msg);
    OSSendMessage(s + 0xc0, r, 0);
  }
  if (OSReceiveMessage(s + 0x90, &msg, 0) != 0) {
    u32 r = SaveState__Q34nw4r3snd9SoundHeapFv(s + 4);
    OSSendMessage(s + 0xc0, r, 0);
  }
  if (OSReceiveMessage(s + 0x30, &msg, 0) != 0) {
    u32 r = ((VBase*)self)->f2();
    OSSendMessage(s + 0xc0, r, 0);
  }
}
}
