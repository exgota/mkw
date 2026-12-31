#include "geo/obj/ObjKclGrid.hpp"
#include "geo/obj/SphereTest.hpp"
#include <egg/math/eggMatrix.hpp>

using EGG::Matrix34f;
using EGG::Vector3f;

#define ZERO 0.0f
const f32 GeoObj::ObjKclGrid::sMaxTriDistSq = 24000.0f;
typedef ObjKclGridColor Color;
struct LightObject { u32 words[16]; };
struct Camera { virtual const EGG::Matrix34f_aligned8* getViewMatrix(); };
struct CameraHolder { char pad[0x6c]; Camera* camera; };
struct Screen { char pad[0x10]; CameraHolder* holder; };

extern "C" {
extern Screen* lbl_1_bss_4168;
int ObjFlamePole_destroy(void*);
void VEC3_fromCross(Vector3f*, const Vector3f&, const Vector3f&);
Vector3f fn_1_352A70(const Vector3f&, const Vector3f&, const Vector3f&, const Vector3f&);
Vector3f Vec3_scale(const Vector3f&, float);
void GXInitLightColor(LightObject*, Color); void GXInitLightPos(LightObject*, float, float, float); void GXLoadLightObjImm(LightObject*, int);
void GXSetChanCtrl(int, u8, int, int, int, int, int); void GXSetNumChans(u8); void GXSetCullMode(int); void GXSetNumTexGens(u8); void GXSetNumTevStages(u8);
void GXSetTevOrder(int, int, int, int); void GXSetTevOp(int, int); void GXClearVtxDesc(); void GXSetVtxDesc(int, int); void GXSetVtxAttrFmt(int, int, int, int, u8);
void GXSetZMode(u8, int, u8); void GXSetBlendMode(int, int, int, int); void GXLoadPosMtxImm(const Matrix34f*, u32); void GXLoadNrmMtxImm(const Matrix34f*, u32);
void GXSetChanMatColor(int, Color); void GXSetChanAmbColor(int, Color); void GXSetZCompLoc(u8); void GXSetDither(u8); void GXBegin(int, int, u16);
}

#define KCL_FLOOR 0x20e80fff
#define KCL_WALL 0xd010f000
#define FIFO (*(volatile float*)0xCC008000)
inline void sendVector(float x, float y, float z) { FIFO = x; FIFO = y; FIFO = z; }
inline void sendVector(const Vector3f& v) { float z = v.z; float y = v.y; float x = v.x; FIFO = x; FIFO = y; FIFO = z; }
inline Vector3f sum(float az, float ay, float ax, float bx, float by, float bz) { float z = az + bz; float y = ay + by; float x = ax + bx; return Vector3f(x, y, z); }
inline Vector3f lightPosition(const Vector3f& v) { return sum(5500.0f, 6000.0f, 5000.0f, v.x, v.y, v.z); }
inline double magnitude(double x) { return __fabs(x); }

typedef GeoObj::ObjKclGrid ObjWave;

inline bool updateMax(float value, float& maximum) { if (value > maximum) { maximum = value; return true; } return false; }
enum KclType { KCL_TYPE_ROAD };
inline u32 typeBit(KclType type) { return 1 << type; }
struct CollisionInfo {
    Vector3f low, high, offset, floorNormal, wallNormal, unk3C;
    float floorDistance, wallDistance, unk50, perpendicularity;
    inline void extend(const Vector3f& push) {
        nw4r::math::VEC3Minimize(&low, &low, &push);
        nw4r::math::VEC3Maximize(&high, &high, &push);
    }
    inline void update(float distance, const Vector3f& push, const Vector3f& normal, KclType type) {
        u32 bit = typeBit(type);
        nw4r::math::VEC3Minimize(&low, &low, &push);
        nw4r::math::VEC3Maximize(&high, &high, &push);
        if (bit & KCL_FLOOR) {
            if (updateMax(distance, floorDistance)) floorNormal = normal;
        } else if (bit & KCL_WALL) {
            bool hit = wallDistance > -1.1754944e-38f;
            if (hit) {
                if (updateMax(1.0f - Vector3f::dot(wallNormal, normal), perpendicularity) && perpendicularity > 1.0f) perpendicularity = 1.0f;
            }
            if (updateMax(distance, wallDistance)) wallNormal = normal;
        }
    }
};

/* ObjFlamePoleEff_destroy, destructor */
extern "C" void* ObjFlamePoleEff_destroy(void* self, int flag) { if (self && flag > 0) operator delete(self); return self; }
/* ObjFlamePole_destroy_thunk */
extern "C" int ObjFlamePole_destroy_thunk(char* self) { return ObjFlamePole_destroy(self - 0x104); }

