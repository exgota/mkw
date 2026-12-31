#define NW4R_DEFINE_STRONG_DISPOSECALLBACK_DTOR
#define NW4R_DEFINE_STRONG_LINKLISTNODE_DTOR

#include <nw4r/snd.h>
#include <nw4r/ut.h>

namespace nw4r {
namespace snd {
namespace detail {

DisposeCallback::~DisposeCallback() {}

} // namespace detail
} // namespace snd

namespace ut {

LinkListNode::~LinkListNode() {}

} // namespace ut

namespace snd {

void emitLinkListCtors(
    detail::SoundInstanceManager<detail::SeqSound>* pSeq,
    detail::SoundInstanceManager<detail::StrmSound>* pStrm,
    detail::SoundInstanceManager<detail::WaveSound>* pWave) {
    pSeq->SortPriorityList();
    pStrm->SortPriorityList();
    pWave->SortPriorityList();
}

SoundArchivePlayer::~SoundArchivePlayer() {
    detail::DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(
        this);
}

} // namespace snd
} // namespace nw4r

namespace nw4r {
namespace snd {

bool SoundArchivePlayer::IsAvailable() const {
    if (mSoundArchive == NULL) {
        return false;
    }

    return mSoundArchive->IsAvailable();
}

bool SoundArchivePlayer::Setup(const SoundArchive* pArchive, void* pMramBuffer,
                               u32 mramBufferSize, void* pStrmBuffer,
                               u32 strmBufferSize) {
    if (!SoundSystem::IsInitializedSoundSystem()) {
        return false;
    }

    if (!SetupMram(pArchive, pMramBuffer, mramBufferSize)) {
        return false;
    }

    if (!SetupStrmBuffer(pArchive, pStrmBuffer, strmBufferSize)) {
        return false;
    }

    mSeqTrackAllocator = &mMmlSeqTrackAllocator;
    return true;
}

void SoundArchivePlayer::Shutdown() {
    mSoundArchive = NULL;
    mGroupTable = NULL;
    mFileManager = NULL;
    mSeqTrackAllocator = NULL;

    for (int i = 0; i < mSoundPlayerCount; i++) {
        mSoundPlayers[i].~SoundPlayer();
    }

    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;

    mSeqSoundInstanceManager.Destroy(mSetupBufferAddress, mSetupBufferSize);
    mStrmSoundInstanceManager.Destroy(mSetupBufferAddress, mSetupBufferSize);
    mWaveSoundInstanceManager.Destroy(mSetupBufferAddress, mSetupBufferSize);
    mMmlSeqTrackAllocator.Destroy(mSetupBufferAddress, mSetupBufferSize);

    mStrmBufferPool.Shutdown();
    mSetupBufferAddress = NULL;
    mSetupBufferSize = 0;
}

u32 SoundArchivePlayer::GetRequiredMemSize(const SoundArchive* pArchive) {
    u32 size = 0;

    u32 playerCount = pArchive->GetPlayerCount();
    size += ut::RoundUp(playerCount * sizeof(SoundPlayer), 4);

    for (u32 i = 0; i < playerCount; i++) {
        SoundArchive::PlayerInfo info;
        if (!pArchive->ReadPlayerInfo(i, &info)) {
            continue;
        }

        for (int j = 0; j < info.playableSoundCount; j++) {
            if (info.heapSize == 0) {
                continue;
            }

            size += ut::RoundUp(sizeof(detail::PlayerHeap), 4);
            size = ut::RoundUp(size, 32);
            size += ut::RoundUp(info.heapSize, 4);
        }
    }

    // clang-format off
    size += ut::RoundUp(
        pArchive->GetGroupCount() * sizeof(Group) + (sizeof(GroupTable) - sizeof(Group)), 4);
    // clang-format on

    SoundArchive::SoundArchivePlayerInfo info;
    if (pArchive->ReadSoundArchivePlayerInfo(&info)) {
        // clang-format off
        size += ut::RoundUp(info.seqSoundCount  * sizeof(detail::SeqSound),    4);
        size += ut::RoundUp(info.strmSoundCount * sizeof(detail::StrmSound),   4);
        size += ut::RoundUp(info.waveSoundCount * sizeof(detail::WaveSound),   4);
        size += ut::RoundUp(info.seqTrackCount  * sizeof(detail::MmlSeqTrack), 4);
        // clang-format on
    }

    return size;
}

u32 SoundArchivePlayer::GetRequiredStrmBufferSize(
    const SoundArchive* pArchive) {
    int strmChannels = 0;

    SoundArchive::SoundArchivePlayerInfo info;
    if (pArchive->ReadSoundArchivePlayerInfo(&info)) {
        strmChannels = info.strmChannelCount;
    }

    // TODO(kiwi) How is this calculated?
    return strmChannels * 0xA000;
}

bool SoundArchivePlayer::SetupMram(const SoundArchive* pArchive, void* pBuffer,
                                   u32 bufferSize) {
    void* pEndPtr = static_cast<u8*>(pBuffer) + bufferSize;
    void* pPtr = pBuffer;

    if (!SetupSoundPlayer(pArchive, &pPtr, pEndPtr)) {
        return false;
    }

    if (!CreateGroupAddressTable(pArchive, &pPtr, pEndPtr)) {
        return false;
    }

    SoundArchive::SoundArchivePlayerInfo info;
    if (pArchive->ReadSoundArchivePlayerInfo(&info)) {
        if (!SetupSeqSound(pArchive, info.seqSoundCount, &pPtr, pEndPtr)) {
            return false;
        }

        if (!SetupStrmSound(pArchive, info.strmSoundCount, &pPtr, pEndPtr)) {
            return false;
        }

        if (!SetupWaveSound(pArchive, info.waveSoundCount, &pPtr, pEndPtr)) {
            return false;
        }

        if (!SetupSeqTrack(pArchive, info.seqTrackCount, &pPtr, pEndPtr)) {
            return false;
        }
    }

    mSoundArchive = pArchive;
    mSetupBufferAddress = pBuffer;
    mSetupBufferSize = bufferSize;

    return true;
}


__declspec(noinline) detail::PlayerHeap* SoundArchivePlayer::CreatePlayerHeap(void** ppBuffer,
                                                         void* pEnd,
                                                         u32 bufferSize) {
    void* pHeapBuffer = *ppBuffer;
    void* pHeapEnd = ut::RoundUp(
        ut::AddOffsetToPtr(pHeapBuffer, sizeof(detail::PlayerHeap)), 4);

    if (ut::ComparePtr(pHeapEnd, pEnd) > 0) {
        return NULL;
    }

    *ppBuffer = pHeapEnd;
    detail::PlayerHeap* pHeap = new (pHeapBuffer) detail::PlayerHeap();

    void* pBuf = ut::RoundUp(*ppBuffer, 32);
    *ppBuffer = pBuf;

    void* pBufEnd = ut::RoundUp(ut::AddOffsetToPtr(pBuf, bufferSize), 4);
    if (ut::ComparePtr(pBufEnd, pEnd) > 0) {
        return NULL;
    }

    *ppBuffer = pBufEnd;

    if (!pHeap->Create(pBuf, bufferSize)) {
        return NULL;
    }

    return pHeap;
}


extern "C" void SoundPlayer_SetPlayableSound(SoundPlayer*, int);

bool SoundArchivePlayer::SetupSoundPlayer(const SoundArchive* pArchive,
                                          void** ppBuffer, void* pEnd) {
    u32 playerCount = pArchive->GetPlayerCount();
    u32 requireSize = playerCount * sizeof(SoundPlayer);

    void* pPlayerEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pPlayerEnd, pEnd) > 0) {
        return false;
    }

