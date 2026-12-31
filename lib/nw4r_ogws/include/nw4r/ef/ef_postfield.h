#ifndef NW4R_EF_POSTFIELD_H
#define NW4R_EF_POSTFIELD_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/ef_emitter.h>

#include <nw4r/math.h>

namespace nw4r {
namespace ef {

// Forward declarations
struct EmitterResource;
class Particle;

struct PostFieldAnimParam {
    math::VEC3 mScale;     // at 0x0
    math::VEC3 mRotate;    // at 0xC
    math::VEC3 mTranslate; // at 0x18
};

struct PostFieldInfo {
    enum WrapOption {
        WRAP_OPTION_ENABLE = (1 << 0),
        WRAP_OPTION_CENTER_EMITTER = (1 << 1),
        WRAP_OPTION_CAMERA = (1 << 3),
    };

    math::VEC3 mScale;                     // at 0x0
    math::VEC3 mRotate;                    // at 0xC
    math::VEC3 mTranslate;                 // at 0x18
    f32 mReferenceSpeed;                   // at 0x24
    u8 mControlSpeedType;                  // at 0x28
    u8 mCollisionShape;                    // at 0x29
    u8 mCollisionShapeOption;              // at 0x2A
    u8 mCollisionType;                     // at 0x2B
    u16 mCollisionOption;                  // at 0x2C
    u16 mStartFrame;                       // at 0x2E
    math::VEC3 mSpeedFactor;               // at 0x30
    EmitterInheritSetting mInheritSetting; // at 0x3C
    u16 mChildResourceIdx;                 // at 0x46
    u8 mWrapOption;                        // at 0x48
    u8 mAlphaStatusMax;                    // at 0x49
    u8 mSizeStatusMax;                     // at 0x4A
    s8 mSizeStatusMin;                     // at 0x4B
    math::VEC3 mWrapScale;                 // at 0x4C
    math::VEC3 mWrapRotate;                // at 0x58
    math::VEC3 mWrapTranslate;             // at 0x64
};

bool CalcPostField(Particle* pParticle, const PostFieldAnimParam* pAnimParam,
                   const PostFieldInfo* pInfo, EmitterResource* pChildRes,
                   const math::MTX34* pMtxEmToGlb,
                   const math::MTX34* pMtxBaseToLoc, const math::VEC3* pPrevPos,
                   math::VEC3 addPos, math::VEC3* pVel, bool* pKill);

} // namespace ef
} // namespace nw4r

#endif
