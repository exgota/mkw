#include "ElineController.hpp"

using namespace System;

// The same search as ElineMgr::findController. Calling that here gives different code.
extern "C" ElineController* ElineMgr_getController(ElineMgr* self, MapdataGeoObj* obj) {
  for (u16 i = 0; i < self->count; i++) {
    ElineController* cur = self->controllers[i];
    while (cur != nullptr) {
      if (cur->geoObj == obj) {
        return cur;
      }
      if (cur->isFinalNode) {
        break;
      }
      cur = cur->next;
    }
  }
  return nullptr;
}

extern "C" void ElineMgr_update(ElineMgr* self) {
  for (u16 i = 0; i < self->count; i++) {
    ElineController* cur = self->controllers[i];
    if (cur == nullptr) {
      continue;
    }
    if (!cur->tick()) {
      self->controllers[i] = self->controllers[i]->next;
      if (self->controllers[i] != nullptr) {
        self->controllers[i]->frameCounter = 0;
        self->controllers[i]->toggleEnemyPath();
      }
    }
  }
}
