#include <homebuttonMiniLib/seq.h>

#include <revolution/OS.h>

#define HBMSEQ_SAMPLE_RATE 32000.0f
#define HBMSEQ_SAMPLES_PER_FRAME 96.0f
#define HBMSEQ_DEFAULT_BEATS_PER_SECOND 2.0f

#define HBMSEQ_ID_TRACK 'MTrk'

static HBMSEQSEQUENCE* __HBMSEQSequenceList;
static int __HBMSEQInitialized;

// Number of data bytes that follow each status byte from 0x80 on
static u8 __HBMSEQMidiEventLength[128] = {
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // Note off
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // Note on
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // Key pressure
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // Control change
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, // Program change
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, // Channel pressure
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // Pitch bend
    0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // System
};

static inline void __HBMSEQPushSequenceList(HBMSEQSEQUENCE* sequence) {
    BOOL enabled = OSDisableInterrupts();

    if (__HBMSEQSequenceList != NULL) {
        sequence->next = __HBMSEQSequenceList;
    } else {
        sequence->next = NULL;
    }

    __HBMSEQSequenceList = sequence;
    OSRestoreInterrupts(enabled);
}

// Reads a variable length quantity
static inline u32 __HBMSEQGetIntTrack(HBMSEQTRACK* track) {
    u32 value = *track->current & 0x7F;

    while (*track->current & 0x80) {
        track->current++;
        value = (value << 7) + (*track->current & 0x7F);
    }

    track->current++;
    return value;
}

static inline void __HBMSEQSkipData(HBMSEQTRACK* track) {
    u32 length = __HBMSEQGetIntTrack(track);
    track->current += length;
}

static inline void __HBMSEQTrackEnd(HBMSEQTRACK* track) {
    HBMSEQSEQUENCE* sequence = track->sequence;

    sequence->tracksRunning--;
    track->state = HBMSEQ_STATE_STOPPED;

    if (sequence->tracksRunning == 0) {
        sequence->end = TRUE;
    }
}

static inline void __HBMSEQTempoEvent(HBMSEQTRACK* track) {
    HBMSEQSEQUENCE* sequence;
    u8 data;
    u32 tempo;

    data = *track->current;

    while (data & 0x80) {
        track->current++;
        data = *track->current;
    }

    track->current++;
    tempo = *track->current;
    track->current++;
    tempo = (tempo << 8) + *track->current;
    track->current++;
    tempo = (tempo << 8) + *track->current;
    track->current++;

    sequence = track->sequence;
    track->beatsPerSecond = 1000000.0f / tempo;
    track->ticksPerFrame =
        65536.0f * (HBMSEQ_SAMPLES_PER_FRAME /
                    (HBMSEQ_SAMPLE_RATE / track->beatsPerSecond / sequence->timeFormat));
}

static inline void __HBMSEQMetaEvent(HBMSEQTRACK* track) {
    u8 type = *track->current;
    track->current++;

    switch (type) {
    case 0x2F:
        __HBMSEQTrackEnd(track);
        break;
    case 0x51:
        __HBMSEQTempoEvent(track);
        break;
    default:
        __HBMSEQSkipData(track);
        break;
    }
}

static inline void __HBMSEQMidiEvent(HBMSYNSYNTH* synth, HBMSEQTRACK* track) {
    u8 status = track->status;
    u8 event[HBMSYN_EVENT_SIZE];

    event[0] = status;

    switch (__HBMSEQMidiEventLength[status - 0x80]) {
    case 0:
        break;
    case 1:
        event[1] = *track->current;
        track->current++;
        break;
    case 2:
        event[1] = *track->current;
        track->current++;
        event[2] = *track->current;
        track->current++;
        break;
    }

    HBMSYNMidiInput(synth, event);
}

