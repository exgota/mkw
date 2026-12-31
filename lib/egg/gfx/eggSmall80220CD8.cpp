extern "C" {
void fn_80220AA8(void*);
void* fn_80220CD8() { return (void*)2; }
void fn_80220CE0(void* s) { fn_80220AA8((char*)s - 8); }
}
