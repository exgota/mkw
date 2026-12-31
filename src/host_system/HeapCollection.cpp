#include <host_system/RKScene.hpp>

void HeapCollection::setGroupIdAll(s32 id) {
  for (int i = 0; i < HEAP_ID_NUM; i++) {
    if (mpHeaps[i] != nullptr) {
      mpHeaps[i]->setGroupID(id);
    }
  }
}

void HeapCollection::calcGroupSizes() {
  for (int i = 0; i < HEAP_ID_NUM; i++) {
    if (mpHeaps[i] != nullptr) {
      mpHeaps[i]->calcGroupSize(&mRecords[i]);
    }
  }
}
