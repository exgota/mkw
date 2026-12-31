#include "nw4r/snd/snd_ExternalSoundPlayer.h"

#include "nw4r/snd/snd_BasicSound.h"
#include "nw4r/snd/snd_SoundThread.h"

namespace nw4r {
namespace snd {
namespace detail {

ExternalSoundPlayer::ExternalSoundPlayer() : mPlayableCount(1) {}

ExternalSoundPlayer::~ExternalSoundPlayer() {
    for (BasicSound::ExtSoundPlayerPlayLinkList::Iterator it = mSoundList.GetBeginIter();
         it != mSoundList.GetEndIter();) {
        BasicSound::ExtSoundPlayerPlayLinkList::Iterator currIt = it++;
        currIt->DetachExternalSoundPlayer(this);
    }
}

void ExternalSoundPlayer::DetachSoundActorAll(SoundActor *soundActor) {
    for (BasicSound::ExtSoundPlayerPlayLinkList::Iterator it = mSoundList.GetBeginIter();
         it != mSoundList.GetEndIter();) {
        BasicSound::ExtSoundPlayerPlayLinkList::Iterator currIt = it++;
        currIt->DetachSoundActor(soundActor);
    }
}

bool ExternalSoundPlayer::AppendSound(BasicSound *sound) {
    SoundThread::AutoLock lock;

    int priority = sound->CalcCurrentPlayerPriority();

    if (GetPlayableSoundCount() == 0) {
        return false;
    }

    while (GetPlayingSoundCount() >= GetPlayableSoundCount()) {
        BasicSound *dropSound = GetLowestPrioritySound();
        if (dropSound == nullptr) {
            return false;
        }

        if (priority < dropSound->CalcCurrentPlayerPriority()) {
            return false;
        }

        dropSound->Shutdown();
    }

    mSoundList.PushBack(sound);
    sound->AttachExternalSoundPlayer(this);
    return true;
}

void ExternalSoundPlayer::SetPlayableSoundCount(int count) {
    mPlayableCount = count;

    while (GetPlayingSoundCount() > GetPlayableSoundCount()) {
        BasicSound *dropSound = GetLowestPrioritySound();
        dropSound->Shutdown();
    }
}

void ExternalSoundPlayer::RemoveSound(BasicSound *sound) {
    mSoundList.Erase(sound);
    sound->DetachExternalSoundPlayer(this);
}

bool ExternalSoundPlayer::detail_CanPlaySound(int startPriority) {
    if (GetPlayableSoundCount() == 0) {
        return false;
    }

    if (GetPlayingSoundCount() >= GetPlayableSoundCount()) {
        BasicSound *dropSound = GetLowestPrioritySound();
        if (dropSound == nullptr) {
            return false;
        }

        if (startPriority < dropSound->CalcCurrentPlayerPriority()) {
            return false;
        }
    }

    return true;
}

BasicSound *ExternalSoundPlayer::GetLowestPrioritySound() {
    int lowestPrio = BasicSound::PRIORITY_MAX + 1;
    BasicSound *lowestSound = nullptr;

    for (BasicSound::ExtSoundPlayerPlayLinkList::Iterator it = mSoundList.GetBeginIter();
         it != mSoundList.GetEndIter(); ++it) {
        int priority = it->CalcCurrentPlayerPriority();
        if (lowestPrio > priority) {
            lowestSound = &*it;
            lowestPrio = priority;
        }
    }

    return lowestSound;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
