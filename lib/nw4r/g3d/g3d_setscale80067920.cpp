typedef unsigned int u32;
typedef float f32;
struct WorldMtxManipRaw { void* mpM; f32* mpS; u32* mpWMAttr; };
extern "C" {
extern const f32 lbl_80387C98;
void WorldMtxManip_SetScale(WorldMtxManipRaw* self, f32 x, f32 y, f32 z) {
  self->mpS[0] = x;
  self->mpS[1] = y;
  self->mpS[2] = z;
  if (x == y && x == z) {
    if (lbl_80387C98 == x) {
      *self->mpWMAttr |= 0x40000000u;
    } else {
      *self->mpWMAttr |= 0x10000000u;
      *self->mpWMAttr &= 0x3FFFFFFFu;
    }
  } else {
    *self->mpWMAttr &= 0x0FFFFFFFu;
  }
}
}
