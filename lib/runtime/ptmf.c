#ifdef __CWCC__

// Adapted from the CC0 Petari decompilation (Runtime/ptmf.c).
typedef struct PTMF {
    long this_delta;
    long vtbl_offset;
    union {
        void* func_addr;
        long ventry_offset;
    } func_data;
} PTMF;

typedef struct PTMFNull {
    PTMF value;
    unsigned long reserved;
} PTMFNull;

const PTMFNull __ptmf_null = {{0, 0, 0}, 0};

asm long __ptmf_test(register PTMF* ptmf) {
    // clang-format off
    nofralloc
    lwz     r5,PTMF.this_delta(r3)
    lwz     r6,PTMF.vtbl_offset(r3)
    lwz     r7,PTMF.func_data(r3)
    li      r3,1
    cmpwi   cr0,r5,0
    cmpwi   cr6,r6,0
    cmpwi   cr7,r7,0
    bnelr   cr0
    bnelr   cr6
    bnelr   cr7
    li      r3,0
    blr
    // clang-format on
}

asm long __ptmf_cmpr(register PTMF* ptmf1, register PTMF* ptmf2) {
    // clang-format off
    nofralloc
    lwz     r5,PTMF.this_delta(r3)
    lwz     r6,PTMF.this_delta(r4)
    lwz     r7,PTMF.vtbl_offset(r3)
    lwz     r8,PTMF.vtbl_offset(r4)
    lwz     r9,PTMF.func_data(r3)
    lwz     r10,PTMF.func_data(r4)
    li      r3,1
    cmpw    cr0,r5,r6
    cmpw    cr6,r7,r8
    cmpw    cr7,r9,r10
    bnelr   cr0
    bnelr   cr6
    bnelr   cr7
    li      r3,0
    blr
    // clang-format on
}

asm void __ptmf_scall(...) {
    // clang-format off
    nofralloc
    lwz     r0,PTMF.this_delta(r12)
    lwz     r11,PTMF.vtbl_offset(r12)
    lwz     r12,PTMF.func_data(r12)
    add     r3,r3,r0
    cmpwi   cr0,r11,0
    blt     cr0,@1
    lwzx    r12,r3,r12
    lwzx    r12,r12,r11

@1  mtctr   r12
    bctr
    // clang-format on
}

#endif
