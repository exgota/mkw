#pragma once

#include <decomp.h>
#include <rvl/os/osFont.h>

#include "ut_font.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/ut/ut_RomFont.h
// Credit: GibHaltmannKill

namespace nw4r {
namespace ut {
struct RomFont : Font {
  static u16 mFontEncode;

  OSFontHeader* mBuffer;

  CharWidths mDefaultCharWidths;

  u16 mAlternateChar;

  RomFont();
  ~RomFont();

  void* Unload(void*);
  bool Load(void*);
  u32 GetRequireBufferSize();

  int GetWidth() const;
  int GetHeight() const;

  int GetAscent() const;
  int GetDescent() const;
  int GetBaselinePos() const;

  int GetCellHeight() const;
  int GetCellWidth() const;

  int GetMaxCharWidth() const;

  int GetType() const;
  int GetTextureFormat() const;

  int GetLineFeed() const;

  CharWidths GetDefaultCharWidths() const;
  void SetDefaultCharWidths(const CharWidths&);

  inline void MakeCharPtr(char* pBuffer, u16 ch) const {
    ch = HandleUndefinedChar(ch);

    if (((ch >> 8) & 0xFF) == 0) {
      pBuffer[0] = ch & 0x00FF;
      pBuffer[1] = '\0';
    } else {
      pBuffer[0] = (ch >> 8) & 0xFF;
      pBuffer[1] = ch & 0x00FF;
      pBuffer[2] = '\0';
    }
  }
  inline u16 HandleUndefinedChar(u16 ch) const {
    return HasGlyph(ch) ? ch : mAlternateChar;
  }
  bool SetAlternateChar(u16);

  void SetLineFeed(int);
  int GetCharWidth(u16) const;
  CharWidths GetCharWidths(u16) const;

  void GetGlyph(Glyph*, u16) const;
  bool HasGlyph(u16) const;

  FontEncoding GetEncoding() const;
};

} // namespace ut
} // namespace nw4r
