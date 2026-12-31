#pragma once

#include <rk_types.h>

extern "C" u32 OSGetTick();

namespace Util {

// Measures how long a scope takes. The report is compiled out of the retail game.
class ScopeTimer {
public:
  ScopeTimer(const char* name) : mName(name) { mStart = OSGetTick(); }
  virtual ~ScopeTimer() { report(); }

  void report();

  u32 mStart;
  const char* mName;
};

} // namespace Util
