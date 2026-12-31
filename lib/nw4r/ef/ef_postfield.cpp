#include <nw4r/ef.h>
#include <nw4r/ef/ef_postfield.h>
#include <nw4r/math.h>

#include <revolution/MTX.h>

#include <float.h>

extern "C" {
bool ef_Normalize(nw4r::math::VEC3*, const nw4r::math::VEC3*);
nw4r::math::MTX34* ef_PSMTX34RotXYZRad(nw4r::math::MTX34*, f32, f32, f32);
nw4r::math::MTX34* ef_MTX34ScaleNonZero_800373C0(nw4r::math::MTX34*, const nw4r::math::VEC3*,
                               const nw4r::math::MTX34*);
f32 FrSqrt(f32 x);
}

namespace nw4r {
namespace ef {

namespace {

inline f32 EfFSqrt(f32 x) {
    return x <= 0.0f ? 0.0f : x * ::FrSqrt(x);
}

} // namespace

int CheckCollision_Sphere(const math::VEC3* pPos, u8 option) {
    math::VEC3 pos = *pPos;

    if (pos.y < -1.0f || pos.y > 1.0f) {
        return 3;
    }

    if ((option & 1) && pos.y < 0.0f) {
        return 3;
    }

    if ((option & 2) && pos.y > 0.0f) {
        return 3;
    }

    if (pos.x < -1.0f || pos.x > 1.0f) {
        return 3;
    }

    if (pos.z < -1.0f || pos.z > 1.0f) {
        return 3;
    }

    f32 lenSq = math::VEC3LenSq(&pos);
    if (lenSq > 1.0f) {
        return 3;
    }

    if (lenSq == 1.0f) {
        return 1;
    }

    if (option != 0 && pos.y == 0.0f) {
        return 1;
    }

    return 2;
}

int CheckCollision_Cube(const math::VEC3* pPos) {
    bool onFace = false;
    math::VEC3 pos = *pPos;

    if (pos.x < -1.0f || pos.x > 1.0f) {
        return 3;
    }
    if (pos.x == 1.0f || pos.x == -1.0f) {
        onFace = true;
    }

    if (pos.y < -1.0f || pos.y > 1.0f) {
        return 3;
    }
    if (pos.y == 1.0f || pos.y == -1.0f) {
        onFace = true;
    }

    if (pos.z < -1.0f || pos.z > 1.0f) {
        return 3;
    }
    if (onFace || pos.z == 1.0f || pos.z == -1.0f) {
        return 1;
    }

    return 2;
}

int CheckCollision_Cylinder(const math::VEC3* pPos) {
    math::VEC3 pos = *pPos;

    if (pos.y < -1.0f || pos.y > 1.0f) {
        return 3;
    }

    if (pos.x < -1.0f || pos.x > 1.0f) {
        return 3;
    }

    if (pos.z < -1.0f || pos.z > 1.0f) {
        return 3;
    }

    f32 distSq = pos.x * pos.x + pos.z * pos.z;
    if (distSq > 1.0f) {
        return 3;
    }

    if (distSq == 1.0f) {
        return 1;
    }

    if (pos.y == -1.0f || pos.y == 1.0f) {
        return 1;
    }

    return 2;
}

int CheckCollision_Circle(const math::VEC3* pPos, u8 option) {
    math::VEC3 pos;

    switch (option) {
    case 0:
        pos.x = pPos->x;
        pos.y = pPos->y;
        pos.z = pPos->z;
        break;
    case 1:
        pos.x = pPos->x;
        pos.y = pPos->z;
        pos.z = -pPos->y;
        break;
    case 2:
        pos.x = -pPos->y;
        pos.y = pPos->x;
        pos.z = pPos->z;
        break;
    }

    if (pos.y > 0.0f) {
        return 3;
    }
    if (pos.y < 0.0f) {
        return 3;
    }

    if (pos.x < -1.0f || pos.x > 1.0f) {
        return 4;
    }
    if (pos.z < -1.0f || pos.z > 1.0f) {
        return 4;
    }

    if (pos.x * pos.x + pos.z * pos.z > 1.0f) {
        return 4;
    }

    return 1;
}

int CheckCollision_Square(const math::VEC3* pPos, u8 option) {
    math::VEC3 pos;

    switch (option) {
    case 0:
        pos.x = pPos->x;
        pos.y = pPos->y;
        pos.z = pPos->z;
        break;
    case 1:
        pos.x = pPos->x;
        pos.y = pPos->z;
        pos.z = -pPos->y;
        break;
    case 2:
        pos.x = -pPos->y;
        pos.y = pPos->x;
        pos.z = pPos->z;
        break;
    }

    if (pos.y > 0.0f) {
        return 3;
    }
    if (pos.y < 0.0f) {
        return 3;
    }

    if (pos.x < -1.0f || pos.x > 1.0f) {
        return 4;
    }
    if (pos.z < -1.0f || pos.z > 1.0f) {
        return 4;
    }

    return 1;
}

int CheckCollision_Plane(const math::VEC3* pPos, u8 option) {
    math::VEC3 pos;

    switch (option) {
    case 0:
        pos.x = pPos->x;
        pos.y = pPos->y;
        pos.z = pPos->z;
        break;
    case 1:
        pos.x = pPos->x;
        pos.y = pPos->z;
        pos.z = -pPos->y;
        break;
    case 2:
        pos.x = -pPos->y;
        pos.y = pPos->x;
        pos.z = pPos->z;
        break;
    }

    if (pos.y > 0.0f) {
        return 2;
    }
    if (pos.y < 0.0f) {
        return 3;
    }

    return 1;
}

static inline int CheckCollision(u8 shape, u8 option, const math::VEC3* pPos) {
    int status;
    switch (shape) {
    case 0:
        status = CheckCollision_Plane(pPos, option);
        break;
    case 1:
        status = CheckCollision_Square(pPos, option);
        break;
    case 2:
        status = CheckCollision_Circle(pPos, option);
        break;
    case 3:
        status = CheckCollision_Cube(pPos);
        break;
    case 4:
        status = CheckCollision_Sphere(pPos, option);
        break;
    case 5:
        status = CheckCollision_Cylinder(pPos);
        break;
    default:
        status = 1;
        break;
    }
    return status;
}

f32 CalcCollision_Plane(const math::MTX34* pMtxPFToLoc,
                        const PostFieldInfo* pInfo, const math::VEC3* pCurPos,
                        const math::VEC3* pPrevPos, u8 prevStatus,
                        math::VEC3* pMove, math::VEC3* pVel,
                        math::VEC3* pHitPosLocal, math::VEC3* pHitPosWorld) {
    f32 hitTime = 2.0f;

    switch (pInfo->mCollisionShapeOption) {
    case 0: {
        if (math::FAbs(pPrevPos->y) < FLT_EPSILON &&
            math::FAbs(pCurPos->y) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->y > 0.0f && pCurPos->y < FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->y *= -1.0f;
                pMove->y *= -1.0f;
                pHitPosLocal->y += FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        if (pPrevPos->y < 0.0f && pCurPos->y > FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->y *= -1.0f;
                pMove->y *= -1.0f;
                pHitPosLocal->y -= FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        return 2.0f;
    }

    case 1: {
        if (math::FAbs(pPrevPos->z) < FLT_EPSILON &&
            math::FAbs(pCurPos->z) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->z > 0.0f && pCurPos->z < FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->z *= -1.0f;
                pMove->z *= -1.0f;
                pHitPosLocal->z += FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        if (pPrevPos->z < 0.0f && pCurPos->z > FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->z *= -1.0f;
                pMove->z *= -1.0f;
                pHitPosLocal->z -= FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        return 2.0f;
    }

    case 2: {
        if (math::FAbs(pPrevPos->x) < FLT_EPSILON &&
            math::FAbs(pCurPos->x) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->x > 0.0f && pCurPos->x < FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->x *= -1.0f;
                pMove->x *= -1.0f;
                pHitPosLocal->x += FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        if (pPrevPos->x < 0.0f && pCurPos->x > FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pInfo->mCollisionOption & 2) {
                pVel->x *= -1.0f;
                pMove->x *= -1.0f;
                pHitPosLocal->x -= FLT_EPSILON;
            }
            math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
            return hitTime;
        }
        return 2.0f;
    }
    }

    return 2.0f;
}

f32 CalcCollision_Square(const math::MTX34* pMtxPFToLoc,
                         const PostFieldInfo* pInfo, const math::VEC3* pCurPos,
                         const math::VEC3* pPrevPos, u8 prevStatus,
                         math::VEC3* pMove, math::VEC3* pVel,
                         math::VEC3* pHitPosLocal, math::VEC3* pHitPosWorld) {
    f32 hitTime = 2.0f;

    switch (pInfo->mCollisionShapeOption) {
    case 0: {
        if (math::FAbs(pPrevPos->y) < FLT_EPSILON &&
            math::FAbs(pCurPos->y) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->y > 0.0f && pCurPos->y < FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->x) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->z) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->y *= -1.0f;
                    pMove->y *= -1.0f;
                    pHitPosLocal->y += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->y < 0.0f && pCurPos->y > FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->x) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->z) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->y *= -1.0f;
                    pMove->y *= -1.0f;
                    pHitPosLocal->y -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }

    case 1: {
        if (math::FAbs(pPrevPos->z) < FLT_EPSILON &&
            math::FAbs(pCurPos->z) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->z > 0.0f && pCurPos->z < FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->x) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->y) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->z *= -1.0f;
                    pMove->z *= -1.0f;
                    pHitPosLocal->z += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->z < 0.0f && pCurPos->z > FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->x) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->y) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->z *= -1.0f;
                    pMove->z *= -1.0f;
                    pHitPosLocal->z -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }

