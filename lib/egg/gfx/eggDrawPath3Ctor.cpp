typedef unsigned int u32;
extern "C" {
extern void* lbl_802A2D10[];
void* DrawPathBase_construct(void*);
void* __ct__Q23EGG13PostEffectHDRFv(void*);
void* __ct__Q23EGG9DrawPath3Fv(void* self) {
  DrawPathBase_construct(self);
  char* s = (char*)self;
  *(u32*)(s + 4) = (u32)lbl_802A2D10;
  *(u32*)(s + 0x10) = (u32)(lbl_802A2D10 + 3);
  *(u32*)(s + 0x14) = 0;
  void* p = ::operator new(0x50);
  if (p != 0) p = __ct__Q23EGG13PostEffectHDRFv(p);
  *(void**)(s + 0x14) = p;
  return self;
}
}

extern "C" {
void fn_80220AA8();
void DrawPathBase_draw_thunk();
void fn_80220CE0();
void fn_80220CD8();
void fn_80220B8C();
void fn_80220B90();
void DrawPathBase_draw();

void* lbl_802A2D10[] = {
    0,
    0,
    (void*)fn_80220AA8,
    0,
    0,
    (void*)DrawPathBase_draw_thunk,
    (void*)fn_80220CE0,
    (void*)fn_80220CD8,
    (void*)fn_80220B8C,
    (void*)fn_80220B90,
    (void*)DrawPathBase_draw,
    0,
};
}
