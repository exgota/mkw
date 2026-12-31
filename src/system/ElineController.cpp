#include "ElineController.hpp"

#include <host_system/SystemManager.hpp>

using namespace System;

ElineController::ElineController(MapdataGeoObj* obj) {
  next = nullptr;
  frameCounter = 0;
  pathIdx = 0xFF;
  geoObj = obj;
  s16 duration = geoObj->getSetting(1);
  f32 frameScale = SystemManager::sInstance->mFps60;
  durationFrames = duration * frameScale;
  pathIdx = obj->getSetting(7);
}

ElineController::ElineController(MapdataGeoObj* obj, u8 path) {
  next = nullptr;
  frameCounter = 0;
  pathIdx = 0xFF;
  isFinalNode = false;
  geoObj = obj;
  s16 duration = geoObj->getSetting(1);
  f32 frameScale = SystemManager::sInstance->mFps60;
  durationFrames = duration * frameScale;
  pathIdx = path;
}

extern "C" void fn_1_1CFD0(ElineController* self) {
  self->toggleEnemyPath();
}

extern "C" bool fn_1_1CFFC(ElineController* self) {
  return self->tick();
}

// Finds the object of this kind with the given id.
extern "C" MapdataGeoObj* fn_1_1D01C(ElineMgr*, s32 id) {
  for (u16 i = 0; i < CourseMap::instance()->getGeoObjCount(); i++) {
    MapdataGeoObj* obj = CourseMap::instance()->getGeoObj(i);
    if (obj->getId() == 0x14 && obj->getSetting(2) == id) {
      return obj;
    }
  }
  return nullptr;
}

extern "C" ElineMgr* ElineMgr_construct(ElineMgr* self) {
  u16 count = 0;
  for (u16 i = 0; i < CourseMap::instance()->getGeoObjCount(); i++) {
    MapdataGeoObj* obj = CourseMap::instance()->getGeoObj(i);
    if (obj->getId() == 0x14 && obj->getSetting(7) != -1) {
      count++;
    }
  }

  self->count = count;
  if (count != 0) {
    self->controllers = new ElineController*[count];
  } else {
    self->controllers = nullptr;
    return self;
  }

  // The first controller of each path
  u16 idx = 0;
  for (u16 i = 0; i < CourseMap::instance()->getGeoObjCount(); i++) {
    MapdataGeoObj* obj = CourseMap::instance()->getGeoObj(i);
    if (obj->getId() == 0x14 && obj->getSetting(7) != -1) {
      ElineController* controller = new ElineController(obj);
      controller->frameCounter = 0;
      fn_1_1CFD0(controller);
      self->controllers[idx++] = controller;
    }
  }

  // The controllers that follow it. A chain may lead back into an existing controller.
  for (u16 i = 0; i < self->count; i++) {
    ElineController* cur = self->controllers[i];
    u8 pathIdx = cur->pathIdx;
    while (cur->next != nullptr) {
      cur = cur->next;
    }
    s32 nextId;
    do {
      if (cur->geoObj != nullptr) {
        nextId = cur->geoObj->getSetting(3);
      } else {
        nextId = -1;
      }
      if (nextId <= 0) {
        break;
      }

      MapdataGeoObj* nextObj = fn_1_1D01C(self, nextId);
      ElineController* existing = self->findController(nextObj);
      if (existing == nullptr) {
        cur->next = new ElineController(nextObj, pathIdx);
        cur = cur->next;
      } else {
        cur->next = existing;
        cur->isFinalNode = true;
        break;
      }
    } while (nextId >= 0);
  }
  return self;
}
