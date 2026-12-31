#include <rk_types.h>
#include <egg/audio/eggAudioMgr.hpp>
#include <egg/core/eggDisposer.hpp>
#include <nw4r/ut/utList.hpp>
#include <nw4r/ut/ut_LinkList.hpp>
#include <system/GhostFile.hpp>

extern "C" void DetachSound__Q34nw4r3snd11SoundHandleFv(void* self);
extern "C" void* __ct__Q23EGG8DisposerFv(void* self);
extern "C" void* __dt__Q23EGG8DisposerFv(void* self, s32 flag);
extern "C" void __dl__FPv(void* p);
extern "C" void __destroy_arr(void* arr, void* dtor, u32 size, u32 count);
extern "C" void __dt__Q23EGG8Vector3fFv(void* self, s32 flag);
extern "C" void AudioItemAlterationMgr_createInstance();
extern "C" void AudioSoundTriggerMgr_createInstance();
extern "C" void AudioRaceAmbienceMgr_createInstance();
extern "C" void AudioEchoMgr_createInstance();
extern "C" void AudioItemWarningMgr_createInstance();
extern "C" void AudioRaceAmbienceMgr_destroyInstance();
extern "C" void AudioSoundTriggerMgr_destroyInstance();
extern "C" void AudioItemAlterationMgr_destroyInstance();
extern "C" void AudioEchoMgr_destroyInstance();
extern "C" void AudioItemWarningMgr_destroyInstance();
extern "C" void __ct__Q23EGG10AudioTrackFv(void* self);
extern "C" void Sound3DListener_ResetMatrix(void* listener);
extern "C" u8 lbl_1_data_1640C[];
extern "C" u8 lbl_1_data_16610[];
extern "C" const char lbl_1_data_1643C[];
extern "C" const char lbl_1_data_16418[];
extern "C" u8* spInstance__Q26System10RaceConfig;
extern "C" u8* sInstance__Q25Audio7Manager;
extern "C" u8* lbl_1_bss_5118;
extern "C" u32 __nw__FUl(u32 size);
extern "C" u32 __ct__Q25Audio7RaceMgrFv(u32 self);

extern "C" void* AudioRaceMgr_disposer__dt(void* self, s32 flag);
extern "C" void AudioRaceMgr_destroyInstance();
extern "C" void* AudioRaceMgr_destroy(void* self, s32 flag);

namespace EGG {
struct Vector3f {
    f32 x, y, z;
    Vector3f();
    ~Vector3f();
};
} // namespace EGG

struct SoundHandle {
    u32 _0;
    SoundHandle() : _0(0) {}
    void detach() {
        DetachSound__Q34nw4r3snd11SoundHandleFv(this);
    }
};

struct SoundHandleDtor {
    u32 _0;
    ~SoundHandleDtor() {
        DetachSound__Q34nw4r3snd11SoundHandleFv(this);
    }
};

struct RaceMgr {
    u8 pad[0x2c];
    SoundHandleDtor handle2c;
    u8 pad2[0x144 - 0x30];
    u8 vecs[0x30];
};

static inline void destroyRaceMgrMembers(RaceMgr* mgr) {
    AudioRaceAmbienceMgr_destroyInstance();
    AudioSoundTriggerMgr_destroyInstance();
    AudioItemAlterationMgr_destroyInstance();
    AudioEchoMgr_destroyInstance();
    AudioItemWarningMgr_destroyInstance();
    __destroy_arr(mgr->vecs, (void*)__dt__Q23EGG8Vector3fFv, 0xc, 4);
    mgr->handle2c.~SoundHandleDtor();
}

