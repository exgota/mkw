#include "nw4r/snd/snd_MmlSeqTrackAllocator.h"

/*******************************************************************************
 * headers
 */

#include "common.h"

#include "nw4r/snd/snd_MmlSeqTrack.h"

/*******************************************************************************
 * functions
 */

namespace nw4r { namespace snd { namespace detail {

SeqTrack *MmlSeqTrackAllocator::AllocTrack(SeqPlayer *player)
{
	MmlSeqTrack *track = mTrackPool.Alloc();
	if (track != nullptr)
	{
		track->SetSeqPlayer(player);
		track->SetMmlParser(mParser);
	}

	return track;
}

void MmlSeqTrackAllocator::FreeTrack(SeqTrack *track)
{
	track->SetSeqPlayer(nullptr);
	mTrackPool.Free(static_cast<MmlSeqTrack *>(track));
}

u32 MmlSeqTrackAllocator::Create(void *buffer, u32 size)
{
	return mTrackPool.Create(buffer, size);
}

void MmlSeqTrackAllocator::Destroy(void *buffer, u32 size)
{
	mTrackPool.Destroy(buffer, size);
}

}}} // namespace nw4r::snd::detail
