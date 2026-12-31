#pragma once

#include <rk_types.h>

struct CaptureEntry {
  void* ptr;
  u32 owner;
  u32 extra;
};

extern "C" CaptureEntry lbl_80384480[4];
