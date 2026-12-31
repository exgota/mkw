#pragma once

#include <nw4r/g3d/g3d_rescommon.hpp>
#include <rvl/gx/gxTexFmt.h>

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace nw4r {
namespace g3d {

struct ResTexData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toTexData;             // 0x10
  s32 name;                  // 0x14
  u32 flag;                  // 0x18
  u16 width;                 // 0x1c
  u16 height;                // 0x1e
  GXTexFmt fmt;              // 0x20
  u32 mipmap_level;          // 0x24
  f32 min_lod;               // 0x28
  f32 max_lod;               // 0x2c
  s32 original_path;         // 0x30
  s32 toResUserData;         // 0x34
};

class ResTex : public ResCommon<ResTexData> {
public:
  explicit ResTex(void* data) : ResCommon<ResTexData>(data) {}

  ResTexData& ref() {
    if (!IsValid()) {
      Panic("g3d_restex_ac.h", 0x26, "%s::%s: Object not valid.", className(), __FUNCTION__);
    }
    return *ptr();
  }

  const ResTexData& ref() const {
    if (!IsValid()) {
      Panic("g3d_restex_ac.h", 0x26, "%s::%s: Object not valid.", className(), __FUNCTION__);
    }
    return *ptr();
  }

  static const char* className() { return "ResTex"; }

  bool GetTexObjParam(void** ppTexData, u16* pWidth, u16* pHeight,
                      GXTexFmt* pFormat, f32* pMinLod, f32* pMaxLod,
                      u8* pMipMap) const;

  u16 GetWidth() const { return ref().width; }
  u16 GetHeight() const { return ref().height; }
  void* GetTexData() { return ofs_to_ptr<void>(ref().toTexData); }
};

} // namespace g3d
} // namespace nw4r
