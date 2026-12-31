#pragma once

#include <rk_types.h>
#include <nw4r/math/mathTypes.hpp>

#include "utColor.hpp"
#include "ut_font.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/ut/ut_CharWriter.h
// Credit: GibHaltmannKill

#ifdef NW4R_ENABLE_POINTER_ASSERT
extern "C" void Panic(const char* file, int line, const char* fmt, ...);
#define NW4R_PTR_ASSERT(file, line, name, ptr)                                  \
  (((reinterpret_cast<u32>(ptr) & 0xFF000000) == 0x80000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xFF800000) == 0x81000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xF8000000) == 0x90000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xFF000000) == 0xC0000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xFF800000) == 0xC1000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xF8000000) == 0xD0000000 ||                  \
    (reinterpret_cast<u32>(ptr) & 0xFFFFC000) == 0xE0000000) && 1 ||            \
   (Panic(file, line, "NW4R:Pointer Error\n" name "(=%p) is not valid pointer.", \
          (ptr)), 0))
#endif

namespace nw4r {
namespace ut {

class CharWriter {

  struct ColorMapping {
    Color COLOR_0x0;
    Color COLOR_0x4;
  };

  struct VertexColor {
    Color mTopLeft;
    Color mTopRight;
    Color mBottomLeft;
    Color mBottomRight;
  };

  struct TextureFilter {
    int WORD_0x0;
    int WORD_0x4;

    inline bool operator!=(const TextureFilter& other) const {
      return WORD_0x0 != other.WORD_0x0 || WORD_0x4 != other.WORD_0x4;
    }
  };

  struct LoadingTexture {
    s32 s32_0x0;
    u8* PTR_0x4;
    TextureFilter mFilter;

    inline bool operator!=(const LoadingTexture& other) const {
      return s32_0x0 != other.s32_0x0 || PTR_0x4 != other.PTR_0x4 ||
             mFilter != other.mFilter;
    }

    inline void Reset() {
      s32_0x0 = 0xFF;
      PTR_0x4 = 0;
    }
  };

  struct TextColor {
    Color mStart;
    Color mEnd;
  };

  enum GradationMode { GradMode_None, GradMode_Horizontal, GradMode_Vertical };

  static LoadingTexture mLoadingTexture;

  ColorMapping mColorMapping;   // 0x00
  VertexColor mVertexColor;     // 0x08
  TextColor mTextColor;         // 0x18
  GradationMode mGradationMode; // 0x20
  nw4r::math::VEC2 mScale;      // 0x24
  nw4r::math::VEC3 mCursor;     // 0x2c
  TextureFilter mFilter;        // 0x38
  u8 _unk40;                    // 0x40
  u8 _unk41;                    // 0x41
  u8 _unk42;                    // 0x42
  bool mWidthFixedFlag;         // 0x43
  float mFixedWidth;            // 0x44
  Font* mFont;                  // 0x48

public:
  // PAL: 0x800b2b30
  CharWriter();
  // PAL: 0x800b2eb0
  ~CharWriter();

  void SetColorMapping(Color, Color);
#ifdef NW4R_ENABLE_POINTER_ASSERT
  inline void SetFont(const Font& font) {
    NW4R_PTR_ASSERT("CharWriter.h", 0x41, "this", this);
    NW4R_PTR_ASSERT("CharWriter.h", 0x42, "& font", &font);
    mFont = const_cast<Font*>(&font);
  }
  inline void SetTextColor(Color color) {
    NW4R_PTR_ASSERT("CharWriter.h", 0x87, "this", this);
    mTextColor.mStart.mChannels.r = color.mChannels.r;
    mTextColor.mStart.mChannels.g = color.mChannels.g;
    mTextColor.mStart.mChannels.b = color.mChannels.b;
    mTextColor.mStart.mChannels.a = color.mChannels.a;
    UpdateVertexColor();
  }
#else
  void SetTextColor(Color);
#endif

  void UpdateVertexColor();

  float GetFontWidth() const;
  float GetFontHeight() const;

  float GetFontAscent() const;
  float GetFontDescent() const;

  void EnableLinearFilter(bool, bool);

  float Print(u16);

  inline void LoadTexture(const Glyph&); // inlined

  void PrintGlyph(float, float, float, const Glyph&);

  inline float GetFixedWidth() const { return mFixedWidth; }
  inline bool IsWidthFixed() const { return mWidthFixedFlag; }
  inline void SetCursorX(float x) { mCursor.x = x; }
  inline void SetCursorY(float y) { mCursor.y = y; }
  inline void MoveCursorX(float x) { mCursor.x += x; }
  inline void MoveCursorY(float y) { mCursor.y += y; }
  inline float GetCursorX() const { return mCursor.x; }
  inline float GetCursorY() const { return mCursor.y; }

  // PAL: 0x800b2ef0
  void SetupGX();
  static void SetupGXWithColorMapping(Color, Color);
  void SetupGXDefault(); // inlined

  void SetFontSize(float);
  void SetFontSize(float, float);

  inline void SetScale(float d) {
    mScale.x = d;
    mScale.y = d;
  }

  inline void SetScale(float x, float y) {
    mScale.x = x;
    mScale.y = y;
  }

  inline void SetCursor(float x, float y) {
#ifdef NW4R_ENABLE_POINTER_ASSERT
    NW4R_PTR_ASSERT("CharWriter.h", 0xf9, "this", this);
#endif
    mCursor.x = x;
    mCursor.y = y;
  }

  inline void SetCursor(float x, float y, float z) {
    mCursor.x = x;
    mCursor.y = y;
    mCursor.z = z;
  }

  inline void ResetColorMapping() { SetColorMapping(Color(0), Color()); }

  inline void SetGradationMode(GradationMode gradationMode) {
    mGradationMode = gradationMode;

    mVertexColor.mTopLeft = mTextColor.mStart;
    mVertexColor.mTopRight = (mGradationMode != GradMode_Horizontal)
                                 ? mTextColor.mStart
                                 : mTextColor.mEnd;
    mVertexColor.mBottomLeft = (mGradationMode != GradMode_Vertical)
                                   ? mTextColor.mStart
                                   : mTextColor.mEnd;
    mVertexColor.mBottomRight =
        (mGradationMode == GradMode_None) ? mTextColor.mStart : mTextColor.mEnd;

    mVertexColor.mTopLeft.mChannels.a =
        (mVertexColor.mTopLeft.mChannels.a * _unk42) / 0xFF,
    mVertexColor.mTopRight.mChannels.a =
        (mVertexColor.mTopRight.mChannels.a * _unk42) / 0xFF;
    mVertexColor.mBottomLeft.mChannels.a =
        (mVertexColor.mBottomLeft.mChannels.a * _unk42) / 0xFF;
    mVertexColor.mBottomRight.mChannels.a =
        (mVertexColor.mBottomRight.mChannels.a * _unk42) / 0xFF;
  }
};

} // namespace ut
} // namespace nw4r
