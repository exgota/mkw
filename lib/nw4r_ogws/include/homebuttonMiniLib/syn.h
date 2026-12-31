#ifndef NW4HBM_HBM_SYN_H
#define NW4HBM_HBM_SYN_H
#include <types.h>

#include <revolution/AX.h>

#define HBMSYN_VOICE_MAX 16
#define HBMSYN_CHANNEL_MAX 16
#define HBMSYN_KEY_MAX 128
#define HBMSYN_INPUT_MAX 256
#define HBMSYN_EVENT_SIZE 3

// Wavetable data
struct HBMWTINST {
    u16 keyRegion[HBMSYN_KEY_MAX]; // at 0x0
};

struct HBMWTREGION {
    u8 unityNote;          // at 0x0
    u8 keyGroup;           // at 0x1
    s16 fineTune;          // at 0x2
    s32 attn;              // at 0x4
    u32 loopStart;         // at 0x8
    u32 loopLength;        // at 0xC
    u32 articulationIndex; // at 0x10
    u32 sampleIndex;       // at 0x14
};

struct HBMWTART {
    u8 unk_00[0x18];
    s32 eg1Attack;     // at 0x18
    s32 eg1Decay;      // at 0x1C
    s32 eg1Sustain;    // at 0x20
    s32 eg1Release;    // at 0x24
    s32 eg1Vel2Attack; // at 0x28
    s32 eg1Key2Decay;  // at 0x2C
    u8 unk_30[0x50 - 0x30];
};

struct HBMWTSAMPLE {
    u16 format;     // at 0x0
    u16 sampleRate; // at 0x2
    u32 offset;     // at 0x4
    u32 length;     // at 0x8
    u16 adpcmIndex; // at 0xC
};

struct HBMWTADPCM {
    u16 a[8][2];         // at 0x0
    u16 gain;            // at 0x20
    u16 pred_scale;      // at 0x22
    u16 yn1;             // at 0x24
    u16 yn2;             // at 0x26
    u16 loop_pred_scale; // at 0x28
    u16 loop_yn1;        // at 0x2A
    u16 loop_yn2;        // at 0x2C
};

struct HBMWTFILEHEADER {
    u32 offsetPercussiveInst; // at 0x0
    u32 offsetMelodicInst;    // at 0x4
    u32 offsetRegions;        // at 0x8
    u32 offsetArticulations;  // at 0xC
    u32 offsetSamples;        // at 0x10
    u32 offsetAdpcmContexts;  // at 0x14
};

// Volume envelope states
enum {
    HBMSYN_VE_ATTACK,
    HBMSYN_VE_DECAY,
    HBMSYN_VE_SUSTAIN,
    HBMSYN_VE_RELEASE,
    HBMSYN_VE_END
};

struct HBMSYNSYNTH;

struct HBMSYNVOICE {
    u32 unk_00;
    AXVPB* axvpb;        // at 0x4
    HBMSYNSYNTH* synth;  // at 0x8
    u8 midiChannel;      // at 0xC
    u8 keyNumber;        // at 0xD
    u8 velocity;         // at 0xE
    u8 pan;              // at 0xF
    HBMWTREGION* region; // at 0x10
    HBMWTART* art;       // at 0x14
    HBMWTSAMPLE* sample; // at 0x18
    HBMWTADPCM* adpcm;   // at 0x1C
    int looping;         // at 0x20
    f32 srcRatio;        // at 0x24
    s32 cents;           // at 0x28
    s32 attn;            // at 0x2C
    u32 veState;         // at 0x30
    s32 veAttn;          // at 0x34
    s32 veAttack;        // at 0x38
    s32 veAttackDelta;   // at 0x3C
    s32 veDecay;         // at 0x40
    s32 veSustain;       // at 0x44
    s32 veRelease;       // at 0x48
};

struct HBMSYNSYNTH {
    HBMSYNSYNTH* next;                                      // at 0x0
    HBMWTINST* percussiveInst;                              // at 0x4
    HBMWTINST* melodicInst;                                 // at 0x8
    HBMWTREGION* region;                                    // at 0xC
    HBMWTART* art;                                          // at 0x10
    HBMWTSAMPLE* sample;                                    // at 0x14
    HBMWTADPCM* adpcm;                                      // at 0x18
    u32 samplesBase16Bit;                                   // at 0x1C
    u32 samplesBase8Bit;                                    // at 0x20
    u32 samplesBase4Bit;                                    // at 0x24
    HBMWTINST* inst[HBMSYN_CHANNEL_MAX];                    // at 0x28
    s32 masterVolume;                                       // at 0x68
    s32 volAttn[HBMSYN_CHANNEL_MAX];                        // at 0x6C
    s32 auxAAttn[HBMSYN_CHANNEL_MAX];                       // at 0xAC
    u8 pan[HBMSYN_CHANNEL_MAX];                             // at 0xEC
    u8 input[HBMSYN_INPUT_MAX][HBMSYN_EVENT_SIZE];          // at 0xFC
    u8* inputPosition;                                      // at 0x3FC
    u32 inputCounter;                                       // at 0x400
    u32 notes;                                              // at 0x404
    HBMSYNVOICE* voice[HBMSYN_CHANNEL_MAX][HBMSYN_KEY_MAX]; // at 0x408
};

extern HBMSYNVOICE* __HBMSYNVoice;
extern f32 __HBMSYNn128[128];
extern s32 __HBMSYNVolumeAttenuation[128];
extern s32 __HBMSYNAttackAttnTable[100];

extern "C" {

// syn.cpp
void HBMSYNInit(void);
void HBMSYNRunAudioFrame(void);
void HBMSYNInitSynth(HBMSYNSYNTH* synth, void* wavetable, void* samples, u32 unused);
void HBMSYNQuitSynth(HBMSYNSYNTH* synth);
void HBMSYNMidiInput(HBMSYNSYNTH* synth, u8* input);
void HBMSYNSetMasterVolume(HBMSYNSYNTH* synth, s32 volume);

// synctrl.cpp
void __HBMSYNResetAllControllers(HBMSYNSYNTH* synth);
void __HBMSYNRunInputBufferEvents(HBMSYNSYNTH* synth);

// synenv.cpp
void __HBMSYNSetupVolumeEnvelope(HBMSYNVOICE* voice);
void __HBMSYNRunVolumeEnvelope(HBMSYNVOICE* voice);

// synmix.cpp
void __HBMSYNSetupVolume(HBMSYNVOICE* voice);
void __HBMSYNSetupPan(HBMSYNVOICE* voice);
int __HBMSYNGetVoiceInput(HBMSYNVOICE* voice);
int __HBMSYNGetVoiceFader(HBMSYNVOICE* voice);
void __HBMSYNUpdateMix(HBMSYNVOICE* voice);

// synpitch.cpp
f32 __HBMSYNGetRelativePitch(HBMSYNVOICE* voice);
void __HBMSYNSetupPitch(HBMSYNVOICE* voice);
void __HBMSYNSetupSrc(HBMSYNVOICE* voice);
void __HBMSYNUpdateSrc(HBMSYNVOICE* voice);

// synsample.cpp
void __HBMSYNSetupSample(HBMSYNVOICE* voice);

// synvoice.cpp
void __HBMSYNClearVoiceReferences(void* axvpb);
void __HBMSYNSetVoiceToRelease(HBMSYNVOICE* voice);
void __HBMSYNServiceVoice(int index);
}

#endif
