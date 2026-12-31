// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_resnode.hpp>

namespace nw4r {
namespace g3d {

class ResMat;
struct ResShpData;

class ResShp : public ResCommon<ResShpData> {
public:
  explicit ResShp(void* data) : ResCommon<ResShpData>(data) {}
};

struct ResMdlData {
  u8 _00[0x44];
  const char* mirrorMark; // 0x44, null in the file; the game writes here when it mirrors the model
};

class ResMdl : public ResCommon<ResMdlData> {
public:
  explicit ResMdl(void* data) : ResCommon<ResMdlData>(data) {
    if ((u32)data & 0x1f) {
      Panic("g3d_resmdl_ac.h", 0x26, "NW4R:Failed assertion !((u32)p & 0x1f)");
    }
  }

  bool IsValid() const { return ptr() != nullptr; }

  ResNode GetResNode(const char* name) const;
  ResNode GetResNode(u32 id) const;
  ResMat GetResMat(const char* name) const;
  ResMat GetResMat(int idx) const;
  ResMat GetResMat(u32 idx) const;
  u32 GetResMatNumEntries() const;
  ResShp GetResShp(int idx) const;
  u32 GetResShpNumEntries() const;
};

} // namespace g3d
} // namespace nw4r
