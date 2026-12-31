#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <stddef.h>

#include <egg/math/eggVector.hpp>
#include <egg/math/eggQuat.hpp>

namespace System {
class CourseMap;
}
extern "C" void CourseMap_init(System::CourseMap* self);

namespace System {

struct KmpSectionHeader {
  s32 sectionMagic;
  u16 entryCount;
  const s8 extraValue;
};

// TODO: Cleanup
template <typename T, typename TData> class MapdataAccessorBase {
public:
  T** entries;                           //!< [+0x00]
  u16 numEntries;                        //!< [+0x04]
  const KmpSectionHeader* sectionHeader; //!< [+0x08]

  /*const TData *cdata(size_t i) const {
      if (i < 0 || i > numEntries) {
          return nullptr;
      }
      return entryAccessors[i]->m_data;
  }*/
  MapdataAccessorBase(const KmpSectionHeader* header)
      : entries(nullptr), numEntries(0), sectionHeader(header) {}
  T* get(u16 i) const {
    return i < this->numEntries ? this->entries[i] : nullptr;
  }
  T* getEntry(u16 i) const {
    if (i < this->numEntries) {
      return this->entries[i];
    }
    return nullptr;
  }
  s8 getExtraValue() const;
  u16 size() const { return numEntries; }

  inline void init(const TData* start, u16 count) {
    if (count != 0) {
      numEntries = count;
      entries = new T*[count];
    }
    for (u16 i = 0; i < count; i++) {
      entries[i] = new T(&start[i]);
    }
  }
};
// The template will always be the same size
static_assert(sizeof(MapdataAccessorBase<unk, unk>) == 0xc);

// Despite the rest of the file being in alphabetical order, MapdataArea classes
// have been moved just above the accessor classes due to vtable ordering

// We also have to move MapdataPointInfo above MapdataGeoObj
class MapdataPointInfo {
public:
  struct SData {
    struct Point {
      EGG::Vector3f pos;
      u16 settings[2];
    };

    u16 pointCount;
    u8 settings[2];
    Point points[0];
  };

  MapdataPointInfo(const SData* data) : mpData(data) {}

  inline const SData* getData() const { return mpData; }
  inline u16 getPointCount() const { return mpData->pointCount; }
  inline s32 getSetting(s32 idx) const { return mpData->settings[idx]; }
  static inline void setPointPos(EGG::Vector3f* pos, f32 x, f32 y, f32 z) {
    pos->x = x;
    pos->y = y;
    pos->z = z;
  }
  inline void getPointPos(u16 idx, EGG::Vector3f& outPos) const {
    if (idx < mpData->pointCount) {
      const SData::Point& pt = mpData->points[idx];
      f32 z = pt.pos.z;
      f32 y = pt.pos.y;
      f32 x = pt.pos.x;
      outPos.x = x;
      outPos.y = y;
      outPos.z = z;
    }
  }
  inline void getPoint(u16 idx, EGG::Vector3f& outPos, u16& outSetting0, u16& outSetting1) const {
    if (idx < mpData->pointCount) {
      const SData::Point& pt = mpData->points[idx];
      f32 z = pt.pos.z;
      f32 y = pt.pos.y;
      f32 x = pt.pos.x;
      outPos.x = x;
      outPos.y = y;
      outPos.z = z;
      outSetting0 = pt.settings[0];
      outSetting1 = pt.settings[1];
    }
  }
  inline void getPoint(u16 idx, EGG::Vector3f* pos, u16* s0, u16* s1) const {
    if (idx < mpData->pointCount) {
      if (pos != nullptr) {
        setPointPos(pos, mpData->points[idx].pos.x, mpData->points[idx].pos.y,
                    mpData->points[idx].pos.z);
      }
      if (s0 != nullptr) {
        *s0 = mpData->points[idx].settings[0];
      }
      if (s1 != nullptr) {
        *s1 = mpData->points[idx].settings[1];
      }
    }
  }

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataPointInfo) == 0x4);

class MapdataCamera {
public:
  struct SData {
    u8 cameraType;
    u8 cameraNext;
    u8 cameraShake;
    s8 pathID;
    u16 pathSpeed;
    u16 fovYSpeed;
    u16 viewSpeed;
    u8 startFlag;
    u8 movieFlag;
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    f32 fovYStart;
    f32 fovVYEnd;

