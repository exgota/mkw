#pragma once

#include <rk_types.h>

/// How the arms and legs of a driver reach the kart (inverse kinematics).
/// Class name from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Driver/DriverController.hpp
class IKParams {
public:
  IKParams(u8 playerIdx); // 8078b5d0
  /// Reads the entry of this driver and vehicle from DriverIKParam.bin. False if it has none.
  bool load(u8 playerIdx); // 8078b7ac

private:
  f32 _00;
  f32 _04;
  f32 _08;
  f32 _0c;
  f32 _10;
  f32 _14;
  f32 _18;
  f32 _1c;
  f32 _20;
  f32 _24;
  f32 _28;
  f32 _2c;
  f32 _30;
  f32 _34;
  f32 _38;
  f32 _3c;
  f32 _40;
  f32 _44;
  f32 _48;
  f32 _4c;
  f32 _50;
  f32 _54;
  f32 _58;
  f32 _5c;
  f32 _60;
  f32 _64;
  f32 _68;
  f32 _6c;
  f32 _70;
  f32 _74;
  f32 _78;
  f32 _7c;
  f32 _80;
  f32 _84;
  f32 _88;
  f32 _8c;
  f32 _90;
  f32 _94;
  f32 _98;
  f32 _9c;
  f32 _a0;
  f32 _a4;
  f32 _a8;
  f32 _ac;
  f32 _b0;
  u8 _b4[0x11c - 0xb4];
};
static_assert(sizeof(IKParams) == 0x11c);
