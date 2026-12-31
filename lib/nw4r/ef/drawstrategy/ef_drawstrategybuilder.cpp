#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

DrawStrategy* DrawStrategyBuilder::Create(u32 type) {
    static DrawBillboardStrategy billboard;
    static DrawDirectionalStrategy directional;
    static DrawFreeStrategy free;
    static DrawLineStrategy line;
    static DrawPointStrategy point;
    static DrawStripeStrategy stripe;
    static DrawSmoothStripeStrategy smoothstripe;

    switch (type) {
    case DRAWSTRATEGY_BILLBOARD:
        return &billboard;
    case DRAWSTRATEGY_DIRECTIONAL:
        return &directional;
    case DRAWSTRATEGY_FREE:
        return &free;
    case DRAWSTRATEGY_LINE:
        return &line;
    case DRAWSTRATEGY_POINT:
        return &point;
    case DRAWSTRATEGY_STRIPE:
        return &stripe;
    case DRAWSTRATEGY_SMOOTHSTRIPE:
        return &smoothstripe;
    default:
        return &billboard;
    }
}

} // namespace ef
} // namespace nw4r
