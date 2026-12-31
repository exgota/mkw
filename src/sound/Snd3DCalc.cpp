// The 3D sound engine: calculates the volume, pan, pitch and effect level of a sound for each listener.
// Class layout adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW). The algorithm follows
// nw4r::snd::Sound3DEngine and nw4r::snd::Sound3DCalculator.

#include <rk_types.h>

#include <nw4r/math/mathTypes.hpp>
#include <nw4r/ut/ut_LinkList.hpp>

using nw4r::math::VEC3;

#define POINTER_ASSERT_LINE(file, line, p)                                                                             \
    ((p) != NULL ? (void)0 : Panic(file, line, "NW4R:Pointer must not be NULL (" #p ")"))
#define POINTER_ASSERT(line, p) POINTER_ASSERT_LINE("Snd3DCalc.cpp", line, p)

static const f32 PI = 3.1415927f;
static const f32 MAX_PITCH = 2.0f;

enum OutputMode {
    OUTPUT_MODE_STEREO,
    OUTPUT_MODE_SURROUND,
    OUTPUT_MODE_DPL2,
    OUTPUT_MODE_MONO,
};

enum DecayCurve {
    DECAY_CURVE_NONE,
    DECAY_CURVE_LOGARITHMIC,
    DECAY_CURVE_LINEAR,
};

enum UpdateFlag {
    UPDATE_VOLUME = 1 << 0,
    UPDATE_PAN = 1 << 1,
    UPDATE_SURROUND_PAN = 1 << 2,
    UPDATE_PRIORITY = 1 << 3,
    UPDATE_PITCH = 1 << 4,
};

struct Sound3DListener {
    nw4r::math::_MTX34 mMtx;
    VEC3 mVelocity; // 0x30
    u8 unk_3C[0x14];
    nw4r::ut::LinkListNode mNode; // 0x50
};

// A nw4r::ut::LinkList. The original was built with a version of that class that checks each pointer.
template <typename T, int Offset>
class LinkList : public nw4r::ut::detail::LinkListImpl {
public:
    class ConstIterator {
    public:
        explicit ConstIterator(LinkListImpl::Iterator it) : mIterator(it) {}
        ConstIterator& operator++() {
            ++mIterator;
            return *this;
        }
        const T* operator->() const { return getPointerFromNode(mIterator.operator->()); }
        const T& operator*() const {
            const T* p = operator->();
            POINTER_ASSERT_LINE("LinkList.h", 0x1bf, p);
            return *p;
        }
        friend bool operator==(ConstIterator lhs, ConstIterator rhs) { return lhs.mIterator == rhs.mIterator; }
        friend bool operator!=(ConstIterator lhs, ConstIterator rhs) { return !(lhs == rhs); }

    private:
        LinkListImpl::ConstIterator mIterator;
    };

    s32 getSize() const { return GetSize(); }
    ConstIterator getBeginIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetBeginIter()); }
    ConstIterator getEndIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetEndIter()); }

    static const T* getPointerFromNode(const nw4r::ut::LinkListNode* p) {
        POINTER_ASSERT_LINE("LinkList.h", 0x242, p);
        return reinterpret_cast<const T*>(reinterpret_cast<const u8*>(p) - Offset);
    }
};

typedef LinkList<Sound3DListener, 0x50> ListenerList;

struct Sound3DManager {
    u8 unk_00[0xc];
    ListenerList mListenerList;
};

struct Sound3DParam {
    VEC3 mPosition;
    VEC3 mVelocity;
    u32 unk_18;
    u8 mDecayCurve;
    u8 mDecayRatio;
    u8 mDopplerFactor;
    u32 mUserParam; // 0x20
};

struct ListenerParam {
    f32 mVolume;
    f32 mPitch;
    f32 mPan;
    f32 mSurroundPan;
    f32 mFxSend;
    u32 unk_14;
};

