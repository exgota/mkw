#include <egg/util/odh.hpp>

extern "C" {
u32 AJPGCreator_createImage(void* self, u8* pSrc, int width, int height, int quality, u8* pWork) {
  char* s=(char*)self;
  CArGBAOdh odh;
  return odh.compressGbaOdh(pSrc, *(u8**)(s+0), width, height, quality, *(u32*)(s+4), pWork, 1);
}
}