    case 2: {
        if (math::FAbs(pPrevPos->x) < FLT_EPSILON &&
            math::FAbs(pCurPos->x) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->x > 0.0f && pCurPos->x < FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->y) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->z) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->x *= -1.0f;
                    pMove->x *= -1.0f;
                    pHitPosLocal->x += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->x < 0.0f && pCurPos->x > FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (math::FAbs(pHitPosLocal->y) < 1.0f + FLT_EPSILON &&
                math::FAbs(pHitPosLocal->z) < 1.0f + FLT_EPSILON) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->x *= -1.0f;
                    pMove->x *= -1.0f;
                    pHitPosLocal->x -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }
    }

    return 2.0f;
}

f32 CalcCollision_Circle(const math::MTX34* pMtxPFToLoc,
                         const PostFieldInfo* pInfo, const math::VEC3* pCurPos,
                         const math::VEC3* pPrevPos, u8 prevStatus,
                         math::VEC3* pMove, math::VEC3* pVel,
                         math::VEC3* pHitPosLocal, math::VEC3* pHitPosWorld) {
    f32 hitTime = 2.0f;

    switch (pInfo->mCollisionShapeOption) {
    case 0: {
        if (math::FAbs(pPrevPos->y) < FLT_EPSILON &&
            math::FAbs(pCurPos->y) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->y > 0.0f && pCurPos->y < FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->x * pHitPosLocal->x +
                    pHitPosLocal->z * pHitPosLocal->z <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->y *= -1.0f;
                    pMove->y *= -1.0f;
                    pHitPosLocal->y += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->y < 0.0f && pCurPos->y > FLT_EPSILON) {
            hitTime = -pPrevPos->y / pMove->y;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->x * pHitPosLocal->x +
                    pHitPosLocal->z * pHitPosLocal->z <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->y *= -1.0f;
                    pMove->y *= -1.0f;
                    pHitPosLocal->y -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }

    case 1: {
        if (math::FAbs(pPrevPos->z) < FLT_EPSILON &&
            math::FAbs(pCurPos->z) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->z > 0.0f && pCurPos->z < FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->x * pHitPosLocal->x +
                    pHitPosLocal->y * pHitPosLocal->y <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->z *= -1.0f;
                    pMove->z *= -1.0f;
                    pHitPosLocal->z += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->z < 0.0f && pCurPos->z > FLT_EPSILON) {
            hitTime = -pPrevPos->z / pMove->z;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->x * pHitPosLocal->x +
                    pHitPosLocal->y * pHitPosLocal->y <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->z *= -1.0f;
                    pMove->z *= -1.0f;
                    pHitPosLocal->z -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }

    case 2: {
        if (math::FAbs(pPrevPos->x) < FLT_EPSILON &&
            math::FAbs(pCurPos->x) < FLT_EPSILON) {
            return 2.0f;
        }
        if (pPrevPos->x > 0.0f && pCurPos->x < FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->y * pHitPosLocal->y +
                    pHitPosLocal->z * pHitPosLocal->z <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->x *= -1.0f;
                    pMove->x *= -1.0f;
                    pHitPosLocal->x += FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        if (pPrevPos->x < 0.0f && pCurPos->x > FLT_EPSILON) {
            hitTime = -pPrevPos->x / pMove->x;
            math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, hitTime);
            if (pHitPosLocal->y * pHitPosLocal->y +
                    pHitPosLocal->z * pHitPosLocal->z <
                (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                if (pInfo->mCollisionOption & 2) {
                    pVel->x *= -1.0f;
                    pMove->x *= -1.0f;
                    pHitPosLocal->x -= FLT_EPSILON;
                }
                math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
                return hitTime;
            }
            return 2.0f;
        }
        return 2.0f;
    }
    }

    return 2.0f;
}

f32 CalcCollision_Sphere(const math::MTX34* pMtxPFToLoc,
                         const PostFieldInfo* pInfo, const math::VEC3* pCurPos,
                         const math::VEC3* pPrevPos, u8 prevStatus,
                         math::VEC3* pMove, math::VEC3* pVel,
                         math::VEC3* pHitPosLocal, math::VEC3* pHitPosWorld) {
    f32 c = math::VEC3LenSq(pPrevPos);
    f32 a = math::VEC3LenSq(pMove);
    f32 b = math::VEC3Dot(pPrevPos, pMove);

    f32 hitTime = 2.0f;
    f32 t;
    f32 d = 4.0f * b * b - 4.0f * a * (c - 1.0f);
    if (d < 0.0f) {
        return hitTime;
    }

    f32 sqrtD = EfFSqrt(d);
    f32 t1 = (-2.0f * b - sqrtD) / (2.0f * a);
    f32 t2 = (-2.0f * b + sqrtD) / (2.0f * a);

    if (t1 > 0.0f && t1 < 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, t1);
        if (!(pInfo->mCollisionShapeOption == 1 &&
              pHitPosLocal->y < -FLT_EPSILON) &&
            !(pInfo->mCollisionShapeOption == 2 &&
              pHitPosLocal->y > FLT_EPSILON)) {
            hitTime = t1;
        }
    }

    if (t2 > 0.0f && t2 < 1.0f + FLT_EPSILON && t2 < hitTime) {
        math::VEC3 pos;
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t2);
        if (!(pInfo->mCollisionShapeOption == 1 && pos.y < -FLT_EPSILON) &&
            !(pInfo->mCollisionShapeOption == 2 && pos.y > FLT_EPSILON)) {
            hitTime = t2;
            *pHitPosLocal = pos;
        }
    }

    if (pInfo->mCollisionShapeOption == 1 ||
        pInfo->mCollisionShapeOption == 2) {
        if (!(math::FAbs(pPrevPos->y) < FLT_EPSILON &&
              math::FAbs(pCurPos->y) < FLT_EPSILON)) {
            if (pPrevPos->y > 0.0f && pCurPos->y < FLT_EPSILON) {
                t = -pPrevPos->y / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y += FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            } else if (pPrevPos->y < 0.0f && pCurPos->y > FLT_EPSILON) {
                t = -pPrevPos->y / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y -= FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            }
        }
    }

    if (hitTime < 2.0f) {
        if (pInfo->mCollisionOption & 2) {
            f32 r = EfFSqrt(1.0f - pHitPosLocal->z * pHitPosLocal->z);
            f32 s, cosVal;
            if (r > FLT_EPSILON) {
                s = pHitPosLocal->y / r;
                cosVal = -pHitPosLocal->x / r;
            } else {
                s = 1.0f;
                cosVal = 0.0f;
            }

            math::MTX34 mtx;
            mtx._00 = s;
            mtx._01 = pHitPosLocal->x;
            mtx._02 = pHitPosLocal->z * cosVal;
            mtx._03 = 0.0f;
            mtx._10 = cosVal;
            mtx._11 = pHitPosLocal->y;
            mtx._12 = -s * pHitPosLocal->z;
            mtx._13 = 0.0f;
            mtx._20 = 0.0f;
            mtx._21 = pHitPosLocal->z;
            mtx._22 = r;
            mtx._23 = 0.0f;

            math::MTX34Inv(&mtx, &mtx);

            math::VEC3 localVec;
            math::VEC3 proj;

            math::VEC3Transform(&localVec, &mtx, pMove);
            math::VEC3Scale(&proj, pHitPosLocal, localVec.y);
            *pMove -= proj;
            *pMove -= proj;

            math::VEC3Transform(&localVec, &mtx, pVel);
            math::VEC3Scale(&proj, pHitPosLocal, localVec.y);
            *pVel -= proj;
            *pVel -= proj;

            if (c > 1.0f) {
                math::VEC3Scale(pHitPosLocal, pHitPosLocal, 1.00001f);
            } else {
                math::VEC3Scale(pHitPosLocal, pHitPosLocal, 0.99999f);
            }
        }

        math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
    }

    return hitTime;
}

f32 CalcCollision_Cylinder(const math::MTX34* pMtxPFToLoc,
                           const PostFieldInfo* pInfo,
                           const math::VEC3* pCurPos,
                           const math::VEC3* pPrevPos, u8 prevStatus,
                           math::VEC3* pMove, math::VEC3* pVel,
                           math::VEC3* pHitPosLocal,
                           math::VEC3* pHitPosWorld) {
    f32 hitTime = 2.0f;
    f32 t;
    f32 c = pPrevPos->x * pPrevPos->x + pPrevPos->z * pPrevPos->z;
    f32 a = pMove->x * pMove->x + pMove->z * pMove->z;
    f32 b = pPrevPos->x * pMove->x + pPrevPos->z * pMove->z;

    f32 d = 4.0f * b * b - 4.0f * a * (c - 1.0f);
    if (d < 0.0f) {
        return hitTime;
    }

    f32 sqrtD = EfFSqrt(d);
    f32 t1 = (-2.0f * b - sqrtD) / (2.0f * a);
    f32 t2 = (-2.0f * b + sqrtD) / (2.0f * a);

    if (t1 > 0.0f && t1 < 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(pHitPosLocal, pPrevPos, pCurPos, t1);
        if (math::FAbs(pHitPosLocal->y) < 1.0f + FLT_EPSILON) {
            hitTime = t1;
        }
    }

    if (t2 > 0.0f && t2 < 1.0f + FLT_EPSILON && t2 < hitTime) {
        math::VEC3 pos;
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t2);
        if (math::FAbs(pos.y) < 1.0f + FLT_EPSILON) {
            hitTime = t2;
            *pHitPosLocal = pos;
        }
    }

    {
        f32 capY = 1.0f;
        if (!(math::FAbs(pPrevPos->y - capY) < FLT_EPSILON &&
              math::FAbs(pCurPos->y - capY) < FLT_EPSILON)) {
            if (pPrevPos->y > capY && pCurPos->y < capY + FLT_EPSILON) {
                t = (capY - pPrevPos->y) / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y += FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            } else if (pPrevPos->y < capY && pCurPos->y > capY + FLT_EPSILON) {
                t = (capY - pPrevPos->y) / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y -= FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            }
        }
    }

    {
        f32 capY = -1.0f;
        if (!(math::FAbs(pPrevPos->y - capY) < FLT_EPSILON &&
              math::FAbs(pCurPos->y - capY) < FLT_EPSILON)) {
            if (pPrevPos->y > capY && pCurPos->y < capY + FLT_EPSILON) {
                t = (capY - pPrevPos->y) / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y += FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            } else if (pPrevPos->y < capY && pCurPos->y > capY + FLT_EPSILON) {
                t = (capY - pPrevPos->y) / pMove->y;
                math::VEC3 pos;
                math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
                if (t < hitTime &&
                    pos.x * pos.x + pos.z * pos.z <
                        (1.0f + FLT_EPSILON) * (1.0f + FLT_EPSILON)) {
                    *pHitPosLocal = pos;
                    if (pInfo->mCollisionOption & 2) {
                        pVel->y *= -1.0f;
                        pMove->y *= -1.0f;
                        pHitPosLocal->y -= FLT_EPSILON;
                    }
                    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc,
                                        pHitPosLocal);
                    return t;
                }
            }
        }
    }

    if (hitTime < 2.0f) {
        if (pInfo->mCollisionOption & 2) {
            EfFSqrt(pMove->x * pMove->x + pMove->z * pMove->z);
            f32 dot =
                pMove->x * pHitPosLocal->x + pMove->z * pHitPosLocal->z;
            math::VEC3 n(pHitPosLocal->x, 0.0f, pHitPosLocal->z);
            math::VEC3Normalize(&n, &n);
            math::VEC3Scale(&n, &n, dot);
            *pMove -= n;
            *pMove -= n;

            EfFSqrt(pVel->x * pVel->x + pVel->z * pVel->z);
            dot = pVel->x * pHitPosLocal->x + pVel->z * pHitPosLocal->z;
            n.x = pHitPosLocal->x;
            n.y = 0.0f;
            n.z = pHitPosLocal->z;
            math::VEC3Normalize(&n, &n);
            math::VEC3Scale(&n, &n, dot);
            *pVel -= n;
            *pVel -= n;

            if (c > 1.0f) {
                math::VEC3Scale(pHitPosLocal, pHitPosLocal, 1.00001f);
            } else {
                math::VEC3Scale(pHitPosLocal, pHitPosLocal, 0.99999f);
            }
        }

        math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);
    }

    return hitTime;
}

