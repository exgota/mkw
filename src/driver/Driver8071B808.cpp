extern "C" {
void* lbl_1_bss_51D0;
void fn_1_20B454(void* self) { lbl_1_bss_51D0 = self; }
void* fn_1_20B460(void* self, int freeMemory) {
    if (self) {
        lbl_1_bss_51D0 = 0;
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}
void fn_1_20B4AC() {}
void fn_1_20B4B0() {}
void fn_1_20B4B4() {}
}
