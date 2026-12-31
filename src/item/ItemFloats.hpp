#pragma once

namespace Item {

// Some original item files start their constants with 0.0f and 1.0f, used or not. They are probably
// left over from a header function that the linker dropped. The first function of the file calls this instead.
inline void useFirstConstants() {
  f32 zero = 0.0f;
  f32 one = 1.0f;
}

} // namespace Item
