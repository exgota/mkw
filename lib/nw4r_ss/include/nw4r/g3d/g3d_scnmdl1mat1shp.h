#ifndef NW4R_G3D_SCN_MDL_1MAT_1SHP_H
#define NW4R_G3D_SCN_MDL_1MAT_1SHP_H
#include <nw4r/types_nw4r.h>

#include "nw4r/g3d/g3d_draw1mat1shp.h"
#include "nw4r/g3d/g3d_scnobj.h"
#include "nw4r/g3d/g3d_state.h"
#include "nw4r/g3d/res/g3d_resmat.h"
#include "nw4r/g3d/res/g3d_resshp.h"

namespace nw4r {
namespace g3d {

class ScnMdl1Mat1Shp : public ScnLeaf {
public:
    static ScnMdl1Mat1Shp *Construct(MEMAllocator *pAllocator, u32 *pSize, ResMat mat, ResShp shp, bool opa);

    ScnMdl1Mat1Shp(MEMAllocator *pAllocator, ResMat mat, ResShp shp, bool opa)
        : ScnLeaf(pAllocator), mResMat(mat), mResShp(shp) {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, !opa);
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, opa);
    }

    virtual void G3dProc(u32 task, u32 param, void *pInfo); // at 0xC
    virtual ~ScnMdl1Mat1Shp() {}                            // at 0x10

    ResMat GetResMat() {
        return mResMat;
    }
    ResShp GetResShp() {
        return mResShp;
    }

private:
    void Draw(const ResMdlDrawMode *pForceMode) {
        u32 drawMode = pForceMode != NULL ? *pForceMode : 0;
        ResMat mat = mResMat;
        ResShp shp = mResShp;

        u32 ctrl = DRAW1MAT1SHP_CTRL_NOPPCSYNC;
        if (drawMode & RESMDL_DRAWMODE_IGNORE_MATERIAL) {
            mat = ResMat(NULL);
        }
        if (drawMode & RESMDL_DRAWMODE_FORCE_LIGHTOFF) {
            ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
        }

        const math::MTX34 &rViewMtx = mMtxArray[MTX_VIEW];
        math::MTX33 nrmMtx;
        math::MTX34ToMTX33(&nrmMtx, &rViewMtx);

        G3DState::SetViewPosNrmMtxArray(&rViewMtx, &nrmMtx, NULL);
        Draw1Mat1ShpDirectly(mat, shp, &rViewMtx, &rViewMtx, ctrl, NULL, NULL);
    }

private:
    ResMat mResMat; // at 0xE8
    ResShp mResShp; // at 0xEC

    NW4R_G3D_RTTI_DECL_DERIVED(ScnMdl1Mat1Shp, ScnLeaf);
};

} // namespace g3d
} // namespace nw4r

#endif
