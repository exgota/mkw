typedef unsigned char u8;
typedef float f32;

struct LocalProj {
  void* vt;
  unsigned field4;
  f32 nearZ;
  f32 farZ;
  f32 top;
  f32 bottom;
  f32 left;
  f32 right;
};

extern "C" {
extern const f32 lbl_80388FC8, lbl_80388FD4;
void fn_80239B68(LocalProj* p);
void fn_80239BB8(LocalProj* p);

void bokuClass_VF1(void* self) {
  char* s = (char*)self;
  f32 top, bottom, left, right;
  f32 n2 = lbl_80388FD4 * *(f32*)(s + 0x8);
  f32 h = n2 * *(f32*)(s + 0x1c);
  right = h * *(f32*)(s + 0x20);
  bottom = h * lbl_80388FC8;
  right *= lbl_80388FC8;
  u8 flags = *(u8*)(s + 0x2c);
  if ((flags & 1) == 0) {
    left = -right;
  } else {
    left = right;
    right = -right;
  }
  if ((flags & 2) == 0) {
    top = bottom;
    bottom = -bottom;
  } else {
    top = -bottom;
  }
  LocalProj p;
  fn_80239B68(&p);
  p.top = top;
  p.bottom = bottom;
  p.right = right;
  p.left = left;
  f32 farZ = *(f32*)(s + 0xc);
  p.nearZ = *(f32*)(s + 0x8);
  p.farZ = farZ;
  fn_80239BB8(&p);
}
}