f32 CalcCollision_Cube(const math::MTX34* pMtxPFToLoc,
                       const PostFieldInfo* pInfo, const math::VEC3* pCurPos,
                       const math::VEC3* pPrevPos, u8 prevStatus,
                       math::VEC3* pMove, math::VEC3* pVel,
                       math::VEC3* pHitPosLocal, math::VEC3* pHitPosWorld) {
    f32 minT = 2.0f;
    f32 tPosX = 2.0f;
    f32 tNegX = 2.0f;
    f32 tPosY = 2.0f;
    f32 tNegY = 2.0f;
    f32 tPosZ = 2.0f;
    f32 tNegZ = 2.0f;

    f32 t;
    math::VEC3 pos;

    t = (1.0f - pPrevPos->x) / pMove->x;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.y) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.z) <= 1.0f + FLT_EPSILON) {
            tPosX = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    t = (-1.0f - pPrevPos->x) / pMove->x;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.y) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.z) <= 1.0f + FLT_EPSILON) {
            tNegX = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    t = (1.0f - pPrevPos->y) / pMove->y;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.x) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.z) <= 1.0f + FLT_EPSILON) {
            tPosY = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    t = (-1.0f - pPrevPos->y) / pMove->y;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.x) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.z) <= 1.0f + FLT_EPSILON) {
            tNegY = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    t = (1.0f - pPrevPos->z) / pMove->z;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.x) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.y) <= 1.0f + FLT_EPSILON) {
            tPosZ = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    t = (-1.0f - pPrevPos->z) / pMove->z;
    if (t > 0.0f && t <= 1.0f + FLT_EPSILON) {
        math::VEC3Lerp(&pos, pPrevPos, pCurPos, t);
        if (math::FAbs(pos.x) <= 1.0f + FLT_EPSILON &&
            math::FAbs(pos.y) <= 1.0f + FLT_EPSILON) {
            tNegZ = t;
            if (t < minT) {
                minT = t;
            }
        }
    }

    if (minT == 2.0f) {
        return 2.0f;
    }

    pHitPosLocal->x = pPrevPos->x + minT * (pCurPos->x - pPrevPos->x);
    pHitPosLocal->y = pPrevPos->y + minT * (pCurPos->y - pPrevPos->y);
    pHitPosLocal->z = pPrevPos->z + minT * (pCurPos->z - pPrevPos->z);

    if ((pInfo->mCollisionOption & 4) &&
        (prevStatus == 1 || prevStatus == 2)) {
        if (math::FAbs(tPosX - minT) <= FLT_EPSILON) {
            pHitPosLocal->x = -1.0f;
        }
        if (math::FAbs(tNegX - minT) <= FLT_EPSILON) {
            pHitPosLocal->x = 1.0f;
        }
        if (math::FAbs(tPosY - minT) <= FLT_EPSILON) {
            pHitPosLocal->y = -1.0f;
        }
        if (math::FAbs(tNegY - minT) <= FLT_EPSILON) {
            pHitPosLocal->y = 1.0f;
        }
        if (math::FAbs(tPosZ - minT) <= FLT_EPSILON) {
            pHitPosLocal->z = -1.0f;
        }
        if (math::FAbs(tNegZ - minT) <= FLT_EPSILON) {
            pHitPosLocal->z = 1.0f;
        }
    }

    math::VEC3Transform(pHitPosWorld, pMtxPFToLoc, pHitPosLocal);

    if (pInfo->mCollisionOption & 2) {
        if (math::FAbs(tPosX - minT) <= FLT_EPSILON ||
            math::FAbs(tNegX - minT) <= FLT_EPSILON) {
            pVel->x *= -1.0f;
            pMove->x *= -1.0f;
        }
        if (math::FAbs(tPosY - minT) <= FLT_EPSILON ||
            math::FAbs(tNegY - minT) <= FLT_EPSILON) {
            pVel->y *= -1.0f;
            pMove->y *= -1.0f;
        }
        if (math::FAbs(tPosZ - minT) <= FLT_EPSILON ||
            math::FAbs(tNegZ - minT) <= FLT_EPSILON) {
            pVel->z *= -1.0f;
            pMove->z *= -1.0f;
        }

        if (math::FAbs(tPosX - minT) <= FLT_EPSILON) {
            pHitPosLocal->x = 1.0f;
        }
        if (math::FAbs(tNegX - minT) <= FLT_EPSILON) {
            pHitPosLocal->x = -1.0f;
        }
        if (math::FAbs(tPosY - minT) <= FLT_EPSILON) {
            pHitPosLocal->y = 1.0f;
        }
        if (math::FAbs(tNegY - minT) <= FLT_EPSILON) {
            pHitPosLocal->y = -1.0f;
        }
        if (math::FAbs(tPosZ - minT) <= FLT_EPSILON) {
            pHitPosLocal->z = 1.0f;
        }
        if (math::FAbs(tNegZ - minT) <= FLT_EPSILON) {
            pHitPosLocal->z = -1.0f;
        }
    }

    return minT;
}