    EGG::Vector3f viewStart;
    EGG::Vector3f viewEnd;

    f32 time;
  };

  MapdataCamera(const SData* data) : mpData(data) {}
  s32 getCameraType() const;
  MapdataCamera* getNextCamera() const;
  const SData* data() const { return mpData; }
  EGG::Vector3f getPosition() const {
    return EGG::Vector3f(mpData->position.x, mpData->position.y, mpData->position.z);
  }
  s32 getType() const { return mpData->cameraType; }
  s8 getRailIdx() const { return mpData->pathID; }
  EGG::Vector3f getViewStart() const {
    return EGG::Vector3f(mpData->viewStart.x, mpData->viewStart.y, mpData->viewStart.z);
  }
  EGG::Vector3f getViewEnd() const {
    return EGG::Vector3f(mpData->viewEnd.x, mpData->viewEnd.y, mpData->viewEnd.z);
  }

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataCamera) == 0x4);

class MapdataCannonPoint {
public:
  struct SData {
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    u16 id;
    u16 shootEffect;
  };

  MapdataCannonPoint(const SData* data) : mpData(data) {}

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataCannonPoint) == 0x4);

class MapdataCheckPathAccessor;
class MapdataCheckPath {
public:
  struct SData {
    u8 start;
    u8 size;

    u8 last[6];
    u8 next[6];
    u16 _0e;
  };

  MapdataCheckPath(const SData* data);
  void findDepth(s8 depth, MapdataCheckPathAccessor* accessor);
  const SData* data() const { return mpData; }
  u16 getPrevPath(s32 i) const { return mpData->last[i]; }
  u16 getNextPath(s32 i) const { return mpData->next[i]; }
  s8 getDepth() const { return mDepth; }
  f32 invSize() const { return mInvSize; }
  bool contains(s32 cpIdx) const {
    return mpData->start <= cpIdx && cpIdx <= (u8)(mpData->start + mpData->size - 1);
  }

private:
  const SData* mpData;
  s8 mDepth;
  u8 _05[3];
  f32 mInvSize;
};
static_assert(sizeof(MapdataCheckPath) == 0xc);

class MapdataCheckPoint;
struct LinkedCheckpoint {
  MapdataCheckPoint* checkpoint;
  EGG::Vector2f p0diff;
  EGG::Vector2f p1diff;
  f32 distance;
};
class MapdataCheckPointAccessor;
class MapdataCheckPoint {
public:
  struct SData {
    EGG::Vector2f left;
    EGG::Vector2f right;
    u8 jugemIndex;
    u8 lapCheck;
    u8 prevPt;
    u8 nextPt;
  };
  enum Completion {
    Completion_0,
    Completion_1,
    Completion_2,
  };
  MapdataCheckPoint(const SData* data);
  void initLinks(MapdataCheckPointAccessor* accessor, u16 id);
  void initLastKcp(u8 lastKcp);
  Completion checkSectorAndDistanceRatio(const EGG::Vector3f& pos,
                                         f32* distanceRatio) const;
  u16 getEntryOffsetMs(const EGG::Vector2f& prevPos,
                       const EGG::Vector2f& pos) const;
  bool isPlayerFlagged(s32 playerIdx) const { return mFlags & (1 << playerIdx); }
  void setPlayerFlags(s32 playerIdx) { mFlags |= (1 << playerIdx); }
  void resetFlags() { mFlags = 0; }
  const SData* data() const { return mpData; }
  const EGG::Vector2f& dir() const { return mDir; }
  u8 lastKcp() const { return mLastKcp; }
  u16 nextCount() const { return mNextCount; }
  u16 prevCount() const { return mPrevCount; }
  u16 id() const { return mId; }
  MapdataCheckPoint* prevPoint(s32 i) const {
    return i < mPrevCount ? mpPrevPoints[i] : nullptr;
  }
  MapdataCheckPoint* nextPoint(s32 i) const {
    if (i < mNextCount) {
      return mNextPoints[i].checkpoint;
    }
    return nullptr;
  }
  f32 nextDistance(s32 i) const {
    return i < mNextCount ? mNextPoints[i].distance : 0.0f;
  }

private:
  bool checkSector(const LinkedCheckpoint& next, const EGG::Vector2f& p0,
                   const EGG::Vector2f& p1) const;
  bool checkDistanceRatio(const LinkedCheckpoint& next, const EGG::Vector2f& p0,
                          const EGG::Vector2f& p1, f32* distanceRatio) const;
  Completion checkSectorAndDistanceRatio_(const LinkedCheckpoint& next,
                                          const EGG::Vector2f& p0,
                                          const EGG::Vector2f& p1,
                                          f32* distanceRatio) const;
  const SData* mpData;
  u16 mNextCount;
  u16 mPrevCount;
  EGG::Vector2f mMidpoint;
  EGG::Vector2f mDir;
  u16 mFlags;
  u16 mId;
  u8 mLastKcp;
  u8 _1d[0x20 - 0x1d];
  MapdataCheckPoint* mpPrevPoints[6];
  LinkedCheckpoint mNextPoints[6];
};
static_assert(sizeof(MapdataCheckPoint) == 0xc8);

