#ifdef __CWCC__

typedef unsigned long long u64;
typedef signed long long s64;
typedef double f64;

// PAL: 0x8002156C
extern void _savegpr_14(void);
// PAL: 0x80021570
extern void _savegpr_15(void);
// PAL: 0x80021574
extern void _savegpr_16(void);
// PAL: 0x80021578
extern void _savegpr_17(void);
// PAL: 0x8002157C
extern void _savegpr_18(void);
// PAL: 0x80021580
extern void _savegpr_19(void);
// PAL: 0x80021584
extern void _savegpr_20(void);
// PAL: 0x80021588
extern void _savegpr_21(void);
// PAL: 0x8002158C
extern void _savegpr_22(void);
// PAL: 0x80021590
extern void _savegpr_23(void);
// PAL: 0x80021594
extern void _savegpr_24(void);
// PAL: 0x80021598
extern void _savegpr_25(void);
// PAL: 0x8002159c
extern void _savegpr_26(void);
// PAL: 0x800215a0
extern void _savegpr_27(void);

// PAL: 0x800215b8
extern void _restgpr_14(void);
// PAL: 0x800215bc
extern void _restgpr_15(void);
// PAL: 0x800215c0
extern void _restgpr_16(void);
// PAL: 0x800215c4
extern void _restgpr_17(void);
// PAL: 0x800215c8
extern void _restgpr_18(void);
// PAL: 0x800215cc
extern void _restgpr_19(void);
// PAL: 0x800215d0
extern void _restgpr_20(void);
// PAL: 0x800215d4
extern void _restgpr_21(void);
// PAL: 0x800215d8
extern void _restgpr_22(void);
// PAL: 0x800215dc
extern void _restgpr_23(void);
// PAL: 0x800215e0
extern void _restgpr_24(void);
// PAL: 0x800215e4
extern void _restgpr_25(void);
// PAL: 0x800215e8
extern void _restgpr_26(void);
// PAL: 0x800215ec
extern void _restgpr_27(void);

static asm void __save_gpr(void) {
  // clang-format off
  nofralloc;
entry _savegpr_14
  stw r14,-72(r11);
entry _savegpr_15
  stw r15,-68(r11);
entry _savegpr_16
  stw r16,-64(r11);
entry _savegpr_17
  stw r17,-60(r11);
entry _savegpr_18
  stw r18,-56(r11);
entry _savegpr_19
  stw r19,-52(r11);
entry _savegpr_20
  stw r20,-48(r11);
entry _savegpr_21
  stw r21,-44(r11);
entry _savegpr_22
  stw r22,-40(r11);
entry _savegpr_23
  stw r23,-36(r11);
entry _savegpr_24
  stw r24,-32(r11);
entry _savegpr_25
  stw r25,-28(r11);
entry _savegpr_26
  stw r26,-24(r11);
entry _savegpr_27
  stw r27,-20(r11);
  stw r28,-16(r11);
  stw r29,-12(r11);
  stw r30,-8(r11);
  stw r31,-4(r11);
  blr;
  // clang-format on
}

static asm void __restore_gpr(void) {
  // clang-format off
  nofralloc;
entry _restgpr_14
  lwz r14,-72(r11);
entry _restgpr_15
  lwz r15,-68(r11);
entry _restgpr_16
  lwz r16,-64(r11);
entry _restgpr_17
  lwz r17,-60(r11);
entry _restgpr_18
  lwz r18,-56(r11);
entry _restgpr_19
  lwz r19,-52(r11);
entry _restgpr_20
  lwz r20,-48(r11);
entry _restgpr_21
  lwz r21,-44(r11);
entry _restgpr_22
  lwz r22,-40(r11);
entry _restgpr_23
  lwz r23,-36(r11);
entry _restgpr_24
  lwz r24,-32(r11);
entry _restgpr_25
  lwz r25,-28(r11);
entry _restgpr_26
  lwz r26,-24(r11);
entry _restgpr_27
  lwz r27,-20(r11);
  lwz r28,-16(r11);
  lwz r29,-12(r11);
  lwz r30,-8(r11);
  lwz r31,-4(r11);
  blr;
  // clang-format on
}