    void* pPlayerBuffer = *ppBuffer;
    *ppBuffer = pPlayerEnd;

    mSoundPlayers = static_cast<SoundPlayer*>(pPlayerBuffer);
    mSoundPlayerCount = playerCount;

    u8* pPtr = static_cast<u8*>(pPlayerBuffer);

    for (u32 i = 0; i < playerCount; i++, pPtr += sizeof(SoundPlayer)) {
        SoundPlayer* pPlayer = new (pPtr) SoundPlayer;

        SoundArchive::PlayerInfo info;
        if (!pArchive->ReadPlayerInfo(i, &info)) {
            continue;
        }

        SoundPlayer_SetPlayableSound(pPlayer, info.playableSoundCount);

        if (info.heapSize == 0) {
            continue;
        }

        for (int j = 0; j < info.playableSoundCount; j++) {
            detail::PlayerHeap* pHeap =
                CreatePlayerHeap(ppBuffer, pEnd, info.heapSize);

            if (pHeap == NULL) {
                return false;
            }

            pPlayer->detail_AppendPlayerHeap(pHeap);
        }

        pPlayer->detail_SetPlayableSoundLimit(info.playableSoundCount);
    }

    return true;
}


inline bool SoundArchivePlayer::CreateGroupAddressTable(const SoundArchive* pArchive,
                                                 void** ppBuffer, void* pEnd) {
    // clang-format off
    u32 requireSize = 
        pArchive->GetGroupCount() * sizeof(Group) + (sizeof(GroupTable) - sizeof(Group));
    // clang-format on

    void* pTableEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pTableEnd, pEnd) > 0) {
        return false;
    }

    mGroupTable = static_cast<GroupTable*>(*ppBuffer);
    *ppBuffer = pTableEnd;

    mGroupTable->count = pArchive->GetGroupCount();

    for (int i = 0; i < mGroupTable->count; i++) {
        mGroupTable->items[i].address = NULL;
        mGroupTable->items[i].waveDataAddress = NULL;
    }

    return true;
}

inline bool SoundArchivePlayer::SetupSeqSound(const SoundArchive* pArchive, int sounds,
                                       void** ppBuffer, void* pEnd) {
#pragma unused(pArchive)

    u32 requireSize = sounds * sizeof(detail::SeqSound);

    void* pSoundEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pSoundEnd, pEnd) > 0) {
        return false;
    }

    mSeqSoundInstanceManager.Create(*ppBuffer, requireSize);
    *ppBuffer = pSoundEnd;

    return true;
}

inline bool SoundArchivePlayer::SetupWaveSound(const SoundArchive* pArchive,
                                        int sounds, void** ppBuffer,
                                        void* pEnd) {
#pragma unused(pArchive)

    u32 requireSize = sounds * sizeof(detail::WaveSound);

    void* pSoundEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pSoundEnd, pEnd) > 0) {
        return false;
    }

    mWaveSoundInstanceManager.Create(*ppBuffer, requireSize);
    *ppBuffer = pSoundEnd;

    return true;
}

inline bool SoundArchivePlayer::SetupStrmSound(const SoundArchive* pArchive,
                                        int sounds, void** ppBuffer,
                                        void* pEnd) {
#pragma unused(pArchive)

    u32 requireSize = sounds * sizeof(detail::StrmSound);

    void* pSoundEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pSoundEnd, pEnd) > 0) {
        return false;
    }

    mStrmSoundInstanceManager.Create(*ppBuffer, requireSize);
    *ppBuffer = pSoundEnd;

    return true;
}

inline bool SoundArchivePlayer::SetupSeqTrack(const SoundArchive* pArchive, int tracks,
                                       void** ppBuffer, void* pEnd) {
#pragma unused(pArchive)

    u32 requireSize = tracks * sizeof(detail::MmlSeqTrack);

    void* pTrackEnd =
        ut::RoundUp(ut::AddOffsetToPtr(*ppBuffer, requireSize), 4);

    if (ut::ComparePtr(pTrackEnd, pEnd) > 0) {
        return false;
    }

    mMmlSeqTrackAllocator.Create(*ppBuffer, requireSize);
    *ppBuffer = pTrackEnd;

    return true;
}

inline bool SoundArchivePlayer::SetupStrmBuffer(const SoundArchive* pArchive,
                                         void* pBuffer, u32 bufferSize) {
    if (bufferSize < GetRequiredStrmBufferSize(pArchive)) {
        return false;
    }

    int strmChannels = 0;

    SoundArchive::SoundArchivePlayerInfo info;
    if (pArchive->ReadSoundArchivePlayerInfo(&info)) {
        strmChannels = info.strmChannelCount;
    }

    mStrmBufferPool.Setup(pBuffer, bufferSize, strmChannels);
    return true;
}


void SoundArchivePlayer::Update() {
    for (u32 i = 0; i < mSoundPlayerCount; i++) {
        GetSoundPlayer(i).Update();
    }

    mSeqSoundInstanceManager.SortPriorityList();
    mStrmSoundInstanceManager.SortPriorityList();
    mWaveSoundInstanceManager.SortPriorityList();
}

const SoundArchive& SoundArchivePlayer::GetSoundArchive() const {
    return *mSoundArchive;
}

inline SoundPlayer& SoundArchivePlayer::GetSoundPlayer(u32 idx) {
    return mSoundPlayers[idx];
}

extern "C" SoundPlayer* SoundArchivePlayer_GetSoundPlayer(SoundArchivePlayer* self, u32 idx) {
    return &self->GetSoundPlayer(idx);
}


} // namespace snd
} // namespace nw4r

