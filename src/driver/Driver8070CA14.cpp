#include <rk_types.h>
// Subobject thunks for KartActor/ObjectActor.
extern "C" void* AudioSimpleRaceActor_destroy_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_destroy_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioSimpleRaceActor_updateBRASDFrame_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioSimpleRaceActor_setupBRASD_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_holdSound_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startSound_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startNewSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_stopAllSound_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_holdSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_updateUserParam3_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_disableConditional_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_update_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_unlink_thunk(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_link_thunk(u8* self, u32 a, u32 b, f32 c);

extern "C" void* KartSnd_init(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioSimpleRaceActor_destroy(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_destroy(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_disableConditional(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_updateUserParam3(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_unlink(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_update(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_stopAllSound(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_holdSoundLimited(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startSoundLimited(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startSound(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_holdSound(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioKartActor_startNewSoundLimited(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioSimpleRaceActor_setupBRASD(u8* self, u32 a, u32 b, f32 c);
extern "C" void* AudioSimpleRaceActor_updateBRASDFrame(u8* self, u32 a, u32 b, f32 c);

// AudioSimpleRaceActor_destroy_thunk
extern "C" void* AudioSimpleRaceActor_destroy_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioSimpleRaceActor_destroy(self - 0x54, a, b, c);
}

// AudioKartActor_destroy_thunk
extern "C" void* AudioKartActor_destroy_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_destroy(self - 0x54, a, b, c);
}

// AudioSimpleRaceActor_updateBRASDFrame_thunk
extern "C" void* AudioSimpleRaceActor_updateBRASDFrame_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioSimpleRaceActor_updateBRASDFrame(self - 0x94, a, b, c);
}

// AudioSimpleRaceActor_setupBRASD_thunk
extern "C" void* AudioSimpleRaceActor_setupBRASD_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioSimpleRaceActor_setupBRASD(self - 0x94, a, b, c);
}

// AudioKartActor_holdSound_thunk
extern "C" void* AudioKartActor_holdSound_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_holdSound(self - 0x94, a, b, c);
}

// AudioKartActor_startSound_thunk
extern "C" void* AudioKartActor_startSound_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_startSound(self - 0x94, a, b, c);
}

// AudioKartActor_startNewSoundLimited_thunk
extern "C" void* AudioKartActor_startNewSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_startNewSoundLimited(self - 0x94, a, b, c);
}

// AudioKartActor_stopAllSound_thunk
extern "C" void* AudioKartActor_stopAllSound_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_stopAllSound(self - 0x94, a, b, c);
}

// AudioKartActor_holdSoundLimited_thunk
extern "C" void* AudioKartActor_holdSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_holdSoundLimited(self - 0x94, a, b, c);
}

// AudioKartActor_startSoundLimited_thunk
extern "C" void* AudioKartActor_startSoundLimited_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_startSoundLimited(self - 0x94, a, b, c);
}

// AudioKartActor_updateUserParam3_thunk
extern "C" void* AudioKartActor_updateUserParam3_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_updateUserParam3(self - 0x94, a, b, c);
}

// AudioKartActor_disableConditional_thunk
extern "C" void* AudioKartActor_disableConditional_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_disableConditional(self - 0x94, a, b, c);
}

// AudioKartActor_update_thunk
extern "C" void* AudioKartActor_update_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_update(self - 0x94, a, b, c);
}

// AudioKartActor_unlink_thunk
extern "C" void* AudioKartActor_unlink_thunk(u8* self, u32 a, u32 b, f32 c) {
    return AudioKartActor_unlink(self - 0x94, a, b, c);
}

// AudioKartActor_link_thunk
extern "C" void* AudioKartActor_link_thunk(u8* self, u32 a, u32 b, f32 c) {
    return KartSnd_init(self - 0x94, a, b, c);
}