class MapdataEnemyPath {
public:
  struct SData {
    u8 start;
    u8 size;
    u8 last[6];
    u8 next[6];
    u16 battle_params;
  };

  MapdataEnemyPath(const SData* data) : mpData(data) {}
  void init();
  inline const SData* data() const { return mpData; }
  inline u8 getPrevPath(s32 i) const { return mpData->last[i]; }
  inline u8 getNextPath(s32 i) const { return mpData->next[i]; }

private:
  const SData* mpData;
  f32 mMaxY;
  f32 mMinY;
};
static_assert(sizeof(MapdataEnemyPath) == 0xc);

class MapdataEnemyPoint {
public:
  struct SData {
    EGG::Vector3f position;
    f32 deviation;
    u8 parameters[4];
  };

  MapdataEnemyPoint(const SData* data) : _08(nullptr), _0c(nullptr), _14(-1) {
    mpData = data;
  }
  virtual ~MapdataEnemyPoint();

  inline const SData* getData() const { return mpData; }
  inline EGG::Vector3f getPosition() const {
    return EGG::Vector3f(mpData->position.x, mpData->position.y,
                         mpData->position.z);
  }
  inline void getPosition(EGG::Vector3f& pos) const {
    f32 z = mpData->position.z;
    f32 y = mpData->position.y;
    f32 x = mpData->position.x;
    pos.x = x;
    pos.y = y;
    pos.z = z;
  }

  static bool isNonPrivateBattle();

  const SData* mpData;
  u8* _08;
  u8* _0c;
  u8 mPrevCount;
  u8 mNextCount;
  u8 mPrevCap;
  u8 mNextCap;
  u8 _14;
};
static_assert(sizeof(MapdataEnemyPoint) == 0x18);

class MapdataGeoObj {
public:
  struct SData {
    u16 id;
    EGG::Vector3f translation;
    EGG::Vector3f rotation;
    EGG::Vector3f scale;
    s16 pathId;
    s16 settings[8];
    u16 presenceFlag;
  };

  MapdataGeoObj(const SData* data) : mpData(data) {
    // The original builds this vector and never uses it
    EGG::Vector3f translation(mpData->translation.x, mpData->translation.y, mpData->translation.z);
  }

  MapdataPointInfo* getPointInfo() const;
  inline s16 getPathId() const { return mpData->pathId; }
  inline const SData* getData() const { return mpData; }
  inline void getTransform(EGG::Vector3f& position, EGG::Vector3f& rotation, EGG::Vector3f& scale) const {
    position = getTranslation();
    rotation = getRotation() * 0.017453292f;
    scale = getScale();
  }
  inline u16 getId() const { return mpData->id; }
  inline s16 getSetting(s32 idx) const { return mpData->settings[idx]; }
  inline EGG::Vector3f getTranslation() const {
    return EGG::Vector3f(mpData->translation.x, mpData->translation.y, mpData->translation.z);
  }
  inline EGG::Vector3f getRotation() const {
    return EGG::Vector3f(mpData->rotation.x, mpData->rotation.y, mpData->rotation.z);
  }
  inline EGG::Vector3f getRotationRadians() const {
    return EGG::Vector3f(mpData->rotation.x, mpData->rotation.y, mpData->rotation.z) * 0.017453292f;
  }
  inline EGG::Vector3f getScale() const {
    return EGG::Vector3f(mpData->scale.x, mpData->scale.y, mpData->scale.z);
  }

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataGeoObj) == 0x4);

