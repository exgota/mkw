// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <rk_types.h>
#include <rvl/mem/memAllocator.h>

namespace nw4r {
namespace g3d {

/// Base of the scene objects and animations, with its own run-time type information.
class G3dObj {
public:
  template <u32 N> struct ResNameDataT {
    u32 len;                   // 0x00
    char str[(N + 1 + 3) & ~3]; // 0x04
  };

  class TypeObj {
  public:
    struct ResNameDataPT {
      u32 len;     // 0x00
      char str[4]; // 0x04
    };

    template <u32 N>
    explicit TypeObj(const ResNameDataT<N>& name) : mName((const ResNameDataPT*)&name) {}

    // Types are compared by the address of their name.
    u32 GetTypeID() const { return (u32)mName; }
    const char* GetTypeName() const { return mName->str; }
    bool operator==(const TypeObj& other) const { return GetTypeID() == other.GetTypeID(); }

  private:
    const ResNameDataPT* mName; // 0x00
  };

  virtual bool IsDerivedFrom(TypeObj other) const { return other == GetTypeObjStatic(); } // 0x08
  virtual void G3dProc(u32 task, u32 param, void* info) = 0;                              // 0x0c
  virtual ~G3dObj();                                                                      // 0x10
  virtual const TypeObj GetTypeObj() const { return TypeObj(TYPE_NAME); }                 // 0x14
  static const TypeObj GetTypeObjStatic() { return TypeObj(TYPE_NAME); }
  virtual const char* GetTypeName() const { return GetTypeObj().GetTypeName(); }          // 0x18

  void DetachFromParent();

  template <typename T> static T* DynamicCast(G3dObj* obj) {
    if (obj != nullptr && obj->IsDerivedFrom(T::GetTypeObjStatic())) {
      return static_cast<T*>(obj);
    }
    return nullptr;
  }

private:
  G3dObj* mParent;     // 0x04
  MEMAllocator* mHeap; // 0x08

  static const ResNameDataT<sizeof("G3dObj")> TYPE_NAME;
};

#define NW4R_G3D_RTTI_DECL_DERIVED(T, BASE)                                                        \
public:                                                                                            \
  virtual bool IsDerivedFrom(TypeObj other) const {                                                \
    return other == GetTypeObjStatic() ? true : BASE::IsDerivedFrom(other);                        \
  }                                                                                                \
  virtual const TypeObj GetTypeObj() const { return TypeObj(TYPE_NAME); }                          \
  static const TypeObj GetTypeObjStatic() { return TypeObj(TYPE_NAME); }                           \
  virtual const char* GetTypeName() const { return GetTypeObj().GetTypeName(); }                   \
                                                                                                   \
private:                                                                                           \
  static const G3dObj::ResNameDataT<sizeof(#T)> TYPE_NAME

} // namespace g3d
} // namespace nw4r
