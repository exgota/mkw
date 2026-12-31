#pragma explicit_zero_data on
extern "C" {
void __dt__Q23EGG20ShadowTextureManagerFv();
void* lbl_802A3F40[4] __attribute__((aligned(8))) = {0, 0, (void*)__dt__Q23EGG20ShadowTextureManagerFv, 0};
}
#pragma explicit_zero_data reset

typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void calc__Q23EGG13ShadowTextureFv(void*);
void ShadowTextureManager_calc(void* self) {
  char* s=(char*)self;
  u8* fl=(u8*)s;
  if ((*(const u8*)s & 1) != 0) {
    *fl = (u8)(*fl & ~2);
    char* p = s;
    for (int i=0; i<16; i++) {
      char* q = *(char**)(p + 4);
      if (q != 0 && *(u32*)(q + 0x114) == 0) {
        calc__Q23EGG13ShadowTextureFv(q);
        *fl = (u8)(*fl | 2);
      }
      p += 4;
    }
    char* r = s;
    for (int i=0; i<16; i++) {
      char* q = *(char**)(r + 4);
      if (q != 0 && *(u32*)(q + 0x114) != 0) {
        calc__Q23EGG13ShadowTextureFv(q);
      }
      r += 4;
    }
  }
}
}

extern "C" {
unsigned short lbl_80386F38[4]; // Shadow flags and alignment.
}
