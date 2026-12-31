#include <homebuttonMiniLib/syn.h>

#include <homebuttonMiniLib/mix.h>

#include <revolution/AX.h>

// Key number / 128
f32 __HBMSYNn128[128] = {
    0.0f, 0.007813f, 0.015625f, 0.023438f, 0.03125f, 0.039063f,
    0.046875f, 0.054688f, 0.0625f, 0.070313f, 0.078125f, 0.085938f,
    0.09375f, 0.101563f, 0.109375f, 0.117188f, 0.125f, 0.132813f,
    0.140625f, 0.148438f, 0.15625f, 0.164063f, 0.171875f, 0.179688f,
    0.1875f, 0.195313f, 0.203125f, 0.210938f, 0.21875f, 0.226563f,
    0.234375f, 0.242188f, 0.25f, 0.257813f, 0.265625f, 0.273438f,
    0.28125f, 0.289063f, 0.296875f, 0.304688f, 0.3125f, 0.320313f,
    0.328125f, 0.335938f, 0.34375f, 0.351563f, 0.359375f, 0.367188f,
    0.375f, 0.382813f, 0.390625f, 0.398438f, 0.40625f, 0.414063f,
    0.421875f, 0.429688f, 0.4375f, 0.445313f, 0.453125f, 0.460938f,
    0.46875f, 0.476563f, 0.484375f, 0.492188f, 0.5f, 0.507813f,
    0.515625f, 0.523438f, 0.53125f, 0.539063f, 0.546875f, 0.554688f,
    0.5625f, 0.570313f, 0.578125f, 0.585938f, 0.59375f, 0.601563f,
    0.609375f, 0.617188f, 0.625f, 0.632813f, 0.640625f, 0.648438f,
    0.65625f, 0.664063f, 0.671875f, 0.679688f, 0.6875f, 0.695313f,
    0.703125f, 0.710938f, 0.71875f, 0.726563f, 0.734375f, 0.742188f,
    0.75f, 0.757813f, 0.765625f, 0.773438f, 0.78125f, 0.789063f,
    0.796875f, 0.804688f, 0.8125f, 0.820313f, 0.828125f, 0.835938f,
    0.84375f, 0.851563f, 0.859375f, 0.867188f, 0.875f, 0.882813f,
    0.890625f, 0.898438f, 0.90625f, 0.914063f, 0.921875f, 0.929688f,
    0.9375f, 0.945313f, 0.953125f, 0.960938f, 0.96875f, 0.976563f,
    0.984375f, 0.992188f,
};

static inline void __HBMSYNResetChannels(HBMSYNSYNTH* synth, u8& channel, s32 volAttn, s32 auxAAttn) {
    for (channel = 0; channel < HBMSYN_CHANNEL_MAX; channel++) {
        synth->inst[channel] = synth->melodicInst;
        synth->volAttn[channel] = volAttn;
        synth->pan[channel] = 64;
        synth->auxAAttn[channel] = auxAAttn;
    }
}

extern "C" void __HBMSYNResetAllControllers(HBMSYNSYNTH* synth) {
    u8 channel;

    __HBMSYNResetChannels(synth, channel, __HBMSYNVolumeAttenuation[100],
                          __HBMSYNVolumeAttenuation[0]);
}

static inline int __HBMSYNGetWavetableData(HBMSYNVOICE* voice) {
    HBMSYNSYNTH* synth = voice->synth;
    u16 region = synth->inst[voice->midiChannel]->keyRegion[voice->keyNumber];

    if (region == 0xFFFF) {
        return FALSE;
    }

    voice->region = &synth->region[region];
    voice->art = &synth->art[voice->region->articulationIndex];
    voice->sample = &synth->sample[voice->region->sampleIndex];
    voice->adpcm = &synth->adpcm[voice->sample->adpcmIndex];
    return TRUE;
}

static inline void __HBMSYNNoteOff(HBMSYNSYNTH* synth, u8 midiChannel, u8 keyNumber) {
    HBMSYNVOICE* voice = synth->voice[midiChannel][keyNumber];

    if (voice != NULL) {
        __HBMSYNSetVoiceToRelease(voice);
        synth->voice[midiChannel][keyNumber] = NULL;
    }
}

static void __HBMSYNNoteOn(HBMSYNSYNTH* synth, u8 midiChannel, u8 keyNumber, u8 velocity) {
    if (velocity != 0) {
        if (synth->voice[midiChannel][keyNumber] != NULL) {
            __HBMSYNSetVoiceToRelease(synth->voice[midiChannel][keyNumber]);
            synth->voice[midiChannel][keyNumber] = NULL;
        }

        AXVPB* axvpb = AXAcquireVoice(AX_PRIORITY_MAX, __HBMSYNClearVoiceReferences, (u32)synth);

        if (axvpb != NULL) {
            int index = fn_80190FA8(axvpb->index);

            if (index >= 0) {
                HBMSYNVOICE* voice = &__HBMSYNVoice[index];

                voice->axvpb = axvpb;
                voice->synth = synth;
                voice->midiChannel = midiChannel;
                voice->keyNumber = keyNumber;
                voice->velocity = velocity;

                if (__HBMSYNGetWavetableData(voice)) {
                    synth->voice[midiChannel][keyNumber] = voice;
                    synth->notes++;

                    __HBMSYNSetupPitch(voice);
                    __HBMSYNSetupVolume(voice);
                    __HBMSYNSetupPan(voice);
                    __HBMSYNSetupVolumeEnvelope(voice);

                    HBMMIXInitChannel(axvpb, __HBMSYNGetVoiceInput(voice),
                                      synth->auxAAttn[midiChannel] >> 16,
                                      synth->pan[midiChannel], __HBMSYNGetVoiceFader(voice));

                    __HBMSYNSetupSample(voice);
                    __HBMSYNSetupSrc(voice);

                    axvpb->pb.state = AX_VOICE_RUN;
                    axvpb->sync |= AX_PBSYNC_STATE;
                } else {
                    voice->synth = NULL;
                    HBMMIXReleaseChannel(axvpb);
                    fn_80191010(index);
                    AXFreeVoice(axvpb);
                }
            } else {
                AXFreeVoice(axvpb);
            }
        }
    } else {
        __HBMSYNNoteOff(synth, midiChannel, keyNumber);
    }
}

static void __HBMSYNMidiIn(HBMSYNSYNTH* synth, u8* input) {
    u8 midiChannel = input[0] & 0xF;
    u8 data = input[1];

    switch (input[0] >> 4) {
    case 0x8:
        __HBMSYNNoteOff(synth, midiChannel, data);
        break;
    case 0x9:
        __HBMSYNNoteOn(synth, midiChannel, data, input[2]);
        break;
    case 0xB: {
        u8 value = input[2];

        switch (data) {
        case 7:
            synth->volAttn[midiChannel] = __HBMSYNVolumeAttenuation[value];
            break;
        case 10:
            synth->pan[midiChannel] = value;
            break;
        case 91:
            synth->auxAAttn[midiChannel] = __HBMSYNVolumeAttenuation[value];
            break;
        }
        break;
    }
    case 0xC:
        synth->inst[midiChannel] = &synth->melodicInst[data];
        break;
    }
}

extern "C" {

void __HBMSYNRunInputBufferEvents(HBMSYNSYNTH* synth) {
    u8* input = &synth->input[0][0];

    while (synth->inputCounter != 0) {
        __HBMSYNMidiIn(synth, input);
        input += HBMSYN_EVENT_SIZE;
        synth->inputCounter--;
    }

    synth->inputPosition = &synth->input[0][0];
}
}