class MapdataItemPath {
public:
  struct SData {
    u8 start;
    u8 size;

    u8 last[6];
    u8 next[6];

    u16 _0e; // Required padding
  };

  MapdataItemPath(const SData* data) : mpData(data) {}
  inline const SData* data() const { return mpData; }

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataItemPath) == 0x4);

class MapdataItemPoint {
public:
  inline EGG::Vector3f getPosition() const {
    return EGG::Vector3f(mpData->position.x, mpData->position.y, mpData->position.z);
  }
  struct SData {
    EGG::Vector3f position;
    f32 deviation;
    u16 parameters[2];
  };

  MapdataItemPoint(const SData* data) : mpData(data) {}
  inline void getPosition(EGG::Vector3f& pos) const {
    f32 z = mpData->position.z;
    f32 y = mpData->position.y;
    f32 x = mpData->position.x;
    pos.x = x;
    pos.y = y;
    pos.z = z;
  }
  inline s16 getSetting(s32 idx) const { return mpData->parameters[idx]; }
  inline u8 getPrev(u8 link) const {
    if (link >= 6) {
      return 0xff;
    }
    return mPrev[link];
  }
  inline u8 getNext(u8 link) const {
    if (link >= 6) {
      return 0xff;
    }
    return mNext[link];
  }
  inline u8 getPrevCount() const { return mPrevCount; }
  inline u8 getNextCount() const { return mNextCount; }

  const SData* mpData;
  u8 mPrev[6];
  u8 mNext[6];
  u8 mPrevCount;
  u8 mNextCount;
  u8 _12[0x14 - 0x12];
};
static_assert(sizeof(MapdataItemPoint) == 0x14);

class MapdataJugemPoint {
public:
  struct SData {
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    u16 id;
    s16 range;
  };

  MapdataJugemPoint(const SData* data);
  void init();
  s16 getRespawnGroup() const { return mRespawnGroup; }

  const SData* mpData;
  EGG::Vector3f mRotation;
  EGG::Vector3f mDir;
  EGG::Vector3f mRight;
  u8 mEnemyPoint;
  u8 mItemPoint;
  s16 mRespawnGroup; //!< -1 if players can always come back here
  s16 mRange;
  u16 _2e;
};
static_assert(sizeof(MapdataJugemPoint) == 0x30);

class MapdataMissionPoint {
public:
  struct SData {
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    u16 id;
  };

  MapdataMissionPoint(const SData* data) : mpData(data) {}

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataMissionPoint) == 0x4);

class MapdataStage {
public:
  struct SData {
    u8 mLapCount;     // unused
    u8 mPolePosition; // should only be 0 and 1, but is not a bool
    u8 mStartConfig;  // start position player packing 0: normal, 1: tight
    bool mFlareToggle;
    u32 mFlareColor; // RGB format
    // Pre Revision 2321: End of structure
    u8 mFlareAlpha;
  };

  MapdataStage(const SData* data) : mpData(data) {}
  const SData* data() const { return mpData; }
  s32 getPolePosition() const { return mpData->mPolePosition; }
  s32 getStartConfig() const;
  u8 getFlareAlpha() const;
  u32 getFlareColor() const;
  u8 flareToggleEnabled() const;

private:
  const SData* mpData;
};
static_assert(sizeof(MapdataStage) == 0x4);

class MapdataStartPoint {
public:
  struct SData {
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    // Pre Revision 1830: End of structure
    s16 playerIndex;
  };

  MapdataStartPoint(const SData* data) : mpData(data) {}
  void findKartStartPoint(EGG::Vector3f* pos, EGG::Vector3f* rot, u8 placement,
                          u8 playerCount) const;
  void initEnemyPoint();

private:
  const SData* mpData;
  u8 mEnemyPoint;
};
static_assert(sizeof(MapdataStartPoint) == 0x8);

class MapdataAreaBase {
public:
  struct SData {
    u8 shape;
    u8 type;
    s8 cameraIdx;
    u8 priority;
    EGG::Vector3f position;
    EGG::Vector3f rotation;
    EGG::Vector3f scale;
    u16 parameters[2];
    // Pre Revision 2200: End of structure
    u8 railID;
    u8 eneLinkID;
  };

  MapdataAreaBase(const SData* data);
  virtual bool isInsideShape(const EGG::Vector3f& pos) const = 0;