/* fn_1_1714BC, flat grid */
extern "C" void fn_1_1714BC(ObjWave* self) {
    for (int row = 0; row < self->rows + 1; row++)
        for (int column = 0; column < self->columns + 1; column++)
            self->vertices[column + (self->columns + 1) * row] = Vector3f(self->stepX * column - self->sizeX / 2, ZERO, self->stepZ * row - self->sizeZ / 2);
}

extern "C" Vector3f fn_1_171A70(ObjWave*, const Vector3f&, const Vector3f&, const Vector3f&) __attribute__((never_inline));
/* fn_1_17159C, face and vertex normals */
extern "C" void fn_1_17159C(ObjWave* self) {
 for (int j = 0; j < self->rows; j++) for (int i = 0; i < self->columns; i++) {
  { const Vector3f& n = fn_1_171A70(self, self->vertices[i+(self->columns+1)*j], self->vertices[i+(self->columns+1)*(j+1)], self->vertices[i+1+(self->columns+1)*(j+1)]); self->normals[i*2 + j*(self->columns*2)] = n; }
  { const Vector3f& n = fn_1_171A70(self, self->vertices[i+(self->columns+1)*j], self->vertices[i+1+(self->columns+1)*(j+1)], self->vertices[i+1+(self->columns+1)*j]); self->normals[i*2 + j*(self->columns*2) + 1] = n; }
 }
 for (int j = 1; j < self->rows; j++) {
  self->vertexNormals[(self->columns+1)*j] = self->normals[(j-1)*(self->columns*2)];
  self->vertexNormals[self->columns + (self->columns+1)*j] = self->normals[(self->columns*2) - 1 + (self->columns<<1)*j];
 }
 for (int i = 1; i < self->columns; i++) {
  self->vertexNormals[i] = self->normals[i*2-1];
  self->vertexNormals[i + self->rows*(self->columns+1)] = self->normals[(i-1)*2 + (self->rows-1)*(self->columns*2)];
 }
 self->vertexNormals[0] = self->normals[0];
 self->vertexNormals[self->columns] = self->normals[self->columns*2-1];
 self->vertexNormals[(self->columns+1)*self->rows] = self->normals[(self->rows-1)*(self->columns*2)];
 self->vertexNormals[self->vertexCount-1] = self->normals[self->faceCount-1];
 for (int j = 1; j < self->rows; j++) for (int i = 1; i < self->columns; i++) {
  const Vector3f& t1 = Vec3_add(self->normals[(i-1)*2 + (j-1)*(self->columns*2)], self->normals[(i-1)*2 + (j-1)*(self->columns*2) + 1]);
  const Vector3f& t2 = Vec3_add(t1, self->normals[(i-1)*2 + (j-1)*(self->columns*2) + 2]);
  const Vector3f& t3 = Vec3_add(t2, self->normals[(i-1)*2 + (self->columns<<1)*j + 1]);
  const Vector3f& t4 = Vec3_add(t3, self->normals[(i-1)*2 + (self->columns<<1)*j + 2]);
  const Vector3f& t5 = Vec3_add(t4, self->normals[(i-1)*2 + (self->columns<<1)*j + 3]);
  self->vertexNormals[i+(self->columns+1)*j] = t5;
  self->vertexNormals[i+(self->columns+1)*j].normalise();
 }
}

/* fn_1_171A70, face normal */
extern "C" Vector3f fn_1_171A70(ObjWave* self, const Vector3f& a, const Vector3f& b, const Vector3f& c) {
    Vector3f normal;
    Vector3f first = VEC3_sub(b, a);
    Vector3f second = VEC3_sub(c, a);
    VEC3_fromCross(&normal, first, second);
    normal.normalise();
    return normal;
}

/* fn_1_171AE4, find the triangle under a point */
extern "C" bool fn_1_171AE4(ObjWave* self, const Vector3f& point, int* index, float* gridX, float* gridZ) {
    EGG::Matrix34f_aligned8 matrix, inverse;
    matrix.makeSRT(self->mScale, self->getRotation(), self->mPosition);
    matrix.inverseTo(inverse);
    Vector3f local = inverse.multVector(point);
    if (magnitude(local.x) > (float)(self->sizeX / 2) || magnitude(local.z) > (float)(self->sizeZ / 2)) return false;
    int column = self->columns / 2 + (int)local.x / self->stepX;
    int row = self->rows / 2 + (int)local.z / self->stepZ;
    if (local.x < ZERO) column--;
    if (local.z < ZERO) row--;
    *gridX = (float)self->columns / 2.0f + local.x / (float)self->stepX; *gridZ = (float)self->rows / 2.0f + local.z / (float)self->stepZ; 
    float x = *gridX - (float)column; float z = *gridZ - (float)row;
    if ((float)self->stepX * z > (float)self->stepZ * x) *index = column * 2 + (row * (self->columns * 2) + 1); else *index = column * 2 + row * (self->columns * 2);
    return true;
}

