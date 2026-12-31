#include "MatchMakingStrings.hpp"

namespace Net {

extern "C" const MatchMakingStrings gMatchMakingStrings = {
    {"%s", "vs", "%s_%d", "vs", "%s", "bt", "%s_%d", "bt"},
    {"%s >= %d and %s <= %d", "ev", "ev"},
    {"%s >= %d and %s <= %d", "eb", "eb"},
    "%s = '%s' and %s and %s = %d",
    "rk",
    "p",
    {"rk", "ev", "eb", "p"},
    {"%s", "vs", "%s_%d", "vs", "%s", "bt", "%s_%d", "bt"},
    {"rk", "ev", "eb", "p"},
};

} // namespace Net