// 0x80710340 (0x190) | Audio::RaceMgr::Disposer__dt
extern "C" void* AudioRaceMgr_disposer__dt(void* self, s32 flag) {
    void* obj = self;
    s32 f = flag;
    if (obj != 0) {
        *(void**)obj = lbl_1_data_1640C;
        RaceMgr* inst = (RaceMgr*)lbl_1_bss_5118;
        if (inst != 0) {
            lbl_1_bss_5118 = 0;
            if (inst != 0) {
                destroyRaceMgrMembers(inst);
                if (inst != 0) {
                    *(void**)inst = lbl_1_data_1640C;
                    RaceMgr* inst2 = (RaceMgr*)lbl_1_bss_5118;
                    if (inst2 != 0) {
                        lbl_1_bss_5118 = 0;
                        if (inst2 != 0) {
                            destroyRaceMgrMembers(inst2);
                            if (inst2 != 0) {
                                *(void**)inst2 = lbl_1_data_1640C;
                                RaceMgr* inst3 = (RaceMgr*)lbl_1_bss_5118;
                                if (inst3 != 0) {
                                    lbl_1_bss_5118 = 0;
                                    AudioRaceMgr_destroy(inst3, 1);
                                }
                                __dt__Q23EGG8DisposerFv(inst2, 0);
                            }
                            __dl__FPv(inst2);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(inst, 0);
                }
                __dl__FPv(inst);
            }
        }
        __dt__Q23EGG8DisposerFv(obj, 0);
        if (f > 0)
            __dl__FPv(obj);
    }
    return obj;
}

// 0x807104d0 (0x50) | Audio::RaceMgr::CreateInstance
extern "C" u32 SndThing_createInstance() {
    u32 p = (u32)lbl_1_bss_5118;
    if (p == 0) {
        p = __nw__FUl(0x178);
        if (p != 0)
            p = __ct__Q25Audio7RaceMgrFv(p);
        lbl_1_bss_5118 = (u8*)p;
    }
    return (u32)lbl_1_bss_5118;
}

// 0x80710520 (0x144) | Audio::RaceMgr::DestroyInstance
extern "C" void AudioRaceMgr_destroyInstance() {
    RaceMgr* inst = (RaceMgr*)lbl_1_bss_5118;
    if (inst != 0) {
        lbl_1_bss_5118 = 0;
        if (inst != 0) {
            destroyRaceMgrMembers(inst);
            if (inst != 0) {
                *(void**)inst = lbl_1_data_1640C;
                RaceMgr* inst2 = (RaceMgr*)lbl_1_bss_5118;
                if (inst2 != 0) {
                    lbl_1_bss_5118 = 0;
                    if (inst2 != 0) {
                        destroyRaceMgrMembers(inst2);
                        if (inst2 != 0) {
                            *(void**)inst2 = lbl_1_data_1640C;
                            RaceMgr* inst3 = (RaceMgr*)lbl_1_bss_5118;
                            if (inst3 != 0) {
                                lbl_1_bss_5118 = 0;
                                AudioRaceMgr_destroy(inst3, 1);
                            }
                            __dt__Q23EGG8DisposerFv(inst2, 0);
                        }
                        __dl__FPv(inst2);
                    }
                }
                __dt__Q23EGG8DisposerFv(inst, 0);
            }
            __dl__FPv(inst);
        }
    }
}

// 0x80710664 (0x24) | Audio::RaceMgr::ActorHolder::Compare
extern "C" u32 AudioActorHolder_compare(u8* self, u8* arg1) {
    f32 fv0 = *(f32*)(self + 4);
    f32 fv1 = *(f32*)(arg1 + 4);
    if (fv0 < fv1)
        return 0xFFFFFFFF;
    return fv0 > fv1;
}

struct AudioTrackCtor {
    u32 m00, m04;
    void* vt;
    u8 pad0C[0x10];
    AudioTrackCtor() {
        __ct__Q23EGG10AudioTrackFv(this);
        vt = lbl_1_data_16610;
    }
};

struct Sound3DListener {
    u8 pad00[0x50];
    nw4r::ut::LinkListNode mNode;
    void ResetMatrix() {
        Sound3DListener_ResetMatrix(this);
    }
};

template <typename T, int Ofs>
class AudioLinkList : public nw4r::ut::detail::LinkListImpl {
public:
    class Iterator {
        friend class AudioLinkList;
        LinkListImpl::Iterator mIt;

    public:
        explicit Iterator(LinkListImpl::Iterator it) : mIt(it) {}
    };

    Iterator GetEndIter() {
        return Iterator(LinkListImpl::GetEndIter());
    }

    static nw4r::ut::LinkListNode* GetNodeFromPointer(T* p) {
        if (p == 0)
            Panic(lbl_1_data_1643C, 0x233, lbl_1_data_16418);
        return reinterpret_cast<nw4r::ut::LinkListNode*>(reinterpret_cast<char*>(p) + Ofs);
    }

    void Erase(T* pElem) {
        LinkListImpl::Erase(GetNodeFromPointer(pElem));
    }

    void Insert(Iterator it, T* pElem) {
        LinkListImpl::Insert(it.mIt, GetNodeFromPointer(pElem));
    }
};

struct RaceConfigStub {
    u8 pad00[0x25];
    u8 mHudCount;
    u8 mLocalCount;
};

struct Audio3DMgrBase {
    u8 pad00[0x0C];
    AudioLinkList<Sound3DListener, 0x50> mList;
    u8 pad18[0x10];
    Sound3DListener mListeners[4];
    u32 pad188;
    u32 mListenerCount;

    void setListenerCount(s32 count) {
        for (s32 i = 0; i < 4; i++) {
            if (mList.GetSize() == 0)
                break;
            mList.Erase(&mListeners[i]);
        }
        s32 j = 0;
        if (count > 0) {
            AudioLinkList<Sound3DListener, 0x50>::Iterator it = mList.GetEndIter();
            for (; j < count; j++)
                mList.Insert(it, &mListeners[j]);
        }
        mListenerCount = count;
    }
};

struct AudioManagerReal : public EGG::SimpleAudioMgr, public Audio3DMgrBase {
    void resetListeners() {
        for (s32 i = 0; i < 4; i++)
            mListeners[i].ResetMatrix();
    }
};

struct DispBase {
    void* vt;
    u32 d[3];
    DispBase() {
        __ct__Q23EGG8DisposerFv(this);
        vt = lbl_1_data_1640C;
    }
};

namespace Audio {
struct RaceMgr : public DispBase {
    u32 m10, m14, m18[4];
    u8 m28;
    SoundHandle m2C;
    System::Time m30;
    u8 pad3C[0x10];
    u8 m4C, m4D, m4E, m4F;
    s16 m50;
    AudioTrackCtor m54;
    u8 m70, m71;
    s32 m74;
    nw4r::ut::List m78;
    u8 m84[0xC0];
    EGG::Vector3f mPos[4];
    u8 m174, m175, m176;

    RaceMgr();
};

// 0x80710688 (0x220) | Audio::RaceMgr::RaceMgr
RaceMgr::RaceMgr()
    : DispBase(), m2C(), m30(), m50(-1), m54(), m70(0), m71(0), m74(1), m174(1), m175(0), m176(1) {
    AudioItemAlterationMgr_createInstance();
    AudioSoundTriggerMgr_createInstance();
    AudioRaceAmbienceMgr_createInstance();
    AudioEchoMgr_createInstance();
    AudioItemWarningMgr_createInstance();
    nw4r::ut::List_Init(&m78, 0x14);
    m4C = 0;
    RaceConfigStub* rc = (RaceConfigStub*)spInstance__Q26System10RaceConfig;
    if (rc != 0) {
        m4C = rc->mHudCount;
        if (m4C == 4 && rc->mLocalCount == 3)
            m4C = 3;
    }
    m4D = 0;
    ((AudioManagerReal*)sInstance__Q25Audio7Manager)->resetListeners();
    ((AudioManagerReal*)sInstance__Q25Audio7Manager)->setListenerCount(m4C);
    for (s32 i = 0; i < 4; i++)
        m18[i] = 0;
    m28 = 0;
}
} // namespace Audio

// 0x807108a8 (0x40)
extern "C" void* fn_1_2004F4(u8* self, s32 flag) {
    if (self != 0 && flag > 0)
        __dl__FPv(self);
    return self;
}

// 0x807108e8 (0x118) | Audio::RaceMgr::__dt
extern "C" void* AudioRaceMgr_destroy(void* self, s32 flag) {
    void* obj = self;
    s32 f = flag;
    if (obj != 0) {
        destroyRaceMgrMembers((RaceMgr*)obj);
        if (obj != 0) {
            *(void**)obj = lbl_1_data_1640C;
            RaceMgr* inst = (RaceMgr*)lbl_1_bss_5118;
            if (inst != 0) {
                lbl_1_bss_5118 = 0;
                if (inst != 0) {
                    destroyRaceMgrMembers(inst);
                    AudioRaceMgr_disposer__dt(inst, -1);
                    __dl__FPv(inst);
                }
            }
            __dt__Q23EGG8DisposerFv(obj, 0);
        }
        if (f > 0)
            __dl__FPv(obj);
    }
    return obj;
}
