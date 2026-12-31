// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_obj.hpp>
// The order of these headers and of the classes below decides the order of their texts in the binary.
#include <nw4r/g3d/g3d_resanmchr.hpp>
#include <nw4r/g3d/g3d_resanmclr.hpp>
#include <nw4r/g3d/g3d_resmdl.hpp>
#include <nw4r/g3d/g3d_resanmtexpat.hpp>
#include <nw4r/g3d/g3d_resanmtexsrt.hpp>
#include <nw4r/g3d/g3d_resanmshp.hpp>

namespace nw4r {
namespace g3d {

class AnmObj : public G3dObj {
public:
  virtual void G3dProc(u32 task, u32 param, void* info) = 0; // 0x0c
  virtual ~AnmObj() {}                                       // 0x10
  virtual void SetFrame(f32 frame) = 0;                      // 0x1c
  virtual f32 GetFrame() const = 0;                          // 0x20
  virtual void UpdateFrame() = 0;                            // 0x24
  virtual void SetUpdateRate(f32 rate) = 0;                  // 0x28
  virtual f32 GetUpdateRate() const = 0;                     // 0x2c
  virtual bool Bind(ResMdl model) = 0;                       // 0x30
  virtual void Release();                                    // 0x34

private:
  u32 mFlags; // 0x0c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObj, G3dObj);
};

typedef f32 (*PlayPolicyFunc)(f32 start, f32 end, f32 frame);

class FrameCtrl {
private:
  f32 mFrame;                 // 0x00
  f32 mUpdateRate;            // 0x04
  f32 mStartFrame;            // 0x08
  f32 mEndFrame;              // 0x0c
  PlayPolicyFunc mPlayPolicy; // 0x10
};

struct ClrAnmResult;
class AnmObjMatClrRes;

class AnmObjMatClr : public AnmObj {
public:
  virtual ~AnmObjMatClr() {} // 0x10
  virtual void Release();                                        // 0x34
  virtual const ClrAnmResult* GetResult(ClrAnmResult* result, u32 idx) = 0; // 0x38
  virtual AnmObjMatClrRes* Attach(int idx, AnmObjMatClrRes* child);                // 0x3c
  virtual AnmObjMatClrRes* Detach(int idx);                               // 0x40
  virtual void DetachAll();                                      // 0x44

private:
  int mNumBinding; // 0x10
  u16* mBinding;   // 0x14

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjMatClr, AnmObj);
};

class AnmObjMatClrNode : public AnmObjMatClr {
public:
  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjMatClrNode();
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual void Release();
  virtual AnmObjMatClrRes* Attach(int idx, AnmObjMatClrRes* child);
  virtual AnmObjMatClrRes* Detach(int idx);
  virtual void DetachAll();

  AnmObjMatClrRes* GetChild(int idx) const {
    if (!(idx >= 0 && idx <= mChildrenArraySize - 1)) {
      Panic("g3d_anmclr.h", 0x72, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", idx, 0,
            mChildrenArraySize - 1);
    }
    return mChildrenArray[idx];
  }

private:
  int mChildrenArraySize;       // 0x18
  AnmObjMatClrRes** mChildrenArray; // 0x1c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjMatClrNode, AnmObjMatClr);
};

class AnmObjMatClrOverride : public AnmObjMatClrNode {
public:
  static AnmObjMatClrOverride* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numChildren);

  virtual ~AnmObjMatClrOverride() {}
  virtual const ClrAnmResult* GetResult(ClrAnmResult* result, u32 idx);

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjMatClrOverride, AnmObjMatClrNode);
};

class AnmObjMatClrRes : public AnmObjMatClr, protected FrameCtrl {
public:
  static AnmObjMatClrRes* Construct(MEMAllocator* allocator, u32* size, ResAnmClr anm, ResMdl model, bool cache);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjMatClrRes() {}
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual const ClrAnmResult* GetResult(ClrAnmResult* result, u32 idx);

