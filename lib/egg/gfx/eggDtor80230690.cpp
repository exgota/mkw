typedef unsigned short u16; typedef unsigned int u32;
struct PVBase { char pad[0x14]; };
struct PV : PVBase { virtual void f0(int); virtual void f1(int); };
extern "C" {
extern char lbl_802A31C8[];
__declspec(noinline) void* ScnMdlEx_destroy(void* self, int flags) {
  if (self != 0) {
    char* s = (char*)self;
    u16 f = *(u16*)(s + 8);
    *(u32*)(s + 0x10) = (u32)lbl_802A31C8;
    if ((f & 1) != 0) {
      PV* p = *(PV**)(s + 0xc);
      if (p != 0) p->f0(1);
    }
    if (flags > 0) ::operator delete(self);
  }
  return self;
}
}
