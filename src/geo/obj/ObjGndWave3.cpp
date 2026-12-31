#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"
#include "geo/obj/ObjKclGrid.hpp"
#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

using EGG::Vector3f;

#define TWO_PI 6.2831855f
#define RAD_TO_INDEX 40.743664f

extern "C" {
void fn_1_1714BC(void*);
}

static inline float twoPi() { return 6.2831855f; }
static inline float square(float x) { return x * x; }
static inline float sine(float x) { return nw4r::math::SinFIdx(RAD_TO_INDEX * x); }

class ObjGndWave3 : public GeoObj::ObjKclGrid {
public:
  explicit ObjGndWave3(const System::MapdataGeoObj& gobj);
  ~ObjGndWave3() override;

  void calcHeights() override;
  void vf124() override;

  void allocate(int columnCount, int rowCount) {
    columns = columnCount;
    rows = rowCount;
    faceCount = columns * rows * 2;
    vertexCount = (columns + 1) * (rows + 1);
    stepX = sizeX / columns;
    stepZ = sizeZ / rows;
    vertices = new Vector3f[vertexCount];
    worldVertices = new Vector3f[vertexCount];
    normals = new Vector3f[faceCount];
    worldNormals = new Vector3f[faceCount];
    vertexNormals = new Vector3f[vertexCount];
  }

  int unkF8;
  float periodZ;
  float periodSurge;
  s16 frameZ;
  s16 frameSurge;
  float lengthZ;
  float unk10C;
  float surgeHeight;
  u8 surgeCount;
};

static_assert(sizeof(ObjGndWave3) == 0x118);

ObjGndWave3::ObjGndWave3(const System::MapdataGeoObj& gobj) : ObjKclGrid(gobj) {
  mDirtyFlags |= 1;
  float y = mPosition.y;
  mPosition.y = 10.0f + y;
  ObjKclGridColor c = {200, 130, 0, 255};
  color = c;
  sizeX = 14400;
  sizeZ = 4500;
  unkCC = 1.0f;
  height = 30.0f;
  period = 120.0f;
  periodZ = 180.0f;
  periodSurge = 130.0f;
  frameZ = 0;
  frameSurge = 0;
  length = 5000.0f;
  lengthZ = (float)sizeZ * 0.5f;
  surgeHeight = 110.0f;
  unk10C = 1.0f;
  surgeCount = 1;
  allocate(20, 20);
  fn_1_1714BC(this);
}

ObjGndWave3::~ObjGndWave3() {
  delete[] vertices;
  delete[] worldVertices;
  delete[] normals;
  delete[] worldNormals;
  delete[] vertexNormals;
}

void ObjGndWave3::calcHeights() {
  if ((float)frameZ >= 2.0f * fabsf(periodZ)) frameZ = 0;
  if ((float)frameSurge >= 2.0f * fabsf(periodSurge)) frameSurge = 0;
  for (int i = 0; i < vertexCount; i++) {
    int column = i % (columns + 1);
    int row = i / (columns + 1);
    float x = stepX * (column - columns / 2);
    float z = stepZ * (row - rows / 2);
    float along = square(unk10C + unk10C * sine(((float)frame / period - x / length) * twoPi()));
    float across = square(unk10C + unk10C * sine(((float)frameZ / periodZ - z / lengthZ) * twoPi()));
    z += (float)sizeZ / 2.0f;
    float halfLen = 0.5f * (float)sizeZ;
    float surge = square(unk10C * sine(((float)frameSurge / periodSurge + z / halfLen) * twoPi()));
    if ((float)frameSurge > periodSurge / 2.0f * (float)surgeCount) {
      bool before = z < (float)sizeZ - (float)frameSurge * ((float)sizeZ / (2.0f * periodSurge));
      bool after = z > (float)sizeZ + ((float)sizeZ / 4.0f * (float)surgeCount - (float)frameSurge * ((float)sizeZ / (2.0f * periodSurge)));
      if (before || after) surge = 0.0f;
    } else {
      if (z < (float)sizeZ - (float)frameSurge * ((float)sizeZ / (2.0f * periodSurge)) &&
          z > (float)sizeZ / 4.0f * (float)surgeCount - (float)frameSurge * ((float)sizeZ / (2.0f * periodSurge))) {
        surge = 0.0f;
      }
    }
    vertices[i].y = across * (height * along) + along * (surgeHeight * surge);
  }
  frameZ++;
  frameSurge++;
}

void ObjGndWave3::vf124() {}
