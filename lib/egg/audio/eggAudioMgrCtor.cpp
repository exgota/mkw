typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
extern void* lbl_802A2910[];
extern void* lbl_802A2868[];
extern char lbl_802A2950[], lbl_802A2920[];
void __ct__Q34nw4r3snd9SoundHeapFv(void*);
void OSInitMessageQueue(void*, void*, int);
void __ct__Q23EGG9ArcPlayerFPQ34nw4r3snd18SoundArchivePlayerPQ34nw4r3snd9SoundHeap(void*, void*, void*);
void AudioSystem_construct(void*);
void __ct__Q34nw4r3snd18SoundArchivePlayerFv(void*);

void* __ct__Q23EGG14SimpleAudioMgrFv(void* self) {
  char* s = (char*)self;
  *(u32*)(s + 0) = (u32)lbl_802A2910;
  *(u32*)(s + 8) = (u32)lbl_802A2950;
  __ct__Q34nw4r3snd9SoundHeapFv(s + 0xc);
  OSInitMessageQueue(s + 0x68, s + 0x88, 4);
  OSInitMessageQueue(s + 0x98, s + 0xb8, 4);
  OSInitMessageQueue(s + 0xc8, s + 0xe8, 4);
  __ct__Q23EGG9ArcPlayerFPQ34nw4r3snd18SoundArchivePlayerPQ34nw4r3snd9SoundHeap(s + 0xf8, s + 0x5dc, s + 0xc);
  AudioSystem_construct(s + 0x5d0);
  char* p = s + 0x5dc;
  *(u32*)(s + 0) = (u32)lbl_802A2868;
  *(u32*)(s + 8) = (u32)(lbl_802A2868 + 4);
  *(u32*)(s + 0xf8) = (u32)(lbl_802A2868 + 9);
  __ct__Q34nw4r3snd18SoundArchivePlayerFv(p);
  *(u32*)(p + 8) = (u32)lbl_802A2920;
  *(u32*)(p + 0xc) = (u32)(lbl_802A2920 + 0x14);
  *(u8*)(s + 4) = 0;
  return self;
}
}

extern "C" {
void initialize__Q23EGG14SimpleAudioMgrFv();
void calc__Q23EGG14SimpleAudioMgrFv();
void SoundHeapMgr_loadState_80211874();
void SoundHeapMgr_getCurrentLevel_8021174C();
void SoundHeapMgr_saveState_802117A0();
void SimpleAudioMgr_destroy();
void openArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeapQ33EGG9ArcPlayer12SARC_STORAGEPv();
void SimpleAudioMgr_openDVDArchive_thunk();
void SimpleAudioMgr_openNANDArchive_thunk();
void SimpleAudioMgr_openMemoryArchive_thunk();
void SimpleAudioMgr_setupMemoryArchive_thunk();
void setupMemoryArchive__Q23EGG9ArcPlayerFPCvPQ34nw4r3snd9SoundHeapl();
void SimpleAudioMgr_closeArchive_thunk();
void SimpleAudioMgr_loadGroup_thunk_802119BC();
void SimpleAudioMgr_loadGroup_thunk_802119C4();
void SimpleAudioMgr_loadGroup_thunk_802119CC();
void SimpleAudioMgr_calc();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi();
void holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc();
void __dt__Q23EGG14SimpleAudioMgrFv();
void SimpleAudioMgr_openDVDArchive();
void SimpleAudioMgr_openNANDArchive();
void SimpleAudioMgr_openMemoryArchive();
void SimpleAudioMgr_setupMemoryArchive();
void SimpleAudioMgr_closeArchive();
void SimpleAudioMgr_loadGroup_80213644();
void SimpleAudioMgr_loadGroup_8021364C();
void SimpleAudioMgr_loadGroup_80213654();
void IAudioMgr_initialize();

void* lbl_802A2868[] = {
    0,
    0,
    (void*)initialize__Q23EGG14SimpleAudioMgrFv,
    (void*)calc__Q23EGG14SimpleAudioMgrFv,
    0,
    0,
    (void*)SoundHeapMgr_loadState_80211874,
    (void*)SoundHeapMgr_getCurrentLevel_8021174C,
    (void*)SoundHeapMgr_saveState_802117A0,
    0,
    0,
    (void*)SimpleAudioMgr_destroy,
    (void*)openArchive__Q23EGG9ArcPlayerFPCcPQ34nw4r3snd9SoundHeapQ33EGG9ArcPlayer12SARC_STORAGEPv,
    (void*)SimpleAudioMgr_openDVDArchive_thunk,
    (void*)SimpleAudioMgr_openNANDArchive_thunk,
    (void*)SimpleAudioMgr_openMemoryArchive_thunk,
    (void*)SimpleAudioMgr_setupMemoryArchive_thunk,
    (void*)setupMemoryArchive__Q23EGG9ArcPlayerFPCvPQ34nw4r3snd9SoundHeapl,
    (void*)SimpleAudioMgr_closeArchive_thunk,
    (void*)SimpleAudioMgr_loadGroup_thunk_802119BC,
    (void*)SimpleAudioMgr_loadGroup_thunk_802119C4,
    (void*)SimpleAudioMgr_loadGroup_thunk_802119CC,
    (void*)SimpleAudioMgr_calc,
    (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl,
    (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi,
    (void*)startSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc,
    (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl,
    (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi,
    (void*)prepareSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc,
    (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUl,
    (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandleUi,
    (void*)holdSound__Q23EGG9ArcPlayerFPQ34nw4r3snd11SoundHandlePCc,
    (void*)__dt__Q23EGG14SimpleAudioMgrFv,
    (void*)SimpleAudioMgr_openDVDArchive,
    (void*)SimpleAudioMgr_openNANDArchive,
    (void*)SimpleAudioMgr_openMemoryArchive,
    (void*)SimpleAudioMgr_setupMemoryArchive,
    (void*)SimpleAudioMgr_closeArchive,
    (void*)SimpleAudioMgr_loadGroup_80213644,
    (void*)SimpleAudioMgr_loadGroup_8021364C,
    (void*)SimpleAudioMgr_loadGroup_80213654,
    0,
};

void* lbl_802A2910[] = {
    0,
    0,
    (void*)IAudioMgr_initialize,
    0,
};
}
