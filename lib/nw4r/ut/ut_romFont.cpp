#pragma legacy_struct_alignment off
#include "ut_romFont.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/ut/ut_RomFont.cpp
// Credit: kiwi515

namespace nw4r {
namespace ut {

u16 RomFont::mFontEncode = 0xFFFF;

namespace {

inline bool IsCP1252Char(u32 ch) { return 0x20 <= ch && ch <= 0xFF; }

inline bool IsSJISHalfWidthChar(u32 ch) {
  if (ch > 0xFF) {
    return false;
  }

  return (0x20 <= ch && ch <= 0x7E) || (0xA1 <= ch && ch <= 0xDF);
}

inline bool IsSJISFullWidthChar(u32 ch) {
  u32 hi = ch >> 8;
  u32 lo = ch & 0xFF;

  return (0x81 <= hi && hi <= 0x98) && (0x40 <= lo && lo <= 0xFC);
}

} // namespace

RomFont::RomFont() : mBuffer(NULL), mAlternateChar('?') {
  mDefaultCharWidths.BYTE_0x0 = 0;
  mDefaultCharWidths.BYTE_0x1 = 0;
  mDefaultCharWidths.BYTE_0x2 = 0;
}

RomFont::~RomFont() {}

void* RomFont::Unload(void*) {
  void* pBuffer = mBuffer;
  mBuffer = NULL;
  return pBuffer;
}

int RomFont::GetWidth() const { return mBuffer->charWidth; }

int RomFont::GetHeight() const { return GetAscent() + GetDescent(); }

int RomFont::GetAscent() const { return mBuffer->ascent; }

int RomFont::GetDescent() const { return mBuffer->descent; }

int RomFont::GetBaselinePos() const { return mBuffer->ascent; }

int RomFont::GetCellHeight() const { return mBuffer->cellHeight; }

int RomFont::GetCellWidth() const { return mBuffer->cellWidth; }

int RomFont::GetMaxCharWidth() const { return mBuffer->charWidth; }

int RomFont::GetType() const { return 1; }

int RomFont::GetTextureFormat() const { return 0; }

int RomFont::GetLineFeed() const { return mBuffer->linefeed; }

CharWidths RomFont::GetDefaultCharWidths() const { return mDefaultCharWidths; }

void RomFont::SetDefaultCharWidths(const CharWidths& rWidths) {
  mDefaultCharWidths = rWidths;
}

bool RomFont::SetAlternateChar(u16 ch) {
  const u16 prev = mAlternateChar;
  mAlternateChar = 0xFFFF;

  u16 undef = HandleUndefinedChar(ch);
  if (undef != 0xFFFF) {
    mAlternateChar = ch;
    return true;
  } else {
    mAlternateChar = prev;
    return false;
  }
}

void RomFont::SetLineFeed(int lf) { mBuffer->linefeed = lf; }

int RomFont::GetCharWidth(u16 ch) const {
  u32 width;
  char buffer[4];

  MakeCharPtr(buffer, ch);
  OSGetFontWidth(buffer, &width);

  return width;
}

CharWidths RomFont::GetCharWidths(u16 ch) const {
  int width = GetCharWidth(ch);

  CharWidths widths;
  widths.BYTE_0x0 = 0;
  widths.BYTE_0x1 = width;
  widths.BYTE_0x2 = width;

  return widths;
}

void RomFont::GetGlyph(Glyph* pGlyph, u16 ch) const {
  u8* pTexture;
  int x, y, width;
  char buffer[4];

  MakeCharPtr(buffer, ch);
  OSGetFontTexture(buffer, &pTexture, &x, &y, &width);

  pGlyph->PTR_0x0 = pTexture;

  pGlyph->BYTE_0x4 = 0;
  pGlyph->cellWidth = width;
  pGlyph->BYTE_0x6 = width;

  pGlyph->cellHeight = mBuffer->cellHeight;
  pGlyph->WORD_0x8 = 0;

  pGlyph->SHORT_0xC = mBuffer->SHORT_0x1E;
  pGlyph->SHORT_0xE = mBuffer->SHORT_0x20;

  pGlyph->SHORT_0x10 = x;
  pGlyph->SHORT_0x12 = y;
}

bool RomFont::HasGlyph(u16 ch) const {
  switch (mFontEncode) {
  case OS_ENCODE_CP1252:
    return IsCP1252Char(ch);
  case OS_ENCODE_SJIS:
    return IsSJISHalfWidthChar(ch) || IsSJISFullWidthChar(ch);
  default:
    return false;
  }
}

FontEncoding RomFont::GetEncoding() const {
  switch (mFontEncode) {
  case OS_ENCODE_CP1252:
    return FontEnc_CP1252;
  case OS_ENCODE_SJIS:
    return FontEnc_SJIS;
  default:
    return FontEnc_CP1252;
  }
}

} // namespace ut
} // namespace nw4r
