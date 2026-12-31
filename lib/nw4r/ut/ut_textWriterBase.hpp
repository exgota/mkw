#pragma once

#include <nw4r/ut/ut_charWriter.hpp>

extern "C" size_t wcslen(const wchar_t*);

namespace nw4r {
namespace ut {

template <typename T> class TagProcessorBase;

template <typename T> class TextWriterBase : public CharWriter {
public:
  TextWriterBase();
  ~TextWriterBase();

  void SetLineSpace(f32 space) {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("TextWriterBase.h", 0x5d, "this", this);
#endif
    mLineSpace = space;
  }

  void SetCharSpace(f32 space) {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("TextWriterBase.h", 0x62, "this", this);
#endif
    mCharSpace = space;
  }

  f32 CalcStringWidth(const T* str, int len) const;
  f32 CalcStringWidth(const T* str) const {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("TextWriterBase.h", 0xd4, "this", this);
    NW4R_PTR_ASSERT("TextWriterBase.h", 0xd5, "str", str);
#endif
    return CalcStringWidth(str, wcslen(str));
  }

  f32 CalcStringHeight(const T* str, int len) const;
  f32 CalcStringHeight(const T* str) const {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("TextWriterBase.h", 0xde, "this", this);
    NW4R_PTR_ASSERT("TextWriterBase.h", 0xdf, "str", str);
#endif
    return CalcStringHeight(str, wcslen(str));
  }

  f32 Print(const T* str, int len);
  f32 Print(const T* str) {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("TextWriterBase.h", 0x100, "this", this);
    NW4R_PTR_ASSERT("TextWriterBase.h", 0x101, "str", str);
#endif
    return Print(str, wcslen(str));
  }

private:
  f32 mWidthLimit;                     // 0x4C
  f32 mCharSpace;                      // 0x50
  f32 mLineSpace;                      // 0x54
  int mTabWidth;                       // 0x58
  u32 mDrawFlag;                       // 0x5C
  TagProcessorBase<T>* mTagProcessor;  // 0x60
};

typedef TextWriterBase<wchar_t> WideTextWriter;

} // namespace ut
} // namespace nw4r