namespace nw4r {
namespace snd {

inline const void* SoundArchivePlayer::GetGroupAddress(u32 id) const {
    if (mGroupTable == NULL) {
        return NULL;
    }

    if (id >= mGroupTable->count) {
        return NULL;
    }

    return mGroupTable->items[id].address;
}

struct SoundArchivePlayerAccess {
    static bool IsAvailable(const SoundArchivePlayer& self) {
        if (self.mSoundArchive == NULL) {
            return false;
        }
        return self.mSoundArchive->IsAvailable();
    }
    static const SoundArchive& GetSoundArchive(const SoundArchivePlayer& self) {
        return *self.mSoundArchive;
    }
    static SoundPlayer& GetSoundPlayer(SoundArchivePlayer& self, u32 idx) {
        return self.mSoundPlayers[idx];
    }
    static SoundArchivePlayer_FileManager* GetFileManager(const SoundArchivePlayer& self) {
        return self.mFileManager;
    }
    static const SoundArchive* GetArchive(const SoundArchivePlayer& self) {
        return self.mSoundArchive;
    }
    static detail::SeqTrackAllocator* GetSeqTrackAllocator(const SoundArchivePlayer& self) {
        return self.mSeqTrackAllocator;
    }
    static SoundArchivePlayer::SeqNoteOnCallback* GetSeqCallback(SoundArchivePlayer& self) {
        return &self.mSeqCallback;
    }
    static SoundArchivePlayer::WsdCallback* GetWsdCallback(SoundArchivePlayer& self) {
        return &self.mWsdCallback;
    }
    static detail::StrmBufferPool* GetStrmBufferPool(SoundArchivePlayer& self) {
        return &self.mStrmBufferPool;
    }
    static detail::SoundInstanceManager<detail::SeqSound>& GetSeqManager(SoundArchivePlayer& self) {
        return self.mSeqSoundInstanceManager;
    }
    static detail::SoundInstanceManager<detail::StrmSound>& GetStrmManager(SoundArchivePlayer& self) {
        return self.mStrmSoundInstanceManager;
    }
    static detail::SoundInstanceManager<detail::WaveSound>& GetWaveManager(SoundArchivePlayer& self) {
        return self.mWaveSoundInstanceManager;
    }
    static SoundArchivePlayer_FileManager* GetFileManager(const SoundArchivePlayer* self) { return self->mFileManager; }
    static const SoundArchive* GetArchive(const SoundArchivePlayer* self) { return self->mSoundArchive; }
    static inline detail::SeqSound* AllocSeqSound(SoundArchivePlayer* self, int prio, int amb, detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id);
    static inline detail::StrmSound* AllocStrmSound(SoundArchivePlayer* self, int prio, int amb, detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id);
    static inline detail::WaveSound* AllocWaveSound(SoundArchivePlayer* self, int prio, int amb, detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id);
};

extern "C" const void* SoundArchivePlayer_detailGetFileAddress(const SoundArchivePlayer* __restrict self, u32 id) {
    if (SoundArchivePlayerAccess::GetFileManager(self) != NULL) {
        const void* pAddr = SoundArchivePlayerAccess::GetFileManager(self)->GetFileAddress(id);
        if (pAddr != NULL) {
            return pAddr;
        }
    }

    const void* pAddr = SoundArchivePlayerAccess::GetArchive(self)->detail_GetFileAddress(id);
    if (pAddr != NULL) {
        return pAddr;
    }

    SoundArchive::FileInfo file;
    if (!SoundArchivePlayerAccess::GetArchive(self)->detail_ReadFileInfo(id, &file)) {
        return NULL;
    }

    for (unsigned int i = 0; i < file.filePosCount; i++) {
        SoundArchive::FilePos pos;
        if (!SoundArchivePlayerAccess::GetArchive(self)->detail_ReadFilePos(id, i, &pos)) {
            continue;
        }

        const void* pGroup = self->GetGroupAddress(pos.groupId);
        if (pGroup == NULL) {
            continue;
        }

        SoundArchive::GroupItemInfo item;
        if (SoundArchivePlayerAccess::GetArchive(self)->detail_ReadGroupItemInfo(pos.groupId, pos.index,
                                                                                 &item)) {
            return static_cast<const u8*>(pGroup) + item.offset;
        }
    }

    return NULL;
}

} // namespace snd
} // namespace nw4r

