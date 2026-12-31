typedef unsigned char u8;
typedef float f32;

extern "C" {
extern u8 lbl_80386EF0;
extern f32 lbl_80385FA0;
extern const f32 lbl_80388FC0;
extern const f32 lbl_80388FC4;
extern const f32 lbl_80388FD4;
extern const f32 lbl_80388FD8;
void GXSetProjection(f32 mtx[4][4], int type);

static inline f32 mul_f32(f32 a, f32 b) { return a * b; }

void fn_80239BB8(void* self) {
    char* s = (char*)self;
    f32 mtx[4][4];

    f32 tmp = lbl_80388FC0 / ((*(f32*)(s + 0x1c) - *(f32*)(s + 0x18)) * (lbl_80386EF0 ? lbl_80385FA0 : lbl_80388FC0));
    f32 n2 = lbl_80388FD4 * *(f32*)(s + 0x08);
    mtx[0][0] = n2 * tmp;
    mtx[0][1] = lbl_80388FC4;
    mtx[0][2] = tmp * ((*(f32*)(s + 0x1c) + *(f32*)(s + 0x18)) * (lbl_80386EF0 ? lbl_80385FA0 : lbl_80388FC0));
    mtx[0][3] = lbl_80388FC4;

    f32 tmp2 = lbl_80388FC0 / (*(f32*)(s + 0x10) - *(f32*)(s + 0x14));
    mtx[1][0] = lbl_80388FC4;
    mtx[1][1] = mul_f32(lbl_80388FD4 * *(f32*)(s + 0x08), tmp2);
    mtx[1][2] = tmp2 * (*(f32*)(s + 0x10) + *(f32*)(s + 0x14));
    mtx[1][3] = lbl_80388FC4;

    mtx[2][0] = lbl_80388FC4;
    mtx[2][1] = lbl_80388FC4;
    tmp = lbl_80388FC0 / (*(f32*)(s + 0x0c) - *(f32*)(s + 0x08));
    mtx[2][2] = -(*(f32*)(s + 0x08)) * tmp;
    mtx[2][3] = tmp * -(*(f32*)(s + 0x0c) * *(f32*)(s + 0x08));

    mtx[3][0] = lbl_80388FC4;
    mtx[3][1] = lbl_80388FC4;
    mtx[3][2] = lbl_80388FD8;
    mtx[3][3] = lbl_80388FC4;

    GXSetProjection(mtx, 0);
}
}
