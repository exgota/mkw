#include <rk_types.h>
#include <nw4r/snd/snd_sndArchive.hpp>
#include <nw4r/snd/snd_soundHeap.hpp>

struct _FileTbl {
    u32 count;
    void** data;
    void** wave;
};

namespace nw4r {
namespace snd {

struct SoundArchivePlayer {
    const SoundArchive* GetSoundArchive() const;
    void* detail_GetFileWaveDataAddress(u32 fileId) const;
};

namespace detail {

struct LinkListNode {
    LinkListNode() : mNext(0), mPrevious(0) {}
    ~LinkListNode() {}

    void* mNext;
    void* mPrevious;
};

class DisposeCallback {
public:
    LinkListNode mNode;
    virtual ~DisposeCallback() {}
    virtual void InvalidateData(const void* start, const void* end) = 0;
    virtual void InvalidateWaveData(const void* start, const void* end) = 0;
};

struct DisposeCallbackManager {
    static DisposeCallbackManager& GetInstance();
    void RegisterDisposeCallback(DisposeCallback* callback);
};

struct SoundArchiveLoader {
    u64 _align8;
    u8 _pad[0x218];
    SoundArchiveLoader(const SoundArchive&);
    ~SoundArchiveLoader();
    void* LoadFile(u32 fileId, SoundMemoryAllocatable* alloc);
};

} // namespace detail
} // namespace snd
} // namespace nw4r

namespace nw4r {
namespace snd {

class SoundArchivePlayer_FileManager {
public:
    virtual void* GetFileAddress(u32 fileId) = 0;
    virtual void* GetFileWaveDataAddress(u32 fileId) = 0;
};

} // namespace snd
} // namespace nw4r

namespace Audio {

class FileManager : public nw4r::snd::SoundArchivePlayer_FileManager, public nw4r::snd::detail::DisposeCallback {
public:
    FileManager(_FileTbl* table) : mTable(table) {}

    virtual void* GetFileAddress(u32 fileId);
    virtual void* GetFileWaveDataAddress(u32 fileId);
    virtual void InvalidateData(const void* start, const void* end);
    virtual void InvalidateWaveData(const void* start, const void* end);
    virtual ~FileManager() {}

private:
    _FileTbl* mTable; // 0x10
};

} // namespace Audio

_FileTbl lbl_1_bss_4C80;
Audio::FileManager sFileManager(&lbl_1_bss_4C80);

extern "C" {

// External function declarations
extern void* SoundArchivePlayer_detailGetFileAddress(const nw4r::snd::SoundArchivePlayer*, u32);
extern void* SoundArchiveLoader_LoadWaveDataFile(nw4r::snd::detail::SoundArchiveLoader*, u32, nw4r::snd::SoundHeap*);

// Forward declarations for intra-TU calls
void* AudioFileManager_init(const nw4r::snd::SoundArchive* archive, nw4r::snd::SoundMemoryAllocatable* alloc);
bool fn_1_1EE818(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc);
bool fn_1_1EE8E4(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc);
bool AudioFileManager_loadBank(const nw4r::snd::SoundArchive* archive, u32 bankId, nw4r::snd::SoundHeap* alloc);
bool fn_1_1EEC1C(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc);
bool fn_1_1EED5C(const nw4r::snd::SoundArchivePlayer* player, u32 soundId);
bool AudioFileManager_isBankLoaded(const nw4r::snd::SoundArchivePlayer* player, u32 bankId);
bool fn_1_1EEE50(const nw4r::snd::SoundArchivePlayer* player, u32 soundId);
void fn_1_1EEED8(const nw4r::snd::SoundArchivePlayer* player, u32 soundId, nw4r::snd::SoundHeap* heap);
void fn_1_1EF118(const nw4r::snd::SoundArchivePlayer* player, u32 bankId, nw4r::snd::SoundHeap* heap);

} // extern "C"

static inline void clearFileTable() {
    for (u32 i = 0; i < lbl_1_bss_4C80.count; i++) {
        lbl_1_bss_4C80.data[i] = 0;
        lbl_1_bss_4C80.wave[i] = 0;
    }
}

