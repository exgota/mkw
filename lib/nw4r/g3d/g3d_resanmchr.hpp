// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>
#include <nw4r/math/mathTypes.hpp>

namespace nw4r {
namespace g3d {

struct ResAnmChrInfoData {
  u16 numFrame;     // 0x00
  u16 numNode;      // 0x02
  AnmPolicy policy; // 0x04
  u32 scalingRule;  // 0x08
};

struct ResAnmChrData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toChrDataDic;          // 0x10
  s32 name;                  // 0x14
  s32 originalPath;          // 0x18
  s32 toUserData;            // 0x1c
  ResAnmChrInfoData info;    // 0x20
};

// Where an animation puts one node
struct ChrAnmResult {
  void GetRotTrans(math::MTX34* out) const;

  u32 flags;       // 0x00
  math::VEC3 s;    // 0x04
  math::VEC3 rawR; // 0x10
  math::MTX34 rt;  // 0x1c
};

NW4R_G3D_RES_ANM_WITH(ResAnmChr, "g3d_resanmchr_ac.h", 0x27,
                      void GetAnmResult(ChrAnmResult* result, u32 node, f32 frame) const;);

} // namespace g3d
} // namespace nw4r
