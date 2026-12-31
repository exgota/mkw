#pragma once

#include <nw4r/g3d/g3d_resanm.hpp>

// The failed checks of the resource classes. They are written once here, so that every file that uses them has
// the same texts under the same name and the linker merges them. The file names and lines end up in the binary.
namespace nw4r {
namespace g3d {

inline void failResTexObjPointer() {
  Panic("g3d_resmat_ac.h", 0x28, "NW4R:Failed assertion !((u32)p & 0x3)");
}
inline void failResTexSrtPointer() {
  Panic("g3d_resmat_ac.h", 0x6b, "NW4R:Failed assertion !((u32)p & 0x3)");
}
inline void failGetNumTevStages() {
  Panic("g3d_resmat_ac.h", 0xd1, "NW4R:Failed assertion IsValid()");
}
inline void failGetNumTexGens() {
  Panic("g3d_resmat_ac.h", 0xc3, "NW4R:Failed assertion IsValid()");
}
inline void failResMatTevColorPointer() {
  Panic("g3d_resmat_ac.h", 0x17a, "NW4R:Failed assertion !((u32)p & 0x1f)");
}
inline void failResMatTexCoordGenPointer() {
  Panic("g3d_resmat_ac.h", 0x201, "NW4R:Failed assertion !((u32)p & 0x1f)");
}

inline void failResDic(const char* function) {
  Panic("g3d_resdict_ac.h", 0x54, "%s::%s: Object not valid.", "ResDic", function);
}
inline void failResDicPointer() {
  Panic("g3d_resdict_ac.h", 0x54, "NW4R:Failed assertion !((u32)p & 0x3)");
}
inline void failResDicIndex(int index, int first, int last) {
  Panic("g3d_resdict_ac.h", 0x2A, "idx is out of bounds(%d)\n%d <= idx <= %d not satisfied.", index, first, last);
}

} // namespace g3d
} // namespace nw4r
