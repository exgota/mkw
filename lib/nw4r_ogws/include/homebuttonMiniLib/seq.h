#ifndef NW4HBM_HBM_SEQ_H
#define NW4HBM_HBM_SEQ_H
#include <types.h>

#include <homebuttonMiniLib/syn.h>

#define HBMSEQ_TRACK_MAX 64

enum {
    HBMSEQ_STATE_STOPPED,
    HBMSEQ_STATE_RUNNING,
    HBMSEQ_STATE_LOOPING,
    HBMSEQ_STATE_PAUSED
};

struct HBMSEQSEQUENCE;

struct HBMSEQTRACK {
    HBMSEQSEQUENCE* sequence;  // at 0x0
    u8* start;                 // at 0x4
    u8* end;                   // at 0x8
    u8* current;               // at 0xC
    u8 status;                 // at 0x10
    f32 beatsPerSecond;        // at 0x14
    u32 defaultTicksPerFrame;  // at 0x18, 16.16 fixed point
    u32 ticksPerFrame;         // at 0x1C, 16.16 fixed point
    u32 delay;                 // at 0x20, 16.16 fixed point
    u32 state;                 // at 0x24
};

struct HBMSEQSEQUENCE {
    HBMSEQSEQUENCE* next;                // at 0x0
    u32 state;                           // at 0x4
    u16 nTracks;                         // at 0x8
    s16 timeFormat;                      // at 0xA
    int tracksRunning;                   // at 0xC
    BOOL end;                            // at 0x10
    HBMSYNSYNTH synth;                   // at 0x14
    HBMSEQTRACK track[HBMSEQ_TRACK_MAX]; // at 0x241C
};

extern "C" {

void HBMSEQInit(void);
void HBMSEQRunAudioFrame(void);
void HBMSEQAddSequence(HBMSEQSEQUENCE* sequence, u8* midiStream, void* wavetable, void* samples,
                       u32 unused);
void HBMSEQRemoveSequence(HBMSEQSEQUENCE* sequence);
void HBMSEQSetState(HBMSEQSEQUENCE* sequence, u32 state);
u32 HBMSEQGetState(HBMSEQSEQUENCE* sequence);
void HBMSEQSetVolume(HBMSEQSEQUENCE* sequence, s32 volume);
}
#endif
