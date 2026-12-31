#define EGG_VECTOR3F_DESTRUCTOR
#define VEC2_DTOR_INLINE
#include "CourseMap.hpp"

#include <nw4r/math/mathTriangular.hpp>

#include "system/RaceConfig.hpp"
#include "system/ResourceManager.hpp"

// Some map-data helpers below were adapted with reference to Kinoko (MIT License).

extern "C" const EGG::Vector3f RKSystem_ex;
extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" const EGG::Vector3f lbl_802A4148;
extern "C" {

EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v) NEVER_INLINE;
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s) NEVER_INLINE;
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b) NEVER_INLINE;
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b) NEVER_INLINE;
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s) NEVER_INLINE;
void FilterEffectMgr_setColor(u32 flareColor, u8 flareToggle, u8 flareAlpha);
void Holder_ENPT_initLinks(System::MapdataEnemyPoint* ep, u8 idx);
void Holder_ENPH_toggleENPHLink(System::MapdataEnemyPath* ep, u8 a, u8 b);
void Holder_ITPT_initLinks(System::MapdataItemPoint* ip, u8 idx);
} // extern "C"

void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                const EGG::Vector3f& v) NEVER_INLINE;

inline EGG::Vector2f::~Vector2f() {}
inline EGG::Vector3f::~Vector3f() {}

// .rodata (0x8088F8E8..0x8088FA3C)
static const s8 X_TRANSLATION_TABLE[12][12] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {-5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {-10, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {-10, 5, -5, 10, 0, 0, 0, 0, 0, 0, 0, 0},
    {-10, 0, 10, -5, 5, 0, 0, 0, 0, 0, 0, 0},
    {-10, -2, 6, -6, 2, 10, 0, 0, 0, 0, 0, 0},
    {-5, 5, -10, 0, 10, -5, 5, 0, 0, 0, 0, 0},
    {-10, 0, 10, -5, 5, -10, 0, 10, 0, 0, 0, 0},
    {-10, -2, 6, -6, 2, 10, -10, -2, 6, 0, 0, 0},
    {-10, 0, 10, -5, 5, -10, 0, 10, -5, 5, 0, 0},
    {-10, -2, 6, -6, 2, 10, -10, -2, 6, -6, 2, 0},
    {-10, -2, 6, -6, 2, 10, -10, -2, 6, -6, 2, 10},
};

static const s8 Z_TRANSLATION_TABLE[12][12] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 2, 2, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 2, 2, 2, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 2, 2, 2, 0, 0, 0},
    {0, 0, 0, 1, 1, 2, 2, 2, 3, 3, 0, 0},
    {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 0},
    {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3},
};

static const s8 JUGEM_OFFSET_TABLE[12][2] = {
    {-1, 0}, {1, 0}, {-3, 0}, {3, 0},
    {-1, 1}, {1, 1}, {-3, 1}, {3, 1},
    {-1, 2}, {1, 2}, {-3, 2}, {3, 2},
};

extern "C" const f32 lbl_1_rodata_300 = 50.0f;
namespace System {

// .data (0x808B2C20..0x808B2C30)
static f32 sHalfGridWidth = 700.0f;
static f32 sLongitudinalSpacing = 1300.0f;
static f32 sSkewAngle = 28.0f;
static f32 sEvenRowOffset = 300.0f;

// .bss (0x809BD6E8..0x809BD6F8)
CourseMap* CourseMap::spInstance;
static f32 sOddRowOffset;
extern "C" f32 lbl_1_bss_10; // never read or written in this file
f32 lbl_1_bss_10;

CourseMap* CourseMap::createInstance() {
  if (spInstance == nullptr) {
    spInstance = new CourseMap();
  }

  return spInstance;
}

void CourseMap::destroyInstance() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

CourseMap::CourseMap()
    : mpStartPoint(nullptr), mpEnemyPath(nullptr), mpCheckPath(nullptr),
      mpCheckPoint(nullptr), mpGeoObj(nullptr), mpPointInfo(nullptr),
      mpArea(nullptr), mpCamera(nullptr), mpGoalCamera(nullptr),
      mpOpeningPanCamera(nullptr), _50(0) {}

CourseMap::~CourseMap() {}
} // namespace System

extern "C" void CourseMap_init(System::CourseMap* self) {
  using namespace System;
  void* file = CourseMap::loadFile(1, "course.kmp");
  self->mpCourse =
      new MapdataFileAccessor((const MapdataFileAccessor::SData*)file);

  self->mpStartPoint = self->parseKartpoints('KTPT');
  self->mpEnemyPath = self->parseEnemyPaths('ENPH');
  self->mpEnemyPoint = self->parseEnemyPoints('ENPT');
  self->mpItemPath = self->parseItemPaths('ITPH');
  self->mpItemPoint = self->parseItemPoints('ITPT');
  self->mpCheckPath = self->parseCheckPaths('CKPH');
  self->mpCheckPoint = self->parseCheckpoints('CKPT');
  self->mpGeoObj = self->parseGeoObjs('GOBJ');
  self->mpPointInfo = self->parsePointInfo('POTI');
  self->mpArea = self->parseAreas('AREA');
  self->mpCamera = self->parseCameras('CAME');
  self->mpJugemPoint = self->parseJugemPoints('JGPT');
  self->mpCannonPoint = self->parseCannonPoints('CNPT');
  self->mpMissionPoint = self->parseMissionPoints('MSPT');
  self->mpStageInfo = self->parseStage('STGI');

  for (u8 i = 0; i < self->getCameraCount(); i++) {
    MapdataCamera* cam = self->getCamera(i);
    if (cam->getCameraType() == 0) {
      self->mpGoalCamera = cam;
      break;
    }
  }

  for (u8 i = 0; i < self->getCameraCount(); i++) {
    MapdataCamera* cam = self->getCamera(i);
    if (cam->getCameraType() == 9) {
      self->mpType9Camera = cam;
      break;
    }
  }

  if (self->mpCourse->getVersion() >= 1920 &&
      self->mpCamera->getExtraValue() >= 0) {
    self->mpOpeningPanCamera =
        self->getCamera((u8)self->mpCamera->getExtraValue());
  }

  for (u8 i = 0; i < self->getAreaCount(); i++) {
    self->mpArea->get(i)->setIndex(i);
  }
  self->mpArea->sort();

  for (u8 i = 0; i < self->getEnemyPointCount(); i++) {
    Holder_ENPT_initLinks(self->getEnemyPoint(i), i);
  }

  for (u8 i = 0; i < self->getItemPointCount(); i++) {
    Holder_ITPT_initLinks(self->getItemPoint(i), i);
  }

  for (u8 i = 0; i < self->getJugemPointCount(); i++) {
    self->mpJugemPoint->get(i)->init();
  }

  for (u8 i = 0; i < self->getStartPointCount(); i++) {
    self->mpStartPoint->get(i)->initEnemyPoint();
  }

  sHalfGridWidth = 800.0f;
  sLongitudinalSpacing = 1200.0f;
  sSkewAngle = 30.0f;
  sOddRowOffset = 100.0f;
  sEvenRowOffset = 400.0f;

  if (self->getStage() != nullptr) {
    if (self->getStage()->getStartConfig() == 1) {
      sHalfGridWidth = 800.0f;
      sLongitudinalSpacing = 1200.0f;
      sSkewAngle = 25.0f;
      sOddRowOffset = 0.0f;
      sEvenRowOffset = 250.0f;
    }
    FilterEffectMgr_setColor(self->getStage()->getFlareColor(),
               self->getStage()->flareToggleEnabled(),
               self->getStage()->getFlareAlpha());
  }
}
namespace System {

void* CourseMap::loadFile(s32 archiveIdx, const char* filename) {
  return ResourceManager::spInstance.nonvol->getFile(archiveIdx, filename,
                                                     nullptr);
}

MapdataFileAccessor::MapdataFileAccessor(const MapdataFileAccessor::SData* data)
    : mpData(data) {
  u32 offset = data->headerSize - data->numSections * 4;
  mSectionDefOffset = offset;
  mpSectionDef = (u32*)((u8*)mpData + offset);
  if (offset > 12) {
    mVersion = *((u32*)mpSectionDef - 1);
  } else {
    mVersion = 0;
  }
}

s32 MapdataCamera::getCameraType() const { return mpData->cameraType; }

u16 CourseMap::getCameraCount() const {
  return mpCamera != nullptr ? mpCamera->size() : 0;
}

u32 MapdataFileAccessor::getVersion() const { return mVersion; }

s8 MapdataCameraAccessor::getExtraValue() const {
  return sectionHeader->extraValue;
}

void MapdataAreaBase::setIndex(u16 idx) { mIndex = idx; }

u16 CourseMap::getAreaCount() const {
  return mpArea ? mpArea->size() : 0;
}

u16 CourseMap::getEnemyPointCount() const {
  return mpEnemyPoint ? mpEnemyPoint->size() : 0;
}

u16 CourseMap::getItemPointCount() const {
  return mpItemPoint ? mpItemPoint->size() : 0;
}

u16 CourseMap::getJugemPointCount() const {
  return mpJugemPoint != nullptr ? mpJugemPoint->size() : 0;
}

u16 CourseMap::getStartPointCount() const {
  return mpStartPoint != nullptr ? mpStartPoint->size() : 0;
}

s32 MapdataStage::getStartConfig() const { return mpData->mStartConfig; }

u32 MapdataStage::getFlareColor() const { return mpData->mFlareColor; }

u8 MapdataStage::flareToggleEnabled() const { return mpData->mFlareToggle; }

MapdataStageAccessor* CourseMap::parseStage(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataStageAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataStageAccessor(sectionPtr);
  }

