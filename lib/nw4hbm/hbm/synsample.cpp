#include <homebuttonMiniLib/syn.h>

#include <revolution/AX.h>

#define HBMSYN_SYNC_ADDRS                                                                          \
    (AX_PBSYNC_LOOP_FLAG | AX_PBSYNC_LOOP_ADDR | AX_PBSYNC_END_ADDR | AX_PBSYNC_CURR_ADDR)

// Nibble address of a sample, counted from the start of the sample data
static inline u32 __HBMSYNGetLoopAddress(u32 sample, u32 base) {
    u32 frame = sample / AX_ADPCM_SAMPLES_PER_FRAME;

    sample %= AX_ADPCM_SAMPLES_PER_FRAME;
    return sample + base + frame * AX_ADPCM_NIBBLES_PER_FRAME + 2;
}

static inline u32 __HBMSYNGetEndAddress(u32 sample, u32 base) {
    u32 frame = sample / AX_ADPCM_SAMPLES_PER_FRAME;
    u32 address = sample % AX_ADPCM_SAMPLES_PER_FRAME;

    address += base;
    return address + frame * AX_ADPCM_NIBBLES_PER_FRAME + 2;
}

static void __HBMSYNSetupAdpcm(HBMSYNVOICE* voice) {
    HBMWTREGION* region = voice->region;
    AXVPB* axvpb = voice->axvpb;
    HBMWTADPCM* adpcm;
    u32* p;
    u32* q;
    u32 currentAddress;
    u32 endAddress;
    u32 loopAddress;
    u32 end;
    u32 loopStart;

    if (region->loopStart + region->loopLength != 0) {
        voice->looping = TRUE;

        adpcm = voice->adpcm;
        currentAddress = voice->synth->samplesBase4Bit + voice->sample->offset;
        loopStart = region->loopStart;
        end = loopStart + region->loopLength - 1;

        p = (u32*)&axvpb->pb.addr;
        p[0] = 1 << 16 | AX_SAMPLE_FORMAT_DSP_ADPCM;
        p[1] = __HBMSYNGetLoopAddress(loopStart, currentAddress);
        p[2] = __HBMSYNGetLoopAddress(end, currentAddress);
        p[3] = currentAddress + 2;

        p = (u32*)&axvpb->pb.adpcm;
        q = (u32*)adpcm;
        p[0] = q[0];
        p[1] = q[1];
        p[2] = q[2];
        p[3] = q[3];
        p[4] = q[4];
        p[5] = q[5];
        p[6] = q[6];
        p[7] = q[7];
        p[8] = q[8];
        p[9] = q[9];

        axvpb->pb.adpcmLoop.loop_pred_scale = adpcm->loop_pred_scale;
        axvpb->pb.adpcmLoop.loop_yn1 = adpcm->loop_yn1;
        axvpb->pb.adpcmLoop.loop_yn2 = adpcm->loop_yn2;

        axvpb->sync &= ~HBMSYN_SYNC_ADDRS;
        axvpb->sync |= AX_PBSYNC_ADDR | AX_PBSYNC_ADPCM | AX_PBSYNC_ADPCM_LOOP;
    } else {
        voice->looping = FALSE;

        adpcm = voice->adpcm;
        currentAddress = voice->synth->samplesBase4Bit + voice->sample->offset;
        loopAddress = currentAddress;
        endAddress = __HBMSYNGetEndAddress(voice->sample->length - 1, currentAddress);
        currentAddress += 2;

        p = (u32*)&axvpb->pb.addr;
        p[0] = AX_SAMPLE_FORMAT_DSP_ADPCM;
        p[1] = loopAddress;
        p[2] = endAddress;
        p[3] = currentAddress;

        p = (u32*)&axvpb->pb.adpcm;
        q = (u32*)adpcm;
        p[0] = q[0];
        p[1] = q[1];
        p[2] = q[2];
        p[3] = q[3];
        p[4] = q[4];
        p[5] = q[5];
        p[6] = q[6];
        p[7] = q[7];
        p[8] = q[8];
        p[9] = q[9];

        axvpb->sync &= ~HBMSYN_SYNC_ADDRS;
        axvpb->sync |= AX_PBSYNC_ADDR | AX_PBSYNC_ADPCM;
    }
}

