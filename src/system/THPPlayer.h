#pragma once

#include <rk_types.h>

// The game's copy of the THP player from the console's SDK samples.

#ifdef __cplusplus
extern "C" {
#endif

enum {
  THP_PLAYER_STOP,
  THP_PLAYER_PREPARE,
  THP_PLAYER_PLAY,
  THP_PLAYER_PLAYED,
  THP_PLAYER_PAUSE,
};

enum { THP_PLAY_ONE_SHOT, THP_PLAY_LOOP };

typedef struct THPVideoInfo {
  u32 width;
  u32 height;
  u32 type;
} THPVideoInfo;

typedef struct THPTextureSet {
  void* y;                                        // [this+0x00]
  void* u;                                        // [this+0x04]
  void* v;                                        // [this+0x08]
  s32 frame;                                      // [this+0x0c]
} THPTextureSet;

//! @brief A decoded frame with its size.
typedef struct THPTexture {
  void* y;                                        // [this+0x00]
  void* u;                                        // [this+0x04]
  void* v;                                        // [this+0x08]
  u16 width;                                      // [this+0x0c]
  u16 height;                                     // [this+0x0e]
} THPTexture;

typedef struct THPPlayer {
  u8 _000[0xc0];
  s32 startFrame;                                 // [this+0x0c0]
  u8 _0c4[0xf8 - 0xc4];
  THPTextureSet* shownTexture;                    // [this+0x0f8]
  u8 _0fc[0x1f0 - 0xfc];
} THPPlayer;

extern THPPlayer sTHPPlayer;

BOOL THPPlayerInit(s32 audioSystem);
void THPPlayerQuit(void);
BOOL THPPlayerOpen(const char* path, BOOL isOnMemory);
BOOL THPPlayerClose(void);
u32 THPPlayerCalcNeedMemory(void);
BOOL THPPlayerSetBuffer(void* buffer);
BOOL THPPlayerPrepare(s32 frame, s32 playFlag, s32 audioTrack);
BOOL THPPlayerPlay(void);
void THPPlayerStop(void);
BOOL THPPlayerPause(void);
BOOL THPPlayerGetVideoInfo(THPVideoInfo* info);
s32 THPPlayerGetState(void);
void THPPlayerDrawDone(void);
BOOL THPPlayerSetVolume(s32 volume, s32 duration);
s32 THPPlayerGetVolume(void);

#ifdef __cplusplus
}
#endif
