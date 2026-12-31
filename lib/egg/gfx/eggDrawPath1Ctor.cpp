typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef short s16;
extern "C" {
extern void* lbl_802A2D40[];
extern u8 lbl_80388CB8, lbl_80388CB9, lbl_80388CBA, lbl_80388CBB;
void* DrawPathBase_construct(void*);
void* __ct__Q23EGG9DrawPath1Fv(void* self) {
  DrawPathBase_construct(self);
  char* s = (char*)self;
  *(u32*)(s + 4) = (u32)lbl_802A2D40;
  *(u32*)(s + 0x10) = (u32)(lbl_802A2D40 + 3);
  *(u16*)(s + 0x14) = 0;
  *(u8*)(s + 0x16) = 0;
  *(u32*)(s + 0x18) = 0;
  *(u32*)(s + 0x1c) = 0;
  *(u8*)(s + 0x20) = lbl_80388CB8;
  *(u8*)(s + 0x21) = lbl_80388CB9;
  *(u8*)(s + 0x22) = lbl_80388CBA;
  *(u8*)(s + 0x23) = lbl_80388CBB;
  *(u32*)(s + 0x24) = 2;
  *(u32*)(s + 0x28) = 0;
  *(s16*)(s + 0x2c) = -1;
  *(u8*)(s + 0x2e) = 4;
  return self;
}
}

extern "C" {
void DrawPathShadowVolume_destroy();
void DrawPathBase_draw_thunk();
void DrawPathShadowVolume_destroy_thunk();
void DrawPathShadowVolume_getScnProcCount();
void DrawPathBase_calcImpl();
void DrawPathShadowVolume_drawImpl();
void DrawPathBase_draw();

void* lbl_802A2D40[] = {
    0,
    0,
    (void*)DrawPathShadowVolume_destroy,
    0,
    0,
    (void*)DrawPathBase_draw_thunk,
    (void*)DrawPathShadowVolume_destroy_thunk,
    (void*)DrawPathShadowVolume_getScnProcCount,
    (void*)DrawPathBase_calcImpl,
    (void*)DrawPathShadowVolume_drawImpl,
    (void*)DrawPathBase_draw,
    0,
};
}
