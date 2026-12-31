#include "eggCaptureEntry.hpp"

extern "C" {
void free__Q23EGG13TextureBufferFv(void*);
int EGG_EGG__GlobalScreenCapture_Release(u32 id, u32 owner) {
  if (lbl_80384480[id].ptr != 0 && owner == lbl_80384480[id].owner) {
    free__Q23EGG13TextureBufferFv(lbl_80384480[id].ptr);
    lbl_80384480[id].ptr = 0;
    lbl_80384480[id].owner = 0;
    lbl_80384480[id].extra = 0;
    return 1;
  }
  return 0;
}
}
