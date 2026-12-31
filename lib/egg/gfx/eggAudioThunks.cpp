extern "C" {
void SimpleAudioMgr_closeArchive(void*);
void SimpleAudioMgr_setupMemoryArchive(void*);
void ExpAudioMgr_loadState(void*);
void calc__Q23EGG14SimpleAudioMgrFv(void*);
void SimpleAudioMgr_loadGroup_80213644(void*);
void SimpleAudioMgr_loadGroup_8021364C(void*);
void SimpleAudioMgr_loadGroup_80213654(void*);
void ExpAudioMgr_closeArchive(void*);
void ExpAudioMgr_setupMemoryArchive_8021167C(void*);
void ExpAudioMgr_setupMemoryArchive_8021198C(void*);
void SimpleAudioMgr_openMemoryArchive(void*);
void SimpleAudioMgr_openNANDArchive(void*);
void SimpleAudioMgr_openDVDArchive(void*);
void ExpAudioMgr_openArchive(void*);
void __dt__Q23EGG11ExpAudioMgrFv(void*);
#define T(name, off, target) void name(void* s) { target((char*)s - off); }
T(SimpleAudioMgr_closeArchive_thunk, 0xf8, SimpleAudioMgr_closeArchive)
T(SimpleAudioMgr_setupMemoryArchive_thunk, 0xf8, SimpleAudioMgr_setupMemoryArchive)
T(ExpAudioMgr_loadState_thunk, 0x8, ExpAudioMgr_loadState)
T(SimpleAudioMgr_calc, 0xf8, calc__Q23EGG14SimpleAudioMgrFv)
T(SimpleAudioMgr_loadGroup_thunk_802119BC, 0xf8, SimpleAudioMgr_loadGroup_80213644)
T(SimpleAudioMgr_loadGroup_thunk_802119C4, 0xf8, SimpleAudioMgr_loadGroup_8021364C)
T(SimpleAudioMgr_loadGroup_thunk_802119CC, 0xf8, SimpleAudioMgr_loadGroup_80213654)
T(ExpAudioMgr_closeArchive_thunk, 0xf8, ExpAudioMgr_closeArchive)
T(ExpAudioMgr_setupMemoryArchive_thunk_802119DC, 0xf8, ExpAudioMgr_setupMemoryArchive_8021167C)
T(ExpAudioMgr_setupMemoryArchive_thunk_802119E4, 0xf8, ExpAudioMgr_setupMemoryArchive_8021198C)
T(SimpleAudioMgr_openMemoryArchive_thunk, 0xf8, SimpleAudioMgr_openMemoryArchive)
T(SimpleAudioMgr_openNANDArchive_thunk, 0xf8, SimpleAudioMgr_openNANDArchive)
T(SimpleAudioMgr_openDVDArchive_thunk, 0xf8, SimpleAudioMgr_openDVDArchive)
T(ExpAudioMgr_openArchive_thunk, 0xf8, ExpAudioMgr_openArchive)
T(ExpAudioMgr_destroy_thunk, 0xf8, __dt__Q23EGG11ExpAudioMgrFv)
}
