typedef unsigned short u16; typedef unsigned int u32; typedef unsigned char u8;
struct B0 { u32 x; };
struct DPBase : B0 {
  virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
  virtual void f4(); virtual u16 f5();
  void* mpDataSet;
  u16 mNumScnProc;
  u8 pad[6];
};
struct WA {
  virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3();
  virtual void g4(); virtual void g5(); virtual void g6(int, int);
};
extern "C" {
void createScnProc__Q23EGG8IScnProcFUsP12MEMAllocator(void*, u16, void*);
void DrawPathBase_createSceneProc(DPBase* self, void* alloc) {
  createScnProc__Q23EGG8IScnProcFUsP12MEMAllocator((char*)self+8, self->f5(), alloc);
  for (u16 i=0; i<self->f5(); i++) {
    WA* p = *(WA**)((char*)self->mpDataSet + i*12 + 4);
    p->g6(8,1);
    p = *(WA**)((char*)self->mpDataSet + i*12 + 4);
    p->g6(2,1);
    p = *(WA**)((char*)self->mpDataSet + i*12 + 4);
    p->g6(3,1);
    p = *(WA**)((char*)self->mpDataSet + i*12 + 4);
    p->g6(4,1);
    p = *(WA**)((char*)self->mpDataSet + i*12 + 4);
    p->g6(5,1);
  }
}
}
