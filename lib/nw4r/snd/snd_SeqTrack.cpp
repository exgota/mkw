#include "nw4r/snd/snd_SeqTrack.h"

/*******************************************************************************
 * headers
 */

#include "common.h"

#include "nw4r/snd/snd_Channel.h"
#include "nw4r/snd/snd_global.h"
#include "nw4r/snd/snd_NoteOnCallback.h"
#include "nw4r/snd/snd_SeqPlayer.h"
#include "nw4r/snd/snd_SoundThread.h"

#include "nw4r/ut/ut_algorithm.h"

/*******************************************************************************
 * functions
 */

namespace nw4r { namespace snd { namespace detail {

void SeqTrack::SetPlayerTrackNo(int playerTrackNo)
{
	mPlayerTrackNo = playerTrackNo;
}

SeqTrack::SeqTrack() :
	mOpenFlag		(false),
	mSeqPlayer		(nullptr),
	mChannelList	(nullptr)
{
	InitParam();
}

SeqTrack::~SeqTrack()
{
	Close();
}

void SeqTrack::InitParam()
{
	mExtVolume = 1.0f;
	mExtPitch = 1.0f;
	mExtPan = 0.0f;
	mExtSurroundPan = 0.0f;
	mPanRange = 1.0f;
	mExtLpfFreq = 0.0f;
	mExtMainSend = 0.0f;
	for (int i = 0; i < AUX_BUS_NUM; i++)
	{
		mExtFxSend[i] = 0.0f;
	}
	for (int i = 0; i < 4; i++)
	{
		mExtRemoteSend[i] = 0.0f;
		mExtRemoteFxSend[i] = 0.0f;
	}

	mParserTrackParam.baseAddr = nullptr;
	mParserTrackParam.currentAddr = nullptr;
	mParserTrackParam.noteWaitFlag = true;
	mParserTrackParam.tieFlag = false;
	mParserTrackParam.cmpFlag = true;
	mParserTrackParam.callStackDepth = 0;

	mParserTrackParam.bankNo = 0;
	mParserTrackParam.prgNo = 0;
	mParserTrackParam.priority = DEFAULT_PRIORITY;
	mParserTrackParam.wait = 0;

	mParserTrackParam.muteFlag = false;
	mParserTrackParam.silenceFlag = false;
	mParserTrackParam.noteFinishWait = false;
	mParserTrackParam.portaFlag = false;
	mParserTrackParam.damperFlag = false;

	mParserTrackParam.volume.InitValue(127);
	mParserTrackParam.pan.InitValue(0);
	mParserTrackParam.surroundPan.InitValue(0);

	mParserTrackParam.volume2 = 127;
	mParserTrackParam.initPan = 0;
	mParserTrackParam.pitchBend = 0;

	mParserTrackParam.attack = INVALID_ENVELOPE;
	mParserTrackParam.decay = INVALID_ENVELOPE;
	mParserTrackParam.sustain = INVALID_ENVELOPE;
	mParserTrackParam.release = INVALID_ENVELOPE;
	mParserTrackParam.envHold = INVALID_ENVELOPE;

	mParserTrackParam.mainSend = 127;
	for (int i = 0; i < AUX_BUS_NUM; i++)
	{
		mParserTrackParam.fxSend[i] = 0;
	}
	mParserTrackParam.lpfFreq = 64;

	mParserTrackParam.bendRange = DEFAULT_BENDRANGE;
	mParserTrackParam.portaKey = DEFAULT_PORTA_KEY;
	mParserTrackParam.portaTime = 0;
	mParserTrackParam.sweepPitch = 0.0f;
	mParserTrackParam.transpose = 0;

	mParserTrackParam.lfoParam.Init();
	mParserTrackParam.lfoTarget = Channel::LFO_TARGET_PITCH;

	for (int i = 0; i < TRACK_VARIABLE_NUM; i++)
	{
		mTrackVariable[i] = -1;
	}
}

void SeqTrack::SetSeqData(void const *seqBase, s32 seqOffset)
{
	mParserTrackParam.baseAddr = static_cast<byte_t const *>(seqBase);
	mParserTrackParam.currentAddr = mParserTrackParam.baseAddr + seqOffset;
}

void SeqTrack::Open()
{
	mParserTrackParam.noteFinishWait = false;
	mParserTrackParam.callStackDepth = 0;
	mParserTrackParam.wait = 0;
	mOpenFlag = true;
}

void SeqTrack::Close()
{
	SoundThread::AutoLock lock;

	ReleaseAllChannel(-1);
	FreeAllChannel();
	mOpenFlag = false;
}

void SeqTrack::UpdateChannelLength()
{
	SoundThread::AutoLock lock;

	if (!mOpenFlag)
		return;

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		if (channel->GetLength() > 0)
			channel->SetLength(channel->GetLength() - 1);

		if (channel->GetLength() == 0 && !channel->IsRelease())
		{
			if (!mParserTrackParam.damperFlag)
				channel->NoteOff();
		}

		if (!channel->IsAutoUpdateSweep())
			channel->UpdateSweep(1);
	}
}

int SeqTrack::ParseNextTick(bool doNoteOn)
{
	SoundThread::AutoLock lock;

	if (!mOpenFlag)
		return 0;

	mParserTrackParam.volume.Update();
	mParserTrackParam.pan.Update();
	mParserTrackParam.surroundPan.Update();

	if (mParserTrackParam.noteFinishWait)
	{
		if (mChannelList != nullptr)
			return 1;

		mParserTrackParam.noteFinishWait = false;
	}

	if (mParserTrackParam.wait > 0 && --mParserTrackParam.wait > 0)
		return 1;

	if (mParserTrackParam.currentAddr != nullptr)
	{
		while (mParserTrackParam.wait == 0 && !mParserTrackParam.noteFinishWait)
		{
			if (Parse(doNoteOn) == PARSE_RESULT_FINISH)
				return -1;
		}
	}

	return 1;
}

void SeqTrack::StopAllChannel()
{
	SoundThread::AutoLock lock;

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		Channel::FreeChannel(channel);
		channel->Stop();
	}

