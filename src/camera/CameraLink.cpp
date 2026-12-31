// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/3D/Camera/Camera.hpp
#include "camera/CameraLink.hpp"

namespace EGG {

inline const Matrix34f& LookAtCamera::getViewMatrix() const {
  return mViewMatrix;
}

inline Vector3f LookAtCamera::getPosition() {
  return mPosition;
}

} // namespace EGG

bool CameraLink::sPaused;
CameraLinkCallback* CameraLink::sCallback;
nw4r::ut::List CameraLink::sList;

CameraLink::CameraLink(EGG::LookAtCamera* cam, GameScreen* screen, bool append)
    : mScreen(screen), mCamera(cam) {
  if (append) {
    nw4r::ut::List_Append(&sList, this);
  }
}

GameCamera::GameCamera(GameScreen* screen, bool append)
    : CameraLink(this, screen, append) {
  mPosition.set(0.0f, 0.0f, 15.0f);
  mTarget.set(0.0f, 0.0f, 0.0f);
  mUp.set(0.0f, 1.0f, 0.0f);
  mScreen->mNearZ = 1.0f;
  mScreen->mFarZ = 10000.0f;
  doUpdateMatrix();
  mScreen->mCamera = mCamera;
}

void GameCamera::calc(bool isPaused) {
  if (!isPaused) {
    doUpdateMatrix();
  }
}

CameraLinkCallback::CameraLinkCallback() {}

void CameraLink::initList() {
  sPaused = false;
  sCallback = nullptr;
  nw4r::ut::List_Init(&sList, 0x0c);
}

void CameraLink::setCallback(CameraLinkCallback* cb) {
  if (sCallback == nullptr) {
    sCallback = cb;
  }
}

void CameraLink::append(CameraLink* link) {
  nw4r::ut::List_Append(&sList, link);
}

void CameraLink::initAll() {
  CameraLink* p = nullptr;
  while ((p = static_cast<CameraLink*>(nw4r::ut::List_GetNext(&sList, p))) != nullptr) {
    p->init();
  }
}

void CameraLink::calcAll() {
  CameraLink* p = nullptr;
  while ((p = static_cast<CameraLink*>(nw4r::ut::List_GetNext(&sList, p))) != nullptr) {
    p->calc(sPaused);
  }
  if (sCallback != nullptr) {
    sCallback->onCalc();
  }
}
