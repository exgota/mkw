#include <rk_types.h>

extern "C" {
extern char lbl_802A31C8[];
extern const u32 TYPE_NAME__Q34nw4r3g3d7ScnLeaf[];
extern const u32 TYPE_NAME__Q34nw4r3g3d6ScnMdl[];
extern const u32 TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[];
extern const u32 TYPE_NAME__Q34nw4r3g3d14ScnMdl1Mat1Shp[];
extern const u32 TYPE_NAME__Q34nw4r3g3d6ScnRfl[];
}

namespace {

struct TypeObj {
  const u32* mName;
  explicit TypeObj(const u32* name) : mName(name) {}
};

struct G3dObj {
  virtual bool IsDerivedFrom(TypeObj other) const = 0;
};

static inline G3dObj* DynamicCast(G3dObj* obj, const u32* typeName) {
  return (obj != nullptr && obj->IsDerivedFrom(TypeObj(typeName))) ? obj : nullptr;
}

struct ScnMdlExLayout {
  G3dObj* mScnObj; // 0x00
  s32 mType;       // 0x04
  u16 mFlag;       // 0x08
  void* mpBV;      // 0x0C
  void* vtable;    // 0x10
};

} // namespace

extern "C" ScnMdlExLayout* __ct__Q23EGG8ScnMdlExFPQ34nw4r3g3d6ScnObj(ScnMdlExLayout* self,
                                                                    G3dObj* pScnObj) {
  self->vtable = lbl_802A31C8;
  self->mScnObj = DynamicCast(pScnObj, TYPE_NAME__Q34nw4r3g3d7ScnLeaf);
  self->mType = 5;
  self->mFlag = 0;
  self->mpBV = nullptr;

  if (DynamicCast(self->mScnObj, TYPE_NAME__Q34nw4r3g3d6ScnMdl) != nullptr) {
    self->mType = 1;
  } else if (DynamicCast(self->mScnObj, TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple) != nullptr) {
    self->mType = 0;
  } else if (DynamicCast(self->mScnObj, TYPE_NAME__Q34nw4r3g3d14ScnMdl1Mat1Shp) != nullptr) {
    self->mType = 2;
  } else if (DynamicCast(self->mScnObj, TYPE_NAME__Q34nw4r3g3d6ScnRfl) != nullptr) {
    self->mType = 4;
  }

  return self;
}
