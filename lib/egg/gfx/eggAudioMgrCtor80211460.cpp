typedef unsigned int u32; typedef float f32;
extern "C" {
void SimpleAudioMgrArg_construct(void*);
void* ExpAudioMgrArg_construct(void* self) {
  char* s=(char*)self;
  SimpleAudioMgrArg_construct(self);
  *(u32*)(s+0x20)=0x20;
  *(f32*)(s+0x54)=0.9f;
  *(f32*)(s+0x58)=0.0f;
  *(f32*)(s+0x24)=1.0f;
  *(f32*)(s+0x34)=1.0f;
  *(f32*)(s+0x44)=1.0f;
  *(f32*)(s+0x28)=1.0f;
  *(f32*)(s+0x38)=1.0f;
  *(f32*)(s+0x48)=1.0f;
  *(f32*)(s+0x2c)=1.0f;
  *(f32*)(s+0x3c)=1.0f;
  *(f32*)(s+0x4c)=1.0f;
  *(f32*)(s+0x30)=1.0f;
  *(f32*)(s+0x40)=1.0f;
  *(f32*)(s+0x50)=1.0f;
  *(u32*)(s+0x5c)=0x25800;
  *(u32*)(s+0x60)=0x25800;
  *(u32*)(s+0x64)=0x25800;
  return self;
}
}
