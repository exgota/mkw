typedef unsigned char u8;
typedef float f32;
extern "C" {
extern void* lbl_802A3DA4[];
extern const f32 lbl_80388FC0, lbl_80388FC4, lbl_80388FCC, lbl_80388FD0;
void fn_80239D3C(void*, float);
void fn_80239DAC(void*, float);
void* __ct__Q23EGG14ProjectionDataFv(void* self) {
  char* s = (char*)self;
  *(unsigned*)(s + 4) = 0;
  *(unsigned*)(s + 0) = (unsigned)lbl_802A3DA4;
  *(u8*)(s + 0x2c) = 0;
  *(f32*)(s + 8) = lbl_80388FC0;
  *(f32*)(s + 0xc) = lbl_80388FCC;
  fn_80239D3C(self, lbl_80388FD0);
  fn_80239DAC(self, lbl_80388FC0);
  *(f32*)(s + 0x24) = lbl_80388FC4;
  *(f32*)(s + 0x28) = lbl_80388FC4;
  *(u8*)(s + 0x2c) = 0;
  return self;
}
}

extern "C" {
#pragma explicit_zero_data on
__declspec(section ".sdata2") extern const float lbl_80388FC0 = 1.0f;
__declspec(section ".sdata2") extern const float lbl_80388FC4 = 0.0f;
__declspec(section ".sdata2") extern const float lbl_80388FC8 = 0.5f;
__declspec(section ".sdata2") extern const float lbl_80388FCC = 10000.0f;
__declspec(section ".sdata2") extern const float lbl_80388FD0 = 45.0f;
__declspec(section ".sdata2") extern const float lbl_80388FD4 = 2.0f;
__declspec(section ".sdata2") extern const float lbl_80388FD8 = -1.0f;
__declspec(section ".sdata2") extern const float lbl_80388FDC = 0.01745329252f;
#pragma explicit_zero_data reset
}

extern "C" {
void fn_80239DEC();
void fn_80239BB8();
void fn_80239B80();
void ProjectionData_unProjectToXYPlane();
void ProjectionData_unProjectToXZPlane();
void fn_80239B94();
void fn_80239DF4();
void fn_80239DF8();
void fn_80239BB4();
void bokuClass_VF1();
void fn_802399F0();
void fn_80239CDC();
void fn_80239DB4();
void fn_80239CD8();

void* lbl_802A3D78[] = {
    0,
    0,
    (void*)fn_80239DEC,
    (void*)fn_80239BB8,
    (void*)fn_80239B80,
    (void*)ProjectionData_unProjectToXYPlane,
    (void*)ProjectionData_unProjectToXZPlane,
    (void*)fn_80239B94,
    (void*)fn_80239DF4,
    (void*)fn_80239DF8,
    (void*)fn_80239BB4,
};

void* lbl_802A3DA4[] = {
    0,
    0,
    (void*)fn_80239DEC,
    (void*)bokuClass_VF1,
    (void*)fn_802399F0,
    (void*)ProjectionData_unProjectToXYPlane,
    (void*)ProjectionData_unProjectToXZPlane,
    (void*)fn_80239CDC,
    (void*)fn_80239DF4,
    (void*)fn_80239DB4,
    (void*)fn_80239CD8,
};
}