asm u64 __div2u(u64 dividend, u64 divisor) {
    // clang-format off
    nofralloc

    cmpwi r3, 0
    cntlzw r0, r3
    cntlzw r9, r4
    bne lbl_800B1DBC
    addi r0, r9, 0x20

lbl_800B1DBC:
    cmpwi r5, 0
    cntlzw r9, r5
    cntlzw r10, r6
    bne lbl_800B1DD0
    addi r9, r10, 0x20

lbl_800B1DD0:
    cmpw r0, r9
    subfic r10, r0, 0x40
    bgt lbl_800B1E88
    addi r9, r9, 1
    subfic r9, r9, 0x40
    add r0, r0, r9
    subf r9, r9, r10
    mtctr r9
    cmpwi r9, 0x20
    addi r7, r9, -32
    blt lbl_800B1E08
    srw r8, r3, r7
    li r7, 0
    b lbl_800B1E1C

lbl_800B1E08:
    srw r8, r4, r9
    subfic r7, r9, 0x20
    slw r7, r3, r7
    or r8, r8, r7
    srw r7, r3, r9

lbl_800B1E1C:
    cmpwi r0, 0x20
    addic r9, r0, -32
    blt lbl_800B1E34
    slw r3, r4, r9
    li r4, 0
    b lbl_800B1E48

lbl_800B1E34:
    slw r3, r3, r0
    subfic r9, r0, 0x20
    srw r9, r4, r9
    or r3, r3, r9
    slw r4, r4, r0

lbl_800B1E48:
    li r10, -1
    addic r7, r7, 0

lbl_800B1E50:
    adde r4, r4, r4
    adde r3, r3, r3
    adde r8, r8, r8
    adde r7, r7, r7
    subfc r0, r6, r8
    subfe. r9, r5, r7
    blt lbl_800B1E78
    mr r8, r0
    mr r7, r9
    addic r0, r10, 1

lbl_800B1E78:
    bdnz lbl_800B1E50
    adde r4, r4, r4
    adde r3, r3, r3
    blr

lbl_800B1E88:
    li r4, 0
    li r3, 0
    blr
    // clang-format on
}

asm s64 __div2i(s64 dividend, s64 divisor) {
    // clang-format off
    nofralloc

    stwu r1, -0x10(r1)
    rlwinm. r9, r3, 0, 0, 0
    beq lbl_800B1EA8
    subfic r4, r4, 0
    subfze r3, r3

lbl_800B1EA8:
    stw r9, 8(r1)
    rlwinm. r10, r5, 0, 0, 0
    beq lbl_800B1EBC
    subfic r6, r6, 0
    subfze r5, r5

lbl_800B1EBC:
    stw r10, 0xc(r1)
    cmpwi r3, 0
    cntlzw r0, r3
    cntlzw r9, r4
    bne lbl_800B1ED4
    addi r0, r9, 0x20

lbl_800B1ED4:
    cmpwi r5, 0
    cntlzw r9, r5
    cntlzw r10, r6
    bne lbl_800B1EE8
    addi r9, r10, 0x20

lbl_800B1EE8:
    cmpw r0, r9
    subfic r10, r0, 0x40
    bgt lbl_800B1FBC
    addi r9, r9, 1
    subfic r9, r9, 0x40
    add r0, r0, r9
    subf r9, r9, r10
    mtctr r9
    cmpwi r9, 0x20
    addi r7, r9, -32
    blt lbl_800B1F20
    srw r8, r3, r7
    li r7, 0
    b lbl_800B1F34

lbl_800B1F20:
    srw r8, r4, r9
    subfic r7, r9, 0x20
    slw r7, r3, r7
    or r8, r8, r7
    srw r7, r3, r9

lbl_800B1F34:
    cmpwi r0, 0x20
    addic r9, r0, -32
    blt lbl_800B1F4C
    slw r3, r4, r9
    li r4, 0
    b lbl_800B1F60

lbl_800B1F4C:
    slw r3, r3, r0
    subfic r9, r0, 0x20
    srw r9, r4, r9
    or r3, r3, r9
    slw r4, r4, r0

lbl_800B1F60:
    li r10, -1
    addic r7, r7, 0

lbl_800B1F68:
    adde r4, r4, r4
    adde r3, r3, r3
    adde r8, r8, r8
    adde r7, r7, r7
    subfc r0, r6, r8
    subfe. r9, r5, r7
    blt lbl_800B1F90
    mr r8, r0
    mr r7, r9
    addic r0, r10, 1

lbl_800B1F90:
    bdnz lbl_800B1F68
    adde r4, r4, r4
    adde r3, r3, r3
    lwz r9, 8(r1)
    lwz r10, 0xc(r1)
    xor. r7, r9, r10
    beq lbl_800B1FB8
    cmpwi r9, 0
    subfic r4, r4, 0
    subfze r3, r3

lbl_800B1FB8:
    b lbl_800B1FC4

lbl_800B1FBC:
    li r4, 0
    li r3, 0

lbl_800B1FC4:
    addi r1, r1, 0x10
    blr
    // clang-format on
}

