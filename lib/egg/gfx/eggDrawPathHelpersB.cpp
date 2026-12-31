typedef unsigned int u32;
typedef unsigned char u8;

struct B {
  u32 x;
};
struct V : B {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual void f4();
  virtual void f5();
  virtual void f6();
  virtual void f7();
};

extern "C" {
void __dt__Q23EGG8IScnProcFv(void*, int);
void* DrawPathBase_construct(void*);
void DrawPathBase_draw(void*);

void DrawPathBase_calc(void* s) {
  if (*(u8*)s & 1) {
    ((V*)s)->f6();
  }
}
void DrawPathBase_calcImpl() {}
__declspec(noinline) void* DrawPathBase_destroy(void* self, int flags) {
  if (self != 0) {
    __dt__Q23EGG8IScnProcFv((char*)self + 8, 0);
    if (flags > 0) ::operator delete(self);
  }
  return self;
}
__declspec(noinline) void DrawPathBase_draw(void* s) {
  if (*(u8*)s & 1) {
    ((V*)s)->f7();
  }
}
void DrawPathBase_destroy_thunk(void* s, int flags) { DrawPathBase_destroy((char*)s - 8, flags); }
void DrawPathBase_draw_thunk(void* s) { DrawPathBase_draw((char*)s - 8); }
}
