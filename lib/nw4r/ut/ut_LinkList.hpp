#pragma once

#include <rk_types.h>

extern "C" void Panic(const char* file, int line, const char* format, ...);

// Source:
// https://github.com/kiwi515/ogws/blob/master/include/nw4r/ut/ut_LinkList.h
// Credit: kiwi515

namespace nw4r {
namespace ut {

namespace detail {
class LinkListImpl;
} // namespace detail

class LinkListNode {
  friend class detail::LinkListImpl;

public:
  LinkListNode() : mNext(NULL), mPrev(NULL) {}

  LinkListNode* GetNext() const { return mNext; }
  LinkListNode* GetPrev() const { return mPrev; }

private:
  LinkListNode(const LinkListNode&);
  LinkListNode& operator=(const LinkListNode&);

  LinkListNode* mNext; // at 0x0
  LinkListNode* mPrev; // at 0x4
};

namespace detail {

class LinkListImpl {
public:
  class ConstIterator;

  class Iterator {
    friend class LinkListImpl;
    friend class ConstIterator;

  public:
    Iterator() : mNode(NULL) {}
    explicit Iterator(LinkListNode* pNode) : mNode(pNode) {}

    Iterator& operator++() {
      mNode = mNode->GetNext();
      return *this;
    }

    Iterator& operator--() {
      mNode = mNode->GetPrev();
      return *this;
    }

    LinkListNode* operator->() const { return mNode; }

    friend bool operator==(LinkListImpl::Iterator lhs,
                           LinkListImpl::Iterator rhs) {
      return lhs.mNode == rhs.mNode;
    }

  private:
    LinkListNode* mNode; // at 0x0
  };

  class ConstIterator {
    friend class LinkListImpl;

  public:
    explicit ConstIterator(Iterator it) : mNode(it.mNode) {}

    ConstIterator& operator++() {
      mNode = mNode->GetNext();
      return *this;
    }

    ConstIterator& operator--() {
      mNode = mNode->GetPrev();
      return *this;
    }

    const LinkListNode* operator->() const { return mNode; }

    friend bool operator==(LinkListImpl::ConstIterator lhs,
                           LinkListImpl::ConstIterator rhs) {
      return lhs.mNode == rhs.mNode;
    }

  private:
    LinkListNode* mNode; // at 0x0
  };

protected:
  static Iterator GetIteratorFromPointer(LinkListNode* pNode) {
    return Iterator(pNode);
  }

  LinkListImpl() { Initialize_(); }
  ~LinkListImpl();

  Iterator GetBeginIter() { return Iterator(mNode.GetNext()); }
  Iterator GetEndIter() { return Iterator(&mNode); }

  Iterator Insert(Iterator it, LinkListNode* pNode);

  Iterator Erase(Iterator it);
  Iterator Erase(LinkListNode* pNode);
  Iterator Erase(Iterator begin, Iterator end) {
    LinkListNode* pIt = begin.mNode;
    LinkListNode* pEnd = end.mNode;

    while (pIt != pEnd) {
      LinkListNode* pNext = pIt->mNext;
      Erase(pIt);
      pIt = pNext;
    }

    return Iterator(pEnd);
  }

public:
  u32 GetSize() const { return mSize; }
  bool IsEmpty() const { return mSize == 0; }

  void PopFront() { Erase(GetBeginIter()); }
  void PopBack() { Erase(--GetEndIter()); }

  void Clear();

private:
  LinkListImpl(const LinkListImpl&);
  LinkListImpl& operator=(const LinkListImpl&);

  void Initialize_() {
    mSize = 0;
    mNode.mNext = &mNode;
    mNode.mPrev = &mNode;
  }

