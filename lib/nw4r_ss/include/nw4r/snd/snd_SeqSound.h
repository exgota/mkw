#ifndef NW4R_SND_SEQ_SOUND_H
#define NW4R_SND_SEQ_SOUND_H

/*******************************************************************************
 * headers
 */

#include "common.h"

#include "nw4r/snd/snd_BasicSound.h"
#include "nw4r/snd/snd_debug.h"
#include "nw4r/snd/snd_SeqPlayer.h"
#include "nw4r/snd/snd_Task.h"

#include "nw4r/ut/ut_LinkList.h"

/*******************************************************************************
 * types
 */

// forward declarations
namespace nw4r { namespace snd { namespace detail { class NoteOnCallback; }}}
namespace nw4r { namespace snd { namespace detail { class SeqTrackAllocator; }}}
namespace nw4r { namespace snd { namespace detail { template <class> class SoundInstanceManager; }}}
namespace nw4r { namespace snd { class SeqSoundHandle; }}

namespace nw4r { namespace ut { namespace detail { class RuntimeTypeInfo; }}}
namespace nw4r { namespace ut { class FileStream; }}

namespace nw4r { namespace snd { namespace detail { class SeqSound; }}}

extern "C" {
void SeqSound_SetTempoRatio(nw4r::snd::detail::SeqSound *self, f32 tempo);
void SeqSound_SetTrackVolume(nw4r::snd::detail::SeqSound *self, u32 trackFlags, f32 volume);
bool SeqSound_WriteVariable(nw4r::snd::detail::SeqSound *self, int varNo, s16 value);
u32 SeqSound_GetTick(const nw4r::snd::detail::SeqSound *self);
}

/*******************************************************************************
 * classes and functions
 */

namespace nw4r { namespace snd { namespace detail
{
	// [R89JEL]:/bin/RVL/Debug/mainD.elf:.debug::0x2ed0a
	class SeqSound : public BasicSound
	{
	// typedefs
	public:
		/* redeclare with this class instead of BasicSound for
		 * SoundInstanceManager
		 */
		typedef ut::LinkList<SeqSound, 0xe0> PriorityLinkList;

	// nested types
	public:
		// [R89JEL]:/bin/RVL/Debug/mainD.elf:.debug::0x2eb5e
		class SeqLoadTask : public Task
		{
		// typedefs
		public:
			typedef void Callback(bool result, void const *seqBase,
			                      void *userData);

		// methods
		public:
			// cdtors
			inline SeqLoadTask();

			// virtual function ordering
			// vtable Task
			virtual void Execute();
			virtual void Cancel();
			virtual void OnCancel();

		// members
		public:
			/* base Task */					// size 0x10, offset 0x00
			ut::FileStream	*mFileStream;	// size 0x04, offset 0x10
			void			*mBuffer;		// size 0x04, offset 0x14
			int				mBufferSize;	// size 0x04, offset 0x18
			Callback		*mCallback;		// size 0x04, offset 0x1c
			void			*mCallbackData;	// size 0x04, offset 0x20
		}; // size 0x24

	// methods
	public:
		// cdtors
		SeqSound(SoundInstanceManager<SeqSound> *manager, int priority,
		         int ambientPriority);

		// virtual function ordering
		// vtable BasicSound
		virtual ut::detail::RuntimeTypeInfo const *GetRuntimeTypeInfo() const
		{
			return &typeInfo;
		}
		virtual void Shutdown();
		virtual bool IsPrepared() const { return mPreparedFlag; }
		virtual bool IsAttachedTempSpecialHandle();
		virtual void DetachTempSpecialHandle();
		virtual void InitParam();
		virtual BasicPlayer &GetBasicPlayer() { return mSeqPlayer; }
		virtual BasicPlayer const &GetBasicPlayer() const { return mSeqPlayer; }
		virtual void OnUpdatePlayerPriority();

