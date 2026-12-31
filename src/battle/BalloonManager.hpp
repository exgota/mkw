#pragma once

#include <rk_types.h>

namespace Battle {

//! A balloon of a balloon battle. Only what the game modes need is known here.
class Balloon {
public:
  u8 _00[0xb1];
  u8 mTeam; //!< 0xb1
};

//! All balloons of a balloon battle. Only what the game modes need is known here.
class BalloonManager {
public:
  struct PlayerBalloons {
    Balloon* getBalloon(u8 index) const { return balloons[index]; }

    u8 count;
    Balloon* balloons[5];
  };

  u8 getBalloonCount(u8 playerId) const { return mPlayers[playerId].count; }
  Balloon* getBalloon(u8 playerId, u8 index) const { return mPlayers[playerId].balloons[index]; }

  u8 _000[0x3c4];
  PlayerBalloons mPlayers[12]; //!< 0x3c4
  u32 mFrame;                  //!< 0x4e4
  u32 mStartFrame;             //!< 0x4e8
  bool mIsMoved[12];           //!< 0x4ec, this frame the player was put to another place
};

} // namespace Battle

extern "C" {
//! The only balloon manager, or null outside of balloon battles
extern Battle::BalloonManager* lbl_1_bss_7068;

// How many frames it takes until the balloons start to move, and how many lie between two of them
extern const u32 lbl_1_rodata_228E8; // new balloons
extern const u32 lbl_1_rodata_228EC;
extern const u32 lbl_1_rodata_228F0; // balloons lost by a hit
extern const u32 lbl_1_rodata_228F4;
extern const u32 lbl_1_rodata_228F8; // balloons lost by a fall
extern const u32 lbl_1_rodata_228FC;
extern const u32 lbl_1_rodata_22900; // stolen balloons
extern const u32 lbl_1_rodata_22904;

//! Gives balloons to a player.
void fn_1_359A40(Battle::BalloonManager* self, u8 playerId, u8 team, BOOL isAnimated, u32 delay,
                 u8 count, u32 interval);
//! Takes balloons away from a player.
void fn_1_359C1C(Battle::BalloonManager* self, u8 playerId, BOOL isPopped, BOOL isAnimated,
                 u32 delay, u8 count, u32 interval);
//! Gives balloons of a player to another one.
void fn_1_359D28(Battle::BalloonManager* self, u8 playerId, u8 previousPlayerId, u32 delay,
                 u8 count, u32 interval);
}
