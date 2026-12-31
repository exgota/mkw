#include <rk_types.h>

namespace {
static const f32 pitchLimits[] = {1.0f, 1.0f};
struct Track {
    u8 unk00[0xc];
    int remaining;
    f32 target;
    f32 value;
    f32 step;
};

struct PitchModuler {
    f32 pitch;
    f32 limit;
    f32 step;
    f32 offset;

    f32 nextLimit(f32 current) const {
        f32 next = current + current * current;
        if (next > pitchLimits[0]) next -= pitchLimits[0];
        if (current < offset) next += offset;
        return next;
    }
};
}

extern "C" {
void reset__Q23EGG10AudioTrackFv();
bool AudioTrack_calc_80717D2C(Track*);
void* lbl_1_data_16610[] = {0, 0, (void*)reset__Q23EGG10AudioTrackFv, (void*)AudioTrack_calc_80717D2C};

void AudioTrack_setValue(Track* track, f32 minimum, f32 maximum) {
    if (track->value > maximum) track->value = maximum;
    else if (track->value < minimum) track->value = minimum;
}

bool AudioTrack_calc_80717D2C(Track* track) {
    if (track->remaining) {
        if (--track->remaining) track->value -= track->step;
        else track->value = track->target;
        return true;
    }
    return false;
}

PitchModuler* AudioPitchModuler__ct(PitchModuler* self, f32 pitch, f32 offset, f32 step) {
    self->pitch = pitch;
    self->limit = pitch;
    self->step = step;
    self->offset = offset;
    return self;
}

f32 AudioPitchModuler_update(PitchModuler* self) {
    if (self->pitch < self->limit) {
        self->pitch += self->step;
        if (self->pitch < self->limit) return self->pitch;
    } else {
        self->pitch -= self->step;
        if (self->pitch > self->limit) return self->pitch;
    }
    self->pitch = self->limit;
    self->limit = self->nextLimit(self->limit);
    return self->pitch;
}

f32 AudioPitchModuler_getNextLimit(PitchModuler* self, f32 current) {
    return self->nextLimit(current);
}
}