struct SoundAmbientParam {
    f32 mVolume;
    u8 unk_04[0x14];
    s32 mPriority; // 0x18
    ListenerParam mListenerParams[4];
};

struct SoundParam {
    u8 unk_00[0x6c];
    ListenerParam mListenerParams[4];
};

struct BasicSound {
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual SoundParam* getSoundParam();

    u8 unk_04[0x84];
    u32 unk_88;
};

struct EngineBase {
    virtual void destroy(s32 flag);
};

struct Engine3D {
    void* mVtable;
    u8 unk_04[0x10];
    void* mDisposerVtable; // 0x14
    u8 unk_18[0xc];
    bool unk_24;
    s32 mUpdateCount; // 0x28
};

struct RaceManager {
    u8 unk_00[0x4c];
    u8 mLocalPlayerCount;
    u8 unk_4D[0xf7];
    VEC3 mListenerPositions[4]; // 0x144
};

struct AudioManager {
    u8 unk_00[0x6d8];
    s32 mMaxPriorityReduction;
    f32 mPanRange;
    f32 mSonicVelocity;
    u8 unk_6E4[0x44];
    f32 mUnitDistance; // 0x728
};

struct PlayerVolume {
    f32 mVolume;
    u8 unk_04[0x18];
    f32 mFxSend; // 0x1c
    u8 unk_20[0x1c];
};

struct PlayersVolumeMgr {
    u8 unk_00[0x24];
    PlayerVolume mPlayers[4];
};

struct RaceRSARPlayer {
    u8 unk_00[0x10];
    u32 mSection;
};

struct RaceCamera {
    u8 unk_000[0x334];
    u16 mFlags;
};

struct CameraManager {
    u8 unk_00[0x18];
    RaceCamera** mCameras;
};

extern "C" {
extern u32 sStateFlags__Q26System9GameScene;
extern RaceManager* lbl_1_bss_5118;
extern RaceRSARPlayer* sInstance__Q25Audio14RaceRSARPlayer;
extern AudioManager* sInstance__Q25Audio7Manager;
extern PlayersVolumeMgr* lbl_1_bss_51C0;
extern CameraManager* spInstance__13CameraManager;
extern const f32 lbl_1_rodata_12848[];

void* __ct__Q34nw4r3snd13Sound3DEngineFv(void* self);
void* __ct__Q23EGG8DisposerFv(void* self);
void* __dt__Q23EGG8DisposerFv(void* self, s32 flag);
void* GetInstance__Q44nw4r3snd6detail9AxManagerFv();
s32 GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(void* self);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
f64 cos(f64);
f64 pow(f64, f64);

void UpdateAmbientParam__Q34nw4r3snd13Sound3DEngineFPCQ34nw4r3snd14Sound3DManagerPCQ34nw4r3snd12Sound3DParamUliPQ34nw4r3snd17SoundAmbientParam();
void GetAmbientPriority__Q34nw4r3snd13Sound3DEngineFPCQ34nw4r3snd14Sound3DManagerPCQ34nw4r3snd12Sound3DParamUl();
void* AudioEngine3D_destroy(Engine3D* self, s32 flag);
void* AudioEngine3D_disposer__dt(void* self, s32 flag);
s32 AudioEngine3D_getRequiredVoiceOutCount(Engine3D* self, const Sound3DManager* manager);
void AudioEngine3D_updateAmbientParam(Engine3D* self, const Sound3DManager* mgr, const Sound3DParam* param_3,
                                      u32 soundId, u32 flags, SoundAmbientParam* param_a);

void* lbl_1_data_14C08[7] = {
    0,
    0,
    (void*)AudioEngine3D_destroy,
    (void*)UpdateAmbientParam__Q34nw4r3snd13Sound3DEngineFPCQ34nw4r3snd14Sound3DManagerPCQ34nw4r3snd12Sound3DParamUliPQ34nw4r3snd17SoundAmbientParam,
    (void*)GetAmbientPriority__Q34nw4r3snd13Sound3DEngineFPCQ34nw4r3snd14Sound3DManagerPCQ34nw4r3snd12Sound3DParamUl,
    (void*)AudioEngine3D_getRequiredVoiceOutCount,
    (void*)AudioEngine3D_updateAmbientParam,
};
void* lbl_1_data_14C24[3] = {0, 0, (void*)AudioEngine3D_disposer__dt};

extern Engine3D* lbl_1_bss_4C38;
}

