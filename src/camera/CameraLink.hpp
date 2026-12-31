// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/3D/Camera/Camera.hpp
#pragma once

#include <egg/gfx/eggCamera.hpp>
#include <nw4r/ut/utList.hpp>
#include <system/GameScreen.hpp>

class CameraLinkCallback;

//! Keeps all cameras in a list.
class CameraLink {
public:
  CameraLink(EGG::LookAtCamera* camera, GameScreen* screen, bool append);
  virtual ~CameraLink() {}
  virtual void init() = 0;
  virtual void calc(bool isPaused) = 0;

  static void initList();
  static void setCallback(CameraLinkCallback* callback);
  static void append(CameraLink* link);
  static void initAll();
  static void calcAll();

  static bool sPaused;
  static CameraLinkCallback* sCallback;
  static nw4r::ut::List sList;

  GameScreen* mScreen;        // 0x04
  EGG::LookAtCamera* mCamera; // 0x08
  nw4r::ut::Node mLink;       // 0x0c
};
static_assert(sizeof(CameraLink) == 0x14);

//! A camera that shows a screen
class GameCamera : public EGG::LookAtCamera, public CameraLink {
public:
  GameCamera(GameScreen* screen, bool append);
  virtual ~GameCamera() {}
  void init() override {}
  void calc(bool isPaused) override;
};
static_assert(sizeof(GameCamera) == 0x9c);

//! Called once a frame after all cameras
class CameraLinkCallback {
public:
  CameraLinkCallback();
  virtual ~CameraLinkCallback() {}
  virtual void onCalc() {}
};
