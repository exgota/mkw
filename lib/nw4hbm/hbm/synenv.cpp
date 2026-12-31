#include <homebuttonMiniLib/syn.h>

#include <math.h>

#define HBMSYN_TIME_NONE 0x80000000

// Converts an envelope time in 16.16 fixed point time cents to milliseconds
static inline int __HBMSYNGetEnvelopeTime(s32 time, s32 scale, u8 key) {
    if (time == HBMSYN_TIME_NONE) {
        return 0;
    }

    if (scale == HBMSYN_TIME_NONE) {
        f32 seconds = pow(2.0, (f32)time / (1200.0f * 65536.0f));
        return 1000.0f * seconds;
    }

    f32 seconds = pow(2.0, ((f32)time + (f32)scale * __HBMSYNn128[key]) / (1200.0f * 65535.0f));
    return 1000.0f * seconds;
}

extern "C" {

void __HBMSYNSetupVolumeEnvelope(HBMSYNVOICE* voice) {
    HBMWTART* art = voice->art;
    int frames;

    if (art->eg1Attack == HBMSYN_TIME_NONE) {
        voice->veState = HBMSYN_VE_DECAY;
        voice->veAttn = 0;

        if (art->eg1Decay == HBMSYN_TIME_NONE) {
            voice->veState = HBMSYN_VE_SUSTAIN;
            voice->veAttn = art->eg1Sustain;
        }
    } else {
        frames = __HBMSYNGetEnvelopeTime(art->eg1Attack, art->eg1Vel2Attack, voice->velocity) / 3;

        if (frames != 0) {
            voice->veAttack = 0;
            voice->veAttackDelta = (100 << 16) / frames;
            voice->veAttn = -960 << 16;
            voice->veState = HBMSYN_VE_ATTACK;
        } else {
            voice->veAttack = 0;
            voice->veAttackDelta = 100 << 16;
            voice->veAttn = -960 << 16;
            voice->veState = HBMSYN_VE_ATTACK;
        }
    }

    if (voice->veState < HBMSYN_VE_SUSTAIN) {
        art = voice->art;
        frames = __HBMSYNGetEnvelopeTime(art->eg1Decay, art->eg1Key2Decay, voice->keyNumber) / 3;

        if (frames != 0) {
            voice->veDecay = (-960 << 16) / frames;
        } else {
            voice->veDecay = -960 << 16;
        }
    }

    voice->veSustain = voice->art->eg1Sustain;
    voice->veRelease = voice->art->eg1Release;
}

void __HBMSYNRunVolumeEnvelope(HBMSYNVOICE* voice) {
    switch (voice->veState) {
    case HBMSYN_VE_ATTACK:
        voice->veAttack += voice->veAttackDelta;

        if (voice->veAttack >= 99 << 16) {
            voice->veAttn = 0;
        } else {
            voice->veAttn = __HBMSYNAttackAttnTable[voice->veAttack >> 16];
        }

        if (voice->veAttn == 0) {
            voice->veState = HBMSYN_VE_DECAY;
        }
        break;
    case HBMSYN_VE_DECAY:
        voice->veAttn += voice->veDecay;

        if (voice->veAttn <= voice->veSustain) {
            voice->veAttn = voice->veSustain;
            voice->veState = HBMSYN_VE_SUSTAIN;
        }

        if (voice->veAttn <= -720 << 16) {
            voice->veState = HBMSYN_VE_END;
            voice->synth->voice[voice->midiChannel][voice->keyNumber] = NULL;
        }
        break;
    case HBMSYN_VE_SUSTAIN:
        break;
    case HBMSYN_VE_RELEASE:
        if (voice->veAttn <= -720 << 16) {
            voice->veState = HBMSYN_VE_END;
        } else {
            voice->veAttn += voice->veRelease;
        }
        break;
    }
}
}