bool CalcPostFieldSub(const math::MTX34* pMtxPFToLoc,
                      const math::MTX34* pMtxPFToLocNoTrans,
                      const PostFieldInfo* pInfo, EmitterResource* pChildRes,
                      Particle* pParticle, u8 prevStatus,
                      const math::VEC3* pPrevPos, const math::VEC3* pCurPos,
                      math::VEC3* pVel, bool* pKill, math::VEC3* pOutHitLocal,
                      math::VEC3* pOutHitWorld, math::VEC3* pOutPos,
                      math::VEC3* pOutVel) {
    CheckCollision(pInfo->mCollisionShape, pInfo->mCollisionShapeOption,
                   pCurPos);

    math::VEC3 move;
    math::VEC3Sub(&move, pCurPos, pPrevPos);

    f32 t = 2.0f;
    switch (pInfo->mCollisionShape) {
    case 0:
        t = CalcCollision_Plane(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                                prevStatus, &move, pVel, pOutHitLocal,
                                pOutHitWorld);
        break;
    case 1:
        t = CalcCollision_Square(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                                 prevStatus, &move, pVel, pOutHitLocal,
                                 pOutHitWorld);
        break;
    case 2:
        t = CalcCollision_Circle(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                                 prevStatus, &move, pVel, pOutHitLocal,
                                 pOutHitWorld);
        break;
    case 3:
        t = CalcCollision_Cube(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                               prevStatus, &move, pVel, pOutHitLocal,
                               pOutHitWorld);
        break;
    case 4:
        t = CalcCollision_Sphere(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                                 prevStatus, &move, pVel, pOutHitLocal,
                                 pOutHitWorld);
        break;
    case 5:
        t = CalcCollision_Cylinder(pMtxPFToLoc, pInfo, pCurPos, pPrevPos,
                                   prevStatus, &move, pVel, pOutHitLocal,
                                   pOutHitWorld);
        break;
    }

    if (t > 1.5f) {
        return false;
    }

    if ((pInfo->mCollisionOption & 2) || (pInfo->mCollisionOption & 8) ||
        ((pInfo->mCollisionOption & 4) &&
         (prevStatus == 1 || prevStatus == 2))) {
        math::VEC3Transform(pOutVel, pMtxPFToLocNoTrans, pVel);
        pOutVel->x *= pInfo->mSpeedFactor.x;
        pOutVel->y *= pInfo->mSpeedFactor.y;
        pOutVel->z *= pInfo->mSpeedFactor.z;

        math::VEC3 remMove;
        math::VEC3Scale(&remMove, &move, 1.0f - t);
        math::VEC3Transform(&remMove, pMtxPFToLocNoTrans, &remMove);
        remMove.x *= pInfo->mSpeedFactor.x;
        remMove.y *= pInfo->mSpeedFactor.y;
        remMove.z *= pInfo->mSpeedFactor.z;

        math::VEC3Add(pOutPos, pOutHitWorld, &remMove);
    }

    if (pInfo->mCollisionOption & 0x40) {
        *pKill = true;
        pOutPos->x = pOutHitWorld->x;
        pOutPos->y = pOutHitWorld->y;
        pOutPos->z = pOutHitWorld->z;
    }

    if ((pInfo->mCollisionOption & 0x10) && pChildRes != NULL) {
        pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
            ->mCreationQueue.AddParticleCreation(
                &pInfo->mInheritSetting, pParticle, pChildRes,
                pParticle->mCalcRemain, pOutHitWorld, NULL);
    }

    if ((pInfo->mCollisionOption & 0x20) && pChildRes != NULL) {
        pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
            ->mCreationQueue.AddEmitterCreation(
                &pInfo->mInheritSetting, pParticle, pChildRes,
                pParticle->mCalcRemain, pOutHitWorld, NULL);
    }

    return true;
}

