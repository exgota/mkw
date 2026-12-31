#pragma legacy_struct_alignment off
#include "ut_resFontBase.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/ut/ut_ResFontBase.cpp
// Credit: kiwi515

namespace nw4r {
namespace ut {
namespace detail {

ResFontBase::ResFontBase()
    : mBuffer(NULL), mFontInfo(NULL), mLastCharCode(0),
      mLastGlyphIndex(GLYPH_INDEX_NOT_FOUND) {}

ResFontBase::~ResFontBase() {}

void ResFontBase::SetResourceBuffer(void* pBuffer, FontInformation* pInfo) {
  mBuffer = pBuffer;
  mFontInfo = pInfo;
}

int ResFontBase::GetWidth() const { return mFontInfo->mWidth; }

int ResFontBase::GetHeight() const { return mFontInfo->mHeight; }

int ResFontBase::GetAscent() const { return mFontInfo->mAscent; }

int ResFontBase::GetDescent() const {
  return mFontInfo->mHeight - mFontInfo->mAscent;
}

int ResFontBase::GetBaselinePos() const {
  return mFontInfo->mTextureGlyph->mBaselinePos;
}

int ResFontBase::GetCellHeight() const {
  return mFontInfo->mTextureGlyph->mCellHeight;
}

int ResFontBase::GetCellWidth() const {
  return mFontInfo->mTextureGlyph->mCellWidth;
}

int ResFontBase::GetMaxCharWidth() const {
  return mFontInfo->mTextureGlyph->mMaxCharWidth;
}

int ResFontBase::GetType() const { return 2; }

int ResFontBase::GetTextureFormat() const {
  return mFontInfo->mTextureGlyph->mFormat;
}

int ResFontBase::GetLineFeed() const { return mFontInfo->mLineFeed; }

CharWidths ResFontBase::GetDefaultCharWidths() const {
  return mFontInfo->mDefaultCharWidths;
}

void ResFontBase::SetDefaultCharWidths(const CharWidths& rWidths) {
  mFontInfo->mDefaultCharWidths = rWidths;
}

bool ResFontBase::SetAlternateChar(u16 ch) {
  u16 index = FindGlyphIndex(ch);

  if (index != GLYPH_INDEX_NOT_FOUND) {
    mFontInfo->mAlternateChar = index;
    return true;
  }

  return false;
}

void ResFontBase::SetLineFeed(int lf) { mFontInfo->mLineFeed = lf; }

#pragma legacy_struct_alignment on
int ResFontBase::GetCharWidth(u16 ch) const {
  return static_cast<s8>(GetCharWidths(ch).BYTE_0x2);
}
#pragma legacy_struct_alignment off

CharWidths ResFontBase::GetCharWidths(u16 ch) const {
  return GetCharWidthsFromIndex(GetGlyphIndex(ch));
}

void ResFontBase::GetGlyph(Glyph* pGlyph, u16 ch) const {
  GetGlyphFromIndex(pGlyph, GetGlyphIndex(ch));
}

bool ResFontBase::HasGlyph(u16 ch) const {
  return FindGlyphIndex(ch) != GLYPH_INDEX_NOT_FOUND;
}

FontEncoding ResFontBase::GetEncoding() const {
  return static_cast<FontEncoding>(mFontInfo->mEncoding);
}

u16 ResFontBase::GetGlyphIndex(u16 ch) const {
  u16 index = FindGlyphIndex(ch);
  return index != GLYPH_INDEX_NOT_FOUND ? index : mFontInfo->mAlternateChar;
}

u16 ResFontBase::FindGlyphIndex(const FontCodeMap* pMap, u16 ch) const {
  u16 index = GLYPH_INDEX_NOT_FOUND;

  switch (pMap->mType) {
  case FontMap_Linear: {
    index = pMap->mGlyphTable[0] + (ch - pMap->mFirstChar);
    break;
  }

  case FontMap_Array: {
    index = pMap->mGlyphTable[ch - pMap->mFirstChar];
    break;
  }

  case FontMap_Morphism: {
    struct CMapScanEntry {
      u16 ccode; // at 0x0
      u16 index; // at 0x2
    };
    struct CMapInfoScan {
      u16 num;                 // at 0x0
      CMapScanEntry entries[]; // at 0x2
    };

    const CMapInfoScan* pInfo =
        reinterpret_cast<const CMapInfoScan*>(pMap->mGlyphTable);

    const CMapScanEntry* pStart = pInfo->entries;
    const CMapScanEntry* pEnd = &pInfo->entries[pInfo->num - 1];

    while (pStart <= pEnd) {
      const CMapScanEntry* pMiddle = pStart + (pEnd - pStart) / 2;

      if (pMiddle->ccode < ch) {
        pStart = pMiddle + 1;
      } else if (ch < pMiddle->ccode) {
        pEnd = pMiddle - 1;
      } else {
        return pMiddle->index;
      }
    }

    break;
  }
  }

  return index;
}

const CharWidths& ResFontBase::GetCharWidthsFromIndex(u16 index) const {
  for (const FontWidth* pIt = mFontInfo->mWidthList; pIt != NULL;
       pIt = pIt->mNext) {
    if (pIt->mFirstChar <= index && index <= pIt->mLastChar) {
      return GetCharWidthsFromIndex(pIt, index);
    }
  }

  return mFontInfo->mDefaultCharWidths;
}

void ResFontBase::GetGlyphFromIndex(Glyph* pGlyph, u16 index) const {
  const FontTextureGlyph* pTexGlyph = mFontInfo->mTextureGlyph;

  u32 cellsInASheet = pTexGlyph->SHORT_0xC * pTexGlyph->SHORT_0xE;

  u32 glyphCell = index % cellsInASheet;
  u32 glyphSheet = index / cellsInASheet;

  u32 unitX = glyphCell % pTexGlyph->SHORT_0xC;
  u32 unitY = glyphCell / pTexGlyph->SHORT_0xC;

  u32 pixelX = unitX * (pTexGlyph->mCellWidth + 1);
  u32 pixelY = unitY * (pTexGlyph->mCellHeight + 1);

  pGlyph->PTR_0x0 = pTexGlyph->PTR_0x14 + (glyphSheet * pTexGlyph->WORD_0x4);

  const CharWidths& widths = GetCharWidthsFromIndex(index);
  pGlyph->BYTE_0x4 = widths.BYTE_0x0;
  pGlyph->cellWidth = widths.BYTE_0x1;
  pGlyph->BYTE_0x6 = widths.BYTE_0x2;
  pGlyph->cellHeight = pTexGlyph->mCellHeight;

  pGlyph->WORD_0x8 = pTexGlyph->mFormat;

  pGlyph->SHORT_0xC = pTexGlyph->SHORT_0x10;
  pGlyph->SHORT_0xE = pTexGlyph->SHORT_0x12;

  pGlyph->SHORT_0x10 = pixelX + 1;
  pGlyph->SHORT_0x12 = pixelY + 1;
}

} // namespace detail
} // namespace ut
} // namespace nw4r
