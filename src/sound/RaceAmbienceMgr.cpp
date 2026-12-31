#include <rk_types.h>

static const f32 sAccelPitchRatio[3] = { 0.63f, 0.81f, 1.0f };
static const f32 sCoastPitchRatio[3] = { 0.44f, 0.63f, 0.81f };
static const f32 sBrakePitchRatio[3] = { 0.13f, 0.31f, 0.5f };
static const f32 sBrakeVolTable[17] = {
    0.0f, 0.0f, 0.24f, 0.31f, 0.39f, 0.47f, 0.55f, 0.63f, 0.71f,
    0.79f, 0.87f, 0.94f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

struct EngineSoundParams {
    u32 baseSoundId;
    f32 pitchScale;
    f32 maxPitch;
};

struct _VC_0_130_1_0_int {
    virtual void _p0() = 0; virtual void _p1() = 0; virtual void _p2() = 0; virtual void _p3() = 0;
    virtual void _p4() = 0; virtual void _p5() = 0; virtual void _p6() = 0; virtual void _p7() = 0;
    virtual void _p8() = 0; virtual void _p9() = 0; virtual void _p10() = 0; virtual void _p11() = 0;
    virtual void _p12() = 0; virtual void _p13() = 0; virtual void _p14() = 0; virtual void _p15() = 0;
    virtual void _p16() = 0; virtual void _p17() = 0; virtual void _p18() = 0; virtual void _p19() = 0;
    virtual void _p20() = 0; virtual void _p21() = 0; virtual void _p22() = 0; virtual void _p23() = 0;
    virtual void _p24() = 0; virtual void _p25() = 0; virtual void _p26() = 0; virtual void _p27() = 0;
    virtual void _p28() = 0; virtual void _p29() = 0; virtual void _p30() = 0; virtual void _p31() = 0;
    virtual void _p32() = 0; virtual void _p33() = 0; virtual void _p34() = 0; virtual void _p35() = 0;
    virtual void _p36() = 0; virtual void _p37() = 0; virtual void _p38() = 0; virtual void _p39() = 0;
    virtual void _p40() = 0; virtual void _p41() = 0; virtual void _p42() = 0; virtual void _p43() = 0;
    virtual void _p44() = 0; virtual void _p45() = 0; virtual void _p46() = 0; virtual void _p47() = 0;
    virtual void _p48() = 0; virtual void _p49() = 0; virtual void _p50() = 0; virtual void _p51() = 0;
    virtual void _p52() = 0; virtual void _p53() = 0; virtual void _p54() = 0; virtual void _p55() = 0;
    virtual void _p56() = 0; virtual void _p57() = 0; virtual void _p58() = 0; virtual void _p59() = 0;
    virtual void _p60() = 0; virtual void _p61() = 0; virtual void _p62() = 0; virtual void _p63() = 0;
    virtual void _p64() = 0; virtual void _p65() = 0; virtual void _p66() = 0; virtual void _p67() = 0;
    virtual void _p68() = 0; virtual void _p69() = 0; virtual void _p70() = 0; virtual void _p71() = 0;
    virtual void _p72() = 0; virtual void _p73() = 0;
    virtual u32 call() = 0;
};

struct PitchModuler {
    f32 pitch;
    f32 limit;
    f32 step;
    f32 offset;
};

struct KartInputFlags {
    u32 pad0;
    u32 flags;
};

struct KartAccessor {
    u32 pad0;
    KartInputFlags* input;
};

struct KartObjectProxy {
    KartAccessor* accessor;
};

struct EngineMgr {
    u32 mVehicleId;         // 0x00
    u32 mState;             // 0x04
    f32 mMaxAccelPitch;     // 0x08
    f32 mMaxCoastPitch;     // 0x0C
    f32 mMaxBrakePitch;     // 0x10
    f32 mMaxPitchCap;       // 0x14
    f32 mAccelSlope;        // 0x18
    f32 mCoastSlope;        // 0x1C
    f32 mBrakeSlope;        // 0x20
    f32 mCurrentPitch;      // 0x24
    f32 mTargetPitch;       // 0x28
    f32 mPitchStep;         // 0x2C
    PitchModuler mPitchMod; // 0x30..0x3F
    f32 mBaseSpeed;         // 0x40
    u32 mSoundId;           // 0x44
    f32 mVolume;            // 0x48
    u8 mPrevAccel;          // 0x4C
    u8 pad4D[3];
    u8* mKartActor;         // 0x50
    KartObjectProxy* mKart; // 0x54
};

#include <system/RaceConfig.hpp>

extern "C" {

extern u8 lbl_1_bss_5118[];
extern const EngineSoundParams lbl_1_rodata_11A90[36];

extern u32 AudioKartActor_playEngineSound(u8*, u32, f32, f32);
extern f32 AudioPitchModuler_update(PitchModuler*);
extern f32 KartObjectProxy_getStartBoostCharge(KartObjectProxy*);
extern f32 getBaseSpeed__Q24Kart15KartObjectProxyFv(KartObjectProxy*);
extern f32 getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(KartObjectProxy*);
extern f32 getVehicleSpeed__Q24Kart15KartObjectProxyFv(KartObjectProxy*);

void AudioEngineMgr_init(EngineMgr* self, u8* kartActor);
void AudioEngineMgr_update(EngineMgr* self);
void AudioEngineMgr_calcSoundId(EngineMgr* self);
void fn_1_1EAFE0(EngineMgr* self, f32 speed);
void AudioEngineMgr_calcAccelerating(EngineMgr* self, f32 speed);
void AudioEngineMgr_calcBraking(EngineMgr* self, f32 speed);
void AudioEngineMgr_calcPitch(EngineMgr* self, f32 targetPitch, f32 speed);

// 0x806fae60 (0x154B) | Audio::EngineMgr::Init
void AudioEngineMgr_init(EngineMgr* self, u8* kartActor) {
    self->mKartActor = kartActor;
    self->mKart = *(KartObjectProxy**)(kartActor + 0xDC);
    self->mVehicleId = *(u16*)(kartActor + 0x9C);
    if (0.0f == self->mMaxAccelPitch) {
        s32 cc = System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass;
        self->mMaxAccelPitch = 1.0f + (lbl_1_rodata_11A90[self->mVehicleId].maxPitch - 1.0f) * sAccelPitchRatio[cc];
        self->mMaxCoastPitch = 1.0f + (lbl_1_rodata_11A90[self->mVehicleId].maxPitch - 1.0f) * sCoastPitchRatio[cc];
        self->mMaxBrakePitch = 1.0f + (lbl_1_rodata_11A90[self->mVehicleId].maxPitch - 1.0f) * sBrakePitchRatio[cc];
        self->mMaxPitchCap = 1.3f * self->mMaxAccelPitch;
    }
    self->mBaseSpeed = getBaseSpeed__Q24Kart15KartObjectProxyFv(self->mKart);
    self->mAccelSlope = (self->mMaxAccelPitch - 1.0f) / self->mBaseSpeed;
    self->mCoastSlope = (self->mMaxCoastPitch - 1.0f) / self->mBaseSpeed;
    self->mBrakeSlope = (self->mMaxBrakePitch - 1.0f) / self->mBaseSpeed;
    self->mPitchMod.limit = 0.1f;
    self->mPitchMod.pitch = 0.1f;
    self->mPitchMod.offset = 0.026302524f;
    self->mPitchMod.step = 0.005f;
    self->mCurrentPitch = 4294967296.0f;
    self->mTargetPitch = 0.0f;
    self->mPitchStep = 0.0f;
    self->mPrevAccel = 0;
    self->mVolume = 0.8f;
}

static inline void updateState(EngineMgr* self, u32 accel, u32 brake, u32 drift, f32 speed) {
    s32 raceState = *(s32*)(*(u8**)lbl_1_bss_5118 + 0x40);
    if (!(4 <= raceState && raceState <= 7)) {
        if (raceState != 3) {
            if (raceState != 1) {
                return;
            }
        } else {
            AudioEngineMgr_calcSoundId(self);
            self->mState = 0;
            return;
        }
    }
    if (self->mKartActor[0xB4] != 0) {
        self->mVolume = 1.0f;
        self->mCurrentPitch = 1.5f;
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 6;
    } else if (accel == 0 && drift == 0 && brake != 0 && speed > 0.0f &&
               (self->mKart->accessor->input->flags & 0x800) != 0) {
        fn_1_1EAFE0(self, speed);
        self->mState = 1;
    } else if (accel != 0 || (brake != 0 && speed < 0.0f)) {
        AudioEngineMgr_calcAccelerating(self, speed);
        self->mState = 2;
    } else {
        AudioEngineMgr_calcBraking(self, speed);
        self->mState = 3;
    }
}

// 0x806fafb4 (0x348B) | Audio::EngineMgr::Update
void AudioEngineMgr_update(EngineMgr* self) {
    u32 flags = self->mKart->accessor->input->flags;
    u32 accel = flags & 1;
    u32 brake = (flags >> 1) & 1;
    u32 drift = (flags >> 2) & 1;
    f32 speed = getVehicleSpeed__Q24Kart15KartObjectProxyFv(self->mKart);
    updateState(self, accel, brake, drift, speed);
    f32 scale = lbl_1_rodata_11A90[self->mVehicleId].pitchScale;
    f32 pitch = self->mCurrentPitch * scale;
    pitch += AudioPitchModuler_update(&self->mPitchMod) / 5.0f;
    AudioKartActor_playEngineSound(self->mKartActor, self->mSoundId, pitch, self->mVolume);
    self->mPrevAccel = (u8)accel;
}

// 0x806fb2fc (0x98B) | Audio::EngineMgr::CalcSoundId
void AudioEngineMgr_calcSoundId(EngineMgr* self) {
    f32 charge = KartObjectProxy_getStartBoostCharge(self->mKart);
    self->mCurrentPitch = 1.0f + charge;
    if (charge > 0.2) {
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 6;
    } else {
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 5;
    }
    self->mVolume = 1.0f;
}

// 0x806fb394 (0xB0B)
void fn_1_1EAFE0(EngineMgr* self, f32 speed) {
    f32 pitch = 1.0f + self->mBrakeSlope * speed;
    if (pitch > self->mMaxBrakePitch) {
        pitch = self->mMaxBrakePitch;
    }
    self->mCurrentPitch = pitch;
    f32 ratio = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->mKart);
    s32 idx = (s32)(16.0f * ratio);
    u32 clamped = (idx > 16) ? 16u : (u32)idx;
    self->mVolume = sBrakeVolTable[clamped];
    self->mSoundId = ((_VC_0_130_1_0_int*)self->mKartActor)->call();
}

// 0x806fb444 (0x114B) | Audio::EngineMgr::CalcAccelerating
#pragma dont_inline on
void AudioEngineMgr_calcAccelerating(EngineMgr* self, f32 speed) {
    AudioEngineMgr_calcPitch(self, 1.0f + self->mAccelSlope * __fabsf(speed), speed);
    f32 ratio = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->mKart);
    u32 base = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId;
    if (self->mSoundId == base + 6) {
        self->mSoundId = base + 1;
    } else if (speed < 0.0f) {
        self->mSoundId = base;
    } else if (self->mPrevAccel == 0) {
        if (ratio < 0.2f) {
            self->mSoundId = base;
        } else {
            self->mSoundId = base + 1;
        }
    }
    f32 diff = 1.0f - ratio;
    if (ratio < 0.7f) {
        self->mVolume = 1.0f;
    } else if (ratio >= 1.0f) {
        self->mVolume = 0.7f;
    } else {
        self->mVolume = 0.7f + diff;
    }
}
#pragma dont_inline reset

