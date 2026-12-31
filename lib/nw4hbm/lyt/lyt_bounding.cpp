// Source: ogws (CC0-1.0) - src/nw4r/lyt/lyt_bounding.cpp (with MKW DrawSelf)
#include <nw4r/lyt.h>

namespace nw4r {
namespace lyt {

NW4R_UT_RTTI_DEF_DERIVED(Bounding, Pane);

Bounding::Bounding(const res::Bounding* pRes, const ResBlockSet& rBlockSet)
    : Pane(pRes) {

#pragma unused(rBlockSet)
}

Bounding::~Bounding() {}

void Bounding::DrawSelf(const DrawInfo& rInfo) {
    if (rInfo.IsDebugDrawMode()) {
        LoadMtx(rInfo);
        detail::DrawLine(GetVtxPos(), mSize, ut::Color(0x00FF00FF));
    }
}

} // namespace lyt
} // namespace nw4r
