// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), core/egg/3D/Camera.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

namespace EGG {

class BaseCamera {
public:
  virtual Matrix34f& getViewMatrix() = 0;             // 0x08
  virtual const Matrix34f& getViewMatrix() const = 0; // 0x0c
  virtual void updateMatrix();                        // 0x10
  virtual void doUpdateMatrix() = 0;                  // 0x14
  virtual void loadMatrix() = 0;                      // 0x18
  virtual void loadOldMatrix() = 0;                   // 0x1c
  virtual Vector3f getPosition() = 0;                 // 0x20
  virtual void draw(BaseCamera* camera);              // 0x24
  virtual void doDraw() = 0;                          // 0x28
  virtual Matrix34f& getOldViewMatrix() = 0;          // 0x2c
};

class LookAtCamera : public BaseCamera {
public:
  LookAtCamera()
      : mPosition(0.0f, 10.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f),
        mUp(0.0f, 1.0f, 0.0f) {}

  Matrix34f& getViewMatrix() override;
  const Matrix34f& getViewMatrix() const override;
  void doUpdateMatrix() override;
  void loadMatrix() override;
  void loadOldMatrix() override;
  Vector3f getPosition() override;
  void doDraw() override;
  Matrix34f& getOldViewMatrix() override;

  Matrix34f mViewMatrix;    // 0x04
  Matrix34f mOldViewMatrix; // 0x34
  Vector3f mPosition;       // 0x64
  Vector3f mTarget;         // 0x70
  Vector3f mUp;             // 0x7c
};
static_assert(sizeof(LookAtCamera) == 0x88);

} // namespace EGG
