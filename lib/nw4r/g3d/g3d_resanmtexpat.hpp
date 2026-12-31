// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>

namespace nw4r {
namespace g3d {

struct ResAnmTexPatInfoData {
  u16 numFrame;     // 0x00
  u16 numMaterial;  // 0x02
  u16 numTexture;   // 0x04
  u16 numPalette;   // 0x06
  AnmPolicy policy; // 0x08
};

struct ResAnmTexPatData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toTexPatDataDic;       // 0x10
  s32 toTexNameArray;        // 0x14
  s32 toPlttNameArray;       // 0x18
  s32 toResTexArray;         // 0x1c
  s32 toResPlttArray;        // 0x20
  s32 name;                  // 0x24
  s32 originalPath;          // 0x28
  s32 toUserData;            // 0x2c
  ResAnmTexPatInfoData info; // 0x30
};

NW4R_G3D_RES_ANM(ResAnmTexPat, "g3d_resanmtexpat_ac.h", 0x5c);

} // namespace g3d
} // namespace nw4r
