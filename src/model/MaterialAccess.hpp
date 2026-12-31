#pragma once

#include <nw4r/g3d/g3d_checks.hpp>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/g3d/g3d_scnmdl.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexMap.h>
#include <rvl/gx/gxTexture.h>

#include "model/ModelDirector.hpp"

typedef enum _GXTevKColorID GXTevKColorID;

// Only what the game code needs from the library classes that change materials.
namespace nw4r {
namespace g3d {

class ResTexObj {
public:
  explicit ResTexObj(void* data) : mPtr(data) {}
  GXTexObj* GetTexObj(GXTexMapID id);

private:
  void* mPtr;
};

struct ResMatTevColorData;

class ResMatTevColor {
public:
  explicit ResMatTevColor(void* data = nullptr) : mPtr(data) {
    if ((u32)data & 0x3) {
      failResTexObjPointer();
    }
  }
  explicit ResMatTevColor(ResMatTevColorData* data) : mPtr(data) {
    if ((u32)data & 0x1f) {
      failResMatTevColorPointer();
    }
  }
  void GXSetTevColor(GXTevRegID id, GXColor color);
  bool GXGetTevKColor(GXTevKColorID id, GXColor* color) const;
  void GXSetTevKColor(GXTevKColorID id, GXColor color);
  void DCStore(bool sync);

private:
  void* mPtr;
};

// Display lists that set the registers of a material
struct ResMatDLData {
  u8 _00[0x20];
  u8 mTevColor[0x80]; // 0x20
};

struct ResMatData {
  u8 _00[0xc];
  u32 mId;             // 0x0c
  u8 _10[0x3c - 0x10];
  s32 mDLOffset;       // 0x3c, from the start of this struct, 0 if there are none
  u32 mTexObjData;     // 0x40, first word of the texture objects
};

class ResMat {
public:
  // For a null pointer the check folds away, but the compiler still keeps its two texts.
  explicit ResMat(void* data = nullptr) : mPtr(static_cast<ResMatData*>(data)) {
    if ((u32)data & 0x3) {
      Panic("g3d_resmat_ac.h", 0x26d, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }
  bool IsValid() const { return mPtr != nullptr; }
  u32 GetID() const { return ref().mId; }
  ResTexObj GetResTexObj() {
    void* data = &ref().mTexObjData;
    if ((u32)data & 0x3) {
      failResTexObjPointer();
    }
    return ResTexObj(data);
  }
  template <typename T> T* ofs_to_ptr(s32 offset) {
    u8* base = (u8*)mPtr;
    if (offset != 0) {
      return (T*)(base + offset);
    } else {
      return nullptr;
    }
  }
  ResMatTevColor GetResMatTevColor() {
    ResMatTevColorData* data = (ResMatTevColorData*)ofs_to_ptr<ResMatDLData>(ref().mDLOffset)->mTevColor;
    return ResMatTevColor(data);
  }

  static void failConst(const char* function) {
    Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), function);
  }

private:
  static const char* className() { return "ResMat"; }

  ResMatData& ref() {
    if (!IsValid()) {
      Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), FunctionName<ThisFile, ResMatData>::ref());
    }
    return *mPtr;
  }
  const ResMatData& ref() const {
    if (!IsValid()) {
      failConst(FunctionName<ThisFile, const ResMatData>::ref());
    }
    return *mPtr;
  }

  ResMatData* mPtr;
};

} // namespace g3d
} // namespace nw4r

//! A color that is made from a GXColor in one word access. The compiler builds it in the place of the argument.
struct MaterialColor : public GXColor {
  MaterialColor(u32 rgba) { *(u32*)this = rgba; }
  MaterialColor(const GXColor& color) { *(u32*)this = *(const u32*)&color; }
};

// GXSetTevColor of the class above, with the argument type that the game code needs
extern "C" void GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor(
    nw4r::g3d::ResMatTevColor* self, GXTevRegID id, MaterialColor color);