bool CalcPostField(Particle* pParticle, const PostFieldAnimParam* pAnimParam,
                   const PostFieldInfo* pInfo, EmitterResource* pChildRes,
                   const math::MTX34* pMtxEmToGlb,
                   const math::MTX34* pMtxBaseToLoc, const math::VEC3* pPrevPos,
                   math::VEC3 addPos, math::VEC3* pVel, bool* pKill) {
    math::MTX34 mtxPFToLoc;
    math::MTX34 rotMtx;
    math::MTX34 mtxPFToLocNoTrans;
    math::MTX34 mtxLocToPF;
    math::MTX34 mtxLocToPFNoTrans;

    math::MTX34Identity(&mtxPFToLoc);
    ef_MTX34ScaleNonZero_800373C0(&mtxPFToLoc, &pAnimParam->mScale, &mtxPFToLoc);
    ef_PSMTX34RotXYZRad(&rotMtx, pAnimParam->mRotate.x, pAnimParam->mRotate.y,
                pAnimParam->mRotate.z);
    math::MTX34Mult(&mtxPFToLoc, &rotMtx, &mtxPFToLoc);
    math::MTX34Trans(&mtxPFToLoc, &pAnimParam->mTranslate, &mtxPFToLoc);

    if (pInfo->mCollisionOption & 1) {
        math::VEC3 emTrans(pMtxEmToGlb->_03, pMtxEmToGlb->_13,
                           pMtxEmToGlb->_23);
        math::MTX34Trans(&mtxPFToLoc, &emTrans, &mtxPFToLoc);
    }

    math::MTX34Mult(&mtxPFToLoc, pMtxBaseToLoc, &mtxPFToLoc);

    mtxPFToLocNoTrans = mtxPFToLoc;
    mtxPFToLocNoTrans._03 = 0.0f;
    mtxPFToLocNoTrans._13 = 0.0f;
    mtxPFToLocNoTrans._23 = 0.0f;

    math::MTX34Inv(&mtxLocToPF, &mtxPFToLoc);

    mtxLocToPFNoTrans = mtxLocToPF;
    mtxLocToPFNoTrans._03 = 0.0f;
    mtxLocToPFNoTrans._13 = 0.0f;
    mtxLocToPFNoTrans._23 = 0.0f;

    math::VEC3 prevLocal;
    math::VEC3Transform(&prevLocal, &mtxLocToPF, pPrevPos);

    u8 curStatus = CheckCollision(pInfo->mCollisionShape,
                                  pInfo->mCollisionShapeOption, &prevLocal);

    u8 prevStatus = pParticle->mParameter.mCollisionStatus;
    pParticle->mParameter.mCollisionStatus = curStatus;

    f32 velLenSq = math::VEC3LenSq(pVel);
    switch (pInfo->mControlSpeedType) {
    case 1:
        if (velLenSq > pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
            ef_Normalize(pVel, pVel);
            *pVel *= pInfo->mReferenceSpeed;
        }
        break;
    case 2:
        if (velLenSq > pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
            *pKill = true;
        }
        break;
    }

    if (*pKill) {
        return true;
    }

    if (pParticle->mTick < pInfo->mStartFrame) {
        return true;
    }

    if (pInfo->mCollisionOption == 0) {
        return true;
    }

    if (pInfo->mCollisionType == 1 || pInfo->mCollisionType == 2) {
        if (pInfo->mCollisionType == 1 && curStatus != 2) {
            return true;
        }
        if (pInfo->mCollisionType == 2 && curStatus != 3) {
            return true;
        }

        if (pInfo->mCollisionOption & 8) {
            addPos.x *= pInfo->mSpeedFactor.x;
            addPos.y *= pInfo->mSpeedFactor.y;
            addPos.z *= pInfo->mSpeedFactor.z;
            pVel->x *= pInfo->mSpeedFactor.x;
            pVel->y *= pInfo->mSpeedFactor.y;
            pVel->z *= pInfo->mSpeedFactor.z;

            switch (pInfo->mControlSpeedType) {
            case 1:
                if (math::VEC3LenSq(pVel) >
                    pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
                    ef_Normalize(pVel, pVel);
                    *pVel *= pInfo->mReferenceSpeed;
                }
                break;
            case 2:
                if (math::VEC3LenSq(pVel) >
                    pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
                    *pKill = true;
                }
                break;
            }
        }

        if (pInfo->mCollisionOption & 0x40) {
            *pKill = true;
        }

        if ((pInfo->mCollisionOption & 0x10) && pChildRes != NULL) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(
                    &pInfo->mInheritSetting, pParticle, pChildRes,
                    pParticle->mCalcRemain, NULL, NULL);
        }

        if ((pInfo->mCollisionOption & 0x20) && pChildRes != NULL) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(
                    &pInfo->mInheritSetting, pParticle, pChildRes,
                    pParticle->mCalcRemain, NULL, NULL);
        }

        return true;
    }

    math::VEC3 curLocal;
    curLocal.x =
        pPrevPos->x + pParticle->mParameter.mMomentum * (addPos.x + pVel->x);
    curLocal.y =
        pPrevPos->y + pParticle->mParameter.mMomentum * (addPos.y + pVel->y);
    curLocal.z =
        pPrevPos->z + pParticle->mParameter.mMomentum * (addPos.z + pVel->z);
    math::VEC3Transform(&curLocal, &mtxLocToPF, &curLocal);

    math::VEC3 velLocal;
    math::VEC3Transform(&velLocal, &mtxLocToPFNoTrans, pVel);

    math::VEC3 outHitLocal;
    math::VEC3 outHitWorld;
    math::VEC3 outPos;
    math::VEC3 outVel;

    for (int i = 0; i < 5; i++) {
        bool hit;
        if (math::VEC3DistSq(&prevLocal, &curLocal) <
            FLT_EPSILON * FLT_EPSILON) {
            hit = false;
        } else {
            math::VEC3 tmpVel = velLocal;
            hit = CalcPostFieldSub(&mtxPFToLoc, &mtxPFToLocNoTrans, pInfo,
                                   pChildRes, pParticle, curStatus, &prevLocal,
                                   &curLocal, &tmpVel, pKill, &outHitLocal,
                                   &outHitWorld, &outPos, &outVel);
        }

        if (hit) {
            pParticle->mParameter.mPosition.x = outPos.x;
            pParticle->mParameter.mPosition.y = outPos.y;
            pParticle->mParameter.mPosition.z = outPos.z;
            pParticle->mParameter.mVelocity.x = outVel.x;
            pParticle->mParameter.mVelocity.y = outVel.y;
            pParticle->mParameter.mVelocity.z = outVel.z;
            pParticle->mParameter.mCollisionStatus |= 0x80;

            if (*pKill) {
                return false;
            }

            prevLocal.x = outHitLocal.x;
            prevLocal.y = outHitLocal.y;
            prevLocal.z = outHitLocal.z;
            curStatus = 1;
            math::VEC3Transform(&curLocal, &mtxLocToPF, &outPos);
            math::VEC3Transform(&velLocal, &mtxLocToPFNoTrans, &outVel);
        } else {
            if (i == 0) {
                if (pParticle->mTick > pInfo->mStartFrame &&
                    ((prevStatus == 2 && (curStatus == 3 || curStatus == 1)) ||
                     (prevStatus == 3 &&
                      (curStatus == 1 || curStatus == 2)))) {
                    if (pInfo->mCollisionOption & 0x40) {
                        *pKill = true;
                    }
                    if ((pInfo->mCollisionOption & 0x10) && pChildRes != NULL) {
                        pParticle->mParticleManager->mManagerEM->mManagerEF
                            ->mManagerES->mCreationQueue.AddParticleCreation(
                                &pInfo->mInheritSetting, pParticle, pChildRes,
                                pParticle->mCalcRemain, NULL, NULL);
                    }
                    if ((pInfo->mCollisionOption & 0x20) && pChildRes != NULL) {
                        pParticle->mParticleManager->mManagerEM->mManagerEF
                            ->mManagerES->mCreationQueue.AddEmitterCreation(
                                &pInfo->mInheritSetting, pParticle, pChildRes,
                                pParticle->mCalcRemain, NULL, NULL);
                    }
                }
                return true;
            } else {
                switch (pInfo->mControlSpeedType) {
                case 1:
                    if (math::VEC3LenSq(&pParticle->mParameter.mVelocity) >
                        pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
                        ef_Normalize(&pParticle->mParameter.mVelocity,
                                    &pParticle->mParameter.mVelocity);
                        math::VEC3Scale(&pParticle->mParameter.mVelocity,
                                        &pParticle->mParameter.mVelocity,
                                        pInfo->mReferenceSpeed);
                    }
                    break;
                case 2:
                    if (math::VEC3LenSq(&pParticle->mParameter.mVelocity) >
                        pInfo->mReferenceSpeed * pInfo->mReferenceSpeed) {
                        *pKill = true;
                    }
                    break;
                }
                return false;
            }
        }
    }

    *pKill = true;
    return false;
}

} // namespace ef
} // namespace nw4r
