typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void LightMap_doupdate(void*);
void frameReset__Q23EGG19LightTextureManagerFv(void* self) {
  LightMap_doupdate(self);
  u8 f = *(u8*)((char*)self + 4);
  *(u32*)((char*)self + 0x10) = 0;
  *(u8*)((char*)self + 4) = (u8)(f & ~2);
}
}
