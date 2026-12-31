#pragma once

#include "util/Random.hpp"

namespace Item {

// The generator to use for items. Online players and ghosts use one that does not have to
// stay in sync.
Util::Random* getRandom();

} // namespace Item