static BasicSound* sCurrentSound;
static s32 sOutputMode;
static f32 sUnitDistance;
static s32 sMaxPriorityReduction;
static f32 sPanRange;
static f32 sSonicVelocity;
static bool sIsMirror;
static f32 sListenerVolumes[4];
static f32 sListenerFxSends[4];

static const f32 SPEAKER_ANGLE_STEREO = PI / 4.0f;
static const f32 FRONT_SPEAKER_ANGLE_DPL2 = 0.5235988f; // 30 degrees
static const f32 REAR_SPEAKER_ANGLE_DPL2 = 2.0943952f; // 120 degrees

static inline f32 cosine(f32 angle) { return (f32)cos(angle); }

static const f32 sSpeakerCosine = (cosine(FRONT_SPEAKER_ANGLE_DPL2) + cosine(REAR_SPEAKER_ANGLE_DPL2)) / 2.0f;
static const f32 sRearFactor = sSpeakerCosine / (sSpeakerCosine + -cosine(REAR_SPEAKER_ANGLE_DPL2));

Engine3D* lbl_1_bss_4C38;

// The value at x of the line through (x0, y0) and (x1, y1).
static inline f32 solveLinearFunction(f32 x, f32 x0, f32 x1, f32 y0, f32 y1) {
    f32 length = x0 - x1;
    return x * (y1 - y0) / length + (x0 * y0 - x1 * y1) / length;
}

static inline void calcVolumeAndPriority(f32 distance, f32 maxVolumeDistance, s32 decayCurve, f32 decayRatio,
                                         f32* p_vol, s32* p_prio) {
    POINTER_ASSERT(0x91, p_vol);
    POINTER_ASSERT(0x92, p_prio);

    f32 volume = 1.0f;
    if (distance > maxVolumeDistance) {
        switch (decayCurve) {
        case DECAY_CURVE_LOGARITHMIC:
            volume = (f32)pow(decayRatio, (distance - maxVolumeDistance) / sUnitDistance);
            break;
        case DECAY_CURVE_LINEAR:
            volume = 1.0f - (1.0f - decayRatio) * ((distance - maxVolumeDistance) / sUnitDistance);
            if (volume < 0.0f) {
                volume = 0.0f;
            }
            break;
        }
    }
    *p_vol = volume;
    *p_prio = -(s32)((1.0f - volume) * sMaxPriorityReduction);
}

