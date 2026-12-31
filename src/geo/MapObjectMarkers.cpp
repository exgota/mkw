#include "geo/MapObjectMarkers.hpp"

#include <egg/core/eggHeap.hpp>
#include <rvl/gx/gxTexture.h>
#include <rvl/os/osCache.h>

#include "field/VectorUtil.hpp"
#include "geo/MapObjManager.hpp"
#include "geo/Object.hpp"
#include "geo2/ObjDrivableManager.hpp"
#include "system/Nwc24Manager.hpp"
#include "system/RaceConfig.hpp"
#include "ui/External.hpp"
#include "ui/MinimapMgr.hpp"

struct GameScene {
  u8 _00[0xc98];
  EGG::Heap* mObjectHeap;
};

extern "C" {
GameScene* getGameScene();
u16 GXGetTexObjWidth(const GXTexObj* texture);
u16 GXGetTexObjHeight(const GXTexObj* texture);
}

struct Shape {
  const u8* texels; // high nibble: index into the color ramp, 8: opaque
  u32 size;
  s32 width;
  s32 height;
};

struct MarkedObject {
  bool isAlwaysMarked; // or only if a competition is about it
  u16 objectId;
  bool hasIcon;
  u32 shape;
  u32 palette;
  s32 courseId;
};

enum { ANY_COURSE = -1, RAMP_LENGTH = 16, TEXTURE_FORMAT_RGB5A3 = 5 };

static const u8 sShape2[] = {
    0x78, 0x78,
    0x78, 0x78,
};
static const u8 sShape4[] = {
    0x00, 0x68, 0x68, 0x00,
    0x68, 0x78, 0x78, 0x68,
    0x68, 0x78, 0x78, 0x68,
    0x00, 0x68, 0x68, 0x00,
};
static const u8 sShape6[] = {
    0x00, 0x00, 0x68, 0x68, 0x00, 0x00,
    0x00, 0x68, 0x78, 0x78, 0x68, 0x00,
    0x68, 0x78, 0x78, 0x78, 0x78, 0x68,
    0x68, 0x78, 0x78, 0x78, 0x78, 0x68,
    0x00, 0x68, 0x78, 0x78, 0x68, 0x00,
    0x00, 0x00, 0x68, 0x68, 0x00, 0x00,
};
static const u8 sShape8[] = {
    0x00, 0x00, 0x00, 0x78, 0x78, 0x00, 0x00, 0x00,
    0x00, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x00,
    0x00, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x00,
    0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78,
    0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78,
    0x00, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x00,
    0x00, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x00,
    0x00, 0x00, 0x00, 0x78, 0x78, 0x00, 0x00, 0x00,
};

static const Shape sShapes[] = {
    {sShape2, sizeof(sShape2), 2, 2},
    {sShape4, sizeof(sShape4), 4, 4},
    {sShape6, sizeof(sShape6), 6, 6},
    {sShape8, sizeof(sShape8), 8, 8},
};
extern const u32 cShapeCount = ARRAY_COUNT(sShapes);

static const GXColor sColors[] = {
    {0, 0, 0, 0},
    {255, 255, 0, 255},
    {31, 95, 255, 255},
    {255, 0, 0, 255},
    {0, 0, 0, 255},
    {127, 127, 127, 255},
    {0, 0, 127, 255},
    {127, 223, 255, 255},
    {255, 100, 255, 255},
};
extern const u32 cColorCount = ARRAY_COUNT(sColors);

static const MarkedObject sMarkedObjects[] = {
    {true, 0x73, false, 1, 1, ANY_COURSE},
    {true, 0xf2, true, 2, 3, ANY_COURSE},
    {true, 0xeb, true, 2, 3, 0x22},
    {true, 0x1a3, true, 2, 3, ANY_COURSE},
    {true, 0x1ab, true, 2, 3, ANY_COURSE},
    {true, 0x1ac, true, 2, 3, ANY_COURSE},
    {true, 0xf1, true, 2, 3, ANY_COURSE},
    {true, 0x210, false, 3, 8, ANY_COURSE},
    {true, 0x1f5, true, 2, 3, ANY_COURSE},
    {true, 0x1f6, true, 2, 3, ANY_COURSE},
    {true, 0x1fa, true, 2, 3, ANY_COURSE},
    {true, 0x17b, true, 2, 3, ANY_COURSE},
    {true, 0x2f2, true, 2, 3, ANY_COURSE},
    {true, 0x18, true, 2, 3, ANY_COURSE},
    {true, 0x1a9, true, 2, 3, ANY_COURSE},
};
extern const u32 cMarkedObjectCount = ARRAY_COUNT(sMarkedObjects);