extern "C" {

// 0x806feaa0 (0x12CB) | Audio::FileManager::Init
void* AudioFileManager_init(const nw4r::snd::SoundArchive* archive, nw4r::snd::SoundMemoryAllocatable* alloc) {
    lbl_1_bss_4C80.count = archive->detail_GetFileCount();
    lbl_1_bss_4C80.data = (void**)alloc->Alloc(lbl_1_bss_4C80.count * 4);
    if (lbl_1_bss_4C80.data == 0) {
        Panic("SndLoadHelper.cpp", 0x16, "NW4R:Pointer must not be NULL (fileAddrTable.table)");
    }
    lbl_1_bss_4C80.wave = (void**)alloc->Alloc(lbl_1_bss_4C80.count * 4);
    if (lbl_1_bss_4C80.wave == 0) {
        Panic("SndLoadHelper.cpp", 0x18, "NW4R:Pointer must not be NULL (fileAddrTable.aramTable)");
    }
    clearFileTable();
    nw4r::snd::detail::DisposeCallbackManager::GetInstance().RegisterDisposeCallback(&sFileManager);
    return &sFileManager;
}

// 0x806febcc (0xCCB)
bool fn_1_1EE818(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc) {
    nw4r::snd::SoundArchive::SoundInfo soundInfo;
    if (!archive->ReadSoundInfo(soundId, &soundInfo)) {
        return false;
    }
    if (lbl_1_bss_4C80.data[soundInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = loader.LoadFile(soundInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.data[soundInfo.fileId] = p;
    }
    return true;
}

// 0x806fec98 (0x1F8B)
bool fn_1_1EE8E4(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc) {
    nw4r::snd::SoundArchive::SoundInfo soundInfo;
    if (!archive->ReadSoundInfo(soundId, &soundInfo)) {
        return false;
    }
    nw4r::snd::SoundArchive::SeqSoundInfo seqInfo;
    if (!archive->ReadSeqSoundInfo(soundId, &seqInfo)) {
        return false;
    }
    if (lbl_1_bss_4C80.data[soundInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = loader.LoadFile(soundInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.data[soundInfo.fileId] = p;
    }
    nw4r::snd::SoundArchive::BankInfo bankInfo;
    if (!archive->ReadBankInfo(seqInfo.bankId, &bankInfo)) {
        return false;
    }
    if (lbl_1_bss_4C80.data[bankInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = loader.LoadFile(bankInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.data[bankInfo.fileId] = p;
    }
    if (lbl_1_bss_4C80.wave[bankInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = SoundArchiveLoader_LoadWaveDataFile(&loader, bankInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.wave[bankInfo.fileId] = p;
    }
    return true;
}

// 0x806fee90 (0x140B) | Audio::FileManager::LoadBank
#pragma dont_inline on
bool AudioFileManager_loadBank(const nw4r::snd::SoundArchive* archive, u32 bankId, nw4r::snd::SoundHeap* alloc) {
    nw4r::snd::SoundArchive::BankInfo bankInfo;
    if (!archive->ReadBankInfo(bankId, &bankInfo)) {
        return false;
    }
    if (lbl_1_bss_4C80.data[bankInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = loader.LoadFile(bankInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.data[bankInfo.fileId] = p;
    }
    if (lbl_1_bss_4C80.wave[bankInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = SoundArchiveLoader_LoadWaveDataFile(&loader, bankInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.wave[bankInfo.fileId] = p;
    }
    return true;
}
#pragma dont_inline reset

// 0x806fefd0 (0x140B)
#pragma dont_inline on
bool fn_1_1EEC1C(const nw4r::snd::SoundArchive* archive, u32 soundId, nw4r::snd::SoundHeap* alloc) {
    nw4r::snd::SoundArchive::SoundInfo soundInfo;
    if (!archive->ReadSoundInfo(soundId, &soundInfo)) {
        return false;
    }
    if (lbl_1_bss_4C80.data[soundInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = loader.LoadFile(soundInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.data[soundInfo.fileId] = p;
    }
    if (lbl_1_bss_4C80.wave[soundInfo.fileId] == 0) {
        nw4r::snd::detail::SoundArchiveLoader loader(*archive);
        void* p = SoundArchiveLoader_LoadWaveDataFile(&loader, soundInfo.fileId, alloc);
        if (p == 0) {
            return false;
        }
        lbl_1_bss_4C80.wave[soundInfo.fileId] = p;
    }
    return true;
}
#pragma dont_inline reset

// 0x806ff110 (0x6CB)
bool fn_1_1EED5C(const nw4r::snd::SoundArchivePlayer* player, u32 soundId) {
    nw4r::snd::SoundArchive::SoundInfo soundInfo;
    const nw4r::snd::SoundArchive* archive = player->GetSoundArchive();
    if (archive->ReadSoundInfo(soundId, &soundInfo) == false) {
        return false;
    }
    return SoundArchivePlayer_detailGetFileAddress(player, soundInfo.fileId) != 0;
}

// 0x806ff17c (0x88B) | Audio::FileManager::IsBankLoaded
bool AudioFileManager_isBankLoaded(const nw4r::snd::SoundArchivePlayer* player, u32 bankId) {
    nw4r::snd::SoundArchive::BankInfo bankInfo;
    const nw4r::snd::SoundArchive* archive = player->GetSoundArchive();
    if (!archive->ReadBankInfo(bankId, &bankInfo)) {
        return false;
    }
    if (SoundArchivePlayer_detailGetFileAddress(player, bankInfo.fileId) == 0) {
        return false;
    }
    return player->detail_GetFileWaveDataAddress(bankInfo.fileId) != 0;
}

// 0x806ff204 (0x88B)
bool fn_1_1EEE50(const nw4r::snd::SoundArchivePlayer* player, u32 soundId) {
    nw4r::snd::SoundArchive::SoundInfo soundInfo;
    const nw4r::snd::SoundArchive* archive = player->GetSoundArchive();
    if (!archive->ReadSoundInfo(soundId, &soundInfo)) {
        return false;
    }
    if (SoundArchivePlayer_detailGetFileAddress(player, soundInfo.fileId) == 0) {
        return false;
    }
    return player->detail_GetFileWaveDataAddress(soundInfo.fileId) != 0;
}

// 0x806ff28c (0x240B)
void fn_1_1EEED8(const nw4r::snd::SoundArchivePlayer* player, u32 soundId, nw4r::snd::SoundHeap* heap) {
    nw4r::snd::SoundHeap* h = (nw4r::snd::SoundHeap*)(void*)heap;
    const nw4r::snd::SoundArchive* archive = player->GetSoundArchive();
    switch (archive->GetSoundType(soundId)) {
        case 1:
            if (!fn_1_1EE818(archive, soundId, h)) {
                h->Clear();
                clearFileTable();
                fn_1_1EE818(archive, soundId, h);
            }
            break;
        case 3:
            if (!fn_1_1EEC1C(archive, soundId, h)) {
                h->Clear();
                clearFileTable();
                fn_1_1EEC1C(archive, soundId, h);
            }
            break;
    }
}

// 0x806ff4cc (0xACB)
void fn_1_1EF118(const nw4r::snd::SoundArchivePlayer* player, u32 bankId, nw4r::snd::SoundHeap* heap) {
    nw4r::snd::SoundHeap* h = (nw4r::snd::SoundHeap*)(void*)heap;
    const nw4r::snd::SoundArchive* archive = player->GetSoundArchive();
    if (!AudioFileManager_loadBank(archive, bankId, h)) {
        h->Clear();
        clearFileTable();
        AudioFileManager_loadBank(archive, bankId, h);
    }
}

} // extern "C"

namespace Audio {

void FileManager::InvalidateData(const void* start, const void* end) {
    for (u32 i = 0; i < lbl_1_bss_4C80.count; i++) {
        void* addr = lbl_1_bss_4C80.data[i];
        if (start <= addr && addr <= end) {
            lbl_1_bss_4C80.data[i] = 0;
        }
    }
}

void FileManager::InvalidateWaveData(const void* start, const void* end) {
    for (u32 i = 0; i < lbl_1_bss_4C80.count; i++) {
        void* addr = lbl_1_bss_4C80.wave[i];
        if (start <= addr && addr <= end) {
            lbl_1_bss_4C80.wave[i] = 0;
        }
    }
}

void* FileManager::GetFileWaveDataAddress(u32 fileId) {
    if (fileId >= mTable->count) {
        return 0;
    }
    return mTable->wave[fileId];
}

void* FileManager::GetFileAddress(u32 fileId) {
    if (fileId >= mTable->count) {
        return 0;
    }
    return mTable->data[fileId];
}

} // namespace Audio
