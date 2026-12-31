#pragma once

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/ut/ut_ResFontBase.h
// Credit: GibHaltmannKill

#include <decomp.h>
#include <rk_types.h>

#include "ut_font.hpp"

namespace nw4r {
namespace ut {
struct FontWidth {
  u16 mFirstChar;
  u16 mLastChar;
  FontWidth* mNext;         // at 0x4
  CharWidths mWidthTable[]; // at 0x8 (flexible array member)
};

enum FontMapping { FontMap_Linear, FontMap_Array, FontMap_Morphism };

struct FontCodeMap {
  u16 mFirstChar;
  u16 mLastChar;
  u16 mType;
  u16 mReserved;
  FontCodeMap* mNext; // at 0x8
  u16 mGlyphTable[];  // at 0xc (flexible array member)
};

struct FontTextureGlyph {
  u8 mCellWidth;  // at 0x0
  u8 mCellHeight; // at 0x1

  s8 mBaselinePos; // at 0x2

  u8 mMaxCharWidth; // at 0x3

  u32 WORD_0x4; // at 0x4

  u16 UNK_0x8;
  u16 mFormat; // at 0xa

  u16 SHORT_0xC;
  u16 SHORT_0xE;
  u16 SHORT_0x10;
  u16 SHORT_0x12;
  u8* PTR_0x14;
};

struct FontInformation {
  u8 UNK_0x0;
  s8 mLineFeed; // at 0x1

  u16 mAlternateChar;

  CharWidths mDefaultCharWidths; // at 0x4
  u8 mEncoding;                  // at 0x7
  FontTextureGlyph* mTextureGlyph;
  FontWidth* mWidthList;
  FontCodeMap* mCodeMapList;
  u8 mHeight; // at 0x14
  u8 mWidth;  // at 0x15

  u8 mAscent; // at 0x16
};

namespace detail {
struct ResFontBase : Font {
  static const u16 GLYPH_INDEX_NOT_FOUND = 0xFFFF;

  void* mBuffer;
  FontInformation* mFontInfo;
  mutable u16 mLastCharCode;
  mutable u16 mLastGlyphIndex;

  ResFontBase();
  ~ResFontBase();

  void SetResourceBuffer(void*, FontInformation*);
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
  bool SetAlternateChar(u16);
  void SetLineFeed(int);
  int GetCharWidth(u16) const;
  CharWidths GetCharWidths(u16) const;
  void GetGlyph(Glyph*, u16) const;
  bool HasGlyph(u16) const;
  FontEncoding GetEncoding() const;

  void GetGlyphFromIndex(Glyph*, u16) const;
  u16 FindGlyphIndex(const FontCodeMap*, u16) const;

  u16 GetGlyphIndex(u16) const;
  inline u16 FindGlyphIndex(u16 ch) const {
    if (ch == mLastCharCode) {
      return mLastGlyphIndex;
    }

    mLastCharCode = ch;

    for (const FontCodeMap* pIt = mFontInfo->mCodeMapList; pIt != NULL;
         pIt = pIt->mNext) {
      if (pIt->mFirstChar <= ch && ch <= pIt->mLastChar) {
        mLastGlyphIndex = FindGlyphIndex(pIt, ch);
        return mLastGlyphIndex;
      }
    }

    mLastGlyphIndex = GLYPH_INDEX_NOT_FOUND;
    return mLastGlyphIndex;
  }

  const CharWidths& GetCharWidthsFromIndex(u16) const;
  inline const CharWidths& GetCharWidthsFromIndex(const FontWidth* pWidth,
                                                  u16 index) const {
    return pWidth->mWidthTable[index - pWidth->mFirstChar];
  }

  bool IsManaging(const void* pBuffer) const { return mBuffer == pBuffer; }
};
} // namespace detail
} // namespace ut
} // namespace nw4r