asm u64 __mod2u(u64 dividend, u64 divisor) {
    // clang-format off
    nofralloc

    cmpwi r3, 0
    cntlzw r0, r3
    cntlzw r9, r4
    bne lbl_800B1FE0
    addi r0, r9, 0x20

lbl_800B1FE0:
    cmpwi r5, 0
    cntlzw r9, r5
    cntlzw r10, r6
    bne lbl_800B1FF4
    addi r9, r10, 0x20

lbl_800B1FF4:
    cmpw r0, r9
    subfic r10, r0, 0x40
    bgt lbl_800B20AC
    addi r9, r9, 1
    subfic r9, r9, 0x40
    add r0, r0, r9
    subf r9, r9, r10
    mtctr r9
    cmpwi r9, 0x20
    addi r7, r9, -32
    blt lbl_800B202C
    srw r8, r3, r7
    li r7, 0
    b lbl_800B2040

lbl_800B202C:
    srw r8, r4, r9
    subfic r7, r9, 0x20
    slw r7, r3, r7
    or r8, r8, r7
    srw r7, r3, r9

lbl_800B2040:
    cmpwi r0, 0x20
    addic r9, r0, -32
    blt lbl_800B2058
    slw r3, r4, r9
    li r4, 0
    b lbl_800B206C

lbl_800B2058:
    slw r3, r3, r0
    subfic r9, r0, 0x20
    srw r9, r4, r9
    or r3, r3, r9
    slw r4, r4, r0

lbl_800B206C:
    li r10, -1
    addic r7, r7, 0

lbl_800B2074:
    adde r4, r4, r4
    adde r3, r3, r3
    adde r8, r8, r8
    adde r7, r7, r7
    subfc r0, r6, r8
    subfe. r9, r5, r7
    blt lbl_800B209C
    mr r8, r0
    mr r7, r9
    addic r0, r10, 1

lbl_800B209C:
    bdnz lbl_800B2074
    mr r4, r8
    mr r3, r7
    blr

lbl_800B20AC:
    blr
    // clang-format on
}

asm s64 __mod2i(s64 dividend, s64 divisor) {
    // clang-format off
    nofralloc

    cmpwi cr7, r3, 0
    bge cr7, lbl_800B20C0
    subfic r4, r4, 0
    subfze r3, r3

lbl_800B20C0:
    cmpwi r5, 0
    bge lbl_800B20D0
    subfic r6, r6, 0
    subfze r5, r5

lbl_800B20D0:
    cmpwi r3, 0
    cntlzw r0, r3
    cntlzw r9, r4
    bne lbl_800B20E4
    addi r0, r9, 0x20

lbl_800B20E4:
    cmpwi r5, 0
    cntlzw r9, r5
    cntlzw r10, r6
    bne lbl_800B20F8
    addi r9, r10, 0x20

lbl_800B20F8:
    cmpw r0, r9
    subfic r10, r0, 0x40
    bgt lbl_800B21AC
    addi r9, r9, 1
    subfic r9, r9, 0x40
    add r0, r0, r9
    subf r9, r9, r10
    mtctr r9
    cmpwi r9, 0x20
    addi r7, r9, -32
    blt lbl_800B2130
    srw r8, r3, r7
    li r7, 0
    b lbl_800B2144

lbl_800B2130:
    srw r8, r4, r9
    subfic r7, r9, 0x20
    slw r7, r3, r7
    or r8, r8, r7
    srw r7, r3, r9

lbl_800B2144:
    cmpwi r0, 0x20
    addic r9, r0, -32
    blt lbl_800B215C
    slw r3, r4, r9
    li r4, 0
    b lbl_800B2170

lbl_800B215C:
    slw r3, r3, r0
    subfic r9, r0, 0x20
    srw r9, r4, r9
    or r3, r3, r9
    slw r4, r4, r0

lbl_800B2170:
    li r10, -1
    addic r7, r7, 0

lbl_800B2178:
    adde r4, r4, r4
    adde r3, r3, r3
    adde r8, r8, r8
    adde r7, r7, r7
    subfc r0, r6, r8
    subfe. r9, r5, r7
    blt lbl_800B21A0
    mr r8, r0
    mr r7, r9
    addic r0, r10, 1

lbl_800B21A0:
    bdnz lbl_800B2178
    mr r4, r8
    mr r3, r7

lbl_800B21AC:
    bge cr7, lbl_800B21B8
    subfic r4, r4, 0
    subfze r3, r3

lbl_800B21B8:
    blr
    // clang-format on
}

