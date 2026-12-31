typedef int s32;

extern "C" {
s32 lbl_1_bss_6770;
void fn_1_2CC504() { lbl_1_bss_6770 = 0xb; }
#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_2CC504 = (void*)fn_1_2CC504;
#pragma force_active reset
}
