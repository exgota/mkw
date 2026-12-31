typedef unsigned int u32;
typedef unsigned short u16;

extern "C" {
extern void* lbl_802A2C20[];
void __ct__Q23EGG12ScreenEffectFv(void*);

void* DrawPathBase_construct(void* self) {
  __ct__Q23EGG12ScreenEffectFv(self);
  char* s = (char*)self;
  *(u32*)(s + 8) = 0;
  *(u16*)(s + 0xc) = 0;
  *(u32*)(s + 4) = (u32)lbl_802A2C20;
  *(u32*)(s + 0x10) = (u32)(lbl_802A2C20 + 3);
  return self;
}

void* ScreenEffect_destroy(void* self, int flags) {
  if (self != 0 && flags > 0) ::operator delete(self);
  return self;
}
}

extern "C" {
void DrawPathBase_destroy();
void DrawPathBase_draw_thunk();
void DrawPathBase_destroy_thunk();
void DrawPathBase_calcImpl();
void DrawPathBase_draw();

void* lbl_802A2C20[] = {
    0,
    0,
    (void*)DrawPathBase_destroy,
    0,
    0,
    (void*)DrawPathBase_draw_thunk,
    (void*)DrawPathBase_destroy_thunk,
    0,
    (void*)DrawPathBase_calcImpl,
    0,
    (void*)DrawPathBase_draw,
    0,
};
}
