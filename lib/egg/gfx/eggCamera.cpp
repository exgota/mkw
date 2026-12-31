// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggCamera.cpp

#define VEC3_DTOR_INLINE
#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>
#include <rvl/gx/gxTransform.h>

extern "C" {
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void inverseTransposeTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(
    const EGG::Matrix34f*, EGG::Matrix34f*);
}

namespace EGG {

template <typename T> struct Rotation {
  Rotation() {}
  Rotation(T val) : mRot(val) {}
  Rotation(const Rotation& other) { mRot = other.mRot; }
  Rotation& operator=(const Rotation& other) { mRot = other.mRot; return *this; }
  Rotation& operator=(T val) { mRot = val; return *this; }
  operator T() const { return mRot; }
  const T cos() const { return Math<T>::cos(*this); }
  const T sin() const { return Math<T>::sin(*this); }
  T mRot;
};

class BaseCamera {
public:
  BaseCamera();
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

  Vector3f getRightVector();
  Vector3f getUpVector();
};

class LookAtCamera : public BaseCamera {
public:
  LookAtCamera()
      : mPosition(0.0f, 10.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f),
        mUp(0.0f, 1.0f, 0.0f) {}

  virtual Matrix34f& getViewMatrix() { return mViewMatrix; }
  virtual const Matrix34f& getViewMatrix() const { return mViewMatrix; }
  virtual void doUpdateMatrix();
  virtual void loadMatrix();
  virtual void loadOldMatrix();
  virtual Vector3f getPosition() { return mPosition; }
  virtual void doDraw();
  virtual Matrix34f& getOldViewMatrix();

  Matrix34f mViewMatrix;    // 0x04
  Matrix34f mOldViewMatrix; // 0x34
  Vector3f mPosition;       // 0x64
  Vector3f mTarget;         // 0x70
  Vector3f mUp;             // 0x7c
};

class OrthoCamera : public LookAtCamera {
public:
  OrthoCamera();
  virtual void doUpdateMatrix();
  void calcPosition();

  Rotation<f32> mRot;  // 0x88
  f32 mDist; // 0x8c
};

BaseCamera::BaseCamera() {}

void BaseCamera::updateMatrix() {
  doUpdateMatrix();
}

void BaseCamera::draw(BaseCamera* camera) {
  camera->loadMatrix();
  doDraw();
}

extern "C" Vector3f BaseCamera_getLookVector(BaseCamera* self) {
  Matrix34f& m = self->getViewMatrix();
  return Vector3f(m(2, 0), m(2, 1), m(2, 2));
}

Vector3f BaseCamera::getRightVector() {
  Matrix34f& m = getViewMatrix();
  return Vector3f(m(0, 0), m(0, 1), m(0, 2));
}

Vector3f BaseCamera::getUpVector() {
  Matrix34f& m = getViewMatrix();
  return Vector3f(m(1, 0), m(1, 1), m(1, 2));
}

Matrix34f& LookAtCamera::getOldViewMatrix() {
  return mOldViewMatrix;
}

extern "C" Vector3f Vector3f_cross(const Vector3f* a, const Vector3f* b);

void LookAtCamera::doUpdateMatrix() {
  mOldViewMatrix.copyFrom(mViewMatrix);

  Vector3f z = mPosition;
  z.x -= mTarget.x;
  z.y -= mTarget.y;
  z.z -= mTarget.z;
  z.normalise();

  Vector3f x;
  x = Vector3f_cross(&mUp, &z);
  x.normalise();

  Vector3f y = Vector3f_cross(&z, &x);
  y.normalise();

  f32 tx = -x.dot(mPosition);
  f32 ty = -y.dot(mPosition);
  f32 tz = -z.dot(mPosition);

  f32 t[] = { tx, ty, tz };
  mViewMatrix(0, 0) = x.x;
  mViewMatrix(0, 1) = x.y;
  mViewMatrix(0, 2) = x.z;
  mViewMatrix(0, 3) = tx;
  mViewMatrix(1, 0) = y.x;
  mViewMatrix(1, 1) = y.y;
  mViewMatrix(1, 2) = y.z;
  mViewMatrix(1, 3) = ty;
  mViewMatrix(2, 0) = z.x;
  mViewMatrix(2, 1) = z.y;
  mViewMatrix(2, 2) = z.z;
  mViewMatrix(2, 3) = tz;
}

extern "C" Vector3f Vector3f_cross(const Vector3f* a, const Vector3f* b) {
  Vector3f out;
  out.x = a->y * b->z - a->z * b->y;
  out.y = a->z * b->x - a->x * b->z;
  out.z = a->x * b->y - a->y * b->x;
  return out;
}

void LookAtCamera::doDraw() {}

void LookAtCamera::loadMatrix() {
  GXLoadPosMtxImm(mViewMatrix.mtx, 0);
  Matrix34f nrm;
  inverseTransposeTo__Q23EGG9Matrix34fCFRQ23EGG9Matrix34f(&mViewMatrix, &nrm);
  GXLoadNrmMtxImm(nrm.mtx, 0);
}

void LookAtCamera::loadOldMatrix() {}

OrthoCamera::OrthoCamera() {
  mDist = 0.5f;
  mRot = 0.0f;
  calcPosition();
}

void OrthoCamera::calcPosition() {
  f32 dist = mDist;
  f32 s = mRot.sin();
  f32 c = mRot.cos();
  mPosition.y = mTarget.y;
  mPosition.x = mTarget.x;
  mPosition.z = dist;
  mUp.z = 0.0f;
  mUp.y = c;
  mUp.x = s;
}

void OrthoCamera::doUpdateMatrix() {
  calcPosition();
  LookAtCamera::doUpdateMatrix();
}

} // namespace EGG