static void __HBMSYNSetupPcm16(HBMSYNVOICE* voice) {
    HBMWTREGION* region = voice->region;
    AXVPB* axvpb = voice->axvpb;
    u32* p;
    u32 loopAddress;
    u32 endAddress;
    u32 currentAddress;

    if (region->loopStart + region->loopLength != 0) {
        voice->looping = TRUE;

        currentAddress = voice->synth->samplesBase16Bit + voice->sample->offset;
        loopAddress = currentAddress + region->loopStart;
        endAddress = loopAddress + region->loopLength - 1;

        p = (u32*)&axvpb->pb.addr;
        p[0] = 1 << 16 | AX_SAMPLE_FORMAT_PCM_S16;
        p[1] = loopAddress;
        p[2] = endAddress;
        p[3] = currentAddress;

        p = (u32*)&axvpb->pb.adpcm;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x800 << 16;
        p[9] = 0;
    } else {
        voice->looping = FALSE;

        currentAddress = voice->synth->samplesBase16Bit + voice->sample->offset;
        loopAddress = currentAddress;
        endAddress = currentAddress + voice->sample->length - 1;

        p = (u32*)&axvpb->pb.addr;
        p[0] = AX_SAMPLE_FORMAT_PCM_S16;
        p[1] = loopAddress;
        p[2] = endAddress;
        p[3] = currentAddress;

        p = (u32*)&axvpb->pb.adpcm;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x800 << 16;
        p[9] = 0;
    }

    axvpb->sync &= ~HBMSYN_SYNC_ADDRS;
    axvpb->sync |= AX_PBSYNC_ADDR | AX_PBSYNC_ADPCM;
}

static void __HBMSYNSetupPcm8(HBMSYNVOICE* voice) {
    HBMWTREGION* region = voice->region;
    AXVPB* axvpb = voice->axvpb;
    u32* p;
    u32 loopAddress;
    u32 endAddress;
    u32 currentAddress;

    if (region->loopStart + region->loopLength != 0) {
        voice->looping = TRUE;

        currentAddress = voice->synth->samplesBase8Bit + voice->sample->offset;
        loopAddress = currentAddress + region->loopStart;
        endAddress = loopAddress + region->loopLength - 1;

        p = (u32*)&axvpb->pb.addr;
        p[0] = 1 << 16 | AX_SAMPLE_FORMAT_PCM_S8;
        p[1] = loopAddress;
        p[2] = endAddress;
        p[3] = currentAddress;

        p = (u32*)&axvpb->pb.adpcm;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x100 << 16;
        p[9] = 0;
    } else {
        voice->looping = FALSE;

        currentAddress = voice->synth->samplesBase8Bit + voice->sample->offset;
        loopAddress = currentAddress;
        endAddress = currentAddress + voice->sample->length - 1;

        p = (u32*)&axvpb->pb.addr;
        p[0] = AX_SAMPLE_FORMAT_PCM_S8;
        p[1] = loopAddress;
        p[2] = endAddress;
        p[3] = currentAddress;

        p = (u32*)&axvpb->pb.adpcm;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x100 << 16;
        p[9] = 0;
    }

    axvpb->sync &= ~HBMSYN_SYNC_ADDRS;
    axvpb->sync |= AX_PBSYNC_ADDR | AX_PBSYNC_ADPCM;
}

extern "C" {

void __HBMSYNSetupSample(HBMSYNVOICE* voice) {
    switch (voice->sample->format) {
    case 0:
        __HBMSYNSetupAdpcm(voice);
        break;
    case 1:
        __HBMSYNSetupPcm16(voice);
        break;
    case 2:
        __HBMSYNSetupPcm8(voice);
        break;
    }
}
}