  return accessor;
}

MapdataMissionPointAccessor* CourseMap::parseMissionPoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataMissionPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataMissionPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataCannonPointAccessor* CourseMap::parseCannonPoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataCannonPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataCannonPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataJugemPointAccessor* CourseMap::parseJugemPoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataJugemPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataJugemPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataCameraAccessor* CourseMap::parseCameras(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataCameraAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataCameraAccessor(sectionPtr);
  }

  return accessor;
}

MapdataAreaAccessor* CourseMap::parseAreas(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataAreaAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataAreaAccessor((KmpSectionHeader*)sectionPtr);
  }

  return accessor;
}

MapdataPointInfoAccessor* CourseMap::parsePointInfo(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataPointInfoAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataPointInfoAccessor(sectionPtr);
  }

  return accessor;
}

MapdataGeoObjAccessor* CourseMap::parseGeoObjs(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataGeoObjAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataGeoObjAccessor(sectionPtr);
  }

  return accessor;
}

MapdataCheckPointAccessor* CourseMap::parseCheckpoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataCheckPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataCheckPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataCheckPathAccessor* CourseMap::parseCheckPaths(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataCheckPathAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataCheckPathAccessor(sectionPtr);
  }

  return accessor;
}

MapdataItemPointAccessor* CourseMap::parseItemPoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataItemPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataItemPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataItemPathAccessor* CourseMap::parseItemPaths(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataItemPathAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataItemPathAccessor(sectionPtr);
  }

  return accessor;
}

MapdataEnemyPointAccessor* CourseMap::parseEnemyPoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataEnemyPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataEnemyPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataEnemyPathAccessor* CourseMap::parseEnemyPaths(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataEnemyPathAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataEnemyPathAccessor(sectionPtr);
  }

  return accessor;
}

MapdataStartPointAccessor* CourseMap::parseKartpoints(u32 sectionName) {
  const KmpSectionHeader* sectionPtr = mpCourse->findSection(sectionName);

  MapdataStartPointAccessor* accessor = nullptr;
  if (sectionPtr) {
    accessor = new MapdataStartPointAccessor(sectionPtr);
  }

  return accessor;
}

MapdataAreaBase* MapdataAreaAccessor::get(u16 i) const {
  return i < this->size() ? this->entries[i] : nullptr;
}

MapdataJugemPoint* MapdataJugemPointAccessor::get(u16 i) const {
  return i < this->size() ? this->entries[i] : nullptr;
}

MapdataStartPoint* MapdataStartPointAccessor::get(u16 i) const {
  return i < this->size() ? this->entries[i] : nullptr;
}

MapdataGeoObj* CourseMap::getGeoObj(u16 i) const {
  u16 count = mpGeoObj ? mpGeoObj->size() : 0;
  return i < count ? mpGeoObj->get(i) : nullptr;
}

MapdataPointInfo* MapdataGeoObj::getPointInfo() const {
  return mpData->pathId == -1
             ? nullptr
             : CourseMap::instance()->getPointInfo(mpData->pathId);
}

const KmpSectionHeader*
MapdataFileAccessor::findSection(u32 sectionName) const {
  const KmpSectionHeader* sectionPtr = nullptr;

  for (u32 i = 0; i < mpData->numSections; i++) {
    const KmpSectionHeader* header =
        (const KmpSectionHeader*)((u8*)mpData + mpData->headerSize +
                                  mpSectionDef[i]);
    if (header->sectionMagic == sectionName) {
      sectionPtr = header;
      break;
    }
  }

  return sectionPtr;
}

MapdataStartPointAccessor::MapdataStartPointAccessor(
    const KmpSectionHeader* header)
    : MapdataAccessorBase<MapdataStartPoint, MapdataStartPoint::SData>(header) {
  if (CourseMap::instance()->getVersion() > 1830) {
    init((const MapdataStartPoint::SData*)(sectionHeader + 1),
         sectionHeader->entryCount);
  } else {
    init((const MapdataStartPoint::SData*)((u8*)sectionHeader + 4), 1);
  }
}

static inline f32 squareF32(f32 x) { return x * x; }

static inline EGG::Vector3f rotateVec(const EGG::Quatf& q,
                                      const EGG::Vector3f& v) {
  EGG::Vector3f out;
  VEC3_fromQuaternionRotated(out, q, v);
  return out;
}

