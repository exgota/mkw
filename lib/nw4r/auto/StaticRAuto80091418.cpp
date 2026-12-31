typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
int DVDReadPrio(void*, void*, u32, u32, int);
void SetStringChunk__Q44nw4r3snd6detail22SoundArchiveFileReaderFPCvUl(void*, const void*, u32);
int Read__Q34nw4r2ut19DvdLockedFileStreamFPvUl(void*, void*, u32);
void Seek__Q34nw4r2ut13DvdFileStreamFlUl(void*, int, u32);
void __dt__Q34nw4r2ut19DvdLockedFileStreamFv(void*, int);
extern char typeInfo__Q34nw4r2ut19DvdLockedFileStream;
int DvdSoundArchive_LoadLabelStringData(void* self, void* buf, u32 len) {
  char* s=(char*)self;
  u32 chunkSize=*(u32*)(s+0x11c);
  u32 offset=*(u32*)(s+0x118);
  if (len < chunkSize) return 0;
  u32 read=(u32)DVDReadPrio(s+0x14c, buf, chunkSize, offset, 2);
  if (read != chunkSize) return 0;
  SetStringChunk__Q44nw4r3snd6detail22SoundArchiveFileReaderFPCvUl(s+0x108, buf, chunkSize);
  return 1;
}
// The original symbol names the Read vtable slot as a constructor.
int DvdFileStream__ct(void* self, void* buf, u32 len) {
  char* s=(char*)self;
  u32 position=*(u32*)(s+0x18);
  u32 start=*(u32*)(s+0x70);
  u32 size=*(u32*)(s+0x74);
  if (position + len > start + size) {
    len = (start + size) - position;
    len = (len+0x1f) & ~0x1fu;
  }
  return Read__Q34nw4r2ut19DvdLockedFileStreamFPvUl(self, buf, len);
}
void lbl_800914E0(void* self, int offset, u32 origin) {
  char* s=(char*)self;
  switch (origin) {
  case 0: offset += *(int*)(s+0x70); break;
  case 1: offset += *(int*)(s+0x18); break;
  case 2: offset = (*(int*)(s+0x70)+*(int*)(s+0x74)) - offset; break;
  default: return;
  }
  int start=*(int*)(s+0x70);
  if (offset < start) offset=start;
  else {
    int end=start+*(int*)(s+0x74);
    if (offset > end) offset=end;
  }
  Seek__Q34nw4r2ut13DvdFileStreamFlUl(self, offset, 0);
}
int GetBufferAlign__Q34nw4r2ut13DvdFileStreamCFv() { return 0x20; }
int GetSizeAlign__Q34nw4r2ut13DvdFileStreamCFv() { return 0x20; }
int GetOffsetAlign__Q34nw4r2ut13DvdFileStreamCFv() { return 4; }
int CanCancel__Q34nw4r2ut13DvdFileStreamCFv() { return 1; }
int CanWrite__Q34nw4r2ut13DvdFileStreamCFv() { return 0; }
int CanRead__Q34nw4r2ut13DvdFileStreamCFv() { return 1; }
int CanSeek__Q34nw4r2ut13DvdFileStreamCFv() { return 1; }
u8 IsBusy__Q34nw4r2ut13DvdFileStreamCFv(void* self) { return *(u8*)((char*)self+0x6c); }
int CanAsync__Q34nw4r2ut19DvdLockedFileStreamCFv() { return 0; }
int PeekAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv() { return 0; }
int ReadAsync__Q34nw4r2ut19DvdLockedFileStreamFPvUlPFlPQ34nw4r2ut8IOStreamPv_vPv() { return 0; }
void* GetRuntimeTypeInfo__Q34nw4r2ut19DvdLockedFileStreamCFv() { return &typeInfo__Q34nw4r2ut19DvdLockedFileStream; }
u32 lbl_80091620(void* self) { return *(u32*)((char*)self+0x74); }
u32 lbl_80091630(void* self) { return *(u32*)((char*)self+0x18) - *(u32*)((char*)self+0x70); }
int detail_GetWaveDataFileAddress__Q34nw4r3snd15DvdSoundArchiveCFUl() { return 0; }
int detail_GetFileAddress__Q34nw4r3snd15DvdSoundArchiveCFUl() { return 0; }
void* lbl_80091660(void* self, int flags) {
  if (self != 0) {
    __dt__Q34nw4r2ut19DvdLockedFileStreamFv(self, 0);
    if (flags > 0) ::operator delete(self);
  }
  return self;
}
}
