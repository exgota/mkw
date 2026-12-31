#include "nw4r/snd/snd_MmlSeqTrack.h"

/*******************************************************************************
 * headers
 */

#include "nw4r/snd/snd_MmlParser.h"

/*******************************************************************************
 * functions
 */

namespace nw4r { namespace snd { namespace detail {

MmlSeqTrack::MmlSeqTrack()
{
}

MmlSeqTrack::ParseResult MmlSeqTrack::Parse(bool doNoteOn)
{
	return mParser->Parse(this, doNoteOn);
}

}}} // namespace nw4r::snd::detail
