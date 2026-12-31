#define VEC3_DTOR_INLINE
#include "geo/obj/ObjKclMesh.hpp"
#include "geo/obj/SphereTest.hpp"
#include <egg/math/eggMatrix.hpp>
#include <nw4r/math/mathTriangular.hpp>

using EGG::Matrix34f;
using EGG::Vector3f;

struct Color { u8 r, g, b, a; };
struct LightObject { u32 words[16]; };
struct Camera { virtual const Matrix34f* getViewMatrix(); };
struct CameraHolder { char pad[0x6c]; Camera* camera; };
struct Screen { char pad[0x10]; CameraHolder* holder; };

extern "C" {
extern Screen* lbl_1_bss_4168;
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
#define ZERO 0.0f
inline void sendVector(float x, float y, float z) { FIFO = x; FIFO = y; FIFO = z; }
inline void sendVector(const Vector3f& v) { float z = v.z; float y = v.y; float x = v.x; FIFO = x; FIFO = y; FIFO = z; }
inline Vector3f sum(float az, float ay, float ax, float bx, float by, float bz) { float z = az + bz; float y = ay + by; float x = ax + bx; return Vector3f(x, y, z); }
inline Vector3f lightPosition(const Vector3f& v) { return sum(5500.0f, 6000.0f, 5000.0f, v.x, v.y, v.z); }
inline double magnitude(double x) { return __fabs(x); }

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

class ObjGndTrapezoid : public GeoObj::ObjKclMesh {
public:
    explicit ObjGndTrapezoid(const System::MapdataGeoObj& gobj);
    virtual ~ObjGndTrapezoid();

    virtual u32 getPropertiesBitfield() { return 3; }
    virtual void onStart() {}
    virtual void drawDebug();
    virtual void loadCollision() {}
    virtual void updateCollision() {}
    virtual void updateCurrentCollisionScale() {}

    virtual bool checkPointFullPush(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointFull(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointPartialPush(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointPartial(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }

    virtual bool checkSphereFullPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSphereFull(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSpherePartialPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSpherePartial(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

    virtual bool checkPointCachedFullPush(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointCachedFull(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointCachedPartialPush(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }
    virtual bool checkPointCachedPartial(const Vector3f& pos, const Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) { return false; }

    virtual bool checkSphereCachedFullPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSphereCachedFull(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSphereCachedPartialPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
    virtual bool checkSphereCachedPartial(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);

    virtual void calcNormals();
    virtual void calcHeights();

    void initVertices() __attribute__((never_inline));
    void resetHeights();
    bool containsPoint(const Vector3f& point);
    bool pushSphere(const Vector3f& position, Vector3f& out, float radius);

    template <int Mode, typename T>
    bool checkSphereImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, T* colInfo, u32* typeMaskOut);

    inline float getFrame() const { return frame; }
    inline float phase() const { if (ZERO == period) return ZERO; float angle = getFrame(); angle *= 6.2831855f; return angle / period; }
    inline bool contains(const Vector3f& point) {
        Matrix34f matrix, inverse;
        matrix.makeSRT(mScale, getRotation(), mPosition);
        matrix.inverseTo(inverse);
        Vector3f local = inverse.multVector(point);
        const int half = size / 2;
        if (magnitude(local.x) > (float)half || magnitude(local.z) > (float)half) return false;
        return true;
    }
    inline void resetVertexHeights() {
        vertices[0].y = ZERO; vertices[1].y = ZERO; vertices[2].y = ZERO; vertices[3].y = ZERO;
        vertices[4].y = height; vertices[5].y = height; vertices[6].y = height; vertices[7].y = height;
    }
    inline void calcVertexHeights() {
        float zero = ZERO;
        vertices[0].y = zero; vertices[1].y = zero; vertices[2].y = zero; vertices[3].y = zero;
        vertices[4].y = height; vertices[5].y = height; vertices[6].y = height; vertices[7].y = height;
    }

    Color color; // 0xdc
    float unkE0; // 0xe0
};
static_assert(sizeof(ObjGndTrapezoid) == 0xe4);

ObjGndTrapezoid::ObjGndTrapezoid(const System::MapdataGeoObj& gobj) : ObjKclMesh(gobj, nullptr) {
    Color c = {0xfa, 0x64, 0x64, 0xff}; color = c;
    size = 500;
    height = 200.0f;
    topRatio = 0.4f;
    period = 120.0f;
    unkE0 = size * size / 2;
    faceCount = 10;
    vertexCount = 8;
    vertices = new Vector3f[vertexCount];
    worldVertices = new Vector3f[vertexCount];
    normals = new Vector3f[faceCount];
    worldNormals = new Vector3f[faceCount];
    vertexNormals = new Vector3f[vertexCount];
    initVertices();
    resetVertexHeights();
}

void ObjGndTrapezoid::initVertices() {
    vertices[0] = Vector3f(-(float)(size / 2), ZERO, -(float)(size / 2));
    vertices[1] = Vector3f((float)(size / 2), ZERO, -(float)(size / 2));
    vertices[2] = Vector3f((float)(size / 2), ZERO, (float)(size / 2));
    vertices[3] = Vector3f(-(float)(size / 2), ZERO, (float)(size / 2));
    vertices[4] = Vector3f(-(float)(size / 2) * topRatio, ZERO, -(float)(size / 2) * topRatio);
    vertices[5] = Vector3f((float)(size / 2) * topRatio, ZERO, -(float)(size / 2) * topRatio);
    vertices[6] = Vector3f((float)(size / 2) * topRatio, ZERO, (float)(size / 2) * topRatio);
    vertices[7] = Vector3f(-(float)(size / 2) * topRatio, ZERO, (float)(size / 2) * topRatio);
}

void ObjGndTrapezoid::resetHeights() { calcVertexHeights(); }

void ObjGndTrapezoid::calcNormals() {
    for (int i = 0; i < 3; i++) {
        { const Vector3f& normal = calcFaceNormal(vertices[i], vertices[i + 4], vertices[i + 5]); normals[i * 2] = normal; }
        { const Vector3f& normal = calcFaceNormal(vertices[i], vertices[i + 5], vertices[i + 1]); normals[i * 2 + 1] = normal; }
    }
    { const Vector3f& normal = calcFaceNormal(vertices[3], vertices[7], vertices[4]); normals[6] = normal; }
    { const Vector3f& normal = calcFaceNormal(vertices[3], vertices[4], vertices[0]); normals[7] = normal; }
    { const Vector3f& normal = calcFaceNormal(vertices[4], vertices[7], vertices[6]); normals[8] = normal; }
    { const Vector3f& normal = calcFaceNormal(vertices[4], vertices[6], vertices[5]); normals[9] = normal; }
    vertexNormals[0] = normals[1];
    vertexNormals[1] = normals[3];
    vertexNormals[2] = normals[5];
    vertexNormals[3] = normals[7];
    {
        const Vector3f& sum1 = Vec3_add(normals[0], normals[6]);
        const Vector3f& sum2 = Vec3_add(sum1, normals[7]);
        const Vector3f& sum3 = Vec3_add(sum2, normals[8]);
        const Vector3f& sum4 = Vec3_add(sum3, normals[9]);
        vertexNormals[4] = sum4;
    }
    {
        const Vector3f& sum1 = Vec3_add(normals[0], normals[1]);
        const Vector3f& sum2 = Vec3_add(sum1, normals[2]);
        const Vector3f& sum3 = Vec3_add(sum2, normals[9]);
        vertexNormals[5] = sum3;
    }
    {
        const Vector3f& sum1 = Vec3_add(normals[2], normals[3]);
        const Vector3f& sum2 = Vec3_add(sum1, normals[4]);
        const Vector3f& sum3 = Vec3_add(sum2, normals[8]);
        const Vector3f& sum4 = Vec3_add(sum3, normals[9]);
        vertexNormals[6] = sum4;
    }
    {
        const Vector3f& sum1 = Vec3_add(normals[4], normals[5]);
        const Vector3f& sum2 = Vec3_add(sum1, normals[6]);
        const Vector3f& sum3 = Vec3_add(sum2, normals[8]);
        vertexNormals[7] = sum3;
    }
    for (int i = 0; i < 8; i++) vertexNormals[i].normalise();
}

ObjGndTrapezoid::~ObjGndTrapezoid() {
    delete[] vertices;
    delete[] worldVertices;
    delete[] normals;
    delete[] worldNormals;
    delete[] vertexNormals;
}

bool ObjGndTrapezoid::containsPoint(const Vector3f& point) {
    Matrix34f matrix, inverse;
    matrix.makeSRT(mScale, getRotation(), mPosition);
    matrix.inverseTo(inverse);
    Vector3f local = inverse.multVector(point);
    const int half = size / 2;
    if (magnitude(local.x) > (float)half || magnitude(local.z) > (float)half) return false;
    return true;
}

struct Bounds { Vector3f low, high;
    inline Bounds() {}
    inline Bounds(float zero) { low.x = zero; low.y = zero; low.z = zero; high.x = zero; high.y = zero; high.z = zero; }
    inline void sum(Vector3f& out) const { nw4r::math::VEC3Add(&out, &low, &high); }
    inline Vector3f* sum2(Vector3f* out) { nw4r::math::VEC3Add(out, &this->low, &this->high); return out; }
} __attribute__((aligned(8)));

bool ObjGndTrapezoid::pushSphere(const Vector3f& position, Vector3f& out, float radius) {
    Bounds bounds(ZERO);
    int hits = 0;
    for (int i = 0; i < 10; i++) {
        Vector3f a, b, c;
        switch (i) {
        case 0: a = worldVertices[0]; b = worldVertices[4]; c = worldVertices[5]; break;
        case 1: a = worldVertices[0]; b = worldVertices[5]; c = worldVertices[1]; break;
        case 2: a = worldVertices[1]; b = worldVertices[5]; c = worldVertices[6]; break;
        case 3: a = worldVertices[1]; b = worldVertices[6]; c = worldVertices[2]; break;
        case 4: a = worldVertices[2]; b = worldVertices[6]; c = worldVertices[7]; break;
        case 5: a = worldVertices[2]; b = worldVertices[7]; c = worldVertices[3]; break;
        case 6: a = worldVertices[3]; b = worldVertices[7]; c = worldVertices[4]; break;
        case 7: a = worldVertices[3]; b = worldVertices[4]; c = worldVertices[0]; break;
        case 8: a = worldVertices[4]; b = worldVertices[7]; c = worldVertices[6]; break;
        case 9: a = worldVertices[4]; b = worldVertices[6]; c = worldVertices[5]; break;
        }
        Vector3f closest = fn_1_352A70(a, b, c, position);
        float distance = PSVECSquareDistance(position, closest);
        if (distance < sMaxTriDistSq) {
            Vector3f delta = VEC3_sub(closest, position);
            Vector3f direction;
            PSVECNormalize(delta, direction);
            const Vector3f normal = worldNormals[i];
            float cosine = VEC3Dot(&normal, &direction);
            if (cosine > 0.99f || (cosine < -0.999f && radius > distance)) {
                Vector3f push = Vec3_scale(normal, radius);
                out = Vec3_add(delta, push);
                nw4r::math::VEC3Minimize(&bounds.low, &bounds.low, &out);
                nw4r::math::VEC3Maximize(&bounds.high, &bounds.high, &out);
                hits++;
            }
        }
    }
    bounds.sum(out);
    return hits > 0;
}

#define SEND(index) sendVector(vertices[index].x, vertices[index].y, vertices[index].z); sendVector(vertexNormals[index].x, vertexNormals[index].y, vertexNormals[index].z);
void ObjGndTrapezoid::drawDebug() {
    Matrix34f view = *lbl_1_bss_4168->holder->camera->getViewMatrix();
    Vector3f lightView = view.multVector(lightPosition(mPosition));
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
    Matrix34f model, modelView, normalMatrix;
    model.makeSRT(mScale, getRotation(), mPosition);
    PSMTXConcat(view.mtx, model.mtx, modelView.mtx);
    GXLoadPosMtxImm(&modelView, 0);
    PSMTXInvXpose(modelView.mtx, normalMatrix.mtx);
    GXLoadNrmMtxImm(&normalMatrix, 0);
    GXSetChanMatColor(4, color);
    Color ambient = {0x64, 0x64, 0x64, 0xff};
    GXSetChanAmbColor(4, ambient);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXBegin(0x90, 0, 18);
    for (int i = 0; i < 3; i++) { SEND(i) SEND(i + 5) SEND(i + 4) SEND(i) SEND(i + 1) SEND(i + 5) }
    GXBegin(0x90, 0, 12);
    SEND(3) SEND(4) SEND(7) SEND(3) SEND(0) SEND(4)
    SEND(4) SEND(6) SEND(7) SEND(4) SEND(5) SEND(6)
}

#define RAD_TO_INDEX 40.743664f
inline float cosine(float x) { return nw4r::math::CosFIdx(RAD_TO_INDEX * x); }

void ObjGndTrapezoid::calcHeights() {
    initVertices();
    calcVertexHeights();
    float wave = cosine(phase());
    for (int i = 4; i < vertexCount; i++) vertices[i].y = height * wave;
}

template <int Mode, typename T>
bool ObjGndTrapezoid::checkSphereImpl(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, T* colInfo, u32* typeMaskOut) {
    if (!contains(pos)) return false;
    for (int i = 0; i < 10; i++) {
        Vector3f a, b, c;
        switch (i) {
        case 0: a = worldVertices[0]; b = worldVertices[4]; c = worldVertices[5]; break;
        case 1: a = worldVertices[0]; b = worldVertices[5]; c = worldVertices[1]; break;
        case 2: a = worldVertices[1]; b = worldVertices[5]; c = worldVertices[6]; break;
        case 3: a = worldVertices[1]; b = worldVertices[6]; c = worldVertices[2]; break;
        case 4: a = worldVertices[2]; b = worldVertices[6]; c = worldVertices[7]; break;
        case 5: a = worldVertices[2]; b = worldVertices[7]; c = worldVertices[3]; break;
        case 6: a = worldVertices[3]; b = worldVertices[7]; c = worldVertices[4]; break;
        case 7: a = worldVertices[3]; b = worldVertices[4]; c = worldVertices[0]; break;
        case 8: a = worldVertices[4]; b = worldVertices[7]; c = worldVertices[6]; break;
        case 9: a = worldVertices[4]; b = worldVertices[6]; c = worldVertices[5]; break;
        }
        Vector3f closest = fn_1_352A70(a, b, c, pos);
        float distance = PSVECSquareDistance(pos, closest);
        if (distance < sMaxTriDistSq) {
            Vector3f delta = VEC3_sub(closest, pos);
            Vector3f direction = delta;
            direction.normalise();
            const Vector3f normal = worldNormals[i];
            float cosineVal = VEC3Dot(&normal, &direction);
            if (cosineVal > 0.99f || (cosineVal < -0.999f && radius * radius > distance)) {
                KclType type = KCL_TYPE_ROAD;
                if (Mode < 2) {
                    u32 bit = 1 << type;
                    if (typeMask & bit) {
                        if (Mode == 0) {
                            Vector3f push = Vec3_scale(normal, radius - EGG::Math<float>::sqrt(delta.squaredLength()));
                            if (colInfo) ((CollisionInfo*)colInfo)->extend(push);
                            if (typeMaskOut) *typeMaskOut |= bit;
                        } else {
                            float depth = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                            Vector3f push = Vec3_scale(normal, depth);
                            if (colInfo) ((CollisionInfo*)colInfo)->extend(push);
                            if (typeMaskOut) Field::pushCollisionEntry(depth, typeMaskOut, bit, 0);
                        }
                        return true;
                    }
                } else {
                    if (typeMask & typeBit(type)) {
                        if (Mode == 2) {
                            float depth = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                            Vector3f push = Vec3_scale(normal, depth);
                            if (colInfo) ((CollisionInfo*)colInfo)->update(depth, push, normal, type);
                            if (typeMaskOut) *typeMaskOut |= typeBit(type);
                        } else {
                            radius = radius - EGG::Math<float>::sqrt(delta.squaredLength());
                            Vector3f push = Vec3_scale(normal, radius);
                            if (colInfo) ((CollisionInfo*)colInfo)->update(radius, push, normal, type);
                            if (typeMaskOut) Field::pushCollisionEntry(radius, typeMaskOut, typeBit(type), 0);
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

inline bool ObjGndTrapezoid::checkSphereFullPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<3>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSphereFull(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<2>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSpherePartialPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<1>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSpherePartial(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<0>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSphereCachedFullPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<3>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSphereCachedFull(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<2>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSphereCachedPartialPush(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<1>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
inline bool ObjGndTrapezoid::checkSphereCachedPartial(const Vector3f& pos, const Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereImpl<0>(pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
