#include <homebuttonMiniLib/syn.h>

#include <homebuttonMiniLib/mix.h>

#include <revolution/AX.h>

extern "C" {

void __HBMSYNClearVoiceReferences(void* vpb) {
    AXVPB* axvpb;
    HBMSYNSYNTH* synth;
    HBMSYNVOICE* voice;
    int index;

    axvpb = (AXVPB*)vpb;
    synth = (HBMSYNSYNTH*)axvpb->userContext;
    index = fn_80190FFC(axvpb->index);
    fn_80191010(index);

    voice = &__HBMSYNVoice[index];
    HBMMIXReleaseChannel(axvpb);

    if (synth->voice[voice->midiChannel][voice->keyNumber] == voice) {
        synth->voice[voice->midiChannel][voice->keyNumber] = NULL;
    }

    voice->synth = NULL;
    synth->notes--;
}

void __HBMSYNSetVoiceToRelease(HBMSYNVOICE* voice) {
    voice->veState = HBMSYN_VE_RELEASE;
}

void __HBMSYNServiceVoice(int index) {
    HBMSYNVOICE* voice = &__HBMSYNVoice[index];
    HBMSYNSYNTH* synth = voice->synth;

    if (synth != NULL) {
        if (!voice->looping && voice->axvpb->pb.state == AX_VOICE_STOP) {
            if (synth->voice[voice->midiChannel][voice->keyNumber] == voice) {
                synth->voice[voice->midiChannel][voice->keyNumber] = NULL;
            }

            voice->veState = HBMSYN_VE_END;
        }

        __HBMSYNRunVolumeEnvelope(voice);

        if (voice->veState == HBMSYN_VE_END) {
            voice->synth = NULL;
            HBMMIXReleaseChannel(voice->axvpb);
            fn_80191038(voice->axvpb->index);
            AXFreeVoice(voice->axvpb);
            synth->notes--;
        } else {
            __HBMSYNUpdateMix(voice);
            __HBMSYNUpdateSrc(voice);
        }
    }
}
}