extern "C" {

void fn_1_1E5F48(const VEC3* position, const VEC3* velocity, const VEC3* listenerVelocity, f32* p_pitch,
                 f32 dopplerFactor) {
    POINTER_ASSERT(0xbe, p_pitch);

    VEC3 direction = *position;
    if (0.0f == sSonicVelocity) {
        *p_pitch = 1.0f;
        return;
    }

    f32 distance = nw4r::math::VEC3Len(&direction);
    if (distance > 0.0f) {
        f32 scale = 1.0f / distance;
        nw4r::math::VEC3Scale(&direction, &direction, scale);
    }

    f32 speed, listenerSpeed;
    if (distance > 0.0f) {
        speed = -nw4r::math::VEC3Dot(&direction, velocity);
        listenerSpeed = -nw4r::math::VEC3Dot(&direction, listenerVelocity);
    } else {
        speed = -nw4r::math::VEC3Len(velocity);
        listenerSpeed = nw4r::math::VEC3Len(listenerVelocity);
    }

    listenerSpeed *= dopplerFactor;
    f32 sonicVelocity = sSonicVelocity;
    speed *= dopplerFactor;

    f32 pitch;
    if (listenerSpeed > sonicVelocity) {
        pitch = 0.0f;
    } else if (speed >= sonicVelocity) {
        pitch = 65535.0f;
    } else {
        pitch = (sonicVelocity - listenerSpeed) / (sonicVelocity - speed);
    }
    if (pitch > MAX_PITCH) {
        pitch = MAX_PITCH;
    }
    *p_pitch = pitch;
}

void fn_1_1E60F8(const VEC3* position, f32* p_angle, f32* p_dist, f32 distance, f32 interiorSize) {
    POINTER_ASSERT(0x124, p_angle);
    POINTER_ASSERT(0x125, p_dist);

    VEC3 adjusted(0.0f, 0.0f, 0.0f);
    if (0.0f != distance) {
        VEC3 horizontal(position->x, 0.0f, position->z);
        f32 length = nw4r::math::VEC3Len(&horizontal);
        if (length > interiorSize) {
            f32 scale = interiorSize / length;
            horizontal.x *= scale;
            horizontal.z *= scale;
        }
        length = nw4r::math::VEC3Len(&horizontal);
        adjusted.x = (position->x * length) / distance;
        adjusted.y = 0.0f;
        adjusted.z = (position->z * length) / distance;
    }
    *p_angle = (2.0f * PI / 256.0f) * Atan2FIdx__Q24nw4r4mathFff(adjusted.x, -adjusted.z);
    *p_dist = nw4r::math::VEC3Len(&adjusted) / interiorSize;
}

void fn_1_1E6268(f32* p_pan, f32* p_span, f32 angle, f32 distance) {
    POINTER_ASSERT(0x144, p_pan);
    POINTER_ASSERT(0x145, p_span);

    const f32 angleRearLeft = -REAR_SPEAKER_ANGLE_DPL2;
    const f32 angleFrontLeft = -FRONT_SPEAKER_ANGLE_DPL2;
    const f32 angleFrontRight = FRONT_SPEAKER_ANGLE_DPL2;
    const f32 angleRearRight = REAR_SPEAKER_ANGLE_DPL2;

    f32 pan, surroundPan;
    if (angle < angleRearLeft) {
        pan = solveLinearFunction(angle, -PI, angleRearLeft, -1.0f, 0.0f);
        surroundPan = 1.0f;
    } else if (angle < -PI / 2.0f) {
        pan = -1.0f;
        surroundPan = solveLinearFunction(angle, angleRearLeft, -PI / 2.0f, 0.0f, 1.0f);
    } else if (angle < angleFrontLeft) {
        pan = -1.0f;
        surroundPan = solveLinearFunction(angle, -PI / 2.0f, angleFrontLeft, -1.0f, 0.0f);
    } else if (angle < angleFrontRight) {
        pan = solveLinearFunction(angle, angleFrontLeft, angleFrontRight, 1.0f, -1.0f);
        surroundPan = -1.0f;
    } else if (angle < PI / 2.0f) {
        pan = 1.0f;
        surroundPan = solveLinearFunction(angle, angleFrontRight, PI / 2.0f, 0.0f, -1.0f);
    } else if (angle < angleRearRight) {
        pan = 1.0f;
        surroundPan = solveLinearFunction(angle, PI / 2.0f, angleRearRight, 1.0f, 0.0f);
    } else {
        pan = solveLinearFunction(angle, angleRearRight, PI, 0.0f, 1.0f);
        surroundPan = 1.0f;
    }

    surroundPan *= sPanRange;
    pan *= sPanRange;
    f32 rear = surroundPan * distance + sRearFactor * (1.0f - distance);
    f32 side = pan * distance;
    *p_pan = side;
    *p_span = 1.0f + rear;
}

void fn_1_1E6484(f32* p_pan, f32 angle, f32 distance) {
    POINTER_ASSERT(0x180, p_pan);

    const f32 angleRearLeft = -PI + SPEAKER_ANGLE_STEREO;
    const f32 angleFrontLeft = -SPEAKER_ANGLE_STEREO;
    const f32 angleFrontRight = SPEAKER_ANGLE_STEREO;
    const f32 angleRearRight = PI - SPEAKER_ANGLE_STEREO;

    f32 pan;
    if (angle < angleRearLeft) {
        pan = solveLinearFunction(angle, -PI, angleRearLeft, -1.0f, 0.0f);
    } else if (angle < angleFrontLeft) {
        pan = -1.0f;
    } else if (angle < angleFrontRight) {
        pan = solveLinearFunction(angle, angleFrontLeft, angleFrontRight, 1.0f, -1.0f);
    } else if (angle < angleRearRight) {
        pan = 1.0f;
    } else {
        pan = solveLinearFunction(angle, angleRearRight, PI, 0.0f, 1.0f);
    }
    pan *= sPanRange;
    *p_pan = pan * distance;
}

static inline void destroyInstance() {
    Engine3D* engine = lbl_1_bss_4C38;
    if (engine != NULL) {
        lbl_1_bss_4C38 = NULL;
        if (engine != NULL) {
            ((EngineBase*)engine)->destroy(1);
        }
    }
}

void* AudioEngine3D_disposer__dt(void* self, s32 flag) {
    if (self != NULL) {
        *(void***)self = lbl_1_data_14C24;
        destroyInstance();
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0)
            ::operator delete(self);
    }
    return self;
}

