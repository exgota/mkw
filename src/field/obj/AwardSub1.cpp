#include <rk_types.h>

extern "C" {
extern const f32 lbl_1_rodata_590;
extern const f32 lbl_1_rodata_134E4;
extern const f32 lbl_1_rodata_134E8;
extern u16 lbl_1_data_18B3A;

f32 lbl_1_bss_5558 = lbl_1_rodata_134E4 + lbl_1_rodata_590;
f32 lbl_1_bss_555C = lbl_1_bss_5558 * lbl_1_rodata_134E8;
u16 lbl_1_bss_5560[4] = { (u16)(lbl_1_data_18B3A | 0xc), 0, 0, 0 };
}
