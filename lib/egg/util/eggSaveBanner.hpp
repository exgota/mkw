#pragma once

#include <egg/core/eggHeap.hpp>
#include <rvl/nand/nand.h>
#include <rvl/tpl/tpl.h>

namespace EGG {

class SaveBanner {
public:
  virtual ~SaveBanner();
  SaveBanner(Heap* heap);

  static SaveBanner* sInstance;

  u32 mIconCount;
  bool mError;
  s32 mResult;
  NANDBanner* mBuffer;
};

} // namespace EGG
