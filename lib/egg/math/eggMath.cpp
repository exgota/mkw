#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

extern "C" {
f32 FrSqrt(f32 x);
double tan(double x);
double asin(double x);
double acos(double x);
}

namespace EGG {

template <typename T> T Math<T>::sqrt(T t) {
  return t <= (T)0.0f ? (T)0.0f : t * FrSqrt(t);
}

template <typename T> T Math<T>::frsqrt(T t) {
  return FrSqrt(t);
}

template <typename T> T Math<T>::sin(T t) {
  return nw4r::math::SinFIdx((256.0f / (2.0f * 3.14159265358979323846f)) * t);
}

template <typename T> T Math<T>::cos(T t) {
  return nw4r::math::CosFIdx((256.0f / (2.0f * 3.14159265358979323846f)) * t);
}

template <typename T> T Math<T>::tan(T t) {
  return ::tan(t);
}

template <typename T> T Math<T>::asin(T t) {
  return ::asin(t);
}

template <typename T> T Math<T>::acos(T t) {
  return ::acos(t);
}

template <typename T> T Math<T>::atan2(T ty, T tx) {
  return ((2.0f * 3.14159265358979323846f) / 256.0f) *
         nw4r::math::Atan2FIdx(ty, tx);
}

template class Math<f32>;

} // namespace EGG
