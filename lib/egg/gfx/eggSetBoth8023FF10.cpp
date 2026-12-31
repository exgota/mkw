typedef unsigned int u32;
extern "C" void fn_8023FF10(void* self, u32 v) {
  char* s=(char*)self;
  char* p = *(char**)(s + 0x10c);
  *(u32*)(p + 4) = v;
  char* q = *(char**)(s + 0x110);
  *(u32*)(q + 4) = v;
}
