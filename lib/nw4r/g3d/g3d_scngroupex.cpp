#include "nw4r/g3d.h" // IWYU pragma: export
#include "nw4r/g3d/g3d_scngroupex.h"

#include <new>

namespace nw4r {
namespace g3d {

NW4R_G3D_RTTI_DEF(ScnGroupEx);

namespace {

/**
 * Collects the children of a ScnGroupEx. Children which the group can draw go to
 * its own collection, all others go to the collection of the parent.
 */
class ScnObjGatherSelector : public IScnObjGather {
public:
    ScnObjGatherSelector(IScnObjGather *pParent, ScnObjGatherEx *pGroup) : mpParent(pParent), mpGroup(pGroup) {}

    virtual ~ScnObjGatherSelector() {} // at 0x8

    virtual CullingStatus Add(ScnObj *pObj, bool opa, bool xlu); // at 0xC
    virtual void Clear() {}                                      // at 0x10
    virtual void ZSort() {}                                      // at 0x14

    virtual void Sort() {}                                               // at 0x18
    virtual void Sort(LessThanFunc /* pOpaFunc */, LessThanFunc /* pXluFunc */) {} // at 0x1C

    virtual void DrawOpa(ResMdlDrawMode * /* pForceMode */) {} // at 0x20
    virtual void DrawXlu(ResMdlDrawMode * /* pForceMode */) {} // at 0x24

    virtual CheckStatus CheckScnObj(ScnObj *pObj); // at 0x28

private:
    IScnObjGather *mpParent; // at 0x4
    ScnObjGatherEx *mpGroup; // at 0x8
};

} // namespace

/**
 * Draws all gathered models that share one ResMdl shape by shape.
 */
class ScnObjGatherExScnMdl : public ScnObjGatherEx {
public:
    static const u32 TYPE_ID = 'SGEX';

public:
    ScnObjGatherExScnMdl(ScnObj **ppBufOpa, ScnObj **ppBufXlu, u32 capacity, ResMdl mdl);

    virtual ~ScnObjGatherExScnMdl() {} // at 0x8

    virtual void DrawOpa(ResMdlDrawMode *pForceMode); // at 0x20
    virtual void DrawXlu(ResMdlDrawMode *pForceMode); // at 0x24

    virtual CheckStatus CheckScnObj(ScnObj *pObj); // at 0x28

    virtual void SetResMdl(ResMdl mdl) {
        if (mdl != mResMdl) {
            mpByteCodeDrawOpa = mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL;
            mpByteCodeDrawXlu = mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL;
            mResMdl = mdl;
            Clear();
        }
    } // at 0x2C

    virtual ResMdl GetResMdl() const;                    // at 0x30
    virtual u32 TypeID() const;                          // at 0x34
    virtual bool HasEqualTarget(ScnObjGatherEx *pOther); // at 0x38

private:
    void DrawLoop(const u8 *pByteCode, u32 numScnObj, ScnObj **ppScnObj, ResMdlDrawMode *pForceMode, bool opa);

private:
    ResMdl mResMdl;              // at 0x18
    const u8 *mpByteCodeDrawOpa; // at 0x1C
    const u8 *mpByteCodeDrawXlu; // at 0x20
};

namespace {

IScnObjGather::CheckStatus ScnObjGatherSelector::CheckScnObj(ScnObj * /* pObj */) {
    return CHECKSTATUS_GATHER_SCNOBJ;
}

IScnObjGather::CullingStatus ScnObjGatherSelector::Add(ScnObj *pObj, bool opa, bool xlu) {
    if (mpGroup->CheckScnObj(pObj) == CHECKSTATUS_GATHER_SCNOBJ) {
        return mpGroup->Add(pObj, opa, xlu);
    }

    ScnObjGatherEx *pGroup = mpGroup;
    ScnGroupEx *pGroupEx = G3dObj::DynamicCast<ScnGroupEx>(pObj);

    bool equal = pGroupEx != NULL && pGroup->HasEqualTarget(pGroupEx->GetCollection());

    if (equal) {
        return CULLINGSTATUS_INTERSECT;
    }

    return mpParent->Add(pObj, opa, xlu);
}

} // namespace

/******************************************************************************
 *
 * ScnObjGatherExScnMdl
 *
 ******************************************************************************/
// Defined out of line to reproduce the original string order in .sdata. Every caller inlines it, and the linker drops
// this unused copy.
ScnObjGatherExScnMdl::ScnObjGatherExScnMdl(ScnObj **ppBufOpa, ScnObj **ppBufXlu, u32 capacity, ResMdl mdl)
    : ScnObjGatherEx(ppBufOpa, ppBufXlu, capacity),
      mResMdl(mdl),
      mpByteCodeDrawOpa(mdl.IsValid() ? mdl.GetResByteCode("DrawOpa") : NULL),
      mpByteCodeDrawXlu(mdl.IsValid() ? mdl.GetResByteCode("DrawXlu") : NULL) {}

void ScnObjGatherExScnMdl::DrawOpa(ResMdlDrawMode *pForceMode) {
    if (mpByteCodeDrawOpa != NULL) {
        DrawLoop(mpByteCodeDrawOpa, mNumScnObjOpa, mpArrayOpa, pForceMode, true);
    }
}

void ScnObjGatherExScnMdl::DrawXlu(ResMdlDrawMode *pForceMode) {
    if (mpByteCodeDrawXlu != NULL) {
        DrawLoop(mpByteCodeDrawXlu, mNumScnObjXlu, mpArrayXlu, pForceMode, false);
    }
}

IScnObjGather::CheckStatus ScnObjGatherExScnMdl::CheckScnObj(ScnObj *pObj) {
    ScnMdlSimple *pMdl = G3dObj::DynamicCast<ScnMdlSimple>(pObj);

    if (pMdl != NULL && pMdl->GetResMdl() == GetResMdl() && pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_MATCLR) == NULL &&
        pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXPAT) == NULL &&
        pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_TEXSRT) == NULL &&
        pMdl->GetAnmObj(ScnMdlSimple::ANMOBJTYPE_SHP) == NULL) {
        return CHECKSTATUS_GATHER_SCNOBJ;
    }

    return CHECKSTATUS_IGNORE_SCNOBJ;
}

