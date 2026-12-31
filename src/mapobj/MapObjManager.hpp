#pragma once

#include <rk_types.h>

// Owns every object placed by the course.
class MapObjManager {
public:
  // Lets the objects react to a course wide item such as lightning.
  void onItemUse(s32 itemObjId);

  static MapObjManager* spInstance;
};
