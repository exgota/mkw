#include <rk_types.h>
#include <egg/audio/eggAudioMgr.hpp>
#include <host_system/eggAsyncDvdStatus.hpp>
#include <sound/PlayersVolumeMgr.hpp>
#include <sound/RaceRSARPlayer.hpp>
#include <system/HomeMenuMgr.hpp>
#include <system/ResourceManager.hpp>

// Pure-virtual dispatch interfaces (emit exact MWCC r12 vtable calls)
struct _VC_0_8_2_0_void {
    virtual void call(void*) = 0;
};
struct _VC_0_10_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void call() = 0;
};
struct _VC_0_20_1_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void call() = 0;
};
struct _VC_0_80_2_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void call(s32) = 0;
};

struct _VC_0_A4_5_0_void {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void _p30() = 0;
    virtual void _p31() = 0;
    virtual void _p32() = 0;
    virtual void _p33() = 0;
    virtual void _p34() = 0;
    virtual void _p35() = 0;
    virtual void _p36() = 0;
    virtual void _p37() = 0;
    virtual void _p38() = 0;
    virtual void call(const char*, u32, u32, u32) = 0;
};

namespace nw4r {
namespace snd {

class Sound3DEngine;
class SoundHandle;

class Sound3DManager {
public:
    void SetEngine(Sound3DEngine* engine);
};

class SoundStartable {
public:
    struct StartInfo;
    u32 detail_StartSound(SoundHandle* handle, u32 soundId, const StartInfo* startInfo);
};

namespace detail {

class AxManager {
public:
    static AxManager* GetInstance();
    s32 GetOutputMode();
};

class SeqSound {
public:
    static u32 WriteGlobalVariable(int varNo, s16 var);
};

struct FxReverbHiParam {
    f32 preDelayTime;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 crosstalk;
    f32 outGain;
    s32 earlyMode;
    f32 preDelayTimeMax;
    u32 fusedMode;
    f32 earlyGain;
    f32 fusedGain;
    u32 unk2C;
};

} // namespace detail

class FxReverbHiDpl2 {
public:
    FxReverbHiDpl2();
    virtual void v08();
    virtual void v0C();
    virtual void Shutdown();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void Release();

    u32 GetRequiredMemSize();
    u32 SetParam(const detail::FxReverbHiParam& param);

    u8 mBody[0x30C];
};

} // namespace snd
} // namespace nw4r

namespace Audio { class Manager; }

