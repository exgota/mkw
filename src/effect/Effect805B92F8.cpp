extern "C" void __dt__21MaterialModelDirectorFv(void*);

extern "C" void MaterialModelDirector_destroy_thunk(void* p) {
  __dt__21MaterialModelDirectorFv((unsigned char*)p - 0x4c);
}
