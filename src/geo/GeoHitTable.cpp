// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), File/Tables/GeoHitTable.hpp
#include "geo/GeoHitTable.hpp"

#include "system/ResourceManager.hpp"

GeoHitTable::GeoHitTable(const char* fileName) {
  mReadPos = static_cast<const s16*>(System::ResourceManager::getInstance()->getFile(0, fileName, nullptr));

  mRowCount = *mReadPos++;
  mColumnCount = *mReadPos++;

  // Each row starts with the id of its object, which the game skips
  mRows = new const s16*[mRowCount];
  for (s32 i = 0; i < mRowCount; i++) {
    mReadPos++;
    mRows[i] = mReadPos;
    mReadPos += mColumnCount;
  }

  mRowIndices = mReadPos;
}
