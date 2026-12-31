extern "C" {
void __destroy_arr(void*, void*, int, int);
void __dt__Q23EGG10AudioFxMgrFv(void*, int);
void __dt__Q44nw4r2ut6detail12LinkListImplFv(void*, int);
void __dt__Q23EGG14SimpleAudioMgrFv(void*, int);
void fn_802112E0();
__declspec(noinline) void* __dt__Q23EGG11ExpAudioMgrFv(void* self, int flags) {
  if (self != 0) {
    char* s=(char*)self;
    __dt__Q23EGG10AudioFxMgrFv(s + 0x84c, 0);
    char* sub = s + 0x6bc;
    if (sub != 0) {
      __destroy_arr(sub + 0x28, (void*)fn_802112E0, 0x58, 4);
      if (sub != 0) {
        if (sub + 0xc != 0) __dt__Q44nw4r2ut6detail12LinkListImplFv(sub + 0xc, 0);
      }
    }
    __dt__Q23EGG14SimpleAudioMgrFv(self, 0);
    if (flags > 0) ::operator delete(self);
  }
  return self;
}
}