static inline void construct(Engine3D* self) {
    __ct__Q34nw4r3snd13Sound3DEngineFv(self);
    void** disposer = &self->mDisposerVtable;
    self->mVtable = lbl_1_data_14C08;
    __ct__Q23EGG8DisposerFv(disposer);
    *disposer = lbl_1_data_14C24;
    self->mUpdateCount = 0;
}

Engine3D* AudioEngine3D_createInstance() {
    if (lbl_1_bss_4C38 == NULL) {
        Engine3D* engine = (Engine3D*)::operator new(sizeof(Engine3D));
        if (engine != NULL) {
            __ct__Q34nw4r3snd13Sound3DEngineFv(engine);
            void** disposer = &engine->mDisposerVtable;
            engine->mVtable = lbl_1_data_14C08;
            __ct__Q23EGG8DisposerFv(disposer);
            *disposer = lbl_1_data_14C24;
            engine->mUpdateCount = 0;
        }
        lbl_1_bss_4C38 = engine;
    }
    return lbl_1_bss_4C38;
}

void fn_1_1E66E0() {
    destroyInstance();
}

void AudioEngine3D_setCurSound(Engine3D* self, BasicSound* sound) {
    sCurrentSound = sound;
}

void fn_1_1E6720(Engine3D* self) {
    sOutputMode = GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(GetInstance__Q44nw4r3snd6detail9AxManagerFv());
    bool isMirror = (sStateFlags__Q26System9GameScene >> 2) & 1;
    sCurrentSound = NULL;
    AudioManager* manager = sInstance__Q25Audio7Manager;
    sMaxPriorityReduction = manager->mMaxPriorityReduction;
    sPanRange = manager->mPanRange;
    sSonicVelocity = manager->mSonicVelocity;
    sIsMirror = isMirror;
    sUnitDistance = manager->mUnitDistance;
    self->unk_24 = false;
}

void fn_1_1E67A8(Engine3D* self) {
    PlayersVolumeMgr* volumes = lbl_1_bss_51C0;
    for (int i = 0; i < 4; i++) {
        sListenerVolumes[i] = volumes->mPlayers[i].mVolume;
        sListenerFxSends[i] = volumes->mPlayers[i].mFxSend;
    }
    switch (sInstance__Q25Audio14RaceRSARPlayer->mSection) {
    case 0x2e:
    case 0x2f:
        self->unk_24 = ((*spInstance__13CameraManager->mCameras)->mFlags >> 2) & 1;
        break;
    }
}