extern "C" {

// External data / bss references
extern nw4r::snd::Sound3DEngine* lbl_1_bss_4C38;
extern void* lbl_1_bss_4C78;
extern void* lbl_1_bss_4FB0;
extern u32 lbl_1_bss_4FC4;
extern u32 lbl_1_bss_4FC8;
extern Audio::Manager* sInstance__Q25Audio7Manager;
extern void* __vt__Q25Audio7Manager[];
extern void* __vt__Q35Audio7Manager8Disposer[];
extern void* __vt__Q34nw4r3snd14FxReverbHiDpl2[];

// External function declarations
extern void AudioUtility_HBM_init(void*, void (*)(void*), u32);
extern void* SoundArchivePlayer_GetSoundPlayer(void*, u32);
extern void __dl__FPv(void*);
extern void* __nw__FUl(u32);
extern void* AudioEngine3D_createInstance();
extern void* SinglePlayer_createInstance();
extern void SinglePlayer_destroyInstance();
extern void* AudioSinglePlayerValuesMgr_createInstance();
extern void AudioSinglePlayerValuesMgr_destroyInstance();
extern void* AudioStreamsMgr_createInstance();
extern void AudioStreamsMgr_destroyInstance();
extern void* AudioGameHeap_createInstance();
extern void destroyInstance__Q25Audio8GameHeapFv();
extern void* AudioReverbMgr_createInstance();
extern void AudioReverbMgr_destroyInstance();
extern void AudioReverbMgr_disable(void*);
extern void AudioReverbMgr_clear(void*);
extern void* AudioGroupBankRequester_createInstance();
extern void AudioGroupBankRequester_requestLoad(void*, u32, u32);
extern void AudioGroupBankRequester_processRequests(void*);
extern void* AudioPlayersVolumeMgr_createInstance();
extern void AudioPlayersVolumeMgr_destroyInstance();
extern void AudioPlayersVolumeMgr_calc(void*);
extern void* fn_1_203648();
extern void fn_1_2036B0();
extern void* AudioRandomMgr_createInstance();
extern void destroyInstance__Q25Audio9RandomMgrFv();
extern void* fn_1_357904();
extern void fn_1_357A28();
extern u32 SoundPlayer_PauseAllSound(void*, u32, u32);
extern u32 SoundStartable_detail_HoldSound(void*, void*, u32, const void*);
extern void ExpAudioMgrArg_construct(void*);
extern void fn_802137C8();

// External functions referenced in vtables / callbacks
extern void AudioManager_openBRSAR(void*);
extern void AudioManager_audioUtilityCallback(void* self);
extern void ExpAudioMgr_initialize();
extern void AudioManager_loadState_thunk();
extern void getCurrentLevel__Q23EGG12SoundHeapMgrFv();
extern void stateProc__Q23EGG12SoundHeapMgrFv();
extern void AudioManager_destroy_thunk();
extern void AudioManager_openArchive_thunk();
extern void AudioManager_openDVDArchive_thunk();
extern void AudioManager_openNANDArchive_thunk();
extern void AudioManager_openMemoryArchive_thunk();
extern void AudioManager_setupMemoryArchive_thunk_80717C10();
extern void AudioManager_setupMemoryArchive_thunk_80717C18();
extern void AudioManager_closeArchive_thunk();
extern void AudioManager_loadGroup_thunk_80717BF0();
extern void AudioManager_loadGroup_thunk_80717BF8();
extern void AudioManager_loadGroup_thunk_80717C00();
extern void AudioManager_calc_thunk();
extern void AudioManager_startSound_thunk();
extern void AudioManager_startSound_80717B0C();
extern void AudioManager_startSound_80717B40();
extern void AudioManager_prepareSound_806F8D98();
extern void AudioManager_prepareSound_80717A68();
extern void AudioManager_prepareSound_80717A9C();
extern void AudioManager_holdSound_thunk();
extern void AudioManager_holdSound_807179C4();
extern void AudioManager_holdSound_807179F8();
extern void SimpleAudioMgr_openDVDArchive();
extern void SimpleAudioMgr_openNANDArchive();
extern void SimpleAudioMgr_openMemoryArchive();
extern void ExpAudioMgr_setupMemoryArchive_8021167C();
extern void ExpAudioMgr_closeArchive();
extern void SimpleAudioMgr_loadGroup_80213644();
extern void SimpleAudioMgr_loadGroup_8021364C();
extern void SimpleAudioMgr_loadGroup_80213654();
extern void ExpAudioMgr_openArchive();
extern void AudioManager_setupMemoryArchive();
extern void AudioManager_loadState();

// Forward declarations for intra-TU calls
Audio::Manager* AudioManager_createInstance();
void fn_1_206B5C();
void AudioManager_destroyAudioInstances();
void AudioManager_init(Audio::Manager* self, void* heap);
void AudioManager_initSelf(Audio::Manager* self, void* heap);
void* fn_1_207070(void* self, s32 flag);
void* fn_1_2070EC(void* self, s32 flag);
void* fn_1_20712C(void* self, s32 flag);
void* AudioManager_createAudioInstances(Audio::Manager* self);
void AudioManager_loadControlsGroup();
void AudioManager_calc(Audio::Manager* self);
bool AudioManager_startSound_80717744(Audio::Manager* self, nw4r::snd::SoundHandle* handle, u32 soundId);
bool AudioManager_holdSound_8071778C(Audio::Manager* self, void* handle, u32 soundId);

// Owned .rodata (0x808A1F68..0x808A1FF0)
extern const f32 lbl_1_rodata_12848[16] = {
    0.0f, 500.0f, 1000.0f, 1500.0f,
    2000.0f, 2500.0f, 3000.0f, 3500.0f,
    4000.0f, 4500.0f, 5000.0f, 5500.0f,
    6000.0f, 6500.0f, 7000.0f, 30000.0f,
};
extern const u32 lbl_1_rodata_12888 = 0x00600000;
extern const char lbl_1_rodata_128B8[23];

struct _InitArg {
    void* f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    f32 f24[4];
    f32 f34[4];
    f32 f44[4];
    f32 f54;
    f32 f58;
    u32 f5C;
    u32 f60;
    u32 f64;
};

// 0x80716d68 (0x2CB) | Audio::Manager::OpenBRSAR
void AudioManager_openBRSAR(void*) {
    Audio::Manager* inst = sInstance__Q25Audio7Manager;
    ((_VC_0_A4_5_0_void*)inst)->call(lbl_1_rodata_128B8, 0, 1, 0);
}

} // extern "C"

