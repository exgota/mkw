#include <egg/core/eggHeap.hpp>

extern "C" {
void ShadowTextureManager_draw(void* obj, void* arg);
extern void* spRoot__Q23EGG6Screen;
}

namespace EGG {

class PostProcessListBase {
public:
  void* mObjs[8]; // 0x00
  u16 mCount;     // 0x20
};

class PostProcessMgr : public PostProcessListBase {
public:
  PostProcessMgr();
  virtual ~PostProcessMgr();

  static void create(Heap* heap);
  bool add(void* obj);
  bool remove(void* obj);
  void drawAll();

  static PostProcessMgr* sInstance;
};

PostProcessMgr* PostProcessMgr::sInstance;

void PostProcessMgr::create(Heap* heap) {
  Heap* h = heap == nullptr ? Heap::getCurrentHeap() : heap;
  sInstance = new (h, 4) PostProcessMgr();
}

PostProcessMgr::~PostProcessMgr() {}

PostProcessMgr::PostProcessMgr() {
  mCount = 0;
  for (int i = 0; i < 8; i++) {
    mObjs[i] = nullptr;
  }
}

bool PostProcessMgr::add(void* obj) {
  for (int i = 0; i < mCount; i++) {
    if (mObjs[i] == obj) {
      return false;
    }
  }
  mObjs[mCount++] = obj;
  return true;
}

bool PostProcessMgr::remove(void* obj) {
  for (int i = 0; i < mCount; i++) {
    if (mObjs[i] == obj) {
      for (int j = i; j < mCount - 1; j++) {
        mObjs[j] = mObjs[j + 1];
      }
      mCount--;
      return true;
    }
  }
  return false;
}

void PostProcessMgr::drawAll() {
  void* arg = spRoot__Q23EGG6Screen;
  for (int i = 0; i < mCount; i++) {
    ShadowTextureManager_draw(mObjs[i], arg);
    mObjs[i] = nullptr;
  }
  mCount = 0;
}

} // namespace EGG