extern "C" {

#pragma auto_inline off
void __HBMSEQHandleEvent(HBMSYNSYNTH* synth, HBMSEQTRACK* track) {
    u8 data = *track->current;

    if (data >= 0x80) {
        track->status = data;
        track->current++;
    }

    switch (track->status) {
    case 0xF0:
    case 0xF7:
        __HBMSEQSkipData(track);
        break;
    case 0xFF:
        __HBMSEQMetaEvent(track);
        break;
    default:
        __HBMSEQMidiEvent(synth, track);
        break;
    }

    if (track->current >= track->end) {
        __HBMSEQTrackEnd(track);
    }
}

void __SEQInitTracks(HBMSEQSEQUENCE* sequence, u8* midiStream, int nTracks) {
    HBMSEQTRACK* track = &sequence->track[0];
    u8* stream = midiStream;

    while (nTracks != 0) {
        while (TRUE) {
            u32 id = ((u32*)stream)[0];
            u32 length = ((u32*)stream)[1];

            stream += 8;

            if (id == HBMSEQ_ID_TRACK) {
                track->sequence = sequence;
                track->start = stream;
                track->end = stream + length;
                track->current = stream;
                track->defaultTicksPerFrame =
                    65536.0f * (HBMSEQ_SAMPLES_PER_FRAME /
                                (HBMSEQ_SAMPLE_RATE / HBMSEQ_DEFAULT_BEATS_PER_SECOND /
                                 sequence->timeFormat));
                track->state = HBMSEQ_STATE_STOPPED;
                stream += length;
                break;
            }

            stream += length;
        }

        nTracks--;
        track++;
    }
}

void __HBMSEQReadHeader(HBMSEQSEQUENCE* sequence, u8* midiStream) {
    u32 length;
    u16 format;

    midiStream += 4;
    length = *(u32*)midiStream;
    midiStream += 4;
    format = *(u16*)midiStream;
    midiStream += 2;
    sequence->nTracks = *(u16*)midiStream;
    midiStream += 2;
    sequence->timeFormat = *(s16*)midiStream;
    midiStream += 2;
    midiStream += length - 6;

    switch (format) {
    case 0:
        sequence->nTracks = 1;
        __SEQInitTracks(sequence, midiStream, 1);
        break;
    case 1:
        __SEQInitTracks(sequence, midiStream, sequence->nTracks);
        break;
    }

    sequence->tracksRunning = sequence->nTracks;
}
#pragma auto_inline reset

void HBMSEQInit(void) {
    if (!__HBMSEQInitialized) {
        __HBMSEQSequenceList = NULL;
        __HBMSEQInitialized = TRUE;
    }
}

void HBMSEQRunAudioFrame(void) {
    HBMSEQTRACK* track;
    HBMSEQSEQUENCE* sequence = __HBMSEQSequenceList;
    u32 i;

    if (!__HBMSEQInitialized) {
        return;
    }

    for (; sequence != NULL; sequence = sequence->next) {
        if (sequence->state == HBMSEQ_STATE_RUNNING || sequence->state == HBMSEQ_STATE_LOOPING) {
            track = &sequence->track[0];

            for (i = 0; i < sequence->nTracks; track++, i++) {
                if (track->state == HBMSEQ_STATE_RUNNING || track->state == HBMSEQ_STATE_LOOPING) {
                    u32 ticks = track->ticksPerFrame;

                    if (track->delay > ticks) {
                        track->delay -= ticks;
                        continue;
                    }

                    while (ticks >= track->delay) {
                        ticks -= track->delay;
                        __HBMSEQHandleEvent(&sequence->synth, track);

                        if (track->state == HBMSEQ_STATE_STOPPED) {
                            break;
                        }

                        track->delay = __HBMSEQGetIntTrack(track) << 16;
                    }

                    track->delay -= ticks;
                }
            }
        }

        if (sequence->end) {
            if (sequence->state == HBMSEQ_STATE_LOOPING) {
                HBMSEQSetState(sequence, HBMSEQ_STATE_STOPPED);
                HBMSEQSetState(sequence, HBMSEQ_STATE_LOOPING);
            } else {
                HBMSEQSetState(sequence, HBMSEQ_STATE_STOPPED);
            }
        }
    }
}

void HBMSEQAddSequence(HBMSEQSEQUENCE* sequence, u8* midiStream, void* wavetable, void* samples,
                       u32 unused) {
    HBMSYNInitSynth(&sequence->synth, wavetable, samples, unused);
    sequence->state = HBMSEQ_STATE_STOPPED;
    __HBMSEQReadHeader(sequence, midiStream);
    __HBMSEQPushSequenceList(sequence);
}

void HBMSEQRemoveSequence(HBMSEQSEQUENCE* sequence) {
    HBMSEQSEQUENCE* next;
    HBMSEQSEQUENCE* it;
    BOOL enabled = OSDisableInterrupts();

    it = __HBMSEQSequenceList;
    __HBMSEQSequenceList = NULL;

    while (it != NULL) {
        next = it->next;

        if (it != sequence) {
            __HBMSEQPushSequenceList(it);
        }

        it = next;
    }

    OSRestoreInterrupts(enabled);
    HBMSYNQuitSynth(&sequence->synth);
}

void HBMSEQSetState(HBMSEQSEQUENCE* sequence, u32 state) {
    switch (state) {
    case HBMSEQ_STATE_RUNNING:
    case HBMSEQ_STATE_LOOPING:
        if (sequence->state == HBMSEQ_STATE_STOPPED) {
            BOOL enabled = OSDisableInterrupts();

            for (int i = 0; i < sequence->nTracks; i++) {
                HBMSEQTRACK* track = &sequence->track[i];

                track->current = track->start;
                track->ticksPerFrame = track->defaultTicksPerFrame;
                track->delay = __HBMSEQGetIntTrack(track) << 16;
                track->state = HBMSEQ_STATE_RUNNING;
            }

            sequence->tracksRunning = sequence->nTracks;
            OSRestoreInterrupts(enabled);
        }

        sequence->end = FALSE;
        break;
    case HBMSEQ_STATE_STOPPED:
    case HBMSEQ_STATE_PAUSED:
        for (int i = 0; i < HBMSYN_CHANNEL_MAX; i++) {
            BOOL enabled = OSDisableInterrupts();
            u8 event[HBMSYN_EVENT_SIZE];

            event[0] = (u8)(0xB0 | i);
            event[1] = 0x7B;
            event[2] = 0;
            HBMSYNMidiInput(&sequence->synth, event);
            OSRestoreInterrupts(enabled);
        }
        break;
    }

    sequence->state = state;
}

u32 HBMSEQGetState(HBMSEQSEQUENCE* sequence) {
    return sequence->state;
}

void HBMSEQSetVolume(HBMSEQSEQUENCE* sequence, s32 volume) {
    HBMSYNSetMasterVolume(&sequence->synth, volume);
}
}
