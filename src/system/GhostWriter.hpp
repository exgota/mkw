#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <system/KPadButtonsStream.hpp>

namespace System {

//! @brief Records the inputs of a player for a ghost file.
class GhostWriter {
public:
  static const int BUFFER_SIZE = 0x7644;
  static const int HEADER_SIZE = 0x8;

  enum eState {
    STATE_IDLE     = 0,
    STATE_WRITING  = 1,
    STATE_STOPPED  = 2,
    STATE_FINISHED = 3,
  };

  GhostWriter();
  virtual ~GhostWriter();                         // [vt+0x08]

  void reset();

  //! @brief Copy the streams in ghost file layout, returns the size.
  u32 save(u16* buffer);
  bool hasSpace() const;
  void writeFrame(u8 buttons, u8 stickX, u8 stickY, u8 trick);

public:
  //! @brief Face buttons, directions and tricks.
  KPadGhostButtonsStream* mStreams[3];            // [this+0x04]
  u8* mBuffer;                                    // [this+0x10]
  int mState;                                     // [this+0x14]
  s8 _18;
};

static_assert(sizeof(GhostWriter) == 0x1c);

} // namespace System
