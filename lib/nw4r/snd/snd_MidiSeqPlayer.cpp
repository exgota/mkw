#include <nw4r/snd.h>

namespace nw4r {
namespace snd {
namespace detail {

// Nothing uses this class, so the linker drops its constructor and vtable. It leaves the inline functions of
// SeqPlayer, because this is the first object that has them.
class MidiSeqPlayer : public SeqPlayer {
public:
    MidiSeqPlayer();
    virtual void ChannelCallback(Channel* pChannel);
};

MidiSeqPlayer::MidiSeqPlayer() {}

void MidiSeqPlayer::ChannelCallback(Channel* /* pChannel */) {}

} // namespace detail
} // namespace snd
} // namespace nw4r