	mChannelList = nullptr;
}

void SeqTrack::ReleaseAllChannel(int release)
{
	SoundThread::AutoLock lock;

	UpdateChannelParam();

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		if (channel->IsActive())
		{
			if (release >= 0)
				channel->SetRelease(static_cast<u8>(release));

			channel->Release();
		}
	}
}

void SeqTrack::PauseAllChannel(bool flag)
{
	SoundThread::AutoLock lock;

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		if (channel->IsActive() && flag != channel->IsPause())
			channel->Pause(flag);
	}
}

void SeqTrack::AddChannel(Channel *channel)
{
	SoundThread::AutoLock lock;

	channel->SetNextTrackChannel(mChannelList);
	mChannelList = channel;
}

void SeqTrack::UpdateChannelParam()
{
	SoundThread::AutoLock lock;

	if (!mOpenFlag)
		return;

	if (mChannelList == nullptr)
		return;

	f32 volume = 1.0f;
	f32 trackVol = mParserTrackParam.volume.GetValue() / 127.0f;
	f32 trackVol2 = mParserTrackParam.volume2 / 127.0f;
	f32 playerVol = mSeqPlayer->GetParserPlayerParam().volume / 127.0f;
	volume *= trackVol * trackVol;
	volume *= trackVol2 * trackVol2;
	volume *= playerVol * playerVol;
	volume *= mExtVolume;
	volume *= mSeqPlayer->GetVolume();

	f32 pitch = (mParserTrackParam.pitchBend / 128.0f) * mParserTrackParam.bendRange;

	f32 pitchRatio = 1.0f;
	pitchRatio *= mSeqPlayer->GetPitch();
	pitchRatio *= mExtPitch;

	f32 pan = 0.0f;
	pan += ut::Clamp(mParserTrackParam.pan.GetValue() / 63.0f, -1.0f, 1.0f);
	pan *= mPanRange;
	pan *= mSeqPlayer->GetPanRange();
	pan += mExtPan;
	pan += mSeqPlayer->GetPan();

	f32 surroundPan = 0.0f;
	surroundPan += ut::Clamp(mParserTrackParam.surroundPan.GetValue() / 63.0f, 0.0f, 2.0f);
	surroundPan += mExtSurroundPan;
	surroundPan += mSeqPlayer->GetSurroundPan();

	f32 lpfFreq = 0.0f;
	lpfFreq += (mParserTrackParam.lpfFreq - 64) / 64.0f;
	lpfFreq += mExtLpfFreq;
	lpfFreq += mSeqPlayer->GetLpfFreq();

	int remoteFilter = 0;
	remoteFilter += mSeqPlayer->GetRemoteFilter();

	f32 mainSend = 0.0f;
	mainSend += mParserTrackParam.mainSend / 127.0f - 1.0f;
	mainSend += mExtMainSend;
	mainSend += mSeqPlayer->GetMainSend();

	f32 fxSend[AUX_BUS_NUM];
	for (int i = 0; i < AUX_BUS_NUM; i++)
	{
		fxSend[i] = 0.0f;
		fxSend[i] += mParserTrackParam.fxSend[i] / 127.0f;
		fxSend[i] += mExtFxSend[i];
		fxSend[i] += mSeqPlayer->GetFxSend(static_cast<AuxBus>(i));
	}

	f32 remoteSend[4];
	f32 remoteFxSend[4];
	for (int i = 0; i < 4; i++)
	{
		remoteSend[i] = 0.0f;
		remoteSend[i] += mSeqPlayer->GetRemoteSend(i);
		remoteFxSend[i] = 0.0f;
		remoteFxSend[i] += mSeqPlayer->GetRemoteFxSend(i);
	}

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		channel->SetUserVolume(volume);
		channel->SetUserPitch(pitch);
		channel->SetUserPitchRatio(pitchRatio);
		channel->SetUserPan(pan);
		channel->SetUserSurroundPan(surroundPan);
		channel->SetUserLpfFreq(lpfFreq);
		channel->SetRemoteFilter(remoteFilter);
		channel->SetOutputLine(mSeqPlayer->GetOutputLine());
		channel->SetMainOutVolume(mSeqPlayer->GetMainOutVolume());
		channel->SetMainSend(mainSend);

		for (int i = 0; i < AUX_BUS_NUM; i++)
		{
			channel->SetFxSend(static_cast<AuxBus>(i), fxSend[i]);
		}

		for (int i = 0; i < 4; i++)
		{
			channel->SetRemoteOutVolume(i, mSeqPlayer->GetRemoteOutVolume(i));
			channel->SetRemoteSend(i, remoteSend[i]);
			channel->SetRemoteFxSend(i, remoteFxSend[i]);
		}

		for (int i = 0; i < mSeqPlayer->GetVoiceOutCount(); i++)
		{
			channel->SetVoiceOutParam(i, mSeqPlayer->GetVoiceOutParam(i));
		}

		channel->SetLfoParam(mParserTrackParam.lfoParam);
		channel->SetLfoTarget(
			static_cast<Channel::LfoTarget>(mParserTrackParam.lfoTarget));
	}
}

