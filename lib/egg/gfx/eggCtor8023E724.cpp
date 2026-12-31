#include "eggScreen.hpp"

#pragma explicit_zero_data on
extern "C" {
void ScreenEffect_destroy();
void* lbl_802A3F20[4] __attribute__((aligned(8))) = {0, 0, (void*)ScreenEffect_destroy, 0};
}
#pragma explicit_zero_data reset

EGG::Screen lbl_80384418; // Screen shared by the screen effects.

extern "C" void __ct__Q23EGG12ScreenEffectFv(void* self) {
  char* s = (char*)self;
  *(u32*)(s + 4) = (u32)lbl_802A3F20;
  *(u8*)(s + 0) = 1;
}
