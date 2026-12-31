#ifndef NW4R_SND_SOUND_PLAYER_H
#define NW4R_SND_SOUND_PLAYER_H

/*******************************************************************************
 * headers
 */

#include "common.h" // f32

#include "nw4r/snd/snd_BasicSound.h"
#include "nw4r/snd/snd_global.h" // AUX_BUS_NUM
#include "nw4r/snd/snd_PlayerHeap.h"
#include "nw4r/snd/snd_SoundHandle.h"

/*******************************************************************************
 * classes
 */

namespace nw4r { namespace snd
{
	// [R89JEL]:/bin/RVL/Debug/mainD.elf:.debug::0x26c0f
	// NOTE: different from ketteiban: no remote fields
	class SoundPlayer
	{
	// methods
	public:
		// cdtors
		SoundPlayer();
		~SoundPlayer();

		// methods
		int GetPlayableSoundCount() const { return mPlayableCount; }
		f32 GetVolume() const { return mVolume; }
		inline void SetVolume(f32 volume);
		f32 GetLpfFreq() const { return mLpfFreq; }
		void SetLpfFreq(f32 freq);
		int GetDefaultOutputLine() const { return mOutputLineFlag; }
		f32 GetMainOutVolume() const { return mMainOutVolume; }
		f32 GetMainSend() const { return mMainSend; }
		f32 GetFxSend(int index) const { return mFxSend[index]; }
		void SetFxSend(AuxBus, f32);

		inline void SetPlayableSoundCount(int count);
		f32 GetRemoteOutVolume(int remote) const;

		int GetPlayingSoundCount() const { return mSoundList.GetSize(); }
		detail::BasicSound *GetLowestPrioritySound()
		{
			return &mPriorityList.GetFront();
		}

		void Update();
		inline void PauseAllSound(bool flag, int fadeFrames);
		inline void StopAllSound(int fadeFrames);

		inline void RemoveSoundList(detail::BasicSound *sound);
		bool detail_AppendSound(detail::BasicSound *sound);
		void detail_RemoveSound(detail::BasicSound *sound);
		void detail_SetPlayableSoundLimit(int limit);
		bool detail_CanPlaySound(int startPriority);

		inline void InsertPriorityList(detail::BasicSound *sound);
		inline void RemovePriorityList(detail::BasicSound *sound);
		void detail_SortPriorityList(detail::BasicSound *sound);
		void detail_SortPriorityList();

		detail::PlayerHeap *detail_AllocPlayerHeap(detail::BasicSound *sound);
		void detail_FreePlayerHeap(detail::BasicSound *sound);
		void detail_AppendPlayerHeap(detail::PlayerHeap *heap);

		// Apparently exists, needed in d/snd
		template <typename TForEachFunc>
		TForEachFunc ForEachSound(TForEachFunc pFunc, bool reverse) {
			if (reverse) {
				detail::BasicSound::SoundPlayerPlayLinkList::ReverseIterator it = mSoundList.GetBeginReverseIter();

				while (it != mSoundList.GetEndReverseIter()) {
					detail::BasicSound::SoundPlayerPlayLinkList::ReverseIterator curr = it;

					SoundHandle handle;
					handle.detail_AttachSoundAsTempHandle(&*curr);
					pFunc(handle);

					if (handle.IsAttachedSound()) {
						++it;
					}
				}
			} else {
				NW4R_RANGE_FOR_NO_AUTO_INC(it, mSoundList) {
					decltype(it) curItr = it++;
					SoundHandle handle;
					handle.detail_AttachSoundAsTempHandle(&*curItr);
					pFunc(handle);
				}
			}

			return pFunc;
		}

	// members
	private:
		detail::BasicSound::SoundPlayerPlayLinkList		mSoundList;				// size 0x0c, offset 0x00
		detail::BasicSound::SoundPlayerPriorityLinkList	mPriorityList;			// size 0x0c, offset 0x0c
		detail::PlayerHeap::LinkList					mHeapList;				// size 0x0c, offset 0x18
		int												mPlayableCount;			// size 0x04, offset 0x24
		int												mPlayableLimit;			// size 0x04, offset 0x28
		f32												mVolume;				// size 0x04, offset 0x2c
		f32												mLpfFreq;				// size 0x04, offset 0x30
		int												mOutputLineFlag;		// size 0x04, offset 0x34
		f32												mMainOutVolume;			// size 0x04, offset 0x38
		f32												mRemoteOutVolume[4];	// size 0x10, offset 0x3c
		f32												mMainSend;				// size 0x04, offset 0x4c
		f32												mFxSend[AUX_BUS_NUM];	// size 0x0c, offset 0x50
		friend struct SoundPlayerAccess;
	}; // size 0x5c
}} // namespace nw4r::snd

extern "C" {
void SoundPlayer_StopAllSound(nw4r::snd::SoundPlayer *self, int fadeFrames);
void SoundPlayer_PauseAllSound(nw4r::snd::SoundPlayer *self, bool flag, int fadeFrames);
void SoundPlayer_SetVolume(nw4r::snd::SoundPlayer *self, f32 volume);
void SoundPlayer_SetPlayableSound(nw4r::snd::SoundPlayer *self, int count);
}

namespace nw4r { namespace snd {
inline void SoundPlayer::StopAllSound(int fadeFrames) { SoundPlayer_StopAllSound(this, fadeFrames); }
inline void SoundPlayer::PauseAllSound(bool flag, int fadeFrames) { SoundPlayer_PauseAllSound(this, flag, fadeFrames); }
inline void SoundPlayer::SetVolume(f32 volume) { SoundPlayer_SetVolume(this, volume); }
inline void SoundPlayer::SetPlayableSoundCount(int count) { SoundPlayer_SetPlayableSound(this, count); }
}} // namespace nw4r::snd

#endif // NW4R_SND_SOUND_PLAYER_H