namespace nw4r {
namespace snd {

const void* SoundArchivePlayer::detail_GetFileWaveDataAddress(u32 id) const {
    const void* pAddr = mSoundArchive->detail_GetWaveDataFileAddress(id);
    if (pAddr != NULL) {
        return pAddr;
    }

    if (mFileManager != NULL) {
        const void* pAddr = mFileManager->GetFileWaveDataAddress(id);
        if (pAddr != NULL) {
            return pAddr;
        }
    }

    SoundArchive::FileInfo file;
    if (!mSoundArchive->detail_ReadFileInfo(id, &file)) {
        return NULL;
    }

    for (unsigned int i = 0; i < file.filePosCount; i++) {
        SoundArchive::FilePos pos;
        if (!mSoundArchive->detail_ReadFilePos(id, i, &pos)) {
            continue;
        }

        const void* pGroup = GetGroupWaveDataAddress(pos.groupId);
        if (pGroup == NULL) {
            continue;
        }

        SoundArchive::GroupItemInfo item;
        if (mSoundArchive->detail_ReadGroupItemInfo(pos.groupId, pos.index,
                                                    &item)) {
            return static_cast<const u8*>(pGroup) + item.waveDataOffset;
        }
    }

    return NULL;
}


inline void SoundArchivePlayer::SetGroupAddress(u32 id, const void* pAddr) {
    if (mGroupTable == NULL) {
        return;
    }

    // @bug Index not validated
    mGroupTable->items[id].address = pAddr;
}

inline const void* SoundArchivePlayer::GetGroupWaveDataAddress(u32 id) const {
    if (mGroupTable == NULL) {
        return NULL;
    }

    if (id >= mGroupTable->count) {
        return NULL;
    }

    return mGroupTable->items[id].waveDataAddress;
}

inline void SoundArchivePlayer::SetGroupWaveDataAddress(u32 id, const void* pAddr) {
    if (mGroupTable == NULL) {
        return;
    }

    // @bug Index not validated
    mGroupTable->items[id].waveDataAddress = pAddr;
}

struct MkwSoundInfo {
    u32 fileId;
    u32 playerId;
    int actorPlayerId;
    int playerPriority;
    int volume;
    int remoteFilter;
    detail::PanMode panMode;
    detail::PanCurve panCurve;
};

struct MkwStrmSoundInfo {
    u32 startPosition;
    u16 allocChannelCount;
    u16 allocTrackFlag;
};

struct MkwStartInfo {
    u32 enableFlag;
    SoundStartable::StartInfo::StartOffsetType startOffsetType;
    int startOffset;
    u32 playerId;
    int playerPriority;
    int actorPlayerId;
    const void* seqDataAddress;
    const char* startLocationLabel;
};

struct MkwSoundActor {
    u8 pad[0x8];
    u8 mActorPlayer[4][0x10];
    detail::ExternalSoundPlayer* detail_GetActorPlayer(int id) {
        if (id < 0 || 4 <= id) {
            return NULL;
        }
        return reinterpret_cast<detail::ExternalSoundPlayer*>(mActorPlayer[id]);
    }
};

struct MkwBasicSoundVtable {
    virtual void v0();
    virtual void v1();
    virtual void Shutdown();
};

extern "C" {
int BasicSound_GetAmbientPriority(const detail::BasicSound::AmbientArgInfo*, u32);
void BasicSound_SetAmbientInfo(detail::BasicSound*, const detail::BasicSound::AmbientArgInfo*);
void BasicSound_SetPlayerPriority(detail::BasicSound*, int);
void BasicSound_SetInitialVolume(detail::BasicSound*, f32);
void Stop__Q44nw4r3snd6detail10BasicSoundFi(detail::BasicSound*, int);
void SetRemoteFilter__Q44nw4r3snd6detail10BasicSoundFi(detail::BasicSound*, int);
void SetPanMode__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd7PanMode(detail::BasicSound*, detail::PanMode);
void SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(detail::BasicSound*, detail::PanCurve);
void AttachSoundActor__Q44nw4r3snd6detail10BasicSoundFPQ34nw4r3snd10SoundActor(
    detail::BasicSound*, MkwSoundActor*);
bool detail_CanPlaySound__Q34nw4r3snd11SoundPlayerFi(SoundPlayer*, int);
bool detail_AppendSound__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10BasicSound(
    SoundPlayer*, detail::BasicSound*);
void detail_AllocPlayerHeap__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10BasicSound(
    SoundPlayer*, detail::BasicSound*);
bool detail_CanPlaySound__Q44nw4r3snd6detail19ExternalSoundPlayerFi(
    detail::ExternalSoundPlayer*, int);
bool AppendSound__Q44nw4r3snd6detail19ExternalSoundPlayerFPQ44nw4r3snd6detail10BasicSound(
    detail::ExternalSoundPlayer*, detail::BasicSound*);
detail::WaveSound* WaveSound_construct(void*, detail::SoundInstanceManager<detail::WaveSound>*, int, int);
bool WaveSound_Prepare(detail::WaveSound*, const void*, s32, detail::WsdPlayer::StartOffsetType, s32,
                       const detail::WsdPlayer::WsdCallback*, u32);
void WaveSound_SetChannelPriority(detail::WaveSound*, int);
void WaveSound_SetReleasePriorityFix(detail::WaveSound*, bool);
bool ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
    const SoundArchive*, u32, MkwSoundInfo*);
bool ReadSeqSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(
    const SoundArchive*, u32, SoundArchive::SeqSoundInfo*);
bool detail_ReadStrmSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(
    const SoundArchive*, u32, MkwStrmSoundInfo*);
bool ReadBankInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8BankInfo(
    const SoundArchive*, u32, SoundArchive::BankInfo*);
bool ReadOffsetByLabel__Q44nw4r3snd6detail13SeqFileReaderCFPCcPUl(
    const detail::SeqFileReader*, const char*, u32*);
u32 ParseAllocTrack__Q44nw4r3snd6detail9MmlParserFPCvUlPUl(
    const void*, u32, u32*);
detail::SeqPlayer::SetupResult Setup__Q44nw4r3snd6detail8SeqSoundFPQ44nw4r3snd6detail17SeqTrackAllocatorUlPQ44nw4r3snd6detail14NoteOnCallback(
    detail::SeqSound*, detail::SeqTrackAllocator*, u32, detail::NoteOnCallback*);
int Setup__Q44nw4r3snd6detail9StrmSoundFPQ44nw4r3snd6detail14StrmBufferPooliUs(
    detail::StrmSound*, detail::StrmBufferPool*, int, u16);
bool Prepare__Q44nw4r3snd6detail9StrmSoundFQ54nw4r3snd6detail10StrmPlayer15StartOffsetTypelPQ34nw4r2ut10FileStream(
    detail::StrmSound*, detail::StrmPlayer::StartOffsetType, s32, ut::FileStream*);
const void* SoundArchivePlayer_detailGetFileAddress(const SoundArchivePlayer*, u32);
detail::Channel* NoteOn__Q44nw4r3snd6detail4BankCFRCQ44nw4r3snd6detail10NoteOnInfo(
    const detail::Bank*, const detail::NoteOnInfo&);

SoundStartable::StartResult detail_SetupSoundImpl__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound11AmbientInfoPQ34nw4r3snd10SoundActorbPCQ44nw4r3snd14SoundStartable9StartInfo(
    SoundArchivePlayer* self, SoundHandle* pHandle, u32 id,
    detail::BasicSound::AmbientArgInfo* pAmbientInfo, MkwSoundActor* pActor,
    bool holdFlag, const MkwStartInfo* pStartInfo);
SoundStartable::StartResult lbl_800A2260(
    SoundArchivePlayer* self, detail::SeqSound* pSound,
    const MkwSoundInfo* pSndInfo, const SoundArchive::SeqSoundInfo* pSeqInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset,
    void* seqDataAddress, const char* startLocationLabel);
SoundStartable::StartResult SoundArchivePlayer_PrepareStrmImpl(
    SoundArchivePlayer* self, detail::StrmSound* pSound,
    const MkwSoundInfo* pSndInfo, const MkwStrmSoundInfo* pStrmInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset);
SoundStartable::StartResult SoundArchivePlayer_PrepareWaveSoundImpl(
    SoundArchivePlayer* self, detail::WaveSound* pSound,
    const MkwSoundInfo* pSndInfo, const SoundArchive::WaveSoundInfo* pWsdInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset);
}

namespace detail {
template <>
inline WaveSound* SoundInstanceManager<WaveSound>::Alloc(int priority, int ambientPriority) {
    int totalPriority = ut::Clamp(priority + ambientPriority, 0, 127);
    ut::detail::AutoLock<OSMutex> lock(mMutex);
    WaveSound* pSound = NULL;

    while (pSound == NULL) {
        void* pBuffer = mPool.Alloc();

        if (pBuffer != NULL) {
            WaveSound* p = static_cast<WaveSound*>(operator new(sizeof(WaveSound), pBuffer));
            if (p != NULL) {
                p = WaveSound_construct(p, this, priority, ambientPriority);
            }
            pSound = p;
        } else {
            WaveSound* pLowest = GetLowestPrioritySound();

            if (pLowest == NULL) {
                return NULL;
            }

            if (totalPriority < pLowest->CalcCurrentPlayerPriority()) {
                return NULL;
            }

            OSUnlockMutex(&mMutex);
            Stop__Q44nw4r3snd6detail10BasicSoundFi(pLowest, 0);
            OSLockMutex(&mMutex);
        }
    }

    InsertPriorityList(pSound, totalPriority);
    return pSound;
}
} // namespace detail

inline detail::SeqSound* SoundArchivePlayerAccess::AllocSeqSound(SoundArchivePlayer* self, int prio, int amb,
                                           detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id) {
        detail::SeqSound* pSound = self->mSeqSoundInstanceManager.Alloc(prio, amb);
        if (pSound == NULL) {
            return NULL;
        }
        pSound->SetId(id);
        if (pAmbientInfo != NULL) {
            BasicSound_SetAmbientInfo(pSound, pAmbientInfo);
        }
        return pSound;
    }
inline detail::StrmSound* SoundArchivePlayerAccess::AllocStrmSound(SoundArchivePlayer* self, int prio, int amb,
                                             detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id) {
        detail::StrmSound* pSound = self->mStrmSoundInstanceManager.Alloc(prio, amb);
        if (pSound == NULL) {
            return NULL;
        }
        pSound->SetId(id);
        if (pAmbientInfo != NULL) {
            BasicSound_SetAmbientInfo(pSound, pAmbientInfo);
        }
        return pSound;
    }
inline detail::WaveSound* SoundArchivePlayerAccess::AllocWaveSound(SoundArchivePlayer* self, int prio, int amb,
                                             detail::BasicSound::AmbientArgInfo* pAmbientInfo, u32 id) {
        detail::WaveSound* pSound = self->mWaveSoundInstanceManager.Alloc(prio, amb);
        if (pSound == NULL) {
            return NULL;
        }
        pSound->SetId(id);
        if (pAmbientInfo != NULL) {
            BasicSound_SetAmbientInfo(pSound, pAmbientInfo);
        }
        return pSound;
    }


SoundStartable::StartResult SoundArchivePlayer::detail_SetupSound(
    SoundHandle* pHandle, u32 id, detail::BasicSound::AmbientArgInfo* pArgInfo,
    detail::ExternalSoundPlayer* pExtPlayer, bool hold,
    const StartInfo* pStartInfo) {
#pragma unused(hold)
#pragma unused(pStartInfo)
    typedef SoundStartable::StartResult (*SetupSoundImplFn)(
        SoundArchivePlayer*, SoundHandle*, u32,
        detail::BasicSound::AmbientArgInfo*, MkwSoundActor*,
        detail::BasicSound::AmbientArgInfo*, detail::ExternalSoundPlayer*);
    SetupSoundImplFn fn = reinterpret_cast<SetupSoundImplFn>(
        detail_SetupSoundImpl__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound11AmbientInfoPQ34nw4r3snd10SoundActorbPCQ44nw4r3snd14SoundStartable9StartInfo);
    return fn(this, pHandle, id, NULL, NULL, pArgInfo, pExtPlayer);
}

extern "C" SoundStartable::StartResult detail_SetupSoundImpl__Q34nw4r3snd18SoundArchivePlayerFPQ34nw4r3snd11SoundHandleUlPQ54nw4r3snd6detail10BasicSound11AmbientInfoPQ34nw4r3snd10SoundActorbPCQ44nw4r3snd14SoundStartable9StartInfo(
    SoundArchivePlayer* self, SoundHandle* pHandle, u32 id,
    detail::BasicSound::AmbientArgInfo* pAmbientInfo, MkwSoundActor* pActor,
    bool holdFlag, const MkwStartInfo* pStartInfo) {

    if (!SoundArchivePlayerAccess::IsAvailable(*self)) {
        return SoundStartable::START_ERR_NOT_AVAILABLE;
    }

    if (pHandle->IsAttachedSound()) {
        pHandle->DetachSound();
    }

    MkwSoundInfo soundInfo;
    if (!ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo(
            SoundArchivePlayerAccess::GetArchive(*self), id, &soundInfo)) {
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    SoundStartable::StartInfo::StartOffsetType startOffsetType =
        SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    int startOffset = 0;
    int playerPriority = soundInfo.playerPriority;
    u32 playerId = soundInfo.playerId;
    int actorPlayerId = soundInfo.actorPlayerId;
    const void* seqDataAddress = NULL;
    const char* startLocationLabel = NULL;

    if (pStartInfo != NULL) {
        if (pStartInfo->enableFlag & 0x01) {
            startOffsetType = pStartInfo->startOffsetType;
            startOffset = pStartInfo->startOffset;
        }
        if (pStartInfo->enableFlag & 0x04) {
            playerPriority = pStartInfo->playerPriority;
        }
        if (pStartInfo->enableFlag & 0x02) {
            playerId = pStartInfo->playerId;
        }
        if (pStartInfo->enableFlag & 0x08) {
            actorPlayerId = pStartInfo->actorPlayerId;
        }
        if (pStartInfo->enableFlag & 0x10) {
            seqDataAddress = pStartInfo->seqDataAddress;
            startLocationLabel = pStartInfo->startLocationLabel;
        }
    }

    int playerPriorityForStart = holdFlag ? playerPriority - 1 : playerPriority;

    int ambientPriority = 0;
    if (pAmbientInfo != NULL) {
        ambientPriority = BasicSound_GetAmbientPriority(pAmbientInfo, id);
    }

    int totalPriority = ut::Clamp(playerPriorityForStart + ambientPriority, 0, 127);

    detail::ExternalSoundPlayer* pExtPlayer = NULL;
    if (pActor != NULL) {
        pExtPlayer = pActor->detail_GetActorPlayer(actorPlayerId);
        if (pExtPlayer == NULL) {
            return static_cast<SoundStartable::StartResult>(10);
        }
    }

    detail::SoundThread::AutoLock lock;

    SoundPlayer& rPlayer = SoundArchivePlayerAccess::GetSoundPlayer(*self, playerId);

    if (!detail_CanPlaySound__Q34nw4r3snd11SoundPlayerFi(&rPlayer, totalPriority)) {
        return SoundStartable::START_ERR_LOW_PRIORITY;
    }

    if (pExtPlayer != NULL &&
        !detail_CanPlaySound__Q44nw4r3snd6detail19ExternalSoundPlayerFi(
            pExtPlayer, totalPriority)) {
        return SoundStartable::START_ERR_LOW_PRIORITY;
    }

    detail::BasicSound* pSound = NULL;
    detail::SeqSound* pSeqSound = NULL;
    detail::StrmSound* pStrmSound = NULL;
    detail::WaveSound* pWaveSound = NULL;

    switch (SoundArchivePlayerAccess::GetArchive(*self)->GetSoundType(id)) {
    case SOUND_TYPE_SEQ: {
        pSeqSound = SoundArchivePlayerAccess::AllocSeqSound(
            self, playerPriorityForStart, ambientPriority, pAmbientInfo, id);
        if (pSeqSound == NULL) {
            return static_cast<SoundStartable::StartResult>(9);
        }
        pSound = pSeqSound;
        break;
    }

    case SOUND_TYPE_STRM: {
        pStrmSound = SoundArchivePlayerAccess::AllocStrmSound(
            self, playerPriorityForStart, ambientPriority, pAmbientInfo, id);
        if (pStrmSound == NULL) {
            return static_cast<SoundStartable::StartResult>(9);
        }
        pSound = pStrmSound;
        break;
    }

    case SOUND_TYPE_WAVE: {
        pWaveSound = SoundArchivePlayerAccess::AllocWaveSound(
            self, playerPriorityForStart, ambientPriority, pAmbientInfo, id);
        if (pWaveSound == NULL) {
            return static_cast<SoundStartable::StartResult>(9);
        }
        pSound = pWaveSound;
        break;
    }

    default:
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    if (!detail_AppendSound__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10BasicSound(
            &rPlayer, pSound)) {
        reinterpret_cast<MkwBasicSoundVtable*>(pSound)->Shutdown();
        return SoundStartable::START_ERR_UNKNOWN;
    }

    switch (SoundArchivePlayerAccess::GetArchive(*self)->GetSoundType(id)) {
    case SOUND_TYPE_SEQ: {
        detail_AllocPlayerHeap__Q34nw4r3snd11SoundPlayerFPQ44nw4r3snd6detail10BasicSound(
            &rPlayer, pSeqSound);

        SoundArchive::SeqSoundInfo seqInfo;
        if (!ReadSeqSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(
                SoundArchivePlayerAccess::GetArchive(*self), id, &seqInfo)) {
            reinterpret_cast<MkwBasicSoundVtable*>(pSeqSound)->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = lbl_800A2260(
            self, pSeqSound, &soundInfo, &seqInfo, startOffsetType, startOffset,
            const_cast<void*>(seqDataAddress), startLocationLabel);
        if (result != SoundStartable::START_SUCCESS) {
            reinterpret_cast<MkwBasicSoundVtable*>(pSeqSound)->Shutdown();
            return result;
        }
        break;
    }

    case SOUND_TYPE_STRM: {
        MkwStrmSoundInfo strmInfo;
        if (!detail_ReadStrmSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(
                SoundArchivePlayerAccess::GetArchive(*self), id, &strmInfo)) {
            reinterpret_cast<MkwBasicSoundVtable*>(pStrmSound)->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = SoundArchivePlayer_PrepareStrmImpl(
            self, pStrmSound, &soundInfo, &strmInfo, startOffsetType, startOffset);
        if (result != SoundStartable::START_SUCCESS) {
            reinterpret_cast<MkwBasicSoundVtable*>(pStrmSound)->Shutdown();
            return result;
        }
        break;
    }

    case SOUND_TYPE_WAVE: {
        SoundArchive::WaveSoundInfo waveInfo;
        if (!SoundArchivePlayerAccess::GetArchive(*self)->detail_ReadWaveSoundInfo(id, &waveInfo)) {
            reinterpret_cast<MkwBasicSoundVtable*>(pWaveSound)->Shutdown();
            return SoundStartable::START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = SoundArchivePlayer_PrepareWaveSoundImpl(
            self, pWaveSound, &soundInfo, &waveInfo, startOffsetType, startOffset);
        if (result != SoundStartable::START_SUCCESS) {
            reinterpret_cast<MkwBasicSoundVtable*>(pWaveSound)->Shutdown();
            return result;
        }
        break;
    }

    default:
        reinterpret_cast<MkwBasicSoundVtable*>(pSound)->Shutdown();
        return SoundStartable::START_ERR_INVALID_SOUNDID;
    }

    if (pExtPlayer != NULL &&
        !AppendSound__Q44nw4r3snd6detail19ExternalSoundPlayerFPQ44nw4r3snd6detail10BasicSound(
            pExtPlayer, pSound)) {
        reinterpret_cast<MkwBasicSoundVtable*>(pSound)->Shutdown();
        return SoundStartable::START_ERR_UNKNOWN;
    }

    if (pActor != NULL) {
        AttachSoundActor__Q44nw4r3snd6detail10BasicSoundFPQ34nw4r3snd10SoundActor(
            pSound, pActor);
    }

    if (holdFlag) {
        BasicSound_SetPlayerPriority(pSound, playerPriority);
    }

    pHandle->detail_AttachSound(pSound);
    return SoundStartable::START_SUCCESS;
}

extern "C" SoundStartable::StartResult lbl_800A2260(
    SoundArchivePlayer* self, detail::SeqSound* pSound,
    const MkwSoundInfo* pSndInfo, const SoundArchive::SeqSoundInfo* pSeqInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset,
    void* seqDataAddress, const char* startLocationLabel) {

    const void* pSeqBin = NULL;
    ut::FileStream* pFileStream = NULL;
    u32 dataOffset = 0;
    u32 allocTrack = pSeqInfo->allocTrack;

    if (seqDataAddress != NULL) {
        pSeqBin = seqDataAddress;
        dataOffset = 0;
        detail::SeqFileReader reader(pSeqBin);
        if (startLocationLabel != NULL) {
            if (!ReadOffsetByLabel__Q44nw4r3snd6detail13SeqFileReaderCFPCcPUl(
                    &reader, startLocationLabel, &dataOffset)) {
                return static_cast<SoundStartable::StartResult>(11);
            }
        }
        dataOffset = ParseAllocTrack__Q44nw4r3snd6detail9MmlParserFPCvUlPUl(
            reader.GetBaseAddress(), dataOffset, &allocTrack);
    }

    if (pSeqBin == NULL) {
        pSeqBin = SoundArchivePlayer_detailGetFileAddress(self, pSndInfo->fileId);
        dataOffset = pSeqInfo->dataOffset;
        if (startLocationLabel != NULL) {
            detail::SeqFileReader reader(pSeqBin);
            if (!ReadOffsetByLabel__Q44nw4r3snd6detail13SeqFileReaderCFPCcPUl(
                    &reader, startLocationLabel, &dataOffset)) {
                return static_cast<SoundStartable::StartResult>(11);
            }
        }
    }

    if (pSeqBin == NULL) {
        detail::PlayerHeap* pHeap = pSound->GetPlayerHeap();
        if (pHeap == NULL) {
            return SoundStartable::START_ERR_NOT_DATA_LOADED;
        }

        void* pStreamBuffer = reinterpret_cast<u8*>(pSound) + 0x294;
        pFileStream = SoundArchivePlayerAccess::GetArchive(*self)->detail_OpenFileStream(
            pSndInfo->fileId, pStreamBuffer, 0x200);

        if (pFileStream == NULL) {
            return SoundStartable::START_ERR_CANNOT_OPEN_FILE;
        }

        if (pHeap->GetFreeSize() < pFileStream->GetSize()) {
            pFileStream->Close();
            return SoundStartable::START_ERR_NOT_ENOUGH_PLAYER_HEAP;
        }
    }

    detail::SeqPlayer::SetupResult result =
        Setup__Q44nw4r3snd6detail8SeqSoundFPQ44nw4r3snd6detail17SeqTrackAllocatorUlPQ44nw4r3snd6detail14NoteOnCallback(
            pSound, SoundArchivePlayerAccess::GetSeqTrackAllocator(*self),
            allocTrack, SoundArchivePlayerAccess::GetSeqCallback(*self));

    while (result != detail::SeqPlayer::SETUP_SUCCESS) {
        if (result == detail::SeqPlayer::SETUP_ERR_CANNOT_ALLOCATE_TRACK) {
            if (SoundArchivePlayerAccess::GetSeqManager(*self).GetActiveCount() == 1) {
                if (pFileStream != NULL) {
                    pFileStream->Close();
                }
                return static_cast<SoundStartable::StartResult>(9);
            }

            detail::BasicSound* pDropSound =
                SoundArchivePlayerAccess::GetSeqManager(*self).GetLowestPrioritySound();

            if (pSound == pDropSound) {
                if (pFileStream != NULL) {
                    pFileStream->Close();
                }
                return static_cast<SoundStartable::StartResult>(9);
            }

            Stop__Q44nw4r3snd6detail10BasicSoundFi(pDropSound, 0);
            result =
                Setup__Q44nw4r3snd6detail8SeqSoundFPQ44nw4r3snd6detail17SeqTrackAllocatorUlPQ44nw4r3snd6detail14NoteOnCallback(
                    pSound, SoundArchivePlayerAccess::GetSeqTrackAllocator(*self),
                    allocTrack, SoundArchivePlayerAccess::GetSeqCallback(*self));
        } else {
            return SoundStartable::START_ERR_UNKNOWN;
        }
    }

    BasicSound_SetInitialVolume(pSound, pSndInfo->volume / 127.0f);
    SetRemoteFilter__Q44nw4r3snd6detail10BasicSoundFi(pSound, pSndInfo->remoteFilter);
    SetPanMode__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd7PanMode(pSound, pSndInfo->panMode);
    SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(pSound, pSndInfo->panCurve);
    pSound->SetChannelPriority(pSeqInfo->channelPriority);
    pSound->SetReleasePriorityFix(pSeqInfo->releasePriorityFixFlag);

    detail::SeqPlayer::OffsetType seqOffsetType;

    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;
    default:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;
    }

    if (pSeqBin != NULL) {
        detail::SeqFileReader reader(pSeqBin);
        pSound->Prepare(reader.GetBaseAddress(), dataOffset, seqOffsetType,
                        startOffset);
    } else {
        pSound->Prepare(pFileStream, dataOffset, seqOffsetType, startOffset);
    }

    return SoundStartable::START_SUCCESS;
}

extern "C" SoundStartable::StartResult SoundArchivePlayer_PrepareStrmImpl(
    SoundArchivePlayer* self, detail::StrmSound* pSound,
    const MkwSoundInfo* pSndInfo, const MkwStrmSoundInfo* pStrmInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset) {

    int result = Setup__Q44nw4r3snd6detail9StrmSoundFPQ44nw4r3snd6detail14StrmBufferPooliUs(
        pSound, SoundArchivePlayerAccess::GetStrmBufferPool(*self),
        pStrmInfo->allocChannelCount, pStrmInfo->allocTrackFlag);

    while (result != 0) {
        if (result == 1) {
            if (SoundArchivePlayerAccess::GetStrmManager(*self).GetActiveCount() == 1) {
                return static_cast<SoundStartable::StartResult>(9);
            }

            detail::BasicSound* pDropSound =
                SoundArchivePlayerAccess::GetStrmManager(*self).GetLowestPrioritySound();

            if (pSound == pDropSound) {
                return static_cast<SoundStartable::StartResult>(9);
            }

            Stop__Q44nw4r3snd6detail10BasicSoundFi(pDropSound, 0);
            result = Setup__Q44nw4r3snd6detail9StrmSoundFPQ44nw4r3snd6detail14StrmBufferPooliUs(
                pSound, SoundArchivePlayerAccess::GetStrmBufferPool(*self),
                pStrmInfo->allocChannelCount, pStrmInfo->allocTrackFlag);
        } else {
            return SoundStartable::START_ERR_UNKNOWN;
        }
    }

    detail::StrmPlayer::StartOffsetType strmOffsetType;

    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        strmOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        strmOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        strmOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        break;
    default:
        strmOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    void* pStreamBuffer = reinterpret_cast<u8*>(pSound) + 0xEC0;
    ut::FileStream* pFileStream =
        SoundArchivePlayerAccess::GetArchive(*self)->detail_OpenFileStream(
            pSndInfo->fileId, pStreamBuffer, 0x200);

    if (pFileStream == NULL) {
        return SoundStartable::START_ERR_CANNOT_OPEN_FILE;
    }

    if (!Prepare__Q44nw4r3snd6detail9StrmSoundFQ54nw4r3snd6detail10StrmPlayer15StartOffsetTypelPQ34nw4r2ut10FileStream(
            pSound, strmOffsetType, startOffset, pFileStream)) {
        return SoundStartable::START_ERR_UNKNOWN;
    }

    BasicSound_SetInitialVolume(pSound, pSndInfo->volume / 127.0f);
    SetRemoteFilter__Q44nw4r3snd6detail10BasicSoundFi(pSound, pSndInfo->remoteFilter);
    SetPanMode__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd7PanMode(pSound, pSndInfo->panMode);
    SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(pSound, pSndInfo->panCurve);

    return SoundStartable::START_SUCCESS;
}

extern "C" SoundStartable::StartResult SoundArchivePlayer_PrepareWaveSoundImpl(
    SoundArchivePlayer* self, detail::WaveSound* pSound,
    const MkwSoundInfo* pSndInfo, const SoundArchive::WaveSoundInfo* pWsdInfo,
    SoundStartable::StartInfo::StartOffsetType startType, int startOffset) {

    const void* pWsdBin = SoundArchivePlayer_detailGetFileAddress(self, pSndInfo->fileId);
    if (pWsdBin == NULL) {
        return SoundStartable::START_ERR_NOT_DATA_LOADED;
    }

    detail::WsdPlayer::StartOffsetType wsdOffsetType;

    switch (startType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        wsdOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_MILLISEC;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        wsdOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        wsdOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        break;
    default:
        wsdOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    if (!WaveSound_Prepare(pSound, pWsdBin, pWsdInfo->subNo, wsdOffsetType,
                           startOffset, SoundArchivePlayerAccess::GetWsdCallback(*self),
                           pSndInfo->fileId)) {
        return SoundStartable::START_ERR_UNKNOWN;
    }

    BasicSound_SetInitialVolume(pSound, pSndInfo->volume / 127.0f);
    SetRemoteFilter__Q44nw4r3snd6detail10BasicSoundFi(pSound, pSndInfo->remoteFilter);
    SetPanMode__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd7PanMode(pSound, pSndInfo->panMode);
    SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(pSound, pSndInfo->panCurve);
    WaveSound_SetChannelPriority(pSound, pWsdInfo->channelPriority);
    WaveSound_SetReleasePriorityFix(pSound, pWsdInfo->releasePriorityFixFlag);

    return SoundStartable::START_SUCCESS;
}

bool SoundArchivePlayer::LoadGroup(u32 id, SoundMemoryAllocatable* pAllocatable,
                                   u32 blockSize) {
    if (!SoundArchivePlayerAccess::IsAvailable(*this)) {
        return false;
    }

    if (id >= mSoundArchive->GetGroupCount()) {
        return false;
    }

    if (GetGroupAddress(id) != NULL) {
        return true;
    }

    if (pAllocatable == NULL) {
        return false;
    }

    detail::SoundArchiveLoader loader(*mSoundArchive);

    void* pWaveBuffer;
    const void* pGroup =
        loader.LoadGroup(id, pAllocatable, &pWaveBuffer, blockSize);

    if (pGroup == NULL) {
        return NULL;
    }

    SetGroupAddress(id, pGroup);
    SetGroupWaveDataAddress(id, pWaveBuffer);

    return true;
}

bool SoundArchivePlayer::LoadGroup(const char* pLabel,
                                   SoundMemoryAllocatable* pAllocatable,
                                   u32 blockSize) {
    u32 id = mSoundArchive->ConvertLabelStringToGroupId(pLabel);
    if (id == SoundArchive::INVALID_ID) {
        return false;
    }

    return LoadGroup(id, pAllocatable, blockSize);
}

void SoundArchivePlayer::InvalidateData(const void* pStart, const void* pEnd) {
    if (mGroupTable == NULL) {
        return;
    }

    for (int i = 0; i < mGroupTable->count; i++) {
        const void* pAddr = mGroupTable->items[i].address;

        if (pStart <= pAddr && pAddr <= pEnd) {
            mGroupTable->items[i].address = NULL;
        }
    }
}

void SoundArchivePlayer::InvalidateWaveData(const void* pStart,
                                            const void* pEnd) {
    if (mGroupTable == NULL) {
        return;
    }

    for (int i = 0; i < mGroupTable->count; i++) {
        const void* pAddr = mGroupTable->items[i].waveDataAddress;

        if (pStart <= pAddr && pAddr <= pEnd) {
            mGroupTable->items[i].waveDataAddress = NULL;
        }
    }
}

struct MkwCallbackThis {
    void* vtable;
    const SoundArchivePlayer& mSoundArchivePlayer;
};

extern "C" detail::Channel*
NoteOn__Q44nw4r3snd18SoundArchivePlayer17SeqNoteOnCallbackFPQ44nw4r3snd6detail9SeqPlayeriRCQ44nw4r3snd6detail10NoteOnInfo(
    MkwCallbackThis* self, detail::SeqPlayer* pSeqPlayer, int bankNo,
    const detail::NoteOnInfo& rInfo) {
#pragma unused(bankNo)

    if (!SoundArchivePlayerAccess::IsAvailable(self->mSoundArchivePlayer)) {
        return NULL;
    }

    const SoundArchive& rArchive = SoundArchivePlayerAccess::GetSoundArchive(self->mSoundArchivePlayer);
    u32 soundId = pSeqPlayer->GetId();

    SoundArchive::SeqSoundInfo seqInfo;
    if (!ReadSeqSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(
            &rArchive, soundId, &seqInfo)) {
        return NULL;
    }

    SoundArchive::BankInfo bankInfo;
    if (!ReadBankInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8BankInfo(
            &rArchive, seqInfo.bankId, &bankInfo)) {
        return NULL;
    }

    const void* pBankBin =
        SoundArchivePlayer_detailGetFileAddress(&self->mSoundArchivePlayer, bankInfo.fileId);

    if (pBankBin == NULL) {
        return NULL;
    }

    detail::Bank bank(pBankBin);

    const void* pWaveData =
        self->mSoundArchivePlayer.detail_GetFileWaveDataAddress(bankInfo.fileId);

    if (pWaveData == NULL) {
        return NULL;
    }

    bank.SetWaveDataAddress(pWaveData);
    return NoteOn__Q44nw4r3snd6detail4BankCFRCQ44nw4r3snd6detail10NoteOnInfo(&bank, rInfo);
}

extern "C" bool
GetWaveSoundData__Q44nw4r3snd18SoundArchivePlayer11WsdCallbackCFPQ44nw4r3snd6detail13WaveSoundInfoPQ44nw4r3snd6detail17WaveSoundNoteInfoPQ44nw4r3snd6detail8WaveDataPCviiUl(
    const MkwCallbackThis* self, detail::WaveSoundInfo* pSoundInfo,
    detail::WaveSoundNoteInfo* pNoteInfo, detail::WaveData* pWaveData,
    const void* pWsdData, int index, int noteIndex, u32 callbackArg) {

    u32 fileId = callbackArg;

    if (!SoundArchivePlayerAccess::IsAvailable(self->mSoundArchivePlayer)) {
        return false;
    }

    const void* pWaveAddr =
        self->mSoundArchivePlayer.detail_GetFileWaveDataAddress(fileId);

    if (pWaveAddr == NULL) {
        return false;
    }

    detail::WsdFileReader reader(pWsdData);

    if (!reader.ReadWaveSoundInfo(pSoundInfo, index)) {
        return false;
    }

    if (!reader.ReadWaveSoundNoteInfo(pNoteInfo, index, noteIndex)) {
        return false;
    }

    if (!reader.ReadWaveInfo(pNoteInfo->waveIndex,
                             reinterpret_cast<detail::WaveInfo*>(pWaveData),
                             pWaveAddr)) {
        return false;
    }

    return true;
}

} // namespace snd
} // namespace nw4r
