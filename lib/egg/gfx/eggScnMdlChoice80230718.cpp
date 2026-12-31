typedef unsigned int u32; typedef unsigned short u16;
extern "C" u16 ScnMdlEx_getViewMtxCount(void* self) {
  char* s=(char*)self;
  u32 m = *(u32*)(s + 4);
  switch (m) {
  case 0: case 1: return *(u16*)(*(char**)s + 0x102);
  case 2: case 3: case 4: return 0;
  default: return 0;
  }
}
