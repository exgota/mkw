#include <homebuttonMiniLib/syn.h>

#include <homebuttonMiniLib/mix.h>

#include <revolution/AX.h>
#include <revolution/OS.h>

extern "C" BOOL AXIsInit(void);

static HBMSYNSYNTH* __HBMSYNSynthList;
HBMSYNVOICE* __HBMSYNVoice;
static HBMSYNVOICE __s_HBMSYNVoice[HBMSYN_VOICE_MAX];
static int __HBMSYNInitialized;

static void __HBMSYNRemoveSynthFromList(HBMSYNSYNTH* synth) {
    BOOL enabled = OSDisableInterrupts();
    HBMSYNSYNTH* head = NULL;
    HBMSYNSYNTH* tail = NULL;
    HBMSYNSYNTH* it = __HBMSYNSynthList;

    while (it != NULL) {
        if (it != synth) {
            if (head != NULL) {
                tail->next = it;
                tail = it;
            } else {
                head = tail = it;
            }
        }

        it = it->next;
    }

    if (tail != NULL) {
        tail->next = NULL;
    }

    __HBMSYNSynthList = head;
    OSRestoreInterrupts(enabled);
}

extern "C" {

void HBMSYNInit(void) {
    if (AXIsInit() && !__HBMSYNInitialized) {
        __HBMSYNVoice = __s_HBMSYNVoice;

        for (int i = 0; i < HBMSYN_VOICE_MAX; i++) {
            __HBMSYNVoice[i].synth = NULL;
        }

        __HBMSYNSynthList = NULL;
        __HBMSYNInitialized = TRUE;
    }
}

void HBMSYNRunAudioFrame(void) {
    if (__HBMSYNInitialized) {
        for (int i = 0; i < HBMSYN_VOICE_MAX; i++) {
            __HBMSYNServiceVoice(i);
        }

        HBMSYNSYNTH* synth = __HBMSYNSynthList;

        while (synth != NULL) {
            __HBMSYNRunInputBufferEvents(synth);
            synth = synth->next;
        }
    }
}

void HBMSYNInitSynth(HBMSYNSYNTH* synth, void* wavetable, void* samples, u32) {
    HBMWTFILEHEADER* header = (HBMWTFILEHEADER*)wavetable;

    synth->percussiveInst = (HBMWTINST*)((u8*)wavetable + header->offsetPercussiveInst);
    synth->melodicInst = (HBMWTINST*)((u8*)wavetable + header->offsetMelodicInst);
    synth->region = (HBMWTREGION*)((u8*)wavetable + header->offsetRegions);
    synth->art = (HBMWTART*)((u8*)wavetable + header->offsetArticulations);
    synth->sample = (HBMWTSAMPLE*)((u8*)wavetable + header->offsetSamples);
    synth->adpcm = (HBMWTADPCM*)((u8*)wavetable + header->offsetAdpcmContexts);

    synth->samplesBase16Bit = (u32)OSCachedToPhysical(samples) >> 1;
    synth->samplesBase8Bit = (u32)OSCachedToPhysical(samples);
    synth->samplesBase4Bit = (u32)OSCachedToPhysical(samples) << 1;
    synth->masterVolume = 0;
    __HBMSYNResetAllControllers(synth);

    synth->inputPosition = &synth->input[0][0];
    synth->inputCounter = 0;
    synth->notes = 0;

    for (u32 i = 0; i < HBMSYN_CHANNEL_MAX; i++) {
        for (u32 j = 0; j < HBMSYN_KEY_MAX; j++) {
            synth->voice[i][j] = NULL;
        }
    }

    BOOL enabled = OSDisableInterrupts();

    if (__HBMSYNSynthList != NULL) {
        synth->next = __HBMSYNSynthList;
    } else {
        synth->next = NULL;
    }

    __HBMSYNSynthList = synth;
    OSRestoreInterrupts(enabled);
}

void HBMSYNQuitSynth(HBMSYNSYNTH* synth) {
    int i;
    BOOL enabled;
    HBMSYNVOICE* voice;

    enabled = OSDisableInterrupts();

    if (synth->notes != 0) {
        for (i = 0; i < HBMSYN_VOICE_MAX; i++) {
            voice = &__HBMSYNVoice[i];

            if (voice->synth == synth) {
                HBMMIXReleaseChannel(voice->axvpb);
                fn_80191038(voice->axvpb->index);
                AXFreeVoice(voice->axvpb);
                voice->synth = NULL;
            }
        }
    }

    __HBMSYNRemoveSynthFromList(synth);
    OSRestoreInterrupts(enabled);
}

void HBMSYNMidiInput(HBMSYNSYNTH* synth, u8* input) {
    *synth->inputPosition = input[0];
    synth->inputPosition++;
    *synth->inputPosition = input[1];
    synth->inputPosition++;
    *synth->inputPosition = input[2];
    synth->inputPosition++;
    synth->inputCounter++;
}

void HBMSYNSetMasterVolume(HBMSYNSYNTH* synth, s32 volume) {
    synth->masterVolume = volume << 16;
}
}
