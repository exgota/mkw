// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>

namespace nw4r {
namespace g3d {

struct ResAnmShpInfoData {
  u16 numFrame;     // 0x00
  u16 numVtxName;   // 0x02
  AnmPolicy policy; // 0x04
};

struct ResAnmShpData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toShpDataDic;          // 0x10
  s32 toVtxNameArray;        // 0x14
  s32 name;                  // 0x18
  s32 originalPath;          // 0x1c
  s32 toUserData;            // 0x20
  ResAnmShpInfoData info;    // 0x24
};

NW4R_G3D_RES_ANM(ResAnmShp, "g3d_resanmshp_ac.h", 0xa6);

} // namespace g3d
} // namespace nw4r
