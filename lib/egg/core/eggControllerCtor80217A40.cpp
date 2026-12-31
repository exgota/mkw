extern "C" {
extern unsigned char lbl_80383720[];
extern unsigned char lbl_80383710[];
extern char lbl_802A2AF0[];
extern void __ct__Q23EGG14CoreControllerFv(void*);
extern void some_dt(void*, int);
extern void __register_global_object(void*, void*, void*);

void fn_80217A40() {
  __ct__Q23EGG14CoreControllerFv(lbl_80383720);
  *(void**)lbl_80383720 = lbl_802A2AF0;
  lbl_80383720[0x968] = 0xfe;
  __register_global_object(lbl_80383720, (void*)some_dt, lbl_80383710);
}

#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_80217A40 = (void*)fn_80217A40;
#pragma force_active reset
}
