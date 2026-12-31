#include <string.h>

#include <system/GhostWriter.hpp>

namespace System {

GhostWriter::GhostWriter() : mState(STATE_IDLE), _18(-1) {
  mBuffer = new u8[BUFFER_SIZE];
  mStreams[0] =
      new KPadFaceButtonsStream(mBuffer + 0 * KPadGhostButtonsStream::SIZE);
  mStreams[1] = new KPadDirectionButtonsStream(
      mBuffer + 1 * KPadGhostButtonsStream::SIZE);
  mStreams[2] =
      new KPadTrickButtonsStream(mBuffer + 2 * KPadGhostButtonsStream::SIZE);
  reset();
}

GhostWriter::~GhostWriter() {
  delete[] mBuffer;
  delete mStreams[0];
  delete mStreams[1];
  delete mStreams[2];
}

void GhostWriter::reset() {
  mState = STATE_IDLE;
  for (int i = 0; i < 3; i++) {
    mStreams[i]->reset();
  }
  mState = STATE_STOPPED;
}

u32 GhostWriter::save(u16* buffer) {
  memset(buffer, 0, HEADER_SIZE);

  u8* dest = (u8*)buffer;
  u16* sequenceCount = buffer;
  int offset = HEADER_SIZE;
  for (int i = 0; i < 3; i++) {
    const KPadGhostButtonsStream* stream = mStreams[i];
    int index = stream->getSequenceIndex();
    if (index < 0) {
      return 0;
    }

    *sequenceCount = index + 1;
    int size = *sequenceCount * stream->getSequenceSize();
    memcpy(dest + offset, mStreams[i]->mBuffer, size);
    sequenceCount++;
    offset += size;
  }
  return offset;
}

bool GhostWriter::hasSpace() const {
  int size = 0;
  for (int i = 0; i < 3; i++) {
    int index = mStreams[i]->getSequenceIndex();
    if (index < 0) {
      return false;
    }
    size += (index + 1) * mStreams[i]->getSequenceSize();
  }
  // Leave room for one more frame in every stream.
  return size + 6u < KPadGhostButtonsStream::SIZE;
}

void GhostWriter::writeFrame(u8 buttons, u8 stickX, u8 stickY, u8 trick) {
  if (mState != STATE_WRITING) {
    return;
  }

  mStreams[0]->writeFrame(buttons);
  mStreams[1]->writeFrame((stickX << 4) + stickY);
  mStreams[2]->writeFrame(trick);

  if (!hasSpace()) {
    mState = STATE_FINISHED;
  }
}

void KPadFaceButtonsStream::writeSequenceStart(u8* sequence, u8 value) const {
  KPadFaceSequence* face = reinterpret_cast<KPadFaceSequence*>(sequence);
  face->mValue = value;
  face->mFrames = 0;
}

void KPadFaceButtonsStream::writeIncrementSequenceFrames(u8* sequence) const {
  reinterpret_cast<KPadFaceSequence*>(sequence)->mFrames++;
}

bool KPadFaceButtonsStream::writeIsNewSequence(const u8* sequence,
                                               u8 value) const {
  const KPadFaceSequence* face =
      reinterpret_cast<const KPadFaceSequence*>(sequence);
  return face->mValue != value || face->mFrames >= 0xff;
}

u8 KPadFaceButtonsStream::readVal(const u8* sequence) const {
  return reinterpret_cast<const KPadFaceSequence*>(sequence)->mValue;
}

bool KPadFaceButtonsStream::readIsNewSequence(const u8* sequence) const {
  return reinterpret_cast<const KPadFaceSequence*>(sequence)->mFrames <=
         mSequenceFrames;
}

void KPadDirectionButtonsStream::writeSequenceStart(u8* sequence,
                                                    u8 value) const {
  KPadDirectionSequence* direction =
      reinterpret_cast<KPadDirectionSequence*>(sequence);
  direction->mValue = value;
  direction->mFrames = 0;
}

void KPadDirectionButtonsStream::writeIncrementSequenceFrames(
    u8* sequence) const {
  reinterpret_cast<KPadDirectionSequence*>(sequence)->mFrames++;
}

bool KPadDirectionButtonsStream::writeIsNewSequence(const u8* sequence,
                                                    u8 value) const {
  const KPadDirectionSequence* direction =
      reinterpret_cast<const KPadDirectionSequence*>(sequence);
  return direction->mValue != value || direction->mFrames >= 0xff;
}

u8 KPadDirectionButtonsStream::readVal(const u8* sequence) const {
  return reinterpret_cast<const KPadDirectionSequence*>(sequence)->mValue;
}

bool KPadDirectionButtonsStream::readIsNewSequence(const u8* sequence) const {
  return reinterpret_cast<const KPadDirectionSequence*>(sequence)->mFrames <=
         mSequenceFrames;
}

void KPadTrickButtonsStream::writeSequenceStart(u8* sequence, u8 value) const {
  KPadTrickSequence* trick = reinterpret_cast<KPadTrickSequence*>(sequence);
  trick->mValue = value;
  trick->mFrames = 0;
}

void KPadTrickButtonsStream::writeIncrementSequenceFrames(u8* sequence) const {
  reinterpret_cast<KPadTrickSequence*>(sequence)->mFrames++;
}

bool KPadTrickButtonsStream::writeIsNewSequence(const u8* sequence,
                                                u8 value) const {
  const KPadTrickSequence* trick =
      reinterpret_cast<const KPadTrickSequence*>(sequence);
  return trick->mValue != value || trick->mFrames >= 0xfff;
}

u8 KPadTrickButtonsStream::readVal(const u8* sequence) const {
  return reinterpret_cast<const KPadTrickSequence*>(sequence)->mValue;
}

bool KPadTrickButtonsStream::readIsNewSequence(const u8* sequence) const {
  return reinterpret_cast<const KPadTrickSequence*>(sequence)->mFrames <=
         mSequenceFrames;
}

} // namespace System
