typedef unsigned int u32;
struct VBase { virtual void f0(); virtual void f1(); virtual void f2(); virtual void* f3(u32, int); };
extern "C" {
extern void* sCurrentHeap__Q23EGG4Heap;
void* AJPGCreator_construct(void* self, u32 a4, void* heap) {
  char* s=(char*)self;
  *(void**)s = 0;
  *(u32*)(s + 4) = a4;
  if (heap == 0) heap = sCurrentHeap__Q23EGG4Heap;
  void* p = ((VBase*)heap)->f3(a4, 0x20);
  *(void**)s = p;
  return self;
}
}
