#include <egg/util/eggSaveBanner.hpp>
#include <string.h>

namespace EGG {

static const char* sBannerPaths[2] = {"banner.bin", "/tmp/banner.bin"};

SaveBanner* SaveBanner::sInstance;

} // namespace EGG

using EGG::SaveBanner;

extern "C" {
bool SaveBanner_saveBannerFile_8023AC3C(SaveBanner* self, int index);

SaveBanner* SaveBanner_create(EGG::Heap* heap) {
  if (SaveBanner::sInstance == NULL) {
    if (heap == NULL) {
      heap = EGG::Heap::getCurrentHeap();
    }
    SaveBanner::sInstance = new (heap, 4) SaveBanner(heap);
  }
  return SaveBanner::sInstance;
}

void SaveBanner_initBanner(SaveBanner* self, TPLPalette* tpl, u32 flag,
                           const u16* title, const u16* comment) {
  self->mIconCount = tpl->num_descriptors - 1;
  NANDInitBanner(self->mBuffer, flag, title, comment);
  TPLBind(tpl);
  TPLDescriptor* banner = TPLGet(tpl, 0);
  memcpy(self->mBuffer->banner, banner->header->data, 0x6000);

  u32 i;
  for (i = 0; i < self->mIconCount; i++) {
    TPLDescriptor* desc = TPLGet(tpl, i + 1);
    if (desc != NULL) {
      memcpy(self->mBuffer->icon[i], desc->header->data, 0x1200);
      self->mBuffer->animSpeed =
          (self->mBuffer->animSpeed & ~(3 << (i * 2))) | (2 << (i * 2));
    }
  }
  if (self->mIconCount < 8) {
    self->mBuffer->animSpeed &= ~(3 << (self->mIconCount * 2));
  }
}

bool SaveBanner_existBannerFile(SaveBanner* self) {
  u8 type;
  self->mResult = NANDGetType(EGG::sBannerPaths[0], &type);
  if (self->mResult == 0) {
    self->mError = false;
    return true;
  } else if (self->mResult == -12) {
    self->mError = false;
    return false;
  } else {
    self->mError = true;
    return false;
  }
}

bool SaveBanner_createBannerFile(SaveBanner* self, u8 perm, u8 attr) {
  self->mResult = NANDCreate(EGG::sBannerPaths[1], perm, attr);
  if (self->mResult != 0 && self->mResult != -6) {
    self->mError = true;
    return false;
  }

  SaveBanner_saveBannerFile_8023AC3C(self, 1);
  if (self->mError) {
    return false;
  }

  char homeDir[64];
  self->mResult = NANDGetHomeDir(homeDir);
  if (self->mResult != 0) {
    self->mError = true;
    return false;
  }

  self->mResult = NANDMove(EGG::sBannerPaths[1], homeDir);
  if (self->mResult != 0 && self->mResult != -6) {
    self->mError = true;
    return false;
  }

  self->mError = false;
  return true;
}

bool SaveBanner_saveBannerFile(SaveBanner* self) {
  return SaveBanner_saveBannerFile_8023AC3C(self, 0);
}

bool SaveBanner_isErrorOccured(SaveBanner* self) { return self->mError; }
}

namespace EGG {

SaveBanner::~SaveBanner() {
  if (mBuffer != NULL) {
    Heap::free(mBuffer, NULL);
  }
}

SaveBanner::SaveBanner(Heap* heap) : mIconCount(8), mError(false), mResult(0) {
  mBuffer = static_cast<NANDBanner*>(Heap::alloc(0xF0A0, 0x20, heap));
}

} // namespace EGG

extern "C" bool SaveBanner_saveBannerFile_8023AC3C(SaveBanner* self, int index) {
  NANDFileInfo info;
  self->mResult = NANDOpen(EGG::sBannerPaths[index], &info, 2);
  if (self->mResult != 0) {
    self->mError = true;
    return false;
  }

  u32 size = self->mIconCount * 0x1200 + 0x60a0;
  self->mResult = NANDWrite(&info, self->mBuffer, size);
  if (self->mResult != size) {
    self->mError = true;
    NANDClose(&info);
    return false;
  }

  self->mResult = NANDClose(&info);
  if (self->mResult != 0) {
    self->mError = true;
    return false;
  }

  self->mError = false;
  return true;
}
