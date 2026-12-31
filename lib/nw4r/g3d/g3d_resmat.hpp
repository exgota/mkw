// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_rescommon.hpp>
#include <rvl/gx/gx.h>
#include <string.h>

extern "C" void Panic(const char* file, int line, const char* format, ...);

enum _GXCullMode { GX_CULL_NONE, GX_CULL_FRONT, GX_CULL_BACK, GX_CULL_ALL };
enum _GXTevKColorID;
enum _GXTevRegID { GX_TEVPREV, GX_TEVREG0, GX_TEVREG1, GX_TEVREG2 };
enum _GXIndTexStageID { GX_INDTEXSTAGE0 };
enum _GXTexCoordID { GX_TEXCOORD0 };
enum _GXTexMapID { GX_TEXMAP0 };

namespace nw4r {
namespace g3d {

struct ResGenModeData {
  u8 numTexGens;        // 0x00
  u8 numChans;          // 0x01
  u8 numTevs;           // 0x02
  u8 numInds;           // 0x03
  _GXCullMode cullMode; // 0x04
};

class ResGenMode : public ResCommon<ResGenModeData> {
public:
  explicit ResGenMode(void* data) : ResCommon<ResGenModeData>(data) {
    if ((u32)data & 0x3) {
      Panic("g3d_resmat_ac.h", 0xaf, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }

  bool IsValid() const { return ptr() != nullptr; }

  _GXCullMode GXGetCullMode() const {
    IsValid() ? (void)0 : Panic("g3d_resmat_ac.h", 0xdf, "NW4R:Failed assertion IsValid()");
    return IsValid() ? ptr()->cullMode : GX_CULL_ALL;
  }
  void GXSetCullMode(_GXCullMode mode);
};

struct ResMatMiscData;

class ResMatMisc : public ResCommon<ResMatMiscData> {
public:
  explicit ResMatMisc(void* data) : ResCommon<ResMatMiscData>(data) {}

  void SetLightSetIdx(int idx);
};

struct ResPixDL;

class ResMatPix : public ResCommon<ResPixDL> {
public:
  explicit ResMatPix(void* data) : ResCommon<ResPixDL>(data) {
    if ((u32)data & 0x1f) {
      Panic("g3d_resmat_ac.h", 0x154, "NW4R:Failed assertion !((u32)p & 0x1f)");
    }
  }

  void GXSetDstAlpha(u8 enable, u8 alpha);
};

struct ResTevColorDL;

class ResMatTevColor : public ResCommon<ResTevColorDL> {
public:
  explicit ResMatTevColor(void* data) : ResCommon<ResTevColorDL>(data) {}

  bool GXGetTevKColor(_GXTevKColorID id, GXColor* color) const;
  void GXSetTevKColor(_GXTevKColorID id, GXColor color);
  void GXSetTevColor(_GXTevRegID id, GXColor color);
  void DCStore(bool sync);
  void EndEdit() { DCStore(false); }
};

struct ResTevData;

class ResTev : public ResCommon<ResTevData> {
public:
  explicit ResTev(void* data) : ResCommon<ResTevData>(data) {}

  static void fail(const char* function) {
    Panic("g3d_restev_ac.h", 0x25, "%s::%s: Object not valid.", "ResTev", function);
  }

  bool GXGetIndTexOrder(_GXIndTexStageID stage, _GXTexCoordID* coord, _GXTexMapID* map) const;
};

struct ResTexData {
  ResBlockHeaderData header; // 0x00
  u32 revision;              // 0x08
  s32 toResFileData;         // 0x0c
  s32 toTexData;             // 0x10
  s32 name;                  // 0x14
};

class ResTex : public ResCommon<ResTexData> {
public:
  explicit ResTex(void* data) : ResCommon<ResTexData>(data) {}

  static const char* className() { return "ResTex"; }

  const ResTexData& ref() const {
    if (!IsValid()) {
      const char* function = refName();
      Panic("g3d_restex_ac.h", 0x26, "%s::%s: Object not valid.", className(), function);
    }
    return *ptr();
  }

  static const char* refName() { return "ref"; }

  const char* GetName() const {
    const ResTexData& data = ref();
    if (data.name != 0) {
      return (const char*)&data + data.name;
    }
    return nullptr;
  }
};

struct ResMatData {
  u32 size;               // 0x00
  s32 toResMdlData;       // 0x04
  s32 name;               // 0x08
  u32 id;                 // 0x0c
  u32 flag;               // 0x10
  ResGenModeData genMode; // 0x14
  u8 misc[0xc];           // 0x1c
  s32 toResTevData;       // 0x28
  u32 numResTexPlttInfo;  // 0x2c
  s32 toResTexPlttInfo;   // 0x30
  s32 toResMatFurData;    // 0x34
  s32 toResUserData;      // 0x38
  s32 toResMatDLData;     // 0x3c
};

class ResMat : public ResCommon<ResMatData> {
public:
  explicit ResMat(void* data) : ResCommon<ResMatData>(data) {
    if ((u32)data & 0x3) {
      Panic("g3d_resmat_ac.h", 0x26d, "NW4R:Failed assertion !((u32)p & 0x3)");
    }
  }

  bool IsValid() const { return ptr() != nullptr; }

  static const char* className() { return "ResMat"; }

  ResMatData& ref() {
    if (!IsValid()) {
      const char* function = functionName();
      Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), function);
    }
    return *ptr();
  }
  // Declared after ref() because this order decides where the texts end up in .data.
  static const char* functionName() { return "ref"; }

  // The check of the const functions, which has its own copy of the texts
  static void failConst(const char* function) {
    Panic("g3d_resmat_ac.h", 0x26d, "%s::%s: Object not valid.", className(), function);
  }

  ResGenMode GetResGenMode() {
    ResGenModeData* data = &ref().genMode;
    return ResGenMode(data);
  }
  ResMatPix GetResMatPix() { return ResMatPix(ofs_to_ptr<u8>(ref().toResMatDLData)); }
  ResTev GetResTev();

  /// Uses `texture` wherever the material asks for one that is called `texName`.
  bool Bind(const ResTex texture, const char* texName);
  void Release(const char* texName, u32 length);
  /// Forgets the texture that was bound for `texName`.
  void Release(const char* texName) {
    if (texName == nullptr) {
      Panic("g3d_resmat_ac.h", 0x291, "NW4R:Pointer must not be NULL (texName)");
    }
    Release(texName, strlen(texName));
  }
};

} // namespace g3d
} // namespace nw4r
