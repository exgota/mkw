#ifndef NW4R_G3D_SCN_GROUP_EX_H
#define NW4R_G3D_SCN_GROUP_EX_H
#include <nw4r/types_nw4r.h>

#include "nw4r/g3d/g3d_scnobj.h"
#include "nw4r/g3d/g3d_scnroot.h"
#include "nw4r/g3d/res/g3d_resmdl.h"

namespace nw4r {
namespace g3d {

/******************************************************************************
 *
 * ScnObjGatherEx
 *
 ******************************************************************************/
class ScnObjGatherEx : public ScnObjGather {
public:
    ScnObjGatherEx(ScnObj **ppBufOpa, ScnObj **ppBufXlu, u32 capacity) : ScnObjGather(ppBufOpa, ppBufXlu, capacity) {}

    virtual ~ScnObjGatherEx() {} // at 0x8

    virtual void SetResMdl(ResMdl mdl) = 0;              // at 0x2C
    virtual ResMdl GetResMdl() const = 0;                // at 0x30
    virtual u32 TypeID() const = 0;                      // at 0x34
    virtual bool HasEqualTarget(ScnObjGatherEx *) = 0;   // at 0x38
};

/******************************************************************************
 *
 * ScnGroupEx
 *
 ******************************************************************************/
class ScnGroupEx : public ScnGroup {
public:
    static ScnGroupEx *
    Construct(MEMAllocator *pAllocator, u32 *pSize, u32 maxNumChildren, u32 maxNumScnObj, ResMdl mdl);

    ScnGroupEx(MEMAllocator *pAllocator, ScnObj **ppObj, u32 capacity, ScnObjGatherEx *pCollection, bool opa, bool xlu)
        : ScnGroup(pAllocator, ppObj, capacity), mpCollection(pCollection) {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, !opa);
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, !xlu);
    }

    virtual void G3dProc(u32 task, u32 param, void *pInfo); // at 0xC
    virtual ~ScnGroupEx();                                  // at 0x10

    void SetResMdl(ResMdl mdl);

    ScnObjGatherEx *GetCollection() {
        return mpCollection;
    }

private:
    ScnObjGatherEx *mpCollection; // at 0xE8

    NW4R_G3D_RTTI_DECL_DERIVED(ScnGroupEx, ScnGroup);
};

} // namespace g3d
} // namespace nw4r

#endif
