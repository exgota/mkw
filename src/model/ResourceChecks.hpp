#pragma once

// The validity checks of nw4r's inline resource classes, for files that work with the raw data.
// They are written the same way as in the full classes so that the linker merges the message texts.

extern "C" void Panic(const char* file, int line, const char* message, ...);

namespace nw4r {
namespace g3d {

class ResMat {
public:
  static const char* className() { return "ResMat"; }
};

class ResAnmChr {
public:
  static void fail(const char* function) {
    Panic("g3d_resanmchr_ac.h", 0x27, "%s::%s: Object not valid.", "ResAnmChr", function);
  }
};

struct ResNodeData {
  unsigned char _00[0xc];
  unsigned long id; // 0x0c
};

class ResNode {
public:
  explicit ResNode(void* data) : mPtr(static_cast<ResNodeData*>(data)) {}

  bool IsValid() const { return mPtr != 0; }
  unsigned long GetID() const {
    if (!IsValid()) {
      Panic("g3d_resnode_ac.h", 0x38, "NW4R:Failed assertion IsValid()");
    }
    if (IsValid()) {
      return mPtr->id;
    }
    return 0;
  }

private:
  ResNodeData* mPtr;
};

} // namespace g3d
} // namespace nw4r