namespace EGG {

struct IAudioMgr {
    virtual void initialize();
    virtual void calc();
    u8 pad04[4];
};

struct SoundHeapMgr {
    virtual void loadState();
    virtual void getCurrentLevel();
    virtual void saveState();
    u8 pad04[0xEC];
};

struct ArcPlayer {
    virtual ~ArcPlayer();
    u8 pad04[0x4C0];
    u8* soundArchivePlayer; // +0x4C4 (Manager + 0x5BC)
    u8 pad4C8[0xFC];
    u8 sound3DMgr[0x1D8];   // +0x5C4 (Manager + 0x6BC)
};

class ExpAudioMgr : public IAudioMgr, public SoundHeapMgr, public ArcPlayer {
public:
    ExpAudioMgr();
    virtual ~ExpAudioMgr();
};

} // namespace EGG

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

namespace Audio {

class Manager : public EGG::ExpAudioMgr {
public:
    class Disposer : public EGG::Disposer {
    public:
        Disposer() {}
        virtual void _vtable_anchor();
        virtual ~Disposer();
    };

    struct InplaceTag {};
    Manager();
    inline Manager(InplaceTag)
        : mDisposer()
        , m8A4(0)
        , m8A5(0)
        , m8A8(0x20)
        , m8AC(1)
        , m8B0(2)
        , m8B4(2000.0f)
        , m8B8(1700.0f / 3.0f)
        , m8BC(0.99f) {}
    virtual void initialize();
    virtual ~Manager();

    Disposer mDisposer; // 0x894
    u8 m8A4;
    u8 m8A5;
    u16 pad8A6;
    u32 m8A8;
    u32 m8AC;
    u32 m8B0;
    f32 m8B4;
    f32 m8B8;
    f32 m8BC;
};

// 0x80716d94 (0x98B) | Audio::Manager::Disposer::__dt
Manager::Disposer::~Disposer() {
    Manager* p = sInstance__Q25Audio7Manager;
    if (p != 0) {
        sInstance__Q25Audio7Manager = 0;
        if (p != 0) {
            ((_VC_0_80_2_0_void*)p)->call(1);
        }
    }
}

} // namespace Audio

extern "C" {

static inline void setFloats(Audio::Manager* p, f32 c, f32 b, f32 a) {
    p->m8B4 = a;
    p->m8B8 = b;
    p->m8BC = c;
}

// 0x80716e2c (0xE4B) | Audio::Manager::CreateInstance
Audio::Manager* AudioManager_createInstance() {
    if (sInstance__Q25Audio7Manager == 0) {
        sInstance__Q25Audio7Manager = new Audio::Manager(Audio::Manager::InplaceTag());
    }
    return sInstance__Q25Audio7Manager;
}

// 0x80716f10 (0x30B) | Audio::Manager::DestroyInstance
void fn_1_206B5C() {
    Audio::Manager* inst = sInstance__Q25Audio7Manager;
    if (inst != 0) {
        sInstance__Q25Audio7Manager = 0;
        if (inst != 0) {
            ((_VC_0_80_2_0_void*)inst)->call(1);
        }
    }
}

} // extern "C"

namespace Audio {

// 0x80716f44 (0xC0B) | Audio::Manager::__ct
Manager::Manager()
    : mDisposer()
    , m8A4(0)
    , m8A5(0)
    , m8A8(0x20)
    , m8AC(1)
    , m8B0(2)
    , m8B4(2000.0f)
    , m8B8(1700.0f / 3.0f)
    , m8BC(0.99f)
{
    sInstance__Q25Audio7Manager = this;
}

// 0x80717004 (0x100B) | Audio::Manager::__dt
Manager::~Manager() {
    destroyInstance__Q25Audio8GameHeapFv();
    AudioPlayersVolumeMgr_destroyInstance();
    SinglePlayer_destroyInstance();
    AudioSinglePlayerValuesMgr_destroyInstance();
    AudioStreamsMgr_destroyInstance();
    fn_1_2036B0();
    AudioReverbMgr_clear(lbl_1_bss_4C78);
    AudioReverbMgr_destroyInstance();
    destroyInstance__Q25Audio9RandomMgrFv();
    fn_1_357A28();
}

} // namespace Audio