static u32 sMaxDotsPerFrame = 30;

/// For every color a ramp from black over the color to white
static u16 sPalettes[ARRAY_COUNT(sColors)][RAMP_LENGTH];

MapObjectMarkers* MapObjectMarkers::spInstance;

#define PACK_RGB5A3(r, g, b, a)                                                                                        \
  ((a) >= 0xe0 ? (((r) & 0xf8) << 7 | ((g) & 0xf8) << 2 | ((b) & 0xf8) >> 3 | 0x8000)                                  \
               : (((r) & 0xf0) << 4 | ((g) & 0xf0) | ((b) & 0xf0) >> 4 | ((a) & 0xe0) << 7))

struct CompetitionObject {
  CompetitionObject() {}
  void set(u16 objectId_, u32 shape_, u32 palette_) {
    objectId = objectId_;
    shape = shape_;
    palette = palette_;
  }
  u16 getObjectId() const { return objectId; }

  u16 objectId;
  u32 shape;
  u32 palette;
};

static inline s32 getObjectCount() { return MapObjManager::spInstance->mAll.mCount; }

static inline s32 getDrivableCount() { return GeoObj::ObjDrivableManager::spInstance->objCount; }

static inline bool isSameCourse(s32 a, s32 b) { return a == b; }

static inline void makePalette(u16* palette, const GXColor& color, u32& r, u32& g, u32& b, u32& white) {
  u32 r0 = color.r;
  u32 g0 = color.g;
  u32 b0 = color.b;
  u32 a = color.a;
  for (u32 i = 0; i < RAMP_LENGTH / 2; i++) {
    r = r0 * i / 8;
    g = g0 * i / 8;
    b = b0 * i / 8;
    white = 255 * i / 8;
    palette[i] = PACK_RGB5A3(r, g, b, a);
    palette[i + RAMP_LENGTH / 2] = PACK_RGB5A3(white + r0 - r, white + g0 - g, white + b0 - b, a);
  }
}

typedef System::RaceConfig::Settings Settings;

static inline Settings::GameMode getGameMode(const System::RaceConfig* config) {
  return config->mRaceScenario.mSettings.mGameMode;
}

static inline bool isBattleMode(Settings::GameMode mode) {
  return mode == Settings::GAMEMODE_BATTLE || mode == Settings::GAMEMODE_PUBLIC_BATTLE ||
         mode == Settings::GAMEMODE_PRIVATE_BATTLE;
}

void MapObjectMarkers::createInstance() {
  if (!spInstance) {
    spInstance = new MapObjectMarkers();
  }
}

void MapObjectMarkers::destroyInstance() {
  if (spInstance) {
    delete spInstance;
    spInstance = nullptr;
  }
}

inline void MapObjectMarkers::addDot(Object* object, u32 shape, u32 palette) {
  mDotObjects.mObjects[mDotObjects.mCount] = object;
  mDots[mDotObjects.mCount].shape = shape;
  mDots[mDotObjects.mCount].palette = palette;
  mDots[mDotObjects.mCount].isDrawn = false;
  mDots[mDotObjects.mCount].position.x = 0;
  mDots[mDotObjects.mCount].position.y = 0;
  mDotObjects.mCount++;
}

