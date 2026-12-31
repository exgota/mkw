extern "C" {
void fn_1_1FC65C() {}
#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_1FC65C = (void*)fn_1_1FC65C;
#pragma force_active reset
}