f32 fn_1_1E6838(Engine3D* self, s32 player, u32 playerCount) {
    if (playerCount == 0xff) {
        playerCount = lbl_1_bss_5118->mLocalPlayerCount;
    }
    switch (playerCount) {
    case 0:
    case 1:
        return 0.0f;
    case 2:
    case 3:
    case 4:
        switch ((s8)player) {
        case 0:
        case 2:
            return -1.0f;
        case 1:
        case 3:
            return 1.0f;
        }
        return 0.0f;
    }
    return 0.0f;
}

Engine3D* AudioEngine3D_construct(Engine3D* self) {
    construct(self);
    return self;
}

void* fn_1_1E6918(void* self, s32 flag) {
    if (self != NULL && flag > 0)
        ::operator delete(self);
    return self;
}

void* fn_1_1E6958(void* self, s32 flag) {
    if (self != NULL && flag > 0)
        ::operator delete(self);
    return self;
}

void* AudioEngine3D_destroy(Engine3D* self, s32 flag) {
    if (self != NULL) {
        void** disposer = &self->mDisposerVtable;
        if (disposer != NULL) {
            *disposer = lbl_1_data_14C24;
            destroyInstance();
            __dt__Q23EGG8DisposerFv(disposer, 0);
        }
        if (flag > 0)
            ::operator delete(self);
    }
    return self;
}


// Limits the change from the previous value to 0.1.
static inline void limitChange(f32* value, const f32& previous) {
    f32 change = *value - previous;
    if (change > 0.1f) {
        *value = 0.1f + previous;
    } else if (change < -0.1f) {
        *value = previous - 0.1f;
    }
}