  s32 getRouteId() const;
  MapdataPointInfo* getPointInfo() const;
  bool isInside(const EGG::Vector3f& pos) const;
  void setIndex(u16 idx);
  inline s16 getIndex() const { return mIndex; }
  inline u8 getPriority() const { return mpData->priority; }
  inline s8 getCameraIdx() const { return mpData->cameraIdx; }
  inline u8 getEnemyPointId() const { return mpData->eneLinkID; }
  inline const SData* getData() const { return mpData; }

protected:
  const SData* mpData;
  EGG::Vector3f mXAxis;
  EGG::Vector3f mYAxis;
  EGG::Vector3f mZAxis;
  EGG::Vector3f mDims;
  // Only used in MapdataAreaCylinder
  f32 mEllipseXRadiusSq;
  f32 mEllipseAspectRatio;
  // Sphere enclosing area for more efficient check if point in area
  f32 mBoundingSphereRadiusSq;
  // Index in MapdataAreaAccessor array
  s16 mIndex;
};
static_assert(sizeof(MapdataAreaBase) == 0x48);

class MapdataAreaBox : public MapdataAreaBase {
public:
  MapdataAreaBox(const SData* data);
  virtual bool isInsideShape(const EGG::Vector3f& pos) const;
};

class MapdataAreaCylinder : public MapdataAreaBase {
public:
  MapdataAreaCylinder(const SData* data);
  virtual bool isInsideShape(const EGG::Vector3f& pos) const;
};

class MapdataAreaAccessorBase {
public:
  MapdataAreaAccessorBase() : entries(nullptr), numEntries(0) {}
  MapdataAreaBase** entries;
  u16 numEntries;
};

class MapdataAreaAccessor : public MapdataAreaAccessorBase {
public:
  MapdataAreaAccessor(KmpSectionHeader* header);
  void sort();
  u16 size() const { return numEntries; }

  MapdataAreaBase* get(u16 i) const;
  MapdataAreaBase* getByPriority(u16 i) const {
    if (i < numEntries && this->byPriority) {
      return this->byPriority[i];
    }
    return nullptr;
  }

  virtual ~MapdataAreaAccessor();
  const KmpSectionHeader* sectionHeader;

private:
  MapdataAreaBase** byPriority;
};
static_assert(sizeof(MapdataAreaAccessor) == 0x14);
// Ensure the vtable does not exist at offset 0x0
// (It should exist at offset 0x8)
#ifdef __MWERKS__
static_assert(offsetof(MapdataAreaAccessor, entries) == 0x0);
#endif

