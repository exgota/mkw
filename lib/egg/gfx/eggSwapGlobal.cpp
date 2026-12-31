extern "C" {
void* lbl_80386D88;
void* fn_8020FCC4(void* p) { void* old = lbl_80386D88; lbl_80386D88 = p; return old; }
}
