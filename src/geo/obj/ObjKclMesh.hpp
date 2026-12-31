#pragma once

#include "geo/ObjDrivable.hpp"

namespace GeoObj {

class ObjKclMesh : public ObjDrivable {
public:
  explicit ObjKclMesh(const System::MapdataGeoObj& gobj, const char* debugName = nullptr)
      : ObjDrivable(gobj, debugName) {}
  virtual ~ObjKclMesh() {} // 0x08

  virtual void update();                            // 0x14
  virtual u32 getPropertiesBitfield() { return 3; } // 0x2c

  virtual void calcNormals() = 0; // 0x120
  virtual void calcHeights() = 0; // 0x124

  EGG::Vector3f calcFaceNormal(const EGG::Vector3f& a, const EGG::Vector3f& b, const EGG::Vector3f& c);

  EGG::Vector3f* vertices;      // 0xac
  EGG::Vector3f* worldVertices; // 0xb0
  EGG::Vector3f* normals;       // 0xb4
  EGG::Vector3f* worldNormals;  // 0xb8
  EGG::Vector3f* vertexNormals; // 0xbc
  int size;                     // 0xc0
  f32 height;                   // 0xc4
  f32 topRatio;                 // 0xc8
  f32 period;                   // 0xcc
  int faceCount;                // 0xd0
  int vertexCount;              // 0xd4
  int frame;                    // 0xd8

  static const f32 sMaxTriDistSq;
};

} // namespace GeoObj
