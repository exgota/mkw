#pragma once

#include <egg/core/eggHeap.hpp>
#include <rvl/kpad/kpad.h>

namespace nw4r {
namespace db {
namespace detail {

struct ConsoleHead {
  u8 _00[0x14];
  s32 ringTopLineCnt; // 0x14
  s32 viewTopLine;    // 0x18
  s16 viewPosX;    // 0x1c
  s16 viewPosY;    // 0x1e
  u16 viewLines;   // 0x20
  bool isVisible;  // 0x22
};

} // namespace detail
} // namespace db
} // namespace nw4r

namespace EGG {

class Exception {
public:
  Exception(u16 width, u16 height, u16 attr, Heap* heap, int mapFileNum);
  virtual ~Exception();

  static bool ExceptionCallback(nw4r::db::detail::ConsoleHead* console, void* data);
};

} // namespace EGG
