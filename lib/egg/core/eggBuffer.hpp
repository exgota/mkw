#ifndef EGG_CORE_BUFFER_H
#define EGG_CORE_BUFFER_H

#include <rk_types.h>

#include <egg/core/eggHeap.hpp>

namespace EGG {

//! @brief Array on the heap with a checked index.
template <typename T> class TBuffer {
public:
  TBuffer() : mSize(0), mBuffer(nullptr) {}
  virtual ~TBuffer() {
    if (mBuffer != nullptr) {
      delete[] mBuffer;
      mBuffer = nullptr;
    }
  }
  virtual void allocate(int size, int);
  virtual void allocate(int size, Heap* heap, int);
  virtual void onAllocate(Heap* heap);
  virtual void errRangeOver();

  bool isRangeValid(int index) const { return index >= 0 && index < mSize; }
  int getSize() const { return mSize; }

  T& operator()(int index) {
    if (!isRangeValid(index)) {
      errRangeOver();
    }
    return mBuffer[index];
  }

  int mSize;  // 0x04
  T* mBuffer; // 0x08
};

template <typename T> void TBuffer<T>::allocate(int size, int initialize) {
  mSize = size;
  if (initialize) {
    mBuffer = new T[mSize];
  } else {
    mBuffer = new T[mSize];
  }
  onAllocate(nullptr);
}

template <typename T> void TBuffer<T>::allocate(int size, Heap* heap, int initialize) {
  mSize = size;
  if (heap == nullptr) {
    heap = Heap::getCurrentHeap();
  }
  if (initialize) {
    mBuffer = new (heap, 4) T[mSize];
  } else {
    mBuffer = new (heap, 4) T[mSize];
  }
  onAllocate(heap);
}

template <typename T> void TBuffer<T>::onAllocate(Heap*) {}
template <typename T> void TBuffer<T>::errRangeOver() {}

} // namespace EGG

#endif
