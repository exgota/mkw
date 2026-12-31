#pragma once

#include <nw4r/ut/utList.hpp>

#include <rk_types.h>

namespace Net {

/// Base of the lists below. It does not depend on their type.
class FixedPoolListBase {
public:
  FixedPoolListBase() : m_capacity(0) {}
  ~FixedPoolListBase() {}

protected:
  void* m_freeHead;
  void* m_poolStart;
  nw4r::ut::List m_list;
  u32 m_capacity;
};

/// A linked list whose nodes come from an array of N inside the list
template <typename T, u32 N>
class FixedPoolList : public FixedPoolListBase {
public:
  FixedPoolList(u16 linkOffset) {
    // Free nodes are linked through their first word.
    void** words = (void**)m_storage;
    m_freeHead = m_storage;
    for (int i = 0; i < (int)N - 1; i++) {
      words[i * WORDS_PER_NODE] = &words[(i + 1) * WORDS_PER_NODE];
    }
    words[(N - 1) * WORDS_PER_NODE] = nullptr;
    m_poolStart = m_storage;
    nw4r::ut::List_Init(&m_list, linkOffset);
    m_capacity = N;
  }

  ~FixedPoolList() {}

  T* alloc() {
    T* node = (T*)m_freeHead;
    if (node == nullptr) {
      return nullptr;
    }
    m_freeHead = *(void**)node;
    return node;
  }

  void append(T* node) { nw4r::ut::List_Append(&m_list, node); }

  T* getNth(u16 idx) const { return (T*)nw4r::ut::List_GetNth(&m_list, idx); }

  T* getNext(T* node) const { return (T*)nw4r::ut::List_GetNext(&m_list, node); }

  T* getPrev(T* node) const { return (T*)nw4r::ut::List_GetPrev(&m_list, node); }

  template <typename Cmp>
  void sort(Cmp cmp) {
    T* target;
    T* next;
    T* cur = getNth(1);
    while (cur != nullptr) {
      next = getNext(cur);
      T* it = getPrev(cur);
      if (cmp(it, cur) > 0) {
        while ((it = getPrev(it)) != nullptr) {
          if (cmp(it, cur) <= 0) {
            break;
          }
        }
        target = getNext(it);
        nw4r::ut::List_Remove(&m_list, cur);
        nw4r::ut::List_Insert(&m_list, target, cur);
      }
      cur = next;
    }
  }

private:
  enum { WORDS_PER_NODE = sizeof(T) / sizeof(void*) };

  T m_storage[N];
};

} // namespace Net