		// methods
		SeqPlayer::SetupResult Setup(SeqTrackAllocator *trackAllocator,
		                             u32 allocTracks,
		                             NoteOnCallback *callback);
		void Prepare(void const *seqBase, s32 seqOffset,
		             SeqPlayer::OffsetType startOffsetType, int startOffset);
		void Prepare(ut::FileStream *fileStream, s32 seqOffset,
		             SeqPlayer::OffsetType startOffsetType, int startOffset);

		void *GetFileStreamBuffer() { return mFileStreamBuffer; }
		s32 GetFileStreamBufferSize() { return sizeof mFileStreamBuffer; }

		void SetReleasePriorityFix(bool fix);
		inline void SetTempoRatio(f32 tempo) { SeqSound_SetTempoRatio(this, tempo); }
		void SetChannelPriority(int priority);
		void SetSeqUserprocCallback(SeqPlayer::SeqUserprocCallback *callback,
		                            void *arg);

		inline void Skip(SeqPlayer::OffsetType offsetType, int offset);

		inline bool LoadData(SeqLoadTask::Callback *callback,
		              void *callbackArg);

		static void NotifyLoadAsyncEndSeqData(bool result, void const *seqBase,
		                                      void *userData);

		void SetTrackMute(u32 trackFlags, SeqMute mute);
		void SetTrackSilence(u32 trackFlags, bool silence, int fadeFrames);
		inline void SetTrackVolume(u32 trackFlags, f32 volume) { SeqSound_SetTrackVolume(this, trackFlags, volume); }
		void SetTrackPitch(u32 trackFlags, f32 pitch);
		bool ReadVariable(int varNo, s16 *value) const;
		inline bool WriteVariable(int varNo, s16 value) { return SeqSound_WriteVariable(this, varNo, value); }
		static bool WriteGlobalVariable(int varNo, s16 value);
		bool WriteTrackVariable(int trackNo, int varNo, s16 value);
		inline u32 GetTick() const { return SeqSound_GetTick(this); }

		static DebugSoundType GetSoundType()
		{
			return DEBUG_SOUND_TYPE_SEQSOUND;
		}

	// static members
	public:
		static int const FILE_STREAM_BUFFER_SIZE = 128;

		static ut::detail::RuntimeTypeInfo const typeInfo;

	// members
	private:
		/* base BasicSound */														// size 0x100, offset 0x000
		SeqPlayer						mSeqPlayer;									// size 0x154, offset 0x100
		SeqSoundHandle					*mTempSpecialHandle;						// size 0x004, offset 0x254
		SoundInstanceManager<SeqSound>	*mManager;									// size 0x004, offset 0x258
		s32								mSeqOffset;									// size 0x004, offset 0x25c
		SeqPlayer::OffsetType			mStartOffsetType;							// size 0x004, offset 0x260
		int								mStartOffset;								// size 0x004, offset 0x264
		bool							volatile mLoadingFlag;						// size 0x001, offset 0x268
		bool							volatile mPreparedFlag;						// size 0x001, offset 0x269
		/* 2 bytes padding */
		ut::FileStream					*mFileStream;								// size 0x004, offset 0x26c
		int								mFileStreamBuffer[FILE_STREAM_BUFFER_SIZE];	// size 0x200, offset 0x2a0
		SeqLoadTask						mSeqLoadTask;								// size 0x024, offset 0x4a0

	// friends
	private:
		friend class snd::SeqSoundHandle;
		friend void ::SeqSound_SetTempoRatio(SeqSound *, f32);
		friend void ::SeqSound_SetTrackVolume(SeqSound *, u32, f32);
		friend bool ::SeqSound_WriteVariable(SeqSound *, int, s16);
		friend unsigned long ::SeqSound_GetTick(const SeqSound *);
	}; // size 0x4c4
}}} // namespace nw4r::snd::detail

#endif // NW4R_SND_SEQ_SOUND_H