  ResAnmClr GetResAnm() const { return mRes; }

private:
  ResAnmClr mRes; // 0x2c
  ClrAnmResult* mResultCache; // 0x30

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjMatClrRes, AnmObjMatClr);
};

struct TexPatAnmResult;
class AnmObjTexPatRes;

class AnmObjTexPat : public AnmObj {
public:
  virtual ~AnmObjTexPat() {} // 0x10
  virtual void Release();                                        // 0x34
  virtual const TexPatAnmResult* GetResult(TexPatAnmResult* result, u32 idx) = 0; // 0x38
  virtual AnmObjTexPatRes* Attach(int idx, AnmObjTexPatRes* child);                // 0x3c
  virtual AnmObjTexPatRes* Detach(int idx);                               // 0x40
  virtual void DetachAll();                                      // 0x44

private:
  int mNumBinding; // 0x10
  u16* mBinding;   // 0x14

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexPat, AnmObj);
};

class AnmObjTexPatNode : public AnmObjTexPat {
public:
  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjTexPatNode();
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual void Release();
  virtual AnmObjTexPatRes* Attach(int idx, AnmObjTexPatRes* child);
  virtual AnmObjTexPatRes* Detach(int idx);
  virtual void DetachAll();

  AnmObjTexPatRes* GetChild(int idx) const {
    if (!(idx >= 0 && idx <= mChildrenArraySize - 1)) {
      Panic("g3d_anmtexpat.h", 0x72, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", idx, 0,
            mChildrenArraySize - 1);
    }
    return mChildrenArray[idx];
  }

private:
  int mChildrenArraySize;       // 0x18
  AnmObjTexPatRes** mChildrenArray; // 0x1c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexPatNode, AnmObjTexPat);
};

class AnmObjTexPatOverride : public AnmObjTexPatNode {
public:
  static AnmObjTexPatOverride* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numChildren);

  virtual ~AnmObjTexPatOverride() {}
  virtual const TexPatAnmResult* GetResult(TexPatAnmResult* result, u32 idx);

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexPatOverride, AnmObjTexPatNode);
};

class AnmObjTexPatRes : public AnmObjTexPat, protected FrameCtrl {
public:
  static AnmObjTexPatRes* Construct(MEMAllocator* allocator, u32* size, ResAnmTexPat anm, ResMdl model, bool cache);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjTexPatRes() {}
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual const TexPatAnmResult* GetResult(TexPatAnmResult* result, u32 idx);

  ResAnmTexPat GetResAnm() const { return mRes; }

private:
  ResAnmTexPat mRes; // 0x2c
  TexPatAnmResult* mResultCache; // 0x30

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexPatRes, AnmObjTexPat);
};

struct TexSrtAnmResult;
class AnmObjTexSrtRes;

class AnmObjTexSrt : public AnmObj {
public:
  virtual ~AnmObjTexSrt() {} // 0x10
  virtual void Release();                                        // 0x34
  virtual const TexSrtAnmResult* GetResult(TexSrtAnmResult* result, u32 idx) = 0; // 0x38
  virtual AnmObjTexSrtRes* Attach(int idx, AnmObjTexSrtRes* child);                // 0x3c
  virtual AnmObjTexSrtRes* Detach(int idx);                               // 0x40
  virtual void DetachAll();                                      // 0x44

private:
  int mNumBinding; // 0x10
  u16* mBinding;   // 0x14

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexSrt, AnmObj);
};

class AnmObjTexSrtNode : public AnmObjTexSrt {
public:
  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjTexSrtNode();
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual void Release();
  virtual AnmObjTexSrtRes* Attach(int idx, AnmObjTexSrtRes* child);
  virtual AnmObjTexSrtRes* Detach(int idx);
  virtual void DetachAll();

