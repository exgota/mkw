#pragma once

// Layouts and names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW)
// MarioKartWii/File/DispParams/KartPartsDisp.hpp and BikePartsDisp.hpp

#include <egg/math/eggVector.hpp>
#include <rk_types.h>

class KartDriverDispParams;
class DriverDispParams;

struct KartPartDisp {
  EGG::Vector3f pos; // 0x00
  EGG::Vector3f rot; // 0x0c
};
static_assert(sizeof(KartPartDisp) == 0x18);

struct KartSusArmDisp {
  EGG::Vector3f pos; // 0x00
  f32 offset;        // 0x0c
  f32 scaleY;        // 0x10
};
static_assert(sizeof(KartSusArmDisp) == 0x14);

struct ExhaustParticleSet {
  u8 data[0x18];
};
static_assert(sizeof(ExhaustParticleSet) == 0x18);

class KartPartsDispParams {
public:
  f32 cameraYDist;                       // 0x000
  f32 tiresFwRotSpeed;                   // 0x004
  f32 tiresBwRotSpeed;                   // 0x008
  f32 unk_0c[12];                        // 0x00c
  EGG::Vector3f rearTiresScale;          // 0x03c
  KartPartDisp armDisps[2];              // 0x048
  u8 unk_78[0xa8 - 0x78];                // 0x078
  KartSusArmDisp susArms[4];             // 0x0a8
  ExhaustParticleSet exhaustParticles[2];// 0x0f8
  EGG::Vector3f iceSize;                 // 0x128
  EGG::Vector3f icePos;                  // 0x134
  EGG::Vector2f balloonsYZPos;           // 0x140
  f32 unk_148[2];                        // 0x148
};
static_assert(sizeof(KartPartsDispParams) == 0x150);

class BikePartsDispParams {
public:
  f32 cameraYDist;                       // 0x000
  f32 tiresFwRotSpeed;                   // 0x004
  f32 tiresBwRotSpeed;                   // 0x008
  KartPartDisp handleDisp;               // 0x00c
  KartPartDisp swingArmDisp;             // 0x024
  EGG::Vector3f rearArmPos;              // 0x03c
  u8 unk_48[0x54 - 0x48];                // 0x048
  f32 rearArmScaleY;                     // 0x054
  ExhaustParticleSet exhaustParticles[2];// 0x058
  EGG::Vector3f iceSize;                 // 0x088
  EGG::Vector3f icePos;                  // 0x094
  EGG::Vector2f balloonsYZPos;           // 0x0a0
  f32 unk_a8[2];                         // 0x0a8
};
static_assert(sizeof(BikePartsDispParams) == 0xb0);
