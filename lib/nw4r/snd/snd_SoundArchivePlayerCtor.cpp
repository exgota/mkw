#include <nw4r/ut/ut_LinkList.h>

#ifdef VERSION_SOUE01
struct OSMutex {
    u32 data[6];
};
extern "C" void OSInitMutex(OSMutex*);
#endif

extern "C" {
extern char __vt__Q34nw4r3snd18SoundArchivePlayer[];
extern char __vt__Q44nw4r3snd18SoundArchivePlayer11WsdCallback[];
extern char __vt__Q44nw4r3snd18SoundArchivePlayer17SeqNoteOnCallback[];
extern char __vt__Q44nw4r3snd6detail20MmlSeqTrackAllocator[];
extern char __vt__Q44nw4r3snd6detail9MmlParser[];

void* GetInstance__Q44nw4r3snd6detail22DisposeCallbackManagerFv(void);
void RegisterDisposeCallback__Q44nw4r3snd6detail22DisposeCallbackManagerFPQ44nw4r3snd6detail15DisposeCallback(void*, void*);
}

namespace nw4r {
namespace snd {

namespace {
struct MiniLinkList : public ut::detail::LinkListImpl {
    MiniLinkList() {}
};

struct MiniInstanceManager {
    void* mMemoryPool;
    MiniLinkList mPriorityList;
    OSMutex mMutex;

    MiniInstanceManager() : mMemoryPool(0) {
        OSInitMutex(&mMutex);
    }
};

struct MiniCallback {
    void* mVtable;
    const void* mPlayer;

    MiniCallback(void* vt, const void* player) : mVtable(vt), mPlayer(player) {}
};

struct MiniMmlSeqTrackAllocator {
    void* mVtable;
    void* mParser;
    u32 mTrackPool;

    MiniMmlSeqTrackAllocator(void* parser)
        : mVtable(__vt__Q44nw4r3snd6detail20MmlSeqTrackAllocator),
          mParser(parser),
          mTrackPool(0) {}
};

struct MiniMmlParser {
    void* mVtable;

    MiniMmlParser() : mVtable(__vt__Q44nw4r3snd6detail9MmlParser) {}
};
} // namespace

class SoundArchivePlayer {
public:
    SoundArchivePlayer();

private:
    void* mDisposeNext;
    void* mDisposePrev;
    void* mVtable0;
    void* mVtable1;
    const void* mSoundArchive;
    void* mGroupTable;
    void* mFileManager;
    MiniCallback mSeqCallback;
    MiniCallback mWsdCallback;
    void* mSeqTrackAllocator;
    u32 mSoundPlayerCount;
    void* mSoundPlayers;
    MiniInstanceManager mSeqSoundInstanceManager;
    MiniInstanceManager mStrmSoundInstanceManager;
    MiniInstanceManager mWaveSoundInstanceManager;
    MiniMmlSeqTrackAllocator mMmlSeqTrackAllocator;
    u32 mStrmBufferPool[6];
    MiniMmlParser mMmlParser;
    void* mSetupBufferAddress;
    u32 mSetupBufferSize;
};

SoundArchivePlayer::SoundArchivePlayer()
    : mDisposeNext(0),
      mDisposePrev(0),
      mVtable0(__vt__Q34nw4r3snd18SoundArchivePlayer),
      mVtable1(__vt__Q34nw4r3snd18SoundArchivePlayer + 0x14),
      mSoundArchive(0),
      mGroupTable(0),
      mFileManager(0),
      mSeqCallback(__vt__Q44nw4r3snd18SoundArchivePlayer17SeqNoteOnCallback, this),
      mWsdCallback(__vt__Q44nw4r3snd18SoundArchivePlayer11WsdCallback, this),
      mSoundPlayerCount(0),
      mSoundPlayers(0),
      mMmlSeqTrackAllocator(&mMmlParser),
      mSetupBufferAddress(0),
      mSetupBufferSize(0) {
    void* mgr = GetInstance__Q44nw4r3snd6detail22DisposeCallbackManagerFv();
    RegisterDisposeCallback__Q44nw4r3snd6detail22DisposeCallbackManagerFPQ44nw4r3snd6detail15DisposeCallback(mgr, this);
}

} // namespace snd
} // namespace nw4r
