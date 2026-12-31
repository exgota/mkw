// Course objects on the map of the race HUD. A few big ones, like the chain chomp of the battle arena, get a layout
// icon each. The others are drawn as small dots into one texture that lies over the map.
#pragma once

#include <egg/math/eggVector.hpp>
#include <rvl/gx/gx.h>

class Object;

class MapObjectMarkers {
public:
  enum { MAX_OBJECTS = 0x100 };

  struct ObjectList {
    void push(Object* object) {
      mObjects[mCount] = object;
      mCount++;
    }

    u32 mCount;
    Object* mObjects[MAX_OBJECTS];
  };

  MapObjectMarkers();
  ~MapObjectMarkers();

  static void createInstance();
  static void destroyInstance();

  void init();
  /// Draws the dots that have changed, up to a certain number per frame
  void update();

  static MapObjectMarkers* spInstance;

private:
  struct Point {
    Point() {}
    Point(s32 x, s32 y) : x(x), y(y) {}

    s32 x;
    s32 y;
  };

  struct Dot {
    u32 shape;    // 0x00
    u32 palette;  // 0x04
    bool isDrawn; // 0x08
    Point position; // 0x0c, where it was drawn
  };

  void setTexel(u16 x, u16 y, u16 color);
  void storeTexture();
  void addDot(Object* object, u32 shape, u32 palette);
  void drawDot(u32 shape, Point center, u32 palette);
  void eraseDot(u32 shape, Point center);

  ObjectList mIconObjects; // 0x000
  ObjectList mDotObjects;  // 0x404
  GXTexObj* mTexObj;       // 0x808
  u16* mTexels;            // 0x80c, RGB5A3
  s32 mTexelCount;         // 0x810
  s32 mWidth;              // 0x814
  s32 mHeight;             // 0x818
  Dot mDots[MAX_OBJECTS];  // 0x81c
  u32 mNextDot;            // 0x1c1c
};
static_assert(sizeof(MapObjectMarkers) == 0x1c20);
