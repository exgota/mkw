#include <nw4r/ut/utList.hpp>
#include <nw4r/snd/snd_soundHeap.hpp>
#include <sound/RaceRSARPlayer.hpp>
#include <system/ResourceManager.hpp>

namespace Audio {

class Manager {
public:
    static Manager* sInstance;

    u8 _00[0x100];
    void* mSoundArchive;        // 0x100
    u8 _104[0x5bc - 0x104];
    void* mSoundArchivePlayer;  // 0x5bc
};

} // namespace Audio

struct AudioGameHeap {
    u8 _00[4];
    nw4r::snd::SoundHeap mSoundHeap;
};

struct BankRequestNode {
    u32 id;
    u8 flag;
};

extern "C" {
extern nw4r::ut::List lbl_1_bss_4FA0;
extern AudioGameHeap* lbl_1_bss_4C70;
extern u8 lbl_1_data_14F20[];
extern const char sLoadFailedFormats[];

int AudioFileManager_isBankLoaded(void*, u32);
void* AudioFileManager_loadBank(void*, u32, nw4r::snd::SoundHeap*);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
const char* SoundArchive_GetBankLabelString(void*, u32);
int snprintf(char*, u32, const char*, ...);
void AudioFileManager_loadGroupAsync(u32);
void AudioGroupBankRequester_loadAsync(void*);
}

extern "C" {

static inline void popRequest(u32* id, u8* flag) {
    BankRequestNode* node = static_cast<BankRequestNode*>(nw4r::ut::List_GetFirst(&lbl_1_bss_4FA0));
    if (node == 0) {
        *id = 0xFFFFFFFF;
    } else {
        *id = node->id;
        *flag = node->flag;
        node->id = 0xFFFFFFFF;
        node->flag = 0;
        nw4r::ut::List_Remove(&lbl_1_bss_4FA0, node);
    }
}

struct RaceRSARPlayerExt : Audio::RaceRSARPlayer {
    u8 _0d[3];
    s32 mSectionId; // 0x10
};

void AudioGroupBankRequester_processRequests() {
    RaceRSARPlayerExt* player = static_cast<RaceRSARPlayerExt*>(Audio::RaceRSARPlayer::sInstance);
    if (player != 0 && player->mSectionId == 0x44) {
        return;
    }
    if (nw4r::ut::List_GetSize(&lbl_1_bss_4FA0) != 0) {
        System::ResourceManager::getInstance()->tryRequestTask(AudioGroupBankRequester_loadAsync, 0);
    }
}

struct LockBox { OSMutex* m; };
static inline LockBox makeLock(OSMutex* m) { LockBox b; b.m = m; OSLockMutex(b.m); return b; }
static inline u32 unlockBox(LockBox b, u32 v) { OSUnlockMutex(b.m); return v; }

static inline u32 getSoundHeapFreeSize(nw4r::snd::SoundHeap* heap) {
    LockBox b = makeLock(&heap->mMutex);
    return unlockBox(b, heap->mFrameHeap.GetFreeSize());
}

static inline void loadGroup(u32 id) {
    if (AudioFileManager_isBankLoaded(Audio::Manager::sInstance->mSoundArchivePlayer, id) == 0) {
        void* loaded = AudioFileManager_loadBank(Audio::Manager::sInstance->mSoundArchive,
                                   id, &lbl_1_bss_4C70->mSoundHeap);
        u32 freeSize = getSoundHeapFreeSize(&lbl_1_bss_4C70->mSoundHeap);
        if (loaded == 0) {
            char buf[0x80];
            const char* name =
                SoundArchive_GetBankLabelString(Audio::Manager::sInstance->mSoundArchive, id);
            snprintf(buf, 0x80, sLoadFailedFormats + 0x25, name, id, freeSize);
        }
    }
}

void AudioGroupBankRequester_loadAsync(void*) {
    u32 id;
    u8 flag = 0;

    popRequest(&id, &flag);
    while (id != 0xFFFFFFFF) {
        lbl_1_data_14F20[0] = 0;
        if (flag != 0) {
            loadGroup(id);
        } else {
            AudioFileManager_loadGroupAsync(id);
        }
        lbl_1_data_14F20[0] = 1;
        popRequest(&id, &flag);
    }
}
}