  AnmObjTexSrtRes* GetChild(int idx) const {
    if (!(idx >= 0 && idx <= mChildrenArraySize - 1)) {
      Panic("g3d_anmtexsrt.h", 0x71, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", idx, 0,
            mChildrenArraySize - 1);
    }
    return mChildrenArray[idx];
  }

private:
  int mChildrenArraySize;       // 0x18
  AnmObjTexSrtRes** mChildrenArray; // 0x1c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexSrtNode, AnmObjTexSrt);
};

class AnmObjTexSrtOverride : public AnmObjTexSrtNode {
public:
  static AnmObjTexSrtOverride* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numChildren);

  virtual ~AnmObjTexSrtOverride() {}
  virtual const TexSrtAnmResult* GetResult(TexSrtAnmResult* result, u32 idx);

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexSrtOverride, AnmObjTexSrtNode);
};

class AnmObjTexSrtRes : public AnmObjTexSrt, protected FrameCtrl {
public:
  static AnmObjTexSrtRes* Construct(MEMAllocator* allocator, u32* size, ResAnmTexSrt anm, ResMdl model, bool cache);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjTexSrtRes() {}
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual const TexSrtAnmResult* GetResult(TexSrtAnmResult* result, u32 idx);

  ResAnmTexSrt GetResAnm() const { return mRes; }

private:
  ResAnmTexSrt mRes; // 0x2c
  TexSrtAnmResult* mResultCache; // 0x30

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjTexSrtRes, AnmObjTexSrt);
};

struct ChrAnmResult;
class AnmObjChrRes;

class AnmObjChr : public AnmObj {
public:
  // How much of the model to animate: one node, or a node and everything below it.
  enum BindOption { BIND_ONE, BIND_PARTIAL, NUM_OF_BIND_OPTION };

  virtual ~AnmObjChr() {} // 0x10
  virtual void Release();                                        // 0x34
  virtual const ChrAnmResult* GetResult(ChrAnmResult* result, u32 idx) = 0; // 0x38
  virtual AnmObjChrRes* Attach(int idx, AnmObjChrRes* child);                // 0x3c
  virtual AnmObjChrRes* Detach(int idx);                               // 0x40
  virtual void DetachAll();                                      // 0x44
  virtual void SetWeight(int idx, f32 weight);                   // 0x48
  virtual f32 GetWeight(int idx) const;                          // 0x4c
  virtual bool Bind(ResMdl model) = 0;                           // 0x30
  virtual bool Bind(ResMdl model, u32 node, BindOption option) = 0;    // 0x50
  virtual void Release(ResMdl model, u32 node, BindOption option) = 0; // 0x54

private:
  int mNumBinding; // 0x10
  u16* mBinding;   // 0x14

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjChr, AnmObj);
};

class AnmObjChrNode : public AnmObjChr {
public:
  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjChrNode();
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual void Release();
  virtual AnmObjChrRes* Attach(int idx, AnmObjChrRes* child);
  virtual AnmObjChrRes* Detach(int idx);
  virtual void DetachAll();
  virtual bool Bind(ResMdl model, u32 node, BindOption option);
  virtual void Release(ResMdl model, u32 node, BindOption option);

  AnmObjChrRes* GetChild(int idx) const {
    if (!(idx >= 0 && idx <= mChildrenArraySize - 1)) {
      Panic("g3d_anmchr.h", 0x98, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", idx, 0,
            mChildrenArraySize - 1);
    }
    return mChildrenArray[idx];
  }

private:
  int mChildrenArraySize;       // 0x18
  AnmObjChrRes** mChildrenArray; // 0x1c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjChrNode, AnmObjChr);
};

class AnmObjChrBlend : public AnmObjChrNode {
public:
  static AnmObjChrBlend* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numChildren);

  virtual ~AnmObjChrBlend() {}
  virtual const ChrAnmResult* GetResult(ChrAnmResult* result, u32 idx);
  virtual void SetWeight(int idx, f32 weight);
  virtual f32 GetWeight(int idx) const;

private:
  f32* mWeightArray; // 0x20

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjChrBlend, AnmObjChrNode);
};