/* fn_1_171DAC, draw */
void GeoObj::ObjKclGrid::drawDebug() {
    ObjWave* self = this;
    EGG::Matrix34f_aligned8 view = *lbl_1_bss_4168->holder->camera->getViewMatrix();
    Vector3f lightView = view.multVector(lightPosition(self->mPosition));
    LightObject lightObject;
    Color lightColor = {0xb4, 0xb4, 0xb4, 0xff};
    GXInitLightColor(&lightObject, lightColor);
    GXInitLightPos(&lightObject, lightView.x, lightView.y, lightView.z);
    GXLoadLightObjImm(&lightObject, 1);
    GXSetChanCtrl(4, 1, 0, 0, 1, 2, 2);
    GXSetNumChans(1);
    GXSetCullMode(2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(10, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 10, 0, 4, 0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0);
    EGG::Matrix34f_aligned8 model, modelView, normalMatrix;
    model.makeSRT(self->mScale, self->getRotation(), self->mPosition);
    PSMTXConcat(view.mtx, model.mtx, modelView.mtx);
    GXLoadPosMtxImm(&modelView, 0);
    PSMTXInvXpose(modelView.mtx, normalMatrix.mtx);
    GXLoadNrmMtxImm(&normalMatrix, 0);
    GXSetChanMatColor(4, self->color);
    Color ambient = {0x64, 0x64, 0x64, 0xff};
    GXSetChanAmbColor(4, ambient);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXBegin(0x90, 0, self->faceCount * 3);
    for (int row = 0; row < self->rows; row++) {
        for (int column = 0; column < self->columns;) {
            sendVector(self->vertices[column + (self->columns + 1) * row]); sendVector(self->vertexNormals[column + (self->columns + 1) * row]);
            sendVector((self->vertices + (column + (self->columns + 1) * (row + 1)))[1]); sendVector((self->vertexNormals + (column + (self->columns + 1) * (row + 1)))[1]);
            sendVector(self->vertices[column + (self->columns + 1) * (row + 1)]); sendVector(self->vertexNormals[column + (self->columns + 1) * (row + 1)]);
            sendVector(self->vertices[column + (self->columns + 1) * row]); sendVector(self->vertexNormals[column + (self->columns + 1) * row]);
            sendVector((self->vertices + (column + (self->columns + 1) * row))[1]); sendVector((self->vertexNormals + (column + (self->columns + 1) * row))[1]);
            sendVector((self->vertices + (column + (self->columns + 1) * (row + 1)))[1]); int last = (column + (self->columns + 1) * (row + 1)); column++; sendVector((self->vertexNormals + last)[1]);
        }
    }
}

/* fn_1_172388, update */
void GeoObj::ObjKclGrid::update() {
    ObjWave* self = this;
    self->frame++;
    if ((float)self->frame > magnitude(self->period)) self->frame = 0;
    self->calcHeights();
    fn_1_17159C(self);
    EGG::Matrix34f_aligned8 matrix, normalMatrix;
    matrix.makeSRT(self->mScale, self->getRotation(), self->mPosition);
    matrix.inverseTransposeTo(normalMatrix);
    for (int i = 0; i < self->vertexCount; i++) { const Vector3f& v = matrix.multVector(self->vertices[i]); self->worldVertices[i] = v; }
    for (int i = 0; i < self->faceCount; i++) {
        const Vector3f& v = normalMatrix.multVector(self->normals[i]);
        self->worldNormals[i] = v;
        self->worldNormals[i].normalise();
    }
}

/* Try one triangle, or every triangle from FIRST to LAST beside the found one in the rows ROW0 to ROW1. */
#define TRY(index) hit = checkTriImpl<Mode>(index, pos, typeMask, colInfo, typeMaskOut, radius) || hit;
#define TRY_ROWS(row0, row1, first, last) for (int j = row0; j < row1; j++) for (int i = face + j * (columns * 2) first; i < face + j * (columns * 2) last; i++) { TRY(i) }
#define TRY_ROWS_SHIFTED(row0, row1, first, last) for (int j = row0; j < row1; j++) for (int i = (face first) + j * (columns * 2); i < (face last) + j * (columns * 2); i++) { TRY(i) }

template <int Mode, typename T>
bool GeoObj::ObjKclGrid::checkSphereImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, T* colInfo, u32* typeMaskOut) {
  int face = 0; float x = ZERO; float y = ZERO;
  if (!fn_1_171AE4(this, pos, &face, &x, &y)) return false;
  bool hit = false;
  if (x < 1.0f && y < 1.0f) {
    TRY(0) TRY(1) TRY(2) TRY(3)
    TRY(columns * 2) TRY(columns * 2 + 1) TRY(columns * 2 + 2) TRY(columns * 2 + 3)
  } else if (x > columns - 1 && y < 1.0f) {
    TRY(columns * 2 - 1) TRY(columns * 2 - 2) TRY(columns * 2 - 3) TRY(columns * 2 - 4)
    TRY(columns * 4 - 1) TRY(columns * 4 - 2) TRY(columns * 4 - 3) TRY(columns * 4 - 4)
  } else if (x < 1.0f && y > rows - 1) {
    TRY((rows - 1) * (columns * 2)) TRY((rows - 1) * (columns * 2) + 1) TRY((rows - 1) * (columns * 2) + 2) TRY((rows - 1) * (columns * 2) + 3)
    TRY((columns << 1) * (rows - 2)) TRY((columns << 1) * (rows - 2) + 1) TRY((columns << 1) * (rows - 2) + 2) TRY((columns << 1) * (rows - 2) + 3)
  } else if (x > columns - 1 && y > rows - 1) {
    TRY(faceCount - 1) TRY(faceCount - 2) TRY(faceCount - 3) TRY(faceCount - 4)
    TRY(faceCount - 1 - columns * 2) TRY(faceCount - 2 - columns * 2) TRY(faceCount - 3 - columns * 2) TRY(faceCount - 4 - columns * 2)
  } else if (y < 1.0f) { TRY_ROWS_SHIFTED(0, 2, - 2, + 3)
  } else if (y > rows - 1) { TRY_ROWS_SHIFTED(-1, 1, - 2, + 3)
  } else if (face % columns * 2 == 0) { TRY_ROWS(-1, 2, , + 3)
  } else if (x < 1.0f) { TRY_ROWS(-1, 2, - 1, + 3)
  } else if (face % columns * 2 == columns * 2 - 1) { TRY_ROWS(-1, 2, - 2, )
  } else if (x > columns - 1) { TRY_ROWS(-1, 2, - 2, + 1)
  } else { TRY_ROWS(-1, 2, - 2, + 3)
  }
  return hit;
}

