#pragma once

#include <rk_types.h>

#include <egg/core/eggHeap.hpp>

/// An array of objects owned by one parent object, such as a line of item boxes.
template <class T>
class SubObjectArray {
public:
  SubObjectArray() : mCount(0), mObjects(0) {}
  virtual ~SubObjectArray() {
    if (mObjects != 0) {
      delete[] mObjects;
      mObjects = 0;
    }
  }
  virtual void CreateArray(u32 count, u32 unused);
  virtual void CreateArray(u32 count, EGG::Heap* heap);
  virtual void CreateObjects(EGG::Heap* heap);
  virtual void OnOutOfRange() {}

  bool IsValidIndex(int index) const { return index >= 0 && index < mCount; }
  void Set(int index, T* object) {
    if (!IsValidIndex(index)) {
      OnOutOfRange();
    }
    mObjects[index] = object;
  }
  T* Get(int index) {
    if (!IsValidIndex(index)) {
      OnOutOfRange();
    }
    return mObjects[index];
  }

  s32 mCount;   // _04
  T** mObjects; // _08
};

template <class T>
void SubObjectArray<T>::CreateArray(u32 count, u32 unused) {
  mCount = count;
  mObjects = new T*[count];
  CreateObjects(0);
}

template <class T>
void SubObjectArray<T>::CreateArray(u32 count, EGG::Heap* heap) {
  mCount = count;
  if (heap == 0) {
    heap = EGG::Heap::getCurrentHeap();
  }
  mObjects = new (heap, 4) T*[mCount];
  CreateObjects(heap);
}

template <class T>
void SubObjectArray<T>::CreateObjects(EGG::Heap* heap) {}
