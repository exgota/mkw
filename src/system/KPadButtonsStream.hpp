#pragma once

#include <rk_types.h>
#include <string.h>

#include <decomp.h>

namespace System {

//! @brief Run-length encoded button stream of a ghost.
class KPadGhostButtonsStream {
public:
  enum eState {
    STATE_WRITE = 0,
    STATE_READ  = 1,
    STATE_END   = 2,
  };

  //! @brief Size of the buffer of one stream.
  static const u32 SIZE = 0x276c;

  KPadGhostButtonsStream(u8* buffer)
      : mBuffer(buffer), mSequence(-1), mSize(SIZE), mState(STATE_END) {}
  KPadGhostButtonsStream()
      : mBuffer(nullptr), mSequence(-1), mSize(0x276c), mState(STATE_END) {}

  virtual void writeFrame(u8 value) = 0;          // [vt+0x08]
  virtual u8 readFrame() = 0;                     // [vt+0x0c]
  virtual int getSequenceSize() const = 0;        // [vt+0x10]

  int getSequenceIndex() const { return mSequence; }

  u8* getSequence() const {
    if (mSequence < 0) {
      return nullptr;
    }
    return mBuffer + getSequencesSize();
  }

  int getSequencesSize() const {
    int sequence = mSequence;
    return sequence * getSequenceSize();
  }

  void reset() {
    if (mBuffer != nullptr) {
      memset(mBuffer, 0, mSize);
    }
    mSequence = -1;
    mState = STATE_WRITE;
  }

  void start(eState state) {
    mSequence = -1;
    mSequenceFrames = 0;
    mState = state;
  }

public:
  u8* mBuffer;                                    // [this+0x04]
  int mSequence;                                  // [this+0x08]
  u32 mSize;                                      // [this+0x0c]
  s16 mSequenceFrames;                            // [this+0x10]
  int mState;                                     // [this+0x14]
};

static_assert(sizeof(KPadGhostButtonsStream) == 0x18);

//! @brief Stream operations shared by all streams with a given sequence type.
template <class T>
class KPadButtonsStream : public KPadGhostButtonsStream {
public:
  KPadButtonsStream() {}
  KPadButtonsStream(u8* buffer) : KPadGhostButtonsStream(buffer) {}

  void writeFrame(u8 value) override {
    if (mState != STATE_WRITE) {
      return;
    }

    bool isNewSequence = false;
    if (getSequenceIndex() < 0) {
      mSequence = 0;
      isNewSequence = true;
    } else if (writeIsNewSequence(getSequence(), value)) {
      isNewSequence = true;
      mSequence++;
      if (mSequence * getSequenceSize() > mSize) {
        mState = STATE_END;
      }
    }

    if (mState == STATE_WRITE) {
      u8* sequence = getSequence();
      if (isNewSequence) {
        writeSequenceStart(sequence, value);
      }
      writeIncrementSequenceFrames(sequence);
    }
  }

  u8 readFrame() override {
    if (mState != STATE_READ) {
      return 0;
    }

    bool isNewSequence = false;
    if (getSequenceIndex() < 0) {
      mSequence = 0;
      isNewSequence = true;
    } else if (readIsNewSequence(getSequence())) {
      isNewSequence = true;
      mSequence++;
      if (mSequence * getSequenceSize() >= mSize) {
        mState = STATE_END;
      }
    }

    if (mState == STATE_READ) {
      u8* sequence = getSequence();
      if (isNewSequence) {
        mSequenceFrames = 0;
      }
      mSequenceFrames++;
      return readVal(sequence);
    }

    return 0;
  }

  int getSequenceSize() const override { return sizeof(T); }

  // [vt+0x14]
  virtual void writeSequenceStart(u8* sequence, u8 value) const = 0;
  // [vt+0x18]
  virtual void writeIncrementSequenceFrames(u8* sequence) const = 0;
  // [vt+0x1c]
  virtual bool writeIsNewSequence(const u8* sequence, u8 value) const = 0;
  // [vt+0x20]
  virtual u8 readVal(const u8* sequence) const = 0;
  // [vt+0x24]
  virtual bool readIsNewSequence(const u8* sequence) const = 0;

};

struct KPadFaceSequence { u8 mValue; u8 mFrames; };
struct KPadDirectionSequence { u8 mValue; u8 mFrames; };
struct KPadTrickSequence { u16 mValue : 4; u16 mFrames : 12; };

class KPadFaceButtonsStream : public KPadButtonsStream<KPadFaceSequence> {
public:
  KPadFaceButtonsStream() {}
  KPadFaceButtonsStream(u8* buffer)
      : KPadButtonsStream<KPadFaceSequence>(buffer) {}

  void writeSequenceStart(u8* sequence, u8 value) const override;
  void writeIncrementSequenceFrames(u8* sequence) const override;
  bool writeIsNewSequence(const u8* sequence, u8 value) const override;
  u8 readVal(const u8* sequence) const override;
  bool readIsNewSequence(const u8* sequence) const override;
};

class KPadDirectionButtonsStream : public KPadButtonsStream<KPadDirectionSequence> {
public:
  KPadDirectionButtonsStream() {}
  KPadDirectionButtonsStream(u8* buffer)
      : KPadButtonsStream<KPadDirectionSequence>(buffer) {}

  void writeSequenceStart(u8* sequence, u8 value) const override;
  void writeIncrementSequenceFrames(u8* sequence) const override;
  bool writeIsNewSequence(const u8* sequence, u8 value) const override;
  u8 readVal(const u8* sequence) const override;
  bool readIsNewSequence(const u8* sequence) const override;
};

class KPadTrickButtonsStream : public KPadButtonsStream<KPadTrickSequence> {
public:
  KPadTrickButtonsStream() {}
  KPadTrickButtonsStream(u8* buffer)
      : KPadButtonsStream<KPadTrickSequence>(buffer) {}

  void writeSequenceStart(u8* sequence, u8 value) const override;
  void writeIncrementSequenceFrames(u8* sequence) const override;
  bool writeIsNewSequence(const u8* sequence, u8 value) const override;
  u8 readVal(const u8* sequence) const override;
  bool readIsNewSequence(const u8* sequence) const override;
};

} // namespace System
