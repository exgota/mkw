extern "C" {
extern char lbl_1_bss_4FD8[];
extern void fn_1_1FF4C8();
extern void __construct_array(void* array, void (*ctor)(void*), void (*dtor)(void*), int size, int count);
void fn_1_1FF4A8() { __construct_array(lbl_1_bss_4FD8, (void (*)(void*))fn_1_1FF4C8, 0, 0x1c, 0xb); }
#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_1FF4A8 = (void*)fn_1_1FF4A8;
#pragma force_active reset
}
