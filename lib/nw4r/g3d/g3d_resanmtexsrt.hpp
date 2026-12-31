// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>

namespace nw4r {
namespace g3d {

struct ResAnmTexSrtInfoData {
  u16 numFrame;     // 0x00
  u16 numMaterial;  // 0x02
  u32 texMtxMode;   // 0x04
  AnmPolicy policy; // 0x08
};

struct ResAnmTexSrtData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toTexSrtDataDic;       // 0x10
  s32 name;                  // 0x14
  s32 originalPath;          // 0x18
  s32 toUserData;            // 0x1c
  ResAnmTexSrtInfoData info; // 0x20
};

NW4R_G3D_RES_ANM(ResAnmTexSrt, "g3d_resanmtexsrt_ac.h", 0x26);

} // namespace g3d
} // namespace nw4r
