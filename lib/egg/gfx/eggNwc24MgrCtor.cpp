typedef unsigned int u32;
extern "C" {
extern char __vt__Q23EGG8Nwc24Mgr[];
void* __nwa__FUlPQ23EGG4Heapi(unsigned long, void*, int);
void* Nwc24Mgr_construct(void* self, void* heap) {
  char* s=(char*)self;
  *(u32*)(s + 0x18) = (u32)__vt__Q23EGG8Nwc24Mgr;
  void* p = __nwa__FUlPQ23EGG4Heapi(0x4000, heap, 0x20);
  *(void**)s = p;
  *(u32*)(s + 4) = 0;
  *(u32*)(s + 8) = 0;
  *(u32*)(s + 0xc) = 0;
  *(u32*)(s + 0x10) = 0;
  *(u32*)(s + 0x14) = 0;
  return self;
}
}