class MapdataCameraAccessor
    : public MapdataAccessorBase<MapdataCamera, MapdataCamera::SData> {
public:
  MapdataCameraAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataCamera, MapdataCamera::SData>(header) {
    init((const MapdataCamera::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }

  s8 getExtraValue() const;
};

class MapdataCannonPointAccessor
    : public MapdataAccessorBase<MapdataCannonPoint,
                                 MapdataCannonPoint::SData> {
public:
  MapdataCannonPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataCannonPoint, MapdataCannonPoint::SData>(
            header) {
    init((const MapdataCannonPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataCheckPathAccessor
    : public MapdataAccessorBase<MapdataCheckPath, MapdataCheckPath::SData> {
public:
  MapdataCheckPathAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataCheckPath, MapdataCheckPath::SData>(header) {
    MapdataAccessorBase<MapdataCheckPath, MapdataCheckPath::SData>::init(
        (const MapdataCheckPath::SData*)(sectionHeader + 1),
        sectionHeader->entryCount);
    if (size() != 0) {
      init();
    }
  }

  void init();
  f32 percentIncrease() const { return mPercentIncrease; }

  MapdataCheckPath* findCheckpathForCheckpoint(s32 cpIdx) const {
    for (u16 i = 0; i < numEntries; i++) {
      MapdataCheckPath* path = get(i);
      if (path->contains(cpIdx)) {
        return path;
      }
    }
    return nullptr;
  }

private:
  f32 mPercentIncrease;
};
static_assert(sizeof(MapdataCheckPathAccessor) == 0x10);

class MapdataCheckPointAccessor
    : public MapdataAccessorBase<MapdataCheckPoint, MapdataCheckPoint::SData> {
public:
  MapdataCheckPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataCheckPoint, MapdataCheckPoint::SData>(
            header),
        mLastKcp(-1) {
    MapdataAccessorBase<MapdataCheckPoint, MapdataCheckPoint::SData>::init(
        (const MapdataCheckPoint::SData*)(sectionHeader + 1),
        sectionHeader->entryCount);
    if (numEntries != 0) {
      init();
    }
  }

  void init() NEVER_INLINE;
  f32 computeMeanDistanceFrom(u16 cpId) const;
  f32 computeMeanTotalDistance() const;
  u8 lastKcp() const { return static_cast<u8>(mLastKcp); }

private:
  s8 mLastKcp;
  u16 mFinishLineId;
  u8 _10[0x14 - 0x10];
};
static_assert(sizeof(MapdataCheckPointAccessor) == 0x14);

class MapdataEnemyPathAccessor
    : public MapdataAccessorBase<MapdataEnemyPath, MapdataEnemyPath::SData> {
public:
  MapdataEnemyPathAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataEnemyPath, MapdataEnemyPath::SData>(header) {
    init((const MapdataEnemyPath::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataEnemyPointAccessor
    : public MapdataAccessorBase<MapdataEnemyPoint, MapdataEnemyPoint::SData> {
public:
  MapdataEnemyPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataEnemyPoint, MapdataEnemyPoint::SData>(
            header) {
    init((const MapdataEnemyPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataGeoObjAccessor
    : public MapdataAccessorBase<MapdataGeoObj, MapdataGeoObj::SData> {
public:
  MapdataGeoObjAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataGeoObj, MapdataGeoObj::SData>(header) {
    init((const MapdataGeoObj::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataItemPathAccessor
    : public MapdataAccessorBase<MapdataItemPath, MapdataItemPath::SData> {
public:
  MapdataItemPathAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataItemPath, MapdataItemPath::SData>(header) {
    init((const MapdataItemPath::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataItemPointAccessor
    : public MapdataAccessorBase<MapdataItemPoint, MapdataItemPoint::SData> {
public:
  MapdataItemPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataItemPoint, MapdataItemPoint::SData>(header) {
    init((const MapdataItemPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataJugemPointAccessor
    : public MapdataAccessorBase<MapdataJugemPoint, MapdataJugemPoint::SData> {
public:
  MapdataJugemPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataJugemPoint, MapdataJugemPoint::SData>(
            header) {
    init((const MapdataJugemPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }

  MapdataJugemPoint* get(u16 i) const;
};

class MapdataMissionPointAccessor
    : public MapdataAccessorBase<MapdataMissionPoint,
                                 MapdataMissionPoint::SData> {
public:
  MapdataMissionPointAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataMissionPoint, MapdataMissionPoint::SData>(
            header) {
    init((const MapdataMissionPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataPointInfoAccessor
    : public MapdataAccessorBase<MapdataPointInfo, MapdataPointInfo::SData> {
public:
  // We need the init function defined before the constructor
  void init(u16 entryCount) {
    if (entryCount != 0) {
      numEntries = entryCount;
      entries = new MapdataPointInfo*[entryCount];
    }
    if (numEntries != 0) {
      u16 i = 0;
      const MapdataPointInfo::SData* route =
          (const MapdataPointInfo::SData*)sectionHeader + 2;
      for (; i < numEntries; i++) {
        entries[i] = new MapdataPointInfo(route);
        route = route + route->pointCount * 4 + 1;
      }
    }
  }

  MapdataPointInfoAccessor(const KmpSectionHeader* header);
};

class MapdataStageAccessor
    : public MapdataAccessorBase<MapdataStage, MapdataStage::SData> {
public:
  MapdataStageAccessor(const KmpSectionHeader* header)
      : MapdataAccessorBase<MapdataStage, MapdataStage::SData>(header) {
    init((const MapdataStage::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  }
};

class MapdataStartPointAccessor
    : public MapdataAccessorBase<MapdataStartPoint, MapdataStartPoint::SData> {
public:
  MapdataStartPointAccessor(const KmpSectionHeader* header);

  MapdataStartPoint* get(u16 i) const;
};

class MapdataFileAccessor {
public:
  struct SData {
    u32 magic;
    u32 fileSize;
    u16 numSections;
    u16 headerSize;
    u32 revision;
    s32 offsets[];
  };

  MapdataFileAccessor(const SData* data);
  u32 getVersion() const;
  const KmpSectionHeader* findSection(u32 sectionName) const;

private:
  const SData* mpData;
  u32* mpSectionDef;
  u32 mVersion;
  u32 mSectionDefOffset;
};
static_assert(sizeof(MapdataFileAccessor) == 0x10);

class CourseMap {
public:
  static CourseMap* createInstance();
  static void destroyInstance();
  static inline CourseMap* instance() { return spInstance; }
  static void* loadFile(s32 archiveIdx, const char* filename);

  inline u32 getVersion() const { return mpCourse->getVersion(); }

  MapdataAreaBase* getArea(u16 i) const;
  MapdataAreaBase* getAreaByPriority(u16 i) const;
  MapdataCannonPoint* getCannonPoint(u16 i) const;
  MapdataCamera* getCamera(u16 i) const;
  MapdataCamera* getAreaCamera(u16 areaIdx) const;
  MapdataCheckPoint* getCheckPoint(u16 i) const;
  MapdataCheckPath* getCheckPath(u16 i) const;
  MapdataCheckPath* findCheckPath(s32 cpIdx) const;
  MapdataEnemyPath* getEnemyPath(u16 i) const;
  MapdataEnemyPoint* getEnemyPoint(u16 i) const;
  MapdataGeoObj* getGeoObj(u16 i) const;
  MapdataItemPoint* getItemPoint(u16 i) const;
  MapdataItemPath* getItemPath(u16 i) const;
  MapdataJugemPoint* getJugemPoint(u16 i) const;
  MapdataMissionPoint* getMissionPoint(u16 i) const;
  MapdataPointInfo* getPointInfo(u16 i) const;
  MapdataStage* getStage() const;
  MapdataStartPoint* getStartPoint(u16 i) const;

  inline MapdataEnemyPathAccessor* getEnemyPathAccessor() { return mpEnemyPath; }
  inline u16 getEnemyPathCount() const {
    return (mpEnemyPath && mpEnemyPath->size() != 0) ? mpEnemyPath->size() : 0;
  }
  // The second enemy-link pass reloads the accessor after the size check.
  inline u16 countEnemyPaths() const {
    return (mpEnemyPath && mpEnemyPath->size() != 0)
               ? const_cast<CourseMap*>(this)->getEnemyPathAccessor()->size()
               : 0;
  }
  inline u16 getItemPathCount() const {
    return (mpItemPath && mpItemPath->size() != 0) ? mpItemPath->size() : 0;
  }
  inline u16 getPointInfoCount() const {
    return mpPointInfo ? mpPointInfo->size() : 0;
  }
  inline u16 getGeoObjCount() const {
    if (mpGeoObj) {
      return mpGeoObj->size();
    }
    return 0;
  }

  MapdataCamera* getGoalCamera() const { return mpGoalCamera; }
  MapdataCamera* getType9Camera() const { return mpType9Camera; }
  MapdataCamera* getOpeningPanCamera() const { return mpOpeningPanCamera; }

  u16 getAreaCount() const;
  u16 getCameraCount() const;
  u16 getEnemyPointCount() const;
  u16 getItemPointCount() const;
  const MapdataItemPathAccessor* getItemPaths() const { return mpItemPath; }
  inline s32 countItemPoints() const { return mpItemPoint ? mpItemPoint->size() : 0; }
  inline s32 countAreas() const { return mpArea ? mpArea->size() : 0; }

  // Finds the area of that type that pos is in, or -1. Tests the area firstIdx first.
  s16 findArea(const EGG::Vector3f& pos, s16 firstIdx, s32 type) const;
  // The points that come after and before a point of the item routes. They return 255 if the point
  // has no such link.
  u8 getNextItemPoint(const u8& idx, u8 link) const;
  u8 getNextItemPointCount(const u8& idx) const;
  u8 getPrevItemPoint(const u8& idx, u8 link) const;
  u8 getPrevItemPointCount(const u8& idx) const;
  u16 getJugemPointCount() const;
  //! @brief Inline form of getJugemPointCount().
  inline u16 countJugemPoints() const {
    if (mpJugemPoint) {
      return mpJugemPoint->size();
    }
    return 0;
  }
  u16 getStartPointCount() const;
  inline u16 getCheckPointCount() const {
    return mpCheckPoint ? mpCheckPoint->size() : 0;
  }
  inline s32 getCheckPathCount() const {
    return mpCheckPath ? mpCheckPath->size() : 0;
  }
  //! @return Whether the course has laps.
  inline bool hasCheckPoints() const {
    bool result = getCheckPointCount() != 0;
    if (result) {
      result = getCheckPathCount() != 0;
    }
    return result;
  }
  inline s32 getLastKcp() const {
    return hasCheckPoints() ? static_cast<s32>(mpCheckPoint->lastKcp()) : -1;
  }
  inline MapdataCheckPathAccessor* getCheckPathAccessor() const {
    return mpCheckPath;
  }

  s16 searchNextCheckpoint(s32 playerIdx, const EGG::Vector3f& pos, s16 depth,
                           const MapdataCheckPoint* cp, f32* distanceRatio,
                           u32 flags, bool useCache) const;
  s16 searchPrevCheckpoint(s32 playerIdx, const EGG::Vector3f& pos, s16 depth,
                           const MapdataCheckPoint* cp, f32* distanceRatio,
                           u32 flags, bool useCache) const;
  s16 findSectorRec(s32 playerIdx, const EGG::Vector3f& pos, s16 depth,
                    bool isBackwards, MapdataCheckPoint* cp,
                    f32* distanceRatio, u32 flags) const;
  s16 findSector(s32 playerIdx, const EGG::Vector3f& pos, u16 cpId,
                 f32* distanceRatio, bool fullSearch) const;
  void clearSectorChecked() const;
  u16 getEntryOffsetMs(u16 cpId, const EGG::Vector3f& pos,
                       const EGG::Vector3f& prevPos) const;

  /*template <typename T, typename TAccessor>
  TAccessor* parse(u32 sectionName);*/
  MapdataAreaAccessor* parseAreas(u32 sectionName);
  MapdataCameraAccessor* parseCameras(u32 sectionName);
  MapdataCannonPointAccessor* parseCannonPoints(u32 sectionName);
  MapdataEnemyPathAccessor* parseEnemyPaths(u32 sectionName);
  MapdataEnemyPointAccessor* parseEnemyPoints(u32 sectionName);
  MapdataGeoObjAccessor* parseGeoObjs(u32 sectionName);
  MapdataCheckPointAccessor* parseCheckpoints(u32 sectionName);
  MapdataCheckPathAccessor* parseCheckPaths(u32 sectionName);
  MapdataItemPathAccessor* parseItemPaths(u32 sectionName);
  MapdataItemPointAccessor* parseItemPoints(u32 sectionName);
  MapdataJugemPointAccessor* parseJugemPoints(u32 sectionName);
  MapdataStartPointAccessor* parseKartpoints(u32 sectionName);
  MapdataMissionPointAccessor* parseMissionPoints(u32 sectionName);
  MapdataPointInfoAccessor* parsePointInfo(u32 sectionName);
  MapdataStageAccessor* parseStage(u32 sectionName);

  friend void ::CourseMap_init(CourseMap* self);

private:
  CourseMap();
  virtual ~CourseMap();

  static CourseMap* spInstance;

  MapdataFileAccessor* mpCourse;

  MapdataStartPointAccessor* mpStartPoint;
  MapdataEnemyPathAccessor* mpEnemyPath;
  MapdataEnemyPointAccessor* mpEnemyPoint;
  MapdataItemPathAccessor* mpItemPath;
  MapdataItemPointAccessor* mpItemPoint;
  MapdataCheckPathAccessor* mpCheckPath;
  MapdataCheckPointAccessor* mpCheckPoint;
  MapdataPointInfoAccessor* mpPointInfo;
  MapdataGeoObjAccessor* mpGeoObj;
  MapdataAreaAccessor* mpArea;
  MapdataCameraAccessor* mpCamera;
  MapdataJugemPointAccessor* mpJugemPoint;
  MapdataCannonPointAccessor* mpCannonPoint;
  MapdataStageAccessor* mpStageInfo;
  MapdataMissionPointAccessor* mpMissionPoint;

  MapdataCamera* mpGoalCamera;
  MapdataCamera* mpType9Camera;
  MapdataCamera* mpOpeningPanCamera;
  unk _50;
};

} // namespace System
