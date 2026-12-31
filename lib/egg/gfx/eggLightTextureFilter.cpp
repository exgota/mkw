typedef unsigned short u16;
extern "C" void LightMap_doupdate(void* self) {
  char* s=(char*)self;
  void* item;
  int outOffset;
  int i;
  int outCount;
  outCount = 0;
  i = 0;
  outOffset = 0;
  item = 0;
  for (; i < *(u16*)(*(char**)(s+0xc)+4); i++) {
    char* parent = *(char**)(s+0xc);
    item = *(void**)(*(char**)(parent+0xc) + ((unsigned int)(u16)i << 2));
    u16 f = *(u16*)((char*)item + 0x76);
    if ((f & 1) != 0 && (f & 0x20) != 0) {
      *(void**)(*(char**)(s+0x18) + outOffset) = item;
      outCount++;
      outOffset += 4;
      if (outCount >= *(u16*)(s+0x14)) break;
    }
  }
  for (; outCount < *(u16*)(s+0x14); outCount++) {
    *(void**)(*(char**)(s+0x18) + (outCount<<2)) = 0;
  }
}
