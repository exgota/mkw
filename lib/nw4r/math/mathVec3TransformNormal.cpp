#include "nw4r/math/mathTypes.hpp"

namespace nw4r {
namespace math {

VEC3* VEC3TransformNormal(VEC3* pOut, const MTX34* pMtx, const VEC3* pVec) {
  VEC3 tmp;
  tmp.x = pMtx->e._00 * pVec->x + pMtx->e._01 * pVec->y + pMtx->e._02 * pVec->z;
  tmp.y = pMtx->e._10 * pVec->x + pMtx->e._11 * pVec->y + pMtx->e._12 * pVec->z;
  tmp.z = pMtx->e._20 * pVec->x + pMtx->e._21 * pVec->y + pMtx->e._22 * pVec->z;

  pOut->x = tmp.x;
  pOut->y = tmp.y;
  pOut->z = tmp.z;

  return pOut;
}

} // namespace math
} // namespace nw4r
