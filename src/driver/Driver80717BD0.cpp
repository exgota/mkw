#include <rk_types.h>
// Manager subobject thunks.
extern "C" void* AudioManager_loadState(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioManager_holdSound_8071778C(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioManager_startSound_80717744(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioManager_calc(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_loadGroup_80213644(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_loadGroup_8021364C(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_loadGroup_80213654(u8* self, u32 a, u32 b, f32 c);
extern "C" void* ExpAudioMgr_closeArchive(u8* self, u32 a, u32 b, f32 c);
extern "C" void* ExpAudioMgr_setupMemoryArchive_8021167C(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioManager_setupMemoryArchive(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_openMemoryArchive(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_openNANDArchive(u8* self, u32 a, u32 b, f32 c);
extern "C" void* SimpleAudioMgr_openDVDArchive(u8* self, u32 a, u32 b, f32 c);
extern "C" void* ExpAudioMgr_openArchive(u8* self, u32 a, u32 b, f32 c);

extern "C" void* AudioManager_loadState_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioManager_loadState(self - 0x8, a, b, c);
}

extern "C" void* AudioManager_holdSound_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioManager_holdSound_8071778C(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_startSound_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioManager_startSound_80717744(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_calc_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioManager_calc(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_loadGroup_thunk_80717BF0(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_loadGroup_80213644(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_loadGroup_thunk_80717BF8(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_loadGroup_8021364C(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_loadGroup_thunk_80717C00(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_loadGroup_80213654(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_closeArchive_thunk(u8* self, u32 a, u32 b, f32 c) {
    return ExpAudioMgr_closeArchive(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_setupMemoryArchive_thunk_80717C10(u8* self, u32 a, u32 b, f32 c) {
    return ExpAudioMgr_setupMemoryArchive_8021167C(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_setupMemoryArchive_thunk_80717C18(u8* self, u32 a, u32 b, f32 c) {
    return AudioManager_setupMemoryArchive(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_openMemoryArchive_thunk(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_openMemoryArchive(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_openNANDArchive_thunk(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_openNANDArchive(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_openDVDArchive_thunk(u8* self, u32 a, u32 b, f32 c) {
    return SimpleAudioMgr_openDVDArchive(self - 0xF8, a, b, c);
}

extern "C" void* AudioManager_openArchive_thunk(u8* self, u32 a, u32 b, f32 c) {
    return ExpAudioMgr_openArchive(self - 0xF8, a, b, c);
}
