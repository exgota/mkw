#ifndef NW4R_EF_DRAW_INFO_H
#define NW4R_EF_DRAW_INFO_H
#include <nw4r/types_nw4r.h>

#include <nw4r/math.h>

#include <revolution/GX.h>
#include <revolution/MTX.h>

extern "C" bool ef_Normalize(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pIn);

namespace nw4r {
namespace ef {

// The constructor keeps DrawInfo's copy constructor memberwise for the colors.
struct DrawInfoColor {
    u8 r, g, b, a;

    DrawInfoColor() {}

    operator const GXColor&() const {
        return *reinterpret_cast<const GXColor*>(this);
    }
};

class DrawInfo {
private:
    math::MTX34 mViewMtx;  // at 0x00
    math::MTX34 mProjMtx;  // at 0x30
    bool mLightEnable;     // at 0x60
    GXLightID mLightMask;  // at 0x64
    u32 mLightMask2;       // at 0x68
    bool mIsSpotLight;     // at 0x6C
    GXFogType mFogType;    // at 0x70
    f32 mFogStartz;        // at 0x74
    f32 mFogEndz;          // at 0x78
    f32 mFogNearz;         // at 0x7C
    f32 mFogFarz;          // at 0x80
    DrawInfoColor mFogColor;     // at 0x84
    f32 mZOffset;          // at 0x88
    math::VEC3 mZOffsetPos; // at 0x8C
    DrawInfoColor mMatColor;     // at 0x98
    DrawInfoColor mAmbientColor; // at 0x9C

public:
    DrawInfo() {
        PSMTXIdentity(mViewMtx);
        PSMTXIdentity(mProjMtx);

        mLightEnable = false;
        mLightMask = GX_LIGHT_NULL;
        mLightMask2 = 0;
        mIsSpotLight = true;

        mFogType = GX_FOG_NONE;
        mFogStartz = 0.0f;
        mFogEndz = 1.0f;
        mFogNearz = 0.0f;
        mFogFarz = 1.0f;

        mZOffset = 0.0f;
        mZOffsetPos.x = 0.0f;
        mZOffsetPos.y = 0.0f;
        mZOffsetPos.z = 0.0f;

        mMatColor.r = mMatColor.g = mMatColor.b = 0xFF;
        mMatColor.a = 0xFF;
        mAmbientColor.r = mAmbientColor.g = mAmbientColor.b = 0;
        mAmbientColor.a = 0xFF;
    }

    const math::MTX34* GetViewMtx() const {
        return &mViewMtx;
    }
    math::MTX34* GetViewMtx(math::MTX34* pViewMtx) const {
        *pViewMtx = mViewMtx;
        if (mZOffset != 0.0f) {
            f32 proj[GX_PROJECTION_SZ];
            GXGetProjectionv(proj);
            switch (static_cast<GXProjectionType>(static_cast<int>(proj[0]))) {
            case GX_PERSPECTIVE: {
                math::VEC3 vec;
                math::VEC3Transform(&vec, &mViewMtx, &mZOffsetPos);
                if (::ef_Normalize(&vec, &vec)) {
                    if (vec.z >= 0.0f) {
                        pViewMtx->_03 += vec.x * mZOffset;
                        pViewMtx->_13 += vec.y * mZOffset;
                        pViewMtx->_23 += vec.z * mZOffset;
                    } else {
                        pViewMtx->_03 -= vec.x * mZOffset;
                        pViewMtx->_13 -= vec.y * mZOffset;
                        pViewMtx->_23 -= vec.z * mZOffset;
                    }
                } else {
                    pViewMtx->_23 += mZOffset;
                }
                break;
            }
            case GX_ORTHOGRAPHIC: {
                pViewMtx->_23 += mZOffset;
                break;
            }
            default:
                break;
            }
        }
        return pViewMtx;
    }
    void SetViewMtx(const math::MTX34& rMtx) {
        mViewMtx = rMtx;
    }

    const math::MTX34* GetProjMtx() const {
        return &mProjMtx;
    }
    void SetProjMtx(const math::MTX34& rMtx) {
        mProjMtx = rMtx;
    }

    bool IsLightEnable() const {
        return mLightEnable;
    }

    GXLightID GetLightMask() const {
        return mLightMask;
    }

    GXLightID GetLightMask2() const {
        return static_cast<GXLightID>(mLightMask2);
    }

    bool IsSpotLight() const {
        return mIsSpotLight;
    }

    const GXColor& GetMatColor() const {
        return mMatColor;
    }

    const GXColor& GetAmbientColor() const {
        return mAmbientColor;
    }

    void GetFog(GXFogType* pType, f32* pStartZ, f32* pEndZ, f32* pNearZ,
                f32* pFarZ, GXColor* pColor) const {

        *pType = mFogType;
        *pStartZ = mFogStartz;
        *pEndZ = mFogEndz;
        *pNearZ = mFogNearz;
        *pFarZ = mFogFarz;
        *pColor = mFogColor;
    }

    void SetZOffset(f32 zOffset, const math::VEC3& rPos) {
        mZOffset = zOffset;
        mZOffsetPos = rPos;
    }
};

} // namespace ef
} // namespace nw4r

#endif
