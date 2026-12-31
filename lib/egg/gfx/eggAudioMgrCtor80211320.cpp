typedef unsigned int u32;
extern "C" {
extern char lbl_802A2790[];
void __ct__Q23EGG14SimpleAudioMgrFv(void*);
void __ct__Q34nw4r3snd14Sound3DManagerFv(void*);
void Sound3DListener_construct();
void fn_802112E0();
void __construct_array(void*, void*, void*, int, int);
void __ct__Q23EGG10AudioFxMgrFv(void*);
void* __ct__Q23EGG11ExpAudioMgrFv(void* self) {
  char* s=(char*)self;
  __ct__Q23EGG14SimpleAudioMgrFv(self);
  char* sub=s+0x6bc;
  __ct__Q34nw4r3snd14Sound3DManagerFv(sub);
  __construct_array(sub+0x28, (void*)Sound3DListener_construct, (void*)fn_802112E0, 0x58, 4);
  *(u32*)(sub+0x18c)=1;
  *(u32*)(sub+0x188)=0;
  __ct__Q23EGG10AudioFxMgrFv(s+0x84c);
  *(u32*)(s+0)=(u32)lbl_802A2790;
  *(u32*)(s+8)=(u32)(lbl_802A2790+0x10);
  *(u32*)(s+0xf8)=(u32)(lbl_802A2790+0x24);
  return self;
}
}
