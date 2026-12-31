typedef unsigned int u32;
struct PVBase { char pad[0x24]; };
struct PV : PVBase { virtual void f0(int); virtual void f1(int); };
static inline void virtualDelete(void* p) { ((PV*)p)->f0(1); }
extern "C" {
extern char lbl_802A2D10[], lbl_802A2CB0[];
void __dt__Q23EGG8IScnProcFv(void*, int);
void* fn_80220AA8(void* self, int flags) {
  if (self != 0) {
    void* p = *(void**)((char*)self+0x14);
    *(u32*)((char*)self+4) = (u32)lbl_802A2D10;
    *(u32*)((char*)self+0x10) = (u32)(lbl_802A2D10+0xc);
    if (p != 0) virtualDelete(p);
    *(void**)((char*)self+0x14) = 0;
    if (self != 0) __dt__Q23EGG8IScnProcFv((char*)self+8, 0);
    if (flags > 0) ::operator delete(self);
  }
  return self;
}
}