extern "C" {

// 0x80717104 (0x4CB) | Audio::Manager::DestroyAudioInstances
void AudioManager_destroyAudioInstances() {
    destroyInstance__Q25Audio8GameHeapFv();
    AudioPlayersVolumeMgr_destroyInstance();
    SinglePlayer_destroyInstance();
    AudioSinglePlayerValuesMgr_destroyInstance();
    AudioStreamsMgr_destroyInstance();
    fn_1_2036B0();
    AudioReverbMgr_clear(lbl_1_bss_4C78);
    AudioReverbMgr_destroyInstance();
    destroyInstance__Q25Audio9RandomMgrFv();
    fn_1_357A28();
}

// 0x80717150 (0xFCB) | Audio::Manager::Init
void AudioManager_init(Audio::Manager* self, void* heap) {
    AudioManager_initSelf(self, heap);
    AudioEngine3D_createInstance();
    reinterpret_cast<nw4r::snd::Sound3DManager*>(self->sound3DMgr)->SetEngine(lbl_1_bss_4C38);
    AudioUtility_HBM_init(self, AudioManager_audioUtilityCallback, 0x12);
    AudioGameHeap_createInstance();
    AudioPlayersVolumeMgr_createInstance();
    SinglePlayer_createInstance();
    AudioSinglePlayerValuesMgr_createInstance();
    AudioStreamsMgr_createInstance();
    fn_1_203648();
    AudioReverbMgr_createInstance();
    AudioReverbMgr_disable(lbl_1_bss_4C78);
    AudioRandomMgr_createInstance();
    fn_1_357904();
    AudioGroupBankRequester_createInstance();
    AudioGroupBankRequester_requestLoad(lbl_1_bss_4FB0, 1, 0);
    AudioGroupBankRequester_processRequests(lbl_1_bss_4FB0);
    s32 mode = 0;
    nw4r::snd::detail::AxManager* ax = nw4r::snd::detail::AxManager::GetInstance();
    switch (ax->GetOutputMode()) {
        case 3:
            mode = 2;
            break;
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 1;
            break;
    }
    nw4r::snd::detail::SeqSound::WriteGlobalVariable(0, mode);
}

struct FxStorage {
    void* vtable;
    u8 body[0x30C];
};

static inline void destroyFx(FxStorage* fx) {
    fx->vtable = __vt__Q34nw4r3snd14FxReverbHiDpl2;
    nw4r::snd::FxReverbHiDpl2* base = reinterpret_cast<nw4r::snd::FxReverbHiDpl2*>(fx);
    base->Shutdown();
    base->Release();
}

// 0x8071724c (0x1D8B) | Audio::Manager::InitSelf
static const f32 sFx0[1] = { 0.02f };
static const f32 sFx1[1] = { 3.0f };
static const f32 sFx2[1] = { 0.6f };
static const f32 sFx3[1] = { 0.4f };
static const f32 sFx4[1] = { 0.1f };
static const f32 sFx5[1] = { 1.0f };
extern const f32 lbl_1_rodata_128B0[1] = { 0.0f };
static const f32 sFx7[1] = { 0.03f };
extern const char lbl_1_rodata_128B8[23] = "/sound/revo_kart.brsar";

void AudioManager_initSelf(Audio::Manager* self, void* heap) {
    FxStorage fxStorage;
    _InitArg arg;
    nw4r::snd::detail::FxReverbHiParam params;
    ExpAudioMgrArg_construct(&arg);
    arg.f1C = 0x600000u;
    arg.f00 = heap;
    arg.f08 = 4;
    arg.f0C = 0x17;
    arg.f18 = 3;
    arg.f20 = self->m8A8;
    arg.f58 = self->m8B8;
    arg.f24[0] = lbl_1_rodata_12848[self->m8AC];
    arg.f34[0] = lbl_1_rodata_12848[self->m8B0];
    arg.f44[0] = self->m8B4;
    for (s32 i = 1; i < 4; i++) {
        arg.f24[i] = arg.f24[0];
        arg.f34[i] = arg.f34[0];
        arg.f44[i] = arg.f44[0];
    }
    lbl_1_bss_4FC4 = self->m8B0;
    lbl_1_bss_4FC8 = self->m8AC;
    new (&fxStorage) nw4r::snd::FxReverbHiDpl2();
    params.preDelayTime = sFx0[0];
    params.fusedTime = sFx1[0];
    params.coloration = sFx2[0];
    params.damping = sFx3[0];
    params.crosstalk = sFx4[0];
    params.outGain = sFx5[0];
    params.earlyMode = 5;
    params.fusedMode = 0;
    params.earlyGain = lbl_1_rodata_128B0[0];
    params.fusedGain = sFx5[0];
    params.preDelayTimeMax = sFx7[0];
    reinterpret_cast<nw4r::snd::FxReverbHiDpl2*>(&fxStorage)->SetParam(params);
    u32 ret = reinterpret_cast<nw4r::snd::FxReverbHiDpl2*>(&fxStorage)->GetRequiredMemSize();
    destroyFx(&fxStorage);
    arg.f5C = ret;
    arg.f60 = 0;
    arg.f64 = 0;
    ((_VC_0_8_2_0_void*)self)->call(&arg);
    System::ResourceManager::getInstance()->tryRequestTask(AudioManager_openBRSAR, 0);
    System::ResourceManager::getInstance()->flush();
}

// 0x80717424 (0x7CB)
void* fn_1_207070(void* self, s32 flag) {
    if (self != 0) {
        *(void***)self = __vt__Q34nw4r3snd14FxReverbHiDpl2;
        ((_VC_0_10_1_0_void*)self)->call();
        ((_VC_0_20_1_0_void*)self)->call();
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x807174a0 (0x40B)
void* fn_1_2070EC(void* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}

// 0x807174e0 (0x40B)
void* fn_1_20712C(void* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}

// 0x80717520 (0x80B) | Audio::Manager::CreateAudioInstances
void* AudioManager_createAudioInstances(Audio::Manager* self) {
    AudioEngine3D_createInstance();
    reinterpret_cast<nw4r::snd::Sound3DManager*>(self->sound3DMgr)->SetEngine(lbl_1_bss_4C38);
    AudioUtility_HBM_init(self, AudioManager_audioUtilityCallback, 0x12);
    AudioGameHeap_createInstance();
    AudioPlayersVolumeMgr_createInstance();
    SinglePlayer_createInstance();
    AudioSinglePlayerValuesMgr_createInstance();
    AudioStreamsMgr_createInstance();
    fn_1_203648();
    AudioReverbMgr_createInstance();
    AudioReverbMgr_disable(lbl_1_bss_4C78);
    AudioRandomMgr_createInstance();
    return fn_1_357904();
}

// 0x807175a0 (0x9CB) | Audio::Manager::LoadControlsGroup
void AudioManager_loadControlsGroup() {
    AudioGroupBankRequester_createInstance();
    AudioGroupBankRequester_requestLoad(lbl_1_bss_4FB0, 1, 0);
    AudioGroupBankRequester_processRequests(lbl_1_bss_4FB0);
    s32 mode = 0;
    nw4r::snd::detail::AxManager* ax = nw4r::snd::detail::AxManager::GetInstance();
    switch (ax->GetOutputMode()) {
        case 3:
            mode = 2;
            break;
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 1;
            break;
    }
    nw4r::snd::detail::SeqSound::WriteGlobalVariable(0, mode);
}

// 0x8071763c (0x108B) | Audio::Manager::Calc
void AudioManager_calc(Audio::Manager* self) {
    u32 i;
    reinterpret_cast<EGG::SimpleAudioMgr*>(self)->EGG::SimpleAudioMgr::calc();
    fn_802137C8();
    u8 prev = self->m8A4;
    u8 cur = EGG::AsyncDvdStatus::sInstance->_51;
    if (cur != prev) {
        System::HomeMenuMgr* p = System::HomeMenuMgr::sInstance;
        u8 flag = (p != 0) ? (u8)p->mIsActive : 1;
        if (flag == 0) {
            for (i = 0; i < 0xB; i++) {
                Audio::Manager* mgr = sInstance__Q25Audio7Manager;
                void* pl = SoundArchivePlayer_GetSoundPlayer(mgr->soundArchivePlayer, i);
                SoundPlayer_PauseAllSound(pl, cur, 0);
            }
        }
    }
    self->m8A4 = cur;
    System::HomeMenuMgr* p2 = System::HomeMenuMgr::sInstance;
    u8 flag2 = (p2 != 0) ? (u8)p2->mIsActive : 1;
    if (flag2 == 0) {
        AudioPlayersVolumeMgr_calc(Audio::PlayersVolumeMgr::sInstance);
        Audio::RaceRSARPlayer* rsar = Audio::RaceRSARPlayer::sInstance;
        if (rsar != 0) {
            rsar->calc();
        }
    }
}

// 0x80717744 (0x48B) | Audio::Manager::StartSound
bool AudioManager_startSound_80717744(Audio::Manager* self, nw4r::snd::SoundHandle* handle, u32 soundId) {
    if (self->m8A5 == 1) {
        return false;
    }
    return reinterpret_cast<nw4r::snd::SoundStartable*>(self->soundArchivePlayer + 0xC)->detail_StartSound(handle, soundId, 0) == 0;
}

// 0x8071778c (0x48B) | Audio::Manager::HoldSound
bool AudioManager_holdSound_8071778C(Audio::Manager* self, void* handle, u32 soundId) {
    if (self->m8A5 == 1) {
        return false;
    }
    return SoundStartable_detail_HoldSound(self->soundArchivePlayer + 0xC, handle, soundId, 0) == 0;
}

extern void __dt__Q25Audio7ManagerFv();
extern void __dt__Q35Audio7Manager8DisposerFv();

void* __vt__Q25Audio7Manager[] = {
    0, 0,
    (void*)ExpAudioMgr_initialize,
    (void*)AudioManager_calc,
    0, 0,
    (void*)AudioManager_loadState_thunk,
    (void*)getCurrentLevel__Q23EGG12SoundHeapMgrFv,
    (void*)stateProc__Q23EGG12SoundHeapMgrFv,
    0, 0,
    (void*)AudioManager_destroy_thunk,
    (void*)AudioManager_openArchive_thunk,
    (void*)AudioManager_openDVDArchive_thunk,
    (void*)AudioManager_openNANDArchive_thunk,
    (void*)AudioManager_openMemoryArchive_thunk,
    (void*)AudioManager_setupMemoryArchive_thunk_80717C10,
    (void*)AudioManager_setupMemoryArchive_thunk_80717C18,
    (void*)AudioManager_closeArchive_thunk,
    (void*)AudioManager_loadGroup_thunk_80717BF0,
    (void*)AudioManager_loadGroup_thunk_80717BF8,
    (void*)AudioManager_loadGroup_thunk_80717C00,
    (void*)AudioManager_calc_thunk,
    (void*)AudioManager_startSound_thunk,
    (void*)AudioManager_startSound_80717B0C,
    (void*)AudioManager_startSound_80717B40,
    (void*)AudioManager_prepareSound_806F8D98,
    (void*)AudioManager_prepareSound_80717A68,
    (void*)AudioManager_prepareSound_80717A9C,
    (void*)AudioManager_holdSound_thunk,
    (void*)AudioManager_holdSound_807179C4,
    (void*)AudioManager_holdSound_807179F8,
    (void*)__dt__Q25Audio7ManagerFv,
    (void*)SimpleAudioMgr_openDVDArchive,
    (void*)SimpleAudioMgr_openNANDArchive,
    (void*)SimpleAudioMgr_openMemoryArchive,
    (void*)ExpAudioMgr_setupMemoryArchive_8021167C,
    (void*)ExpAudioMgr_closeArchive,
    (void*)SimpleAudioMgr_loadGroup_80213644,
    (void*)SimpleAudioMgr_loadGroup_8021364C,
    (void*)SimpleAudioMgr_loadGroup_80213654,
    (void*)ExpAudioMgr_openArchive,
    (void*)AudioManager_setupMemoryArchive,
    (void*)AudioManager_loadState,
    (void*)AudioManager_startSound_80717744,
    (void*)AudioManager_holdSound_8071778C,
};

void* __vt__Q35Audio7Manager8Disposer[] = {
    0, 0,
    (void*)__dt__Q35Audio7Manager8DisposerFv,
    0,
};

} // extern "C"
