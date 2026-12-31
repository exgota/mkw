typedef float f32; typedef unsigned char u8;
extern "C" {
u8 lbl_80386EF0;
extern const f32 lbl_80385FA0, lbl_80388FC0;
void SetPerspective__Q34nw4r3g3d6CameraFffff(void*, f32, f32, f32, f32);
void fn_80239DB4(void* s, void* cam) {
  char* p = (char*)s;
  f32 x;
  if (lbl_80386EF0 != 0) x = lbl_80385FA0;
  else x = lbl_80388FC0;
  SetPerspective__Q34nw4r3g3d6CameraFffff(cam, *(f32*)(p + 0x10), *(f32*)(p + 0x20) * x, *(f32*)(p + 8), *(f32*)(p + 0xc));
}
}
