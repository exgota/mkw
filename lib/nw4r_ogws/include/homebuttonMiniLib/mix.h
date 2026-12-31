#ifndef NW4HBM_HBM_MIX_H
#define NW4HBM_HBM_MIX_H
#include <types.h>

#include <revolution/AX.h>

extern "C" {
enum {
    HBMMIX_SOUND_MODE_MONO,
    HBMMIX_SOUND_MODE_STEREO,
    HBMMIX_SOUND_MODE_DPL2
};

void HBMMIXInit(void);
void HBMMIXSetSoundMode(u32 mode);
void HBMMIXInitChannel(AXVPB* axvpb, int input, int auxA, int pan, int fader);
void HBMMIXReleaseChannel(AXVPB* axvpb);
void HBMMIXSetInput(AXVPB* axvpb, int input);
void HBMMIXSetAuxA(AXVPB* axvpb, int auxA);
void HBMMIXSetPan(AXVPB* axvpb, int pan);
void HBMMIXSetFader(AXVPB* axvpb, int fader);
void HBMMIXUpdateSettings(void);

int fn_80190FA8(int voice);
int fn_80190FFC(int voice);
void fn_80191010(int channel);
void fn_80191038(int voice);
}

#endif