template <int Mode, typename T>
bool GeoObj::ObjKclGrid::checkTriImpl(int index, const EGG::Vector3f& pos, u32 typeMask, T* colInfo, u32* typeMaskOut, f32 radius) {
    int width = columns;
    int column = index % (width * 2); int row = index / (width * 2); column /= 2;
    Vector3f closest;
    int next = (width + 1) * (row + 1);
    int vertex = (width + 1) * row + column;
    Vector3f a = worldVertices[vertex];
    Vector3f b = worldVertices[next + column];
    Vector3f c = worldVertices[vertex + width + 2];
    Vector3f d = worldVertices[vertex + 1];
    if (index % 2 == 0) closest = fn_1_352A70(a, b, c, pos);
    else closest = fn_1_352A70(a, c, d, pos);
    float distance = PSVECSquareDistance(pos, closest);
    if (distance < 24000.0f) {
        Vector3f delta = VEC3_sub(closest, pos);
        Vector3f direction = delta;
        direction.normalise();
        const Vector3f normal = worldNormals[index];
        float cosine = VEC3Dot(&normal, &direction);
        if (cosine > 0.99f || (cosine < -0.999f && radius * radius > distance)) {
            KclType type = KCL_TYPE_ROAD; u32 bit = 1 << type;
            if (typeMask & bit) {
                if (Mode == 0) {
                    Vector3f push = Vec3_scale(normal, radius - EGG::Math<float>::sqrt(delta.squaredLength()));
                    if (colInfo) ((CollisionInfo*)colInfo)->extend(push);
                    if (typeMaskOut) *typeMaskOut |= bit;
                } else if (Mode == 1) {
                    float depth = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                    Vector3f push = Vec3_scale(normal, depth);
                    if (colInfo) ((CollisionInfo*)colInfo)->extend(push);
                    if (typeMaskOut) Field::pushCollisionEntry(depth, typeMaskOut, bit, 0);
                } else if (Mode == 2) {
                    float depth = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                    Vector3f push = Vec3_scale(normal, depth);
                    if (colInfo) ((CollisionInfo*)colInfo)->update(depth, push, normal, type);
                    if (typeMaskOut) *typeMaskOut |= bit;
                } else {
                    radius = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                    Vector3f push = Vec3_scale(normal, radius);
                    if (colInfo) ((CollisionInfo*)colInfo)->update(radius, push, normal, type);
                    if (typeMaskOut) Field::pushCollisionEntry(radius, typeMaskOut, bit, 0);
                }
                return true;
            }
        }
    }
    return false;
}

inline bool GeoObj::ObjKclGrid::checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<3>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<2>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<1>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<0>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<3>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<2>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<1>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool GeoObj::ObjKclGrid::checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<0>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