void AudioEngine3D_updateAmbientParam(Engine3D* self, const Sound3DManager* mgr, const Sound3DParam* param_3,
                                      u32 soundId, u32 flags, SoundAmbientParam* param_a) {
    POINTER_ASSERT(0x232, mgr);
    POINTER_ASSERT(0x233, param_3);
    POINTER_ASSERT(0x234, param_a);

    self->mUpdateCount++;
    if (flags & UPDATE_VOLUME) {
        param_a->mVolume = 0.0f;
    }
    if (flags & UPDATE_PRIORITY) {
        param_a->mPriority = -sMaxPriorityReduction;
    }

    u32 userParam = param_3->mUserParam;
    f32 maxVolumeDistance = lbl_1_rodata_12848[userParam & 0xf];
    f32 interiorSize = lbl_1_rodata_12848[(userParam >> 4) & 0xf];
    f32 decayRatio = param_3->mDecayRatio / 256.0f;
    s32 decayCurve = param_3->mDecayCurve;
    u32 isPitchDisabled = (self->unk_24 ? 0 : userParam & 0x100) != 0;
    f32 dopplerFactor = param_3->mDopplerFactor / 32.0f;
    u32 isSurroundPanDisabled = (self->unk_24 ? 0 : userParam & 0x200) != 0;
    u32 listenerCount = mgr->mListenerList.getSize();
    BOOL isFullVolume = (userParam & 0x400) != 0;
    s32 i = 0;
    const VEC3* velocity = &param_3->mVelocity;
    f32 volumeSum = 0.0f;
    f32 maxVolume = 0.0f;

    for (ListenerList::ConstIterator it = mgr->mListenerList.getBeginIter(); it != mgr->mListenerList.getEndIter(); ++it, i++) {
        const Sound3DListener& listener = *it;
        ListenerParam* listenerParam = &param_a->mListenerParams[i];
        ListenerParam* previous;
        if (sCurrentSound != NULL) {
            previous = &sCurrentSound->getSoundParam()->mListenerParams[i];
        }

        VEC3 position;
        PSMTXMultVec(listener.mMtx.mtx, (const Vec*)&param_3->mPosition, (Vec*)&position);
        f32 distance = nw4r::math::VEC3Len(&position);

        if (flags & (UPDATE_VOLUME | UPDATE_PRIORITY)) {
            f32 volume;
            s32 priority;
            calcVolumeAndPriority(distance, maxVolumeDistance, decayCurve, decayRatio, &volume, &priority);
            if (flags & UPDATE_VOLUME) {
                if (sCurrentSound != NULL && sCurrentSound->unk_88 != 0) {
                    limitChange(&volume, previous->mVolume);
                }
                if (isFullVolume && soundId == 0x11b) {
                    listenerParam->mVolume = volume;
                } else {
                    listenerParam->mVolume = volume * sListenerVolumes[i];
                }
            }
            if (flags & UPDATE_PRIORITY) {
                param_a->mPriority = priority < param_a->mPriority ? param_a->mPriority : priority;
            }
        } else {
            listenerParam->mVolume = sListenerVolumes[i];
        }
        volumeSum += listenerParam->mVolume;
        maxVolume = listenerParam->mVolume < maxVolume ? maxVolume : listenerParam->mVolume;
        listenerParam->mFxSend = sListenerFxSends[i];

        if (flags & (UPDATE_PAN | UPDATE_SURROUND_PAN)) {
            f32 angle, interiorDistance;
            fn_1_1E60F8(&position, &angle, &interiorDistance, distance, interiorSize);
            f32 pan, surroundPan;
            switch (sOutputMode) {
            case OUTPUT_MODE_SURROUND:
            case OUTPUT_MODE_DPL2:
                fn_1_1E6268(&pan, &surroundPan, angle, interiorDistance);
                break;
            case OUTPUT_MODE_STEREO:
                fn_1_1E6484(&pan, angle, interiorDistance);
                surroundPan = 0.0f;
                break;
            case OUTPUT_MODE_MONO:
                pan = 0.0f;
                surroundPan = 0.0f;
                break;
            }
            if (sIsMirror) {
                pan *= -1.0f;
            }
            if (flags & UPDATE_PAN) {
                if (1 < (s32)listenerCount && sOutputMode != OUTPUT_MODE_MONO) {
                    pan = fn_1_1E6838(self, i, (u8)listenerCount);
                }
                if (sCurrentSound != NULL && sCurrentSound->unk_88 != 0) {
                    limitChange(&pan, previous->mPan);
                }
                listenerParam->mPan = pan;
            }
            if (flags & UPDATE_SURROUND_PAN) {
                if (sCurrentSound != NULL) {
                    f32* p_span = &surroundPan;
                    if (isSurroundPanDisabled) {
                        *p_span = 0.0f;
                    }
                    if (sCurrentSound->unk_88 != 0) {
                        limitChange(&surroundPan, previous->mSurroundPan);
                    }
                }
                listenerParam->mSurroundPan = surroundPan;
            }
        }

        if (!isPitchDisabled && (flags & UPDATE_PITCH)) {
            const VEC3& listenerPosition = lbl_1_bss_5118->mListenerPositions[(u32)i];
            VEC3 relativePosition;
            relativePosition.x = param_3->mPosition.x - listenerPosition.x;
            relativePosition.y = param_3->mPosition.y - listenerPosition.y;
            relativePosition.z = param_3->mPosition.z - listenerPosition.z;
            f32 pitch;
            fn_1_1E5F48(&relativePosition, velocity, &listener.mVelocity, &pitch, dopplerFactor);
            listenerParam->mPitch = pitch;
        }
    }

    if (0.0f != volumeSum) {
        param_a->mVolume = maxVolume / volumeSum;
    }
    sCurrentSound = NULL;
}

s32 AudioEngine3D_getRequiredVoiceOutCount(Engine3D* self, const Sound3DManager* manager) {
    return manager->mListenerList.getSize();
}

} // extern "C"