void SeqTrack::FreeAllChannel()
{
	SoundThread::AutoLock lock;

	for (Channel *channel = mChannelList; channel != nullptr;
	     channel = channel->GetNextTrackChannel())
	{
		Channel::FreeChannel(channel);
	}

	mChannelList = nullptr;
}

void SeqTrack::ChannelCallbackFunc(Channel *dropChannel,
                                   Channel::ChannelCallbackStatus status,
                                   u32 userData)
{
	SoundThread::AutoLock lock;

	SeqTrack *track = reinterpret_cast<SeqTrack *>(userData);

	if (status == Channel::CALLBACK_STATUS_STOPPED ||
	    status == Channel::CALLBACK_STATUS_FINISH)
	{
		Channel::FreeChannel(dropChannel);
	}

	if (track->mSeqPlayer != nullptr)
		track->mSeqPlayer->ChannelCallback(dropChannel);

	if (track->mChannelList == dropChannel)
	{
		track->mChannelList = dropChannel->GetNextTrackChannel();
		return;
	}

	Channel *channel = track->mChannelList;
	while (channel->GetNextTrackChannel() != nullptr)
	{
		if (channel->GetNextTrackChannel() == dropChannel)
		{
			channel->SetNextTrackChannel(dropChannel->GetNextTrackChannel());
			return;
		}
		channel = channel->GetNextTrackChannel();
	}
}

void SeqTrack::SetMute(SeqMute mute)
{
	SoundThread::AutoLock lock;

	switch (mute)
	{
	case MUTE_OFF:
		mParserTrackParam.muteFlag = false;
		break;

	case MUTE_STOP:
		StopAllChannel();
		mParserTrackParam.muteFlag = true;
		break;

	case MUTE_RELEASE:
		ReleaseAllChannel(-1);
		FreeAllChannel();
		mParserTrackParam.muteFlag = true;
		break;

	case MUTE_NO_STOP:
		mParserTrackParam.muteFlag = true;
		break;
	}
}

void SeqTrack::SetVolume(f32 volume)
{
	mExtVolume = volume;
}

