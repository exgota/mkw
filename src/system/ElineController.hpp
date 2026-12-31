#pragma once

#include "CourseMap.hpp"

extern "C" void CourseMap_toggleENPH(System::CourseMap* self, u8 pathIdx, bool enable);

namespace System {
class ElineController {
public:
  ElineController(MapdataGeoObj* obj);
  ElineController(MapdataGeoObj* obj, u8 path);

  // Enables or disables the enemy path of this controller.
  void toggleEnemyPath() {
    CourseMap_toggleENPH(CourseMap::instance(), pathIdx, geoObj->getSetting(0) == 1);
  }

  // Counts one frame. Returns false once the duration is over.
  bool tick() {
    frameCounter++;
    return frameCounter < durationFrames;
  }

  MapdataGeoObj* geoObj;
  ElineController* next;
  u16 frameCounter;
  u8 pathIdx;
  u16 durationFrames;
  bool isFinalNode;
};

class ElineMgr {
public:
  // Finds the controller of an object by following the chain of each path.
  ElineController* findController(MapdataGeoObj* obj) {
    for (u16 i = 0; i < count; i++) {
      ElineController* cur = controllers[i];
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

  ElineController** controllers;
  u16 count;
};
}