void MapdataStartPoint::findKartStartPoint(EGG::Vector3f* pos,
                                           EGG::Vector3f* rot, u8 placement,
                                           u8 playerCount) const {
  if (pos != nullptr) {
    EGG::Quatf rotation;
    EGG::Vector3f back;
    EGG::Vector3f right;
    EGG::Vector3f xTmp;
    EGG::Vector3f tmpPos;
    EGG::Vector3f vRes;

    rotation.setRPY(0.017453292f * mpData->rotation.x,
                    0.017453292f * mpData->rotation.y,
                    0.017453292f * mpData->rotation.z);

    const EGG::Vector3f& t0 = VEC3_fromNeg(lbl_802A4148);
    const EGG::Vector3f& t1 = rotateVec(rotation, t0);
    back = t1;
    const EGG::Vector3f& t2 = VEC3_fromNeg(RKSystem_ex);
    const EGG::Vector3f& t3 = rotateVec(rotation, t2);
    right = t3;

    s32 dir = 1;
    if (CourseMap::instance()->getStage() != nullptr &&
        CourseMap::instance()->getStage()->getPolePosition() == 1) {
      dir = -1;
    }

    f32 cos = nw4r::math::CosDeg(sSkewAngle);
    f32 sin = (f32)dir * nw4r::math::SinDeg(sSkewAngle);

    const EGG::Vector3f& t4 = VEC3_fromNeg(back);
    const EGG::Vector3f& t5 = Vec3_scale(
        t4,
        sin * (sHalfGridWidth *
               ((f32)(dir * X_TRANSLATION_TABLE[playerCount - 1][0]) + 10.0f) /
               10.0f) /
            cos);
    xTmp = t5;

    s8 zTrans = Z_TRANSLATION_TABLE[playerCount - 1][placement];
    f32 zScalar = sEvenRowOffset * (f32)(zTrans >> 1) +
                  (sLongitudinalSpacing * (f32)zTrans +
                   sOddRowOffset * (f32)((zTrans + 1) >> 1));
    const EGG::Vector3f& t6 = Vec3_scale(back, zScalar);
    const EGG::Vector3f& t7 = Vec3_add(xTmp, t6);
    const EGG::Vector3f& t8 = Vec3_scale(right, sHalfGridWidth);
    const EGG::Vector3f& t9 = VEC3_sub(t7, t8);
    tmpPos = t9;
    tmpPos += mpData->position;

    const EGG::Vector3f& t10 = Vec3_scale(right, cos);
    const EGG::Vector3f& t11 = Vec3_scale(back, sin);
    const EGG::Vector3f& t12 = Vec3_add(t10, t11);
    vRes = t12;

    s32 tmpTrans = dir * X_TRANSLATION_TABLE[playerCount - 1][placement];
    f32 tmpScalar = sHalfGridWidth * ((f32)tmpTrans + 10.0f) / (10.0f * cos);
    const EGG::Vector3f& t13 = Vec3_scale(vRes, tmpScalar);

    *pos = Vec3_add(tmpPos, t13);
  }

  if (rot != nullptr) {
    rot->set(mpData->rotation.x, mpData->rotation.y, mpData->rotation.z);
  }
}

extern "C" void Holder_KTPT_calcCoordinates(const MapdataStartPoint* self, EGG::Vector3f* pos,
                          EGG::Vector3f* rot, u8 rank, u8 playerCount);

extern "C" MapdataCheckPath* CheckpathHolder_findCheckpathForCheckpoint(
    const MapdataCheckPathAccessor* self, s32 cpIdx);

static inline void initCheckPointLinksAndMeta(MapdataCheckPointAccessor* self,
                                              s8& outMaxKcp,
                                              s16& outFinishLine) {
  u16 i;
  s16 finishLine;
  s8 maxKcp;
  maxKcp = -1;
  finishLine = -1;
  for (i = 0; i < self->size(); i++) {
    self->getEntry(i)->initLinks(self, i);
    s8 lapCheck = (s8)self->getEntry(i)->data()->lapCheck;
    if (lapCheck == 0) {
      finishLine = i;
    }
    if (lapCheck > maxKcp) {
      maxKcp = lapCheck;
    }
  }
  outMaxKcp = maxKcp;
  outFinishLine = finishLine;
}

template <>
inline MapdataAccessorBase<MapdataPointInfo, MapdataPointInfo::SData>::MapdataAccessorBase(
    const KmpSectionHeader* header) {
  // The original repeats the stores of the base class. Only volatile keeps them here.
  volatile MapdataAccessorBase* self = this;
  self->entries = nullptr;
  self->numEntries = 0;
  self->sectionHeader = header;
}

extern "C" MapdataPointInfo* MapdataAreaBase_getRoute(const MapdataAreaBase* area);

extern "C" bool CourseMap_getMiniMapAREAParams(CourseMap* self, EGG::Vector3f* outMin,
                          EGG::Vector3f* outMax);

extern "C" void Holder_ENPT_initLinks(MapdataEnemyPoint* self, u8 idx);

extern "C" u8 CourseMap_getNextENPT(const CourseMap* self, const u8& idx, u8 link);

extern "C" u8 CourseMap_getNextENPTCount(const CourseMap* self, const u8& idx);

extern "C" u8 CourseMap_getPrevENPT(const CourseMap* self, const u8& idx, u8 link);

extern "C" u8 CourseMap_getPrevENPTCount(const CourseMap* self, const u8& idx);

extern "C" void CourseMap_toggleENPH(CourseMap* self, u8 a, u8 b);

extern "C" void Holder_ENPT_addPrevLink(MapdataEnemyPoint* self, u8 idx);
extern "C" void Holder_ENPT_addNextLink(MapdataEnemyPoint* self, u8 idx);
extern "C" void Holder_ENPT_addLink(MapdataEnemyPoint* self, u8 idx);

extern "C" void Holder_ENPH_toggleENPHLink(MapdataEnemyPath* self, u8 pathIdx, u8 enable);

static inline u16 countItemPaths(CourseMap* map) {
  return map->getItemPathCount();
}

static inline MapdataItemPath* getItemPathAt(CourseMap* map, u16 index) {
  return map->getItemPath(index);
}

static inline void appendPreviousItemPoint(MapdataItemPoint* point, u8 pathIndex,
                                           CourseMap* map) {
  MapdataItemPath* path = map->getItemPath(pathIndex);
  const MapdataItemPath::SData* data = path->data();
  point->mPrev[point->mPrevCount] = data->start + data->size - 1;
  point->mPrevCount++;
}

static inline void appendNextItemPoint(MapdataItemPoint* point, u8 pathIndex,
                                       CourseMap* map) {
  MapdataItemPath* path = map->getItemPath(pathIndex);
  point->mNext[point->mNextCount] = path->data()->start;
  point->mNextCount++;
}

extern "C" void Holder_ITPT_initLinks(MapdataItemPoint* self, u8 idx);

extern "C" void Holder_JGPT_getPosition(MapdataJugemPoint* self, EGG::Vector3f* outPos,
                          u8 playerIdx);
} // namespace System

extern "C" void* fn_1_43E0(void* object, s32 deleteFlag) {
  if (object && deleteFlag > 0) {
    ::operator delete(object);
  }
  return object;
}
extern "C" {

EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v) {
  return EGG::Vector3f(-v.x, -v.y, -v.z);
}
} // extern "C"

void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                const EGG::Vector3f& v) {
  q.rotateVector(v, out);
}
extern "C" {

EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s) {
  return EGG::Vector3f(v.x * s, v.y * s, v.z * s);
}

EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return EGG::Vector3f(a.x + b.x, a.y + b.y, a.z + b.z);
}

EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  return EGG::Vector3f(a.x - b.x, a.y - b.y, a.z - b.z);
}
} // extern "C"

