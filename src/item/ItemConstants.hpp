#pragma once

namespace Item {

// Keeps a constant in its original position in .rodata when the first function does not reference it.
#define USE_CONSTANT(value) (void)(value)

} // namespace Item