  u32 mSize;          // at 0x0
  LinkListNode mNode; // at 0x4
};

} // namespace detail

template <typename T, int Ofs> class LinkList : public detail::LinkListImpl {
public:
  class ConstIterator;

  class Iterator {
    friend class LinkList;
    friend class ConstIterator;

  public:
    typedef T TElem;

    Iterator() : mIterator(NULL) {}
    explicit Iterator(LinkListImpl::Iterator it) : mIterator(it) {}

    Iterator& operator++() {
      ++mIterator;
      return *this;
    }

    Iterator& operator--() {
      --mIterator;
      return *this;
    }

    Iterator operator++(int) {
      Iterator ret = *this;
      ++*this;
      return ret;
    }

    T* operator->() const { return GetPointerFromNode(mIterator.operator->()); }
    T& operator*() const { return *this->operator->(); }

    friend bool operator==(Iterator lhs, Iterator rhs) {
      return lhs.mIterator == rhs.mIterator;
    }

    friend bool operator!=(Iterator lhs, Iterator rhs) {
      return !(lhs == rhs);
    }

  private:
    LinkListImpl::Iterator mIterator;
  };

  class ConstIterator {
    friend class LinkList;

  public:
    typedef T TElem;

    explicit ConstIterator(LinkListImpl::Iterator it) : mIterator(it) {}
    explicit ConstIterator(Iterator it) : mIterator(it.mIterator) {}

    ConstIterator& operator++() {
      ++mIterator;
      return *this;
    }

    ConstIterator& operator--() {
      --mIterator;
      return *this;
    }

    ConstIterator operator++(int) {
      ConstIterator ret = *this;
      ++*this;
      return ret;
    }

    const T* operator->() const {
      return GetPointerFromNode(mIterator.operator->());
    }
    const T& operator*() const { return *this->operator->(); }

    friend bool operator==(ConstIterator lhs, ConstIterator rhs) {
      return lhs.mIterator == rhs.mIterator;
    }

    friend bool operator!=(ConstIterator lhs, ConstIterator rhs) {
      return !(lhs == rhs);
    }

  private:
    LinkListImpl::ConstIterator mIterator;
  };

  LinkList() {}

  Iterator GetBeginIter() { return Iterator(LinkListImpl::GetBeginIter()); }
  ConstIterator GetBeginIter() const {
    return ConstIterator(const_cast<LinkList*>(this)->GetBeginIter());
  }

  Iterator GetEndIter() { return Iterator(LinkListImpl::GetEndIter()); }
  ConstIterator GetEndIter() const {
    return ConstIterator(const_cast<LinkList*>(this)->GetEndIter());
  }

  Iterator Insert(Iterator it, T* pElem) {
    return Iterator(
        LinkListImpl::Insert(it.mIterator, GetNodeFromPointer(pElem)));
  }

  Iterator Erase(T* pElem) {
    return Iterator(LinkListImpl::Erase(GetNodeFromPointer(pElem)));
  }
  Iterator Erase(Iterator it) {
    return Iterator(LinkListImpl::Erase(it.mIterator));
  }

  void PushBack(T* pElem) { Insert(GetEndIter(), pElem); }

  T& GetFront() { return *GetBeginIter(); }
  const T& GetFront() const { return *GetBeginIter(); }

  T& GetBack() { return *--GetEndIter(); }
  const T& GetBack() const { return *--GetEndIter(); }

  static Iterator GetIteratorFromPointer(T* pElem) {
    return GetIteratorFromPointer(GetNodeFromPointer(pElem));
  }

  static Iterator GetIteratorFromPointer(LinkListNode* pNode) {
    return Iterator(LinkListImpl::GetIteratorFromPointer(pNode));
  }

  static LinkListNode* GetNodeFromPointer(T* p) {
    return reinterpret_cast<LinkListNode*>(reinterpret_cast<char*>(p) + Ofs);
  }

  static T* GetPointerFromNode(LinkListNode* p) {
#ifdef REL
    // StaticR was built with the assertions on. The file name and line end up in the binary.
    (p != NULL) ? (void)0
                : Panic("LinkList.h", 0x23d, "NW4R:Pointer must not be NULL (p)");
#endif
    return reinterpret_cast<T*>(reinterpret_cast<char*>(p) - Ofs);
  }

  static const T* GetPointerFromNode(const LinkListNode* p) {
    return reinterpret_cast<const T*>(reinterpret_cast<const char*>(p) - Ofs);
  }
};

} // namespace ut
} // namespace nw4r