MapObjectMarkers::MapObjectMarkers() {
  for (u32 i = 0; i < ARRAY_COUNT(sColors); i++) {
    u32 r;
    u32 g;
    u32 b;
    u32 white;
    makePalette(sPalettes[i], sColors[i], r, g, b, white);
  }
  mDotObjects.mCount = 0;
  mIconObjects.mCount = 0;

  const System::RaceConfig* config = System::RaceConfig::spInstance;
  if (isBattleMode(getGameMode(config)) || getGameMode(config) == Settings::GAMEMODE_MISSION_TOURNAMENT ||
      config->mRaceScenario.mSettings.mModeFlags & Settings::MODE_FLAG_COMPETITION) {
    s32 totalCount;
    CompetitionObject competitionObject;
    bool hasCompetitionObject = false;
    if (config->mRaceScenario.mSettings.mModeFlags & Settings::MODE_FLAG_COMPETITION) {
      System::CompetitionWrapper competition;
      System::ptr_Nwc24Manager->getCompetition(&competition);
      competitionObject.set(competition.fileRaw->rkco.minimapObject, 1, 3);
      s32 id = competitionObject.getObjectId();
      if (id >= 1u && id <= 999u) {
        hasCompetitionObject = true;
      }
    }

    s32 objectCount = getObjectCount();
    totalCount = objectCount + getDrivableCount();
    for (s32 i = 0; i < totalCount; i++) {
      Object* object;
      if (i < objectCount) {
        object = MapObjManager::spInstance->mAll.mObjects[i];
      } else {
        object = reinterpret_cast<Object*>(GeoObj::ObjDrivableManager::spInstance->objs[i - objectCount]);
      }
      u16 id = object->getId();
      bool isMarked = false;
      for (u32 j = 0; j < ARRAY_COUNT(sMarkedObjects); j++) {
        if (id == sMarkedObjects[j].objectId &&
            (sMarkedObjects[j].isAlwaysMarked || competitionObject.objectId == sMarkedObjects[j].objectId) &&
            (sMarkedObjects[j].courseId == ANY_COURSE ||
             isSameCourse(sMarkedObjects[j].courseId,
                          System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId))) {
          if (sMarkedObjects[j].hasIcon) {
            mIconObjects.push(object);
          } else {
            addDot(object, sMarkedObjects[j].shape, sMarkedObjects[j].palette);
          }
          isMarked = true;
          break;
        }
      }
      if (!isMarked && hasCompetitionObject && id == competitionObject.objectId) {
        addDot(object, competitionObject.shape, competitionObject.palette);
      }
    }
  }

  for (u32 i = 0; i < mDotObjects.mCount; i++) {
    for (u32 j = 0; j < mDotObjects.mCount; j++) {
      if (mDotObjects.mObjects[i]->getId() == mDotObjects.mObjects[j]->getId() && j < i) {
        break;
      }
    }
  }
  for (u32 i = 0; i < mIconObjects.mCount; i++) {
    for (u32 j = 0; j < mIconObjects.mCount; j++) {
      if (mIconObjects.mObjects[i]->getId() == mIconObjects.mObjects[j]->getId() && j < i) {
        break;
      }
    }
  }

  const GXTexObj* mapTexture = &MinimapMgr::spInstance->mTexObj;
  mWidth = GXGetTexObjWidth(mapTexture);
  mHeight = GXGetTexObjHeight(mapTexture);
  mTexelCount = mWidth * mHeight;
  if (mDotObjects.mCount != 0) {
    mTexels = new (getGameScene()->mObjectHeap, 0x20) u16[mTexelCount];
    mTexObj = new GXTexObj;
    GXInitTexObj(mTexObj, mTexels, mWidth, mHeight, TEXTURE_FORMAT_RGB5A3, 0, 0, false);
    for (u16 i = 0; i < mTexelCount; i++) {
      mTexels[i] = 0;
    }
    storeTexture();
  } else {
    mTexels = nullptr;
    mTexObj = nullptr;
  }
}

MapObjectMarkers::~MapObjectMarkers() {
  if (mTexels) {
    delete[] mTexels;
  }
  if (mTexObj) {
    delete mTexObj;
  }
}

void MapObjectMarkers::init() { mNextDot = 0; }

