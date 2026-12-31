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
static inline float cosine(float x) { return nw4r::math::CosFIdx(RAD_TO_INDEX * x); }
static inline float sine(float x) { return nw4r::math::SinFIdx(RAD_TO_INDEX * x); }

class ObjGndWave2 : public GeoObj::ObjKclGrid {
public:
  explicit ObjGndWave2(const System::MapdataGeoObj& gobj);
  ~ObjGndWave2() override;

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
  float lengthZ;
  float heightZ;
};

static_assert(sizeof(ObjGndWave2) == 0x104);

ObjGndWave2::ObjGndWave2(const System::MapdataGeoObj& gobj) : ObjKclGrid(gobj) {
  mDirtyFlags |= 1;
  float y = mPosition.y;
  mPosition.y = 200.0f + y;
  ObjKclGridColor c = {120, 220, 0, 255};
  color = c;
  sizeX = 9200;
  sizeZ = 2400;
  unkCC = 1.0f;
  height = 110.0f;
  period = 100.0f;
  length = 3000.0f;
  lengthZ = 1.25f * (float)sizeZ;
  heightZ = 2.0f;
  allocate(8, 8);
  fn_1_1714BC(this);
}

ObjGndWave2::~ObjGndWave2() {
  delete[] vertices;
  delete[] worldVertices;
  delete[] normals;
  delete[] worldNormals;
  delete[] vertexNormals;
}

void ObjGndWave2::calcHeights() {
  for (int i = 0; i < vertexCount; i++) {
    int column = i % (columns + 1);
    int row = i / (columns + 1);
    float x = stepX * (column - columns / 2);
    float z = stepZ * (row - rows / 2);
    float phase = ((float)frame / period - x / length) * twoPi();
    float wave = cosine(z * (TWO_PI / lengthZ));
    float across = heightZ * wave;
    float along = sine(phase);
    float amplitude = height * across;
    vertices[i].y = amplitude * along;
  }
}

void ObjGndWave2::vf124() {}
