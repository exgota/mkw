#include <egg/math/eggVector.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexFmt.h>
#include <rvl/gx/gxTexture.h>

namespace EGG {

struct ResTIMG {
  u8 format;          // 0x00
  u8 alphaEnabled;    // 0x01
  u16 width;          // 0x02
  u16 height;         // 0x04
  u8 wrapS;           // 0x06
  u8 wrapT;           // 0x07
  u8 indexTexture;    // 0x08
  u8 colorFormat;     // 0x09
  u16 numColors;      // 0x0A
  u32 paletteOffset;  // 0x0C
  u8 mipmapEnabled;   // 0x10
  u8 doEdgeLOD;       // 0x11
  u8 biasClamp;       // 0x12
  u8 maxAnisotropy;   // 0x13
  u8 minFilter;       // 0x14
  u8 magFilter;       // 0x15
  s8 minLOD;          // 0x16
  s8 maxLOD;          // 0x17
  u8 mipmapCount;     // 0x18
  u8 _19;             // 0x19
  s16 LODBias;        // 0x1A
  s32 imageOffset;    // 0x1C
};

} // namespace EGG

extern "C" {

// GXUtility::getTexMtxID
u8 GXUtility_getTexCoordGenVal(int no) {
  static const u8 ID[] = {0x1E, 0x21, 0x24, 0x27, 0x2A, 0x2D, 0x30, 0x33};
  return ID[no];
}

// GXUtility::setScaleOffsetPerspective
void GXUtility_setScaleOffsetPerspective(f32 p[7], f32 sx, f32 sy, f32 ox, f32 oy) {
  p[1] *= 1.0f / sx;
  p[3] *= 1.0f / sy;
  p[2] += ox;
  p[4] += oy;
}

// GXUtility::getTexObj
void GXUtility_getTexObj(GXTexObj* obj, const EGG::ResTIMG& res) {
  s32 offset = res.imageOffset != 0 ? res.imageOffset : (s32)sizeof(EGG::ResTIMG);
  const u8* pImage = reinterpret_cast<const u8*>(&res) + offset;

  GXInitTexObj(obj, const_cast<u8*>(pImage), res.width, res.height, (GXTexFmt)res.format,
               (int)res.wrapS, (int)res.wrapT, res.mipmapEnabled > 0 ? true : false);
  GXInitTexObjLOD(obj, res.minFilter, res.magFilter, res.minLOD / 8.0f, res.maxLOD / 8.0f,
                  res.LODBias / 100.0f, res.biasClamp, res.doEdgeLOD, res.maxAnisotropy);
}

// GXUtility::getNormalColor
void VecToRgb(GXColor& out, const EGG::Vector3f& n) {
  f32 vx = 0.0f, vy = 0.0f, vz = 0.0f;
  vz = 127.0f + 128.0f * n.z;
  vy = 127.0f + 128.0f * n.y;
  vx = 127.0f + 128.0f * n.x;
  f32 fs[3];
  fs[0] = vx;
  fs[1] = vy;
  fs[2] = vz;
  if (fs[0] < 0.0f) fs[0] = 0.0f; else if (fs[0] > 255.0f) fs[0] = 255.0f;
  if (fs[1] < 0.0f) fs[1] = 0.0f; else if (fs[1] > 255.0f) fs[1] = 255.0f;
  if (fs[2] < 0.0f) fs[2] = 0.0f; else if (fs[2] > 255.0f) fs[2] = 255.0f;
  out.a = fs[0]; out.b = fs[1]; out.g = fs[2];
}

} // extern "C"

