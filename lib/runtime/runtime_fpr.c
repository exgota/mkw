#ifdef __CWCC__

// Adapted from the CC0 ogws decompilation (src/runtime/runtime.c).
const double lbl_802470B0[] = {0.0, 4294967296.0, 2147483648.0};

asm unsigned long __cvt_fp2unsigned(register double d) {
    // clang-format off
    nofralloc
    stwu r1, -0x10(r1)
    lis r4, lbl_802470B0@ha
    addi r4, r4, lbl_802470B0@l
    li r3, 0
    lfd f0, 0(r4)
    lfd f3, 8(r4)
    lfd f4, 16(r4)
    fcmpu cr0, f1, f0
    fcmpu cr6, f1, f3
    blt cr0, epilogue
    subi r3, r3, 1
    bge cr6, epilogue
    fcmpu cr7, f1, f4
    fmr f2, f1
    blt cr7, convert_fp
    fsub f2, f1, f4
convert_fp:
    fctiwz f2, f2
    stfd f2, 8(r1)
    lwz r3, 0xc(r1)
    blt cr7, epilogue
    addis r3, r3, 0x8000
epilogue:
    addi r1, r1, 0x10
    blr
    // clang-format on
}

extern void _savefpr_14(void);
extern void _savefpr_15(void);
extern void _savefpr_16(void);
extern void _savefpr_17(void);
extern void _savefpr_18(void);
extern void _savefpr_19(void);
extern void _savefpr_20(void);
extern void _savefpr_21(void);
extern void _savefpr_22(void);
extern void _savefpr_23(void);
extern void _savefpr_24(void);
extern void _savefpr_25(void);
extern void _savefpr_26(void);
extern void _savefpr_27(void);
extern void _savefpr_28(void);
extern void _savefpr_29(void);
extern void _savefpr_30(void);
extern void _savefpr_31(void);
extern void _restfpr_14(void);
extern void _restfpr_15(void);
extern void _restfpr_16(void);
extern void _restfpr_17(void);
extern void _restfpr_18(void);
extern void _restfpr_19(void);
extern void _restfpr_20(void);
extern void _restfpr_21(void);
extern void _restfpr_22(void);
extern void _restfpr_23(void);
extern void _restfpr_24(void);
extern void _restfpr_25(void);
extern void _restfpr_26(void);
extern void _restfpr_27(void);
extern void _restfpr_28(void);
extern void _restfpr_29(void);
extern void _restfpr_30(void);
extern void _restfpr_31(void);

asm static void __save_fpr(void) {
    // clang-format off
    nofralloc
    entry _savefpr_14
        stfd f14, -0x90(r11)
    entry _savefpr_15
        stfd f15, -0x88(r11)
    entry _savefpr_16
        stfd f16, -0x80(r11)
    entry _savefpr_17
        stfd f17, -0x78(r11)
    entry _savefpr_18
        stfd f18, -0x70(r11)
    entry _savefpr_19
        stfd f19, -0x68(r11)
    entry _savefpr_20
        stfd f20, -0x60(r11)
    entry _savefpr_21
        stfd f21, -0x58(r11)
    entry _savefpr_22
        stfd f22, -0x50(r11)
    entry _savefpr_23
        stfd f23, -0x48(r11)
    entry _savefpr_24
        stfd f24, -0x40(r11)
    entry _savefpr_25
        stfd f25, -0x38(r11)
    entry _savefpr_26
        stfd f26, -0x30(r11)
    entry _savefpr_27
        stfd f27, -0x28(r11)
    entry _savefpr_28
        stfd f28, -0x20(r11)
    entry _savefpr_29
        stfd f29, -0x18(r11)
    entry _savefpr_30
        stfd f30, -0x10(r11)
    entry _savefpr_31
        stfd f31, -0x8(r11)
        blr
    // clang-format on
}

asm static void __restore_fpr(void) {
    // clang-format off
    nofralloc
    entry _restfpr_14
        lfd f14, -0x90(r11)
    entry _restfpr_15
        lfd f15, -0x88(r11)
    entry _restfpr_16
        lfd f16, -0x80(r11)
    entry _restfpr_17
        lfd f17, -0x78(r11)
    entry _restfpr_18
        lfd f18, -0x70(r11)
    entry _restfpr_19
        lfd f19, -0x68(r11)
    entry _restfpr_20
        lfd f20, -0x60(r11)
    entry _restfpr_21
        lfd f21, -0x58(r11)
    entry _restfpr_22
        lfd f22, -0x50(r11)
    entry _restfpr_23
        lfd f23, -0x48(r11)
    entry _restfpr_24
        lfd f24, -0x40(r11)
    entry _restfpr_25
        lfd f25, -0x38(r11)
    entry _restfpr_26
        lfd f26, -0x30(r11)
    entry _restfpr_27
        lfd f27, -0x28(r11)
    entry _restfpr_28
        lfd f28, -0x20(r11)
    entry _restfpr_29
        lfd f29, -0x18(r11)
    entry _restfpr_30
        lfd f30, -0x10(r11)
    entry _restfpr_31
        lfd f31, -0x8(r11)
        blr
    // clang-format on
}

#endif
