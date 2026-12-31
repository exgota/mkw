// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>
#include <nw4r/g3d/g3d_rescommon.hpp>
#include <nw4r/math/mathTypes.hpp>

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace nw4r {
namespace g3d {

struct ResNodeData {
  enum Flag { FLAG_VISIBLE = 1 << 8 };

  u32 size;         // 0x00
  s32 toResMdlData; // 0x04
  s32 name;         // 0x08
  u32 id;           // 0x0c
  u32 mtxID;        // 0x10
  u32 flags;        // 0x14
  u32 billboardMode;          // 0x18
  u32 billboardRefNodeID;     // 0x1c
  math::VEC3 scale;           // 0x20
  math::VEC3 rot;             // 0x2c
  math::VEC3 translate;       // 0x38
  math::VEC3 volumeMin;       // 0x44
  math::VEC3 volumeMax;       // 0x50
  s32 toParentNode;           // 0x5c
  s32 toChildNode;            // 0x60
  s32 toNextSibling;          // 0x64
  s32 toPrevSibling;          // 0x68
};

class ResNode : public ResCommon<ResNodeData> {
public:
  explicit ResNode(void* data) : ResCommon<ResNodeData>(data) {}

  bool IsValid() const { return ptr() != nullptr; }

  // The original constructor has this check. It is separate here because other files use the plain constructor.
  static void checkAlignment(const void* data) {
    if ((u32)data & 0x3) {
      Panic("g3d_resnode_ac.h", 0x2c, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }

  static const char* className() { return "ResNode"; }

  // The messages of the two versions of ref() are separate because the original has the text
  // twice. Each one is written before its ref(), which gives the texts their original order.
  static void fail(const char* function) {
    Panic("g3d_resnode_ac.h", 0x2c, "%s::%s: Object not valid.", className(), function);
  }
  ResNodeData& ref() {
    if (!IsValid()) {
      fail(FunctionName<ThisFile, ResNodeData>::ref());
    }
    return *ptr();
  }
  static void failConst(const char* function) {
    Panic("g3d_resnode_ac.h", 0x2c, "%s::%s: Object not valid.", className(), function);
  }
  const ResNodeData& ref() const {
    if (!IsValid()) {
      failConst(FunctionName<ThisFile, const ResNodeData>::ref());
    }
    return *ptr();
  }

  u32 GetID() const {
    if (!IsValid()) {
      Panic("g3d_resnode_ac.h", 0x38, "NW4R:Failed assertion IsValid()");
    }
    if (IsValid()) {
      return ptr()->id;
    }
    return 0;
  }

  void SetScale(f32 x, f32 y, f32 z);
  void SetRotate(f32 x, f32 y, f32 z);
  void SetTranslate(f32 x, f32 y, f32 z);

  void SetVisibility(bool visible) {
    if (!IsValid()) {
      Panic("g3d_resnode_ac.h", 0xaf, "NW4R:Failed assertion IsValid()");
    }
    if (IsValid()) {
      if (visible) {
        ptr()->flags |= ResNodeData::FLAG_VISIBLE;
      } else {
        ptr()->flags &= ~ResNodeData::FLAG_VISIBLE;
      }
    }
  }
};

} // namespace g3d
} // namespace nw4r
