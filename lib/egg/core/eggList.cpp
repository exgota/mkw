#pragma explicit_zero_data on
extern "C" {
void LightMap_getBinaryType();
void LightMap_setBinaryImpl();
void LightMap_getBinaryImpl();
void LightMap_doubleMount();
void LightMap_getVersion();
void LightMap_getBinarySize();
void* lbl_802A3190[8] __attribute__((aligned(8))) = {0, 0, (void*)LightMap_setBinaryImpl, (void*)LightMap_getBinaryImpl, (void*)LightMap_getBinaryType, (void*)LightMap_getBinarySize, (void*)LightMap_getVersion, (void*)LightMap_doubleMount};
}
#pragma explicit_zero_data reset

#include <rk_types.h>

namespace EGG {

class Link {
public:
  Link();

  Link* mNext;
  Link* mPrev;
};

class List {
public:
  List();
  virtual ~List();
  void add(Link* pLink);

  Link mHead;
};

class ListIterator {
public:
  ListIterator(List& rList);
  virtual Link* get() const;

  Link* mCurrent;
};

Link::Link() {
  mNext = NULL;
  mPrev = NULL;
}

List::~List() {}

List::List() {}

void List::add(Link* pLink) {
  Link* pTail = &mHead;
  while (pTail->mNext != NULL) {
    pTail = pTail->mNext;
  }

  if (pLink->mPrev != NULL) {
    pLink->mPrev->mNext = pLink->mNext;
  }
  if (pLink->mNext != NULL) {
    pLink->mNext->mPrev = pLink->mPrev;
  }
  pLink->mNext = NULL;
  pLink->mPrev = NULL;

  pLink->mNext = pTail->mNext;
  pLink->mPrev = pTail;
  if (pTail->mNext != NULL) {
    pTail->mNext->mPrev = pLink;
  }
  pTail->mNext = pLink;
}

ListIterator::ListIterator(List& rList) : mCurrent(rList.mHead.mNext) {}

Link* ListIterator::get() const {
  return mCurrent;
}

} // namespace EGG
