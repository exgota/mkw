#include <rk_types.h>

struct Timer {
    u32 vtable;
    u16 min;
    u8 sec;
    u8 pad7;
    u16 ms;
    u8 valid;
    u8 padB;
};

struct SystemMgr {
    u8 _00[0x7c];
    f32 mFrameMs;
};

struct CompData {
    u8 _00[0x46];
    u16 mTimeLimit;
};

struct CompFile {
    u8 mValid;
    CompData* mData;
};

extern "C" {
extern SystemMgr* sInstance__Q26System13SystemManager;

void fn_1_704(const CompFile* self, Timer* out) {
    if (self->mData->mTimeLimit == 0) {
        out->valid = 0;
    }
    f32 frameMs = sInstance__Q26System13SystemManager->mFrameMs;
    f32 frames = (f32)self->mData->mTimeLimit;
    u32 totalMs = (u32)(frames * frameMs + 0.5f);
    out->valid = 1;
    u16 min = totalMs / 60000;
    out->min = min;
    totalMs -= min * 60000;
    u8 sec = totalMs / 1000;
    out->sec = sec;
    out->ms = sec * 1000;
}
}
