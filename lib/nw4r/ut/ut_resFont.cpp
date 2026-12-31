#include "ut_resFont.hpp"
#include "ut_binaryFileFormat.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/ut/ut_ResFont.cpp
// Credit: kiwi515

namespace nw4r {
namespace ut {
namespace {

const u32 SIGNATURE = 'RFNT';
const u32 SIGNATURE_UNPACKED = 'RFNU';

const u32 SIGNATURE_FONTINFO = 'FINF';
const u32 SIGNATURE_TEXGLYPH = 'TGLP';
const u32 SIGNATURE_CHARWIDTH = 'CWDH';
const u32 SIGNATURE_CHARMAP = 'CMAP';
const u32 SIGNATURE_GLGR = 'GLGR';

template <typename T> inline void ResolveOffset(T*& rpPtr, void* pBase) {
  rpPtr = reinterpret_cast<T*>(static_cast<char*>(pBase) +
                               reinterpret_cast<s32>(rpPtr));
}

} // namespace

ResFont::ResFont() {}

ResFont::~ResFont() {}

bool ResFont::SetResource(void* pBuffer) {
  BinaryFileHeader* pHeader = static_cast<BinaryFileHeader*>(pBuffer);
  FontInformation* pInfo = NULL;

  if (!IsManaging(NULL)) {
    return false;
  }

  if (pHeader->signature == SIGNATURE_UNPACKED) {
    BinaryBlockHeader* pBlock = reinterpret_cast<BinaryBlockHeader*>(
        reinterpret_cast<char*>(pHeader) + pHeader->headerSize);

    for (int i = 0; i < pHeader->dataBlocks; i++) {
      if (pBlock->kind == SIGNATURE_FONTINFO) {
        pInfo = reinterpret_cast<FontInformation*>(pBlock + 1);
        break;
      }

      pBlock = reinterpret_cast<BinaryBlockHeader*>(
          reinterpret_cast<char*>(pBlock) + pBlock->size);
    }
  } else {
    if (pHeader->version == 0x0104) {
      if (!IsValidBinaryFile(pHeader, SIGNATURE, 0x0104, 2)) {
        return false;
      }
    } else if (!IsValidBinaryFile(pHeader, SIGNATURE, 0x0102, 2)) {
      return false;
    }

    pInfo = Rebuild(pHeader);
  }

  if (pInfo == NULL) {
    return false;
  }

  SetResourceBuffer(pHeader, pInfo);
  InitReaderFunc(GetEncoding());

  return true;
}

FontInformation* ResFont::Rebuild(BinaryFileHeader* pHeader) {
  BinaryBlockHeader* pBlock = reinterpret_cast<BinaryBlockHeader*>(
      reinterpret_cast<char*>(pHeader) + pHeader->headerSize);

  FontInformation* pInfo = NULL;

  for (int i = 0; i < pHeader->dataBlocks; i++) {
    switch (pBlock->kind) {
    case SIGNATURE_FONTINFO: {
      pInfo = reinterpret_cast<FontInformation*>(pBlock + 1);
      ResolveOffset<FontTextureGlyph>(pInfo->mTextureGlyph, pHeader);

      if (pInfo->mWidthList != 0) {
        ResolveOffset<FontWidth>(pInfo->mWidthList, pHeader);
      }

      if (pInfo->mCodeMapList != 0) {
        ResolveOffset<FontCodeMap>(pInfo->mCodeMapList, pHeader);
      }
      break;
    }

    case SIGNATURE_TEXGLYPH: {
      ResolveOffset<u8>(
          reinterpret_cast<FontTextureGlyph*>(pBlock + 1)->PTR_0x14, pHeader);
      break;
    }

    case SIGNATURE_CHARWIDTH: {
      FontWidth* pWidth = reinterpret_cast<FontWidth*>(pBlock + 1);
      if (pWidth->mNext != 0) {
        ResolveOffset<FontWidth>(pWidth->mNext, pHeader);
      }
      break;
    }

    case SIGNATURE_CHARMAP: {
      FontCodeMap* pMap = reinterpret_cast<FontCodeMap*>(pBlock + 1);
      if (pMap->mNext != 0) {
        ResolveOffset<FontCodeMap>(pMap->mNext, pHeader);
      }
      break;
    }

    case SIGNATURE_GLGR: {
      break;
    }

    default: {
      return NULL;
    }
    }

    pBlock = reinterpret_cast<BinaryBlockHeader*>(
        reinterpret_cast<char*>(pBlock) + pBlock->size);
  }

  pHeader->signature = SIGNATURE_UNPACKED;
  return pInfo;
}

} // namespace ut
} // namespace nw4r
