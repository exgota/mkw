// Class layouts from https://github.com/kiwi515/ogws (include/nw4r/g3d), decompiled by kiwi515 and GibHaltmannKill.
#pragma once

#include <nw4r/g3d/g3d_rescommon.hpp>

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace nw4r {
namespace g3d {

enum AnmPolicy { ANM_POLICY_ONETIME, ANM_POLICY_LOOP, ANM_POLICY_MAX };

// The name of a function that checks its object. The linker merges equal texts of inline functions,
// but the original game has one copy of this name for each file. The type from the unnamed namespace
// gives the template another symbol in every file.
namespace {
struct ThisFile;
}
template <typename File, typename T> struct FunctionName {
  static const char* ref() { return "ref"; }
};

// Defines the handle to one kind of animation resource of a brres file. The file name and line of
// the check are given because they end up in the binary.
#define NW4R_G3D_RES_ANM(NAME, FILE, LINE) NW4R_G3D_RES_ANM_WITH(NAME, FILE, LINE, )

// The same with more member functions
#define NW4R_G3D_RES_ANM_WITH(NAME, FILE, LINE, MEMBERS)                                           \
  class NAME : public ResCommon<NAME##Data> {                                                      \
  public:                                                                                          \
    explicit NAME(void* data) : ResCommon<NAME##Data>(data) {}                                     \
                                                                                                   \
    static void fail(const char* function) {                                                       \
      Panic(FILE, LINE, "%s::%s: Object not valid.", #NAME, function);                             \
    }                                                                                              \
    const NAME##Data& ref() const {                                                                \
      if (!IsValid()) {                                                                            \
        fail(FunctionName<ThisFile, NAME##Data>::ref());                                           \
      }                                                                                            \
      return *ptr();                                                                               \
    }                                                                                              \
                                                                                                   \
    int GetNumFrame() const { return ref().info.numFrame; }                                        \
    AnmPolicy GetAnmPolicy() const { return ref().info.policy; }                                   \
    MEMBERS                                                                                        \
  }

} // namespace g3d
} // namespace nw4r
