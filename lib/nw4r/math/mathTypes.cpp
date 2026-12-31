#include "mathTypes.hpp"

#include "mathConstants.hpp"
#include "mathTriangular.hpp"

#ifndef __MWERKS__
#include "mathReciprocalEstimate.hpp"
#include <math.h>
#endif

extern "C" {
extern const f32 lbl_80387EA8;
extern const f32 lbl_80387EAC;
extern const f32 lbl_80387EB0;
extern const f32 lbl_80387EB8[2]; // 65536.0f, one full turn of the scaled index

/*
const f32 lbl_80387EA8 = 0.0f;
const f32 lbl_80387EAC = 1.0f;
const f32 lbl_80387EB0 = ((2 * 3.141592653589793f) / 256.f);
*/
}

namespace nw4r {
namespace math {

#ifdef __MWERKS__
MTX33* MTX33Identity(register MTX33* out) {
  register f32 n00 = lbl_80387EA8;
  register f32 n11 = lbl_80387EAC;
  register f32 n10;
  asm
  {
    ps_merge00 n10, n11, n00
    psq_st n10, 0(out), 0, 0
    psq_st n00, 8(out), 0, 0
    psq_st n10, 16(out), 0, 0
    psq_st n00, 24(out), 0, 0
    stfs n11, 32(out)
  }
  return out;
}
#else
MTX33* MTX33Identity(MTX33* out) {
  for (int i = 0; i < 9; i++)
    ((f32*)out)[i] = (i % 4) ? 0.0f : 1.0f;
  return out;
}
#endif

#ifdef __MWERKS__
MTX33* MTX34ToMTX33(register MTX33* out, const register MTX34* in) {
  register f32 _fp0, _fp1, _fp2, _fp3, _fp4, _fp5;
  asm
  {
    psq_l _fp0, 0(in), 0, 0
    psq_l _fp1, 8(in), 0, 0
    psq_l _fp2, 16(in), 0, 0
    psq_l _fp3, 24(in), 0, 0
    psq_l _fp4, 32(in), 0, 0
    psq_l _fp5, 40(in), 0, 0
    psq_st _fp0, 0(out), 0, 0
    psq_st _fp1, 8(out), 1, 0
    psq_st _fp2, 12(out),0, 0
    psq_st _fp3, 20(out), 1, 0
    psq_st _fp4, 24(out), 0, 0
    psq_st _fp5, 32(out), 1, 0
  }
  return out;
}
#else
MTX33* MTX34ToMTX33(MTX33* out, const MTX34* in) {
  MTX33 tmp;
  for (int i = 0; i < 9; i++)
    ((f32*)&tmp)[i] = ((const f32*)in)[i + i / 3];
  *out = tmp;
  return out;
}
#endif

#ifdef __MWERKS__
// clang-format off
asm u32 MTX34InvTranspose(register MTX33* inv, register const MTX34* in) {
  nofralloc
  psq_l fp0, 0(in), 1, 0;
  psq_l fp1, 4(in), 0, 0;
  psq_l fp2, 16(in), 1, 0;
  ps_merge10 fp6, fp1, fp0;
  psq_l fp3, 20(in), 0, 0;
  psq_l fp4, 32(in), 1, 0;
  ps_merge10 fp7, fp3, fp2;
  psq_l fp5, 36(in), 0, 0;
  ps_mul fp11, fp3, fp6;
  ps_merge10 fp8, fp5, fp4;
  ps_mul fp13, fp5, fp7;
  ps_msub fp11, fp1, fp7, fp11;
  ps_mul fp12, fp1, fp8;
  ps_msub fp13, fp3, fp8, fp13;
  ps_msub fp12, fp5, fp6, fp12;
  ps_mul fp10, fp3, fp4;
  ps_mul fp9, fp0, fp5;
  ps_mul fp8, fp1, fp2;
  ps_msub fp10, fp2, fp5, fp10;
  ps_msub fp9, fp1, fp4, fp9;
  ps_msub fp8, fp0, fp3, fp8;
  ps_mul fp7, fp0, fp13;
  ps_sub fp1, fp1, fp1;
  ps_madd fp7, fp2, fp12, fp7;
  ps_madd fp7, fp4, fp11, fp7;
  ps_cmpo0 cr0, fp7, fp1;
  bne loc0;
  li r3, 0;
  blr;
loc0:
  fres fp0, fp7;
  ps_add fp6, fp0, fp0;
  ps_mul fp5, fp0, fp0;
  ps_nmsub fp0, fp7, fp5, fp6;
  ps_add fp6, fp0, fp0;
  ps_mul fp5, fp0, fp0;
  ps_nmsub fp0, fp7, fp5, fp6;
  ps_muls0 fp13, fp13, fp0;
  ps_muls0 fp12, fp12, fp0;
  psq_st fp13, 0x00(r3), 0, 0;
  ps_muls0 fp11, fp11, fp0;
  psq_st fp12, 0x0c(r3), 0, 0;
  ps_muls0 fp10, fp10, fp0;
  psq_st fp11, 0x18(r3), 0, 0;
  ps_muls0 fp9, fp9, fp0;
  psq_st fp10, 0x8(r3), 1, 0;
  ps_muls0 fp8, fp8, fp0;
  psq_st fp9, 0x14(r3), 1, 0;
  psq_st fp8, 0x20(r3), 1, 0;
  li r3, 1;
  blr;
}
// clang-format on
#else
u32 MTX34InvTranspose(MTX33* inv, const MTX34* in) {
  const f32* m = (const f32*)in;
  f32* out = (f32*)inv;
  const f32 c00 = fmaf(m[5], m[10], -(m[9] * m[6]));
  const f32 c01 = fmaf(m[6], m[8], -(m[10] * m[4]));
  const f32 c02 = fmaf(m[4], m[9], -(m[5] * m[8]));
  const f32 c10 = fmaf(m[9], m[2], -(m[1] * m[10]));
  const f32 c11 = fmaf(m[10], m[0], -(m[2] * m[8]));
  const f32 c12 = fmaf(m[1], m[8], -(m[0] * m[9]));
  const f32 c20 = fmaf(m[1], m[6], -(m[5] * m[2]));
  const f32 c21 = fmaf(m[2], m[4], -(m[6] * m[0]));
  const f32 c22 = fmaf(m[0], m[5], -(m[1] * m[4]));
  const f32 det = fmaf(m[8], c20, fmaf(m[4], c10, m[0] * c00));
  if (det == 0.0f)
    return 0;
  f32 invDet = detail::ReciprocalEstimate(det);
  invDet = -fmaf(det, invDet * invDet, -(invDet + invDet));
  invDet = -fmaf(det, invDet * invDet, -(invDet + invDet));
  out[0] = c00 * invDet;
  out[1] = c01 * invDet;
  out[2] = c02 * invDet;
  out[3] = c10 * invDet;
  out[4] = c11 * invDet;
  out[5] = c12 * invDet;
  out[6] = c20 * invDet;
  out[7] = c21 * invDet;
  out[8] = c22 * invDet;
  return 1;
}
#endif

#ifdef __MWERKS__
MTX34* MTX34Zero(register MTX34* out) {
  register f32 zero = lbl_80387EA8;
  asm
  {
    psq_st zero, 0(out), 0, 0;
    psq_st zero, 8(out), 0, 0;
    psq_st zero, 16(out), 0, 0;
    psq_st zero, 24(out), 0, 0;
    psq_st zero, 32(out), 0, 0;
    psq_st zero, 40(out), 0, 0;
  }
  return out;
}

MTX34* MTX34Mult(register MTX34* out, const register MTX34* in,
                 register f32 f) {
  register f32 a, b;
  asm
  {
    psq_l a, 0(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 0(out), 0, 0;

    psq_l a, 8(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 8(out), 0, 0;

    psq_l a, 16(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 16(out), 0, 0;

    psq_l a, 24(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 24(out), 0, 0;

    psq_l a, 32(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 32(out), 0, 0;

    psq_l a, 40(in), 0, 0;
    ps_muls0 b, a, f;
    psq_st b, 40(out), 0, 0;
  }
  return out;
}

MTX34* MTX34Scale(register MTX34* out, const register MTX34* in,
                  const register VEC3* scale) {
  register f32 xy, z1;
  register f32 r0a, r0b;
  register f32 r1a, r1b;
  register f32 r2a, r2b;
  asm
  {
    psq_l xy, 0(scale), 0, 0
    psq_l z1, 8(scale), 1, 0

    psq_l r0a, 0(in), 0, 0
    psq_l r0b, 8(in), 0, 0
    psq_l r1a, 16(in), 0, 0
    psq_l r1b, 24(in), 0, 0
    psq_l r2a, 32(in), 0, 0
    psq_l r2b, 40(in), 0, 0

    ps_mul r0a, r0a, xy
    ps_mul r1a, r1a, xy
    ps_mul r2a, r2a, xy
    ps_mul r0b, r0b, z1
    ps_mul r1b, r1b, z1
    ps_mul r2b, r2b, z1

    psq_st r0a, 0(out), 0, 0
    psq_st r0b, 8(out), 0, 0
    psq_st r1a, 16(out), 0, 0
    psq_st r1b, 24(out), 0, 0
    psq_st r2a, 32(out), 0, 0
    psq_st r2b, 40(out), 0, 0
  }
  return out;
}

MTX34* MTX34Trans(register MTX34* out, const register MTX34* in,
                  const register VEC3* trans) {
  register f32 xy, z1;
  register f32 vv0, vv1, vv2, vv3, vv4, vv5;
  register f32 tmp0, tmp1, tmp2;
  asm
  {
    psq_l vv0, 0(in), 0, 0;
    psq_st vv0, 0(out), 0, 0;
    psq_l vv1, 8(in), 0, 0;
    psq_st vv1, 8(out), 0, 0;
    psq_l vv2, 16(in), 0, 0;
    psq_st vv2, 16(out), 0, 0;
    psq_l vv3, 24(in), 0, 0;
    psq_st vv3, 24(out), 0, 0;
    psq_l vv4, 32(in), 0, 0;
    psq_st vv4, 32(out), 0, 0;
    psq_l vv5, 40(in), 0, 0;
    psq_st vv5, 40(out), 0, 0;
    psq_l xy, 0(trans), 0, 0;
    psq_l z1, 8(trans), 1, 0;
    ps_mul tmp0, vv0, xy;
    ps_madd tmp1, vv1, z1, tmp0;
    ps_sum0 tmp2, tmp1, tmp2, tmp1;
    psq_st tmp2, 12(out), 1, 0;
    ps_mul tmp0, vv2, xy;
    ps_madd tmp1, vv3, z1, tmp0;
    ps_sum0 tmp2, tmp1, tmp2, tmp1;
    psq_st tmp2, 28(out), 1, 0;
    ps_mul tmp0, vv4, xy;
    ps_madd tmp1, vv5, z1, tmp0;
    ps_sum0 tmp2, tmp1, tmp2, tmp1;
    psq_st tmp2, 44(out), 1, 0;
  }
  return out;
}

MTX34* MTX34MAdd(register MTX34* out, register f32 t, const register MTX34* m1,
                 const register MTX34* m2) {
  register f32 a, b, c;
  asm
  {
    psq_l a, 0(m1), 0, 0;
    psq_l b, 0(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 0(out), 0, 0;

    psq_l a, 8(m1), 0, 0;
    psq_l b, 8(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 8(out), 0, 0;

    psq_l a, 16(m1), 0, 0;
    psq_l b, 16(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 16(out), 0, 0;

    psq_l a, 24(m1), 0, 0;
    psq_l b, 24(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 24(out), 0, 0;

    psq_l a, 32(m1), 0, 0;
    psq_l b, 32(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 32(out), 0, 0;

    psq_l a, 40(m1), 0, 0;
    psq_l b, 40(m2), 0, 0;
    ps_muls0 a, a, t;
    ps_add c, a, b;
    psq_st c, 40(out), 0, 0;
  }
  return out;
}
#else
MTX34* MTX34Zero(MTX34* out) {
  for (int i = 0; i < 12; i++)
    ((f32*)out)[i] = 0.0f;
  return out;
}

MTX34* MTX34Mult(MTX34* out, const MTX34* in, f32 f) {
  for (int i = 0; i < 12; i++)
    ((f32*)out)[i] = ((const f32*)in)[i] * f;
  return out;
}

MTX34* MTX34Scale(MTX34* out, const MTX34* in, const VEC3* scale) {
  const f32 column[4] = {scale->x, scale->y, scale->z, 1.0f};
  for (int i = 0; i < 12; i++)
    ((f32*)out)[i] = ((const f32*)in)[i] * column[i % 4];
  return out;
}

MTX34* MTX34Trans(MTX34* out, const MTX34* in, const VEC3* trans) {
  const f32 tx = trans->x;
  const f32 ty = trans->y;
  const f32 tz = trans->z;
  for (int i = 0; i < 12; i += 4) {
    const f32* from = (const f32*)in + i;
    f32* to = (f32*)out + i;
    const f32 m0 = from[0];
    const f32 m1 = from[1];
    const f32 m2 = from[2];
    const f32 m3 = from[3];
    to[0] = m0;
    to[1] = m1;
    to[2] = m2;
    to[3] = fmaf(m2, tz, m0 * tx) + fmaf(m3, 1.0f, m1 * ty);
  }
  return out;
}

MTX34* MTX34MAdd(MTX34* out, f32 t, const MTX34* m1, const MTX34* m2) {
  for (int i = 0; i < 12; i++)
    ((f32*)out)[i] = ((const f32*)m1)[i] * t + ((const f32*)m2)[i];
  return out;
}
#endif

MTX34* MTX34RotAxisFIdx(MTX34* out, const VEC3* axis, f32 amnt) {
  PSMTXRotAxisRad(*out, *axis, lbl_80387EB0 * amnt);
  return out;
}

using detail::gSinCosTbl; // the assembler takes no scoped names

// PAL 0x80085940
// Rotation by three angles in table indices (256 per turn): two sines and cosines at a time.
#ifdef __MWERKS__
// clang-format off
asm MTX34* MTX34RotXYZFIdx(register MTX34* out, register f32 x, register f32 y, register f32 z) {
  nofralloc
  lis r4, gSinCosTbl@ha;
  la r0, lbl_80387EB8(r2);
  stwu r1, -0x10(r1);
  addi r4, r4, gSinCosTbl@l;
  psq_lx fp0, 0, r0, 0, 0;
  ps_merge00 fp6, fp1, fp2;
  addi r7, r1, 0x8;
  ps_merge00 fp0, fp0, fp0;
  ps_abs fp4, fp6;
  ps_neg fp1, fp0;
  ps_sub fp2, fp0, fp0;
  ps_cmpu0 cr0, fp4, fp0;
  ble loc1;
  nop;
loc0:
  ps_sum0 fp4, fp4, fp4, fp1;
  ps_cmpu0 cr0, fp4, fp0;
  bgt loc0;
loc1:
  ps_cmpu1 cr0, fp4, fp0;
  ble loc3;
  ps_merge10 fp4, fp4, fp4;
loc2:
  ps_sum0 fp4, fp4, fp4, fp1;
  ps_cmpu0 cr0, fp4, fp0;
  bgt loc2;
  ps_merge10 fp4, fp4, fp4;
loc3:
  psq_st fp4, 0x0(r7), 0, 3;
  psq_l fp7, 0x0(r7), 0, 3;
  fabs fp5, fp3;
  lwz r0, 0x8(r1);
  fcmpu cr0, fp5, fp0;
  ble loc5;
loc4:
  fsubs fp5, fp5, fp0;
  fcmpu cr0, fp5, fp0;
  bgt loc4;
loc5:
  psq_st fp5, 0x0(r7), 1, 3;
  rlwinm r5, r0, 20, 20, 27;
  add r5, r4, r5;
  ps_sub fp7, fp4, fp7;
  psq_l fp4, 0x0(r5), 0, 0;
  rlwinm r6, r0, 4, 20, 27;
  psq_l fp8, 0x8(r5), 0, 0;
  ps_cmpu0 cr0, fp6, fp2;
  add r6, r4, r6;
  ps_madds0 fp0, fp8, fp7, fp4;
  psq_l fp4, 0x0(r6), 0, 0;
  psq_l fp8, 0x8(r6), 0, 0;
  lhz r0, 0x8(r1);
  bge loc6;
  ps_neg fp9, fp0;
  ps_merge01 fp0, fp9, fp0;
loc6:
  ps_madds1 fp1, fp8, fp7, fp4;
  psq_l fp7, 0x0(r7), 1, 3;
  rlwinm r0, r0, 4, 20, 27;
  ps_cmpu1 cr0, fp6, fp2;
  add r5, r4, r0;
  fsubs fp7, fp5, fp7;
  psq_l fp4, 0x0(r5), 0, 0;
  psq_l fp8, 0x8(r5), 0, 0;
  bge loc7;
  ps_neg fp9, fp1;
  ps_merge01 fp1, fp9, fp1;
loc7:
  fcmpu cr0, fp3, fp2;
  ps_madds0 fp2, fp8, fp7, fp4;
  bge loc8;
  ps_neg fp9, fp2;
  ps_merge01 fp2, fp9, fp2;
loc8:
  ps_neg fp3, fp0;
  ps_muls1 fp5, fp2, fp1;
  ps_sub fp7, fp0, fp0;
  ps_merge10 fp3, fp3, fp0;
  ps_merge10 fp6, fp5, fp5;
  psq_st fp7, 0x2c(r3), 1, 0;
  ps_muls0 fp4, fp0, fp2;
  psq_st fp6, 0x0(r3), 1, 0;
  ps_muls1 fp6, fp0, fp2;
  ps_muls0 fp8, fp3, fp2;
  ps_muls1 fp2, fp3, fp2;
  ps_madds0 fp6, fp6, fp1, fp8;
  ps_neg fp2, fp2;
  psq_st fp6, 0x4(r3), 0, 0;
  ps_merge00 fp6, fp7, fp5;
  psq_st fp6, 0xc(r3), 0, 0;
  ps_madds0 fp6, fp4, fp1, fp2;
  psq_st fp6, 0x14(r3), 0, 0;
  ps_neg fp6, fp1;
  ps_merge00 fp6, fp7, fp6;
  psq_st fp6, 0x1c(r3), 0, 0;
  ps_muls1 fp6, fp0, fp1;
  psq_st fp6, 0x24(r3), 0, 0;
  addi r1, r1, 0x10;
  blr;
}
// clang-format on
#else
MTX34* MTX34RotXYZFIdx(MTX34* out, f32 x, f32 y, f32 z) {
  f32 sx, cx, sy, cy, sz, cz;
  SinCosFIdx(&sx, &cx, x);
  SinCosFIdx(&sy, &cy, y);
  SinCosFIdx(&sz, &cz, z);
  f32* m = (f32*)out;
  m[0] = cz * cy;
  m[1] = fmaf(sx * cz, sy, (-cx) * sz);
  m[2] = fmaf(cx * cz, sy, sx * sz);
  m[3] = 0.0f;
  m[4] = sz * cy;
  m[5] = fmaf(sx * sz, sy, -((-cx) * cz));
  m[6] = fmaf(cx * sz, sy, -(sx * cz));
  m[7] = 0.0f;
  m[8] = -sy;
  m[9] = sx * cy;
  m[10] = cx * cy;
  m[11] = 0.0f;
  return out;
}
#endif

} // namespace math
} // namespace nw4r
