typedef unsigned char u8; typedef float f32;
#include <egg/math/eggMath.hpp>
extern "C" {
extern const f32 lbl_80388FC8, lbl_80388FDC;

struct ScreenSize {
  char unk_00[0x10];
  f32 width;  // 0x10
  f32 height; // 0x14
};
struct PerspectiveProjection {
  void* vtable;
  const ScreenSize* screen; // 0x04
  f32 nearZ;                // 0x08
  char unk_0C[0x10];
  f32 tangent; // 0x1c
  f32 aspect;  // 0x20

};
// Half the height of the view at a distance.
inline f32 getTop(f32 distance, f32 tangent) { return distance * tangent; }
struct Point2 {
  f32 x, y;
};
struct Point3 {
  f32 x, y, z;
};

// A screen position on the near plane, in view space.
void fn_80239CDC(Point3* out, PerspectiveProjection* self, const Point2* position) {
  f32 width = self->screen->width;
  f32 height = self->screen->height;
  f32 halfWidth = lbl_80388FC8 * width;
  f32 halfHeight = lbl_80388FC8 * height;
  f32 x = position->x - halfWidth;
  f32 y = halfHeight - position->y;
  x /= halfWidth;
  y /= halfHeight;
  f32 top = getTop(self->nearZ, self->tangent);
  f32 z = -self->nearZ;
  f32 right = self->aspect * top;
  out->z = z;
  out->y = y * top;
  out->x = x * right;
}

__declspec(noinline) void fn_80239D3C(void* self, float fov) {
  f32 a = lbl_80388FC8 * fov;
  *(f32*)((char*)self + 0x10) = fov;
  f32 angle = a * lbl_80388FDC;
  *(f32*)((char*)self + 0x14) = EGG::Math<float>::sin(angle);
  *(f32*)((char*)self + 0x18) = EGG::Math<float>::cos(angle);
  *(f32*)((char*)self + 0x1c) = EGG::Math<float>::tan(angle);
}
void fn_80239DAC(void* self, float f) {
  *(f32*)((char*)self + 0x20) = f;
}
}
