#include "ut_binaryFileFormat.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/ut/ut_binaryFileFormat.cpp
// Credit: kiwi515

namespace nw4r {
namespace ut {

bool IsValidBinaryFile(const BinaryFileHeader* pHeader, u32 signature,
                       u16 version, u16 minBlocks) {
  if (pHeader->signature != signature) {
    return false;
  }

  if (pHeader->byteOrder != 0xFEFF) {
    return false;
  }

  if (pHeader->version != version) {
    return false;
  }

  if (pHeader->fileSize <
      sizeof(BinaryFileHeader) + (minBlocks * sizeof(BinaryBlockHeader))) {
    return false;
  }

  if (pHeader->dataBlocks < minBlocks) {
    return false;
  }

  return true;
}

} // namespace ut
} // namespace nw4r