asm s64 __shl2i(s64 x, register int n) {
    // clang-format off
    nofralloc

    subfic r8, n, 32
    addic r9, n, -32

    slw r3, r3, n
    srw r10, r4, r8
    or r3, r3, r10
    slw r10, r4, r9
    or r3, r3, r10
    slw r4, r4, n

    blr
    // clang-format on
}

asm void __shr2u(void)
{
	nofralloc
	subfic	r8,r5,32
	subic	r9,r5,32
	srw		r4,r4,r5
	slw		r10,r3,r8
	or		r4,r4,r10
	srw		r10,r3,r9
	or		r4,r4,r10
	srw		r3,r3,r5
	blr
}
asm void __cvt_ull_flt(void){
    nofralloc
    stwu r1,-0x10(r1)
    or. r7,r3,r4
    li r6,0x0
    beq zero
    cntlzw r7,r3
    cntlzw r8,r4
    rlwinm r9,r7,0x1a,0x0,0x4
    srawi r9,r9,0x1f
    and r9,r9,r8
    add r7,r7,r9
    subfic r8,r7,0x20
    subic r9,r7,0x20
    slw r3,r3,r7
    srw r10,r4,r8
    or r3,r3,r10
    slw r10,r4,r9
    or r3,r3,r10
    slw r4,r4,r7
    subf r6,r7,r6
    rlwinm r7,r4,0x0,0x15,0x1f
    cmpwi r7,0x400
    addi r6,r6,0x43e
    blt noround
    bgt round
    rlwinm. r7,r4,0x0,0x14,0x14
    beq noround
round:
    addic r4,r4,0x800
    addze r3,r3
    addze r6,r6
noround:
    rlwinm r4,r4,0x15,0x0,0x1f
    rlwimi r4,r3,0x15,0x0,0xa
    rlwinm r3,r3,0x15,0xc,0x1f
    rlwinm r6,r6,0x14,0x0,0xb
    or r3,r6,r3
zero:
    stw r3,0x8(r1)
    stw r4,0xc(r1)
    lfd f1,0x8(r1)
    frsp f1,f1
    addi r1,r1,0x10
    blr
}

//unused
asm u64 __cvt_dbl_ull(f64 x) {
    // clang-format off
    nofralloc

    stwu r1, -0x10(r1)
    stfd f1, 8(r1)
    lwz r3, 8(r1)
    lwz r4, 0xc(r1)
    rlwinm r5, r3, 0xc, 0x15, 0x1f
    cmplwi r5, 0x3ff
    bge lbl_800B2208

lbl_800B21FC:
    li r3, 0
    li r4, 0
    b lbl_800B2280

lbl_800B2208:
    rlwinm. r6, r3, 0, 0, 0
    bne lbl_800B21FC
    clrlwi r3, r3, 0xc
    oris r3, r3, 0x10
    addi r5, r5, -1075
    cmpwi r5, 0
    bge lbl_800B224C
    neg r5, r5
    subfic r8, r5, 0x20
    addic r9, r5, -32
    srw r4, r4, r5
    slw r10, r3, r8
    or r4, r4, r10
    srw r10, r3, r9
    or r4, r4, r10
    srw r3, r3, r5
    b lbl_800B2280

lbl_800B224C:
    cmpwi r5, 0xb
    ble+ lbl_800B2260
    li r3, -1
    li r4, -1
    b lbl_800B2280

lbl_800B2260:
    subfic r8, r5, 0x20
    addic r9, r5, -32
    slw r3, r3, r5
    srw r10, r4, r8
    or r3, r3, r10
    slw r10, r4, r9
    or r3, r3, r10
    slw r4, r4, r5

lbl_800B2280:
    addi r1, r1, 0x10
    blr
    // clang-format on
}

#endif
