#include "nw4r/snd/snd_BasicPlayer.h"

namespace nw4r {
namespace snd {
namespace detail {

BasicPlayer::BasicPlayer() : mId(0xFFFFFFFF) {
    mPlayerParamSet.Init();
}

void BasicPlayer::InitParam() {
    mPlayerParamSet.Init();
}

void BasicPlayer::SetFxSend(AuxBus bus, f32 send) {
    mPlayerParamSet.fxSend[bus] = send;
}

f32 BasicPlayer::GetFxSend(AuxBus bus) const {
    return mPlayerParamSet.fxSend[bus];
}

void BasicPlayer::SetRemoteOutVolume(int remote, f32 volume) {
    mPlayerParamSet.remoteOutVolume[remote] = volume;
}

f32 BasicPlayer::GetRemoteOutVolume(int remote) const {
    return mPlayerParamSet.remoteOutVolume[remote];
}

f32 BasicPlayer::GetRemoteSend(int remote) const {
    return mPlayerParamSet.remoteSend[remote];
}

f32 BasicPlayer::GetRemoteFxSend(int remote) const {
    return mPlayerParamSet.remoteFxSend[remote];
}

} // namespace detail
} // namespace snd
} // namespace nw4r