namespace System {

void MapdataStartPoint::initEnemyPoint() {
  EGG::Quatf rot;
  rot.setRPY(0.017453292f * mpData->rotation.x,
             0.017453292f * mpData->rotation.y,
             0.017453292f * mpData->rotation.z);

  EGG::Vector3f forward, right, up;
  VEC3_fromQuaternionRotated(forward, rot, lbl_802A4148);
  VEC3_fromQuaternionRotated(right, rot, RKSystem_ex);
  VEC3_fromQuaternionRotated(up, rot, RKSystem_ey);

  f32 cos20 = nw4r::math::CosFIdx(20.0f * (256.0f / 360.0f));
  f32 sin20 = nw4r::math::SinFIdx(20.0f * (256.0f / 360.0f));
  f32 tan20 = sin20 / cos20;

  u8 bestIdx = 0xff;
  f32 bestDist = 100000000.0f;
  for (u8 i = 0; i < CourseMap::instance()->getEnemyPointCount(); i++) {
    MapdataEnemyPoint* ep = CourseMap::instance()->getEnemyPoint(i);
    EGG::Vector3f epPos = ep->getPosition();
    EGG::Vector3f diff(epPos.x - mpData->position.x,
                       epPos.y - mpData->position.y,
                       epPos.z - mpData->position.z);
    f32 z = forward.dot(diff);
    if (z >= 0.0f) {
      f32 r2 = squareF32(z * tan20);
      f32 x = right.dot(diff);
      f32 y = up.dot(diff);
      if (x * x + y * y < r2) {
        if (bestIdx == 0xff || z < bestDist) {
          bestDist = z;
          bestIdx = i;
        }
      }
    }
  }
  if (bestIdx == 0xff) {
    bestIdx = 0;
  }
  mEnemyPoint = bestIdx;
}

extern "C" void Holder_KTPT_calcCoordinates(const MapdataStartPoint* self, EGG::Vector3f* pos,
                          EGG::Vector3f* rot, u8 rank, u8 playerCount) {
  self->findKartStartPoint(pos, rot, rank - 1, playerCount);
}

MapdataStartPoint* CourseMap::getStartPoint(u16 i) const {
  u16 count = mpStartPoint ? mpStartPoint->size() : 0;
  return i < count ? mpStartPoint->get(i) : nullptr;
}

MapdataEnemyPoint* CourseMap::getEnemyPoint(u16 i) const {
  u16 count = mpEnemyPoint ? mpEnemyPoint->size() : 0;
  if (i < count) {
    return mpEnemyPoint->getEntry(i);
  }
  return nullptr;
}

MapdataEnemyPath* CourseMap::getEnemyPath(u16 i) const {
  u16 count =
      (mpEnemyPath && mpEnemyPath->size() != 0) ? mpEnemyPath->size() : 0;
  return i < count ? mpEnemyPath->get(i) : nullptr;
}

void MapdataEnemyPath::init() {
  mMaxY = -1.0f;
  mMinY = -1.0f;
  for (u16 i = mpData->start; i < (u8)(mpData->start + mpData->size - 1); i++) {
    MapdataEnemyPoint* ep = CourseMap::instance()->getEnemyPoint(i);
    EGG::Vector3f pos = ep->getPosition();
    if (mMaxY < 0.0f || mMaxY < pos.y) {
      mMaxY = pos.y;
    }
    if (mMinY < 0.0f || mMinY > pos.y) {
      mMinY = pos.y;
    }
  }
}

MapdataItemPoint* CourseMap::getItemPoint(u16 i) const {
  u16 count = mpItemPoint ? mpItemPoint->size() : 0;
  return i < count ? mpItemPoint->get(i) : nullptr;
}

MapdataItemPath* CourseMap::getItemPath(u16 i) const {
  u16 count = (mpItemPath && mpItemPath->size() != 0) ? mpItemPath->size() : 0;
  return i < count ? mpItemPath->get(i) : nullptr;
}

void MapdataCheckPathAccessor::init() {
  s8 maxDepth = -1;
  getEntry(0)->findDepth(0, this);
  for (u16 i = 0; i < size(); i++) {
    if (getEntry(i)->getDepth() > maxDepth) {
      maxDepth = getEntry(i)->getDepth();
    }
  }
  mPercentIncrease = 1.0f / (1.0f + (f32)maxDepth);
}

extern "C" MapdataCheckPath* CheckpathHolder_findCheckpathForCheckpoint(
    const MapdataCheckPathAccessor* self, s32 cpIdx) {
  for (u16 i = 0; i < self->size(); i++) {
    MapdataCheckPath* path = self->get(i);
    if (path->contains(cpIdx)) {
      return path;
    }
  }
  return nullptr;
}

MapdataCheckPath::MapdataCheckPath(const SData* data)
    : mpData(data), mDepth(-1), mInvSize(1.0f) {
  mInvSize = 1.0f / data->size;
}

void MapdataCheckPath::findDepth(s8 depth, MapdataCheckPathAccessor* accessor) {
  if (mDepth != -1) {
    return;
  }
  mDepth = depth;
  for (u16 i = 0; i < 6; i++) {
    if (mpData->next[i] != 0xff) {
      accessor->getEntry(mpData->next[i])->findDepth(depth + 1, accessor);
    }
  }
}

void MapdataCheckPointAccessor::init() {
  if (numEntries == 0) {
    return;
  }

  s8 maxKcp;
  s16 finishLine;
  initCheckPointLinksAndMeta(this, maxKcp, finishLine);

  mLastKcp = maxKcp;
  mFinishLineId = finishLine;
  getEntry(mFinishLineId)->initLastKcp(0);
  CourseMap::instance()->clearSectorChecked();
  *(f32*)_10 = computeMeanTotalDistance();
}

MapdataCheckPoint::MapdataCheckPoint(const SData* data)
    : mpData(data), mNextCount(0), mPrevCount(0), mFlags(0), mId(0) {
  for (s32 i = 0; i < 6; i++) {
    mpPrevPoints[i] = nullptr;
  }
  for (s32 i = 0; i < 6; i++) {
    mNextPoints[i].checkpoint = nullptr;
  }
  mMidpoint.x = 0.5f * (mpData->left.x + mpData->right.x);
  mMidpoint.y = 0.5f * (mpData->left.y + mpData->right.y);
  const SData* directionData = static_cast<const volatile MapdataCheckPoint*>(this)->mpData;
  f32 rx = directionData->right.x;
  f32 lx = directionData->left.x;
  f32 ly = directionData->left.y;
  f32 ry = directionData->right.y;
  mDir.y = lx - rx;
  mDir.x = ry - ly;
  mDir.normalise();
}

void MapdataCheckPoint::initLinks(MapdataCheckPointAccessor* accessor, u16 id) {
  mId = id;

  if (mpData->prevPt == 0xff) {
    MapdataCheckPath* path = CourseMap::instance()->findCheckPath(id);
    if (path != nullptr) {
      mPrevCount = 0;
      for (s32 i = 0; i < 6; i++) {
        u16 prevPathIdx = path->getPrevPath(i);
        if (prevPathIdx != 0xff) {
          MapdataCheckPath* prevPath =
              CourseMap::instance()->getCheckPath(prevPathIdx);
          u16 prevCp = (u8)(prevPath->data()->start + prevPath->data()->size - 1);
          mpPrevPoints[mPrevCount] = accessor->get(prevCp);
          mPrevCount++;
        }
      }
    }
  } else {
    mpPrevPoints[0] = accessor->get(mpData->prevPt);
    mPrevCount = 1;
  }

  if (mpData->nextPt == 0xff) {
    MapdataCheckPath* path = CourseMap::instance()->findCheckPath(id);
    if (path != nullptr) {
      mNextCount = 0;
      for (s32 i = 0; i < 6; i++) {
        u16 nextPathIdx = path->getNextPath(i);
        if (nextPathIdx != 0xff) {
          MapdataCheckPath* nextPath =
              CourseMap::instance()->getCheckPath(nextPathIdx);
          u16 nextCp = nextPath->data()->start;
          mNextPoints[mNextCount].checkpoint = accessor->get(nextCp);
          mNextCount++;
        }
      }
    }
  } else {
    mNextPoints[0].checkpoint = accessor->get(mpData->nextPt);
    mNextCount = 1;
  }

  for (s32 i = 0; i < 6; i++) {
    if (i < mNextCount) {
      MapdataCheckPoint* next = mNextPoints[i].checkpoint;
      EGG::Vector2f diff = next->mMidpoint - mMidpoint;
      mNextPoints[i].distance = diff.normalise();
      const SData* d0 = mpData;
      const SData* d1 = next->mpData;
      f32 lx0 = d0->left.x;
      f32 ly0 = d0->left.y;
      f32 ly1 = d1->left.y;
      f32 lx1 = d1->left.x;
      mNextPoints[i].p0diff.x = lx1 - lx0;
      mNextPoints[i].p0diff.y = ly1 - ly0;
      const SData* rd0 = mpData;
      const SData* rd1 = next->mpData;
      f32 rx0 = rd0->right.x;
      f32 ry0 = rd0->right.y;
      f32 ry1 = rd1->right.y;
      f32 rx1 = rd1->right.x;
      mNextPoints[i].p1diff.x = rx1 - rx0;
      mNextPoints[i].p1diff.y = ry1 - ry0;
    } else {
      mNextPoints[i].distance = 0.0f;
      mNextPoints[i].p0diff.y = 0.0f;
      mNextPoints[i].p0diff.x = 0.0f;
      mNextPoints[i].p1diff.y = 0.0f;
      mNextPoints[i].p1diff.x = 0.0f;
    }
  }
}

void MapdataCheckPoint::initLastKcp(u8 lastKcp) {
  if ((s8)mpData->lapCheck == -1) {
    mLastKcp = lastKcp;
  } else {
    mLastKcp = mpData->lapCheck;
  }
  setPlayerFlags(0);
  for (s32 i = 0; i < nextCount(); i++) {
    if (!nextPoint(i)->isPlayerFlagged(0)) {
      MapdataCheckPoint* next = nextPoint(i);
      next->initLastKcp(mLastKcp);
    }
  }
}

MapdataCheckPoint* CourseMap::getCheckPoint(u16 i) const {
  u16 count = mpCheckPoint ? mpCheckPoint->size() : 0;
  return i < count ? mpCheckPoint->get(i) : 0;
}

MapdataCheckPath* CourseMap::getCheckPath(u16 i) const {
  u16 count = mpCheckPath ? mpCheckPath->size() : 0;
  return i < count ? mpCheckPath->get(i) : 0;
}

MapdataCheckPath* CourseMap::findCheckPath(s32 cpIdx) const {
  return mpCheckPath->findCheckpathForCheckpoint(cpIdx);
}

MapdataPointInfoAccessor::MapdataPointInfoAccessor(
    const KmpSectionHeader* header)
    : MapdataAccessorBase<MapdataPointInfo, MapdataPointInfo::SData>(header) {
  init(static_cast<const volatile KmpSectionHeader*>(header)->entryCount);
}

MapdataPointInfo* CourseMap::getPointInfo(u16 i) const {
  u16 count = mpPointInfo ? mpPointInfo->size() : 0;
  return i < count ? mpPointInfo->get(i) : 0;
}

MapdataAreaAccessor::MapdataAreaAccessor(KmpSectionHeader* header)
    : byPriority(nullptr) {
  sectionHeader = header;
  u16 count = sectionHeader->entryCount;
  if (count != 0) {
    numEntries = count;
    entries = new MapdataAreaBase*[count];
  }
  for (u16 i = 0; i < count; i++) {
    const MapdataAreaBase::SData* data;
    if (CourseMap::instance()->getVersion() >= 2200) {
      data = (const MapdataAreaBase::SData*)(sectionHeader + 1) + i;
    } else {
      const u8* p = (const u8*)((const MapdataAreaBase::SData*)(sectionHeader + 1) + i);
      p -= i * 4;
      data = (const MapdataAreaBase::SData*)p;
    }
    switch (data->shape) {
    case 0:
      entries[i] = new MapdataAreaBox(data);
      break;
    case 1:
      entries[i] = new MapdataAreaCylinder(data);
      break;
    }
  }
  byPriority = new MapdataAreaBase*[count];
}

void MapdataAreaAccessor::sort() {
  for (u16 i = 0; i < size(); i++) {
    byPriority[i] = get(i);
  }
  for (s32 i = 1; i < size(); i++) {
    s32 j = i;
    MapdataAreaBase* entry = byPriority[i];
    while (j > 0 && byPriority[j - 1]->getPriority() < entry->getPriority()) {
      byPriority[j] = byPriority[j - 1];
      j--;
    }
    byPriority[j] = entry;
  }
}

MapdataAreaBase::MapdataAreaBase(const SData* data) {
  mIndex = -1;
  mpData = data;
  mBoundingSphereRadiusSq = 0.0f;
  mEllipseAspectRatio = 0.0f;
  mEllipseXRadiusSq = 0.0f;
  mDims.setZero();
  mXAxis.setZero();
  mYAxis.setZero();
  mZAxis.setZero();
}

bool MapdataAreaBase::isInside(const EGG::Vector3f& pos) const {
  EGG::Vector3f areaPos;
  f32 x, y, z;
  y = mpData->position.y;
  x = mpData->position.x;
  z = mpData->position.z;
  areaPos.x = x;
  areaPos.y = y;
  areaPos.z = z;
  f32 dx = areaPos.x - pos.x;
  f32 dz = areaPos.z - pos.z;
  f32 dy = areaPos.y - pos.y;
  return dx * dx + dy * dy + dz * dz > mBoundingSphereRadiusSq
             ? false
             : isInsideShape(pos);
}

s32 MapdataAreaBase::getRouteId() const {
  if (CourseMap::instance()->getVersion() >= 2200) {
    return (s8)mpData->railID;
  }
  return -1;
}

extern "C" MapdataPointInfo* MapdataAreaBase_getRoute(const MapdataAreaBase* area) {
  if (area->getRouteId() == -1) {
    return nullptr;
  }
  s32 route = area->getRouteId();
  CourseMap* map = CourseMap::instance();
  return map->getPointInfo(route);
}

MapdataAreaBox::MapdataAreaBox(const SData* data) : MapdataAreaBase(data) {
  mDims.x = 0.5f * (10000.0f * data->scale.x);
  mDims.y = 10000.0f * data->scale.y;
  mDims.z = 0.5f * (10000.0f * data->scale.z);

  mEllipseAspectRatio = 0.0f;
  mEllipseXRadiusSq = 0.0f;
  mBoundingSphereRadiusSq =
      mDims.y * mDims.y + (mDims.x * mDims.x + mDims.z * mDims.z);

  EGG::Quatf areaRot;
  areaRot.setRPY(0.017453292f * data->rotation.x,
                 0.017453292f * data->rotation.y,
                 0.017453292f * data->rotation.z);

  EGG::Vector3f areaX, areaY, areaZ;
  VEC3_fromQuaternionRotated(areaX, areaRot, RKSystem_ex);
  mXAxis = areaX;
  VEC3_fromQuaternionRotated(areaY, areaRot, RKSystem_ey);
  mYAxis = areaY;
  VEC3_fromQuaternionRotated(areaZ, areaRot, lbl_802A4148);
  mZAxis = areaZ;
}

bool MapdataAreaBox::isInsideShape(const EGG::Vector3f& pos) const {
  EGG::Vector3f relativePos(pos.x - mpData->position.x,
                            pos.y - mpData->position.y,
                            pos.z - mpData->position.z);

  f32 y = relativePos.dot(mYAxis);
  if (y > mDims.y || y < 0.0f) {
    return false;
  }

  f32 x = relativePos.dot(mXAxis);
  if (x > mDims.x || x < -mDims.x) {
    return false;
  }

  f32 z = relativePos.dot(mZAxis);
  if (z > mDims.z || z < -mDims.z) {
    return false;
  }

  return true;
}

MapdataAreaCylinder::MapdataAreaCylinder(const SData* data)
    : MapdataAreaBase(data) {
  mDims.x = 5000.0f * data->scale.x;
  mDims.y = 5000.0f * data->scale.y;
  mDims.z = 5000.0f * data->scale.z;

  mEllipseXRadiusSq = mDims.x * mDims.x;
  mBoundingSphereRadiusSq = mDims.x * mDims.x + mDims.z * mDims.z;
  mEllipseAspectRatio = data->scale.x / data->scale.z;

  EGG::Quatf areaRot;
  areaRot.setRPY(0.017453292f * data->rotation.x,
                 0.017453292f * data->rotation.y,
                 0.017453292f * data->rotation.z);

  EGG::Vector3f areaX, areaY, areaZ;
  VEC3_fromQuaternionRotated(areaX, areaRot, RKSystem_ex);
  mXAxis = areaX;
  VEC3_fromQuaternionRotated(areaY, areaRot, RKSystem_ey);
  mYAxis = areaY;
  VEC3_fromQuaternionRotated(areaZ, areaRot, lbl_802A4148);
  mZAxis = areaZ;
}

// Keep the original branch on the ellipse test.
#pragma push
#pragma opt_arithtransformation off
bool MapdataAreaCylinder::isInsideShape(const EGG::Vector3f& pos) const {
  EGG::Vector3f relativePos(pos.x - mpData->position.x,
                            pos.y - mpData->position.y,
                            pos.z - mpData->position.z);

  if (relativePos.dot(mYAxis) > mDims.y) {
    return false;
  }

  f32 x = relativePos.dot(mXAxis);
  f32 z = mEllipseAspectRatio * relativePos.dot(mZAxis);
  if (mEllipseXRadiusSq < x * x + z * z) {
    return false;
  }
  return true;
}
#pragma pop

MapdataAreaBase* CourseMap::getArea(u16 i) const {
  u16 count = mpArea ? mpArea->size() : 0;
  return i < count ? mpArea->get(i) : 0;
}

MapdataAreaBase* CourseMap::getAreaByPriority(u16 i) const {
  u16 count = mpArea ? mpArea->size() : 0;
  return i < count ? mpArea->getByPriority(i) : 0;
}

s16 CourseMap::findArea(const EGG::Vector3f& pos, s16 firstIdx,
                        s32 type) const {
  MapdataAreaBase* firstArea = nullptr;
  if (firstIdx >= 0) {
    firstArea = getArea(firstIdx);
    if (firstArea != nullptr && firstArea->getData()->type == type &&
        firstArea->isInside(pos)) {
      return firstIdx;
    }
  }

  for (u16 i = 0; i < getAreaCount(); i++) {
    MapdataAreaBase* area = getAreaByPriority(i);
    if (area != nullptr && area != firstArea &&
        area->getData()->type == type && area->isInside(pos)) {
      return area->getIndex();
    }
  }

  return -1;
}

extern "C" bool CourseMap_getMiniMapAREAParams(CourseMap* self, EGG::Vector3f* outMin,
                          EGG::Vector3f* outMax) {
  for (u16 i = 0; i < self->getAreaCount(); i++) {
    MapdataAreaBase* area = self->getAreaByPriority(i);
    s16 param0 = area->getData()->parameters[0];
    if (area != nullptr && (s32)area->getData()->type == 5 && param0 == 0) {
      const MapdataAreaBase::SData* d = area->getData();
      EGG::Vector3f rot;
      EGG::Vector3f pos;
      EGG::Vector3f scale;
      f32 rz = d->rotation.z, ry = d->rotation.y, rx = d->rotation.x;
      rot.x = rx;
      rot.y = ry;
      rot.z = rz;
      f32 pz = d->position.z, py = d->position.y, px = d->position.x;
      pos.x = px;
      pos.y = py;
      pos.z = pz;
      f32 sz = d->scale.z, sy = d->scale.y, sx = d->scale.x;
      scale.x = sx;
      scale.y = sy;
      scale.z = sz;
      outMin->x = pos.x - 5000.0f * scale.x;
      outMin->y = pos.y + 5000.0f * scale.y;
      outMin->z = pos.z + 5000.0f * scale.z;
      outMax->x = pos.x + 5000.0f * scale.x;
      outMax->y = pos.y + 5000.0f * scale.y;
      outMax->z = pos.z - 5000.0f * scale.z;
      return true;
    }
  }
  return false;
}

MapdataCamera* CourseMap::getCamera(u16 i) const {
  u16 count = mpCamera ? mpCamera->size() : 0;
  return i < count ? mpCamera->get(i) : 0;
}

MapdataCamera* CourseMap::getAreaCamera(u16 areaIdx) const {
  if (areaIdx < getAreaCount()) {
    MapdataAreaBase* area = getArea(areaIdx);
    if (area != nullptr) {
      s8 camIdx = area->getCameraIdx();
      if (camIdx >= 0) {
        return getCamera(camIdx);
      }
    }
  }
  return nullptr;
}

MapdataCamera* MapdataCamera::getNextCamera() const {
  if ((s8)mpData->cameraNext < 0) {
    return nullptr;
  }
  return CourseMap::instance()->getCamera((s8)mpData->cameraNext);
}

bool MapdataEnemyPoint::isNonPrivateBattle() {
  return (RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
              RaceConfig::Settings::GAMEMODE_BATTLE ||
          RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode ==
              RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE);
}

extern "C" void Holder_ENPT_initLinks(MapdataEnemyPoint* self, u8 idx) {
  self->_14 = idx;
  self->mNextCount = 0;
  self->mPrevCount = 0;
  bool isBattle = MapdataEnemyPoint::isNonPrivateBattle();

  for (u16 i = 0; i < CourseMap::instance()->getEnemyPathCount(); i++) {
    MapdataEnemyPath* path = CourseMap::instance()->getEnemyPath(i);
    const MapdataEnemyPath::SData* d = path->data();
    bool inPath;
    if (idx >= d->start && idx <= (u8)(d->start + d->size - 1)) {
      inPath = true;
    } else {
      inPath = false;
    }
    if (inPath) {
      if (idx == d->start) {
        for (u16 j = 0; j < 6; j++) {
          u8 prev = path->data()->last[j];
          if (path->data()->size > 1 && prev != 0xff) {
            self->mPrevCount++;
          }
        }
      } else if (self->mPrevCount == 0) {
        self->mPrevCount++;
      }

      if (idx == (u8)(path->data()->start + path->data()->size - 1)) {
        for (u16 j = 0; j < 6; j++) {
          if (path->data()->next[j] != 0xff) {
            self->mNextCount++;
          }
        }
      } else if (self->mNextCount == 0) {
        self->mNextCount++;
      }
    }
  }

  u8 origPrev = self->mPrevCount;
  u8 origNext = self->mNextCount;
  if (isBattle) {
    self->mNextCount = origNext + origPrev;
    self->mPrevCount = 0;
  }
  self->mPrevCap = self->mPrevCount;
  self->mNextCap = self->mNextCount;
  if (self->mPrevCount != 0) {
    self->_08 = new u8[self->mPrevCount];
  }
  self->_0c = new u8[self->mNextCap];

  for (s32 i = 0; i < self->mPrevCount; i++) {
    self->_08[i] = 0xff;
  }
  for (s32 i = 0; i < self->mNextCount; i++) {
    self->_0c[i] = 0xff;
  }

  u8 prevIdx = 0;
  u8 nextIdx = 0;
  u8 outNextIdx = 0;
  CourseMap* current;
  for (u16 i = 0; i < (current = CourseMap::instance())->countEnemyPaths();
       i++) {
    MapdataEnemyPath* path = CourseMap::instance()->getEnemyPath(i);
    const MapdataEnemyPath::SData* d = path->data();
    bool inPath;
    if (idx >= d->start && idx <= (u8)(d->start + d->size - 1)) {
      inPath = true;
    } else {
      inPath = false;
    }
    if (inPath) {
      if (isBattle) {
        if (idx == d->start) {
          for (u16 j = 0; j < origPrev; j++) {
            u8 prevPathIdx = path->data()->last[j];
            if (path->data()->size > 1 && prevPathIdx != 0xff) {
              CourseMap* map = CourseMap::instance();
              MapdataEnemyPath* prevPath = map->getEnemyPath(prevPathIdx);
              u16 flags = path->data()->battle_params;
              if (flags & (1u << prevIdx)) {
                self->_0c[outNextIdx] = prevPath->data()->start;
              } else {
                self->_0c[outNextIdx] =
                    prevPath->data()->start + prevPath->data()->size - 1;
              }
              prevIdx++;
              outNextIdx++;
            }
          }
        } else if (prevIdx == 0) {
          self->_0c[outNextIdx] = idx - 1;
          prevIdx++;
          outNextIdx++;
        }
      } else {
        if (idx == d->start) {
          for (u16 j = 0; j < self->mPrevCap; j++) {
            u8 prevPathIdx = path->data()->last[j];
            if (prevPathIdx != 0xff) {
              CourseMap* map = CourseMap::instance();
              MapdataEnemyPath* prevPath = map->getEnemyPath(prevPathIdx);
              self->_08[prevIdx] =
                  prevPath->data()->start + prevPath->data()->size - 1;
              prevIdx++;
            }
          }
        } else if (prevIdx == 0) {
          self->_08[prevIdx] = idx - 1;
          prevIdx++;
        }
      }

      if (idx == (u8)(path->data()->start + path->data()->size - 1)) {
        for (u16 j = 0; j < origNext; j++) {
          u8 nextPathIdx = path->data()->next[j];
          if (nextPathIdx != 0xff) {
            CourseMap* map = CourseMap::instance();
            MapdataEnemyPath* nextPath = map->getEnemyPath(nextPathIdx);
            u16 flags = path->data()->battle_params;
            if (flags & (1u << (nextIdx + 6))) {
              self->_0c[outNextIdx] =
                  nextPath->data()->start + nextPath->data()->size - 1;
            } else {
              self->_0c[outNextIdx] = nextPath->data()->start;
            }
            nextIdx++;
            outNextIdx++;
          }
        }
      } else if (nextIdx == 0) {
        self->_0c[outNextIdx] = idx + 1;
        nextIdx++;
        outNextIdx++;
      }
    }
  }
}

extern "C" u8 CourseMap_getNextENPT(const CourseMap* self, const u8& idx, u8 link) {
  MapdataEnemyPoint* ep = self->getEnemyPoint(idx);
  if (ep == nullptr) {
    return 0xff;
  }
  if (link >= ep->mNextCount) {
    return 0xff;
  }
  return ep->_0c[link];
}

extern "C" u8 CourseMap_getNextENPTCount(const CourseMap* self, const u8& idx) {
  MapdataEnemyPoint* ep = self->getEnemyPoint(idx);
  if (ep == nullptr) {
    return 0;
  }
  return ep->mNextCount;
}

extern "C" u8 CourseMap_getPrevENPT(const CourseMap* self, const u8& idx, u8 link) {
  MapdataEnemyPoint* ep = self->getEnemyPoint(idx);
  if (ep == nullptr) {
    return 0xff;
  }
  if (link >= ep->mPrevCount) {
    return 0xff;
  }
  return ep->_08[link];
}

extern "C" u8 CourseMap_getPrevENPTCount(const CourseMap* self, const u8& idx) {
  MapdataEnemyPoint* ep = self->getEnemyPoint(idx);
  if (ep == nullptr) {
    return 0;
  }
  return ep->mPrevCount;
}

extern "C" void CourseMap_toggleENPH(CourseMap* self, u8 a, u8 b) {
  for (u16 i = 0; i < self->getEnemyPathCount(); i++) {
    Holder_ENPH_toggleENPHLink(self->getEnemyPath(i), a, b);
  }
}

extern "C" void Holder_ENPH_toggleENPHLink(MapdataEnemyPath* self, u8 pathIdx, u8 enable) {
  u8 targetStart = CourseMap::instance()->getEnemyPath(pathIdx)->data()->start;
  const MapdataEnemyPath::SData* targetData =
      CourseMap::instance()->getEnemyPath(pathIdx)->data();
  u8 targetEnd = targetData->start + targetData->size - 1;

  for (s32 i = 0; i < 6; i++) {
    if (self->getPrevPath(i) == pathIdx) {
      if (enable != 0) {
        if (MapdataEnemyPoint::isNonPrivateBattle()) {
          MapdataEnemyPoint* ep =
              CourseMap::instance()->getEnemyPoint(self->data()->start);
          Holder_ENPT_addNextLink(ep, targetEnd);
        } else {
          MapdataEnemyPoint* ep =
              CourseMap::instance()->getEnemyPoint(self->data()->start);
          Holder_ENPT_addPrevLink(ep, targetEnd);
        }
      } else {
        Holder_ENPT_addLink(CourseMap::instance()->getEnemyPoint(self->data()->start),
                  targetEnd);
      }
    }
  }

  for (s32 i = 0; i < 6; i++) {
    const MapdataEnemyPath::SData* d = self->data();
    if (d->next[i] == pathIdx) {
      if (enable != 0) {
        MapdataEnemyPoint* ep = CourseMap::instance()->getEnemyPoint(
            (u8)(d->start + d->size - 1));
        Holder_ENPT_addNextLink(ep, targetStart);
      } else {
        Holder_ENPT_addLink(CourseMap::instance()->getEnemyPoint(
                      (u8)(d->start + d->size - 1)),
                  targetStart);
      }
    }
  }
}

extern "C" void Holder_ENPT_addPrevLink(MapdataEnemyPoint* self, u8 idx) {
  u8 count = self->mPrevCount;
  for (u8 i = 0; i < count; i++) {
    if (self->_08[i] == idx) {
      return;
    }
  }
  if (self->mPrevCount < self->mPrevCap) {
    self->_08[self->mPrevCount] = idx;
    self->mPrevCount++;
  }
}

extern "C" void Holder_ENPT_addNextLink(MapdataEnemyPoint* self, u8 idx) {
  u8 count = self->mNextCount;
  for (u8 i = 0; i < count; i++) {
    if (self->_0c[i] == idx) {
      return;
    }
  }
  if (self->mNextCount < self->mNextCap) {
    self->_0c[self->mNextCount] = idx;
    self->mNextCount++;
  }
}

extern "C" void Holder_ENPT_addLink(MapdataEnemyPoint* self, u8 idx) {
  for (u8 i = 0; i < self->mPrevCount; i++) {
    if (self->_08[i] == idx) {
      u8 j;
      for (j = i; j < self->mPrevCount - 1; j++) {
        self->_08[j] = self->_08[j + 1];
      }
      self->_08[j] = 0xff;
      self->mPrevCount--;
    }
  }
  for (u8 i = 0; i < self->mNextCount; i++) {
    if (self->_0c[i] == idx) {
      u8 j;
      for (j = i; j < self->mNextCount - 1; j++) {
        self->_0c[j] = self->_0c[j + 1];
      }
      self->_0c[j] = 0xff;
      self->mNextCount--;
    }
  }
}

extern "C" void Holder_ITPT_initLinks(MapdataItemPoint* self, u8 idx) {
  self->mNextCount = 0;
  self->mPrevCount = 0;
  for (s32 i = 0; i < 6; i++) {
    self->mPrev[i] = 0xff;
  }
  for (s32 i = 0; i < 6; i++) {
    self->mNext[i] = 0xff;
  }

  for (u16 i = 0; i < countItemPaths(CourseMap::instance()); i++) {
    MapdataItemPath* path = getItemPathAt(CourseMap::instance(), i);
    const MapdataItemPath::SData* d = path->data();
    bool inPath;
    if (idx >= d->start && idx <= (u8)(d->start + d->size - 1)) {
      inPath = true;
    } else {
      inPath = false;
    }
    if (inPath) {
      if (idx == d->start) {
        for (u16 j = 0; j < 6; j++) {
          u8 prevPathIdx = path->data()->last[j];
          if (prevPathIdx != 0xff) {
            appendPreviousItemPoint(self, prevPathIdx, CourseMap::instance());
          }
        }
      } else if (self->mPrevCount == 0) {
        self->mPrev[self->mPrevCount] = idx - 1;
        self->mPrevCount++;
      }

      if (idx == (u8)(path->data()->start + path->data()->size - 1)) {
        for (u16 j = 0; j < 6; j++) {
          u8 nextPathIdx = path->data()->next[j];
          if (nextPathIdx != 0xff) {
            appendNextItemPoint(self, nextPathIdx, CourseMap::instance());
          }
        }
      } else if (self->mNextCount == 0) {
        self->mNext[self->mNextCount] = idx + 1;
        self->mNextCount++;
      }
    }
  }
}

u8 CourseMap::getNextItemPoint(const u8& idx, u8 link) const {
  MapdataItemPoint* pt = getItemPoint(idx);
  if (pt == nullptr) {
    return 0xff;
  }
  return pt->getNext(link);
}

u8 CourseMap::getNextItemPointCount(const u8& idx) const {
  MapdataItemPoint* pt = getItemPoint(idx);
  if (pt == nullptr) {
    return 0;
  }
  return pt->getNextCount();
}

u8 CourseMap::getPrevItemPoint(const u8& idx, u8 link) const {
  MapdataItemPoint* pt = getItemPoint(idx);
  if (pt == nullptr) {
    return 0xff;
  }
  return pt->getPrev(link);
}

u8 CourseMap::getPrevItemPointCount(const u8& idx) const {
  MapdataItemPoint* pt = getItemPoint(idx);
  if (pt == nullptr) {
    return 0;
  }
  return pt->getPrevCount();
}

MapdataJugemPoint::MapdataJugemPoint(const SData* data) : mpData(data) {
  f32 deg2rad = 0.017453292f;
  f32 rz = deg2rad * data->rotation.z;
  f32 ry = deg2rad * data->rotation.y;
  f32 rx = deg2rad * data->rotation.x;
  mRotation.z = rz;
  mRotation.x = rx;
  mRotation.y = ry;

  EGG::Quatf rot;
  rot.setRPY(rx, ry, rz);

  EGG::Vector3f negZ = VEC3_fromNeg(lbl_802A4148);
  EGG::Vector3f dir;
  VEC3_fromQuaternionRotated(dir, rot, negZ);
  mDir = dir;

  EGG::Vector3f negX = VEC3_fromNeg(RKSystem_ex);
  EGG::Vector3f right;
  VEC3_fromQuaternionRotated(right, rot, negX);
  mRight = right;

  if (mpData->range < 0) {
    mRespawnGroup = -1;
    mRange = 0;
  } else {
    mRespawnGroup = mpData->range % 100;
    if (mRespawnGroup == 99) {
      mRespawnGroup = -1;
    }
    mRange = mpData->range / 100;
  }
}

void MapdataJugemPoint::init() {
  EGG::Quatf rot;
  rot.setRPY(0.017453292f * mpData->rotation.x,
             0.017453292f * mpData->rotation.y,
             0.017453292f * mpData->rotation.z);

  EGG::Vector3f forward, right, up;
  VEC3_fromQuaternionRotated(forward, rot, lbl_802A4148);
  VEC3_fromQuaternionRotated(right, rot, RKSystem_ex);
  VEC3_fromQuaternionRotated(up, rot, RKSystem_ey);

  f32 bestDist;
  f32 cos15 = nw4r::math::CosFIdx(15.0f * (256.0f / 360.0f));
  f32 sin15 = nw4r::math::SinFIdx(15.0f * (256.0f / 360.0f));
  f32 tan15 = sin15 / cos15;

  {
    u8 bestIdx = 0xff;
    bestDist = 9999999.0f;
    for (u8 i = 0; i < CourseMap::instance()->getEnemyPointCount(); i++) {
      MapdataEnemyPoint* ep = CourseMap::instance()->getEnemyPoint(i);
      EGG::Vector3f epPos = ep->getPosition();
      EGG::Vector3f diff(epPos.x - mpData->position.x,
                         epPos.y - mpData->position.y,
                         epPos.z - mpData->position.z);
      f32 z = forward.dot(diff);
      if (z >= 0.0f) {
        f32 r2 = squareF32(z * tan15);
        f32 x = right.dot(diff);
        f32 y = up.dot(diff);
        if (x * x + y * y < r2) {
          if (bestIdx == 0xff || z < bestDist) {
            bestDist = z;
            bestIdx = i;
          }
        }
      }
    }
    if (bestIdx == 0xff) {
      bestIdx = 0;
    }
    mEnemyPoint = bestIdx;
  }

  {
    u8 bestIdx = 0xff;
    bestDist = 9999999.0f;
    for (u8 i = 0; i < CourseMap::instance()->getItemPointCount(); i++) {
      MapdataItemPoint* ip = CourseMap::instance()->getItemPoint(i);
      EGG::Vector3f ipPos = ip->getPosition();
      EGG::Vector3f diff(ipPos.x - mpData->position.x,
                         ipPos.y - mpData->position.y,
                         ipPos.z - mpData->position.z);
      f32 z = forward.dot(diff);
      if (z >= 0.0f) {
        f32 r2 = squareF32(z * tan15);
        f32 x = right.dot(diff);
        f32 y = up.dot(diff);
        if (x * x + y * y < r2) {
          if (bestIdx == 0xff || z < bestDist) {
            bestDist = z;
            bestIdx = i;
          }
        }
      }
    }
    if (bestIdx == 0xff) {
      bestIdx = 0;
    }
    mItemPoint = bestIdx;
  }
}

MapdataJugemPoint* CourseMap::getJugemPoint(u16 i) const {
  u16 count = mpJugemPoint ? mpJugemPoint->size() : 0;
  return i < count ? mpJugemPoint->get(i) : 0;
}

extern "C" void Holder_JGPT_getPosition(MapdataJugemPoint* self, EGG::Vector3f* outPos,
                          u8 playerIdx) {
  RaceConfig::Settings::GameMode mode =
      RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  if (mode == RaceConfig::Settings::GAMEMODE_TIME_TRIAL ||
      mode == RaceConfig::Settings::GAMEMODE_GHOST_RACE) {
    playerIdx = 0xff;
  }
  EGG::Vector3f off;
  if (playerIdx != 0xff) {
    EGG::Vector3f rightOff = Vec3_fromScale(
        self->mRight, 150.0f * (f32)JUGEM_OFFSET_TABLE[playerIdx][0]);
    EGG::Vector3f dirOff = Vec3_fromScale(
        self->mDir, 300.0f * (f32)JUGEM_OFFSET_TABLE[playerIdx][1]);
    off = Vec3_add(rightOff, dirOff);
    f32 z = self->mpData->position.z + off.z;
    f32 y = self->mpData->position.y + off.y;
    f32 x = self->mpData->position.x + off.x;
    outPos->x = x;
    outPos->y = y;
    outPos->z = z;
  } else {
    outPos->set(self->mpData->position.x, self->mpData->position.y,
                self->mpData->position.z);
  }
}
} // namespace System