void MapObjectMarkers::setTexel(u16 x, u16 y, u16 color) {
  if (mTexels) {
    // The texture is made of tiles of 4 by 4 texels and is upside down.
    u16 row = mHeight - 1 - y;
    u16 tileRowSize = mWidth * 4;
    u16 index = ((x & 3) + (x << 2 & 0xfff0) + (row & 3) * 4) % tileRowSize + (row >> 2) * tileRowSize;
    mTexels[index] = color;
  }
}

void MapObjectMarkers::storeTexture() {
  if (mTexels) {
    DCStoreRangeNoSync(mTexels, mTexelCount);
  }
}

inline void MapObjectMarkers::drawDot(u32 shapeIdx, Point center, u32 palette) {
  if (mTexels) {
    const Shape& shape = sShapes[shapeIdx];
    s32 top = center.y - (shape.height >> 1);
    s32 left = center.x - (shape.width >> 1);
    for (s32 i = 0; i < shape.height; i++) {
      s32 y = top + i;
      if (y >= 0 && y < mHeight) {
        s32 offset = i * shape.width;
        for (s32 j = 0; j < shape.width; j++) {
          s32 x = left + j;
          if (x >= 0 && x < mWidth) {
            u32 idx = offset + j;
            u8 texel = shape.texels[idx];
            if (texel >> 3 & 1) {
              setTexel(x, y, sPalettes[palette][texel >> 4]);
            }
          }
        }
      }
    }
  }
}

inline void MapObjectMarkers::eraseDot(u32 shapeIdx, Point center) {
  if (mTexels) {
    const Shape& shape = sShapes[shapeIdx];
    s32 top = center.y - (shape.height >> 1);
    s32 left = center.x - (shape.width >> 1);
    for (s32 i = 0; i < shape.height; i++) {
      s32 y = top + i;
      if (y >= 0 && y < mHeight) {
        s32 offset = i * shape.width;
        for (s32 j = 0; j < shape.width; j++) {
          s32 x = left + j;
          if (x >= 0 && x < mWidth) {
            u32 idx = offset + j;
            if (shape.texels[idx] >> 3 & 1) {
              setTexel(x, y, 0);
            }
          }
        }
      }
    }
  }
}

static inline f32 abs(f32 x) {
  f32 result = __fabsf(x);
  return result;
}

void MapObjectMarkers::update() {
  u32 drawnCount = 0;
  u32 checkedCount = 0;
  u32 index = mNextDot;
  for (; drawnCount < sMaxDotsPerFrame && checkedCount < mDotObjects.mCount; checkedCount++) {
    Object* object = mDotObjects.mObjects[index];
    bool isVisible = object->mIsVisible && object->_9d;
    Dot& dot = mDots[index];
    if (!dot.isDrawn && !isVisible) {
      checkedCount++;
    } else {
      EGG::Vector2f mapPosition;
      MinimapMgr::spInstance->convertPosition(object->mPosition, mapPosition);
      Point position;
      position.x = mapPosition.x * mWidth;
      position.y = mapPosition.y * mHeight;
      if (dot.isDrawn && isVisible && dot.position.x == position.x && dot.position.y == position.y) {
        checkedCount++;
      } else {
        const Shape& shape = sShapes[dot.shape];
        if (dot.isDrawn) {
          dot.isDrawn = false;
          eraseDot(dot.shape, dot.position);
          drawnCount++;
          // Repair the dots that overlapped it.
          for (u8 i = 0; i < mDotObjects.mCount; i++) {
            const Dot& other = mDots[i];
            if (other.isDrawn) {
              s32 distanceX = abs(dot.position.x - other.position.x);
              s32 distanceY = abs(dot.position.y - other.position.y);
              const Shape& otherShape = sShapes[other.shape];
              if (shape.width + otherShape.width >= distanceX && shape.height + otherShape.height >= distanceY) {
                drawDot(other.shape, other.position, other.palette);
                drawnCount++;
              }
            }
          }
        }
        if (isVisible) {
          dot.position = position;
          dot.isDrawn = true;
          drawDot(dot.shape, dot.position, dot.palette);
          drawnCount++;
        }
        checkedCount++;
      }
    }
    index = index + 1 < mDotObjects.mCount ? index + 1 : 0;
  }
  mNextDot = index;
  storeTexture();
}