class AnmObjChrRes : public AnmObjChr, protected FrameCtrl {
public:
  static AnmObjChrRes* Construct(MEMAllocator* allocator, u32* size, ResAnmChr anm, ResMdl model, bool cache);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjChrRes() {}
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual bool Bind(ResMdl model, u32 node, BindOption option);
  virtual void Release(ResMdl model, u32 node, BindOption option);
  virtual const ChrAnmResult* GetResult(ChrAnmResult* result, u32 idx);

  ResAnmChr GetResAnm() const { return mRes; }

private:
  ResAnmChr mRes; // 0x2c
  ChrAnmResult* mResultCache; // 0x30

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjChrRes, AnmObjChr);
};

struct ShpAnmResult;
class AnmObjShpRes;

class AnmObjShp : public AnmObj {
public:
  virtual ~AnmObjShp() {} // 0x10
  virtual void Release();                                        // 0x34
  virtual const ShpAnmResult* GetResult(ShpAnmResult* result, u32 idx) = 0; // 0x38
  virtual AnmObjShpRes* Attach(int idx, AnmObjShpRes* child);                // 0x3c
  virtual AnmObjShpRes* Detach(int idx);                               // 0x40
  virtual void DetachAll();                                      // 0x44
  virtual void SetWeight(int idx, f32 weight);                   // 0x48
  virtual f32 GetWeight(int idx) const;                          // 0x4c

private:
  int mNumBinding; // 0x10
  u16* mBinding;   // 0x14

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjShp, AnmObj);
};

class AnmObjShpNode : public AnmObjShp {
public:
  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjShpNode();
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual void Release();
  virtual AnmObjShpRes* Attach(int idx, AnmObjShpRes* child);
  virtual AnmObjShpRes* Detach(int idx);
  virtual void DetachAll();

  AnmObjShpRes* GetChild(int idx) const {
    if (!(idx >= 0 && idx <= mChildrenArraySize - 1)) {
      Panic("g3d_anmshp.h", 0x7c, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", idx, 0,
            mChildrenArraySize - 1);
    }
    return mChildrenArray[idx];
  }

private:
  int mChildrenArraySize;       // 0x18
  AnmObjShpRes** mChildrenArray; // 0x1c

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjShpNode, AnmObjShp);
};

class AnmObjShpBlend : public AnmObjShpNode {
public:
  static AnmObjShpBlend* Construct(MEMAllocator* allocator, u32* size, ResMdl model, int numChildren);

  virtual ~AnmObjShpBlend() {}
  virtual const ShpAnmResult* GetResult(ShpAnmResult* result, u32 idx);
  virtual void SetWeight(int idx, f32 weight);
  virtual f32 GetWeight(int idx) const;

private:
  f32* mWeightArray; // 0x20

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjShpBlend, AnmObjShpNode);
};

class AnmObjShpRes : public AnmObjShp, protected FrameCtrl {
public:
  static AnmObjShpRes* Construct(MEMAllocator* allocator, u32* size, ResAnmShp anm, ResMdl model, bool cache);

  virtual void G3dProc(u32 task, u32 param, void* info);
  virtual ~AnmObjShpRes() {}
  virtual void SetFrame(f32 frame);
  virtual f32 GetFrame() const;
  virtual void UpdateFrame();
  virtual void SetUpdateRate(f32 rate);
  virtual f32 GetUpdateRate() const;
  virtual bool Bind(ResMdl model);
  virtual const ShpAnmResult* GetResult(ShpAnmResult* result, u32 idx);

  ResAnmShp GetResAnm() const { return mRes; }

private:
  ResAnmShp mRes; // 0x2c
  void* mVtxSetArray;    // 0x30
  ShpAnmResult* mResultCache; // 0x34

  NW4R_G3D_RTTI_DECL_DERIVED(AnmObjShpRes, AnmObjShp);
};

} // namespace g3d
} // namespace nw4r
