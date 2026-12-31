// Sound move parameter list and HOME Menu setup for EGG audio.
// Adapted from the CC0 ss EGG eggAudioUtility.cpp.
#include <rk_types.h>

struct ListData;
struct SimpleAudioMgrView;

extern "C" {
extern SimpleAudioMgrView* lbl_80386DBC;
extern void (*lbl_80386DC4)(int, int);
extern u32 lbl_80385F68;
extern u8 lbl_803834F0[];

void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(void*, u16);

void fn_80214340() {
  List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(lbl_803834F0, 0x28);
}

void AudioUtility_HBM_init(SimpleAudioMgrView* mgr, void (*callback)(int, int),
                           u32 frames) {
  lbl_80386DBC = mgr;
  lbl_80385F68 = frames;
  lbl_80386DC4 = callback;
}
}