// 0x806fb558 (0xE8B) | Audio::EngineMgr::CalcBraking
void AudioEngineMgr_calcBraking(EngineMgr* self, f32 speed) {
    AudioEngineMgr_calcPitch(self, 1.0f + self->mCoastSlope * __fabsf(speed), speed);
    f32 ratio = getSpeedRatioCapped__Q24Kart15KartObjectProxyFv(self->mKart);
    if (ratio < 0.1f) {
        self->mVolume = 1.0f;
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 5;
    } else if (ratio < 0.3f) {
        self->mVolume = 0.85f;
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 4;
    } else {
        self->mVolume = 0.85f;
        self->mSoundId = lbl_1_rodata_11A90[self->mVehicleId].baseSoundId + 3;
    }
}

// 0x806fb640 (0xE0B) | Audio::EngineMgr::CalcPitch
void AudioEngineMgr_calcPitch(EngineMgr* self, f32 targetPitch, f32 speed) {
    f32 cur = self->mCurrentPitch;
    f32 prevTarget = self->mTargetPitch;
    f32 step = self->mPitchStep;
    f32 limit = 4294967296.0f;
    f64 diff;
    if (limit == cur) {
        targetPitch = 0.0f;
        limit = 1.0f;
        step = targetPitch;
        self->mTargetPitch = limit;
    } else {
        diff = (f32)(cur - targetPitch);
        limit = 0.005f;
        diff = __fabs(diff);
        if (diff < limit) {
            self->mTargetPitch = targetPitch;
            step = 0.0f;
        } else {
            diff = (f32)(prevTarget - targetPitch);
            diff = __fabs(diff);
            if (diff > limit) {
                self->mTargetPitch = targetPitch;
                if (targetPitch < cur) {
                    speed = 40.0f;
                } else {
                    limit = self->mBaseSpeed;
                    if (speed > limit) {
                        speed = 25.0f;
                    } else {
                        speed = 8.0f;
                    }
                }
                limit = targetPitch - cur;
                step = limit / speed;
                targetPitch = step + cur;
            } else {
                limit = 0.0f;
                if (limit != step) {
                    targetPitch = step + cur;
                }
            }
        }
    }
    limit = self->mMaxPitchCap;
    speed = 1.0f;
    if (targetPitch > limit) {
        targetPitch = limit;
    } else if (targetPitch < speed) {
        targetPitch = speed;
    }
    self->mPitchStep = step;
    self->mCurrentPitch = targetPitch;
}