void SeqTrack::SetPitch(f32 pitch)
{
	mExtPitch = pitch;
}

s16 volatile *SeqTrack::GetVariablePtr(int varNo)
{
	if (varNo < TRACK_VARIABLE_NUM)
		return &mTrackVariable[varNo];

	return nullptr;
}

Channel *SeqTrack::NoteOn(int key, int velocity, s32 length, bool tieFlag)
{
	SoundThread::AutoLock lock;

	SeqPlayer *player = mSeqPlayer;
	Channel *channel = nullptr;

	if (tieFlag)
	{
		channel = mChannelList;
		if (channel != nullptr)
		{
			channel->SetKey(static_cast<u8>(key));
			f32 initVolume = velocity / 127.0f;
			initVolume *= initVolume;
			channel->SetInitVolume(initVolume);
		}
	}

	if (mParserTrackParam.monophonicFlag)
	{
		channel = mChannelList;
		if (channel != nullptr)
		{
			if (channel->IsRelease())
			{
				channel->Stop();
				channel = nullptr;
			}
			else
			{
				channel->SetKey(static_cast<u8>(key));
				f32 initVolume = velocity / 127.0f;
				initVolume *= initVolume;
				channel->SetInitVolume(initVolume);
				channel->SetLength(length);
			}
		}
	}

	if (channel == nullptr)
	{
		NoteOnInfo noteOnInfo = {
			0, 0, 0, 0, 0, 0, 0,
			ChannelCallbackFunc,
			0
		};

		noteOnInfo.prgNo = mParserTrackParam.prgNo;
		noteOnInfo.key = key;
		noteOnInfo.velocity = velocity;
		noteOnInfo.length = tieFlag ? -1 : length;
		noteOnInfo.initPan = mParserTrackParam.initPan;
		SeqPlayer::ParserPlayerParam &playerParam = player->GetParserPlayerParam();
		noteOnInfo.priority =
			playerParam.priority + mParserTrackParam.priority;
		noteOnInfo.voiceOutCount = mSeqPlayer->GetVoiceOutCount();
		noteOnInfo.channelCallbackData = reinterpret_cast<u32>(this);

		channel = mSeqPlayer->NoteOn(mParserTrackParam.bankNo, noteOnInfo);
		if (channel == nullptr)
			return nullptr;

		if (channel->GetAlternateAssignId() > 0)
		{
			for (Channel *ch = mChannelList; ch != nullptr;
			     ch = ch->GetNextTrackChannel())
			{
				if (ch->GetAlternateAssignId() == channel->GetAlternateAssignId())
					ch->Release();
			}
		}

		AddChannel(channel);
	}

	if (mParserTrackParam.attack <= MAX_ENVELOPE_VALUE)
		channel->SetAttack(mParserTrackParam.attack);

	if (mParserTrackParam.decay <= MAX_ENVELOPE_VALUE)
		channel->SetDecay(mParserTrackParam.decay);

	if (mParserTrackParam.sustain <= MAX_ENVELOPE_VALUE)
		channel->SetSustain(mParserTrackParam.sustain);

	if (mParserTrackParam.release <= MAX_ENVELOPE_VALUE)
		channel->SetRelease(mParserTrackParam.release);

	if (mParserTrackParam.envHold <= MAX_ENVELOPE_VALUE)
		channel->SetHold(mParserTrackParam.envHold);

	f32 sweepPitch = mParserTrackParam.sweepPitch;
	if (mParserTrackParam.portaFlag)
		sweepPitch += mParserTrackParam.portaKey - key;

	if (mParserTrackParam.portaTime == 0)
	{
		channel->SetSweepParam(sweepPitch, length, false);
	}
	else
	{
		int time = mParserTrackParam.portaTime;
		time = time * time;
		f32 absPitch = sweepPitch >= 0.0f ? sweepPitch : -sweepPitch;
		int sweepTime = static_cast<int>(time * absPitch) >> 5;
		sweepTime *= 5;
		channel->SetSweepParam(sweepPitch, sweepTime, true);
	}

	mParserTrackParam.portaKey = static_cast<u8>(key);

	channel->SetSilence(mParserTrackParam.silenceFlag != false, 0);
	channel->SetReleasePriorityFix(mSeqPlayer->IsReleasePriorityFix());
	channel->SetPanMode(mSeqPlayer->GetPanMode());
	channel->SetPanCurve(mSeqPlayer->GetPanCurve());

	return channel;
}

}}} // namespace nw4r::snd::detail
