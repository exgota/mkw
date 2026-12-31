// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_scnobj.hpp>
#include <rvl/gx/gx.h>

namespace nw4r {
namespace g3d {

class ResMatTevColor;

/// A model whose materials can be changed without changing the file they came from.
class ScnMdl : public ScnMdlSimple {
public:
  class CopiedMatAccess {
  public:
    CopiedMatAccess(ScnMdl* model, u32 matIdx);

    ResMatTevColor GetResMatTevColor(bool isWriteOnly);
    ResMatTevColor GetResMatTevColorEx();

  private:
    ScnMdl* mScnMdl;
    u32 mMatID;
    void* mResources[11];
  };

  enum BufferOption {
    BUFFER_RESTEXOBJ = 1 << 0,
    BUFFER_RESTLUTOBJ = 1 << 1,
    BUFFER_RESTEXSRT = 1 << 2,
    BUFFER_RESCHAN = 1 << 3,
    BUFFER_RESGENMODE = 1 << 4,
    BUFFER_RESMATMISC = 1 << 5,
    BUFFER_RESANMVIS = 1 << 6,
    BUFFER_RESMATPIX = 1 << 7,
    BUFFER_RESTEVCOLOR = 1 << 8,
    BUFFER_RESMATINDMTXSCALE = 1 << 9,
    BUFFER_RESMATTEXCOORDGEN = 1 << 10,
    BUFFER_RESTEV = 1 << 11,
    BUFFER_RESVTXPOS = 1 << 12,
    BUFFER_RESVTXNRM = 1 << 13,
    BUFFER_RESVTXCLR = 1 << 14,

    ANM_VIS = BUFFER_RESANMVIS,
    ANM_TEXPAT = BUFFER_RESTEXOBJ | BUFFER_RESTLUTOBJ,
    ANM_TEXSRT = BUFFER_RESTEXSRT | BUFFER_RESMATINDMTXSCALE,
    ANM_MATCLR = BUFFER_RESCHAN | BUFFER_RESTEVCOLOR,
    ANM_SHP = BUFFER_RESVTXPOS | BUFFER_RESVTXNRM | BUFFER_RESVTXCLR,
  };

  static ScnMdl* Construct(MEMAllocator* allocator, u32* size, ResMdl model, u32 bufferOption,
                           int numView);
};

/// A single shape with a single material.
class ScnMdl1Mat1Shp : public ScnLeaf {
public:
  static ScnMdl1Mat1Shp* Construct(MEMAllocator* allocator, u32* size, ResMat mat, ResShp shp,
                                   bool opaque);
};

/// The head of a Mii.
class ScnRfl : public ScnLeaf {
public:
  typedef void (*DrawProc)(ScnRfl* model, const void* charModel, u32 maskDiff, u32 maskSpec,
                           GXColor ambient, bool opaque);

  void SetFogIdx(int idx);
  void SetLightSetIdx(int idx);

  void SetAmbientColor(GXColor color) { mAmbientColor = color; }
  void SetDrawProc(DrawProc proc) { mDrawProc = proc; }
  void* GetUserData() const { return mUserData; }

private:
  u8 _e8[0xf4 - 0xe8];
  GXColor mAmbientColor; // 0xf4
  u8 _f8[0x108 - 0xf8];
  DrawProc mDrawProc; // 0x108
  void* mUserData;    // 0x10c
};

} // namespace g3d
} // namespace nw4r