extern "C" {

EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s) {
  return EGG::Vector3f(v.x * s, v.y * s, v.z * s);
}
} // extern "C"

namespace System {

MapdataCannonPoint* CourseMap::getCannonPoint(u16 i) const {
  u16 count = mpCannonPoint ? mpCannonPoint->size() : 0;
  return i < count ? mpCannonPoint->get(i) : 0;
}

MapdataMissionPoint* CourseMap::getMissionPoint(u16 i) const {
  u16 count = mpMissionPoint ? mpMissionPoint->size() : 0;
  return i < count ? mpMissionPoint->get(i) : 0;
}

MapdataStage* CourseMap::getStage() const {
  if (mpStageInfo && mpStageInfo->size() != 0) {
    return mpStageInfo->get(0);
  }

  return nullptr;
}

u8 MapdataStage::getFlareAlpha() const {
  return CourseMap::instance()->getVersion() > 2320 ? mpData->mFlareAlpha : 75;
}

MapdataAreaAccessor::~MapdataAreaAccessor() { delete[] byPriority; }

MapdataEnemyPoint::~MapdataEnemyPoint() {
  if (_08)
    delete[] _08;

  if (_0c)
    delete[] _0c;
}
} // namespace System

// Never read. The original has it after every other constant in the file.
extern "C" const f32 lbl_1_rodata_36C = 5000.0f;
