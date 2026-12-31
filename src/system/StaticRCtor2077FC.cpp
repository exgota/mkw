typedef float f32;

extern "C" {
extern f32 lbl_1_rodata_128B0;
extern f32 lbl_1_bss_5178[3];
void fn_1_2077FC() {
    f32 v = lbl_1_rodata_128B0;
    lbl_1_bss_5178[0] = v;
    lbl_1_bss_5178[1] = v;
    lbl_1_bss_5178[2] = v;
}
#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_2077FC = (void*)fn_1_2077FC;
#pragma force_active reset
}
