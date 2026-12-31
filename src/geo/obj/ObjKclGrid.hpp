#pragma once

#include "geo/ObjDrivable.hpp"

struct ObjKclGridColor {
  u8 r, g, b, a;
};

namespace GeoObj {

class ObjKclGrid : public ObjDrivable {
public:
  explicit ObjKclGrid(const System::MapdataGeoObj& gobj, const char* debugName = nullptr)
      : ObjDrivable(gobj, debugName) {}
  virtual ~ObjKclGrid() {}                                                // 0x08
  virtual u32 getPropertiesBitfield() { return 3; }                       // 0x2c
  virtual void onStart() {}                                               // 0x0c
  virtual void drawDebug();                                               // 0x10
  virtual void update();                                                  // 0x14
  virtual void loadCollision() {}                                         // 0x60
  virtual void updateCollision() {}                                       // 0x74
  virtual void updateCurrentCollisionScale() {}                           // 0xb4

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }

  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }

  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

  virtual void calcHeights() = 0; // 0x120
  virtual void vf124() = 0;       // 0x124

  template <int Mode, typename T>
  bool checkSphereImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, T* colInfo, u32* typeMaskOut);
  template <int Mode, typename T>
  bool checkTriImpl(int index, const EGG::Vector3f& pos, u32 typeMask, T* colInfo, u32* typeMaskOut, f32 radius);

  EGG::Vector3f* vertices;      // 0xac
  EGG::Vector3f* worldVertices; // 0xb0
  EGG::Vector3f* normals;       // 0xb4
  EGG::Vector3f* worldNormals;  // 0xb8
  EGG::Vector3f* vertexNormals; // 0xbc
  int sizeX, sizeZ;             // 0xc0, 0xc4
  f32 height, unkCC;            // 0xc8, 0xcc
  f32 period;                   // 0xd0
  f32 length;                   // 0xd4
  int columns, rows;            // 0xd8, 0xdc
  int stepX, stepZ;             // 0xe0, 0xe4
  int faceCount;                // 0xe8
  int vertexCount;              // 0xec
  int frame;                    // 0xf0
  ObjKclGridColor color;        // 0xf4

  static const f32 sMaxTriDistSq;
};

} // namespace GeoObj
