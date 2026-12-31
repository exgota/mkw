#include "nw4r/g3d.h" // IWYU pragma: export

namespace nw4r {
namespace g3d {

NW4R_G3D_RTTI_DEF(ScnMdl1Mat1Shp);

ScnMdl1Mat1Shp *ScnMdl1Mat1Shp::Construct(MEMAllocator *pAllocator, u32 *pSize, ResMat mat, ResShp shp, bool opa) {
    if (!shp.IsValid()) {
        return NULL;
    }

    ScnMdl1Mat1Shp *pScnMdl = NULL;

    u32 size = align4(sizeof(ScnMdl1Mat1Shp));
    if (pSize != NULL) {
        *pSize = size;
    }

    if (pAllocator != NULL) {
        void *pBuffer = Alloc(pAllocator, size);
        if (pBuffer == NULL) {
            return NULL;
        }

        pScnMdl = new (pBuffer) ScnMdl1Mat1Shp(pAllocator, mat, shp, opa);
    }

    return pScnMdl;
}

void ScnMdl1Mat1Shp::G3dProc(u32 task, u32 param, void *pInfo) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
        case G3DPROC_GATHER_SCNOBJ: {
            static_cast<IScnObjGather *>(pInfo)->Add(
                this, !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA), !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU)
            );
            break;
        }

        case G3DPROC_DRAW_OPA: {
            CheckCallback_DRAW_OPA(CALLBACK_TIMING_A, param, pInfo);
            Draw(static_cast<ResMdlDrawMode *>(pInfo));
            CheckCallback_DRAW_OPA(CALLBACK_TIMING_C, param, pInfo);
            break;
        }

        case G3DPROC_DRAW_XLU: {
            CheckCallback_DRAW_XLU(CALLBACK_TIMING_A, param, pInfo);
            Draw(static_cast<ResMdlDrawMode *>(pInfo));
            CheckCallback_DRAW_XLU(CALLBACK_TIMING_C, param, pInfo);
            break;
        }

        default: {
            DefG3dProcScnLeaf(task, param, pInfo);
            break;
        }
    }
}

} // namespace g3d
} // namespace nw4r
