#include "geo/obj/SphereTest.hpp"
#include "geo/obj/ObjKclGrid.hpp"
#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

using EGG::Vector3f;

#define TWO_PI 6.2831855f
#define RAD_TO_INDEX 40.743664f

extern "C" {
extern const char lbl_1_data_2B00[], lbl_1_data_2B24[];
void VWarning(const char*, int, const char*, ...);
float FrSqrt(float);
void __ct__Q23EGG8Vector3fFv(void*);
void __dt__Q23EGG8Vector3fFv(void*, int);
void* __nwa__FUl(u32);
void* __construct_new_array(void*, void (*)(void*), void (*)(void*, int), u32, u32);
void __destroy_new_array(void*, void (*)(void*, int));
void fn_1_1714BC(void*);
}

static inline Vector3f* newVectors(int count) {
  return (Vector3f*)__construct_new_array(__nwa__FUl(count * 12 + 16), __ct__Q23EGG8Vector3fFv,
                                          __dt__Q23EGG8Vector3fFv, 12, count);
}
static inline void deleteVectors(Vector3f* v) { __destroy_new_array(v, __dt__Q23EGG8Vector3fFv); }
static inline float square(float x) { return x * x; }
static inline float cosine(float x) { return nw4r::math::CosFIdx(RAD_TO_INDEX * x); }
static inline float squareRoot(float x) {
  if (!(x >= 0.0f)) VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

class ObjGndSphere : public GeoObj::ObjKclGrid {
public:
  explicit ObjGndSphere(const System::MapdataGeoObj& gobj);
  ~ObjGndSphere() override;

  void calcHeights() override;
  void vf124() override;
};

static_assert(sizeof(ObjGndSphere) == 0xf8);

ObjGndSphere::ObjGndSphere(const System::MapdataGeoObj& gobj) : ObjKclGrid(gobj) {
  ObjKclGridColor c = {0, 210, 110, 255};
  color = c;
  sizeX = 480;
  sizeZ = 480;
  unkCC = 0.8f;
  height = (float)sizeX / 2.0f * unkCC;
  period = 150.0f;
  columns = 8;
  rows = 8;
  faceCount = columns * rows * 2;
  vertexCount = (columns + 1) * (rows + 1);
  stepX = sizeX / columns;
  stepZ = sizeZ / rows;
  vertices = newVectors(vertexCount);
  worldVertices = newVectors(vertexCount);
  normals = newVectors(faceCount);
  worldNormals = newVectors(faceCount);
  vertexNormals = newVectors(vertexCount);
  fn_1_1714BC(this);
}

ObjGndSphere::~ObjGndSphere() {
  deleteVectors(vertices);
  deleteVectors(worldVertices);
  deleteVectors(normals);
  deleteVectors(worldNormals);
  deleteVectors(vertexNormals);
}

void ObjGndSphere::calcHeights() {
  for (int i = 0; i < vertexCount; i++) {
    int column = i % (columns + 1) - columns / 2;
    int row = i / (columns + 1) - rows / 2;
    float radius = (float)(sizeZ / 2) * unkCC;
    float x = stepX * column;
    float z = stepZ * row;
    float sq = square(radius) - square(x) - square(z);
    float h;
    if (sq > 0.0f) h = squareRoot(sq);
    else h = 0.0f;
    float f = frame;
    f *= TWO_PI;
    float phase = f / period;
    float wave = cosine(phase);
    vertices[i].y = wave * h;
  }
}

void ObjGndSphere::vf124() {}
