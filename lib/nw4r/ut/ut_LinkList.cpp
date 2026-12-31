#include "ut_LinkList.hpp"

// Source:
// https://github.com/kiwi515/ogws/blob/master/src/nw4r/ut/ut_LinkList.cpp
// Credit: kiwi515

namespace nw4r {
namespace ut {
namespace detail {

LinkListImpl::~LinkListImpl() { Clear(); }

LinkListImpl::Iterator LinkListImpl::Erase(LinkListImpl::Iterator it) {
  Iterator clone(it);
  return Erase(it, ++clone);
}

void LinkListImpl::Clear() { Erase(GetBeginIter(), GetEndIter()); }

LinkListImpl::Iterator LinkListImpl::Insert(Iterator it, LinkListNode* pNode) {
  LinkListNode* pNext = it.mNode;
  LinkListNode* pPrev = pNext->mPrev;

  pNode->mNext = pNext;
  pNode->mPrev = pPrev;

  pNext->mPrev = pNode;
  pPrev->mNext = pNode;

  mSize++;

  return Iterator(pNode);
}

LinkListImpl::Iterator LinkListImpl::Erase(LinkListNode* pNode) {
  LinkListNode* pNext = pNode->mNext;
  LinkListNode* pPrev = pNode->mPrev;

  pNext->mPrev = pPrev;
  pPrev->mNext = pNext;

  mSize--;

  pNode->mNext = NULL;
  pNode->mPrev = NULL;

  return Iterator(pNext);
}

} // namespace detail
} // namespace ut
} // namespace nw4r