const EngineSoundParams lbl_1_rodata_11A90[36] = {
    { 0x12F, 1.1f, 2.0f },
    { 0x12F, 1.0f, 2.0f },
    { 0x12F, 0.8f, 2.0f },
    { 0x12F, 1.2f, 2.0f },
    { 0x128, 1.0f, 2.4f },
    { 0x128, 0.9f, 2.6f },
    { 0x136, 1.0f, 2.6f },
    { 0x136, 1.0f, 2.6f },
    { 0x136, 0.9f, 2.6f },
    { 0x128, 1.0f, 2.2f },
    { 0x128, 1.0f, 2.4f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x144, 1.1f, 2.4f },
    { 0x144, 1.0f, 2.2f },
    { 0x144, 0.9f, 2.0f },
    { 0x14B, 1.0f, 1.8f },
    { 0x144, 0.9f, 1.8f },
    { 0x144, 0.9f, 1.8f },
    { 0x13D, 1.1f, 1.9f },
    { 0x13D, 1.1f, 1.9f },
    { 0x144, 1.4f, 2.0f },
    { 0x14B, 1.1f, 1.8f },
    { 0x144, 1.0f, 1.8f },
    { 0x14B, 0.9f, 1.8f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
    { 0x128, 1.0f, 2.6f },
};

} // extern "C"