ResMdl ScnObjGatherExScnMdl::GetResMdl() const {
    return mResMdl;
}

void ScnObjGatherExScnMdl::DrawLoop(
    const u8 *pByteCode, u32 numScnObj, ScnObj **ppScnObj, ResMdlDrawMode *pForceMode, bool opa
) {
#define pDrawCmd reinterpret_cast<const ResByteCodeData::DrawParams *>(pByteCode)

    ResMat lastMat(NULL);
    bool ignoreMat = pForceMode != NULL && (*pForceMode & RESMDL_DRAWMODE_IGNORE_MATERIAL);

    for (; *pByteCode != ResByteCodeData::END; pByteCode += sizeof(ResByteCodeData::DrawParams)) {
        ResMat mat = GetResMdl().GetResMat(pDrawCmd->matIdHi << 8 | pDrawCmd->matIdLo);
        ResShp shp = GetResMdl().GetResShp(pDrawCmd->shpIdHi << 8 | pDrawCmd->shpIdLo);
        ResNode node = GetResMdl().GetResNode(pDrawCmd->nodeIdHi << 8 | pDrawCmd->nodeIdLo);

        bool first = true;

        for (u32 i = 0; i < numScnObj; i++) {
            u32 disabled;
            ppScnObj[i]->GetScnObjOption(
                opa ? ScnObj::OPTION_DISABLE_DRAW_OPA : ScnObj::OPTION_DISABLE_DRAW_XLU, &disabled
            );

            if (disabled) {
                continue;
            }

            u32 ctrl = DRAW1MAT1SHP_CTRL_NOPPCSYNC;
            if (pForceMode != NULL && (*pForceMode & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
            }

            ScnMdl *pScnMdl = G3dObj::DynamicCast<ScnMdl>(ppScnObj[i]);

            if (pScnMdl != NULL) {
                if (ScnMdl::CopiedVisAccess(pScnMdl, node.GetID()).IsVisible()) {
                    G3DState::SetViewPosNrmMtxArray(
                        pScnMdl->GetViewPosMtxArray(), pScnMdl->GetViewNrmMtxArray(), pScnMdl->GetViewTexMtxArray()
                    );

                    if (pForceMode == NULL && (pScnMdl->GetDrawMode() & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                        ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                    }

                    Draw1Mat1ShpDirectly(
                        ignoreMat || !first || mat == lastMat ? ResMat(NULL) : mat, shp, NULL, NULL, ctrl, NULL,
                        detail::GetIndMtxOp(mat, node, shp)
                    );
                }
            } else if (node.IsVisible()) {
                ScnMdlSimple *pMdl = G3dObj::DynamicCast<ScnMdlSimple>(ppScnObj[i]);

                G3DState::SetViewPosNrmMtxArray(
                    pMdl->GetViewPosMtxArray(), pMdl->GetViewNrmMtxArray(), pMdl->GetViewTexMtxArray()
                );

                if (pForceMode == NULL && (pMdl->GetDrawMode() & RESMDL_DRAWMODE_FORCE_LIGHTOFF)) {
                    ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
                }

                Draw1Mat1ShpDirectly(
                    ignoreMat || !first || mat == lastMat ? ResMat(NULL) : mat, shp, NULL, NULL, ctrl, NULL,
                    detail::GetIndMtxOp(mat, node, shp)
                );
            }

            first = false;
        }

        lastMat = mat;
    }

#undef pDrawCmd
}

bool ScnObjGatherExScnMdl::HasEqualTarget(ScnObjGatherEx *pOther) {
    if (TypeID() == pOther->TypeID() && static_cast<ScnObjGatherExScnMdl *>(pOther)->mResMdl == mResMdl) {
        return true;
    }

    return false;
}

u32 ScnObjGatherExScnMdl::TypeID() const {
    return TYPE_ID;
}

/******************************************************************************
 *
 * ScnGroupEx
 *
 ******************************************************************************/
ScnGroupEx *
ScnGroupEx::Construct(MEMAllocator *pAllocator, u32 *pSize, u32 maxNumChildren, u32 maxNumScnObj, ResMdl mdl) {
    ScnGroupEx *pScnGroupEx = NULL;

    u32 childrenSize = maxNumChildren * sizeof(ScnObj *);
    u32 scnObjBufSize = maxNumScnObj * sizeof(ScnObj *) + maxNumScnObj * sizeof(ScnObj *);

    u32 childrenOfs = align4(sizeof(ScnGroupEx));
    u32 scnObjBufOfs = align4(childrenOfs + childrenSize);
    u32 collectionOfs = align4(scnObjBufOfs + scnObjBufSize);

    u32 size = align4(collectionOfs + sizeof(ScnObjGatherExScnMdl));
    if (pSize != NULL) {
        *pSize = size;
    }

    if (pAllocator != NULL) {
        u8 *pBuffer = reinterpret_cast<u8 *>(Alloc(pAllocator, size));
        if (pBuffer == NULL) {
            return NULL;
        }

        ScnObj **ppScnObjBuf = reinterpret_cast<ScnObj **>(pBuffer + scnObjBufOfs);

        ScnObjGatherEx *pCollection = new (pBuffer + collectionOfs)
            ScnObjGatherExScnMdl(ppScnObjBuf, ppScnObjBuf + maxNumScnObj, maxNumScnObj, mdl);

        pScnGroupEx = new (pBuffer) ScnGroupEx(
            pAllocator, reinterpret_cast<ScnObj **>(pBuffer + childrenOfs), maxNumChildren, pCollection, true, true
        );
    }

    return pScnGroupEx;
}

void ScnGroupEx::SetResMdl(ResMdl mdl) {
    mpCollection->SetResMdl(mdl);
}

void ScnGroupEx::G3dProc(u32 task, u32 param, void *pInfo) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
        case G3DPROC_GATHER_SCNOBJ: {
            IScnObjGather *pParent = static_cast<IScnObjGather *>(pInfo);

            pParent->Add(
                this, !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA), !TestScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU)
            );

            mpCollection->Clear();
            ScnObjGatherSelector selector(pParent, mpCollection);

            for (u32 i = 0; i < Size(); i++) {
                (*this)[i]->G3dProc(task, param, &selector);
            }
            break;
        }

        case G3DPROC_ZSORT: {
            struct SortFuncs {
                IScnObjGather::LessThanFunc pOpaFunc; // at 0x0
                IScnObjGather::LessThanFunc pXluFunc; // at 0x4
            };

            switch (param) {
                case 0: {
                    mpCollection->ZSort();
                    break;
                }

                case 1: {
                    mpCollection->Sort();
                    break;
                }

                case 2: {
                    const SortFuncs *pFuncs = static_cast<SortFuncs **>(pInfo)[1];
                    mpCollection->Sort(pFuncs->pOpaFunc, pFuncs->pXluFunc);
                    break;
                }
            }

            DefG3dProcScnGroup(task, param, pInfo);
            break;
        }

        case G3DPROC_DRAW_OPA: {
            CheckCallback_DRAW_OPA(CALLBACK_TIMING_A, param, pInfo);
            mpCollection->DrawOpa(static_cast<ResMdlDrawMode *>(pInfo));
            CheckCallback_DRAW_OPA(CALLBACK_TIMING_C, param, pInfo);
            break;
        }

        case G3DPROC_DRAW_XLU: {
            CheckCallback_DRAW_XLU(CALLBACK_TIMING_A, param, pInfo);
            mpCollection->DrawXlu(static_cast<ResMdlDrawMode *>(pInfo));
            CheckCallback_DRAW_XLU(CALLBACK_TIMING_C, param, pInfo);
            break;
        }

        default: {
            DefG3dProcScnGroup(task, param, pInfo);
            break;
        }
    }
}

ScnGroupEx::~ScnGroupEx() {}

} // namespace g3d
} // namespace nw4r
